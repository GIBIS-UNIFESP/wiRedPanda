// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel1JkFlipFlop.h"

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::inputStatus;
using CPUTestUtils::loadBuildingBlockIC;

// ============================================================
// JK Flip-Flop IC Tests
// ============================================================
//
// Inputs: J, K, Clock, Preset (active LOW), Clear (active LOW)
// Outputs: Q, Q_bar
//
// Classic pulse-triggered master-slave JK (7476-style, F55): the master
// samples J/K (with slave feedback) while Clock=1; Q changes on the FALLING
// edge, i.e. by the end of a full clock pulse:
//   J=0, K=0 -> Hold (Q unchanged)
//   J=0, K=1 -> Reset (Q=0)
//   J=1, K=0 -> Set (Q=1)
//   J=1, K=1 -> Toggle (Q inverts)
//
// Async controls (active LOW, override clock, forced into BOTH latches):
//   Preset=0 -> Q=1 (asynchronous set)
//   Clear=0  -> Q=0 (asynchronous clear)

struct JkFlipFlopFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    Element *jIn = nullptr, *kIn = nullptr, *clockIn = nullptr;
    Element *presetIn = nullptr, *clearIn = nullptr;
    Element *ledQ = nullptr, *ledQBar = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        jIn = ElementFactory::buildElement(ElementType::InputSwitch);
        kIn = ElementFactory::buildElement(ElementType::InputSwitch);
        clockIn = ElementFactory::buildElement(ElementType::InputSwitch);
        presetIn = ElementFactory::buildElement(ElementType::InputSwitch);
        clearIn = ElementFactory::buildElement(ElementType::InputSwitch);
        ledQ = ElementFactory::buildElement(ElementType::Led);
        ledQBar = ElementFactory::buildElement(ElementType::Led);

        builder.add(jIn, kIn, clockIn, presetIn, clearIn, ledQ, ledQBar);

        ic = loadBuildingBlockIC("level1_jk_flip_flop.panda");
        builder.add(ic);

        builder.connect(jIn, 0, ic, "J");
        builder.connect(kIn, 0, ic, "K");
        builder.connect(clockIn, 0, ic, "Clock");
        builder.connect(presetIn, 0, ic, "Preset");
        builder.connect(clearIn, 0, ic, "Clear");
        builder.connect(ic, "Q", ledQ, 0);
        builder.connect(ic, "Q_bar", ledQBar, 0);

        presetIn->setOn(true);
        clearIn->setOn(true);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }

    void clockPulse()
    {
        clockIn->setOn(true);
        sim->update();
        clockIn->setOn(false);
        sim->update();
    }

    Status q() { return inputStatus(ledQ); }
    Status qBar() { return inputStatus(ledQBar); }

    void resetToKnownState()
    {
        // Q powers on Unknown, and the gate-built master-slave stays Unknown through a clock pulse (ternary simulation
        // cannot see that J=0, K=1 holds Q at 0 from an Unknown state), so the known state comes from the asynchronous
        // clear, which forces the latches
        presetIn->setOn(true);
        clearIn->setOn(false);
        sim->update();
        jIn->setOn(false);
        kIn->setOn(true);
        clearIn->setOn(true);
        clockPulse();
    }
};

static std::unique_ptr<JkFlipFlopFixture> s_level1JkFlipFlop;

void TestLevel1JKFlipFlop::initTestCase()
{
    s_level1JkFlipFlop = std::make_unique<JkFlipFlopFixture>();
    QVERIFY(s_level1JkFlipFlop->build());
}

void TestLevel1JKFlipFlop::cleanupTestCase()
{
    s_level1JkFlipFlop.reset();
}

void TestLevel1JKFlipFlop::cleanup()
{
    if (s_level1JkFlipFlop && s_level1JkFlipFlop->sim) {
        s_level1JkFlipFlop->sim->restart();
        s_level1JkFlipFlop->sim->update();
    }
}

void TestLevel1JKFlipFlop::testResetAndSet()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Reset: J=0, K=1 -> Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Confirm Q stays 0 on another reset pulse
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Set: J=1, K=0 -> Q=1
    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Confirm Q stays 1 on another set pulse
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Reset again: J=0, K=1 -> Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);
}

void TestLevel1JKFlipFlop::testHold()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // First reset to known state: Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);

    // Hold: J=0, K=0 -> Q stays 0
    f.jIn->setOn(false);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Set to Q=1
    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);

    // Hold: J=0, K=0 -> Q stays 1
    f.jIn->setOn(false);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);
}

