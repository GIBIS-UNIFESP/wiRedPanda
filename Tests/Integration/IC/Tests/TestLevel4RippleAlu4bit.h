// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel4RippleALU4Bit : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    // ADD operation tests
    void testAluAdd_data();
    void testAluAdd();

    // AND operation tests
    void testAluAnd_data();
    void testAluAnd();

    // OR operation tests
    void testAluOr_data();
    void testAluOr();

    // SUB operation tests
    void testAluSub_data();
    void testAluSub();

    // Result + carry-chain verification across all operations
    void testAluResultAndCarry_data();
    void testAluResultAndCarry();

    // CarryIn/SubCarryIn are wired to real, independently-settable switches but every test
    // above only ever exercises the fixed CarryIn=0/SubCarryIn=1 operating point.
    void testCarryInAndSubCarryInVariations_data();
    void testCarryInAndSubCarryInVariations();
    void testUnconnectedCarryInputs();
};
