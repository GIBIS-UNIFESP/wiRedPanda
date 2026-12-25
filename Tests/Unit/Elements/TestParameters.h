// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// An element's parameters: each type's schema, the store that holds them and how a new value is taken.
class TestParameters : public QObject
{
    Q_OBJECT

private slots:
    // --- The schemas ---
    void testEachTypeHasTheParametersOfItsSchema_data();
    void testEachTypeHasTheParametersOfItsSchema();
    void testEachTypeOffersThePropertiesOfItsParameters_data();
    void testEachTypeOffersThePropertiesOfItsParameters();

    // --- The store ---
    void testTheStoreHoldsItsSchemasDefaults();
    void testTheStoreRefusesWhatItsTypeDoesNotHave();

    // --- Setting a parameter ---
    void testSetParamTakesAValueAsItsSpecDoes();
    void testSetParamRefusesAValueOfAnotherKind();
    void testParameterChangedFollowsEachChangeOnly();

    // --- The inputs ---
    void testAnInputsLevelAndLockAreItsParameters();
    void testANewInputDrivesADefiniteLevel();
    void testARotarysSelectionOutOfRangeIsTheFirst();

    // --- The clock ---
    void testAClocksFrequencyAndDelayAreItsRules();
    void testAClockTicksAtItsFrequency();

    // --- The colours ---
    void testAColourIsAnyNameAndTheLedOffersItWithOneInput();

    // --- The audio outputs ---
    void testAnAudioOutputsFrequencyFileAndVolumeAreItsRules();
    void testAnAudioBoxReportsItsSoundAsItIsWhenAFileOpens();

    // --- The truth table ---
    void testATruthTablesBitsAreAlwaysAWholeTable();

    // --- Files ---
    void testAPortableFileOmitsDefaultsButASnapshotWritesEveryKey();
    void testALoadReadsEachValueFromTheVersionItMeansSomething();
    void testAnOldFilesBareColourIsRead();
    void testAnOlderFilesVolumeIsTheValueItsFloatNamed();
    void testTheVolumesRuleTakesEachFloatOnce();
    void testAnOlderFilesVolumeSavesAsItsDecimal();
    void testEveryLoadDrivesASwitchsLevelAndARotarysSelection();
};
