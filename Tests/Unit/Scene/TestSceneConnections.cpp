// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestSceneConnections.h"

#include <algorithm>
#include <memory>

#include <QCoreApplication>
#include <QTemporaryDir>

#include "App/Core/ThemeManager.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElements/Node.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Scene/WirelessLink.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// A circuit to select things in, one element below the other.
struct HighlightCircuit {
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    int rows = 0;

    GraphicElement *add(const ElementType type)
    {
        auto *element = ElementFactory::buildElement(type);
        element->setPos(0, 64 * rows++);
        scene->addItem(element);
        return element;
    }

    Node *addNode(const WirelessMode mode, const QString &channel)
    {
        auto *node = qobject_cast<Node *>(add(ElementType::Node));
        node->setLabel(channel);
        node->setWirelessMode(mode);
        return node;
    }

    Connection *connect(GraphicElement *from, GraphicElement *to, const int toPort = 0)
    {
        auto *wire = new Connection();
        wire->setStartPort(from->outputPort(0));
        wire->setEndPort(to->inputPort(toPort));
        scene->addItem(wire);
        return wire;
    }

    /// Selects only \a item, or nothing, and lets the highlights follow.
    void select(QGraphicsItem *item)
    {
        scene->clearSelection();
        if (item) {
            item->setSelected(true);
        }
        settle();
    }

    static void settle() { QCoreApplication::sendPostedEvents(); }

    /// The wires, wireless nodes and ports that are highlighted.
    QSet<const void *> highlighted() const
    {
        QSet<const void *> result;
        const auto items = scene->items();
        for (auto *item : items) {
            if (auto *wire = qgraphicsitem_cast<Connection *>(item); wire && wire->highLight()) {
                result.insert(wire);
            } else if (auto *port = qgraphicsitem_cast<Port *>(item); port && isYellow(port)) {
                result.insert(port);
            } else if (auto *node = qobject_cast<Node *>(qgraphicsitem_cast<GraphicElement *>(item)); node && node->highLight()) {
                result.insert(node);
            }
        }
        return result;
    }

    /// The dashed lines that can be seen.
    QList<QLineF> lines() const
    {
        QList<QLineF> result;
        const auto items = scene->items();
        for (auto *item : items) {
            if (const auto *link = dynamic_cast<WirelessLink *>(item); link && !link->line().isNull()) {
                result.append(link->line());
            }
        }
        return result;
    }

    /// Returns \c true if a dashed line goes from the edge of \a sender to the edge of \a receiver.
    bool isJoined(const Node *sender, const Node *receiver) const
    {
        const QLineF centers(sender->mapToScene(sender->pixmapCenter()), receiver->mapToScene(receiver->pixmapCenter()));
        const auto lines_ = lines();
        return std::any_of(lines_.cbegin(), lines_.cend(), [&centers](const QLineF &line) {
            const auto isAtEdge = [](const QPointF &center, const QPointF &end) {
                return qAbs(QLineF(center, end).length() - Node::haloRadius) < 0.01;
            };
            return isAtEdge(centers.p1(), line.p1()) && isAtEdge(centers.p2(), line.p2())
                && (qAbs(line.length() + 2 * Node::haloRadius - centers.length()) < 0.01);
        });
    }

    static bool isYellow(const Port *port) { return port->brush().color() == ThemeManager::attributes().m_portHoverPort; }
};

using Items = QSet<const void *>;

} // namespace

void TestSceneConnections::initTestCase()
{
    // Initialize test environment
    QVERIFY(m_tempDir.isValid());
}

void TestSceneConnections::init()
{
    // Set up test for each case
    QVERIFY(m_tempDir.isValid());
}

// ============================================================
// Connection State and Query Tests
// ============================================================

void TestSceneConnections::testConnectionCountInitiallyZero()
{
    // Create a scene
    Scene scene;

    // Create two logic gates
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene.addItem(andGate);

    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    orGate->setPos(150, 0);
    scene.addItem(orGate);

    // Initially, no connections
    // We verify by checking elements are present but not connected
    QCOMPARE(scene.elements().size(), 2);

    // Get ports
    const auto &andOutputs = andGate->outputs();
    const auto &orInputs = orGate->inputs();

    QCOMPARE(andOutputs.size(), 1);
    QCOMPARE(orInputs.size(), 2);

    // Output should have no connections initially
    QCOMPARE(andOutputs[0]->connections().size(), 0);
}

