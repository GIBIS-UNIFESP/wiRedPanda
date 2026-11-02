// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestWirelessNode.h"

#include <memory>

#include <QCoreApplication>
#include <QDataStream>
#include <QGraphicsScene>
#include <QSignalSpy>
#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/SelectionCapabilities.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

void TestWirelessNode::testDefaultModeIsNone()
{
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QVERIFY(node->offersParam(ParamId::Wireless));
}

void TestWirelessNode::testSetTxMode()
{
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);

    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Tx);
    // Tx node still requires a physical input wire (the signal source)
    QVERIFY(node->inputPort()->isRequired());
}

void TestWirelessNode::testSetRxMode()
{
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Rx);

    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Rx);
    // Rx node receives its signal wirelessly — input port must be optional
    QVERIFY(!node->inputPort()->isRequired());
}

void TestWirelessNode::testSetNoneModeRestoresRequired()
{
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isRequired());

    WirelessNode::setMode(*node, WirelessMode::None);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QVERIFY(node->inputPort()->isRequired());
}

void TestWirelessNode::testSaveLoadRoundTrip()
{
    // Save a Tx node, reload it, and verify the mode is preserved.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);
    node->setLabel("CLK");

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        node->save(out, {.purpose = SerializationPurpose::PortableFile});
    }

    auto node2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        node2->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*node2), WirelessMode::Tx);
    QCOMPARE(node2->label(), QStringLiteral("CLK"));
}

void TestWirelessNode::testSetSameModeIdempotent()
{
    // Calling WirelessNode::setMode with the current mode must not corrupt state.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);
    WirelessNode::setMode(*node, WirelessMode::Tx);   // second call — early-return guard makes this a true no-op
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Tx);
    QVERIFY(node->inputPort()->isRequired());

    WirelessNode::setMode(*node, WirelessMode::Rx);
    WirelessNode::setMode(*node, WirelessMode::Rx);   // second call — early-return guard makes this a true no-op
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isRequired());
}

void TestWirelessNode::testAllTransitionsIsRequired()
{
    // Walk through every meaningful mode transition and verify isRequired() at each step.
    // None(T) → Tx(T) → Rx(F) → None(T) → Rx(F) → Tx(T)
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    // Initial state
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QVERIFY(node->inputPort()->isRequired());

    WirelessNode::setMode(*node, WirelessMode::Tx);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Tx);
    QVERIFY(node->inputPort()->isRequired());      // Tx still needs a physical driver

    WirelessNode::setMode(*node, WirelessMode::Rx);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isRequired());     // Rx receives wirelessly

    WirelessNode::setMode(*node, WirelessMode::None);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QVERIFY(node->inputPort()->isRequired());      // back to normal node

    WirelessNode::setMode(*node, WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isRequired());

    WirelessNode::setMode(*node, WirelessMode::Tx);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Tx);
    QVERIFY(node->inputPort()->isRequired());
}

void TestWirelessNode::testSetNoneModeAfterTx()
{
    // Tx → None must restore the input port to required=true,
    // mirroring testSetNoneModeRestoresRequired which only covers Rx → None.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);
    QVERIFY(node->inputPort()->isRequired());   // Tx still requires a physical wire

    WirelessNode::setMode(*node, WirelessMode::None);
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QVERIFY(node->inputPort()->isRequired());   // must still be required after reset
}

void TestWirelessNode::testSaveLoadRxMode()
{
    // Identical to testSaveLoadRoundTrip but for Rx mode — ensures the Rx
    // branch of ElementSerializer::saveParameters()/loadParameters() is exercised.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Rx);
    node->setLabel(QStringLiteral("DATA"));

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        node->save(out, {.purpose = SerializationPurpose::PortableFile});
    }

    auto node2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        node2->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*node2), WirelessMode::Rx);
    QCOMPARE(node2->label(), QStringLiteral("DATA"));
    // Rx port must remain optional after round-trip
    QVERIFY(!node2->inputPort()->isRequired());
}

void TestWirelessNode::testLabelUsedAsChannelName()
{
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    // The label field doubles as the wireless channel name
    node->setLabel("DATA_BUS");
    QCOMPARE(node->label(), QStringLiteral("DATA_BUS"));

    WirelessNode::setMode(*node, WirelessMode::Rx);
    // Mode and label are independent; label is still accessible after mode change
    QCOMPARE(node->label(), QStringLiteral("DATA_BUS"));
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Rx);
}

