// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// Runs every bundled example circuit and checks that it does what it is there to show.
/// TestFiles only checks that they load, which a counter that no longer counts passes too.
class TestExamples : public QObject
{
    Q_OBJECT

private slots:
    /// A new example must get a test here.
    void testEveryExampleHasATest();

    void testInput();
    void testDecoder();
    void testMuxDemux();
    void testNested();
    void testWirelessNodes();
    void testDisplay3Bits();
    void testDisplay4Bits();

    void testDLatch();
    void testDFlipFlop();
    void testDFlipFlopMasterSlave();
    void testDFlipFlop2();
    void testJKFlipFlop();
    void testTFlipFlop();

    void testCounter();
    void testDisplay3BitsCounter();
    void testDisplay4BitsCounter();
    void testIC();
    void testNotes();

    void testRegister();
    void testSerialize();
    void testSequential();
    void testTrafficLights();

    void testWelcome();
    void testFlappyPanda();
    void testSmallCpu();
    void testPandaSays();
    void testGameOfLife();
    void testElevator();
    void testTicTacToe();
    void testParkingLot();
    void testQuizBuzzer();
    void testWaterTank();
    void testRailwayCrossing();
    void testHouseAlarm();
    void testMusicBox();
    void testRockPaperScissors();
    void testReactionTimer();
    void testBambooCatch();
    void testVendingMachine();
    void testSortingMachine();
    void testSafe();
    void testWashingMachine();
    void testStopwatch();
    void testMicrowave();
    void testDigitalClock();
    void testGoodNight();
    void testMessageSign();
    void testPandaRace();
    void testSecretMessages();
    void testPandaRun();
    void testMemoryCards();
};
