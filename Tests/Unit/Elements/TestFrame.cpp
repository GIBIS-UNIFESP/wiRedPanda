// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestFrame.h"

#include <limits>
#include <memory>

#include <QLineEdit>
#include <QMimeData>
#include <QScopedValueRollback>
#include <QSignalSpy>
#include <QTest>

#include "App/Core/Application.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/Frame.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// A visible workspace with a titled frame of 320x192 at the origin and a gate inside it.
struct FrameCanvas {
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    GraphicsView *view = scene->view();
    Frame *frame = new Frame;
    And *gate = new And;

    FrameCanvas()
    {
        workspace.resize(1000, 800);
        workspace.show();
        workspace.activateWindow();
        frame->setLabel("Sum");
        scene->addItem(frame);
        scene->addItem(gate);
        gate->setPos(128, 64);
        scene->setSceneRect(-300, -300, 1000, 800);
        view->centerOn(200, 100);
    }

    bool ready() { return QTest::qWaitForWindowActive(&workspace); }
    QPoint toView(const QPointF &scenePos) const { return view->mapFromScene(scenePos); }
    QPointF tab() const { return frame->pos() + QPointF(25, -5); }
    void click(const QPointF &p) { QTest::mouseClick(view->viewport(), Qt::LeftButton, {}, toView(p)); }
    void drag(const QPointF &from, const QPointF &to, const Qt::KeyboardModifiers modifiers = {})
    {
        auto *viewport = view->viewport();
        QTest::mousePress(viewport, Qt::LeftButton, modifiers, toView(from));
        QTest::mouseMove(viewport, toView((from + to) / 2));
        QTest::mouseMove(viewport, toView(to));
        QTest::mouseRelease(viewport, Qt::LeftButton, modifiers, toView(to));
    }
    Frame *otherFrame() const
    {
        for (auto *element : scene->elements()) {
            if (auto *other = qobject_cast<Frame *>(element); other && other != frame) {
                return other;
            }
        }
        return nullptr;
    }
    void add(const ElementType type, const QPointF &pos)
    {
        ElementLabel label(ElementFactory::pixmap(type), type, QString());
        scene->addItem(label.mimeData(), pos);
        QCoreApplication::processEvents();
    }
};

/// The items of the frame's scene that are not elements, handles or parts of them.
int backdropCount(const QGraphicsScene &scene)
{
    int count = 0;
    for (const auto *item : scene.items()) {
        count += (item->zValue() == -2.0) && !item->parentItem();
    }
    return count;
}

void load(Frame &frame, const QByteArray &data)
{
    Scene scene;
    QHash<quint64, Port *> portMap;
    QDataStream in(data);
    const auto version = Serialization::readPandaHeader(in);
    auto context = scene.deserializationContext(portMap, version, SerializationPurpose::PortableFile);
    frame.load(in, context);
}

} // namespace

void TestFrame::testDefaultsAndLimits()
{
    Frame frame;
    QCOMPARE(frame.elementType(), ElementType::Frame);
    QCOMPARE(static_cast<int>(ElementType::Frame), 34); // saved in files
    QCOMPARE(frame.inputSize(), 0);
    QCOMPARE(frame.outputSize(), 0);
    QCOMPARE(frame.color(), QString("Blue"));
    QCOMPARE(frame.size(), QSizeF(320, 192));

    frame.setSize({101, 90});
    QCOMPARE(frame.size(), QSizeF(96, 96));
    frame.setSize({1, 1});
    QCOMPARE(frame.size(), QSizeF(64, 48));
    frame.setSize({1e9, 1e9});
    QCOMPARE(frame.size(), QSizeF(20000, 20000));
}

void TestFrame::testTitleTab()
{
    Frame frame;
    const QRectF box = frame.boundingRect();
    const QPointF tab(25, -10);
    QVERIFY(!frame.shape().contains(tab)); // no title, no tab

    frame.setLabel("Sum");
    QVERIFY(frame.shape().contains(tab));
    QVERIFY(frame.isGrip(tab));
    QVERIFY(!frame.shape().contains(QPointF(160, 96)));
    QCOMPARE(frame.boundingRect(), box);

    // A title that doesn't fit is shortened, and the tab stays inside the frame
    frame.setLabel(QString("a long title ").repeated(20));
    QVERIFY(frame.labelSceneBoundingRect().right() < frame.sceneRect().right());
    QVERIFY(frame.boundingRect().contains(frame.shape().boundingRect()));
}

