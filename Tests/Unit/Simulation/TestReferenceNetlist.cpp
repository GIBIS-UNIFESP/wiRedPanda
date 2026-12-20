// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Simulation/TestReferenceNetlist.h"

#include <functional>
#include <memory>

#include <QBuffer>
#include <QFile>
#include <QTemporaryDir>
#include <QTest>
#include <QVersionNumber>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/PandaFile.h"
#include "Tests/Common/RandomCircuit.h"
#include "Tests/Common/ReferenceNetlist.h"
#include "Tests/Common/TestUtils.h"

namespace {

Element *make(const ElementType type)
{
    return ElementFactory::buildElement(type);
}

Element *node(const WirelessMode mode, const QString &label)
{
    auto *element = make(ElementType::Node);
    WirelessNode::setMode(*element, mode);
    element->setLabel(label);
    return element;
}

/// Saves the circuit \a build makes as the IC file \a name in \a dir, and returns its path.
QString saveDefinition(const QString &dir, const QString &name, const std::function<void(CircuitBuilder &)> &build)
{
    WorkSpace workspace;
    workspace.scene()->setContextDir(dir);
    CircuitBuilder builder(workspace.scene());
    build(builder);
    const QString path = dir + '/' + name + ".panda";
    workspace.save(path);
    return path;
}

/// Adds to \a builder an instance of the IC file \a path, loaded from \a dir.
IC *instance(CircuitBuilder &builder, const QString &path, const QString &dir)
{
    auto *ic = new IC();
    ic->loadFile(path, dir);
    builder.addElement(ic);
    return ic;
}

/// Two switches into an And, its output into an LED: the definition the IC tests instance.
void buildAndBlock(CircuitBuilder &builder)
{
    // The first switch lies below the second, so the pin order, which is by position, puts the second switch first
    auto *first = make(ElementType::InputSwitch);
    first->setPos(QPointF(0, 100));
    auto *second = make(ElementType::InputSwitch);
    second->setPos(QPointF(0, 0));
    auto *gate = make(ElementType::And);
    auto *led = make(ElementType::Led);
    builder.add(first, second, gate, led);
    builder.connect(first, 0, gate, 0);
    builder.connect(second, 0, gate, 1);
    builder.connect(gate, 0, led, 0);
}

} // namespace

void TestReferenceNetlist::testJunctionChainReadsTheSource()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *input = make(ElementType::InputSwitch);
    auto *first = node(WirelessMode::None, {});
    auto *second = node(WirelessMode::None, {});
    auto *led = make(ElementType::Led);
    builder.add(input, first, second, led);
    builder.connect(input, 0, first, 0);
    builder.connect(first, 0, second, 0);
    builder.connect(second, 0, led, 0);

    const ReferenceNetlist netlist(workspace->scene());
    const NetDriver driver = netlist.driver(led, 0);
    QVERIFY(driver.kind == NetKind::Slot);
    QCOMPARE(driver.element, input);
    QCOMPARE(driver.port, 0);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testUnconnectedInputReadsTheDefault()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *input = make(ElementType::InputSwitch);
    auto *gate = make(ElementType::And);
    builder.add(input, gate);
    builder.connect(input, 0, gate, 0);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(gate, 0).kind == NetKind::Slot);
    const NetDriver open = netlist.driver(gate, 1);
    QVERIFY(open.kind == NetKind::Default);
    QCOMPARE(open.status, gate->inputPort(1)->defaultValue());
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testTwoWiresIntoAnInputReadError()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *first = make(ElementType::InputSwitch);
    auto *second = make(ElementType::InputSwitch);
    auto *led = make(ElementType::Led);
    builder.add(first, second, led);
    builder.connect(first, 0, led, 0);
    builder.connect(second, 0, led, 0);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(led, 0).kind == NetKind::Error);
    QCOMPARE(netlist.errorNets(), 1);
}

