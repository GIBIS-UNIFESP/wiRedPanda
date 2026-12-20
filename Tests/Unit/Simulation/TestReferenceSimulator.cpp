// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Simulation/TestReferenceSimulator.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

#include <QFileInfo>
#include <QPointF>
#include <QTemporaryDir>
#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/ReferenceSimulator.h"
#include "Tests/Common/TestUtils.h"

namespace TestReferenceSimulatorDetail {

/// A circuit built by hand for one case.
class HandCircuit
{
public:
    HandCircuit()
        : m_workspace(TestUtils::createWorkspace())
        , m_builder(m_workspace->scene())
    {
    }

    /// Adds an element of \a type, with \a inputs inputs where given.
    Element *add(const ElementType type, const int inputs = -1)
    {
        auto *element = ElementFactory::buildElement(type);
        if (inputs >= 0) {
            TestUtils::applyPortCounts(element, inputs, element->outputSize());
        }
        m_builder.addElement(element);
        return element;
    }

    /// Adds a switch at \a level.
    Element *input(const bool level = false)
    {
        auto *element = add(ElementType::InputSwitch);
        element->setOn(level);
        return element;
    }

    /// Adds a clock of \a frequency Hz and the delay \a delay, a fraction of its period.
    Element *clock(const double frequency, const double delay = 0.0)
    {
        auto *element = add(ElementType::Clock);
        element->setParam(ParamId::Frequency, frequency);
        element->setParam(ParamId::Delay, delay);
        return element;
    }

    /// Adds an instance of the IC component \a file, from the integration tests' components.
    Element *component(const QString &file)
    {
        return instance(TestUtils::cpuComponentsDir() + file);
    }

    /// Adds an instance of the IC file \a path.
    IC *instance(const QString &path)
    {
        auto *ic = new IC();
        ic->loadFile(path, QFileInfo(path).absolutePath());
        m_builder.addElement(ic);
        return ic;
    }

    /// Adds \a element, built by the caller.
    void place(Element *element)
    {
        m_builder.addElement(element);
    }

    /// Takes \a element, with its wires, out of the circuit and deletes it.
    void remove(Element *element)
    {
        m_workspace->scene()->removeItem(element);
        delete element;
    }

    /// Wires output \a fromPort of \a from to input \a toPort of \a to.
    void wire(Element *from, const int fromPort, Element *to, const int toPort)
    {
        m_builder.connect(from, fromPort, to, toPort);
    }

    /// Wires output \a fromPort of \a from to the input labelled \a toLabel of \a to.
    void wire(Element *from, const int fromPort, Element *to, const QString &toLabel)
    {
        m_builder.connect(from, fromPort, to, toLabel);
    }

    /// Wires the output labelled \a fromLabel of \a from to input \a toPort of \a to.
    void wire(Element *from, const QString &fromLabel, Element *to, const int toPort)
    {
        m_builder.connect(from, fromLabel, to, toPort);
    }

    /// Leaves input \a port of \a element open, reading \a value.
    static void open(Element *element, const int port, const Status value)
    {
        element->inputPort(port)->setDefaultStatus(value);
    }

    /// A gate of \a type over \a drivers, each the first output of its element.
    Element *gate(const ElementType type, const QVector<Element *> &drivers)
    {
        auto *element = add(type, (type == ElementType::Not) ? -1 : static_cast<int>(drivers.size()));
        for (int port = 0; port < drivers.size(); ++port) {
            wire(drivers.at(port), 0, element, port);
        }
        return element;
    }

    [[nodiscard]] const Scene *scene() const { return m_workspace->scene(); }

private:
    std::unique_ptr<WorkSpace> m_workspace;
    CircuitBuilder m_builder;
};

/// Q and ~Q of \a element, as \a simulator holds them.
QVector<Status> pair(const ReferenceSimulator &simulator, const Element *element)
{
    return {simulator.output(element, 0), simulator.output(element, 1)};
}

const QVector<Status> kLow{Status::Inactive, Status::Active};
const QVector<Status> kHigh{Status::Active, Status::Inactive};
const QVector<Status> kUnknown{Status::Unknown, Status::Unknown};

/// Aborts the run unless it is destroyed within its seconds. The work it guards stays on the main thread, where the
/// reference builds the scenes of the IC definitions it reads.
class Watchdog
{
public:
    explicit Watchdog(const int seconds)
        : m_thread([this, seconds] {
            std::unique_lock lock(m_mutex);
            if (!m_done.wait_for(lock, std::chrono::seconds(seconds), [this] { return m_finished; })) {
                qFatal("the reference did not finish within %d seconds", seconds);
            }
        })
    {
    }

    Watchdog(const Watchdog &) = delete;
    Watchdog &operator=(const Watchdog &) = delete;

    ~Watchdog()
    {
        {
            const std::lock_guard lock(m_mutex);
            m_finished = true;
        }
        m_done.notify_one();
        m_thread.join();
    }

private:
    std::mutex m_mutex;
    std::condition_variable m_done;
    bool m_finished = false;
    std::thread m_thread; ///< Last, so it starts once the members it waits on exist.
};

/// Runs \a work and returns what it returns, failing the run if it takes more than \a seconds: a loop or an
/// oscillator whose mutant runs forever aborts the test instead of hanging it.
template<typename Work>
auto withTimeout(Work work, const int seconds = 60)
{
    const Watchdog watchdog(seconds);
    return work();
}

/// The reference simulator of \a circuit, its power-on run within the timeout.
ReferenceSimulator poweredOn(const HandCircuit &circuit)
{
    return withTimeout([&circuit] { return ReferenceSimulator(circuit.scene()); });
}

/// Runs one instant of \a simulator within the timeout.
void runInstant(ReferenceSimulator &simulator)
{
    withTimeout([&simulator] { simulator.runInstant(); });
}

/// The reference simulator of \a circuit in \a mode, each element at its delay in \a delays, its power-on run within
/// the timeout.
ReferenceSimulator poweredOn(const HandCircuit &circuit, const ReferenceSimulator::Mode mode,
                             const ReferenceSimulator::Delays &delays = {})
{
    return withTimeout([&circuit, mode, &delays] { return ReferenceSimulator(circuit.scene(), mode, delays); });
}

/// Runs a tick of \a simulator to \a time within the timeout.
void tickTo(ReferenceSimulator &simulator, const qint64 time)
{
    withTimeout([&simulator, time] { simulator.tickTo(time); });
}

/// Runs a settle of \a simulator within \a budget instants, within the timeout, and returns the instants it ran.
int settle(ReferenceSimulator &simulator, const int budget)
{
    return withTimeout([&simulator, budget] { return simulator.settle(budget); });
}

/// A millisecond, in the reference's nanoseconds.
constexpr qint64 kMs = 1'000'000;

/// A clean pulse of the switch \a clock: a rise and a fall, each an instant of its own.
void clockPulse(ReferenceSimulator &simulator, const Element *clock)
{
    simulator.set(clock, true);
    runInstant(simulator);
    simulator.set(clock, false);
    runInstant(simulator);
}

/// Two cross-coupled gates of \a type, a latch: the first reads \a first and the second's output, the second reads
/// \a second and the first's output. Of Nor gates, the first is Q with \a first its reset; of Nand gates, the first is
/// Q with \a first its active-low set.
std::pair<Element *, Element *> crossCoupled(HandCircuit &circuit, const ElementType type, Element *first,
                                             Element *second)
{
    auto *firstGate = circuit.add(type, 2);
    auto *secondGate = circuit.add(type, 2);
    circuit.wire(first, 0, firstGate, 0);
    circuit.wire(secondGate, 0, firstGate, 1);
    circuit.wire(second, 0, secondGate, 0);
    circuit.wire(firstGate, 0, secondGate, 1);
    return {firstGate, secondGate};
}

/// The outputs of \a gates, as \a simulator holds them.
QVector<Status> outputs(const ReferenceSimulator &simulator, const QVector<Element *> &gates)
{
    QVector<Status> values;
    for (const Element *gate : gates) {
        values.append(simulator.output(gate));
    }
    return values;
}

/// A ring of Or gates, a zero-delay loop, that reads \a drivers, seven to a gate, each gate the last one's output too.
QVector<Element *> orRing(HandCircuit &circuit, const QVector<Element *> &drivers)
{
    QVector<Element *> ring;
    for (int first = 0; first < drivers.size(); first += 7) {
        const int count = std::min(7, static_cast<int>(drivers.size()) - first);
        auto *gate = circuit.add(ElementType::Or, count + 1);
        for (int port = 0; port < count; ++port) {
            circuit.wire(drivers.at(first + port), 0, gate, port);
        }
        ring.append(gate);
    }
    for (int gate = 0; gate < ring.size(); ++gate) {
        circuit.wire(ring.at((gate + ring.size() - 1) % ring.size()), 0, ring.at(gate), ring.at(gate)->inputSize() - 1);
    }
    return ring;
}

/// A level-1 D flip-flop component, built from gates, and the LED that shows its Q.
struct GateBuiltFlipFlop
{
    Element *component = nullptr;
    Element *shown = nullptr;
};

/// A level-1 D flip-flop component on \a clock, its active-low clear from \a clear and its preset held off; its data
/// is left for the caller to wire.
GateBuiltFlipFlop gateBuiltFlipFlop(HandCircuit &circuit, Element *clock, Element *clear)
{
    GateBuiltFlipFlop flipFlop;
    flipFlop.component = circuit.component(QStringLiteral("level1_d_flip_flop.panda"));
    circuit.wire(clock, 0, flipFlop.component, QStringLiteral("Clock"));
    circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop.component, QStringLiteral("Preset"));
    circuit.wire(clear, 0, flipFlop.component, QStringLiteral("Clear"));
    flipFlop.shown = circuit.add(ElementType::Led);
    circuit.wire(flipFlop.component, QStringLiteral("Q"), flipFlop.shown, 0);
    return flipFlop;
}

/// A Nor latch held at S = R = 1 by two switches: released together, it races, and its outputs read a divergent
/// Unknown from the round after (§2.7, §2.8).
struct RacedLatch
{
    Element *set = nullptr;
    Element *reset = nullptr;
    Element *q = nullptr;
};

RacedLatch racedLatch(HandCircuit &circuit)
{
    RacedLatch latch;
    latch.set = circuit.input(true);
    latch.reset = circuit.input(true);
    latch.q = crossCoupled(circuit, ElementType::Nor, latch.reset, latch.set).first;
    return latch;
}

/// A D flip-flop of \a data on \a clock, its ~Preset and ~Clear held off.
Element *flipFlopOf(HandCircuit &circuit, Element *data, Element *clock)
{
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(data, 0, flipFlop, 0);
    circuit.wire(clock, 0, flipFlop, 1);
    return flipFlop;
}

/// \a count Xor gates, each of two switches that \a toggle collects; toggled together, each Xor may pulse (§2.5).
QVector<Element *> pulses(HandCircuit &circuit, const int count, QVector<Element *> &toggle)
{
    QVector<Element *> gates;
    for (int pulse = 0; pulse < count; ++pulse) {
        auto *first = circuit.input(false);
        auto *second = circuit.input(false);
        gates.append(circuit.gate(ElementType::Xor, {first, second}));
        toggle << first << second;
    }
    return gates;
}

} // namespace TestReferenceSimulatorDetail

using namespace TestReferenceSimulatorDetail;

void TestReferenceSimulator::testPowerOnFabricatesNoEdge()
{
    // A clock that is high at power-on, from a switch or from a gate that settles at power-on, is no edge: the fresh
    // flip-flops sample once the power-on settles and hold Q low. A preset and an enabled latch apply (§2.4, §2.6)
    HandCircuit circuit;
    auto *highClock = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.input(true), 0, highClock, 0);
    circuit.wire(circuit.input(true), 0, highClock, 1);
    auto *gateClock = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, gateClock, 0);
    circuit.wire(circuit.gate(ElementType::Not, {circuit.input(false)}), 0, gateClock, 1);
    auto *toggle = circuit.add(ElementType::TFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, toggle, 0);
    circuit.wire(circuit.input(true), 0, toggle, 1);
    auto *preset = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputGnd), 0, preset, 2);
    auto *latch = circuit.add(ElementType::DLatch);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, latch, 0);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, latch, 1);

    const ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(pair(simulator, highClock), kLow);
    QCOMPARE(pair(simulator, gateClock), kLow);
    QCOMPARE(pair(simulator, toggle), kLow);
    QCOMPARE(pair(simulator, preset), kHigh);
    QCOMPARE(pair(simulator, latch), kHigh);
}

void TestReferenceSimulator::testInvalidInputIsReadBothWays()
{
    // An input that two wires reach reads Error, and the gate reads it both ways: a dominating level decides the gate,
    // and otherwise the Error decides it alone, so the output carries the tag (§2.2, §2.3, P5.36)
    HandCircuit circuit;
    auto *other = circuit.input(true);
    auto *orGate = circuit.add(ElementType::Or, 2);
    auto *andGate = circuit.add(ElementType::And, 2);
    for (Element *gate : {orGate, andGate}) {
        circuit.wire(circuit.input(false), 0, gate, 0);
        circuit.wire(circuit.input(true), 0, gate, 0);
        circuit.wire(other, 0, gate, 1);
    }

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(simulator.output(orGate), Status::Active);
    QCOMPARE(simulator.output(andGate), Status::Error);
    simulator.set(other, false);
    simulator.runInstant();
    QCOMPARE(simulator.output(orGate), Status::Error);
    QCOMPARE(simulator.output(andGate), Status::Inactive);
}

