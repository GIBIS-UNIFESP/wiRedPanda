// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestGraphicsView.h"

#include <algorithm>

#include <QApplication>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QPainter>
#include <QScrollBar>
#include <QSignalSpy>
#include <QWheelEvent>

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"

namespace {

void addSwitchAndLed(Scene *scene, const QPointF switchPos, const QPointF ledPos)
{
    auto *inputSwitch = new InputSwitch();
    inputSwitch->setPos(switchPos);
    scene->addItem(inputSwitch);
    auto *led = new Led();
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

} // namespace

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

void TestGraphicsView::testZoomToFit()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    view->resize(800, 600);

    // A circuit spread across a wide area — larger than the viewport at any zoom-in level.
    auto *inputSwitch = new InputSwitch();
    inputSwitch->setPos(0, 0);
    scene->addItem(inputSwitch);
    auto *led = new Led();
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

    auto *inputSwitch = new InputSwitch();
    inputSwitch->setPos(0, 0);
    scene->addItem(inputSwitch);
    auto *led = new Led();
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

void TestGraphicsView::testFitFillsTheView_data()
{
    QTest::addColumn<QPointF>("ledPos");
    QTest::addColumn<bool>("opening");
    QTest::addColumn<bool>("fills"); // or stays at 1:1, as a small circuit that has just been opened

    for (const bool opening : {true, false}) {
        const char *how = opening ? "opened" : "button";
        QTest::addRow("%s: a little too wide", how) << QPointF(760, 50) << opening << true;
        QTest::addRow("%s: a little too high", how) << QPointF(50, 560) << opening << true;
        QTest::addRow("%s: very wide", how) << QPointF(4000, 500) << opening << true;
        QTest::addRow("%s: very high", how) << QPointF(500, 3000) << opening << true;
        QTest::addRow("%s: small", how) << QPointF(300, 200) << opening << !opening;
    }
}

void TestGraphicsView::testFitFillsTheView()
{
    QFETCH(QPointF, ledPos);
    QFETCH(bool, opening);
    QFETCH(bool, fills);
    WorkSpace workspace;
    workspace.resize(800, 600);
    workspace.show();
    addSwitchAndLed(workspace.scene(), {0, 0}, ledPos);
    auto *view = workspace.view();

    // The first time brings up the scrollbars. The second time, they are already there.
    double first = 0;
    for (int i = 0; i < 2; ++i) {
        opening ? view->showWholeCircuit() : view->zoomToFit();
        QVERIFY(circuitIsCentred(workspace));
        const QRect circuit = view->mapFromScene(workspace.scene()->circuitBoundingRect()).boundingRect();
        const QSize free = view->viewport()->size() - circuit.size();
        const int gap = (std::min)(free.width(), free.height()); // of both sides
        const QString found = QString("%1 pixels free at %2").arg(gap).arg(view->transform().m11());
        QVERIFY2(fills ? (qAbs(gap - 32) <= 3) : (gap > 100), qPrintable(found));
        QCOMPARE(qFuzzyCompare(view->transform().m11(), 1.0), !fills);
        if (i == 0) {
            first = view->transform().m11();
        }
        QCOMPARE(view->transform().m11(), first);
    }
}

void TestGraphicsView::testZoomGoesFromAFitToTheNextStep()
{
    WorkSpace workspace;
    workspace.resize(800, 600);
    workspace.show();
    addSwitchAndLed(workspace.scene(), {0, 0}, {760, 50});
    auto *view = workspace.view();

    view->zoomToFit();
    const double fitted = view->transform().m11();
    QVERIFY2(fitted > 0.8 && fitted < 1.0, qPrintable(QString::number(fitted)));

    view->zoomIn();
    QCOMPARE(view->transform().m11(), 1.0);
    view->zoomIn();
    QCOMPARE(view->transform().m11(), 1.25);

    view->zoomToFit();
    QCOMPARE(view->transform().m11(), fitted);
    view->zoomOut();
    QCOMPARE(view->transform().m11(), 0.8);
    view->zoomOut();
    QCOMPARE(view->transform().m11(), 0.64);

    // Every step is the same on the way in and on the way out, and none is left out
    QList<double> steps;
    while (view->canZoomOut()) {
        view->zoomOut();
    }
    for (steps << view->transform().m11(); view->canZoomIn(); steps << view->transform().m11()) {
        view->zoomIn();
    }
    QCOMPARE(steps.size(), 17); // 9 below 1:1 and 7 above
    QVERIFY(steps.contains(1.0));
    for (auto step = steps.crbegin() + 1; step != steps.crend(); ++step) {
        view->zoomOut();
        QCOMPARE(view->transform().m11(), *step);
    }

    // The zoom ends where the buttons do
    view->zoomOut();
    QCOMPARE(view->transform().m11(), steps.constFirst());
    view->resetZoom();
    QCOMPARE(view->transform().m11(), 1.0);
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

void TestGraphicsView::testWholeCircuitStaysInTheViewWhenResized()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    for (const QPointF pos : {QPointF(0, 0), QPointF(700, 600)}) {
        auto *element = new Led();
        element->setPos(pos);
        scene->addItem(element);
    }
    workspace.resize(500, 400);
    workspace.show();
    view->showWholeCircuit();
    QCoreApplication::processEvents();
    const double small = view->transform().m11();
    QVERIFY(small < 1.0);

    // As a window that opens maximized: the circuit gets larger, and is in the middle
    const QPointF centre = scene->circuitBoundingRect().center();
    workspace.resize(1200, 1000);
    QCoreApplication::processEvents();
    QCOMPARE(view->transform().m11(), 1.0);
    const QPoint offset = view->mapFromScene(centre) - view->viewport()->rect().center();
    QVERIFY2(offset.manhattanLength() <= 2, qPrintable(QString("%1,%2").arg(offset.x()).arg(offset.y())));

    workspace.resize(500, 400);
    QCoreApplication::processEvents();
    QCOMPARE(view->transform().m11(), small);
    QVERIFY(view->viewport()->rect().contains(view->mapFromScene(scene->circuitBoundingRect()).boundingRect()));
}

void TestGraphicsView::testResizeKeepsWhatTheUserZoomedOrScrolledTo()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    for (const QPointF pos : {QPointF(0, 0), QPointF(700, 600)}) {
        auto *element = new Led();
        element->setPos(pos);
        scene->addItem(element);
    }
    workspace.resize(500, 400);
    workspace.show();
    view->showWholeCircuit();
    QCoreApplication::processEvents();

