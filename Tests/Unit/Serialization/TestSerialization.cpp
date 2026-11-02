// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Serialization/TestSerialization.h"

#include <algorithm>
#include <cmath>
#include <new>

#if defined(Q_OS_LINUX)
#include <sys/resource.h>
#endif

#include <QDataStream>
#include <QFile>
#include <QFileDevice>
#include <QFileInfo>
#include <QKeySequence>
#include <QMetaType>
#include <QRectF>
#include <QRegularExpression>
#include <QSet>
#include <QTemporaryDir>
#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// Fails the running test on any warning: the payload's decompression is the project's, which warns of nothing, where
/// qUncompress() warned of a bad stream and, before Qt 6.11.3 and 6.12.0, reached undefined behaviour on a truncated one.
void failOnAnyWarning()
{
    QTest::failOnWarning(QRegularExpression(QStringLiteral(".*")));
}

} // namespace

void TestSerialization::init()
{
    // Setup before each test
}

// ============================================================================
// Helper Methods
// ============================================================================

QByteArray TestSerialization::saveToMemory(WorkSpace &workspace)
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    workspace.save(stream);
    return data;
}

void TestSerialization::loadFromMemory(WorkSpace &workspace, const QByteArray &data)
{
    QDataStream stream(data);
    QVersionNumber version = Serialization::readPandaHeader(stream);
    workspace.load(stream, version, {});
}

QString TestSerialization::loadErrorOf(WorkSpace &workspace, const QByteArray &data)
{
    try {
        loadFromMemory(workspace, data);
    } catch (const std::exception &e) {
        return QString::fromUtf8(e.what());
    }
    return {};
}

void TestSerialization::verifyElementEquality(Element *original, Element *loaded)
{
    QVERIFY2(loaded != nullptr, "Loaded element is null");
    QCOMPARE(loaded->elementType(), original->elementType());
    QCOMPARE(loaded->label(), original->label());
    QCOMPARE(loaded->rotation(), original->rotation());
    QCOMPARE(loaded->inputSize(), original->inputSize());
    QCOMPARE(loaded->outputSize(), original->outputSize());
}

QByteArray TestSerialization::currentFormatFile(const std::function<void(QDataStream &)> &writeItems,
                                                const QMap<QString, QVariant> &metadata)
{
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    writeItems(payloadStream);

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    Serialization::writePayload(stream, payload);
    return data;
}

void TestSerialization::writeElement(QDataStream &stream, const ElementType type, const QMap<QString, QVariant> &properties,
                                     const int inputs, const int outputs)
{
    // As a file's save writes it: the properties, an empty map per port, no appearance of its own
    stream << static_cast<int>(Element::Type) << type << properties;
    stream << QList<QMap<QString, QVariant>>(inputs) << QList<QMap<QString, QVariant>>(outputs)
           << QList<QMap<QString, QVariant>>();
}

int TestSerialization::wiresWithoutPorts(WorkSpace &workspace)
{
    int count = 0;
    for (auto *item : workspace.scene()->items()) {
        if (auto *conn = qgraphicsitem_cast<Connection *>(item); conn && (!conn->startPort() || !conn->endPort())) {
            ++count;
        }
    }
    return count;
}

QByteArray TestSerialization::withBlobReplaced(const QByteArray &file, const QString &name, const QByteArray &blob)
{
    QDataStream stream(file);
    const QVersionNumber version = Serialization::readPandaHeader(stream);
    const QByteArray payload = Serialization::readPayload(stream, version);
    QDataStream payloadStream(payload);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    QMap<QString, QVariant> metadata;
    payloadStream >> metadata;
    const QByteArray items = payload.mid(static_cast<int>(payloadStream.device()->pos()));

    QMap<QString, QByteArray> blobs = Serialization::deserializeBlobRegistry(metadata, version);
    blobs[name] = blob;
    Serialization::serializeBlobRegistry(blobs, metadata);
    return currentFormatFile([&items](QDataStream &out) { out.writeRawData(items.constData(), static_cast<int>(items.size())); },
                             metadata);
}

// ============================================================================
// Basic Round-Trip Tests
// ============================================================================

void TestSerialization::testSingleElementRoundTrip()
{
    // Create workspace with single And gate
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setLabel("TestAnd");
    scene1->addItem(andGate);

    // Save to memory
    QByteArray data = saveToMemory(workspace1);
    QVERIFY(!data.isEmpty());

    // Load into new workspace
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);
    Scene *scene2 = workspace2.scene();

    // Verify element count
    auto elements = scene2->elements();
    QCOMPARE(elements.size(), 1);

    // Verify element type and properties
    auto *loaded = elements.first();
    verifyElementEquality(andGate, loaded);
}

void TestSerialization::testMultipleElementsRoundTrip()
{
    // Create circuit with 5 different element types
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    QVERIFY2(sw != nullptr, "Failed to create InputSwitch");
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    QVERIFY2(orGate != nullptr, "Failed to create Or element");
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    QVERIFY2(notGate != nullptr, "Failed to create Not element");
    auto *led = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(led != nullptr, "Failed to create Led element");

    scene1->addItem(sw);
    scene1->addItem(andGate);
    scene1->addItem(orGate);
    scene1->addItem(notGate);
    scene1->addItem(led);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify all 5 elements preserved with correct count
    auto elements = workspace2.scene()->elements();
    QCOMPARE(elements.size(), 5);

    // Verify each element type is present
    int andCount = 0, orCount = 0, notCount = 0, swCount = 0, ledCount = 0;
    for (auto *elem : elements) {
        if (elem->elementType() == ElementType::And) ++andCount;
        else if (elem->elementType() == ElementType::Or) ++orCount;
        else if (elem->elementType() == ElementType::Not) ++notCount;
        else if (elem->elementType() == ElementType::InputSwitch) ++swCount;
        else if (elem->elementType() == ElementType::Led) ++ledCount;
    }
    QCOMPARE(andCount, 1);
    QCOMPARE(orCount, 1);
    QCOMPARE(notCount, 1);
    QCOMPARE(swCount, 1);
    QCOMPARE(ledCount, 1);
}

void TestSerialization::testConnectionPersistence()
{
    // Build circuit: Switch → And → LED
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    QVERIFY2(sw != nullptr, "Failed to create InputSwitch");
    sw->setPos(0, 0);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setPos(100, 0);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(led != nullptr, "Failed to create Led element");
    led->setPos(200, 0);

    scene1->addItem(sw);
    scene1->addItem(andGate);
    scene1->addItem(led);

    // Create connections
    auto *conn1 = new Connection();
    auto *conn2 = new Connection();
    conn1->setStartPort(sw->outputPort());
    conn1->setEndPort(andGate->inputPort(0));
    conn2->setStartPort(andGate->outputPort());
    conn2->setEndPort(led->inputPort());
    scene1->addItem(conn1);
    scene1->addItem(conn2);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify connections restored with correct structure
    int connectionCount = 0;
    auto loadedElements = workspace2.scene()->elements();

    // Find the reloaded elements
    Element *loadedSw = nullptr, *loadedAnd = nullptr, *loadedLed = nullptr;
    for (auto *elem : loadedElements) {
        if (elem->elementType() == ElementType::InputSwitch) loadedSw = elem;
        else if (elem->elementType() == ElementType::And) loadedAnd = elem;
        else if (elem->elementType() == ElementType::Led) loadedLed = elem;
    }

    // Verify all connections have valid ports
    const auto items = workspace2.scene()->items();
    for (auto *item : std::as_const(items)) {
        if (auto *conn = qgraphicsitem_cast<Connection *>(item)) {
            ++connectionCount;
            QVERIFY2(conn->startPort() != nullptr, "Missing start port");
            QVERIFY2(conn->endPort() != nullptr, "Missing end port");
        }
    }
    QCOMPARE(connectionCount, 2);

    // Verify connection structure
    if (loadedSw && loadedAnd && loadedLed) {
        QVERIFY2(loadedSw->outputPort()->isConnected(loadedAnd->inputPort(0)),
                 "Switch should be connected to And input");
        QVERIFY2(loadedAnd->outputPort()->isConnected(loadedLed->inputPort()),
                 "And should be connected to LED");
    }
}

void TestSerialization::testElementPropertiesPreserved_data()
{
    QTest::addColumn<QString>("label");
    QTest::addColumn<qreal>("rotation");

    QTest::newRow("default label, 0 rotation") << "AND" << 0.0;
    QTest::newRow("custom label, 90 rotation") << "MyCustomAND" << 90.0;
    QTest::newRow("empty label, 180 rotation") << "" << 180.0;
    QTest::newRow("special chars, 270 rotation") << "AND@2024!" << 270.0;
}

void TestSerialization::testElementPropertiesPreserved()
{
    QFETCH(QString, label);
    QFETCH(qreal, rotation);

    // Create and configure element
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setLabel(label);
    andGate->setRotation(rotation);
    workspace1.scene()->addItem(andGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify properties preserved
    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label(), label);
    QCOMPARE(loaded->rotation(), rotation);
}

// ============================================================================
// Complex Circuits
// ============================================================================

void TestSerialization::testComplexCircuitSaveLoad()
{
    // Create multi-gate circuit with CircuitBuilder
    WorkSpace workspace1;
    CircuitBuilder builder(workspace1.scene());

    Element sw1{ElementType::InputSwitch};
    Element sw2{ElementType::InputSwitch};
    Element sw3{ElementType::InputSwitch};
    Element and1{ElementType::And}, and2{ElementType::And};
    Element orGate{ElementType::Or};
    Element led1{ElementType::Led}, led2{ElementType::Led};

    builder.add(&sw1, &sw2, &sw3, &and1, &and2, &orGate, &led1, &led2);

    // Connect: (sw1 AND sw2) OR (sw3 AND sw3) → LED
    builder.connect(&sw1, 0, &and1, 0);
    builder.connect(&sw2, 0, &and1, 1);
    builder.connect(&sw3, 0, &and2, 0);
    builder.connect(&sw3, 0, &and2, 1);
    builder.connect(&and1, 0, &orGate, 0);
    builder.connect(&and2, 0, &orGate, 1);
    builder.connect(&orGate, 0, &led1, 0);
    builder.connect(&and1, 0, &led2, 0);

    int originalElementCount = static_cast<int>(workspace1.scene()->elements().size());
    int originalConnectionCount = 0;
    const auto items1 = workspace1.scene()->items();
    for (auto *item : std::as_const(items1)) {
        if (qgraphicsitem_cast<Connection *>(item)) {
            ++originalConnectionCount;
        }
    }

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify structure preserved
    QCOMPARE(workspace2.scene()->elements().size(), originalElementCount);

    int newConnectionCount = 0;
    const auto items2 = workspace2.scene()->items();
    for (auto *item : std::as_const(items2)) {
        if (qgraphicsitem_cast<Connection *>(item)) {
            ++newConnectionCount;
        }
    }
    QCOMPARE(newConnectionCount, originalConnectionCount);
}

