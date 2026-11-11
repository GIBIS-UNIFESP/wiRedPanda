// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/**
 * \brief The reference simulator's hand-written cases (plan 5, §4.4), each derived from the spec by hand: power-on and
 * the kernels, memory and rounds, and pulses.
 */
class TestReferenceSimulator : public QObject
{
    Q_OBJECT

private slots:
    // Power-on and kernels
    void testPowerOnFabricatesNoEdge();
    void testInvalidInputIsReadBothWays();
    void testOneCauseTakingAClockFromActiveToUnknownHolds();
    void testTwoCausesThatEachTakeAClockToUnknownKeepIt();
    void testClockUnknownThenActiveMayRise();
    void testTagChangeIsNoEvent();

    // Memory and rounds
    void testFlipFlopSamplesTheValueSettledAtItsEdge();
    void testShiftRegisterShiftsByOnePerEdge();
    void testRippleCounterRipplesWithinOneInstant();
    void testNodeEvaluatesOncePerOrderOfItsEvents();
    void testOneSwitchReachingAnAndByTwoPathsMakesNoPulse();
    void testMemoryStoresWhatEveryOrderAgreesOn();

    // Pulses
    void testPulsingClockMayRiseAtAnyStep();
    void testDataPulseMeetsAnEdgeInItsTick();
    void testAndPassesAPulseOnceItsOtherInputRises();
    void testPulseThatMovesAGateMakesItPulse();
};
