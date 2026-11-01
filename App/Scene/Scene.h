// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Main circuit editing scene with undo/redo and user interaction.
 */

#pragma once

#include <exception>
#include <functional>
#include <optional>

#include <QElapsedTimer>
#include <QGraphicsScene>
#include <QHash>
#include <QMap>
#include <QMimeData>
#include <QPoint>
#include <QPointer>
#include <QStringList>
#include <QTimer>
#include <QUndoCommand>
#include <QVersionNumber>

#include "App/Core/ContextDirProvider.h"
#include "App/Core/Enums.h"
#include "App/Core/SimulationHost.h"
#include "App/Element/ElementChange.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/Scene/ClipboardManager.h"
#include "App/Scene/ConnectionManager.h"
#include "App/Scene/DragPreview.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/InlineLabelEditor.h"
#include "App/Scene/PropertyShortcutHandler.h"
#include "App/Scene/SceneDropHandler.h"
#include "App/Scene/SceneInteraction.h"
#include "App/Scene/SceneItemRegistry.h"
#include "App/Scene/VisibilityManager.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Port.h"

class Element;
class GraphicsView;
class QGraphicsPixmapItem;
class IC;
class ItemWithId;
class Connection;
class QPainter;
struct SerializationContext;
enum class SerializationPurpose;

/**
 * \class Scene
 * \brief Main circuit editing scene.
 *
 * The Scene class extends QGraphicsScene to provide the main circuit editing
 * environment. It manages circuit elements and their connections, handles user
 * interactions like selection, copying, pasting and rotation. Scene also implements
 * undo/redo functionality and handles various user interface events like drag-and-drop,
 * keyboard shortcuts, and mouse operations.
 */
class Scene : public QGraphicsScene, public ContextDirProvider, public SimulationHost, public ElementChangeListener
{
    Q_OBJECT

    // Ctrl-modifier QGraphicsSceneMouseEvents synthesized via QTest don't reliably carry
    // the modifier through this sandbox's event pipeline (see the coverage tracking doc's
    // "recurring exclusion patterns" #22) -- lets tests call the protected mouse handlers
    // directly with a hand-built event instead of chasing unreliable synthetic input.
    friend class TestScene;

public:
    /// \brief Adds \a item to the scene and registers it in the per-scene ID registry.
    void addItem(QGraphicsItem *item);

    /// \brief Removes \a item from the scene and unregisters it from the per-scene ID registry.
    void removeItem(QGraphicsItem *item);

    /// Tightens the scene rect to item bounds while preserving the viewport position.
    void resizeScene();

    /// Grows the scene rect over \a shown, a scene area the view is about to show, while preserving the viewport
    /// position: the view's scroll bars reach only what the rect holds.
    void growSceneOver(const QRectF &shown);

    /// Returns circuitBoundingRect(), cached and invalidated on structural/positional edits
    /// (see setPropertyUpdateRequired()) — an O(total items) call this project's zoom/pan/
    /// scroll paths (resizeScene(), MinimapWidget) would otherwise redo on every step even
    /// though panning/zooming never changes which items exist or where they are. Bypasses
    /// the cache during an active element drag, where the live (uncached) value is required:
    /// see resizeScene()'s isDraggingElement() branch.
    [[nodiscard]] QRectF cachedCircuitBoundingRect() const;

    /// The bounds of the circuit: its elements' and wires', with their children (labels, ports). The scene's
    /// interface items are not circuit: the rubber band, which keeps its last rectangle while hidden, and the port
    /// hover labels. Empty when the circuit is.
    [[nodiscard]] QRectF circuitBoundingRect() const;

