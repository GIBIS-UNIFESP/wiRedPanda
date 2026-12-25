// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestCommands : public QObject
{
    Q_OBJECT

private slots:
    // Basic add/delete operations
    void testAddItemsCommand();
    void testDeleteItemsCommand();
    void testAddDeleteUndoRedo();

    // Transform commands
    void testRotateCommand();
    void testMoveCommand();
    void testFlipCommand();
    void testFlipTextPixmapVariant();
    void testRotateTextPixmapVariant();
    void testFlipRotateTextPixmapVariant();
    void testFlipNonRotatablePorts();
    void testRotateNonRotatablePorts();
    void testFlipRotateNonRotatablePort();

    // Element modification commands
    void testChangeInputSizeCommand();
    void testChangeInputSizeCommandShrinkDropsAndRestoresConnection();
    void testChangeOutputSizeCommand();
    void testMorphCommand();
    void testMorphUndoTextNamesTheTargetType();
    void testMorphPreservesFlip();
    void testMorphPreservesVolume();
    void testMorphPreservesColour();
    void testMorphCommandUndoPreservesConnectionAddedWhileMorphed();
    void testUpdateCommand();
    void testUpdateCommandPropertyEditDoesNotRebuild();
    void testUpdateCommandWirelessLabelRewiresChannel();
    void testUpdateCommandKeepsAWiredPresetOnItsWire();
    void testUpdateCommandKeepsOutputsAtTheirSimulatedValues();
    void testUpdateCommandNonWirelessNodeEditKeepsFastPath();

    // Connection commands
    void testConnectionPreservation();
    void testSplitCommand();

    // Edge cases
    void testUndoEmptyStack();
    void testRedoEmptyStack();
    void testUndoLimit();

    // A command whose record no longer matches the scene, corrupted behind the stack's back, changes nothing, and the
    // stack drops it
    void testSplitCommandRedoAbandonedWhenUpstreamMissing();
    void testSplitCommandRedoAbandonedWhenEndPortIsNull();
    void testSplitCommandUndoAbandonedWhenNodeMissing();
    void testAddItemsUndoAbandonedWhenItemMissing();
    void testUpdateRedoAbandonedWhenElementMissing();
    void testLoadItemsRefusesACountMismatch();
    // Once a step has been given up, a record that does not match the scene is reported, not asserted on
    void testARecordThatNoLongerMatchesIsReportedOnceAStepGaveUp();

    // A step whose snapshot does not read is given up: it changes nothing, leaves the stack, and the scene throws why
    void testAnUndoWhoseSnapshotDoesNotReadChangesNothing_data();
    void testAnUndoWhoseSnapshotDoesNotReadChangesNothing();
    void testTheUndoActionReportsWhatItGivesUp();
    void testAnItemThatDoesNotReadIsNotAddedNorItsNeighbourLoaded();
    void testAnUpdateBlobUndoThatGivesUpKeepsTheNewBlob();
    void testAPortSizeUndoThatGivesUpKeepsTheSizeAndTheWiresGone();
    void testAMorphUndoThatGivesUpKeepsTheNewElement();
    void testAnUpdateOfANodeWhoseOldStateDoesNotReadIsPushed();
    void testACircuitIsNotCleanAfterAnUndoThatGaveUp();
    void testAPushThatGivesUpIsThrownOrReported();
    void testAnEditIsPushedWhateverItsICsFileHolds();

    // An edit's undo builds an IC's circuit again only if a file it was read from changed, and keeps its pins with it
    void testALabelsUndoKeepsAFileICsCircuitWhileItsFileIsTheSame();
    void testALabelsUndoRebuildsAFileICWhoseNestedFileChanged();
    void testALabelsUndoKeepsTheNamesOfAnICsPins_data();
    void testALabelsUndoKeepsTheNamesOfAnICsPins();
    void testAnUndoReadsAnICsFileFromTheScenesCache();

    // Regression: F17 — toggle position must be bounds-checked (OOB write)
    void testToggleTruthTableOutputCommandBounds();

    // MorphCommand's remaining property-transfer/connection-drop branches
    void testMorphNotToNodeAdjustsPosition();
    void testMorphNodeToNotAdjustsPosition();
    void testMorphPreservesFrequency();
    void testMorphDropsAndRestoresOutputConnection();
    void testMorphUndoSkipsRestoringConnectionToDeletedPeer();

    // Undo restores the elements a morph replaced as they were
    void testMorphUndoRestoresWhatTheNewTypeLacks();
    void testMorphUndoRestoresInputsTheNewTypeCannotHave();
    void testMorphUndoWithAPictureThatIsGoneShowsTheDefault();

    // A custom picture's file gone between a change and its undo
    void testUndoWithAPictureThatIsGoneShowsTheDefault();
    void testUndoOfADeleteWithAPictureThatIsGoneShowsTheDefault();
    void testUndoOfADeleteWithASoundThatIsGoneKeepsItsPath();
    void testUndoOfASoundThatIsGoneKeepsItsPath();
    void testUndoOfADeleteWithAnICFileThatIsGoneRestoresTheIC();
    void testUndoOfADeleteWithAnICFileThatIsGoneRestoresWhatItHeldThen();
    void testUndoOfADeleteWithAFileInsideAnICThatIsGoneRestoresTheIC_data();
    void testUndoOfADeleteWithAFileInsideAnICThatIsGoneRestoresTheIC();
    // Every step of the stack that reads a snapshot, with each kind of file one can name gone
    void testAStepWithAFileThatIsGoneRestoresWhatItDid_data();
    void testAStepWithAFileThatIsGoneRestoresWhatItDid();

    // SetPropertyCommand: properties of elements, their values before and after, merged within an edit session
    void testSetPropertyCommandUndoesEachElementsValue();
    void testSetPropertyCommandNamesEveryElementThatHasTheProperty();
    void testSetPropertyCommandSetsAnInputsLockAndValue();
    void testSetPropertyCommandSetsSeveralPropertiesAsOneStep();
    void testSetPropertyCommandRestoresAKeyWithNoText();
    void testSetPropertyCommandFirstRedoLeavesTheValues();
    void testSetPropertyCommandMergesASession();
    void testSetPropertyCommandMergedBackIsNoStep();
    void testSetPropertyCommandMergesOnlyTheSameChanges();
    void testSetPropertyCommandRxLabelRewiresChannel();
    void testSetPropertyCommandNonWirelessLabelDoesNotRebuild();
    void testSetPropertyCommandRefusesASecondTxOnAChannel();

    // Empty-target no-ops
    void testUpdateCommandWithNoElementsIsNoOp();
    void testUpdateBlobCommandWithNoElementsIsNoOp();
    void testFlipCommandWithEmptyItemsIsNoOp();

    // An undo restores an element off the grid exactly, and setPos() stores what it is given.
    void testOffGridElementRestoresExactly_data();
    void testOffGridElementRestoresExactly();
    void testSetPosIsExact();

    // CommandUtils::loadList() deduplicates a command's items in time linear in them, keeping their order.
    void testLoadListKeepsFirstSeenOrder();
    void testLoadListGrowsLinearly();
};
