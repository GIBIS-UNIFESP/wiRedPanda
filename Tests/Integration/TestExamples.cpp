// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestExamples.h"

#include <algorithm>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

#include <QDir>
#include <QHash>
#include <QKeySequence>
#include <QLatin1Char>
#include <QList>
#include <QMap>
#include <QMetaMethod>
#include <QPointF>
#include <QRandomGenerator>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QtAlgorithms>
#include <QTest>

#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElementInput.h"
#include "App/Element/GraphicElements/TruthTable.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace {

using Values = QList<int>;

/// An example circuit whose clocks are stopped, for the test to turn by hand.
class Example
{
public:
    /// The number of updates must be enough for a change to pass through the whole circuit.
    explicit Example(const QString &name, const int updates = 12)
        : m_updates(updates)
    {
        m_workspace.load(TestUtils::examplesDir() + name + ".panda");
        m_workspace.simulation()->stop();
        settle(); // The first update sets the clocks to 1
        for (auto *clock : all(ElementType::Clock)) {
            set(clock, false);
        }
    }

    /// The elements of a type, from top to bottom and from left to right.
    QList<GraphicElement *> all(const ElementType type) const
    {
        auto elements = sorted(type);
        std::stable_sort(elements.begin(), elements.end(),
                         [](const auto *a, const auto *b) { return a->pos().y() < b->pos().y(); });
        return elements;
    }

    /// The elements of a type, from left to right.
    QList<GraphicElement *> across(const ElementType type) const { return sorted(type); }

    /// The only element with the label, not counting its line breaks.
    GraphicElement *labeled(const QString &label) const
    {
        for (auto *element : m_workspace.scene()->elements()) {
            if (element->label().simplified() == label) {
                return element;
            }
        }
        throw std::runtime_error(("No element is labeled " + label).toStdString());
    }

    void set(GraphicElement *input, const bool value)
    {
        dynamic_cast<GraphicElementInput &>(*input).setOn(value);
        settle();
    }

    void set(const QString &label, const bool value) { set(labeled(label), value); }

    /// Sets the inputs to a number, the first input being its highest bit.
    void set(const QList<GraphicElement *> &inputs, const int number)
    {
        for (int i = 0; i < inputs.size(); ++i) {
            set(inputs.at(i), (number >> (inputs.size() - 1 - i)) & 1);
        }
    }

    void pulse(GraphicElement *input)
    {
        set(input, true);
        set(input, false);
    }

    void pulse(const int clock = 0) { pulse(all(ElementType::Clock).at(clock)); }

    static int value(GraphicElement *element, const int port = 0)
    {
        switch (element->inputPort(port)->status()) {
        case Status::Active:   return 1;
        case Status::Inactive: return 0;
        default:               return -1;
        }
    }

    static Values values(const QList<GraphicElement *> &elements)
    {
        Values result;
        for (auto *element : elements) {
            result.append(value(element));
        }
        return result;
    }

    /// The number from 0 to 15 that a 7-segment display shows, or -1 if it is none.
    static int digit(GraphicElement *display)
    {
        static const QStringList shapes{"abcdef", "bc",  "abdeg",   "abcdg",  "bcfg",   "acdfg", "acdefg", "abc",
                                        "abcdefg", "abcdfg", "abcefg", "cdefg", "adef", "bcdeg", "adefg",  "aefg"};
        const QString ports = "gfedab.c";
        QString shape;
        for (int port = 0; port < ports.size(); ++port) {
            if (ports.at(port) != '.' && value(display, port) == 1) {
                shape.append(ports.at(port));
            }
        }
        std::sort(shape.begin(), shape.end());
        return static_cast<int>(shapes.indexOf(shape));
    }

    /// The number on some outputs of a chip, the first port being its highest bit.
    static int output(GraphicElement *chip, const int firstPort, const int size)
    {
        int number = 0;
        for (int port = firstPort; port < firstPort + size; ++port) {
            number = 2 * number + (chip->outputPort(port)->status() == Status::Active ? 1 : 0);
        }
        return number;
    }

    int digit(const int display = 0) const { return digit(across(ElementType::Display7).at(display)); }

private:
    void settle()
    {
        for (int i = 0; i < m_updates; ++i) {
            m_workspace.simulation()->update();
        }
    }

    QList<GraphicElement *> sorted(const ElementType type) const
    {
        QList<GraphicElement *> result;
        for (auto *element : m_workspace.scene()->elements()) {
            if (element->elementType() == type) {
                result.append(element);
            }
        }
        std::sort(result.begin(), result.end(),
                  [](const auto *a, const auto *b) { return a->pos().x() < b->pos().x(); });
        return result;
    }

    WorkSpace m_workspace;
    int m_updates;
};

/// What a flip-flop's LEDs must show: Q and its inverse.
Values q(const int value)
{
    return {value, 1 - value};
}

Values bits(const int number, const int size)
{
    Values result;
    for (int i = size - 1; i >= 0; --i) {
        result.append((number >> i) & 1);
    }
    return result;
}

/// Checks the preset and the clear, which act without the clock and when they are 0.
void checkPresetAndClear(Example &example, const QList<GraphicElement *> &leds)
{
    example.set("-Clear", false);
    QCOMPARE(Example::values(leds), q(0));
    example.set("-Clear", true);
    QCOMPARE(Example::values(leds), q(0));
    example.set("-Preset", false);
    QCOMPARE(Example::values(leds), q(1));
    example.set("-Preset", true);
    QCOMPARE(Example::values(leds), q(1));
}

} // namespace

void TestExamples::testEveryExampleHasATest()
{
    QStringList tests;
    for (int i = 0; i < metaObject()->methodCount(); ++i) {
        tests.append(QString::fromLatin1(metaObject()->method(i).name()).toLower());
    }
    const auto files = TestUtils::exampleFiles();
    QVERIFY(!files.isEmpty());
    for (const auto &file : files) {
        const QString name = "test" + file.baseName().remove('-').remove('_').toLower();
        QVERIFY2(tests.contains(name), qPrintable(file.fileName() + " has no test"));
    }
}

void TestExamples::testInput()
{
    Example example("input");
    const auto buttons = example.all(ElementType::InputButton);
    for (int i = 0; i < 4; ++i) {
        const bool a = i & 2;
        const bool b = i & 1;
        example.set(buttons, i);
        QCOMPARE(Example::value(example.labeled("not_x0")), int(!a));
        QCOMPARE(Example::value(example.labeled("and")), int(a && b));
        QCOMPARE(Example::value(example.labeled("or")), int(a || b));
        QCOMPARE(Example::value(example.labeled("xor")), int(a != b));
    }
}

void TestExamples::testDecoder()
{
    Example example("decoder");
    for (int i = 0; i < 8; ++i) {
        example.set(example.all(ElementType::InputSwitch), i);
        QCOMPARE(Example::values(example.all(ElementType::Led)), bits(128 >> i, 8));
    }
}

void TestExamples::testMuxDemux()
{
    Example example("mux_demux");
    // The data switches are in a column, with the six address switches below them, in a row
    auto data = example.all(ElementType::InputSwitch);
    auto addresses = data.mid(8);
    data = data.first(8);
    std::sort(addresses.begin(), addresses.end(),
              [](const auto *a, const auto *b) { return a->pos().x() < b->pos().x(); });
    std::reverse(addresses.begin(), addresses.begin() + 3); // The lowest bit is the first one
    std::reverse(addresses.begin() + 3, addresses.end());

    for (int from = 0; from < 8; ++from) {
        for (const int to : {from, 7 - from}) {
            example.set(addresses.first(3), from);
            example.set(addresses.last(3), to);
            example.set(data, 128 >> from); // Only the chosen switch is on
            QCOMPARE(Example::values(example.all(ElementType::Led)), bits(128 >> to, 8));
            example.set(data, 255 - (128 >> from)); // All but the chosen one
            QCOMPARE(Example::values(example.all(ElementType::Led)), bits(0, 8));
        }
    }
}

void TestExamples::testNested()
{
    Example example("nested");
    for (int i = 0; i < 4; ++i) {
        example.set("A", i & 2);
        example.set("B", i & 1);
        QCOMPARE(Example::value(example.labeled("NAND")), int(i != 3));
    }
}

void TestExamples::testWirelessNodes()
{
    Example example("wireless-nodes");
    for (int i = 0; i < 8; ++i) {
        example.set(example.all(ElementType::InputSwitch), i);
        QCOMPARE(Example::values(example.all(ElementType::Led)), bits(i, 3) + Values{int((i & 6) == 6)});
    }
}

void TestExamples::testDisplay3Bits()
{
    Example example("display-3bits");
    for (int i = 0; i < 8; ++i) {
        example.set(example.all(ElementType::InputSwitch), i);
        QCOMPARE(example.digit(), i);
    }
}

void TestExamples::testDisplay4Bits()
{
    Example example("display-4bits");
    for (int i = 0; i < 16; ++i) {
        example.set(example.all(ElementType::InputSwitch), i);
        QCOMPARE(example.digit(), i);
    }
}

void TestExamples::testDLatch()
{
    Example example("dlatch");
    const auto leds = example.all(ElementType::Led);
    for (const int d : {1, 0, 1}) {
        example.set("D", d);
        example.set("CLK", true);
        QCOMPARE(Example::values(leds), q(d));
        example.set("D", !d); // Open while the clock is 1
        QCOMPARE(Example::values(leds), q(1 - d));
        example.set("CLK", false);
        example.set("D", d); // Closed while it is 0
        QCOMPARE(Example::values(leds), q(1 - d));
    }
}

void TestExamples::testDFlipFlop()
{
    Example example("dflipflop");
    const auto leds = example.all(ElementType::Led);
    for (const int d : {1, 1, 0, 0, 1}) {
        example.set("D", d);
        example.set("CLK", true); // Takes D at this moment only
        QCOMPARE(Example::values(leds), q(d));
        example.set("D", !d);
        QCOMPARE(Example::values(leds), q(d));
        example.set("CLK", false);
        QCOMPARE(Example::values(leds), q(d));
    }
    checkPresetAndClear(example, leds);
}

void TestExamples::testDFlipFlopMasterSlave()
{
    Example example("dflipflop-masterslave");
    const auto leds = example.all(ElementType::Led);
    int last = 0;
    example.set("D", last);
    example.pulse();
    for (const int d : {1, 1, 0, 0, 1}) {
        example.set("D", d);
        example.set("CLK", true);
        QCOMPARE(Example::values(leds), q(last));
        example.set("CLK", false); // Two latches: the output changes when the clock falls
        QCOMPARE(Example::values(leds), q(d));
        last = d;
    }
}

void TestExamples::testDFlipFlop2()
{
    // The app's own flip-flop and one made of gates, side by side
    Example example("dflipflop2");
    auto *d = example.all(ElementType::InputSwitch).first();
    auto *clock = example.all(ElementType::Clock).first();
    for (const int value : {0, 1, 1, 0, 1, 0}) {
        example.set(d, value);
        example.set(clock, true);
        QCOMPARE(Example::values(example.all(ElementType::Led)), Values({value, value}));
        example.set(d, !value);
        example.set(clock, false);
        QCOMPARE(Example::values(example.all(ElementType::Led)), Values({value, value}));
    }
}

void TestExamples::testJKFlipFlop()
{
    Example example("jkflipflop");
    const auto leds = example.all(ElementType::Led);
    const auto clocked = [&example, &leds](const bool j, const bool k) {
        example.set("J", j);
        example.set("K", k);
        example.pulse();
        return Example::values(leds);
    };
    QCOMPARE(clocked(true, false), q(1));  // Set
    QCOMPARE(clocked(false, false), q(1)); // Hold
    QCOMPARE(clocked(false, true), q(0));  // Reset
    QCOMPARE(clocked(false, false), q(0)); // Hold
    QCOMPARE(clocked(true, true), q(1));   // Toggle
    QCOMPARE(clocked(true, true), q(0));
    checkPresetAndClear(example, leds);
}

void TestExamples::testTFlipFlop()
{
    Example example("tflipflop");
    const auto leds = example.all(ElementType::Led);
    checkPresetAndClear(example, leds);
    int expected = 1;
    for (const int t : {0, 1, 1, 1, 0, 1}) {
        example.set("T", t);
        example.pulse();
        expected ^= t;
        QCOMPARE(Example::values(leds), q(expected));
    }
}

void TestExamples::testCounter()
{
    Example example("counter");
    const auto count = [&example] {
        int result = 0;
        for (const int bit : Example::values(example.across(ElementType::Led))) {
            result = result * 2 + bit;
        }
        return result;
    };
    const int start = count();
    for (int i = 1; i <= 16; ++i) {
        example.pulse();
        QCOMPARE(count(), (start + i) % 8);
    }
}

void TestExamples::testDisplay3BitsCounter()
{
    Example example("display-3bits-counter");
    const int start = example.digit();
    for (int i = 1; i <= 16; ++i) {
        example.pulse();
        QCOMPARE(example.digit(), (start + i) % 8);
    }
    example.set("Pause", true);
    example.pulse();
    QCOMPARE(example.digit(), start);
    example.set("Pause", false);
    example.pulse();
    QCOMPARE(example.digit(), (start + 1) % 8);
}

void TestExamples::testDisplay4BitsCounter()
{
    Example example("display-4bits-counter");
    const int start = example.digit();
    QVERIFY2(start >= 0 && start <= 9, qPrintable(QString("Starts at %1").arg(start)));
    for (int i = 1; i <= 20; ++i) {
        example.pulse();
        QCOMPARE(example.digit(), (start + i) % 10);
    }
    example.set("Pause", true);
    example.pulse();
    QCOMPARE(example.digit(), start);
    example.set("Pause", false);
    example.pulse();
    QCOMPARE(example.digit(), (start + 1) % 10);
}

void TestExamples::testIC()
{
    Example example("ic");
    // From left to right: the number of the four clocks, the number of the first three, which the
    // LEDs show too, and a counter
    const auto clocks = example.all(ElementType::Clock);
    QCOMPARE(clocks.size(), 6);
    QList<GraphicElement *> column;
    GraphicElement *counterClock = nullptr;
    const qreal left = example.across(ElementType::Clock).first()->pos().x();
    for (auto *clock : clocks) {
        if (qFuzzyCompare(clock->pos().x(), left)) {
            column.append(clock);
        } else {
            counterClock = clock; // The lower one of the other two
        }
    }
    QCOMPARE(column.size(), 4);

    for (int i = 0; i < 16; ++i) {
        example.set(column, i);
        QCOMPARE(example.digit(0), i);
        QCOMPARE(example.digit(1), i / 2);
        QCOMPARE(Example::values(example.across(ElementType::Led).first(3)), bits(i / 2, 3));
    }

    const int start = example.digit(2);
    QVERIFY(start >= 0);
    for (int i = 1; i <= 32; ++i) {
        example.pulse(counterClock);
        QCOMPARE(example.digit(2), (start + i) % 16);
    }
}

void TestExamples::testNotes()
{
    Example example("notes");
    const auto buzzers = example.all(ElementType::Buzzer);

    // A scale from C6 to C7, with the frequencies of its notes
    const QStringList names{"C6", "D6", "E6", "F6", "G6", "A6", "B6", "C7"};
    const QList<double> frequencies{1047, 1175, 1319, 1397, 1568, 1760, 1976, 2093};
    QCOMPARE(buzzers.size(), names.size());
    for (int i = 0; i < buzzers.size(); ++i) {
        QCOMPARE(buzzers.at(i)->label(), names.at(i));
        QCOMPARE(buzzers.at(i)->frequency(), frequencies.at(i));
    }

    // Each note plays alone, for two turns of the clock
    const auto playing = [&buzzers] {
        const auto values = Example::values(buzzers);
        return values.count(1) == 1 ? static_cast<int>(values.indexOf(1)) : -1;
    };
    const int first = playing();
    for (int i = 0; i < 2 && playing() == first; ++i) {
        example.pulse(); // To the beginning of a note
    }
    const int start = playing();
    QVERIFY(start != first);
    QVERIFY(start >= 0);
    for (int i = 1; i <= 16; ++i) {
        example.pulse();
        QCOMPARE(playing(), (start + i / 2) % 8);
    }
}

void TestExamples::testRegister()
{
    // The upper clock gives the data, the lower one moves it
    Example example("register");
    auto *data = example.all(ElementType::Clock).first();
    Values expected;
    for (const int value : {1, 0, 1, 1, 0, 0, 1, 0}) {
        example.set(data, value);
        example.pulse(1);
        expected.prepend(value);
        if (expected.size() >= 4) {
            expected.resize(4);
            QCOMPARE(Example::values(example.across(ElementType::Led)), expected);
        }
    }
}

void TestExamples::testSerialize()
{
    Example example("serialize");
    const auto leds = example.all(ElementType::Led); // The output, and "loading"
    auto *clock = example.labeled("Clock");
    for (const int number : {5, 11, 8, 6}) {
        const auto expected = bits(number, 4); // d3 to d0: the order in which they come out
        for (int i = 0; i < 4; ++i) {
            example.set(QString("d%1").arg(3 - i), expected.at(i));
        }
        example.set("Load -Shift", true);
        QCOMPARE(Example::value(leds.at(1)), 1);
        example.pulse(clock);
        example.set("Load -Shift", false);
        QCOMPARE(Example::value(leds.at(1)), 0);
        for (const int bit : expected) {
            QCOMPARE(Example::value(leds.first()), bit);
            example.pulse(clock);
        }
    }
}

void TestExamples::testSequential()
{
    // A counter whose number travels bit by bit to a register: it is loaded while the slow clock
    // is 1, and moved by four turns of the fast one while it is 0
    Example example("sequential");
    const auto clocks = example.all(ElementType::Clock);
    auto *fast = clocks.first();
    auto *slow = clocks.last();
    example.pulse(example.labeled("RESET"));
    for (int count = 1; count <= 18; ++count) {
        example.set(slow, true);
        example.pulse(fast);
        if (count > 1) {
            QList<GraphicElement *> leds;
            for (const auto *label : {"l3", "l2", "l1", "l0"}) {
                leds.append(example.labeled(label));
            }
            QCOMPARE(Example::values(leds), bits((count - 1) % 16, 4));
        }
        example.set(slow, false);
        for (int i = 0; i < 4; ++i) {
            example.pulse(fast);
        }
    }
}

void TestExamples::testTrafficLights()
{
    Example example("traffic-lights", 3); // Its flip-flops share one clock, and the button is the clock of another one
    auto *clock = example.all(ElementType::Clock).first();
    auto *button = example.all(ElementType::InputButton).first();

    // The lights of the cars are in the first column, and the ones of the pedestrians in the second.
    // Some texts have the same words as the labels, so the lights are not looked up by label alone
    QMap<qreal, QList<GraphicElement *>> columns;
    QList<GraphicElement *> code;
    QList<GraphicElement *> timer;
    GraphicElement *waitLight = nullptr;
    for (auto *led : example.all(ElementType::Led)) {
        columns[led->pos().x()].append(led);
        if (led->label() == "WAIT") {
            waitLight = led;
        } else if (!led->label().isEmpty()) {
            code.append(led); // A, B and C
        } else if (led->color() == "Purple") {
            timer.append(led);
        }
    }
    QVERIFY(waitLight != nullptr);
    QCOMPARE(code.size(), 3);
    QCOMPARE(timer.size(), 4);
    const auto cars = columns.first();
    const auto pedestrians = std::next(columns.cbegin()).value();
    QCOMPARE(cars.size(), 3);
    QCOMPARE(pedestrians.size(), 2);
    QList<GraphicElement *> stateLights;
    for (const auto &column : std::as_const(columns)) {
        if (column.size() == 6) {
            stateLights = column;
        }
    }
    QCOMPARE(stateLights.size(), 6);

    // For each state: its lights from top to bottom, its code, and how long it lasts
    struct Rule {
        int cars;
        int pedestrians;
        int code;
        int seconds;
    };
    const QList<Rule> rules{{0b001, 0b10, 0b000, 5},  // Cars green, until somebody asks
                            {0b010, 0b10, 0b100, 2},  // Cars yellow
                            {0b100, 0b10, 0b110, 1},  // Everyone red
                            {0b100, 0b01, 0b111, 5},  // Pedestrians green
                            {0b100, 0b01, 0b011, 3},  // The same, blinking
                            {0b100, 0b10, 0b001, 1}}; // Everyone red
    constexpr int green = 0;
    constexpr int walk = 3;
    constexpr int blinking = 4;
    int state = green;
    int seconds = 0;
    bool asked = false;

    const auto expected = [&](const bool high) {
        const Rule rule = rules.at(state);
        const bool dark = (state == blinking) && !high; // It blinks with the clock
        return bits(rule.cars, 3) + bits(dark ? 0 : rule.pedestrians, 2) + Values{int(asked)} + bits(rule.code, 3)
               + bits(32 >> state, 6) + bits(15 - (15 >> qMin(seconds, 4)), 4);
    };
    const auto seen = [&] {
        return Values{Example::value(cars.at(0)), Example::value(cars.at(1), 1), Example::value(cars.at(2))}
               + Example::values(pedestrians) + Values{Example::value(waitLight)} + Example::values(code)
               + Example::values(stateLights) + Example::values(timer);
    };
    const auto press = [&] {
        example.pulse(button);
        asked = asked || (state != walk); // While they have green, there is nothing to ask for
    };
    const auto second = [&] {
        ++seconds;
        if (seconds >= rules.at(state).seconds && (state != green || asked)) {
            state = (state + 1) % 6;
            seconds = 0;
        }
        if (state == walk) {
            asked = false;
        }
    };

    // It opens with green for the cars, and stays there while nobody asks
    QCOMPARE(seen(), expected(false));
    for (int i = 0; i < 9; ++i) {
        example.set(clock, true);
        second();
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
    }
    QCOMPARE(state, green);

    // A whole turn takes 17 seconds. With a press every 7, there is one in each second of the turn
    QSet<int> pressed;
    int delay = 0;
    for (int i = 0; i < 7 * 17; ++i) {
        if (i % 7 == 0) {
            pressed.insert(10 * state + qMin(seconds, 4));
            press();
            QCOMPARE(seen(), expected(false));
        }
        example.set(clock, true);
        second();
        QCOMPARE(seen(), expected(true));
        // An LED with three inputs is yellow when they are 0, 1 and 1
        QCOMPARE(Example::value(cars.at(1), 0), 0);
        QCOMPARE(Example::value(cars.at(1), 2), Example::value(cars.at(1), 1));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
        delay = asked ? delay + 1 : 0;
        QVERIFY(delay < 12); // Everybody who asks gets green in 12 seconds or less
    }
    QCOMPARE(pressed.size(), 17);

    // Nobody asks again: it ends with green for the cars
    for (int i = 0; i < 30; ++i) {
        example.set(clock, true);
        second();
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
    }
    QCOMPARE(state, green);
    QVERIFY(!asked);

    // Two codes belong to no state. They are forced here with the presets and the clears, which are free inputs
    // and act when they are 0. Everyone has red for one second, and then a normal state comes
    const auto flipFlops = example.all(ElementType::JKFlipFlop); // A, B and C
    QCOMPARE(flipFlops.size(), 3);
    const QList<std::pair<int, int>> unusedCodes{{0b010, 4}, {0b101, 1}}; // The code, and the state that follows
    for (const auto &unused : unusedCodes) {
        for (int i = 0; i < 3; ++i) {
            const bool one = ((unused.first >> (2 - i)) & 1) == 1;
            flipFlops.at(i)->inputPort(one ? 3 : 4)->setDefaultStatus(Status::Inactive);
        }
        example.set(button, true); // The simulation only looks at them when an input changes
        for (auto *flipFlop : flipFlops) {
            flipFlop->inputPort(3)->setDefaultStatus(Status::Active);
            flipFlop->inputPort(4)->setDefaultStatus(Status::Active);
        }
        example.set(button, false);
        QCOMPARE(Example::values(code), bits(unused.first, 3));
        QCOMPARE(seen().first(6), Values({1, 0, 0, 1, 0, 1})); // Two reds, and the press was stored

        state = unused.second;
        seconds = 0;
        asked = true;
        example.set(clock, true);
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
        for (int i = 0; i < 30; ++i) {
            example.set(clock, true);
            second();
            QCOMPARE(seen(), expected(true));
            example.set(clock, false);
            QCOMPARE(seen(), expected(false));
        }
        QCOMPARE(state, green); // The request was served, and nobody asked again
        QVERIFY(!asked);
    }
}

void TestExamples::testWelcome()
{
    Example example("welcome/welcome");

    // It opens with only one switch on, so a click on the other one wakes the panda up
    auto *panda = example.across(ElementType::Led).constFirst();
    QCOMPARE(Example::value(panda), 0);
    example.set("Bamboo", true);
    QCOMPARE(Example::value(panda), 1);
    example.set("Sun", false);
    QCOMPARE(Example::value(panda), 0);

    int number = example.digit();
    QVERIFY(number >= 0);
    for (int turn = 0; turn < 12; ++turn) {
        example.pulse();
        number = (number + 1) % 10;
        QCOMPARE(example.digit(), number);
    }

    // The user connects these two
    auto *button = example.across(ElementType::InputButton).constFirst();
    auto *buzzer = example.across(ElementType::Buzzer).constFirst();
    QVERIFY(button->outputPort()->connections().isEmpty());
    QVERIFY(buzzer->inputPort()->connections().isEmpty());
}

