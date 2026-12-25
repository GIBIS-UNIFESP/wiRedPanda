// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Commands/TestCommands.h"

#include <algorithm>
#include <exception>
#include <limits>
#include <stdexcept>
#include <utility>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QTemporaryDir>

#include "App/Core/Enums.h"
#include "App/Element/AudioOutput.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/TestUtils.h"

namespace {
/// Reads the picture an element shows in its orientation, so flip-variant rendering can be asserted.
QImage displayedImage(const Element &element)
{
    return ElementPictures::instance().shown(element, Theme::Light)->pixmap.toImage();
}
} // namespace

namespace TestCommandsHelpers {

/**
 * \brief Tells whether the simulation rebuilt: a switch, on, drives a Tx node an Rx node listens on. Renaming the Tx
 * directly, without a command, reroutes nothing until a rebuild reads the channels again, so the Rx still reading the
 * switch after an edit means no rebuild ran.
 */
class RebuildProbe
{
public:
    explicit RebuildProbe(Scene *scene)
    {
        CircuitBuilder builder(scene);
        builder.add(m_source, m_tx, m_rx);
        m_tx->setLabel("probe");
        WirelessNode::setMode(*m_tx, WirelessMode::Tx);
        m_rx->setLabel("probe");
        WirelessNode::setMode(*m_rx, WirelessMode::Rx);
        builder.connect(m_source, 0, m_tx, 0);
        m_source->setOn(true);
    }

    /// Renames the Tx once the simulation is built and routes the switch to the Rx; returns whether it does.
    bool arm()
    {
        const bool routed = (m_rx->outputValue(0) == Status::Active);
        m_tx->setLabel("renamed");
        return routed;
    }

    bool rebuilt() const { return m_rx->outputValue(0) != Status::Active; }

private:
    Element *m_source = ElementFactory::buildElement(ElementType::InputSwitch);
    Element *m_tx = ElementFactory::buildElement(ElementType::Node);
    Element *m_rx = ElementFactory::buildElement(ElementType::Node);
};

/// Whether \a pos lies off the half grid elements snap to.
bool offGrid(const QPointF &pos)
{
    return Element::snapToGrid(pos) != pos;
}

/**
 * \brief Returns the first circuit, in name order, of those an older release (2.3) saved, that holds an element off the
 * grid which a morph can change, with that element's id; an empty path if none does.
 */
std::pair<QString, int> offGridCase()
{
    const QDir dir(TestUtils::backwardCompatibilityDir() + "v2.3");
    for (const QString &name : dir.entryList({"*.panda"}, QDir::Files, QDir::Name)) {
        WorkSpace workspace;
        TestUtils::loadCircuit(workspace, dir.filePath(name));
        for (const auto *element : TestUtils::elementsById(workspace.scene())) {
            if (offGrid(element->pos()) && (Enums::nextElmType(element->elementType()) != ElementType::Unknown)) {
                return {dir.filePath(name), element->id()};
            }
        }
    }
    return {};
}

} // namespace TestCommandsHelpers

using TestCommandsHelpers::RebuildProbe;

void TestCommands::testAddItemsCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add a single element
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(undoStack->count(), 1);
    QVERIFY(undoStack->canUndo());
    QVERIFY(!undoStack->canRedo());

    // Undo should remove it
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 0);
    QVERIFY(undoStack->canRedo());

    // Redo should restore it
    undoStack->redo();
    QCOMPARE(scene->elements().size(), 1);
}

void TestCommands::testDeleteItemsCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // First add elements
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And),
                                 ElementFactory::buildElement(ElementType::Or)};
    scene->receiveCommand(new AddItemsCommand(items, scene));
    QCOMPARE(scene->elements().size(), 2);

    // Delete them
    scene->receiveCommand(new DeleteItemsCommand(scene->items(), scene));
    QCOMPARE(scene->elements().size(), 0);

    // Undo should restore them
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 2);

    // Redo should delete again
    undoStack->redo();
    QCOMPARE(scene->elements().size(), 0);
}

void TestCommands::testAddDeleteUndoRedo()
{
    // This is the original test - kept for regression testing
    QList<QGraphicsItem *> items;
    for (int i = 0; i < 4; ++i) {
        items.append(ElementFactory::buildElement(ElementType::And));
    }

    WorkSpace workspace;
    auto *scene = workspace.scene();
    QVERIFY(scene != nullptr);
    auto *undoStack = scene->undoStack();
    QVERIFY(undoStack != nullptr);
    undoStack->setUndoLimit(1);
    scene->receiveCommand(new AddItemsCommand(items, scene));

    QCOMPARE(scene->elements().size(), items.size());

    undoStack->undo();
    undoStack->redo();
    undoStack->undo();
    undoStack->redo();
    undoStack->undo();
    undoStack->redo();
    scene->receiveCommand(new DeleteItemsCommand(scene->items(), scene));
    undoStack->undo();
    undoStack->redo();
    undoStack->undo();
    undoStack->redo();
    undoStack->undo();
    undoStack->redo();

    QCOMPARE(scene->elements().size(), 0);
    QCOMPARE(undoStack->index(), 1);
}

void TestCommands::testRotateCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add an element
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QList<QGraphicsItem *> items{andGate};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    // Get initial rotation
    const int initialRotation = static_cast<int>(andGate->rotation());

    // Rotate 90 degrees
    QList<Element *> elements = scene->elements().toList();
    scene->receiveCommand(new RotateCommand(elements, 90, scene));

    QCOMPARE(static_cast<int>(andGate->rotation()), (initialRotation + 90) % 360);

    // Undo should restore original rotation
    undoStack->undo();
    QCOMPARE(static_cast<int>(andGate->rotation()), initialRotation);

    // Redo should rotate again
    undoStack->redo();
    QCOMPARE(static_cast<int>(andGate->rotation()), (initialRotation + 90) % 360);
}

void TestCommands::testMoveCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add an element
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QList<QGraphicsItem *> items{andGate};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    // Get position AFTER adding to scene
    const QPointF posAfterAdd = andGate->pos();

    // Store old position and move the element
    QList<Element *> elements = scene->elements().toList();
    QList<QPointF> oldPositions{posAfterAdd};

    // Move the element to a new position (relative offset)
    const QPointF offset(100, 100);
    andGate->setPos(posAfterAdd + offset);

    // Capture position after manual move (this becomes newPos in the command)
    const QPointF posAfterMove = andGate->pos();
    scene->receiveCommand(new MoveCommand(elements, oldPositions, scene));

    // Position should still be at moved location
    QCOMPARE(andGate->pos(), posAfterMove);

    // Undo should restore original position
    undoStack->undo();
    QCOMPARE(andGate->pos(), posAfterAdd);

    // Redo should move again
    undoStack->redo();
    QCOMPARE(andGate->pos(), posAfterMove);
}

void TestCommands::testFlipCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add elements
    auto *gate1 = ElementFactory::buildElement(ElementType::And);
    auto *gate2 = ElementFactory::buildElement(ElementType::And);

    QList<QGraphicsItem *> items{gate1, gate2};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    // Set positions AFTER adding to scene
    gate1->setPos(100, 100);
    gate2->setPos(200, 100);

    const QPointF pos1Before = gate1->pos();
    const QPointF pos2Before = gate2->pos();

    // Flip horizontally (axis = 0)
    QList<Element *> elements = scene->elements().toList();
    scene->receiveCommand(new FlipCommand(elements, 0, scene));

    // setPos() snaps to the 8px half-grid (Element::itemChange), so the elements'
    // actual pre-flip positions are (104,104)/(200,104), not the raw (100,100)/(200,100)
    // passed to setPos() above. FlipCommand mirrors x about [xmin,xmax] = [104,200] and
    // leaves y untouched: gate1 104 -> 104+(200-104) = 200, gate2 200 -> 104+(200-200) = 104.
    const QPointF pos1After = gate1->pos();
    const QPointF pos2After = gate2->pos();

    QCOMPARE(pos1After, QPointF(200, 104));
    QCOMPARE(pos2After, QPointF(104, 104));

    // Undo should restore original positions
    undoStack->undo();
    QCOMPARE(gate1->pos(), pos1Before);
    QCOMPARE(gate2->pos(), pos2Before);
}

void TestCommands::testFlipTextPixmapVariant()
{
    // Memory elements bake their pin letters (D, E, Q...) into the SVG. Flipping must swap in a
    // text-corrected pixmap variant (so the glyphs stay upright after the item-level mirror),
    // while a text-free element keeps its base pixmap (the item transform alone handles it).
    Element latch{ElementType::DLatch};
    const QImage baseImage = displayedImage(latch);
    QVERIFY(!baseImage.isNull());

    latch.setFlippedX(true);
    QVERIFY2(displayedImage(latch) != baseImage,
             "Flipping a latch must produce a text-corrected pixmap variant");

    // Unflipping must round-trip back to exactly the base pixmap (zero regression).
    latch.setFlippedX(false);
    QCOMPARE(displayedImage(latch), baseImage);

    // A text-free element re-uses its base pixmap when flipped (no redundant re-render).
    Element gate{ElementType::And};
    const QImage gateBase = displayedImage(gate);
    gate.setFlippedX(true);
    QCOMPARE(displayedImage(gate), gateBase);
}

void TestCommands::testRotateTextPixmapVariant()
{
    // Same idea as flipping, for rotation: a rotated memory element must swap in a pixmap whose
    // baked-in labels are counter-rotated, so the pin letters stay upright while the body rotates.
    Element latch{ElementType::DLatch};
    const QImage baseImage = displayedImage(latch);
    QVERIFY(!baseImage.isNull());

    latch.setRotation(90);
    QVERIFY2(displayedImage(latch) != baseImage,
             "Rotating a latch must produce a text-corrected pixmap variant");

    // Rotating back to 0 must round-trip to exactly the base pixmap (zero regression).
    latch.setRotation(0);
    QCOMPARE(displayedImage(latch), baseImage);

    // A text-free element re-uses its base pixmap when rotated (no redundant re-render).
    Element gate{ElementType::And};
    const QImage gateBase = displayedImage(gate);
    gate.setRotation(90);
    QCOMPARE(displayedImage(gate), gateBase);
}

void TestCommands::testFlipRotateTextPixmapVariant()
{
    // The combined rotate+flip state is the one orientation case whose correction order matters
    // (the glyph carries Rotate(-angle) then the flip). Verify the combined variant is distinct
    // from base, rotate-only and flip-only, and round-trips back through each state to the base.
    Element latch{ElementType::DLatch};
    const QImage baseImage = displayedImage(latch);
    QVERIFY(!baseImage.isNull());

    latch.setRotation(90);
    const QImage rotateOnly = displayedImage(latch);
    QVERIFY(rotateOnly != baseImage);

    latch.setFlippedX(true); // now rotated AND flipped
    const QImage rotateFlip = displayedImage(latch);
    QVERIFY2(rotateFlip != baseImage, "Rotated+flipped latch must differ from the base pixmap");
    QVERIFY2(rotateFlip != rotateOnly, "Rotated+flipped must differ from rotate-only");

    // ...and from a flip-only latch (flipped but not rotated).
    Element flipOnly{ElementType::DLatch};
    flipOnly.setFlippedX(true);
    QVERIFY2(rotateFlip != displayedImage(flipOnly), "Rotated+flipped must differ from flip-only");

    // Round-trip: unflip → back to rotate-only; then unrotate → back to the base (zero regression).
    latch.setFlippedX(false);
    QCOMPARE(displayedImage(latch), rotateOnly);
    latch.setRotation(0);
    QCOMPARE(displayedImage(latch), baseImage);
}

void TestCommands::testFlipNonRotatablePorts()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // --- InputButton: non-rotatable, single output port at the right edge on the mid-line ---
    // Flipping must mirror the PORT to the other side while leaving the button graphic upright
    // (no item-level transform), paralleling how rotation already repositions these ports.
    auto *button = ElementFactory::buildElement(ElementType::InputButton);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{button}, scene));
    button->setPos(104, 104);

    const QPointF portBase = button->outputPort(0)->scenePos();
    const QPointF buttonPos = button->pos();

    // Horizontal flip: the right-edge port (x=64) moves to the left edge (x=0).
    scene->receiveCommand(new FlipCommand(QList<Element *>{button}, 0, scene));
    QVERIFY2(button->transform().isIdentity(), "Non-rotatable element must not get an item flip transform");
    QCOMPARE(button->pos(), buttonPos); // lone element on the grid: the position mirror is a no-op
    const QPointF portFlipped = button->outputPort(0)->scenePos();
    QVERIFY2(portFlipped.x() < portBase.x(), "Horizontal flip must move the output port to the left side");
    QCOMPARE(portFlipped.y(), portBase.y());

    // Flip is an involution: undo restores the port exactly.
    undoStack->undo();
    QCOMPARE(button->outputPort(0)->scenePos(), portBase);

    // Vertical flip: the single port sits on the vertical centre line, so it does not move.
    scene->receiveCommand(new FlipCommand(QList<Element *>{button}, 1, scene));
    QCOMPARE(button->outputPort(0)->scenePos(), portBase);
    undoStack->undo();

    // --- Display7: its attributes place its ports off centre, in two columns ---
    auto *display = ElementFactory::buildElement(ElementType::Display7);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{display}, scene));
    display->setPos(300, 100);

    const QPointF leftPinBase = display->inputPort(0)->scenePos(); // left column (x=0)
    scene->receiveCommand(new FlipCommand(QList<Element *>{display}, 0, scene));
    QVERIFY2(display->transform().isIdentity(), "Non-rotatable display must not get an item flip transform");
    QVERIFY2(display->inputPort(0)->scenePos().x() > leftPinBase.x(),
             "Horizontal flip must move a left-column display pin to the right");
    undoStack->undo();
    QCOMPARE(display->inputPort(0)->scenePos(), leftPinBase);
}

