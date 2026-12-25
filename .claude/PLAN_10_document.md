# Plan 10: the document

On `master`, `Scene`, a `QGraphicsScene`, holds the document (items, ICs, simulation, undo, autosave), the editing
session (selection, hover, view toggles, routing) and the interaction; ports, wires and labels are graphics items; click
selection lives partly in Qt's own item handlers. This plan splits the code into six layers enforced by build
targets; makes ports, wires and labels plain objects drawn and hit-tested by layers over spatial grids; gives the model
neutral events, neutral queries and plan 3's change funnel (P3.11) with a document listener; and splits `Scene` into a
document and an editing session. Plan 11 then moves the interaction into a controller, and plan 12 adds the new view
and the CPU backend and deletes the old view and scene, after which the element is a plain class. Nothing here changes
what is drawn, and plan 1's goldens pin it.

This plan, plan 11 and plan 12 were one plan, the editor's (plan 9 before the stack's split by concern, the rules' §5);
this file keeps its §1 and §2.1 to §2.9, and its §2.10 to §2.14 are plans 11 and 12.

- **Depends on:** plans 1 to 9, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since the
  plans run one at a time, in their order (the plans' rules, §1): plans 3 and 4 (one element class with its descriptors,
  the presenters, the appearance key, the element painter, the outline and decorations, and the include check of the
  model's direction, which this plan extends to six layers); plan 7 (the core, with its suspend count in the model,
  which the document takes); plan 8 (exporters on the netlist builder, which no longer include the scene, and the IC as
  one element class with no internal elements); plan 5 (the IC preview cache, whose renderer moves to the application
  here, the IC registry's file cache and the definitions in the document's registry); plan 1 (the pointer,
  wire-geometry, stacking and view goldens; the probe that times a load and its first frames; the memory probe, where
  ports, wires and labels as plain objects show); plan 2's fixes this plan keeps (the wheel zoom that keeps the point
  under the cursor, the hit test that answers the topmost item, MCP's empty-scene error, the circuit's bounds without
  the rubber band, and following a move, a rotation and a flip with their undo, the selection in id order, the snapping
  rule with its exact undo, a rotation's undo restoring the very angle, a save that wrote nothing reported, the restored
  stacking place, a wire attached or detached refreshing only itself, a connected
  input that stays on its wire; and its §2.13 to §2.18: a paste that reads everything before its macro opens, no move
  walking every port, commands deduplicating in linear time, snapping and rendering past `int`'s range computed in
  floating point, a port's wires attached and detached in time linear in its fan-out).
- **Lands before:** plan 11, whose controller takes the interaction on this plan's neutral events, document and
  session; then plan 12; then the model-cost round, which works on the new model.
- **Branch and ledger:** `10-document`, from `09-temporal-mode` once plan 9 has landed, in slices (the plans' rules,
  §1 and §3). `LEDGER_10_document.md` has a row for every step, check and open question below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing". This
  file states plan 10's own, which plans 11 and 12 share: every behaviour Qt carries for items today is implemented in
  the editor before the flag or base class that carries it goes; a replacement runs beside what it replaces until plan
  1's goldens pass on both; a layer rule is enforced from the landing where its layer's code is clean. Its decisions
  are numbered P10.D1 on.

## 1. Where `master` stands

### 1.1 `Scene` and its items

