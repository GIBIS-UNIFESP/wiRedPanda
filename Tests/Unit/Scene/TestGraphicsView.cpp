// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestGraphicsView.h"

#include <utility>

#include <QApplication>
#include <QCursor>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QLineEdit>
#include <QLineF>
#include <QList>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QScrollBar>
#include <QSignalSpy>
#include <QWheelEvent>

#include "App/Element/ElementFactory.h"
#include "App/Scene/Commands.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

namespace {

void addSwitchAndLed(Scene *scene, const QPointF switchPos, const QPointF ledPos)
{
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    inputSwitch->setPos(switchPos);
    scene->addItem(inputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setPos(ledPos);
    scene->addItem(led);
}

/// Whether the whole circuit is in view, and in the middle of it.
bool circuitIsCentred(WorkSpace &workspace)
{
    const auto *view = workspace.view();
    const QRect circuit = view->mapFromScene(workspace.scene()->circuitBoundingRect()).boundingRect();
    const QRect viewport = view->viewport()->rect();
    return viewport.contains(circuit) && (circuit.center() - viewport.center()).manhattanLength() <= 6;
}

/**
 * \brief Gives \a view an 800x600 viewport on every platform.
 * \details Each platform's style draws its own frame and scroll bars, which would take their widths from the viewport.
 * With neither, the viewport is 800x600 everywhere; the hidden scroll bars still hold the scroll position and its
 * clamp. A hidden widget defers its resize event to show(), and the view lays out its viewport and its scroll ranges
 * on that event, so it is sent.
 */
void layOutView(GraphicsView *view)
{
    view->setFrameShape(QFrame::NoFrame);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->resize(800, 600);
    QResizeEvent resize(view->size(), QSize());
    QCoreApplication::sendEvent(view, &resize);
}

/// The zoom, the scroll bars' positions, the scene point at the viewport's centre, and whether each zoom direction is
/// open.
QString viewLine(const GraphicsView *view, const QString &label)
{
    const QPointF centre = view->mapToScene(view->viewport()->rect().center());
    return QString("%1 m11=%2 scroll=%3,%4 centre=%5 canIn=%6 canOut=%7")
        .arg(label, TestUtils::snapshotNumber(view->transform().m11()), QString::number(view->horizontalScrollBar()->value()),
             QString::number(view->verticalScrollBar()->value()), TestUtils::snapshotPoint(centre),
             QString::number(view->canZoomIn()), QString::number(view->canZoomOut()));
}

/// Sends \a view a wheel notch over the viewport at \a cursor, \a delta 120 to zoom in or -120 to zoom out.
void sendWheel(GraphicsView *view, const QPoint cursor, const int delta)
{
    QWheelEvent wheel(QPointF(cursor), view->viewport()->mapToGlobal(cursor), QPoint(0, 0), QPoint(0, delta), Qt::NoButton,
                      Qt::NoModifier, Qt::NoScrollPhase, false);
    QApplication::sendEvent(view->viewport(), &wheel);
}

/// How far, in pixels, \a view shows the scene point \a pinned from the viewport point \a cursor. The scroll bars move
/// in whole pixels, so a point kept under the cursor is off by up to a pixel in each direction.
qreal pixelsOff(const GraphicsView *view, const QPointF pinned, const QPoint cursor)
{
    return QLineF(view->viewportTransform().map(pinned), QPointF(cursor)).length();
}

/// A wheel notch at \a cursor and its row: the view after it, and the scene point under the cursor before and after.
QStringList wheelRows(GraphicsView *view, const QString &label, const QPoint cursor, const int delta)
{
    const QPointF before = view->mapToScene(cursor);
    sendWheel(view, cursor, delta);
    return {viewLine(view, label + " at " + QString::number(cursor.x()) + ',' + QString::number(cursor.y())),
            "  cursor scene before " + TestUtils::snapshotPoint(before) + " after "
                + TestUtils::snapshotPoint(view->mapToScene(cursor))};
}

} // namespace

void TestGraphicsView::testViewBehavioursMatchGolden()
{
    // Three elements spread wider than an 800x600 view, so zooming, fitting and scrolling all have work to do.
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    const QList<std::pair<ElementType, QPointF>> placements{
        {ElementType::InputSwitch, QPointF(40, 40)},
        {ElementType::And, QPointF(900, 300)},
        {ElementType::Led, QPointF(-400, 700)},
    };
    for (const auto &[type, position] : placements) {
        auto *element = ElementFactory::buildElement(type);
        element->setPos(position);
        scene->addItem(element);
    }
    layOutView(view);
    QCOMPARE(view->viewport()->size(), QSize(800, 600));

    QStringList lines{viewLine(view, "initial")};
    for (int step = 1; (step <= 50) && view->canZoomIn(); ++step) {
        view->zoomIn();
        lines << viewLine(view, "in " + QString::number(step));
    }
    for (int step = 1; (step <= 50) && view->canZoomOut(); ++step) {
        view->zoomOut();
        lines << viewLine(view, "out " + QString::number(step));
    }

    view->zoomToFit();
    lines << viewLine(view, "fit");
    for (const QPointF centre : {QPointF(0, 0), QPointF(300, 200), QPointF(-350, 650)}) {
        view->centerOn(centre);
        lines << viewLine(view, "centerOn " + TestUtils::snapshotPoint(centre));
    }
    for (const QRectF target : {QRectF(500, 400, 50, 50), QRectF(-420, -60, 30, 30)}) {
        view->ensureVisible(target);
        lines << viewLine(view, "ensureVisible " + TestUtils::snapshotPoint(target.topLeft()));
    }

    // A wheel notch keeps the scene point under the cursor under it, as each row's before and after show.
    view->resetZoom();
    lines << viewLine(view, "reset");
    lines << wheelRows(view, "wheel in", QPoint(120, 90), 120);
    lines << wheelRows(view, "wheel out", QPoint(120, 90), -120);
    lines << wheelRows(view, "wheel in", QPoint(780, 580), 120);
    lines << wheelRows(view, "wheel out", QPoint(400, 300), -120);

    const QString mismatch = TestUtils::compareWithGolden(QString(QUOTE(CURRENTDIR)) + "/Integration/GraphicsView/behaviours.txt",
                                                          lines.join('\n') + '\n');
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void TestGraphicsView::testZoomMinimumLimit()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    for (int i = 0; i < 50; ++i)
        view->zoomOut();
    QVERIFY(!view->canZoomOut());
}

void TestGraphicsView::testZoomMaximumLimit()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    for (int i = 0; i < 50; ++i)
        view->zoomIn();
    QVERIFY(!view->canZoomIn());
}

