// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestInputRotary.h"

#include <algorithm>
#include <memory>

#include <QDataStream>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QKeySequence>
#include <QPainter>
#include <QPixmap>
#include <QPointF>
#include <QSignalSpy>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryFile>
#include <QTest>

#include "App/Element/ElementFactory.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

// ============================================================================
// Port Iteration Tests
// ============================================================================

void TestInputRotary::testInitialPortState()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    QVERIFY(elem != nullptr);

    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    // Initial state should be port 0
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
    QVERIFY(rotary->isOn(0));
}

void TestInputRotary::testNextPortWrapping()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Start at port 0
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);

    // Move to next port
    rotary->operate(Operation::Press);
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);

    // Continue advancing
    for (int i = 2; i < numPorts; ++i) {
        rotary->operate(Operation::Press);
        QCOMPARE(rotary->param<int>(ParamId::Position), i);
    }

    // Should wrap back to 0
    rotary->operate(Operation::Press);
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

void TestInputRotary::testSetPortDirect()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Test setting each port directly
    for (int port = 0; port < numPorts; ++port) {
        rotary->setOn(true, port);
        QCOMPARE(rotary->param<int>(ParamId::Position), port);
        QVERIFY(rotary->isOn(port));
    }
}

void TestInputRotary::testSetPortOutOfBounds()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Set port beyond valid range - should wrap to 0
    rotary->setOn(true, numPorts + 5);
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

void TestInputRotary::testSetPortWrapsToZero()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Set port to exact multiple of size (should wrap to 0)
    rotary->setOn(true, numPorts);
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);

    // Set to 2 * size (should wrap to 0)
    rotary->setOn(true, numPorts * 2);
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

// ============================================================================
// Output Value Tests
// ============================================================================

void TestInputRotary::testOutputValue()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    // Initial output value should be 0
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);

    // Change port and verify output value follows
    // Use port 1 (valid for all rotary configurations)
    rotary->setOn(true, 1);
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);
}

void TestInputRotary::testOutputSize()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    // InputRotary should have valid output size
    int size = rotary->outputSize();
    QVERIFY(size > 0);
    QVERIFY(size <= 16);

    // Output size should match number of output ports
    QCOMPARE(size, rotary->outputs().size());
}

void TestInputRotary::testIsOnCurrentPort()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Test isOn for current port
    for (int port = 0; port < numPorts; ++port) {
        rotary->setOn(true, port);
        QVERIFY(rotary->isOn(port));
    }
}

void TestInputRotary::testIsOnOtherPort()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    // Set to port 0
    rotary->setOn(true, 0);

    const int numPorts = rotary->outputSize();

    // Verify other ports are not on
    for (int port = 1; port < numPorts; ++port) {
        QVERIFY(!rotary->isOn(port));
    }
}

void TestInputRotary::testIsOnAllPorts()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // For each port, exactly one should be "on"
    for (int currentPort = 0; currentPort < numPorts; ++currentPort) {
        rotary->setOn(true, currentPort);

        int onCount = 0;
        for (int port = 0; port < numPorts; ++port) {
            if (rotary->isOn(port)) {
                onCount++;
            }
        }

        // Exactly one port should be on
        QCOMPARE(onCount, 1);
    }
}

// ============================================================================
// Port Configuration Tests
// ============================================================================

void TestInputRotary::testPortConfigurationWithStandardSize_data()
{
    QTest::addColumn<int>("size");

    for (int size : {2, 3, 4, 6, 8, 10, 12, 16}) {
        QTest::newRow(qPrintable(QString::number(size) + " ports")) << size;
    }
}

void TestInputRotary::testPortConfigurationWithStandardSize()
{
    QFETCH(int, size);

    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    rotary->setOutputSize(size);
    QCOMPARE(rotary->outputSize(), size);

    // outputAttributes() names ports "0".."9" for index < 10, then single hex-style
    // letters "A".."F" for index >= 10 (12/16-port sizes only) to stay single-character --
    // assert the exact name, not just non-null/non-empty.
    for (int i = 0; i < size; ++i) {
        auto *port = rotary->outputPort(i);
        QVERIFY(port != nullptr);
        const QString expectedName = i < 10 ? QString::number(i) : QString(QChar('A' + (i - 10)));
        QCOMPARE(port->name(), expectedName);
    }
}

