// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel7CPUProgramCounter8Bit : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    // Functional Tests
    void testProgramCounter8Bit();
    void testIncrement();
    void testHold();
    void testLoadBeatsInc();

    // Structure Tests
    void testProgramCounter8BitStructure();
};
