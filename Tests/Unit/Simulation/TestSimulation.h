// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestSimulationUnit : public QObject
{
    Q_OBJECT

private slots:

    void testSimulationWithNoElements();
    void testAddRemoveClockDuringSimulation();
    void testElementRemovalMidSimulation();

    // Regression: B22 — Simulation::start/stop must not emit Sentry breadcrumbs
    void testSimulationStartStopNoBreadcrumbsB22();

    // Regression: Phase 3 must refresh output-port visuals even with no wire attached
    void testUnconnectedOutputPortVisualUpdates();

    void testInitializeReturnsFalseWithNoHost();
    void testInitializeSkipsNullItemsAndFailsWithNoElements();
    void testUpdatePortWithNullPortsAreNoOps();
    void testCollectSequentialElementsSkipsNullElements();
    void testUpdateFlushesPendingVisualsOnLaterIdleTick();

    /// Regression: a flip-flop clocked by another flip-flop must react to the same clock
    /// pulse, not to the next one -- the idle-tick skip used to stop the ripple halfway.
    void testRippleCounterSettlesWithinOneClockLevel();

    /// A SimulationBlocker pause/resume cycle (every UpdateCommand redo/undo, including a
    /// plain InputSwitch click) must not force clocks HIGH or restart their phase.
    void testBlockerCyclePreservesClockLevel();

    void testAGivenTimeSourceStepsTheClocks();

    /// With two Tx nodes on a channel, the simulation and the generators take the one first by position (Y, then X).
    void testTheFirstTxOnAChannelIsTheOneFirstByPosition_data();
    void testTheFirstTxOnAChannelIsTheOneFirstByPosition();

    /// A rebuild after a structural edit keeps each clock's level and phase; a restart starts them afresh.
    void testRebuildKeepsClockLevel();

    /// A rebuild made while the simulation is stopped moves the clocks by the time stopped, as a plain resume does.
    void testRebuildWhileStoppedKeepsClockPhase_data();
    void testRebuildWhileStoppedKeepsClockPhase();

    /// Starting a running simulation again leaves its clocks alone.
    void testStartWhileRunningKeepsClockPhase();

    /// A rebuild keeps the outputs of the elements it keeps, so a flip-flop keeps its Q; a restart starts it afresh.
    void testRebuildKeepsFlipFlopState_data();
    void testRebuildKeepsFlipFlopState();

    /// Only known levels are kept: a loop left Unknown by an unwired input settles once the input is wired.
    void testRebuildSettlesALoopLeftUnknown();

    /// A source's successors are listed in time linear in its wires, each once.
    void testSuccessorGraphGrowsLinearlyInAFanOut();
    void testSuccessorGraphListsASuccessorOnce();
};