void TestReferenceSimulator::testOneCauseTakingAClockFromActiveToUnknownHolds()
{
    // One cause takes the clock from Active to Unknown: no reading of it rises, so the flip-flop holds. From Inactive
    // to Unknown a reading rises, so where the data differs from Q it stores Unknown (§2.3)
    HandCircuit circuit;
    auto *fromHigh = circuit.input(true);
    auto *fromLow = circuit.input(false);
    auto *highClock = circuit.add(ElementType::Or, 2);
    circuit.wire(fromHigh, 0, highClock, 0);
    HandCircuit::open(highClock, 1, Status::Unknown);
    auto *lowClock = circuit.add(ElementType::And, 2);
    circuit.wire(fromLow, 0, lowClock, 0);
    HandCircuit::open(lowClock, 1, Status::Unknown);
    auto *holds = circuit.add(ElementType::DFlipFlop);
    auto *rises = circuit.add(ElementType::DFlipFlop);
    for (Element *flipFlop : {holds, rises}) {
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    }
    circuit.wire(highClock, 0, holds, 1);
    circuit.wire(lowClock, 0, rises, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(pair(simulator, holds), kLow);
    QCOMPARE(pair(simulator, rises), kLow);
    simulator.set(fromHigh, false);
    simulator.set(fromLow, true);
    simulator.runInstant();
    QCOMPARE(simulator.output(highClock), Status::Unknown);
    QCOMPARE(simulator.output(lowClock), Status::Unknown);
    QCOMPARE(pair(simulator, holds), kLow);
    QCOMPARE(pair(simulator, rises), kUnknown);
}

void TestReferenceSimulator::testTwoCausesThatEachTakeAClockToUnknownKeepIt()
{
    // Two causes each take one input of the clock's And from Active to Unknown: every order takes the clock once from
    // Active to Unknown, an event and no pulse, so no reading rises and the flip-flop holds. A clock already Unknown
    // that two causes keep at Unknown has no edge either (§2.3, §2.5)
    HandCircuit circuit;
    auto *first = circuit.input(true);
    auto *second = circuit.input(true);
    auto *firstOr = circuit.add(ElementType::Or, 2);
    auto *secondOr = circuit.add(ElementType::Or, 2);
    circuit.wire(first, 0, firstOr, 0);
    circuit.wire(second, 0, secondOr, 0);
    HandCircuit::open(firstOr, 1, Status::Unknown);
    HandCircuit::open(secondOr, 1, Status::Unknown);
    auto *fallingClock = circuit.gate(ElementType::And, {firstOr, secondOr});
    auto *keptClock = circuit.add(ElementType::Xor, 3);
    circuit.wire(first, 0, keptClock, 0);
    circuit.wire(second, 0, keptClock, 1);
    HandCircuit::open(keptClock, 2, Status::Unknown);
    auto *fromHigh = circuit.add(ElementType::DFlipFlop);
    auto *kept = circuit.add(ElementType::DFlipFlop);
    for (Element *flipFlop : {fromHigh, kept}) {
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    }
    circuit.wire(fallingClock, 0, fromHigh, 1);
    circuit.wire(keptClock, 0, kept, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(simulator.output(fallingClock), Status::Active);
    QCOMPARE(simulator.output(keptClock), Status::Unknown);
    simulator.set(first, false);
    simulator.set(second, false);
    simulator.runInstant();
    QCOMPARE(simulator.output(fallingClock), Status::Unknown);
    QCOMPARE(pair(simulator, fromHigh), kLow);
    QCOMPARE(pair(simulator, kept), kLow);
}

void TestReferenceSimulator::testClockUnknownThenActiveMayRise()
{
    // A clock that goes from Unknown to Active is read both ways: the reading in which it was low rises, so a flip-flop
    // whose data differs from Q stores Unknown (§2.0, P5.D31)
    HandCircuit circuit;
    auto *enable = circuit.input(false);
    auto *either = circuit.add(ElementType::Or, 2);
    circuit.wire(enable, 0, either, 0);
    HandCircuit::open(either, 1, Status::Unknown);
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    circuit.wire(either, 0, flipFlop, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(simulator.output(either), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    simulator.set(enable, true);
    simulator.runInstant();
    QCOMPARE(simulator.output(either), Status::Active);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testTagChangeIsNoEvent()
{
    // The clock goes between Unknown and Error as a switch toggles: a change of the tag alone, so no edge and the
    // flip-flop holds; a transparent latch fed the same signal recomputes, its outputs taking the tag (§2.0, P5.D33)
    HandCircuit circuit;
    auto *select = circuit.input(false);
    auto *tagged = circuit.add(ElementType::And, 2);
    circuit.wire(select, 0, tagged, 0);
    HandCircuit::open(tagged, 1, Status::Error);
    auto *plain = circuit.add(ElementType::And, 2);
    circuit.wire(circuit.gate(ElementType::Not, {select}), 0, plain, 0);
    HandCircuit::open(plain, 1, Status::Unknown);
    auto *signal = circuit.gate(ElementType::Or, {tagged, plain});
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    circuit.wire(signal, 0, flipFlop, 1);
    auto *latch = circuit.add(ElementType::DLatch);
    circuit.wire(signal, 0, latch, 0);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, latch, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(simulator.output(signal), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    QCOMPARE(pair(simulator, latch), kUnknown);
    simulator.set(select, true);
    simulator.runInstant();
    QCOMPARE(simulator.output(signal), Status::Error);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    QCOMPARE(pair(simulator, latch), (QVector<Status>{Status::Error, Status::Error}));
}

void TestReferenceSimulator::testFlipFlopSamplesTheValueSettledAtItsEdge()
{
    // Three inverters into the data, added middle, first, last, so neither the order they are added in nor its reverse
    // settles them in one pass, only a topological order does: the data settles in the instant the switch changes, and
    // the edge samples it (§2.5)
    HandCircuit circuit;
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    auto *middle = circuit.add(ElementType::Not);
    auto *first = circuit.add(ElementType::Not);
    auto *last = circuit.add(ElementType::Not);
    auto *data = circuit.input(true);
    auto *clock = circuit.input(false);
    circuit.wire(data, 0, first, 0);
    circuit.wire(first, 0, middle, 0);
    circuit.wire(middle, 0, last, 0);
    circuit.wire(last, 0, flipFlop, 0);
    circuit.wire(clock, 0, flipFlop, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(simulator.output(last), Status::Inactive);
    simulator.set(data, false);
    simulator.runInstant();
    QCOMPARE(simulator.output(last), Status::Active);
    QCOMPARE(simulator.counters().rounds, 1);
    simulator.set(clock, true);
    simulator.runInstant();
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    QCOMPARE(simulator.counters().rounds, 2);
}

void TestReferenceSimulator::testShiftRegisterShiftsByOnePerEdge()
{
    // Every memory node reads before any publishes, so each edge moves the data one stage (§2.5)
    HandCircuit circuit;
    auto *data = circuit.input(true);
    auto *clock = circuit.input(false);
    QVector<Element *> stages;
    for (int stage = 0; stage < 3; ++stage) {
        auto *flipFlop = circuit.add(ElementType::DFlipFlop);
        circuit.wire(stages.isEmpty() ? data : stages.last(), 0, flipFlop, 0);
        circuit.wire(clock, 0, flipFlop, 1);
        stages.append(flipFlop);
    }

    ReferenceSimulator simulator(circuit.scene());
    const auto qs = [&simulator, &stages]() {
        QVector<Status> values;
        for (const Element *stage : std::as_const(stages)) {
            values.append(simulator.output(stage));
        }
        return values;
    };
    QCOMPARE(qs(), (QVector<Status>{Status::Inactive, Status::Inactive, Status::Inactive}));
    for (int edge = 1; edge <= 3; ++edge) {
        simulator.set(clock, true);
        simulator.runInstant();
        QVector<Status> expected;
        for (int stage = 0; stage < 3; ++stage) {
            expected.append((stage < edge) ? Status::Active : Status::Inactive);
        }
        QCOMPARE(qs(), expected);
        simulator.set(clock, false);
        simulator.runInstant();
    }
}

void TestReferenceSimulator::testRippleCounterRipplesWithinOneInstant()
{
    // Toggle flip-flops, each clocked by the last one's ~Q: the fourth edge carries through all three stages in one
    // instant, a stage per round, and a round more publishes the last stage (§2.5)
    HandCircuit circuit;
    auto *clock = circuit.input(false);
    QVector<Element *> stages;
    for (int stage = 0; stage < 3; ++stage) {
        auto *flipFlop = circuit.add(ElementType::TFlipFlop);
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
        if (stages.isEmpty()) {
            circuit.wire(clock, 0, flipFlop, 1);
        } else {
            circuit.wire(stages.last(), 1, flipFlop, 1);
        }
        stages.append(flipFlop);
    }

    ReferenceSimulator simulator(circuit.scene());
    for (int count = 1; count <= 4; ++count) {
        simulator.set(clock, true);
        simulator.runInstant();
        for (int stage = 0; stage < 3; ++stage) {
            const bool high = ((count >> stage) & 1) != 0;
            QCOMPARE(pair(simulator, stages.at(stage)), high ? kHigh : kLow);
        }
        if (count == 4) {
            QCOMPARE(simulator.counters().rounds, 4);
        }
        simulator.set(clock, false);
        simulator.runInstant();
    }
}

void TestReferenceSimulator::testNodeEvaluatesOncePerOrderOfItsEvents()
{
    // Two switches rise together. Every order takes their And once from 0 to 1, an edge; every order takes their Xor
    // to 1 and back, so it may pulse, and the flip-flop it clocks may have risen (§2.5, §2.6)
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *both = circuit.gate(ElementType::And, {first, second});
    auto *either = circuit.gate(ElementType::Xor, {first, second});
    auto *clean = circuit.add(ElementType::DFlipFlop);
    auto *pulsed = circuit.add(ElementType::DFlipFlop);
    for (Element *flipFlop : {clean, pulsed}) {
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    }
    circuit.wire(both, 0, clean, 1);
    circuit.wire(either, 0, pulsed, 1);

    ReferenceSimulator simulator(circuit.scene());
    simulator.set(first, true);
    simulator.set(second, true);
    simulator.runInstant();
    QCOMPARE(simulator.output(either), Status::Inactive);
    QCOMPARE(pair(simulator, clean), kHigh);
    QCOMPARE(pair(simulator, pulsed), kUnknown);
}

void TestReferenceSimulator::testOneSwitchReachingAnAndByTwoPathsMakesNoPulse()
{
    // One switch reaches a gate directly and through two inverters: one cause, so its changes come together and no
    // hazard pulses (§2.15). The Xor stays 0 and the And rises once
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *delayed = circuit.gate(ElementType::Not, {circuit.gate(ElementType::Not, {source})});
    auto *same = circuit.gate(ElementType::Xor, {source, delayed});
    auto *both = circuit.gate(ElementType::And, {source, delayed});
    auto *held = circuit.add(ElementType::DFlipFlop);
    auto *loaded = circuit.add(ElementType::DFlipFlop);
    for (Element *flipFlop : {held, loaded}) {
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    }
    circuit.wire(same, 0, held, 1);
    circuit.wire(both, 0, loaded, 1);

    ReferenceSimulator simulator(circuit.scene());
    simulator.set(source, true);
    simulator.runInstant();
    QCOMPARE(pair(simulator, held), kLow);
    QCOMPARE(pair(simulator, loaded), kHigh);
}

void TestReferenceSimulator::testMemoryStoresWhatEveryOrderAgreesOn()
{
    // Each memory kind, with two of its inputs changing in one instant: it stores what every order of the two changes
    // agrees on, Unknown where they disagree (§2.6); one change at a time gives a level
    struct Case
    {
        const char *name;
        ElementType type;
        QVector<bool> start;  ///< Each input's switch at power-on, in port order.
        QVector<int> changed; ///< The inputs whose switches toggle together.
        QVector<Status> expected;
        QVector<Status> oneAtATime; ///< The same changes one per instant in port order, from the power-on Q low.
    };
    // Ports: a D flip-flop is data, clock, ~Preset, ~Clear; a T flip-flop is T, clock, ~Preset, ~Clear; a JK is J,
    // clock, K, ~Preset, ~Clear; an SR flip-flop is S, clock, R, ~Preset, ~Clear; a D latch is data, enable
    const QVector<Case> cases = {
        // Data and clock rise together: the edge samples the old data or the new one. One at a time, the data rises
        // first with no edge, and the clock then samples it
        {"D, data at the edge", ElementType::DFlipFlop, {false, false, true, true}, {0, 1}, kUnknown, kHigh},
        {"D, data steady at the edge", ElementType::DFlipFlop, {true, false, true, true}, {1}, kHigh, kHigh},
        {"T, toggle at the edge", ElementType::TFlipFlop, {false, false, true, true}, {0, 1}, kUnknown, kHigh},
        {"JK, J at the edge", ElementType::JKFlipFlop, {false, false, false, true, true}, {0, 1}, kUnknown, kHigh},
        {"SR, S at the edge", ElementType::SRFlipFlop, {false, false, false, true, true}, {0, 1}, kUnknown, kHigh},
        // The latch closes as its data falls: it holds the old data or the new. One at a time, the data falls while the
        // latch is open, so the latch holds the new data
        {"D latch closing as its data changes", ElementType::DLatch, {true, true}, {0, 1}, kUnknown, kLow},
        // ~Preset and ~Clear released together: preset first leaves the clear's state, clear first the preset's. The
        // clear stays asserted when the preset is released first, so Q is low
        {"D, both overrides released", ElementType::DFlipFlop, {false, false, false, false}, {2, 3}, kUnknown, kLow},
        {"T, both overrides released", ElementType::TFlipFlop, {false, false, false, false}, {2, 3}, kUnknown, kLow},
        // S = R = 1 released on both sides at once: S first leaves R's state, R first S's. S first leaves R's reset
        {"SR latch released from both sides", ElementType::SRLatch, {true, true}, {0, 1}, kUnknown, kLow},
        // A preset released at an edge with data 0: released first, the edge loads 0; the edge first, Q stays 1. The
        // clock comes first in port order, so the preset still holds Q high
        {"D, preset released at an edge", ElementType::DFlipFlop, {false, false, false, true}, {1, 2}, kUnknown, kHigh},
        // A clear released at an edge with data 0 leaves Q low in every order
        {"D, clear released at an edge", ElementType::DFlipFlop, {false, false, true, false}, {1, 3}, kLow, kLow},
    };
    QStringList failures;
    for (const Case &testCase : cases) {
        HandCircuit circuit;
        auto *memory = circuit.add(testCase.type);
        QVector<Element *> switches;
        for (int port = 0; port < testCase.start.size(); ++port) {
            switches.append(circuit.input(testCase.start.at(port)));
            circuit.wire(switches.last(), 0, memory, port);
        }
        ReferenceSimulator simulator(circuit.scene());
        ReferenceSimulator oneAtATime = simulator;
        for (const int port : testCase.changed) {
            simulator.set(switches.at(port), !testCase.start.at(port));
        }
        simulator.runInstant();
        if (pair(simulator, memory) != testCase.expected) {
            failures << QString::fromLatin1(testCase.name);
        }

        // The same changes one per instant, in port order, give the level that order gives
        for (const int port : testCase.changed) {
            oneAtATime.set(switches.at(port), !testCase.start.at(port));
            oneAtATime.runInstant();
        }
        if (pair(oneAtATime, memory) != testCase.oneAtATime) {
            failures << QStringLiteral("%1, one at a time").arg(QString::fromLatin1(testCase.name));
        }
    }
    QVERIFY2(failures.isEmpty(), qPrintable(failures.join(QStringLiteral("; "))));
}

void TestReferenceSimulator::testPulsingClockMayRiseAtAnyStep()
{
    // Two switches rise together, so their Xor may pulse; a pulse moves at will at every step, after the last event
    // too (§2.8). So the clock may rise after the data changes as well as before: Unknown whether the data rises or
    // falls
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *pulse = circuit.gate(ElementType::Xor, {first, second});
    auto *load = circuit.input(false);
    auto *clock = circuit.gate(ElementType::Or, {pulse, load});
    auto *rising = circuit.add(ElementType::DFlipFlop);
    auto *risingData = circuit.input(false);
    circuit.wire(risingData, 0, rising, 0);
    circuit.wire(clock, 0, rising, 1);
    auto *falling = circuit.add(ElementType::DFlipFlop);
    auto *fallingData = circuit.input(true);
    circuit.wire(fallingData, 0, falling, 0);
    circuit.wire(clock, 0, falling, 1);

    ReferenceSimulator simulator(circuit.scene());
    // One clean edge loads the falling one's data, 1
    simulator.set(load, true);
    simulator.runInstant();
    simulator.set(load, false);
    simulator.runInstant();
    QCOMPARE(pair(simulator, rising), kLow);
    QCOMPARE(pair(simulator, falling), kHigh);

    simulator.set(first, true);
    simulator.set(second, true);
    simulator.set(risingData, true);
    simulator.set(fallingData, false);
    simulator.runInstant();
    QCOMPARE(simulator.output(clock), Status::Inactive);
    QCOMPARE(pair(simulator, rising), kUnknown);
    QCOMPARE(pair(simulator, falling), kUnknown);
}

void TestReferenceSimulator::testDataPulseMeetsAnEdgeInItsTick()
{
    // The data may pulse while the clock rises in the same instant: the edge may sample the pulse at either level
    // (§2.6, §2.8)
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *clock = circuit.input(false);
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.gate(ElementType::Xor, {first, second}), 0, flipFlop, 0);
    circuit.wire(clock, 0, flipFlop, 1);

    ReferenceSimulator simulator(circuit.scene());
    simulator.set(first, true);
    simulator.set(second, true);
    simulator.set(clock, true);
    simulator.runInstant();
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testAndPassesAPulseOnceItsOtherInputRises()
{
    // An And of a pulse and a level: with the level rising in the same instant, some set of the events lets the
    // pulse's levels move the And, so it may pulse; with the level held low it may not (§2.5)
    HandCircuit circuit;
    QVector<Element *> pulseSwitches;
    QVector<Element *> others;
    QVector<Element *> flipFlops;
    for (int copy = 0; copy < 2; ++copy) {
        auto *first = circuit.input(false);
        auto *second = circuit.input(false);
        auto *other = circuit.input(false);
        auto *gate = circuit.gate(ElementType::And, {circuit.gate(ElementType::Xor, {first, second}), other});
        auto *flipFlop = circuit.add(ElementType::DFlipFlop);
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
        circuit.wire(gate, 0, flipFlop, 1);
        pulseSwitches << first << second;
        others.append(other);
        flipFlops.append(flipFlop);
    }

    ReferenceSimulator simulator(circuit.scene());
    // Each Xor's two switches rise together; the first And's other input rises with them
    for (const Element *source : std::as_const(pulseSwitches)) {
        simulator.set(source, true);
    }
    simulator.set(others.at(0), true);
    simulator.runInstant();
    QCOMPARE(pair(simulator, flipFlops.at(0)), kUnknown);
    QCOMPARE(pair(simulator, flipFlops.at(1)), kLow);
}

void TestReferenceSimulator::testPulseThatMovesAGateMakesItPulse()
{
    // A Not of a pulse pulses too: the pulse's levels move it with no event of its own (§2.5), so the clock it drives
    // may rise from the pulse's dip
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {circuit.gate(ElementType::Xor, {first, second})});
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    circuit.wire(inverted, 0, flipFlop, 1);

    ReferenceSimulator simulator(circuit.scene());
    QCOMPARE(pair(simulator, flipFlop), kLow);
    simulator.set(first, true);
    simulator.set(second, true);
    simulator.runInstant();
    QCOMPARE(simulator.output(inverted), Status::Active);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testLatchReleasedFromBothSidesSettlesToUnknown()
{
    // One switch drives both inputs of a Nor latch at 1, and one both inputs of a Nand latch at 0: each latch's outputs
    // are one level. Released, one event changes both inputs: algorithm A reads them Unknown, and B cannot resolve the
    // latch from there (§2.7)
    HandCircuit circuit;
    auto *norInputs = circuit.input(true);
    auto *nandInputs = circuit.input(false);
    const auto [norQ, norNotQ] = crossCoupled(circuit, ElementType::Nor, norInputs, norInputs);
    const auto [nandQ, nandNotQ] = crossCoupled(circuit, ElementType::Nand, nandInputs, nandInputs);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(outputs(simulator, {norQ, norNotQ}), (QVector<Status>{Status::Inactive, Status::Inactive}));
    QCOMPARE(outputs(simulator, {nandQ, nandNotQ}), (QVector<Status>{Status::Active, Status::Active}));
    simulator.set(norInputs, false);
    simulator.set(nandInputs, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {norQ, norNotQ}), kUnknown);
    QCOMPARE(outputs(simulator, {nandQ, nandNotQ}), kUnknown);
    QCOMPARE(simulator.counters().fallbackSettles, 0);
    QCOMPARE(simulator.counters().unconvergedPasses, 0);
}

void TestReferenceSimulator::testCrossCoupledLatchSetsAndHolds()
{
    // A Nor latch from gates, reset at power-on: each input's pulse sets or resets it, and it holds between them (§2.7)
    HandCircuit circuit;
    auto *set = circuit.input(false);
    auto *reset = circuit.input(true);
    const auto [q, notQ] = crossCoupled(circuit, ElementType::Nor, reset, set);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(outputs(simulator, {q, notQ}), kLow);
    const QVector<std::pair<Element *, bool>> steps{{reset, false}, {set, true}, {set, false}, {reset, true},
                                                    {reset, false}};
    const QVector<QVector<Status>> expected{kLow, kHigh, kHigh, kLow, kLow};
    for (int step = 0; step < steps.size(); ++step) {
        simulator.set(steps.at(step).first, steps.at(step).second);
        runInstant(simulator);
        QCOMPARE(outputs(simulator, {q, notQ}), expected.at(step));
    }
}

void TestReferenceSimulator::testFreeRunningRingSettlesToUnknown()
{
    // A Nand and two Nots in a ring, an odd number of inversions: disabled, the Nand's 0 input decides it and the ring
    // holds levels; enabled, it cannot settle at a level, so it settles at Unknown, and a ternary loop never
    // oscillates. A Not that reads itself stays Unknown from power-on (§2.7)
    HandCircuit circuit;
    auto *enable = circuit.input(false);
    auto *nand = circuit.add(ElementType::Nand, 2);
    auto *first = circuit.gate(ElementType::Not, {nand});
    auto *second = circuit.gate(ElementType::Not, {first});
    circuit.wire(enable, 0, nand, 0);
    circuit.wire(second, 0, nand, 1);
    auto *itself = circuit.add(ElementType::Not);
    circuit.wire(itself, 0, itself, 0);

    ReferenceSimulator simulator = poweredOn(circuit);
    const QVector<Status> disabled{Status::Active, Status::Inactive, Status::Active};
    const QVector<Status> unknown{Status::Unknown, Status::Unknown, Status::Unknown};
    QCOMPARE(outputs(simulator, {nand, first, second}), disabled);
    QCOMPARE(simulator.output(itself), Status::Unknown);
    simulator.set(enable, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {nand, first, second}), unknown);
    simulator.set(enable, false);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {nand, first, second}), disabled);
    QCOMPARE(simulator.output(itself), Status::Unknown);
    QCOMPARE(simulator.counters().unconvergedPasses, 0);
}

void TestReferenceSimulator::testLoopThatEveryOrderSettlesToALevelKeepsIt()
{
    // An Or and an And in a loop, a latch held by its hold input. Two switches set it together: in either order the
    // first sets it and the second keeps it, so it takes the level every order reaches. Released together while it
    // holds, in either order it keeps its level, and nothing outside the loop forces that level, so a loop that read
    // the two events' merge as Unknown would keep the Unknown. Released from its hold, it clears (§2.7)
    HandCircuit circuit;
    auto *firstSet = circuit.input(false);
    auto *secondSet = circuit.input(false);
    auto *hold = circuit.input(false);
    auto *either = circuit.add(ElementType::Or, 3);
    auto *held = circuit.gate(ElementType::And, {either, hold});
    circuit.wire(firstSet, 0, either, 0);
    circuit.wire(secondSet, 0, either, 1);
    circuit.wire(held, 0, either, 2);

    ReferenceSimulator simulator = poweredOn(circuit);
    const QVector<Status> low{Status::Inactive, Status::Inactive};
    const QVector<Status> high{Status::Active, Status::Active};
    QCOMPARE(outputs(simulator, {either, held}), low);
    simulator.set(hold, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {either, held}), low);
    simulator.set(firstSet, true);
    simulator.set(secondSet, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {either, held}), high);
    simulator.set(firstSet, false);
    simulator.set(secondSet, false);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {either, held}), high);
    simulator.set(hold, false);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {either, held}), low);
}

