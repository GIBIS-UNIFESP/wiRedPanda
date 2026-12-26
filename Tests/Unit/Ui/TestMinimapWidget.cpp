// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Ui/TestMinimapWidget.h"

#include <QGraphicsRectItem>
#include <QImage>
#include <QSignalSpy>
#include <QtMath>

#include "App/Core/ThemeManager.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/MinimapWidget.h"
#include "Tests/Common/TestUtils.h"

void TestMinimapWidget::testComputeTransformWideSourceFillsWidget()
{
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 400, 100));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);

    // The minimap source is sceneRect ∪ itemsBoundingRect ∪ the visible viewport. Pin it with a
    // wide scene rect large enough to dominate the item and the (small, scale-1) viewport, so the
    // expansion branch under test (source wider than the widget → grow height) is deterministic.
    workspace.scene()->setSceneRect(QRectF(0, 0, 8000, 2000));

    MinimapWidget minimap(workspace.scene(), workspace.view());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));

    // Pre-expansion union, derived the same way computeTransform() builds it.
    QRectF unionSrc = workspace.scene()->sceneRect().united(workspace.scene()->itemsBoundingRect());
    unionSrc = unionSrc.united(workspace.view()->mapToScene(workspace.view()->viewport()->rect()).boundingRect());

    // The source is expanded to the widget's aspect ratio so the scene fills the whole widget:
    // no letterbox offsets, used size equals the widget size, and the source still contains the
    // original (un-expanded) union.
    QVERIFY(qFuzzyIsNull(dx));
    QVERIFY(qFuzzyIsNull(dy));
    QVERIFY(qAbs(usedW - 220.0) < 1e-6);
    QVERIFY(qAbs(usedH - 160.0) < 1e-6);
    QVERIFY(qAbs(src.width() / src.height() - 220.0 / 160.0) < 1e-6);
    QVERIFY(src.contains(unionSrc));
    // Wide source → grow height, width unchanged.
    QVERIFY(qFuzzyCompare(src.width(), unionSrc.width()));
    QVERIFY(src.height() > unionSrc.height());
}

void TestMinimapWidget::testComputeTransformTallSourceFillsWidget()
{
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 100, 400));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);

    // Tall scene rect that dominates the item and viewport (see the wide case): exercises the
    // other expansion branch (source taller than the widget → grow width).
    workspace.scene()->setSceneRect(QRectF(0, 0, 2000, 8000));

    MinimapWidget minimap(workspace.scene(), workspace.view());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));

    QRectF unionSrc = workspace.scene()->sceneRect().united(workspace.scene()->itemsBoundingRect());
    unionSrc = unionSrc.united(workspace.view()->mapToScene(workspace.view()->viewport()->rect()).boundingRect());

    QVERIFY(qFuzzyIsNull(dx));
    QVERIFY(qFuzzyIsNull(dy));
    QVERIFY(qAbs(usedW - 220.0) < 1e-6);
    QVERIFY(qAbs(usedH - 160.0) < 1e-6);
    QVERIFY(qAbs(src.width() / src.height() - 220.0 / 160.0) < 1e-6);
    QVERIFY(src.contains(unionSrc));
    // Tall source → grow width, height unchanged.
    QVERIFY(qFuzzyCompare(src.height(), unionSrc.height()));
    QVERIFY(src.width() > unionSrc.width());
}

void TestMinimapWidget::testComputeTransformNullScene()
{
    // computeTransform's own `if (!m_scene) return false;` guard -- the one early-return
    // path actually reachable in practice, since a live Scene always has a valid (if tiny)
    // itemsBoundingRect() from its permanent selection-rect item.
    MinimapWidget minimap(nullptr, nullptr);

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(!minimap.computeTransform(src, scale, dx, dy, usedW, usedH));
}

void TestMinimapWidget::testWidgetToSceneTopLeft()
{
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 400, 100));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));

    QCOMPARE(minimap.widgetToScene(QPointF(dx, dy)), src.topLeft());
}