void TestReferenceNetlist::testReceiverReadsItsTransmitter()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *input = make(ElementType::InputSwitch);
    auto *transmitter = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
    auto *led = make(ElementType::Led);
    builder.add(input, transmitter, receiver, led);
    builder.connect(input, 0, transmitter, 0);
    builder.connect(receiver, 0, led, 0);

    const ReferenceNetlist netlist(workspace->scene());
    const NetDriver driver = netlist.driver(led, 0);
    QVERIFY(driver.kind == NetKind::Slot);
    QCOMPARE(driver.element, input);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testDuplicatedChannelReadsError()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *first = make(ElementType::InputSwitch);
    auto *second = make(ElementType::InputSwitch);
    auto *firstTx = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *secondTx = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
    auto *otherReceiver = node(WirelessMode::Rx, QStringLiteral("a"));
    auto *led = make(ElementType::Led);
    auto *otherLed = make(ElementType::Led);
    builder.add(first, second, firstTx, secondTx, receiver, otherReceiver, led, otherLed);
    builder.connect(first, 0, firstTx, 0);
    builder.connect(second, 0, secondTx, 0);
    builder.connect(receiver, 0, led, 0);
    builder.connect(otherReceiver, 0, otherLed, 0);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(led, 0).kind == NetKind::Error);
    QVERIFY(netlist.driver(otherLed, 0).kind == NetKind::Error);
    // Both transmitters' label is one net, warned once however many receivers read it: two receivers here.
    QCOMPARE(netlist.errorNets(), 1);
}

void TestReferenceNetlist::testEmptyLabelIsNoChannel()
{
    // A transmitter and a receiver with an empty label are on no channel (§2.2): the receiver reads Unknown, as one with
    // no transmitter does, and two transmitters with an empty label are no duplicated channel
    for (const int transmitters : {1, 2}) {
        auto workspace = TestUtils::createWorkspace();
        CircuitBuilder builder(workspace->scene());
        auto *receiver = node(WirelessMode::Rx, {});
        auto *led = make(ElementType::Led);
        builder.add(receiver, led);
        builder.connect(receiver, 0, led, 0);
        for (int index = 0; index < transmitters; ++index) {
            auto *input = make(ElementType::InputSwitch);
            auto *transmitter = node(WirelessMode::Tx, {});
            builder.add(input, transmitter);
            builder.connect(input, 0, transmitter, 0);
        }

        const ReferenceNetlist netlist(workspace->scene());
        QVERIFY2(netlist.driver(led, 0).kind == NetKind::Unknown, qPrintable(QString::number(transmitters)));
        QCOMPARE(netlist.errorNets(), 0);
    }
}

void TestReferenceNetlist::testWiredReceiverReadsError()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *input = make(ElementType::InputSwitch);
    auto *other = make(ElementType::InputSwitch);
    auto *transmitter = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
    auto *led = make(ElementType::Led);
    builder.add(input, other, transmitter, receiver, led);
    builder.connect(input, 0, transmitter, 0);
    builder.connect(other, 0, receiver, 0);
    builder.connect(receiver, 0, led, 0);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(led, 0).kind == NetKind::Error);
    QCOMPARE(netlist.errorNets(), 1);
}

void TestReferenceNetlist::testAliasLoopReadsUnknown()
{
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *first = node(WirelessMode::None, {});
    auto *second = node(WirelessMode::None, {});
    auto *led = make(ElementType::Led);
    builder.add(first, second, led);
    builder.connect(first, 0, second, 0);
    builder.connect(second, 0, first, 0);
    builder.connect(second, 0, led, 0);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(led, 0).kind == NetKind::Unknown);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testOrderDoesNotChangeTheDrivers()
{
    // The same circuit, its elements added in reverse: each LED reads the same kind of driver either way.
    auto describe = [](const bool reverse) {
        auto workspace = TestUtils::createWorkspace();
        CircuitBuilder builder(workspace->scene());
        auto *input = make(ElementType::InputSwitch);
        auto *transmitter = node(WirelessMode::Tx, QStringLiteral("a"));
        auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
        auto *junction = node(WirelessMode::None, {});
        auto *led = make(ElementType::Led);
        auto *other = make(ElementType::Led);
        if (reverse) {
            builder.add(other, led, junction, receiver, transmitter, input);
        } else {
            builder.add(input, transmitter, receiver, junction, led, other);
        }
        builder.connect(input, 0, transmitter, 0);
        builder.connect(receiver, 0, junction, 0);
        builder.connect(junction, 0, led, 0);
        const ReferenceNetlist netlist(workspace->scene());
        QStringList kinds;
        for (Element *element : {led, other}) {
            const NetDriver driver = netlist.driver(element, 0);
            kinds << QString::number(static_cast<int>(driver.kind));
            if (driver.element) {
                kinds << QString::number(driver.element->elementType() == ElementType::InputSwitch ? 1 : 0);
            }
        }
        return kinds.join(',');
    };
    QCOMPARE(describe(true), describe(false));
    // Each entry is a driver's kind, then its element's type when it has one: led is driven by the switch through the
    // channel (Slot, InputSwitch), other is unconnected (Unknown, with no element)
    QCOMPARE(describe(false), QStringLiteral("0,1,2"));
}