void TestExamples::testFlappyPanda()
{
    Example example("flappy-panda/flappy-panda", 3); // Its flip-flops share one clock
    auto *button = example.all(ElementType::InputButton).first();
    auto *clock = example.all(ElementType::Clock).first();
    constexpr int waiting = 0b100, playing = 0b010, over = 0b001;
    constexpr int start = 128, floor = 208; // Heights, counted down from the top of the screen
    constexpr int panda = 27;               // Its last place of the screen, counted from the right

    auto *game = example.labeled("GAME");
    auto *heightChip = example.labeled("HEIGHT");
    auto *tens = example.labeled("TENS");
    auto *ones = example.labeled("ONES");
    QList<GraphicElement *> places;
    for (int place = 0; place <= panda + 1; ++place) {
        places.append(example.labeled(QString::number(place)));
    }

    const auto state = [&] { return Example::output(game, 0, 3); };
    const auto height = [&] { return Example::output(heightChip, 0, 8); };
    const auto score = [&] { return 10 * Example::output(tens, 0, 4) + Example::output(ones, 0, 4); };
    const auto flap = [&] {
        example.set(button, true);
        example.pulse(clock);
        example.set(button, false);
        example.pulse(clock);
    };
    // The height of the middle of the next gap, or of the screen if no pipe is coming
    const auto nextGap = [&] {
        for (int place = panda + 1; place >= 0; --place) {
            const int pipe = Example::output(places.at(place), 0, 4);
            if (pipe & 0b1000) {
                return 16 * (pipe & 0b111) + 60;
            }
        }
        return start;
    };

    // It waits for the player, however long that takes
    for (int turn = 0; turn < 5; ++turn) {
        example.pulse(clock);
    }
    QCOMPARE(state(), waiting);
    QCOMPARE(height(), start);
    QCOMPARE(score(), 0);

    // A flap starts the game, and the panda goes up before it falls
    flap();
    QCOMPARE(state(), playing);
    example.pulse(clock);
    example.pulse(clock);
    QVERIFY(height() < start);

    // Without another flap it falls to the ground, and stays there
    for (int turn = 0; turn < 60 && state() == playing; ++turn) {
        example.pulse(clock);
    }
    QCOMPARE(state(), over);
    const int fallen = height();
    QVERIFY(fallen >= floor);
    example.pulse(clock);
    QCOMPARE(height(), fallen);

    // A flap goes back to the start
    flap();
    example.pulse(clock);
    QCOMPARE(state(), waiting);
    QCOMPARE(height(), start);

    // Flapping whenever the panda is about to be too low takes it through the first gap
    flap();
    for (int turn = 0; turn < 200 && score() == 0; ++turn) {
        const int before = height();
        example.pulse(clock);
        if (height() + 2 * (height() - before) > nextGap()) {
            flap();
        }
    }
    QCOMPARE(score(), 1);
    QCOMPARE(state(), playing);

    // Flapping all the time takes it to the top of the screen, and into the next pipe
    for (int turn = 0; turn < 60 && state() == playing; ++turn) {
        flap();
    }
    QCOMPARE(state(), over);
    QVERIFY(height() < floor);
}

void TestExamples::testSmallCpu()
{
    Example example("small-cpu/small-cpu", 1); // Its flip-flops share one clock, and there are no other loops
    auto *step = example.labeled("Step");
    auto *output = example.labeled("OUTPUT");
    auto *showLight = example.labeled("SHOW");
    auto *stopLight = example.labeled("STOP");
    QCOMPARE(Example::output(output, 0, 8), 0); // Everything starts at 0, although the clocks start at 1
    example.set("Run", false);

    QList<GraphicElement *> switches;
    for (auto *element : example.all(ElementType::InputSwitch)) {
        if (element->label().isEmpty()) {
            switches.append(element);
        }
    }
    QCOMPARE(switches.size(), 128);

    // Each instruction is its code and its number, as in the rows of switches
    const auto write = [&](const Values &program) {
        for (int row = 0; row < 16; ++row) {
            // Rows 0 to 7 are on the left and 8 to 15 on the right, each one with two lines of four switches
            const int first = 16 * (row % 8) + 4 * (row / 8);
            const auto word = switches.mid(first, 4) + switches.mid(first + 8, 4);
            for (int bit = 0; bit < 8; ++bit) {
                dynamic_cast<GraphicElementInput &>(*word.at(bit)).setOn((program.value(row) >> (7 - bit)) & 1);
            }
        }
        example.pulse(example.labeled("Restart"));
    };

    // Runs the program until it stops, and returns the numbers that it showed
    const auto run = [&] {
        Values numbers;
        for (int instruction = 0; instruction < 200; ++instruction) {
            example.pulse(step); // Fetch
            if (Example::value(stopLight) == 1) {
                return numbers;
            }
            const bool shows = Example::value(showLight) == 1;
            example.pulse(step); // Execute
            if (shows) {
                const int number = Example::output(output, 0, 8);
                // The display leaves out the zeros on the left
                const Values digits{number < 100 ? -1 : number / 100, number < 10 ? -1 : number / 10 % 10, number % 10};
                const bool same = digits == Values{example.digit(0), example.digit(1), example.digit(2)};
                numbers.append(same ? number : -1);
            }
        }
        return Values{}; // It never stopped
    };

    // The program that the example opens with, and the two in its notes
    QCOMPARE(run(), (Values{1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233}));
    write({0x11, 0x30, 0x19, 0x90, 0x77, 0x50, 0x63});
    QCOMPARE(run(), (Values{9, 8, 7, 6, 5, 4, 3, 2, 1, 0}));
    write({0x17, 0x30, 0x16, 0x31, 0x11, 0x33, 0x22, 0x40, 0x32, 0x90, 0x21, 0x53, 0x31, 0x7F, 0x66});
    QCOMPARE(run(), (Values{7, 14, 21, 28, 35, 42}));
}

void TestExamples::testPandaSays()
{
    Example example("panda-says/panda-says", 1); // Its flip-flops share one clock
    auto *clock = example.all(ElementType::Clock).first();
    auto *game = example.labeled("GAME");
    auto *start = example.all(ElementType::InputButton).last(); // It is below the four colours
    auto buttons = example.across(ElementType::InputButton);
    buttons.removeOne(start);
    QCOMPARE(static_cast<int>(buttons.size()), 4);
    // Each buzzer is on the same wire as its light
    const QList<GraphicElement *> notes{example.labeled("C5"), example.labeled("E5"), example.labeled("G5"), example.labeled("C6")};
    const QList<GraphicElement *> sadNotes{example.labeled("Sad 1"), example.labeled("Sad 2")};

    constexpr int show = 0, over = 1, play = 8; // Outputs of GAME
    const auto is = [&](const int stage) { return Example::output(game, stage, 1) == 1; };
    const auto score = [&] { return 10 * example.digit(0) + example.digit(1); };
    const auto light = [&] { return static_cast<int>(Example::values(notes).indexOf(1)); }; // Or -1 in the dark
    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clock);
        }
    };
    const auto press = [&](const QList<GraphicElement *> &held, const int turns) {
        for (auto *button : held) {
            example.set(button, true);
        }
        pass(turns);
        for (auto *button : held) {
            example.set(button, false);
        }
        pass(2);
    };
    // The colours that the panda shows, until it is the turn of the player
    const auto watch = [&] {
        QList<int> colours;
        int before = -1;
        for (int turn = 0; turn < 1000 && !is(play); ++turn) {
            const int now = is(show) ? light() : -1;
            if (now >= 0 && before < 0) {
                colours.append(now);
            }
            before = now;
            pass(1);
        }
        return colours;
    };

    // Nothing happens before Start
    pass(5);
    press({buttons.at(0)}, 1);
    QCOMPARE(Example::output(game, 0, 3), 0);
    QVERIFY(!is(play));
    QCOMPARE(score(), 0);

    // The panda shows the same colours each time, and one more
    press({start}, 1);
    QList<int> sequence;
    for (int points = 0; points < 3; ++points) {
        const auto colours = watch();
        QVERIFY(is(play));
        QCOMPARE(static_cast<int>(colours.size()), points + 1);
        QCOMPARE(colours.first(points), sequence);
        sequence = colours;
        for (const int colour : colours) {
            QCOMPARE(score(), points);
            press({buttons.at(colour)}, 1);
            QCOMPARE(light(), colour); // The player sees and hears it too
        }
        QCOMPARE(score(), points + 1);
        QVERIFY(!is(play));
    }

    // A button held down counts once
    QCOMPARE(static_cast<int>(watch().size()), 4);
    press({buttons.at(sequence.first())}, 40);
    QVERIFY(is(play));
    QCOMPARE(score(), 3);

    // A wrong button ends the game, with two sad notes and the colour that was right
    const int right = sequence.at(1);
    press({buttons.at((right + 1) % 4)}, 1);
    QVERIFY(is(over));
    QCOMPARE(Example::values(sadNotes), (Values{1, 0}));
    pass(8);
    QCOMPARE(Example::values(sadNotes), (Values{0, 1}));
    pass(8);
    QCOMPARE(Example::values(sadNotes), (Values{0, 0}));
    QCOMPARE(light(), right);
    pass(16);
    QCOMPARE(light(), -1);
    press({buttons.at(right)}, 1);
    QVERIFY(is(over));
    QCOMPARE(score(), 3);

    // The buttons don't count in the pause, nor while the panda shows the colours
    press({start}, 1);
    QCOMPARE(score(), 0);
    press(buttons, 1);
    QVERIFY(!is(over));
    pass(30);
    QVERIFY(is(show));
    press(buttons, 1);
    const auto shown = watch();
    QVERIFY(is(play));
    QCOMPARE(static_cast<int>(shown.size()), 1);

    // Two buttons at the same moment are wrong, even if one of them is right
    press({buttons.at(shown.first()), buttons.at((shown.first() + 1) % 4)}, 1);
    QVERIFY(is(over));

    // Start begins a new game at any moment
    press({start}, 1);
    const auto first = watch();
    QCOMPARE(static_cast<int>(first.size()), 1);
    press({buttons.at(first.first())}, 1);
    QCOMPARE(score(), 1);
    press({start}, 1);
    QCOMPARE(score(), 0);
    QCOMPARE(static_cast<int>(watch().size()), 1);
    QVERIFY(is(play));

    // At 20 the player wins, and the panda doesn't show the colours again
    for (const bool twenty : {false, true}) {
        Example stages("panda-says/stages", 1);
        const auto turn = [&](const QString &event) {
            stages.set(event, true);
            stages.pulse(stages.labeled("Clock"));
            stages.set(event, false);
        };
        stages.set("Score 20", twenty);
        turn("Start");
        QCOMPARE(Example::value(stages.labeled("Ready")), 1);
        turn("Go");
        QCOMPARE(Example::value(stages.labeled("Ready")), 0);
        QCOMPARE(Example::value(stages.labeled("Show")), twenty ? 0 : 1);
        QCOMPARE(Example::value(stages.labeled("Win")), twenty ? 1 : 0);
    }

    // The shift register goes through 127 numbers, and never gets to the one that it can't leave
    Example dice("panda-says/random", 1);
    const auto number = [&] {
        int result = 0;
        for (int place = 1; place <= 7; ++place) {
            result = 2 * result + Example::value(dice.labeled(QString::number(place)));
        }
        return result;
    };
    const auto step = [&] { dice.pulse(dice.labeled("Clock")); };
    QList<int> numbers;
    dice.set("Step", true);
    for (int turn = 0; turn < 127; ++turn) {
        QVERIFY(!numbers.contains(number()));
        numbers.append(number());
        step();
    }
    QVERIFY(!numbers.contains(127));
    QCOMPARE(number(), numbers.first());

    // From the same number, the same ones follow: this is why the game needs no memory for the colours
    constexpr int seed = 50;
    for (int place = 1; place <= 7; ++place) {
        dice.set("New " + QString::number(place), (numbers.at(seed) >> (7 - place)) & 1);
    }
    dice.set("Load", true);
    step();
    dice.set("Load", false);
    for (int turn = 0; turn < 20; ++turn) {
        QCOMPARE(number(), numbers.at(seed + turn));
        step();
    }
}

void TestExamples::testGameOfLife()
{
    Example example("game-of-life/game-of-life", 2); // Its flip-flops share one clock, and the clicks are the clocks of others
    auto *run = example.labeled("Run");
    auto *step = example.labeled("Step");
    const auto clocks = example.all(ElementType::Clock);
    QCOMPARE(clocks.size(), 2);
    auto *fastClock = clocks.at(0);
    auto *slowClock = clocks.at(1);

    // The buttons without a name are the cells, row by row
    QList<GraphicElement *> cells;
    for (auto *button : example.all(ElementType::InputButton)) {
        if (button->label().isEmpty()) {
            cells.append(button);
        }
    }
    QCOMPARE(cells.size(), 64);
    // The first three lights and the last one are the sides of the board, and the others are the cells
    const auto leds = example.all(ElementType::Led);
    QCOMPARE(leds.size(), 68);
    const auto lights = leds.mid(3, 64);
    const QList<GraphicElement *> sides{leds.at(0), leds.at(1), leds.at(2), leds.at(67)};

    // A board is one number for each row, its first column being the highest bit
    const auto board = [&lights] {
        Values rows;
        for (int row = 0; row < 8; ++row) {
            int number = 0;
            for (int column = 0; column < 8; ++column) {
                number = 2 * number + Example::value(lights.at(8 * row + column));
            }
            rows.append(number);
        }
        return rows;
    };

    // The rule of the game, on a board without edges
    const auto after = [](const Values &rows) {
        const auto alive = [&rows](const int r, const int c) { return (rows.at((r + 8) % 8) >> (7 - (c + 8) % 8)) & 1; };
        Values result;
        for (int row = 0; row < 8; ++row) {
            int number = 0;
            for (int column = 0; column < 8; ++column) {
                int neighbours = -alive(row, column);
                for (int i = -1; i <= 1; ++i) {
                    for (int j = -1; j <= 1; ++j) {
                        neighbours += alive(row + i, column + j);
                    }
                }
                const bool lives = neighbours == 3 || (neighbours == 2 && alive(row, column) == 1);
                number = 2 * number + (lives ? 1 : 0);
            }
            result.append(number);
        }
        return result;
    };

    // Clicks on some cells, all at the same time
    const auto click = [&](const Values &rows) {
        for (const bool on : {true, false}) {
            for (int k = 0; k < 64; ++k) {
                if ((rows.at(k / 8) >> (7 - k % 8)) & 1) {
                    dynamic_cast<GraphicElementInput &>(*cells.at(k)).setOn(on);
                }
            }
            example.set(step, false); // Step was off already: this only updates the circuit
        }
    };

    // The board opens with the Flower, which waits for the first tick of the fast clock and comes back after 9 generations
    const Values flower{0, 0, 0, 0b01111110, 0, 0, 0, 0};
    const Values empty(8, 0);
    QCOMPARE(board(), flower);
    example.pulse(fastClock);
    QCOMPARE(board(), flower);
    Values expected = flower;
    for (int generation = 0; generation < 9; ++generation) {
        expected = after(expected);
        example.set(slowClock, true);
        QCOMPARE(board(), expected);
        example.set(slowClock, false);
        QCOMPARE(board(), expected);
    }
    QCOMPARE(board(), flower);

    // Fast chooses the clock. With Run off, only Step makes a generation
    QCOMPARE(Example::values(sides), (Values{1, 1, 1, 1}));
    example.set("Fast", true);
    example.pulse(slowClock);
    QCOMPARE(board(), flower);
    example.pulse(fastClock);
    expected = after(flower);
    QCOMPARE(board(), expected);
    example.set(run, false);
    QCOMPARE(Example::values(sides), (Values{0, 0, 0, 0}));
    example.pulse(fastClock);
    example.pulse(slowClock);
    QCOMPARE(board(), expected);
    example.pulse(step);
    QCOMPARE(board(), after(expected));

    // A click turns a cell on, and off again
    example.pulse(example.labeled("Clear"));
    QCOMPARE(board(), empty);
    const Values some{0b10000001, 0b00100100, 0, 0b01011010, 0b11111111, 0, 0b00010000, 0b10000001};
    click(some);
    QCOMPARE(board(), some);
    click(some);
    QCOMPARE(board(), empty);

    // A square stays as it is, and a line over the edge turns
    click({0b10000011, 0, 0, 0b00011000, 0b00011000, 0, 0, 0});
    example.pulse(step);
    QCOMPARE(board(), (Values{0b00000001, 0b00000001, 0, 0b00011000, 0b00011000, 0, 0, 0b00000001}));
    example.pulse(step);
    QCOMPARE(board(), (Values{0b10000011, 0, 0, 0b00011000, 0b00011000, 0, 0, 0}));

    // The Glider goes one cell down and one to the right in 4 generations, here over the corner
    example.pulse(example.labeled("Glider"));
    QCOMPARE(board(), (Values{0b01000000, 0b00100000, 0b11100000, 0, 0, 0, 0, 0}));
    example.pulse(example.labeled("Clear"));
    click({0b10000011, 0, 0, 0, 0, 0, 0b00000001, 0b10000000});
    for (int generation = 0; generation < 4; ++generation) {
        example.pulse(step);
    }
    QCOMPARE(board(), (Values{0b01000000, 0b11000001, 0, 0, 0, 0, 0, 0b10000000}));

    // The Storm fills the board
    example.pulse(example.labeled("Storm"));
    expected = {0, 0, 0, 0, 0b00001100, 0b00000100, 0b00010000, 0b00101000};
    QCOMPARE(board(), expected);
    for (int generation = 0; generation < 5; ++generation) {
        example.pulse(step);
        expected = after(expected);
        QCOMPARE(board(), expected);
    }
}

void TestExamples::testElevator()
{
    Example example("elevator/elevator", 1); // One update is enough: the flip-flops share one clock, or have a button as their clock
    constexpr int steps = 5;                 // Places of the cabin from one floor to the next
    auto *clock = example.all(ElementType::Clock).first();
    auto *cabin = example.labeled("CABIN");
    auto *doors = example.labeled("DOORS");
    auto *direction = example.labeled("DIRECTION");
    QList<GraphicElement *> calls;
    for (int number = 1; number <= 4; ++number) {
        calls.append(example.labeled(QString::number(number)));
    }
    // From the top floor to the first one, each floor has two buttons (in the cabin, at the floor) and two lights (at the floor, in the cabin)
    const auto buttons = example.all(ElementType::InputButton);
    QCOMPARE(buttons.size(), 8);
    QList<GraphicElement *> lights;
    QList<GraphicElement *> pictures; // The sign on the roof, and then the cabin and the doors, which are at the same place
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() == 4) {
            pictures.append(led);
        } else if (led->pos().x() < 640) {
            lights.append(led);
        }
    }
    QCOMPARE(lights.size(), 8);
    QCOMPARE(pictures.size(), 3);

    const auto place = [&] { return Example::output(cabin, 0, 4); };
    const auto isClosed = [&] { return Example::output(doors, 0, 1) == 1; };
    const auto isOpen = [&] { return Example::output(doors, 2, 1) == 1; };
    const auto isClosing = [&] { return Example::output(doors, 3, 1) == 1; };
    const auto width = [&] { return Example::output(doors, 5, 2); };
    const auto isStopped = [&] { return Example::output(direction, 3, 1) == 1; };
    const auto hallButton = [&](const int number) { return buttons.at(2 * (4 - number) + 1); };
    const auto cabinButton = [&](const int number) { return buttons.at(2 * (4 - number)); };
    const auto shown = [](GraphicElement *picture) {
        int number = 0;
        for (int port = 0; port < 4; ++port) {
            number = 2 * number + (Example::value(picture, port) == 1 ? 1 : 0);
        }
        return number;
    };

    // The floors that wait, or -1 if a light doesn't agree with its call
    const auto waiting = [&] {
        Values numbers;
        for (int number = 1; number <= 4; ++number) {
            const int call = Example::output(calls.at(number - 1), 0, 1);
            const int first = 2 * (4 - number);
            if (Example::value(lights.at(first)) != call || Example::value(lights.at(first + 1)) != call) {
                numbers.append(-1);
            } else if (call == 1) {
                numbers.append(number);
            }
        }
        return numbers;
    };

    // One turn of the clock. Counts the turns that break a rule
    int broken = 0;
    const auto turn = [&] {
        const int before = place();
        const bool ready = isClosed();
        example.pulse(clock);
        const int moved = qAbs(place() - before);
        const bool jumps = moved > 1; // Also from the last floor to the first one, and back
        const bool movesOpen = moved != 0 && !(ready && isClosed());
        const bool opensBetween = width() != 0 && place() % steps != 0;
        if (jumps || movesOpen || opensBetween) {
            ++broken;
        }
    };

    // Goes on until the cabin rests, and returns the floors where the doors opened, in order
    const auto serve = [&] {
        Values opened;
        bool wasOpen = isOpen();
        for (int count = 0; count < 200; ++count) {
            turn();
            if (isOpen() && !wasOpen) {
                opened.append(place() / steps + 1);
            }
            wasOpen = isOpen();
            if (isStopped() && waiting().isEmpty()) {
                return opened;
            }
        }
        return Values{-1}; // It never rested
    };

    // It opens at the first floor, and stays there
    turn();
    QCOMPARE(place(), 0);
    QVERIFY(isStopped());
    QVERIFY(waiting().isEmpty());

    // On the way to 4, it stops at 3 because that is ahead, and it goes back to 1 after 4
    example.pulse(cabinButton(4));
    for (int count = 0; count < 6; ++count) {
        turn();
    }
    QCOMPARE(place(), 6);
    QCOMPARE(shown(pictures.at(0)), 0b0111); // Floor 2, up, on the way
    QCOMPARE(qMax(shown(pictures.at(1)), shown(pictures.at(2))), 6);      // The cabin
    QCOMPARE(qMin(shown(pictures.at(1)), shown(pictures.at(2))), 0b0001); // The doors: closed, and floor 2
    example.pulse(hallButton(1));
    example.pulse(hallButton(3));
    QCOMPARE(waiting(), (Values{1, 3, 4}));
    QCOMPARE(serve(), (Values{3, 4, 1}));

    // All the buttons at once: the one of this floor is first
    for (auto *button : buttons) {
        example.pulse(button);
    }
    QCOMPARE(waiting(), (Values{1, 2, 3, 4}));
    QCOMPARE(serve(), (Values{1, 2, 3, 4}));

    // A button that is held down is only one call
    example.set(hallButton(2), true);
    QCOMPARE(serve(), (Values{2}));
    QCOMPARE(serve(), Values{});
    example.set(hallButton(2), false);
    QVERIFY(waiting().isEmpty());

    // A call at the same floor opens the doors. While they are open it is answered at once, and while they close it opens them again
    example.pulse(cabinButton(2));
    for (int count = 0; count < 10 && !isOpen(); ++count) {
        turn();
    }
    QVERIFY(isOpen());
    QCOMPARE(width(), 3);
    example.pulse(cabinButton(2));
    QVERIFY(waiting().isEmpty());
    for (int count = 0; count < 20 && !isClosing(); ++count) {
        turn();
    }
    QVERIFY(isClosing());
    example.pulse(hallButton(2));
    QCOMPARE(waiting(), (Values{2}));
    QCOMPARE(serve(), (Values{2}));

    // Another call in the very moment when the cabin arrives at 3, or when the call to 3 is answered, isn't lost
    for (const int number : {3, 4}) {
        for (int delay = 9; delay <= 11; ++delay) {
            example.pulse(cabinButton(1));
            serve();
            QCOMPARE(place(), 0);
            example.pulse(cabinButton(3));
            // With the calls above and the cabin going down, the first turn is only to change the direction
            for (int count = 0; count <= delay; ++count) {
                turn();
            }
            dynamic_cast<GraphicElementInput &>(*hallButton(number)).setOn(true); // Together with the clock
            turn();
            example.set(hallButton(number), false);
            QVERIFY(serve().contains(number));
            QCOMPARE(place(), steps * (number - 1));
        }
    }

    // Many calls, at any moment
    for (int count = 0; count < 200; ++count) {
        if (count % 7 == 0) {
            const int number = (3 * (count / 7) + count / 28) % 4 + 1;
            example.pulse(count % 2 == 0 ? hallButton(number) : cabinButton(number));
        }
        turn();
    }
    QVERIFY(!serve().contains(-1));
    QVERIFY(waiting().isEmpty());
    QCOMPARE(broken, 0);
}