    // --- Adaptive wire antialiasing ---
    //
    // Antialiased wire strokes cost ~5x the raster time of plain ones, and on a large clocked
    // circuit the simulation recolours wires across the whole viewport continuously -- each
    // repaint pass re-strokes every visible wire, pinning the GUI thread. Quality adapts with
    // the standard split used for binary quality knobs elsewhere (game-engine dynamic
    // resolution scaling degrades on the measured frame-time budget; browsers, GIS canvases
    // and EDA tools restore full quality when the activity causing the load stops):
    //
    //  1. Degrade: wire antialiasing turns off when the measured pass time stays over budget
    //     (debounced, so a one-off compositor stall or load spike never triggers).
    //  2. Restore on idle: antialiasing returns (plus one refinement repaint, free by
    //     definition on an idle view) once BOTH activity streams have gone quiet -- paint
    //     passes for a short window (an interaction gesture ended), and wire status flips
    //     for a longer window (clock-driven flips arrive in bursts at each clock edge, so
    //     the window must span inter-edge gaps -- seconds for slow educational clocks --
    //     or the restore fires inside a gap and quality oscillates with the clock).
    //     Neither stream alone suffices: pass cadence is bursty mid-storm, and flips stop
    //     entirely on combinational circuits whose simulation still runs.
    //  3. Restore on sustained deep headroom: a light workload that never goes idle (small
    //     region in view while the simulation runs) restores once passes stay under
    //     budget / worst-case-AA-ratio, which bounds the restored antialiased pass to within
    //     budget by construction.
    //
    // Restoration deliberately never keys on the degraded renderer merely being "fast enough":
    // with a binary knob that measured speed is a consequence of the decision itself and
    // oscillates quality at the pass rate. Only wires change quality -- elements, ports and
    // text keep the view's render hints.

    /// \c true while wires should stroke with antialiasing; Connection::paint() consults this.
    [[nodiscard]] bool wireAntialiasingEnabled() const;

    /// Feeds one measured view paint pass (GraphicsView::paintEvent times its base call).
    /// MinimapWidget's off-view scene renders never reach this, so they can't skew decisions.
    void recordWirePaintPass(qint64 elapsedNs);

    /// Marks wire activity for idle detection; Connection::setStatus() calls this on every
    /// real status change. Cheap (timestamp restart), safe at simulation flip rates.
    void noteWireActivity();

    /// Restores wire antialiasing and schedules the refinement repaint. Invoked by the idle
    /// timer and the sustained-headroom path; public so a pass-free quality reset is possible
    /// (and directly drivable from tests).
    void restoreWireAntialiasing();

    // --- Per-Scene Element Registry ---

    /// Returns the item registered under \a id, or nullptr if not found.
    [[nodiscard]] ItemWithId *itemById(int id) const;

    /// Returns true if an item with \a id is registered in this scene.
    [[nodiscard]] bool contains(int id) const;

    /// Returns the current highest ID in use by this scene.
    int lastId() const;

    /// Advances the scene's ID counter to at least \a newLastId.
    void setLastId(int newLastId);

    /// Returns the next available scene-local ID (does not assign it).
    int nextId();

    /**
     * \brief Reassigns the ID of \a item to \a newId without adding it to the scene.
     * \details Used by undo/redo commands (loadItems, SplitCommand, MorphCommand) to
     * restore an element's original ID before calling addItem(). The item must NOT
     * be in the scene registry yet when this is called.
     */
    void updateItemId(ItemWithId *item, int newId);

    /// Drops a stale registry entry by ID without dereferencing the item.
    /// Needed when Qt's parent-child cascade destroys an item: it removes
    /// the item from QGraphicsScene via the non-virtual base removeItem,
    /// bypassing our override and leaving the m_elementRegistry entry
    /// pointing at freed memory.
    void forgetItemId(int id);

    // --- Lifecycle ---

    /// Constructs a Scene and initialises the undo stack and simulation.
    explicit Scene(QObject *parent = nullptr);

    // --- View / Display Management ---

    /// Returns the GraphicsView currently displaying this scene.
    GraphicsView *view() const;
    /// Sets the GraphicsView that displays this scene to \a view.
    void setView(GraphicsView *view);

    /// Shows or hides gate elements. Delegates to VisibilityManager.
    void showGates(bool checked);

    /// Shows or hides connection wires. Delegates to VisibilityManager.
    void showWires(bool checked);

    /// Returns the visibility manager for this scene.
    VisibilityManager *visibilityManager() { return &m_visibilityManager; }

    // --- Element Access / Queries ---