void TestCommands::testRotateNonRotatablePorts()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    // A fixed-graphic element (rotatesGraphic() == false) still rotates: setRotation keeps the
    // icon upright and repositions the ports around the centre. This is the behaviour the GUI —
    // and, after reconciliation, the MCP rotate_element handler — rely on, so a rotated
    // pushbutton's output port must actually move (and round-trip back at 0°).
    auto *button = ElementFactory::buildElement(ElementType::InputButton);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{button}, scene));
    button->setPos(100, 100);

    QVERIFY(!button->rotatesGraphic());
    const QPointF portBase = button->outputPort(0)->scenePos();

    button->setRotation(90);
    QVERIFY2(button->outputPort(0)->scenePos() != portBase,
             "Rotating a fixed-graphic element must reposition its port");

    button->setRotation(0);
    QCOMPARE(button->outputPort(0)->scenePos(), portBase);
}

void TestCommands::testFlipRotateNonRotatablePort()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    // applyPortOrientation() applies rotation and flip together (order-dependent). A non-rotatable
    // element that is both rotated and flipped must place its port distinctly from rotate-only,
    // keep an identity item transform, and round-trip back through each state to the base position.
    auto *button = ElementFactory::buildElement(ElementType::InputButton);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{button}, scene));
    button->setPos(100, 100);
    QVERIFY(!button->rotatesGraphic());

    const QPointF portBase = button->outputPort(0)->scenePos();

    button->setRotation(90);
    const QPointF portRotated = button->outputPort(0)->scenePos();
    QVERIFY(portRotated != portBase);

    // applyPortOrientation applies the flip *before* the rotation (port = centre + R·S·(p−centre)),
    // so the flip acts on the pre-rotation offset. The single output port sits on the horizontal
    // centre line (x-offset, y=0), so flipX moves it (flipY would be a no-op there) — this exercises
    // the order-dependent combined rotation+flip path.
    button->setFlippedX(true);
    const QPointF portRotatedFlipped = button->outputPort(0)->scenePos();
    QVERIFY2(portRotatedFlipped != portRotated, "Flipping after rotating must move the port again");
    QVERIFY2(portRotatedFlipped != portBase, "Combined rotate+flip must differ from the base position");
    QVERIFY2(button->transform().isIdentity(), "Non-rotatable element must never get an item transform");

    // Round-trip: unflip → back to rotated; unrotate → back to base.
    button->setFlippedX(false);
    QCOMPARE(button->outputPort(0)->scenePos(), portRotated);
    button->setRotation(0);
    QCOMPARE(button->outputPort(0)->scenePos(), portBase);
}

void TestCommands::testChangeInputSizeCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add an AND gate (default 2 inputs)
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QList<QGraphicsItem *> items{andGate};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    const int originalInputSize = andGate->inputSize();
    QCOMPARE(originalInputSize, 2);

    // Change to 4 inputs
    QList<Element *> elements{andGate};
    scene->receiveCommand(new ChangePortSizeCommand(elements, 4, scene, true));

    QCOMPARE(andGate->inputSize(), 4);

    // Undo should restore original size
    undoStack->undo();
    QCOMPARE(andGate->inputSize(), originalInputSize);

    // Redo should change size again
    undoStack->redo();
    QCOMPARE(andGate->inputSize(), 4);
}

void TestCommands::testChangeInputSizeCommandShrinkDropsAndRestoresConnection()
{
    // Growing was already covered above; shrinking with a wire on a removed port exercises
    // a distinct, non-trivial path: redo()'s drainPortConnections() must delete the
    // connection on the removed port, and undo() must restore it.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    andGate->setPos(200, 0);
    sw->setPos(0, 0);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate, sw}, scene));
    scene->receiveCommand(new ChangePortSizeCommand({andGate}, 4, scene, true));
    QCOMPARE(andGate->inputSize(), 4);

    auto *conn = new Connection();
    conn->setStartPort(sw->outputPort());
    conn->setEndPort(andGate->inputPort(3));
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{conn}, scene));
    QVERIFY(!sw->outputPort()->connections().isEmpty());

    // Shrink back to 2 inputs: port 3 (and its connection) is dropped.
    scene->receiveCommand(new ChangePortSizeCommand({andGate}, 2, scene, true));
    QCOMPARE(andGate->inputSize(), 2);
    QVERIFY2(sw->outputPort()->connections().isEmpty(),
             "Shrinking must drop the connection on the removed input port");

    undoStack->undo();
    QCOMPARE(andGate->inputSize(), 4);
    QVERIFY2(!sw->outputPort()->connections().isEmpty(),
             "Undoing the shrink must restore the dropped connection");
    QCOMPARE(sw->outputPort()->connections().constFirst()->endPort(), andGate->inputPort(3));
}

void TestCommands::testConnectionPreservation()
{
    // Test that undo/redo properly restores connections
    // This was a bug that was fixed (commit 6f37fbd4)
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Create a simple circuit: Switch -> AND -> LED
    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    sw1->setPos(0, 0);
    sw2->setPos(0, 100);
    andGate->setPos(100, 50);
    led->setPos(200, 50);

    QList<QGraphicsItem *> elements{sw1, sw2, andGate, led};
    scene->receiveCommand(new AddItemsCommand(elements, scene));

    // Create connections
    auto *conn1 = new Connection();
    conn1->setStartPort(sw1->outputPort());
    conn1->setEndPort(andGate->inputPort(0));

    auto *conn2 = new Connection();
    conn2->setStartPort(sw2->outputPort());
    conn2->setEndPort(andGate->inputPort(1));

    auto *conn3 = new Connection();
    conn3->setStartPort(andGate->outputPort());
    conn3->setEndPort(led->inputPort());

    QList<QGraphicsItem *> connections{conn1, conn2, conn3};
    scene->receiveCommand(new AddItemsCommand(connections, scene));

    // Verify connections exist
    QCOMPARE(TestUtils::countConnections(scene), 3);

    // Delete everything
    scene->receiveCommand(new DeleteItemsCommand(scene->items(), scene));
    QCOMPARE(scene->elements().size(), 0);
    QCOMPARE(TestUtils::countConnections(scene), 0);

    // Undo delete - connections should be restored
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 4);
    QCOMPARE(TestUtils::countConnections(scene), 3);

    // Verify connections are properly connected: not just non-null endpoints (which a
    // cross-wired restore would still satisfy), but the actual expected topology -- both
    // switches landing on distinct AND input ports, and the AND output landing on the LED.
    const auto restoredConnections = TestUtils::sceneConnections(scene);
    QSet<int> andInputPortsWired;
    int andToLedConnections = 0;
    for (auto *conn : std::as_const(restoredConnections)) {
        auto *startPort = conn->startPort();
        auto *endPort = conn->endPort();
        QVERIFY2(startPort != nullptr, "Connection missing start port after undo");
        QVERIFY2(endPort != nullptr, "Connection missing end port after undo");

        auto *startElm = startPort->element();
        auto *endElm = endPort->element();
        QVERIFY(startElm);
        QVERIFY(endElm);

        if (startElm->elementType() == ElementType::InputSwitch) {
            QCOMPARE(endElm->elementType(), ElementType::And);
            andInputPortsWired.insert(endPort->index());
        } else if (startElm->elementType() == ElementType::And) {
            QCOMPARE(endElm->elementType(), ElementType::Led);
            ++andToLedConnections;
        } else {
            QFAIL("Unexpected connection start element type after undo");
        }
    }
    QCOMPARE(andInputPortsWired, QSet<int>({0, 1}));
    QCOMPARE(andToLedConnections, 1);
}

void TestCommands::testUndoEmptyStack()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Verify undo on empty stack doesn't crash
    QVERIFY(!undoStack->canUndo());
    undoStack->undo(); // Should be safe no-op
    QCOMPARE(scene->elements().size(), 0);
}

void TestCommands::testRedoEmptyStack()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Verify redo on empty stack doesn't crash
    QVERIFY(!undoStack->canRedo());
    undoStack->redo(); // Should be safe no-op
    QCOMPARE(scene->elements().size(), 0);
}

void TestCommands::testUndoLimit()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Set undo limit to 2
    undoStack->setUndoLimit(2);

    // Add 3 elements one at a time
    scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
    scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
    scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));

    QCOMPARE(scene->elements().size(), 3);

    // Should only be able to undo 2 operations due to limit
    QCOMPARE(undoStack->count(), 2);

    undoStack->undo();
    undoStack->undo();
    QVERIFY(!undoStack->canUndo());

    // First element should still exist (its add was pushed out of history)
    QCOMPARE(scene->elements().size(), 1);
}

void TestCommands::testChangeOutputSizeCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add a TruthTable element (supports 1-8 outputs)
    auto *truthTable = ElementFactory::buildElement(ElementType::TruthTable);
    QList<QGraphicsItem *> items{truthTable};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    const int originalOutputSize = truthTable->outputSize();
    QCOMPARE(originalOutputSize, 1);

    // Change to 4 outputs
    QList<Element *> elements{truthTable};
    scene->receiveCommand(new ChangePortSizeCommand(elements, 4, scene, false));

    QCOMPARE(truthTable->outputSize(), 4);

    // Undo should restore original size
    undoStack->undo();
    QCOMPARE(truthTable->outputSize(), originalOutputSize);

    // Redo should change size again
    undoStack->redo();
    QCOMPARE(truthTable->outputSize(), 4);
}

void TestCommands::testMorphCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add an AND gate
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QList<QGraphicsItem *> items{andGate};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().first()->elementType(), ElementType::And);

    // Morph to OR gate
    QList<Element *> elements = scene->elements().toList();
    scene->receiveCommand(new MorphCommand(elements, ElementType::Or, scene));

    // After morph, should have 1 element of type OR
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().first()->elementType(), ElementType::Or);

    // Undo should restore to AND gate
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().first()->elementType(), ElementType::And);

    // Redo should morph back to OR
    undoStack->redo();
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().first()->elementType(), ElementType::Or);
}

void TestCommands::testMorphUndoTextNamesTheTargetType()
{
    // The undo text names the type the elements become, not the type the first element had.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    for (int i = 0; i < 2; ++i) {
        QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
        scene->receiveCommand(new AddItemsCommand(items, scene));
    }

    QList<Element *> elements = scene->elements().toList();
    scene->receiveCommand(new MorphCommand(elements, ElementType::Or, scene));

    const QString undoText = undoStack->undoText();
    QVERIFY2(undoText.endsWith(ElementFactory::translatedName(ElementType::Or)), qPrintable(undoText));
    QVERIFY2(!undoText.contains(ElementFactory::translatedName(ElementType::And)), qPrintable(undoText));
}

void TestCommands::testMorphPreservesFlip()
{
    // Regression: morphing an element dropped its mirror state (and audio/volume/delay).
    // The flip flags must carry across the morph and survive the undo round-trip.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate}, scene));

    andGate->setFlippedX(true);
    QVERIFY(andGate->isFlippedX());
    QVERIFY(!andGate->isFlippedY());

    // Morph And -> Or: the mirror state must be transferred to the new element.
    scene->receiveCommand(new MorphCommand(scene->elements().toList(), ElementType::Or, scene));
    auto *morphed = scene->elements().first();
    QCOMPARE(morphed->elementType(), ElementType::Or);
    QVERIFY2(morphed->isFlippedX(), "Morph must preserve the horizontal flip state");
    QVERIFY(!morphed->isFlippedY());

    // Undo must restore a still-flipped And.
    undoStack->undo();
    auto *restored = scene->elements().first();
    QCOMPARE(restored->elementType(), ElementType::And);
    QVERIFY2(restored->isFlippedX(), "Undo of morph must restore the original flip state");
}

void TestCommands::testMorphPreservesVolume()
{
    // The same MorphCommand fix also carries volume/delay (guarded by capability checks).
    // Volume is the morph-reachable case: Buzzer and AudioBox both have it and are 1-in/0-out, so a
    // Buzzer -> AudioBox morph must transfer the volume and restore it on undo. (Delay is not
    // reachable here — only a clock has one.)
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Use a non-default volume (the default is 0.5) so this genuinely proves the carry-over rather
    // than both elements coincidentally sharing the default.
    auto *buzzer = ElementFactory::buildElement(ElementType::Buzzer);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{buzzer}, scene));
    QVERIFY(buzzer->offersParam(ParamId::Volume));
    buzzer->setParam(ParamId::Volume, 0.25);

    scene->receiveCommand(new MorphCommand(scene->elements().toList(), ElementType::AudioBox, scene));
    auto *morphed = scene->elements().first();
    QCOMPARE(morphed->elementType(), ElementType::AudioBox);
    QVERIFY(morphed->offersParam(ParamId::Volume));
    QCOMPARE(morphed->param<double>(ParamId::Volume), 0.25);

    // Undo restores the Buzzer with its volume intact.
    undoStack->undo();
    auto *restored = scene->elements().first();
    QCOMPARE(restored->elementType(), ElementType::Buzzer);
    QCOMPARE(restored->param<double>(ParamId::Volume), 0.25);
}

void TestCommands::testMorphPreservesColour()
{
    // An LED and a seven-segment display both offer a colour: a morph carries it and its undo brings it back
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{led}, scene));
    led->setParam(ParamId::Colour, QStringLiteral("Purple"));

    scene->receiveCommand(new MorphCommand(scene->elements().toList(), ElementType::Display7, scene));
    const auto *morphed = scene->elements().first();
    QCOMPARE(morphed->elementType(), ElementType::Display7);
    QCOMPARE(morphed->param<QString>(ParamId::Colour), QStringLiteral("Purple"));

    scene->undoStack()->undo();
    const auto *restored = scene->elements().first();
    QCOMPARE(restored->elementType(), ElementType::Led);
    QCOMPARE(restored->param<QString>(ParamId::Colour), QStringLiteral("Purple"));
}