void TestSceneConnections::testConnectionQueryAfterWiring()
{
    // Create a scene
    Scene scene;

    // Create logic gates
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene.addItem(andGate);

    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    orGate->setPos(150, 0);
    scene.addItem(orGate);

    // Create a connection manually
    auto *connection = new Connection(nullptr);

    // Connect output to input
    auto *output = andGate->outputPort(0);
    auto *input = orGate->inputPort(0);

    // Set connection endpoints
    connection->setStartPort(output);
    connection->setEndPort(input);

    // Add connection to scene
    scene.addItem(connection);

    // Verify connection exists
    QCOMPARE(output->connections().size(), 1);
    QCOMPARE(input->connections().size(), 1);
}

void TestSceneConnections::testConnectionListRetrieval()
{
    // Create a scene
    Scene scene;

    // Create multiple logic gates
    auto *and1 = ElementFactory::buildElement(ElementType::And);
    scene.addItem(and1);

    auto *or1 = ElementFactory::buildElement(ElementType::Or);
    or1->setPos(150, 0);
    scene.addItem(or1);

    auto *and2 = ElementFactory::buildElement(ElementType::And);
    and2->setPos(300, 0);
    scene.addItem(and2);

    // Create multiple connections
    auto *conn1 = new Connection(nullptr);
    conn1->setStartPort(and1->outputPort(0));
    conn1->setEndPort(or1->inputPort(0));
    scene.addItem(conn1);

    auto *conn2 = new Connection(nullptr);
    conn2->setStartPort(or1->outputPort(0));
    conn2->setEndPort(and2->inputPort(0));
    scene.addItem(conn2);

    // Verify connection count
    QCOMPARE(and1->outputPort(0)->connections().size(), 1);
    QCOMPARE(or1->outputPort(0)->connections().size(), 1);

    // Verify graph connectivity
    QCOMPARE(scene.elements().size(), 3);
}

// ============================================================
// Connection Creation and Lifecycle Tests
// ============================================================

void TestSceneConnections::testConnectionCreationBetweenPorts()
{
    // Create a scene
    Scene scene;

    // Create two gates
    auto *gate1 = ElementFactory::buildElement(ElementType::And);
    scene.addItem(gate1);

    auto *gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setPos(150, 0);
    scene.addItem(gate2);

    // Get ports
    auto *output = gate1->outputPort(0);
    auto *input = gate2->inputPort(0);

    QVERIFY(output != nullptr);
    QVERIFY(input != nullptr);

    // Create connection
    auto *connection = new Connection(nullptr);
    connection->setStartPort(output);
    connection->setEndPort(input);
    scene.addItem(connection);

    // Verify connection was created
    QVERIFY(output->isConnected(input));
    QCOMPARE(input->connections().size(), 1);
}

void TestSceneConnections::testConnectionWithMultiplePorts()
{
    // Create a scene
    Scene scene;

    // Create gates with multiple ports
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    andGate->setInputSize(4);  // 4 inputs
    scene.addItem(andGate);

    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    orGate->setInputSize(3);  // 3 inputs
    orGate->setPos(150, 0);
    scene.addItem(orGate);

    // Connect multiple ports
    for (int i = 0; i < (std::min)(andGate->inputs().size(), orGate->inputs().size()); ++i) {
        auto *conn = new Connection(nullptr);
        conn->setStartPort(andGate->outputPort(0));
        conn->setEndPort(orGate->inputPort(i));
        scene.addItem(conn);
    }

    // Verify connections
    auto output = andGate->outputPort(0);
    QCOMPARE(output->connections().size(), 3);

    // Each input should track its connections
    for (int i = 0; i < orGate->inputs().size(); ++i) {
        auto *input = orGate->inputPort(i);
        QCOMPARE(input->connections().size(), 1);
    }
}

void TestSceneConnections::testConnectionPreservesPortReferences()
{
    // Create a scene
    Scene scene;

    // Create gates
    auto *gate1 = ElementFactory::buildElement(ElementType::And);
    scene.addItem(gate1);

    auto *gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setPos(150, 0);
    scene.addItem(gate2);

    // Get port references
    auto *output = gate1->outputPort(0);
    auto *input = gate2->inputPort(0);

    // Create connection
    auto *connection = new Connection(nullptr);
    connection->setStartPort(output);
    connection->setEndPort(input);

    // Verify references are preserved
    QCOMPARE(connection->startPort(), output);
    QCOMPARE(connection->endPort(), input);
}