// ============================================================================
// Serialization Tests
// ============================================================================

void TestInputRotary::testSaveCurrentPort()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    // Set to a specific port
    rotary->setOn(true, 3);

    // Save to stream
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    rotary->save(stream, {.purpose = SerializationPurpose::PortableFile});

    // Verify data was written
    QVERIFY(data.size() > 0);
}

void TestInputRotary::testLoadCurrentPort()
{
    // Create element and set port to 1 (valid for all configurations)
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    rotary->setOn(true, 1);

    // Save state
    QByteArray data;
    QDataStream saveStream(&data, QIODevice::WriteOnly);
    rotary->save(saveStream, {.purpose = SerializationPurpose::PortableFile});
    elem.reset();

    // Create new element and load state
    auto elem2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary2 = elem2.get();
    QCOMPARE(rotary2->elementType(), ElementType::InputRotary);

    QDataStream loadStream(data);
    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, QVersionNumber(4, 1), SerializationPurpose::PortableFile, {}};
    rotary2->load(loadStream, context);

    // Verify port was loaded correctly
    QCOMPARE(rotary2->param<int>(ParamId::Position), 1);
}

void TestInputRotary::testSaveLoadPreservesState()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int testPort = 1;  // Use valid port (all rotaries have at least 2 ports)
    rotary->setOn(true, testPort);

    // Save and load cycle
    QByteArray data;
    QDataStream saveStream(&data, QIODevice::WriteOnly);
    rotary->save(saveStream, {.purpose = SerializationPurpose::PortableFile});
    elem.reset();

    // Load into new element
    auto elem2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary2 = elem2.get();
    QCOMPARE(rotary2->elementType(), ElementType::InputRotary);

    QDataStream loadStream(data);
    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, QVersionNumber(4, 1), SerializationPurpose::PortableFile, {}};
    rotary2->load(loadStream, context);

    // Verify state preserved
    QCOMPARE(rotary2->param<int>(ParamId::Position), testPort);
}

// ============================================================================
// State Management Tests
// ============================================================================

void TestInputRotary::testMultipleSetOn()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Select each port in turn
    for (int expectedPort = 0; expectedPort < numPorts; ++expectedPort) {
        rotary->setOn(true, expectedPort);
        QCOMPARE(rotary->param<int>(ParamId::Position), expectedPort);
    }
}

void TestInputRotary::testPortStatusAfterSetOn()
{
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    auto *rotary = elem.get();
    QCOMPARE(rotary->elementType(), ElementType::InputRotary);

    const int numPorts = rotary->outputSize();

    // Set a port and verify status of all ports
    const int activePort = 1;  // Use valid port
    rotary->setOn(true, activePort);

    // Verify active port has Active status
    auto *activePortObj = rotary->outputPort(activePort);
    QVERIFY(activePortObj != nullptr);
    QCOMPARE(activePortObj->status(), Status::Active);

    // Verify all other ports are Inactive
    for (int port = 0; port < numPorts; ++port) {
        if (port == activePort) {
            continue;
        }
        auto *portObj = rotary->outputPort(port);
        QVERIFY(portObj != nullptr);
        QCOMPARE(portObj->status(), Status::Inactive);
    }
}

// ============================================================================
// Basic InputRotary Test (migrated from testelements.cpp)
// ============================================================================

