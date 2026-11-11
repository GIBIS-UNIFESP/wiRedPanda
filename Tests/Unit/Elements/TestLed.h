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

    /// A single-input LED shows Unknown and Error each apart from 0 and from 1, in every colour and both themes, by a
    /// mark, not a hue alone (plan 5, §2.16).
    void testUnknownAndErrorShowApartFromLevels_data();
    void testUnknownAndErrorShowApartFromLevels();
    /// An LED of two to four inputs shows its code only when every input is a level; otherwise Unknown, or Error when
    /// every input that is not a level is Error.
    void testAMultiInputLedShowsACodeOnlyOfLevels_data();
    void testAMultiInputLedShowsACodeOnlyOfLevels();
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

    // Appearance tests
    void testAppearanceStates();
    void testAppearancePreviewPixmap();
    void testSetAppearanceDefault();
    void testSetAppearanceWithAbsolutePathNoContextDir();
    void testSetAppearanceWithNonExistentFileShowsTheDefault();
    void testSetAppearanceWithoutSavedProjectLoadsPixmap();
};
