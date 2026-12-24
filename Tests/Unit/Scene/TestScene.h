// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestScene : public QObject
{
    Q_OBJECT

private slots:
    // Lifecycle
    void initTestCase();
    void cleanup();
    void cleanupTestCase();

    // Element management
    void testAddElement();
    void testRemoveElement();
    void testElementQuery();
    void testElementsInRect();
    void testConnectionsQuery();

    // Item queries
    void testItemsAtPoint();
    void testItemsAt();

    // Selection
    void testSelectAll();
    void testSelectedElements();
    void testClearSelection();

    // Bounds
    void testSceneBounds();

    // Special cases
    void testEmptyScene();

    void testCopySingleElement();
    void testCopyMultipleElements();
    void testCutElement();
    void testPasteElement();
    void testPasteMultipleTimes();
    void testCopyPasteEmptySelection();

    void testRotateRight();
    void testRotateLeft();
    void testMultipleRotations();
    void testFlipHorizontal();
    void testFlipVertically();
    void testRotateWithConnections();

    void testDeleteSingleElement();
    void testDeleteMultipleElements();
    void testDeleteWithConnections();

    void testUndoDelete();
    void testRedoDelete();
    void testUndoRotation();

    void testNextElementType();
    void testPrevElementType();
    void testElementMorphingWithConnections();
    void testElementMorphingPropertyPreservation();
    void testPropertyCycleFrequency();
    void testPropertyCycleColor();
    void testPropertyCycleAudio();
    void testMorphingMultipleElements();

    void testShowGatesToggle();
    void testShowWiresToggle();
    void testGateVisibilityStateTracking();
    void testWireVisibilityStateTracking();
    void testShowGatesWithMultipleElements();
    void testShowWiresWithMultipleConnections();
    void testShowWiresTogglesNodeVisibility();
    void testLastIdTracksHighestAssignedId();

    // InlineLabelEditor: null-element guard, commit-previous-on-restart, and the
    // empty-label bounding-rect fallback
    void testInlineLabelEditorStartWithNullElementIsNoOp();
    void testInlineLabelEditorStartWhileEditingCommitsPrevious();
    void testInlineLabelEditorEmptyLabelUsesElementBoundingRectFallback();
    void testInlineLabelEditorRefusesADuplicateTxLabel();
    void testInlineLabelEditorRelabelsAnICWithoutReadingItsFile();

    // What arrives with two Tx nodes on one channel comes in as it is, and the channel is named
    void testDuplicateTxLabelsNamesWhatArrived();
    void testPasteReportsDuplicateTxLabels();
    void testPasteOfAnICWhoseFileIsGonePastesTheIC();
    void testDuplicateReportsDuplicateTxLabels();
    void testCloneDragReportsDuplicateTxLabels();

    void testPressOnTheEditedElementMakesOneUndoStep();
    void testPressInsideTheInlineLabelEditorKeepsItOpen();
    void testKeysTypedInTheInlineLabelEditorAreText();
    void testAButtonHeldByItsKeyIsReleasedInTheInlineLabelEditor();

    // The rule against two Tx nodes on one channel, which the editors of a label or a mode ask
    void testDuplicateTxLabel_data();
    void testDuplicateTxLabel();

    // ClipboardManager: no-selection no-ops, and legacy clipboard mime-type fallbacks
    void testCutWithNoSelectionClearsClipboard();
    void testCloneDragWithNoSelectionIsNoOp();
    void testDuplicateWithNoSelectionIsNoOp();
    void testPasteLegacyUnversionedBlobRegistryFormat();
    void testPasteClipboardLegacyItemFormat();
    void testPasteOfUnreadableItemsChangesNothing();
    void testPasteOfUnreadableBlobChangesNothing();
    void testPasteOfAWireWhoseFarEndIsNotCopiedAddsNoWire();
    void testUndoOfAPasteMakesNoWholeSceneQueryPerItem();
    void testUndoOfAPasteGrowsLinearly();
    void testNoItemMakesEveryMoveWalkTheScene();

    // Whatever acts on a selection acts in id order
    void testSelectionAccessorsAnswerInIdOrder();
    void testDuplicateNumbersTheCopiesInIdOrder();
    void testDeleteUndoRestoresInIdOrder();
    void testDistributeKeepsTiesInIdOrder_data();
    void testDistributeKeepsTiesInIdOrder();

    // ============================================================
    // Stacking Order Tests: an item restored with its id is back at its place among its own kind
    // ============================================================
    void testUndoRestoresTheBottomElementAtTheBottom_data();
    void testUndoRestoresTheBottomElementAtTheBottom();
    void testDeleteUndoKeepsTheStackingOrder();
    void testNextOfKindSkipsItemsThatLeftTheRegistry();

    // ============================================================
    // Topological Sort Tests (4 tests)
    // ============================================================
    void testSortSimpleChain();
    void testSortMultipleChains();
    void testSortCycleDetection();
    void testSortDisconnectedComponents();
    void testSortGrowsLinearlyInAFanOut();

    // Regression: C7 — forgetItemId drops registry entry without delete
    void testForgetItemIdC7();

    // Regression: WIREDPANDA-HC — drainConnections must clean the registry
    void testDrainConnectionsCleansRegistryHC();

    // Regression: F4 — paste gate must accept every format paste() reads
    void testClipboardCanPasteMatchesPasteFormats();
    void testBuildDragImageClampsExtremeSelectionExtent();
    void testBuildDragImageClampsAnExtentBeyondIntRange_data();
    void testBuildDragImageClampsAnExtentBeyondIntRange();
    void testGridIsNotDrawnBeyondIntRange();

    // Regression: WIREDPANDA-KS — port/orientation geometry changes must reindex the scene BSP tree
    void testGeometryChangeKeepsSceneIndexConsistentKS();

    // Regression (#44): a held trigger key must fire once — auto-repeat presses must not
    // oscillate a latched InputSwitch.
    void testKeyTriggerIgnoresAutoRepeat();

    // Arrow keys nudge the selection by a grid step (Shift = larger), undoable.
    void testArrowKeyNudgesSelection();

    // #12: a .panda file dropped from the file manager is recognised for opening.
    void testDroppedPandaFileDetection();

    // Scene::mute() must silence every AudioOutputElement subclass (Buzzer and AudioBox),
    // not just Buzzer -- otherwise an AudioBox keeps playing audibly through a simulation pause.
    void testMuteSilencesAllAudioOutputElements();

    // Adaptive wire antialiasing: measured over-budget passes degrade (debounced), and
    // quality returns only via idle or sustained deep headroom -- never because the
    // degraded renderer merely measures "fast enough" (binary-knob oscillation).
    void testWireAntialiasingDegradesOnSlowPassesAndRestores();

    // portAt(): the bounding-box fast path used by hover/tooltip/wire-completion must
    // find ports (exactly and within the 4 px slop) and nothing else.
    void testPortAtFindsPortsOnly();

    // resizeScene() quantizes the scene rect so small interaction steps yield
    // bit-identical rects -- any changed rect makes Qt's BSP index re-insert every item.
    void testResizeSceneQuantizesSceneRect();

    // The scene rect holds the circuit, not the scene's interface items, and an empty circuit leaves it as it is.
    void testResizeSceneIgnoresARubberBandOutsideTheCircuit();
    void testCircuitBoundsHoldAnElementsLabel();
    void testCircuitBoundsLeaveOutAPortsHoverLabel();
    void testResizeSceneWithoutAViewKeepsTheSceneRectOfAnEmptyCircuit();

    // The cached bounds follow every command that only places elements, and its undo.
    void testCachedBoundsFollowPlacementCommands_data();
    void testCachedBoundsFollowPlacementCommands();

    // SceneInteraction, driven through Scene's real mouse-event pipeline (it has no public
    // accessor of its own, so it's only reachable this way -- see the port-hover tests above
    // for the same "no accessor, exercised via Scene" shape).
    void testCtrlClickTogglesElementSelection();
    void testPressOnPortWhileWireInProgressCompletesConnection();
    void testPressOnEmptyInputPortStartsWireFromInput();
    void testPressOnOccupiedInputPortDetachesWire();
    void testRightClickOnElementOpensContextMenu();
    void testDraggingElementPastTimerThresholdEnsuresVisible();
    void testDraggingElementInACentredSceneKeepsTheViewStill();
    void testADragNeverShrinksTheSceneRect();
    void testCtrlDoubleClickOnWireDoesNotInsertNode();
    void testDoubleClickOnConnectedWireInsertsSplitNode();

    // Scene.cpp's own remaining gaps (mostly reached via the friend seam added above,
    // for protected/private overrides QCoreApplication::sendEvent() can't reach directly).
    void testAddItemWithNullItemIsNoOp();
    void testRemoveItemWithNullItemIsNoOp();
    void testConnectionsReturnsRealConnections();
    void testUpdateThemeUpdatesConnectionTheme();
    void testCheckWireIdleRestoreReArmsWhileStillActive();
    void testCheckWireIdleRestoreRestoresAfterBothWindowsElapse();
    void testRestoreWireAntialiasingIsNoOpWhenAlreadyEnabled();
    void testContextMenuOnSelectedItemEmitsWithoutClearingSelection();
    void testContextMenuOnEmptyCanvasWithNothingToPasteOrSelect();
    void testContextMenuOnEmptyCanvasWithPasteableClipboard();
    void testContextMenuPasteThatDoesNotReadIsReported();
    void testDroppedPandaFileSkipsNonLocalUrls();
    void testDragEnterEventAcceptsSupportedFormat();
    void testDragEnterEventFallsBackForUnsupportedFormat();
    void testDragMoveEventAcceptsSupportedFormat();
    void testDragMoveEventFallsBackForUnsupportedFormat();
    void testDropEventHandlesCloneDragFormat();
    void testDropEventOpensDroppedPandaFile();
    void testNudgeSelectionIgnoresCtrlAndAltModifiers();
    void testKeyReleaseEventReleasesInputButtonTrigger();
    void testEventFilterRemapsShiftClickToCtrlClick();
    void testHelpEventShowsPortHoverLabelsOverPort();
    void testHelpEventShowsTheTopmostItemsText();
    void testHelpEventOverASegmentPortNamesItInTheCurrentLanguage();
    void testElementCountAgreesAfterEveryMutation();
    void testElementCountKeepsAForgottenElement();
    void testUnsortedElementsFollowTheStacking();
    void testUnsortedElementsSkipTheStackingSort();
};
