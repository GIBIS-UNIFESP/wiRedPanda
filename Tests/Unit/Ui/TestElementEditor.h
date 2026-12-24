// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestElementEditor : public QObject
{
    Q_OBJECT

private slots:

    void initTestCase();

    void testCreation();
    void testSetScene();
    void testRetranslateUi();
    void testSetCurrentElementsEmpty();
    void testSetCurrentElementsGate();
    void testSetCurrentElementsLed();
    void testAppearanceStateTileSelection();
    void testFillColorComboBox();

    // Regression: B21 — combo-box rebuild must not push spurious port-size commands
    void testSelectionDoesNotPushPortSizeCommandB21();

    void testRenameActionFocusesAndSelectsLabelField();
    void testChangeTriggerActionFocusesAndSelectsTriggerField();

    void testContextMenuRenameActionFocusesLabelField();
    void testContextMenuTriggerActionFocusesTriggerField();
    void testContextMenuFrequencyActionFocusesSpinBox();
    void testContextMenuAppearanceRevertSetsDefaultAppearance();
    void testContextMenuEditSubcircuitEmitsForEmbeddedIC();
    void testContextMenuEmbedSubcircuitEmitsForFileBackedIC();
    void testContextMenuExtractToFileEmitsForEmbeddedIC();

    void testUpdateElementAppearanceCancelledDialogIsNoOp();
    void testUpdateElementAppearanceViaTileGridUpdatesSelectedStateOnly();
    void testUpdateElementAppearanceFallbackAppliesToAllSelected();
    void testTileGridHiddenForAMultiSelectionOfMultiStateElements();
    void testPickingAPictureThatDoesNotLoadChangesNothing();
    void testPickingAPictureThatDoesNotLoadForAStateChangesNothing();

    void testApplyCapabilitiesMixedWirelessModeShowsPlaceholder();
    void testApplyCapabilitiesMixedFrequencyShowsPlaceholder();
    void testApplyCapabilitiesMuxShowsDataInputOptions();
    void testApplyCapabilitiesDemuxShowsOutputOptions();
    void testApplyCapabilitiesGenericMultiOutputShowsCuratedOptions();
    void testApplyCapabilitiesMixedLockStateShowsPartiallyChecked();
    void testLockCheckBoxTogglesAfterMixedSelection();
    void testLockCheckBoxOnMixedSelectionLocksAllThenUnlocksAll();

    void testApplyVolumeProperty();
    void testVolumeShownAsNearestPercent();
    void testApplyWirelessModeChangeSeversExistingConnection();

    void testPlaceholdersFollowALanguageChange();

    // A label or a mode that would give two Tx nodes one channel is refused
    void testRefusesALabelAnotherTxHas();
    void testRefusesTwoSelectedNodesBecomingOneTxChannel();
    void testRefusesALabelAnotherTxHasWithANonNodeSelected();

    // A refused label warns when the field is left, not while it is typed
    void testTypingPastAnotherTxsLabelDoesNotWarn();
    void testLeavingTheFieldOnAnotherTxsLabelWarnsAndRestoresIt();
    void testARefusedTxLabelTakesBackWhatWasTypedBeforeIt();
    void testARefusedTxLabelTakesBackALabelTwoTxNodesShared();
    void testTabLeavingARefusedTxLabelWarns();
    void testLeavingTheFieldOnASharedLabelDoesNotWarn();

    void testBlobNameEditingFinishedIgnoresUnchangedOrEmpty();
    void testBlobNameEditingFinishedRejectsCollision();
    void testBlobNameEditingFinishedRenamesSuccessfully();

    void testInputIndexChangedGuardsEmptyOrDisabled();
    void testInputIndexChangedSendsChangePortSizeCommand();
    void testOutputIndexChangedGuardsEmptyOrDisabled();
    void testOutputIndexChangedSendsChangePortSizeCommand();

    void testOutputValueChangedForInputRotary();
    void testOutputValueChangedForRegularInput();

    void testInputLockedGuardsEmptyOrDisabled();
    void testInputLockedSetsLockState();

    void testTruthTablePopulatesTableAndShows();
    void testASceneTheEditorLeftNoLongerReachesIt();
    void testSetTruthTablePropositionTogglesOutputBit();

    void testAudioBoxGuardsNonAudioBoxSelection();
    void testAudioBoxCancelledDialogIsNoOp();
    void testPickingASoundThatCannotBeReadChangesNothing();
    void testAudioBoxSetsAudioAndUpdatesLabel();
    void testAudioBoxChangeIsUndoable();
    void testAudioBoxChangeAppliesToEverySelectedBox();
    void testLowercaseTriggerPushesOneCommand();
    void testManyTriggersPlaceholderKeepsItsCase();
    void testSelectingAMultiCharacterTriggerShowsItsName();

    // Each field sets its own property; a typed field or a dragged slider is one undo step until left or released
    void testTypingALabelIsOneUndoStep();
    void testTypingAFrequencyIsOneUndoStep();
    void testDraggingASliderIsOneUndoStep();
    void testSliderKeyStepsAreStepsOfTheirOwn();
    void testEachComboPickIsAnUndoStep();
    void testANewSelectionStartsAnUndoStep();
    void testUndoAndRedoRefillTheFields();
    void testUndoRestoresTheLock();
    void testUndoRestoresTheValueOfAnInput();
    void testEditingAFieldLeavesTheOthers();
    void testMixedDelaysDragIsOneStep();
    void testMixedLabelsTypingIsOneStep();
    void testDestroyingTheEditorWithAFocusedField();

    void testWritesMatchGolden();
};