void TestSceneConnections::testConnectionListUpdatesAfterAddition()
{
    // Create a scene
    Scene scene;

    // Create gates
    auto *gate1 = ElementFactory::buildElement(ElementType::And);
    scene.addItem(gate1);

    auto *gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setPos(150, 0);
    scene.addItem(gate2);

    auto *input = gate2->inputPort(0);

    // Initially no connections
    int initialCount = static_cast<int>(input->connections().size());

    // Add connection
    auto *conn = new Connection(nullptr);
    conn->setStartPort(gate1->outputPort(0));
    conn->setEndPort(input);
    scene.addItem(conn);

    // Connection list should be updated
    QCOMPARE(input->connections().size(), initialCount + 1);
}

// ============================================================
// Connection Validation Tests
// ============================================================

void TestSceneConnections::testValidConnectionBetweenInputOutput()
{
    // Create a scene
    Scene scene;

    // Create gates
    auto *output = ElementFactory::buildElement(ElementType::And);
    scene.addItem(output);

    auto *input = ElementFactory::buildElement(ElementType::Led);
    input->setPos(150, 0);
    scene.addItem(input);

    // Get ports
    auto *outputPort = output->outputPort(0);
    auto *inputPort = input->inputPort(0);

    QVERIFY(outputPort != nullptr);
    QVERIFY(inputPort != nullptr);

    // Create valid connection
    auto *connection = new Connection(nullptr);
    connection->setStartPort(outputPort);
    connection->setEndPort(inputPort);
    scene.addItem(connection);

    // Verify the connection is actually reflected on both ports, not just re-reading the
    // values just assigned to the connection object itself.
    QVERIFY(outputPort->isConnected(inputPort));
    QCOMPARE(outputPort->connections().size(), 1);
    QCOMPARE(inputPort->connections().size(), 1);
}

void TestSceneConnections::testConnectionStatusTracking()
{
    // Create a scene
    Scene scene;

    // Create a driven source and a consumer gate
    auto *vcc = ElementFactory::buildElement(ElementType::InputVcc);
    scene.addItem(vcc);

    auto *gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setPos(150, 0);
    scene.addItem(gate2);

    // Create connection
    auto *connection = new Connection(nullptr);
    connection->setStartPort(vcc->outputPort(0));
    connection->setEndPort(gate2->inputPort(0));
    scene.addItem(connection);

    // The wire tracks its driver's status from the moment it is attached
    Status status = connection->status();
    QCOMPARE(status, Status::Active);
}

void TestSceneConnections::testConnectionRemovalUpdatesCounters()
{
    // Create a scene
    Scene scene;

    // Create gates
    auto *gate1 = ElementFactory::buildElement(ElementType::And);
    scene.addItem(gate1);

    auto *gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setPos(150, 0);
    scene.addItem(gate2);

    auto *input = gate2->inputPort(0);

    // Create and add connection
    auto connection = std::make_unique<Connection>(nullptr);
    connection->setStartPort(gate1->outputPort(0));
    connection->setEndPort(input);
    scene.addItem(connection.get());

    int countWithConnection = static_cast<int>(input->connections().size());

    // Remove connection
    scene.removeItem(connection.get());
    connection.reset();

    int countAfterRemoval = static_cast<int>(input->connections().size());

    // Count should decrease
    QCOMPARE(countAfterRemoval, countWithConnection - 1);
}

// ============================================================
// Wireless Port Semantics Tests
// ============================================================

void TestSceneConnections::testWirelessRxPortIsNotRequired()
{
    // An Rx node's input port must have isRequired=false, so connecting
    // a wire to it is never mandatory for the circuit to be valid.
    Scene scene;

    auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(nodeElm != nullptr);
    scene.addItem(nodeElm);

    auto *node = qobject_cast<Node *>(nodeElm);
    QVERIFY(node != nullptr);

    // Verify default state
    QVERIFY(node->inputPort()->isRequired());

    // Switch to Rx — port becomes optional
    node->setWirelessMode(WirelessMode::Rx);
    QVERIFY(!node->inputPort()->isRequired());

    // A connection can still be made to the port (it's optional, not forbidden)
    auto *src = ElementFactory::buildElement(ElementType::InputButton);
    QVERIFY(src != nullptr);
    scene.addItem(src);

    auto *conn = new Connection();
    conn->setStartPort(src->outputPort(0));
    conn->setEndPort(node->inputPort(0));
    scene.addItem(conn);

    QCOMPARE(node->inputPort(0)->connections().size(), 1);
    QVERIFY(!node->inputPort()->isRequired());  // still optional after wiring
}