void TestInputRotary::testInputRotary()
{
    // Test InputRotary basic properties
    auto rotary = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    QVERIFY(rotary != nullptr);

    // Check that it's an InputRotary
    auto *inputRotary = rotary.get();
    QCOMPARE(inputRotary->elementType(), ElementType::InputRotary);

    // Test initial state (should start at position 0)
    QCOMPARE(inputRotary->param<int>(ParamId::Position), 0);

    // Test output size
    int initialSize = inputRotary->outputSize();
    QVERIFY(initialSize > 0);

    // Test that only current port is ON
    for (int i = 0; i < initialSize; ++i) {
        if (i == 0) {
            QCOMPARE(inputRotary->isOn(i), true);
        } else {
            QCOMPARE(inputRotary->isOn(i), false);
        }
    }

    // Test setting position directly to port 2 — requires at least 3 ports
    inputRotary->setOutputSize(3);
    QVERIFY(inputRotary->outputSize() == 3);
    inputRotary->setOn(true, 2);
    QCOMPARE(inputRotary->param<int>(ParamId::Position), 2);

    // Verify only port 2 is now ON
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(inputRotary->isOn(i), (i == 2));
    }

    // Test different output sizes
    for (int size : {2, 3, 4, 6, 8, 10, 12, 16}) {
        inputRotary->setOutputSize(size);
        QCOMPARE(inputRotary->outputSize(), size);

        // Verify starting at 0
        QCOMPARE(inputRotary->param<int>(ParamId::Position), 0);

        // Verify only position 0 is ON
        for (int i = 0; i < size; ++i) {
            QCOMPARE(inputRotary->isOn(i), (i == 0));
        }
    }

    // Test locked state. setOn(bool, int) is the direct/programmatic API (used by load(),
    // MCP, etc.) and deliberately ignores the lock (ParamId::Locked) -- only mousePressEvent()'s
    // interactive path checks it (see testMousePressWhileLockedDoesNotAdvance).
    inputRotary->setOutputSize(4);
    inputRotary->setLocked(true);
    QVERIFY(inputRotary->isLocked());

    inputRotary->setOn(true, 2);
    QCOMPARE(inputRotary->param<int>(ParamId::Position), 2);

    inputRotary->setLocked(false);
    QVERIFY(!inputRotary->isLocked());

    // Test output ports exist
    QCOMPARE(inputRotary->outputs().size(), 4);
}

void TestInputRotary::testSetOnNegativePortClamps()
{
    // Regression test (F13): load() passes raw file values to setOn, and a
    // negative position bypassed the upper-bound clamp — no port matched in
    // the output loop, leaving the rotary with no active output at all.
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    rotary->setOn(true, -5);

    QCOMPARE(rotary->outputPort(0)->status(), Status::Active);
    for (int i = 1; i < rotary->outputSize(); ++i) {
        QCOMPARE(rotary->outputPort(i)->status(), Status::Inactive);
    }
}

void TestInputRotary::testPortConfigurationWithNonStandardPortCount()
{
    // outputAttributes() only lists layouts for the "standard" rotary
    // sizes (2,3,4,6,8,10,12,16); the property-shortcut cycle changes output count one
    // step at a time through the full [minOutputSize, maxOutputSize] range, so a
    // non-standard size (e.g. 5) is reachable in normal use and takes the layout for any other count.
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    rotary->setOutputSize(5);
    QCOMPARE(rotary->outputSize(), 5);

    for (int i = 0; i < 5; ++i) {
        auto *port = rotary->outputPort(i);
        QVERIFY(port != nullptr);
        QCOMPARE(port->pos(), QPointF(32, i * 16));
        QCOMPARE(port->name(), QString::number(i + 1));
    }
}

void TestInputRotary::testPainting()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);
    rotary->setOutputSize(4);
    rotary->setOn(true, 2); // exercises the arrow-overlay branch for a non-zero port too

    QPixmap pixmap(128, 128);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    QStyleOptionGraphicsItem option;
    rotary->paint(&painter, &option, nullptr);
    painter.end();

    QVERIFY2(TestUtils::pixmapHasInk(pixmap), "InputRotary paint() must draw visible pixels");
}

void TestInputRotary::testAHighLevelSelectsThePort()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    rotary->setOn(true, 1);
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);
}

void TestInputRotary::testALowLevelSelectsNothing()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    rotary->setOn(true, 1);
    rotary->setOn(false, 3); // a low level, a waveform's low cell among them, selects nothing
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);
}

