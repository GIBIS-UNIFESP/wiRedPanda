// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLevel6StackPointer8Bit : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();

    void testStackPointer_data();
    void testStackPointer();

    void testStackPointerPushPop();
    void testStackPointerReset();
    void testStackPointerControlPriority_data();
    void testStackPointerControlPriority();
    void testStackPointerPushPopWraparound();
};