void TestCommands::testMorphCommandUndoPreservesConnectionAddedWhileMorphed()
{
    // Regression: MorphCommand::undo() didn't record connections it had to drop the way
    // redo() does (see the Display14->Display7 dangling-connection regression coverage in
    // TestSceneUndoredo) — asymmetric with the tested, documented redo-direction behavior.
    // A connection that exists on the morphed (larger) element but doesn't fit the original
    // (smaller) type used to be silently lost forever when undo() reverted the morph; it
    // must now be restored on the next redo(), symmetric with the redo-then-undo case.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *disp7 = ElementFactory::buildElement(ElementType::Display7);
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{disp7, sw}, scene));
    const int dispId = disp7->id();
    const int swId = sw->id();
    QCOMPARE(disp7->inputSize(), 8);

    // Morph up to Display14 (15 inputs) — pure growth, nothing dropped.
    scene->receiveCommand(new MorphCommand({disp7}, ElementType::Display14, scene));
    auto *disp14 = dynamic_cast<Element *>(scene->itemById(dispId));
    QVERIFY(disp14 != nullptr);
    QCOMPARE(disp14->elementType(), ElementType::Display14);
    QCOMPARE(disp14->inputSize(), 15);

    // Add a wire directly to port 10 — a port that exists on Display14 but not on the
    // original Display7 — bypassing the undo system, exactly as a separate user action would.
    auto *conn = new Connection();
    conn->setStartPort(sw->outputPort(0));
    conn->setEndPort(disp14->inputPort(10));
    scene->addItem(conn);
    const int connId = conn->id();
    QVERIFY(!disp14->inputPort(10)->connections().isEmpty());

    // Undo the morph: Display7 has no port 10, so the connection can't survive.
    undoStack->undo();

    auto *restored7 = dynamic_cast<Element *>(scene->itemById(dispId));
    QVERIFY(restored7 != nullptr);
    QCOMPARE(restored7->elementType(), ElementType::Display7);
    QCOMPARE(restored7->inputSize(), 8);
    QVERIFY(scene->itemById(connId) == nullptr);

    // Redo: back to Display14 — the connection must be restored, not lost forever.
    undoStack->redo();

    auto *redisp14 = dynamic_cast<Element *>(scene->itemById(dispId));
    QVERIFY(redisp14 != nullptr);
    QCOMPARE(redisp14->elementType(), ElementType::Display14);
    QCOMPARE(redisp14->inputSize(), 15);
    QVERIFY(!redisp14->inputPort(10)->connections().isEmpty());
    QCOMPARE(redisp14->inputPort(10)->connections().constFirst()->startPort()->element()->id(), swId);
}

namespace {

/// Adds a switch, an LED and the wire between them to \a scene, splits the wire, and returns it.
Connection *addSplitWire(Scene *scene)
{
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    sw->setPos(0, 0);
    led->setPos(200, 0);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{sw, led}, scene));

    auto *conn = new Connection();
    conn->setStartPort(sw->outputPort());
    conn->setEndPort(led->inputPort());
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{conn}, scene));

    scene->receiveCommand(new SplitCommand(conn, QPointF(100, 0), scene));
    return conn;
}

} // namespace

void TestCommands::testSplitCommandRedoAbandonedWhenUpstreamMissing()
{
#ifndef QT_NO_DEBUG
    QSKIP("A command whose record no longer matches the scene is an assertion, which stops a debug build");
#endif
    // A redo whose upstream element is gone is a broken invariant: it builds and changes nothing, and the stack drops the
    // command
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    const auto *conn = addSplitWire(scene);
    QCOMPARE(scene->elements().size(), 3);
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 2);
    const int count = undoStack->count();
    const int connections = TestUtils::countConnections(scene);

    // forgetItemId() drops the registry entry, so the lookup of the switch fails while the switch stays
    scene->forgetItemId(conn->startPort()->element()->id());

    undoStack->redo();
    QCOMPARE(undoStack->count(), count - 1);
    QCOMPARE(scene->elements().size(), 2);
    QCOMPARE(TestUtils::countConnections(scene), connections);
}

void TestCommands::testSplitCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Create a simple circuit: Switch -> LED with one connection
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    sw->setPos(0, 0);
    led->setPos(200, 0);

    QList<QGraphicsItem *> elements{sw, led};
    scene->receiveCommand(new AddItemsCommand(elements, scene));

    // Create connection between switch and LED
    auto *conn = new Connection();
    conn->setStartPort(sw->outputPort());
    conn->setEndPort(led->inputPort());

    QList<QGraphicsItem *> connections{conn};
    scene->receiveCommand(new AddItemsCommand(connections, scene));

    // Verify initial state: 2 elements, 1 connection
    QCOMPARE(scene->elements().size(), 2);
    QCOMPARE(TestUtils::countConnections(scene), 1);

    // Split the connection in the middle
    QPointF splitPos(100, 0);
    scene->receiveCommand(new SplitCommand(conn, splitPos, scene));

    // After split: 3 elements (switch, led, node), 2 connections
    QCOMPARE(scene->elements().size(), 3);
    QCOMPARE(TestUtils::countConnections(scene), 2);

    // Check that a Node was added
    bool hasNode = false;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::Node) {
            hasNode = true;
            break;
        }
    }
    QVERIFY2(hasNode, "Split should create a Node element");

    // Undo should restore original state
    undoStack->undo();
    QCOMPARE(scene->elements().size(), 2);
    QCOMPARE(TestUtils::countConnections(scene), 1);

    // Redo should split again
    undoStack->redo();
    QCOMPARE(scene->elements().size(), 3);
    QCOMPARE(TestUtils::countConnections(scene), 2);
}

void TestCommands::testUpdateCommand()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Add an AND gate with a label
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    QList<QGraphicsItem *> items{andGate};
    scene->receiveCommand(new AddItemsCommand(items, scene));

    // Set initial label
    const QString originalLabel = "OriginalLabel";
    andGate->setLabel(originalLabel);
    QCOMPARE(andGate->label(), originalLabel);

    // Capture old state before modification
    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    andGate->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});

    // Modify the element (change label)
    const QString newLabel = "NewLabel";
    andGate->setLabel(newLabel);
    QCOMPARE(andGate->label(), newLabel);

    // Create update command
    QList<Element *> elements{andGate};
    scene->receiveCommand(new UpdateCommand(elements, oldData, scene));

    // Verify label is still the new one
    QCOMPARE(andGate->label(), newLabel);

    // Undo should restore original label
    undoStack->undo();
    QCOMPARE(andGate->label(), originalLabel);

    // Redo should apply new label again
    undoStack->redo();
    QCOMPARE(andGate->label(), newLabel);
}

void TestCommands::testUpdateCommandPropertyEditDoesNotRebuild()
{
    // UpdateCommand covers property-only edits (label, color, delay...). It must not force a
    // full Simulation::initialize(), which rebuilds the whole simulation over an unrelated edit.
    // Regression for the bug fixed by Scene::setPropertyUpdateRequired().
    WorkSpace workspace;
    auto *scene = workspace.scene();
    RebuildProbe probe(scene);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate}, scene));

    auto *sim = scene->simulation();
    sim->update(); // the structural edit's rebuild
    QVERIFY(probe.arm());

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    andGate->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});

    andGate->setLabel("Renamed"); // unrelated, non-structural property edit
    scene->receiveCommand(new UpdateCommand(QList<Element *>{andGate}, oldData, scene));

    sim->update(); // a rebuild requested by the command would run here
    QVERIFY(!probe.rebuilt());
}

void TestCommands::testUpdateCommandWirelessLabelRewiresChannel()
{
    // A wireless label IS the Tx→Rx channel, and the channel graph is resolved only inside
    // Simulation::initialize() (buildTxMap()/connectWirelessElements()). Renaming an Rx's
    // label via UpdateCommand must therefore escalate to a full rebuild — on the
    // property-only fast path the Rx silently keeps listening to the OLD channel until an
    // unrelated structural edit.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *swA = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swB = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *txA = ElementFactory::buildElement(ElementType::Node);
    auto *txB = ElementFactory::buildElement(ElementType::Node);
    auto *rx = ElementFactory::buildElement(ElementType::Node);
    builder.add(swA, swB, txA, txB, rx);
    txA->setLabel("A");
    WirelessNode::setMode(*txA, WirelessMode::Tx);
    txB->setLabel("B");
    WirelessNode::setMode(*txB, WirelessMode::Tx);
    rx->setLabel("A");
    WirelessNode::setMode(*rx, WirelessMode::Rx);
    builder.connect(swA, 0, txA, 0);
    builder.connect(swB, 0, txB, 0);
    auto *sim = builder.initSimulation();

    swA->setOn(true);
    swB->setOn(false);
    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Active); // listening on channel "A"

    // Rename the Rx's channel to "B" through the same UpdateCommand path the editor uses.
    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    rx->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    rx->setLabel("B");
    scene->receiveCommand(new UpdateCommand(QList<Element *>{rx}, oldData, scene));

    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Inactive); // now listening on channel "B"

    // Undo restores the old channel — again a genuine wireless change, again a rebuild.
    scene->undoStack()->undo();
    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Active);
}

void TestCommands::testUpdateCommandNonWirelessNodeEditKeepsFastPath()
{
    // The wireless escalation must be precise: editing a NON-wireless property of a
    // selection that merely contains a plain (mode None) Node keeps the property-only fast
    // path — a blanket "any Node ⇒ rebuild" would reintroduce the full rebuild this
    // command's fast path exists to prevent (see testUpdateCommandPropertyEditDoesNotRebuild).
    WorkSpace workspace;
    auto *scene = workspace.scene();
    RebuildProbe probe(scene);
    auto *node = ElementFactory::buildElement(ElementType::Node); // plain junction, WirelessMode::None
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{node}, scene));

    auto *sim = scene->simulation();
    sim->update(); // the structural edit's rebuild
    QVERIFY(probe.arm());

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    node->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    node->setLabel("junction-42"); // decorative label on a None-mode node — not a channel
    scene->receiveCommand(new UpdateCommand(QList<Element *>{node}, oldData, scene));

    sim->update(); // a rebuild requested by the command would run here
    QVERIFY(!probe.rebuilt()); // no Simulation::initialize()
}

void TestCommands::testUpdateCommandKeepsAWiredPresetOnItsWire()
{
    // An in-place reload lays the flip-flop's ports out again, setting their defaults; with the simulation stopped,
    // nothing pulls the input from its driver until a wire changes, so the wired ~Preset must stay on its wire.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *preset = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *flipFlop = ElementFactory::buildElement(ElementType::DFlipFlop);
    builder.add(preset, flipFlop);
    builder.connect(preset, 0, flipFlop, 2);
    auto *sim = builder.initSimulation();
    preset->setOn(false); // ~Preset asserted
    sim->update();
    QCOMPARE(flipFlop->inputPort(2)->status(), Status::Inactive);

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    flipFlop->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    flipFlop->setLabel("FF");
    scene->receiveCommand(new UpdateCommand(QList<Element *>{flipFlop}, oldData, scene));
    QCOMPARE(flipFlop->inputPort(2)->status(), Status::Inactive);

    scene->undoStack()->undo();
    QCOMPARE(flipFlop->inputPort(2)->status(), Status::Inactive);
}

void TestCommands::testUpdateCommandKeepsOutputsAtTheirSimulatedValues()
{
    // The same reload sets the outputs' defaults, and an idle tick pushes no value onto a port: Q, wired, and ~Q, not
    // wired, must keep the values the simulation set, and the LED on Q its own, after the reload and after such a tick.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *dataSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *clockSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *preset = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *flipFlop = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    builder.add(dataSwitch, clockSwitch, preset, flipFlop, led);
    builder.connect(dataSwitch, 0, flipFlop, 0);
    builder.connect(clockSwitch, 0, flipFlop, 1);
    builder.connect(preset, 0, flipFlop, 2);
    builder.connect(flipFlop, 0, led, 0);
    auto *sim = builder.initSimulation();
    preset->setOn(false); // ~Preset asserted: Q goes Active, against its default, the other inputs being valid
    sim->update();

    const auto statuses = [&] {
        return QList<Status>{flipFlop->outputPort(0)->status(), flipFlop->outputPort(1)->status(), led->inputPort(0)->status()};
    };
    const QList<Status> simulated{Status::Active, Status::Inactive, Status::Active};
    QCOMPARE(statuses(), simulated);

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    flipFlop->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    flipFlop->setLabel("FF");
    scene->receiveCommand(new UpdateCommand(QList<Element *>{flipFlop}, oldData, scene));
    QCOMPARE(statuses(), simulated);

    sim->update();
    QCOMPARE(statuses(), simulated);
}

void TestCommands::testToggleTruthTableOutputCommandBounds()
{
    // Regression test (F17): the command is the model boundary shared by the
    // UI and the MCP server, and undo() == redo(). The truth-table key holds
    // exactly 2048 bits; toggleBit on any position outside [0, 2048) is an
    // out-of-bounds heap write in release builds. An out-of-range position is
    // a broken invariant, since both callers bound it: it changes nothing, and
    // the stack drops the command; a debug build asserts.
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *truthTable = ElementFactory::buildElement(ElementType::TruthTable);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{truthTable}, scene));

    // A valid position toggles normally (and undo toggles it back).
    scene->receiveCommand(new ToggleTruthTableOutputCommand(truthTable, 5, scene));
    QVERIFY(truthTable->param<QBitArray>(ParamId::Table).at(5));
    scene->undoStack()->undo();
    QVERIFY(!truthTable->param<QBitArray>(ParamId::Table).at(5));

    // The top edge of the valid range (2047, the last of 2048 bits) must also succeed,
    // not just an arbitrary interior position.
    scene->receiveCommand(new ToggleTruthTableOutputCommand(truthTable, 2047, scene));
    QVERIFY(truthTable->param<QBitArray>(ParamId::Table).at(2047));
    scene->undoStack()->undo();
    QVERIFY(!truthTable->param<QBitArray>(ParamId::Table).at(2047));

#ifdef QT_NO_DEBUG
    const auto key = truthTable->param<QBitArray>(ParamId::Table);
    const int index = scene->undoStack()->index();
    for (const int position : {2048, 99999, -1}) {
        scene->receiveCommand(new ToggleTruthTableOutputCommand(truthTable, position, scene));
        QCOMPARE(scene->undoStack()->index(), index);
        QCOMPARE(truthTable->param<QBitArray>(ParamId::Table), key);
    }

    // So is an element that is no truth table, since both callers check its type
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{notGate}, scene));
    const int added = scene->undoStack()->index();
    scene->receiveCommand(new ToggleTruthTableOutputCommand(notGate, 0, scene));
    QCOMPARE(scene->undoStack()->index(), added);
#endif
}