void TestMinimapWidget::testWidgetToSceneCenter()
{
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 400, 100));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));

    const QPointF widgetCenter(dx + usedW / 2.0, dy + usedH / 2.0);
    QCOMPARE(minimap.widgetToScene(widgetCenter), src.center());
}

void TestMinimapWidget::testWidgetToSceneClampsOutOfBoundsX()
{
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 400, 100));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));

    const double midY = dy + usedH / 2.0;
    QCOMPARE(minimap.widgetToScene(QPointF(-50.0, midY)).x(), src.left());
    QCOMPARE(minimap.widgetToScene(QPointF(1000.0, midY)).x(), src.right());
}

void TestMinimapWidget::testWidgetToSceneNullSceneDegradesToOrigin()
{
    MinimapWidget minimap(nullptr, nullptr);
    QCOMPARE(minimap.widgetToScene(QPointF(10.0, 10.0)), QPointF());
}

void TestMinimapWidget::testAccessibleNameSet()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());
    QVERIFY(!minimap.accessibleName().isEmpty());
    QVERIFY(!minimap.whatsThis().isEmpty());
}

void TestMinimapWidget::testResizeModeAtEdgesAndCorners()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view()); // default size 220x160

    using Mode = MinimapWidget::ResizeMode;
    const int w = minimap.width();
    const int h = minimap.height();

    QCOMPARE(minimap.resizeModeAt(QPoint(0, h / 2)), Mode::Left);
    QCOMPARE(minimap.resizeModeAt(QPoint(w - 1, h / 2)), Mode::Right);
    QCOMPARE(minimap.resizeModeAt(QPoint(w / 2, 0)), Mode::Top);
    QCOMPARE(minimap.resizeModeAt(QPoint(w / 2, h - 1)), Mode::Bottom);
    QCOMPARE(minimap.resizeModeAt(QPoint(0, 0)), Mode::TopLeft);
    QCOMPARE(minimap.resizeModeAt(QPoint(w - 1, 0)), Mode::TopRight);
    QCOMPARE(minimap.resizeModeAt(QPoint(0, h - 1)), Mode::BottomLeft);
    QCOMPARE(minimap.resizeModeAt(QPoint(w - 1, h - 1)), Mode::BottomRight);
}

void TestMinimapWidget::testResizeModeAtInteriorIsNone()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QCOMPARE(minimap.resizeModeAt(QPoint(minimap.width() / 2, minimap.height() / 2)), MinimapWidget::ResizeMode::None);
}

void TestMinimapWidget::testResizeMovesOnlyTheDraggedSides_data()
{
    QTest::addColumn<QPoint>("handle"); // -1 left or top, 0 middle, 1 right or bottom
    QTest::addColumn<QPoint>("drag");
    QTest::addColumn<QMargins>("expected"); // How far each side goes outwards

    // The minimap is 300x200 at (100, 100), in an area from 16 to 984
    const struct { const char *name; QPoint handle; } handles[] = {
        {"left", {-1, 0}}, {"right", {1, 0}}, {"top", {0, -1}}, {"bottom", {0, 1}},
        {"top left", {-1, -1}}, {"top right", {1, -1}}, {"bottom left", {-1, 1}}, {"bottom right", {1, 1}},
    };
    const struct { const char *name; int way; QMargins most; } drags[] = {
        {"one pixel", 1, {1, 1, 1, 1}},
        {"outwards", 30, {30, 30, 30, 30}},
        {"to the smallest size", -900, {-140, -80, -140, -80}},
        {"past the canvas", 900, {84, 84, 585, 685}},
    };
    for (const auto &handle : handles) {
        for (const auto &drag : drags) {
            const QMargins expected(handle.handle.x() < 0 ? drag.most.left() : 0, handle.handle.y() < 0 ? drag.most.top() : 0,
                                    handle.handle.x() > 0 ? drag.most.right() : 0, handle.handle.y() > 0 ? drag.most.bottom() : 0);
            // At the middle of a side, the mouse also goes along the side: that must change nothing
            const QPoint way(handle.handle.x() ? handle.handle.x() : 1, handle.handle.y() ? handle.handle.y() : 1);
            QTest::addRow("%s, %s", handle.name, drag.name) << handle.handle << way * drag.way << expected;
        }
    }
}

