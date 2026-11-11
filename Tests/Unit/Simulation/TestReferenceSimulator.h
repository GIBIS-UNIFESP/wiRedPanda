// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/**
 * \brief The reference simulator's hand-written cases (plan 5, §4.4), each derived from the spec by hand: power-on and
 * the kernels, memory and rounds, pulses, latches and loops, divergence, trips and the round budget, time, and settles,
 * locks and rebuilds. Every case with a loop or an oscillation runs its instants under a timeout.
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

    // Latches and loops
    void testLatchReleasedFromBothSidesSettlesToUnknown();
    void testCrossCoupledLatchSetsAndHolds();
    void testFreeRunningRingSettlesToUnknown();
    void testLoopThatEveryOrderSettlesToALevelKeepsIt();
    void testOneEventReachingALoopByTwoPathsReadsUnknown();
    void testLoopPastFiveEventsFollowsTheSubsetsOfItsEvents();
    void testLoopPastTheWorkLimitTakesTheOrdersWithAAlone();
    void testLoopPastBothLimitsTakesTheFallback();
    void testLoopWithMoreThanFourMovingInputsTakesTheFallback();

    // Memory and rounds, through loops
    void testTwoSwitchesReleasedAtOnceRaceIntoANorLatch();
    void testGateBuiltRegisterClockingAnElementSamplesItsOldOutput();
    void testLevel1JkComponentResetsAndHoldsAndRacesToSet();
    void testGateBuiltCounterRacesAtItsFirstEdge();
    void testGateBuiltRegisterWithAHoldMuxHoldsOnCleanEdges();

    // Pulses and divergence
    void testLoopTransientReachesAFlipFlop();
    void testLatchPassesAPulseOnToAFlipFlop();
    void testDivergentUnknownIsOneLevelPerOrderInLaterRounds();
    void testGateMarksAnUnknownThatADivergentInputCanDecide();
    void testMemoryTakesEachLevelOfADivergentInputForAWholeBranch();
    void testFallbackPulsesWhatAMakesUnknown();

    // Trips and the budget
    void testLatchFeedingItselfTripsThroughItsSamples();
    void testFlipFlopDrivenByItsOwnOutputsTrips();
    void testLatchedPulseThatComesBackTrips();
    void testTripLetsTheLogicSettleBeforeMemorySamplesIt();
    void testRoundBudgetStopsAnInstantWithItsPublicationsInFlight();

    // Time
    void testClockDelayIsAPhase();
    void testFunctionalClockTogglesAfterMoreThanItsHalfPeriod();
    void testTemporalClockEdgesFallOnItsPhaseGrid();
    void testSpeedDoesNotChangeWhatAClockDoes();
    void testFunctionalChangeTakesItsTimeBetweenEdges();
    void testTemporalTickRunsTheUsersChangesBeforeTheEdgesDueAtItsStart();
    void testTemporalStartWithNoChangeDueRunsNoInstant();
    void testOnlyTheChangedSourcesAreSeeded();
    void testRingWithDelaysOscillatesInSimulatedTime();
    void testPulseShorterThanTheDelayIsSwallowed();
    void testNewerResultSupersedesAPendingOne();
    void testDelayedDataPathMissesTheEdge();
    void testDelayedPublicationTiedWithAnInputChangeShowsTheirMerge();
    void testTieThePassFindsRunsThePassAgain();
    void testTieFromUnknownPublishesAPulse();
    void testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge();
    void testSourceSeededBackToItsPublishedLevelDropsItsPendingChange();

    // Settles, locks and copies
    void testSettleRunsWhileAnInstantIsDueAndHoldsTheClocks();
    void testSettleStopsAtItsBudget();
    void testSettleSamplesAFreshMemoryNode();
    void testSettleHoldMovesALockedClocksGridLikeAnUnlockedOnes();
    void testUnlockDropsAnOddAndAnEvenNumberOfMissedEdges();
    void testUnlockAtAnEdgeTimeRunsThatEdge();
    void testCopyResumesWithItsPublicationsInFlight();

    // Rebuilds and the mode switch
    void testModeSwitchKeepsEveryValue();
    void testRebuildKeepsTheStateOfSurvivingNodesAndFabricatesNoEdge();
    void testGateThatLosesAnInputKeepsItsOutput();
    void testIcInstanceKeepsItsStateAcrossARebuildAndAReloadThatKeepsItsDefinition();
    void testNewCombinationalNodeStartsAtItsResultAgainstThePublishedValues();
    void testMorphedNodeStartsFresh();
};
