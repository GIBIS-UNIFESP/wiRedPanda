// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel1DFlipFlop : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    // D Flip-Flop IC tests - sequential design for proper edge-triggered testing
    void testDFlipFlopSequential();
    void testPresetClearOverrideClock();
    void testAsyncPresetClearUnderClockHigh();
    void testPresetClearBothAsserted();
    void testUnconnectedPresetClear();
};
