// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Simulation/TestSimulation.h"

#include <algorithm>

#include <QElapsedTimer>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/SimulationHost.h"
#include "App/Core/StatusOps.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/Clock.h"
#include "App/Element/GraphicElements/DFlipFlop.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/InputVCC.h"
#include "App/Element/GraphicElements/JKFlipFlop.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Nand.h"
#include "App/Element/GraphicElements/Nor.h"
#include "App/Element/GraphicElements/Not.h"
#include "App/Element/GraphicElements/Or.h"
#include "App/Element/IC.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Simulation/SimulationBlocker.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace {
// Minimal SimulationHost stub giving full control over simulationItems() (including
// injecting nullptrs), so Simulation::initialize()'s defensive item-list handling can be
// tested in isolation from a real Scene.
class StubSimulationHost : public SimulationHost
{
public:
    QList<QGraphicsItem *> simulationItems() const override { return m_items; }
    void setMuted(bool muted) override { m_muted = muted; }

    QList<QGraphicsItem *> m_items;
    bool m_muted = false;
};
} // namespace

namespace TestSimulationHelpers {

/// The switches and the LED of a circuit addFlipFlop() built.
struct FlipFlopCircuit {
    InputSwitch *data;
    InputSwitch *clock;
    Led *led;
};

/// Adds to \a scene a D flip-flop between a data and a clock switch and an LED on its Q, labelled so that the scene can
/// be an IC's sub-circuit: the element itself, or the IC of the sub-circuit \a icFile in \a dir unless it is empty.
FlipFlopCircuit addFlipFlop(Scene *scene, const QString &icFile, const QString &dir)
{
    const FlipFlopCircuit circuit{new InputSwitch(), new InputSwitch(), new Led()};
    circuit.data->setLabel("D");
    circuit.clock->setLabel("Clock");
    circuit.clock->setPos(0, 64);
    circuit.led->setLabel("Q");

    CircuitBuilder builder(scene);
    builder.add(circuit.data, circuit.clock, circuit.led);
    if (icFile.isEmpty()) {
        auto *flipFlop = new DFlipFlop();
        builder.add(flipFlop);
        builder.connect(circuit.data, 0, flipFlop, 0);
        builder.connect(circuit.clock, 0, flipFlop, 1);
        builder.connect(flipFlop, 0, circuit.led, 0);
    } else {
        auto *ic = new IC();
        ic->loadFile(icFile, dir);
        builder.add(ic);
        builder.connect(circuit.data, 0, ic, "D");
        builder.connect(circuit.clock, 0, ic, "Clock");
        builder.connect(ic, "Q", circuit.led, 0);
    }
    return circuit;
}

} // namespace TestSimulationHelpers

using TestSimulationHelpers::addFlipFlop;

void TestSimulationUnit::testSimulationWithNoElements()
{
    // Test: Simulation handles empty scene gracefully
    WorkSpace workspace;
    Simulation sim(workspace.scene());

    QVERIFY(!sim.isRunning()); // starts stopped
}

void TestSimulationUnit::testAddRemoveClockDuringSimulation()
{
    // A Clock added to (and later removed from) a RUNNING simulation must be
    // integrated into / dropped from the clock-update list without corrupting
    // the rest of the circuit — the dangling-clock-pointer crash class.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);

    sim->start();
    QVERIFY(sim->isRunning());
    sim->update();

    // Add a wired Clock while the simulation runs.
    auto *clock = new Clock();
    auto *clockLed = new Led();
    scene->addItem(clock);
    scene->addItem(clockLed);
    auto *clockConn = new Connection();
    clockConn->setStartPort(clock->outputPort(0));
    clockConn->setEndPort(clockLed->inputPort(0));
    scene->addItem(clockConn);
    scene->setCircuitUpdateRequired();
    sim->update();

    // The pre-existing path must keep propagating correctly with the clock in place.
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);

    // Remove the Clock (connection first, mirroring scene deletion order)
    // while the simulation is still running.
    scene->removeItem(clockConn);
    delete clockConn;
    scene->removeItem(clock);
    delete clock;
    scene->setCircuitUpdateRequired();
    sim->update();

    // The simulation must survive the removal and keep computing correctly.
    QVERIFY(sim->isRunning());
    sw->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), false);
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);
}