    /// \reimp Counted by wholeSceneQueries().
    QList<QGraphicsItem *> items(Qt::SortOrder order = Qt::AscendingOrder) const;
    /// The number of whole-scene queries (items() with no region) so far. A test takes the difference across an action to
    /// pin how many items it visits per item it changes: a removal that walks the scene once per removed item grows it.
    qsizetype wholeSceneQueries() const { return m_wholeSceneQueries; }
    /// \reimp
    QList<QGraphicsItem *> items(QPointF pos, Qt::ItemSelectionMode mode = Qt::IntersectsItemShape, Qt::SortOrder order = Qt::AscendingOrder, const QTransform &deviceTransform = QTransform()) const;
    /// \reimp
    QList<QGraphicsItem *> items(const QRectF &rect, Qt::ItemSelectionMode mode = Qt::IntersectsItemShape, Qt::SortOrder order = Qt::AscendingOrder, const QTransform &deviceTransform = QTransform()) const;
    /**
     * \brief Returns the selected items, elements and wires, in id order.
     * \details Hides QGraphicsScene::selectedItems(), whose order follows the per-process hash seed and the items'
     * addresses, so that whatever acts on a selection (copy, delete, distribute, the first selected element) acts the
     * same in every run.
     */
    QList<QGraphicsItem *> selectedItems() const;
    /// Returns the selected graphic elements, in id order.
    const QList<Element *> selectedElements() const;
    /// Returns all graphic elements in the scene.
    const QVector<Element *> elements() const;
    /// Returns how many graphic elements the scene holds, as elements().size() would, without walking the items.
    qsizetype elementCount() const;
    /// Returns all graphic elements within \a rect.
    const QVector<Element *> elements(const QRectF &rect) const;
    /// Returns the path of the first local `.panda` file in \a mimeData's URL list (the file
    /// a file-manager drop would open), or an empty string if there is none.
    static QString droppedPandaFile(const QMimeData *mimeData);
    /// Returns all graphic elements without the topological sort — for hot
    /// paths (key triggers, mute) that don't care about evaluation order.
    const QVector<Element *> unsortedElements() const;
    /// Returns \a elements sorted in topological dependency order (inputs first).
    static QVector<Element *> sortByTopology(QVector<Element *> elements);
    /**
     * \brief Returns a map from wireless channel label to the Tx node's input port.
     * \details Scans \a elements for nodes in WirelessMode::Tx, keyed by label.
     * If two Tx nodes share the same label the one first by position (Y, then X) wins, as in the simulation.
     * Used by codegens to resolve Rx node signals without duplicating the wireless scan.
     */
    static QHash<QString, InputPort *> wirelessTxInputPorts(const QVector<Element *> &elements);

    /// A wireless node's channel as an edit would leave it: its label and its mode.
    struct WirelessEdit {
        const Element *node = nullptr;
        QString label;
        WirelessMode mode = WirelessMode::None;
    };

    /**
     * \brief Returns the label \a edits would give two Tx nodes of the scene, or an empty string when they would
     * give none.
     * \details A Tx node's label is its channel, and a channel has one Tx: SetPropertyCommand::apply() refuses, for
     * every writer, edits that leave an edited node a Tx sharing its label with another, edited or not, and MCP checks
     * a request with it before setting anything. Tx nodes that already share one (from a file or a paste) refuse no
     * edit of other nodes.
     */
    QString duplicateTxLabel(const QList<WirelessEdit> &edits) const;
    /**
     * \brief Returns, sorted, the labels the Tx nodes among \a items share with another Tx node of the scene.
     * \details A load or a paste brings its nodes as they are, so it can bring two Tx nodes on one channel: it goes
     * on, and reports each such channel (reportDuplicateTxLabels()).
     */
    QStringList duplicateTxLabels(const QList<QGraphicsItem *> &items) const;
    /// Returns the message naming \a labels as channels held by more than one Tx node, or an empty string for none.
    static QString duplicateTxLabelsMessage(const QStringList &labels);
    /// Shows in the status bar each channel the Tx nodes among \a items share with another Tx node of the scene.
    void reportDuplicateTxLabels(const QList<QGraphicsItem *> &items);
    /// Returns all visible (non-hidden) graphic elements in the scene.
    const QVector<Element *> visibleElements() const;