void TestGraphicsView::testResetZoom()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    view->zoomIn();
    view->zoomIn();
    view->zoomIn();
    QVERIFY(view->canZoomOut());

    view->resetZoom();
    // After reset, should be able to zoom both in and out
    QVERIFY(view->canZoomIn());
    QVERIFY(view->canZoomOut());
}

void TestGraphicsView::testViewGrownPastTheSceneKeepsItsCentre()
{
    // The scene rect is the visible area with its margin. Grown past it, the view must still show only what the rect
    // covers, or the view cannot pan to the part outside it; and the scene point at its centre must stay put.
    WorkSpace workspace;
    auto *view = workspace.view();
    layOutView(view);
    workspace.scene()->resizeScene();
    // The centre is the point Qt's centerOn places at width / 2.0, the convention the view itself centres by
    const auto centreOf = [view] {
        const QSizeF size = view->viewport()->size();
        return view->viewportTransform().inverted().map(QPointF(size.width() / 2.0, size.height() / 2.0));
    };
    const QPointF centreBefore = centreOf();

    // A hidden view defers its own resize and its viewport's to show(); both are sent, as a shown view would send them,
    // the viewport's with the size it had before, as Qt gives it
    const QSize oldViewport = view->viewport()->size();
    view->resize(1600, 1200);
    QResizeEvent resize(view->size(), QSize());
    QCoreApplication::sendEvent(view, &resize);
    QResizeEvent viewportResize(view->viewport()->size(), oldViewport);
    QCoreApplication::sendEvent(view->viewport(), &viewportResize);

    // Qt zeroes the scroll ranges of a rect smaller than the viewport, which is what leaves the view unable to pan
    QVERIFY(view->horizontalScrollBar()->maximum() > view->horizontalScrollBar()->minimum());
    QVERIFY(view->verticalScrollBar()->maximum() > view->verticalScrollBar()->minimum());
    const QRectF visible = view->mapToScene(view->viewport()->rect()).boundingRect();
    QVERIFY2(view->scene()->sceneRect().contains(visible),
             "the grown view shows a part of the scene outside the scene rect");
    QCOMPARE(centreOf(), centreBefore);
}