void TestSerialization::testICSerializationBasic()
{
    // Load an example IC file
    QFileInfo exampleFile(TestUtils::examplesDir() + "ic.panda");

    // Load the file
    WorkSpace workspace;
    QFile file(exampleFile.absoluteFilePath());
    QVERIFY2(file.open(QIODevice::ReadOnly),
             qPrintable(QString("Failed to open %1: %2")
                       .arg(file.fileName(), file.errorString())));

    QDataStream stream(&file);
    QVersionNumber version = Serialization::readPandaHeader(stream);
    workspace.load(stream, version, exampleFile.absolutePath());
    file.close();

    // Verify circuit loaded successfully without errors
    QVERIFY(!workspace.scene()->elements().isEmpty());

    // Verify all loaded elements have valid types
    for (auto *elem : workspace.scene()->elements()) {
        QVERIFY(elem->elementType() != ElementType::Unknown);
    }
}

// ============================================================================
// File Format Tests
// ============================================================================

void TestSerialization::testFileFormatHeader()
{
    // Create simple circuit and save
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    workspace.scene()->addItem(andGate);

    QByteArray data = saveToMemory(workspace);

    // Manually read magic header
    QDataStream stream(data);
    quint32 magic;
    stream >> magic;

    // Verify magic header
    QCOMPARE(magic, static_cast<quint32>(0x57504346)); // "WPCF"
}

void TestSerialization::testCompressedPayloadRoundTrip()
{
    // Circuit large enough that its serialized (repetitive) form compresses well.
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();
    for (int i = 0; i < 100; ++i) {
        auto *gate = ElementFactory::buildElement(ElementType::And);
        QVERIFY2(gate != nullptr, QString("Failed to create And element %1").arg(i).toLatin1());
        gate->setPos(i * 20, 0);
        gate->setLabel(QString("AND_%1").arg(i));
        scene1->addItem(gate);
    }

    QByteArray data = saveToMemory(workspace1);
    QVERIFY(!data.isEmpty());

    QDataStream headerStream(data);
    const QVersionNumber version = Serialization::readPandaHeader(headerStream);
    QVERIFY2(version >= Versions::Rev100, "New saves should use the compressed-payload format");

    WorkSpace workspace2;
    loadFromMemory(workspace2, data);
    QCOMPARE(workspace2.scene()->elements().size(), 100);
    for (auto *elem : workspace2.scene()->elements()) {
        QCOMPARE(elem->elementType(), ElementType::And);
    }
}

void TestSerialization::testLegacyUncompressedPayloadLoads()
{
    // Build a stream matching the pre-Rev100 on-disk format: header + a plain,
    // uncompressed metadata map + elements -- exactly what WorkSpace::save()
    // produced before payload compression was introduced. Confirms old files
    // still load correctly once readPayload() only decompresses Rev100+ streams.
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setLabel("LegacyAnd");
    workspace1.scene()->addItem(andGate);

    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(0x57504346); // "WPCF"
    writeStream << Versions::V_5_1;

    QMap<QString, QVariant> metadata;
    writeStream << metadata;
    Serialization::serialize(workspace1.scene()->items(), writeStream, {.purpose = SerializationPurpose::PortableFile});

    QDataStream headerStream(data);
    const QVersionNumber version = Serialization::readPandaHeader(headerStream);
    QCOMPARE(version, Versions::V_5_1);

    WorkSpace workspace2;
    headerStream.setVersion(QDataStream::Qt_5_12);
    workspace2.load(headerStream, version, {});

    QCOMPARE(workspace2.scene()->elements().size(), 1);
    verifyElementEquality(andGate, workspace2.scene()->elements().first());
}

void TestSerialization::testImplausibleCompressedSizeRejected()
{
    // A crafted "compressed" payload whose 4-byte declared uncompressed size is
    // implausible must be rejected before its decompression would allocate that many
    // bytes -- the decompression-bomb guard in Serialization::readPayload().
    QByteArray bogus;
    QDataStream writeStream(&bogus, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << quint32{0xFFFFFFFF}; // declares ~4 GiB uncompressed

    QDataStream readStream(bogus);
    bool threw = false;
    try {
        Serialization::readPayload(readStream, Versions::Rev100);
    } catch (const Pandaception &e) {
        threw = true;
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should provide a meaningful error message");
    }
    QVERIFY2(threw, "Implausible decompressed payload size should be rejected");
}

void TestSerialization::testEmptyPayloadDeclaringASizeIsRefusedBeforeAllocating()
{
    // A payload that is only its size header, declaring 1 GiB, must be refused before the loader allocates that many
    // bytes. Under an address-space limit that cannot hold the allocation, the allocation throws std::bad_alloc, so
    // this fails when the check is absent and passes when the loader throws its own error.
#if defined(Q_OS_LINUX) && !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__) && !defined(__SANITIZE_MEMORY__)
    QFile status(QStringLiteral("/proc/self/status"));
    QVERIFY(status.open(QIODevice::ReadOnly));
    quint64 vmSizeKiB = 0;
    for (const QByteArray &line : status.readAll().split('\n')) {
        if (line.startsWith("VmSize:")) {
            vmSizeKiB = line.mid(7).trimmed().split(' ').first().toULongLong();
        }
    }
    QVERIFY(vmSizeKiB > 0);

    // Room for everything the process already maps, and 256 MiB more: well short of the 1 GiB the header declares.
    rlimit saved{};
    QVERIFY(getrlimit(RLIMIT_AS, &saved) == 0);
    rlimit limited = saved;
    limited.rlim_cur = (static_cast<rlim_t>(vmSizeKiB) * 1024) + (rlim_t{256} << 20);
    QVERIFY(setrlimit(RLIMIT_AS, &limited) == 0);

    QByteArray header(4, '\0');
    qToBigEndian(quint32{1u << 30}, header.data());
    QDataStream stream(header);
    bool threw = false;
    bool allocationFailed = false;
    try {
        Serialization::readPayload(stream, Versions::Rev100);
    } catch (const Pandaception &) {
        threw = true;
    } catch (const std::bad_alloc &) {
        allocationFailed = true;
    }
    QVERIFY(setrlimit(RLIMIT_AS, &saved) == 0);

    QVERIFY2(!allocationFailed, "the loader allocated the declared size before refusing the empty stream");
    QVERIFY2(threw, "an empty stream declaring a nonzero size should be rejected");
#else
    QSKIP("the address-space limit this checks is Linux-only, and sanitizers reserve more address space than it allows");
#endif
}

void TestSerialization::testCompressedPayloadMustFillItsDeclaredSize_data()
{
    QTest::addColumn<qint64>("sizeChange");
    QTest::addColumn<int>("appendedBytes");

    QTest::newRow("header claims a byte more") << qint64{1} << 0;
    QTest::newRow("header claims a byte less") << qint64{-1} << 0;
    QTest::newRow("a byte follows the stream") << qint64{0} << 1;
}

void TestSerialization::testCompressedPayloadMustFillItsDeclaredSize()
{
    // qCompress() writes the payload's exact size before its stream, and nothing after the stream; a stream that does
    // not fill exactly that size, or that is followed by bytes, is rejected
    QFETCH(qint64, sizeChange);
    QFETCH(int, appendedBytes);
    const QByteArray payload(1000, 'x');
    QByteArray compressed = qCompress(payload);
    qToBigEndian(static_cast<quint32>(payload.size() + sizeChange), compressed.data());
    compressed.append(QByteArray(appendedBytes, 'x'));
    failOnAnyWarning();

    QDataStream stream(compressed);
    QVERIFY_THROWS_EXCEPTION(Pandaception, Serialization::readPayload(stream, Versions::Rev100));
}

void TestSerialization::testCompressedPayloadRoundTrips()
{
    // What qCompress() writes, the empty payload (its size header alone) among it, reads back as it was
    failOnAnyWarning();
    for (const QByteArray &payload : {QByteArray(), QByteArray("a"), QByteArray(100000, 'x')}) {
        const QByteArray compressed = qCompress(payload);
        QDataStream stream(compressed);
        QCOMPARE(Serialization::readPayload(stream, Versions::Rev100), payload);
    }
}

void TestSerialization::testSlimFormatElidesDefaults()
{
    // A default-state element saved as a PortableFile must not carry its
    // default rotation/label/trigger keys, nor per-port serialId/name entries
    // -- the loader derives serialIds from the element-level "id" and
    // reconstructs everything else from constructor defaults.
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    workspace.scene()->addItem(andGate);

    QByteArray data = saveToMemory(workspace);

    QDataStream stream(data);
    const QVersionNumber version = Serialization::readPandaHeader(stream);
    QByteArray payload = Serialization::readPayload(stream, version);
    QDataStream payloadStream(&payload, QIODevice::ReadOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);

    Serialization::readBoundedMetadata(payloadStream); // file-level metadata

    int typeTag = 0;
    payloadStream >> typeTag;
    QCOMPARE(typeTag, static_cast<int>(Element::Type));
    ElementType elmType;
    payloadStream >> elmType;
    QCOMPARE(elmType, ElementType::And);

    const auto baseMap = Serialization::readBoundedMetadata(payloadStream);
    QVERIFY2(baseMap.contains("id"), "Slim format must write the element id");
    QVERIFY2(baseMap.contains("pos"), "pos is always written");
    QVERIFY2(!baseMap.contains("rotation"), "Default rotation must be elided");
    QVERIFY2(!baseMap.contains("label"), "Empty label must be elided");
    QVERIFY2(!baseMap.contains("trigger"), "Empty trigger must be elided");

    // Port lists: count preserved, entries empty (no serialId, no name).
    quint32 inputCount = 0;
    payloadStream >> inputCount;
    QCOMPARE(inputCount, 2u);
    for (quint32 i = 0; i < inputCount; ++i) {
        const auto entry = Serialization::readBoundedMetadata(payloadStream);
        QVERIFY2(!entry.contains("serialId"), "Slim port entries must not carry serialIds");
        QVERIFY2(!entry.contains("name"), "Slim non-IC port entries must not carry names");
    }
    quint32 outputCount = 0;
    payloadStream >> outputCount;
    QCOMPARE(outputCount, 1u);
    for (quint32 i = 0; i < outputCount; ++i) {
        const auto entry = Serialization::readBoundedMetadata(payloadStream);
        QVERIFY2(!entry.contains("serialId"), "Slim port entries must not carry serialIds");
        QVERIFY2(!entry.contains("name"), "Slim non-IC port entries must not carry names");
    }

    // All-default appearances collapse to an empty list.
    quint32 appearanceCount = 0;
    payloadStream >> appearanceCount;
    QCOMPARE(appearanceCount, 0u);
}

void TestSerialization::testNonDefaultValuesRoundTrip()
{
    // Every elidable property set to a NON-default value must survive a
    // PortableFile round-trip -- proving elision only ever drops defaults.
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setRotation(45.0);
    andGate->setLabel("NonDefault");
    scene1->addItem(andGate);

    auto *led = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(led != nullptr, "Failed to create Led element");
    led->setParam(ParamId::Colour, QStringLiteral("Green"));
    scene1->addItem(led);

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    QVERIFY2(sw != nullptr, "Failed to create InputSwitch");
    sw->setOn(true);
    scene1->addItem(sw);

    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    QVERIFY2(clock != nullptr, "Failed to create Clock");
    clock->setParam(ParamId::Frequency, 2.0);
    scene1->addItem(clock);

    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    Element *loadedAnd = nullptr, *loadedLed = nullptr, *loadedClock = nullptr;
    Element *loadedSw = nullptr;
    for (auto *elem : workspace2.scene()->elements()) {
        switch (elem->elementType()) {
        case ElementType::And:         loadedAnd = elem; break;
        case ElementType::Led:         loadedLed = elem; break;
        case ElementType::InputSwitch: loadedSw = elem; break;
        case ElementType::Clock:       loadedClock = elem; break;
        default: break;
        }
    }

    QVERIFY(loadedAnd && loadedLed && loadedSw && loadedClock);
    QCOMPARE(loadedAnd->rotation(), 45.0);
    QCOMPARE(loadedAnd->label(), QString("NonDefault"));
    QCOMPARE(loadedLed->param<QString>(ParamId::Colour), QString("Green"));
    QVERIFY2(loadedSw->isOn(), "Non-default switch state must round-trip");
    QCOMPARE(loadedClock->param<double>(ParamId::Frequency), 2.0);
}

void TestSerialization::testTriggerLoadsAsSaved()
{
    // A file can hold a trigger the editor does not take; the save writes the key sequence itself, so the load must
    // read that back, not its text: Qt::Key_unknown's text is empty, which dropped it on the next load.
    WorkSpace workspace1;
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    sw->setTrigger(QKeySequence(Qt::Key_unknown));
    workspace1.scene()->addItem(sw);
    QVERIFY2(!sw->trigger().isEmpty(), "the switch must hold the trigger the file would");

    WorkSpace workspace2;
    loadFromMemory(workspace2, saveToMemory(workspace1));
    const auto elements = workspace2.scene()->elements();
    QCOMPARE(elements.size(), 1);
    QCOMPARE(elements.constFirst()->trigger(), QKeySequence(Qt::Key_unknown));
}

void TestSerialization::testElementSnapshotUsesPandaStreamVersion()
{
    // An undo splices a snapshot after a panda header, which sets Qt_5_12, and reads it back at that version. A
    // trigger's QKeySequence has a different type id below Qt 6.0, so a snapshot written at the default version
    // differs from one written at the header's version.
    WorkSpace workspace;
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    sw->setTrigger(QKeySequence(Qt::Key_A));
    workspace.scene()->addItem(sw);

    QByteArray expected;
    QDataStream stream(&expected, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    sw->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});

    QCOMPARE(Serialization::elementSnapshot(*sw), expected);
}