void TestFrame::testDropStartsTypingTheTitle()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.add(ElementType::Frame, QPointF(400, 400));

    auto *added = canvas.otherFrame();
    QVERIFY(added);
    QCOMPARE(added->sceneRect().center(), QPointF(400, 400));
    QVERIFY(canvas.scene->isInlineEditing());

    QTest::keyClicks(canvas.view, "Carry");
    QTest::keyClick(canvas.view, Qt::Key_Return);
    QCoreApplication::processEvents();
    QCOMPARE(added->label(), QString("Carry"));
    QVERIFY(!canvas.scene->isInlineEditing());
}

void TestFrame::testAddedAroundTheSelection()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    auto *other = new And;
    canvas.scene->addItem(other);
    other->setPos(400, 256);

    canvas.gate->setSelected(true);
    canvas.add(ElementType::Frame, QPointF(0, 500));
    auto *alone = canvas.otherFrame();
    QCOMPARE(alone->sceneRect().center(), QPointF(0, 504)); // one element is not a group
    canvas.scene->undoStack()->undo();

    canvas.scene->clearSelection();
    canvas.gate->setSelected(true);
    other->setSelected(true);
    canvas.add(ElementType::Frame, QPointF(0, 500));
    auto *around = canvas.otherFrame();
    QVERIFY(around);
    QVERIFY(around->sceneRect().contains(canvas.gate->sceneBoundingRect()));
    QVERIFY(around->sceneRect().contains(other->sceneBoundingRect()));
    QVERIFY(around->size().width() < 420);
}

void TestFrame::testDragMovesTheContents()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    auto *outside = new And;
    canvas.scene->addItem(outside);
    outside->setPos(400, 64);

    canvas.drag(canvas.tab(), canvas.tab() + QPointF(64, 32));
    QCOMPARE(canvas.frame->pos(), QPointF(64, 32));
    QCOMPARE(canvas.gate->pos(), QPointF(192, 96));
    QCOMPARE(outside->pos(), QPointF(400, 64));
    QVERIFY(!canvas.gate->isSelected());

    // One step back moves everything back
    QCOMPARE(canvas.scene->undoStack()->count(), 1);
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->pos(), QPointF(0, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64));
    canvas.scene->undoStack()->redo();
    QCOMPARE(canvas.gate->pos(), QPointF(192, 96));

    // Now that it is selected, it can be held by its inside too
    QVERIFY(canvas.frame->isSelected());
    canvas.drag(QPointF(100, 180), QPointF(36, 148));
    QCOMPARE(canvas.frame->pos(), QPointF(0, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64));
}

void TestFrame::testDragWithAltMovesOnlyTheFrame()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.drag(canvas.tab(), canvas.tab() + QPointF(64, 32), Qt::AltModifier);
    QCOMPARE(canvas.frame->pos(), QPointF(64, 32));
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64));
}

void TestFrame::testDragMovesNestedFrames()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    auto *inner = new Frame;
    inner->setSize({128, 96});
    canvas.scene->addItem(inner);
    inner->setPos(112, 48); // around the gate
    QVERIFY(inner->zValue() > canvas.frame->zValue());
    QVERIFY(canvas.frame->encloses(inner));
    QVERIFY(!inner->encloses(canvas.frame));

    // Also selected, so that the gate is inside two frames that move
    inner->setSelected(true);
    canvas.frame->setSelected(true);
    canvas.drag(canvas.tab(), canvas.tab() + QPointF(32, 0));
    QCOMPARE(canvas.frame->pos(), QPointF(32, 0));
    QCOMPARE(inner->pos(), QPointF(144, 48));
    QCOMPARE(canvas.gate->pos(), QPointF(160, 64));
}