void TestGraphicsView::testZoomToFitCentresTheTarget_data()
{
    QTest::addColumn<QPointF>("position");
    QTest::newRow("a target inside the view") << QPointF(1880, 100);
    QTest::newRow("a target at the scene's top-left edge") << QPointF(-340, -255);
}

void TestGraphicsView::testZoomToFitCentresTheTarget()
{
    QFETCH(QPointF, position);
    WorkSpace workspace;
    auto *view = workspace.view();
    layOutView(view);
    workspace.scene()->resizeScene();
    // A circuit element, as a selection holds: the scene rect bounds the circuit, so a loose item outside it could never
    // be centred on
    auto *element = ElementFactory::buildElement(ElementType::Node);
    element->setPos(position);
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{element}, workspace.scene()));
    workspace.scene()->resizeScene();
    element->setSelected(true);

    view->zoomToFit();

    // The fitted view is centred on the target, also at the scene's edge, where the scene grows to make room, and never
    // shows a part of the scene beyond the scene rect
    const QPointF target = element->sceneBoundingRect().center();
    const QRectF visible = view->mapToScene(view->viewport()->rect()).boundingRect();
    QVERIFY2(workspace.scene()->sceneRect().contains(visible),
             "the fitted view shows a part of the scene outside the scene rect");
    const QPointF centre = visible.center();
    QVERIFY2(qAbs(centre.x() - target.x()) <= 1.0 && qAbs(centre.y() - target.y()) <= 1.0,
             qPrintable(QStringLiteral("the fitted view is centred on %1,%2, not the target's %3,%4")
                            .arg(centre.x()).arg(centre.y()).arg(target.x()).arg(target.y())));
}

void TestGraphicsView::testZoomToFit()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    view->resize(800, 600);

    // A circuit spread across a wide area — larger than the viewport at any zoom-in level.
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    inputSwitch->setPos(0, 0);
    scene->addItem(inputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setPos(3000, 2000);
    scene->addItem(led);

    // Zoom in first so the spread-out circuit no longer fits; fitting must zoom back out.
    view->zoomIn();
    view->zoomIn();
    view->zoomIn();

    view->zoomToFit();

    // The whole circuit maps within the viewport after fitting.
    const QRect itemsInView = view->mapFromScene(scene->itemsBoundingRect()).boundingRect();
    const QRect viewport = view->viewport()->rect();
    QVERIFY(itemsInView.width() <= viewport.width());
    QVERIFY(itemsInView.height() <= viewport.height());
    // Fitting a circuit far larger than the viewport must zoom out below 1:1.
    QVERIFY(view->transform().m11() < 1.0);
}

void TestGraphicsView::testFastMode()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    // Fast mode disables the expensive rendering hints to keep the frame rate up.
    view->setFastMode(true);
    QVERIFY(!view->renderHints().testFlag(QPainter::Antialiasing));
    QVERIFY(!view->renderHints().testFlag(QPainter::TextAntialiasing));
    QVERIFY(!view->renderHints().testFlag(QPainter::SmoothPixmapTransform));

    view->setFastMode(false);
    QVERIFY(view->renderHints().testFlag(QPainter::Antialiasing));
    QVERIFY(view->renderHints().testFlag(QPainter::TextAntialiasing));
    QVERIFY(view->renderHints().testFlag(QPainter::SmoothPixmapTransform));
}

void TestGraphicsView::testDragModeToggle()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    view->setDragMode(QGraphicsView::ScrollHandDrag);
    QCOMPARE(view->dragMode(), QGraphicsView::ScrollHandDrag);
    view->setDragMode(QGraphicsView::NoDrag);
    QCOMPARE(view->dragMode(), QGraphicsView::NoDrag);
}

void TestGraphicsView::testAccessibleNameSet()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    QVERIFY(!view->accessibleName().isEmpty());
    QVERIFY(!view->whatsThis().isEmpty());
}