void TestCommands::testMorphNotToNodeAdjustsPosition()
{
    // Not and Node have different pixmap sizes; morphing between them needs a 16px
    // position adjustment so the visual center stays put.
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    notGate->setPos(100, 100);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{notGate}, scene));
    const int id = notGate->id();

    scene->receiveCommand(new MorphCommand({notGate}, ElementType::Node, scene));
    auto *node = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(node);
    QCOMPARE(node->elementType(), ElementType::Node);
    QCOMPARE(node->pos(), QPointF(116, 116));
}

void TestCommands::testMorphNodeToNotAdjustsPosition()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *node = ElementFactory::buildElement(ElementType::Node);
    node->setPos(100, 100);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{node}, scene));
    const int id = node->id();

    scene->receiveCommand(new MorphCommand({node}, ElementType::Not, scene));
    auto *notGate = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(notGate);
    QCOMPARE(notGate->elementType(), ElementType::Not);
    QCOMPARE(notGate->pos(), QPointF(84, 84));
}

void TestCommands::testMorphPreservesFrequency()
{
    // Buzzer and Clock are the only two types with a frequency, so this is the only pair that carries one.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *buzzer = ElementFactory::buildElement(ElementType::Buzzer);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{buzzer}, scene));
    QVERIFY(buzzer->offersParam(ParamId::Frequency));
    buzzer->setParam(ParamId::Frequency, 123.0);

    scene->receiveCommand(new MorphCommand(scene->elements().toList(), ElementType::Clock, scene));
    auto *morphed = scene->elements().first();
    QCOMPARE(morphed->elementType(), ElementType::Clock);
    QVERIFY(morphed->offersParam(ParamId::Frequency));
    QCOMPARE(morphed->param<double>(ParamId::Frequency), 123.0);

    undoStack->undo();
    auto *restored = scene->elements().first();
    QCOMPARE(restored->elementType(), ElementType::Buzzer);
    QCOMPARE(restored->param<double>(ParamId::Frequency), 123.0);
}

void TestCommands::testMorphDropsAndRestoresOutputConnection()
{
    // And has 1 output; Display7 has 0. Morphing down must drop the output connection
    // (transferPortConnections()'s output-side "port no longer exists" branch), and undo
    // must restore it via restoreDeletedConnections()'s output-side (isInput == false) path.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    andGate->setPos(0, 0);
    led->setPos(200, 0);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate, led}, scene));

    auto *conn = new Connection();
    conn->setStartPort(andGate->outputPort());
    conn->setEndPort(led->inputPort());
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{conn}, scene));
    const int andId = andGate->id();

    scene->receiveCommand(new MorphCommand({andGate}, ElementType::Display7, scene));
    auto *disp7 = dynamic_cast<Element *>(scene->itemById(andId));
    QVERIFY(disp7);
    QCOMPARE(disp7->elementType(), ElementType::Display7);
    QCOMPARE(disp7->outputSize(), 0);
    // The output connection can't survive on an element with no output port.
    QVERIFY(led->inputPort(0)->connections().isEmpty());

    undoStack->undo();
    auto *restoredAnd = dynamic_cast<Element *>(scene->itemById(andId));
    QVERIFY(restoredAnd);
    QCOMPARE(restoredAnd->elementType(), ElementType::And);
    QVERIFY2(!led->inputPort(0)->connections().isEmpty(),
              "Undoing the morph must restore the dropped output connection");
    QCOMPARE(led->inputPort(0)->connections().constFirst()->startPort()->element()->id(), andId);
}

void TestCommands::testMorphUndoSkipsRestoringConnectionToDeletedPeer()
{
    // Same setup as testMorphDropsAndRestoresOutputConnection, but the peer element (led) is
    // deleted before the undo -- restoreDeletedConnections() must skip it (its own
    // "element no longer found" guard), not crash trying to dereference a stale ID.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    andGate->setPos(0, 0);
    led->setPos(200, 0);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate, led}, scene));

    auto *conn = new Connection();
    conn->setStartPort(andGate->outputPort());
    conn->setEndPort(led->inputPort());
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{conn}, scene));
    const int andId = andGate->id();

    scene->receiveCommand(new MorphCommand({andGate}, ElementType::Display7, scene));

    // Delete led directly (bypassing the undo stack, like forgetItemId elsewhere in this
    // file) so the dropped connection's peer can no longer be found by ID.
    scene->removeItem(led);
    delete led;

    bool threw = false;
    try {
        undoStack->undo();
    } catch (const std::exception &) {
        threw = true;
    }
    QVERIFY2(!threw, "Undo must skip restoring a connection whose peer element is gone, not throw");

    auto *restoredAnd = dynamic_cast<Element *>(scene->itemById(andId));
    QVERIFY(restoredAnd);
    QCOMPARE(restoredAnd->elementType(), ElementType::And);
}

void TestCommands::testMorphUndoRestoresWhatTheNewTypeLacks()
{
    // A switch has no frequency or delay, and a morph does not carry the lock: undo brings the clock back as it was
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{clock}, scene));
    clock->setParam(ParamId::Frequency, 5.0);
    clock->setParam(ParamId::Delay, 0.25);
    clock->setLocked(true);
    clock->setLabel("clk");
    const int id = clock->id();

    scene->receiveCommand(new MorphCommand({clock}, ElementType::InputSwitch, scene));
    auto *morphed = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(morphed);
    QCOMPARE(morphed->elementType(), ElementType::InputSwitch);

    scene->undoStack()->undo();
    auto *restored = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(restored);
    QCOMPARE(restored->elementType(), ElementType::Clock);
    QCOMPARE(restored->param<double>(ParamId::Frequency), 5.0);
    QCOMPARE(restored->param<double>(ParamId::Delay), 0.25);
    QVERIFY(restored->isLocked());
    QCOMPARE(restored->label(), QString("clk"));

    // Redo morphs the restored clock again
    scene->undoStack()->redo();
    morphed = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(morphed);
    QCOMPARE(morphed->elementType(), ElementType::InputSwitch);
    QCOMPARE(morphed->label(), QString("clk"));
}

void TestCommands::testMorphUndoRestoresInputsTheNewTypeCannotHave()
{
    // A Not has one input: morphing a four-input And drops three wires, and undo restores the four inputs with them
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate}, scene));
    andGate->setInputSize(4);
    for (int i = 0; i < 4; ++i) {
        auto *vcc = ElementFactory::buildElement(ElementType::InputVcc);
        vcc->setPos(-128, i * 64);
        scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{vcc}, scene));
        auto *conn = new Connection();
        conn->setStartPort(vcc->outputPort());
        conn->setEndPort(andGate->inputPort(i));
        scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{conn}, scene));
    }
    const int id = andGate->id();

    scene->receiveCommand(new MorphCommand({andGate}, ElementType::Not, scene));
    auto *morphed = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(morphed);
    QCOMPARE(morphed->inputSize(), 1);

    scene->undoStack()->undo();
    auto *restored = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(restored);
    QCOMPARE(restored->elementType(), ElementType::And);
    QCOMPARE(restored->inputSize(), 4);
    for (int i = 0; i < 4; ++i) {
        QCOMPARE(restored->inputPort(i)->connections().size(), 1);
    }
}

void TestCommands::testMorphUndoWithAPictureThatIsGoneShowsTheDefault()
{
    // Undo restores the saved switch, whose custom picture no longer loads: the switch comes back drawing its slot's
    // default, keeps the path, and the stack steps
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString png = dir.filePath("custom.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(png));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{inputSwitch}, scene));
    inputSwitch->setAppearance(false, png);
    const int id = inputSwitch->id();

    scene->receiveCommand(new MorphCommand({inputSwitch}, ElementType::InputButton, scene));
    QVERIFY(QFile::remove(png));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(scene->elements().size(), 1);
    const auto *restored = dynamic_cast<Element *>(scene->itemById(id));
    QVERIFY(restored);
    QCOMPARE(restored->elementType(), ElementType::InputSwitch);
    QCOMPARE(restored->externalFiles(), QStringList{png});
    const Element fresh{ElementType::InputSwitch};
    QCOMPARE(SnapshotAccess::pixmapIdentity(restored), SnapshotAccess::pixmapIdentity(&fresh));
}

namespace TestCommandsHelpers {

/// The state of \a elements, one after the other, as a command records it.
QByteArray snapshotOf(const QList<Element *> &elements)
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    for (const auto *element : elements) {
        element->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }
    return data;
}

QByteArray snapshotOf(Element *element)
{
    return snapshotOf(QList<Element *>{element});
}

/// \a data without its last bytes: everything reads but the last value of the last item in it.
QByteArray cutShort(const QByteArray &data)
{
    return data.chopped(3);
}

/// Labels every one of \a elements \a label and pushes the edit, whose undo reads \a before.
void pushLabel(Scene *scene, const QList<Element *> &elements, const QString &label, const QByteArray &before)
{
    for (auto *element : elements) {
        element->setLabel(label);
    }
    scene->receiveCommand(new UpdateCommand(elements, before, scene));
}

/// What \a step throws, or an empty string.
template<typename Step>
QString thrownBy(const Step &step)
{
    try {
        step();
    } catch (const std::exception &e) {
        return QString("threw: %1").arg(e.what());
    }
    return {};
}

/// Whether undoing the last command throws, and the stack holds that command no more.
bool undoGivesUp(Scene *scene)
{
    const int commands = scene->undoStack()->count();
    return !thrownBy([scene] { scene->undo(); }).isEmpty() && (scene->undoStack()->count() == commands - 1);
}

/// A circuit file of \a switches switches and an LED, written to \a path.
void writeSwitchesAndLed(const QString &path, const int switches)
{
    WorkSpace circuit;
    circuit.scene()->addItem(ElementFactory::buildElement(ElementType::Led));
    for (int added = 0; added < switches; ++added) {
        circuit.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
    }
    circuit.save(path);
}

/// Leaves a file at \a path that is no circuit.
void writeGarbage(const QString &path)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QVERIFY(file.write("garbage") > 0);
}

/// A scene that holds one IC, read from a circuit file of one switch and an LED.
struct SceneWithFileIC {
    SceneWithFileIC()
    {
        writeSwitchesAndLed(path, 1);
        scene->addItem(ic);
        ic->loadFile(path, dir.path());
    }

    /// The label of the IC's first inner element: a test sets it to tell the circuit it has now from one rebuilt.
    QString mark() const { return ic->internalElements().constFirst()->label(); }

    QTemporaryDir dir;
    const QString path = dir.filePath("circuit.panda");
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    IC *ic = new IC();
};

/// A command whose redo() gives up at once.
class CommandThatGivesUp : public QUndoCommand
{
public:
    explicit CommandThatGivesUp(Scene &scene)
        : m_scene(scene)
    {
    }

    void redo() override
    {
        m_scene.keepCommandFailure(std::make_exception_ptr(std::logic_error("no use")));
        setObsolete(true);
    }

private:
    Scene &m_scene;
};

} // namespace TestCommandsHelpers

void TestCommands::testAnUndoWhoseSnapshotDoesNotReadChangesNothing_data()
{
    // The cut falls in the last value an element writes: a gate's own record, or a clock's parameters after it
    QTest::addColumn<ElementType>("type");
    QTest::newRow("in the record every type has") << ElementType::And;
    QTest::newRow("in the parameters") << ElementType::Clock;
}

void TestCommands::testAnUndoWhoseSnapshotDoesNotReadChangesNothing()
{
    // Only the second element's state is cut, and the first keeps its edit too
    using namespace TestCommandsHelpers;
    QFETCH(ElementType, type);
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const QList<Element *> elements{ElementFactory::buildElement(type), ElementFactory::buildElement(type)};
    // The parameter of the type that has one, which the snapshot holds at another value than the edit leaves
    const auto setFrequency = [type, &elements](const double frequency) {
        for (auto *element : elements) {
            if (type == ElementType::Clock) {
                element->setParam(ParamId::Frequency, frequency);
            }
        }
    };
    for (auto *element : elements) {
        scene->addItem(element);
    }
    setFrequency(3.0);

    const QByteArray before = cutShort(snapshotOf(elements));
    setFrequency(7.0);
    pushLabel(scene, elements, "edited", before);

    QVERIFY(undoGivesUp(scene));
    for (const auto *element : elements) {
        QCOMPARE(element->label(), QString("edited"));
        if (type == ElementType::Clock) {
            QCOMPARE(element->param<double>(ParamId::Frequency), 7.0);
        }
    }
}

void TestCommands::testTheUndoActionReportsWhatItGivesUp()
{
    // Qt triggers the action, so nothing may be thrown out of its slot: one box says why the edit stays
    using namespace TestCommandsHelpers;
    const TestUtils::ScopedInteractiveReports reports;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    scene->addItem(gate);
    pushLabel(scene, {gate}, "edited", cutShort(snapshotOf(gate)));

    QCOMPARE(thrownBy([scene] { scene->undoAction()->trigger(); }), QString());
    QCOMPARE(TestUtils::visibleMessageBoxes().size(), 1);
    QCOMPARE(gate->label(), QString("edited"));
    QCOMPARE(scene->undoStack()->count(), 0);
}