void TestReferenceNetlist::testIcOutputReadsItsInsideDriver()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);

    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *first = make(ElementType::InputSwitch);
    auto *second = make(ElementType::InputSwitch);
    auto *ic = instance(builder, path, dir.path());
    auto *out = make(ElementType::Led);
    builder.add(first, second, out);
    builder.connect(first, 0, ic, 0);
    builder.connect(second, 0, ic, 1);
    builder.connect(ic, 0, out, 0);

    const ReferenceNetlist netlist(workspace->scene());
    const NetDriver driver = netlist.driver(out, 0);
    QVERIFY(driver.kind == NetKind::Slot);
    // The driver is the And inside the IC, not any element of the instance.
    QVERIFY(driver.element != ic);
    QVERIFY(driver.element->elementType() == ElementType::And);
    // The IC's pin 0 is the switch inside it that lies higher, the second, so the And's input 0, which is the first
    // switch inside, reads the outside switch on pin 1, which is the second: the pins cross
    const NetDriver inputZero = netlist.driver(driver.element, 0);
    QVERIFY(inputZero.kind == NetKind::Slot);
    QCOMPARE(inputZero.element, second);
    const NetDriver inputOne = netlist.driver(driver.element, 1);
    QVERIFY(inputOne.kind == NetKind::Slot);
    QCOMPARE(inputOne.element, first);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testIcInputsReadTheOutsideDrivers()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);

    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *first = make(ElementType::InputSwitch);
    auto *ic = instance(builder, path, dir.path());
    auto *out = make(ElementType::Led);
    builder.add(first, out);
    builder.connect(first, 0, ic, 0);
    builder.connect(ic, 0, out, 0);

    // Pin 1 is left open. Pin 1 is the first switch inside, which feeds the And's input 0, so that input reads that
    // switch's level, off; the outside switch on pin 0 feeds the And's input 1.
    const ReferenceNetlist netlist(workspace->scene());
    const NetDriver driver = netlist.driver(out, 0);
    QVERIFY(driver.kind == NetKind::Slot);
    const NetDriver open = netlist.driver(driver.element, 0);
    QVERIFY(open.kind == NetKind::Default);
    QCOMPARE(open.status, Status::Inactive);
    const NetDriver wired = netlist.driver(driver.element, 1);
    QVERIFY(wired.kind == NetKind::Slot);
    QCOMPARE(wired.element, first);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testUnconnectedIcInputReadsItsInnerLevel()
{
    // Each input element inside drives an LED inside, one row each, so input pin k and output pin k are one row: a
    // switch on, a switch off, a button, a rotary of three outputs at its last position, and a clock
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("levels"), [](CircuitBuilder &builder) {
        auto *on = make(ElementType::InputSwitch);
        on->setOn(true);
        auto *off = make(ElementType::InputSwitch);
        auto *button = make(ElementType::InputButton);
        auto *rotary = make(ElementType::InputRotary);
        TestUtils::applyPortCounts(rotary, -1, 3);
        rotary->setOn(true, 2);
        auto *clock = make(ElementType::Clock);
        const QVector<std::pair<Element *, int>> rows = {{on, 0},     {off, 0},    {button, 0}, {rotary, 0},
                                                         {rotary, 1}, {rotary, 2}, {clock, 0}};
        builder.add(on, off, button, rotary, clock);
        on->setPos(QPointF(0, 0));
        off->setPos(QPointF(0, 100));
        button->setPos(QPointF(0, 200));
        rotary->setPos(QPointF(0, 300));
        clock->setPos(QPointF(0, 600));
        for (int row = 0; row < rows.size(); ++row) {
            auto *led = make(ElementType::Led);
            builder.add(led);
            led->setPos(QPointF(200, (row < 6) ? (100 * row) : 600));
            builder.connect(rows.at(row).first, rows.at(row).second, led, 0);
        }
    });

    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *ic = instance(builder, path, dir.path());
    QCOMPARE(ic->inputSize(), 7);
    QCOMPARE(ic->outputSize(), 7);
    const QVector<Status> expected = {Status::Active,   Status::Inactive, Status::Inactive, Status::Inactive,
                                      Status::Inactive, Status::Active,   Status::Unknown};
    QVector<Element *> leds;
    for (int pin = 0; pin < ic->outputSize(); ++pin) {
        auto *led = make(ElementType::Led);
        builder.add(led);
        builder.connect(ic, pin, led, 0);
        leds.append(led);
        // Every pin is left open, and its port's default is made to differ from what the pin reads, so a reading of the
        // default fails
        ic->inputPort(pin)->setDefaultStatus((expected.at(pin) == Status::Active) ? Status::Inactive : Status::Active);
    }

    const ReferenceNetlist netlist(workspace->scene());
    for (int pin = 0; pin < leds.size(); ++pin) {
        const NetDriver driver = netlist.driver(leds.at(pin), 0);
        QVERIFY2(driver.kind == NetKind::Default, qPrintable(QString::number(pin)));
        QCOMPARE(driver.status, expected.at(pin));
    }
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testWirelessIsPerScope()
{
    // The block sends its input on channel "a" and receives it back on "a" inside itself: its LED reads its own input.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("channel-block"), [](CircuitBuilder &builder) {
        auto *input = make(ElementType::InputSwitch);
        auto *transmitter = node(WirelessMode::Tx, QStringLiteral("a"));
        auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
        auto *led = make(ElementType::Led);
        builder.add(input, transmitter, receiver, led);
        builder.connect(input, 0, transmitter, 0);
        builder.connect(receiver, 0, led, 0);
    });

    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *outer = make(ElementType::InputSwitch);
    auto *outerTransmitter = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *ic = instance(builder, path, dir.path());
    auto *out = make(ElementType::Led);
    builder.add(outer, outerTransmitter, out);
    builder.connect(outer, 0, ic, 0);
    builder.connect(outer, 0, outerTransmitter, 0);
    builder.connect(ic, 0, out, 0);

    // The outer transmitter on "a" is not a second driver of the inside receiver's channel: each scope has its own.
    const ReferenceNetlist netlist(workspace->scene());
    const NetDriver driver = netlist.driver(out, 0);
    QVERIFY(driver.kind == NetKind::Slot);
    QCOMPARE(driver.element, outer);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testReaderAgreesWithTheLoader()
{
    // The second reader and the app's loader read the same building blocks: each pin count the reader finds is the one
    // the loader gives the IC, on both sides
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QStringList files = buildingBlockFiles(dir.path());
    QVERIFY(!files.isEmpty());
    for (const QString &file : files) {
        QFile input(file);
        QVERIFY(input.open(QIODevice::ReadOnly));
        const auto read = readPandaFile(input.readAll());
        QVERIFY2(read.has_value(), qPrintable(file));

        auto ic = std::make_unique<IC>();
        ic->loadFile(file, dir.path());
        QCOMPARE(read->pinOrder(true).size(), static_cast<qsizetype>(ic->inputSize()));
        QCOMPARE(read->pinOrder(false).size(), static_cast<qsizetype>(ic->outputSize()));

        // Each input pin is named by its boundary element's label, in the file's pin order. The loader keeps only a
        // proxy node for that element, so its type and parameters are not visible here; the label is
        const QVector<quint64> order = read->pinOrder(true);
        for (qsizetype i = 0; i < order.size(); ++i) {
            const PandaElement *owner = nullptr;
            for (const PandaElement &element : read->elements) {
                if (element.outputKeys.contains(order.at(i))) {
                    owner = &element;
                }
            }
            QVERIFY2(owner, qPrintable(file));
            if (!owner->label.isEmpty()) {
                QVERIFY2(ic->inputPort(static_cast<int>(i))->sourceName().startsWith(owner->label), qPrintable(file));
            }
        }
    }
}