void TestSimulationUnit::testElementRemovalMidSimulation()
{
    // Removing a wired logic element from a RUNNING simulation must not leave
    // stale pointers in the sorted-element or connection lists (the H2-class
    // use-after-free), and the simulation must keep computing afterwards.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();

    auto *sw = new InputSwitch();
    auto *andGate = new And();
    auto *led = new Led();
    scene->addItem(sw);
    scene->addItem(andGate);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    auto *connIn = builder.connect(sw, 0, andGate, 0);
    auto *connOut = builder.connect(andGate, 0, led, 0);

    sim->start();
    QVERIFY(sim->isRunning());
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(andGate), true);

    // Remove the AND gate mid-run (connections first, then the element).
    scene->removeItem(connIn);
    delete connIn;
    scene->removeItem(connOut);
    delete connOut;
    scene->removeItem(andGate);
    delete andGate;
    scene->setCircuitUpdateRequired();
    sim->update();
    sim->update();

    // The simulation must survive and still integrate NEW topology correctly:
    // wire the switch directly to the LED and verify propagation resumes.
    QVERIFY(sim->isRunning());
    auto *directConn = builder.connect(sw, 0, led, 0);
    QVERIFY(directConn != nullptr);
    scene->setCircuitUpdateRequired();
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);
    sw->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), false);
}

void TestSimulationUnit::testSimulationStartStopNoBreadcrumbsB22()
{
    // sentryBreadcrumb is a no-op without HAVE_SENTRY linked, so verify the
    // regression at the source level: Simulation::start() and ::stop() must
    // not contain a sentryBreadcrumb call any more. Every SimulationBlocker
    // scope used to add three breadcrumbs (sim-stop, command, sim-start)
    // and overwhelm the 100-slot ring buffer.
    const QString sourcePath =
        QString(QUOTE(CURRENTDIR)) + "/../App/Simulation/Simulation.cpp";
    QFile src(sourcePath);
    QVERIFY2(src.open(QIODevice::ReadOnly),
             qPrintable(QString("Cannot open %1").arg(src.fileName())));
    const QString source = QString::fromUtf8(src.readAll());
    src.close();

    auto bodyOf = [&source](const QString &signature) -> QString {
        const qsizetype start = source.indexOf(signature);
        if (start < 0) return {};
        const qsizetype openBrace = source.indexOf('{', start);
        if (openBrace < 0) return {};
        int depth = 0;
        for (qsizetype i = openBrace; i < source.size(); ++i) {
            if (source[i] == '{') ++depth;
            else if (source[i] == '}') {
                --depth;
                if (depth == 0) return source.mid(openBrace, i - openBrace + 1);
            }
        }
        return {};
    };

    const QString stopBody = bodyOf("Simulation::stop()");
    const QString startBody = bodyOf("Simulation::start()");
    QVERIFY2(!stopBody.isEmpty(), "Could not locate Simulation::stop body");
    QVERIFY2(!startBody.isEmpty(), "Could not locate Simulation::start body");
    QVERIFY2(!stopBody.contains("sentryBreadcrumb"),
             "Simulation::stop must not emit a Sentry breadcrumb — every "
             "SimulationBlocker scope hits this and floods the buffer.");
    QVERIFY2(!startBody.contains("sentryBreadcrumb"),
             "Simulation::start must not emit a Sentry breadcrumb — every "
             "SimulationBlocker scope hits this and floods the buffer.");
}

void TestSimulationUnit::testUnconnectedOutputPortVisualUpdates()
{
    // Regression: Phase 3 must push computed values onto output-port visuals
    // even when no wire is attached. A connection-based walk skips them, so a
    // flip-flop's unwired -Q (or any unwired gate output) keeps a stale color.
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *vcc = ElementFactory::buildElement(ElementType::InputVcc);
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    scene->addItem(vcc);
    scene->addItem(notGate);

    auto *conn = new Connection();
    conn->setStartPort(vcc->outputPort(0));
    conn->setEndPort(notGate->inputPort(0));
    scene->addItem(conn);

    // The NOT output stays unwired: undriven (Unknown) until a tick computes it
    QCOMPARE(notGate->outputPort(0)->status(), Status::Unknown);

    Simulation sim(scene);
    sim.update();

    // NOT(1) = 0 — and the unwired output port's visual must reflect it
    QCOMPARE(notGate->outputPort(0)->status(), Status::Inactive);
    QCOMPARE(notGate->outputPort(0)->status(), notGate->outputValue(0));
}

