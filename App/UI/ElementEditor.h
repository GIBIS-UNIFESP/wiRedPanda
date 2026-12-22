// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementEditor widget for inspecting and modifying selected circuit element properties.
 */

#pragma once

#include <memory>
#include <optional>
#include <utility>

#include <QDialog>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "App/Core/Enums.h"
#include "App/Scene/Scene.h"
#include "App/UI/ElementEditorUI.h"
#include "App/UI/SelectionCapabilities.h"

class ElementTabNavigator;
enum class ElementProperty;

/**
 * \class ElementEditor
 * \brief Widget for inspecting and editing the properties of selected circuit elements.
 *
 * \details The ElementEditor dynamically shows controls appropriate for the current
 * selection: label, color, frequency, input/output count, appearance, trigger, audio, and
 * truth-table.  When multiple elements are selected it coalesces values, showing
 * placeholder text when values differ.  Property changes are pushed as QUndoCommands.
 */
class ElementEditor : public QWidget
{
    Q_OBJECT

public:
    // --- Lifecycle ---

    /// Constructs the element editor with optional \a parent.
    explicit ElementEditor(QWidget *parent = nullptr);
    ~ElementEditor() override;

    // --- Scene Binding ---

    /// Associates the editor with \a scene to read/write selected elements.
    void setScene(Scene *scene);

    // --- UI Refresh ---

    /// Refreshes the editor UI to reflect the current selection.
    void update();
    /// Re-applies translatable strings to all editor widgets.
    void retranslateUi();
    /// Applies the current theme colors to the editor widgets.
    void updateTheme();
    /// Repopulates the color combo box with available color options.
    void fillColorComboBox();

    // --- User Actions ---

    /// Opens an inline editor to rename the selected element(s).
    void renameAction();
    /// Opens a dialog to change the trigger key for the selected element(s).
    void changeTriggerAction();
    /// Opens the audio file selector for the selected element(s).
    void audioBox();
    /// Opens the truth table editor for the selected element(s).
    void truthTable();
    /// Applies the chosen appearance to the selected element(s).
    void updateElementAppearance();

    // --- Context Menu ---

    /// Shows the element context menu at \a screenPos for the item under \a itemAtMouse.
    void contextMenu(QPoint screenPos, QGraphicsItem *itemAtMouse);

signals:
    /**
     * \brief Emitted when a property change should be pushed onto the undo stack.
     * \param cmd The undo command encapsulating the change.
     */
    void sendCommand(QUndoCommand *cmd);

    /// Emitted when the user requests editing an embedded IC sub-circuit.
    void editSubcircuitRequested(const QString &blobName, int icElementId);

    /// Emitted when the user requests editing a file-backed IC's sub-circuit file.
    void openSubcircuitFileRequested(const QString &filePath);

    /// Emitted when the user requests embedding a file-backed IC.
    void embedSubcircuitRequested();

    /// Emitted when the user requests extracting an embedded IC to file.
    void extractToFileRequested();

private:
    Q_DISABLE_COPY(ElementEditor)

    friend class ElementTabNavigator;
    friend class TestElementEditor;

    // --- Helpers ---