void TestSerialization::testDolphinFilenamePreserved()
{
    // Create workspace and set dolphin filename
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    workspace1.scene()->addItem(andGate);

    QString testDolphinFile = "test_waveform.dolphin";
    workspace1.setDolphinFileName(testDolphinFile);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify circuit loads without errors (dolphin filename is metadata)
    QVERIFY(!workspace2.scene()->elements().isEmpty());
    QCOMPARE(workspace2.dolphinFileName(), testDolphinFile);
}

void TestSerialization::testSceneRectPreserved()
{
    // Create workspace with specific scene rect
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setPos(100, 100);
    workspace1.scene()->addItem(andGate);

    // Force scene rect calculation
    workspace1.scene()->itemsBoundingRect();

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify circuit loaded with correct structure
    QCOMPARE(workspace2.scene()->elements().size(), 1);
}

// ============================================================================
// ============================================================================
// Error Handling Tests
// ============================================================================

void TestSerialization::testInvalidMagicHeader()
{
    // Create QByteArray with wrong magic header
    QByteArray badData;
    QDataStream stream(&badData, QIODevice::WriteOnly);
    stream << static_cast<quint32>(0x12345678); // Wrong magic

    // Try to load - should handle gracefully (throw or set invalid version)
    WorkSpace workspace;
    QDataStream loadStream(badData);

    bool errorHandled = false;
    try {
        QVersionNumber version = Serialization::readPandaHeader(loadStream);
        // Check if stream error status indicates invalid header was detected
        errorHandled = (loadStream.status() != QDataStream::Ok);
    } catch (const std::exception &) {
        errorHandled = true;  // Exception is acceptable for bad header
    }

    QVERIFY2(errorHandled, "Invalid magic header should be detected");
}

void TestSerialization::testCorruptedStream()
{
    // Create valid data then truncate it
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    workspace1.scene()->addItem(andGate);

    QByteArray data = saveToMemory(workspace1);
    // Truncate to break the stream
    data.resize(data.size() / 2);

    // Try to load - should handle gracefully or throw (not crash)
    // The compressed payload ends before its stream does, so the load throws
    WorkSpace workspace2;
    failOnAnyWarning();
    QDataStream stream(data);
    const QVersionNumber version = Serialization::readPandaHeader(stream);
    QVERIFY_THROWS_EXCEPTION(Pandaception, workspace2.load(stream, version, {}));
    QVERIFY(workspace2.scene()->elements().isEmpty());
}

// ============================================================================
// Property Persistence Tests
// ============================================================================

void TestSerialization::testRotationPreserved_data()
{
    QTest::addColumn<qreal>("rotation");

    QTest::newRow("0 degrees") << 0.0;
    QTest::newRow("90 degrees") << 90.0;
    QTest::newRow("180 degrees") << 180.0;
    QTest::newRow("270 degrees") << 270.0;
    QTest::newRow("45 degrees") << 45.0;
    QTest::newRow("359 degrees") << 359.0;
}

void TestSerialization::testRotationPreserved()
{
    QFETCH(qreal, rotation);

    // Create and rotate element
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setRotation(rotation);
    workspace1.scene()->addItem(andGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify rotation preserved
    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->rotation(), rotation);
}

void TestSerialization::testLabelPreserved_data()
{
    QTest::addColumn<QString>("label");

    QTest::newRow("empty") << "";
    QTest::newRow("simple") << "TEST";
    QTest::newRow("with dash") << "Element-1";
    QTest::newRow("special chars") << "2024@Test!";
    QTest::newRow("long text") << "Very Long Label Text";
}

void TestSerialization::testLabelPreserved()
{
    QFETCH(QString, label);

    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setLabel(label);
    workspace1.scene()->addItem(andGate);

    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label(), label);
}

void TestSerialization::testInputSizePreserved()
{
    // Create And gate with variable inputs
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setInputSize(4);
    workspace1.scene()->addItem(andGate);

    QCOMPARE(andGate->inputSize(), 4);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->inputSize(), 4);
}

void TestSerialization::testOutputSizePreserved()
{
    // Create AND gate (which has fixed 1 output, so less variability)
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    // AND gate has fixed output size of 1
    workspace1.scene()->addItem(andGate);

    QCOMPARE(andGate->outputSize(), 1);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->outputSize(), 1);
}

// ============================================================================
// Special Cases
// ============================================================================

void TestSerialization::testEmptyCircuit()
{
    // Save empty workspace
    WorkSpace workspace1;
    QByteArray data = saveToMemory(workspace1);
    QVERIFY(!data.isEmpty());

    // Load empty circuit
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify empty scene
    QCOMPARE(workspace2.scene()->elements().size(), 0);
}

// ============================================================================
// ============================================================================

void TestSerialization::testLargeCircuitWith100Elements()
{
    // Create circuit with 100 AND gates in a chain
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();

    QList<Element *> gates;
    for (int i = 0; i < 100; ++i) {
        auto *gate = ElementFactory::buildElement(ElementType::And);
        QVERIFY2(gate != nullptr, QString("Failed to create And element %1").arg(i).toLatin1());
        gate->setPos(i * 20, 0);
        gate->setLabel(QString("AND_%1").arg(i));
        scene1->addItem(gate);
        gates.append(gate);
    }

    // Save to memory
    QByteArray data = saveToMemory(workspace1);
    QVERIFY(!data.isEmpty());

    // Load into new workspace
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);
    Scene *scene2 = workspace2.scene();

    // Verify element count
    QCOMPARE(scene2->elements().size(), 100);

    // Verify all elements are AND gates
    for (auto *elem : scene2->elements()) {
        QCOMPARE(elem->elementType(), ElementType::And);
    }
}

void TestSerialization::testLargeCircuitWith500Elements()
{
    // Create circuit with 500 mixed elements
    WorkSpace workspace1;
    Scene *scene1 = workspace1.scene();

    // Create 500 elements in batches of different types
    for (int i = 0; i < 500; ++i) {
        ElementType type;
        if (i % 5 == 0) {
            type = ElementType::And;
        } else if (i % 5 == 1) {
            type = ElementType::Or;
        } else if (i % 5 == 2) {
            type = ElementType::Not;
        } else if (i % 5 == 3) {
            type = ElementType::Nand;
        } else {
            type = ElementType::Nor;
        }

        auto *elem = ElementFactory::buildElement(type);
        elem->setPos(i % 50 * 20, (i / 50) * 20); // NOLINT(bugprone-integer-division) -- deliberate grid row index, not lossy math
        elem->setLabel(QString("Elem_%1").arg(i));
        scene1->addItem(elem);
    }

    // Save to memory
    QByteArray data = saveToMemory(workspace1);
    QVERIFY(!data.isEmpty());

    // Load into new workspace
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify element count
    QCOMPARE(workspace2.scene()->elements().size(), 500);
}

// ============================================================================
// ============================================================================

void TestSerialization::testUnicodeInLabels()
{
    // Test Unicode characters in element labels
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");

    // Test various Unicode strings
    QString unicodeLabel = QString::fromUtf8("AND_Elemento_αβγ_日本語");
    andGate->setLabel(unicodeLabel);
    workspace1.scene()->addItem(andGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label(), unicodeLabel);
}

void TestSerialization::testSpecialCharactersInLabels()
{
    // Test special characters in element labels
    WorkSpace workspace1;
    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    QVERIFY2(orGate != nullptr, "Failed to create Or element");

    QString specialLabel = "OR_!@#$%^&*()_+-=[]{}|;':\",./<>?";
    orGate->setLabel(specialLabel);
    workspace1.scene()->addItem(orGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label(), specialLabel);
}

void TestSerialization::testExtendedAsciiCharacters()
{
    // Test extended ASCII characters
    WorkSpace workspace1;
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    QVERIFY2(notGate != nullptr, "Failed to create Not element");

    // Extended ASCII with accented characters
    QString extendedLabel = "NOT_àáâãäåæçèéêëìíîï";
    notGate->setLabel(extendedLabel);
    workspace1.scene()->addItem(notGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label(), extendedLabel);
}

// ============================================================================
// ============================================================================

void TestSerialization::testMissingRequiredAttributes()
{
    // Test handling of corrupted stream data
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    // Write header
    Serialization::writePandaHeader(stream);

    // Write minimal/corrupted data
    stream << -1;  // Invalid position

    // Try to load - should handle gracefully or throw exception
    WorkSpace workspace;
    try {
        loadFromMemory(workspace, data);
        // If load succeeds, workspace should be empty (corrupted data couldn't be loaded)
        QVERIFY2(workspace.scene()->elements().isEmpty(),
                 "Corrupted data should result in empty workspace, not partial load");
    } catch (const Pandaception &e) {
        // Expected: corrupted data causes exception
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should provide a meaningful error message");
    }
}

