// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Simulation/TestSimulation.h"

#include <algorithm>
#include <chrono>
#include <memory>

#include <QElapsedTimer>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/SimulationHost.h"
#include "App/Core/StatusOps.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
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
    void playbackChanged(const QList<Element *> &) override {}

    QList<QGraphicsItem *> m_items;
    bool m_muted = false;
};
} // namespace

namespace TestSimulationHelpers {

/// For each clock, the ticks on which it flipped.
using Flips = QList<QList<int>>;

/// Updates \a sim \a ticks times, \a now, the time it reads, a millisecond later each time, and returns the ticks, from
/// 1, on which each of \a clocks flipped.
Flips flipsOver(const int ticks, Simulation *sim, std::chrono::steady_clock::time_point &now,
                const QList<const Element *> &clocks)
{
    Flips flips(clocks.size());
    QList<bool> levels;
    for (const auto *clock : clocks) {
        levels.append(clock->isOn(0));
    }
    for (int tick = 1; tick <= ticks; ++tick) {
        now += std::chrono::milliseconds(1);
        sim->update();
        for (int index = 0; index < static_cast<int>(clocks.size()); ++index) {
            if (clocks.at(index)->isOn(0) != levels.at(index)) {
                levels[index] = !levels.at(index);
                flips[index].append(tick);
            }
        }
    }
    return flips;
}

/// The switches and the LED of a circuit addFlipFlop() built.
struct FlipFlopCircuit {
    Element *data;
    Element *clock;
    Element *led;
};

/// Adds to \a scene a D flip-flop between a data and a clock switch and an LED on its Q, labelled so that the scene can
/// be an IC's sub-circuit: the element itself, or the IC of the sub-circuit \a icFile in \a dir unless it is empty.
FlipFlopCircuit addFlipFlop(Scene *scene, const QString &icFile, const QString &dir)
{
    const FlipFlopCircuit circuit{
        .data = ElementFactory::buildElement(ElementType::InputSwitch),
        .clock = ElementFactory::buildElement(ElementType::InputSwitch),
        .led = ElementFactory::buildElement(ElementType::Led),
    };
    circuit.data->setLabel("D");
    circuit.clock->setLabel("Clock");
    circuit.clock->setPos(0, 64);
    circuit.led->setLabel("Q");

    CircuitBuilder builder(scene);
    builder.add(circuit.data, circuit.clock, circuit.led);
    if (icFile.isEmpty()) {
        auto *flipFlop = ElementFactory::buildElement(ElementType::DFlipFlop);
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
using TestSimulationHelpers::Flips;
using TestSimulationHelpers::flipsOver;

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

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);

    sim->start();
    QVERIFY(sim->isRunning());
    sim->update();

    // Add a wired Clock while the simulation runs.
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    auto *clockLed = ElementFactory::buildElement(ElementType::Led);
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
    QCOMPARE(TestUtils::inputStatus(led), Status::Active);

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
    QCOMPARE(TestUtils::inputStatus(led), Status::Inactive);
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), Status::Active);
}

void TestSimulationUnit::testElementRemovalMidSimulation()
{
    // Removing a wired logic element from a RUNNING simulation must not leave
    // stale pointers in the sorted-element or connection lists (the H2-class
    // use-after-free), and the simulation must keep computing afterwards.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);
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
    QCOMPARE(TestUtils::inputStatus(andGate), Status::Active);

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
    QCOMPARE(TestUtils::inputStatus(led), Status::Active);
    sw->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), Status::Inactive);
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

    QVector<Element *> elements{nullptr};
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
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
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

    auto *clock = ElementFactory::buildElement(ElementType::InputSwitch);
    builder.add(clock);
    QVector<Element *> stages;
    for (int i = 0; i < 3; ++i) {
        auto *stage = ElementFactory::buildElement(ElementType::JKFlipFlop); // unconnected J and K are 1: toggles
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

    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    QVERIFY(clock);
    // 10 Hz ⇒ 50 ms per phase: slow enough that the post-resume assertion below runs well
    // inside the LOW phase, fast enough for the first falling edge to land quickly.
    clock->setParam(ParamId::Frequency, 10.0);
    scene->addItem(clock);

    sim->start();
    QVERIFY(sim->isRunning());

    // Clocks start HIGH (ClockTiming::reset() in initialize()); spin the event loop until the first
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
    // InputSwitch click on a running circuit. The resume must preserve the level: ClockTiming::reset()
    // forces the output HIGH, which is an out-of-thin-air rising edge for every clock-driven
    // element, advancing counters without a real edge.
    {
        SimulationBlocker blocker(sim);
    }
    QVERIFY2(!clock->isOn(),
             "resume after a SimulationBlocker cycle forced the clock HIGH mid-LOW-phase");

    sim->stop();
}