void TestCommands::testAnItemThatDoesNotReadIsNotAddedNorItsNeighbourLoaded()
{
    // The record of a deletion: the state of an element wired to the deleted one, then the deleted one, cut short
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *neighbour = ElementFactory::buildElement(ElementType::Not);
    scene->addItem(neighbour);
    QByteArray record = snapshotOf(neighbour);
    {
        Element deleted{ElementType::Or};
        QDataStream stream(&record, QIODevice::Append);
        Serialization::serialize({&deleted}, stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }
    record = cutShort(record);
    neighbour->setLabel("edited");

    QList<int> neighbours{neighbour->id()};
    const QList<int> deletedIds{neighbour->id() + 1};
    QVERIFY_THROWS_EXCEPTION(Pandaception, CommandUtils::loadItems(scene, record, deletedIds, neighbours));
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(neighbour->label(), QString("edited"));
}

void TestCommands::testAnUpdateBlobUndoThatGivesUpKeepsTheNewBlob()
{
    // The old blob goes back before the elements are read, so giving up has to put the new one back
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *registry = scene->icRegistry();
    auto *ic = new IC();
    scene->addItem(ic);
    const QByteArray newBlob = ICTestHelpers::minimalPandaBytes();
    ICTestHelpers::embedIC(ic, newBlob, "part", scene->contextDir(), registry);

    const auto wires = UpdateBlobCommand::captureConnections({ic});
    auto *command = new UpdateBlobCommand({ic}, cutShort(snapshotOf(ic)), wires, scene);
    command->setOldBlob("what the blob was");
    scene->receiveCommand(command);

    QVERIFY(undoGivesUp(scene));
    QCOMPARE(registry->blob("part"), newBlob);
}

void TestCommands::testAPortSizeUndoThatGivesUpKeepsTheSizeAndTheWiresGone()
{
    // Going from three inputs to two takes the third one's wire, which the command saves last
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setInputSize(3);
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *wire = new Connection();
    scene->addItem(gate);
    scene->addItem(input);
    scene->addItem(wire);
    wire->setStartPort(input->outputPort());
    wire->setEndPort(gate->inputPort(2));

    auto *command = new ChangePortSizeCommand({gate}, 2, scene, true);
    scene->receiveCommand(command);
    QCOMPARE(TestUtils::countConnections(scene), 0);
    command->m_oldData = cutShort(command->m_oldData);

    QVERIFY(undoGivesUp(scene));
    QCOMPARE(gate->inputSize(), 2);
    QCOMPARE(TestUtils::countConnections(scene), 0);
}

void TestCommands::testAMorphUndoThatGivesUpKeepsTheNewElement()
{
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    scene->addItem(gate);
    auto *command = new MorphCommand({gate}, ElementType::Nor, scene);
    scene->receiveCommand(command);
    command->m_originals = cutShort(command->m_originals);

    QVERIFY(undoGivesUp(scene));
    const auto elements = scene->elements();
    QCOMPARE(elements.size(), 1);
    QCOMPARE(elements.constFirst()->elementType(), ElementType::Nor);
}

void TestCommands::testAnUpdateOfANodeWhoseOldStateDoesNotReadIsPushed()
{
    // The constructor reads the old state to see whether a wireless channel moved. When it cannot, it takes it that one
    // did, and neither throws nor leaves what it read on the nodes
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const QList<Element *> nodes{ElementFactory::buildElement(ElementType::Node), ElementFactory::buildElement(ElementType::Node)};
    for (auto *node : nodes) {
        scene->addItem(node);
    }
    const QByteArray before = cutShort(snapshotOf(nodes));

    QCOMPARE(thrownBy([&] { pushLabel(scene, nodes, "channel", before); }), QString());
    QCOMPARE(scene->undoStack()->count(), 1);
    for (const auto *node : nodes) {
        QCOMPARE(node->label(), QString("channel"));
    }
}

void TestCommands::testACircuitIsNotCleanAfterAnUndoThatGaveUp()
{
    // The stack ends where it was when saved, but the circuit still has the edit made since
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    scene->addItem(gate);
    scene->undoStack()->setClean();
    pushLabel(scene, {gate}, "edited", cutShort(snapshotOf(gate)));

    QVERIFY(undoGivesUp(scene));
    QCOMPARE(scene->undoStack()->index(), 0);
    QVERIFY(!scene->undoStack()->isClean());
}

void TestCommands::testAPushThatGivesUpIsThrownOrReported()
{
    // pushCommand() throws it to its caller; receiveCommand(), the interface's way in, shows it. Either way the push
    // has dropped the command that could be redone, which the Redo action has to follow
    using namespace TestCommandsHelpers;
    const TestUtils::ScopedInteractiveReports reports;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto leaveOneToRedo = [scene] {
        scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
        scene->undo();
        return scene->redoAction()->isEnabled();
    };

    QVERIFY(leaveOneToRedo());
    QVERIFY_THROWS_EXCEPTION(std::logic_error, scene->pushCommand(new CommandThatGivesUp(*scene)));
    QVERIFY(TestUtils::visibleMessageBoxes().isEmpty());
    QVERIFY(!scene->redoAction()->isEnabled());

    QVERIFY(leaveOneToRedo());
    QCOMPARE(thrownBy([scene] { scene->receiveCommand(new CommandThatGivesUp(*scene)); }), QString());
    QCOMPARE(TestUtils::visibleMessageBoxes().size(), 1);
    QVERIFY(!scene->redoAction()->isEnabled());
    QCOMPARE(scene->undoStack()->count(), 0);
}

void TestCommands::testAnEditIsPushedWhateverItsICsFileHolds()
{
    // The caller labelled the IC before the push. Were the push to read the snapshots, which this IC's file now keeps
    // from reading, it would give up and leave the label with nothing to undo it
    using namespace TestCommandsHelpers;
    const TestUtils::ScopedInteractiveReports reports;
    SceneWithFileIC circuit;
    writeGarbage(circuit.path);
    circuit.scene->icRegistry()->invalidate(circuit.path);

    pushLabel(circuit.scene, {circuit.ic}, "edited", snapshotOf(circuit.ic));
    QCOMPARE(circuit.scene->undoStack()->count(), 1);
    QCOMPARE(circuit.ic->label(), QString("edited"));
    QVERIFY(TestUtils::visibleMessageBoxes().isEmpty());
}

void TestCommands::testALabelsUndoKeepsAFileICsCircuitWhileItsFileIsTheSame()
{
    using namespace TestCommandsHelpers;
    SceneWithFileIC circuit;
    auto *scene = circuit.scene;
    auto *ic = circuit.ic;
    ic->internalElements().constFirst()->setLabel("marked");
    const QString label = ic->label();
    pushLabel(scene, {ic}, "edited", snapshotOf(ic));

    scene->undo();
    QCOMPARE(ic->label(), label);
    QCOMPARE(circuit.mark(), QString("marked"));

    // With no file to compare, the snapshot's copy of it decides
    QVERIFY(QFile::remove(circuit.path));
    scene->redo();
    QCOMPARE(ic->label(), QString("edited"));
    QCOMPARE(circuit.mark(), QString("marked"));

    // Another circuit in the file, which the scene hears of from its watcher: the IC is built from it
    writeSwitchesAndLed(circuit.path, 3);
    scene->icRegistry()->invalidate(circuit.path);
    scene->undo();
    QCOMPARE(ic->label(), label);
    QCOMPARE(ic->inputSize(), 3);
}

void TestCommands::testALabelsUndoRebuildsAFileICWhoseNestedFileChanged()
{
    // The IC's file only names the file that changed
    using namespace TestCommandsHelpers;
    SceneWithFileIC inner;
    const QString outerPath = inner.dir.filePath("outer.panda");
    inner.workspace.save(outerPath);

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *outer = new IC();
    scene->addItem(outer);
    outer->loadFile(outerPath, inner.dir.path());
    const auto nestedInputs = [outer] { return outer->internalElements().constFirst()->inputSize(); };
    QCOMPARE(nestedInputs(), 1);
    pushLabel(scene, {outer}, "edited", snapshotOf(outer));

    writeSwitchesAndLed(inner.path, 3);
    scene->undo();
    QCOMPARE(nestedInputs(), 3);
}

void TestCommands::testALabelsUndoKeepsTheNamesOfAnICsPins_data()
{
    QTest::addColumn<bool>("embedded");
    QTest::newRow("in a file") << false;
    QTest::newRow("embedded") << true;
}

void TestCommands::testALabelsUndoKeepsTheNamesOfAnICsPins()
{
    // Exported code takes a pin's name in the source language, which the record leaves out
    using namespace TestCommandsHelpers;
    QFETCH(bool, embedded);
    SceneWithFileIC circuit;
    auto *scene = circuit.scene;
    auto *ic = circuit.ic;
    if (embedded) {
        QFile file(circuit.path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        ICTestHelpers::embedIC(ic, file.readAll(), "part", scene->contextDir(), scene->icRegistry());
    }
    auto *input = ic->inputPort(0);
    auto *output = ic->outputPort(0);
    const QString nameInFile = input->name();
    input->setName("Eingang", "In");
    output->setName("Ausgang", "Out");

    pushLabel(scene, {ic}, "edited", snapshotOf(ic));
    scene->undo();
    QCOMPARE(ic->inputPort(0)->name(), QString("Eingang"));
    QCOMPARE(ic->inputPort(0)->sourceName(), QString("In"));
    QCOMPARE(ic->outputPort(0)->name(), QString("Ausgang"));
    QCOMPARE(ic->outputPort(0)->sourceName(), QString("Out"));

    // Pins the record does not describe belong to another circuit, so this one is built again, with the file's names
    const QByteArray before = snapshotOf(ic);
    ic->inputPort(0)->setName("Other", "Other");
    pushLabel(scene, {ic}, "edited again", before);
    scene->undo();
    QCOMPARE(ic->inputPort(0)->name(), nameInFile);
}

void TestCommands::testAnUndoReadsAnICsFileFromTheScenesCache()
{
    // The file turns to garbage and the watcher has not told the scene, whose cache still has the circuit. The undo
    // tries the snapshot on a copy of the IC first, which has to find the circuit there too
    using namespace TestCommandsHelpers;
    SceneWithFileIC circuit;
    const QString label = circuit.ic->label();
    pushLabel(circuit.scene, {circuit.ic}, "edited", snapshotOf(circuit.ic));
    writeGarbage(circuit.path);

    QCOMPARE(thrownBy([&] { circuit.scene->undo(); }), QString());
    QCOMPARE(circuit.ic->label(), label);
}

void TestCommands::testARecordThatNoLongerMatchesIsReportedOnceAStepGaveUp()
{
    // The command given up left its effect in place, so a later record can miss what it names; that is no longer a
    // defect to assert on. Here the redo of a deletion does not find its gate
    using namespace TestCommandsHelpers;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    scene->addItem(gate);
    scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{gate}, scene));
    scene->undo();
    QVERIFY(!scene->historyDiverged());

    scene->keepCommandFailure(std::make_exception_ptr(std::logic_error("no use")));
    QVERIFY(scene->historyDiverged());

    scene->forgetItemId(scene->elements().constFirst()->id());
    QVERIFY_THROWS_EXCEPTION(Pandaception, scene->redo());
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->undoStack()->count(), 0);
    QVERIFY(!scene->redoAction()->isEnabled());
}

void TestCommands::testSetPropertyCommandUndoesEachElementsValue()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *red = ElementFactory::buildElement(ElementType::Led);
    auto *green = ElementFactory::buildElement(ElementType::Led);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{red, green}, scene));
    red->setParam(ParamId::Colour, QStringLiteral("Red"));
    green->setParam(ParamId::Colour, QStringLiteral("Green"));

    auto *command = SetPropertyCommand::apply({red, green}, ElementProperty::parameter(ParamId::Colour), QString("Blue"), scene).command;
    QVERIFY(command != nullptr);
    QCOMPARE(red->param<QString>(ParamId::Colour), QString("Blue"));
    QCOMPARE(green->param<QString>(ParamId::Colour), QString("Blue"));
    scene->receiveCommand(command);
    QCOMPARE(command->text(), QString("Update 2 elements"));

    scene->undoStack()->undo();
    QCOMPARE(red->param<QString>(ParamId::Colour), QString("Red"));
    QCOMPARE(green->param<QString>(ParamId::Colour), QString("Green"));
    scene->undoStack()->redo();
    QCOMPARE(red->param<QString>(ParamId::Colour), QString("Blue"));
    QCOMPARE(green->param<QString>(ParamId::Colour), QString("Blue"));
}

void TestCommands::testSetPropertyCommandNamesEveryElementThatHasTheProperty()
{
    // A gate has no lock and is left out; a switch that already has the value stays in, so every step of an edit
    // session names the same elements. An edit that changes no value is no command.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    auto *named = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *other = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate, named, other}, scene));
    named->setLocked(true);
    const auto locked = ElementProperty::parameter(ParamId::Locked);

    QCOMPARE(SetPropertyCommand::apply({gate, named}, locked, true, scene).command, nullptr);

    auto *command = SetPropertyCommand::apply({gate, named, other}, locked, true, scene).command;
    QVERIFY(command != nullptr);
    QVERIFY(other->isLocked());
    scene->receiveCommand(command);
    QCOMPARE(command->text(), QString("Update 2 elements"));

    scene->undoStack()->undo();
    QVERIFY(named->isLocked());
    QVERIFY(!other->isLocked());

    // Every element has a label, shown or not: MCP and the IC generators label gates
    QVERIFY(SetPropertyCommand::appliesTo(*gate, ElementProperty::label()));
    command = SetPropertyCommand::apply({gate}, ElementProperty::label(), QString("g"), scene).command;
    QVERIFY(command != nullptr);
    QCOMPARE(gate->label(), QString("g"));
    scene->receiveCommand(command);
    scene->undoStack()->undo();
    QCOMPARE(gate->label(), QString());
}

void TestCommands::testSetPropertyCommandSetsAnInputsLockAndValue()
{
    // A rotary switch's value is the output it selects, a switch's its level
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{inputSwitch, rotary}, scene));
    rotary->setOutputSize(4);

    // A button's level follows the pointer, so it has no value to set
    QCOMPARE(SetPropertyCommand::valueProperty(*rotary), ElementProperty::parameter(ParamId::Position));
    QCOMPARE(SetPropertyCommand::valueProperty(*inputSwitch), ElementProperty::parameter(ParamId::On));
    const Element button{ElementType::InputButton};
    QVERIFY(!SetPropertyCommand::valueProperty(button).has_value());

    scene->receiveCommand(SetPropertyCommand::apply({{inputSwitch, ElementProperty::parameter(ParamId::On), true},
                                                     {rotary, ElementProperty::parameter(ParamId::Position), 2}},
                                                    scene).command);
    QVERIFY(inputSwitch->isOn());
    QCOMPARE(rotary->param<int>(ParamId::Position), 2);
    scene->receiveCommand(SetPropertyCommand::apply({inputSwitch, rotary}, ElementProperty::parameter(ParamId::Locked), true, scene).command);
    QVERIFY(inputSwitch->isLocked());
    QVERIFY(rotary->isLocked());

    scene->undoStack()->undo();
    QVERIFY(!inputSwitch->isLocked());
    QVERIFY(!rotary->isLocked());
    scene->undoStack()->undo();
    QVERIFY(!inputSwitch->isOn());
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
}

