// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestICRegistry : public QObject
{
    Q_OBJECT

private slots:

    void testICRegistration();
    void testICFileWatcher();
    void testReloadUndoRestoresTheInputAndItsWire();
    void testReloadUndoRedoRoundTrip();
    void testReloadThatAddsAnInputUndoesCleanly();
    void testTwoReloadsUndoInOrder();
    void testTwoInstancesOfOneFileUndoRestoreBoth();
    void testRecursiveICLoading();
    void testICValidation();

    // Regression: makeBlobSelfContained() only had cycle detection, no recursion depth
    // cap, unlike ICLoader's identical-purpose kMaxICNestingDepth guard.
    void testMakeBlobSelfContainedRejectsDeepDependencyChain();

    void testCachedFileBytesReturnsEmptyForMissingFile();
    void testOnFileChangedRewatchesAndEmitsWhenNoTargets();
    void testCreateEmbeddedICRegistersBlobAndAddsElement();
    void testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad();

    // Regression: embedICsByFile()'s reload lambda used to call setBlobName() before
    // loadFromBlob(), so a load failure left the target half-mutated (blobName changed,
    // internal circuit untouched) with no rollback covering that field.
    void testEmbedICsByFileRollsBackOnLoadFailure();

    void testExtractToFileThrowsWhenFileCannotBeOpened();
    void testExtractToFileThrowsWhenCommitFails();
    void testExtractToFileReloadsInstancesFromTheWrittenBytes();
    void testExtractedFileIsWatchedSoLaterEditsReachTheInstances();
    void testEmbeddedICResolvesDependenciesWhereItsInstanceDoes();

    void testMakeBlobSelfContainedSkipsBlobPredatingMetadata();
    void testMakeBlobSelfContainedRecursesIntoAlreadyEmbeddedBlob();
    void testMakeBlobSelfContainedSkipsDuplicateFileBackedDependency();
    void testMakeBlobSelfContainedWarnsWhenDependencyFileMissing();
    void testMakeBlobSelfContainedWarnsWhenDependencyFileUnreadable();

    void testRenameBlobSkipsSiblingBlobPredatingMetadata();

    void testIdenticalRewriteAddsNoUndoStep();
    void testTouchOnlyAddsNoUndoStep();
    void testRenameOverReloadsInstance();
    void testDeletedFileKeepsInstanceAndStack();
    void testDeletedNestedFileReturnsAndReloadsTheOuter();
    void testEmbeddedICRedoRestoresTheBlobAndTheInstance();
    void testEmbedThenUndoThenRedoRestoresTheEmbeddedIC();
    void testCorruptFileKeepsInstanceAndStack();
    void testCorruptElementsKeepInstanceAndDropItsDefinition();
    void testEmptiedFileKeepsInstanceAndStack();
    void testLockedFileKeepsInstanceAndStack();
    void testTwoWritesInARowSettleToTheLast();
    void testChangedBackToItsOriginalUndoesToIt();
    void testChangeAfterUndoDiscardsTheRedo();
    void testOutputWireCutAndRestoredByUndo();
    void testUndoBeyondTheStackIsNoOp();
    void testUndoOfAnUnrelatedEditLeavesTheReload();
    void testDeletedInstanceChangeLeavesNoUndoStep();
    void testTwoFilesChangeAtOnce();
    void testEmbedThenUndoRestoresTheFileBackedIC();
    void testExtractThenUndoRestoresTheEmbeddedIC();
    void testReopenAfterGrowingUndoKeepsTheRestoredDefinition();
    void testReopenChangedFileReloadsWithAnUndo();
    void testReopenUnreadableChangedFileKeepsTheCopy();
    void testOldFormatNestedFileGoneOpensFromTheCopy();
    void testUndoOfAnEditKeepsTheCircuitWhenTheFileCannotBeRead();
    void testReopenMissingFileKeepsTheCopy();
    void testReopenedMissingFileReturnsAndReloads();
    void testReopenedDocumentSavesAgainByteForByte();
    void testOpenedFileCopyStaysOutOfTheRegistry();
    void testFileCopyIsSavedInItsOwnEntry();
    void testCopyOfAFileThatNestsCarriesNoCopies();
    void testCopyHashIsTheFileAsTheRegistryRead();
    void testSavedWithoutEditKeepsTheHashOfAMissingFile();
    void testSavedAfterTheFileIsDeletedKeepsItsHash();
    void testSaveWithoutUndoReopensTheNewDefinition();
    void testReloadAndUndoWhileTheSimulationRuns();
    void testFileInAnotherDirectoryReloads();
    void testNestedFileChangeReachesTheOuterInstance();
    void testNestedChangeDrawsThePreviewAgain();
    void testUndoOfANestedFilesReloadRestoresIt();
    void testNestedFileReportedTwiceReloadsOnce();
    void testNestedFileChangedBackReloads();
    void testReopenAfterANestedReloadKeepsItsDefinition();
    void testNestedFileIsCopiedInTheDocument();
    void testNestedFileGoneKeepsItsCopy();
    void testNestedFileChangedSinceSaveReloadsWithAnUndo();
    void testNestedFileCopyRoundTripsByteForByte();
    void testFirstReloadBringsOneDefinition();
    void testWireDeletionUndoKeepsTheRestoredDefinition();
    void testLabelEditKeepsTheRestoredDefinition();
    void testPortSizeUndoKeepsTheRestoredDefinition();
    void testReopenedCopyKeepsItsDefinitionThroughALabelEdit();
    void testEmbedUndoAfterAnUntakenChangeOffersItOnReopen();
    void testAnUntakenChangeANewInstanceTakesIsNotOfferedAgain();
};