void TestSimulationUnit::testAGivenTimeSourceStepsTheClocks()
{
    // A simulation given a time source reads the clocks' phases and a pause's length from it, so a run that steps the
    // time itself sees the same edges however slowly it runs: a 1 Hz clock flips once every 500 ms of it
    for (const bool initializedFirst : {false, true}) {
        WorkSpace workspace;
        auto *scene = workspace.scene();
        auto *sim = scene->simulation();
        auto *clock = ElementFactory::buildElement(ElementType::Clock);
        scene->addItem(clock);

        std::chrono::steady_clock::time_point now{std::chrono::hours(1)};
        sim->setTimeSource([&now] { return now; });

        // Started at once, or built first as an edit while stopped builds it: either way the clock starts high
        if (initializedFirst) {
            QVERIFY(sim->initialize());
            now += std::chrono::seconds(3);
        }
        sim->start();
        QVERIFY(clock->isOn(0));
        QCOMPARE(flipsOver(2000, sim, now, {clock}), Flips({{501, 1001, 1501}}));

        // Ten seconds stopped move the phase with them: the half period run before the stop counts, so the clock
        // flips on the first tick after the start and again 500 ms later
        sim->stop();
        now += std::chrono::seconds(10);
        sim->start();
        QCOMPARE(flipsOver(600, sim, now, {clock}), Flips({{1, 501}}));
    }
}

void TestSimulationUnit::testTheFirstTxOnAChannelIsTheOneFirstByPosition_data()
{
    QTest::addColumn<QPointF>("firstPos");
    QTest::addColumn<QPointF>("secondPos");
    // The first by Y is the second by X, so a rule that looks at X alone takes the other
    QTest::newRow("above") << QPointF(100, 0) << QPointF(0, 100);
    QTest::newRow("same height, to the left") << QPointF(0, 100) << QPointF(100, 100);
}

void TestSimulationUnit::testTheFirstTxOnAChannelIsTheOneFirstByPosition()
{
    // The simulation and the generators take the same Tx whatever order the elements are listed in
    QFETCH(QPointF, firstPos);
    QFETCH(QPointF, secondPos);

    Element first{ElementType::Node};
    Element second{ElementType::Node};
    for (Element *node : {&first, &second}) {
        node->setLabel("CH");
        WirelessNode::setMode(*node, WirelessMode::Tx);
    }
    first.setPos(firstPos);
    second.setPos(secondPos);

    for (const auto &elements : {QVector<Element *>{&first, &second}, QVector<Element *>{&second, &first}}) {
        QCOMPARE(Simulation::buildTxMap(elements).value("CH"), &first);
        QCOMPARE(Scene::wirelessTxInputPorts(elements).value("CH"), first.inputPort(0));
    }
}

void TestSimulationUnit::testRebuildKeepsClockLevel()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{clock}, scene));

    std::chrono::steady_clock::time_point now{std::chrono::hours(1)};
    sim->setTimeSource([&now] { return now; });
    sim->start();
    QCOMPARE(flipsOver(600, sim, now, {clock}), Flips({{501}}));
    QVERIFY(!clock->isOn(0));

    // A structural edit elsewhere rebuilds the simulation, the command pausing it meanwhile: the clock stays low and
    // flips when it would have, 1000 ticks from the start, and the clock the edit adds starts high
    auto *added = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{added}, scene));
    QVERIFY(!clock->isOn(0));
    QVERIFY(added->isOn(0));
    QCOMPARE(flipsOver(1000, sim, now, {clock, added}), Flips({{401, 901}, {501}}));

    // So does a rebuild on a tick of the running simulation
    sim->invalidate();
    QCOMPARE(flipsOver(600, sim, now, {clock, added}), Flips({{401}, {1, 501}}));

    // A restart starts every clock afresh, on its first tick
    sim->restart();
    QCOMPARE(flipsOver(600, sim, now, {clock, added}), Flips({{502}, {1, 502}}));

    // While paused, on the resume
    sim->stop();
    now += std::chrono::seconds(2);
    sim->restart();
    now += std::chrono::seconds(1);
    sim->start();
    QVERIFY(clock->isOn(0));
    QCOMPARE(flipsOver(600, sim, now, {clock, added}), Flips({{501}, {501}}));

    // Once: the next rebuild keeps them again
    sim->invalidate();
    QCOMPARE(flipsOver(600, sim, now, {clock, added}), Flips({{401}, {401}}));
    sim->stop();
}

void TestSimulationUnit::testRebuildWhileStoppedKeepsClockPhase_data()
{
    QTest::addColumn<bool>("started");
    QTest::addColumn<bool>("rebuiltBeforeStart");

    QTest::newRow("paused, rebuilt by the start") << true << false;
    QTest::newRow("paused, rebuilt by an update while stopped") << true << true;
    QTest::newRow("never started, rebuilt by the start") << false << false;
    QTest::newRow("never started, rebuilt by an update while stopped") << false << true;
}

