// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel7ALU16Bit : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    void testALU16Bit_data();
    void testALU16Bit();

    // Zero/Sign/CarryOut flags. The 16-bit Zero flag is a distinct AND of the
    // Zero flags of both halves.
    void testFlags16Bit_data();
    void testFlags16Bit();
    void testSubCarryOut();

    // Per-bit lane isolation: a one-hot operand must produce a one-hot result at
    // the same position, proving no bit-lane is cross-wired (e.g. across the
    // byte boundary between the two 8-bit ALU halves).
    void testInputPortIsolation_data();
    void testInputPortIsolation();
    void testOutputPortIsolation_data();
    void testOutputPortIsolation();
};