void TestWirelessNode::testSaveLoadNoneMode()
{
    // A Node explicitly cycled through Tx and back to None must load back as None.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);
    WirelessNode::setMode(*node, WirelessMode::None);  // reset to None before saving
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        node->save(out, {.purpose = SerializationPurpose::PortableFile});
    }

    auto node2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        node2->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*node2), WirelessMode::None);
    // None mode must restore the port to required=true
    QVERIFY(node2->inputPort()->isRequired());
}

void TestWirelessNode::testLabelPreservedAfterModeChange()
{
    // Switching wireless mode must never modify the element label.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    node->setLabel("CHANNEL_A");

    WirelessNode::setMode(*node, WirelessMode::Tx);
    QCOMPARE(node->label(), QStringLiteral("CHANNEL_A"));

    WirelessNode::setMode(*node, WirelessMode::Rx);
    QCOMPARE(node->label(), QStringLiteral("CHANNEL_A"));

    WirelessNode::setMode(*node, WirelessMode::None);
    QCOMPARE(node->label(), QStringLiteral("CHANNEL_A"));
}

void TestWirelessNode::testHasWirelessModeFalseForNonNode()
{
    // offersParam(ParamId::Wireless) must be false for elements that are not Nodes.
    auto elm = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::And));
    QVERIFY(elm != nullptr);
    QVERIFY(!elm->offersParam(ParamId::Wireless));
}

void TestWirelessNode::testEditorShowsTheWirelessModeOnlyForANode()
{
    // The editor's wireless mode field follows the schema's flag: a node shows it, a gate does not
    const std::unique_ptr<Element> node(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(computeCapabilities({node.get()}).hasWirelessMode);

    const std::unique_ptr<Element> gate(ElementFactory::buildElement(ElementType::And));
    QVERIFY(!computeCapabilities({gate.get()}).hasWirelessMode);
}

// ============================================================================
// Port visibility edge cases
// ============================================================================

void TestWirelessNode::testPortVisibilityTxMode()
{
    // Tx mode hides the output port (signal goes wireless) but keeps input visible.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);

    QVERIFY(node->inputPort()->isVisible());
    QVERIFY(!node->outputPort()->isVisible());
}

void TestWirelessNode::testPortVisibilityRxMode()
{
    // Rx mode hides the input port (signal arrives wirelessly) but keeps output visible.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Rx);

    QVERIFY(!node->inputPort()->isVisible());
    QVERIFY(node->outputPort()->isVisible());
}

void TestWirelessNode::testPortVisibilityAllTransitions()
{
    // Walk through every mode and verify both ports' visibility.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    // None: both visible
    QVERIFY(node->inputPort()->isVisible());
    QVERIFY(node->outputPort()->isVisible());

    // Tx: input visible, output hidden
    WirelessNode::setMode(*node, WirelessMode::Tx);
    QVERIFY(node->inputPort()->isVisible());
    QVERIFY(!node->outputPort()->isVisible());

    // Rx: input hidden, output visible
    WirelessNode::setMode(*node, WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isVisible());
    QVERIFY(node->outputPort()->isVisible());

    // Back to None: both visible again
    WirelessNode::setMode(*node, WirelessMode::None);
    QVERIFY(node->inputPort()->isVisible());
    QVERIFY(node->outputPort()->isVisible());
}

// ============================================================================
// Deserialization robustness
// ============================================================================

void TestWirelessNode::testLoadCorruptedWirelessModeClampsToNone()
{
    // Node::load() must clamp out-of-range wirelessMode values to None.
    // Craft a buffer with wirelessMode=99 and verify it loads as None: save a fresh node's
    // base Element portion, then write a Node-specific map with an invalid mode.
    QByteArray finalBuffer;
    {
        auto baseElm = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
        QDataStream out(&finalBuffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        // Save the Element base portion
        baseElm->save(out, {.purpose = SerializationPurpose::PortableFile});
        // Write the Node-specific map with an invalid wirelessMode
        QMap<QString, QVariant> map;
        map.insert("wirelessMode", 99);
        out << map;
    }

    // Load it back
    auto loadNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&finalBuffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        loadNode->load(in, ctx);
    }

    // Must clamp to None
    QCOMPARE(WirelessNode::mode(*loadNode), WirelessMode::None);
    QVERIFY(loadNode->inputPort()->isRequired());
}

void TestWirelessNode::testLoadNegativeWirelessModeClampsToNone()
{
    // Negative values (e.g. -1) must also clamp to None.
    auto baseElm = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        baseElm->save(out, {.purpose = SerializationPurpose::PortableFile});
        QMap<QString, QVariant> map;
        map.insert("wirelessMode", -1);
        out << map;
    }

    auto loadNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        loadNode->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*loadNode), WirelessMode::None);
    QVERIFY(loadNode->inputPort()->isRequired());
}