void TestMinimapWidget::testResizeMovesOnlyTheDraggedSides()
{
    QFETCH(const QPoint, handle);
    QFETCH(const QPoint, drag);
    QFETCH(const QMargins, expected);

    // The circuit is wide: its shape must not change the one of the minimap
    WorkSpace workspace;
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 4000, 200));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);

    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(0, 0, 1001, 1001));
    const QRect before(100, 100, 300, 200);
    minimap.setGeometry(before);

    const auto at = [](int side, int length) { return side < 0 ? 1 : side > 0 ? length - 2 : length / 2; };
    TestUtils::dragWidget(&minimap, {at(handle.x(), minimap.width()), at(handle.y(), minimap.height())}, drag);
    QCOMPARE(minimap.geometry(), before.marginsAdded(expected));
}

void TestMinimapWidget::testDragPastALimitAndBack()
{
    WorkSpace workspace;
    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(0, 0, 1000, 800));
    const QRect before = minimap.geometry();

    // The handle stays under the mouse, so everything is as before when the mouse is back
    const auto thereAndBack = [&minimap](const QPoint &from, const QPoint &there) {
        const QPoint start = minimap.mapToGlobal(from);
        TestUtils::sendMouse(&minimap, QEvent::MouseButtonPress, start);
        for (const int step : {1, 2, 3, 4, 3, 2, 1, 0}) {
            TestUtils::sendMouse(&minimap, QEvent::MouseMove, start + there * step / 4);
        }
        TestUtils::sendMouse(&minimap, QEvent::MouseButtonRelease, start);
    };
    thereAndBack({100, 12}, {400, 400});
    QCOMPARE(minimap.geometry(), before);
    thereAndBack({1, 1}, {400, 400});
    QCOMPARE(minimap.geometry(), before);
    thereAndBack({1, 1}, {-2000, -2000});
    QCOMPARE(minimap.geometry(), before);
}

void TestMinimapWidget::testClickOnAHandleChangesNothing()
{
    WorkSpace workspace;
    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(0, 0, 1000, 800));
    const QRect before = minimap.geometry();

    QSignalSpy spy(&minimap, &MinimapWidget::placementChanged);
    TestUtils::dragWidget(&minimap, {1, 1}, {0, 0});
    TestUtils::dragWidget(&minimap, {100, 12}, {0, 0});
    QCOMPARE(minimap.geometry(), before);
    QCOMPARE(spy.count(), 0);
}

void TestMinimapWidget::testMoveHandleRectCoversTopStrip()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QCOMPARE(minimap.moveHandleRect(), QRect(0, 0, minimap.width(), 24));
}

void TestMinimapWidget::testIsMoveHandleDetectsTopStripOnly()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QVERIFY(minimap.isMoveHandle(QPoint(minimap.width() / 2, 5)));
    QVERIFY(!minimap.isMoveHandle(QPoint(minimap.width() / 2, 50)));
}

void TestMinimapWidget::testMoveStaysInTheCanvas()
{
    WorkSpace workspace;
    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(9, 9, 600, 500)); // The canvas doesn't start at the corner of the tab

    TestUtils::dragWidget(&minimap, {100, 12}, {-50, -30});
    QCOMPARE(minimap.geometry().bottomRight(), QPoint(608 - 16 - 50, 508 - 16 - 30));

    TestUtils::dragWidget(&minimap, {100, 12}, {-9000, -9000});
    QCOMPARE(minimap.geometry().topLeft(), QPoint(9 + 16, 9 + 16));

    TestUtils::dragWidget(&minimap, {100, 12}, {9000, 9000});
    QCOMPARE(minimap.geometry().bottomRight(), QPoint(608 - 16, 508 - 16));
    QCOMPARE(minimap.size(), minimap.sizeHint());
}