    /**
     * \brief Returns \c true if a wire from \a startPort to \a endPort is permitted.
     * \details Delegates to ConnectionManager::isConnectionAllowed().
     */
    static bool isConnectionAllowed(OutputPort *startPort, InputPort *endPort);

    /// Emits showStatusMessageRequested() so the bound chrome can surface \a message in the
    /// status bar (used to explain a rejected wire instead of dropping it silently).
    void showStatusMessage(const QString &message);

    // --- Connection Manager ---

    /// Returns the connection manager that handles wire creation, deletion, and hover feedback.
    ConnectionManager *connectionManager() { return &m_connectionManager; }

    // --- Clipboard Manager ---

    /// Returns the clipboard manager that handles copy, cut, paste and clone-drag.
    ClipboardManager *clipboardManager() { return &m_clipboardManager; }

    /// Turns on or off the drag picture's render: while on, drawBackground() paints neither the background nor the grid,
    /// so the picture holds the selection alone and not an opaque tile of the scene.
    void setDragPictureRendering(bool rendering) { m_dragPictureRendering = rendering; }

    // --- Property Shortcut Handler ---

    /// Returns the handler for keyboard shortcuts that cycle element properties.
    PropertyShortcutHandler *propertyShortcutHandler() { return &m_propertyShortcutHandler; }

    // --- Hit-testing ---

    /// Returns the topmost item at \a pos, prioritising ports over elements.
    QGraphicsItem *itemAt(QPointF pos) const;

    /// Returns the topmost port within itemsAt()'s hit area of \a pos, or nullptr.
    /// Bounding-box-based fast path for per-mouse-move consumers -- unlike itemAt(), never
    /// exact-shape-tests wires or elements (see the implementation comment).
    [[nodiscard]] Port *portAt(QPointF pos) const;

    /// Returns the last known mouse position in scene coordinates.
    [[nodiscard]] QPointF mousePos() const { return m_interaction.lastMousePos(); }

    /// Opens the element/selection context menu at \a screenPos (driven by SceneInteraction on right-click).
    void contextMenu(const QPoint screenPos);

    // --- Adding Items ---

    /// Deserializes and adds items from \a mimeData to the scene. If \a scenePos is set,
    /// the new element is placed there (used by the palette's double-click / search add so
    /// it lands in view); otherwise it keeps its default position (drop path).
    void addItem(QMimeData *mimeData, std::optional<QPointF> scenePos = std::nullopt);

    // --- Clipboard (Copy / Cut / Paste) ---

    /// Copies the selected items to the internal clipboard.
    void copyAction();
    /// Cuts the selected items to the internal clipboard.
    void cutAction();
    /// Pastes items from the internal clipboard into the scene.
    void pasteAction();
    /// Duplicates the selection in place (leaves the system clipboard untouched).
    void duplicateAction();

    // --- Element Operations (Rotate / Flip / Delete / Mute) ---

    /// Deletes the currently selected items.
    void deleteAction();
    /// Rotates selected elements 90 degrees clockwise.
    void rotateRight();
    /// Rotates selected elements 90 degrees counter-clockwise.
    void rotateLeft();
    /// Flips selected elements horizontally.
    void flipHorizontally();
    /// Flips selected elements vertically.
    void flipVertically();

    // --- Element Operations (Align / Distribute) ---

    /// Aligns selected elements' left edges to the leftmost selected edge. No-op below 2 elements.
    void alignLeft();
    /// Aligns selected elements' right edges to the rightmost selected edge. No-op below 2 elements.
    void alignRight();
    /// Aligns selected elements' top edges to the topmost selected edge. No-op below 2 elements.
    void alignTop();
    /// Aligns selected elements' bottom edges to the bottommost selected edge. No-op below 2 elements.
    void alignBottom();
    /// Aligns selected elements' horizontal (X) centers so they share one vertical line.
    /// No-op below 2 elements.
    void alignHorizontalCenter();
    /// Aligns selected elements' vertical (Y) centers so they share one horizontal line.
    /// No-op below 2 elements.
    void alignVerticalCenter();
    /// Redistributes selected elements with equal horizontal gaps between edges, keeping the
    /// leftmost and rightmost elements fixed as anchors. No-op below 3 elements.
    void distributeHorizontally();
    /// Redistributes selected elements with equal vertical gaps between edges, keeping the
    /// topmost and bottommost elements fixed as anchors. No-op below 3 elements.
    void distributeVertically();

