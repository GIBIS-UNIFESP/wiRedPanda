// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestArrow.h"

#include <cmath>
#include <limits>

#include <QCheckBox>
#include <QComboBox>
#include <QLineF>
#include <QPainter>
#include <QTest>
#include <QTransform>

#include "App/Core/ThemeManager.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/Arrow.h"
#include "App/Element/GraphicElements/Frame.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/ElementEditor.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// A visible workspace, empty at first.
struct ArrowCanvas {
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    GraphicsView *view = scene->view();

    ArrowCanvas()
    {
        workspace.resize(1000, 800);
        workspace.show();
        workspace.activateWindow();
        scene->setSceneRect(-300, -300, 1000, 800);
        view->centerOn(200, 100);
    }

    bool ready() { return QTest::qWaitForWindowActive(&workspace); }
    QPoint toView(const QPointF &scenePos) const { return view->mapFromScene(scenePos); }
    void drag(const QPointF &from, const QPointF &to)
    {
        auto *viewport = view->viewport();
        QTest::mousePress(viewport, Qt::LeftButton, {}, toView(from));
        QTest::mouseMove(viewport, toView((from + to) / 2));
        QTest::mouseMove(viewport, toView(to));
        QTest::mouseRelease(viewport, Qt::LeftButton, {}, toView(to));
    }
    /// What a double click on the element palette does.
    void addFromPalette(const ElementType type)
    {
        ElementLabel label(ElementFactory::pixmap(type), type, QString());
        scene->addItem(label.mimeData(), QPointF(200, 100));
        QCoreApplication::processEvents();
    }
    Arrow *add(const QPointF &start, const QPointF &end)
    {
        auto *arrow = new Arrow;
        scene->addItem(arrow);
        arrow->setSceneEnds(start, end);
        return arrow;
    }
    Arrow *arrow() const
    {
        for (auto *element : scene->elements()) {
            if (auto *found = qobject_cast<Arrow *>(element)) {
                return found;
            }
        }
        return nullptr;
    }
};

QByteArray savedData(const GraphicElement &element, const SerializationPurpose purpose)
{
    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(out);
    element.save(out, {.purpose = purpose});
    return data;
}

void loadInto(GraphicElement &element, const QByteArray &data)
{
    Scene scene;
    QHash<quint64, Port *> portMap;
    QDataStream in(data);
    const auto version = Serialization::readPandaHeader(in);
    auto context = scene.deserializationContext(portMap, version, SerializationPurpose::PortableFile);
    element.load(in, context);
}

bool samePoint(const QPointF &a, const QPointF &b)
{
    return QLineF(a, b).length() < 1e-6;
}

} // namespace

void TestArrow::testDefaults()
{
    Arrow arrow;
    QCOMPARE(arrow.elementType(), ElementType::Arrow);
    QCOMPARE(static_cast<int>(ElementType::Arrow), 29); // saved in files
    QCOMPARE(arrow.inputSize(), 0);
    QCOMPARE(arrow.outputSize(), 0);
    QCOMPARE(arrow.heads(), Arrow::Heads::End);
    QVERIFY(!arrow.isDashed());
    QCOMPARE(arrow.color(), QString("Default"));

    // Ends too close together, or nowhere, are refused
    const QPointF start = arrow.sceneStart();
    const QPointF end = arrow.sceneEnd();
    arrow.setSceneEnds({0, 0}, {8, 8});
    arrow.setSceneEnds({0, 0}, {std::numeric_limits<double>::infinity(), 0});
    arrow.setSceneEnds({0, 0}, {1e9, 0});
    QCOMPARE(arrow.sceneStart(), start);
    QCOMPARE(arrow.sceneEnd(), end);
}