void TestGraphicsView::testMiddleButtonPanPressAndRelease()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    QTest::mousePress(view->viewport(), Qt::MiddleButton, Qt::NoModifier, QPoint(100, 100));
    QCOMPARE(view->viewport()->cursor().shape(), Qt::ClosedHandCursor);

    QTest::mouseRelease(view->viewport(), Qt::MiddleButton, Qt::NoModifier, QPoint(100, 100));
    QVERIFY(view->viewport()->cursor().shape() != Qt::ClosedHandCursor);
}

void TestGraphicsView::testAutoRepeatKeyPressForwardsWithoutEnteringPanMode()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    QKeyEvent repeat(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier, QString(), /*autorep*/ true);
    QApplication::sendEvent(view, &repeat);

    // Auto-repeat must be ignored by the pan-mode logic entirely (early return before the
    // Key_Space check), so the cursor must not switch to the pan cursor.
    QVERIFY(view->viewport()->cursor().shape() != Qt::ClosedHandCursor);
}

void TestGraphicsView::testAutoRepeatKeyReleaseDoesNotExitPanMode()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();

    QKeyEvent press(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier, QString(), /*autorep*/ false);
    QApplication::sendEvent(view, &press);
    QCOMPARE(view->viewport()->cursor().shape(), Qt::ClosedHandCursor);

    QKeyEvent autoRepeatRelease(QEvent::KeyRelease, Qt::Key_Space, Qt::NoModifier, QString(), /*autorep*/ true);
    QApplication::sendEvent(view, &autoRepeatRelease);
    QCOMPARE(view->viewport()->cursor().shape(), Qt::ClosedHandCursor);

    QKeyEvent realRelease(QEvent::KeyRelease, Qt::Key_Space, Qt::NoModifier, QString(), /*autorep*/ false);
    QApplication::sendEvent(view, &realRelease);
    QVERIFY(view->viewport()->cursor().shape() != Qt::ClosedHandCursor);
}

void TestGraphicsView::testWheelEventZoomsOut()
{
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    view->resize(800, 600);

    const double scaleBefore = view->transform().m11();

    const QPoint center = view->viewport()->rect().center();
    QWheelEvent wheel(QPointF(center), view->viewport()->mapToGlobal(center),
                       QPoint(0, 0), QPoint(0, -120),
                       Qt::NoButton, Qt::NoModifier,
                       Qt::NoScrollPhase, false);
    QApplication::sendEvent(view->viewport(), &wheel);

    QVERIFY(view->transform().m11() < scaleBefore);
}

void TestGraphicsView::testWheelKeepsCursorPoint()
{
    // With room to scroll, a wheel zoom in either direction leaves the scene point under the cursor under it, both
    // with the pointer away, where a button's zoom pivots on the viewport's centre, and with it over the view, where
    // it pivots on the pointer.
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(-1e5, -1e5, 2e5, 2e5));
    layOutView(view);
    const QPoint cursor(120, 90);

    for (const bool pointerOver : {false, true}) {
        view->setAttribute(Qt::WA_UnderMouse, pointerOver);
        if (pointerOver) {
            const QPoint global = view->viewport()->mapToGlobal(cursor);
            QCursor::setPos(global);
            QMouseEvent move(QEvent::MouseMove, QPointF(cursor), QPointF(global), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
            QApplication::sendEvent(view->viewport(), &move);
            // The pivot is the platform's cursor (offscreen, as CTest runs this class, the process's own): say which of
            // the two conditions the zoom reads failed, if one does
            QVERIFY2(QCursor::pos() == global, qPrintable(QString("the system's cursor is at %1,%2, not at %3,%4")
                                                              .arg(QCursor::pos().x()).arg(QCursor::pos().y())
                                                              .arg(global.x()).arg(global.y())));
            QVERIFY2(view->underMouse(), "the view no longer counts the pointer as over it");
        }

        // A button's zoom keeps its pivot too
        const QPoint pivot = pointerOver ? cursor : view->viewport()->rect().center();
        view->resetZoom();
        view->centerOn(QPointF(0, 0));
        const QPointF atPivot = view->mapToScene(pivot);
        view->zoomIn();
        QVERIFY2(pixelsOff(view, atPivot, pivot) < 2.0,
                 qPrintable(QString("pointer over %1: the button's zoom moved its pivot by %2 px")
                                .arg(pointerOver).arg(pixelsOff(view, atPivot, pivot))));

        for (const int delta : {120, -120}) {
            view->resetZoom();
            view->centerOn(QPointF(0, 0));
            const QPointF before = view->mapToScene(cursor);
            sendWheel(view, cursor, delta);
            QVERIFY2(pixelsOff(view, before, cursor) < 2.0,
                     qPrintable(QString("pointer over %1, delta %2: the point under the cursor moved by %3 px")
                                    .arg(pointerOver).arg(delta).arg(pixelsOff(view, before, cursor))));
        }
    }
}