void TestCommands::testSetPropertyCommandSetsSeveralPropertiesAsOneStep()
{
    // Edits of several properties, and of one property of an element twice, are one step; its undo leaves each
    // element as it was before the first
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{clock, led}, scene));
    const double frequency = clock->param<double>(ParamId::Frequency);
    const int commands = undoStack->count();

    auto *command = SetPropertyCommand::apply({{clock, ElementProperty::parameter(ParamId::Frequency), 2.0},
                                               {clock, ElementProperty::label(), QString("first")},
                                               {led, ElementProperty::parameter(ParamId::Colour), QString("Red")},
                                               {clock, ElementProperty::label(), QString("second")}},
                                              scene).command;
    QVERIFY(command != nullptr);
    scene->receiveCommand(command);
    QCOMPARE(command->text(), QString("Update 2 elements"));
    QCOMPARE(undoStack->count(), commands + 1);
    QCOMPARE(clock->param<double>(ParamId::Frequency), 2.0);
    QCOMPARE(clock->label(), QString("second"));
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Red"));

    undoStack->undo();
    QCOMPARE(clock->param<double>(ParamId::Frequency), frequency);
    QCOMPARE(clock->label(), QString());
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("White"));
    undoStack->redo();
    QCOMPARE(clock->label(), QString("second"));
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Red"));
}

void TestCommands::testSetPropertyCommandRestoresAKeyWithNoText()
{
    // A key with no text (Qt::Key_unknown) has an empty text form, so a trigger held as text would lose it on undo
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{inputSwitch}, scene));
    const QKeySequence unknownKey(Qt::Key_unknown);
    inputSwitch->setTrigger(unknownKey);

    scene->receiveCommand(SetPropertyCommand::apply({inputSwitch}, ElementProperty::trigger(),
                                                    QKeySequence("A"), scene).command);
    QCOMPARE(inputSwitch->trigger(), QKeySequence("A"));

    scene->undoStack()->undo();
    QCOMPARE(inputSwitch->trigger(), unknownKey);
}

void TestCommands::testSetPropertyCommandFirstRedoLeavesTheValues()
{
    // apply() set the values; pushing the command writes nothing again
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{input}, scene));

    auto *command = SetPropertyCommand::apply({input}, ElementProperty::label(), QString("a"), scene).command;
    QVERIFY(command != nullptr);
    input->setLabel("changed meanwhile");
    scene->receiveCommand(command);
    QCOMPARE(input->label(), QString("changed meanwhile"));

    scene->undoStack()->undo();
    QCOMPARE(input->label(), QString());
    scene->undoStack()->redo();
    QCOMPARE(input->label(), QString("a"));
}

void TestCommands::testSetPropertyCommandMergesASession()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{input}, scene));
    input->setLabel("start");
    const int commands = undoStack->count();

    const auto push = [&](const QString &text, const int session) {
        scene->receiveCommand(SetPropertyCommand::apply({input}, ElementProperty::label(), text, scene, session).command);
    };
    push("a", 7);
    push("ab", 7);
    push("abc", 7);
    QCOMPARE(undoStack->count(), commands + 1);

    // Another session, and no session, start a step of their own
    push("abcd", 8);
    QCOMPARE(undoStack->count(), commands + 2);
    push("x", -1);
    push("xy", -1);
    QCOMPARE(undoStack->count(), commands + 4);

    undoStack->undo();
    undoStack->undo();
    undoStack->undo();
    QCOMPARE(input->label(), QString("abc"));
    undoStack->undo();
    QCOMPARE(input->label(), QString("start"));
    undoStack->redo();
    QCOMPARE(input->label(), QString("abc"));
}

void TestCommands::testSetPropertyCommandMergedBackIsNoStep()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{clock}, scene));
    const double frequency = clock->param<double>(ParamId::Frequency);
    const int commands = undoStack->count();

    scene->receiveCommand(SetPropertyCommand::apply({clock}, ElementProperty::parameter(ParamId::Frequency), frequency + 1.0, scene, 3).command);
    QCOMPARE(undoStack->count(), commands + 1);
    scene->receiveCommand(SetPropertyCommand::apply({clock}, ElementProperty::parameter(ParamId::Frequency), frequency, scene, 3).command);
    QCOMPARE(undoStack->count(), commands);
    QCOMPARE(clock->param<double>(ParamId::Frequency), frequency);
}

void TestCommands::testSetPropertyCommandMergesOnlyTheSameChanges()
{
    // One session's edits of another property, or of other elements, are steps of their own
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *first = ElementFactory::buildElement(ElementType::Clock);
    auto *second = ElementFactory::buildElement(ElementType::Clock);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{first, second}, scene));
    const int commands = undoStack->count();

    scene->receiveCommand(SetPropertyCommand::apply({first}, ElementProperty::parameter(ParamId::Frequency), 2.0, scene, 5).command);
    scene->receiveCommand(SetPropertyCommand::apply({first}, ElementProperty::label(), QString("c"), scene, 5).command);
    QCOMPARE(undoStack->count(), commands + 2);
    scene->receiveCommand(SetPropertyCommand::apply({second}, ElementProperty::label(), QString("s"), scene, 5).command);
    QCOMPARE(undoStack->count(), commands + 3);
    scene->receiveCommand(SetPropertyCommand::apply({first, second}, ElementProperty::label(), QString("d"), scene, 5).command);
    QCOMPARE(undoStack->count(), commands + 4);
    scene->receiveCommand(SetPropertyCommand::apply({second}, ElementProperty::label(), QString("e"), scene, 5).command);
    QCOMPARE(undoStack->count(), commands + 5);

    undoStack->undo();
    QCOMPARE(second->label(), QString("d"));
    undoStack->undo();
    QCOMPARE(first->label(), QString("c"));
    QCOMPARE(second->label(), QString("s"));
    undoStack->undo();
    QCOMPARE(first->label(), QString("c"));
    QCOMPARE(second->label(), QString());
    undoStack->undo();
    QCOMPARE(first->label(), QString());
    QCOMPARE(first->param<double>(ParamId::Frequency), 2.0);
}

void TestCommands::testSetPropertyCommandRxLabelRewiresChannel()
{
    // An Rx's label is its channel, which the simulation resolves only as it is rebuilt
    WorkSpace workspace;
    auto *scene = workspace.scene();
    CircuitBuilder builder(scene);
    auto *swA = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swB = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *txA = ElementFactory::buildElement(ElementType::Node);
    auto *txB = ElementFactory::buildElement(ElementType::Node);
    auto *rx = ElementFactory::buildElement(ElementType::Node);
    builder.add(swA, swB, txA, txB, rx);
    txA->setLabel("A");
    WirelessNode::setMode(*txA, WirelessMode::Tx);
    txB->setLabel("B");
    WirelessNode::setMode(*txB, WirelessMode::Tx);
    rx->setLabel("A");
    WirelessNode::setMode(*rx, WirelessMode::Rx);
    builder.connect(swA, 0, txA, 0);
    builder.connect(swB, 0, txB, 0);
    auto *sim = builder.initSimulation();

    swA->setOn(true);
    swB->setOn(false);
    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Active);

    scene->receiveCommand(SetPropertyCommand::apply({rx}, ElementProperty::label(), QString("B"), scene).command);
    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Inactive);

    scene->undoStack()->undo();
    sim->update();
    QCOMPARE(rx->outputValue(0), Status::Active);
}

void TestCommands::testSetPropertyCommandNonWirelessLabelDoesNotRebuild()
{
    // A label of a node with no mode names no channel: no rebuild
    WorkSpace workspace;
    auto *scene = workspace.scene();
    RebuildProbe probe(scene);
    auto *node = ElementFactory::buildElement(ElementType::Node);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{node}, scene));
    auto *sim = scene->simulation();
    sim->update(); // the structural edit's rebuild
    QVERIFY(probe.arm());

    scene->receiveCommand(SetPropertyCommand::apply({node}, ElementProperty::label(), QString("junction"), scene).command);
    sim->update();
    QVERIFY(!probe.rebuilt());
    scene->undoStack()->undo();
    sim->update();
    QVERIFY(!probe.rebuilt());
}

void TestCommands::testSetPropertyCommandRefusesASecondTxOnAChannel()
{
    // A Tx node's label is its channel, and a channel has one Tx, whichever writer applies the edits
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto wirelessNode = [scene](const QString &label, const WirelessMode mode) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        node->setLabel(label);
        WirelessNode::setMode(*node, mode);
        scene->addItem(node);
        return node;
    };
    wirelessNode("a", WirelessMode::Tx);
    auto *other = wirelessNode("b", WirelessMode::Tx);
    auto *rx = wirelessNode("a", WirelessMode::Rx);
    auto *sharing = wirelessNode("dup", WirelessMode::Tx);
    auto *alsoSharing = wirelessNode("dup", WirelessMode::Tx);
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    scene->addItem(clock);
    const auto label = ElementProperty::label();
    const auto mode = ElementProperty::parameter(ParamId::Wireless);
    const double frequencyBefore = clock->param<double>(ParamId::Frequency);

    // A label that would give a second Tx the channel: every edit undone, the clock's included, the channel named
    const auto refused = SetPropertyCommand::apply({{clock, ElementProperty::parameter(ParamId::Frequency), 7.0},
                                                    {other, label, QString("x")},
                                                    {other, label, QString("a")}}, scene);
    QCOMPARE(refused.command, nullptr);
    QCOMPARE(refused.duplicateTxLabel, QString("a"));
    QCOMPARE(other->label(), QString("b"));
    QCOMPARE(clock->param<double>(ParamId::Frequency), frequencyBefore);

    // A mode that would make a node a second Tx on its channel
    const auto turned = SetPropertyCommand::apply({rx}, mode, static_cast<int>(WirelessMode::Tx), scene);
    QCOMPARE(turned.command, nullptr);
    QCOMPARE(turned.duplicateTxLabel, QString("a"));
    QCOMPARE(WirelessNode::mode(*rx), WirelessMode::Rx);

    // Tx nodes that already share a channel refuse no edit that leaves it: their label or their mode set as it is
    const auto kept = SetPropertyCommand::apply({sharing, alsoSharing}, label, QString("dup"), scene);
    QCOMPARE(kept.command, nullptr);
    QVERIFY(kept.duplicateTxLabel.isEmpty());
    const auto sameMode = SetPropertyCommand::apply({sharing}, mode, static_cast<int>(WirelessMode::Tx), scene);
    QCOMPARE(sameMode.command, nullptr);
    QVERIFY(sameMode.duplicateTxLabel.isEmpty());

    // A label set away and back in one apply moves no channel; one leaving a shared channel is taken
    const auto awayAndBack = SetPropertyCommand::apply({{sharing, label, QString("y")}, {sharing, label, QString("dup")}}, scene);
    QVERIFY(awayAndBack.duplicateTxLabel.isEmpty());
    delete awayAndBack.command;
    const auto left = SetPropertyCommand::apply({alsoSharing}, label, QString("free"), scene);
    QVERIFY(left.command != nullptr);
    QVERIFY(left.duplicateTxLabel.isEmpty());
    scene->receiveCommand(left.command);
    QCOMPARE(alsoSharing->label(), QString("free"));

    // Putting back the label it shared is no edit to refuse
    auto *back = SetPropertyCommand::putBack({{alsoSharing, label, QString("dup")}}, scene, -1);
    QVERIFY(back != nullptr);
    scene->receiveCommand(back);
    QCOMPARE(alsoSharing->label(), QString("dup"));

    // An Rx and a node with no mode take any label
    scene->receiveCommand(SetPropertyCommand::apply({rx}, label, QString("b"), scene).command);
    QCOMPARE(rx->label(), QString("b"));
}

void TestCommands::testUpdateCommandWithNoElementsIsNoOp()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    UpdateCommand cmd({}, QByteArray(), scene);
    // loadData() on an empty elements() list must return immediately rather than trying to
    // read a header from an empty QByteArray.
    cmd.redo();
    cmd.undo();
}

void TestCommands::testUpdateBlobCommandWithNoElementsIsNoOp()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    UpdateBlobCommand cmd({}, QByteArray(), {}, scene);
    cmd.redo();
    cmd.undo();
}

void TestCommands::testFlipCommandWithEmptyItemsIsNoOp()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();

    FlipCommand cmd({}, 0, scene);
    QVERIFY2(cmd.text().isEmpty(), "The constructor must return before setText() for an empty selection");
    // redo()/undo() must both be safe no-ops on an empty selection, matching the sibling
    // no-op tests above (UpdateCommand/UpdateBlobCommand).
    cmd.redo();
    cmd.undo();
}

void TestCommands::testSplitCommandRedoAbandonedWhenEndPortIsNull()
{
#ifndef QT_NO_DEBUG
    QSKIP("A command whose record no longer matches the scene is an assertion, which stops a debug build");
#endif
    // A redo whose wire has lost its end port is a broken invariant: it changes nothing, and the stack drops the command
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *conn = addSplitWire(scene);
    undoStack->undo();
    const int count = undoStack->count();

    // No caller can take the wire's end port, but the redo checks it
    conn->setEndPort(nullptr);

    undoStack->redo();
    QCOMPARE(undoStack->count(), count - 1);
    QCOMPARE(scene->elements().size(), 2);
}

void TestCommands::testSplitCommandUndoAbandonedWhenNodeMissing()
{
#ifndef QT_NO_DEBUG
    QSKIP("A command whose record no longer matches the scene is an assertion, which stops a debug build");
#endif
    // An undo whose split node is gone is a broken invariant: it changes nothing, and the stack drops the command
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    const auto *conn = addSplitWire(scene);
    const int count = undoStack->count();
    const int connections = TestUtils::countConnections(scene);

    auto *node = conn->endPort()->element();
    QCOMPARE(node->elementType(), ElementType::Node);
    scene->forgetItemId(node->id());

    undoStack->undo();
    QCOMPARE(undoStack->count(), count - 1);
    QCOMPARE(scene->elements().size(), 3);
    QCOMPARE(TestUtils::countConnections(scene), connections);
}