void TestReferenceNetlist::testPinOrderFallsBackToPositions()
{
    // A file without a saved order gives its pins by position: the switch that lies higher is the first pin
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);
    QFile input(path);
    QVERIFY(input.open(QIODevice::ReadOnly));
    auto read = readPandaFile(input.readAll());
    QVERIFY(read.has_value());

    read->metadata.remove(QStringLiteral("inputOrder"));
    const QVector<quint64> order = read->pinOrder(true);
    QCOMPARE(order.size(), 2);
    const PandaElement *higher = nullptr;
    for (const PandaElement &element : read->elements) {
        if ((element.type == ElementType::InputSwitch) && (element.pos.y() == 0)) {
            higher = &element;
        }
    }
    QVERIFY(higher);
    QCOMPARE(order.first(), higher->outputKeys.first());
}

void TestReferenceNetlist::testTruncatedFileIsRefused()
{
    // A file cut short ends its payload's zlib stream early: the reader refuses it rather than reading past the end
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);
    QFile input(path);
    QVERIFY(input.open(QIODevice::ReadOnly));
    const QByteArray bytes = input.readAll();
    QVERIFY(readPandaFile(bytes).has_value());
    QVERIFY(!readPandaFile(bytes.left(bytes.size() / 2)).has_value());
    QVERIFY(!readPandaFile(bytes.left(bytes.size() - 1)).has_value());
}