void TestGraphicsView::testWheelNearSceneEdgeKeepsViewInsideSceneRect()
{
    // A scene rect tight around the circuit lets the view scroll only so far: from each corner of the viewport, a
    // wheel zoom in either direction leaves the visible area inside the scene rect.
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(-400, -200, 1200, 1000));
    layOutView(view);

    for (const QPoint &cursor : {QPoint(20, 20), QPoint(780, 20), QPoint(20, 580), QPoint(780, 580)}) {
        for (const int delta : {120, -120}) {
            // resetZoom() and each zoom resize the scene rect (WorkSpace's zoom handler), so the rect is read after them
            view->resetZoom();
            const QRectF sceneRect = workspace.scene()->sceneRect();
            view->centerOn(sceneRect.center());
            sendWheel(view, cursor, delta);

            // Two scene units of slack: a scroll bar moves in whole pixels.
            const QRectF visible = view->mapToScene(view->viewport()->rect()).boundingRect();
            QVERIFY2(sceneRect.adjusted(-2, -2, 2, 2).contains(visible),
                     qPrintable(QString("cursor %1,%2 delta %3: the visible area %4,%5 %6x%7 leaves the scene rect")
                                    .arg(cursor.x()).arg(cursor.y()).arg(delta)
                                    .arg(visible.x()).arg(visible.y()).arg(visible.width()).arg(visible.height())));
        }
    }
}

void TestGraphicsView::testWheelZoomKeepsThePointUnderTheCursorInEachLayoutDirection()
{
    // The scene point under the cursor stays under it after a wheel zoom, in a left-to-right layout and in a right-to-left
    // one, whose horizontal scroll bar runs the other way; the left-to-right case is the control
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(-5000, -5000, 10000, 10000));
    layOutView(view);
    const QPoint cursor(120, 90);

    for (const Qt::LayoutDirection direction : {Qt::LeftToRight, Qt::RightToLeft}) {
        view->setLayoutDirection(direction);
        view->resetZoom();
        view->centerOn(QPointF(0, 0));
        const QPointF pinned = view->mapToScene(cursor);
        sendWheel(view, cursor, 120);
        QVERIFY2(pixelsOff(view, pinned, cursor) < 2.0,
                 qPrintable(QString("layout %1: the point under the cursor moved by %2 px")
                                .arg(direction == Qt::RightToLeft ? "right to left" : "left to right")
                                .arg(pixelsOff(view, pinned, cursor))));
    }
}

void TestGraphicsView::testZoomKeepsItsPivotPastTheSceneRect_data()
{
    QTest::addColumn<bool>("wheel");
    QTest::addColumn<Qt::LayoutDirection>("direction");
    QTest::newRow("wheel, left to right") << true << Qt::LeftToRight;
    QTest::newRow("button, left to right") << false << Qt::LeftToRight;
    QTest::newRow("wheel, right to left") << true << Qt::RightToLeft;
    QTest::newRow("button, right to left") << false << Qt::RightToLeft;
}