void TestExamples::testTicTacToe()
{
    Example example("tic-tac-toe/tic-tac-toe", 1); // One update is enough: the flip-flops share one clock
    auto *clock = example.all(ElementType::Clock).first();
    auto *circuitStarts = example.all(ElementType::InputSwitch).first();
    QMap<QString, GraphicElement *> keys; // From 1 to 9 as on a numeric keypad, and 0 for a new game
    for (auto *button : example.all(ElementType::InputButton)) {
        keys.insert(button->trigger().toString(), button);
    }
    QCOMPARE(keys.keys().join(""), QString("0123456789"));
    QList<GraphicElement *> squares; // From the top: 7 8 9, 4 5 6 and 1 2 3
    QList<GraphicElement *> rules;
    GraphicElement *plate = nullptr; // The message under the squares
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() == 4) {
            plate = led;
        } else if (led->inputSize() == 2) {
            squares.append(led);
        } else {
            rules.append(led);
        }
    }
    const QString numbers = "789456123";
    QCOMPARE(squares.size(), 9);
    QCOMPARE(rules.size(), 5);
    QVERIFY(plate != nullptr);
    for (int i = 0; i < 9; ++i) {
        // Each button is over the square with its mark
        const QPointF distance = keys.value(QString(numbers.at(i)))->pos() - squares.at(i)->pos();
        QVERIFY(qAbs(distance.x()) < 16);
        QVERIFY(qAbs(distance.y()) < 16);
    }

    // B is bamboo, the player. P is panda, the circuit, and W is a panda in the line that wins
    const auto marks = [&] {
        QString result;
        for (auto *square : std::as_const(squares)) {
            const int bamboo = Example::value(square, 0);
            const int panda = Example::value(square, 1);
            if (bamboo < 0 || panda < 0) {
                result.append("?");
            } else if (panda == 1) {
                result.append(bamboo == 1 ? "W" : "P");
            } else {
                result.append(bamboo == 1 ? "B" : ".");
            }
        }
        return result;
    };
    const auto message = [&] {
        static const QMap<QString, QString> messages{
            {"0000", "thinks"}, {"1000", "your turn"}, {"0100", "circuit won"}, {"0010", "draw"}, {"0001", "you won"}};
        QString inputs;
        for (int port = 0; port < 4; ++port) {
            inputs.append(QString::number(Example::value(plate, port)));
        }
        return messages.value(inputs, inputs);
    };
    // The number of the rule that is lit, 0 if there is none, or -1 if there are several
    const auto usedRule = [&] {
        int number = 0;
        for (int i = 0; i < 5; ++i) {
            if (Example::value(rules.at(i)) != 0) {
                number = (number == 0) ? i + 1 : -1;
            }
        }
        return number;
    };

    // Changes a button or the switch. The next turn of the clock updates the circuit
    const auto put = [](GraphicElement *input, const bool value) {
        dynamic_cast<GraphicElementInput &>(*input).setOn(value);
    };
    const auto turn = [&](const int count) {
        for (int i = 0; i < count; ++i) {
            example.set(clock, false);
            example.set(clock, true);
        }
    };
    const auto newGame = [&] {
        example.set(clock, false);
        example.pulse(keys.value("0"));
    };

    const QString empty = ".........";
    QCOMPARE(marks(), empty);
    QCOMPARE(message(), QString("your turn"));
    QCOMPARE(usedRule(), 0);

    // A button that is held counts once. The circuit answers after 32 turns of the clock, and the player can't move before that
    put(keys.value("7"), true);
    turn(1);
    QCOMPARE(marks(), QString("B........"));
    QCOMPARE(message(), QString("thinks"));
    turn(10);
    put(keys.value("7"), false);
    turn(1);
    put(keys.value("9"), true);
    turn(1);
    put(keys.value("9"), false);
    turn(19);
    QCOMPARE(marks(), QString("B........"));
    QCOMPARE(message(), QString("thinks"));
    turn(1);
    QCOMPARE(marks(), QString("B...P...."));
    QCOMPARE(message(), QString("your turn"));
    QCOMPARE(usedRule(), 5);

    // The rest is without the pause, which would take most of the time of this test: the wire that asks for a move now
    // goes where the pause gave its answer
    IC *pause = nullptr;
    for (auto *element : example.all(ElementType::IC)) {
        auto *chip = dynamic_cast<IC *>(element);
        if (chip && chip->displayName() == "pause.panda") {
            pause = chip;
        }
    }
    QVERIFY(pause != nullptr);
    auto *think = pause->inputPort(1)->connections().first();
    auto *play = pause->outputPort(0)->connections().first();
    play->setStartPort(think->startPort());
    dynamic_cast<Scene &>(*pause->scene()).simulation()->restart();
    turn(1);
    QCOMPARE(marks(), empty); // A restart is a new game too

    const auto click = [&](const QString &buttons) {
        for (const QChar button : buttons) {
            put(keys.value(QString(button)), true);
        }
        turn(1);
        for (const QChar button : buttons) {
            put(keys.value(QString(button)), false);
        }
    };

    // A new game while the circuit thinks
    click("1");
    QCOMPARE(message(), QString("thinks"));
    newGame();
    turn(2);
    QCOMPARE(marks(), empty);
    QCOMPARE(message(), QString("your turn"));

    // Only one of three buttons counts, and the switch does nothing in the middle of a game
    click("239");
    QCOMPARE(marks(), QString("........B"));
    put(circuitStarts, true);
    turn(1);
    QCOMPARE(marks(), QString("....P...B"));
    QCOMPARE(message(), QString("your turn"));

    // Nobody can take a square that is taken
    click("5");
    turn(1);
    click("3");
    turn(1);
    QCOMPARE(marks(), QString("....P...B"));
    QCOMPARE(message(), QString("your turn"));

    // Plays a game, and returns each answer of the circuit with the number of its rule, and how the game ended
    const auto game = [&](const bool circuitFirst, const QString &moves) {
        put(circuitStarts, circuitFirst);
        newGame();
        QStringList result;
        QString old = empty;
        const auto answer = [&] {
            turn(1);
            const QString now = marks();
            for (int i = 0; i < 9; ++i) {
                if (old.at(i) == '.' && (now.at(i) == 'P' || now.at(i) == 'W')) {
                    result.append(QString(numbers.at(i)) + "/" + QString::number(usedRule()));
                }
            }
            old = now;
        };
        if (circuitFirst) {
            answer();
        }
        for (const QChar move : moves) {
            click(QString(move));
            answer();
        }
        result.append(message());
        return result.join(" ");
    };

    // With each side starting: every rule, five different lines and two draws
    QCOMPARE(game(true, "12"), QString("5/5 3/5 7/1 circuit won"));
    QCOMPARE(game(true, "23"), QString("5/5 1/5 9/1 circuit won"));
    QCOMPARE(game(false, "1278"), QString("5/5 3/2 4/2 6/1 circuit won"));
    QCOMPARE(game(false, "1436"), QString("5/5 7/2 2/2 8/1 circuit won"));
    QCOMPARE(game(true, "2974"), QString("5/5 1/5 3/4 8/2 6/5 draw"));
    QCOMPARE(game(false, "2397"), QString("5/5 1/2 6/2 4/1 circuit won"));
    QCOMPARE(game(false, "3784"), QString("5/5 2/3 9/2 1/1 circuit won"));
    QCOMPARE(game(false, "182"), QString("5/5 7/4 3/1 circuit won"));
    QCOMPARE(game(false, "574"), QString("1/5 3/2 2/1 circuit won"));
    QCOMPARE(game(true, "1762"), QString("5/5 3/5 4/2 9/4 8/5 draw"));
    QCOMPARE(game(false, "243"), QString("5/5 1/4 9/1 circuit won"));

    // After the end nobody can play, until a new game
    const QString end = marks();
    QVERIFY(end.contains('.'));
    click(QString(numbers.at(end.indexOf('.'))));
    turn(2);
    QCOMPARE(marks(), end);
    newGame();
    QCOMPARE(marks(), empty);
    QCOMPARE(usedRule(), 0);
}

void TestExamples::testParkingLot()
{
    Example example("parking-lot/parking-lot", 3); // A press is cleared one update after its barrier opens
    constexpr int spaces = 7;
    auto *clock = example.all(ElementType::Clock).first();
    const auto buttons = example.all(ElementType::InputButton);
    QCOMPARE(buttons.size(), 2);
    auto *enter = buttons.first();
    auto *leave = buttons.last();
    QCOMPARE(enter->trigger().toString(), QString("E"));
    QCOMPARE(leave->trigger().toString(), QString("L"));

    GraphicElement *lotPicture = nullptr;  // The entrance and the spaces
    GraphicElement *exitPicture = nullptr;
    GraphicElement *sign = nullptr;
    GraphicElement *fullLight = nullptr;
    QList<GraphicElement *> lamps; // The lights of the counter, worth 4, 2 and 1
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() == 4) {
            lotPicture = led;
        } else if (led->inputSize() == 3) {
            sign = led;
        } else if (led->label() == "FULL") {
            fullLight = led;
        } else if (led->label().isEmpty()) {
            exitPicture = led;
        } else {
            lamps.prepend(led);
        }
    }
    QVERIFY(lotPicture != nullptr);
    QVERIFY(exitPicture != nullptr);
    QVERIFY(sign != nullptr);
    QVERIFY(fullLight != nullptr);
    QCOMPARE(lamps.size(), 3);

    // The rules. A press waits for the clock, and then the barrier stays open for four turns
    struct Barrier {
        bool pressed = false;
        int turnsLeft = 0;
    };
    Barrier entrance;
    Barrier wayOut;
    int cars = 0;

    const auto expected = [&] {
        return Values{cars, spaces - cars, spaces - cars, int(cars == spaces), int(entrance.turnsLeft > 0), int(wayOut.turnsLeft > 0)};
    };
    const auto seen = [&] {
        // The first three inputs of the two pictures are the free spaces
        const auto number = [](GraphicElement *picture) {
            return 4 * Example::value(picture, 0) + 2 * Example::value(picture, 1) + Example::value(picture, 2);
        };
        const Values lit = Example::values(lamps);
        return Values{4 * lit.at(0) + 2 * lit.at(1) + lit.at(2), number(sign), number(lotPicture), Example::value(fullLight),
                      Example::value(lotPicture, 3), Example::value(exitPicture)};
    };
    int broken = 0; // How many times the lights didn't agree with the rules
    const auto compare = [&] {
        if (seen() != expected()) {
            ++broken;
        }
    };

    // The entrance hears its button if there is a free space, the exit if there is a car, and both only while they are closed
    const auto hold = [&](GraphicElement *button) {
        example.set(button, true);
        if (button == enter) {
            entrance.pressed = entrance.pressed || (entrance.turnsLeft == 0 && cars < spaces);
        } else {
            wayOut.pressed = wayOut.pressed || (wayOut.turnsLeft == 0 && cars > 0);
        }
        compare();
    };
    const auto press = [&](GraphicElement *button) {
        hold(button);
        example.set(button, false);
        compare();
    };
    const auto turn = [&](const int times = 1) {
        for (int i = 0; i < times; ++i) {
            example.set(clock, true);
            cars += int(entrance.pressed) - int(wayOut.pressed);
            for (auto *barrier : {&entrance, &wayOut}) {
                barrier->turnsLeft = barrier->pressed ? 4 : qMax(barrier->turnsLeft - 1, 0);
                barrier->pressed = false;
            }
            compare();
            example.set(clock, false);
            compare();
        }
    };
    constexpr int untilClosed = 5; // The turn that opens a barrier, and the four until it closes

    // It opens empty, with both barriers closed. No car can leave
    QCOMPARE(seen(), (Values{0, 7, 7, 0, 0, 0}));
    turn(3);
    press(leave);
    turn(untilClosed);
    QCOMPARE(seen(), (Values{0, 7, 7, 0, 0, 0}));

    // Seven cars fill it. Pressing again while the barrier is open does nothing
    for (int car = 1; car <= spaces; ++car) {
        press(enter);
        turn();
        QCOMPARE(seen(), (Values{car, spaces - car, spaces - car, int(car == spaces), 1, 0}));
        press(enter);
        turn(untilClosed);
        QCOMPARE(seen(), (Values{car, spaces - car, spaces - car, int(car == spaces), 0, 0}));
    }

    // The entrance of a full lot stays closed, and the exit still works
    press(enter);
    turn(untilClosed);
    QCOMPARE(seen(), (Values{7, 0, 0, 1, 0, 0}));
    press(enter);
    press(leave);
    turn();
    QCOMPARE(seen(), (Values{6, 1, 1, 0, 0, 1}));
    turn(untilClosed);

    // From 6 to 1: a car that comes and one that leaves in the same turn don't change the number. Then one more leaves
    for (int number = spaces - 1; number > 0; --number) {
        press(enter);
        press(leave);
        turn();
        QCOMPARE(seen(), (Values{number, spaces - number, spaces - number, 0, 1, 1}));
        turn(untilClosed);
        press(leave);
        turn();
        QCOMPARE(seen(), (Values{number - 1, spaces - number + 1, spaces - number + 1, 0, 0, 1}));
        turn(untilClosed);
    }

    // A button that is held is only one car
    hold(enter);
    turn(3 * untilClosed);
    example.set(enter, false);
    turn(untilClosed);
    QCOMPARE(seen(), (Values{1, 6, 6, 0, 0, 0}));

    // Both buttons go down together with the clock: they count at the next turn
    for (auto *button : buttons) {
        dynamic_cast<GraphicElementInput &>(*button).setOn(true);
    }
    turn();
    QCOMPARE(seen(), (Values{1, 6, 6, 0, 0, 0}));
    entrance.pressed = true;
    wayOut.pressed = true;
    turn();
    QCOMPARE(seen(), (Values{1, 6, 6, 0, 1, 1}));
    example.set(enter, false);
    example.set(leave, false);
    turn(untilClosed);

    // Presses at many moments. First more cars come, and then more leave
    QSet<int> numbers;
    for (int i = 0; i < 240; ++i) {
        const bool filling = (i / 60) % 2 == 0;
        if (i % 3 != 0) {
            press(filling ? enter : leave);
        }
        if (i % 29 == 0) {
            press(filling ? leave : enter);
        }
        turn();
        numbers.insert(cars);
    }
    QCOMPARE(numbers.size(), spaces + 1);
    turn(untilClosed);
    QCOMPARE(entrance.turnsLeft + wayOut.turnsLeft, 0);
    QCOMPARE(seen(), expected());
    QCOMPARE(broken, 0);
}

void TestExamples::testQuizBuzzer()
{
    Example example("quiz-buzzer", 1); // A single update after each change, to miss nothing that happens in between
    const auto buttons = example.all(ElementType::InputButton); // The players, from left to right, and the host
    const auto leds = example.all(ElementType::Led);            // Their lights, and below them the five of the time
    const auto buzzers = example.all(ElementType::Buzzer);      // For the first press, and when the time is over
    const auto clocks = example.all(ElementType::Clock);        // For the time, and a faster one for the first sound
    QCOMPARE(buttons.size(), 5);
    QCOMPARE(buttons.last()->label(), QString("Clear"));
    QCOMPARE(leds.size(), 9);
    QCOMPARE(leds.last()->label(), QString("5 s"));
    QCOMPARE(buzzers.size(), 2);
    QCOMPARE(clocks.size(), 2);
    QCOMPARE(clocks.first()->label(), QString("1 Hz"));

    // What happens in the same update. Each player who holds the button down is a bit: 1, 2, 4 and 8
    struct Moment {
        int down;
        bool clear;
        bool second; // A turn of the clock of the time
        bool beat;   // A turn of the faster clock
    };
    QList<Moment> moments;
    const auto add = [&moments](const int down, const bool clear = false, const bool second = false, const bool beat = false) {
        moments.append(Moment{down, clear, second, beat});
    };

    // Nobody presses, and nothing happens
    for (int i = 0; i < 8; ++i) {
        add(0, false, true, true);
    }

    // Every order of the players, who hold their buttons down, or press for a single moment
    QList<int> order{0, 1, 2, 3};
    do {
        int down = 0;
        for (const int player : std::as_const(order)) {
            down |= 1 << player;
            add(down);
        }
        for (const int player : std::as_const(order)) {
            down &= ~(1 << player);
            add(down);
        }
        add(0, true);
        for (const int player : std::as_const(order)) {
            add(1 << player);
            add(0);
        }
        add(0, true);
    } while (std::next_permutation(order.begin(), order.end()));

    // Every group of players at the same moment. Then everybody presses, which changes nothing
    for (int group = 1; group < 16; ++group) {
        add(group);
        add(0);
        add(15);
        add(0, true);
    }

    // A button that is held down while the host clears doesn't win, and doesn't stop the others. A new press counts
    for (int player = 0; player < 4; ++player) {
        const int button = 1 << player;
        const int other = 1 << ((player + 1) % 4);
        add(button);
        add(button, true);
        add(button);
        add(button | other);
        add(button, true);
        add(0);
        add(button);
        add(0, true);
        add(button, true); // Too early: the host has not finished
        add(button);
        add(0);
        add(button);
        add(0, true);
    }

    // The time and the sounds, cleared after each number of turns
    for (int turns = 0; turns < 9; ++turns) {
        add(4);
        for (int i = 0; i < turns; ++i) {
            add(0, false, true, i % 2 == 0);
        }
        add(0, true);
        add(8, false, true, true); // A turn at the moment of the press doesn't count
        for (int i = 0; i < turns; ++i) {
            add(0, false, false, true);
        }
        add(0, true, true, true);
    }

    // Anything at any moment
    QRandomGenerator dice(1);
    int down = 0;
    for (int i = 0; i < 600; ++i) {
        for (int player = 0; player < 4; ++player) {
            if (dice.bounded(4) == 0) {
                down ^= 1 << player;
            }
        }
        add(down, dice.bounded(16) == 0, dice.bounded(2) == 0, dice.bounded(2) == 0);
    }

    int winner = -1;
    int seconds = 0;
    int beats = 0;
    int before = 0;
    const auto expected = [&] {
        Values result;
        for (int player = 0; player < 4; ++player) {
            result.append(player == winner ? 1 : 0);
        }
        for (int light = 0; light < 5; ++light) {
            result.append(seconds > light ? 1 : 0);
        }
        result.append((winner >= 0 && beats < 2) ? 1 : 0); // The first sound
        result.append(seconds == 5 ? 1 : 0);               // The time is over
        return result;
    };
    const auto seen = [&] { return Example::values(leds) + Example::values(buzzers); };
    const auto put = [](GraphicElement *input, const bool value) { // Without an update
        dynamic_cast<GraphicElementInput &>(*input).setOn(value);
    };

    QCOMPARE(seen(), expected()); // It opens with every light off
    for (const auto &moment : std::as_const(moments)) {
        if (winner >= 0) {
            seconds += moment.second ? 1 : 0;
            beats += moment.beat ? 1 : 0;
        }
        const int pressed = moment.down & ~before; // Only the buttons that go down now
        before = moment.down;
        if (moment.clear) {
            winner = -1;
        } else if (winner < 0 && pressed != 0) {
            winner = 0;
            while (((pressed >> winner) & 1) == 0) { // The lowest number
                ++winner;
            }
        }
        if (winner < 0) {
            seconds = 0;
            beats = 0;
        }

        for (int player = 0; player < 4; ++player) {
            put(buttons.at(player), ((moment.down >> player) & 1) == 1);
        }
        put(clocks.first(), moment.second);
        put(clocks.last(), moment.beat);
        example.set(buttons.last(), moment.clear);
        QCOMPARE(seen().first(4), expected().first(4)); // The light of the winner is right in the same update
        put(clocks.first(), false);
        example.set(clocks.last(), false);
        QCOMPARE(seen(), expected());
    }
}

void TestExamples::testWaterTank()
{
    Example example("water-tank/water-tank", 2); // The first update turns the flip-flops, and the second one the latch
    auto *clock = example.all(ElementType::Clock).first();
    auto *cable = example.labeled("Cable");
    auto *low = example.labeled("Low");
    auto *high = example.labeled("High");
    auto *overflow = example.labeled("Overflow");
    auto *alarm = example.labeled("Alarm");
    // The tap, the tank and the pump are pictures without a label
    GraphicElement *tap = nullptr;
    GraphicElement *tank = nullptr;
    GraphicElement *pump = nullptr;
    for (auto *input : example.all(ElementType::InputSwitch)) {
        if (input != cable) {
            tap = input;
        }
    }
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() == 4) {
            tank = led;
        } else if (led->label().isEmpty()) {
            pump = led;
        }
    }
    QVERIFY(tap != nullptr);
    QVERIFY(tank != nullptr);
    QVERIFY(pump != nullptr);

    // The rules: the pump adds one at each turn, and the open tap takes one away at every second turn
    constexpr int almostEmpty = 3; // The first level that doesn't cover the low sensor
    constexpr int full = 12;       // The first level that covers the high sensor
    constexpr int top = 15;
    int level = 0;
    bool isPumping = true;
    bool isOpen = true;
    bool isConnected = true;
    bool isTaking = false;
    const auto control = [&] {
        if (level <= almostEmpty) {
            isPumping = true;
        } else if (level >= full && isConnected) {
            isPumping = false;
        }
    };
    const auto turn = [&] {
        level = qBound(0, level + (isPumping ? 1 : 0) - (isTaking ? 1 : 0), top);
        isTaking = isOpen && !isTaking;
        control();
    };
    const auto useTap = [&] {
        isOpen = !isOpen;
        isTaking = false;
    };

    const auto seen = [&] {
        int number = 0;
        for (int port = 0; port < 4; ++port) {
            number += (Example::value(tank, port) == 1) ? (1 << port) : 0;
        }
        return Values{number} + Example::values({pump, low, high, overflow, alarm});
    };
    const auto expected = [&](const bool isClockHigh) {
        const int spills = (isPumping && level == top && isClockHigh) ? 1 : 0;
        return Values{level, int(isPumping), int(level > almostEmpty), int(level >= full), spills, spills};
    };

    // It opens empty, and the pump starts by itself
    QCOMPARE(seen(), expected(false));

    int changes = 0;
    for (int count = 0; count < 500; ++count) {
        // For 100 turns nobody touches it. Then the tap opens and closes many times
        if (count >= 100 && count < 300 && (count % 5 == 0 || count % 7 == 0)) {
            useTap();
            example.set(tap, isOpen);
            QCOMPARE(seen(), expected(false));
        }
        if (count == 300 && !isOpen) {
            useTap();
            example.set(tap, true);
        }
        // Without the cable, the control doesn't know that the tank is full
        if (count == 340 || count == 400) {
            QCOMPARE(level == top, count == 400);
            isConnected = (count == 400);
            control();
            example.set(cable, isConnected);
            QCOMPARE(seen(), expected(false));
        }
        // With the tap closed, the pump ends its work and waits
        if (count == 460) {
            useTap();
            example.set(tap, false);
        }

        const bool wasPumping = isPumping;
        example.set(clock, true);
        turn();
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));

        // The pump starts only when the tank is almost empty, and stops only when it is full
        if (isPumping != wasPumping) {
            QCOMPARE(level, isPumping ? almostEmpty : full);
            ++changes;
        }
        if (count == 99) {
            QCOMPARE(changes, 5); // It stops after 23 turns, and then there is a change every 17
        }
        if (isConnected && count > 10 && (count < 340 || count > 420)) {
            QVERIFY(level >= almostEmpty && level <= full);
        }
    }
    QVERIFY(!isPumping);

    // The tap opens or closes in the same moment as a turn of the clock, which still sees it as it was before
    for (int count = 0; count < 60; ++count) {
        const bool changesTap = (count % 3 == 0 || count % 7 == 0);
        if (changesTap) {
            dynamic_cast<GraphicElementInput &>(*tap).setOn(!isOpen);
        }
        example.set(clock, true);
        turn();
        if (changesTap) {
            useTap();
        }
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
    }

    // The chip alone, with any pump: the water stops at both ends, and never jumps from one to the other
    Example water("water-tank/water", 2);
    auto *chipClock = water.labeled("Clock");
    auto *chipTap = water.labeled("Tap");
    auto *chipPump = water.labeled("Pump");
    auto *spill = water.labeled("Spill");
    const QList<GraphicElement *> digits{water.labeled("8"), water.labeled("4"), water.labeled("2"), water.labeled("1")};
    water.set(chipTap, true);
    for (int count = 0; count < 4; ++count) { // Nothing comes out of an empty tank
        water.pulse(chipClock);
        QCOMPARE(Example::values(digits), bits(0, 4));
    }
    water.set(chipTap, false);
    water.set(chipPump, true);
    for (int count = 1; count <= 20; ++count) {
        water.set(chipClock, true);
        QCOMPARE(Example::values(digits), bits(qMin(count, top), 4));
        QCOMPARE(Example::value(spill), int(count >= top));
        water.set(chipClock, false);
        QCOMPARE(Example::value(spill), 0);
    }
    water.set(chipPump, false);
    water.set(chipTap, true);
    for (int count = 1; count <= 36; ++count) {
        water.pulse(chipClock);
        QCOMPARE(Example::values(digits), bits(qMax(top - count / 2, 0), 4));
        QCOMPARE(Example::value(spill), 0);
    }
}

