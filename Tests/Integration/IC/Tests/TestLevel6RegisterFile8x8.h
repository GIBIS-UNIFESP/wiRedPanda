// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel6RegisterFile8X8 : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    void testRegisterFile_data();
    void testRegisterFile();

    void testRegisterFileStructure();

    void testMultiAddressStorage();
    void testDualReadPortsDifferentAddresses();
    void testWriteEnableLowKeepsRegisters();
};