void TestWirelessNode::testSaveLoadRxPortVisibility()
{
    // After saving and loading an Rx node, port visibility must be preserved:
    // input hidden, output visible.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Rx);
    node->setLabel("VIS_TEST");

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        node->save(out, {.purpose = SerializationPurpose::PortableFile});
    }

    auto node2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        node2->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*node2), WirelessMode::Rx);
    QVERIFY(!node2->inputPort()->isVisible());
    QVERIFY(node2->outputPort()->isVisible());
}

void TestWirelessNode::testSaveLoadTxPortVisibility()
{
    // Tx mode hides the output port. This must survive a save/load round-trip.
    auto node = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    WirelessNode::setMode(*node, WirelessMode::Tx);
    node->setLabel("TX_VIS");

    QByteArray buffer;
    {
        QDataStream out(&buffer, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        node->save(out, {.purpose = SerializationPurpose::PortableFile});
    }

    auto node2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));

    {
        QDataStream in(&buffer, QIODevice::ReadOnly);
        QHash<quint64, Port *> portMap;
        SerializationContext ctx = {.portMap = portMap, .version = Serialization::readPandaHeader(in), .purpose = SerializationPurpose::PortableFile};
        node2->load(in, ctx);
    }

    QCOMPARE(WirelessNode::mode(*node2), WirelessMode::Tx);
    QVERIFY(node2->inputPort()->isVisible());
    QVERIFY(!node2->outputPort()->isVisible());
}

void TestWirelessNode::testWirelessIndicatorHandlesBusConflictError()
{
    // The indicator's Status::Error colour is only reachable via a genuine
    // multi-driver bus conflict (two real Connections into the same input port) --
    // ElementSimState::updateInputs() only produces Error that way, never through
    // the connectPredecessor() shortcut other tests use.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);

    auto *node = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(node != nullptr);
    WirelessNode::setMode(*node, WirelessMode::Tx); // the presenter draws the indicator

    Element vcc{ElementType::InputVcc};
    Element gnd{ElementType::InputGnd};
    builder.add(node, &vcc, &gnd);
    builder.connect(&vcc, 0, node, 0);
    builder.connect(&gnd, 0, node, 0); // second driver on the same input -> bus conflict

    QCOMPARE(node->inputPort()->connections().size(), 2);
    QVERIFY(!node->inputPort()->isValid());

    auto *sim = builder.initSimulation();
    sim->update();

    QCOMPARE(node->outputPort()->status(), Status::Error);
    QCOMPARE(node->param<int>(ParamId::Carried), static_cast<int>(Status::Error));
}

void TestWirelessNode::testANewLevelCarriedRepaintsTheNode()
{
    // The presenter draws the indicator in the colour of the level the node carries, so a new level repaints it
    QGraphicsScene scene;
    auto *node = ElementFactory::buildElement(ElementType::Node); // the scene takes ownership
    scene.addItem(node);
    WirelessNode::setMode(*node, WirelessMode::Tx);
    Element source{ElementType::InputVcc};
    source.initSimulationVectors(0, 1);
    node->initSimulationVectors(1, 1);
    node->connectPredecessor(0, &source, 0);
    QCoreApplication::processEvents();

    QSignalSpy repainted(&scene, &QGraphicsScene::changed);
    for (const Status level : {Status::Active, Status::Inactive}) {
        repainted.clear();
        source.setOutputValue(level);
        node->updateLogic();
        QCOMPARE(node->param<int>(ParamId::Carried), static_cast<int>(level));
        QCoreApplication::processEvents();
        QVERIFY2(!repainted.isEmpty(), "the node was not repainted");
    }
    node->connectPredecessor(0, nullptr, 0);
}

