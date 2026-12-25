// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestElementOutline.h"

#include <algorithm>
#include <functional>
#include <initializer_list>

#include <QApplication>
#include <QGraphicsProxyWidget>
#include <QGraphicsSceneMouseEvent>
#include <QPainterPath>
#include <QResizeEvent>
#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/WirelessNode.h"
#include "App/Scene/ClipboardManager.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"

namespace TestElementOutlineDetail {

/// A node to put on a scene.
struct Placed {
    WirelessMode mode;
    QPointF pos;
};

/// Puts \a nodes on \a scene, all of them selected.
QList<Element *> placeSelected(Scene *scene, const std::initializer_list<Placed> nodes)
{
    QList<Element *> added;
    for (const Placed &placed : nodes) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        WirelessNode::setMode(*node, placed.mode);
        scene->addItem(node);
        node->setPos(placed.pos);
        node->setSelected(true);
        added.append(node);
    }
    return added;
}

/// A small square, in the scene, on the part of \a node's indicator that is above its outline.
QRectF onIndicator(const Element *node)
{
    QRectF above = node->body().decoration;
    above.setBottom(node->outlineRect().top());
    QRectF square(0, 0, 2, 2);
    square.moveCenter(node->mapToScene(above.center()));
    return square;
}

/// A row for each mode that draws an indicator.
void addWirelessModes()
{
    QTest::addColumn<WirelessMode>("mode");
    QTest::newRow("transmitter") << WirelessMode::Tx;
    QTest::newRow("receiver") << WirelessMode::Rx;
}

/// What an alignment lines up.
using Line = std::function<qreal(const QRectF &outline)>;

} // namespace TestElementOutlineDetail

Q_DECLARE_METATYPE(TestElementOutlineDetail::Line)
Q_DECLARE_METATYPE(std::function<void(Scene *)>)

void TestElementOutline::testOnlyTheBoundsHoldTheIndicator_data()
{
    TestElementOutlineDetail::addWirelessModes();
}

void TestElementOutline::testOnlyTheBoundsHoldTheIndicator()
{
    QFETCH(WirelessMode, mode);
    const Element wired{ElementType::Node};
    QVERIFY(wired.body().decoration.isNull());
    QCOMPARE(wired.boundingRect(), wired.outlineRect());

    Element wireless{ElementType::Node};
    WirelessNode::setMode(wireless, mode);
    const QRectF indicator = wireless.body().decoration;
    QVERIFY(indicator.isValid());
    QCOMPARE(wireless.outlineRect(), wired.outlineRect());
    QCOMPARE(wireless.outlineRect() | indicator, wireless.boundingRect());
    QVERIFY(wireless.boundingRect() != wireless.outlineRect());
}

void TestElementOutline::testThePointerAndTheRubberBandPassOverTheIndicator_data()
{
    TestElementOutlineDetail::addWirelessModes();
}

void TestElementOutline::testThePointerAndTheRubberBandPassOverTheIndicator()
{
    using namespace TestElementOutlineDetail;
    QFETCH(WirelessMode, mode);
    WorkSpace workspace;
    auto *node = placeSelected(workspace.scene(), {{mode, {160, 160}}}).constFirst();
    // Scene has an items() of its own; this is the one the pointer goes by
    QGraphicsScene *scene = workspace.scene();
    const auto selectedBy = [&](const QRectF &band) {
        QPainterPath area;
        area.addRect(band);
        scene->setSelectionArea(area);
        return node->isSelected();
    };

    const QRectF indicator = onIndicator(node);
    QVERIFY(node->sceneBoundingRect().contains(indicator));
    QVERIFY(!scene->items(indicator.center()).contains(node));
    QVERIFY(!selectedBy(indicator));

    QRectF inside(0, 0, 2, 2);
    inside.moveCenter(node->sceneOutlineRect().center());
    QVERIFY(scene->items(inside.center()).contains(node));
    QVERIFY(selectedBy(inside));
}

