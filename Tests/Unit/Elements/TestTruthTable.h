// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestTruthTable : public QObject
{
    Q_OBJECT

private slots:
    // Constructor and configuration tests
    void testConstructorInitialization();
    void testInputPortNames();
    void testOutputPortNames();
    void testPortConfiguration();

    // Key management tests
    void testKeyInitialization();
    void testSetKey();
    void testSetKeyEnforcesSizeInvariant();
    void testKeyAccess();
    void testKeyBitArray();

    // Port properties tests
    void testUpdatePortsProperties();
    void testInputPortPositioning();
    void testOutputPortPositioning();

    // Serialization tests
    void testSaveKey();
    void testLoadKeyVersion42();
    void testLoadKeyOldVersion();

    // Rendering under rotation
    void testRotationKeepsTheFootprint();
    void testRotatedIconStaysUpright();
    void testPaintingSelected();

    // Interaction / simulation edge cases
    void testMouseDoubleClickRequestsEditor();
    void testDisconnectedInputsAreUnknown();
    void testEachOutputReadsTheRowItsInputsName();
    void testTheLastRowOfTheLastOutputIsTheTablesLastBit();

    // Rotation/flip pivot on a "big" TruthTable (ports extend past the 64x64 body)
    void testBigPivotsAtBoundingRectCenter();
    void testBigRotationDoesNotDriftInScene();
    void testBigFlipDoesNotDriftInScene();
};