void TestFrame::testDragLeavesUnselectedElementsOnlyToTheFrame()
{
    // The gate is selected, but dragging the frame deselects it: it still follows as contents
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.gate->setSelected(true);
    canvas.drag(canvas.tab(), canvas.tab() + QPointF(32, 0));
    QCOMPARE(canvas.frame->pos(), QPointF(32, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(160, 64));

    // Both selected: the gate moves once
    canvas.gate->setSelected(true);
    canvas.frame->setSelected(true);
    canvas.drag(canvas.tab(), canvas.tab() + QPointF(32, 0));
    QCOMPARE(canvas.frame->pos(), QPointF(64, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(192, 64));
}

void TestFrame::testHandlesResize()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.click(canvas.tab());
    QVERIFY(canvas.frame->isSelected());

    canvas.drag(QPointF(320, 192), QPointF(400, 256)); // bottom right
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 400, 256));
    QCOMPARE(canvas.scene->undoStack()->count(), 1);

    canvas.drag(QPointF(0, 0), QPointF(-32, -48)); // top left: the other corner stays
    QCOMPARE(canvas.frame->sceneRect(), QRectF(-32, -48, 432, 304));

    canvas.drag(QPointF(-32, 104), QPointF(390, 104)); // left, too far: stops at the smallest size
    QCOMPARE(canvas.frame->sceneRect(), QRectF(336, -48, 64, 304));
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64)); // resizing doesn't move the contents

    canvas.scene->undoStack()->undo();
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 400, 256));
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 320, 192));
    canvas.scene->undoStack()->redo();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 400, 256));

    // A plain click on a handle is not a change
    const int count = canvas.scene->undoStack()->count();
    canvas.click(QPointF(400, 256));
    QCOMPARE(canvas.scene->undoStack()->count(), count);
}

void TestFrame::testCoveredHandleBelongsToTheElementAbove()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.gate->setPos(288, 160); // its center is on the bottom right corner
    canvas.click(canvas.tab());
    canvas.drag(QPointF(320, 192), QPointF(384, 192));
    QCOMPARE(canvas.frame->size(), QSizeF(320, 192));
    QCOMPARE(canvas.gate->pos(), QPointF(352, 160));
    QCOMPARE(canvas.scene->undoStack()->count(), 1); // the move can be undone
}

void TestFrame::testClickInsideSelects()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.click(QPointF(40, 150));
    QVERIFY(canvas.frame->isSelected());

    // Elements inside come first, also while the frame is selected
    canvas.click(canvas.gate->sceneBoundingRect().center());
    QVERIFY(canvas.gate->isSelected());
    QVERIFY(!canvas.frame->isSelected());

    canvas.click(QPointF(40, 400));
    QVERIFY(canvas.scene->selectedItems().isEmpty());

    // The smallest of nested frames
    auto *inner = new Frame;
    inner->setSize({96, 96});
    canvas.scene->addItem(inner);
    inner->setPos(16, 64);
    canvas.click(QPointF(60, 110));
    QVERIFY(inner->isSelected());
    QVERIFY(!canvas.frame->isSelected());
}

void TestFrame::testSelectionBox()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    QSignalSpy spy(canvas.scene, &QGraphicsScene::selectionChanged);

    // Inside the frame: only the gate, and the frame stays where it is
    canvas.drag(QPointF(80, 40), QPointF(250, 160));
    QVERIFY(canvas.gate->isSelected());
    QVERIFY(!canvas.frame->isSelected());
    QCOMPARE(canvas.frame->pos(), QPointF(0, 0));
    QVERIFY(spy.count() > 0);

    // From outside, across an edge
    canvas.drag(QPointF(80, 260), QPointF(250, 40));
    QVERIFY(canvas.gate->isSelected());
    QVERIFY(!canvas.frame->isSelected());

    // Around everything
    canvas.drag(QPointF(-60, -60), QPointF(360, 260));
    QVERIFY(canvas.gate->isSelected());
    QVERIFY(canvas.frame->isSelected());
}

void TestFrame::testWiresInsideCanBeSelected()
{
    // Tests skip building the path of wires, which is needed to click on one
    const QScopedValueRollback rendering(Application::renderingEnabled, true);
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    auto *input = new InputSwitch;
    canvas.scene->addItem(input);
    input->setPos(16, 64);
    CircuitBuilder builder(canvas.scene);
    builder.connect(input, 0, canvas.gate, 0);
    QCOMPARE(canvas.gate->inputPort(0)->connections().size(), 1);
    auto *wire = canvas.gate->inputPort(0)->connections().constFirst();
    const QPointF middle = wire->mapToScene(wire->path().pointAtPercent(0.5));

    canvas.frame->setSelected(true);
    QCOMPARE(canvas.scene->itemAt(middle), static_cast<QGraphicsItem *>(wire));
    canvas.click(middle);
    QVERIFY(wire->isSelected());
    QVERIFY(!canvas.frame->isSelected());

    // The fill is behind the wires, and the tab in front of them
    QVERIFY(canvas.frame->zValue() > wire->zValue());
    QVERIFY(canvas.frame->zValue() < canvas.gate->zValue());
}