void TestMinimapWidget::testHoverStateOverCornerSetsResizeCursorAndHighlight()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    minimap.updateHoverState(QPoint(0, 0)); // top-left corner

    QCOMPARE(minimap.m_hoverResizeMode, MinimapWidget::ResizeMode::TopLeft);
    QVERIFY(!minimap.m_hoverMoveHandle);
    QCOMPARE(minimap.cursor().shape(), Qt::SizeFDiagCursor);
}

void TestMinimapWidget::testHoverStateOverMoveStripSetsOpenHandCursorAndHighlight()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    minimap.updateHoverState(QPoint(minimap.width() / 2, 15)); // top strip, below the top resize zone (y<=8)

    QCOMPARE(minimap.m_hoverResizeMode, MinimapWidget::ResizeMode::None);
    QVERIFY(minimap.m_hoverMoveHandle);
    QCOMPARE(minimap.cursor().shape(), Qt::OpenHandCursor);
}

void TestMinimapWidget::testHoverStateOverInteriorClearsHighlightAndCursor()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    minimap.updateHoverState(QPoint(0, 0)); // corner first, so state actually changes back below
    minimap.updateHoverState(QPoint(minimap.width() / 2, minimap.height() / 2)); // interior

    QCOMPARE(minimap.m_hoverResizeMode, MinimapWidget::ResizeMode::None);
    QVERIFY(!minimap.m_hoverMoveHandle);
    QCOMPARE(minimap.cursor().shape(), Qt::ArrowCursor);
}

void TestMinimapWidget::testSizeHint()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());
    QCOMPARE(minimap.sizeHint(), minimap.size()); // The size that it starts with
}

namespace {

/// A minimap on a screen with the given scale, whatever the scale of the real screen is.
class ScaledMinimap : public MinimapWidget
{
public:
    ScaledMinimap(Scene *scene, GraphicsView *view, const qreal screenScale)
        : MinimapWidget(scene, view)
        , m_screenScale(screenScale)
    {
    }

protected:
    int metric(const PaintDeviceMetric metric) const override
    {
        switch (metric) {
        case PdmDevicePixelRatio:
            return qCeil(m_screenScale);
        case PdmDevicePixelRatioScaled:
            return qRound(m_screenScale * devicePixelRatioFScale());
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
        case PdmDevicePixelRatioF_EncodedA:
        case PdmDevicePixelRatioF_EncodedB:
            return encodeMetricF(metric, m_screenScale);
#endif
        default:
            return MinimapWidget::metric(metric);
        }
    }

private:
    qreal m_screenScale;
};

} // namespace

void TestMinimapWidget::testPaintEventShowsWholeSceneAtAnyScreenScale_data()
{
    QTest::addColumn<qreal>("screenScale");
    QTest::newRow("100%") << 1.0;
    QTest::newRow("150%") << 1.5;
    QTest::newRow("200%") << 2.0;
}