void TestReferenceNetlist::testUnknownElementTypeIsRefused()
{
    // The first element's type, rewritten to a number no type has, in a file that is otherwise the writer's own
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);
    QFile input(path);
    QVERIFY(input.open(QIODevice::ReadOnly));
    const QByteArray bytes = input.readAll();

    // The header holds the magic number and the revision; the payload is the zlib stream the writer compressed
    QBuffer buffer;
    buffer.setData(bytes);
    buffer.open(QIODevice::ReadOnly);
    QDataStream header(&buffer);
    header.setVersion(QDataStream::Qt_5_12);
    quint32 magic = 0;
    QVersionNumber version;
    header >> magic >> version;
    QByteArray payload = qUncompress(buffer.readAll());
    QVERIFY(!payload.isEmpty());

    // The element tag is an int of the element's item type, then the type, a quint64 that the writer makes eight bytes
    const QByteArray tag = QByteArray::fromHex("00010003");
    const qsizetype at = payload.indexOf(tag);
    QVERIFY(at >= 0);
    const QByteArray unknown = QByteArray::fromHex("00000000000003e7");
    payload.replace(at + tag.size(), unknown.size(), unknown);

    QByteArray rebuilt;
    QDataStream out(&rebuilt, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_12);
    out << magic << FormatRev::current;
    rebuilt.append(qCompress(payload));
    QVERIFY(readPandaFile(bytes).has_value());
    QVERIFY(!readPandaFile(rebuilt).has_value());
}

void TestReferenceNetlist::testReaderSurvivesCorruptFiles()
{
    // Adversarial bytes: a seeded generator flips, drops and inserts bytes of a real file. The reader must return
    // either nothing or a file whose pins can be read; a crash or a hang fails the test by stopping the process.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("and-block"), buildAndBlock);
    QFile input(path);
    QVERIFY(input.open(QIODevice::ReadOnly));
    const QByteArray original = input.readAll();
    QVERIFY(readPandaFile(original).has_value());

    quint32 state = 0x2545F491U;
    const auto next = [&state]() {
        state = state * 1664525U + 1013904223U;
        return state >> 8;
    };
    int accepted = 0;
    for (int round = 0; round < 3000; ++round) {
        QByteArray bytes = original;
        const int edits = 1 + static_cast<int>(next() % 4);
        for (int edit = 0; edit < edits && !bytes.isEmpty(); ++edit) {
            const auto at = static_cast<qsizetype>(next() % static_cast<quint32>(bytes.size()));
            switch (next() % 3) {
            case 0:
                bytes[at] = static_cast<char>(next() & 0xFF);
                break;
            case 1:
                bytes.remove(at, 1 + static_cast<qsizetype>(next() % 8));
                break;
            default:
                bytes.insert(at, static_cast<char>(next() & 0xFF));
                break;
            }
        }
        const auto read = readPandaFile(bytes);
        if (read) {
            ++accepted;
            // Whatever it accepts, its pin orders are readable
            (void)read->pinOrder(true);
            (void)read->pinOrder(false);
        }
    }
    // Most corruptions are refused; some change only payload bytes the reader does not check
    QVERIFY(accepted < 3000);

    // The compressed bytes mostly fail to inflate, so the record parser is fuzzed on the payload itself: each mutation
    // is inflated, changed, and compressed again under the writer's header, so the reader reaches its records
    QBuffer buffer;
    buffer.setData(original);
    buffer.open(QIODevice::ReadOnly);
    QDataStream header(&buffer);
    header.setVersion(QDataStream::Qt_5_12);
    quint32 magic = 0;
    QVersionNumber version;
    header >> magic >> version;
    const QByteArray payload = qUncompress(buffer.readAll());
    QVERIFY(!payload.isEmpty());
    int parsed = 0;
    for (int round = 0; round < 3000; ++round) {
        QByteArray changed = payload;
        const int edits = 1 + static_cast<int>(next() % 3);
        for (int edit = 0; edit < edits && !changed.isEmpty(); ++edit) {
            const auto at = static_cast<qsizetype>(next() % static_cast<quint32>(changed.size()));
            changed[at] = static_cast<char>(next() & 0xFF);
        }
        QByteArray rebuilt;
        QDataStream out(&rebuilt, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_5_12);
        out << magic << FormatRev::current;
        rebuilt.append(qCompress(changed));
        std::optional<PandaFile> read;
        try {
            read = readPandaFile(rebuilt);
        } catch (const std::exception &error) {
            qWarning("round %d threw: %s", round, error.what());
            QFAIL("reader threw");
        }
        if (read) {
            ++parsed;
            (void)read->pinOrder(true);
            (void)read->pinOrder(false);
        }
    }
    // Single-byte changes to the payload leave most of it parsable, so a reader that rejects every payload fails here
    QVERIFY(parsed > 0);
    qInfo("payload fuzz: %d of 3000 accepted; byte fuzz: %d of 3000 accepted", parsed, accepted);
}