void TestSimulationUnit::testRebuildWhileStoppedKeepsClockPhase()
{
    QFETCH(bool, started);
    QFETCH(bool, rebuiltBeforeStart);

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{clock}, scene));

    std::chrono::steady_clock::time_point now{std::chrono::hours(1)};
    sim->setTimeSource([&now] { return now; });
    if (started) {
        sim->start();
        QCOMPARE(flipsOver(200, sim, now, {clock}), Flips({{}}));
        sim->stop();
    } else {
        sim->update();
    }
    QVERIFY(clock->isOn(0));

    // Three seconds stopped, with an edit in them: neither the clock the simulation keeps nor the one the edit adds
    // catches up on them, a flip a tick, and the kept one goes on from where it stopped
    now += std::chrono::seconds(2);
    auto *added = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{added}, scene));
    if (rebuiltBeforeStart) {
        sim->update();
    }
    now += std::chrono::seconds(1);
    sim->start();
    QVERIFY(clock->isOn(0));
    QVERIFY(added->isOn(0));
    QCOMPARE(flipsOver(600, sim, now, {clock, added}), Flips({{started ? 301 : 501}, {501}}));
    sim->stop();
}

void TestSimulationUnit::testStartWhileRunningKeepsClockPhase()
{
    // The MCP server's "start" can reach a simulation that already runs
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *sim = scene->simulation();
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->addItem(clock);

    std::chrono::steady_clock::time_point now{std::chrono::hours(1)};
    sim->setTimeSource([&now] { return now; });
    sim->start();
    QCOMPARE(flipsOver(600, sim, now, {clock}), Flips({{501}}));

    sim->start();
    QVERIFY(!clock->isOn(0));
    QCOMPARE(flipsOver(600, sim, now, {clock}), Flips({{401}}));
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

    // A rising edge stores D = 1; then the clock falls and D goes to 0
    data->setOn(true);
    clock->setOn(false);
    sim->update();
    clock->setOn(true);
    sim->update();
    clock->setOn(false);
    data->setOn(false);
    sim->update();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);

    // A structural edit elsewhere rebuilds the simulation, with no edge: the flip-flop keeps its Q
    scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
    sim->update();
    QCOMPARE(led->inputPort(0)->status(), Status::Active);

    // A restart starts it afresh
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
    auto *set = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *reset = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *q = ElementFactory::buildElement(ElementType::Nor);
    auto *notQ = ElementFactory::buildElement(ElementType::Nor);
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

void TestSimulationUnit::testSuccessorGraphGrowsLinearlyInAFanOut()
{
    // Every rebuild builds the graph, so a source that drives thousands of gates, a clock or a bus, must be listed in
    // time linear in its wires: each wire's gate once among its source's successors. Against the same wires one per
    // source, from 250 wires to 64,000 (TestUtils::fanOutGrowth()): 0.9 to 1.5 for linear listing with eight copies of
    // the test running at once, 20 for listing that finds a repeat by searching the list
    const auto listsEachGateOnce = [](const QVector<Element *> &elements) {
        const auto successors = Simulation::buildSuccessorGraph(elements, {});
        return std::all_of(elements.cbegin(), elements.cend(), [&successors](Element *element) {
            return successors.value(element).size() == element->outputPort()->connections().size();
        });
    };
    const double growth = TestUtils::fanOutGrowth(listsEachGateOnce, 250, 64000);
    qInfo() << "growth" << growth;
    QVERIFY2(growth > 0, "a gate listed other than once among its source's successors");
    QVERIFY2(growth < 6.0, qPrintable(QString("against the same wires one per source, one source's wires took %1 times "
                                              "as long to list at 256 times the wires").arg(growth)));
}

void TestSimulationUnit::testSuccessorGraphListsASuccessorOnce()
{
    // Two wires into one gate, and a wireless pair also wired, each give one edge, in the order first reached
    const std::unique_ptr<Element> notGate(ElementFactory::buildElement(ElementType::Not));
    const std::unique_ptr<Element> andGate(ElementFactory::buildElement(ElementType::And));
    const std::unique_ptr<Element> led(ElementFactory::buildElement(ElementType::Led));
    const std::unique_ptr<Element> tx(ElementFactory::buildElement(ElementType::Node));
    const std::unique_ptr<Element> rx(ElementFactory::buildElement(ElementType::Node));
    const auto wire = [](Element *from, Element *to, const int input) {
        auto *connection = new Connection();
        connection->setStartPort(from->outputPort());
        connection->setEndPort(to->inputPort(input));
    };
    wire(notGate.get(), andGate.get(), 0);
    wire(notGate.get(), led.get(), 0);
    wire(notGate.get(), andGate.get(), 1);
    wire(tx.get(), rx.get(), 0);
    tx->setLabel(QStringLiteral("bus"));
    WirelessNode::setMode(*tx, WirelessMode::Tx);
    rx->setLabel(QStringLiteral("bus"));
    WirelessNode::setMode(*rx, WirelessMode::Rx);
    QCOMPARE(rx->inputPort()->connections().size(), 1);

    const QVector<Element *> elements{notGate.get(), andGate.get(), led.get(), tx.get(), rx.get()};
    const auto successors = Simulation::buildSuccessorGraph(elements, Simulation::buildTxMap(elements));
    QCOMPARE(successors.value(notGate.get()), (QVector<Element *>{andGate.get(), led.get()}));
    QCOMPARE(successors.value(tx.get()), QVector<Element *>{rx.get()});
}