    /// Mutes or unmutes the scene's audio elements according to \a mute, those added later too (AudioService).
    void mute(const bool mute = true);
    /// Selects all items in the scene.
    void selectAll();

    // --- Element Property Cycling ---

    /// Cycles selection forward to the next element.
    void nextElm();
    /// Cycles selection backward to the previous element.
    void prevElm();
    /// Advances the main property of selected elements to the next value.
    void nextMainPropShortcut();
    /// Retreats the main property of selected elements to the previous value.
    void prevMainPropShortcut();
    /// Advances the secondary property of selected elements to the next value.
    void nextSecndPropShortcut();
    /// Retreats the secondary property of selected elements to the previous value.
    void prevSecndPropShortcut();

    // --- Undo / Redo ---

    /// Returns the scene's undo stack.
    QUndoStack *undoStack();
    /// Returns the redo QAction bound to the undo stack.
    QAction *redoAction() const;
    /// Returns the undo QAction bound to the undo stack.
    QAction *undoAction() const;
    /// Pushes \a cmd onto the undo stack (immediately executes its redo()). A command dropped on the way leaves the scene
    /// as it was and is reported here, where the user acted, nothing thrown: every push the interface makes comes from
    /// a slot or an event handler Qt calls.
    void receiveCommand(QUndoCommand *cmd);
    /// Pushes \a cmd as receiveCommand() does, but throws what a dropped command kept, for a caller that fails as a
    /// whole: the MCP server, a sub-circuit tab's save into its parent.
    void pushCommand(QUndoCommand *cmd);
    /// Undoes the last command; throws what a command dropped kept (keepCommandFailure()).
    void undo();
    /// Redoes the next command; throws what a command dropped kept (keepCommandFailure()).
    void redo();
    /**
     * \brief Keeps \a failure, the reason a command gave itself up while the undo stack ran it.
     * \details A command's undo() and redo() run inside QUndoStack, which an exception cannot pass on macOS: the
     * command changes nothing, marks itself obsolete and keeps what it caught here; pushCommand(), undo() and redo()
     * throw it once the stack has returned, and receiveCommand() reports it.
     */
    void keepCommandFailure(std::exception_ptr failure);
    /// True once a command has been dropped in this scene: the drop's effect stays, so a missing record is expected.
    [[nodiscard]] bool historyDiverged() const { return m_historyDiverged; }
    /**
     * \brief Runs \a operation, a click or a trigger key that goes to \a elements, and records what it changed.
     * \details The elements whose saved state the operation changed get one UpdateCommand, so the operation can be
     * undone and the circuit shows it was modified; a change nothing saves (a button held down) is not recorded. The
     * elements keep the selection the operation left them with.
     */
    void recordOperation(const QList<Element *> &elements, const std::function<void()> &operation);

    // --- Simulation ---

    /// Returns the simulation engine associated with this scene.
    Simulation *simulation();
    /// Marks the simulation mapping as stale so it is rebuilt on the next tick.
    void setCircuitUpdateRequired();
    /// Refreshes visuals and marks the scene dirty without rebuilding the simulation
    /// graph, for property-only edits (label, color, delay, ...) that don't add,
    /// remove, or reconnect elements.
    void setPropertyUpdateRequired();

    /// \reimp SimulationHost
    QList<QGraphicsItem *> simulationItems() const override { return items(); }
    /// \reimp SimulationHost
    void setMuted(const bool muted) override { mute(muted); }
    /// \reimp SimulationHost Plays or stops \a elements (AudioService::sync()).
    void playbackChanged(const QList<Element *> &elements) override;

    // --- Context Directory ---

    /// Returns the directory of the .panda file associated with this scene.
    QString contextDir() const override { return m_contextDir; }
    /// Sets the directory of the .panda file associated with this scene.
    void setContextDir(const QString &dir) { m_contextDir = dir; }

    // --- Element changes ---