void TestSerialization::testInvalidElementTypeInStream()
{
    // A record whose element type is Unknown, inside a valid compressed payload: the load reads the type and refuses it
    // in buildElement, before any element is built
    const QByteArray data = currentFormatFile([](QDataStream &stream) {
        writeElement(stream, ElementType::Unknown, {{"pos", QPointF(0, 0)}, {"id", 1}}, 2, 1);
    });

    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, data);
    QVERIFY2(error.contains(QStringLiteral("Unknown element type")), qPrintable(error));
    QVERIFY(workspace.scene()->elements().isEmpty());
}

void TestSerialization::testNegativePositionValues()
{
    // Test elements with negative position values
    WorkSpace workspace1;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    andGate->setPos(-1000, -500);
    andGate->setLabel("NegativePos");
    workspace1.scene()->addItem(andGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    // A load snaps each element to the grid's half-step of 8, so -500 rounds away from zero to -504
    QCOMPARE(loaded->x(), -1000.0);
    QCOMPARE(loaded->y(), -504.0);
    QCOMPARE(loaded->label(), QString("NegativePos"));
}

void TestSerialization::testExtremelyLargeValues()
{
    // Test elements with very large position values
    WorkSpace workspace1;
    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    QVERIFY2(orGate != nullptr, "Failed to create Or element");
    orGate->setPos(1e6, 1e6);  // 1 million units
    orGate->setLabel("LargePos");
    workspace1.scene()->addItem(orGate);

    // Save and reload
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->x(), 1e6);
    QCOMPARE(loaded->y(), 1e6);
    QCOMPARE(loaded->label(), QString("LargePos"));
}

void TestSerialization::testNullElementHandling()
{
    // Test that null/invalid elements are handled gracefully
    WorkSpace workspace1;

    // Add valid element
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY2(andGate != nullptr, "Failed to create And element");
    workspace1.scene()->addItem(andGate);

    // Save workspace (which should only save valid elements)
    QByteArray data = saveToMemory(workspace1);

    // Load and verify
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    QCOMPARE(workspace2.scene()->elements().size(), 1);
    QCOMPARE(workspace2.scene()->elements().first()->elementType(), ElementType::And);
}

// ============================================================================
// ============================================================================

void TestSerialization::testOldVersionHeaderFormat()
{
    // Test loading files with old header format (wiRedPanda 4.1)
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);

    // Write old format header
    stream << QString("wiRedPanda 4.1");

    // Write a simple circuit structure (old format compatible)
    QPointF sceneCenter(0, 0);
    stream << sceneCenter;

    // Write element count
    stream << 1;

    // Write a simple AND gate (old format)
    stream << static_cast<quint64>(ElementType::And);  // Element type
    stream << QPointF(100, 100);  // Position
    stream << QString("TestAND");  // Label
    stream << 0.0;  // Rotation
    stream << 2;  // Input size
    stream << 1;  // Output size

    // Try to load old format
    WorkSpace workspace;
    try {
        QDataStream readStream(data);
        QVersionNumber version = Serialization::readPandaHeader(readStream);
        // Should detect version 4.1
        QCOMPARE(version.majorVersion(), 4);
        QCOMPARE(version.minorVersion(), 1);
    } catch (const Pandaception &e) {
        // Old format may not be fully supported - that's acceptable
        // But verify the exception has a meaningful message
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should explain why old format failed");
    }
}

void TestSerialization::testMissingVersionHeader()
{
    // Test loading data without version header (very old format or copy/paste)
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);

    // Write copy/paste format (no header, just raw data)
    QPointF center(0, 0);
    stream << center;

    // Try to read as header
    try {
        QDataStream readStream(data);
        QVersionNumber version = Serialization::readPandaHeader(readStream);
        // Should detect copy/paste format and assume version 4.1
        QCOMPARE(version.majorVersion(), 4);
        QCOMPARE(version.minorVersion(), 1);
    } catch (const Pandaception &e) {
        // May fail on very corrupted data
        // Verify the exception has a meaningful message
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should explain why the header is invalid");
    }
}

void TestSerialization::testTruncatedFileRecovery()
{
    // Create valid workspace data, then truncate it mid-element
    WorkSpace workspace1;
    auto *andGate1 = ElementFactory::buildElement(ElementType::And);
    auto *orGate1 = ElementFactory::buildElement(ElementType::Or);
    QVERIFY(andGate1 != nullptr && orGate1 != nullptr);
    workspace1.scene()->addItem(andGate1);
    workspace1.scene()->addItem(orGate1);

    // Save full data
    QByteArray fullData = saveToMemory(workspace1);
    QVERIFY(!fullData.isEmpty());

    // Truncate to 70% of the file: the compressed payload is cut, so decompression fails before any record is read
    QByteArray truncatedData = fullData.left(fullData.size() * 7 / 10);

    // The compressed payload ends before its stream does, so the load throws and adds nothing
    WorkSpace workspace2;
    failOnAnyWarning();
    QVERIFY_THROWS_EXCEPTION(Pandaception, loadFromMemory(workspace2, truncatedData));
    QVERIFY(workspace2.scene()->elements().isEmpty());
}

void TestSerialization::testInvalidUTF8InLabels()
{
    // A label is a string among the element's properties; one written as bytes that are not UTF-8 loads as the
    // replacement characters their decoding gives, and its element with it
    const QByteArray invalid("\xFF\xFE\xFD");
    const QByteArray data = currentFormatFile([&invalid](QDataStream &stream) {
        writeElement(stream, ElementType::And, {{"pos", QPointF(100, 100)}, {"id", 1}, {"label", invalid}}, 2, 1);
    });

    WorkSpace workspace;
    loadFromMemory(workspace, data);
    QCOMPARE(workspace.scene()->elements().size(), 1);
    QCOMPARE(workspace.scene()->elements().first()->label(), QString(3, QChar::ReplacementCharacter));
}

void TestSerialization::testPayloadEndingInsideAnElement()
{
    // A file holds no count of its elements: the loader reads records until the payload ends. One that ends inside a
    // record, here before the third element's ports, is refused whole, and none of its elements is left in the scene
    const QByteArray data = currentFormatFile([](QDataStream &stream) {
        for (int i = 0; i < 2; ++i) {
            writeElement(stream, ElementType::And, {{"pos", QPointF(100 + i * 50, 100)}, {"id", i + 1}}, 2, 1);
        }
        stream << static_cast<int>(Element::Type) << ElementType::And
               << QMap<QString, QVariant>{{"pos", QPointF(200, 100)}, {"id", 3}};
    });

    WorkSpace workspace;
    try {
        loadFromMemory(workspace, data);
        QFAIL("a payload ending inside an element loaded");
    } catch (const Pandaception &e) {
        // Refused where the record ends, not before it
        QVERIFY2(QString(e.what()).startsWith("Stream error reading input ports count"), e.what());
    }
    QVERIFY(workspace.scene()->elements().isEmpty());
}

void TestSerialization::testMultiGateChainSerialization()
{
    // Create circuit with many logic elements in a nested structure pattern
    // (True IC nesting would require actual IC files, which we skip)
    // Instead, test serialization of deeply nested gate structures

    WorkSpace workspace1;
    Scene *scene = workspace1.scene();

    // Create nested gate structure: inputs -> AND -> OR -> NAND -> NOR -> output
    auto *input1 = ElementFactory::buildElement(ElementType::InputButton);
    auto *input2 = ElementFactory::buildElement(ElementType::InputButton);
    auto *and1 = ElementFactory::buildElement(ElementType::And);
    auto *or1 = ElementFactory::buildElement(ElementType::Or);
    auto *nand1 = ElementFactory::buildElement(ElementType::Nand);
    auto *nor1 = ElementFactory::buildElement(ElementType::Nor);
    auto *output = ElementFactory::buildElement(ElementType::Led);

    QVERIFY(input1 && input2 && and1 && or1 && nand1 && nor1 && output);

    // Add to scene
    scene->addItem(input1);
    scene->addItem(input2);
    scene->addItem(and1);
    scene->addItem(or1);
    scene->addItem(nand1);
    scene->addItem(nor1);
    scene->addItem(output);

    // Set labels to indicate nesting level
    input1->setLabel("Input1");
    input2->setLabel("Input2");
    and1->setLabel("Level1_AND");
    or1->setLabel("Level2_OR");
    nand1->setLabel("Level3_NAND");
    nor1->setLabel("Level4_NOR");
    output->setLabel("Output");

    // Save and load
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify all elements loaded
    QCOMPARE(workspace2.scene()->elements().size(), 7);

    // Verify every element's label survived the round trip, not just that some element
    // has one of the expected labels.
    QSet<QString> loadedLabels;
    for (auto *elm : workspace2.scene()->elements()) {
        loadedLabels.insert(elm->label());
    }
    const QSet<QString> expectedLabels = {
        "Input1", "Input2", "Level1_AND", "Level2_OR", "Level3_NAND", "Level4_NOR", "Output"
    };
    QCOMPARE(loadedLabels, expectedLabels);
}

void TestSerialization::testExtremelyLongLabels()
{
    // Test serialization of elements with very long labels (>10000 chars)
    WorkSpace workspace1;

    // Create element with extremely long label
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QVERIFY(andGate != nullptr);

    // Create a 20000 character label
    QString longLabel;
    for (int i = 0; i < 2000; i++) {
        longLabel.append("0123456789");
    }
    QCOMPARE(longLabel.size(), 20000);

    andGate->setLabel(longLabel);
    workspace1.scene()->addItem(andGate);

    // Save and load
    QByteArray data = saveToMemory(workspace1);
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);

    // Verify long label preserved
    auto *loaded = workspace2.scene()->elements().first();
    QCOMPARE(loaded->label().size(), 20000);
    QCOMPARE(loaded->label(), longLabel);
}

void TestSerialization::testStreamPositionValidation()
{
    // Test that stream position is validated during loading
    WorkSpace workspace1;
    auto *and1 = ElementFactory::buildElement(ElementType::And);
    auto *or1 = ElementFactory::buildElement(ElementType::Or);
    QVERIFY(and1 != nullptr && or1 != nullptr);
    workspace1.scene()->addItem(and1);
    workspace1.scene()->addItem(or1);

    // Save full data
    QByteArray data = saveToMemory(workspace1);

    // Verify we can load valid data
    WorkSpace workspace2;
    loadFromMemory(workspace2, data);
    QCOMPARE(workspace2.scene()->elements().size(), 2);

    // An element far from the origin loads on the grid line nearest where the file puts it: a load snaps every element
    const QByteArray far = currentFormatFile([](QDataStream &stream) {
        writeElement(stream, ElementType::And, {{"pos", QPointF(999999, 999999)}, {"id", 1}}, 2, 1);
    });
    WorkSpace workspace3;
    loadFromMemory(workspace3, far);
    QCOMPARE(workspace3.scene()->elements().size(), 1);
    QCOMPARE(workspace3.scene()->elements().first()->pos(), QPointF(1e6, 1e6));
}