void TestExamples::testRailwayCrossing()
{
    Example example("railway-crossing/railway-crossing", 3); // A sensor changes in the first update, and the memory in the second one
    auto *send = example.labeled("Send");
    auto *speed = example.labeled("Speed");
    auto *clock = example.labeled("Clock");
    auto *memory = example.labeled("Train here");
    auto *bell = example.labeled("Bell");

    // The picture is made of lights: 8 for the parts of the track, one for the sensors, one for the lamps and one for the barrier
    QList<GraphicElement *> train;
    QList<GraphicElement *> pairs;
    GraphicElement *barrier = nullptr;
    for (auto *led : example.across(ElementType::Led)) {
        if (led->inputSize() == 4) {
            train.append(led);
        } else if (led->inputSize() == 3) {
            barrier = led;
        } else if (led->inputSize() == 2) {
            pairs.append(led);
        }
    }
    QCOMPARE(train.size(), 8);
    QCOMPARE(pairs.size(), 2);
    QVERIFY(barrier != nullptr);
    auto *sensors = pairs.first();
    auto *lamps = pairs.last();
    // Some start at the same place and others end at the same place, but no two have the same middle. Their pins are at the right side
    std::sort(train.begin(), train.end(), [](const auto *a, const auto *b) {
        return a->pos().x() + a->inputPort(0)->scenePos().x() < b->pos().x() + b->inputPort(0)->scenePos().x();
    });

    // The front of the train moves through 64 places, 16 pixels each. It is over a sensor in 16 of them, and on the road in 22
    constexpr int places = 64;
    constexpr int firstSensor = 8;
    constexpr int secondSensor = 40;
    constexpr int over = 16;
    constexpr int roadBegins = 28;
    constexpr int roadEnds = 50;

    const auto shownPlace = [&] {
        int place = -1;
        for (int part = 0; part < 8; ++part) {
            auto *led = train.at(part);
            if (Example::value(led, 3) == 1) {
                if (place != -1) {
                    return -1; // Two trains
                }
                place = 8 * part + 4 * Example::value(led, 2) + 2 * Example::value(led, 1) + Example::value(led, 0);
            }
        }
        return place;
    };
    const auto stepsDown = [&] {
        return Example::value(barrier, 0) + Example::value(barrier, 1) + Example::value(barrier, 2);
    };
    const auto problem = [&](const int place) -> QString {
        const int sensor1 = (place >= firstSensor && place < firstSensor + over) ? 1 : 0;
        const int sensor2 = (place >= secondSensor && place < secondSensor + over) ? 1 : 0;
        const int isHere = (place >= firstSensor && place < secondSensor + over) ? 1 : 0;
        if (shownPlace() != place) {
            return "The train is in another place";
        }
        if (Example::value(sensors, 0) != sensor1 || Example::value(sensors, 1) != sensor2) {
            return "A sensor is wrong";
        }
        if (Example::value(memory) != isHere) {
            return "The memory is wrong";
        }
        if (Example::value(lamps, 0) + Example::value(lamps, 1) != isHere) {
            return "One lamp must be on while the train is here, and none without it";
        }
        if (Example::value(bell) != Example::value(lamps, 0)) {
            return "The bell must ring with the first lamp";
        }
        if (place >= roadBegins && place < roadEnds && stepsDown() != 3) {
            return "The train is on the road, and the barrier is not down";
        }
        return {};
    };

    // It opens with the barrier up, and nothing happens until somebody sends a train
    for (int i = 0; i < 4; ++i) {
        QCOMPARE(problem(0), QString());
        QCOMPARE(stepsDown(), 0);
        example.pulse(speed);
        example.pulse(clock);
    }

    // A run for each delay between the two clocks, in units of 50 ms: the train moves every 2, and the clock of the control changes every 5
    for (int delay = 0; delay < 10; ++delay) {
        example.pulse(send);
        int place = 0;
        int strokes = 0;
        int lastBell = 0;
        for (int moment = 0; moment < 2 * (places + 20); ++moment) {
            const bool moves = (moment % 2) == 0;
            example.set(speed, moves);
            if (moves && (place > 0 || moment == 0)) {
                place = (place + 1) % places;
            }
            QCOMPARE(problem(place), QString());
            if ((moment + delay) % 5 == 0) {
                example.set(clock, ((moment + delay) / 5) % 2 == 1);
                QCOMPARE(problem(place), QString());
            }
            if (delay == 0 && place > 0) { // Another press while the train is on the way changes nothing
                example.pulse(send);
                QCOMPARE(problem(place), QString());
            }
            const int nowBell = Example::value(bell);
            strokes += (nowBell == 1 && lastBell == 0) ? 1 : 0;
            lastBell = nowBell;
        }
        QCOMPARE(place, 0);
        QCOMPARE(stepsDown(), 0); // The barrier goes up after every train
        QVERIFY(strokes >= 8);
    }

    // With the button held, another train comes after the first one
    example.set(send, true);
    for (int step = 1; step <= places + 1; ++step) {
        example.pulse(speed);
        QCOMPARE(shownPlace(), step % places);
    }
    example.set(send, false);
    for (int step = 2; step <= places + 1; ++step) {
        example.pulse(speed);
        QCOMPARE(shownPlace(), step > places ? 0 : step % places);
    }
}

void TestExamples::testHouseAlarm()
{
    Example example("house-alarm/house-alarm", 4); // The end of a count changes the timer, then Armed, and then the rooms
    auto *clock = example.all(ElementType::Clock).first();

    // The switches of the windows and of the front door are images on the plan, from top to bottom, and only Alarm has a label
    QList<GraphicElement *> sensors;
    GraphicElement *alarmSwitch = nullptr;
    for (auto *input : example.all(ElementType::InputSwitch)) {
        if (input->label().isEmpty()) {
            sensors.append(input);
        } else {
            alarmSwitch = input;
        }
    }
    QVERIFY(alarmSwitch != nullptr);
    QCOMPARE(sensors.size(), 4);

    // The rooms are at the left side, from top to bottom. The states and the timer are rows, from left to right
    QList<GraphicElement *> lights;
    QList<GraphicElement *> timer;
    for (auto *led : example.across(ElementType::Led)) {
        if (!led->label().isEmpty()) {
            lights.append(led);
        } else if (led->color() == "Purple") {
            timer.append(led);
        }
    }
    QList<GraphicElement *> rooms;
    for (auto *led : example.all(ElementType::Led)) {
        if (led->label().isEmpty() && led->color() != "Purple") {
            rooms.append(led);
        }
    }
    QCOMPARE(lights.size(), 5);
    QCOMPARE(timer.size(), 5);
    QCOMPARE(rooms.size(), 4);
    const auto buzzers = example.all(ElementType::Buzzer); // The low tone, and the high one below it
    QCOMPARE(buzzers.size(), 2);

    // The rules, in the order of the lights
    constexpr int off = 0;
    constexpr int leaving = 1;
    constexpr int watching = 2;
    constexpr int entering = 3;
    constexpr int siren = 4;
    constexpr int door = 3; // The last sensor. The other ones are windows
    constexpr int hall = 1;
    int state = off;
    int seconds = 0;
    int red = 0;  // The rooms that opened, with the first one as the highest bit
    int openNow = 0; // What is open now
    bool high = false;

    const auto look = [&] {
        if (state == off || state == leaving) {
            return;
        }
        red |= openNow; // What was already open when it begins to watch counts too
        if ((red & ~hall) != 0) {
            state = siren;
        } else if (red != 0 && state == watching) {
            state = entering;
        }
    };
    const auto expected = [&] {
        const bool sounds = (state != off && state != watching);
        return bits(16 >> state, 5) + bits(31 - (31 >> seconds), 5) + bits(red, 4)
               + Values{int(state == siren && !high), int(sounds && high)};
    };
    const auto seen = [&] {
        return Example::values(lights) + Example::values(timer) + Example::values(rooms) + Example::values(buzzers);
    };

    const auto setAlarm = [&](const bool on) {
        example.set(alarmSwitch, on);
        state = on ? leaving : off;
        seconds = 0;
        red = 0;
    };
    const auto toggle = [&](const int sensor) {
        openNow ^= 8 >> sensor;
        example.set(sensors.at(sensor), (openNow & (8 >> sensor)) != 0);
        look();
    };
    const auto turn = [&] { // Half a second
        high = !high;
        example.set(clock, high);
        if (!high || state == off || state == watching) {
            return;
        }
        seconds = qMin(seconds + 1, 5);
        if (seconds == 5 && state == leaving) {
            state = watching;
            seconds = 0;
            look();
        } else if (seconds == 5 && state == entering) {
            state = siren;
        }
    };
    const auto waitFor = [&](const int turns) {
        for (int i = 0; i < turns; ++i) {
            turn();
            QCOMPARE(seen(), expected());
        }
    };

    QCOMPARE(seen(), expected()); // It opens off
    for (int sensor = 0; sensor < 4; ++sensor) { // While it is off, nothing starts it
        toggle(sensor);
        QCOMPARE(seen(), expected());
        waitFor(4);
        toggle(sensor);
    }

    for (int sensor = 0; sensor < 4; ++sensor) {
        for (const bool early : {false, true}) { // It opens while the alarm watches, or was already open before
            setAlarm(true);
            QCOMPARE(seen(), expected());
            if (early) {
                toggle(sensor);
                QCOMPARE(seen(), expected());
            }
            waitFor(10);
            if (!early) {
                QCOMPARE(state, watching);
                waitFor(12); // It has no end
                QCOMPARE(state, watching);
                toggle(sensor);
            }
            QCOMPARE(state, sensor == door ? entering : siren);
            QCOMPARE(seen(), expected());
            toggle(sensor); // Closing it changes nothing
            QCOMPARE(seen(), expected());
            waitFor(10);
            QCOMPARE(state, siren);
            for (int other = 0; other < 4; ++other) { // Now each room that opens is shown too
                toggle(other);
                QCOMPARE(seen(), expected());
                toggle(other);
            }
            QCOMPARE(red, 15);
            setAlarm(false);
            QCOMPARE(seen(), expected());
        }
    }

    // A window doesn't wait for the end of the count of the front door
    setAlarm(true);
    waitFor(10);
    toggle(door);
    waitFor(4);
    QCOMPARE(state, entering);
    toggle(0);
    QCOMPARE(state, siren);
    QCOMPARE(seen(), expected());
    toggle(0);
    toggle(door);
    setAlarm(false);

    // Any order, with enough turns of the clock to reach every state, and the switch turns it off from each of them
    QRandomGenerator dice(1);
    int offFrom = 0;
    for (int step = 0; step < 600; ++step) {
        const int choice = dice.bounded(20);
        if (choice < 2 && state == off) {
            setAlarm(true);
        } else if (choice < 1) {
            offFrom |= 1 << state;
            setAlarm(false);
        } else if (choice < 5) {
            toggle(dice.bounded(4));
        } else {
            turn();
        }
        QCOMPARE(seen(), expected());
    }
    for (const int from : {leaving, watching, entering, siren}) { // These ones for certain
        if (state != off) {
            setAlarm(false);
        }
        for (int sensor = 0; sensor < 4; ++sensor) {
            if ((openNow & (8 >> sensor)) != 0) {
                toggle(sensor);
            }
        }
        setAlarm(true);
        waitFor(from == leaving ? 3 : 10);
        if (from == entering || from == siren) {
            toggle(from == siren ? 0 : door);
        }
        QCOMPARE(state, from);
        offFrom |= 1 << state;
        setAlarm(false);
        QCOMPARE(seen(), expected());
    }
    QCOMPARE(offFrom, 0b11110);
}

void TestExamples::testMusicBox()
{
    Example example("music-box/music-box", 2); // Its flip-flops share one clock
    auto *clock = example.all(ElementType::Clock).first();
    auto *play = example.all(ElementType::InputSwitch).first();

    // From the lowest note to the highest one, each buzzer has a tooth of the comb, which is an LED
    const auto buzzers = example.across(ElementType::Buzzer);
    const QList<double> frequencies{523, 587, 659, 698, 784, 880, 988}; // C5 to B5
    QCOMPARE(buzzers.size(), frequencies.size());
    for (int i = 0; i < buzzers.size(); ++i) {
        QCOMPARE(buzzers.at(i)->frequency(), frequencies.at(i));
    }
    QList<GraphicElement *> teeth;
    GraphicElement *drum = nullptr;
    const auto leds = example.across(ElementType::Led);
    for (auto *led : leds) {
        if (led->inputSize() == 1) {
            teeth.append(led);
        } else {
            drum = led;
        }
    }
    QCOMPARE(teeth.size(), buzzers.size());
    QVERIFY(drum != nullptr);

    // The "Ode to Joy": each note, and how many turns of the clock it takes. A turn is half a beat
    const QString score = "E2 E2 F2 G2  G2 F2 E2 D2  C2 C2 D2 E2  E3 D1 D4 "
                          "E2 E2 F2 G2  G2 F2 E2 D2  C2 C2 D2 E2  D3 C1 C4";
    constexpr int silence = -1;
    constexpr int turns = 64;
    Values tune; // What sounds in each half of a turn. A note ends half a turn before the next one
    const auto notes = score.split(' ', Qt::SkipEmptyParts);
    for (const auto &note : notes) {
        const int number = static_cast<int>(QString("CDEFGAB").indexOf(note.front()));
        tune.append(Values(2 * note.back().digitValue() - 1, number));
        tune.append(silence);
    }
    QCOMPARE(tune.size(), 2 * turns);
    for (int i = 2 * turns - 3; i < 2 * turns; ++i) {
        tune[i] = silence; // The last turn is the row where it waits for Play, so the last note is shorter
    }

    int turn = 0; // It is 0 while Play is off
    const auto expected = [&](const bool high) {
        Values sounds(7, 0);
        const int note = (turn == 0) ? silence : tune.at(2 * (turn - 1) + (high ? 0 : 1));
        if (note != silence) {
            sounds[note] = 1;
        }
        return sounds + sounds + Values{turn & 1, (turn >> 1) & 1};
    };
    const auto seen = [&] {
        return Example::values(buzzers) + Example::values(teeth) + Values{Example::value(drum, 0), Example::value(drum, 1)};
    };

    // It opens silent, and waits for Play
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(seen(), expected(false));
        example.set(clock, true);
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
    }

    // It plays the tune again and again
    example.set(play, true);
    QCOMPARE(seen(), expected(false));
    for (int i = 0; i < 2 * turns + 10; ++i) {
        example.set(clock, true);
        turn = turn % turns + 1;
        QCOMPARE(seen(), expected(true));
        example.set(clock, false);
        QCOMPARE(seen(), expected(false));
    }

    // It is silent as soon as Play goes off, and then begins with the first note
    const QList<int> stops{1, 2, 3, 4, 8, 16, 32, 63, 64};
    for (const int stop : stops) {
        for (const bool high : {true, false}) {
            example.set(play, false);
            example.set(play, true);
            for (int i = 1; i < stop; ++i) {
                example.pulse(clock);
            }
            example.set(clock, true);
            example.set(clock, high);
            turn = stop;
            QCOMPARE(seen(), expected(high));
            example.set(play, false);
            turn = 0;
            QCOMPARE(seen(), expected(high));
            example.set(play, true);
            QCOMPARE(seen(), expected(high));
            example.set(clock, false);
            example.set(clock, true);
            turn = 1;
            QCOMPARE(seen(), expected(true));
            example.set(clock, false);
            QCOMPARE(seen(), expected(false));
        }
    }

    // Any number of a note can be written in the second row. S0, its first bit here, is 1 when the note goes on
    auto *memory = dynamic_cast<TruthTable *>(example.all(ElementType::TruthTable).first());
    QVERIFY(memory != nullptr);
    const Values silent(7, 0);
    example.set(play, false);
    for (int code = 0; code < 16; ++code) {
        for (int output = 0; output < 4; ++output) {
            memory->key().setBit(256 * output + 1, (code >> (3 - output)) & 1);
        }
        Values sounds = silent;
        if ((code & 7) != 0) {
            sounds[(code & 7) - 1] = 1;
        }
        example.set(play, true);
        example.set(clock, true);
        QCOMPARE(Example::values(buzzers), sounds);
        QCOMPARE(Example::values(teeth), sounds);
        example.set(clock, false);
        QCOMPARE(Example::values(buzzers), (code >= 8) ? sounds : silent);
        example.set(play, false);
        QCOMPARE(Example::values(buzzers), silent);
    }
}

void TestExamples::testRockPaperScissors()
{
    Example example("rock-paper-scissors/rock-paper-scissors", 3); // The hands are stored one update after Round changes
    auto *clock = example.all(ElementType::Clock).first();
    QMap<QString, GraphicElement *> keys; // N is New game
    for (auto *button : example.all(ElementType::InputButton)) {
        keys.insert(button->trigger().toString(), button);
    }
    QCOMPARE(keys.keys().join(""), QString("NPRS"));
    // Your hand, your points, the result, the points of the circuit, and its hand
    const auto pictures = example.across(ElementType::Led);
    QCOMPARE(static_cast<int>(pictures.size()), 5);
    // In each of the first three rows there is one of yours and one of the circuit's. Then comes Round, and the counter
    const auto flipFlops = example.all(ElementType::DFlipFlop);
    QCOMPARE(static_cast<int>(flipFlops.size()), 9);

    // The number that chooses the picture: its first input is worth 1, the second one 2, and so on
    const auto number = [&](const int picture) {
        auto *led = pictures.at(picture);
        int sum = 0;
        for (int port = 0; port < led->inputSize(); ++port) {
            const int bit = Example::value(led, port);
            if (bit < 0) {
                return -1;
            }
            sum += bit << port;
        }
        return sum;
    };
    // The two hands, which are dashes before the first round, and the points of both sides
    const auto score = [&] {
        static const QMap<int, QString> hands{{0, "-"}, {1, "R"}, {2, "P"}, {4, "S"}};
        return QString("%1%2 %3:%4").arg(hands.value(number(0), "?"), hands.value(number(4), "?")).arg(number(1)).arg(number(3));
    };
    const auto result = [&] {
        static const QMap<int, QString> results{
            {4, "choose"}, {12, "tie"}, {13, "you"}, {14, "circuit"}, {9, "you, match"}, {10, "circuit, match"}};
        return results.value(number(2), QString::number(number(2)));
    };
    // The hand that the circuit has at this moment, from the wires that go to its flip-flops
    const auto choice = [&] {
        QString hand;
        for (int row = 0; row < 3; ++row) {
            if (Example::value(flipFlops.at(2 * row + 1)) != 0) {
                hand.append(QString("RPS").at(row));
            }
        }
        return hand;
    };

    const auto turn = [&](const int times) {
        for (int i = 0; i < times; ++i) {
            example.pulse(clock);
        }
    };
    const auto press = [&](const QString &key, const int turns) {
        example.set(keys.value(key), true);
        turn(turns);
        example.set(keys.value(key), false);
        turn(1);
    };
    // Its choice goes from rock to scissors and to paper. This waits until a press meets the given one
    const QMap<QString, QString> next{{"R", "S"}, {"S", "P"}, {"P", "R"}};
    const auto waitFor = [&](const QString &hand) {
        for (int i = 0; i < 3 && next.value(choice()) != hand; ++i) {
            turn(1);
        }
    };

    // Nothing happens before the first press
    QCOMPARE(score(), QString("-- 0:0"));
    QCOMPARE(result(), QString("choose"));
    turn(4);
    QCOMPARE(score(), QString("-- 0:0"));
    QCOMPARE(result(), QString("choose"));

    // The nine pairs. Holding the button longer changes nothing, and the point comes when it goes up
    const QMap<QString, QString> beats{{"R", "S"}, {"S", "P"}, {"P", "R"}};
    for (const QString &you : beats.keys()) {
        for (const QString &circuit : beats.keys()) {
            press("N", 1);
            QCOMPARE(score(), QString("-- 0:0"));
            QCOMPARE(result(), QString("choose"));
            waitFor(circuit);
            const bool tie = (you == circuit);
            const bool youWin = (beats.value(you) == circuit);
            const QString winner = tie ? "tie" : (youWin ? "you" : "circuit");
            example.set(keys.value(you), true);
            QCOMPARE(score(), QString("-- 0:0")); // The clock hasn't turned yet
            for (int i = 0; i < 5; ++i) {
                turn(1);
                QCOMPARE(score(), you + circuit + " 0:0");
                QCOMPARE(result(), winner);
            }
            example.set(keys.value(you), false);
            turn(3);
            QCOMPARE(score(), you + circuit + (tie ? " 0:0" : (youWin ? " 1:0" : " 0:1")));
            QCOMPARE(result(), winner);
        }
    }

    // The same press meets each of the three hands once, depending only on the moment
    for (const QString &you : beats.keys()) {
        QString met;
        for (int moment = 0; moment < 3; ++moment) {
            press("N", 1);
            waitFor("R");
            turn(moment);
            press(you, 1);
            met.append(score().at(1));
        }
        QCOMPARE(met, QString("RSP"));
    }

    // Each side wins a match. After its end only New game does something
    for (const bool youWin : {true, false}) {
        press("N", 1);
        for (int points = 1; points <= 5; ++points) {
            waitFor("R"); // A tie gives no point
            press("R", 1);
            QCOMPARE(result(), QString("tie"));
            waitFor(youWin ? "S" : "P");
            press("R", 1);
            QCOMPARE(score(), (youWin ? QString("RS %1:0") : QString("RP 0:%1")).arg(points));
            QCOMPARE(result(), QString(youWin ? "you" : "circuit") + (points == 5 ? ", match" : ""));
        }
        const QString end = score();
        for (const QString &key : beats.keys()) {
            press(key, 2);
            QCOMPARE(score(), end);
            QCOMPARE(result(), QString(youWin ? "you, match" : "circuit, match"));
        }
    }
    press("N", 1);
    QCOMPARE(score(), QString("-- 0:0"));
    QCOMPARE(result(), QString("choose"));

    // Two buttons at once: rock counts before paper, and paper before scissors
    for (const QString &both : {QString("RP"), QString("RS"), QString("PS")}) {
        press("N", 1);
        example.set(keys.value(both.at(1)), true);
        example.set(keys.value(both.at(0)), true);
        turn(2);
        QCOMPARE(score().at(0), both.at(0));
        example.set(keys.value(both.at(0)), false);
        turn(2);
        QCOMPARE(score().at(0), both.at(0)); // The other one is still down, and that is no new round
        QVERIFY(score().endsWith(" 0:0"));
        example.set(keys.value(both.at(1)), false);
        turn(2);
        QCOMPARE(score().at(0), both.at(0));
    }

    // New game in the middle of a round: the button that is still down gives no hand and no point
    waitFor("S");
    example.set(keys.value("R"), true);
    turn(1);
    QCOMPARE(result(), QString("you"));
    example.pulse(keys.value("N"));
    turn(2);
    QCOMPARE(score(), QString("-- 0:0"));
    example.set(keys.value("R"), false);
    turn(2);
    QCOMPARE(score(), QString("-- 0:0"));
    QCOMPARE(result(), QString("choose"));

    // The counter never has both flip-flops on. That is forced here with the presets, which are free inputs and act when
    // they are 0. One turn of the clock later it has one hand again
    const auto counter = flipFlops.last(2);
    for (auto *flipFlop : counter) {
        flipFlop->inputPort(2)->setDefaultStatus(Status::Inactive);
    }
    example.set(keys.value("N"), true); // The simulation only looks at them when an input changes
    for (auto *flipFlop : counter) {
        flipFlop->inputPort(2)->setDefaultStatus(Status::Active);
    }
    example.set(keys.value("N"), false);
    QCOMPARE(choice(), QString("PS"));
    turn(1);
    QCOMPARE(choice(), QString("P"));
    turn(1);
    QCOMPARE(choice(), QString("R"));
}

void TestExamples::testReactionTimer()
{
    Example example("reaction-timer/reaction-timer", 1); // Its flip-flops share one clock
    auto *clock = example.all(ElementType::Clock).first();
    const auto buttons = example.all(ElementType::InputButton); // The keys of the two players, and Start below them
    QCOMPARE(static_cast<int>(buttons.size()), 3);
    auto *first = buttons.at(0);
    auto *second = buttons.at(1);
    auto *start = buttons.at(2);

    // From the top: the sign, the lights of the two players, and the three digits. All of them are images,
    // and their inputs make the number of the image, the first one being its highest bit
    const auto pictures = example.all(ElementType::Led);
    QCOMPARE(static_cast<int>(pictures.size()), 6);
    const auto shown = [&](const int picture) {
        auto *led = pictures.at(picture);
        int number = 0;
        for (int port = 0; port < led->inputSize(); ++port) {
            number = 2 * number + Example::value(led, port);
        }
        return number;
    };

    // The sign shows if the round goes on, and if the light is on
    constexpr int ready = 0, end = 1, wait = 2, go = 3;
    constexpr int nothing = 0, early = 1, wins = 2;
    const auto seen = [&] { return Values{shown(0), shown(1), shown(2), 100 * shown(3) + 10 * shown(4) + shown(5)}; };

    // The number that decides how long the wait is. It never stops, and Start only clears its last bit
    int number = 0;
    const auto turn = [&] {
        example.pulse(clock);
        number = (number + 1) % 512;
    };
    const auto begin = [&] {
        example.pulse(start);
        number %= 256;
    };
    // Goes on until the light should turn on in the next turn. Counts the turns that show something else than the wait
    const auto waitForLight = [&] {
        int wrong = 0;
        while (number != 511) {
            turn();
            wrong += (seen() == Values{wait, nothing, nothing, 0}) ? 0 : 1;
        }
        return wrong;
    };

    // It opens ready to play, and the keys do nothing before Start
    QCOMPARE(seen(), (Values{ready, nothing, nothing, 0}));
    example.set(first, true);
    turn();
    turn();
    QCOMPARE(seen(), (Values{ready, nothing, nothing, 0}));

    // A key that is down when the round begins is too early, and the other player wins
    begin();
    QCOMPARE(seen(), (Values{wait, nothing, nothing, 0}));
    turn();
    QCOMPARE(seen(), (Values{ready, early, wins, 0}));

    // The keys do nothing after the end
    example.set(first, false);
    example.set(second, true);
    turn();
    turn();
    QCOMPARE(seen(), (Values{ready, early, wins, 0}));
    example.set(second, false);

    // Both can be too early in the same turn, and then nobody wins
    begin();
    turn();
    QCOMPARE(seen(), (Values{wait, nothing, nothing, 0}));
    example.set(first, true);
    example.set(second, true);
    turn();
    QCOMPARE(seen(), (Values{ready, early, early, 0}));
    example.set(first, false);
    example.set(second, false);

    // The time is the number of turns since the light. The count of the wait ends once more in the meantime, and changes nothing
    begin();
    QCOMPARE(waitForLight(), 0);
    turn();
    QCOMPARE(seen(), (Values{go, nothing, nothing, 0}));
    int wrong = 0;
    for (int time = 1; time <= 999; ++time) {
        turn();
        wrong += (seen() == Values{go, nothing, nothing, time}) ? 0 : 1;
    }
    QCOMPARE(wrong, 0);

    // It stops at 9.99, and nobody wins
    turn();
    QCOMPARE(seen(), (Values{end, nothing, nothing, 999}));
    example.set(first, true);
    turn();
    turn();
    QCOMPARE(seen(), (Values{end, nothing, nothing, 999}));
    example.set(first, false);

    // Start in the middle of a round begins another one
    begin();
    turn();
    begin();
    QCOMPARE(waitForLight(), 0);
    turn();
    for (int time = 1; time <= 9; ++time) {
        turn();
    }

    // The first one to press wins, and the time stops. One turn later is too late
    example.set(second, true);
    turn();
    QCOMPARE(seen(), (Values{end, nothing, wins, 9}));
    example.set(first, true);
    turn();
    turn();
    QCOMPARE(seen(), (Values{end, nothing, wins, 9}));
    example.set(first, false);
    example.set(second, false);
    turn();
    QCOMPARE(seen(), (Values{end, nothing, wins, 9}));

    // A key that goes down in the last turn of the wait is too early, and the light stays off
    begin();
    QCOMPARE(waitForLight(), 0);
    example.set(first, true);
    turn();
    QCOMPARE(seen(), (Values{ready, early, wins, 0}));
    example.set(first, false);
    turn();
    QCOMPARE(seen(), (Values{ready, early, wins, 0}));

    // What a player gets, for everything that the two of them can do
    Example result("reaction-timer/result", 1);
    auto *winsLight = result.all(ElementType::Led).at(0);
    auto *earlyLight = result.all(ElementType::Led).at(1);
    const auto inputs = result.all(ElementType::InputSwitch); // Pressed, Other and Light
    QCOMPARE(static_cast<int>(inputs.size()), 3);
    const QMap<int, Values> results{{0b000, {0, 0}},  // Nobody pressed
                                    {0b001, {0, 0}},
                                    {0b010, {1, 0}},  // The other one was too early
                                    {0b011, {0, 0}},  // The other one was first
                                    {0b100, {0, 1}},  // Too early
                                    {0b101, {1, 0}},  // First
                                    {0b110, {0, 1}},  // Both too early
                                    {0b111, {1, 0}}}; // Both in the same hundredth of a second: both win
    for (auto it = results.cbegin(); it != results.cend(); ++it) {
        result.set(inputs, it.key());
        QCOMPARE((Values{Example::value(winsLight), Example::value(earlyLight)}), it.value());
    }

    // The wait ends 257 to 512 turns after Start, once for each of the 256 numbers that the other eight bits can have
    Example counter("reaction-timer/wait", 1);
    auto *endLight = counter.all(ElementType::Led).first();
    auto *counterClock = counter.labeled("Clock");
    auto *counterStart = counter.labeled("¬Start"); // Active low
    const auto flipFlops = counter.all(ElementType::TFlipFlop); // Bits 1 to 256
    QCOMPARE(static_cast<int>(flipFlops.size()), 9);
    const auto count = [&] {
        int sum = 0;
        for (int bit = 0; bit < 9; ++bit) {
            sum += Example::output(flipFlops.at(bit), 0, 1) << bit;
        }
        return sum;
    };
    Values ends;
    wrong = 0;
    for (int i = 0; i < 512; ++i) {
        wrong += (count() == i) ? 0 : 1;
        if (Example::value(endLight) == 1) {
            ends.append(i);
        }
        if (i < 256) { // Start changes nothing here
            counter.set(counterStart, false);
            wrong += (count() == i) ? 0 : 1;
            counter.set(counterStart, true);
        }
        counter.pulse(counterClock);
    }
    QCOMPARE(wrong, 0);
    QCOMPARE(count(), 0);
    QCOMPARE(ends, (Values{511}));
    for (int i = 0; i < 300; ++i) {
        counter.pulse(counterClock);
    }
    counter.set(counterStart, false);
    counter.set(counterStart, true);
    QCOMPARE(count(), 300 - 256);
}