namespace TestInputRotaryDetail {

/// Whether a QGraphicsScene::changed() signal \a spy caught repainted the middle of \a rotary's dial, which the arrow
/// covers and no port does: the outputs repaint for their new levels too.
bool repaintedDial(const QSignalSpy &spy, const Element *rotary)
{
    const QPointF middle = rotary->mapToScene(32, 32);
    return std::any_of(spy.cbegin(), spy.cend(), [middle](const QList<QVariant> &signal) {
        const auto regions = signal.at(0).value<QList<QRectF>>();
        const auto covers = [middle](const QRectF &region) { return region.contains(middle); };
        return std::any_of(regions.cbegin(), regions.cend(), covers);
    });
}

/// Whether \a rotary's outputs show \a selected alone on.
bool drivesOnly(const Element *rotary, const int selected)
{
    for (int port = 0; port < rotary->outputSize(); ++port) {
        if (rotary->outputPort(port)->status() != ((port == selected) ? Status::Active : Status::Inactive)) {
            return false;
        }
    }
    return true;
}

} // namespace TestInputRotaryDetail

void TestInputRotary::testANewSelectionRepaintsTheDial()
{
    // The presenter turns the arrow to the selected output, so a new selection repaints the dial. A scene with no view
    // reports what it repaints
    QGraphicsScene scene;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary); // the scene takes ownership
    scene.addItem(rotary);
    QCoreApplication::processEvents();

    QSignalSpy repainted(&scene, &QGraphicsScene::changed);
    for (const int port : {1, 0}) {
        repainted.clear();
        rotary->setOn(true, port);
        QCOMPARE(rotary->param<int>(ParamId::Position), port);
        QCoreApplication::processEvents();
        QVERIFY2(TestInputRotaryDetail::repaintedDial(repainted, rotary), "the dial was not repainted");
    }
}

void TestInputRotary::testAResetAndARestoreOfTheSimulationShowTheSelection()
{
    // A waveform's sweep resets the simulation's state, the selection with it, and restores the live one after: each
    // shows on the dial and the outputs, though neither is a change of the circuit
    QGraphicsScene scene;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary); // the scene takes ownership
    scene.addItem(rotary);
    rotary->setOutputSize(4);
    rotary->initSimulationVectors(rotary->inputSize(), rotary->outputSize());
    rotary->setOn(true, 2);
    rotary->updateSourceOutputs();
    QVector<Status> saved;
    rotary->saveSimState(saved);
    QCoreApplication::processEvents();

    QSignalSpy repainted(&scene, &QGraphicsScene::changed);
    rotary->resetSimState();
    QCoreApplication::processEvents();
    QVERIFY(TestInputRotaryDetail::drivesOnly(rotary, 0));
    QVERIFY2(TestInputRotaryDetail::repaintedDial(repainted, rotary), "the reset's selection was not drawn");

    repainted.clear();
    int cursor = 0;
    rotary->restoreSimState(saved, cursor);
    QCoreApplication::processEvents();
    QVERIFY(TestInputRotaryDetail::drivesOnly(rotary, 2));
    QVERIFY2(TestInputRotaryDetail::repaintedDial(repainted, rotary), "the restored selection was not drawn");
}

void TestInputRotary::testMousePressAdvancesPort()
{
    Scene scene;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    rotary->setPos(0, 0);
    scene.addItem(rotary);

    QCOMPARE(rotary->param<int>(ParamId::Position), 0);

    QGraphicsSceneMouseEvent pressEvent(QEvent::GraphicsSceneMousePress);
    pressEvent.setScenePos(rotary->scenePos());
    pressEvent.setButton(Qt::LeftButton);
    pressEvent.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(&scene, &pressEvent);

    QCOMPARE(rotary->param<int>(ParamId::Position), 1);

    // A new rotary has two outputs, and from the last one a press selects the first again
    QCOMPARE(rotary->outputSize(), 2);
    QGraphicsSceneMouseEvent releaseEvent(QEvent::GraphicsSceneMouseRelease);
    releaseEvent.setScenePos(rotary->scenePos());
    releaseEvent.setButton(Qt::LeftButton);
    QCoreApplication::sendEvent(&scene, &releaseEvent);
    QCoreApplication::sendEvent(&scene, &pressEvent);
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

void TestInputRotary::testMousePressWhileLockedDoesNotAdvance()
{
    // mousePressEvent()'s "!isLocked() && button==LeftButton" guard is the one place that
    // actually respects the lock (setOn() itself deliberately bypasses it -- see
    // testInputRotary's locked-state section).
    Scene scene;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    rotary->setPos(0, 0);
    rotary->setLocked(true);
    scene.addItem(rotary);

    QCOMPARE(rotary->param<int>(ParamId::Position), 0);

    QGraphicsSceneMouseEvent pressEvent(QEvent::GraphicsSceneMousePress);
    pressEvent.setScenePos(rotary->scenePos());
    pressEvent.setButton(Qt::LeftButton);
    pressEvent.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(&scene, &pressEvent);

    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

void TestInputRotary::testSetAppearanceCustom()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    QTemporaryFile tempFile("XXXXXX.svg");
    QVERIFY(tempFile.open());
    tempFile.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"64\"/>");
    tempFile.close();

    // The dial has one picture, its first slot, which a custom picture replaces
    rotary->setAppearance(false, tempFile.fileName());
    QVERIFY(!rotary->externalFiles().isEmpty());
    QCOMPARE(rotary->appearance().alternativeAppearances(), QStringList{tempFile.fileName()});
    QVERIFY(!rotary->appearance().usingDefaultAppearance());
}