void TestWirelessNode::testAPlainNodeCarriesNothing()
{
    // Only a wireless node has an indicator: a plain one passes its input on and carries no level
    Element node{ElementType::Node};
    Element source{ElementType::InputVcc};
    source.initSimulationVectors(0, 1);
    node.initSimulationVectors(1, 1);
    node.connectPredecessor(0, &source, 0);
    source.setOutputValue(Status::Active);
    node.updateLogic();
    QCOMPARE(node.outputValue(0), Status::Active);
    QCOMPARE(node.param<int>(ParamId::Carried), static_cast<int>(Status::Unknown));
}

void TestWirelessNode::testAWirelessNodeLeftUndrivenCarriesUnknown()
{
    // An input with no driver reads its default, Unknown for a node, and the indicator shows it in place of the level
    // the node carried before
    Element node{ElementType::Node};
    WirelessNode::setMode(node, WirelessMode::Tx);
    Element source{ElementType::InputVcc};
    source.initSimulationVectors(0, 1);
    node.initSimulationVectors(1, 1);
    node.connectPredecessor(0, &source, 0);
    source.setOutputValue(Status::Active);
    node.updateLogic();
    QCOMPARE(node.param<int>(ParamId::Carried), static_cast<int>(Status::Active));

    node.connectPredecessor(0, nullptr, 0);
    node.updateLogic();
    QCOMPARE(node.param<int>(ParamId::Carried), static_cast<int>(Status::Unknown));
}

void TestWirelessNode::testLayingOutAnRxNodesPortsLeavesItsInputsLevel()
{
    // Each layout applies the node's attributes again, an Rx input's unchanged requirement among them; that must not
    // put the unconnected input back on its default and flash the level it shows until the simulation runs
    Element node{ElementType::Node};
    WirelessNode::setMode(node, WirelessMode::Rx);
    node.inputPort()->setStatus(Status::Active);
    node.updatePortsProperties();
    QCOMPARE(node.inputPort()->status(), Status::Active);
}

void TestWirelessNode::testRxInputStaysOptionalThroughEditUndoRedo()
{
    // An edit reloads the live node from a snapshot: its ports are updated while it is already Rx, and setting the
    // same mode again changes nothing, so the input stays optional only because the update applies the node's
    // attributes, which follow its mode.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *rx = ElementFactory::buildElement(ElementType::Node);
    builder.add(rx);
    rx->setLabel("A");
    WirelessNode::setMode(*rx, WirelessMode::Rx);

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    rx->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    rx->setLabel("B");
    scene->receiveCommand(new UpdateCommand(QList<Element *>{rx}, oldData, scene));
    QVERIFY(!rx->inputPort()->isRequired());
    QVERIFY(rx->inputPort()->status() != Status::Error);

    scene->undoStack()->undo();
    QCOMPARE(rx->label(), QStringLiteral("A"));
    QVERIFY(!rx->inputPort()->isRequired());
    QVERIFY(rx->inputPort()->status() != Status::Error);

    scene->undoStack()->redo();
    QCOMPARE(rx->label(), QStringLiteral("B"));
    QVERIFY(!rx->inputPort()->isRequired());
    QVERIFY(rx->inputPort()->status() != Status::Error);
}

void TestWirelessNode::testAnUnwiredNodesInputStaysOptionalThroughItsModes()
{
    // An IC's proxy of a boundary input other than a clock's needs no wire (ICLoader): a layout, which a change of the
    // mode makes, applies the node's attributes, and they keep the input optional rather than require it again.
    Element node{ElementType::Node};
    QVERIFY(node.inputPort()->isRequired());

    node.setParam(ParamId::Wired, false);
    QVERIFY(!node.inputPort()->isRequired());

    WirelessNode::setMode(node, WirelessMode::Tx);
    QVERIFY(!node.inputPort()->isRequired());
    WirelessNode::setMode(node, WirelessMode::None);
    QVERIFY(!node.inputPort()->isRequired());
    node.updatePortsProperties();
    QVERIFY(!node.inputPort()->isRequired());

    node.setParam(ParamId::Wired, true);
    QVERIFY(node.inputPort()->isRequired());
}
