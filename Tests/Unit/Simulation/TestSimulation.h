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

    /// A clock that is high when a circuit opens, or restarts, is no edge: each flip-flop starts at Q = 0.
    void testFlipFlopStartsWithoutAnEdge_data();
    void testFlipFlopStartsWithoutAnEdge();

    /// A clock that moves only while the gates before it settle, within one tick, is no edge either.
    void testClockThatMovesWhileGatesSettleIsNoEdge();

    /// A structural edit keeps each clock's level and phase and starts only new clocks; a restart starts them all.
    void testClockBuiltWhileStoppedStartsWithTheSimulation();
    void testRebuildKeepsClockPhase();

    /// A rebuild keeps the outputs of the elements it keeps, so a flip-flop keeps its Q; a restart starts it afresh.
    void testRebuildKeepsFlipFlopState_data();
    void testRebuildKeepsFlipFlopState();

    /// Only known levels are kept: a loop left Unknown by an unwired input settles once the input is wired.
    void testRebuildSettlesALoopLeftUnknown();

    /// A node put on a wire starts with the level of the wire, so a latch of gates that the wire belongs to holds.
    void testSplitWireKeepsALatch_data();
    void testSplitWireKeepsALatch();
};