void TestArrow::testEndsOffTheGrid()
{
    // The element is always on the grid, but its ends don't have to be
    Scene scene;
    auto *arrow = new Arrow;
    scene.addItem(arrow);
    arrow->setSceneEnds({-3, 5.5}, {100, 203});
    QCOMPARE(arrow->sceneStart(), QPointF(-3, 5.5));
    QCOMPARE(arrow->sceneEnd(), QPointF(100, 203));
    QCOMPARE(std::fmod(arrow->pos().x(), 8), 0.0);
    QCOMPARE(std::fmod(arrow->pos().y(), 8), 0.0);
}

void TestArrow::testHeldOnlyNearTheLine()
{
    Arrow arrow;
    arrow.setSceneEnds({0, 0}, {200, 200});
    QVERIFY(arrow.contains(arrow.mapFromScene(QPointF(100, 104))));
    QVERIFY(!arrow.contains(arrow.mapFromScene(QPointF(150, 50))));
    QVERIFY(arrow.boundingRect().contains(arrow.shape().boundingRect()));
}

void TestArrow::testLabelBesideTheLine()
{
    Arrow arrow;
    arrow.setLabel("a long label");
    for (int angle = 0; angle < 360; angle += 15) {
        const QPointF end(200 * std::cos(qDegreesToRadians(angle)), 200 * std::sin(qDegreesToRadians(angle)));
        arrow.setSceneEnds({0, 0}, end);
        const QRectF label = arrow.labelSceneBoundingRect();
        QVERIFY(label.width() > 40);
        QPainterPath line;
        line.lineTo(end);
        QVERIFY2(!line.intersects(label), qPrintable(QString::number(angle)));
        QVERIFY(QLineF(label.center(), end / 2).length() < label.width());
        // Never above, so that it doesn't jump from side to side when both ends are exchanged
        QVERIFY(label.center().y() >= end.y() / 2 - 1e-6);
    }
}

void TestArrow::testDrawnFromTheElementPalette()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.addFromPalette(ElementType::Arrow);
    QVERIFY(canvas.scene->isDrawingArrow());
    QVERIFY(!canvas.arrow());

    canvas.drag({35, 21}, {202, 118});
    QVERIFY(!canvas.scene->isDrawingArrow());
    auto *arrow = canvas.arrow();
    QVERIFY(arrow);
    QCOMPARE(arrow->sceneStart(), QPointF(32, 24));
    QCOMPARE(arrow->sceneEnd(), QPointF(200, 120));
    QVERIFY(arrow->isSelected());
    QVERIFY(arrow->id() > 0);

    // One step to undo, and the next drag is an ordinary one
    QCOMPARE(canvas.scene->undoStack()->count(), 1);
    canvas.scene->undoStack()->undo();
    QVERIFY(!canvas.arrow());
    canvas.scene->undoStack()->redo();
    QCOMPARE(canvas.arrow()->sceneEnd(), QPointF(200, 120));
    canvas.drag({-100, -100}, {-50, -50});
    QCOMPARE(canvas.scene->elements().size(), 1);
}

void TestArrow::testDrawnUpwards()
{
    // Also over an element, which must neither move nor take the click
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    auto *gate = new And;
    canvas.scene->addItem(gate);
    gate->setPos(160, 160);
    canvas.addFromPalette(ElementType::Arrow);
    canvas.drag({192, 192}, {64, 0});
    QCOMPARE(gate->pos(), QPointF(160, 160));
    auto *arrow = canvas.arrow();
    QVERIFY(arrow);
    QCOMPARE(arrow->sceneStart(), QPointF(192, 192));
    QCOMPARE(arrow->sceneEnd(), QPointF(64, 0));
}

void TestArrow::testClickWhileDrawing()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    canvas.addFromPalette(ElementType::Arrow);
    QTest::mouseClick(canvas.view->viewport(), Qt::LeftButton, {}, canvas.toView({64, 64}));
    auto *arrow = canvas.arrow();
    QVERIFY(arrow);
    QCOMPARE(arrow->sceneStart(), QPointF(64, 64));
    QCOMPARE(arrow->sceneEnd(), QPointF(160, 64));
}