void TestExamples::testBambooCatch()
{
    // The chip that counts the time of the game: 32 turns of the clock are a second
    {
        Example day("bamboo-catch/day", 2);
        auto *clock = day.labeled("Clock");
        auto *notStart = day.all(ElementType::InputSwitch).first(); // It is 0 while the player presses Start
        const auto lights = day.all(ElementType::Led); // Run, and the place of the sun, with its lowest bit first
        QCOMPARE(static_cast<int>(lights.size()), 5);
        const auto sun = [&] {
            int place = 0;
            for (int bit = 0; bit < 4; ++bit) {
                place += (Example::value(lights.at(bit + 1)) == 1) ? 1 << bit : 0;
            }
            return place;
        };
        day.pulse(clock);
        QCOMPARE(Example::values(lights), (Values{0, 0, 0, 0, 0}));
        day.set(notStart, false);
        QCOMPARE(Example::value(lights.first()), 0);
        day.set(notStart, true);
        for (int turn = 0; turn < 32 * 32; ++turn) {
            QCOMPARE(Example::value(lights.first()), 1);
            QCOMPARE(sun(), turn / 64);
            day.pulse(clock);
        }
        QCOMPARE(Example::values(lights), (Values{0, 0, 0, 0, 0}));
        day.pulse(clock);
        QCOMPARE(Example::value(lights.first()), 0);
    }

    // The chip that counts the time of one shoot
    {
        Example timer("bamboo-catch/timer", 2);
        auto *clock = timer.labeled("Clock");
        const auto lights = timer.all(ElementType::Led); // 1, 2, 4, Turn, Last and Out
        QCOMPARE(static_cast<int>(lights.size()), 6);
        for (const bool afternoon : {false, true}) {
            timer.set("Fast", afternoon);
            const int turns = afternoon ? 48 : 64;
            for (int turn = 0; turn < turns; ++turn) {
                const int step = turn % 8;
                QCOMPARE(Example::values(lights), (Values{step & 1, (step >> 1) & 1, step >> 2, int(turn / 8 == 1), int(step == 7), int(turn >= 16)}));
                timer.pulse(clock);
            }
        }
        for (int turn = 0; turn < 20; ++turn) {
            timer.pulse(clock);
        }
        QCOMPARE(Example::value(lights.last()), 1);
        timer.set("Back", true);
        timer.pulse(clock);
        QCOMPARE(Example::values(lights), (Values{0, 0, 0, 0, 0, 0}));
    }

    // Two updates for each change: a key turns on a flip-flop at once, and the next one sees it later
    Example example("bamboo-catch/bamboo-catch", 2);
    auto *clock = example.all(ElementType::Clock).first();
    auto *buzzer = example.all(ElementType::Buzzer).first();
    auto keys = example.all(ElementType::InputButton); // The places from the top, 7 8 9, 4 5 6 and 1 2 3, and then Start
    QCOMPARE(static_cast<int>(keys.size()), 10);
    auto *start = keys.takeLast();
    auto places = example.all(ElementType::Led); // The sky, the nine places and the two digits
    QCOMPARE(static_cast<int>(places.size()), 12);
    auto *ones = places.takeLast();
    auto *tens = places.takeLast();
    places.removeFirst();
    const QString numbers = "789456123";
    for (int i = 0; i < 9; ++i) { // Each button is over its place
        QCOMPARE(keys.at(i)->trigger().toString(), QString(numbers.at(i)));
        QCOMPARE(keys.at(i)->pos(), places.at(i)->pos());
    }

    // What the garden shows: a hole is a point, B is a shoot of bamboo, and P is the panda that eats one
    const auto garden = [&] {
        QString picture;
        for (auto *place : std::as_const(places)) {
            const int row = Example::value(place, 0);
            const int column = Example::value(place, 1);
            const int shoot = Example::value(place, 2);
            const int panda = Example::value(place, 3);
            if (row < 0 || column < 0 || shoot < 0 || panda < 0 || (shoot == 1 && panda == 1)) {
                picture.append("?");
            } else if (row == 0 || column == 0) {
                picture.append(".");
            } else {
                picture.append(shoot == 1 ? "B" : panda == 1 ? "P" : ".");
            }
        }
        return picture;
    };
    const auto only = [](const int place, const char picture) { return QString(9, '.').replace(place, 1, QChar(picture)); };
    const QString empty(9, '.');
    const auto score = [&] {
        int number = 0;
        for (auto *digit : {tens, ones}) {
            int value = 0;
            for (int port = 0; port < 4; ++port) {
                value = 2 * value + Example::value(digit, port);
            }
            number = 10 * number + value;
        }
        return number;
    };
    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clock);
        }
    };
    const auto press = [&](const QList<GraphicElement *> &held, const int turns) {
        for (auto *button : held) {
            example.set(button, true);
        }
        pass(turns);
        for (auto *button : held) {
            example.set(button, false);
        }
    };
    // Waits for the next shoot, and gives its place, or -1 if there isn't exactly one
    const auto next = [&] {
        for (int turn = 0; turn < 20 && !garden().contains('B'); ++turn) {
            pass(1);
        }
        const auto place = static_cast<int>(garden().indexOf('B'));
        return (place >= 0 && garden() == only(place, 'B')) ? place : -1;
    };

    // Without a game there are no shoots, and the keys do nothing
    pass(20);
    press({keys.at(0)}, 2);
    pass(2);
    QCOMPARE(garden(), empty);
    QCOMPARE(score(), 0);

    // The first shoot comes out after half a second, and stays for a second and a half
    example.pulse(start);
    pass(15);
    QCOMPARE(garden(), empty);
    pass(1);
    int place = next();
    QVERIFY(place >= 0);
    pass(47);
    QCOMPARE(garden(), only(place, 'B'));
    pass(1);
    QCOMPARE(garden(), empty);
    QCOMPARE(score(), 0);

    // Each shoot that is picked is one point, and the next one is in another place
    for (int points = 1; points <= 11; ++points) {
        const int last = place;
        place = next();
        QVERIFY(place >= 0);
        QVERIFY(place != last);
        press({keys.at(place)}, 1);
        QCOMPARE(garden(), only(place, 'P'));
        QCOMPARE(Example::value(buzzer), 1);
        QCOMPARE(score(), points);
    }
    pass(8);
    QCOMPARE(garden(), empty);
    QCOMPARE(Example::value(buzzer), 0);

    // A very short click counts too, and one key gives only one point, however long it is down
    place = next();
    QVERIFY(place >= 0);
    press({keys.at(place)}, 0);
    pass(1);
    QCOMPARE(score(), 12);
    place = next();
    QVERIFY(place >= 0);
    press({keys.at(place)}, 100);
    QCOMPARE(score(), 13);

    // A wrong key, or two keys at once, send the shoot back without a point
    pass(2);
    example.pulse(start);
    QCOMPARE(score(), 0);
    place = next();
    QVERIFY(place >= 0);
    press({keys.at((place + 1) % 9)}, 1);
    QCOMPARE(garden(), empty);
    pass(1);
    place = next();
    QVERIFY(place >= 0);
    press({keys.at((place + 4) % 9), keys.at(place)}, 1);
    QCOMPARE(garden(), empty);
    QCOMPARE(score(), 0);

    // All the keys down do nothing, since they were down before the shoot came out
    pass(2);
    for (auto *key : std::as_const(keys)) {
        example.set(key, true);
    }
    pass(20);
    QCOMPARE(static_cast<int>(garden().count('B')), 1);
    QCOMPARE(score(), 0);
    for (auto *key : std::as_const(keys)) {
        example.set(key, false);
    }

    // Start begins again at any moment, also while the panda eats
    pass(2); // The chip sees in two turns that all the keys are up
    place = next();
    QVERIFY(place >= 0);
    press({keys.at(place)}, 1);
    QCOMPARE(score(), 1);
    example.pulse(start);
    QCOMPARE(garden(), empty);
    QCOMPARE(Example::value(buzzer), 0);
    QCOMPARE(score(), 0);
    pass(16);
    QCOMPARE(static_cast<int>(garden().count('B')), 1);
}

void TestExamples::testVendingMachine()
{
    Example example("vending-machine/vending-machine", 2); // The money goes around in a loop, so a change needs a second update
    auto *clock = example.labeled("Clock");
    auto *pace = example.labeled("Pace");

    // The keys, from left to right. As a number, each coin counts for its value
    const auto buttons = example.across(ElementType::InputButton);
    const QList<int> keys{4, 2, 1, 8, 16, 32, 64};
    constexpr int allCoins = 7;
    constexpr int moneyBack = 8;
    constexpr int snackA = 16;
    constexpr int snackB = 32;
    constexpr int snackC = 64;
    QStringList triggers;
    for (auto *button : buttons) {
        triggers.append(button->trigger().toString());
    }
    QCOMPARE(triggers, (QStringList{"4", "2", "1", "R", "A", "B", "C"}));
    const auto switches = example.across(ElementType::InputSwitch); // For each price its 4, its 2 and its 1
    QCOMPARE(switches.size(), 9);

    // The pictures, from top to bottom and from left to right
    const auto pictures = example.all(ElementType::Led);
    QCOMPARE(pictures.size(), 13);
    auto *machine = pictures.at(0);
    auto *display = pictures.at(1);
    const auto tags = pictures.mid(2, 3);
    const auto lamps = pictures.mid(5, 3);
    auto *slot = pictures.at(8);
    auto *coinTray = pictures.at(9);
    const auto trays = pictures.mid(10, 3);

    // The rules
    QList<int> prices{3, 5, 6};
    int held = 0; // The keys that are down
    int money = 0;
    bool giving = false; // Is it giving change?
    int coinsOut = 0;    // What is in the tray
    int snacksOut = 0;
    int coinsBefore = 0; // What was down at the last turn
    bool paceBefore = false;
    int paidIn = 0;
    int spent = 0;
    int givenBack = 0;

    const auto newCoins = [&] {
        const bool open = !giving && (money < 8);
        return open ? (held & allCoins & ~coinsBefore) : 0;
    };
    const auto canSell = [&] { return !giving && ((held & moneyBack) == 0) && (newCoins() == 0); };
    const auto sold = [&] {
        for (int i = 0; i < 3; ++i) {
            if (canSell() && ((held & (snackA << i)) != 0) && (money >= prices.at(i))) {
                return i; // With two keys, the first snack wins
            }
        }
        return -1;
    };
    const auto expected = [&] {
        Values result{money, int(giving), int(!giving && (money < 8)), (newCoins() > 0) ? 0 : coinsOut};
        const int first = sold();
        for (int i = 0; i < 3; ++i) {
            const bool light = canSell() && (money >= prices.at(i)) && ((first < 0) || (i <= first));
            result += Values{prices.at(i), int(light), (snacksOut >> i) & 1};
        }
        return result;
    };
    const auto seen = [&] {
        const auto number = [](GraphicElement *picture, const QList<int> &worth) {
            int sum = 0;
            for (int port = 0; port < static_cast<int>(worth.size()); ++port) {
                sum += worth.at(port) * Example::value(picture, port);
            }
            return sum;
        };
        Values result{number(display, {8, 4, 2, 1}), Example::value(machine), Example::value(slot), number(coinTray, {1, 2, 4, 8})};
        for (int i = 0; i < 3; ++i) {
            result += Values{number(tags.at(i), {1, 2, 4}), Example::value(lamps.at(i)), Example::value(trays.at(i))};
        }
        return result;
    };
    int broken = 0; // How many times the machine didn't agree with the rules
    const auto compare = [&] {
        if (seen() != expected()) {
            ++broken;
        }
    };

    // Presses these keys, and lets the others go
    const auto hold = [&](const int number) {
        for (int i = 0; i < static_cast<int>(keys.size()); ++i) {
            if (((held ^ number) & keys.at(i)) != 0) {
                example.set(buttons.at(i), (number & keys.at(i)) != 0);
            }
        }
        held = number;
        compare();
    };
    // A turn of the fast clock. When the slow one goes up, the machine may give a coin
    const auto turn = [&](const bool paceNow = false) {
        if (paceNow != paceBefore) {
            example.set(pace, paceNow);
        }
        example.set(clock, true);
        const int coins = newCoins();
        const int snack = sold();
        const int moneyBefore = money;
        const bool wasGiving = giving;
        if (coins > 0) {
            money += coins;
            paidIn += coins;
            coinsOut = 0;
            snacksOut = 0;
        }
        if (snack >= 0) {
            money -= prices.at(snack);
            spent += prices.at(snack);
            snacksOut |= 1 << snack;
        }
        if (wasGiving && paceNow && !paceBefore && (money > 0)) {
            const int coin = (money >= 4) ? 4 : ((money >= 2) ? 2 : 1);
            money -= coin;
            givenBack += coin;
            coinsOut += coin;
        }
        giving = (moneyBefore > 0) && (wasGiving || ((held & moneyBack) != 0) || (snack >= 0));
        coinsBefore = held & allCoins;
        paceBefore = paceNow;
        compare();
        example.set(clock, false);
        compare();
    };
    const auto press = [&](const int number) {
        hold(number);
        turn();
        hold(0);
        turn();
    };
    // Lets the machine give all the change, and returns the number of coins
    const auto finish = [&] {
        int coins = 0;
        while (giving && (coins < 8)) {
            const int before = givenBack;
            turn(true);
            turn(false);
            coins += (givenBack > before) ? 1 : 0;
        }
        return coins;
    };

    // It opens with no money and empty trays. Without money, nothing happens
    QCOMPARE(seen(), (Values{0, 0, 1, 0, 3, 0, 0, 5, 0, 0, 6, 0, 0}));
    turn(true);
    turn(false);
    press(snackA | snackB | snackC);
    press(moneyBack);
    QCOMPARE(seen(), (Values{0, 0, 1, 0, 3, 0, 0, 5, 0, 0, 6, 0, 0}));

    // Each snack, with its change
    for (int i = 0; i < 3; ++i) {
        press(allCoins); // Three coins at once are 7
        QCOMPARE(money, 7);
        press(snackA << i);
        QCOMPARE(finish(), 1); // One coin is enough: 7 is 3 + 4, 5 + 2 and 6 + 1
        QCOMPARE(coinsOut, 7 - prices.at(i));
        QCOMPARE(seen(), expected());
        QCOMPARE(broken, 0);
    }

    // One coin after the other. A snack that costs more gives nothing, and the exact price gives no change
    press(2);
    press(snackA);
    QCOMPARE(money, 2);
    press(1);
    press(snackB | snackC);
    QCOMPARE(money, 3);
    press(snackA);
    QCOMPARE(money, 0);
    QCOMPARE(giving, false);
    QCOMPARE(coinsOut, 0);
    QCOMPARE(seen(), expected());

    // With 8, the slot is closed. A coin that is held there doesn't count later either
    press(4);
    press(4);
    press(4);
    QCOMPARE(money, 8);
    hold(1);
    turn();
    hold(1 | moneyBack);
    turn();
    hold(1);
    QCOMPARE(finish(), 2);
    turn();
    hold(0);
    turn();
    QCOMPARE(money, 0);
    QCOMPARE(coinsOut, 8);
    QCOMPARE(seen(), expected());

    // The most that fits is 14. While it gives change, no key does anything
    press(allCoins);
    press(allCoins);
    QCOMPARE(money, 14);
    press(snackA);
    turn(true);
    turn(false);
    press(allCoins | moneyBack | snackA | snackB | snackC);
    QCOMPARE(money, 7);
    QCOMPARE(finish(), 3);
    QCOMPARE(coinsOut, 11);
    QCOMPARE(seen(), expected());

    // Three snacks at once: only the first one is sold
    press(allCoins);
    press(snackA | snackB | snackC);
    QCOMPARE(snacksOut, 1);
    QCOMPARE(finish(), 1);
    QCOMPARE(coinsOut, 4);

    // A coin that is held for a long time is one coin. A coin and a snack at once: first the coin, and then the snack
    hold(2);
    for (int i = 0; i < 4; ++i) {
        turn();
    }
    QCOMPARE(money, 2);
    hold(2 | 4 | snackB);
    turn();
    QCOMPARE(money, 6);
    turn();
    QCOMPARE(money, 1);
    QCOMPARE(snacksOut, 2);
    hold(0);
    QCOMPARE(finish(), 1);

    // Every price, with 5 in the machine
    for (int price = 0; price < 8; ++price) {
        example.set(switches.mid(6, 3), price);
        prices[2] = price;
        compare();
        press(4 | 1);
        press(snackC);
        QCOMPARE((snacksOut >> 2) & 1, int(price <= 5));
        if (price > 5) {
            press(moneyBack);
        }
        finish();
        QCOMPARE(money, 0);
        QCOMPARE(coinsOut, (price <= 5) ? 5 - price : 5);
        QCOMPARE(seen(), expected());
    }

    QCOMPARE(broken, 0);
    QCOMPARE(paidIn, spent + givenBack); // Money is never lost, and never appears
}

void TestExamples::testSortingMachine()
{
    Example example("sorting-machine/sorting-machine", 2);
    const auto clocks = example.all(ElementType::Clock);
    const auto buttons = example.all(ElementType::InputButton);
    QCOMPARE(clocks.size(), 2);
    QCOMPARE(buttons.size(), 1);
    auto *sortClock = clocks.first();
    auto *mixClock = clocks.last();
    auto *mixButton = buttons.first();
    QCOMPARE(sortClock->label(), QString("Sort clock"));
    QCOMPARE(mixClock->label(), QString("Mix clock"));
    QCOMPARE(mixButton->trigger().toString(), QString("M"));

    QList<GraphicElement *> bars; // From left to right
    GraphicElement *panda = nullptr;
    GraphicElement *shelf = nullptr;
    for (auto *led : example.across(ElementType::Led)) {
        if (led->inputSize() == 3) {
            bars.append(led);
        } else if (led->inputSize() == 2) {
            panda = led;
        } else {
            shelf = led;
        }
    }
    QCOMPARE(bars.size(), 8);
    QVERIFY(panda != nullptr);
    QVERIFY(shelf != nullptr);

    // The rules. At each turn the pairs 1-2, 3-4, 5-6 and 7-8 work, or else 2-3, 4-5 and 6-7. While the bars are mixed, a pair
    // always changes places, except for 2-3, which does so only while the slow clock is 1
    Values row{7, 6, 5, 4, 3, 2, 1, 0};
    int firstOfPair = 0;
    bool mixing = false;
    bool slow = false;
    bool fast = false;
    const auto turn = [&] {
        for (int i = firstOfPair; i < 7; i += 2) {
            const bool always = mixing && (i != 1 || slow);
            if (always || row.at(i) > row.at(i + 1)) {
                row.swapItemsAt(i, i + 1);
            }
        }
        firstOfPair = 1 - firstOfPair;
    };
    const auto inOrder = [&] { return std::is_sorted(row.cbegin(), row.cend()); };

    // The bars, the arrows on the shelf, and the inputs of the panda: something is wrong, and the bars are mixed
    const auto expected = [&] {
        Values result = row;
        result << firstOfPair << int(mixing || !inOrder()) << int(mixing);
        return result;
    };
    const auto seen = [&] {
        Values result;
        for (auto *bar : std::as_const(bars)) {
            result << 4 * Example::value(bar, 0) + 2 * Example::value(bar, 1) + Example::value(bar, 2);
        }
        result << Example::value(shelf) << Example::value(panda, 0) << Example::value(panda, 1);
        return result;
    };
    int broken = 0; // How many times the lights didn't agree with the rules
    const auto set = [&](GraphicElement *input, const bool value) {
        const bool before = mixing ? fast : slow;
        const bool mixingNow = input == mixButton ? value : mixing;
        const bool slowNow = input == sortClock ? value : slow;
        const bool fastNow = input == mixClock ? value : fast;
        if (!before && (mixingNow ? fastNow : slowNow)) {
            turn(); // The memory takes what was there before the change
        }
        mixing = mixingNow;
        slow = slowNow;
        fast = fastNow;
        example.set(input, value);
        if (seen() != expected()) {
            ++broken;
        }
    };
    const auto pulse = [&](GraphicElement *clock) {
        set(clock, true);
        set(clock, false);
    };
    constexpr int mostTurns = 8;

    // It opens with the opposite order, which needs all the turns, and then it stays in order
    QCOMPARE(seen(), (Values{7, 6, 5, 4, 3, 2, 1, 0, 0, 1, 0}));
    pulse(sortClock);
    QCOMPARE(seen(), (Values{6, 7, 4, 5, 2, 3, 0, 1, 1, 1, 0}));
    for (int i = 2; i < mostTurns; ++i) {
        pulse(sortClock);
    }
    QCOMPARE(Example::value(panda), 1);
    pulse(sortClock);
    QCOMPARE(seen(), (Values{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0}));
    pulse(sortClock);
    QCOMPARE(seen(), (Values{0, 1, 2, 3, 4, 5, 6, 7, 1, 0, 0}));
    QCOMPARE(broken, 0);

    // Mix for some turns, with the slow clock going up or down in the middle. The second time, Mix comes back after two turns
    QList<Values> mixed;
    for (const int turns : {7, 10, 12}) {
        set(mixButton, true);
        QCOMPARE(Example::value(panda, 1), 1);
        for (int i = 0; i < turns; ++i) {
            if (i == turns / 2) {
                set(sortClock, !slow);
            }
            pulse(mixClock);
        }
        set(mixButton, false);
        if (slow) {
            set(sortClock, false);
        }
        QVERIFY(!inOrder());
        QVERIFY(!mixed.contains(row));
        mixed.append(row);
        int used = 0;
        while (!inOrder() && used < (turns == 10 ? 2 : mostTurns)) {
            pulse(sortClock);
            ++used;
        }
        if (turns != 10) {
            QCOMPARE(seen().first(8), (Values{0, 1, 2, 3, 4, 5, 6, 7}));
            QCOMPARE(Example::value(panda), 0);
        }
        QCOMPARE(broken, 0);
    }
}

