// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestLED : public QObject
{
    Q_OBJECT

private slots:
    // Constructor and configuration tests
    void testConstructorInitialization();
    void testPortConfiguration();
    void testInputPortNames();

    // Color management tests
    void testDefaultColor();
    void testSetColorWhite();
    void testSetColorRed();
    void testSetColorGreen();
    void testSetColorBlue();
    void testSetColorPurple();
    void testGetColor();

    // Shown slot tests
    void testShownSlotSingleInput();
    void testShownSlotTwoInputs();
    void testShownSlotThreeInputs();
    void testShownSlotFourInputs();
    void testShownSlotWithTwoDriversOnAnInput();

    // Port properties tests
    void testUpdatePortsProperties();
    void testPortNamesAfterUpdate();
    void testHasColorsProperty();

    // Serialization tests
    void testSaveColor();
    void testLoadColorOldVersion();
    void testLoadColorNewVersion();
    void testLoadColorDefault();

    // Generic properties tests
    void testGenericProperties();

    // Appearance tests
    void testAppearanceStates();
    void testAppearancePreviewPixmap();
    void testSetAppearanceDefault();
    void testSetAppearanceWithAbsolutePathNoContextDir();
    void testSetAppearanceWithNonExistentFileShowsTheDefault();
    void testSetAppearanceWithoutSavedProjectLoadsPixmap();
    void testACustomPictureSetAfterAnotherColourShowsAtOnce();
};
