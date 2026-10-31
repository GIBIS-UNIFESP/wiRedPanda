// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestPort : public QObject
{
    Q_OBJECT

private slots:

    void testPortHasNoTooltip();
    void testPortHoverState();

    // Regression: F18 — setInputs must keep index() == vector position
    void testSetInputsReindexesPorts();

    void testPortCurrentPenTracksStatusColor();

    void testEachKindDrawsItsGlyph();
    void testNameGetterSetter();
    void testDefaultValueGetterSetter();
    void testDefaultSetWhileConnectedLeavesTheInputOnItsWire();
    void testIsRequiredGetterSetter();
    void testGlobalIndexForInputVsOutputPort();
    void testMakeSerialIdPacksElementBaseAndGlobalIndex();
    void testSetElementBindsAccessor();
    void testAttachConnectionIsIdempotent();
    void testDetachConnectionRemovesFromListAndClearsPortReference();
    void testIsConnectedTrueOnlyForPortsSharingAConnection();
    void testInputPortIsValidRequiredVsOptionalUnconnected();
    void testOutputPortIsValidAlwaysTrueRegardlessOfConnections();
    void testHoverEnterAndLeaveChangeBrush();
    void testFanOutGrowsLinearly();
    void testConnectionIndexAcrossTheLimit();
};
