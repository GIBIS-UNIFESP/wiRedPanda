// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestDisplays : public QObject
{
    Q_OBJECT

private slots:
    // Display_7 Tests (3 tests)
    void testDisplay7Configuration();
    void testDisplay7SegmentControl();
    void testDisplay7PortNames();

    // Display_14 Tests (2 tests)
    void testDisplay14Configuration();
    void testDisplay14SegmentControl();

    // Display_16 Tests (2 tests)
    void testDisplay16Configuration();
    void testDisplay16SegmentControl();

    // Color Tests (1 test)
    void testDisplayColors();

    // Integration Tests (2 tests)
    void testDisplay7InCircuit();
    void testDisplayWithDecoder();

    // Basic Display7 test (migrated from testelements)
    void testDisplay7();

    // Bare-QString color load path (v3.1-4.0)
    void testDisplay14LoadOldFormatBareColor();
    void testDisplay16LoadOldFormatBareColor();

    // Current-format (v4.1+ QMap) save/load round trip
    void testDisplay16SaveLoadCurrentFormat();

    // Lit segments past a custom picture smaller than their box
    void testLitSegmentsPastACustomPictureStayInTheBounds_data();
    void testLitSegmentsPastACustomPictureStayInTheBounds();
    void testRotaryMarksPastACustomPictureStayInTheBounds();

    // A segment's new level repaints the body the presenter lights it on
    void testASegmentsNewLevelRepaintsTheDisplay_data();
    void testASegmentsNewLevelRepaintsTheDisplay();

    /// Each segment shows its own input's value, Unknown and Error each apart from 0, from 1 and from each other, by a
    /// mark, not a hue alone (plan 5, §2.16).
    void testASegmentShowsItsOwnValue_data();
    void testASegmentShowsItsOwnValue();
};