    view->zoomIn();
    const double zoomed = view->transform().m11();
    workspace.resize(1200, 1000);
    QCoreApplication::processEvents();
    QCOMPARE(view->transform().m11(), zoomed);

    workspace.resize(500, 400);
    QCoreApplication::processEvents();
    view->showWholeCircuit();
    const double whole = view->transform().m11();
    view->horizontalScrollBar()->setValue(view->horizontalScrollBar()->value() + 40);
    workspace.resize(1200, 1000);
    QCoreApplication::processEvents();
    QCOMPARE(view->transform().m11(), whole);
}

void TestGraphicsView::testViewShowsChangesAfterTheSceneIsRendered_data()
{
    QTest::addColumn<bool>("scrolledAway");

    QTest::newRow("a part that is scrolled out of the view") << true;
    QTest::newRow("a part that the view didn't paint again yet") << false;
}

void TestGraphicsView::testViewShowsChangesAfterTheSceneIsRendered()
{
    QFETCH(bool, scrolledAway);
    WorkSpace workspace;
    workspace.setMinimapVisible(false); // It would render the scene too
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    auto *inputSwitch = new InputSwitch();
    scene->addItem(inputSwitch);
    auto *led = new Led();
    led->setPos(3000, 2000);
    scene->addItem(led);
    workspace.resize(500, 400);
    workspace.show();
    view->centerOn(inputSwitch);
    QCoreApplication::processEvents();
    const auto picture = [view] {
        QCoreApplication::processEvents();
        return view->viewport()->grab().toImage();
    };
    const QImage off = picture();

    if (scrolledAway) {
        view->centerOn(led);
        QCoreApplication::processEvents();
    }
    inputSwitch->setOn(true);
    if (scrolledAway) {
        QCoreApplication::processEvents();
    }

    // What the minimap does after each edit
    QImage rendered(300, 200, QImage::Format_ARGB32_Premultiplied);
    QPainter painter(&rendered);
    scene->render(&painter);
    painter.end();

    view->centerOn(inputSwitch);
    const QImage shown = picture();
    inputSwitch->update();
    const QImage expected = picture();
    QVERIFY(expected != off);
    QVERIFY2(shown == expected, "the view shows the old state");
}

void TestGraphicsView::testRenderedSceneLooksLikeTheView()
{
    WorkSpace workspace;
    workspace.setMinimapVisible(false);
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    auto *inputSwitch = new InputSwitch();
    inputSwitch->setOn(true);
    inputSwitch->setRotation(90);
    scene->addItem(inputSwitch);
    auto *led = new Led();
    led->setPos(160, 80);
    scene->addItem(led);
    auto *hidden = new Led();
    hidden->setPos(80, 160);
    hidden->setVisible(false);
    scene->addItem(hidden);
    led->setSelected(true);
    workspace.resize(500, 400);
    workspace.show();
    QCoreApplication::processEvents();

    const QImage shown = view->viewport()->grab().toImage().convertToFormat(QImage::Format_RGB32);
    QImage rendered(shown.size(), QImage::Format_RGB32);
    rendered.fill(Qt::white);
    QPainter painter(&rendered);
    painter.setRenderHints(view->renderHints());
    scene->render(&painter, QRectF(rendered.rect()), QRectF(view->mapToScene(QPoint(0, 0)), QSizeF(shown.size())));
    painter.end();

    int different = 0;
    for (int y = 0; y < shown.height(); ++y) {
        for (int x = 0; x < shown.width(); ++x) {
            const QRgb a = shown.pixel(x, y), b = rendered.pixel(x, y);
            if (qAbs(qRed(a) - qRed(b)) + qAbs(qGreen(a) - qGreen(b)) + qAbs(qBlue(a) - qBlue(b)) > 90) {
                ++different;
            }
        }
    }
    QCOMPARE(different, 0);
}

void TestGraphicsView::testViewStaysInPlaceWhenTheSceneGrows_data()
{
    QTest::addColumn<Qt::LayoutDirection>("direction");

    QTest::newRow("left to right") << Qt::LeftToRight;
    QTest::newRow("right to left") << Qt::RightToLeft;
}

void TestGraphicsView::testViewStaysInPlaceWhenTheSceneGrows()
{
    QFETCH(Qt::LayoutDirection, direction);
    WorkSpace workspace;
    workspace.setLayoutDirection(direction);
    auto *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    scene->addItem(new Led());
    workspace.resize(500, 400);
    workspace.show();
    view->showWholeCircuit();
    QCoreApplication::processEvents();
    const QPointF before = view->mapToScene(QPoint(0, 0));

    for (const QPointF pos : {QPointF(3000, 0), QPointF(-2000, 0)}) {
        auto *element = new Led();
        element->setPos(pos);
        scene->addItem(element);
        scene->resizeScene();
        QCOMPARE(view->mapToScene(QPoint(0, 0)), before);
    }
}