void TestExamples::testSafe()
{
    Example example("safe/safe", 3);
    auto *fast = example.labeled("50 Hz");
    auto *slow = example.labeled("3 Hz");
    const auto keys = example.all(ElementType::InputButton); // 1 to 4, and C
    QCOMPARE(keys.size(), 5);
    for (int i = 0; i < 5; ++i) {
        QCOMPARE(keys.at(i)->trigger().toString(), QString("1234C").mid(i, 1));
    }
    const auto leds = example.across(ElementType::Led); // The room, the three lights, and the screen
    QCOMPARE(leds.size(), 3);
    auto *room = leds.at(0);
    auto *lights = leds.at(1);
    auto *screen = leds.at(2);
    QCOMPARE(room->inputSize(), 4);
    auto *buzzer = example.all(ElementType::Buzzer).first();

    // How far the door is open (0 to 3), the alarm light, the mistakes, and how many digits were typed
    const auto seen = [&] {
        const auto ones = [](GraphicElement *led) {
            return Example::value(led, 0) + Example::value(led, 1) + Example::value(led, 2);
        };
        int typed = 0;
        for (int i = 0; i < 3; ++i) {
            if (Example::value(screen, i) == 1) {
                typed = i + 1;
            }
        }
        return Values{ones(room), Example::value(room, 3), ones(lights), typed};
    };
    // The fast clock goes down first, so that a key that changed just before is seen when it goes up
    const auto turn = [&] {
        example.set(fast, false);
        example.set(fast, true);
    };
    const auto hold = [&](const int key, const bool down) {
        dynamic_cast<GraphicElementInput &>(*keys.at(key - 1)).setOn(down);
    };
    const auto type = [&](const Values &digits) {
        for (const int digit : digits) {
            hold(digit, true);
            turn();
            hold(digit, false);
            turn();
        }
    };
    const auto close = [&] { example.pulse(keys.last()); };

    // It opens locked and silent. The answer comes after the fourth digit, and the door moves with the slow clock
    QCOMPARE(seen(), (Values{0, 0, 0, 0}));
    type({1, 1, 1});
    QCOMPARE(seen(), (Values{0, 0, 0, 3}));
    type({1});
    QCOMPARE(seen(), (Values{1, 0, 0, 0}));
    example.pulse(slow);
    example.pulse(slow);
    QCOMPARE(seen(), (Values{3, 0, 0, 0}));

    // A new code. The old one doesn't open the safe any more, and nothing tells which digit was wrong
    type({4, 3, 2});
    QCOMPARE(seen(), (Values{3, 0, 0, 3}));
    type({1});
    QCOMPARE(seen(), (Values{3, 0, 0, 0}));
    close();
    QCOMPARE(seen(), (Values{2, 0, 0, 0}));
    example.pulse(slow);
    example.pulse(slow);
    QCOMPARE(seen(), (Values{0, 0, 0, 0}));
    type({1, 1, 1});
    QCOMPARE(seen(), (Values{0, 0, 0, 3}));
    type({1});
    QCOMPARE(seen(), (Values{0, 0, 1, 0}));
    type({4, 3, 2});
    QCOMPARE(seen(), (Values{0, 0, 1, 3}));
    type({2});
    QCOMPARE(seen(), (Values{0, 0, 2, 0}));

    // C forgets what was typed, but not the mistakes. The right code forgets them
    type({1, 1});
    QCOMPARE(seen(), (Values{0, 0, 2, 2}));
    close();
    QCOMPARE(seen(), (Values{0, 0, 2, 0}));
    type({4, 3, 2, 1});
    QCOMPARE(seen(), (Values{1, 0, 0, 0}));

    // A key that is held is one digit, and another key does nothing meanwhile
    hold(2, true);
    for (int i = 0; i < 4; ++i) {
        turn();
    }
    hold(3, true);
    turn();
    hold(2, false);
    turn();
    hold(3, false);
    turn();
    QCOMPARE(seen(), (Values{1, 0, 0, 1}));
    // If two go down together, the higher one counts
    hold(2, true);
    hold(4, true);
    turn();
    hold(2, false);
    hold(4, false);
    turn();
    QCOMPARE(seen(), (Values{1, 0, 0, 2}));

    // Closed in the middle of a new code: it begins with the new 2 4, and ends with the 2 1 from before.
    // Three mistakes, with the first, the second and the third digit
    close();
    type({1, 4, 2, 1});
    QCOMPARE(seen(), (Values{0, 0, 1, 0}));
    type({2, 3, 2, 1});
    QCOMPARE(seen(), (Values{0, 0, 2, 0}));
    type({2, 4, 1, 1});
    QCOMPARE(seen(), (Values{0, 0, 3, 0}));

    // The alarm lasts for 15 turns of the slow clock. Not even the right code opens the safe
    for (int i = 1; i < 15; ++i) {
        example.pulse(slow);
        QCOMPARE(seen(), (Values{0, i % 2, 3, 0}));
        QCOMPARE(Example::value(buzzer), i % 2);
        if (i == 7) {
            type({2, 4, 2, 1});
            QCOMPARE(seen(), (Values{0, 1, 3, 0}));
        }
    }
    example.pulse(slow);
    QCOMPARE(seen(), (Values{0, 0, 0, 0}));
    QCOMPARE(Example::value(buzzer), 0);
    type({2, 4, 2, 1});
    QCOMPARE(seen(), (Values{1, 0, 0, 0}));
}

void TestExamples::testWashingMachine()
{
    // The end of a program and a new Start need more than one update, because a Preset acts after the clock
    Example example("washing-machine/washing-machine", 3);
    auto *clock = example.all(ElementType::Clock).at(0);
    auto *turns = example.all(ElementType::Clock).at(1);
    auto *quick = example.all(ElementType::InputSwitch).first();
    auto *doorButton = example.across(ElementType::InputButton).at(0);
    auto *start = example.across(ElementType::InputButton).at(1);
    auto *beep = example.all(ElementType::Buzzer).first();

    // The lights of the steps have names, and the pictures don't
    QList<GraphicElement *> steps;
    QList<GraphicElement *> bigPictures;
    for (auto *led : example.across(ElementType::Led)) {
        if (!led->label().isEmpty()) {
            steps.append(led);
        } else if (led->inputSize() == 4) {
            bigPictures.append(led);
        }
    }
    QList<GraphicElement *> pictures;
    for (auto *led : example.all(ElementType::Led)) {
        if (led->label().isEmpty() && led->inputSize() == 1) {
            pictures.append(led);
        }
    }
    QCOMPARE(steps.size(), 5);
    QCOMPARE(bigPictures.size(), 2);
    QCOMPARE(pictures.size(), 4);
    auto *drum = bigPictures.at(0); // Its inputs are Fast, Motor, and the place of the drum
    auto *water = bigPictures.at(1);
    auto *valve = pictures.at(0);
    auto *isFree = pictures.at(1);
    auto *door = pictures.at(2);
    auto *pump = pictures.at(3);

    constexpr int fill = 0;
    constexpr int wash = 1;
    constexpr int drain = 2;
    constexpr int spin = 3;
    constexpr int ready = 5; // After End no step is on

    const auto level = [&] {
        int marks = 0;
        for (int port = 0; port < 4; ++port) {
            marks += Example::value(water, port);
        }
        return marks;
    };
    const auto place = [&] { return Example::value(drum, 2) + 2 * Example::value(drum, 3); };
    const auto seen = [&] {
        return Example::values(steps) + Example::values({valve, pump, isFree, door, beep}) + Values{Example::value(drum, 1), Example::value(drum, 0), level()};
    };
    // The rules: what works depends only on the step
    const auto expected = [&](const int step, const int marks, const bool isBeeping = false, const bool isOpen = false) {
        Values values;
        for (int light = 0; light < ready; ++light) {
            values.append(int(light == step));
        }
        const bool isWashing = (step == wash);
        const bool isSpinning = (step == spin);
        return values + Values{int(step == fill), int(step == drain || isSpinning), int(step == ready), int(isOpen), int(isBeeping),
                               int(isWashing || isSpinning), int(isSpinning), marks};
    };

    // It opens ready, and nothing happens without Start
    QCOMPARE(seen(), expected(ready, 0));
    example.pulse(clock);
    example.pulse(turns);
    QCOMPARE(seen(), expected(ready, 0));

    // With the door open, Start does nothing
    example.pulse(doorButton);
    QCOMPARE(seen(), expected(ready, 0, false, true));
    example.pulse(start);
    QCOMPARE(seen(), expected(ready, 0, false, true));
    example.pulse(doorButton);
    QCOMPARE(seen(), expected(ready, 0));

    // A whole program of each kind. The first one changes to Quick in the sixth second of Spin, which still ends after 8 seconds
    example.pulse(start);
    int marks = 0;
    int drumPlace = 0;
    for (const bool isQuick : {false, true}) {
        const QList<int> times = isQuick ? QList<int>{4, 4, 4, 4, 2} : QList<int>{4, 8, 4, 8, 2};
        for (int step = fill; step < ready; ++step) {
            for (int second = 1; second <= times.at(step); ++second) {
                QCOMPARE(seen(), expected(step, marks));

                if (second == 2) {
                    // The door is locked, and the drum turns only when the motor works
                    example.pulse(doorButton);
                    example.pulse(turns);
                    drumPlace = (drumPlace + ((step == wash || step == spin) ? 1 : 0)) % 4;
                    QCOMPARE(place(), drumPlace);
                    // Start does nothing in the middle. In the last program it is held until the end
                    example.set(start, true);
                    if (!isQuick || step < spin) {
                        example.set(start, false);
                    }
                    QCOMPARE(seen(), expected(step, marks));
                }
                if (!isQuick && step == spin && second == 6) {
                    example.set(quick, true);
                    QCOMPARE(seen(), expected(step, marks));
                }

                // The next second begins, and there is a beep if it is the last one of its step
                example.set(clock, true);
                if (step == fill) {
                    ++marks;
                } else if (step == drain) {
                    --marks;
                }
                const bool isOver = (second == times.at(step));
                const int next = isOver ? step + 1 : step;
                if (next < ready) {
                    QCOMPARE(seen(), expected(next, marks, !isOver && second + 1 == times.at(step)));
                }
                example.set(clock, false);
            }
        }
        if (!isQuick) {
            QCOMPARE(seen(), expected(ready, 0));
            example.pulse(start);
        }
    }
    // Start was held, so another program begins at once, with all its time
    for (int second = 1; second <= 4; ++second) {
        QCOMPARE(seen(), expected(fill, second - 1));
        example.pulse(clock);
    }
    QCOMPARE(seen(), expected(wash, 4));

    // The timer alone: each output is on in the last second of its time
    Example timer("washing-machine/timer", 2);
    auto *timerClock = timer.labeled("Clock");
    auto *next = timer.labeled("Next");
    auto *isReady = timer.labeled("Ready");
    const QList<GraphicElement *> times{timer.labeled("2 s"), timer.labeled("4 s"), timer.labeled("8 s")};
    const auto inSecond = [](const int second) { return Values{int(second % 2 == 0), int(second % 4 == 0), int(second % 8 == 0)}; };
    for (int second = 1; second <= 18; ++second) {
        QCOMPARE(Example::values(times), inSecond(second));
        timer.pulse(timerClock);
    }
    for (auto *input : {next, isReady}) { // Both send it back to the first second
        timer.set(input, true);
        timer.pulse(timerClock);
        QCOMPARE(Example::values(times), inSecond(1));
        timer.set(input, false);
        for (int second = 2; second <= 4; ++second) {
            timer.pulse(timerClock);
            QCOMPARE(Example::values(times), inSecond(second));
        }
    }

    // The water alone: it stops when the drum is full and when it is empty, and stays when nothing works
    Example machine("washing-machine/drum", 2);
    auto *machineClock = machine.labeled("Clock");
    auto *machineValve = machine.labeled("Valve");
    auto *machinePump = machine.labeled("Pump");
    const QList<GraphicElement *> lights{machine.labeled("Water 1"), machine.labeled("Water 2"), machine.labeled("Water 3"), machine.labeled("Water 4")};
    const auto lightsOn = [&] { return static_cast<int>(Example::values(lights).count(1)); };
    machine.set(machineValve, true);
    for (int second = 1; second <= 6; ++second) {
        machine.pulse(machineClock);
        QCOMPARE(lightsOn(), qMin(second, 4));
    }
    machine.set(machineValve, false);
    machine.pulse(machineClock);
    QCOMPARE(lightsOn(), 4);
    machine.set(machinePump, true);
    for (int second = 1; second <= 6; ++second) {
        machine.pulse(machineClock);
        QCOMPARE(lightsOn(), qMax(4 - second, 0));
    }
}

void TestExamples::testStopwatch()
{
    Example example("stopwatch/stopwatch", 3); // A button changes Run, then Started, and then the digits
    auto *clock = example.all(ElementType::Clock).first();
    const auto buttons = example.all(ElementType::InputButton); // From the top: Start/Stop, Reset and Lap
    QCOMPARE(static_cast<int>(buttons.size()), 3);
    auto *startStop = buttons.at(0);
    auto *reset = buttons.at(1);
    auto *lap = buttons.at(2);

    // The digits are images, and their inputs make the number of the image, the first one being its lowest bit.
    // From the top there are four rows of them: the time, and the last three laps
    GraphicElement *running = nullptr;
    QList<GraphicElement *> digits;
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() == 4) {
            digits.append(led);
        } else {
            running = led;
        }
    }
    QVERIFY(running != nullptr);
    QCOMPARE(static_cast<int>(digits.size()), 16);

    // A row as one number: 1234 is 1:23.4, and an empty lap has the number 15 in all its digits, which is the picture of a dash
    constexpr int none = 15 * 1111;
    const auto shown = [&](const int row) {
        int number = 0;
        for (int i = 4 * row; i < 4 * row + 4; ++i) {
            int digit = 0;
            for (int port = 3; port >= 0; --port) {
                digit = 2 * digit + Example::value(digits.at(i), port);
            }
            number = 10 * number + digit;
        }
        return number;
    };
    const auto seen = [&] { return Values{Example::value(running), shown(0), shown(1), shown(2), shown(3)}; };
    const auto turn = [&](const int times) {
        for (int i = 0; i < times; ++i) {
            example.pulse(clock);
        }
    };

    // It opens at zero, stopped, and without laps. Lap and Reset do nothing before the first Start
    QCOMPARE(seen(), (Values{0, 0, none, none, none}));
    example.pulse(lap);
    example.pulse(reset);
    turn(2);
    QCOMPARE(seen(), (Values{0, 0, none, none, none}));

    // One press is one action, however long the button is held
    example.set(startStop, true);
    turn(3);
    QCOMPARE(seen(), (Values{1, 3, none, none, none}));
    example.set(startStop, false);
    QCOMPARE(seen(), (Values{1, 3, none, none, none}));
    example.set(lap, true);
    turn(2);
    QCOMPARE(seen(), (Values{1, 5, 3, none, none}));
    example.set(lap, false);

    // While it runs, Reset does nothing
    example.set(reset, true);
    turn(4);
    example.set(reset, false);
    QCOMPARE(seen(), (Values{1, 9, 3, none, none}));

    // A lap in the same update as the clock keeps the time from before, also when more than one digit changes
    dynamic_cast<GraphicElementInput &>(*lap).setOn(true); // Without an update
    example.set(clock, true);
    QCOMPARE(seen(), (Values{1, 10, 9, 3, none}));
    example.set(clock, false);
    example.set(lap, false);
    QCOMPARE(seen(), (Values{1, 10, 9, 3, none}));

    // The fourth lap moves the first one out
    example.pulse(lap);
    turn(1);
    example.pulse(lap);
    QCOMPARE(seen(), (Values{1, 11, 11, 10, 9}));

    // Stopped, the time stays, and Lap can still copy it. Then it goes on from the same time
    example.pulse(startStop);
    turn(3);
    example.pulse(lap);
    QCOMPARE(seen(), (Values{0, 11, 11, 11, 10}));
    example.pulse(startStop);
    turn(2);
    QCOMPARE(seen(), (Values{1, 13, 11, 11, 10}));

    // Reset clears everything when it is stopped, also if it is held since before the Stop
    example.set(reset, true);
    QCOMPARE(seen(), (Values{1, 13, 11, 11, 10}));
    example.pulse(startStop);
    QCOMPARE(seen(), (Values{0, 0, none, none, none}));
    example.pulse(lap); // There is nothing to keep
    example.set(reset, false);
    turn(2);
    QCOMPARE(seen(), (Values{0, 0, none, none, none}));

    // Two buttons in the same update
    dynamic_cast<GraphicElementInput &>(*startStop).setOn(true);
    example.set(reset, true);
    turn(1);
    QCOMPARE(seen(), (Values{1, 1, none, none, none}));
    example.set(startStop, false);
    example.set(reset, false);
    dynamic_cast<GraphicElementInput &>(*startStop).setOn(true);
    example.set(lap, true);
    turn(1);
    QCOMPARE(seen(), (Values{0, 1, 1, none, none}));

    // A digit counts only when Turn and Count are 1, and Next is 1 at its last number, for the next digit
    for (const int last : {9, 5}) {
        Example digit((last == 9) ? "stopwatch/digit" : "stopwatch/six", 1); // Its flip-flops share one clock
        auto *digitClock = digit.labeled("Clock");
        auto *digitTurn = digit.labeled("Turn");
        auto *digitCount = digit.labeled("Count");
        auto *digitReset = digit.labeled("¬Reset"); // Active low
        GraphicElement *next = nullptr;
        QMap<int, GraphicElement *> lights; // By what they are worth
        for (auto *led : digit.all(ElementType::Led)) {
            if (led->label() == "Next") {
                next = led;
            } else {
                lights.insert(led->label().toInt(), led);
            }
        }
        QVERIFY(next != nullptr);
        QCOMPARE(static_cast<int>(lights.size()), (last == 9) ? 4 : 3);
        const auto number = [&] {
            int sum = 0;
            for (auto it = lights.cbegin(); it != lights.cend(); ++it) {
                sum += it.key() * Example::value(it.value());
            }
            return sum;
        };

        digit.set(digitReset, true);
        for (int i = 0; i <= last; ++i) {
            digit.set(digitTurn, false);
            digit.set(digitCount, true);
            digit.pulse(digitClock);
            QCOMPARE((Values{number(), Example::value(next)}), (Values{i, 0}));
            digit.set(digitTurn, true);
            digit.set(digitCount, false);
            digit.pulse(digitClock);
            QCOMPARE((Values{number(), Example::value(next)}), (Values{i, (i == last) ? 1 : 0}));
            digit.set(digitCount, true);
            digit.pulse(digitClock);
            QCOMPARE(number(), (i == last) ? 0 : i + 1);
        }
        digit.pulse(digitClock);
        digit.set(digitReset, false);
        QCOMPARE(number(), 0);
    }

    // The digits together, past the first minute. The end at 9:59.9 needs ten times as many turns, and is not tested here
    Example counter("stopwatch/time", 1); // Its flip-flops share one clock
    auto *counterClock = counter.labeled("Clock");
    const QStringList places{"M", "D", "S", "T"}; // Minutes, tens of seconds, seconds and tenths
    QList<GraphicElement *> outputs; // From the highest bit of the minutes to the lowest one of the tenths
    for (const auto &place : places) {
        for (const int worth : {8, 4, 2, 1}) {
            const QString label = place + QString::number(worth);
            for (auto *led : counter.all(ElementType::Led)) {
                if (led->label() == label) {
                    outputs.append(led);
                }
            }
        }
    }
    QCOMPARE(static_cast<int>(outputs.size()), 16);
    counter.set("¬Reset", true); // Active low
    counter.set("Count", true);
    int wrong = 0;
    constexpr int turns = 605;
    for (int i = 0; i <= turns; ++i) {
        const Values expected = bits(i / 600, 4) + bits(i / 100 % 6, 4) + bits(i / 10 % 10, 4) + bits(i % 10, 4);
        wrong += (Example::values(outputs) == expected) ? 0 : 1;
        counter.pulse(counterClock);
    }
    QCOMPARE(wrong, 0);
    const Values stopped = bits(1, 4) + bits(0, 4) + bits(0, 4) + bits(6, 4); // 1:00.6
    counter.set("Count", false);
    counter.pulse(counterClock);
    QCOMPARE(Example::values(outputs), stopped);
    counter.set("¬Reset", false);
    QCOMPARE(Example::values(outputs), bits(0, 16));
}

void TestExamples::testMicrowave()
{
    // The chip for one digit: it takes the digit at its right, or counts down
    {
        Example digit("microwave/digit", 2);
        auto *clock = digit.labeled("Clock");
        auto *type = digit.labeled("Type");
        auto *down = digit.labeled("Down");
        auto *toFive = digit.labeled("To 5");
        const QList<GraphicElement *> right{digit.labeled("R8"), digit.labeled("R4"), digit.labeled("R2"), digit.labeled("R1")};
        const auto lights = digit.all(ElementType::Led); // Not 0, Borrow, and then the bits with the lowest one first
        QCOMPARE(static_cast<int>(lights.size()), 6);
        const auto shows = [&](const int number, const int borrow) {
            return Example::values(lights) == Values{int(number > 0), borrow, number & 1, (number >> 1) & 1, (number >> 2) & 1, number >> 3};
        };
        QVERIFY(shows(0, 0));
        digit.set("R not 0", true);
        QCOMPARE(Example::value(lights.first()), 1); // Another digit is not 0
        digit.set("R not 0", false);
        for (const int top : {9, 5}) {
            digit.set(toFive, top == 5);
            for (int number = 0; number <= 9; ++number) {
                digit.set(right, number);
                digit.pulse(clock);
                digit.set(type, true);
                digit.pulse(clock);
                digit.set(type, false);
                QVERIFY(shows(number, 0));
                digit.set(down, true);
                QVERIFY(shows(number, int(number == 0)));
                digit.pulse(clock);
                digit.set(down, false);
                QVERIFY(shows(number == 0 ? top : number - 1, 0));
            }
        }
        digit.set(QChar(0x00AC) + QString("Clear"), false);
        QVERIFY(shows(0, 0));
    }

    // Two updates for each change: a key turns on a flip-flop at once, and the next one sees it later
    Example example("microwave/microwave", 2);
    auto *clock = example.all(ElementType::Clock).first();
    auto *buzzer = example.all(ElementType::Buzzer).first();
    auto *door = example.labeled("Door");
    QHash<QString, GraphicElement *> keys; // By their keys on the keyboard: the numbers, S for Start and C for Stop
    for (auto *key : example.all(ElementType::InputButton)) {
        keys.insert(key->trigger().toString(), key);
    }
    QCOMPARE(static_cast<int>(keys.size()), 12);
    for (const QChar name : QString("1234567890SC")) {
        QVERIFY(keys.contains(QString(name)));
    }
    GraphicElement *inside = nullptr;
    GraphicElement *speaker = nullptr;
    QList<GraphicElement *> digits;
    for (auto *light : example.across(ElementType::Led)) {
        if (light->inputSize() == 3) {
            inside = light;
        } else if (light->inputSize() == 4) {
            digits.append(light);
        } else {
            speaker = light;
        }
    }
    QVERIFY(inside && speaker);
    QCOMPARE(static_cast<int>(digits.size()), 3);

    const auto left = [&] { // Three digits, like 130
        int number = 0;
        for (auto *digit : std::as_const(digits)) {
            int value = 0;
            for (int port = 3; port >= 0; --port) {
                value = 2 * value + Example::value(digit, port);
            }
            number = 10 * number + value;
        }
        return number;
    };
    const auto light = [&] { return Example::value(inside, 0); };
    const auto plate = [&] { return Example::value(inside, 1) + 2 * Example::value(inside, 2); };
    const auto beep = [&] { return Example::value(buzzer) == Example::value(speaker) ? Example::value(buzzer) : -1; };
    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clock);
        }
    };
    const auto press = [&](const QString &names) { // One after the other
        for (const QChar name : names) {
            auto *key = keys.value(QString(name));
            example.set(key, true);
            pass(1);
            example.set(key, false);
            pass(1);
        }
    };

    // It opens at 0, closed and dark, and Start does nothing
    QCOMPARE(left(), 0);
    QCOMPARE(light(), 0);
    press("S");
    QCOMPARE(light(), 0);
    QCOMPARE(beep(), 0);

    // Each press types one digit, however long or short it is, and two keys at once never make more than 9
    press("1");
    example.set(keys.value("3"), true);
    pass(8);
    example.set(keys.value("3"), false);
    pass(1);
    QCOMPARE(left(), 13);
    example.pulse(keys.value("0"));
    pass(2);
    QCOMPARE(left(), 130);
    press("C");
    QCOMPARE(left(), 0);
    example.set(keys.value("7"), true);
    example.set(keys.value("8"), true);
    pass(2);
    example.set(keys.value("7"), false);
    example.set(keys.value("8"), false);
    pass(1);
    QVERIFY(left() <= 9);
    press("C");

    // It heats, the plate turns, and a second is 32 turns of the clock. The numbers do nothing now
    press("101S"); // Start is up again after the second turn
    QCOMPARE(light(), 1);
    press("5");
    QCOMPARE(left(), 101);
    pass(5);
    QCOMPARE(plate(), 1);
    pass(8);
    QCOMPARE(plate(), 2);
    pass(15);
    QCOMPARE(left(), 101);
    pass(1);
    QCOMPARE(left(), 100);
    pass(31);
    QCOMPARE(left(), 100);
    pass(1);
    QCOMPARE(left(), 59);

    // The open door stops it at once, and nothing turns it on. Then Start goes on
    example.set(door, true);
    QCOMPARE(light(), 1);
    QCOMPARE(plate(), 0);
    press("S");
    pass(6);
    QCOMPARE(left(), 59);
    example.set(door, false);
    QCOMPARE(light(), 0);
    pass(2);
    QCOMPARE(light(), 0);
    press("S");
    QCOMPARE(light(), 1);
    pass(31);
    QCOMPARE(left(), 58);

    // Stop pauses, and a second Stop clears
    press("C");
    QCOMPARE(light(), 0);
    pass(6);
    QCOMPARE(left(), 58);
    press("C");
    QCOMPARE(left(), 0);

    // 90 seconds are 90 seconds
    press("90S");
    pass(31);
    QCOMPARE(left(), 89);
    press("CC");

    // At 0 the light turns off, and it beeps two times in one second
    press("1S");
    pass(30);
    QCOMPARE(left(), 1);
    pass(1);
    QCOMPARE(left(), 0);
    QCOMPARE(light(), 0);
    for (int turn = 0; turn < 36; ++turn) {
        QCOMPARE(beep(), int(turn < 32 && turn % 16 >= 8));
        pass(1);
    }
    QCOMPARE(left(), 0);
}