void TestCommands::testOffGridElementRestoresExactly_data()
{
    QTest::addColumn<QString>("command");
    QTest::newRow("move") << "move";
    QTest::newRow("rotate") << "rotate";
    QTest::newRow("flip") << "flip";
    QTest::newRow("morph") << "morph";
}

void TestCommands::testOffGridElementRestoresExactly()
{
    // An element an older release saved off the grid: a command that decides its place puts it on the grid, its undo
    // puts it back exactly where it was, and its redo gives the same place again; a morph keeps the exact place.
    QFETCH(QString, command);
    using namespace TestCommandsHelpers;
    const auto [path, id] = offGridCase();
    QVERIFY2(!path.isEmpty(), "no circuit of release 2.3 holds a morphable element off the grid");

    WorkSpace workspace;
    TestUtils::loadCircuit(workspace, path);
    Scene *scene = workspace.scene();
    const auto element = [scene, elementId = id] { return dynamic_cast<Element *>(scene->itemById(elementId)); };
    QVERIFY(element());
    const QPointF start = element()->pos();
    QVERIFY(offGrid(start));

    if (command == "move") {
        element()->setPos(Element::snapToGrid(start + QPointF(40, 24)));
        scene->receiveCommand(new MoveCommand({element()}, {start}, scene));
    } else if (command == "rotate") {
        scene->receiveCommand(new RotateCommand({element()}, 90, scene));
    } else if (command == "flip") {
        scene->receiveCommand(new FlipCommand({element()}, 0, scene));
    } else {
        scene->receiveCommand(new MorphCommand({element()}, Enums::nextElmType(element()->elementType()), scene));
    }

    QVERIFY(element());
    const QPointF done = element()->pos();
    QVERIFY2((command == "morph") ? (done == start) : !offGrid(done),
             qPrintable(QString("%1 left the element at %2,%3").arg(command).arg(done.x()).arg(done.y())));

    scene->undoStack()->undo();
    QVERIFY(element());
    QCOMPARE(element()->pos(), start);

    scene->undoStack()->redo();
    QVERIFY(element());
    QCOMPARE(element()->pos(), done);
}

void TestCommands::testSetPosIsExact()
{
    // Setting a position in a scene keeps it as given; only the edits that decide a place snap.
    WorkSpace workspace;
    auto *gate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(gate);
    gate->setPos(279.333, 311.5);
    QCOMPARE(gate->pos(), QPointF(279.333, 311.5));
}

void TestCommands::testAddItemsUndoAbandonedWhenItemMissing()
{
#ifndef QT_NO_DEBUG
    QSKIP("A command whose record no longer matches the scene is an assertion, which stops a debug build");
#endif
    // An undo of an addition whose item is gone is a broken invariant: it deletes nothing, and the stack drops the command
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->receiveCommand(new AddItemsCommand({andGate, ElementFactory::buildElement(ElementType::Or)}, scene));
    const int count = undoStack->count();

    scene->forgetItemId(andGate->id());

    undoStack->undo();
    QCOMPARE(undoStack->count(), count - 1);
    QCOMPARE(scene->elements().size(), 2);
}

void TestCommands::testLoadItemsRefusesACountMismatch()
{
    // A record holding other than the items it names restores none of them
    WorkSpace workspace;
    auto *scene = workspace.scene();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->addItem(andGate);

    QByteArray itemData;
    QDataStream stream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    // Serialization::serialize() (not elm->save() directly) writes the leading type tag
    // Serialization::deserialize() expects, so this parses as exactly one real item --
    // otherwise the mismatch below would be masked by an earlier stream-parsing error.
    Serialization::serialize({andGate}, stream, {.purpose = SerializationPurpose::InMemorySnapshot});

    // Claim two IDs are expected, but the stream only holds one serialized element.
    const QList<int> ids{1, 2};
    QList<int> otherIds;

    QVERIFY(!CommandUtils::loadItems(scene, itemData, ids, otherIds));
    QCOMPARE(scene->elements().size(), 1);
}

void TestCommands::testUpdateRedoAbandonedWhenElementMissing()
{
#ifndef QT_NO_DEBUG
    QSKIP("A command whose record no longer matches the scene is an assertion, which stops a debug build");
#endif
    // A redo of an update whose element is gone is a broken invariant: it loads nothing, and the stack drops the command
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *undoStack = scene->undoStack();
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{andGate}, scene));

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    andGate->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    andGate->setLabel("new");
    scene->receiveCommand(new UpdateCommand({andGate}, oldData, scene));
    undoStack->undo();
    QCOMPARE(andGate->label(), QString());
    const int count = undoStack->count();

    scene->forgetItemId(andGate->id());

    undoStack->redo();
    QCOMPARE(undoStack->count(), count - 1);
    QCOMPARE(andGate->label(), QString());
}

void TestCommands::testUndoWithAPictureThatIsGoneShowsTheDefault()
{
    // A reset to the default picture is undone after the custom picture's file is gone: the undo restores the path,
    // the switch draws its slot's default, and the stack steps; the redo steps back
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString png = dir.filePath("custom.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(png));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{inputSwitch}, scene));
    inputSwitch->setAppearance(false, png);

    QByteArray oldData;
    QDataStream stream(&oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    inputSwitch->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    inputSwitch->setAppearance(true, {});
    scene->receiveCommand(new UpdateCommand({inputSwitch}, oldData, scene));
    QVERIFY(QFile::remove(png));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(inputSwitch->externalFiles(), QStringList{png});
    const Element fresh{ElementType::InputSwitch};
    QCOMPARE(SnapshotAccess::pixmapIdentity(inputSwitch), SnapshotAccess::pixmapIdentity(&fresh));

    scene->undoStack()->redo();
    QCOMPARE(scene->undoStack()->index(), 2);
    QVERIFY(inputSwitch->externalFiles().isEmpty());
}

void TestCommands::testUndoOfADeleteWithAPictureThatIsGoneShowsTheDefault()
{
    // A deleted switch comes back from its snapshot after its custom picture's file is gone: it draws its slot's
    // default, keeps the path, and the stack steps
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString png = dir.filePath("custom.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(png));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{inputSwitch}, scene));
    inputSwitch->setAppearance(false, png);
    scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{inputSwitch}, scene));
    QCOMPARE(scene->elements().size(), 0);
    QVERIFY(QFile::remove(png));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(scene->elements().size(), 1);
    const auto *restored = scene->elements().constFirst();
    QCOMPARE(restored->externalFiles(), QStringList{png});
    const Element fresh{ElementType::InputSwitch};
    QCOMPARE(SnapshotAccess::pixmapIdentity(restored), SnapshotAccess::pixmapIdentity(&fresh));
}

void TestCommands::testUndoOfADeleteWithASoundThatIsGoneKeepsItsPath()
{
    // A deleted audio box comes back from its snapshot after its sound's file is gone: it keeps the path and its
    // volume, and the stack steps
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString sound = dir.filePath("custom.wav");
    QVERIFY(QFile::copy(AudioOutput::builtInSound, sound));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *audioBox = ElementFactory::buildElement(ElementType::AudioBox);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{audioBox}, scene));
    audioBox->setParam(ParamId::AudioFile, sound);
    audioBox->setParam(ParamId::Volume, 0.25);
    scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{audioBox}, scene));
    QCOMPARE(scene->elements().size(), 0);
    QFile::setPermissions(sound, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    QVERIFY(QFile::remove(sound));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(scene->elements().size(), 1);
    const auto *restored = scene->elements().constFirst();
    QCOMPARE(restored->param<QString>(ParamId::AudioFile), sound);
    QCOMPARE(restored->param<double>(ParamId::Volume), 0.25);
}

void TestCommands::testUndoOfASoundThatIsGoneKeepsItsPath()
{
    // A sound replaced by another is put back by the undo after its file is gone
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString sound = dir.filePath("custom.wav");
    QVERIFY(QFile::copy(AudioOutput::builtInSound, sound));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *audioBox = ElementFactory::buildElement(ElementType::AudioBox);
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{audioBox}, scene));
    audioBox->setParam(ParamId::AudioFile, sound);
    const QByteArray oldData = ICRegistry::captureSnapshot({audioBox});
    audioBox->setParam(ParamId::AudioFile, QString::fromLatin1(AudioOutput::builtInSound));
    scene->receiveCommand(new UpdateCommand({audioBox}, oldData, scene));
    QFile::setPermissions(sound, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    QVERIFY(QFile::remove(sound));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(audioBox->param<QString>(ParamId::AudioFile), sound);

    scene->undoStack()->redo();
    QCOMPARE(scene->undoStack()->index(), 2);
    QCOMPARE(audioBox->param<QString>(ParamId::AudioFile), QString::fromLatin1(AudioOutput::builtInSound));
}

void TestCommands::testUndoOfADeleteWithAnICFileThatIsGoneRestoresTheIC()
{
    // A deleted IC comes back after its file is gone, built from the bytes the scene keeps of it
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString file = dir.filePath("sub.panda");
    {
        WorkSpace sub;
        sub.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
        QCOMPARE(sub.save(file), WorkSpace::SaveOutcome::Saved);
    }

    WorkSpace workspace;
    auto *scene = workspace.scene();
    scene->setContextDir(dir.path());
    auto *ic = new IC();
    ic->loadFile(file, dir.path());
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{ic}, scene));
    scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{ic}, scene));
    QVERIFY(QFile::remove(file));

    scene->undoStack()->undo();
    QCOMPARE(scene->undoStack()->index(), 1);
    QCOMPARE(scene->elements().size(), 1);
    const auto *restored = static_cast<IC *>(scene->elements().constFirst());
    QCOMPARE(restored->file(), file);
    QCOMPARE(restored->inputSize(), 1);
}

void TestCommands::testUndoOfADeleteWithAnICFileThatIsGoneRestoresWhatItHeldThen()
{
    // A deleted IC's file is rewritten, read by another IC, then gone: each of the two comes back as its snapshot had it
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString file = dir.filePath("sub.panda");
    const auto saveCircuit = [&file](const int inputs) {
        WorkSpace sub;
        for (int i = 0; i < inputs; ++i) {
            sub.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
        }
        return sub.save(file);
    };

    WorkSpace workspace;
    auto *scene = workspace.scene();
    scene->setContextDir(dir.path());
    for (const int inputs : {1, 2}) {
        QCOMPARE(saveCircuit(inputs), WorkSpace::SaveOutcome::Saved);
        scene->icRegistry()->invalidate(file);
        auto *ic = new IC();
        ic->loadFile(file, dir.path());
        QCOMPARE(ic->inputSize(), inputs);
        scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{ic}, scene));
        scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{ic}, scene));
    }
    QVERIFY(QFile::remove(file));

    scene->undoStack()->undo();
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().constFirst()->inputSize(), 2);
    scene->undoStack()->undo();
    scene->undoStack()->undo();
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().constFirst()->inputSize(), 1);
}

void TestCommands::testUndoOfADeleteWithAFileInsideAnICThatIsGoneRestoresTheIC_data()
{
    QTest::addColumn<QStringList>("gone");
    QTest::addColumn<bool>("loadedInScene");

    QTest::newRow("the nested circuit") << QStringList{"mid.panda"} << false;
    QTest::newRow("the circuit two levels down") << QStringList{"leaf.panda"} << false;
    QTest::newRow("a sound two levels down") << QStringList{"custom.wav"} << false;
    QTest::newRow("every file") << QStringList{"custom.wav", "leaf.panda", "mid.panda", "top.panda"} << false;
    QTest::newRow("every file, the IC loaded in the scene")
        << QStringList{"custom.wav", "leaf.panda", "mid.panda", "top.panda"} << true;
}

void TestCommands::testUndoOfADeleteWithAFileInsideAnICThatIsGoneRestoresTheIC()
{
    // An IC is on a file whose circuit holds an IC on another, and so on down: whichever of the files is gone, an undo
    // and a redo build the IC as it was
    QFETCH(QStringList, gone);
    QFETCH(bool, loadedInScene);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString sound = dir.filePath("custom.wav");
    QVERIFY(QFile::copy(AudioOutput::builtInSound, sound));
    QVERIFY(QFile::setPermissions(sound, QFileDevice::ReadOwner | QFileDevice::WriteOwner));
    {
        WorkSpace leaf;
        auto *audioBox = ElementFactory::buildElement(ElementType::AudioBox);
        audioBox->setParam(ParamId::AudioFile, sound);
        leaf.scene()->addItem(audioBox);
        leaf.scene()->addItem(ElementFactory::buildElement(ElementType::Node));
        leaf.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
        QCOMPARE(leaf.save(dir.filePath("leaf.panda")), WorkSpace::SaveOutcome::Saved);
    }
    const auto saveCircuitOn = [&dir](const QString &nested, const QString &fileName) {
        WorkSpace workspace;
        workspace.scene()->setContextDir(dir.path());
        auto *ic = new IC();
        ic->loadFile(nested, dir.path());
        workspace.scene()->addItem(ic);
        workspace.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
        return workspace.save(dir.filePath(fileName));
    };
    QCOMPARE(saveCircuitOn("leaf.panda", "mid.panda"), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(saveCircuitOn("mid.panda", "top.panda"), WorkSpace::SaveOutcome::Saved);

    WorkSpace workspace;
    auto *scene = workspace.scene();
    scene->setContextDir(dir.path());
    auto *ic = new IC();
    if (!loadedInScene) {
        ic->loadFile("top.panda", dir.path());
    }
    scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{ic}, scene));
    if (loadedInScene) {
        ic->loadFile("top.panda", dir.path());
    }

    // The circuits nested in an IC, outermost first, as the number of elements each holds
    const auto nesting = [scene] {
        QList<qsizetype> sizes;
        const Element *circuit = scene->elements().value(0);
        while (circuit) {
            const auto elements = static_cast<const IC *>(circuit)->internalElements();
            sizes.append(elements.size());
            const auto next = std::find_if(elements.cbegin(), elements.cend(), [](const Element *element) {
                return element->elementType() == ElementType::IC;
            });
            circuit = (next != elements.cend()) ? *next : nullptr;
        }
        return sizes;
    };
    const QList<qsizetype> before = nesting();
    QCOMPARE(before.size(), 3);

    scene->receiveCommand(new DeleteItemsCommand(QList<QGraphicsItem *>{ic}, scene));
    for (const QString &fileName : std::as_const(gone)) {
        QVERIFY(QFile::remove(dir.filePath(fileName)));
    }

    for (int round = 0; round < 2; ++round) {
        scene->undoStack()->undo();
        QCOMPARE(scene->undoStack()->index(), 1);
        QCOMPARE(scene->elements().size(), 1);
        QCOMPARE(static_cast<IC *>(scene->elements().constFirst())->file(), dir.filePath("top.panda"));
        QCOMPARE(nesting(), before);
        scene->undoStack()->redo();
        QCOMPARE(scene->elements().size(), 0);
    }

    // A save elsewhere takes every IC file along, those that are gone written from what the IC read, and opens again
    scene->undoStack()->undo();
    QTemporaryDir saved;
    QVERIFY(saved.isValid());
    QCOMPARE(workspace.save(saved.filePath("project.panda")), WorkSpace::SaveOutcome::Saved);
    // So does the sound inside the innermost; one that is gone is kept nowhere, and the opening would report it
    const QString savedSound = saved.filePath("custom.wav");
    QCOMPARE(QFile::exists(savedSound), !gone.contains("custom.wav"));
    if (gone.contains("custom.wav")) {
        QVERIFY(QFile::copy(AudioOutput::builtInSound, savedSound));
    }
    WorkSpace reopened;
    reopened.load(saved.filePath("project.panda"));
    QCOMPARE(reopened.scene()->elements().size(), 1);
    for (const QString &fileName : {QString("leaf.panda"), QString("mid.panda"), QString("top.panda")}) {
        QVERIFY2(QFile::exists(saved.filePath(fileName)), qPrintable(fileName));
    }

    // So does one in place, which puts back the files that are gone
    QCOMPARE(workspace.save(dir.filePath("project.panda")), WorkSpace::SaveOutcome::Saved);
}