void TestArrow::testCancelDrawing()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());

    // Esc, before and during the drag
    canvas.addFromPalette(ElementType::Arrow);
    canvas.scene->cancelOrClearSelection();
    QVERIFY(!canvas.scene->isDrawingArrow());

    canvas.addFromPalette(ElementType::Arrow);
    QTest::mousePress(canvas.view->viewport(), Qt::LeftButton, {}, canvas.toView({0, 0}));
    QTest::mouseMove(canvas.view->viewport(), canvas.toView({100, 100}));
    canvas.scene->cancelOrClearSelection();
    QTest::mouseRelease(canvas.view->viewport(), Qt::LeftButton, {}, canvas.toView({100, 100}));
    QVERIFY(!canvas.arrow());

    // The right button, and adding something else
    canvas.addFromPalette(ElementType::Arrow);
    QTest::mouseClick(canvas.view->viewport(), Qt::RightButton, {}, canvas.toView({0, 0}));
    QVERIFY(!canvas.scene->isDrawingArrow());
    canvas.addFromPalette(ElementType::Arrow);
    canvas.addFromPalette(ElementType::And);
    QVERIFY(!canvas.scene->isDrawingArrow());
    QCOMPARE(canvas.scene->elements().size(), 1);

    // With nothing being drawn, Esc clears the selection
    canvas.scene->elements().constFirst()->setSelected(true);
    canvas.scene->cancelOrClearSelection();
    QVERIFY(canvas.scene->selectedElements().isEmpty());

    // A scene closed in the middle of the drag
    {
        ArrowCanvas closed;
        QVERIFY(closed.ready());
        closed.addFromPalette(ElementType::Arrow);
        QTest::mousePress(closed.view->viewport(), Qt::LeftButton, {}, closed.toView({0, 0}));
    }
}

void TestArrow::testDropPlacesIt()
{
    // Without a canvas to draw on, it is added like any other element, centered on the point
    Scene scene;
    ElementLabel label(ElementFactory::pixmap(ElementType::Arrow), ElementType::Arrow, QString());
    scene.addItem(label.mimeData(), QPointF(200, 96));
    QCOMPARE(scene.elements().size(), 1);
    auto *arrow = qobject_cast<Arrow *>(scene.elements().constFirst());
    QVERIFY(arrow);
    QCOMPARE((arrow->sceneStart() + arrow->sceneEnd()) / 2, QPointF(200, 96));
}

void TestArrow::testDragAnEnd()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    auto *arrow = canvas.add({0, 0}, {100, 60}); // the end is not on the grid
    arrow->setSelected(true);

    canvas.drag({0, 0}, {-61, 122});
    QCOMPARE(arrow->sceneStart(), QPointF(-64, 120));
    QCOMPARE(arrow->sceneEnd(), QPointF(100, 60));
    canvas.drag({100, 60}, {202, -39});
    QCOMPARE(arrow->sceneStart(), QPointF(-64, 120));
    QCOMPARE(arrow->sceneEnd(), QPointF(200, -40));

    QCOMPARE(canvas.scene->undoStack()->count(), 2);
    canvas.scene->undoStack()->undo();
    canvas.scene->undoStack()->undo();
    QCOMPARE(arrow->sceneStart(), QPointF(0, 0));
    QCOMPARE(arrow->sceneEnd(), QPointF(100, 60));

    // It can't be made shorter than the minimum, nor lose an end behind the other
    arrow->setSelected(true);
    canvas.drag({100, 60}, {1, 1});
    QVERIFY(QLineF(arrow->sceneStart(), arrow->sceneEnd()).length() >= Arrow::kMinLength);
}

void TestArrow::testDragMovesIt()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    auto *arrow = canvas.add({0, 0}, {160, 160});
    canvas.drag({80, 80}, {120, 64});
    QCOMPARE(arrow->sceneStart(), QPointF(40, -16));
    QCOMPARE(arrow->sceneEnd(), QPointF(200, 144));
    canvas.scene->undoStack()->undo();
    QCOMPARE(arrow->sceneStart(), QPointF(0, 0));
}

