// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestMinimapWidget : public QObject
{
    Q_OBJECT

private slots:

    void testComputeTransformWideSourceFillsWidget();
    void testComputeTransformTallSourceFillsWidget();
    void testComputeTransformNullScene();
    void testWidgetToSceneTopLeft();
    void testWidgetToSceneCenter();
    void testWidgetToSceneClampsOutOfBoundsX();
    void testWidgetToSceneNullSceneDegradesToOrigin();
    void testAccessibleNameSet(); // #14 accessibility sweep

    // Drag-to-resize / drag-to-move
    void testResizeModeAtEdgesAndCorners();
    void testResizeModeAtInteriorIsNone();
    void testResizeMovesOnlyTheDraggedSides_data();
    void testResizeMovesOnlyTheDraggedSides();
    void testDragPastALimitAndBack();
    void testClickOnAHandleChangesNothing();
    void testMoveHandleRectCoversTopStrip();
    void testIsMoveHandleDetectsTopStripOnly();
    void testMoveStaysInTheCanvas();

    // Visual affordances: hover state driving the handle highlight/cursor.
    void testHoverStateOverCornerSetsResizeCursorAndHighlight();
    void testHoverStateOverMoveStripSetsOpenHandCursorAndHighlight();
    void testHoverStateOverInteriorClearsHighlightAndCursor();

    // Theme
    void testThemeChangeInvalidatesCache();

    void testSizeHint();
    void testPaintEventNoOpWithoutSceneOrView();
    void testPaintEventShowsWholeSceneAtAnyScreenScale_data();
    void testPaintEventShowsWholeSceneAtAnyScreenScale();
    void testCursorForResizeModeMapsEachModeToExpectedCursor();

    // Mouse press
    void testMousePressGuardsNullSceneOrView();
    void testMousePressOnResizeHandleStartsResizing();
    void testMousePressOnMoveHandleStartsMoving();
    void testMousePressElsewhereCentersViewAndStartsDragging();

    void testWheelEventSwallowsEvent();

    // Mouse move
    void testMouseMoveWhileResizingInvalidatesCache();
    void testMouseMoveUpdatesHoverStateWhenNotDragging();
    void testMouseMoveFallsBackToBaseClassWithoutSceneOrView();
    void testMouseMoveWhileDraggingRecentersView();

    // Mouse release
    void testMouseReleaseTellsTheNewPlacement();
    void testMouseReleaseWhileDraggingStopsDragging();
    void testMouseReleaseFallsBackToBaseClassWhenIdle();
};