void TestExamples::testDigitalClock()
{
    // The chips that count: Next is on only at the last number, and only while Count is on
    for (const bool ofHours : {false, true}) {
        Example counter(QString("digital-clock/") + (ofHours ? "hours" : "sixty"), 1);
        auto *clock = counter.labeled("Clock");
        const auto lights = counter.all(ElementType::Led); // Next, and then what each bit is worth: 40, 20, 10, 8, 4, 2 and 1
        QCOMPARE(static_cast<int>(lights.size()), 8);
        const int last = ofHours ? 23 : 59;
        const auto shows = [](const int number, const bool next) {
            return Values{next ? 1 : 0} + bits(number / 10, 3) + bits(number % 10, 4);
        };
        QCOMPARE(Example::values(lights), shows(0, false));
        counter.pulse(clock);
        QCOMPARE(Example::values(lights), shows(0, false));
        for (const char *input : {"Count", "Step"}) {
            const bool counts = QString(input) == "Count";
            counter.set(input, true);
            for (int number = 0; number <= last; ++number) {
                QCOMPARE(Example::values(lights), shows(number, counts && number == last));
                counter.pulse(clock);
            }
            counter.pulse(clock);
            QCOMPARE(Example::values(lights), shows(1, false));
            if (counts) { // Back to 0, for Step
                for (int number = 1; number <= last; ++number) {
                    counter.pulse(clock);
                }
            }
            counter.set(input, false);
        }
        if (!ofHours) {
            counter.set(counter.all(ElementType::InputSwitch).last(), false); // The opposite of Clear
            QCOMPARE(Example::values(lights), shows(0, false));
        }
    }

    // The chip behind the display: the switches are Show time, the seven bits of the alarm and the seven bits of the time
    {
        Example view("digital-clock/view", 1);
        const auto switches = view.all(ElementType::InputSwitch);
        const auto lights = view.across(ElementType::Led); // The seven bits, and Same
        QCOMPARE(static_cast<int>(switches.size()), 15);
        QCOMPARE(static_cast<int>(lights.size()), 8);
        const auto alarmBits = switches.mid(1, 7);
        const auto timeBits = switches.mid(8, 7);
        for (const auto &[a, t] : {std::pair(0x00, 0x00), std::pair(0x23, 0x59), std::pair(0x47, 0x47), std::pair(0x58, 0x18), std::pair(0x30, 0x31)}) {
            view.set(alarmBits, a);
            view.set(timeBits, t);
            const Values same{a == t ? 1 : 0};
            view.set(switches.first(), false);
            QCOMPARE(Example::values(lights), bits(a, 7) + same);
            view.set(switches.first(), true);
            QCOMPARE(Example::values(lights), bits(t, 7) + same);
        }
    }

    // The chip that decides when to ring
    {
        Example alarm("digital-clock/alarm", 1);
        auto *clock = alarm.labeled("Clock");
        auto *ring = alarm.all(ElementType::Led).first();
        // The time of the alarm begins: New minute is on for one turn, and in the next one the hours and minutes are the same
        const auto begin = [&] {
            alarm.set("Same minutes", false);
            alarm.set("New minute", true);
            alarm.pulse(clock);
            alarm.set("New minute", false);
            alarm.set("Same minutes", true);
            alarm.pulse(clock);
        };
        const auto rings = [&](const int turns) {
            for (int turn = 0; turn < turns; ++turn) {
                alarm.pulse(clock);
            }
            return Example::value(ring) == 1;
        };
        alarm.set("Same hours", true);
        begin();
        QVERIFY(!rings(0)); // It is off
        alarm.set("On", true);
        QVERIFY(!rings(3)); // Too late for this minute
        begin();
        QVERIFY(rings(0));
        QVERIFY(rings(5));
        alarm.set("Same minutes", false); // The minute is over
        QVERIFY(!rings(1));
        alarm.set("Same minutes", true);
        QVERIFY(!rings(3));
        for (const char *input : {"Stop", "On"}) {
            const bool value = QString(input) == "Stop";
            begin();
            QVERIFY(rings(2));
            alarm.set(input, value);
            QVERIFY(!rings(value ? 0 : 1)); // Stop acts at once
            alarm.set(input, !value);
            QVERIFY(!rings(3));
        }
        alarm.set("Same hours", false);
        begin();
        QVERIFY(!rings(3));
    }

    // Four updates for each turn: when a button makes a step, the seconds go back to 00 before the next turn
    Example example("digital-clock/digital-clock", 2);
    auto *clock = example.all(ElementType::Clock).first();
    auto *buzzer = example.all(ElementType::Buzzer).first();
    const auto buttons = example.all(ElementType::InputButton); // Hours, Minutes and Stop
    QCOMPARE(static_cast<int>(buttons.size()), 3);
    auto *hours = buttons.at(0);
    auto *minutes = buttons.at(1);
    const auto lights = example.all(ElementType::Led); // The clock, the panda, and the digits from the left to the right
    QCOMPARE(static_cast<int>(lights.size()), 8);
    auto *panda = lights.at(1);
    const auto digits = lights.mid(2);

    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clock);
        }
    };
    const auto click = [&](GraphicElement *button, const int times) {
        for (int i = 0; i < times; ++i) {
            example.pulse(button);
            pass(2);
        }
    };
    const auto shown = [&] {
        QString text;
        for (int place = 0; place < 6; ++place) {
            const int size = (place % 2 == 0) ? 3 : 4; // The left digits only go up to 5
            int number = 0;
            for (int port = 0; port < size; ++port) {
                number = 2 * number + Example::value(digits.at(place), port);
            }
            text += QString::number(number) + ((place == 1 || place == 3) ? ":" : "");
        }
        return text;
    };
    const auto mood = [&] { return Values{Example::value(panda, 0), Example::value(panda, 1)}; }; // It rings, and the time was set

    // It opens at midnight, and the panda asks for the time. 60 turns are a second
    QCOMPARE(shown(), QString("00:00:00"));
    QCOMPARE(mood(), (Values{0, 0}));
    pass(59);
    QCOMPARE(shown(), QString("00:00:00"));
    pass(1);
    QCOMPARE(shown(), QString("00:00:01"));
    QCOMPARE(mood(), (Values{0, 0}));

    // The clock sees the button in the next turn, and the seconds go back to 00. While it stays down, a step comes every 20 turns
    example.set(minutes, true);
    pass(1);
    QCOMPARE(shown(), QString("00:00:00"));
    pass(1);
    QCOMPARE(shown(), QString("00:01:00"));
    QCOMPARE(mood(), (Values{0, 1}));
    pass(19);
    QCOMPARE(shown(), QString("00:01:00"));
    pass(1);
    QCOMPARE(shown(), QString("00:02:00"));
    example.set(minutes, false);
    pass(2);
    click(minutes, 57);
    click(hours, 9);
    QCOMPARE(shown(), QString("09:59:00"));

    // The same buttons set the alarm, and the time stays as it is
    example.set("Display", false);
    QCOMPARE(shown(), QString("00:00:00"));
    click(hours, 10);
    QCOMPARE(shown(), QString("10:00:00"));
    example.set("Display", true);
    QCOMPARE(shown(), QString("09:59:00"));

    // With Fast, each turn is a second. At 09:59:59 all the counters go on together
    example.set("Alarm", true);
    example.set("Fast", true);
    pass(59);
    QCOMPARE(shown(), QString("09:59:59"));
    pass(1);
    QCOMPARE(shown(), QString("10:00:00"));
    QCOMPARE(mood(), (Values{0, 1}));
    example.set("Fast", false);

    // The alarm rings from the next turn on, in strokes which are half of the time
    int strokes = 0;
    for (int turn = 0; turn < 60; ++turn) {
        pass(1);
        QCOMPARE(mood(), (Values{1, 1}));
        QCOMPARE(Example::value(buzzer), Example::value(panda, 2));
        strokes += Example::value(buzzer);
    }
    QCOMPARE(strokes, 30);
    click(buttons.at(2), 1);
    QCOMPARE(mood(), (Values{0, 1}));
    pass(20);
    QCOMPARE(mood(), (Values{0, 1}));
    QCOMPARE(Example::value(buzzer), 0);
    QCOMPARE(shown(), QString("10:00:01"));
}

void TestExamples::testGoodNight()
{
    // Two updates for each change: a press turns a flip-flop at once, and the next one sees it later
    Example example("good-night/good-night", 2);
    auto *clock = example.all(ElementType::Clock).first();
    auto *buzzer = example.all(ElementType::Buzzer).first();
    auto windows = example.all(ElementType::InputButton); // From the top, 7 8 9, 4 5 6 and 1 2 3, and then New puzzle
    QCOMPARE(static_cast<int>(windows.size()), 10);
    auto *newPuzzle = windows.takeLast();
    QCOMPARE(newPuzzle->trigger().toString(), QString("N"));
    auto lights = example.all(ElementType::Led); // The house, the nine windows and the door
    QCOMPARE(static_cast<int>(lights.size()), 11);
    auto *door = lights.takeLast();
    auto *house = lights.takeFirst();
    const QString numbers = "789456123";
    for (int i = 0; i < 9; ++i) { // Each button is over its picture
        QCOMPARE(windows.at(i)->trigger().toString(), QString(numbers.at(i)));
        QCOMPARE(windows.at(i)->pos(), lights.at(i)->pos() + QPointF(8, 0));
    }

    // Some windows are a number with 9 bits, and 7 is its lowest one
    const auto bit = [&](const char number) { return 1 << static_cast<int>(numbers.indexOf(QLatin1Char(number))); };
    const auto some = [&](const char *chosen) {
        int result = 0;
        for (; *chosen != '\0'; ++chosen) {
            result |= bit(*chosen);
        }
        return result;
    };
    // The windows that a press changes: the window itself and the ones above, below, left and right of it
    const auto changed = [](const int window) {
        int result = 0;
        for (int other = 0; other < 9; ++other) {
            if (qAbs(window / 3 - other / 3) + qAbs(window % 3 - other % 3) <= 1) {
                result |= 1 << other;
            }
        }
        return result;
    };
    const auto changedBy = [&](const int presses) {
        int result = 0;
        for (int window = 0; window < 9; ++window) {
            result ^= ((presses >> window) & 1) != 0 ? changed(window) : 0;
        }
        return result;
    };
    // The lit windows, or -1 if something is wrong: all the pictures show the night when all is dark, and only then
    const auto lit = [&] {
        int result = 0;
        for (int window = 0; window < 9; ++window) {
            const int value = Example::value(lights.at(window));
            if (value < 0) {
                return -1;
            }
            result |= value << window;
        }
        const int night = (result == 0) ? 1 : 0;
        for (auto *light : std::as_const(lights)) {
            if (light->inputSize() == 2 && Example::value(light, 1) != night) {
                return -1;
            }
        }
        return (Example::value(house) == night && Example::value(door) == night) ? result : -1;
    };
    const auto press = [&](const int presses) {
        for (int window = 0; window < 9; ++window) {
            if (((presses >> window) & 1) != 0) {
                example.pulse(windows.at(window));
            }
        }
    };

    // It opens with a puzzle, the letter T, which the first turn of the clock doesn't change
    QCOMPARE(lit(), some("78952"));
    example.pulse(clock);
    example.pulse(clock);
    QCOMPARE(lit(), some("78952"));
    QCOMPARE(Example::value(buzzer), 0);

    // Three presses solve it, and there is a short sound
    press(some("79"));
    QCOMPARE(lit(), some("456") | some("82"));
    QCOMPARE(Example::value(buzzer), 0);
    press(some("5"));
    QCOMPARE(lit(), 0);
    QCOMPARE(Example::value(buzzer), 1);
    example.pulse(clock);
    QCOMPARE(Example::value(buzzer), 1);
    example.pulse(clock);
    QCOMPARE(Example::value(buzzer), 0);
    QCOMPARE(lit(), 0);

    // Each window changes the right ones, and only once, however long it is held
    int expected = 0;
    for (int window = 0; window < 9; ++window) {
        example.set(windows.at(window), true);
        expected ^= changed(window);
        QCOMPARE(lit(), expected);
        example.pulse(clock);
        example.set(windows.at(window), false);
        QCOMPARE(lit(), expected);
    }
    QCOMPARE(expected, some("79513")); // Each one once: the corners and the middle

    // Two at exactly the same moment are like one after the other
    dynamic_cast<GraphicElementInput &>(*windows.at(4)).setOn(true);
    example.set(windows.at(5), true);
    expected ^= changed(4) ^ changed(5);
    QCOMPARE(lit(), expected);
    example.set(windows.at(4), false);
    example.set(windows.at(5), false);
    QCOMPARE(lit(), expected);

    // While New puzzle is held, the puzzle waits, and the windows do nothing
    example.set(newPuzzle, true);
    expected = lit();
    QVERIFY(expected > 0);
    example.pulse(clock);
    example.pulse(clock);
    example.pulse(windows.at(4));
    QCOMPARE(lit(), expected);
    example.set(newPuzzle, false);
    QCOMPARE(lit(), expected);
    example.pulse(windows.at(4));
    QCOMPARE(lit(), expected ^ changed(4));

    // Each pattern of lights has exactly one solution
    QList<int> solution(512, -1);
    for (int presses = 0; presses < 512; ++presses) {
        const int pattern = changedBy(presses);
        QCOMPARE(solution.at(pattern), -1);
        solution[pattern] = presses;
    }

    // There are 63 puzzles, and each one needs from 3 to 6 presses
    QSet<int> puzzles;
    for (int i = 0; i < 63; ++i) {
        example.pulse(newPuzzle);
        const int pattern = lit();
        QVERIFY(pattern > 0);
        puzzles.insert(pattern);
        const int presses = solution.at(pattern);
        const auto count = static_cast<int>(qPopulationCount(static_cast<quint32>(presses)));
        QVERIFY(count >= 3 && count <= 6);
        if (i % 16 == 0) {
            press(presses);
            QCOMPARE(lit(), 0);
        }
    }
    QCOMPARE(static_cast<int>(puzzles.size()), 63);

    // The way of the sheet: for each light, press the window below it. If there is one at the bottom, begin again at the top
    const auto goDown = [&] {
        for (int window = 0; window < 6; ++window) {
            if (((lit() >> window) & 1) != 0) {
                example.pulse(windows.at(window + 3));
            }
        }
    };
    for (int i = 0; i < 4; ++i) {
        example.pulse(newPuzzle);
        example.pulse(clock);
        goDown();
        const int rest = lit();
        QCOMPARE(rest & ~some("123"), 0);
        press(((rest & bit('1')) != 0 ? some("78") : 0) ^ ((rest & bit('2')) != 0 ? some("789") : 0) ^ ((rest & bit('3')) != 0 ? some("89") : 0));
        goDown();
        QCOMPARE(lit(), 0);
    }
}

void TestExamples::testMessageSign()
{
    Example example("message-sign/message-sign", 1); // One clock for all: one update is enough for a change to go through everything
    auto *clock = example.all(ElementType::Clock).first();
    const auto switches = example.all(ElementType::InputSwitch);
    QCOMPARE(switches.size(), 2);
    auto *moveSwitch = switches.first();
    auto *readSwitch = switches.last();
    QCOMPARE(moveSwitch->label(), QString("Move"));
    QCOMPARE(readSwitch->label(), QString("Read"));

    // HELLO FROM THE RED PANDA, the face of a panda and a heart. Each column is a row of the truth table
    const QStringList message{
        "#..#.###.#...#....##....###.###...##..#...#...###.#..#.###...###..###.###....###...##..#..#.###...##......#.....#.....#.#.......",
        "#..#.#...#...#...#..#...#...#..#.#..#.##.##....#..#..#.#.....#..#.#...#..#...#..#.#..#.##.#.#..#.#..#.....#######....#####......",
        "####.##..#...#...#..#...##..###..#..#.#.#.#....#..####.##....###..##..#..#...###..####.#.##.#..#.####.....#.###.#....#####......",
        "#..#.#...#...#...#..#...#...#.#..#..#.#...#....#..#..#.#.....#.#..#...#..#...#....#..#.#..#.#..#.#..#.....###.###.....###.......",
        "#..#.###.###.###..##....#...#..#..##..#...#....#..#..#.###...#..#.###.###....#....#..#.#..#.###..#..#......#####.......#........"};
    constexpr int length = 128;
    constexpr int height = 5;
    constexpr int width = 25;
    constexpr int pitch = 48; // From one dot to the next
    QCOMPARE(message.size(), height);
    for (const auto &line : message) {
        QCOMPARE(line.size(), length);
    }

    // Most lights have three dots, with the middle one at the first input, then the left one, and then the right one. The column at the
    // right has one light for each dot. The front of the sign and the picture of a letter are lights too, in other places
    const auto lights = example.across(ElementType::Led);
    qreal left = 1e6;
    qreal top = 1e6;
    for (auto *light : lights) {
        if (light->inputSize() == 3) {
            left = qMin(left, light->pos().x());
            top = qMin(top, light->pos().y());
        }
    }
    QList<GraphicElement *> dots(height * width, nullptr);
    Values ports(height * width, 0);
    for (auto *light : lights) {
        const int column = qRound((light->pos().x() - left) / pitch);
        const int row = qRound((light->pos().y() - top) / pitch);
        if (light->inputSize() == 3) {
            const Values places{1, 0, 2};
            for (int port = 0; port < 3; ++port) {
                const int dot = row * width + column + places.at(port);
                QVERIFY(dot < height * width);
                dots[dot] = light;
                ports[dot] = port;
            }
        } else if (column == width - 1 && row >= 0 && row < height) {
            dots[row * width + column] = light;
        }
    }
    for (auto *dot : dots) {
        QVERIFY(dot != nullptr);
    }

    const auto seen = [&] {
        QStringList picture;
        for (int row = 0; row < height; ++row) {
            QString line;
            for (int column = 0; column < width; ++column) {
                const int dot = row * width + column;
                const int value = Example::value(dots.at(dot), ports.at(dot));
                line.append(QChar(value == 1 ? '#' : (value == 0 ? '.' : '?')));
            }
            picture.append(line);
        }
        return picture;
    };
    // After some steps, each column is the row of the table that came in that number of steps before
    const auto expected = [&](const int steps) {
        QStringList picture;
        for (int row = 0; row < height; ++row) {
            QString line;
            for (int column = 0; column < width; ++column) {
                const int step = steps - width + column;
                line.append(step < 0 ? QChar('.') : message.at(row).at(step % length));
            }
            picture.append(line);
        }
        return picture;
    };

    // It opens empty. The message comes in from the right, and begins again without a jump
    int steps = 0;
    QCOMPARE(seen(), expected(steps));
    while (steps < length + 12) {
        example.pulse(clock);
        ++steps;
        QCOMPARE(seen(), expected(steps));
    }

    // Move stops it
    example.set(moveSwitch, false);
    for (int i = 0; i < 3; ++i) {
        example.pulse(clock);
        QCOMPARE(seen(), expected(steps));
    }
    example.set(moveSwitch, true);
    QCOMPARE(seen(), expected(steps));

    // While the clock is 1, turning Move off and on again is one more step, for the counter and for all the columns
    example.set(clock, true);
    ++steps;
    QCOMPARE(seen(), expected(steps));
    example.set(moveSwitch, false);
    QCOMPARE(seen(), expected(steps));
    example.set(moveSwitch, true);
    ++steps;
    QCOMPARE(seen(), expected(steps));
    example.set(clock, false);
    QCOMPARE(seen(), expected(steps));

    // Without Read, the columns go round: the one that leaves at the left comes back at the right
    example.set(readSwitch, false);
    auto picture = seen();
    for (int i = 0; i < width; ++i) {
        example.pulse(clock);
        for (auto &line : picture) {
            line = line.mid(1) + line.at(0);
        }
        QCOMPARE(seen(), picture);
    }
    QCOMPARE(picture, expected(steps));

    // Then the message goes on where it stopped
    example.set(readSwitch, true);
    for (int i = 0; i < 6; ++i) {
        example.pulse(clock);
        ++steps;
        QCOMPARE(seen(), expected(steps));
    }
}

void TestExamples::testPandaRace()
{
    // The chip of one lane: the cars go one place ahead at each clock, and leave the road after place 6
    {
        Example lane("panda-race/lane", 2);
        const auto switches = lane.all(ElementType::InputSwitch); // In, Clock, and Clear, which clears while it is 0
        QCOMPARE(static_cast<int>(switches.size()), 3);
        const auto lights = lane.all(ElementType::Led); // Place 6 is at the top
        QCOMPARE(static_cast<int>(lights.size()), 6);
        int road = 0; // Place 1 is the lowest bit
        for (const int car : {1, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1}) {
            lane.set(switches.at(0), car == 1);
            lane.pulse(switches.at(1));
            road = (2 * road + car) % 64;
            QCOMPARE(Example::values(lights), bits(road, 6));
        }
        lane.set(switches.at(2), false);
        lane.pulse(switches.at(1));
        QCOMPARE(Example::values(lights), bits(0, 6));
    }

    // The chip of the score stops at 99, and says when there are 10 and 20 points
    {
        Example score("panda-race/score", 2);
        const auto switches = score.all(ElementType::InputSwitch); // Clear, which clears while it is 0, Clock and Point
        QCOMPARE(static_cast<int>(switches.size()), 3);
        const auto lights = score.all(ElementType::Led); // The tens, the ones, 10+ and 20+
        QCOMPARE(static_cast<int>(lights.size()), 10);
        score.pulse(switches.at(1));
        QCOMPARE(Example::values(lights), bits(0, 10));
        score.set(switches.at(2), true);
        for (int points = 0; points < 105; ++points) {
            const int shown = qMin(points, 99);
            QCOMPARE(Example::values(lights), bits(shown / 10, 4) + bits(shown % 10, 4) + Values({shown >= 10 ? 1 : 0, shown >= 20 ? 1 : 0}));
            score.pulse(switches.at(1));
        }
        score.set(switches.at(0), false);
        QCOMPARE(Example::values(lights), bits(0, 10));
    }

    // Two updates for each change: a key turns on a flip-flop at once, and the next one sees it later
    Example example("panda-race/panda-race", 2);
    const auto clocks = example.all(ElementType::Clock); // Fast, Medium, Slow, and the one of the keys
    QCOMPARE(static_cast<int>(clocks.size()), 4);
    auto *slow = clocks.at(2);
    auto *frames = clocks.at(3);
    const auto buttons = example.across(ElementType::InputButton);
    QCOMPARE(static_cast<int>(buttons.size()), 3);
    auto *start = buttons.at(0);
    auto *left = buttons.at(1);
    auto *right = buttons.at(2);
    QCOMPARE(start->trigger().toString(), QString("S"));
    QCOMPARE(left->trigger().toString(), QString("A"));
    QCOMPARE(right->trigger().toString(), QString("D"));

    // The sign, the first two places of the three lanes, the road, the next four places, the panda and the two digits
    const auto lights = example.all(ElementType::Led);
    QCOMPARE(static_cast<int>(lights.size()), 14);
    auto *sign = lights.at(0);
    auto *road = lights.at(4);
    const auto cars = lights.mid(1, 3) + lights.mid(5, 6);
    auto *panda = lights.at(11);
    const auto digits = lights.mid(12);

    const auto step = [&] {
        int number = 0;
        for (int port = 0; port < 4; ++port) {
            number += (Example::value(road, port) == 1) ? 1 << port : 0;
        }
        return number;
    };
    // The three lanes from left to right, each one with its places from the top: # is a car
    const auto traffic = [&] {
        QStringList lanes;
        for (int lane = 0; lane < 3; ++lane) {
            QString places;
            for (int place = 0; place < 6; ++place) {
                places.append(Example::value(cars.at(3 * (place / 2) + lane), 2 + place % 2) == 1 ? "#" : ".");
            }
            lanes.append(places);
        }
        return lanes;
    };
    const auto lane = [&] { return Example::value(panda, 0) == 1 ? 0 : Example::value(panda, 1) == 1 ? 2 : 1; };
    const auto score = [&] {
        int number = 0;
        for (auto *digit : digits) {
            int value = 0;
            for (int port = 0; port < 4; ++port) {
                value = 2 * value + Example::value(digit, port);
            }
            number = 10 * number + value;
        }
        return number;
    };
    const auto press = [&](GraphicElement *button) {
        example.pulse(button);
        example.pulse(frames);
        example.pulse(frames);
    };
    const QStringList empty(3, QString("......"));

    // Before Start nothing moves
    example.pulse(slow);
    press(left);
    QCOMPARE(Example::value(sign), 0);
    QCOMPARE(step(), 0);
    QCOMPARE(lane(), 1);
    QCOMPARE(traffic(), empty);
    QCOMPARE(score(), 0);

    // Each press moves one lane, and the car can't leave the road
    example.pulse(start);
    QCOMPARE(Example::value(sign), 1);
    for (const int next : {0, 0}) {
        press(left);
        QCOMPARE(lane(), next);
    }
    for (const int next : {1, 2, 2}) {
        press(right);
        QCOMPARE(lane(), next);
    }
    example.set(left, true);
    for (int frame = 0; frame < 6; ++frame) {
        example.pulse(frames);
    }
    QCOMPARE(lane(), 1);
    example.set(left, false);

    // Both keys at the same time are like Left
    example.set(right, true);
    press(left);
    example.set(right, false);
    QCOMPARE(lane(), 0);
    press(right);
    QCOMPARE(lane(), 1);

    // Plays, and goes around the cars up to 2 points. Then it doesn't move any more, up to a hit
    int points = 0;
    int steps = 0;
    bool hit = false;
    while (!hit) {
        QVERIFY(++steps < 400);
        const auto before = traffic();
        example.pulse(slow);
        QCOMPARE(step(), steps % 16);
        const auto now = traffic();
        if (steps % 4 == 0) { // The cars go one place ahead, and new ones come only in every fourth place
            int added = 0;
            bool passed = false;
            for (int i = 0; i < 3; ++i) {
                QCOMPARE(now.at(i).mid(1), before.at(i).left(5));
                added += now.at(i).startsWith(QChar('#')) ? 1 : 0;
                passed = passed || before.at(i).endsWith(QChar('#'));
            }
            QVERIFY(added <= (steps % 16 == 0 ? 2 : 0));
            points += passed ? 1 : 0;
            example.pulse(frames); // The random bits go on
        } else {
            QCOMPARE(now, before);
        }
        for (auto *light : cars) { // They are drawn at the same step as the road
            QCOMPARE(Example::value(light, 0), steps % 2);
            QCOMPARE(Example::value(light, 1), steps / 2 % 2);
        }
        QCOMPARE(score(), points);

        hit = now.at(lane()).endsWith(QChar('#'));
        QCOMPARE(Example::value(panda, 2), hit ? 1 : 0);
        QCOMPARE(Example::value(sign), hit ? 0 : 1);
        if (points < 2 && now.at(lane()).at(4) == QChar('#')) {
            // The free lane that is nearest. From an end of the road it can be the other end
            const int from = lane();
            const auto isFree = [&](const int i) { return i >= 0 && i < 3 && now.at(i).at(4) != QChar('#'); };
            const bool goesLeft = isFree(from - 1) || (!isFree(from + 1) && isFree(from - 2));
            while (now.at(lane()).at(4) == QChar('#')) {
                press(goesLeft ? left : right);
            }
        }
    }
    QVERIFY(points >= 2);

    // After a hit nothing moves
    const auto end = traffic();
    const int last = lane();
    for (auto *clock : clocks) {
        example.pulse(clock);
    }
    press(left);
    press(right);
    press(right);
    QCOMPARE(traffic(), end);
    QCOMPARE(step(), steps % 16);
    QCOMPARE(lane(), last);
    QCOMPARE(score(), points);

    // Start begins again with a free road
    example.pulse(start);
    QCOMPARE(Example::value(sign), 1);
    QCOMPARE(Example::value(panda, 2), 0);
    QCOMPARE(traffic(), empty);
    QCOMPARE(step(), 0);
    QCOMPARE(score(), 0);
    example.pulse(slow);
    QCOMPARE(step(), 1);
}