void TestSimulationUnit::testInitializeReturnsFalseWithNoHost()
{
    Simulation sim(nullptr);
    QVERIFY(!sim.initialize());
}

void TestSimulationUnit::testInitializeSkipsNullItemsAndFailsWithNoElements()
{
    // Two null items: bypasses the "single background item" early return (size != 1), the
    // sort comparator's null-handling branch runs, the item loop's null-item continue runs
    // for both, and since nothing real was ever appended, initialize() must still fail.
    StubSimulationHost host;
    host.m_items = {nullptr, nullptr};

    Simulation sim(&host);
    QVERIFY(!sim.initialize());
}

void TestSimulationUnit::testUpdatePortWithNullPortsAreNoOps()
{
    // Pure defensive guards on private static helpers -- reachable directly via the friend
    // seam; nothing to observe besides "does not crash" since a null port has no state.
    Simulation::updatePort(static_cast<OutputPort *>(nullptr));
    Simulation::updatePort(static_cast<InputPort *>(nullptr));
}

void TestSimulationUnit::testCollectSequentialElementsSkipsNullElements()
{
    StubSimulationHost host;
    Simulation sim(&host);

    QVector<GraphicElement *> elements{nullptr};
    sim.collectSequentialElements(elements);

    QVERIFY(sim.m_sequentialElements.isEmpty());
}

void TestSimulationUnit::testUpdateFlushesPendingVisualsOnLaterIdleTick()
{
    // The visual throttle only engages when Application::interactiveMode is true (forced
    // false globally for the rest of the test suite) -- toggle it locally via a scope guard
    // that restores it even if a QVERIFY/QCOMPARE below fails and returns early, since
    // Application::interactiveMode is process-wide and would otherwise leak into every later
    // test in the run.
    TestUtils::ScopedInteractiveMode interactiveGuard;
    Application::interactiveMode = true;

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sw = new InputSwitch();
    auto *led = new Led();
    scene->addItem(sw);
    scene->addItem(led);
    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);

    Simulation sim(scene);
    sim.setVisualThrottleEnabled(true);
    // Friend-seam access: a short, deterministic interval instead of the real screen-derived
    // one (usually ~16), so this test doesn't depend on the host's refresh rate.
    sim.m_visualTickInterval = 5;
    sim.m_visualTickCount = 0;

    sw->setOn(true); // a real change -- the sweep runs
    sim.update(); // tick 1/5: visualsDue is false, so the sweep's visual flush is skipped
    QVERIFY2(sim.m_visualsDirty, "Precondition: the sweep must leave a pending visual flush");

    // No further change: every subsequent tick hits the fixed-point early return until the
    // throttle interval elapses. Ticks 2-4/5 must still have the flush pending -- only the
    // 5th tick should clear it -- otherwise the throttle isn't actually gating the flush.
    for (int i = 0; i < 3; ++i) {
        sim.update();
        QVERIFY2(sim.m_visualsDirty,
                  "The pending visual flush must still be pending before the throttle interval elapses");
    }
    sim.update(); // tick 5/5: interval elapses, flush happens
    QVERIFY2(!sim.m_visualsDirty,
              "A pending visual flush must happen on an idle tick once the throttle interval elapses");
}

void TestSimulationUnit::testRippleCounterSettlesWithinOneClockLevel()
{
    // Flip-flops wired straight to each other, with no gate or IC after them: those make the
    // settle pass report a change, which hid the problem.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);

    auto *clock = new InputSwitch();
    builder.add(clock);
    QVector<JKFlipFlop *> stages;
    for (int i = 0; i < 3; ++i) {
        auto *stage = new JKFlipFlop(); // unconnected J and K are 1: toggles
        builder.add(stage);
        if (i == 0) {
            builder.connect(clock, 0, stage, 1);
        } else {
            builder.connect(stages.last(), 0, stage, 1);
        }
        stages.append(stage);
    }

    // The inverted outputs count up
    const auto count = [&stages] {
        int value = 0;
        for (int i = 0; i < stages.size(); ++i) {
            value |= (stages.at(i)->outputValue(1) == Status::Active ? 1 : 0) << i;
        }
        return value;
    };

    Simulation sim(scene);
    const auto settle = [&sim] {
        for (int i = 0; i < 10; ++i) {
            sim.update();
        }
    };
    clock->setOn(false);
    settle();
    const int start = count();

    for (int pulse = 1; pulse <= 16; ++pulse) {
        clock->setOn(true);
        settle();
        QCOMPARE(count(), (start + pulse) % 8);
        clock->setOn(false);
        settle();
        QCOMPARE(count(), (start + pulse) % 8);
    }
}

