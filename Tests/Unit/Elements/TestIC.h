// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestICUnit : public QObject
{
    Q_OBJECT

private slots:

    void testICLoadFromFile();
    void testICPortLabelResolution();
    void testICNestedSaveLoad();
    void testICInvalidFile();
    void testICPreviewPopupRespectsDisabledSetting();
    void testPreviewPopupClampsToScreen();

    // A double-click on an IC opens its sub-circuit, though it has a label a double-click could edit
    void testDoubleClickOpensSubCircuitNotInlineEditor();

    // The footprint, before and after the definition loads
    void testAnICNotYetLoadedTurnsAboutItsSquare();
    void testAnICWithPortsOnOneSideTurnsAboutItsFootprint();
    void testAnICNotYetLoadedIsDrawnAsAPackage();

    // ICSimulation's empty-IC and disconnected-input guards
    void testUnloadedIcSimulationMethodsAreNoOps();
    void testLoadedIcWithDisconnectedInputIsUnknown();

    // ICRenderer's non-finite/degenerate-geometry defense-in-depth guards
    void testGeneratePreviewPixmapWithNonFiniteBoundsIsNoOp();
    void testGeneratePreviewPixmapWithDegenerateAspectRatioIsEmpty();
    void testGeneratePreviewPixmapFitsAnExtentBeyondIntRange();

    // IC::preview(): rendered when first shown, from the definition read again
    void testAPreviewRendersOnlyWhenShown();
    void testAPreviewShowsTheDefaultForAFileThatIsGone_data();
    void testAPreviewShowsTheDefaultForAFileThatIsGone();
    void testAPreviewShowsANestedICWhoseFileIsGone();
    void testPreviewOfAnOversizedDefinitionIsNotReadAgain();

    // ICPreviewPopup::executeShow() and showForIC()'s remaining branches
    void testShowForIcNullIcIsNoOp();
    void testShowForIcImmediateWhenAlreadyVisible();
    void testExecuteShowWithNullPendingIcIsNoOp();
    void testExecuteShowWithEmptyTitleAndNullPreviewHides();
    void testExecuteShowWithTitleAndPreviewShowsBoth();
    void testExecuteShowWithTitleButNullPreviewHidesImageOnly();
    void testEnterEventCancelsHide();
    void testLeaveEventSchedulesHide();

    // IC::loadState()'s stale-portMap-key eviction (fuzz-hardening: reload shrinks port count)
    void testReloadWithFewerPortsEvictsStalePortMapKeys_data();
    void testReloadWithFewerPortsEvictsStalePortMapKeys();
    void testLoadGrowsLinearlyInICs();

    // The scene's hover tracking over an IC (Scene::trackHover())
    void testHoverOverTheBodyAsksForAPreviewAndFollowsThePointer();
    void testHoverFromOneICToAnotherHidesTheFirst();
    void testHoverLooksThroughOtherElementsToAnIC();
    void testHoverStopsAtAnItemThatTakesIt();
    void testHoverWaitsWhileAButtonIsDown();
    void testAPressOverAnICHoversIt();
    void testLeavingTheViewHidesThePreview();
    void testARemovedICIsForgottenWithoutAHide();
    void testHoverThroughAZoomedView();
    void testHoverOverPortRequestsPreviewHide();

    // displayName() for an embedded (blob-backed) IC
    void testDisplayNameForEmbeddedIc();

    // ICLoader::loadFileDirectly()'s file-open and circular-reference guards
    void testLoadFileDirectlyOpenFailureThrows();
    void testLoadFileDetectsCircularSelfReference();

    // ICLoader::migrateFile()'s write-open failure, and loadFileDirectly()'s
    // itemsGuard cleanup of a still-live Connection when migration throws
    void testMigrateFileOpenForWriteFailureThrowsAndCleansUpItems();
    void testMigrateFileCommitFailureThrows();

    // loadBoundaryElement()'s port-name proxying for a boundary input with
    // more than one port (e.g. InputRotary)
    void testLoadBoundaryElementProxiesMultiOutputInputPortNames();

    // loadBoundaryPorts()'s summary qCDebug, only emitted at verbosity >= 4
    void testLoadBoundaryPortsLogsSummaryAtVerbosity();

    // ICLoader::deserializeAndLoad()'s own nesting-depth guard (the blob-cache
    // path's counterpart to loadFileDirectly()'s identical-purpose check)
    void testDeserializeAndLoadEnforcesNestingDepthLimit();
};