void TestFrame::testArrowKeysAndAlignMoveTheContents()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.click(canvas.tab());
    QTest::keyClick(canvas.view, Qt::Key_Right);
    QCOMPARE(canvas.frame->pos(), QPointF(16, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(144, 64));
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64));

    auto *lower = new Frame;
    canvas.scene->addItem(lower);
    lower->setPos(64, 300);
    canvas.scene->clearSelection();
    canvas.frame->setSelected(true);
    lower->setSelected(true);
    canvas.scene->alignRight();
    QCOMPARE(canvas.frame->pos(), QPointF(64, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(192, 64));
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->pos(), QPointF(0, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(128, 64));
}

void TestFrame::testRotateAndFlipWithTheContents()
{
    FrameCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.gate->setPos(16, 16); // near the top left corner
    canvas.frame->setSelected(true);
    canvas.gate->setSelected(true);

    canvas.scene->rotateRight();
    QCOMPARE(canvas.frame->size(), QSizeF(192, 320));
    QVERIFY(canvas.frame->encloses(canvas.gate));
    const QPointF corner = canvas.gate->pos() + QPointF(32, 32) - canvas.frame->pos();
    QVERIFY2(qAbs(corner.x() - 144) <= 8 && qAbs(corner.y() - 48) <= 8, qPrintable(QString("%1 %2").arg(corner.x()).arg(corner.y())));
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 320, 192));
    QCOMPARE(canvas.gate->pos(), QPointF(16, 16));

    canvas.scene->flipHorizontally();
    QCOMPARE(canvas.gate->pos().x() + 64 + 16, canvas.frame->sceneRect().right());
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.frame->pos(), QPointF(0, 0));
    QCOMPARE(canvas.gate->pos(), QPointF(16, 16));

    // Alone, it turns around its own center
    canvas.gate->setSelected(false);
    canvas.scene->rotateRight();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(64, -64, 192, 320));
    canvas.scene->undoStack()->undo();
    canvas.frame->setSelected(true);
    canvas.scene->flipHorizontally();
    QCOMPARE(canvas.frame->sceneRect(), QRectF(0, 0, 320, 192));
}

void TestFrame::testBackdropFollowsTheFrame()
{
    auto scene = std::make_unique<Scene>();
    auto *frame = new Frame;
    scene->addItem(frame);
    QCOMPARE(backdropCount(*scene), 1);

    scene->removeItem(frame);
    QCOMPARE(backdropCount(*scene), 0);
    scene->addItem(frame);
    QCOMPARE(backdropCount(*scene), 1);

    frame->setSelected(true);
    scene->deleteAction();
    QCOMPARE(backdropCount(*scene), 0);
    scene->undoStack()->undo();
    QCOMPARE(backdropCount(*scene), 1);

    // Moved to another scene and back, as the preview of a chip does
    auto *restored = qobject_cast<Frame *>(scene->elements().constFirst());
    QVERIFY(restored);
    {
        QGraphicsScene other;
        other.addItem(restored);
        QCOMPARE(backdropCount(other), 1);
        QCOMPARE(backdropCount(*scene), 0);
        other.removeItem(restored);
    }
    scene->QGraphicsScene::addItem(restored);

    // Whatever the order in which a scene deletes the two, neither is deleted twice
    for (int i = 0; i < 3; ++i) {
        scene->addItem(new Frame);
    }
    scene.reset();
}

void TestFrame::testSaveAndLoad()
{
    Frame frame;
    frame.setLabel("Control unit");
    frame.setColor("Green");
    frame.setSize({480, 160});
    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(out);
    frame.save(out, {.purpose = SerializationPurpose::PortableFile});

    Frame loaded;
    load(loaded, data);
    QCOMPARE(loaded.label(), QString("Control unit"));
    QCOMPARE(loaded.color(), QString("Green"));
    QCOMPARE(loaded.size(), QSizeF(480, 160));
}

void TestFrame::testInvalidPropertiesAreCorrected()
{
    Frame frame;
    const double nan = std::numeric_limits<double>::quiet_NaN();
    frame.loadProperties({{"frameColor", "Plaid"}, {"frameSize", QSizeF(nan, -5)}});
    QCOMPARE(frame.color(), QString("Blue"));
    QCOMPARE(frame.size(), QSizeF(64, 48));
    frame.loadProperties({{"frameSize", "wide"}});
    QCOMPARE(frame.size(), QSizeF(64, 48));
}

void TestFrame::testColorShortcut()
{
    Scene scene;
    auto *frame = new Frame;
    scene.addItem(frame);
    frame->setSelected(true);
    scene.nextSecndPropShortcut();
    QCOMPARE(frame->color(), QString("Green"));
    scene.undoStack()->undo();
    QCOMPARE(frame->color(), QString("Blue"));
}