void TestSceneConnections::testWirelessNoneModeNodePortIsRequired()
{
    // A Node in None mode must behave like a plain pass-through: its input port
    // is required and connections are tracked normally.
    Scene scene;

    auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
    QVERIFY(nodeElm != nullptr);
    scene.addItem(nodeElm);

    auto *node = qobject_cast<Node *>(nodeElm);
    QVERIFY(node != nullptr);
    QCOMPARE(node->wirelessMode(), WirelessMode::None);
    QVERIFY(node->inputPort()->isRequired());

    auto *src = ElementFactory::buildElement(ElementType::InputSwitch);
    QVERIFY(src != nullptr);
    scene.addItem(src);

    auto *conn = new Connection();
    conn->setStartPort(src->outputPort(0));
    conn->setEndPort(node->inputPort(0));
    scene.addItem(conn);

    QCOMPARE(node->inputPort(0)->connections().size(), 1);
    QVERIFY(node->inputPort()->isRequired());  // required status unchanged by a connection
}

// ============================================================
// Highlight of What the Selection Is Connected to
// ============================================================

void TestSceneConnections::testSelectedElementHighlightsItsWires()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *gate = circuit.add(ElementType::And);
    auto *led = circuit.add(ElementType::Led);
    auto *in = circuit.connect(sw, gate);
    auto *out = circuit.connect(gate, led);

    circuit.select(sw);
    QCOMPARE(circuit.highlighted(), Items({in}));

    circuit.select(gate);
    QCOMPARE(circuit.highlighted(), Items({in, out}));

    // A wire stays highlighted while one of its two elements is selected
    sw->setSelected(true);
    circuit.settle();
    gate->setSelected(false);
    circuit.settle();
    QCOMPARE(circuit.highlighted(), Items({in}));

    circuit.select(nullptr);
    QCOMPARE(circuit.highlighted(), Items());
}

void TestSceneConnections::testSelectedWireHighlightsItsPorts()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *led = circuit.add(ElementType::Led);
    auto *wire = circuit.connect(sw, led);

    circuit.select(wire);
    QCOMPARE(circuit.highlighted(), Items({sw->outputPort(0), led->inputPort(0)}));

    // The mouse going over a port doesn't end its highlight, nor does another value
    led->inputPort(0)->hoverEnter();
    led->inputPort(0)->hoverLeave();
    wire->setStatus(Status::Active);
    led->inputPort(0)->setStatus(Status::Active);
    QCOMPARE(circuit.highlighted(), Items({sw->outputPort(0), led->inputPort(0)}));

    // Nor does a deleted wire leave its ports highlighted
    circuit.scene->receiveCommand(new DeleteItemsCommand({wire}, circuit.scene));
    circuit.settle();
    QCOMPARE(circuit.highlighted(), Items());
}

void TestSceneConnections::testSelectedSenderWireHighlightsEveryReceiver()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *sender = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver1 = circuit.addNode(WirelessMode::Rx, "A");
    auto *receiver2 = circuit.addNode(WirelessMode::Rx, "A");
    auto *other = circuit.addNode(WirelessMode::Rx, "B");
    auto *led1 = circuit.add(ElementType::Led);
    auto *led2 = circuit.add(ElementType::Led);
    auto *led3 = circuit.add(ElementType::Led);
    auto *source = circuit.connect(sw, sender);
    auto *load1 = circuit.connect(receiver1, led1);
    auto *load2 = circuit.connect(receiver2, led2);
    circuit.connect(other, led3);

    // The wire itself has the look of the selection
    circuit.select(source);
    QCOMPARE(circuit.highlighted(), Items({
        sender, receiver1, receiver2, load1, load2,
        sw->outputPort(0), sender->inputPort(0),
        receiver1->outputPort(0), led1->inputPort(0),
        receiver2->outputPort(0), led2->inputPort(0),
    }));

    // From the node, or from the element that drives it, the same without the ports
    const Items reached{sender, receiver1, receiver2, source, load1, load2};
    circuit.select(sender);
    QCOMPARE(circuit.highlighted(), reached);
    circuit.select(sw);
    QCOMPARE(circuit.highlighted(), reached);

    circuit.select(nullptr);
    QCOMPARE(circuit.highlighted(), Items());
}