void TestMinimapWidget::testPaintEventShowsWholeSceneAtAnyScreenScale()
{
    // Regression: the cached image has the screen's resolution, but was copied from as if it
    // had the widget's. On a scaled screen only its top-left part was shown, enlarged, so the
    // circuit didn't match the frame of the visible area.
    QFETCH(const qreal, screenScale);

    WorkSpace workspace;
    workspace.scene()->setSceneRect(QRectF(0, 0, 8000, 6000));
    const QRectF itemRect(5000, 3500, 1500, 1200);
    auto *rectItem = new QGraphicsRectItem(itemRect);
    rectItem->setPen(Qt::NoPen);
    rectItem->setBrush(Qt::red);
    workspace.scene()->addItem(rectItem);

    ScaledMinimap minimap(workspace.scene(), workspace.view(), screenScale);
    QCOMPARE(minimap.devicePixelRatioF(), screenScale);

    QImage image((QSizeF(minimap.size()) * screenScale).toSize(), QImage::Format_RGB32);
    image.setDevicePixelRatio(screenScale);
    image.fill(Qt::black);
    minimap.render(&image);

    // Where the red pixels are, in widget coordinates
    QRect red;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (image.pixelColor(x, y) == QColor(Qt::red)) {
                red |= QRect(x, y, 1, 1);
            }
        }
    }
    QVERIFY(!red.isEmpty());

    QRectF src;
    double scale = 0.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    QVERIFY(minimap.computeTransform(src, scale, dx, dy, usedW, usedH));
    const QRectF expected(QPointF(dx, dy) + (itemRect.topLeft() - src.topLeft()) * scale, itemRect.size() * scale);

    const QRectF actual(QPointF(red.topLeft()) / screenScale, QSizeF(red.size()) / screenScale);
    QVERIFY2(qAbs(actual.left() - expected.left()) <= 1.5 && qAbs(actual.top() - expected.top()) <= 1.5
                 && qAbs(actual.right() - expected.right()) <= 1.5 && qAbs(actual.bottom() - expected.bottom()) <= 1.5,
             qPrintable(QString("item drawn at %1,%2 %3x%4, expected %5,%6 %7x%8")
                            .arg(actual.x()).arg(actual.y()).arg(actual.width()).arg(actual.height())
                            .arg(expected.x()).arg(expected.y()).arg(expected.width()).arg(expected.height())));
}

void TestMinimapWidget::testPaintEventNoOpWithoutSceneOrView()
{
    MinimapWidget minimap(nullptr, nullptr);
    // Must not crash despite a null event -- the guard returns before the event (or anything
    // else) is touched.
    minimap.paintEvent(nullptr);
}

void TestMinimapWidget::testCursorForResizeModeMapsEachModeToExpectedCursor()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());
    using Mode = MinimapWidget::ResizeMode;

    QCOMPARE(minimap.cursorForResizeMode(Mode::Top), Qt::SizeVerCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::Bottom), Qt::SizeVerCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::Left), Qt::SizeHorCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::Right), Qt::SizeHorCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::TopLeft), Qt::SizeFDiagCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::BottomRight), Qt::SizeFDiagCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::TopRight), Qt::SizeBDiagCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::BottomLeft), Qt::SizeBDiagCursor);
    QCOMPARE(minimap.cursorForResizeMode(Mode::None), Qt::ArrowCursor);
}