void TestReferenceSimulator::testOneEventReachingALoopByTwoPathsReadsUnknown()
{
    // One switch reaches a loop directly and through a Not: an And that reads it and an Or that reads its inverse,
    // each reading the other. Had the Not's change come first the loop would clear, had the switch's come first it
    // would set; one cause, so both inputs change in one event, and algorithm A reads both Unknown, where the loop
    // latches it (§2.7, §2.15)
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *both = circuit.add(ElementType::And, 2);
    auto *either = circuit.add(ElementType::Or, 2);
    circuit.wire(source, 0, both, 0);
    circuit.wire(either, 0, both, 1);
    circuit.wire(circuit.gate(ElementType::Not, {source}), 0, either, 0);
    circuit.wire(both, 0, either, 1);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(outputs(simulator, {both, either}), (QVector<Status>{Status::Inactive, Status::Active}));
    simulator.set(source, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {both, either}), kUnknown);
}

void TestReferenceSimulator::testLoopPastFiveEventsFollowsTheSubsetsOfItsEvents()
{
    // Six switches, three on each side of a Nor latch, released together: six events, past the orders enumerated, so
    // the search over their subsets follows them. Whichever side releases last decides the latch, so it reads
    // Unknown. Six switches into a ring of Or gates rise together: every order sets it (§2.7)
    HandCircuit circuit;
    QVector<Element *> resets;
    QVector<Element *> sets;
    for (int input = 0; input < 3; ++input) {
        resets.append(circuit.input(true));
        sets.append(circuit.input(true));
    }
    auto *q = circuit.add(ElementType::Nor, 4);
    auto *notQ = circuit.add(ElementType::Nor, 4);
    for (int port = 0; port < 3; ++port) {
        circuit.wire(resets.at(port), 0, q, port);
        circuit.wire(sets.at(port), 0, notQ, port);
    }
    circuit.wire(notQ, 0, q, 3);
    circuit.wire(q, 0, notQ, 3);
    QVector<Element *> rising;
    for (int input = 0; input < 6; ++input) {
        rising.append(circuit.input(false));
    }
    const QVector<Element *> ring = orRing(circuit, rising);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(outputs(simulator, {q, notQ}), (QVector<Status>{Status::Inactive, Status::Inactive}));
    QCOMPARE(outputs(simulator, ring), (QVector<Status>{Status::Unknown}));
    for (int input = 0; input < 3; ++input) {
        simulator.set(resets.at(input), false);
        simulator.set(sets.at(input), false);
    }
    for (const Element *source : std::as_const(rising)) {
        simulator.set(source, true);
    }
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {q, notQ}), kUnknown);
    QCOMPARE(outputs(simulator, ring), (QVector<Status>{Status::Active}));
    QCOMPARE(simulator.counters().pastWorkLimit, 0);
}