void TestSceneConnections::testSelectedReceiverHighlightsOnlyItsSender()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *sender = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver1 = circuit.addNode(WirelessMode::Rx, "A");
    auto *receiver2 = circuit.addNode(WirelessMode::Rx, "A");
    auto *led1 = circuit.add(ElementType::Led);
    auto *led2 = circuit.add(ElementType::Led);
    auto *source = circuit.connect(sw, sender);
    auto *load1 = circuit.connect(receiver1, led1);
    circuit.connect(receiver2, led2);

    circuit.select(load1);
    QCOMPARE(circuit.highlighted(), Items({
        sender, receiver1, source,
        sw->outputPort(0), sender->inputPort(0),
        receiver1->outputPort(0), led1->inputPort(0),
    }));

    const Items reached{sender, receiver1, source, load1};
    circuit.select(receiver1);
    QCOMPARE(circuit.highlighted(), reached);
    circuit.select(led1);
    QCOMPARE(circuit.highlighted(), reached);

    // A node without a name, or without a sender, has only its wire
    auto *alone = circuit.addNode(WirelessMode::Rx, "C");
    auto *unnamed = circuit.addNode(WirelessMode::Rx, "");
    circuit.addNode(WirelessMode::Tx, "");
    auto *aloneWire = circuit.connect(alone, circuit.add(ElementType::Led));
    auto *unnamedWire = circuit.connect(unnamed, circuit.add(ElementType::Led));
    circuit.select(alone);
    QCOMPARE(circuit.highlighted(), Items({aloneWire}));
    circuit.select(unnamed);
    QCOMPARE(circuit.highlighted(), Items({unnamedWire}));
}

void TestSceneConnections::testHighlightFollowsWirelessChainsAndLoops()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *senderA = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiverA = circuit.addNode(WirelessMode::Rx, "A");
    auto *senderB = circuit.addNode(WirelessMode::Tx, "B");
    auto *receiverB = circuit.addNode(WirelessMode::Rx, "B");
    auto *led = circuit.add(ElementType::Led);
    auto *first = circuit.connect(sw, senderA);
    auto *middle = circuit.connect(receiverA, senderB);
    auto *last = circuit.connect(receiverB, led);

    const Items nodes{senderA, receiverA, senderB, receiverB};
    circuit.select(sw);
    QCOMPARE(circuit.highlighted(), nodes + Items({first, middle, last}));
    circuit.select(led);
    QCOMPARE(circuit.highlighted(), nodes + Items({first, middle, last}));
    circuit.select(receiverA);
    QCOMPARE(circuit.highlighted(), nodes + Items({first, middle, last}));

    // A receiver that feeds its own sender ends where it began
    auto *senderC = circuit.addNode(WirelessMode::Tx, "C");
    auto *receiverC = circuit.addNode(WirelessMode::Rx, "C");
    auto *loop = circuit.connect(receiverC, senderC);
    circuit.select(senderC);
    QCOMPARE(circuit.highlighted(), Items({senderC, receiverC, loop}));
}

void TestSceneConnections::testHighlightFollowsEdits()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *sender = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver = circuit.addNode(WirelessMode::Rx, "B");
    auto *led = circuit.add(ElementType::Led);
    auto *source = circuit.connect(sw, sender);
    auto *load = circuit.connect(receiver, led);
    auto *undoStack = circuit.scene->undoStack();

    circuit.select(receiver);
    QCOMPARE(circuit.highlighted(), Items({load}));

    // Another name, while the node stays selected, as in the property editor
    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    receiver->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    receiver->setLabel("A");
    circuit.scene->receiveCommand(new UpdateCommand({receiver}, oldData, circuit.scene));
    circuit.settle();
    QCOMPARE(circuit.highlighted(), Items({sender, receiver, source, load}));

    undoStack->undo();
    circuit.settle();
    QCOMPARE(circuit.highlighted(), Items({load}));
    undoStack->redo();
    circuit.settle();
    QCOMPARE(circuit.highlighted(), Items({sender, receiver, source, load}));

    // Another wire on the selected node
    auto *gate = circuit.add(ElementType::And);
    auto *added = new Connection();
    added->setStartPort(receiver->outputPort(0));
    added->setEndPort(gate->inputPort(0));
    circuit.scene->receiveCommand(new AddItemsCommand({added}, circuit.scene));
    circuit.settle();
    QVERIFY(added->highLight());

    // The sender goes away, and comes back as a new item
    circuit.scene->receiveCommand(new DeleteItemsCommand({sender}, circuit.scene));
    circuit.select(receiver);
    QCOMPARE(circuit.highlighted(), Items({load, added}));
    undoStack->undo();
    circuit.select(receiver);
    QCOMPARE(circuit.highlighted().size(), 5); // both nodes and the three wires
}

