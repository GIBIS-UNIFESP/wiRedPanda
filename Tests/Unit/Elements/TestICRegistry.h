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
    void testRecursiveICLoading();
    void testICValidation();

    // Regression: makeBlobSelfContained() only had cycle detection, no recursion depth
    // cap, unlike ICLoader's identical-purpose kMaxICNestingDepth guard.
    void testMakeBlobSelfContainedRejectsDeepDependencyChain();

    void testCachedFileBytesReturnsEmptyForMissingFile();
    void testOnFileChangedRewatchesAndEmitsWhenNoTargets();
    void testCreateEmbeddedICRegistersBlobAndAddsElement();
    void testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad_data();
    void testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad();
    void testCreateEmbeddedICResolvesDependenciesWhereItsInstanceDoes();

    // Regression: embedICsByFile()'s reload lambda used to call setBlobName() before
    // loadFromBlob(), so a load failure left the target half-mutated (blobName changed,
    // internal circuit untouched) with no rollback covering that field.
    void testEmbedICsByFileRollsBackOnLoadFailure();
    void testAFailedEmbedKeepsTheBlobOfItsName();
    void testARollbackRebuildsAnEmbeddedICFromTheRegistry();

    // A file-backed IC beside an embedded one of its file's name, "leaf" and leaf.panda, stays on its own circuit
    void testUndoKeepsAFileBackedICBesideABlobOfItsName();
    void testReopeningKeepsAFileBackedICBesideABlobOfItsName();
    void testEmbeddingKeepsAFileBackedICBesideABlobOfItsName();
    void testSavingATabKeepsAFileBackedICBesideABlobOfItsName();

    void testMigratingAFileKeepsItsFilesAndItsWaveform();
    void testMigratingAFileWithoutMetadataKeepsItsWaveform();

    void testEmbeddingAFileEmbedsWhatEachOfItsFilesNeeds();
    void testEmbeddingAFileThatEmbedsAnICOfItsName();
    void testEmbeddingEmbedsWhatAnEmbeddedICNeeds();
    void testEmbeddingFilesThatUseEachOtherEnds();

    void testExtractToFileThrowsWhenFileCannotBeOpened();
    void testExtractToFileThrowsWhenCommitFails();

    void testMakeBlobSelfContainedSkipsBlobPredatingMetadata();
    void testMakeBlobSelfContainedRecursesIntoAlreadyEmbeddedBlob();
    void testMakeBlobSelfContainedSkipsDuplicateFileBackedDependency();
    void testMakeBlobSelfContainedWarnsWhenDependencyFileMissing();
    void testMakeBlobSelfContainedWarnsWhenDependencyFileUnreadable();

    void testRenamingAnICLeavesAnotherThatEmbedsOneOfItsNameWorking();
    void testEmbeddingAnOlderFileKeepsItsCircuit_data();
    void testEmbeddingAnOlderFileKeepsItsCircuit();

    // What a report of a watched file does to the instances and the undo stack
    void testReportOfUnchangedBytesChangesNothing_data();
    void testReportOfUnchangedBytesChangesNothing();
    void testRenameOverAWatchedFileReloadsItsInstanceOnce();
    void testAFileMadeAgainReachesItsInstance_data();
    void testAFileMadeAgainReachesItsInstance();
    void testExtractingOverAFileReloadsEveryInstanceOfIt();
    void testAChangeToAnExtractedFileReachesItsInstance();

    void testUndoOfARegistrationGivesBackWhatTheNameHeld_data();
    void testUndoOfARegistrationGivesBackWhatTheNameHeld();
};