void TestReferenceSimulator::testLoopPastTheWorkLimitTakesTheOrdersWithAAlone()
{
    // Five switches and four pulses into a ring of Or gates: following every order with each pulse taking every value
    // at every step passes the work limit, so the settle follows the orders again with A alone between events, within
    // a limit of its own, and is counted. Every switch rises, so the ring sets (§2.7). The limits are provisional
    // (P5.24, ReferenceSimulator.h), so a changed constant fails here and not only the cases built from it
    QCOMPARE(ReferenceSimulator::kOrderedEvents, 5);
    QCOMPARE(ReferenceSimulator::kLoopWorkLimit, 1 << 18);
    HandCircuit circuit;
    QVector<Element *> toggle;
    QVector<Element *> drivers = pulses(circuit, ReferenceSimulator::kMovingInputs, toggle);
    for (int input = 0; input < ReferenceSimulator::kOrderedEvents; ++input) {
        drivers.append(circuit.input(false));
        toggle.append(drivers.last());
    }
    const QVector<Element *> ring = orRing(circuit, drivers);

    ReferenceSimulator simulator = poweredOn(circuit);
    for (const Element *source : std::as_const(toggle)) {
        simulator.set(source, true);
    }
    runInstant(simulator);
    QCOMPARE(outputs(simulator, ring), (QVector<Status>{Status::Active, Status::Active}));
    QCOMPARE(simulator.counters().pastWorkLimit, 1);
    QCOMPARE(simulator.counters().fallbackSettles, 0);
}

void TestReferenceSimulator::testLoopPastBothLimitsTakesTheFallback()
{
    // Sixteen switches into a ring of Or gates rise together: sixteen events, which no search within the work limit
    // covers, in either tier, so the settle takes the fallback, counted (§2.7, P5.21)
    HandCircuit circuit;
    QVector<Element *> drivers;
    for (int input = 0; input < 16; ++input) {
        drivers.append(circuit.input(false));
    }
    const QVector<Element *> ring = orRing(circuit, drivers);

    ReferenceSimulator simulator = poweredOn(circuit);
    for (const Element *source : std::as_const(drivers)) {
        simulator.set(source, true);
    }
    runInstant(simulator);
    QCOMPARE(outputs(simulator, ring), (QVector<Status>{Status::Active, Status::Active, Status::Active}));
    QCOMPARE(simulator.counters().pastWorkLimit, 1);
    QCOMPARE(simulator.counters().fallbackSettles, 1);
}

void TestReferenceSimulator::testLoopWithMoreThanFourMovingInputsTakesTheFallback()
{
    // An Or that reads itself and four pulses follows every value of each; with five pulses, past the four inputs
    // that may move at will, it takes the fallback, counted. A pulse may set the Or in some order, so either way it
    // reads Unknown (§2.7). The cap is the spec's number, so a changed constant fails here
    QCOMPARE(ReferenceSimulator::kMovingInputs, 4);
    for (const int count : {ReferenceSimulator::kMovingInputs, ReferenceSimulator::kMovingInputs + 1}) {
        HandCircuit circuit;
        QVector<Element *> toggle;
        const QVector<Element *> ring = orRing(circuit, pulses(circuit, count, toggle));

        ReferenceSimulator simulator = poweredOn(circuit);
        for (const Element *source : std::as_const(toggle)) {
            simulator.set(source, true);
        }
        runInstant(simulator);
        QCOMPARE(outputs(simulator, ring), (QVector<Status>{Status::Unknown}));
        QCOMPARE(simulator.counters().pastWorkLimit, 0);
        QCOMPARE(simulator.counters().fallbackSettles, (count > ReferenceSimulator::kMovingInputs) ? 1 : 0);
    }
}

void TestReferenceSimulator::testTwoSwitchesReleasedAtOnceRaceIntoANorLatch()
{
    // Two switches hold a Nor latch at S = R = 1 and are released in one instant: two causes, and the latch takes the
    // state of whichever releases last, so it reads Unknown. Released one per instant, it takes a level (§2.5, §2.7)
    HandCircuit circuit;
    auto *set = circuit.input(true);
    auto *reset = circuit.input(true);
    const auto [q, notQ] = crossCoupled(circuit, ElementType::Nor, reset, set);

    ReferenceSimulator simulator = poweredOn(circuit);
    ReferenceSimulator oneAtATime = simulator;
    simulator.set(set, false);
    simulator.set(reset, false);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {q, notQ}), kUnknown);
    oneAtATime.set(set, false);
    runInstant(oneAtATime);
    oneAtATime.set(reset, false);
    runInstant(oneAtATime);
    QCOMPARE(outputs(oneAtATime, {q, notQ}), kLow);
}

void TestReferenceSimulator::testGateBuiltRegisterClockingAnElementSamplesItsOldOutput()
{
    // The level-1 D flip-flop component, built from gates, and a D flip-flop element it feeds, on one clock: a shift
    // register. The component's loops publish after the edge's round, in which the element samples, so the element
    // takes the component's old output, a stage per edge (§2.5, §2.15)
    HandCircuit circuit;
    auto *data = circuit.input(true);
    auto *clock = circuit.input(false);
    auto *clear = circuit.input(false);
    auto *component = circuit.component(QStringLiteral("level1_d_flip_flop.panda"));
    circuit.wire(data, 0, component, QStringLiteral("D"));
    circuit.wire(clock, 0, component, QStringLiteral("Clock"));
    circuit.wire(circuit.add(ElementType::InputVcc), 0, component, QStringLiteral("Preset"));
    circuit.wire(clear, 0, component, QStringLiteral("Clear"));
    auto *shown = circuit.add(ElementType::Led);
    circuit.wire(component, QStringLiteral("Q"), shown, 0);
    auto *element = circuit.add(ElementType::DFlipFlop);
    circuit.wire(component, QStringLiteral("Q"), element, 0);
    circuit.wire(clock, 0, element, 1);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(simulator.output(shown), Status::Inactive);
    simulator.set(clear, true);
    runInstant(simulator);
    // Each edge: the component's Q, then the element's
    const QVector<std::pair<bool, QVector<Status>>> edges{
        {true, {Status::Active, Status::Inactive}},
        {true, {Status::Active, Status::Active}},
        {false, {Status::Inactive, Status::Active}},
        {false, {Status::Inactive, Status::Inactive}},
    };
    for (const auto &[level, expected] : edges) {
        simulator.set(data, level);
        runInstant(simulator);
        simulator.set(clock, true);
        runInstant(simulator);
        QCOMPARE((QVector<Status>{simulator.output(shown), simulator.output(element)}), expected);
        simulator.set(clock, false);
        runInstant(simulator);
    }
}

void TestReferenceSimulator::testLevel1JkComponentResetsAndHoldsAndRacesToSet()
{
    // The level-1 JK component, a master-slave built from gates: its master open while the clock is high, through the
    // clock, and its slave while it is low, through a Not of the clock, the slave's outputs fed back to the master's J
    // and K gates, all one loop. Cleared, then clock pulses, a rise and a fall in two instants, with J and K held:
    // the reset and the hold follow the textbook, since no enable's Unknown in algorithm A reaches a latch that would
    // change. At the set's rise, one event changes both enables: A reads both Unknown, the slave's Unknown reaches the
    // open master through the feedback, and the loop latches it, so the set reads Unknown (§2.7, §2.15).
    // The literal §2.7 reads the race through the clock's Not, so the set reads Unknown, not the textbook's value over
    // clock pulses, set and toggle (P5.60)
    HandCircuit circuit;
    auto *j = circuit.input(false);
    auto *k = circuit.input(true);
    auto *clock = circuit.input(false);
    auto *clear = circuit.input(false);
    auto *component = circuit.component(QStringLiteral("level1_jk_flip_flop.panda"));
    circuit.wire(j, 0, component, QStringLiteral("J"));
    circuit.wire(k, 0, component, QStringLiteral("K"));
    circuit.wire(clock, 0, component, QStringLiteral("Clock"));
    circuit.wire(circuit.add(ElementType::InputVcc), 0, component, QStringLiteral("Preset"));
    circuit.wire(clear, 0, component, QStringLiteral("Clear"));
    auto *q = circuit.add(ElementType::Led);
    auto *notQ = circuit.add(ElementType::Led);
    circuit.wire(component, QStringLiteral("Q"), q, 0);
    circuit.wire(component, QStringLiteral("Q_bar"), notQ, 0);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(outputs(simulator, {q, notQ}), kLow);
    simulator.set(clear, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {q, notQ}), kLow);
    struct Step
    {
        bool j;
        bool k;
        QVector<Status> expected;
    };
    const QVector<Step> steps{
        {false, true, kLow},     // Reset
        {false, false, kLow},    // Hold
        {true, false, kUnknown}, // Set: the race
    };
    for (const Step &step : steps) {
        simulator.set(j, step.j);
        simulator.set(k, step.k);
        runInstant(simulator);
        clockPulse(simulator, clock);
        QCOMPARE(outputs(simulator, {q, notQ}), step.expected);
    }
}

void TestReferenceSimulator::testGateBuiltCounterRacesAtItsFirstEdge()
{
    // Two level-1 D flip-flop components and their increment logic, a 2-bit counter. Each component's master is open
    // through a Not of the clock and its slave through the clock, and the low bit's data is the Not of its own Q, so
    // the master, the slave and the Not are one loop. Cleared, it reads 00; at the first rise one event changes both
    // enables, algorithm A reads both Unknown, the slave's Unknown comes back through the Not into the open master,
    // and the loop latches it: both bits read Unknown from the first pulse on (§2.7, §2.15).
    // The literal §2.7 reads the race through the clock's Not, so the counter reads Unknown, not the clean count on
    // pulses that §4.4 expects of a gate-built counter (P5.61)
    HandCircuit circuit;
    auto *clock = circuit.input(false);
    auto *clear = circuit.input(false);
    const GateBuiltFlipFlop low = gateBuiltFlipFlop(circuit, clock, clear);
    const GateBuiltFlipFlop high = gateBuiltFlipFlop(circuit, clock, clear);
    auto *toggle = circuit.add(ElementType::Not);
    circuit.wire(low.component, QStringLiteral("Q"), toggle, 0);
    circuit.wire(toggle, 0, low.component, QStringLiteral("D"));
    auto *sum = circuit.add(ElementType::Xor, 2);
    circuit.wire(low.component, QStringLiteral("Q"), sum, 0);
    circuit.wire(high.component, QStringLiteral("Q"), sum, 1);
    circuit.wire(sum, 0, high.component, QStringLiteral("D"));

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(clear, true);
    runInstant(simulator);
    QCOMPARE(outputs(simulator, {high.shown, low.shown}), (QVector<Status>{Status::Inactive, Status::Inactive}));
    clockPulse(simulator, clock);
    QCOMPARE(outputs(simulator, {high.shown, low.shown}), kUnknown);
}

void TestReferenceSimulator::testGateBuiltRegisterWithAHoldMuxHoldsOnCleanEdges()
{
    // A level-1 D flip-flop component whose data is a Mux of its own Q (held) and a data switch (loaded), its select
    // the load switch, one loop with the component's latches. On a clean pulse it holds whatever the data does, since
    // its master and slave agree, so algorithm A's Unknown enables change neither; it loads when asked, since the Mux
    // then reads the data whatever Q reads (§2.7)
    HandCircuit circuit;
    auto *clock = circuit.input(false);
    auto *clear = circuit.input(false);
    auto *data = circuit.input(false);
    auto *load = circuit.input(false);
    const GateBuiltFlipFlop flipFlop = gateBuiltFlipFlop(circuit, clock, clear);
    auto *hold = circuit.add(ElementType::Mux);
    circuit.wire(flipFlop.component, QStringLiteral("Q"), hold, 0);
    circuit.wire(data, 0, hold, 1);
    circuit.wire(load, 0, hold, 2);
    circuit.wire(hold, 0, flipFlop.component, QStringLiteral("D"));

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(clear, true);
    runInstant(simulator);
    QCOMPARE(simulator.output(flipFlop.shown), Status::Inactive);
    // Each step: the data switch, the load switch, and Q after a clean pulse
    struct Step
    {
        bool data;
        bool load;
        Status expected;
    };
    const QVector<Step> steps{
        {true, false, Status::Inactive},
        {true, true, Status::Active},
        {false, false, Status::Active},
        {false, true, Status::Inactive},
        {true, false, Status::Inactive},
    };
    for (const Step &step : steps) {
        simulator.set(data, step.data);
        simulator.set(load, step.load);
        runInstant(simulator);
        clockPulse(simulator, clock);
        QCOMPARE(simulator.output(flipFlop.shown), step.expected);
    }
}