void TestSimulationUnit::testBlockerCyclePreservesClockLevel()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();

    auto *clock = qobject_cast<Clock *>(ElementFactory::buildElement(ElementType::Clock));
    QVERIFY(clock);
    // 10 Hz ⇒ 50 ms per phase: slow enough that the post-resume assertion below runs well
    // inside the LOW phase, fast enough for the first falling edge to land quickly.
    clock->setFrequency(10.0);
    scene->addItem(clock);

    sim->start();
    QVERIFY(sim->isRunning());

    // Clocks start HIGH (resetClock in initialize()); spin the event loop until the first
    // real falling edge lands so the clock is observably mid-LOW-phase. A plain qWait loop
    // instead of QTRY_VERIFY_WITH_TIMEOUT: Qt 6.8/6.9's QTRY macros expand with a
    // long→int chrono conversion that trips -Werror=conversion on the CI compilers.
    QElapsedTimer waitForLow;
    waitForLow.start();
    while (clock->isOn() && waitForLow.elapsed() < 2000) {
        QTest::qWait(10);
    }
    QVERIFY2(!clock->isOn(), "clock never fell within 2 s of starting");

    // A SimulationBlocker cycle brackets every UpdateCommand redo/undo — including a plain
    // InputSwitch click on a running circuit. The resume must preserve the level: resetClock()
    // forces the output HIGH, which is an out-of-thin-air rising edge for every clock-driven
    // element, advancing counters without a real edge.
    {
        SimulationBlocker blocker(sim);
    }
    QVERIFY2(!clock->isOn(),
             "resume after a SimulationBlocker cycle forced the clock HIGH mid-LOW-phase");

    sim->stop();
}

void TestSimulationUnit::testFlipFlopStartsWithoutAnEdge_data()
{
    QTest::addColumn<ElementType>("type");
    for (const auto type : {ElementType::DFlipFlop, ElementType::TFlipFlop, ElementType::JKFlipFlop, ElementType::SRFlipFlop}) {
        QTest::newRow(qPrintable(ElementFactory::typeToText(type))) << type;
    }
}

void TestSimulationUnit::testFlipFlopStartsWithoutAnEdge()
{
    QFETCH(ElementType, type);

    // Pin 0 is D, T, J or S: with it on, a rising edge from Q = 0 always gives Q = 1. K or R, on pin 2, stays off
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *data = new InputSwitch();
    auto *clock = new InputSwitch();
    auto *off = new InputSwitch();
    auto *flipFlop = ElementFactory::buildElement(type);
    builder.add(data, clock, off, flipFlop);
    builder.connect(data, 0, flipFlop, 0);
    builder.connect(clock, 0, flipFlop, 1);
    if ((type == ElementType::JKFlipFlop) || (type == ElementType::SRFlipFlop)) {
        builder.connect(off, 0, flipFlop, 2);
    }
    data->setOn(true);
    clock->setOn(true);
    auto *sim = builder.initSimulation();
    const auto q = [&] {
        sim->update();
        return QList<Status>{flipFlop->outputValue(0), flipFlop->outputValue(1)};
    };
    const QList<Status> reset{Status::Inactive, Status::Active};
    const QList<Status> set{Status::Active, Status::Inactive};

    // Opened with its clock high
    QCOMPARE(q(), reset);
    QCOMPARE(q(), reset);

    // The first real edge counts
    clock->setOn(false);
    QCOMPARE(q(), reset);
    clock->setOn(true);
    QCOMPARE(q(), set);

    // A restart equals opening, whatever the clock's level is
    sim->restart();
    QCOMPARE(q(), reset);
    QCOMPARE(q(), reset);
    clock->setOn(false);
    QCOMPARE(q(), reset);
    sim->restart();
    clock->setOn(true);
    QCOMPARE(q(), reset);
}

