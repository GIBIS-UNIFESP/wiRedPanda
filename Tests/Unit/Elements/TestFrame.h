// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestFrame : public QObject
{
    Q_OBJECT

private slots:
    void testDefaultsAndLimits();
    void testTitleTab();
    void testDropStartsTypingTheTitle();
    void testAddedAroundTheSelection();
    void testDragMovesTheContents();
    void testDragWithAltMovesOnlyTheFrame();
    void testDragMovesNestedFrames();
    void testDragLeavesUnselectedElementsOnlyToTheFrame();
    void testHandlesResize();
    void testCoveredHandleBelongsToTheElementAbove();
    void testClickInsideSelects();
    void testSelectionBox();
    void testWiresInsideCanBeSelected();
    void testArrowKeysAndAlignMoveTheContents();
    void testRotateAndFlipWithTheContents();
    void testBackdropFollowsTheFrame();
    void testSaveAndLoad();
    void testInvalidPropertiesAreCorrected();
    void testColorShortcut();
};