void TestReferenceSimulator::testLoopTransientReachesAFlipFlop()
{
    // An Or that reads a switch and its Not, in a loop with an And held low: the Or is 1 at every level. The switch's
    // one event takes both of its inputs together, so algorithm A reads them Unknown and the Or goes Unknown and back
    // to 1, a way that moves it twice: it publishes as a pulse, and the flip-flop it clocks may have risen (§2.8)
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *either = circuit.add(ElementType::Or, 3);
    auto *held = circuit.add(ElementType::And, 2);
    circuit.wire(source, 0, either, 0);
    circuit.wire(circuit.gate(ElementType::Not, {source}), 0, either, 1);
    circuit.wire(held, 0, either, 2);
    circuit.wire(either, 0, held, 0);
    circuit.wire(circuit.input(false), 0, held, 1);
    auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), either);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(simulator.output(either), Status::Active);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    simulator.set(source, true);
    runInstant(simulator);
    QCOMPARE(simulator.output(either), Status::Active);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testLatchPassesAPulseOnToAFlipFlop()
{
    // A transparent D latch whose data may pulse: in some way its Q follows the pulse up and back, two moves, so it
    // publishes as a pulse, and the flip-flop it clocks may have risen (§2.8)
    HandCircuit circuit;
    QVector<Element *> toggle;
    auto *latch = circuit.add(ElementType::DLatch);
    circuit.wire(pulses(circuit, 1, toggle).first(), 0, latch, 0);
    circuit.wire(circuit.input(true), 0, latch, 1);
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
    circuit.wire(latch, 0, flipFlop, 1);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(pair(simulator, latch), kLow);
    for (const Element *source : std::as_const(toggle)) {
        simulator.set(source, true);
    }
    runInstant(simulator);
    QCOMPARE(pair(simulator, latch), kLow);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testDivergentUnknownIsOneLevelPerOrderInLaterRounds()
{
    // A Nor latch races in the first round and reads a divergent Unknown from the second. Two flip-flops in a chain
    // take a third switch's edge to the third round, where x rises. A Xor of the latch's Q and x flips in every order,
    // since Q is one level per order, though its value stays Unknown: it may pulse, and the flip-flop it clocks, whose
    // data is x, may sample x's new level. In the next instant the latch's Unknown is a value: a Xor of it and a switch
    // that rises does not pulse, and the flip-flop it clocks, whose data is that switch, holds (§2.5, §2.8)
    HandCircuit circuit;
    const RacedLatch latch = racedLatch(circuit);
    auto *start = circuit.input(false);
    auto *vcc = circuit.add(ElementType::InputVcc);
    auto *rising = flipFlopOf(circuit, vcc, flipFlopOf(circuit, vcc, start));
    auto *sampled = flipFlopOf(circuit, rising, circuit.gate(ElementType::Xor, {latch.q, rising}));
    auto *later = circuit.input(false);
    auto *held = flipFlopOf(circuit, later, circuit.gate(ElementType::Xor, {latch.q, later}));

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(latch.set, false);
    simulator.set(latch.reset, false);
    simulator.set(start, true);
    runInstant(simulator);
    QCOMPARE(simulator.output(latch.q), Status::Unknown);
    QCOMPARE(simulator.output(rising), Status::Active);
    QCOMPARE(pair(simulator, sampled), kUnknown);
    QCOMPARE(pair(simulator, held), kLow);
    simulator.set(later, true);
    runInstant(simulator);
    QCOMPARE(pair(simulator, held), kLow);
}

void TestReferenceSimulator::testGateMarksAnUnknownThatADivergentInputCanDecide()
{
    // An Or of an open input that reads Unknown and a racing latch's Q: it stays Unknown as the latch's Q goes from 0
    // to a divergent Unknown, but Q at 1 makes it 1, so its Unknown is divergent. The flip-flop it clocks takes each
    // level of it for a whole branch, and in the branch at 1 its clock went from Unknown to 1, which may rise (§2.8).
    // The Or's mark turning on also publishes it as a pulse, which the branches cover here
    HandCircuit circuit;
    const RacedLatch latch = racedLatch(circuit);
    auto *either = circuit.add(ElementType::Or, 2);
    HandCircuit::open(either, 0, Status::Unknown);
    circuit.wire(latch.q, 0, either, 1);
    auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), either);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(simulator.output(either), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    simulator.set(latch.set, false);
    simulator.set(latch.reset, false);
    runInstant(simulator);
    QCOMPARE(simulator.output(either), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testMemoryTakesEachLevelOfADivergentInputForAWholeBranch()
{
    // Two divergent Unknowns, a racing latch's Q (a loop's) and the Q of a flip-flop whose data changes at its edge
    // (a memory node's), each into the data and the ~Preset of a flip-flop clocked in a later round of the instant.
    // Each Unknown is one level per order: at 0 the preset holds Q high, at 1 the edge loads 1, so Q is 1 in every
    // branch; read both ways as two Unknowns, a released preset with data 0 would load 0 (§2.6, §2.8)
    HandCircuit circuit;
    const RacedLatch latch = racedLatch(circuit);
    auto *start = circuit.input(false);
    auto *data = circuit.input(false);
    auto *raced = flipFlopOf(circuit, data, start);
    auto *vcc = circuit.add(ElementType::InputVcc);
    auto *clock = flipFlopOf(circuit, vcc, flipFlopOf(circuit, vcc, start));
    QVector<Element *> readers;
    for (Element *divergent : {latch.q, raced}) {
        auto *reader = flipFlopOf(circuit, divergent, clock);
        circuit.wire(divergent, 0, reader, 2);
        readers.append(reader);
    }

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(pair(simulator, readers.at(0)), kHigh);
    QCOMPARE(pair(simulator, readers.at(1)), kHigh);
    simulator.set(latch.set, false);
    simulator.set(latch.reset, false);
    simulator.set(start, true);
    simulator.set(data, true);
    runInstant(simulator);
    QCOMPARE(simulator.output(latch.q), Status::Unknown);
    QCOMPARE(simulator.output(raced), Status::Unknown);
    QCOMPARE(simulator.output(clock), Status::Active);
    QCOMPARE(pair(simulator, readers.at(0)), kHigh);
    QCOMPARE(pair(simulator, readers.at(1)), kHigh);
}

void TestReferenceSimulator::testFallbackPulsesWhatAMakesUnknown()
{
    // A chain of Or gates, seven switches to a gate, the last into an And with a hold switch that the first reads: a
    // loop, cleared at power-on by the hold, and a flip-flop clocked by the Not of its first gate. Three switches rise
    // together: every order takes the gate once from 0 to 1, so the Not falls once and the flip-flop holds. Sixteen
    // switches take the fallback, which reads every changed input Unknown in A, and what A makes Unknown pulses: the
    // Not may rise, and the flip-flop may have loaded (§2.7)
    for (const int count : {3, 16}) {
        HandCircuit circuit;
        QVector<Element *> switches;
        for (int input = 0; input < count; ++input) {
            switches.append(circuit.input(false));
        }
        QVector<Element *> ring;
        for (int first = 0; first < count; first += 7) {
            const int inputs = std::min(7, count - first);
            ring.append(circuit.add(ElementType::Or, inputs + 1));
            for (int port = 0; port < inputs; ++port) {
                circuit.wire(switches.at(first + port), 0, ring.last(), port);
            }
        }
        auto *hold = circuit.input(false);
        auto *held = circuit.gate(ElementType::And, {ring.last(), hold});
        for (int gate = 0; gate < ring.size(); ++gate) {
            circuit.wire((gate == 0) ? held : ring.at(gate - 1), 0, ring.at(gate), ring.at(gate)->inputSize() - 1);
        }
        auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc),
                                    circuit.gate(ElementType::Not, {ring.first()}));

        ReferenceSimulator simulator = poweredOn(circuit);
        simulator.set(hold, true);
        runInstant(simulator);
        QCOMPARE(simulator.output(ring.first()), Status::Inactive);
        QCOMPARE(pair(simulator, flipFlop), kLow);
        for (const Element *source : std::as_const(switches)) {
            simulator.set(source, true);
        }
        runInstant(simulator);
        QCOMPARE(simulator.output(ring.first()), Status::Active);
        QCOMPARE(simulator.counters().fallbackSettles, (count > 3) ? 1 : 0);
        QCOMPARE(pair(simulator, flipFlop), (count > 3) ? kUnknown : kLow);
    }
}

void TestReferenceSimulator::testLatchFeedingItselfTripsThroughItsSamples()
{
    // Two D latches, each with its data the Not of its Q: enabled, a latch samples its own change every round, so its
    // rounds repeat a state, and it trips: it stores Unknown. The warning comes once, at the first trip (§2.9)
    HandCircuit circuit;
    QVector<Element *> enables;
    QVector<Element *> latches;
    for (int latch = 0; latch < 2; ++latch) {
        enables.append(circuit.input(false));
        latches.append(circuit.add(ElementType::DLatch));
        circuit.wire(circuit.gate(ElementType::Not, {latches.last()}), 0, latches.last(), 0);
        circuit.wire(enables.last(), 0, latches.last(), 1);
    }

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(pair(simulator, latches.at(0)), kLow);
    QCOMPARE(simulator.counters().trips, 0);
    for (int latch = 0; latch < 2; ++latch) {
        simulator.set(enables.at(latch), true);
        runInstant(simulator);
        QCOMPARE(pair(simulator, latches.at(latch)), kUnknown);
        QCOMPARE(simulator.counters().trips, latch + 1);
        QCOMPARE(simulator.counters().budgetStops, 0);
        QCOMPARE(simulator.counters().oscillationWarnings, 1);
    }
    QCOMPARE(pair(simulator, latches.at(0)), kUnknown);
}

void TestReferenceSimulator::testFlipFlopDrivenByItsOwnOutputsTrips()
{
    // A D flip-flop whose ~Preset reads its Q and whose ~Clear reads its ~Q: at power-on Q low asserts the preset,
    // which takes Q high and asserts the clear, and so on, a round each, until the rounds repeat a state and it trips.
    // Its Unknowns then reach the preset and the clear together; in the order that takes the clear's input to Unknown
    // first, the preset, still asserted, takes Q from the stored Unknown to 1, and Q goes back to Unknown with the
    // preset's input: a move while the merge keeps Unknown, so Q pulses (§2.8). The pulse comes back through the
    // preset the same, a second trip, which does not read it again. A clock alone cannot trip in zero delay, since a
    // flip-flop's Q falls only at an edge its own change ends (§2.9)
    HandCircuit circuit;
    auto *flipFlop = flipFlopOf(circuit, circuit.input(false), circuit.input(false));
    circuit.wire(flipFlop, 0, flipFlop, 2);
    circuit.wire(flipFlop, 1, flipFlop, 3);

    const ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
    QCOMPARE(simulator.counters().trips, 2);
    QCOMPARE(simulator.counters().oscillationWarnings, 1);
    QCOMPARE(simulator.counters().budgetStops, 0);
}

void TestReferenceSimulator::testLatchedPulseThatComesBackTrips()
{
    // A transparent D latch whose data is the Or of a Xor that may pulse and of its own Q: the latch passes the pulse
    // on as a pulse of its Q, which comes back through the Or as the same pulse, so the third round would repeat the
    // second's state, its pulses included. The latch published only pulses, and it cycled: it trips (§2.9)
    HandCircuit circuit;
    QVector<Element *> toggle;
    auto *latch = circuit.add(ElementType::DLatch);
    circuit.wire(circuit.input(true), 0, latch, 1);
    auto *data = circuit.add(ElementType::Or, 2);
    circuit.wire(pulses(circuit, 1, toggle).first(), 0, data, 0);
    circuit.wire(latch, 0, data, 1);
    circuit.wire(data, 0, latch, 0);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(pair(simulator, latch), kLow);
    for (const Element *source : std::as_const(toggle)) {
        simulator.set(source, true);
    }
    runInstant(simulator);
    QCOMPARE(pair(simulator, latch), kUnknown);
    QCOMPARE(simulator.counters().trips, 1);
    QCOMPARE(simulator.counters().rounds, 3);
}