void TestLevel1JKFlipFlop::testToggle()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Reset to known state: Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);

    // Toggle: J=1, K=1 -> Q flips to 1
    f.jIn->setOn(true);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Toggle again: J=1, K=1 -> Q flips back to 0
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Toggle once more: Q=1
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);
}

// Q must not change while the clock is held high, even if J/K flip during
// the high phase — the slave is locked until the falling edge. (Before F55
// the slave was transparent during CLK=1, so J/K changes leaked straight
// to Q.)
void TestLevel1JKFlipFlop::testHoldDuringClockHigh()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Reset to known state: Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);

    // Raise the clock with J=1, K=0: the master samples, but Q holds
    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.clockIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Flip J/K mid-high-phase: Q must still hold (output only moves on the
    // falling edge; the master may catch pulses — textbook MS behavior)
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);

    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);

    // Falling edge: the set command present during the high phase lands
    f.clockIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);
}

void TestLevel1JKFlipFlop::testAsyncPreset()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Reset to known state: Q=0
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);

    // Async preset: Preset=0 -> Q forced to 1 without clock
    f.presetIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Release preset: Q should hold at 1
    f.presetIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
}

void TestLevel1JKFlipFlop::testAsyncClear()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Initialize to known state: reset first, then set
    f.jIn->setOn(false);
    f.kIn->setOn(true);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);

    // Now set: Q=1
    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);

    // Async clear: Clear=0 -> Q forced to 0 without clock
    f.clearIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Release clear: Q should hold at 0
    f.clearIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
}

void TestLevel1JKFlipFlop::testPresetClearOverrideClock()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();

    // Set J=1, K=0 so a clock edge would normally set Q=1
    f.jIn->setOn(true);
    f.kIn->setOn(false);

    // But assert Clear=0 -> Q forced to 0 regardless
    f.clearIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    // Release clear, assert Preset=0 -> Q forced to 1
    f.clearIn->setOn(true);
    f.presetIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Release preset, normal operation resumes
    f.presetIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
}

// Async Preset/Clear asserted *while the clock is held HIGH*, then carried
// through the falling edge (F65). For the JK, Clock=1 opens the MASTER and
// locks the slave — the opposite phase from the D-FF. So the async injection
// must force the slave directly (visible immediately) AND force the master
// (F56 dual-latch injection), otherwise the master would carry a stale value
// that corrupts Q on the falling-edge transfer. With J=K=0 there is no
// competing command, so the forced value must survive the edge.
void TestLevel1JKFlipFlop::testAsyncPresetClearUnderClockHigh()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();   // Q=0, clock low

    // Hold Clock HIGH, J=K=0 (hold) — master transparent, slave locked
    f.jIn->setOn(false);
    f.kIn->setOn(false);
    f.clockIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);

    // Assert Preset while Clock=1 -> Q forced to 1 immediately
    f.presetIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Release Preset, Clock still HIGH -> Q holds 1 (slave locked)
    f.presetIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);

    // Falling edge with J=K=0: the master was preset too, so the transfer
    // keeps Q=1 (a slave-only force would let a stale master corrupt Q here)
    f.clockIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Symmetric Clear branch: set Q=1, hold Clock HIGH, clear, ride the edge
    f.jIn->setOn(true);
    f.kIn->setOn(false);
    f.clockPulse();
    QCOMPARE(f.q(), Status::Active);

    f.jIn->setOn(false);
    f.kIn->setOn(false);
    f.clockIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);

    f.clearIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);

    f.clearIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);

    f.clockIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);
}

// Preset AND Clear asserted simultaneously — the documented "don't" input.
// Deterministic, not undefined: both injection ORs go HIGH in both latches, so
// both slave NORs are LOW -> Q=Q_bar=0. Pins that defined output and confirms a
// clean resolution when one control is released.
void TestLevel1JKFlipFlop::testPresetClearBothAsserted()
{
    auto &f = *s_level1JkFlipFlop;
    f.resetToKnownState();   // clock low

    f.jIn->setOn(false);
    f.kIn->setOn(false);
    f.clockIn->setOn(false);
    f.presetIn->setOn(false);
    f.clearIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Release Clear (Preset still asserted): Preset wins -> Q=1
    f.clearIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Active);
    QCOMPARE(f.qBar(), Status::Inactive);

    // Re-assert both, then release Preset: Clear wins -> Q=0
    f.clearIn->setOn(false);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Inactive);
    f.presetIn->setOn(true);
    f.sim->update();
    QCOMPARE(f.q(), Status::Inactive);
    QCOMPARE(f.qBar(), Status::Active);
}