void TestMinimapWidget::testMousePressGuardsNullSceneOrView()
{
    MinimapWidget minimap(nullptr, nullptr);
    QMouseEvent event(QEvent::MouseButtonPress, QPointF(5, 5), QPointF(5, 5), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    minimap.mousePressEvent(&event);

    // The guard returns before touching any state -- none of the drag/resize/move flags
    // must flip just because a press arrived with nothing to navigate.
    QVERIFY(!minimap.m_resizing);
    QVERIFY(!minimap.m_moving);
    QVERIFY(!minimap.m_dragging);
}

void TestMinimapWidget::testMousePressOnResizeHandleStartsResizing()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QMouseEvent event(QEvent::MouseButtonPress, QPointF(0, 0), QPointF(0, 0), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    minimap.mousePressEvent(&event);

    QVERIFY(minimap.m_resizing);
    QCOMPARE(minimap.m_resizeMode, MinimapWidget::ResizeMode::TopLeft);
    QVERIFY(!minimap.m_moving);
    QVERIFY(!minimap.m_dragging);
    QVERIFY(event.isAccepted());

    minimap.releaseMouse();
}

void TestMinimapWidget::testMousePressOnMoveHandleStartsMoving()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    // Top strip (moveHandleRect), away from any corner's resize zone.
    const QPointF pos(minimap.width() / 2.0, 15.0);
    QMouseEvent event(QEvent::MouseButtonPress, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    minimap.mousePressEvent(&event);

    QVERIFY(minimap.m_moving);
    QVERIFY(!minimap.m_resizing);
    QVERIFY(event.isAccepted());

    minimap.releaseMouse();
}

void TestMinimapWidget::testMousePressElsewhereCentersViewAndStartsDragging()
{
    WorkSpace workspace;
    workspace.view()->resize(100, 100); // small but non-degenerate viewport to center within
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 4000, 2000));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);
    workspace.scene()->setSceneRect(QRectF(0, 0, 4000, 2000));

    MinimapWidget minimap(workspace.scene(), workspace.view());

    const QPointF centerBefore = workspace.view()->mapToScene(workspace.view()->viewport()->rect().center());

    const QPointF pressPos(20.0, minimap.height() / 2.0); // interior, off-center
    QMouseEvent event(QEvent::MouseButtonPress, pressPos, pressPos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    minimap.mousePressEvent(&event);

    QVERIFY(minimap.m_dragging);
    QVERIFY(!minimap.m_resizing);
    QVERIFY(!minimap.m_moving);
    QVERIFY(event.isAccepted());

    const QPointF centerAfter = workspace.view()->mapToScene(workspace.view()->viewport()->rect().center());
    QVERIFY2(centerAfter != centerBefore, "mousePressEvent must recenter the view on the pressed point");
}

void TestMinimapWidget::testWheelEventSwallowsEvent()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QWheelEvent event(QPointF(10, 10), QPointF(10, 10), QPoint(0, 0), QPoint(0, 120),
                       Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
    minimap.wheelEvent(&event);

    QVERIFY(event.isAccepted());
}

void TestMinimapWidget::testMouseMoveWhileResizingInvalidatesCache()
{
    WorkSpace workspace;
    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(0, 0, 1000, 800));
    minimap.m_throttle.stop();

    TestUtils::dragWidget(&minimap, {1, 1}, {-40, 0});

    QCOMPARE(minimap.size(), minimap.sizeHint() + QSize(40, 0));
    QVERIFY2(minimap.m_throttle.isActive(), "invalidateCache() must have started the throttle timer");
}

void TestMinimapWidget::testMouseMoveUpdatesHoverStateWhenNotDragging()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    QMouseEvent event(QEvent::MouseMove, QPointF(0, 0), QPointF(0, 0), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
    minimap.mouseMoveEvent(&event);

    QCOMPARE(minimap.m_hoverResizeMode, MinimapWidget::ResizeMode::TopLeft);
    QVERIFY(!event.isAccepted()); // not dragging -- falls through to the base-class handler
}

