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

    void testTheGlyphTellsAnInputFromAnOutput();
    void testNameGetterSetter();
    void testDefaultValueGetterSetter();
    void testDefaultSetWhileConnectedLeavesTheInputOnItsWire();
    void testDefaultSetAgainLeavesAnOutputAtItsValue();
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

    // A port attaches, detaches and drops its wires in time linear in them, through an index kept past a limit.
    void testFanOutGrowsLinearly_data();
    void testFanOutGrowsLinearly();
    void testConnectionIndexAcrossTheLimit();
};