void TestReferenceSimulator::testTripLetsTheLogicSettleBeforeMemorySamplesIt()
{
    // A D latch feeding itself through a Not, and a flip-flop whose data is that Not, clocked by a switch: the trip's
    // Unknown reaches the Not in a round, so the logic settles at Unknown, and the flip-flop, which did not cycle,
    // loads that Unknown at its next edge (§2.9)
    HandCircuit circuit;
    auto *enable = circuit.input(false);
    auto *latch = circuit.add(ElementType::DLatch);
    auto *inverted = circuit.gate(ElementType::Not, {latch});
    circuit.wire(inverted, 0, latch, 0);
    circuit.wire(enable, 0, latch, 1);
    auto *clock = circuit.input(false);
    auto *flipFlop = flipFlopOf(circuit, inverted, clock);

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(enable, true);
    runInstant(simulator);
    QCOMPARE(simulator.counters().trips, 1);
    QCOMPARE(pair(simulator, latch), kUnknown);
    QCOMPARE(simulator.output(inverted), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    simulator.set(clock, true);
    runInstant(simulator);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testRoundBudgetStopsAnInstantWithItsPublicationsInFlight()
{
    // A ripple chain of toggle flip-flops, each clocked by the last one's Q: a rise of the first clock takes a round
    // per stage, and a round more applies the last stage's publication. 999 stages take the budget's 1,000 rounds
    // exactly; 1,000 stages are stopped by it, the last stage's publication in flight, which lands at the next instant
    // (§2.9). The budget is the spec's number, so a changed constant fails here and not only the cases built from it
    QCOMPARE(ReferenceSimulator::kRoundBudget, 1000);
    for (const int count : {ReferenceSimulator::kRoundBudget - 1, ReferenceSimulator::kRoundBudget}) {
        HandCircuit circuit;
        auto *clock = circuit.input(false);
        auto *vcc = circuit.add(ElementType::InputVcc);
        QVector<Element *> stages;
        for (int stage = 0; stage < count; ++stage) {
            auto *flipFlop = circuit.add(ElementType::TFlipFlop);
            circuit.wire(vcc, 0, flipFlop, 0);
            circuit.wire(stages.isEmpty() ? clock : stages.last(), 0, flipFlop, 1);
            stages.append(flipFlop);
        }

        ReferenceSimulator simulator = poweredOn(circuit);
        simulator.set(clock, true);
        runInstant(simulator);
        const bool stopped = (count == ReferenceSimulator::kRoundBudget);
        QCOMPARE(simulator.counters().rounds, ReferenceSimulator::kRoundBudget);
        QCOMPARE(simulator.counters().budgetStops, stopped ? 1 : 0);
        QCOMPARE(pair(simulator, stages.at(count - 2)), kHigh);
        QCOMPARE(pair(simulator, stages.last()), stopped ? kLow : kHigh);
        runInstant(simulator);
        QCOMPARE(pair(simulator, stages.last()), kHigh);
        QCOMPARE(simulator.counters().budgetStops, stopped ? 1 : 0);
    }
}

namespace TestReferenceSimulatorDetail {

/// A clock's waveform as the ruling of §3.7 (R8, P5.D36) gives it at 10 Hz, its period 100 ms: its level at power-on,
/// and the times, in milliseconds, at which it changes.
struct Waveform
{
    double delay;
    bool start;
    QVector<int> changes;
};

const QVector<Waveform> kPhaseRuling{
    {-1.0, true, {50, 100}},
    {-0.75, false, {25, 75}},
    {-0.5, false, {50, 100}},
    {-0.25, true, {25, 75}},
    {0.0, true, {50, 100}},
    {0.25, false, {25, 75, 125}},
    {0.5, false, {50, 100, 150}},
    {0.75, true, {25, 75, 125, 175}},
    {1.0, true, {50, 100, 150, 200}},
};

/// Each waveform of the ruling, run by a 10 Hz clock in \a mode: the level at power-on, and at each change the level
/// before it at its time and the other one a nanosecond after. The failures, named by their delays.
QStringList phaseRulingFailures(const ReferenceSimulator::Mode mode)
{
    QStringList failures;
    for (const Waveform &waveform : kPhaseRuling) {
        HandCircuit circuit;
        auto *clock = circuit.clock(10.0, waveform.delay);
        ReferenceSimulator simulator = poweredOn(circuit, mode);
        bool level = waveform.start;
        QStringList seen;
        const auto check = [&](const QString &at) {
            if (simulator.output(clock) != (level ? Status::Active : Status::Inactive)) {
                seen << at;
            }
        };
        check(QStringLiteral("power-on"));
        for (const int change : waveform.changes) {
            tickTo(simulator, change * kMs);
            check(QStringLiteral("%1 ms").arg(change));
            level = !level;
            tickTo(simulator, (change * kMs) + 1);
            check(QStringLiteral("%1 ms + 1 ns").arg(change));
        }
        if (!seen.isEmpty()) {
            failures << QStringLiteral("delay %1 at %2").arg(waveform.delay).arg(seen.join(QStringLiteral(", ")));
        }
    }
    return failures;
}

} // namespace TestReferenceSimulatorDetail

void TestReferenceSimulator::testClockDelayIsAPhase()
{
    // A clock's delay d, from -1 to 1, is a phase: HIGH at t when (t - d · P) mod P < P / 2, powering on at that level
    // at time 0, its edges the changes after time 0, so d and d ± 1 are one waveform and ±0.5 the inverted clock
    // (§2.11, P5.D36). The waveforms are the ruling's (§3.7, R8), at 10 Hz
    const QStringList failures = phaseRulingFailures(ReferenceSimulator::Mode::Functional);
    QVERIFY2(failures.isEmpty(), qPrintable(failures.join(QStringLiteral("; "))));
}

void TestReferenceSimulator::testFunctionalClockTogglesAfterMoreThanItsHalfPeriod()
{
    // A 10 Hz clock, its half period 50 ms, on wall time: an edge once more than a half period has passed since its
    // reference, which then advances by exactly a half period, and a tick runs every edge due since the last one, each
    // an instant at its time (§2.11, §2.12). A toggle flip-flop counts the rises
    HandCircuit circuit;
    auto *clock = circuit.clock(10.0);
    auto *toggle = circuit.add(ElementType::TFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, toggle, 0);
    circuit.wire(clock, 0, toggle, 1);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(simulator.output(clock), Status::Active);
    const int instants = simulator.counters().instants;
    tickTo(simulator, 50 * kMs);
    QCOMPARE(simulator.output(clock), Status::Active);
    QCOMPARE(simulator.counters().instants, instants);
    tickTo(simulator, (50 * kMs) + 1);
    QCOMPARE(simulator.output(clock), Status::Inactive);
    tickTo(simulator, (100 * kMs) + 1);
    QCOMPARE(simulator.output(clock), Status::Active);
    QCOMPARE(pair(simulator, toggle), kHigh);
    // One tick across the edges at 150, 200 and 250 ms
    tickTo(simulator, (250 * kMs) + 1);
    QCOMPARE(simulator.output(clock), Status::Inactive);
    QCOMPARE(pair(simulator, toggle), kLow);
    QCOMPARE(simulator.counters().instants, instants + 5);
}

void TestReferenceSimulator::testTemporalClockEdgesFallOnItsPhaseGrid()
{
    // In temporal mode a clock's edges are events at d · P + k · half period of simulated time (§2.11): the ruling's
    // waveforms hold there too. A Not of 3 ns reads a clock of delay 0.25, which rises at 25 ms: the edge is an instant
    // at its own time inside a tick's window, so the Not falls at 25 ms + 3 ns, whatever the window
    const QStringList failures = phaseRulingFailures(ReferenceSimulator::Mode::Temporal);
    QVERIFY2(failures.isEmpty(), qPrintable(failures.join(QStringLiteral("; "))));

    HandCircuit circuit;
    auto *clock = circuit.clock(10.0, 0.25);
    auto *inverted = circuit.gate(ElementType::Not, {clock});
    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 3}});
    tickTo(simulator, 10 * kMs);
    QCOMPARE(simulator.output(inverted), Status::Active);
    tickTo(simulator, (25 * kMs) + 3);
    QCOMPARE(simulator.output(clock), Status::Active);
    QCOMPARE(simulator.output(inverted), Status::Active);
    tickTo(simulator, (25 * kMs) + 4);
    QCOMPARE(simulator.output(inverted), Status::Inactive);
}

void TestReferenceSimulator::testSpeedDoesNotChangeWhatAClockDoes()
{
    // The speed only maps simulated time to wall time (§2.11): a 1 kHz clock into a ripple counter of four toggle
    // flip-flops, each after the first clocked by the last one's ~Q, run to 10.2 ms in windows of 1 µs, of 1 ms and in
    // one window, counts the clock's ten rises in each
    HandCircuit circuit;
    auto *clock = circuit.clock(1000.0);
    QVector<Element *> stages;
    for (int stage = 0; stage < 4; ++stage) {
        auto *flipFlop = circuit.add(ElementType::TFlipFlop);
        circuit.wire(circuit.add(ElementType::InputVcc), 0, flipFlop, 0);
        circuit.wire(stages.isEmpty() ? clock : stages.last(), stages.isEmpty() ? 0 : 1, flipFlop, 1);
        stages.append(flipFlop);
    }

    const qint64 end = (10 * kMs) + (kMs / 5);
    QVector<int> instants;
    for (const qint64 window : {qint64{1'000}, kMs, end}) {
        ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal);
        withTimeout([&simulator, window, end] {
            for (qint64 time = window; time < end + window; time += window) {
                simulator.tickTo(std::min(time, end));
            }
        });
        // Ten is 1010, the first stage the least significant bit
        QCOMPARE(outputs(simulator, stages),
                 (QVector<Status>{Status::Inactive, Status::Active, Status::Inactive, Status::Active}));
        instants.append(simulator.counters().instants);
    }
    QCOMPARE(instants.at(1), instants.at(0));
    QCOMPARE(instants.at(2), instants.at(0));
}

void TestReferenceSimulator::testFunctionalChangeTakesItsTimeBetweenEdges()
{
    // A functional tick runs everything due since the last tick in time order, each user change at the time it was
    // made (§2.12). A 1 kHz clock rises at 1 ms and 2 ms; one data switch changes at 0.7 ms, before the first rise, and
    // another at 1.2 ms, after it: one tick to 1.6 ms loads the first and not the second, which the rise at 2 ms loads
    HandCircuit circuit;
    auto *clock = circuit.clock(1000.0);
    auto *before = circuit.input(false);
    auto *after = circuit.input(false);
    auto *early = flipFlopOf(circuit, before, clock);
    auto *late = flipFlopOf(circuit, after, clock);

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.setAt(700'000, before, true);
    simulator.setAt(1'200'000, after, true);
    tickTo(simulator, 1'600'000);
    QCOMPARE(pair(simulator, early), kHigh);
    QCOMPARE(pair(simulator, late), kLow);
    tickTo(simulator, 2'100'000);
    QCOMPARE(pair(simulator, late), kHigh);
}

void TestReferenceSimulator::testTemporalTickRunsTheUsersChangesBeforeTheEdgesDueAtItsStart()
{
    // A 10 Hz clock rises at 100 ms, the start of the tick: the user's change to the data runs first, as an instant of
    // its own, and the edge then loads it. Run after the edge it would load 0, and in the edge's instant, Unknown (§2.12)
    HandCircuit circuit;
    auto *clock = circuit.clock(10.0);
    auto *data = circuit.input(false);
    auto *flipFlop = flipFlopOf(circuit, data, clock);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal);
    tickTo(simulator, 100 * kMs);
    QCOMPARE(simulator.output(clock), Status::Inactive);
    const int instants = simulator.counters().instants;
    simulator.set(data, true);
    tickTo(simulator, (100 * kMs) + 1);
    QCOMPARE(simulator.output(clock), Status::Active);
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    QCOMPARE(simulator.counters().instants, instants + 2);
}

void TestReferenceSimulator::testTemporalStartWithNoChangeDueRunsNoInstant()
{
    // A temporal tick with no change due runs no instant of its own, and one with nothing due in its window runs none
    // at all (§2.12). A 10 Hz clock falls at 50 ms
    HandCircuit circuit;
    auto *clock = circuit.clock(10.0);
    auto *shown = circuit.add(ElementType::Led);
    circuit.wire(clock, 0, shown, 0);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal);
    QCOMPARE(simulator.counters().instants, 1);
    tickTo(simulator, 10 * kMs);
    QCOMPARE(simulator.counters().instants, 1);
    tickTo(simulator, (50 * kMs) + 1);
    QCOMPARE(simulator.counters().instants, 2);
    QCOMPARE(simulator.output(shown), Status::Inactive);
    QCOMPARE(simulator.time(), (50 * kMs) + 1);
}

void TestReferenceSimulator::testOnlyTheChangedSourcesAreSeeded()
{
    // Only the changed sources are seeded, and a tick with nothing due does nothing (§2.12): a switch set to the level
    // it has queues nothing, so the tick runs no instant; one set to the other level runs one, in both modes
    for (const auto mode : {ReferenceSimulator::Mode::Functional, ReferenceSimulator::Mode::Temporal}) {
        HandCircuit circuit;
        auto *held = circuit.input(true);
        auto *changed = circuit.input(false);
        auto *both = circuit.gate(ElementType::And, {held, changed});

        ReferenceSimulator simulator = poweredOn(circuit, mode);
        const int instants = simulator.counters().instants;
        simulator.set(held, true);
        tickTo(simulator, kMs);
        QCOMPARE(simulator.counters().instants, instants);
        simulator.set(held, true);
        simulator.set(changed, true);
        tickTo(simulator, 2 * kMs);
        QCOMPARE(simulator.counters().instants, instants + 1);
        QCOMPARE(simulator.output(both), Status::Active);
    }
}

void TestReferenceSimulator::testRingWithDelaysOscillatesInSimulatedTime()
{
    // A Nand of 10 ns that reads an enable and itself: a loop through a delayed node runs in time, so enabled at 20 ns
    // it oscillates, its output changing every 10 ns, and never trips (§2.7, §2.10)
    HandCircuit circuit;
    auto *enable = circuit.input(false);
    auto *ring = circuit.add(ElementType::Nand, 2);
    circuit.wire(enable, 0, ring, 0);
    circuit.wire(ring, 0, ring, 1);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{ring, 10}});
    QCOMPARE(simulator.output(ring), Status::Unknown);
    tickTo(simulator, 20);
    QCOMPARE(simulator.output(ring), Status::Active);
    simulator.set(enable, true);
    for (int change = 1; change <= 20; ++change) {
        tickTo(simulator, 20 + (10 * change));
        QCOMPARE(simulator.output(ring), ((change % 2) != 0) ? Status::Active : Status::Inactive);
        tickTo(simulator, 21 + (10 * change));
        QCOMPARE(simulator.output(ring), ((change % 2) != 0) ? Status::Inactive : Status::Active);
    }
    QCOMPARE(simulator.counters().trips, 0);
    QCOMPARE(simulator.counters().budgetStops, 0);
}

void TestReferenceSimulator::testPulseShorterThanTheDelayIsSwallowed()
{
    // A Not of 10 ns whose input rises at 20 ns and falls at 25 ns: its result at 25 ns is the value it shows, which
    // supersedes the publication it had pending, so it never falls and publishes nothing: after the input's two
    // instants, none runs (§2.10, inertial delay)
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {source});

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}});
    tickTo(simulator, 20);
    QCOMPARE(simulator.output(inverted), Status::Active);
    const int instants = simulator.counters().instants;
    simulator.set(source, true);
    tickTo(simulator, 25);
    simulator.set(source, false);
    for (const qint64 time : {qint64{30}, qint64{31}, qint64{36}, qint64{100}}) {
        tickTo(simulator, time);
        QCOMPARE(simulator.output(inverted), Status::Active);
    }
    QCOMPARE(simulator.counters().instants, instants + 2);
}

void TestReferenceSimulator::testNewerResultSupersedesAPendingOne()
{
    // An And of 10 ns of a switch and an Or of a switch and an open Unknown input: the first switch rises at 20 ns, so
    // the And schedules 1 at 30 ns; the Or goes Unknown at 25 ns, so it schedules Unknown at 35 ns, which supersedes
    // the 1: it never shows 1 (§2.10)
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(true);
    auto *either = circuit.add(ElementType::Or, 2);
    circuit.wire(second, 0, either, 0);
    HandCircuit::open(either, 1, Status::Unknown);
    auto *both = circuit.gate(ElementType::And, {first, either});

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{both, 10}});
    tickTo(simulator, 20);
    QCOMPARE(simulator.output(both), Status::Inactive);
    simulator.set(first, true);
    tickTo(simulator, 25);
    simulator.set(second, false);
    tickTo(simulator, 31);
    QCOMPARE(simulator.output(both), Status::Inactive);
    tickTo(simulator, 35);
    QCOMPARE(simulator.output(both), Status::Inactive);
    tickTo(simulator, 36);
    QCOMPARE(simulator.output(both), Status::Unknown);
}