void TestGraphicsView::testZoomKeepsItsPivotPastTheSceneRect()
{
    // A scene rect tight around the circuit, as a loaded file leaves it: zooming out shows more than it holds, and
    // each step, from each corner of the viewport, by wheel and by button with the pointer over the view, in either
    // layout direction, leaves the scene point under the cursor under it, as far out as the zoom goes and back in
    QFETCH(bool, wheel);
    QFETCH(Qt::LayoutDirection, direction);
    for (const QPoint &cursor : {QPoint(20, 20), QPoint(780, 20), QPoint(20, 580), QPoint(780, 580)}) {
        WorkSpace workspace;
        workspace.setLayoutDirection(direction);
        GraphicsView *view = workspace.view();
        const QRectF sceneRect(-400, -200, 1200, 1000);
        workspace.scene()->setSceneRect(sceneRect);
        layOutView(view);
        view->centerOn(sceneRect.center());
        if (!wheel) {
            view->setAttribute(Qt::WA_UnderMouse, true);
            QCursor::setPos(view->viewport()->mapToGlobal(cursor));
            QVERIFY2(QCursor::pos() == view->viewport()->mapToGlobal(cursor), "the platform did not place the cursor");
        }

        const auto pixelsMovedByStep = [&](const int delta) {
            const QPointF before = view->mapToScene(cursor);
            if (wheel) {
                sendWheel(view, cursor, delta);
            } else {
                (delta > 0) ? view->zoomIn() : view->zoomOut();
            }
            return pixelsOff(view, before, cursor);
        };
        const auto message = [&](const qreal moved) {
            return QString("cursor %1,%2: the zoom to %3 moved the point under it by %4 px")
                .arg(cursor.x()).arg(cursor.y()).arg(view->transform().m11()).arg(moved);
        };
        while (view->canZoomOut()) {
            const qreal moved = pixelsMovedByStep(-120);
            QVERIFY2(moved < 2.0, qPrintable(message(moved)));
        }
        while (view->canZoomIn()) {
            const qreal moved = pixelsMovedByStep(120);
            QVERIFY2(moved < 2.0, qPrintable(message(moved)));
        }
    }
}

void TestGraphicsView::testResizedSceneScrollsTowardsAPointPastIntRange()
{
    // A file may hold an element at any finite position. The view centres a scene rect around one alone; once the rect
    // also holds the origin, the view scrolls to it, and int's range ends the scroll bars far short of it
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(1e12, 1e12, 100, 100));
    layOutView(view);
    workspace.scene()->setSceneRect(QRectF(1e12, 1e12, 100, 100));
    QVERIFY2(view->mapToScene(QPoint(0, 0)).x() > 9e11, "the view shows the far rect");

    workspace.scene()->growSceneOver(QRectF(0, 0, 100, 100));
    for (const QScrollBar *bar : {view->horizontalScrollBar(), view->verticalScrollBar()}) {
        QVERIFY(bar->minimum() < bar->maximum());
        QCOMPARE(bar->value(), bar->maximum());
    }
}

void TestGraphicsView::testZoomAtTheEndOfTheScrollRangeStaysThere()
{
    // Zooming in on the last point the scroll bars reach would scroll past int's range: the view stays at that end, as
    // near the point as the bars go at the new scale
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(0, 0, 1e12, 1e12));
    layOutView(view);
    const QList<QScrollBar *> bars{view->horizontalScrollBar(), view->verticalScrollBar()};
    for (QScrollBar *bar : bars) {
        bar->setValue(bar->maximum());
        QVERIFY(bar->value() > 2'000'000'000);
    }

    view->zoomIn();
    const QPointF corner = view->mapToScene(QPoint(0, 0));
    QVERIFY2((corner.x() > 1.7e9) && (corner.y() > 1.7e9), qPrintable(QString("%1,%2").arg(corner.x()).arg(corner.y())));
}