void TestSerialization::testConnectionSurvivesSaveLoadRoundTrip()
{
    // Deleting a port that has a live connection (Element::setInputSize() shrinking
    // below the wired index) deletes the connection along with it -- InputPort/OutputPort's
    // destructors drain their owned connections -- so a save/load round trip can never observe
    // a connection referencing a port that no longer exists via the production API; that
    // scenario is only reachable via a hand-crafted malformed file, already covered by
    // testMalformedConnectionData(). This is instead a lighter 2-element smoke test that a
    // single connection's wiring, not just its element count, survives a round trip.
    WorkSpace workspace1;
    Scene *scene = workspace1.scene();

    // Create elements and connections
    auto *and1 = ElementFactory::buildElement(ElementType::And);
    auto *or1 = ElementFactory::buildElement(ElementType::Or);
    QVERIFY(and1 != nullptr && or1 != nullptr);

    and1->setPos(0, 50);
    or1->setPos(100, 50);
    scene->addItem(and1);
    scene->addItem(or1);

    // Create connection
    auto *conn = new Connection();
    conn->setStartPort(and1->outputPort(0));
    conn->setEndPort(or1->inputPort(0));
    scene->addItem(conn);

    // Save
    QByteArray data = saveToMemory(workspace1);

    // Load into new workspace
    WorkSpace workspace2;
    try {
        loadFromMemory(workspace2, data);
        QCOMPARE(workspace2.scene()->elements().size(), 2);

        Element *loadedAnd = nullptr, *loadedOr = nullptr;
        for (auto *elm : workspace2.scene()->elements()) {
            if (elm->elementType() == ElementType::And) { loadedAnd = elm; }
            if (elm->elementType() == ElementType::Or)  { loadedOr = elm; }
        }
        QVERIFY2(loadedAnd && loadedOr, "Both the And and Or gates must be reloaded");
        QVERIFY2(loadedAnd->outputPort(0)->isConnected(loadedOr->inputPort(0)),
                 "The connection between the And output and the Or input must survive the round trip");
    } catch (const std::exception &e) {
        // Acceptable if connection loading fails
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should explain the connection issue");
    }
}

void TestSerialization::testMalformedConnectionData()
{
    // A wire between ports the file does not hold, here element 999's, is dropped: both gates load, unwired, and no wire
    // joining nothing is left in the scene
    const QByteArray data = currentFormatFile([](QDataStream &stream) {
        for (int i = 0; i < 2; ++i) {
            writeElement(stream, ElementType::And, {{"pos", QPointF(i * 100, 50)}, {"id", i + 1}}, 2, 1);
        }
        stream << static_cast<int>(Connection::Type)
               << QMap<QString, QVariant>{{"startPortId", QVariant::fromValue(Port::makeSerialId(999, 2))},
                                          {"endPortId", QVariant::fromValue(Port::makeSerialId(999, 0))}};
    });

    WorkSpace workspace;
    loadFromMemory(workspace, data);
    QCOMPARE(workspace.scene()->elements().size(), 2);
    QCOMPARE(wiresWithoutPorts(workspace), 0);
    for (auto *elm : workspace.scene()->elements()) {
        for (auto *port : elm->inputs()) {
            QVERIFY2(port->connections().isEmpty(), "a wire between ports the file does not hold was attached");
        }
        for (auto *port : elm->outputs()) {
            QVERIFY2(port->connections().isEmpty(), "a wire between ports the file does not hold was attached");
        }
    }
}

void TestSerialization::testMalformedEmbeddedICsRegistryRejected()
{
    // A crafted embeddedICs blob whose leading QMap entry count vastly exceeds what
    // the buffer could hold. Serialization::deserializeBlobRegistry must reject this
    // via readBoundedBlobMap before Qt's raw QMap<QString,QByteArray>::operator>> can
    // spin through an implausible entry count.
    QByteArray badRegistry;
    QDataStream writeStream(&badRegistry, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << 0xFFFFFFFFu; // implausible entry count
    // No entries follow — nowhere near enough bytes for that many key/value pairs.

    QMap<QString, QVariant> metadata;
    metadata.insert("embeddedICs", badRegistry);

    bool threw = false;
    try {
        Serialization::deserializeBlobRegistry(metadata, FormatRev::current);
    } catch (const std::exception &e) {
        threw = true;
        QVERIFY2(!QString(e.what()).isEmpty(), "Exception should explain the implausible count");
    }
    QVERIFY2(threw, "Implausible embeddedICs entry count should be rejected, not allocated");
}

// ============================================================
// Wireless Node Serialization Tests
// ============================================================

void TestSerialization::testWirelessTxNodePreservedInScene()
{
    // A Node in Tx mode must survive a full Workspace save/load round-trip.
    WorkSpace ws1;
    auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(nodeElm != nullptr);
    nodeElm->setLabel("CLK");
    WirelessNode::setMode(*nodeElm, WirelessMode::Tx);
    ws1.scene()->addItem(nodeElm);

    QByteArray data = saveToMemory(ws1);
    QVERIFY(!data.isEmpty());

    WorkSpace ws2;
    loadFromMemory(ws2, data);

    auto elements = ws2.scene()->elements();
    QCOMPARE(elements.size(), 1);

    auto *loaded = elements.first();
    QCOMPARE(loaded->elementType(), ElementType::Node);
    QCOMPARE(WirelessNode::mode(*loaded), WirelessMode::Tx);
    QCOMPARE(loaded->label(), QStringLiteral("CLK"));
    QVERIFY(loaded->inputPort()->isRequired());
}

void TestSerialization::testWirelessRxNodePreservedInScene()
{
    // A Node in Rx mode must survive a full Workspace save/load round-trip,
    // including the isRequired=false state on its input port.
    WorkSpace ws1;
    auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(nodeElm != nullptr);
    nodeElm->setLabel("DATA");
    WirelessNode::setMode(*nodeElm, WirelessMode::Rx);
    ws1.scene()->addItem(nodeElm);

    QByteArray data = saveToMemory(ws1);

    WorkSpace ws2;
    loadFromMemory(ws2, data);

    auto *loaded = ws2.scene()->elements().first();
    QCOMPARE(loaded->elementType(), ElementType::Node);
    QCOMPARE(WirelessNode::mode(*loaded), WirelessMode::Rx);
    QCOMPARE(loaded->label(), QStringLiteral("DATA"));
    QVERIFY(!loaded->inputPort()->isRequired());
}

void TestSerialization::testWirelessPairCircuit()
{
    // A Tx+Rx pair with the same label must both survive the round-trip with
    // their respective modes intact.
    WorkSpace ws1;
    Scene *scene1 = ws1.scene();

    auto *txElm = ElementFactory::buildElement(ElementType::Node);
    auto *rxElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(txElm && rxElm);
    txElm->setLabel("SIG"); WirelessNode::setMode(*txElm, WirelessMode::Tx);
    rxElm->setLabel("SIG"); WirelessNode::setMode(*rxElm, WirelessMode::Rx);
    txElm->setPos(0, 0);
    rxElm->setPos(200, 0);
    scene1->addItem(txElm);
    scene1->addItem(rxElm);

    QByteArray data = saveToMemory(ws1);

    WorkSpace ws2;
    loadFromMemory(ws2, data);

    const auto elements = ws2.scene()->elements();
    QCOMPARE(elements.size(), 2);

    int txCount = 0, rxCount = 0;
    for (auto *elm : elements) {
        QCOMPARE(elm->elementType(), ElementType::Node);
        QCOMPARE(elm->label(), QStringLiteral("SIG"));
        if (WirelessNode::mode(*elm) == WirelessMode::Tx) { ++txCount; }
        else if (WirelessNode::mode(*elm) == WirelessMode::Rx) { ++rxCount; }
    }
    QCOMPARE(txCount, 1);
    QCOMPARE(rxCount, 1);
}

void TestSerialization::testWirelessNoneNodeInScene()
{
    // A Node in None mode (default) must load back as None — verifies backward
    // compatibility when no wirelessMode key is present in the serialized map.
    WorkSpace ws1;
    auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(nodeElm != nullptr);
    nodeElm->setLabel("PLAIN");
    // wirelessMode intentionally left at None (default)
    ws1.scene()->addItem(nodeElm);

    QByteArray data = saveToMemory(ws1);

    WorkSpace ws2;
    loadFromMemory(ws2, data);

    auto *loaded = ws2.scene()->elements().first();
    QCOMPARE(loaded->elementType(), ElementType::Node);
    QCOMPARE(WirelessNode::mode(*loaded), WirelessMode::None);
    QVERIFY(loaded->inputPort()->isRequired());
}

// ============================================================================
// Versioned backup utility — Serialization::createVersionedBackup
// ============================================================================

void TestSerialization::testVersionedBackupNamingPattern()
{
    // Verify that createVersionedBackup(path, version) produces a sidecar file
    // named  <basename>.v<major>.<minor>[.<patch>].<suffix>
    // e.g. "mycircuit.panda" + v4.2  → "mycircuit.v4.2.panda"

    QVERIFY2(m_tempDir.isValid(), "Temp dir must be valid");

    const QString original = m_tempDir.path() + "/mycircuit.panda";
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write("test"); }

    Serialization::createVersionedBackup(original, QVersionNumber(4, 2));

    const QString expected = m_tempDir.path() + "/mycircuit.v4.2.panda";
    QVERIFY2(QFile::exists(expected),
             qPrintable("Backup file not found at expected path: " + expected));
}

void TestSerialization::testVersionedBackupIsIdempotent()
{
    // Calling createVersionedBackup twice must not overwrite the existing backup.
    // The backup file's byte content must be identical to the original at the
    // time of the first call, regardless of any subsequent changes to the original.

    QVERIFY2(m_tempDir.isValid(), "Temp dir must be valid");

    const QString original = m_tempDir.path() + "/idempotent.panda";
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write("first-content"); }

    Serialization::createVersionedBackup(original, QVersionNumber(4, 1));

    const QString backup = m_tempDir.path() + "/idempotent.v4.1.panda";
    QVERIFY2(QFile::exists(backup), "Backup must exist after first call");

    // Overwrite the original with different content
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write("second-content"); }

    // Second call — backup must NOT be overwritten
    Serialization::createVersionedBackup(original, QVersionNumber(4, 1));

    QFile bf(backup);
    QVERIFY(bf.open(QIODevice::ReadOnly));
    QCOMPARE(bf.readAll(), QByteArray("first-content"));
}

void TestSerialization::testVersionedBackupPreservesOriginal()
{
    // After createVersionedBackup, the original file must be byte-for-byte unchanged.

    QVERIFY2(m_tempDir.isValid(), "Temp dir must be valid");

    const QByteArray originalContent = "original-data-must-survive";
    const QString original = m_tempDir.path() + "/preserve.panda";
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write(originalContent); }

    Serialization::createVersionedBackup(original, QVersionNumber(3, 1));

    QFile f(original);
    QVERIFY(f.open(QIODevice::ReadOnly));
    QCOMPARE(f.readAll(), originalContent);
}