void TestInputRotary::testSetAppearanceResetToDefault()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    QTemporaryFile tempFile("XXXXXX.svg");
    QVERIFY(tempFile.open());
    tempFile.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"64\"/>");
    tempFile.close();
    rotary->setAppearance(false, tempFile.fileName());
    QVERIFY(!rotary->externalFiles().isEmpty());

    rotary->setAppearance(true, "");
    QVERIFY(rotary->externalFiles().isEmpty());
}

void TestInputRotary::testLoadOldFormatBareFields()
{
    // Hand-built old-format (pre-4.1) stream, mirroring ElementSerializer::
    // loadOldFormat()'s exact field order. InputRotary has 0 inputs and (at construction)
    // 2 outputs; appearance-name count is written as 0 to skip that loop entirely.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << QPointF(0.0, 0.0);   // loadPos
    writeStream << 0.0;                 // loadRotation (qreal)
    writeStream << QString("label");    // loadLabel (hasLabels since V_1_2)
    writeStream << quint64(2) << quint64(16) << quint64(0) << quint64(1); // loadPortsSize (V_1_3)
    writeStream << QKeySequence();      // loadTrigger (V_1_9)
    writeStream << quint64(0);          // loadInputPorts: inputSize = 0
    writeStream << quint64(2);          // loadOutputPorts: outputSize = 2
    for (int i = 0; i < 2; ++i) {
        writeStream << quint64(i);
        writeStream << QString("old %1").arg(i);
        writeStream << 0;
    }
    writeStream << quint64(0); // appearance-names count = 0 (hasAppearanceNames is true at V_3_1)
    writeStream << 1;          // the rotary's bare selection, before 4.1
    writeStream << true;       // hasLockState is true at V_3_1 -- the bare lock flag

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, Versions::V_3_1, SerializationPurpose::PortableFile};

    Element rotary{ElementType::InputRotary};
    QDataStream readStream(data);
    rotary.load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
    QCOMPARE(rotary.param<int>(ParamId::Position), 1);
    QVERIFY(rotary.isLocked());
}

void TestInputRotary::testLoadLockedFlagFromMap()
{
    auto rotary1 = std::make_unique<Element>(ElementType::InputRotary);
    rotary1->setLocked(true);

    QByteArray data;
    QDataStream saveStream(&data, QIODevice::WriteOnly);
    // InMemorySnapshot writes "locked" unconditionally (PortableFile elides a false-default,
    // but this test needs true to round-trip, which PortableFile would also write -- either
    // purpose works here since the lock is true; InMemorySnapshot is used for consistency
    // with other whole-state round-trip tests).
    rotary1->save(saveStream, {.purpose = SerializationPurpose::InMemorySnapshot});

    auto rotary2 = std::make_unique<Element>(ElementType::InputRotary);
    QDataStream loadStream(data);
    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, FormatRev::current, SerializationPurpose::InMemorySnapshot};
    rotary2->load(loadStream, context);

    QVERIFY(rotary2->isLocked());
}