void TestExamples::testSecretMessages()
{
    Example example("secret-messages/secret-messages", 2);
    QHash<QString, GraphicElement *> buttons;
    for (auto *button : example.all(ElementType::InputButton)) {
        buttons.insert(button->trigger().toString(), button);
    }
    QCOMPARE(static_cast<int>(buttons.size()), 12);

    // From top to bottom: the word, the key of the sender, the secret text, the key of the friend, and what the friend reads.
    // Each chip has a card, which is three lights over each other
    const auto chips = example.all(ElementType::IC);
    QCOMPARE(static_cast<int>(chips.size()), 14);
    QList<GraphicElement *> lights;
    for (auto *led : example.all(ElementType::Led)) {
        if (led->inputSize() > 1) {
            lights.append(led);
        }
    }
    QCOMPARE(static_cast<int>(lights.size()), 42);
    auto *cat = example.across(ElementType::Led).last();
    QCOMPARE(cat->inputSize(), 1);

    // The number that a chip gives, or -1 if its card gets something else, or if it is no letter
    const auto number = [&](const int chip) {
        int result = 0;
        for (int port = 0; port < 5; ++port) {
            result += (chips.at(chip)->outputPort(port)->status() == Status::Active ? 1 : 0) << port;
        }
        Values large;
        int third = -1;
        for (int i = 3 * chip; i < 3 * chip + 3; ++i) {
            int index = 0;
            for (int port = 0; port < lights.at(i)->inputSize(); ++port) {
                index += Example::value(lights.at(i), port) << port;
            }
            if (lights.at(i)->inputSize() == 3) {
                third = index;
            } else {
                large.append(index);
            }
        }
        std::sort(large.begin(), large.end());
        // One light has the wires 1, 2, 4 and 8, another one 1, 2, 4 and 16, and the third one 1, 8 and 16
        Values expected{result % 16, result % 8 + result / 16 * 8};
        std::sort(expected.begin(), expected.end());
        const bool right = large == expected && third == result % 2 + result / 8 * 2;
        return right && result < 26 ? result : -1;
    };
    const auto letters = [&](const int firstChip) {
        QString word;
        for (int chip = firstChip; chip < firstChip + 4; ++chip) {
            word += QString("?ABCDEFGHIJKLMNOPQRSTUVWXYZ").at(number(chip) + 1);
        }
        return word;
    };
    // The word, the secret text, what the friend reads, the two keys, and if the cat can read the secret text
    const auto seen = [&] {
        return QString("%1 %2 %3 %4 %5 %6").arg(letters(0), letters(5), letters(10), QString::number(number(4)), QString::number(number(9)),
                                                QString(Example::value(cat) == 1 ? "yes" : "no"));
    };
    const auto hold = [&](const QString &key, const bool down) { example.set(buttons.value(key), down); };
    const auto press = [&](const QString &key, const int times) {
        for (int i = 0; i < times; ++i) {
            example.pulse(buttons.value(key));
        }
    };

    // It opens with a word and the same key on both sides
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));

    // With another key, the friend reads a wrong word
    press("W", 1);
    QCOMPARE(seen(), QString("DODO GRGR CNCN 3 4 no"));
    press("S", 2);
    QCOMPARE(seen(), QString("DODO GRGR EPEP 3 2 no"));
    press("W", 1);
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));

    // A long press is one step, when the button goes up
    hold("Y", true);
    hold("Y", true);
    hold("Y", true);
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));
    hold("Y", false);
    QCOMPARE(seen(), QString("EODO HRGR EODO 3 3 no"));
    hold("Y", false);
    QCOMPARE(seen(), QString("EODO HRGR EODO 3 3 no"));

    // Two buttons at once are one step too, and the last one to go up gives its direction
    hold("Y", true);
    hold("H", true);
    hold("Y", false);
    QCOMPARE(seen(), QString("EODO HRGR EODO 3 3 no"));
    hold("H", false);
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));
    hold("Y", true);
    hold("H", true);
    hold("H", false);
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));
    hold("Y", false);
    QCOMPARE(seen(), QString("EODO HRGR EODO 3 3 no"));

    // Around the end of the alphabet, in the wheel, in the secret text and in what the friend reads
    press("H", 4);
    QCOMPARE(seen(), QString("AODO DRGR AODO 3 3 no"));
    press("H", 1);
    QCOMPARE(seen(), QString("ZODO CRGR ZODO 3 3 no"));
    press("Y", 1);
    QCOMPARE(seen(), QString("AODO DRGR AODO 3 3 no"));
    press("Y", 3);

    // With the key 0 the cat can read everything. Before 0 comes 25
    press("A", 3);
    QCOMPARE(seen(), QString("DODO DODO ALAL 0 3 yes"));
    press("A", 1);
    QCOMPARE(seen(), QString("DODO CNCN ZKZK 25 3 no"));
    press("Q", 4);
    QCOMPARE(seen(), QString("DODO GRGR DODO 3 3 no"));

    // All the letters and keys, with every wheel one step further each time, and then some steps back. The message always arrives
    const QString alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const auto together = [&](const QString &keys, const bool down) {
        for (const QChar key : keys) {
            dynamic_cast<GraphicElementInput &>(*buttons.value(key)).setOn(down);
        }
        example.set(buttons.value(keys.at(0)), down); // This one runs the updates
    };
    for (int i = 1; i <= 30; ++i) {
        const QString keys = i <= 26 ? "YUIOQW" : "HJKLAS";
        together(keys, true);
        together(keys, false);
        const int step = i <= 26 ? i : 52 - i;
        const int key = (3 + step) % 26;
        QString word;
        QString secret;
        for (const int first : {3, 14, 3, 14}) {
            const int letter = (first + step) % 26;
            word += alphabet.at(letter);
            secret += alphabet.at((letter + key) % 26);
        }
        QCOMPARE(seen(), QString("%1 %2 %1 %3 %3 %4").arg(word, secret, QString::number(key), QString(key == 0 ? "yes" : "no")));
    }
}

void TestExamples::testPandaRun()
{
    // The chip that counts the points: it stays at 99, and the game is faster from 10 points and from 20
    {
        Example score("panda-run/score", 2);
        const auto switches = score.all(ElementType::InputSwitch); // ¬Clear, Clock and Count
        const auto lights = score.all(ElementType::Led); // Faster, Fast, and the two digits with their highest bits first
        QCOMPARE(static_cast<int>(switches.size()), 3);
        QCOMPARE(static_cast<int>(lights.size()), 10);
        const auto digit = [&](const int first) {
            int number = 0;
            for (int bit = 0; bit < 4; ++bit) {
                number = 2 * number + Example::value(lights.at(first + bit));
            }
            return number;
        };
        score.pulse(switches.at(1));
        QCOMPARE(digit(6), 0);
        score.set(switches.at(2), true);
        for (int count = 0; count <= 102; ++count) {
            const int points = std::min(count, 99);
            QCOMPARE(10 * digit(2) + digit(6), points);
            QCOMPARE(Example::value(lights.at(1)), int(points >= 10));
            QCOMPARE(Example::value(lights.at(0)), int(points >= 20));
            score.pulse(switches.at(1));
        }
        score.set(switches.at(0), false);
        QCOMPARE(10 * digit(2) + digit(6), 0);
    }

    // The chip that makes the jump
    {
        Example jump("panda-run/jump", 2);
        auto *key = jump.labeled("Key");
        auto *step = jump.labeled("Step");
        const auto lights = jump.all(ElementType::Led); // The height with its highest bit first, Air and High
        QCOMPARE(static_cast<int>(lights.size()), 6);
        const auto height = [&] {
            int number = 0;
            for (int bit = 0; bit < 4; ++bit) {
                number = 2 * number + Example::value(lights.at(bit));
            }
            return number;
        };
        jump.pulse(step);
        QCOMPARE(height(), 0);

        // It goes up and down the same way, and a key that stays down is only one jump
        jump.set(key, true);
        for (int turn = 1; turn <= 36; ++turn) {
            jump.pulse(step);
            const int wanted = std::max(0, std::min(turn, 31 - turn));
            QCOMPARE(height(), wanted);
            QCOMPARE(Example::value(lights.at(4)), int(wanted > 0));
            QCOMPARE(Example::value(lights.at(5)), int(wanted >= 4));
        }
        jump.set(key, false);

        // A second press while the panda is in the air only counts in the last quarter of the jump
        for (const int second : {23, 24}) {
            jump.pulse(key);
            for (int turn = 0; turn < second; ++turn) {
                jump.pulse(step);
            }
            jump.pulse(key);
            for (int turn = second; turn < 33; ++turn) {
                jump.pulse(step);
            }
            QCOMPARE(height(), int(second == 24));
        }
    }

    Example example("panda-run/panda-run", 2);
    auto *key = example.labeled("Jump");
    auto *start = example.labeled("Start");
    auto *run = example.all(ElementType::SRLatch).first();
    const auto clocks = example.all(ElementType::Clock); // The slow one first
    const auto road = example.across(ElementType::DFlipFlop); // Each place of the road, the last one first
    QCOMPARE(static_cast<int>(clocks.size()), 3);
    QCOMPARE(static_cast<int>(road.size()), 9);
    GraphicElement *jump = nullptr;
    GraphicElement *steps = nullptr;
    GraphicElement *score = nullptr;
    for (auto *chip : example.all(ElementType::IC)) {
        switch (chip->outputSize()) {
        case 4:  steps = chip; break; // Move, and the number of the small step
        case 6:  jump = chip; break;  // The height, Air and High
        case 10: score = chip; break; // Faster, Fast, and the two digits
        default: break;               // The dice
        }
    }
    QVERIFY(jump && steps && score);
    auto stumps = example.all(ElementType::Led); // The lights of the nine places are the lowest ones of the picture
    QCOMPARE(static_cast<int>(stumps.size()), 16);
    stumps = stumps.mid(7);

    // The road as the player sees it, for example "...S....." with a stump in the fourth place. The panda is over the first two
    const auto seen = [&] {
        QString picture;
        for (int place = 0; place < 9; ++place) {
            const int stump = Example::value(stumps.at(place), 3);
            picture.append(QChar((stump != Example::output(road.at(place), 0, 1)) ? '?' : (stump == 1) ? 'S' : '.'));
        }
        return picture;
    };
    const auto step = [&] { return Example::output(steps, 1, 3); };
    const auto height = [&] { return Example::output(jump, 0, 4); };
    const auto points = [&] { return 10 * Example::output(score, 2, 4) + Example::output(score, 6, 4); };
    const auto runs = [&] { return Example::output(run, 0, 1); };
    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clocks.first());
        }
    };
    const QString empty(9, '.');

    // It opens ready to start. The key does nothing yet
    pass(2);
    example.pulse(key);
    pass(2);
    QCOMPARE(runs(), 0);
    QCOMPARE(seen(), empty);
    QCOMPARE(step(), 0);
    QCOMPARE(height(), 0);
    QCOMPARE(points(), 0);

    // In a run each turn of the slow clock is a small step, and the other two clocks do nothing
    example.pulse(start);
    QCOMPARE(runs(), 1);
    pass(3);
    QCOMPARE(step(), 3);
    example.pulse(clocks.at(1));
    example.pulse(clocks.at(2));
    QCOMPARE(step(), 3);
    pass(4);

    // A new stump comes in at the last place, soon and with eight free ones before it
    pass(1);
    for (int place = 0; place < 8 && seen() == empty; ++place) {
        pass(8);
    }
    QCOMPARE(seen(), QString("........S"));
    QCOMPARE(step(), 0);

    // It moves one place at each eighth step, and the next one is always at least five places behind it
    for (int place = 7; place >= 2; --place) {
        pass(8);
        QCOMPARE(static_cast<int>(seen().indexOf('S')), place);
        const auto next = static_cast<int>(seen().indexOf('S', place + 1));
        QVERIFY(next < 0 || next >= place + 5);
    }

    // The panda jumps over it, which is one point
    QCOMPARE(points(), 0);
    example.pulse(key);
    for (int turn = 1; turn <= 24; ++turn) {
        pass(1);
        QCOMPARE(height(), std::min(turn, 31 - turn));
        QCOMPARE(runs(), 1);
        QCOMPARE(points(), int(turn == 24));
    }
    pass(8);
    QCOMPARE(height(), 0);

    // Without a jump the next one ends the run, at the moment when it touches the panda
    for (int turn = 0; turn < 100 && runs() == 1; ++turn) {
        QVERIFY(seen().at(0) == '.' && seen().at(1) == '.');
        pass(1);
    }
    const QString end = seen();
    QCOMPARE(runs(), 0);
    QCOMPARE(static_cast<int>(end.indexOf('S')), 1);
    QCOMPARE(step(), 0);

    // Then nothing moves until Start, which begins with a free road
    example.pulse(key);
    pass(9);
    QCOMPARE(seen(), end);
    QCOMPARE(step(), 0);
    QCOMPARE(height(), 0);
    QCOMPARE(points(), 1);
    example.set(start, true);
    pass(2);
    QCOMPARE(seen(), empty);
    QCOMPARE(points(), 0);
    QCOMPARE(step(), 0);
    example.set(start, false);
    pass(5);
    QCOMPARE(runs(), 1);
    QCOMPARE(step(), 5);

    // Start also works in the middle of a jump
    example.pulse(key);
    pass(9);
    QCOMPARE(height(), 9);
    example.pulse(start);
    QCOMPARE(height(), 0);
    pass(1);
    QCOMPARE(height(), 0);
    QCOMPARE(step(), 1);
    QCOMPARE(runs(), 1);
}

void TestExamples::testMemoryCards()
{
    // The chip that mixes the cards gives each of the 16 places another number. The picture is the number without its bit 8,
    // so each picture is there twice
    QList<Values> deals;
    {
        Example mix("memory-cards/mix", 1);
        const auto switches = mix.all(ElementType::InputSwitch); // Bits 1, 2, 4 and 8 of the place, and bits 8, 4, 2 and 1 of the deal
        const auto lights = mix.all(ElementType::Led); // Bits 1, 2, 4 and 8
        QCOMPARE(static_cast<int>(switches.size()), 8);
        QCOMPARE(static_cast<int>(lights.size()), 4);
        const QList<GraphicElement *> place{switches.at(3), switches.at(2), switches.at(1), switches.at(0)};
        for (int deal = 0; deal < 10; ++deal) {
            mix.set(switches.mid(4), deal);
            QSet<int> numbers;
            Values pictures;
            for (int card = 0; card < 16; ++card) {
                mix.set(place, card);
                int number = 0;
                for (int bit = 0; bit < 4; ++bit) {
                    number += (Example::value(lights.at(bit)) == 1) ? (1 << bit) : 0;
                }
                numbers.insert(number);
                pictures.append(number % 8);
            }
            QCOMPARE(static_cast<int>(numbers.size()), 16);
            QVERIFY(!deals.contains(pictures));
            deals.append(pictures);
        }
    }

    // The chip that remembers the cards. All is 1 only when the last one is open
    {
        Example memory("memory-cards/memory", 2);
        const auto switches = memory.all(ElementType::InputSwitch); // Not New, Clock, Turn, and bits 1, 2, 4 and 8 of the card
        QCOMPARE(static_cast<int>(switches.size()), 7);
        auto *notNew = switches.at(0);
        auto *clock = switches.at(1);
        const QList<GraphicElement *> card{switches.at(6), switches.at(5), switches.at(4), switches.at(3)};
        auto *closed = memory.labeled("Closed");
        auto *all = memory.labeled("All");
        QList<GraphicElement *> lights;
        for (int i = 0; i < 16; ++i) {
            lights.append(memory.labeled(QString("Card %1").arg(i)));
        }
        const auto open = [&] {
            int count = 0;
            for (auto *light : std::as_const(lights)) {
                count += Example::value(light);
            }
            return count;
        };
        memory.set(switches.at(2), true);
        for (int i = 0; i < 16; ++i) {
            memory.set(card, i);
            QCOMPARE(Example::value(closed), 1);
            memory.pulse(clock);
            QCOMPARE(Example::value(closed), 0);
            QCOMPARE(Example::value(lights.at(i)), 1);
            QCOMPARE(open(), i + 1);
            QCOMPARE(Example::value(all), int(i == 15));
        }
        memory.set(card, 9);
        memory.pulse(clock); // An open card turns back
        QCOMPARE(Example::value(lights.at(9)), 0);
        QCOMPARE(open(), 15);
        QCOMPARE(Example::value(all), 0);
        memory.set(notNew, false);
        QCOMPARE(open(), 0);
    }

    // The chip that counts the tries, and the time, stops at 99
    {
        Example count("memory-cards/count", 2);
        const auto switches = count.all(ElementType::InputSwitch); // Not Clear, Clock and Count
        const auto lights = count.all(ElementType::Led); // Bits 8, 4, 2 and 1 of the tens, and of the ones
        QCOMPARE(static_cast<int>(switches.size()), 3);
        QCOMPARE(static_cast<int>(lights.size()), 8);
        count.set(switches.at(2), true);
        for (int turn = 0; turn < 102; ++turn) {
            const int number = qMin(turn, 99);
            QCOMPARE(Example::values(lights), bits(number / 10, 4) + bits(number % 10, 4));
            count.pulse(switches.at(1));
        }
    }

    // One update for each change of the clock. It is what the app does while its clock catches up, after a moment in which the
    // PC stopped, and the steps of a turn must stay right then too
    Example example("memory-cards/memory-cards", 1);
    auto *clock = example.all(ElementType::Clock).first();
    auto cards = example.all(ElementType::InputButton); // The 16 cards, from the top left, and New game
    QCOMPARE(static_cast<int>(cards.size()), 17);
    auto *newGame = cards.takeLast();
    QList<GraphicElement *> covers;
    QList<GraphicElement *> pictures;
    for (auto *light : example.all(ElementType::Led)) {
        if (light->inputSize() == 4) {
            pictures.append(light);
        } else {
            covers.append(light);
        }
    }
    QCOMPARE(static_cast<int>(covers.size()), 16);
    QCOMPARE(static_cast<int>(pictures.size()), 19); // The sign, the 16 pictures and the two digits of the tries
    auto *sign = pictures.takeFirst();
    auto *ones = pictures.takeLast();
    auto *tens = pictures.takeLast();
    const QString keys = "1234QWERASDFZXCV";
    for (int i = 0; i < 16; ++i) { // Each button is over its card
        QCOMPARE(cards.at(i)->trigger().toString(), QString(keys.at(i)));
        QCOMPARE(cards.at(i)->pos(), covers.at(i)->pos());
        QCOMPARE(cards.at(i)->pos(), pictures.at(i)->pos());
    }

    // The table: # is an open card
    const auto table = [&] {
        QString cardsNow;
        for (auto *cover : std::as_const(covers)) {
            const int value = Example::value(cover);
            cardsNow.append(value == 1 ? "#" : value == 0 ? "." : "?");
        }
        return cardsNow;
    };
    const auto open = [](const QList<int> &places) {
        QString cardsNow(16, QLatin1Char('.'));
        for (const int place : places) {
            cardsNow.replace(place, 1, QLatin1Char('#'));
        }
        return cardsNow;
    };
    const auto digit = [](GraphicElement *light) {
        int number = 0;
        for (int port = 0; port < 4; ++port) {
            number = 2 * number + Example::value(light, port);
        }
        return number;
    };
    const auto tries = [&] { return 10 * digit(tens) + digit(ones); };
    // What the sign says. Its inputs are All, Same, Second and Look
    const auto says = [&] {
        if (Example::value(sign, 3) == 1) {
            return QString(Example::value(sign, 1) == 1 ? "same" : "different");
        }
        return QString(Example::value(sign, 2) == 1 ? "second" : Example::value(sign, 0) == 1 ? "end" : "first");
    };
    const auto pass = [&](const int turns) {
        for (int turn = 0; turn < turns; ++turn) {
            example.pulse(clock);
        }
    };
    const auto change = [&](GraphicElement *button, const bool down) {
        example.set(button, down);
        example.set(clock, false); // One more update. Without it, the card would open one turn later
    };
    const auto press = [&](const QList<int> &places, const int turns) {
        for (const int place : places) {
            change(cards.at(place), true);
        }
        pass(turns);
        for (const int place : places) {
            change(cards.at(place), false);
        }
    };

    // Ready to play when it opens. All the pictures get the same deal
    pass(1);
    QCOMPARE(table(), open({}));
    QCOMPARE(says(), QString("first"));
    QCOMPARE(tries(), 0);
    for (auto *picture : std::as_const(pictures)) {
        QCOMPARE(digit(picture), 1);
    }
    const Values deal = deals.at(1);
    const auto pair = static_cast<int>(deal.indexOf(deal.at(0), 1)); // The card with the same picture as the first one
    QVERIFY(pair > 0);
    const int other = (deal.at(1) == deal.at(0)) ? 2 : 1;

    // One press opens one card, and the same card again does nothing
    press({0}, 3);
    QCOMPARE(table(), open({0}));
    QCOMPARE(says(), QString("second"));
    pass(2);
    press({0}, 1);
    pass(2);
    QCOMPARE(table(), open({0}));
    QCOMPARE(says(), QString("second"));
    QCOMPARE(tries(), 0);

    // A very short click opens the second card. It is another picture, so both turn back after one second
    press({other}, 0);
    pass(1);
    QCOMPARE(table(), open({0, other}));
    QCOMPARE(says(), QString("different"));
    QCOMPARE(tries(), 1);
    pass(2);
    change(cards.at(pair), true); // A third card does not open, now or later
    pass(48);
    QCOMPARE(table(), open({0, other}));
    pass(1);
    QCOMPARE(table(), open({other}));
    pass(1);
    QCOMPARE(table(), open({}));
    pass(2);
    QCOMPARE(table(), open({}));
    QCOMPARE(says(), QString("first"));
    change(cards.at(pair), false);
    pass(2);

    // A pair stays open
    press({0}, 1);
    pass(2);
    press({pair}, 1);
    QCOMPARE(says(), QString("same"));
    QCOMPARE(tries(), 2);
    pass(50);
    QCOMPARE(says(), QString("same"));
    pass(3);
    QCOMPARE(says(), QString("first"));
    QCOMPARE(table(), open({0, pair}));
    press({pair}, 1); // A found card does nothing
    pass(2);
    QCOMPARE(table(), open({0, pair}));
    QCOMPARE(says(), QString("first"));

    // New game closes all the cards at once, and even a very short press changes their order
    change(newGame, true);
    QCOMPARE(table(), open({}));
    QCOMPARE(tries(), 0);
    change(newGame, false);
    pass(1);
    QCOMPARE(digit(pictures.first()), 2);
    change(newGame, true);
    pass(4);
    change(newGame, false);
    pass(1);
    QCOMPARE(digit(pictures.first()), 7);
    QCOMPARE(table(), open({}));

    // Two buttons at the same moment: cards 1 and 2 make the number 3, which is not pressed. Cards 1 and 3 make 3 too
    press({1, 2}, 1);
    pass(2);
    QCOMPARE(table(), open({}));
    press({1, 3}, 1);
    pass(2);
    QCOMPARE(table(), open({3}));
    QCOMPARE(says(), QString("second"));

    // New game works in the middle of a turn too
    change(newGame, true);
    change(newGame, false);
    pass(1);
    QCOMPARE(table(), open({}));
    QCOMPARE(says(), QString("first"));
}