void TestArrow::testRotate()
{
    ArrowCanvas canvas;
    // Lengths that leave the ends between two points of the grid after a quarter turn
    auto *arrow = canvas.add({0, 0}, {104, 48});
    arrow->setSelected(true);

    canvas.scene->rotateRight();
    QVERIFY(samePoint(arrow->sceneStart(), {76, -28}));
    QVERIFY(samePoint(arrow->sceneEnd(), {28, 76}));
    canvas.scene->undoStack()->undo();
    QVERIFY(samePoint(arrow->sceneStart(), {0, 0}));
    QVERIFY(samePoint(arrow->sceneEnd(), {104, 48}));

    for (int i = 0; i < 4; ++i) {
        canvas.scene->rotateRight();
    }
    QVERIFY(samePoint(arrow->sceneStart(), {0, 0}));
    QVERIFY(samePoint(arrow->sceneEnd(), {104, 48}));
}

void TestArrow::testFlip()
{
    ArrowCanvas canvas;
    auto *arrow = canvas.add({0, 0}, {104, 48});
    arrow->setSelected(true);
    canvas.scene->flipHorizontally();
    QCOMPARE(arrow->sceneStart(), QPointF(104, 0));
    QCOMPARE(arrow->sceneEnd(), QPointF(0, 48));
    canvas.scene->undoStack()->undo();
    QCOMPARE(arrow->sceneStart(), QPointF(0, 0));
    canvas.scene->flipVertically();
    QCOMPARE(arrow->sceneStart(), QPointF(0, 48));
    QCOMPARE(arrow->sceneEnd(), QPointF(104, 0));
}

void TestArrow::testRotateWithOtherElements()
{
    // An arrow that points at a gate still does after turning or mirroring both
    ArrowCanvas canvas;
    auto *gate = new And;
    canvas.scene->addItem(gate);
    gate->setPos(160, 96);
    const QPointF center(32, 32);
    auto *arrow = canvas.add(gate->pos() + center - QPointF(128, 64), gate->pos() + center);
    gate->setSelected(true);
    arrow->setSelected(true);

    canvas.scene->rotateRight();
    QVERIFY(samePoint(arrow->sceneEnd(), gate->pos() + center));
    QVERIFY(samePoint(arrow->sceneStart(), gate->pos() + center + QPointF(64, -128)));
    canvas.scene->flipHorizontally();
    QVERIFY(samePoint(arrow->sceneEnd(), gate->pos() + center));
    canvas.scene->undoStack()->undo();
    canvas.scene->undoStack()->undo();
    QCOMPARE(gate->pos(), QPointF(160, 96));
    QVERIFY(samePoint(arrow->sceneEnd(), {192, 128}));
}

void TestArrow::testMovesWithAFrame()
{
    ArrowCanvas canvas;
    QVERIFY(canvas.ready());
    auto *frame = new Frame;
    frame->setLabel("Sum");
    canvas.scene->addItem(frame);
    auto *inside = canvas.add({40, 40}, {200, 120});
    auto *outside = canvas.add({300, 100}, {500, 100});
    canvas.drag({25, -5}, {57, 27});
    QCOMPARE(frame->pos(), QPointF(32, 32));
    QCOMPARE(inside->sceneEnd(), QPointF(232, 152));
    QCOMPARE(outside->sceneEnd(), QPointF(500, 100));
}

void TestArrow::testSaveAndLoad()
{
    Arrow arrow;
    arrow.setSceneEnds({100, 50}, {-20, 300});
    arrow.setHeads(Arrow::Heads::Both);
    arrow.setDashed(true);
    arrow.setColor("Purple");
    arrow.setLabel("carry");

    for (const auto purpose : {SerializationPurpose::PortableFile, SerializationPurpose::InMemorySnapshot}) {
        Arrow loaded;
        loadInto(loaded, savedData(arrow, purpose));
        QCOMPARE(loaded.sceneStart(), QPointF(100, 50));
        QCOMPARE(loaded.sceneEnd(), QPointF(-20, 300));
        QCOMPARE(loaded.heads(), Arrow::Heads::Both);
        QVERIFY(loaded.isDashed());
        QCOMPARE(loaded.color(), QString("Purple"));
        QCOMPARE(loaded.label(), QString("carry"));
    }
}