void TestGraphicsView::testPanAtTheEndsOfTheScrollRangeStaysThere()
{
    // A drag that would pan past int's range stops at the scroll bars' end, and does not jump to the other one
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    workspace.scene()->setSceneRect(QRectF(-1e12, -1e12, 2e12, 2e12));
    layOutView(view);
    const QList<QScrollBar *> bars{view->horizontalScrollBar(), view->verticalScrollBar()};
    const auto drag = [view](const QPoint &from, const QPoint &to) {
        const auto send = [view](const QEvent::Type type, const QPoint &pos, const Qt::MouseButton button, const Qt::MouseButtons held) {
            QMouseEvent event(type, pos, view->viewport()->mapToGlobal(pos), button, held, Qt::NoModifier);
            QCoreApplication::sendEvent(view->viewport(), &event);
        };
        send(QEvent::MouseButtonPress, from, Qt::MiddleButton, Qt::MiddleButton);
        send(QEvent::MouseMove, to, Qt::NoButton, Qt::MiddleButton);
        send(QEvent::MouseButtonRelease, to, Qt::MiddleButton, Qt::NoButton);
    };

    for (QScrollBar *bar : bars) {
        QVERIFY(bar->maximum() > 2'000'000'000);
        QVERIFY(bar->minimum() < -2'000'000'000);
        bar->setValue(bar->maximum());
    }
    drag(QPoint(400, 300), QPoint(-4000, -4000));
    for (const QScrollBar *bar : bars) {
        QCOMPARE(bar->value(), bar->maximum());
    }

    for (QScrollBar *bar : bars) {
        bar->setValue(bar->minimum());
    }
    drag(QPoint(400, 300), QPoint(4000, 4000));
    for (const QScrollBar *bar : bars) {
        QCOMPARE(bar->value(), bar->minimum());
    }
}

void TestGraphicsView::testSpaceInAFocusedSceneWidgetIsTextNotPan()
{
    // A label being edited is a widget in the scene that takes the keyboard: its space is text, and the view does not
    // go into pan mode (the closed-hand cursor) for it
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    layOutView(view);
    auto *lineEdit = new QLineEdit;
    auto *editor = workspace.scene()->addWidget(lineEdit);
    editor->setFocus();
    QVERIFY2(workspace.scene()->focusItem() == editor, "the editor takes the keyboard");

    QKeyEvent press(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier, QStringLiteral(" "));
    QApplication::sendEvent(view, &press);
    QVERIFY2(view->viewport()->cursor().shape() != Qt::ClosedHandCursor, "a space in the editor does not start a pan");
    QCOMPARE(lineEdit->text(), QString(" "));
}

void TestGraphicsView::testZoomToFitIgnoresARubberBandOutsideTheCircuit()
{
    // Fitting after a rubber band dragged far from the circuit, then an edit, gives the zoom fitting gives without
    // the band: its item stays in the scene, hidden, with its last rectangle, and is not circuit
    const auto fittedZoom = [](bool dragBand) {
        WorkSpace workspace;
        auto *scene = workspace.scene();
        GraphicsView *view = workspace.view();
        view->resize(800, 600);
        scene->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
        if (dragBand) {
            TestUtils::ScenePointer pointer(scene);
            pointer.drag(QPointF(3000, 3000), QPointF(3200, 3200));
        }
        auto *led = ElementFactory::buildElement(ElementType::Led);
        led->setPos(64, 0);
        scene->addItem(led);
        scene->setPropertyUpdateRequired();
        view->zoomToFit();
        return view->transform().m11();
    };

    QCOMPARE(fittedZoom(true), fittedZoom(false));
}

void TestGraphicsView::testZoomToFitOfACircuitWiderThanADoubleHolds()
{
    // Two elements a file may hold, further apart than a double reaches: no scale fits them, so the view takes its
    // smallest
    WorkSpace workspace;
    GraphicsView *view = workspace.view();
    layOutView(view);
    for (const qreal x : {-1.5e308, 1.5e308}) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        node->setPos(x, 0);
        workspace.scene()->addItem(node);
    }

    view->zoomToFit();
    QVERIFY2(!view->canZoomOut(), qPrintable(QString::number(view->transform().m11())));
    QVERIFY(view->canZoomIn());
}

void TestGraphicsView::testZoomToFitWithNoSceneIsNoOp()
{
    GraphicsView view;
    QVERIFY(!view.scene());

    QSignalSpy zoomSpy(&view, &GraphicsView::zoomChanged);
    view.zoomToFit();

    QCOMPARE(zoomSpy.count(), 0);
    QCOMPARE(view.transform().m11(), 1.0);
}

void TestGraphicsView::testZoomToFitFitsSelectionOnly()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    view->resize(800, 600);

    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    inputSwitch->setPos(0, 0);
    scene->addItem(inputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setPos(3000, 2000);
    scene->addItem(led);

    inputSwitch->setSelected(true);

    view->zoomToFit();

    // Fitting a single small selected element (ignoring the far-away Led) must zoom IN,
    // unlike fitting the whole spread-out circuit (see testZoomToFit).
    QVERIFY(view->transform().m11() > 1.0);

    const QRect switchInView = view->mapFromScene(inputSwitch->sceneBoundingRect()).boundingRect();
    QVERIFY(view->viewport()->rect().contains(switchInView));
}

void TestGraphicsView::testZoomToFitWithPlainSceneUsesItemsBoundingRect()
{
    GraphicsView view;
    view.resize(400, 300);
    QGraphicsScene plainScene;
    plainScene.addRect(0, 0, 50, 50);
    view.setScene(&plainScene);

    QSignalSpy zoomSpy(&view, &GraphicsView::zoomChanged);
    view.zoomToFit();

    // Reached the non-Scene fallback branch and completed the fit (a 50x50 rect fitted into a
    // 400x300 viewport zooms in well past 1:1).
    QCOMPARE(zoomSpy.count(), 1);
    QVERIFY(view.transform().m11() > 1.0);
}

void TestGraphicsView::testZoomToFitWithEmptySceneIsNoOp()
{
    // A real Scene always carries SceneInteraction's rubber-band selection item, so its
    // items-bounding-rect is never truly empty -- only a genuinely bare QGraphicsScene can
    // reach the invalid-target guard.
    GraphicsView view;
    view.resize(400, 300);
    QGraphicsScene emptyScene;
    view.setScene(&emptyScene);

    QSignalSpy zoomSpy(&view, &GraphicsView::zoomChanged);
    view.zoomToFit();

    QCOMPARE(zoomSpy.count(), 0);
    QCOMPARE(view.transform().m11(), 1.0);
}

void TestGraphicsView::testZoomToFitIgnoresTheOrigin()
{
    WorkSpace workspace;
    workspace.resize(800, 600);
    workspace.show();
    addSwitchAndLed(workspace.scene(), {20000, 20000}, {20200, 20100});

    workspace.view()->zoomToFit();

    // Regression: the hidden selection rectangle at (0, 0) counted as part of the circuit, so
    // one far from there was shown tiny, in a corner.
    QVERIFY(workspace.view()->transform().m11() > 1.0);
    QVERIFY(circuitIsCentred(workspace));
}

void TestGraphicsView::testShowWholeCircuitZoomsOutAndCentres()
{
    WorkSpace workspace;
    workspace.resize(800, 600);
    workspace.show();
    addSwitchAndLed(workspace.scene(), {-500, 300}, {2500, 2300});

    workspace.view()->showWholeCircuit();
    QVERIFY(workspace.view()->transform().m11() < 1.0);
    QVERIFY(circuitIsCentred(workspace));

    // The first click tightens the scene rect, which must not move the view
    workspace.scene()->resizeScene();
    QVERIFY(circuitIsCentred(workspace));
}

void TestGraphicsView::testShowWholeCircuitNeverEnlarges()
{
    WorkSpace workspace;
    workspace.resize(800, 600);
    workspace.show();
    addSwitchAndLed(workspace.scene(), {3000, 3000}, {3100, 3000});

    workspace.view()->showWholeCircuit();
    QCOMPARE(workspace.view()->transform().m11(), 1.0);
    QVERIFY(circuitIsCentred(workspace));
}

void TestGraphicsView::testShowWholeCircuitWaitsUntilShown()
{
    // Files from the command line or the last session load before the window is shown, when the
    // view doesn't have its real size yet.
    WorkSpace workspace;
    addSwitchAndLed(workspace.scene(), {0, 0}, {3000, 2000});
    QSignalSpy zoomSpy(workspace.view(), &GraphicsView::zoomChanged);

    workspace.view()->showWholeCircuit();
    QCOMPARE(zoomSpy.count(), 0);

    workspace.resize(1000, 700);
    workspace.show();
    QVERIFY(TestUtils::waitFor([&] { return zoomSpy.count() > 0; }));
    QCOMPARE(zoomSpy.count(), 1);
    QVERIFY(circuitIsCentred(workspace));

    // Only the first time: coming back to the tab keeps the user's zoom
    workspace.view()->zoomIn();
    const QTransform zoomed = workspace.view()->transform();
    workspace.hide();
    workspace.show();
    QCoreApplication::processEvents();
    QCOMPARE(workspace.view()->transform(), zoomed);
}

void TestGraphicsView::testShowWholeCircuitWithNoSceneIsNoOp()
{
    GraphicsView view;
    QSignalSpy zoomSpy(&view, &GraphicsView::zoomChanged);
    view.show();
    view.showWholeCircuit();
    QCOMPARE(zoomSpy.count(), 0);
}