void TestElementOutline::testAligningLinesUpTheOutlines_data()
{
    // The indicator goes 6 above a node, and 12 to the right of a transmitter or to the left of a receiver. Lined up by
    // the bounds, the wireless node of each row would land on another line of the grid of 8 that moves snap to
    using namespace TestElementOutlineDetail;
    QTest::addColumn<std::function<void(Scene *)>>("align");
    QTest::addColumn<Line>("line");
    QTest::addColumn<WirelessMode>("mode");
    QTest::addColumn<QPointF>("wired");
    QTest::addColumn<QPointF>("wireless");

    const auto row = [](const char *name, void (Scene::*align)(), const Line &line, const WirelessMode mode,
                        const QPointF &wired, const QPointF &wireless) {
        QTest::newRow(name) << std::function<void(Scene *)>(std::mem_fn(align)) << line << mode << wired << wireless;
    };
    row("left", &Scene::alignLeft, [](const QRectF &r) { return r.left(); }, WirelessMode::Rx, {160, 0}, {40, 80});
    row("right", &Scene::alignRight, [](const QRectF &r) { return r.right(); }, WirelessMode::Tx, {160, 0}, {40, 80});
    row("top", &Scene::alignTop, [](const QRectF &r) { return r.top(); }, WirelessMode::Tx, {0, 160}, {80, 40});
    row("middle across", &Scene::alignHorizontalCenter, [](const QRectF &r) { return r.center().x(); },
        WirelessMode::Tx, {0, 0}, {8, 80});
    row("middle down", &Scene::alignVerticalCenter, [](const QRectF &r) { return r.center().y(); },
        WirelessMode::Tx, {0, 0}, {80, 8});
}

void TestElementOutline::testAligningLinesUpTheOutlines()
{
    using namespace TestElementOutlineDetail;
    QFETCH(std::function<void(Scene *)>, align);
    QFETCH(Line, line);
    QFETCH(WirelessMode, mode);
    QFETCH(QPointF, wired);
    QFETCH(QPointF, wireless);
    WorkSpace workspace;
    const auto nodes = placeSelected(workspace.scene(), {{WirelessMode::None, wired}, {mode, wireless}});

    align(workspace.scene());
    QCOMPARE(line(nodes.at(0)->sceneOutlineRect()), line(nodes.at(1)->sceneOutlineRect()));
}

void TestElementOutline::testDistributingSpacesTheOutlines_data()
{
    QTest::addColumn<bool>("across");
    QTest::newRow("across") << true;
    QTest::newRow("down") << false;
}

void TestElementOutline::testDistributingSpacesTheOutlines()
{
    // The outer two stay, 160 apart, and the middle one's place between them is on the grid
    using namespace TestElementOutlineDetail;
    QFETCH(bool, across);
    const auto at = [across](const qreal along) { return across ? QPointF(along, 0) : QPointF(0, along); };
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto nodes = placeSelected(scene, {{WirelessMode::None, at(0)}, {WirelessMode::Tx, at(40)},
                                             {WirelessMode::None, at(160)}});

    across ? scene->distributeHorizontally() : scene->distributeVertically();
    QCOMPARE(nodes.at(0)->pos(), at(0));
    QCOMPARE(nodes.at(1)->pos(), at(80));
    QCOMPARE(nodes.at(2)->pos(), at(160));
}

void TestElementOutline::testADragsPictureFramesTheOutline()
{
    using namespace TestElementOutlineDetail;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto *node = placeSelected(scene, {{WirelessMode::Tx, {80, 80}}}).constFirst();

    const DragPreview::Picture picture = scene->clipboardManager()->selectionDragPicture(node->pos());
    const QRectF frame(picture.topLeft, picture.pixmap.deviceIndependentSize());
    QCOMPARE(frame, node->sceneOutlineRect().marginsAdded({8, 8, 8, 8}));
}

void TestElementOutline::testTheLabelEditorOpensAtTheOutline()
{
    // The node has no label to open the editor over
    using namespace TestElementOutlineDetail;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto *node = placeSelected(scene, {{WirelessMode::Tx, {80, 80}}}).constFirst();
    QGraphicsSceneMouseEvent event(QEvent::GraphicsSceneMouseDoubleClick);
    event.setButton(Qt::LeftButton);
    event.setButtons(Qt::LeftButton);
    event.setScenePos(node->sceneOutlineRect().center());
    QApplication::sendEvent(scene, &event);

    const auto items = scene->items();
    const auto editor = std::find_if(items.cbegin(), items.cend(), [](const QGraphicsItem *item) {
        return item->type() == QGraphicsProxyWidget::Type;
    });
    QVERIFY(editor != items.cend());
    QCOMPARE((*editor)->pos(), node->sceneOutlineRect().topLeft());
}

void TestElementOutline::testZoomToFitCentresTheOutline()
{
    // A view with nothing around its viewport, of an even size, whose middle is then a point of the scene
    using namespace TestElementOutlineDetail;
    WorkSpace workspace;
    auto *view = workspace.view();
    view->setFrameStyle(QFrame::NoFrame);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->resize(640, 480);
    QResizeEvent resized({640, 480}, {});
    QApplication::sendEvent(view, &resized);
    const auto *node = placeSelected(workspace.scene(), {{WirelessMode::Tx, {80, 80}}}).constFirst();

    view->zoomToFit();
    const QPointF off = view->mapToScene(320, 240) - node->sceneOutlineRect().center();
    QVERIFY2(off.manhattanLength() < 1, qPrintable(QString("%1, %2").arg(off.x()).arg(off.y())));
}