void TestReferenceNetlist::testSelfContainingIcTerminates()
{
    // A file that holds an IC of itself, made on disk the way a user could: the file is saved, an instance of it is
    // placed in a circuit, and then the file is saved again with that instance inside it. The reference must end, and
    // count the loop, not recurse until the stack is gone.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = saveDefinition(dir.path(), QStringLiteral("loop"), [](CircuitBuilder &builder) {
        auto *input = make(ElementType::InputSwitch);
        auto *led = make(ElementType::Led);
        builder.add(input, led);
        builder.connect(input, 0, led, 0);
    });

    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *top = instance(builder, path, dir.path());
    auto *drive = make(ElementType::InputSwitch);
    auto *out = make(ElementType::Led);
    builder.add(drive, out);
    builder.connect(drive, 0, top, 0);
    builder.connect(top, 0, out, 0);

    // The file now holds an instance of itself
    WorkSpace inner;
    inner.scene()->setContextDir(dir.path());
    CircuitBuilder innerBuilder(inner.scene());
    auto *loop = new IC();
    loop->loadFile(path, dir.path());
    innerBuilder.addElement(loop);
    inner.save(path);

    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.errorNets() >= 1);
}

void TestReferenceNetlist::testWirelessLoopReadsUnknown()
{
    // A transmitter fed by the receiver of its own channel: each reads the other, around one loop
    auto workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *transmitter = node(WirelessMode::Tx, QStringLiteral("a"));
    auto *receiver = node(WirelessMode::Rx, QStringLiteral("a"));
    auto *led = make(ElementType::Led);
    builder.add(transmitter, receiver, led);
    builder.connect(receiver, 0, transmitter, 0);
    builder.connect(receiver, 0, led, 0);

    // The loop has no node in it, so it is a loop of aliases: Unknown, and no net with two drivers
    const ReferenceNetlist netlist(workspace->scene());
    QVERIFY(netlist.driver(led, 0).kind == NetKind::Unknown);
    QCOMPARE(netlist.errorNets(), 0);
}

void TestReferenceNetlist::testHugeMetadataLengthIsRefused()
{
    // A metadata key whose string claims about two gigabytes, with no bytes behind the claim: the reader must refuse
    // the file without allocating for the claim
    QByteArray payload;
    QDataStream out(&payload, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_12);
    out << quint32(1);            // one metadata entry
    out << quint32(0x7FFFFFF0);   // the key's length in bytes, and then nothing

    QByteArray bytes;
    QDataStream header(&bytes, QIODevice::WriteOnly);
    header.setVersion(QDataStream::Qt_5_12);
    header << quint32(0x57504346) << FormatRev::current;
    bytes.append(qCompress(payload));
    QVERIFY(!readPandaFile(bytes).has_value());
}