void TestSimulationUnit::testClockThatMovesWhileGatesSettleIsNoEdge()
{
    // The clock is X and not X, which is never high. X also depends on Q, so all of it is one loop, evaluated several
    // times in each tick; until the inverter has seen a new X, the And gate can give 1. The order in which a loop is
    // evaluated depends on how it was built, so every order of its four parts and of the two wires from X is tried
    QList<int> order{0, 1, 2, 3};
    do {
        for (const bool inverterWiredFirst : {true, false}) {
            WorkSpace workspace;
            CircuitBuilder builder(workspace.scene());
            auto *start = new InputSwitch();
            auto *high = new InputVcc();
            auto *x = new Or();
            auto *inverter = new Not();
            auto *clock = new And();
            auto *flipFlop = new DFlipFlop();
            const QList<GraphicElement *> loop{x, inverter, clock, flipFlop};
            builder.add(start, high);
            for (const int index : std::as_const(order)) {
                builder.add(loop.at(index));
            }
            builder.connect(start, 0, x, 0);
            builder.connect(flipFlop, 0, x, 1);
            if (inverterWiredFirst) {
                builder.connect(x, 0, inverter, 0);
                builder.connect(x, 0, clock, 0);
            } else {
                builder.connect(x, 0, clock, 0);
                builder.connect(x, 0, inverter, 0);
            }
            builder.connect(inverter, 0, clock, 1);
            builder.connect(high, 0, flipFlop, 0);
            builder.connect(clock, 0, flipFlop, 1);

            auto *sim = builder.initSimulation();
            for (int change = 0; change < 4; ++change) {
                start->setOn(change % 2 == 1);
                sim->update();
                sim->update();
                QCOMPARE(clock->outputValue(0), Status::Inactive);
                QCOMPARE(flipFlop->outputValue(0), Status::Inactive);
            }
        }
    } while (std::next_permutation(order.begin(), order.end()));
}

void TestSimulationUnit::testClockBuiltWhileStoppedStartsWithTheSimulation()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *clock = new Clock();
    clock->setFrequency(1); // 500 ms high, then 500 ms low
    builder.add(clock);
    auto *sim = builder.initSimulation();
    QVERIFY(!sim->isRunning());

    // The time between building and starting is no time for the clock
    QTest::qSleep(600);
    sim->start();
    sim->update();
    QVERIFY(clock->isOn());
    sim->stop();
}

void TestSimulationUnit::testRebuildKeepsClockPhase()
{
    using namespace std::chrono_literals;

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();
    const auto edit = [scene](GraphicElement *elm) { scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{elm}, scene)); };
    const auto newClock = [] {
        auto *clock = new Clock();
        clock->setFrequency(0.2); // 2.5 s high, then 2.5 s low
        return clock;
    };
    // Lets a clock run for 1.5 s without the wait: once is too little to change it, twice is enough
    const auto run = [sim](Clock *clock) {
        clock->shiftClock(-1500ms);
        sim->update();
    };

    auto *clock = newClock();
    edit(clock);
    sim->start();
    run(clock);
    QVERIFY(clock->isOn());

    // An edit elsewhere while it runs
    edit(new And());
    QVERIFY(sim->isRunning());
    sim->update();
    QVERIFY(clock->isOn());
    run(clock);
    QVERIFY2(!clock->isOn(), "the edit started the clock's phase again");

    // A low clock stays low, and the clock that the edit adds starts high
    auto *added = newClock();
    edit(added);
    sim->update();
    QVERIFY2(!clock->isOn(), "the edit forced the clock high");
    QVERIFY(added->isOn());

    // An edit while paused, built by an update before the resume
    run(clock);
    sim->stop();
    edit(new And());
    sim->update();
    sim->start();
    QVERIFY(!clock->isOn());
    run(clock);
    QVERIFY2(clock->isOn(), "the edit while paused started the clock's phase again");

    // Starting a simulation that already runs changes nothing
    run(clock);
    sim->start();
    run(clock);
    QVERIFY2(!clock->isOn(), "a second start started the clock's phase again");

    // A restart starts it afresh, once
    sim->restart();
    sim->update();
    QVERIFY(clock->isOn());
    run(clock);
    run(clock);
    QVERIFY(!clock->isOn());
    sim->invalidate();
    sim->update();
    QVERIFY(!clock->isOn());
    sim->stop();
}

void TestSimulationUnit::testRebuildKeepsFlipFlopState_data()
{
    QTest::addColumn<int>("depth");
    QTest::newRow("in the scene") << 0;
    QTest::newRow("in an IC") << 1;
    QTest::newRow("in an IC in an IC") << 2;
}

