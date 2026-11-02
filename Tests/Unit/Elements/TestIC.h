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

    // Element::mouseDoubleClickEvent() (added for #7/#38 inline rename) must never
    // shadow IC's own double-click override -- ordinary virtual dispatch should guarantee
    // this, but it's asserted directly rather than assumed.
    void testDoubleClickOpensSubCircuitNotInlineEditor();

    // An IC whose definition has not loaded
    void testAnUnloadedIcTurnsAboutItsFootprint();
    void testAnUnloadedIcIsDrawnAsAnEmptyPackage();

    // ICSimulation's empty-IC and disconnected-input guards
    void testUnloadedIcSimulationMethodsAreNoOps();
    void testLoadedIcWithDisconnectedInputIsUnknown();

    // ICRenderer's non-finite/degenerate-geometry defense-in-depth guards
    void testGeneratePreviewPixmapWithNonFiniteBoundsIsNoOp();
    void testGeneratePreviewPixmapWithANaNOriginIsNoOp();
    void testGeneratePreviewPixmapWithDegenerateAspectRatioIsEmpty();
    void testGeneratePreviewPixmapScalesAnExtentBeyondIntRange();
    void testAPreviewShowsTheDefaultForAPictureThatIsGone();
    void testAPreviewShowsTheDefaultForAPictureOneICDeeperThatIsGone();
    void testAPreviewRendersOnlyWhenShown();
    void testPinNameIsDerivedAndShowsTheCurrentLanguage();
    void testPortableSaveHoldsNoTranslatedPinName();
    void testSavedHeaderHoldsNoInterfaceLanguage();
    void testSavedHeaderNamesAreThePinsSourceNames();
    void testPinNamesCarryNoGenericProperties();
    void testEmbeddedICPinNamesAreDerivedToo();
    void testAnOlderFileKeepsItsPinsOrderByPosition();
    void testLoadSnapsEveryElementToTheGrid();
    void testASavedOrderGivesThePinsOrder();
    void testASavedOrderIsKeptOnSave();
    void testAMovedPinIsPlacedByItsPositionAtSave();
    void testANewPinIsInsertedByPosition();
    void testLoadGrowsLinearlyInICs();

    // ICPreviewPopup::executeShow() and showForIC()'s remaining branches
    void testShowForIcNullIcIsNoOp();
    void testShowForIcImmediateWhenAlreadyVisible();
    void testExecuteShowWithNullPendingIcIsNoOp();
    void testExecuteShowWithEmptyTitleAndNullPreviewHides();
    void testPreviewOfAnOversizedDefinitionIsNotReadAgain();
    void testExecuteShowWithTitleAndPreviewShowsBoth();
    void testExecuteShowWithTitleButNullPreviewHidesImageOnly();
    void testEnterEventCancelsHide();
    void testLeaveEventSchedulesHide();

    // IC::loadState()'s stale-portMap-key eviction (fuzz-hardening: reload shrinks port count)
    void testReloadWithFewerPortsEvictsStalePortMapKeys();

    // hoverEnterEvent()/hoverMoveEvent()'s "cursor over a port" branch
    void testHoverOverPortRequestsPreviewHide();
    void testHoverOverTheBodyAsksForAPreviewAndFollowsThePointer();
    void testHoverFromOneICToAnotherHidesTheFirst();
    void testHoverLooksThroughOtherElementsToAnIC();
    void testHoverWaitsWhileAButtonIsDown();
    void testAPressOverAnICHoversIt();
    void testLeavingTheViewHidesThePreview();
    void testARemovedICIsForgottenWithoutAHide();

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
    void testAFileWithoutAnOrderGivesAMultiPortElementsPinsInPortOrder();

    // loadBoundaryPorts()'s summary qCDebug, only emitted at verbosity >= 4
    void testLoadBoundaryPortsLogsSummaryAtVerbosity();

    // ICLoader::deserializeAndLoad()'s own nesting-depth guard (the blob-cache
    // path's counterpart to loadFileDirectly()'s identical-purpose check)
    void testDeserializeAndLoadEnforcesNestingDepthLimit();
};