void TestReferenceSimulator::testDelayedDataPathMissesTheEdge()
{
    // A 10 Hz clock rises at 100 ms into two flip-flops, each whose data passes through an And of 10 ns: a change 15 ns
    // before the edge arrives 5 ns before it and is loaded; one 5 ns before the edge arrives 5 ns after it and is not
    // (§2.10)
    HandCircuit circuit;
    auto *clock = circuit.clock(10.0);
    auto *vcc = circuit.add(ElementType::InputVcc);
    auto *early = circuit.input(false);
    auto *late = circuit.input(false);
    auto *earlyPath = circuit.gate(ElementType::And, {early, vcc});
    auto *latePath = circuit.gate(ElementType::And, {late, vcc});
    auto *loaded = flipFlopOf(circuit, earlyPath, clock);
    auto *missed = flipFlopOf(circuit, latePath, clock);

    ReferenceSimulator simulator =
        poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{earlyPath, 10}, {latePath, 10}});
    tickTo(simulator, (100 * kMs) - 15);
    simulator.set(early, true);
    tickTo(simulator, (100 * kMs) - 5);
    simulator.set(late, true);
    tickTo(simulator, (100 * kMs) + 20);
    QCOMPARE(simulator.output(latePath), Status::Active);
    QCOMPARE(pair(simulator, loaded), kHigh);
    QCOMPARE(pair(simulator, missed), kLow);
}

void TestReferenceSimulator::testDelayedPublicationTiedWithAnInputChangeShowsTheirMerge()
{
    // An And of 10 ns reads a switch and a Not of 10 ns of another switch. Both switches rise at 50 ns: the And
    // schedules 1 and the Not 0, both at 60 ns, so the And's publication falls due as one of its inputs changes from
    // another cause, and it publishes the merge of 0 and 1, Unknown, one level in each order. The flip-flop it clocks
    // may have risen; the And's own result, 0, lands at 70 ns (§2.10)
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {second});
    auto *both = circuit.gate(ElementType::And, {first, inverted});
    auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), both);

    ReferenceSimulator simulator =
        poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}, {both, 10}});
    tickTo(simulator, 50);
    QCOMPARE(simulator.output(inverted), Status::Active);
    QCOMPARE(simulator.output(both), Status::Inactive);
    // Both settled at 10 ns from power-on's Unknown, the And's publication tied with the Not's
    const int ties = simulator.counters().ties;
    simulator.set(first, true);
    simulator.set(second, true);
    tickTo(simulator, 61);
    QCOMPARE(simulator.output(inverted), Status::Inactive);
    QCOMPARE(simulator.output(both), Status::Unknown);
    QCOMPARE(simulator.counters().ties, ties + 1);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
    tickTo(simulator, 71);
    QCOMPARE(simulator.output(both), Status::Inactive);
}

void TestReferenceSimulator::testTieThePassFindsRunsThePassAgain()
{
    // As the tie above, but the And reads the Not through an Or with ground, a gate without delay: the tie is found by
    // the first round's pass, when the Or changes, so the pass runs again from the round's start with the merge. The
    // flip-flop the And clocks then reads the merge in the round it samples in; woken a round later instead, it would
    // load at the And's rise, and hold at its fall to the merge (§2.10)
    HandCircuit circuit;
    auto *first = circuit.input(false);
    auto *second = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {second});
    auto *passed = circuit.gate(ElementType::Or, {inverted, circuit.add(ElementType::InputGnd)});
    auto *both = circuit.gate(ElementType::And, {first, passed});
    auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), both);

    ReferenceSimulator simulator =
        poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}, {both, 10}});
    tickTo(simulator, 50);
    const int ties = simulator.counters().ties;
    simulator.set(first, true);
    simulator.set(second, true);
    tickTo(simulator, 61);
    QCOMPARE(simulator.output(passed), Status::Inactive);
    QCOMPARE(simulator.output(both), Status::Unknown);
    QCOMPARE(simulator.counters().ties, ties + 1);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
}

void TestReferenceSimulator::testTieFromUnknownPublishesAPulse()
{
    // At power-on an And of 10 ns reads a switch at 0 and a Not of 10 ns of a switch at 0, both Unknown until 10 ns:
    // there the And's 0 falls due as the Not's 1 lands, a tie, and the merge is an Unknown, one level in each order
    // (§2.10). The flip-flop the And clocks, which sampled its Unknown clock at power-on, may have seen it rise. The
    // merge from an old Unknown is a pulse too, but its divergent mark already covers what the pulse would (P5.7c)
    HandCircuit circuit;
    auto *inverted = circuit.gate(ElementType::Not, {circuit.input(false)});
    auto *both = circuit.gate(ElementType::And, {circuit.input(false), inverted});
    auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), both);

    ReferenceSimulator simulator =
        poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}, {both, 10}});
    QCOMPARE(simulator.output(both), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kLow);
    QCOMPARE(simulator.counters().ties, 0);
    tickTo(simulator, 11);
    QCOMPARE(simulator.counters().ties, 1);
    QCOMPARE(simulator.output(inverted), Status::Active);
    QCOMPARE(simulator.output(both), Status::Unknown);
    QCOMPARE(pair(simulator, flipFlop), kUnknown);
    tickTo(simulator, 21);
    QCOMPARE(simulator.output(both), Status::Inactive);
}

void TestReferenceSimulator::testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge()
{
    // The traced circuit of the exact oracle with delays (§4.10): a Nor latch released from both sides at once races,
    // its Q a divergent Unknown. Two Nots of Q, of 16 ns and 30 ns, feed an Xnor that clocks a toggle flip-flop. Where
    // the latch sets, the clock falls at 16 ns and rises at 30 ns, so the flip-flop toggles; where it resets, the clock
    // stays high. Read through the delays, the clock goes from 1 to an Unknown that descends from the divergent one,
    // so the flip-flop may have seen an edge and stores Unknown, where without the covering rule it holds 0 (§2.10,
    // P5.25)
    HandCircuit circuit;
    const RacedLatch latch = racedLatch(circuit);
    auto *early = circuit.gate(ElementType::Not, {latch.q});
    auto *late = circuit.gate(ElementType::Not, {latch.q});
    auto *clock = circuit.gate(ElementType::Xnor, {early, late});
    auto *clear = circuit.input(false);
    auto *toggle = circuit.add(ElementType::TFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, toggle, 0);
    circuit.wire(clock, 0, toggle, 1);
    circuit.wire(clear, 0, toggle, 3);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{early, 16}, {late, 30}});
    tickTo(simulator, 100);
    QCOMPARE(simulator.output(clock), Status::Active);
    simulator.set(clear, true);
    tickTo(simulator, 200);
    QCOMPARE(pair(simulator, toggle), kLow);
    simulator.set(latch.set, false);
    simulator.set(latch.reset, false);
    tickTo(simulator, 300);
    QCOMPARE(simulator.output(latch.q), Status::Unknown);
    QCOMPARE(simulator.output(clock), Status::Unknown);
    QCOMPARE(pair(simulator, toggle), kUnknown);
}

void TestReferenceSimulator::testSourceSeededBackToItsPublishedLevelDropsItsPendingChange()
{
    // A switch set high and back low before a tick: seeded back to its published level, it drops the change it had
    // pending (§2.12), so the flip-flop it clocks sees no edge and the tick runs no instant, in both modes
    for (const auto mode : {ReferenceSimulator::Mode::Functional, ReferenceSimulator::Mode::Temporal}) {
        HandCircuit circuit;
        auto *clock = circuit.input(false);
        auto *flipFlop = flipFlopOf(circuit, circuit.add(ElementType::InputVcc), clock);

        ReferenceSimulator simulator = poweredOn(circuit, mode);
        const int instants = simulator.counters().instants;
        simulator.set(clock, true);
        simulator.set(clock, false);
        tickTo(simulator, kMs);
        QCOMPARE(simulator.output(clock), Status::Inactive);
        QCOMPARE(pair(simulator, flipFlop), kLow);
        QCOMPARE(simulator.counters().instants, instants);
    }
}

namespace TestReferenceSimulatorDetail {

/// Three Nots of 10 ns in a chain from a switch at 0, and their delays: from power-on they settle at 10, 20 and 30 ns.
struct DelayedChain
{
    QVector<Element *> stages;
    ReferenceSimulator::Delays delays;
};

DelayedChain delayedChain(HandCircuit &circuit)
{
    DelayedChain chain;
    Element *last = circuit.input(false);
    for (int stage = 0; stage < 3; ++stage) {
        last = circuit.gate(ElementType::Not, {last});
        chain.stages.append(last);
        chain.delays.insert(last, 10);
    }
    return chain;
}

/// A toggle flip-flop clocked by \a clock, its ~Clear from \a clear.
Element *toggleOf(HandCircuit &circuit, Element *clock, Element *clear)
{
    auto *toggle = circuit.add(ElementType::TFlipFlop);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, toggle, 0);
    circuit.wire(clock, 0, toggle, 1);
    circuit.wire(clear, 0, toggle, 3);
    return toggle;
}

} // namespace TestReferenceSimulatorDetail

void TestReferenceSimulator::testSettleRunsWhileAnInstantIsDueAndHoldsTheClocks()
{
    // A settle runs instants while one is due, each at the earliest time something is due, and seeds no clock: three
    // delayed Nots settle at 10, 20 and 30 ns, so it runs three instants and stops. It holds the temporal clocks for the
    // 30 ns it took, so a 10 Hz clock falls at 50 ms + 30 ns (§2.11, §2.12)
    HandCircuit circuit;
    auto *clock = circuit.clock(10.0);
    const DelayedChain chain = delayedChain(circuit);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, chain.delays);
    QCOMPARE(outputs(simulator, chain.stages), (QVector<Status>{Status::Unknown, Status::Unknown, Status::Unknown}));
    QCOMPARE(settle(simulator, 7), 3);
    QCOMPARE(simulator.time(), 30);
    QCOMPARE(outputs(simulator, chain.stages), (QVector<Status>{Status::Active, Status::Inactive, Status::Active}));
    QCOMPARE(simulator.counters().settleStops, 0);
    QCOMPARE(simulator.output(clock), Status::Active);
    tickTo(simulator, (50 * kMs) + 30);
    QCOMPARE(simulator.output(clock), Status::Active);
    tickTo(simulator, (50 * kMs) + 31);
    QCOMPARE(simulator.output(clock), Status::Inactive);
}

void TestReferenceSimulator::testSettleStopsAtItsBudget()
{
    // A Nand of 10 ns that reads an enable and itself oscillates once enabled, so an instant is always due: a settle
    // of 5 instants runs the enable's and four of the ring's, then stops at its budget, as does one of none (§2.12)
    HandCircuit circuit;
    auto *enable = circuit.input(false);
    auto *ring = circuit.add(ElementType::Nand, 2);
    circuit.wire(enable, 0, ring, 0);
    circuit.wire(ring, 0, ring, 1);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{ring, 10}});
    QCOMPARE(settle(simulator, 7), 1);
    QCOMPARE(simulator.counters().settleStops, 0);
    simulator.set(enable, true);
    QCOMPARE(settle(simulator, 5), 5);
    QCOMPARE(simulator.counters().settleStops, 1);
    QCOMPARE(simulator.time(), 50);
    QCOMPARE(settle(simulator, 0), 0);
    QCOMPARE(simulator.counters().settleStops, 2);
}

void TestReferenceSimulator::testSettleSamplesAFreshMemoryNode()
{
    // A rebuild adds a D flip-flop whose ~Preset is held low: a new memory node, at Q low until it samples. The settle
    // runs the rebuild's instant, in which the fresh node samples once a round publishes nothing, so its preset
    // applies (§2.6, §2.12, §2.14)
    HandCircuit circuit;
    circuit.input(false);
    ReferenceSimulator simulator = poweredOn(circuit);
    auto *flipFlop = circuit.add(ElementType::DFlipFlop);
    circuit.wire(circuit.add(ElementType::InputGnd), 0, flipFlop, 2);
    simulator.rebuild(circuit.scene());
    QCOMPARE(pair(simulator, flipFlop), kLow);
    QCOMPARE(settle(simulator, 1), 1);
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    QCOMPARE(settle(simulator, 1), 0);
}

void TestReferenceSimulator::testSettleHoldMovesALockedClocksGridLikeAnUnlockedOnes()
{
    // Two 10 Hz clocks, one locked: a settle of 30 ns holds both, a lock changes what a clock shows, not where its
    // edges fall (§2.11). Unlocked at 120 ms, after two edges it missed at 50 ms + 30 ns and 100 ms + 30 ns, the locked
    // one matches its twin at every later tick
    HandCircuit circuit;
    auto *twin = circuit.clock(10.0);
    auto *locked = circuit.clock(10.0);
    locked->setLocked(true);
    const DelayedChain chain = delayedChain(circuit);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, chain.delays);
    QCOMPARE(settle(simulator, 7), 3);
    tickTo(simulator, 120 * kMs);
    QCOMPARE(simulator.output(twin), Status::Active);
    QCOMPARE(simulator.output(locked), Status::Active);
    locked->setLocked(false);
    simulator.rebuild(circuit.scene(), chain.delays);
    for (const qint64 time : {(150 * kMs) + 30, (150 * kMs) + 31, (200 * kMs) + 30, (200 * kMs) + 31}) {
        tickTo(simulator, time);
        QCOMPARE(simulator.output(locked), simulator.output(twin));
    }
    QCOMPARE(simulator.output(locked), Status::Active);
}

void TestReferenceSimulator::testUnlockDropsAnOddAndAnEvenNumberOfMissedEdges()
{
    // A 10 Hz clock locked from power-on stops. Unlocked at 120 ms it has missed two edges, at 170 ms three: it shows
    // the level its schedule gives, the missed edges dropped, not replayed, so the toggle flip-flop it clocks counts
    // none of them, and from then on it matches a never-locked twin at every tick. The rises at 200, 300 and 400 ms
    // toggle it three times (§2.11, P5.D15)
    for (const qint64 unlock : {120 * kMs, 170 * kMs}) {
        HandCircuit circuit;
        auto *twin = circuit.clock(10.0);
        auto *locked = circuit.clock(10.0);
        locked->setLocked(true);
        auto *vcc = circuit.add(ElementType::InputVcc);
        auto *toggle = toggleOf(circuit, locked, vcc);

        ReferenceSimulator simulator = poweredOn(circuit);
        tickTo(simulator, unlock);
        QCOMPARE(simulator.output(locked), Status::Active);
        QCOMPARE(simulator.output(twin), (unlock == 120 * kMs) ? Status::Active : Status::Inactive);
        locked->setLocked(false);
        simulator.rebuild(circuit.scene());
        QCOMPARE(simulator.output(locked), simulator.output(twin));
        for (qint64 time = unlock + 1; time <= (400 * kMs) + 1; time += 10 * kMs) {
            tickTo(simulator, time);
            QCOMPARE(simulator.output(locked), simulator.output(twin));
            if (time < 200 * kMs) {
                QCOMPARE(pair(simulator, toggle), kLow);
            }
        }
        QCOMPARE(pair(simulator, toggle), kHigh);
    }
}

