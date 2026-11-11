// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Simulation/TestReferenceSimulator.h"

#include <chrono>
#include <functional>
#include <future>
#include <memory>

#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/ReferenceSimulator.h"
#include "Tests/Common/TestUtils.h"

namespace TestReferenceSimulatorDetail {

/// A circuit built by hand for one case.
class Circuit
{
public:
    Circuit()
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

    /// Wires output \a fromPort of \a from to input \a toPort of \a to.
    void wire(Element *from, const int fromPort, Element *to, const int toPort)
    {
        m_builder.connect(from, fromPort, to, toPort);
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

/// Runs \a work, failing the run if it takes more than \a seconds: a loop or an oscillator whose mutant runs forever
/// aborts the test instead of hanging it.
void withTimeout(const std::function<void()> &work, const int seconds = 60)
{
    auto done = std::async(std::launch::async, work);
    if (done.wait_for(std::chrono::seconds(seconds)) != std::future_status::ready) {
        qFatal("the reference did not finish within %d seconds", seconds);
    }
    done.get();
}

} // namespace TestReferenceSimulatorDetail

using namespace TestReferenceSimulatorDetail;

void TestReferenceSimulator::testPowerOnFabricatesNoEdge()
{
    // A clock that is high at power-on, from a switch or from a gate that settles at power-on, is no edge: the fresh
    // flip-flops sample once the power-on settles and hold Q low. A preset and an enabled latch apply (§2.4, §2.6)
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
    auto *fromHigh = circuit.input(true);
    auto *fromLow = circuit.input(false);
    auto *highClock = circuit.add(ElementType::Or, 2);
    circuit.wire(fromHigh, 0, highClock, 0);
    Circuit::open(highClock, 1, Status::Unknown);
    auto *lowClock = circuit.add(ElementType::And, 2);
    circuit.wire(fromLow, 0, lowClock, 0);
    Circuit::open(lowClock, 1, Status::Unknown);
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
    Circuit circuit;
    auto *first = circuit.input(true);
    auto *second = circuit.input(true);
    auto *firstOr = circuit.add(ElementType::Or, 2);
    auto *secondOr = circuit.add(ElementType::Or, 2);
    circuit.wire(first, 0, firstOr, 0);
    circuit.wire(second, 0, secondOr, 0);
    Circuit::open(firstOr, 1, Status::Unknown);
    Circuit::open(secondOr, 1, Status::Unknown);
    auto *fallingClock = circuit.gate(ElementType::And, {firstOr, secondOr});
    auto *keptClock = circuit.add(ElementType::Xor, 3);
    circuit.wire(first, 0, keptClock, 0);
    circuit.wire(second, 0, keptClock, 1);
    Circuit::open(keptClock, 2, Status::Unknown);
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
    Circuit circuit;
    auto *enable = circuit.input(false);
    auto *either = circuit.add(ElementType::Or, 2);
    circuit.wire(enable, 0, either, 0);
    Circuit::open(either, 1, Status::Unknown);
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
    Circuit circuit;
    auto *select = circuit.input(false);
    auto *tagged = circuit.add(ElementType::And, 2);
    circuit.wire(select, 0, tagged, 0);
    Circuit::open(tagged, 1, Status::Error);
    auto *plain = circuit.add(ElementType::And, 2);
    circuit.wire(circuit.gate(ElementType::Not, {select}), 0, plain, 0);
    Circuit::open(plain, 1, Status::Unknown);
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
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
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
    };
    const QVector<Case> cases = {
        // Data and clock rise together: the edge samples the old data or the new one
        {"D, data at the edge", ElementType::DFlipFlop, {false, false, true, true}, {0, 1}, kUnknown},
        {"D, data steady at the edge", ElementType::DFlipFlop, {true, false, true, true}, {1}, kHigh},
        {"T, toggle at the edge", ElementType::TFlipFlop, {false, false, true, true}, {0, 1}, kUnknown},
        {"JK, J at the edge", ElementType::JKFlipFlop, {false, false, false, true, true}, {0, 1}, kUnknown},
        {"SR, S at the edge", ElementType::SRFlipFlop, {false, false, false, true, true}, {0, 1}, kUnknown},
        // The latch closes as its data falls: it holds the old data or the new
        {"D latch closing as its data changes", ElementType::DLatch, {true, true}, {0, 1}, kUnknown},
        // ~Preset and ~Clear released together: preset first leaves the clear's state, clear first the preset's
        {"D, both overrides released", ElementType::DFlipFlop, {false, false, false, false}, {2, 3}, kUnknown},
        {"T, both overrides released", ElementType::TFlipFlop, {false, false, false, false}, {2, 3}, kUnknown},
        // S = R = 1 released on both sides at once: S first leaves R's state, R first S's
        {"SR latch released from both sides", ElementType::SRLatch, {true, true}, {0, 1}, kUnknown},
        // A preset released at an edge with data 0: released first, the edge loads 0; the edge first, Q stays 1
        {"D, preset released at an edge", ElementType::DFlipFlop, {false, false, false, true}, {1, 2}, kUnknown},
        // A clear released at an edge with data 0 leaves Q low in every order
        {"D, clear released at an edge", ElementType::DFlipFlop, {false, false, true, false}, {1, 3}, kLow},
    };
    QStringList failures;
    for (const Case &testCase : cases) {
        Circuit circuit;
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
        const QVector<Status> sequential = pair(oneAtATime, memory);
        if (!isLevel(sequential.at(0)) || !isLevel(sequential.at(1))) {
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
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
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
    Circuit circuit;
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