void TestMinimapWidget::testMouseMoveFallsBackToBaseClassWithoutSceneOrView()
{
    MinimapWidget minimap(nullptr, nullptr);
    minimap.m_dragging = true; // dragging, but with no scene/view to center on

    QMouseEvent event(QEvent::MouseMove, QPointF(10, 10), QPointF(10, 10), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
    minimap.mouseMoveEvent(&event);

    QVERIFY(!event.isAccepted());
}

void TestMinimapWidget::testMouseMoveWhileDraggingRecentersView()
{
    WorkSpace workspace;
    workspace.view()->resize(100, 100); // small but non-degenerate viewport to center within
    auto *rectItem = new QGraphicsRectItem(QRectF(0, 0, 4000, 2000));
    rectItem->setPen(Qt::NoPen);
    workspace.scene()->addItem(rectItem);
    workspace.scene()->setSceneRect(QRectF(0, 0, 4000, 2000));

    MinimapWidget minimap(workspace.scene(), workspace.view());
    minimap.m_dragging = true;

    const QPointF centerBefore = workspace.view()->mapToScene(workspace.view()->viewport()->rect().center());

    const QPointF pos(20.0, minimap.height() / 2.0);
    QMouseEvent event(QEvent::MouseMove, pos, pos, Qt::NoButton, Qt::NoButton, Qt::NoModifier);
    minimap.mouseMoveEvent(&event);

    const QPointF centerAfter = workspace.view()->mapToScene(workspace.view()->viewport()->rect().center());
    QVERIFY2(centerAfter != centerBefore, "dragging must recenter the view on the new position");
    QVERIFY(event.isAccepted());
}

void TestMinimapWidget::testMouseReleaseTellsTheNewPlacement()
{
    WorkSpace workspace;
    QWidget parent;
    MinimapWidget minimap(workspace.scene(), workspace.view(), &parent);
    minimap.setCanvas(QRect(0, 0, 1000, 800));

    QList<MinimapPlacement> placements;
    connect(&minimap, &MinimapWidget::placementChanged, this, [&placements](const MinimapPlacement &placement) { placements << placement; });

    // Moved: it still has its usual size
    TestUtils::dragWidget(&minimap, {100, 12}, {-20, -30});
    QVERIFY(!minimap.m_moving);
    QCOMPARE(placements, (QList{MinimapPlacement{Qt::BottomRightCorner, QPoint(20, 30), QSize()}}));
    placements.clear();

    TestUtils::dragWidget(&minimap, {1, 1}, {-80, -40});
    QVERIFY(!minimap.m_resizing);
    QCOMPARE(minimap.m_resizeMode, MinimapWidget::ResizeMode::None);
    QCOMPARE(placements, (QList{MinimapPlacement{Qt::BottomRightCorner, QPoint(20, 30), QSize(300, 200)}}));
    placements.clear();

    // Moved to another corner: it keeps the size
    TestUtils::dragWidget(&minimap, {100, 12}, {-9000, -9000});
    QCOMPARE(placements, (QList{MinimapPlacement{Qt::TopLeftCorner, QPoint(0, 0), QSize(300, 200)}}));
}

void TestMinimapWidget::testMouseReleaseWhileDraggingStopsDragging()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());
    minimap.m_dragging = true;

    QSignalSpy spy(&minimap, &MinimapWidget::placementChanged);
    QMouseEvent event(QEvent::MouseButtonRelease, QPointF(0, 0), QPointF(0, 0), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
    minimap.mouseReleaseEvent(&event);

    QVERIFY(!minimap.m_dragging);
    QCOMPARE(spy.count(), 0); // plain click-to-navigate doesn't emit placementChanged
    QVERIFY(event.isAccepted());
}

void TestMinimapWidget::testMouseReleaseFallsBackToBaseClassWhenIdle()
{
    MinimapWidget minimap(nullptr, nullptr);
    QMouseEvent event(QEvent::MouseButtonRelease, QPointF(0, 0), QPointF(0, 0), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
    minimap.mouseReleaseEvent(&event);

    QVERIFY(!event.isAccepted());
}

void TestMinimapWidget::testThemeChangeInvalidatesCache()
{
    WorkSpace workspace;
    MinimapWidget minimap(workspace.scene(), workspace.view());

    // Simulate a cache that's already up to date, then a theme switch delivered the way
    // ThemeManager actually delivers it -- not by calling invalidateCache() directly, which
    // would trivially pass without proving the theme-change connection itself exists.
    minimap.m_cacheDirty = false;
    QVERIFY(!minimap.m_throttle.isActive());

    ThemeManager::instance().themeChanged();

    // invalidateCache() (like circuitHasChanged()) goes through the throttle timer rather
    // than flipping m_cacheDirty immediately; the timer being started confirms the slot ran.
    QVERIFY(minimap.m_throttle.isActive());
}