void TestCommands::testAStepWithAFileThatIsGoneRestoresWhatItDid_data()
{
    QTest::addColumn<QString>("command");
    QTest::addColumn<bool>("undoing");
    QTest::addColumn<QString>("file");

    const QStringList files{"custom.png", "custom.wav", "sub.panda"};
    for (const QString &file : files) {
        QTest::addRow("redo add, %s", qPrintable(file)) << "add" << false << file;
        QTest::addRow("undo delete, %s", qPrintable(file)) << "delete" << true << file;
        QTest::addRow("undo update, %s", qPrintable(file)) << "update from" << true << file;
        QTest::addRow("redo update, %s", qPrintable(file)) << "update to" << false << file;
        QTest::addRow("undo sub-circuit, %s", qPrintable(file)) << "sub-circuit from" << true << file;
        QTest::addRow("redo sub-circuit, %s", qPrintable(file)) << "sub-circuit to" << false << file;
    }
    QTest::newRow("undo morph, custom.png") << "morph" << true << "custom.png";
    QTest::newRow("undo morph, custom.wav") << "morph" << true << "custom.wav";
    QTest::newRow("undo port size, custom.png") << "port size" << true << "custom.png";
}

void TestCommands::testAStepWithAFileThatIsGoneRestoresWhatItDid()
{
    // The step runs with the file in place, is taken back, and runs again with the file gone: the circuit is the same
    using namespace TestCommandsHelpers;
    QFETCH(QString, command);
    QFETCH(bool, undoing);
    QFETCH(QString, file);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(file);
    const bool picture = file.endsWith(".png");
    const bool sound = file.endsWith(".wav");
    if (picture) {
        QImage image(64, 64, QImage::Format_ARGB32);
        image.fill(Qt::red);
        QVERIFY(image.save(path));
    } else if (sound) {
        QVERIFY(QFile::copy(AudioOutput::builtInSound, path));
        QVERIFY(QFile::setPermissions(path, QFileDevice::ReadOwner | QFileDevice::WriteOwner));
    } else {
        writeSwitchesAndLed(path, 1);
    }

    const auto newElement = [&]() -> Element * {
        if (picture) {
            return ElementFactory::buildElement(ElementType::And);
        }
        return sound ? ElementFactory::buildElement(ElementType::AudioBox) : new IC();
    };
    const auto setFile = [&](Element *element) {
        if (picture) {
            element->setAppearance(false, path);
        } else if (sound) {
            element->setParam(ParamId::AudioFile, path);
        } else {
            static_cast<IC *>(element)->loadFile(path, dir.path());
        }
    };

    WorkSpace workspace;
    auto *scene = workspace.scene();
    scene->setContextDir(dir.path());
    if (command.startsWith("sub-circuit")) {
        const QString circuit = dir.filePath("circuit.panda");
        {
            WorkSpace source;
            source.scene()->setContextDir(dir.path());
            auto *element = newElement();
            source.scene()->addItem(element);
            setFile(element);
            QCOMPARE(source.save(circuit), WorkSpace::SaveOutcome::Saved);
        }
        const QByteArray withFile = ICTestHelpers::readFile(circuit);
        const QByteArray without = ICTestHelpers::minimalPandaBytes();
        auto *ic = new IC();
        scene->receiveCommand(new AddItemsCommand({ic}, scene));
        ICTestHelpers::embedIC(ic, undoing ? withFile : without, "sub", dir.path(), scene->icRegistry());
        workspace.saveChildICBlob(ic->id(), undoing ? without : withFile);
    } else {
        auto *element = newElement();
        // An IC always has a file, before an update and after it
        const bool isIC = !picture && !sound;
        if (isIC || (command != "update to")) {
            setFile(element);
        }
        scene->receiveCommand(new AddItemsCommand({element}, scene));
        if (command == "delete") {
            scene->receiveCommand(new DeleteItemsCommand({element}, scene));
        } else if (command == "morph") {
            scene->receiveCommand(new MorphCommand({element}, picture ? ElementType::Or : ElementType::Buzzer, scene));
        } else if (command == "port size") {
            scene->receiveCommand(new ChangePortSizeCommand({element}, 3, scene, true));
        } else if (command.startsWith("update")) {
            const QByteArray before = snapshotOf(element);
            if (isIC) {
                element->setLabel("changed");
            } else if (command == "update to") {
                setFile(element);
            } else if (picture) {
                element->setAppearance(true, {});
            } else {
                element->setParam(ParamId::AudioFile, QString::fromLatin1(AudioOutput::builtInSound));
            }
            scene->receiveCommand(new UpdateCommand({element}, before, scene));
        }
    }
    if (!undoing) {
        scene->undo();
    }

    // Each element, and each inside an IC, with its ports and the files it names
    const auto circuit = [scene] {
        QStringList elements;
        const auto add = [&elements](const Element *element) {
            elements.append(QStringLiteral("%1 %2 %3 %4 %5")
                                .arg(ElementFactory::typeToText(element->elementType()), element->label())
                                .arg(element->inputSize()).arg(element->outputSize()).arg(element->externalFiles().join(',')));
        };
        auto live = scene->elements();
        std::ranges::sort(live, {}, &Element::id);
        for (const auto *element : std::as_const(live)) {
            add(element);
            if (element->elementType() == ElementType::IC) {
                for (const auto *inner : static_cast<const IC *>(element)->internalElements()) {
                    add(inner);
                }
            }
        }
        return elements;
    };
    const auto step = [&] { undoing ? scene->undo() : scene->redo(); };
    step();
    const QStringList expected = circuit();
    const int index = scene->undoStack()->index();
    // An embedded circuit's sound box becomes an output of the IC, which keeps no element
    if (!sound || !command.startsWith("sub-circuit")) {
        QVERIFY2(expected.join('\n').contains(path), qPrintable(expected.join('\n')));
    }
    undoing ? scene->redo() : scene->undo();
    QVERIFY(circuit() != expected);
    QVERIFY(QFile::remove(path));

    step();
    QCOMPARE(circuit(), expected);
    QCOMPARE(scene->undoStack()->index(), index);
}

void TestCommands::testLoadListKeepsFirstSeenOrder()
{
    // A chain of four gates: the list holds each item given once, the elements in the order given, then their wires,
    // inputs before outputs, then the wires given that reach none of them. The far ends that are not listed are the
    // other ids, one for each wire that reaches one.
    WorkSpace workspace;
    auto *scene = workspace.scene();
    QList<Element *> gates;
    QList<Connection *> wires;
    for (int i = 0; i < 4; ++i) {
        gates.append(ElementFactory::buildElement(ElementType::Not));
        scene->addItem(gates.constLast());
        if (i > 0) {
            wires.append(new Connection());
            wires.constLast()->setStartPort(gates.at(i - 1)->outputPort());
            wires.constLast()->setEndPort(gates.at(i)->inputPort());
            scene->addItem(wires.constLast());
        }
    }

    const QList<QGraphicsItem *> given{wires.at(2), gates.at(1), wires.at(0), gates.at(0), gates.at(1), wires.at(2)};
    const QList<QGraphicsItem *> expected{gates.at(1), gates.at(0), wires.at(0), wires.at(1), wires.at(2)};
    QList<int> ids;
    QList<int> otherIds;
    QCOMPARE(CommandUtils::loadList(given, ids, otherIds), expected);
    QCOMPARE(ids, (QList<int>{gates.at(1)->id(), gates.at(0)->id(), wires.at(0)->id(), wires.at(1)->id(),
                              wires.at(2)->id()}));
    QCOMPARE(otherIds, (QList<int>{gates.at(2)->id(), gates.at(2)->id(), gates.at(3)->id()}));
}

void TestCommands::testLoadListGrowsLinearly()
{
    // loadList() is what every add, delete and paste command runs over its items, deduplicating them and checking each
    // wire's far end against the ids, which must stay linear in the items. Walking thousands of scattered items grows
    // faster than n by itself, from cache misses, so loadList() is timed against a walk of the same items, ports and
    // wires that keeps everything: how that ratio grows from 250 elements to 32,000, 0.7 to 1.05 for a linear
    // loadList() and 8 to 25 for a quadratic one, with up to eight copies of the test running at once. The sizes are far
    // apart so that a loaded runner's noise stays well under the quadratic growth. Ratios of the thread's CPU time
    // (TestUtils::ThreadCpuTimer), each the best of nine runs. The far ends' part, storeOtherIds(), is timed by itself
    // too: a search of the ids is so quick for each one compared that loadList()'s other work would hide its growth.
    struct Times {
        qint64 loadList = 0;
        qint64 storeOtherIds = 0;
        qint64 walk = 0;
    };
    const auto bestTimes = [](const int n) {
        WorkSpace workspace;
        auto *scene = workspace.scene();
        Element *previous = nullptr;
        for (int i = 0; i < n; ++i) {
            auto *notGate = ElementFactory::buildElement(ElementType::Not);
            scene->addItem(notGate);
            if (previous) {
                auto *conn = new Connection();
                conn->setStartPort(previous->outputPort());
                conn->setEndPort(notGate->inputPort());
                scene->addItem(conn);
            }
            previous = notGate;
        }
        const auto items = scene->items();

        constexpr qint64 unset = std::numeric_limits<qint64>::max();
        Times best{unset, unset, unset};
        for (int run = 0; run < 9; ++run) {
            QList<int> ids;
            QList<int> otherIds;
            TestUtils::ThreadCpuTimer timer;
            timer.start();
            const auto listed = CommandUtils::loadList(items, ids, otherIds);
            best.loadList = std::min(best.loadList, timer.elapsed());
            if (listed.size() != (2 * n) - 1) {
                return Times{};
            }

            const auto wires = listed.mid(n);
            timer.start();
            CommandUtils::storeOtherIds(wires, ids, otherIds);
            best.storeOtherIds = std::min(best.storeOtherIds, timer.elapsed());
            if (!otherIds.isEmpty()) {
                return Times{};
            }

            QList<QGraphicsItem *> walked;
            QList<int> walkedIds;
            timer.start();
            for (auto *item : items) {
                if (auto *elm = qgraphicsitem_cast<Element *>(item)) {
                    walked.append(item);
                    walkedIds.append(elm->id());
                    for (auto *port : elm->inputs()) {
                        for (auto *conn : port->connections()) {
                            walked.append(conn);
                        }
                    }
                    for (auto *port : elm->outputs()) {
                        for (auto *conn : port->connections()) {
                            walked.append(conn);
                        }
                    }
                }
            }
            best.walk = std::min(best.walk, timer.elapsed());
            if (walked.isEmpty() || walkedIds.isEmpty()) {
                return Times{};
            }
        }
        return best;
    };

    const Times small = bestTimes(250);
    const Times large = bestTimes(32000);
    QVERIFY2((small.walk > 0) && (large.walk > 0), "loadList() lost or added items");
    const auto growthOf = [&small, &large](const qint64 Times::*part, const QString &name) {
        const double growth = (static_cast<double>(large.*part) / static_cast<double>(large.walk))
                            / (static_cast<double>(std::max<qint64>(small.*part, 1)) / static_cast<double>(small.walk));
        // Reported on every run, so a runner's spread can be read from its logs, a pass's as well as a failure's
        qInfo().noquote() << QString("%1 growth %2: %3 and the walk %4 %7 at 250 elements, %5 and %6 %7 at 32,000")
                                 .arg(name).arg(growth).arg(small.*part).arg(small.walk).arg(large.*part).arg(large.walk)
                                 .arg(TestUtils::ThreadCpuTimer::unit());
        return growth;
    };
    const double loadListGrowth = growthOf(&Times::loadList, "loadList()");
    const double storeOtherIdsGrowth = growthOf(&Times::storeOtherIds, "storeOtherIds()");
    const QString failure("against a walk of the same items, %1 took %2 times as long at 128 times the elements");
    QVERIFY2(loadListGrowth < 4.0, qPrintable(failure.arg("loadList()").arg(loadListGrowth)));
    QVERIFY2(storeOtherIdsGrowth < 4.0, qPrintable(failure.arg("storeOtherIds()").arg(storeOtherIdsGrowth)));
}