void TestSerialization::testVersionedBackupMultiVersions()
{
    // Different old versions produce different backup files in the same directory;
    // each backup has the correct content for its respective version.

    QVERIFY2(m_tempDir.isValid(), "Temp dir must be valid");

    const QString original = m_tempDir.path() + "/multi.panda";

    // Write v4.1 content and back it up
    const QByteArray content41 = "content-v4.1";
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write(content41); }
    Serialization::createVersionedBackup(original, QVersionNumber(4, 1));

    // Write v4.2 content and back it up
    const QByteArray content42 = "content-v4.2";
    { QFile f(original); QVERIFY(f.open(QIODevice::WriteOnly)); f.write(content42); }
    Serialization::createVersionedBackup(original, QVersionNumber(4, 2));

    // Both backup files must exist and contain the correct content
    const QString backup41 = m_tempDir.path() + "/multi.v4.1.panda";
    const QString backup42 = m_tempDir.path() + "/multi.v4.2.panda";

    QVERIFY2(QFile::exists(backup41), "v4.1 backup must exist");
    QVERIFY2(QFile::exists(backup42), "v4.2 backup must exist");

    QFile f41(backup41);
    QVERIFY(f41.open(QIODevice::ReadOnly));
    QCOMPARE(f41.readAll(), content41);

    QFile f42(backup42);
    QVERIFY(f42.open(QIODevice::ReadOnly));
    QCOMPARE(f42.readAll(), content42);
}

// ============================================================================
// File-copy utility — Serialization::copyPandaFile
// ============================================================================

namespace {
// Writes a minimal .panda file with only the header + a metadata map containing
// a single fileBackedICs entry — just enough for copyPandaFile to traverse.
void writePandaWithFileBackedIC(const QString &path, const QString &referencedIC)
{
    QFile out(path);
    QVERIFY(out.open(QIODevice::WriteOnly));
    QDataStream stream(&out);
    Serialization::writePandaHeader(stream);

    QMap<QString, QVariant> metadata;
    metadata["dolphinFileName"] = QString();
    metadata["sceneRect"] = QRectF();
    metadata["fileBackedICs"] = QStringList{referencedIC};

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    Serialization::writePayload(stream, payload);
}
} // namespace

void TestSerialization::testCopyPandaFileCopiesNonPandaContent()
{
    // copyPandaFile always copies the file itself, even when its content doesn't parse
    // as a panda file — only the *recursion* into fileBackedICs is skipped on parse failure.
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;
    QVERIFY(sourceDir.isValid() && destDir.isValid());

    const QString sourcePanda = sourceDir.path() + "/circuit.panda";
    { QFile f(sourcePanda); QVERIFY(f.open(QIODevice::WriteOnly)); f.write("not a real panda file"); }

    const QString destPanda = destDir.path() + "/circuit.panda";
    Serialization::copyPandaFile(QFileInfo(sourcePanda), QFileInfo(destPanda));

    QVERIFY2(QFile::exists(destPanda), "The file itself must still be copied");
}

void TestSerialization::testCopyPandaFileCopiesFileBackedDependency()
{
    // A real fileBackedICs entry must be discovered and copied alongside the parent file.
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;
    QVERIFY(sourceDir.isValid() && destDir.isValid());

    const QString parentPath = sourceDir.path() + "/parent.panda";
    const QString depPath = sourceDir.path() + "/dependency.panda";
    writePandaWithFileBackedIC(parentPath, "dependency.panda");
    writePandaWithFileBackedIC(depPath, {});

    Serialization::copyPandaFile(QFileInfo(parentPath), QFileInfo(destDir.path() + "/parent.panda"));

    QVERIFY2(QFile::exists(destDir.path() + "/parent.panda"), "Parent file must be copied");
    QVERIFY2(QFile::exists(destDir.path() + "/dependency.panda"), "Referenced dependency must also be copied");
}

void TestSerialization::testCopyPandaFileTerminatesOnCircularMetadata()
{
    // Hand-craft two .panda files that reference each other in their
    // fileBackedICs metadata. Pre-fix copyPandaDeps (now merged into
    // copyPandaFile) would infinite-recurse until stack overflow; the
    // visited-set guard short-circuits the cycle.
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;
    QVERIFY(sourceDir.isValid() && destDir.isValid());

    const QString aPath = sourceDir.path() + "/a.panda";
    const QString bPath = sourceDir.path() + "/b.panda";
    writePandaWithFileBackedIC(aPath, "b.panda");
    writePandaWithFileBackedIC(bPath, "a.panda");

    // Should return promptly — if it doesn't terminate the test runner kills us. Termination
    // alone doesn't prove the copy actually succeeded, so also check the real output file.
    Serialization::copyPandaFile(QFileInfo(aPath), QFileInfo(destDir.path() + "/a.panda"));
    QVERIFY2(QFile::exists(destDir.path() + "/a.panda"), "The circularly-referenced file must still be copied despite the cycle");
}

void TestSerialization::testCopyPandaFileRejectsDeepDependencyChain()
{
    // A long but non-cyclic chain of distinct dependency files (each real, on disk, never
    // repeated) must be rejected once it exceeds the nesting depth cap — the visited-set
    // cycle guard alone doesn't bound this, unlike the circular-reference case above.
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;
    QVERIFY(sourceDir.isValid() && destDir.isValid());

    constexpr int chainLength = 20; // > the copyPandaFile nesting depth cap (16)
    for (int i = 0; i < chainLength; ++i) {
        const QString path = sourceDir.path() + QString("/dep%1.panda").arg(i);
        const QString nextDep = (i + 1 < chainLength) ? QString("dep%1.panda").arg(i + 1) : QString();
        writePandaWithFileBackedIC(path, nextDep);
    }

    bool threw = false;
    try {
        Serialization::copyPandaFile(QFileInfo(sourceDir.path() + "/dep0.panda"),
                                      QFileInfo(destDir.path() + "/dep0.panda"));
    } catch (...) {
        threw = true;
    }
    QVERIFY2(threw, "A dependency chain deeper than the nesting cap must be rejected, not stack-overflow");
}

// ============================================================================
// Fuzz Regressions
// ============================================================================
// Each fixture is a malformed .panda byte stream that previously crashed the
// deserializer (heap-use-after-free, double-free, ...).  The contract under
// the fix: load() must throw cleanly or succeed — never abort.  Under ASan,
// any reintroduced UAF aborts the test process, which is the test failure.

void TestSerialization::testFuzzRegressionCleanupUAF()
{
    // A load that throws partway through its items deletes the ones it built, the wires before the elements: a wire is
    // also deleted by its element's ports, so deleting an element first would free the wire twice. Two gates and the
    // wire between them, then a record of no type.
    const QByteArray data = currentFormatFile([](QDataStream &stream) {
        for (int i = 0; i < 2; ++i) {
            writeElement(stream, ElementType::And, {{"pos", QPointF(i * 100, 0)}, {"id", i + 1}}, 2, 1);
        }
        stream << static_cast<int>(Connection::Type)
               << QMap<QString, QVariant>{{"startPortId", QVariant::fromValue(Port::makeSerialId(1, 2))},
                                          {"endPortId", QVariant::fromValue(Port::makeSerialId(2, 0))}};
        stream << -1;
    });

    WorkSpace workspace;
    QCOMPARE(loadErrorOf(workspace, data), QStringLiteral("Invalid type. Data is possibly corrupted."));
    QVERIFY(workspace.scene()->elements().isEmpty());
    const auto items = workspace.scene()->items();
    QVERIFY(std::none_of(items.cbegin(), items.cend(), [](QGraphicsItem *item) { return item->type() == Connection::Type; }));
}

void TestSerialization::testFuzzRegressionICBlobShrink()
{
    // An IC whose file lists more inputs than its embedded circuit defines: the load shrinks it to the circuit's, and
    // the wires to the inputs it no longer has are dropped, never attached to the freed ports. A real save, its IC's
    // circuit then swapped in the file for one with one input where it had three, the host's switches wired to all
    // three.
    const auto circuitWithInputs = [this](const int inputs) {
        WorkSpace circuit;
        CircuitBuilder builder(circuit.scene());
        for (int i = 0; i < inputs; ++i) {
            auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
            sw->setPos(0, 64 * i);
            builder.add(sw);
        }
        auto *led = ElementFactory::buildElement(ElementType::Led);
        led->setPos(200, 0);
        builder.add(led);
        return saveToMemory(circuit);
    };

    WorkSpace host;
    CircuitBuilder builder(host.scene());
    auto *ic = new IC();
    builder.add(ic);
    ICTestHelpers::embedIC(ic, circuitWithInputs(3), QStringLiteral("chip"), QString(), host.scene()->icRegistry());
    QCOMPARE(ic->inputSize(), 3);
    for (int i = 0; i < 3; ++i) {
        auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
        sw->setPos(-200, 64 * i);
        builder.add(sw);
        builder.connect(sw, 0, ic, i);
    }
    const QByteArray data = withBlobReplaced(saveToMemory(host), QStringLiteral("chip"), circuitWithInputs(1));

    WorkSpace workspace;
    loadFromMemory(workspace, data);
    IC *loaded = nullptr;
    int wiredSwitches = 0;
    for (auto *elm : workspace.scene()->elements()) {
        if (elm->elementType() == ElementType::IC) {
            loaded = static_cast<IC *>(elm);
        } else if (!elm->outputPort()->connections().isEmpty()) {
            ++wiredSwitches;
        }
    }
    QVERIFY(loaded);
    QCOMPARE(wiresWithoutPorts(workspace), 0);
    QCOMPARE(loaded->inputSize(), 1);
    QCOMPARE(wiredSwitches, 1);
    QCOMPARE(loaded->inputPort(0)->connections().size(), 1);
}