void TestSceneConnections::testHighlightTakesTheSenderTheSimulationUses()
{
    // Two senders with the same name can come from an old file: only the topmost one is heard
    HighlightCircuit circuit;
    auto *heard = circuit.addNode(WirelessMode::Tx, "A");
    auto *ignored = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver = circuit.addNode(WirelessMode::Rx, "A");
    auto *low = circuit.add(ElementType::InputGnd);
    auto *high = circuit.add(ElementType::InputVcc);
    auto *source = circuit.connect(high, heard);
    auto *ignoredWire = circuit.connect(low, ignored);

    auto *simulation = circuit.scene->simulation();
    QVERIFY(simulation->initialize());
    simulation->update();
    simulation->update();
    QVERIFY(TestUtils::outputStatus(receiver));

    circuit.select(receiver);
    QCOMPARE(circuit.highlighted(), Items({heard, receiver, source}));
    circuit.select(ignored);
    QCOMPARE(circuit.highlighted(), Items({ignoredWire}));
}

void TestSceneConnections::testDashedLinesJoinHighlightedNodes()
{
    HighlightCircuit circuit;
    auto *sw = circuit.add(ElementType::InputSwitch);
    auto *sender = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver1 = circuit.addNode(WirelessMode::Rx, "A");
    auto *receiver2 = circuit.addNode(WirelessMode::Rx, "A");
    auto *next = circuit.addNode(WirelessMode::Tx, "B");
    auto *last = circuit.addNode(WirelessMode::Rx, "B");
    auto *source = circuit.connect(sw, sender);
    circuit.connect(receiver2, next);

    // From the sender to every receiver, and on through the next channel
    for (QGraphicsItem *item : QList<QGraphicsItem *>{source, sender, sw}) {
        circuit.select(item);
        QCOMPARE(circuit.lines().size(), 3);
        QVERIFY(circuit.isJoined(sender, receiver1));
        QVERIFY(circuit.isJoined(sender, receiver2));
        QVERIFY(circuit.isJoined(next, last));
    }

    // From a receiver only to its own sender, and one line if both ends are selected
    circuit.select(receiver1);
    QCOMPARE(circuit.lines().size(), 1);
    QVERIFY(circuit.isJoined(sender, receiver1));
    circuit.select(last);
    next->setSelected(true);
    circuit.settle();
    QCOMPARE(circuit.lines().size(), 2);
    QVERIFY(circuit.isJoined(sender, receiver2));
    QVERIFY(circuit.isJoined(next, last));

    circuit.select(nullptr);
    QCOMPARE(circuit.lines().size(), 0);
}

void TestSceneConnections::testDashedLinesFollowTheirNodes()
{
    HighlightCircuit circuit;
    auto *sender = circuit.addNode(WirelessMode::Tx, "A");
    auto *receiver = circuit.addNode(WirelessMode::Rx, "A");
    circuit.select(sender);
    QVERIFY(circuit.isJoined(sender, receiver));

    // While a node is dragged or turned, before any command
    receiver->setPos(320, 160);
    QVERIFY(circuit.isJoined(sender, receiver));
    sender->setPos(64, 400);
    sender->setRotation(90);
    QVERIFY(circuit.isJoined(sender, receiver));

    // The mouse goes through the line
    const QPointF middle = circuit.lines().constFirst().center();
    QVERIFY(circuit.scene->items(middle).isEmpty());
    QVERIFY(!circuit.scene->itemAt(middle));

    // No line between nodes that touch, or if one of them is hidden
    const QPointF away = receiver->pos();
    receiver->setPos(sender->pos());
    QCOMPARE(circuit.lines().size(), 0);
    receiver->setPos(away);
    QCOMPARE(circuit.lines().size(), 1);
    receiver->setVisible(false);
    QCOMPARE(circuit.lines().size(), 0);
    receiver->setVisible(true);
    QVERIFY(circuit.isJoined(sender, receiver));

    // Nor to a deleted node
    circuit.scene->receiveCommand(new DeleteItemsCommand({receiver}, circuit.scene));
    circuit.settle();
    QCOMPARE(circuit.lines().size(), 0);
    circuit.scene->undoStack()->undo();
    circuit.select(sender);
    QCOMPARE(circuit.lines().size(), 1);
}