    /// Tells the scene's listeners that \a what changed in the element whose id is \a id (elementChanged()); a
    /// parameter changed reaches the element's voice too (AudioService::sync()).
    void reportElementChange(int id, ElementChanges what) override;

    // --- IC Registry ---

    /// Returns the IC definition registry for this scene.
    ICRegistry *icRegistry() { return &m_icRegistry; }

    /// Creates a deserialization context with the scene's contextDir and blob registry.
    /// \a purpose has no default -- every caller must state whether this deserializes a
    /// genuine .panda file or an in-session snapshot; see SerializationPurpose.
    SerializationContext deserializationContext(QHash<quint64, Port *> &portMap, const QVersionNumber &version, SerializationPurpose purpose);

    // --- Autosave ---

    /// Schedules an autosave of the current circuit state.
    void setAutosaveRequired();

    /// An element was moved, turned or flipped: the circuit's bounds change, so the cached bounds are stale, and an
    /// autosave is due. Commands that only reposition elements call this rather than setAutosaveRequired() alone.
    void setPlacementChanged();

    // --- Theme ---

    /// Propagates the current theme to all elements and connections.
    void updateTheme();

    // --- Retranslation ---

    /// Updates undo/redo action text to reflect the current UI language.
    void retranslateUi();

    // --- Event Filter ---

    /// \reimp
    bool eventFilter(QObject *watched, QEvent *event) override;

signals:
    // --- Signals ---

    /// Emitted whenever the circuit changes (element added/removed/moved).
    void circuitHasChanged();

    /// Emitted as an element in the scene reports a change: \a what changed in the element whose id is \a id.
    void elementChanged(int id, ElementChanges what);

    /**
     * \brief Emitted when a context menu should appear.
     * \param screenPos    Screen coordinates of the right-click.
     * \param itemAtMouse  Item under the mouse pointer (may be nullptr).
     */
    void contextMenuPos(QPoint screenPos, QGraphicsItem *itemAtMouse);

    /**
     * \brief Emitted after a TruthTable element's output bit is toggled (redo or undo).
     * \param element The TruthTable element that changed.
     */
    void truthTableElementChanged(Element *element);

    /// Emitted when an IC element is double-clicked to request opening its sub-circuit.
    void icOpenRequested(int elementId, const QString &blobName, const QString &filePath);

    /// Emitted when a .panda file is dropped onto the canvas from the file manager.
    void fileDropRequested(const QString &filePath);

    /// Requests that \a message be shown transiently in the status bar (e.g. why a wire
    /// was rejected). Routed to the status bar by SceneUiBinder.
    void showStatusMessageRequested(const QString &message);

    // --- IC hover-preview lifecycle (the scene's hover tracking, trackHover(); see SceneUiBinder) ---

    /// Emitted when the pointer comes over \a ic's body, at \a screenPos.
    void icPreviewRequested(IC *ic, const QPoint &screenPos);
    /// Emitted when the pointer moves over \a ic's body, at \a screenPos.
    void icPreviewMoved(IC *ic, const QPoint &screenPos);
    /// Emitted when the pointer leaves an IC, or comes over one of its ports.
    void icPreviewHideRequested();
    /// Emitted when \a ic is double-clicked, before its sub-circuit opens.
    void icPreviewCancelRequested(IC *ic);

    /// Emitted when a TruthTable element is double-clicked to request opening its editor.
    void openTruthTableRequested();

protected:
    // --- Qt event overrides ---

    /// \reimp
    void dragEnterEvent(QGraphicsSceneDragDropEvent *event) override;
    /// \reimp
    void dragMoveEvent(QGraphicsSceneDragDropEvent *event) override;
    /// \reimp
    void dragLeaveEvent(QGraphicsSceneDragDropEvent *event) override;
    /// \reimp
    void dropEvent(QGraphicsSceneDragDropEvent *event) override;
    /// \reimp
    void keyPressEvent(QKeyEvent *event) override;
    /// \reimp
    void keyReleaseEvent(QKeyEvent *event) override;
    /// \reimp
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;
    /// \reimp
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    /// \reimp
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    /// \reimp
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    /// \reimp
    void helpEvent(QGraphicsSceneHelpEvent *event) override;
    /// \reimp Tracks the hover over an IC (trackHover()) on a hover event sent to the scene and on the pointer
    /// leaving the view, as Qt's hover dispatch does.
    bool event(QEvent *event) override;

private:
    // --- Helpers ---

