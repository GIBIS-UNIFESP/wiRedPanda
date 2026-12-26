// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestArrow : public QObject
{
    Q_OBJECT

private slots:
    void testDefaults();
    void testEndsOffTheGrid();
    void testHeldOnlyNearTheLine();
    void testLabelBesideTheLine();
    void testDrawnFromTheElementPalette();
    void testDrawnUpwards();
    void testClickWhileDrawing();
    void testCancelDrawing();
    void testDropPlacesIt();
    void testDragAnEnd();
    void testDragMovesIt();
    void testRotate();
    void testFlip();
    void testRotateWithOtherElements();
    void testMovesWithAFrame();
    void testSaveAndLoad();
    void testOldLines_data();
    void testOldLines();
    void testOldLinesFromBeforeProperties();
    void testInvalidPropertiesAreCorrected();
    void testShortcuts();
    void testPropertyPanel();
    void testPaint();
};