`GraphicElement` is a `QGraphicsObject` and an `ItemWithId`; `Port` is a `QGraphicsPathItem`; `Connection` is a
`QGraphicsPathItem` and an `ItemWithId`; a label is a child text item of its element; a wire's status sets its pen.
`Scene` (a `QGraphicsScene`, the simulation's `SimulationHost`, which plan 7 deletes, and a `ContextDirProvider`) is
1,386 + 553 lines, with collaborators on the session side (`SceneInteraction`, `ConnectionManager`, `ClipboardManager`,
`PropertyShortcutHandler`, `VisibilityManager`, `SceneDropHandler`, `InlineLabelEditor`, `PortHoverLabel`) and on the
document side (`ICRegistry`, `Simulation`, the undo stack, the item registry, the context directory, autosave). In the
C++ sources of `App`, `MCP` and `Tests`, `Scene` occurs as a word
1,373 times in 216 files and `GraphicElement` 1,489 times in 241, so splitting `Scene` is a choice per caller between
document and session, not a rename. `Commands.cpp` calls `simulation()` 16 times, `setCircuitUpdateRequired` 16,
`addItem` and `addItems` 14 (9 and 5), `icRegistry` 10, `itemById` 10, `updateItemId` 9, `removeItem` 8, `setAutosaveRequired` 5,
`deserializationContext` 4, `setPropertyUpdateRequired` 3, `truthTableElementChanged` 1, and `setSelected` six times
(the selection after undo and redo). `Scene` emits 11 signals on `master` (12 on the branch this plan starts from, taken again there): `circuitHasChanged` and `truthTableElementChanged`
belong to the document; `contextMenuPos`, `icOpenRequested`, `fileDropRequested`, `showStatusMessageRequested`, the
four IC-preview signals and `openTruthTableRequested` to the session or the controller. `QGraphicsScene`'s
`selectionChanged` feeds the property editor and the scene-to-interface binder.

### 1.2 Behaviours the new model reproduces exactly

- **Stacking:** elements at equal z, so insertion order, and an element restored by undo goes back to its place among
  the elements, before the first with a larger id, as a wire among the wires (plan 2's P2.43, `Scene::addItem()` for
  a preassigned id, the registry finding the next id of a kind in logarithmic time). An element's ports and label are
  its child items, drawn just after its body, so a later element that overlaps it hides them. Wires sit at z −1 under
  every element, the wire being routed included; the rubber band, added before any element, draws over the wires and
  under every element; the port hover chips draw on top (z 1,000), as does the inline label editor.
- **Hit testing** (`Scene::itemAt`): the items under the point plus those in a small rectangle around it; ports first,
  then elements, then any other custom item (wires), each in the order `items()` returns them (ascending, which plan 2
  fixes to answer the topmost).
- **Grid snap** (plan 2's P2.42, P2.D12): setting a position is exact, so a load, a deserialization, an undo and a
  redo put an element where it was, off the grid included; every edit that decides a place snaps through
  `GraphicElement::snapToGrid()` (8 px, rounded in floating point): the drag, the nudge, align and distribute, the
  rotate's redo, the flip, the palette and clone drops, the add without a drag, paste and duplicate, the split's node,
  and MCP's `create_element`, `move_element` and `instantiate_ic`. A load keeps a file's positions until plan 5 snaps
  on load (its P5.12).
- **Click selection and drag live in three places.** Qt's default item handlers carry the plain selection: the scene's
  interaction declines element clicks, so `QGraphicsScene` reaches the element; a press on an unselected item selects it
  alone, a release without movement selects the item alone, and an empty click clears. The drag is `SceneInteraction`'s
  (elements are not `ItemIsMovable` since P2.42): each selected element goes to its place at the press plus the
  pointer's travel, snapped, and the release pushes one move command. `Scene::eventFilter` turns Shift into Ctrl, and
  swallows a Ctrl press on an element or wire to select it and start the clone drag, so a Ctrl press drags a clone, and
  Shift-click toggles through `SceneInteraction`. The `sceneEvent` overrides of `GraphicElement` and `Connection`
  swallow every Ctrl press and release, so Qt's handlers never see one and cannot undo the toggle.
- **Routing:** `ConnectionManager::startFromOutput` and `startFromInput` add a half-connected `Connection` to the scene
  while the user drags, which the model, the simulation and autosave then see.

### 1.3 Where the intended layers are crossed

`ItemWithId` reaches `SceneItemRegistry`; `ICLoader` reaches `Scene` (for `ICRegistry`'s bytes) and
`Application::migrationEnabled`; `Connection` reaches `Scene` (antialiasing) and `Application::renderingEnabled`; both
code generators reach `Scene` (`wirelessTxInputPorts`, `sortByTopology`) and walk each IC's internal elements;
`GraphicElement`, `Port`, `ElementAppearance`, `Connection`, `Node`, `Text` and the six memory-element headers reach
`ThemeManager` (which reads `Application` and `Settings`; on the branch, plan 4's presentation files `ElementPainter`,
`ElementPictures` and `PicturePresenters` read the current theme from it too, and §2.3's split is a move of that accessor
out of `ThemeManager`, based on plan 4's `ThemeAttributes`); `ICRenderer` reaches `ICPreviewPopup`, a widget, and
`App/Element` holds widgets (`ElementLabel`, `ICPreviewPopup`); `ICRegistry` reaches `Scene`, `Commands`, `Simulation`,
`SimulationBlocker` and `Application::guardedSlot`; `SimulationBlocker` is used in `Commands` (16 times),
`ClipboardManager` and `ConnectionManager`; the view is reached from `SceneInteraction`, `ConnectionManager` and
`ClipboardManager` (the drag image through `QGraphicsScene::render` and the view's transform); `RecentFiles` (in
`App/IO`) reaches `Settings`; `ArduinoCodeGen` reaches `Simulation`'s settle bound; BeWavedDolphin's waveform simulator
drives the simulation and each element's simulation-state hooks; `Simulation` reaches `Application::guardedSlot` and
`interactiveMode` (widgets) and `QGuiApplication::primaryScreen`, and includes an
unused `<QGraphicsView>`; `Serialization.cpp` includes an unused `<QApplication>`; `App/Core` mixes `Application`,
`ThemeManager`, `UpdateChecker`, `Settings` and `ExerciseTourResources` with model utilities. The source root is a
global include directory, `wiredpanda_lib` links every Qt module, one precompiled header (`pch.h`, written by
`Scripts/update_pch.py`, with `QGraphicsView`, multimedia, network and printing headers) serves the library, the
application and the tests, and the module-qualified form (`#include <QtWidgets/QGraphicsItem>`) appears 15 times, in
five `*UI.cpp` files: a split into targets alone would reject nothing.

The plans before this one remove several of these crossings before it starts. Plan 2 has the scene record an input
operation as one command, so no input element includes the scene or the commands (its P2.14); plan 4's presenters draw
in the theme they are handed, and the IC renderer's body moves into the IC's footprint presenter; plan 5's file cache
ends the loader's reach into `Scene`; plan 7 deletes `Simulation`, `SimulationHost` and `SimulationBlocker`, the
commands, the clipboard, the wire routing and the IC registry holding the model's suspend count instead, and
BeWavedDolphin sweeps through the runner instead of each element's hooks; plan 8's exporters read the netlist builder,
so neither code generator reaches `Scene`, walks an IC's internal elements or reads the old engine's settle bound. The
rest are this plan's (§2.3).

### 1.4 The view and its painting

`GraphicsView` zooms on a ladder of 1.25^n for n from −9 to +7, with the wheel and the keyboard; plan 2 makes the wheel
keep the point under the cursor. It pans with the middle button and with Space, fits the selection when there is one and otherwise the circuit,
snapped down to a step (it reads the selection through `scene()->selectedItems()`, which P10.13's item flags off empties,
so zoom-to-selection reads the session's selection before P10.13), and keeps the old view's `CacheBackground` (set in
`App/Scene/GraphicsView.cpp` and `Workspace.cpp`), which plan 12 drops by name (its §2.1) with the reason; and sizes
its scroll ranges as `resizeScene` computes them. Wire antialiasing is adaptive: it turns off while a
paint pass is over its 50 ms budget and comes back when the canvas has been idle (300 ms after a pass, 3 s after a
flip); each wire reports activity to the scene and asks it whether to antialias. Elements use Qt's device-coordinate
cache: a per-element pixmap of its bounds, used by `scene->render()` too (exports, the minimap, goldens), rendered at
the sub-pixel phase of the paint that fills it and reused at a later phase after a pure translation (up to half a
pixel off); any transform that is not a scale or a quarter turn re-renders it on every paint.

## 2. What plan 10 builds

### 2.1 Six layers as build targets

```
 App: MainWindow, palette, property editor, minimap, dialogs, SimulationRunner, AudioService, MCP
        │ zoomIn, zoomToFit, centerOn, mapToScene, ...  (the names GraphicsView had)
        ▼
 Canvas: CanvasView : QAbstractScrollArea ── viewport = backend host widget; input → neutral events
        │ PointerEvent / KeyEvent / DropEvent (scene coordinates)        │ draws through
        ▼                                                               ▼
 Editor: CanvasController + EditorSession ── Commands ──► Model    Render: RenderBackend (Cpu | Gpu)
        │                                                  │          ▲ overlay state, listener
        └──────────── reads ──────────────► Presentation ◄─┴── DocumentListener
```

| Target | Contents | May depend on |
|---|---|---|
| model | `Document`, `Element`, type descriptors, `Parameters`, `Port`, `Connection`, registries, `ICRegistry`, commands, serializers, code generators, indices, the simulation core and its suspend count; declares `BodyMeasure` | QtCore, QtGui, the Sentry helpers (the document's command push leaves a breadcrumb, as `Scene::receiveCommand` does) |
| presentation | presenters (implementing `BodyMeasure`), assets, label layout, styles, the theme's attributes, the sprite key and cache | model, QtSvg |
| editor | `EditorSession`, `CanvasController`, neutral events, clipboard, shortcuts, routing | model, presentation |
| render | `RenderBackend`, the CPU backend, the wire, port and label painters, the label index (the element painter stays in presentation, with the `BodyPainter` it installs: plan 4, P4.3) | model, presentation, editor (overlay state) |
| canvas | `CanvasView`, the inline editor widget, cursors | editor, render, QtWidgets |
| app | widgets, `ThemeManager`, `SimulationRunner`, `AudioService`, MCP, BeWavedDolphin | everything, QtMultimedia |

Plan 14 adds `render_gpu` between render and canvas; a target with no sources cannot exist, so it comes with its code.
A CMake function creates each layer as an `OBJECT` library depending on the layers below it (every Qt library until the
module rules narrow them), which `wiredpanda_lib` links publicly (archiving the objects and passing usage
requirements; whole-archive unchanged). Files move only where a move adds value; the targets carry the layering. On the
branch the placement was: model = `App/Core` but the theme, `App/Element` but the appearance, the IC renderer and the
label metrics, `App/IO`, `App/Simulation`, `App/CodeGen`, `App/Wiring`, the version header, and from `App/Scene` the
commands, `ICRegistry`, the listener and notifier, the item registry and the indices; presentation = the theme and
those three; editor = `Scene` with its interaction, connection, clipboard, shortcut, drop, inline-label, port-hover,
input-event and visibility code; render = the layer items and their bounds; canvas = the view; the workspace stays in
the application.

### 2.2 The include check and the precompiled headers

Each target has a layer rule (no header of a later layer) and a module rule (only its Qt modules). The layer rule is a
CMake script (the build must not require Python) run as a custom command before each layer compiles, with a generated
configuration under `build/IncludeCheck/`: owners from the per-target source lists, every `App/` file owned but
`Main.cpp`; Qt module headers located through each Qt target's `INTERFACE_INCLUDE_DIRECTORIES`, so a bare
`<QGraphicsItem>` is placed as surely as `<QtWidgets/QGraphicsItem>`; each layer's precompiled header held to its
modules. It extends plan 3's check, which already keeps presentation out of the model, and plan 7's, which keeps the
runner out of it. A CTest entry runs the check with `cmake -P` on a generated tree with a lower and an upper target
(twelve cases; plan 3's `cmake/CheckModelIncludes.cmake` and `TestModelIncludeCheck`, fourteen cases with include chains
  through unlisted files, are extended, and plan 3 has done the CTest entry and the `.gitignore` exception); a break check per rule: including `Scene.h` from a painter, or `MainWindow.h` from the theme, fails
naming the file and its owner. `Scripts/update_pch.py`, which writes `pch.h` today, writes each layer's precompiled
header and the application's (on the branch the application's had fallen 48 headers behind, and 13 headers only
layers include). The translatable-strings target takes the layers as sources (Qt 6.9's `update_translations` collects
every non-utility target, object libraries included). The repository's `.gitignore` ignores `*.cmake` except under
`cmake/`, so the check lives there, and its test files are excepted too. Each rule is enforced from the landing where
its layer's code is clean. On the branch a ledger row claimed no model file included the theme or presentation while
two wiring files did: layering described and not built was not kept.

### 2.3 The untangling

The crossings of §1.3 that the plans before this one leave go, each a commit of its own, the list taken again on
the branch this step starts from (every "taken again" count is taken there, not on `master`): the serializer writes and reads the element's file tag, type names keyed on tags;
`ItemWithId` holds an item-registry interface that the document's registry implements; file migration becomes a model
setting, off by default and turned on by `main()`, so batch exports migrate as before; the theme splits into a core
`Theme`, its attributes (colours, pens) and the current theme (effective light or dark, its attributes,
`themeChanged()`), while `ThemeManager` keeps the setting, the system scheme, palettes and the style sheet, and
`main()` and the test runner apply the saved theme up front; `RecentFiles` and `ElementLabel` move to the application
with their translation contexts unchanged; the preview's rendering, which `ICRenderer` keeps once plan 4 has moved the
body into the IC's footprint presenter, moves to plan 5's preview cache in the application with the popup's size
limits; `App/Core` keeps model utilities, the theme and the Sentry helpers, while `ThemeManager`, `UpdateChecker`, the
install-relative paths, the exercise and tour resources, `Settings` and `Application` move to the application; the
unused includes go. The IC registry's guarded slot is installed by the application, and the workspace's reads of
`Settings` (autosaves, the minimap's geometry) and of the install-relative paths stay in the application. Plan 3 has
turned the casts of elements to their subclasses into type checks; the pointers to elements that a `QObject` let
callers hold become ids in plan 12 (its §2.4).

### 2.4 Orientation and the circuit's bounds

- **Orientation** is one explicit item transform (turn about the pivot, then flip about the centre), not Qt's rotation
  and transform origin (`ElementOrientation` calls `QGraphicsItem::setRotation` on `master`), so the element's branch
  for `ItemRotationHasChanged`, which nothing sends then, goes. An element re-routes its wires on its own
  `ItemPositionHasChanged` and `ItemTransformHasChanged`, through `ItemSendsGeometryChanges` (plan 2's P2.58), so a
  plain move keeps re-routing them once ports are not child items. Nothing sets `ItemSendsScenePositionChanges`: Qt
  walks every item with that flag on each move of any item with children, which made moving k elements cost k times
  the scene's port count while ports carried it (`TestScene::testNoItemMakesEveryMoveWalkTheScene`).
- **Bounds** are plan 2's `Scene::circuitBoundingRect()` (P2.33, P2.48), kept and moved into the document's registry and
  spatial indices, with every reader as plan 2 left it: the union of elements (with what they draw) and wires; overlays do not count; an
  empty circuit has empty bounds; `setSceneRect(QRectF())` unsets the rect so it grows with the items; a wire being
  routed counts through its attached port; a load leaves the scene rect that `resizeScene` gives, for an empty file
  too. Every reader of Qt's bounds moves to them: the minimap, the exporters, the image and PDF exports, and MCP's image
  export, whose empty-scene error plan 2 makes reachable.

### 2.5 Ports, wires and labels as plain objects

Drawn and hit-tested by one layer item each, over spatial grids (P10.D4), with ports and labels drawn above every element
(P10.D6), which matches the hit test, already ranking ports over bodies; the change shows only where elements overlap.
A port's `pos()`, `scenePos()` and `transform()` and a wire's `path()` keep their meanings out of the item tree, since
plan 1's dumps read them; plan 12's cut keeps them again when ports and wires become plain classes (its P12.12).

- **Ports:** a port layer (z 0.5) over a point grid with a clamped edge cell, the theme's port style read when drawn.
  Removing the port's item type makes every check of it fail to compile, so none survives unnoticed. Callers that
  relied on `itemAt()` returning a port ask `portAt()` first (press, double-click, Ctrl-click, the pointer test
  harness). A port has no tooltip (the help event never showed one); it is drawn and hit only while it and its element
  are visible (show-gates hid the gate, and Qt hid the child ports with it); a press reaches a port one unit further,
  as hover does; with two ports within reach, the one drawn on top answers; setting a port's default leaves a connected
  input on its wire.
- **Wires:** the curve as a value (`WireCurve`), a curve grid whose hit shape uses the status pen's width, a wire layer
  at z −1 with the adaptive antialiasing, the theme's pens built once; the registry holds id-ordered maps of elements
  and wires, saved in that order; the selection API (`selection()`, `setSelected`, `clearSelection`, `selectInArea`) and
  a selection batch that emits `selectionChanged` once per operation; a file tag replacing the item type; the
  interaction code delivering press, move, release, double-click and hover to a wire as Qt would, the topmost wire being
  the highest id. The rendering-enabled flag goes: a curve is computed when asked.
- **Labels** are data of their element, drawn by a label layer (z 0.6, above ports): whether shown, the box from the
  label metrics, and the label's scene transform (anchor, its own turn, 90° for the IC, and a counter-orientation that
  keeps a rotating element's label upright). Plan 4 hands over the box as the label's child item lays it out (its
  P4.D5); the layer, which draws the text itself, measures it by this metric instead, as plan 4's §2.1 had it: the
  box is, per line, the sum of the advances by `ceil(QFontMetricsF::height())`; text with a combining mark is measured
  laid out, since HarfBuzz inserts a dotted circle (U+25CC) for a broken syllable; the drawn area pads half a line
  height above and below and a quarter on each side; Text's bounds take the label's box. `QStaticText` is not used,
  since it would change pixel goldens. In Qt 6 `QString::toUcs4()` returns `QList<uint>`.

Defects the branch made in these layers and fixed, each a test here (§3 has more):

- **A wire spanning too many grid cells** belongs in the overflow list whatever its curve does; the check comes before
  sampling (a wire 7 × 10^7 units long took 6.4 s and 323 MB in a debug build), and a sample's repeated cells are
  deduplicated once the list passes a few times the limit.
- **Layer bounds far from the origin:** each layer reports a square about the origin, 2^24 to a side, so the scene
  index holds it once however the scene rect changes; an item beyond it was not drawn, so the square doubles until it
  holds the item, telling Qt before the change, and an empty rectangle (a label with no text) is no area to repaint.
- **A hidden wire kept the mouse:** Qt ungrabs an item hidden while it holds the mouse; a plain wire holding it is
  forgotten the same way, as is one that left the scene, and the scene compares the stored address before reading the
  wire, since an undo restores a deleted wire's id.
- **Two crossing wires:** a double-click where they cross splits the upper one (the layer once answered the other).
- **A wire that joins a grid** is found by the grid's next query: its query stamps are cleared when it joins.

### 2.6 Neutral events and queries

- **Events:** `PointerEvent {scenePos, screenPos, button, buttons, modifiers, timestamp}`, `KeyEvent {key, modifiers,
  autoRepeat, timestamp}` and `DropEvent {positions, buttons, modifiers, timestamp, MIME data}`, positions defaulting to
  `{}` (designated initializers, with `-Wmissing-field-initializers` on). Gestures return a result (unhandled, accepted,
  ignored) instead of the accept flag, which `QGraphicsView` clears before it sends a press, double-click, move or
  release to the scene, so the "ignored" paths behave the same in production. While the old scene lasts it keeps the Qt
  event it handles for the view's pick area (the view can scroll during a gesture), for hover dispatch (which needs a
  widget and the last positions) and for a double-click sent on as a press. The Ctrl clone drag moves from the scene's
  event filter into the interaction code; the Shift-to-Ctrl remap stays while Qt's item handlers still read it. `App`
  had 83 Qt event sites by the branch's count; the hover virtuals skip `QGraphicsItem`'s repaint (only the IC accepts
  hover).
- **Queries:** `hitTest(pos, kinds)`: a port first (the port layer), then the topmost element exactly under the point
  else within its hit area, then the topmost wire likewise; a ports-only lookup for hover, wire completion and the help
  event. `itemsIn(rect or path)`: wires in ascending id, then elements bottom to top. The scene hides `items()`,
  `itemAt()`, `selectedItems()` and `setSelectionArea()` behind deleted declarations (variadic templates catch every
  overload), so every caller has to choose. `selectInArea()` changes elements with the scene's signals blocked and emits
  `selectionChanged()` once, only if something changed, deselecting first so a shared wire stays highlighted
  (`setSelectionArea` reported every stale entry it deselected).

### 2.7 One change funnel and the document listener

Every change to an element goes through plan 3's change funnel (P3.11: `Element::changed(ElementChanges)`,
`ChangeBatch`, `ElementChangeListener`, and `Scene`'s `elementChanged` signal, which `Scene` takes as a listener on the
branch), extended to wires, ports, labels and the theme; the document takes over the listener role from `Scene` and
reports each change of the circuit to its listeners: element and wire added and removed (also from the registry when an item is destroyed while registered), a
wire moved from its ends, a port moved, a label changed, the theme changed; nested bulk scopes around the workspace's
loads, adding and deleting items (paste, drop, the undo of a delete with the reload of the elements it touched, the redo
of an add), the IC reload, and the blob command's undo and redo; the scene's teardown is not reported. The
`DocumentListener` is a plain interface for hot paths; coarse events stay Qt signals with one owner each (the
document's circuit and truth-table changes; the session's selection and status messages; the controller's context menu,
IC open, file drop, IC preview and truth-table edit requests; the audio service's mute). A coverage test drives every
kind of change and checks it was reported, and each bulk scope asserts one begin and end pair (on the branch five of
the eight, paste among them, were in no test). The IC reload's test checks the bulk change only: what the reload's
undo restores is plan 5's, tested there (its P5.5 and P5.6).
The elements showing one picture file take a new version of it together and report their changes in no fixed order
(plan 4's P4.5b keeps them as a set per file): a listener must not depend on the order in which they report.
Plan 14's renderer and a pixel-changing change that does not notify are why: one funnel and the coverage test are its
mitigation.

### 2.8 The editing session

`EditorSession`, one per document tab, holds the selection (elements and wires, a batch API, `selectionChanged`), the
highlight derived from the selected elements, hover, the view toggles as a visibility predicate that renderers and hit
tests read (P10.D2, replacing `VisibilityManager`'s `setVisible`), the wire being routed (P10.D3), the paste offset and
the status messages. Qt's click-selection and drag handlers move into the interaction code first, beside its Shift
toggle, clone drag and the drag plan 2 moved there, with the same rules on the session's selection; then
`ItemIsSelectable` goes off (`ItemIsMovable` went with plan 2's P2.42), the element's `sceneEvent` goes, and its Qt
selection API is hidden so its callers move at compile time. Commands carry the ids to select after redo and after undo,
which the session applies when the undo stack's index changes; a load or a bulk event never selects. The property editor
refills on that change too, not only on `selectionChanged`, which re-selecting the same elements does not emit; its own
pushes are left out, so a typing or slider session stays one step (P2.111a).

### 2.9 The document, and `Scene`'s callers by group

`Document` holds the item registry (iterated in ascending id), `ICRegistry`, plan 7's simulation core and its suspend
count (which the scene holds until this step), the undo stack, the context directory, the serialization contexts, the
modified and autosave flags, the bounds and the spatial indices (a curve grid for wires, a point grid for ports, a
cell grid for elements; the label index belongs to the renderers, since label bounds depend on fonts), each covering
whatever its items span: Qt's BSP index covers the scene rect, which only the interactive paths widen, and puts every
item outside it into its border cells (plan 2's P2.89, P10.15). A stacking sequence, assigned on insertion (file order on
load, the top on paste, and on an undo's restore the place its id gives among its kind, P2.D13), reproduces the order
plan 2 leaves. Queries replace `QGraphicsScene::items`: `hitTest(pos, mask, visible)` with today's priority, slop and
wire widths, `itemsIn(rect)`, `itemsIn(path)` (an element's rectangle or a wire's shape against the path) and
`visibleElements(rect)`. Commands depend on the document only. File tags are named constants of the same values
(`FileTag::Connection` 65538, `FileTag::Element` 65539), replacing the item type enums. An inventory of `Scene`'s
callers, by group (document or session), is taken when this step starts (P10.D5), and the callers move group by group,
each move checked by the compiler; the tab creates its simulation runner, or a test helper does for a bare document.

### 2.10 Presentation state off ports and wires

What a port or a wire carries for drawing alone, beyond the model (the hovered port's highlight, the selection
highlight a wire takes from its elements, a wire's report of paint activity for the adaptive antialiasing), moves off
the port and the wire into the session (§2.8) and the layers that draw them (§2.5), so the model's ports and wires hold
only what the model reads, and plan 12's painters read the rest from there (P10.11). Plan 1's goldens hold unchanged on
the old view.

### 2.11 What plans 11 and 12 take from here

The controller, the editor plan's §2.10 before the split, is plan 11's §2.1. The new view, the CPU backend with its
painters and sprite cache, sprites at fractional pixel ratios and the cut, the editor plan's §2.11 to §2.14, are plan
12's §2.1 to §2.4; its §2.15 is split between this plan's §2.12 and plan 12's §2.5.

### 2.12 Documentation, measurement and the manual pass

The developer guide describes the layers, the document and the session; the build documents the include check. Plan
1's memory probe, at this plan's end, shows what ports, wires and labels as plain objects save per IC copy. A pass by
hand covers what this plan changes, on the old view: palette drag, wire drag, the rubber band, the property editor,
themes, many tabs, the large fixtures, tours and exercises, right-to-left layouts.

## 3. Pitfalls

- **Turning a labelled Text element** left stale entries in Qt's item index until a later change fixed them; the
  review's check stays as a regression test for labels as plain objects.
- **A load re-indexed every item twice**, through two scene resizes. Related and unchecked since: in July 2026 a profile
  of the `master` of the time found the first paint of the 8,000-element circuit still inside Qt's BSP index rebuild at
  full CPU 90 seconds after launch; plan 1's P1.23 measured it (about 40 s in `insertItem`), and plan 2's P2.38 again
  (20.4 s, quadratic in the spanning wires), so plan 12's P12.13 is closed as answered; this plan's indices (P10.15)
  and plan 12's measurement (P12.10) are judged against those figures.
- **Emulating Qt has limits,** listed in the tests while the old scene lasts: an item takes a press by
  `QGraphicsItem`'s rule; there is no modal panel; Qt's record of the button-down item is not updated while a wire holds
  the mouse; a constructed press for a double-click on another item is not spontaneous; a double-click after the
  mouse-holding wire left the scene.
- **Tests of extreme extents** need a second element at the origin; a NaN position is guarded at the origin too.
- **Translation contexts:** a class moved or renamed keeps its strings' context on purpose; the translatable-strings
  golden shows a context that moved.
- **The model's own costs on large edits** (a rubber band takes 158 ms, moving the clock about 70 ms, on the
  8,000-element circuit) are not rendering's; the model-cost round takes them.

## 4. Steps and slices

| Row | Was | Step | Slice |
|---|---|---|---|
| P10.1 | P9.1 | The layer targets, the include check with its test and break checks, and per-layer precompiled headers (§2.1, §2.2) | 1 |
| P10.2 | P9.2 | The untangling of the layers' crossings (§2.3) | 1 |
| P10.3 | P9.3 | Orientation as one transform; the element re-routes on its own position and transform changes (§2.4) | 2 |
| P10.4 | P9.4 | The circuit's bounds from the registry, every reader moved (§2.4) | 2 |
| P10.5 | P9.5 | Ports as plain objects in a port layer (§2.5) | 3 |
| P10.6 | P9.6 | Wires as plain objects in a wire layer, the curve grid, the selection API (§2.5) | 3 |
| P10.7 | P9.7 | Labels as data drawn by a label layer (§2.5) | 3 |
| P10.8 | P9.8 | Neutral events (§2.6) | 4 |
| P10.9 | P9.9 | Neutral queries (§2.6) | 4 |
| P10.10 | P9.10 | One change funnel, the document listener, the coverage test and every bulk scope's test (§2.7) | 4 |
| P10.11 | half of P9.11 | Presentation state off ports and wires (§2.10) | 5 |
| P10.12 | P9.14 | The inventory of `Scene`'s callers by group (§2.9) | 6 |
| P10.13 | P9.15 | The editing session; Qt's click selection and drag in the interaction code, then the item flags off (§2.8) | 6 |
| P10.14 | P9.16 | The document; the commands on it; `Scene`'s callers migrated by group (§2.9) | 7 |
| P10.15 | P9.31 | The document's spatial indices independent of a scene rect (§2.9) | 7 |
| P10.18 | new | The developer guide and the build documents; the manual pass (§2.12) | 7 |

The checks and open questions of §6 are rows too (P10.16, P10.17), and so are the rendering baseline and the memory
probe at the plan's end (P10.19). P10.11 is the presentation-state half of one row
of the editor plan before the split, whose painters half is plan 12's P12.1 (the rules' §5). P10.18 is new: the
editor plan's documentation and manual pass were one row each, now plan 12's P12.9 and P12.11, which cover its view.

## 5. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P10.D1. Full layering, enforced by build targets:** six layers, each allowed only earlier layers and its own Qt
  modules, each with an include check and a precompiled header of its own. Basis: read on `master` (§1.3: a split
  alone would reject nothing) and on the branch (layering described and not built was not kept); the user's ruling of
  2026-10-03/04.
- **P10.D2. What a view toggle hides is session state:** a visibility predicate that renderers and hit tests read.
  Basis: read on `master` (the visibility manager calls `setVisible` on items); the user's ruling of 2026-10-03/04.
- **P10.D3. The wire being routed is session state;** the model holds only attached wires, and completing a wire is one
  command (plan 11's controller). Basis: read on `master` (routing adds a half-connected wire that the model, the
  simulation and autosave see); the user's ruling of 2026-10-03/04.
- **P10.D4. Ports, wires and labels as plain objects, from the intent of the prototype on `perf/load-hotspots`,** drawn
  and hit-tested by layer items over spatial grids, with its element geometry. Basis: tested on the branch, where the
  review found three defects and a missing test, each fixed with a test (§2.5); the user's ruling of 2026-10-04.
- **P10.D5. `Scene` is split by its callers, not renamed,** each caller moved to the document or the session by group,
  checked by the compiler, from an inventory taken where it is used. Basis: measured on `master` (§1.1's counts); the
  user's ruling of 2026-10-04.
- **P10.D6. Ports and labels above every element,** in both backends, matching the hit test. Basis: read on `master`
  (an element's ports and label are child items drawn just after its body, so a later element hides them; the change
  shows only where elements overlap; a per-element order would need depth and an alpha cut-off on the GPU); the user's
  ruling of 2026-10-04.
- **P10.D7. The editor's plan split in three, by concern:** the document and the session here, the controller in plan
  11, the view and the cut in plan 12, each landing whole. Basis: the user's approval of the stack split by concern,
  2026-12-21.

## 6. Claims to check and open questions

- **What the user sees new** (P10.16): ports and labels above every element where elements overlap, shown to the user
  before their slice is finished.
- **The model's notification path for plan 14** (P10.17): whether the listener's events (element, wire, port, label,
  theme, bulk scopes) are enough for a GPU mirror with stable slots and dirty ranges, checked against plan 14's mirror
  before this plan's listener is final.

## 7. Risks

| Risk | Mitigation |
|---|---|
| Moving `Scene`'s callers is larger than it looks (1,373 occurrences in 216 files) | The inventory of callers; migration by group, compiler-checked |
| Behaviour drift in hit testing, stacking or selection | Plan 1's goldens, on the old view throughout this plan |
| Behaviour Qt carries for items (click selection, multi-element drag, the selection list, change notifications) is lost when a flag or base class goes | Each implemented in the editor before its flag goes off; pinned by plan 1's pointer and wire-geometry goldens |
| Tests construct and drive what goes: Qt's selection API (about 315 calls) | Shared helpers in `Tests/Common` move first; every deletion compiler-checked, never a silent no-op |
| A pixel-changing change that does not notify | One change funnel; a coverage test over every change |
| A moved or renamed class takes its strings into a new translation context | Contexts kept on purpose; the translatable-strings golden |
| Load and paint stay as slow as `master`'s until the model-cost round | The round, after plan 12, measures load and the CPU backend's painting on this model and cuts what the measurement shows; plan 14's GPU removes the paint cost |

## 8. What other plans take from plan 10

- **Plan 11:** the neutral events and queries, the document and the editing session, the selection API and the
  listener, on which its controller takes the interaction; the `Scene` adapter it shrinks.
- **Plan 12:** the layer items whose painters it moves to the render target; the presentation state off ports and
  wires (§2.10), which those painters read; the session's visibility predicate; the listener, whose events give its
  dirty rectangles; the document whose element the cut makes a plain class.
- **The model-cost round:** the new model (the document with its spatial indices and stacking sequence, the change
  funnel and the listener, the editing session's selection), on which it measures and optimises selection, move and
  load.
- **Plan 14:** the document listener (P10.17).

## 9. The branch's work, as evidence

Each step was built on `gpu-canvas`, where its commits show the change and its tests; plan 10 writes its own on
`master`. A hash is the branch's, kept read-only.

| Step | Commits on the branch |
|---|---|
| Orientation as one transform | `3af51137b`, `d1a358392` |
| The circuit's bounds and their readers | `4b7237b45`, `1411e9e4d`, `43336e8a9`, `052fb4f3c`, `fc780d437` |
| Ports as plain objects | `f22fa9ec0`, `990fb896f`, `4d087faa0` |
| Wires as plain objects | `d446e7ebe`, `5edae4e70`, `2538376ad`, `5d3e8d3b8`, `fea5c4d96` |
| Labels drawn by a layer | `76135c99b` |
| Neutral events and queries | `880491f9b`, `8ba09a42a` |
| The untangling | `1002f3967`, `d678e9e64`, `9f8c718b6`, `753e2704c`, `383ebbfdb`, `cca969a6f`, `81be73f47`, `7cbdb54c4`, `65da75ac6`, `9e5802e39`, `429380d6d`, `5004d80be`, `233c34849`, `212eb1be0` |
| The document listener and the change funnel | `1c294058a`, `254aacf4b` |
| The layer targets and their include check | `bc91de8bb` |
| The fixes to the branch's own layers | `e56830653`, `2a1ca7a7a`, `c61c03a7b`, `05b2086a3`, `860233118` |
| A double-click delivered as a press, folded into the input operations | `099425e53` |

The branch never built the session or the document.