    /// If \a event is a plain/Shift arrow key and something is selected, moves the selection by
    /// one grid step (Shift = a larger step) as a single undoable command and returns true.
    bool nudgeSelection(QKeyEvent *event);
    /// Returns the element \a item belongs to, \a item itself or the element of a port or label: null for none.
    [[nodiscard]] static Element *elementOf(QGraphicsItem *item);
    /// Returns whether \a element is locked, so takes no operation from the mouse or its trigger key.
    [[nodiscard]] static bool isLocked(const Element &element);
    /**
     * \brief Operates the element that took the press \a event, which Qt has dispatched, as one undoable change.
     * \details Records the element holding the mouse as the one that last held it; a left press of it, unless it is
     * locked, runs the operation its presenter's activationAt() picks for the point.
     */
    void operatePress(const QGraphicsSceneMouseEvent *event);
    /// Runs \a operation of every unlocked element whose trigger key \a event is, as one undoable change.
    void operateTriggered(const QKeyEvent *event, Operation operation);
    /// Acts on a double-click that Qt gave \a element as one: an IC opens its sub-circuit, a truth table its editor,
    /// any other element with a label edits it.
    void doubleClicked(Element &element);
    /**
     * \brief Follows the pointer at \a scenePos (\a screenPos on the screen, over \a widget, the view's viewport,
     * if any) over the ICs, as Qt dispatched hover events to them: the topmost IC under it is hovered.
     * \details A new IC hovered hides the last one's preview and asks for its own, then follows the move; over a
     * port the preview hides instead. Called where Qt dispatches hover: a move or a press while nothing holds the
     * mouse and no button is down, a release of the last button held by an item, and a hover event sent to the scene.
     */
    void trackHover(const QPointF &scenePos, const QPoint &screenPos, QWidget *widget);
    /// Returns the items whose shapes reach within 4 units of \a pos, topmost first.
    QList<QGraphicsItem *> itemsAt(const QPointF pos) const;
    const QVector<Connection *> connections() const;
    void checkUpdateRequest();
    void updateUndoText(const QString &text);
    void updateRedoText(const QString &text);
    /// Sets the Undo and Redo actions from the stack: Qt emits no signal for a step it gives up, so after each step.
    void syncHistoryActions();
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void rotate(const int angle);
    void setDots(const QPen &dots);

    /// Registers \a item's current ID in the scene registry, as an item of \a kind. Called by addItem().
    void registerItem(ItemWithId *item, SceneItemRegistry::ItemKind kind);
    /// Removes \a item's ID from the scene registry. Called by removeItem().
    void unregisterItem(ItemWithId *item);
    /// Puts \a item, of \a kind, at its place in the stacking order, which is id order among the items of its kind (each
    /// kind has its own z value): below the item of its kind with the next larger \a id, if there is one. Called by
    /// addItem(); an item given a new id is the largest and stays on top.
    void restack(QGraphicsItem *item, int id, SceneItemRegistry::ItemKind kind);
    /// Returns the scene's elements in the order items() gives them, bottom first: the walk of every item that
    /// unsortedElements() spares while each element has its id on file.
    QVector<Element *> elementsByStacking() const;

    // --- Members ---

    // View
    GraphicsView *m_view = nullptr;

    // Undo/redo
    /// Throws what a dropped command kept, if one did.
    void throwCommandFailure();
    QUndoStack m_undoStack;
    std::exception_ptr m_commandFailure; ///< What a command the stack dropped kept, until it is thrown.
    bool m_historyDiverged = false;      ///< A command was dropped: its effect stays on the scene, so records may not match.
    QAction *m_redoAction;
    QAction *m_undoAction;

    // Simulation
    Simulation m_simulation;

    // Per-scene element registry (delegated to SceneItemRegistry)
    SceneItemRegistry m_itemRegistry;

    // Rendering
    QPen m_dots;