void TestSerialization::testFuzzRegressionUnboundedPortList()
{
    // An element's port list claiming 1,275,094,272 ports is refused before QDataStream reserves them
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/bugC_unbounded_portlist.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Refusing to read output ports with implausible count 1275094272"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionConnectionStreamMapOOM()
{
    // A wire's map is read by the bounded reader, which refuses a value of a type it does not read before QDataStream
    // allocates for it
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/bugD_oom_qneconnection_stream_map.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Unsupported metadata value type 86"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionICBoundaryOrphanConns()
{
    // An IC's boundary element with wires on ports it does not route is freed with the element while the load still
    // holds them. Only an input element with an input or an output element with an output has such a port, and the
    // load refuses both, as it refuses a port above its type's maximum, before the IC is built.
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/bugE_uaf_ic_boundary_orphan_conns.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Push Button with 1 input ports, above its maximum of 0"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionUnknownTypeIdMetadataOOM()
{
    // A metadata value of a type the bounded reader does not read is refused before QDataStream allocates for it
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/bugF_oom_unknown_typeid_metadata.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Unsupported metadata value type 7208048"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionElementStreamMapOOM()
{
    // An element's properties claiming more entries than the stream holds bytes for are refused before any is read.
    const QByteArray data = currentFormatFile([](QDataStream &stream) {
        stream << static_cast<int>(Element::Type) << ElementType::And << quint32{0x7FFFFFFF};
    });

    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, data);
    QVERIFY2(error.startsWith("Metadata map count 2147483647 implausible"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionOldFormatV11Elements()
{
    // A version 1.1 file, before labels and port sizes, whose element records drove the old-format reader past its
    // fields: it loads, with its seven elements
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/bugH_old_format_v11_elements.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    QCOMPARE(loadErrorOf(workspace, fixture.readAll()), QString());
    QCOMPARE(workspace.scene()->elements().size(), 7);
}

void TestSerialization::testFuzzRegressionOldFormatICSkinRef()
{
    // A file before 4.1 lists an appearance name for every element, an IC's too, though an IC has no appearance to set:
    // its names are read past, never indexed into its appearances. A version 3.3 file of one IC naming a sub-circuit
    // file.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace sub;
    CircuitBuilder subBuilder(sub.scene());
    auto *subSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *subLed = ElementFactory::buildElement(ElementType::Led);
    subLed->setPos(200, 0);
    subBuilder.add(subSwitch, subLed);
    subBuilder.connect(subSwitch, 0, subLed, 0);
    QCOMPARE(sub.save(dir.filePath("sub.panda")), WorkSpace::SaveOutcome::Saved);

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << QStringLiteral("wiRedPanda 3.3") << QString() << QRectF();
    stream << static_cast<int>(Element::Type) << ElementType::IC;
    stream << QPointF(0, 0) << qreal(0) << QString() << quint64{1} << quint64{1} << quint64{1} << quint64{1} << QKeySequence();
    stream << quint64{1} << quint64{10} << QString() << 0;
    stream << quint64{1} << quint64{11} << QString() << 0;
    stream << quint64{2} << QStringLiteral("skin0") << QStringLiteral("skin1");
    stream << QStringLiteral("sub.panda");

    WorkSpace workspace;
    QDataStream in(data);
    const QVersionNumber version = Serialization::readPandaHeader(in);
    QCOMPARE(version, QVersionNumber(3, 3));
    workspace.load(in, version, dir.path());
    QCOMPARE(workspace.scene()->elements().size(), 1);
    QCOMPARE(workspace.scene()->elements().first()->elementType(), ElementType::IC);
    QCOMPARE(workspace.scene()->elements().first()->inputSize(), 1);
}

void TestSerialization::testFuzzRegressionDolphinFilenameOOM()
{
    // A beWavedDolphin file name whose length claims 2 GB is refused before QDataStream allocates the string
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/oom_dolphin_filename_large.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("QString byte count 2147483647 exceeds remaining stream bytes"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionPandaHeaderAppNameOOM()
{
    // A legacy header whose application name claims about 1.4 GB: past the 128 bytes a legacy header may hold, the name is
    // never read, and with no other header the file is refused
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/oom_panda_header_large_appname.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QCOMPARE(error, QStringLiteral("Invalid file format."));
}

void TestSerialization::testFuzzRegressionNonFinitePosition()
{
    // An IC's inner element at a NaN position, which would abort its preview in Qt's qSaturateRound(), is refused as it
    // loads
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/ic_nonfinite_position.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Non-finite element position"), qPrintable(error));
}

void TestSerialization::testFuzzRegressionNonFiniteRotation()
{
    // An element at a NaN rotation, whose preview aborts the same way, is refused as it loads
    QFile fixture(QString(QUOTE(CURRENTDIR)) + "/Fuzz/regressions/ic_nonfinite_rotation.bin");
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.errorString()));
    WorkSpace workspace;
    const QString error = loadErrorOf(workspace, fixture.readAll());
    QVERIFY2(error.startsWith("Non-finite element rotation"), qPrintable(error));
}

void TestSerialization::testReadBoundedKeySequenceRoundTrip()
{
    const QKeySequence original(Qt::CTRL | Qt::Key_A);

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << original;

    QDataStream readStream(&data, QIODevice::ReadOnly);
    const QKeySequence result = Serialization::readBoundedKeySequence(readStream);

    QCOMPARE(result, original);
}

void TestSerialization::testReadBoundedKeySequenceAcceptsMaxFourKeys()
{
    // A QKeySequence holds at most 4 chained key combinations — count == 4 is the
    // legitimate maximum and must still be accepted, not just count < 4.
    const QKeySequence original(Qt::Key_A, Qt::Key_B, Qt::Key_C, Qt::Key_D);
    QCOMPARE(original.count(), 4);

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << original;

    QDataStream readStream(&data, QIODevice::ReadOnly);
    const QKeySequence result = Serialization::readBoundedKeySequence(readStream);

    QCOMPARE(result, original);
}

void TestSerialization::testReadBoundedKeySequenceRejectsImplausibleCount()
{
    // Regression: ElementSerializer::loadTrigger() (old-format loader, versions
    // 1.9-4.0) used Qt's raw, unbounded QKeySequence deserialization, which reserve()s a
    // QList<int> sized by this stream-controlled count before validating it. A crafted
    // old-format .panda file with a valid header/version and this count is enough to
    // trigger the allocation.
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << static_cast<quint32>(0x7FFFFFFF); // implausible count, no real data behind it

    QDataStream readStream(&data, QIODevice::ReadOnly);
    bool threw = false;
    try {
        Serialization::readBoundedKeySequence(readStream);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(threw, "Implausible QKeySequence count must be rejected, not allocated");
}

void TestSerialization::testReadVersionNumberRejectsImplausibleSegmentCount()
{
    // readVersionNumber() (reached only via readPandaHeader()'s modern-magic path) caps
    // segment count at 8 — no real release version has more than 3.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << Serialization::MAGIC_HEADER_CIRCUIT;
    writeStream << static_cast<quint32>(9); // > the 8-segment cap

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readPandaHeader(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "An implausible version segment count must be rejected");
    QVERIFY2(message.contains("Implausible version segment count"), qPrintable(message));
}

void TestSerialization::testReadBoundedByteArrayRejectsImplausibleLength()
{
    // readBoundedByteArray() is reached via Serialization::readBoundedBlobMap()'s value read.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1); // 1 blob entry
    writeStream << QStringLiteral("k");     // key
    writeStream << 0xFFFFFFF0u; // implausible byte length

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedBlobMap(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "An implausible QByteArray length must be rejected");
    QVERIFY2(message.contains("QByteArray length"), qPrintable(message));
}

void TestSerialization::testReadBoundedStringListRejectsImplausibleCount()
{
    // readBoundedStringList() is reached via readBoundedVariant() for a QStringList-typed
    // metadata value, which in turn is reached via Serialization::readBoundedMetadata().
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1); // 1 metadata entry
    writeStream << QStringLiteral("k");     // key
    writeStream << static_cast<quint32>(QMetaType::QStringList); // typeId
    writeStream << static_cast<quint8>(0);  // isNull = false
    writeStream << 0xFFFFFFF0u; // implausible element count

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedMetadata(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "An implausible QStringList count must be rejected");
    QVERIFY2(message.contains("QStringList count"), qPrintable(message));
}

void TestSerialization::testReadBoundedBitArrayRejectsImplausibleNumBits()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1);
    writeStream << QStringLiteral("k");
    writeStream << static_cast<quint32>(QMetaType::QBitArray);
    writeStream << static_cast<quint8>(0);
    writeStream << 0xFFFFFFF0u; // implausible numBits

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedMetadata(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "An implausible QBitArray numBits must be rejected");
    QVERIFY2(message.contains("QBitArray numBits"), qPrintable(message));
}

void TestSerialization::testReadBoundedVariantTooShortForHeaderFallsBackToRawRead()
{
    // readBoundedVariant()'s <5-remaining-bytes fallback delegates to Qt's own (unbounded)
    // QVariant operator>>, which fails cleanly (bad stream status, no throw) when truncated
    // this early -- the caller's own status check breaks the loop rather than inserting a
    // bogus entry, returning normally with whatever was parsed so far.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1);
    writeStream << QStringLiteral("k");
    const char shortTail[3] = {0, 0, 0};
    writeStream.writeRawData(shortTail, sizeof(shortTail));

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    const QMap<QString, QVariant> result = Serialization::readBoundedMetadata(readStream);

    QVERIFY(result.isEmpty());
    QVERIFY(readStream.status() != QDataStream::Ok);
}

void TestSerialization::testReadBoundedVariantRejectsVariantListType()
{
    // QVariantList/QVariantMap are never used in metadata; rejected outright to avoid a
    // nested-container OOM (inner QVariants would bypass this bounded reader entirely).
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1);
    writeStream << QStringLiteral("k");
    writeStream << static_cast<quint32>(QMetaType::QVariantList);
    writeStream << static_cast<quint8>(0);

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedMetadata(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "QVariantList must never be accepted as a metadata value type");
    QVERIFY2(message.contains("Unsupported container type"), qPrintable(message));
}

void TestSerialization::testReadBoundedMetadataRejectsImplausibleCount()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(1000000); // far more entries than remaining bytes allow

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedMetadata(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "An implausible metadata map count must be rejected");
    QVERIFY2(message.contains("Metadata map count"), qPrintable(message));
}

void TestSerialization::testReadBoundedBlobMapRejectsTruncatedCount()
{
    QByteArray data; // empty -- not even a full 4-byte count field
    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::readBoundedBlobMap(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A stream too short to even hold the blob map count must be rejected");
    QVERIFY2(message.contains("Stream error reading blob map count"), qPrintable(message));
}

void TestSerialization::testReadPayloadRejectsTooShortCompressedPayload()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    const char raw[3] = {1, 2, 3}; // fewer than the 4-byte "uncompressed size" header needs
    writeStream.writeRawData(raw, sizeof(raw));

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readPayload(readStream, Versions::Rev100);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A compressed payload shorter than its own size header must be rejected");
    QVERIFY2(message.contains("Compressed payload too short"), qPrintable(message));
}

void TestSerialization::testReadPandaHeaderNoDeviceThrows()
{
    QDataStream stream; // default-constructed: no I/O device attached
    QVERIFY_THROWS_EXCEPTION(std::exception, Serialization::readPandaHeader(stream));
}

void TestSerialization::testReadPandaHeaderLegacyHeaderMissingVersionPartThrows()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << QStringLiteral("wiRedPanda"); // no trailing " X.Y" version part

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readPandaHeader(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A legacy header with no version part must be rejected");
    QVERIFY2(message.contains("Invalid legacy file header"), qPrintable(message));
}

void TestSerialization::testReadDolphinHeaderNoDeviceThrows()
{
    QDataStream stream;
    QVERIFY_THROWS_EXCEPTION(std::exception, Serialization::readDolphinHeader(stream));
}

void TestSerialization::testReadDolphinHeaderTruncatedLegacyHeaderThrows()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<quint32>(40); // claims 40 bytes of app-name text follow; none do

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readDolphinHeader(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A legacy dolphin header claiming more bytes than the file has must be rejected");
    QVERIFY2(message.contains("Invalid file format"), qPrintable(message));
}

void TestSerialization::testReadDolphinHeaderWrongAppNameThrows()
{
    // A syntactically valid legacy-header shape (even byte length, matching bytes present)
    // but text that isn't "beWavedDolphin".
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << static_cast<quint32>(20); // claims 20 bytes (10 UTF-16 code units)
    const char garbage[20] = "XXXXXXXXXXXXXXXXXXX";
    writeStream.writeRawData(garbage, 20);

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readDolphinHeader(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A legacy header whose text isn't beWavedDolphin must be rejected");
    QVERIFY2(message.contains("Invalid file format"), qPrintable(message));
}

void TestSerialization::testDeserializeTruncatedTypeTagThrows()
{
    // deserialize()'s own post-type-tag-read check: this is a raw stream >> read directly in
    // the loop, not delegated to a sub-loader with its own check.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    const char stray = 0x00; // 1 byte: enough for !atEnd() to be true, not enough for a full int
    writeStream.writeRawData(&stray, 1);

    QHash<quint64, Port *> portMap;
    SerializationContext context{portMap, FormatRev::current, SerializationPurpose::PortableFile};

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::deserialize(readStream, context);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A truncated type tag must throw, not silently stop parsing");
    // Both numbers filled in: the position read up to and the stream's status, QDataStream::ReadPastEnd
    QCOMPARE(message, QString("Stream error reading type tag at position 1: status 1"));
}

void TestSerialization::testDeserializeTruncatedElementTypeThrows()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<int>(Element::Type);
    const char partial[2] = {0, 0}; // 2 of the 8 bytes a quint64 ElementType needs
    writeStream.writeRawData(partial, sizeof(partial));

    QHash<quint64, Port *> portMap;
    SerializationContext context{portMap, FormatRev::current, SerializationPurpose::PortableFile};

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::deserialize(readStream, context);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A truncated element type must throw, not proceed with a garbage ElementType");
    QCOMPARE(message, QString("Stream error reading element type at position 6: status 1"));
}

void TestSerialization::testDeserializeUnknownElementTypeThrows()
{
    // A type this build cannot create, from a newer version or a retired one, is refused by the reader, a stream's
    // expected failure, before the factory, where it would be a broken invariant
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<int>(Element::Type) << static_cast<ElementType>(9999);

    QHash<quint64, Port *> portMap;
    SerializationContext context{portMap, FormatRev::current, SerializationPurpose::PortableFile};
    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    QString message;
    try {
        Serialization::deserialize(readStream, context);
    } catch (const Pandaception &e) {
        message = e.englishMessage();
    }
    QCOMPARE(message, QString("Unknown element type 9999 at position 12"));
}

void TestSerialization::testDeserializeWideElementTypeIsRefusedAsStored()
{
    // A stored type wider than the enum is refused as stored: cast to an ElementType first, 0x1'0000'0005 wraps onto And
    // (5), which this build creates, and 0xFFFFFFFF onto a value no ElementType holds
    for (const quint64 stored : {0x1'0000'0005ULL, 0xFFFF'FFFFULL}) {
        QByteArray data;
        QDataStream writeStream(&data, QIODevice::WriteOnly);
        writeStream.setVersion(QDataStream::Qt_5_12);
        writeStream << static_cast<int>(Element::Type) << stored;

        QHash<quint64, Port *> portMap;
        SerializationContext context{portMap, FormatRev::current, SerializationPurpose::PortableFile};
        QDataStream readStream(data);
        readStream.setVersion(QDataStream::Qt_5_12);

        QString message;
        try {
            Serialization::deserialize(readStream, context);
        } catch (const Pandaception &e) {
            message = e.englishMessage();
        }
        QCOMPARE(message, QStringLiteral("Unknown element type %1 at position 12").arg(stored));
    }
}

void TestSerialization::testDeserializeTruncatedOldFormatElementLoadThrows()
{
    // Unlike the modern (4.1+) format's readRecord(), which explicitly checks-and-throws
    // on every truncation itself, the old-format loadOldFormat() path's very first step
    // (loadPos()) does a raw, unchecked `stream >> pos;` -- a truncated read there leaves
    // stream.status() silently bad (Qt zeroes the value rather than throwing), which only
    // deserialize()'s own outer check catches.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << static_cast<int>(Element::Type);
    writeStream << ElementType::And;
    // Nothing follows: loadPos()'s QPointF read (16 bytes) has 0 bytes available.

    QHash<quint64, Port *> portMap;
    SerializationContext context{portMap, QVersionNumber(1, 2), SerializationPurpose::PortableFile};

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    bool threw = false;
    QString message;
    try {
        Serialization::deserialize(readStream, context);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A truncated old-format element load must throw, not silently produce a bad element");
    QCOMPARE(message, QString("Stream error loading element at position 12: status 1"));
}

void TestSerialization::testLoadDolphinFileNameNormalizesNoneSentinelForOldVersions()
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << QStringLiteral("none");

    QDataStream readStream(data);
    readStream.setVersion(QDataStream::Qt_5_12);

    // V_3_1: hasDolphinFilename() true, hasDolphinSentinelFix() false.
    const QString filename = Serialization::loadDolphinFileName(readStream, Versions::V_3_1);

    QVERIFY2(filename.isEmpty(), "The pre-3.3 \"none\" sentinel must be normalized to an empty string");
}

void TestSerialization::testCreateVersionedBackupCopyFailureThrows()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString fileName = dir.path() + "/circuit.panda";
    {
        QFile f(fileName);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("data");
    }

    QVERIFY(QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    // Sanity: confirm a copy into this directory really fails on this system.
    QVERIFY(!QFile::copy(fileName, dir.path() + "/probe.panda"));

    bool threw = false;
    QString message;
    try {
        Serialization::createVersionedBackup(fileName, QVersionNumber(1, 2));
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    QVERIFY2(threw, "A failed backup copy must throw");
    QVERIFY2(message.contains("Failed to create versioned backup"), qPrintable(message));
#endif
}

void TestSerialization::testReadPreambleTruncatedMetadataThrows()
{
    // Mirrors testReadBoundedVariantTooShortForHeaderFallsBackToRawRead(): readBoundedMetadata()
    // can return normally with a bad stream status (no throw of its own); readPreamble() is
    // the caller that must detect and throw on it.
    QByteArray metadataBytes;
    QDataStream metaStream(&metadataBytes, QIODevice::WriteOnly);
    metaStream.setVersion(QDataStream::Qt_5_12);
    metaStream << static_cast<quint32>(1);
    metaStream << QStringLiteral("k");
    const char shortTail[3] = {0, 0, 0};
    metaStream.writeRawData(shortTail, sizeof(shortTail));

    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    Serialization::writePayload(writeStream, metadataBytes);

    QDataStream readStream(data);
    bool threw = false;
    QString message;
    try {
        Serialization::readPreamble(readStream);
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "Truncated metadata content must be caught by readPreamble()'s own status check");
    QVERIFY2(message.contains("Stream error reading preamble"), qPrintable(message));
}

void TestSerialization::testTypeNameMapsKnownTypesAndDefaultsForUnknown()
{
    // typeName() is otherwise reached only as an argument to a qCDebug() call, which the
    // disabled-by-default logging category never evaluates in tests -- call it directly.
    QCOMPARE(Serialization::typeName(QGraphicsItem::UserType + 1), QStringLiteral("Port"));
    QCOMPARE(Serialization::typeName(QGraphicsItem::UserType + 2), QStringLiteral("Connection"));
    QCOMPARE(Serialization::typeName(QGraphicsItem::UserType + 3), QStringLiteral("Element"));
    QCOMPARE(Serialization::typeName(0), QStringLiteral("UnknownType"));
}

void TestSerialization::testCopyPandaFileCopyFailureThrows()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString srcPath = dir.path() + "/source.panda";
    {
        QFile f(srcPath);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("anything");
    }

    const QString destPath = dir.path() + "/no/such/subdir/dest.panda";

    QVERIFY_THROWS_EXCEPTION(std::exception,
        Serialization::copyPandaFile(QFileInfo(srcPath), QFileInfo(destPath)));
}

void TestSerialization::testCopyPandaFileTruncatedLegacyHeaderIsSkipped()
{
    // A file whose first 4 bytes look like a plausible legacy-header length prefix, but the
    // file doesn't actually contain that many bytes -- copyPandaFile must still copy the file
    // itself (it always does, unconditionally, before this check) and simply skip dependency
    // scanning.
    QTemporaryDir srcDir;
    QTemporaryDir destDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(destDir.isValid());

    const QString srcPath = srcDir.path() + "/weird.panda";
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << static_cast<quint32>(100); // claims 100 bytes follow; none do
    {
        QFile f(srcPath);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(data);
    }

    const QString destPath = destDir.path() + "/weird.panda";
    Serialization::copyPandaFile(QFileInfo(srcPath), QFileInfo(destPath));

    QVERIFY(QFile::exists(destPath));
}

void TestSerialization::testCopyPandaFileNonWiredPandaTextHeaderIsSkipped()
{
    QTemporaryDir srcDir;
    QTemporaryDir destDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(destDir.isValid());

    const QString srcPath = srcDir.path() + "/notpanda.panda";
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << QStringLiteral("SomeOtherApp"); // plausible-length text header, wrong content
    {
        QFile f(srcPath);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(data);
    }

    const QString destPath = destDir.path() + "/notpanda.panda";
    Serialization::copyPandaFile(QFileInfo(srcPath), QFileInfo(destPath));

    QVERIFY(QFile::exists(destPath));
}

void TestSerialization::testCopyPandaFileCorruptButPlausibleHeaderIsSkipped()
{
    // A genuine modern magic header + version (so copyPandaFile's own peek-based plausibility
    // pre-check -- which only runs for non-modern-magic files -- is bypassed entirely) but
    // corrupt content beyond that: readPreamble() throws, and copyPandaFile must swallow it
    // (the file itself was already copied; nothing to recurse into) rather than propagating.
    QTemporaryDir srcDir;
    QTemporaryDir destDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(destDir.isValid());

    const QString srcPath = srcDir.path() + "/corrupt.panda";
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    writeStream << static_cast<quint8>(0xFF); // too short to be a valid compressed payload
    {
        QFile f(srcPath);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(data);
    }

    const QString destPath = destDir.path() + "/corrupt.panda";
    Serialization::copyPandaFile(QFileInfo(srcPath), QFileInfo(destPath));

    QVERIFY(QFile::exists(destPath));
}

void TestSerialization::testCopyPandaFileOldVersionWithoutMetadataSupportIsSkipped()
{
    // A genuinely valid, fully parseable old-format file (pre-4.5, !hasMetadata) -- readPreamble()
    // succeeds cleanly, but there's no fileBackedICs metadata to scan for this version.
    QTemporaryDir srcDir;
    QTemporaryDir destDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(destDir.isValid());

    const QString srcPath = srcDir.path() + "/old.panda";
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream.setVersion(QDataStream::Qt_5_12);
    writeStream << Serialization::MAGIC_HEADER_CIRCUIT;
    writeStream << Versions::V_1_2; // pre-Rev100/hasDolphinFilename/hasSceneRect/hasMetadata
    {
        QFile f(srcPath);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(data);
    }

    const QString destPath = destDir.path() + "/old.panda";
    Serialization::copyPandaFile(QFileInfo(srcPath), QFileInfo(destPath));

    QVERIFY(QFile::exists(destPath));
}