void TestSimulationUnit::testRebuildKeepsFlipFlopState()
{
    QFETCH(int, depth);

    // Each level's sub-circuit holds the one below it, the innermost the flip-flop element itself: one built from gates
    // settles to a level of its own
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const auto icFile = [&dir](const int level) { return dir.filePath(QString("level%1.panda").arg(level)); };
    for (int level = 1; level <= depth; ++level) {
        WorkSpace definition;
        addFlipFlop(definition.scene(), (level == 1) ? QString() : icFile(level - 1), dir.path());
        definition.save(icFile(level));
    }

    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto [data, clock, led] = addFlipFlop(scene, (depth == 0) ? QString() : icFile(depth), dir.path());
    auto *sim = scene->simulation();
    const auto edit = [scene, sim] {
        scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{new And()}, scene));
        sim->update();
    };

    // A rising edge stores D = 1; then D goes to 0
    data->setOn(true);
    clock->setOn(false);
    sim->update();
    clock->setOn(true);
    sim->update();
    data->setOn(false);
    sim->update();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);

    // A structural edit elsewhere rebuilds the simulation: with the clock high or low, that is no edge
    edit();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);
    clock->setOn(false);
    sim->update();
    edit();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);

    // The next edge is one, though the clock was low only before the edit
    clock->setOn(true);
    edit();
    QCOMPARE(led->inputPort(0)->status(), Status::Inactive);

    // A restart starts it afresh
    clock->setOn(false);
    data->setOn(true);
    sim->update();
    clock->setOn(true);
    sim->update();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);
    sim->restart();
    sim->update();
    QCOMPARE(led->inputPort(0)->status(), Status::Inactive);
}

void TestSimulationUnit::testRebuildSettlesALoopLeftUnknown()
{
    // A latch of two NOR gates, holding (S = R = 0) but with S not wired yet: its loop reads Unknown
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *set = new InputSwitch();
    auto *reset = new InputSwitch();
    auto *q = new Nor();
    auto *notQ = new Nor();
    builder.add(set, reset, q, notQ);
    builder.connect(reset, 0, q, 0);
    builder.connect(notQ, 0, q, 1);
    builder.connect(q, 0, notQ, 1);
    auto *sim = builder.initSimulation();
    sim->update();
    QCOMPARE(q->outputValue(0), Status::Unknown);
    QCOMPARE(notQ->outputValue(0), Status::Unknown);

    // Wired, it settles to a level, which an Unknown kept through the rebuild would never leave
    builder.connect(set, 0, notQ, 0);
    sim->invalidate();
    sim->update();
    const Status level = q->outputValue(0);
    QVERIFY((level == Status::Active) || (level == Status::Inactive));
    QCOMPARE(notQ->outputValue(0), StatusOps::statusNot(level));
}

void TestSimulationUnit::testSplitWireKeepsALatch_data()
{
    QTest::addColumn<bool>("fromQ");
    QTest::newRow("the wire from Q") << true;
    QTest::newRow("the wire from ~Q") << false;
}

void TestSimulationUnit::testSplitWireKeepsALatch()
{
    QFETCH(bool, fromQ);

    // Two NAND gates, each fed by the other. With both switches on, the latch holds
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *set = new InputSwitch();
    auto *reset = new InputSwitch();
    auto *q = new Nand();
    auto *notQ = new Nand();
    builder.add(set, reset, q, notQ);
    builder.connect(set, 0, q, 0);
    builder.connect(reset, 0, notQ, 0);
    auto *wireFromQ = builder.connect(q, 0, notQ, 1);
    auto *wireFromNotQ = builder.connect(notQ, 0, q, 1);
    auto *sim = builder.initSimulation();

    // The side whose wire is split is the one at 1, so a 0 from the new node would be noticed
    auto *pressed = fromQ ? set : reset;
    auto *other = fromQ ? reset : set;
    other->setOn(true);
    pressed->setOn(false);
    sim->update();
    pressed->setOn(true);
    sim->update();
    QCOMPARE(q->outputValue(0), fromQ ? Status::Active : Status::Inactive);
    QCOMPARE(notQ->outputValue(0), fromQ ? Status::Inactive : Status::Active);

    scene->receiveCommand(new SplitCommand(fromQ ? wireFromQ : wireFromNotQ, QPointF(100, 100), scene));
    sim->update();
    QCOMPARE(q->outputValue(0), fromQ ? Status::Active : Status::Inactive);
    QCOMPARE(notQ->outputValue(0), fromQ ? Status::Inactive : Status::Active);
}