void TestArrow::testOldLines_data()
{
    QTest::addColumn<double>("angle");
    QTest::addColumn<bool>("flippedX");
    QTest::addColumn<bool>("flippedY");
    QTest::newRow("as added") << 0.0 << false << false;
    QTest::newRow("quarter turn") << 90.0 << false << false;
    QTest::newRow("diagonal") << 45.0 << false << false;
    QTest::newRow("diagonal and mirrored") << 30.0 << true << false;
    QTest::newRow("both") << 210.0 << true << true;
}

void TestArrow::testOldLines()
{
    QFETCH(double, angle);
    QFETCH(bool, flippedX);
    QFETCH(bool, flippedY);

    // An element that turns with its graphic shows where the old line, one of those, was drawn
    And reference;
    reference.setPos(80, 40);
    reference.setRotation(angle);
    reference.setFlippedX(flippedX);
    reference.setFlippedY(flippedY);

    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(out);
    out << QMap<QString, QVariant>{{"pos", QPointF(80, 40)}, {"rotation", angle}, {"flippedX", flippedX}, {"flippedY", flippedY}, {"label", "old"}};
    out << QList<QMap<QString, QVariant>>() << QList<QMap<QString, QVariant>>() << QList<QMap<QString, QVariant>>();

    Arrow arrow;
    loadInto(arrow, data);
    QCOMPARE(arrow.pos(), QPointF(80, 40));
    QVERIFY(samePoint(arrow.sceneStart(), reference.mapToScene(QPointF(6.4, 32))));
    QVERIFY(samePoint(arrow.sceneEnd(), reference.mapToScene(QPointF(57.6, 32))));
    QCOMPARE(arrow.heads(), Arrow::Heads::None);
    QVERIFY(!arrow.isDashed());
    QCOMPARE(arrow.color(), QString("Default"));
    QCOMPARE(arrow.label(), QString("old"));

    // Saved again, it isn't turned twice
    Arrow again;
    loadInto(again, savedData(arrow, SerializationPurpose::PortableFile));
    QVERIFY(samePoint(again.sceneStart(), arrow.sceneStart()));
    QVERIFY(samePoint(again.sceneEnd(), arrow.sceneEnd()));
}

void TestArrow::testOldLinesFromBeforeProperties()
{
    // Files from before version 4.1 have no property map: it is called with an empty one
    Arrow arrow;
    arrow.setPos(16, 16);
    arrow.setRotation(90);
    arrow.loadProperties({});
    QVERIFY(samePoint(arrow.sceneStart(), {48, 22.4}));
    QVERIFY(samePoint(arrow.sceneEnd(), {48, 73.6}));
    QCOMPARE(arrow.rotation(), 0.0);
}

void TestArrow::testInvalidPropertiesAreCorrected()
{
    Arrow arrow;
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (const auto &end : {QVariant(QPointF(nan, 0)), QVariant(QPointF(1e30, 0)), QVariant(QPointF(0, 32)), QVariant("far")}) {
        arrow.loadProperties({{"arrowStart", QPointF(0, 32)}, {"arrowEnd", end}, {"arrowHeads", "Three"}, {"arrowColor", "Plaid"}});
        const double length = QLineF(arrow.sceneStart(), arrow.sceneEnd()).length();
        QVERIFY(length >= Arrow::kMinLength && length < 1000);
        QCOMPARE(arrow.heads(), Arrow::Heads::None);
        QCOMPARE(arrow.color(), QString("Default"));
    }
}