    /// Sets the placeholder strings of a multi-selection and the truth table's title in the current language: as the
    /// editor is built, and on each language change.
    void translatePlaceholders();
    /// Returns whether a field's change reaches the selection: it is not empty, the editor is enabled (not being
    /// filled) and it has a scene.
    [[nodiscard]] bool editable() const;
    /**
     * \brief Sets \a property of the selection to \a value, as one undo step (SetPropertyCommand).
     * \details When \a merges, later changes of the field are part of the step until the edit session ends
     * (endEditSession()); otherwise the step stands alone.
     */
    void setProperty(ElementProperty property, const QVariant &value, bool merges);
    /// Ends the edit session: a field's next change is an undo step of its own.
    void endEditSession();
    /// Returns the label that giving the selected nodes \a label or \a mode (each when set; otherwise each node's own)
    /// would give two Tx nodes (Scene::duplicateTxLabel()), or an empty string.
    QString duplicateTxLabel(const std::optional<QString> &label, std::optional<WirelessMode> mode) const;
    /// Warns that two Tx nodes would share the channel \a duplicate, then shows the values the elements kept.
    void warnDuplicateTxLabel(const QString &duplicate);
    /// Gives the selection the default appearance, or \a fileName's, as one undo step restoring its saved state.
    void applyAppearance(bool defaultAppearance, const QString &fileName);
    /// Shows or hides editor widgets based on the combined capabilities of the selection.
    void applyCapabilitiesToUi();
    /// Restores the default appearance on the selected elements.
    void defaultAppearance();
    /// Slot: the user changed the label field.
    void labelChanged(const QString &label);
    /// Gives each selected element the label it had before the edit session: what was typed on the way to a refused label
    /// is no edit.
    void takeBackLabel();
    /// Slot: the user left the label field; when its edited text is refused, takes back what was typed before it and
    /// warns. Ends the edit session.
    void labelEditingFinished();
    /// Slot: the user picked a colour.
    void colorChanged();
    /// Slot: the user picked a sound.
    void audioChanged();
    /// Slot: the user changed the frequency field.
    void frequencyChanged(double frequency);
    /// Slot: the user moved the delay slider to \a eighths of the period.
    void delayChanged(int eighths);
    /// Slot: the user moved the volume slider to \a percent.
    void volumeChanged(int percent);
    /// Slot: the user picked a wireless mode.
    void wirelessModeChanged(int index);
    /// Rebuilds the per-state appearance icon tile grid for the given \a states.
    void rebuildAppearanceStateTiles(const QList<std::pair<int, QString>> &states);
    /// Slot: the user changed the desired input count via the input combo box.
    void inputIndexChanged(const int index);
    /// Slot: the user toggled the interaction lock check box (ElementProperty::Locked).
    void inputLocked(const bool value);
    /// Slot: the user changed the desired output count via the output combo box.
    void outputIndexChanged(const int index);
    /// Slot: the user changed an input's level or a rotary switch's position (ElementProperty::Value).
    void outputValueChanged(const QString &value);
    /// Slot: the scene selection changed; refreshes the editor state.
    void selectionChanged();
    /// Stores \a elements as the current editing target and refreshes the UI.
    void setCurrentElements(const QList<GraphicElement *> &elements);
    /// Slot: the user toggled a truth table cell at (\a row, \a column).
    void setTruthTableProposition(const int row, const int column);
    /// Slot: the user changed the keyboard trigger via the key-sequence editor.
    void triggerChanged(const QString &cmd);
    /// Slot: the user finished editing the embedded IC's blob name field.
    void blobNameEditingFinished();

    // --- Members ---

    std::unique_ptr<ElementEditorUi> m_ui;       ///< Auto-generated editor UI widgets.
    QDialog *m_tableBox             = nullptr;   ///< Dialog that hosts the truth table grid.
    QTableWidget *m_table           = nullptr;   ///< Truth table grid widget (inside m_tableBox).
    Scene *m_scene                  = nullptr;   ///< Scene whose selection this editor reflects.
    ElementTabNavigator *m_tabNavigator = nullptr; ///< Tab-order navigator for focused element cycling.
    QList<GraphicElement *> m_elements;          ///< Currently selected elements being edited.
    SelectionCapabilities m_caps;                ///< Merged capability flags of the current selection.
    int m_editSession = 0;                       ///< The edit session whose steps merge (SetPropertyCommand).
    /// Each selected element's label before the edit session changed it, for takeBackLabel(); empty until it does.
    QVariantList m_labelsBefore;

    // Placeholder strings for multi-selection display, set by translatePlaceholders()
    QString m_manyAudios;
    QString m_manyColors;
    QString m_manyDelay;
    QString m_manyFreq;
    QString m_manyIS;
    QString m_manyLabels;
    QString m_manyOS;
    QString m_manyOV;
    QString m_manyTriggers;
    QString m_manyWirelessModes;
};