void TestReferenceSimulator::testUnlockAtAnEdgeTimeRunsThatEdge()
{
    // A 10 Hz clock locked from power-on and unlocked at exactly 100 ms, the time of a rise. A tick runs the edges due
    // before its time, so neither the clock nor its never-locked twin has run that rise: only the fall at 50 ms is
    // missed and dropped. The rise then runs at the next tick, for both, and the toggle flip-flop the unlocked clock
    // drives counts it, as the twin's does (§2.11)
    HandCircuit circuit;
    auto *twin = circuit.clock(10.0);
    auto *locked = circuit.clock(10.0);
    locked->setLocked(true);
    auto *vcc = circuit.add(ElementType::InputVcc);
    auto *toggle = toggleOf(circuit, locked, vcc);
    auto *twinToggle = toggleOf(circuit, twin, vcc);

    ReferenceSimulator simulator = poweredOn(circuit);
    tickTo(simulator, 100 * kMs);
    QCOMPARE(simulator.output(twin), Status::Inactive);
    QCOMPARE(simulator.output(locked), Status::Active);
    locked->setLocked(false);
    simulator.rebuild(circuit.scene());
    QCOMPARE(simulator.output(locked), Status::Inactive);
    tickTo(simulator, (100 * kMs) + 1);
    QCOMPARE(simulator.output(twin), Status::Active);
    QCOMPARE(simulator.output(locked), Status::Active);
    QCOMPARE(pair(simulator, twinToggle), kHigh);
    // The unlock's flip is written into the clock's slot with no instant of its own, and the rebuild's instant shares
    // its time with the rise, so the toggle reads the clock high before and after: plan 5's P5.8b
    QEXPECT_FAIL("", "P5.8b: an unlock's flip that shares an instant with the next edge hides that edge", Abort);
    QCOMPARE(pair(simulator, toggle), kHigh);
}

void TestReferenceSimulator::testCopyResumesWithItsPublicationsInFlight()
{
    // A copy is a snapshot that resumes exactly, its publications in flight included (§2.14): a Not of 10 ns has its
    // fall pending and a switch has a change timed for 40 ns when the copy is taken, and the copy and the run each go
    // on to show both, apart from each other
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {source});
    auto *timed = circuit.input(false);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}});
    tickTo(simulator, 20);
    simulator.set(source, true);
    tickTo(simulator, 25);
    simulator.setAt(40, timed, true);
    QCOMPARE(simulator.output(inverted), Status::Active);
    ReferenceSimulator copy = simulator;
    for (ReferenceSimulator *run : {&copy, &simulator}) {
        tickTo(*run, 31);
        QCOMPARE(run->output(inverted), Status::Inactive);
        QCOMPARE(run->output(timed), Status::Inactive);
        tickTo(*run, 41);
        QCOMPARE(run->output(timed), Status::Active);
    }
    QCOMPARE(copy.counters().instants, simulator.counters().instants);
}

void TestReferenceSimulator::testModeSwitchKeepsEveryValue()
{
    // A switch between the modes keeps every value, Unknown included, and seeds nothing (§2.14): at power-on in temporal
    // mode a Not of 10 ns is still Unknown, its result pending, and a latch holds an Unknown. Switched to functional
    // mode, both stay, no instant runs, and the Not's publication lands at its time; switched back, the Not takes
    // its delay again
    HandCircuit circuit;
    auto *source = circuit.input(false);
    auto *inverted = circuit.gate(ElementType::Not, {source});
    auto *either = circuit.add(ElementType::Or, 2);
    circuit.wire(circuit.input(false), 0, either, 0);
    HandCircuit::open(either, 1, Status::Unknown);
    auto *latch = circuit.add(ElementType::DLatch);
    circuit.wire(either, 0, latch, 0);
    circuit.wire(circuit.add(ElementType::InputVcc), 0, latch, 1);

    ReferenceSimulator simulator = poweredOn(circuit, ReferenceSimulator::Mode::Temporal, {{inverted, 10}});
    const int instants = simulator.counters().instants;
    QCOMPARE(simulator.output(inverted), Status::Unknown);
    QCOMPARE(pair(simulator, latch), kUnknown);
    simulator.setMode(ReferenceSimulator::Mode::Functional);
    QCOMPARE(simulator.mode(), ReferenceSimulator::Mode::Functional);
    QCOMPARE(simulator.output(inverted), Status::Unknown);
    QCOMPARE(pair(simulator, latch), kUnknown);
    QCOMPARE(simulator.counters().instants, instants);
    tickTo(simulator, 11);
    QCOMPARE(simulator.output(inverted), Status::Active);
    // In functional mode every delay is zero: the Not answers in the instant of its input's change
    simulator.set(source, true);
    tickTo(simulator, 12);
    QCOMPARE(simulator.output(inverted), Status::Inactive);
    simulator.set(source, false);
    tickTo(simulator, 13);
    QCOMPARE(simulator.output(inverted), Status::Active);
    simulator.setMode(ReferenceSimulator::Mode::Temporal, {{inverted, 10}});
    QCOMPARE(simulator.output(inverted), Status::Active);
    QCOMPARE(pair(simulator, latch), kUnknown);
    simulator.set(source, true);
    tickTo(simulator, 23);
    QCOMPARE(simulator.output(inverted), Status::Active);
    tickTo(simulator, 24);
    QCOMPARE(simulator.output(inverted), Status::Inactive);
}

void TestReferenceSimulator::testRebuildKeepsTheStateOfSurvivingNodesAndFabricatesNoEdge()
{
    // A D flip-flop holds 1 with its clock high and its data back at 0. A rebuild that adds an element keeps its stored
    // state and its last clock level, so the clock, still high, makes no edge and it holds 1 (§2.14)
    HandCircuit circuit;
    auto *data = circuit.input(false);
    auto *clock = circuit.input(false);
    auto *flipFlop = flipFlopOf(circuit, data, clock);

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(data, true);
    runInstant(simulator);
    simulator.set(clock, true);
    runInstant(simulator);
    simulator.set(data, false);
    runInstant(simulator);
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    const int instants = simulator.counters().instants;
    circuit.gate(ElementType::Not, {data});
    simulator.rebuild(circuit.scene());
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    runInstant(simulator);
    QCOMPARE(simulator.counters().instants, instants + 1);
    QCOMPARE(pair(simulator, flipFlop), kHigh);
}

void TestReferenceSimulator::testGateThatLosesAnInputKeepsItsOutput()
{
    // An And of three switches at 1 clocks a toggle flip-flop. It loses an input: its element keeps its id and output
    // count, so it keeps its published output whatever its inputs did, and the flip-flop sees no edge, in both modes;
    // in temporal mode, at 5 ns, a gate that restarted at Unknown would fabricate one
    // (§2.14, P5.D19)
    for (const auto mode : {ReferenceSimulator::Mode::Functional, ReferenceSimulator::Mode::Temporal}) {
        HandCircuit circuit;
        auto *gate = circuit.gate(ElementType::And, {circuit.input(true), circuit.input(true), circuit.input(true)});
        auto *clear = circuit.input(false);
        auto *toggle = toggleOf(circuit, gate, clear);
        const ReferenceSimulator::Delays delays{{gate, 5}};

        ReferenceSimulator simulator = poweredOn(circuit, mode, delays);
        settle(simulator, 7);
        simulator.set(clear, true);
        settle(simulator, 7);
        QCOMPARE(simulator.output(gate), Status::Active);
        QCOMPARE(pair(simulator, toggle), kLow);
        TestUtils::applyPortCounts(gate, 2, 1);
        simulator.rebuild(circuit.scene(), delays);
        QCOMPARE(simulator.output(gate), Status::Active);
        settle(simulator, 7);
        tickTo(simulator, simulator.time() + 20);
        QCOMPARE(simulator.output(gate), Status::Active);
        QCOMPARE(pair(simulator, toggle), kLow);
    }
}

namespace TestReferenceSimulatorDetail {

/// Saves as the IC file \a name in \a dir a D flip-flop behind the input pins D and C and the output pin Q, with
/// \a extra an unwired Not besides, so the definition differs and the pins do not; returns its path.
QString saveRegister(const QString &dir, const QString &name, const bool extra)
{
    WorkSpace workspace;
    workspace.scene()->setContextDir(dir);
    CircuitBuilder builder(workspace.scene());
    const auto labelled = [](const ElementType type, const QString &label, const QPointF position) {
        auto *element = ElementFactory::buildElement(type);
        element->setLabel(label);
        element->setPos(position);
        return element;
    };
    auto *data = labelled(ElementType::InputSwitch, QStringLiteral("D"), {0, 0});
    auto *clock = labelled(ElementType::InputSwitch, QStringLiteral("C"), {0, 100});
    auto *flipFlop = labelled(ElementType::DFlipFlop, {}, {100, 0});
    auto *q = labelled(ElementType::Led, QStringLiteral("Q"), {200, 0});
    builder.add(data, clock, flipFlop, q);
    builder.connect(data, 0, flipFlop, 0);
    builder.connect(clock, 0, flipFlop, 1);
    builder.connect(flipFlop, 0, q, 0);
    if (extra) {
        builder.addElement(labelled(ElementType::Not, {}, {300, 300}));
    }
    const QString path = dir + QLatin1Char('/') + name + QStringLiteral(".panda");
    workspace.save(path);
    return path;
}

} // namespace TestReferenceSimulatorDetail

void TestReferenceSimulator::testIcInstanceKeepsItsStateAcrossARebuildAndAReloadThatKeepsItsDefinition()
{
    // An IC of a D flip-flop holds 1. Its node inside survives a rebuild, placed by the IC's id and its index path, and
    // a reload of the same definition; a reload that brings another definition, the same pins and one more element,
    // starts it fresh, at Q low (§2.14)
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString same = saveRegister(dir.path(), QStringLiteral("register"), false);
    const QString other = saveRegister(dir.path(), QStringLiteral("register-and-not"), true);
    HandCircuit circuit;
    auto *data = circuit.input(false);
    auto *clock = circuit.input(false);
    IC *ic = circuit.instance(same);
    circuit.wire(data, 0, ic, QStringLiteral("D"));
    circuit.wire(clock, 0, ic, QStringLiteral("C"));
    auto *shown = circuit.add(ElementType::Led);
    circuit.wire(ic, QStringLiteral("Q"), shown, 0);

    ReferenceSimulator simulator = poweredOn(circuit);
    QCOMPARE(simulator.output(shown), Status::Inactive);
    simulator.set(data, true);
    runInstant(simulator);
    clockPulse(simulator, clock);
    QCOMPARE(simulator.output(shown), Status::Active);

    circuit.add(ElementType::Led);
    simulator.rebuild(circuit.scene());
    runInstant(simulator);
    QCOMPARE(simulator.output(shown), Status::Active);

    ic->loadFile(same, dir.path());
    simulator.rebuild(circuit.scene());
    runInstant(simulator);
    QCOMPARE(simulator.output(shown), Status::Active);

    ic->loadFile(other, dir.path());
    simulator.rebuild(circuit.scene());
    runInstant(simulator);
    QCOMPARE(simulator.output(shown), Status::Inactive);
}

void TestReferenceSimulator::testNewCombinationalNodeStartsAtItsResultAgainstThePublishedValues()
{
    // A rebuild adds a Not of a switch at 1 and a Not of that Not: each starts at its result against the published
    // values, 0 and 1, not at its power-on Unknown, in both modes, delayed or not (§2.14)
    for (const auto mode : {ReferenceSimulator::Mode::Functional, ReferenceSimulator::Mode::Temporal}) {
        HandCircuit circuit;
        auto *source = circuit.input(true);
        ReferenceSimulator simulator = poweredOn(circuit, mode);
        auto *first = circuit.gate(ElementType::Not, {source});
        auto *second = circuit.gate(ElementType::Not, {first});
        simulator.rebuild(circuit.scene(), {{first, 5}, {second, 5}});
        QCOMPARE(outputs(simulator, {first, second}), (QVector<Status>{Status::Inactive, Status::Active}));
        settle(simulator, 7);
        tickTo(simulator, 20);
        QCOMPARE(outputs(simulator, {first, second}), (QVector<Status>{Status::Inactive, Status::Active}));
    }
}

void TestReferenceSimulator::testMorphedNodeStartsFresh()
{
    // A D flip-flop that holds 1, with its clock high, morphed to a toggle flip-flop with its id and its wires: an
    // element morphed to another type is a new node, so it starts fresh at Q low, and its first sample takes its
    // control levels from the published inputs, so the high clock makes no edge (§2.14)
    HandCircuit circuit;
    auto *data = circuit.input(false);
    auto *clock = circuit.input(false);
    auto *flipFlop = flipFlopOf(circuit, data, clock);

    ReferenceSimulator simulator = poweredOn(circuit);
    simulator.set(data, true);
    runInstant(simulator);
    simulator.set(clock, true);
    runInstant(simulator);
    QCOMPARE(pair(simulator, flipFlop), kHigh);
    const int id = flipFlop->id();
    circuit.remove(flipFlop);
    auto *toggle = ElementFactory::buildElement(ElementType::TFlipFlop);
    toggle->setId(id);
    circuit.place(toggle);
    circuit.wire(data, 0, toggle, 0);
    circuit.wire(clock, 0, toggle, 1);
    simulator.rebuild(circuit.scene());
    QCOMPARE(pair(simulator, toggle), kLow);
    runInstant(simulator);
    QCOMPARE(pair(simulator, toggle), kLow);
}