void TestArrow::testShortcuts()
{
    Scene scene;
    auto *arrow = new Arrow;
    scene.addItem(arrow);
    arrow->setSelected(true);
    scene.nextMainPropShortcut();
    QCOMPARE(arrow->heads(), Arrow::Heads::Both);
    scene.prevMainPropShortcut();
    scene.prevMainPropShortcut();
    QCOMPARE(arrow->heads(), Arrow::Heads::None);
    scene.undoStack()->undo();
    QCOMPARE(arrow->heads(), Arrow::Heads::End);
    scene.nextSecndPropShortcut();
    QCOMPARE(arrow->color(), QString("Gray"));
}

void TestArrow::testPropertyPanel()
{
    ArrowCanvas canvas;
    auto *first = canvas.add({0, 0}, {100, 0});
    auto *second = canvas.add({0, 100}, {100, 100});
    second->setHeads(Arrow::Heads::None);
    second->setDashed(true);

    ElementEditor editor;
    editor.setScene(canvas.scene);
    auto *heads = editor.findChild<QComboBox *>("comboBoxArrowHeads");
    auto *dashed = editor.findChild<QCheckBox *>("checkBoxArrowDashed");
    auto *color = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY(heads && dashed && color);

    first->setSelected(true);
    QCOMPARE(heads->currentData().toString(), QString("End"));
    QCOMPARE(dashed->checkState(), Qt::Unchecked);
    heads->setCurrentIndex(1);
    QCOMPARE(first->heads(), Arrow::Heads::Both);
    canvas.scene->undoStack()->undo();
    QCOMPARE(first->heads(), Arrow::Heads::End);
    QCOMPARE(heads->currentData().toString(), QString("End"));

    // Changing one property of several arrows leaves the others as they are
    second->setSelected(true);
    QVERIFY(!heads->currentData().isValid());
    QCOMPARE(dashed->checkState(), Qt::PartiallyChecked);
    color->setCurrentIndex(color->findData("Green"));
    QCOMPARE(first->color(), QString("Green"));
    QCOMPARE(second->color(), QString("Green"));
    QCOMPARE(first->heads(), Arrow::Heads::End);
    QCOMPARE(second->heads(), Arrow::Heads::None);
    QVERIFY(!first->isDashed());
    QVERIFY(second->isDashed());

    dashed->click();
    QVERIFY(first->isDashed() && second->isDashed());
    editor.setScene(nullptr);
}

void TestArrow::testPaint()
{
    // Returns how far from the line, at each distance from the start, something is drawn
    const auto widthAt = [](Arrow &arrow, const int x) {
        QImage image(200, 40, QImage::Format_ARGB32);
        image.fill(Qt::white);
        QPainter painter(&image);
        painter.translate(arrow.mapFromScene(QPointF(-20, -20)) * -1);
        arrow.paint(&painter, nullptr, nullptr);
        painter.end();
        int count = 0;
        for (int y = 0; y < image.height(); ++y) {
            count += (qGray(image.pixel(x + 20, y)) < 200);
        }
        return count;
    };

    Arrow arrow;
    arrow.setSceneEnds({0, 0}, {160, 0});
    const int thickness = widthAt(arrow, 80);
    QVERIFY(thickness > 0);
    QVERIFY(widthAt(arrow, 148) > 2 * thickness); // the head
    QCOMPARE(widthAt(arrow, 12), thickness);
    QCOMPARE(widthAt(arrow, 163), 0);

    arrow.setHeads(Arrow::Heads::Both);
    QVERIFY(widthAt(arrow, 12) > 2 * thickness);
    arrow.setHeads(Arrow::Heads::None);
    QCOMPARE(widthAt(arrow, 148), thickness);
    QCOMPARE(widthAt(arrow, 158), thickness);

    arrow.setDashed(true);
    int gaps = 0;
    for (int x = 20; x < 140; ++x) {
        gaps += (widthAt(arrow, x) == 0);
    }
    QVERIFY(gaps > 20);
}