    /// The element that held the mouse after the last press, null after a press nothing took or once it leaves the
    /// scene, as Qt's: Qt gives a double-click on another element to it as a press.
    QPointer<Element> m_lastHolder;
    /// The IC the pointer is over, as Qt's hover items held it; forgotten without a hide when it leaves the scene.
    QPointer<IC> m_hoveredIC;

    // Mouse-move re-entrancy guard. Stays on Scene (not SceneInteraction) because it
    // must wrap the base QGraphicsScene::mouseMoveEvent call, where the re-entrancy
    // (ensureVisible → replayLastMouseEvent → mouseMoveEvent) actually originates.
    bool m_handlingMouseMove = false;

    // Context directory (directory of the .panda file owning this scene)
    QString m_contextDir;

    // IC definition registry (caches definitions, manages file watching)
    ICRegistry m_icRegistry = ICRegistry(this);

    // Autosave
    bool m_autosaveRequired = false;

    // Connection editing (delegated to ConnectionManager)
    ConnectionManager m_connectionManager = ConnectionManager(this);

    // Clipboard operations (delegated to ClipboardManager)
    ClipboardManager m_clipboardManager = ClipboardManager(this);

    // Property shortcut dispatch (delegated to PropertyShortcutHandler)
    PropertyShortcutHandler m_propertyShortcutHandler = PropertyShortcutHandler(this);

    // Visibility control (delegated to VisibilityManager)
    VisibilityManager m_visibilityManager = VisibilityManager(this);

    // Set by setPropertyUpdateRequired() whenever a structural edit may have left some
    // item's visibility out of sync with the current show-wires/show-gates toggles;
    // reapplied lazily in drawBackground() (see its comment) rather than eagerly.
    bool m_visibilityDirty = false;

    // Set by setDragPictureRendering() around a drag picture's render, which draws items alone (see drawBackground()).
    bool m_dragPictureRendering = false;

    // Backing cache for cachedCircuitBoundingRect(); mutable since the accessor is const.
    // Set dirty by setPropertyUpdateRequired(), the same chokepoint every structural/
    // positional edit already funnels through.
    mutable QRectF m_cachedCircuitBoundingRect;
    mutable bool m_circuitBoundingRectDirty = true;
    mutable qsizetype m_wholeSceneQueries = 0;

    // Adaptive wire antialiasing (see the public accessors' comment): consecutive-pass
    // counters for the debounced degrade and the sustained-headroom restore; the idle
    // timer's timeout re-checks m_wireActivityTimer (deadline pattern) and either
    // restores or re-arms for the remaining window, so per-flip timer restarts are
    // never needed.
    bool m_wireAntialiasing = true;
    int m_wireAaSlowPasses = 0;
    int m_wireAaHeadroomPasses = 0;
    QTimer m_wireAaIdleTimer;
    QElapsedTimer m_wireFlipTimer;
    QElapsedTimer m_wirePassTimer;

    /// Idle-timer target: restores if the activity window truly elapsed, else re-arms.
    void checkWireIdleRestore();

    // Drag-and-drop payload decoding (delegated to SceneDropHandler)
    SceneDropHandler m_dropHandler = SceneDropHandler(this);

    /// The current in-process drag's picture, where the drop will put what it shows (see DragPreview); null while no
    /// such drag is over the scene.
    QGraphicsPixmapItem *m_dragGhost = nullptr;
    /// The picture the ghost shows, and where the drop puts it: the palette's, or an IC's, which the scene builds.
    DragPreview::Picture m_dragGhostPicture;
    /// Set when the drag's picture is refused, so that the drag's moves do not ask for it again.
    bool m_dragGhostRefused = false;

    /// Shows the current drag's picture where a drop at \a scenePos would put it, creating it on the drag's first
    /// event over the scene; a drag from another process has none.
    void showDragGhost(QPointF scenePos, const QMimeData *mimeData);
    /// Removes the drag's picture, when the drag leaves the scene or drops.
    void hideDragGhost();

    // On-canvas inline label rename/edit (delegated to InlineLabelEditor)
    InlineLabelEditor m_inlineLabelEditor = InlineLabelEditor(this);

    // Mouse-driven editing gestures + rubber-band selection (delegated to SceneInteraction)
    SceneInteraction m_interaction{this};
};
