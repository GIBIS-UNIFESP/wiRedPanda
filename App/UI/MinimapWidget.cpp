// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/UI/MinimapWidget.h"

#include <QCursor>
#include <QEvent>
#include <QMouseEvent>
#include <QPaintDevice>
#include <QPainter>
#include <QScrollBar>
#include <QTimer>

#include "App/Core/ThemeManager.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"

MinimapWidget::MinimapWidget(Scene *scene, GraphicsView *view, QWidget *parent)
    : QWidget(parent)
    , m_scene(scene)
    , m_view(view)
{
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAttribute(Qt::WA_NoSystemBackground, false);
    setFocusPolicy(Qt::NoFocus);
    // Resizable via drag handles on the edges/corners (see resizeModeAt()); the minimum
    // keeps the viewport-outline overlay and mascot content legible.
    setMinimumSize(160, 120);
    resize(MinimapWidget::sizeHint());
    setMouseTracking(true); // hover cursor feedback over resize/move handles without a button held
    retranslateUi();

    if (m_scene) {
        connect(m_scene, &Scene::circuitHasChanged, this, &MinimapWidget::invalidateCache);
    }

    // The thumbnail is a cached render of the scene (see paintEvent()/m_cache), so a theme
    // switch -- which recolors the scene's background/dots/elements in place, the same way
    // Scene::updateTheme() does for the main view -- leaves the cached pixmap showing the old
    // theme's colors until the next real circuit edit. Invalidate it here too.
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, &MinimapWidget::invalidateCache);

    if (m_view) {
        connect(m_view, &GraphicsView::zoomChanged, this, &MinimapWidget::updateOverlay);
        if (m_view->horizontalScrollBar())
            connect(m_view->horizontalScrollBar(), &QScrollBar::valueChanged, this, &MinimapWidget::updateOverlay);
        if (m_view->verticalScrollBar())
            connect(m_view->verticalScrollBar(), &QScrollBar::valueChanged, this, &MinimapWidget::updateOverlay);
        if (m_view->viewport())
            m_view->viewport()->installEventFilter(this);
    }

    m_throttle.setInterval(200);
    m_throttle.setSingleShot(true);
    connect(&m_throttle, &QTimer::timeout, this, &MinimapWidget::onThrottleTimeout);
}

void MinimapWidget::retranslateUi()
{
    setToolTip(tr("Mini-map: click or drag to navigate"));
    setAccessibleName(tr("Circuit minimap"));
    setWhatsThis(tr("A miniature overview of the whole circuit. Click or drag inside it to "
                     "jump the main canvas to that location."));
}

QSize MinimapWidget::sizeHint() const
{
    return QSize(220, 160);
}

QRect MinimapWidget::area() const
{
    constexpr int margin = 16; // Just clear of the scrollbars
    return m_canvas.adjusted(margin, margin, -margin, -margin);
}

void MinimapWidget::setCanvas(const QRect &canvas)
{
    m_canvas = canvas;
    applyPlacement();
}

void MinimapWidget::setPlacement(const MinimapPlacement &placement)
{
    m_placement = placement;
    m_oldGeometry = QRect();
    applyPlacement();
}

void MinimapWidget::setOldGeometry(const QRect &geometry)
{
    m_oldGeometry = geometry;
    applyPlacement();
}

void MinimapWidget::applyPlacement()
{
    // A window can have other sizes before the one that the user sees, such as when it opens
    // maximized, so this happens again for each of them until the first paint.
    if (m_oldGeometry.isValid()) {
        const QSize size = m_oldGeometry.size().boundedTo(area().size()).expandedTo(minimumSize());
        m_placement.setPosition(area(), MinimapPlacement::movedInside(area(), QRect(m_oldGeometry.topLeft(), size)));
        m_placement.size = m_oldGeometry.size() == sizeHint() ? QSize() : m_oldGeometry.size();
    }

    QSize size = m_placement.size;
    if (!size.isValid()) {
        // On a narrow canvas its usual size would cover most of the circuit
        size = sizeHint();
        if (size.width() > m_canvas.width() / 2) {
            size.scale(m_canvas.width() / 2, size.height(), Qt::KeepAspectRatio);
        }
    }
    setGeometry(m_placement.geometry(area(), size.boundedTo(area().size()).expandedTo(minimumSize())));
}

void MinimapWidget::paintEvent(QPaintEvent * /*event*/)
{
    if (!m_scene || !m_view) {
        return;
    }
    if (m_oldGeometry.isValid()) {
        m_oldGeometry = QRect();
        emit placementChanged(m_placement);
    }
    QPainter painter(this);
    painter.fillRect(rect(), palette().window().color());
    painter.setRenderHint(QPainter::Antialiasing, false);

    QRectF srcUsed;
    double scale = 1.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    if (!computeTransform(srcUsed, scale, dx, dy, usedW, usedH)) // LCOV_EXCL_LINE — unreachable with m_scene non-null (guarded above): a real Scene's permanent, always-added rubber-band selection-rect item keeps computeTransform()'s own union non-empty (see its comment), so it can only ever return false for a null m_scene, which is already excluded by this function's earlier guard.
        return; // LCOV_EXCL_LINE — see above.

    const qreal dpr = this->devicePixelRatioF();
    const QSize pixSize = QSize(qRound(usedW * dpr), qRound(usedH * dpr));
    // Regenerate when the source region changes too: unlike the old item-box source, the source
    // now tracks sceneRect / the visible viewport, which change on zoom -- a stale cache would
    // otherwise show the wrong region.
    if (m_cacheDirty || m_cache.size() != pixSize || m_cacheSrc != srcUsed) {
        m_cache = QPixmap(pixSize);
        m_cache.setDevicePixelRatio(dpr);
        m_cache.fill(palette().window().color());
        QPainter pixmapPainter(&m_cache);
        pixmapPainter.setRenderHint(QPainter::Antialiasing, false);
        m_scene->render(&pixmapPainter, QRectF(0, 0, usedW, usedH), srcUsed, Qt::KeepAspectRatio);
        m_cacheDirty = false;
        m_cacheSrc = srcUsed;
    }

    // Draw the cached pixmap at the computed offset so the minimap content
    // aligns with the widget's mapping and avoids letterbox misalignment.
    // The source rectangle is in the pixmap's own pixels, of which there are more on a scaled screen.
    painter.drawPixmap(QRectF(dx, dy, usedW, usedH), m_cache, QRectF(m_cache.rect()));

    // Draw viewport rectangle in minimap coordinates
    const QRectF visible = m_view->mapToScene(m_view->viewport()->rect()).boundingRect();

    QRectF vr(
        dx + (visible.left() - srcUsed.left()) * scale,
        dy + (visible.top() - srcUsed.top()) * scale,
        visible.width() * scale,
        visible.height() * scale);

    QPen pen(palette().highlight().color());
    pen.setWidthF(1.6);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(vr);

    painter.setRenderHint(QPainter::Antialiasing, true);
    drawMoveHandle(painter);
    drawResizeGrips(painter);
}

void MinimapWidget::mousePressEvent(QMouseEvent *event)
{
    if (!m_scene || !m_view) {
        return;
    }

    if (event->button() == Qt::LeftButton) {
        const ResizeMode mode = resizeModeAt(event->pos());
        if (mode != ResizeMode::None) {
            m_resizing = true;
            m_resizeMode = mode;
            startHandleDrag(event);
            return;
        }

        if (isMoveHandle(event->pos())) {
            m_moving = true;
            startHandleDrag(event);
            return;
        }
    }

    m_view->centerOn(widgetToScene(event->pos()));
    updateOverlay();
    m_dragging = true;
    event->accept();
}

void MinimapWidget::wheelEvent(QWheelEvent *event)
{
    // Swallow wheel events to prevent zooming the main view when the cursor
    // is over the minimap. Do not call base implementation.
    event->accept();
}

void MinimapWidget::invalidateCache()
{
    // Start or restart the throttle timer. The actual cache invalidation
    // and repaint will happen when the timer fires (max ~5 fps).
    m_throttle.start();
}

void MinimapWidget::onThrottleTimeout()
{
    m_cacheDirty = true;
    update();
}

void MinimapWidget::updateOverlay()
{
    update();
}

bool MinimapWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == (m_view ? m_view->viewport() : nullptr) && event->type() == QEvent::Resize) {
        updateOverlay();
        return QWidget::eventFilter(watched, event);
    }
    return QWidget::eventFilter(watched, event);
}

bool MinimapWidget::computeTransform(QRectF &srcOut, double &scaleOut, double &dxOut, double &dyOut, double &usedWOut, double &usedHOut) const
{
    if (!m_scene)
        return false;

    // The minimap maps the whole navigable canvas, not the tight item box: fitting
    // itemsBoundingRect() alone would zoom a single small element to fill the widget.
    //   - sceneRect() is the navigable area once the user has interacted (stable under scroll).
    //   - itemsBoundingRect() is a defensive superset so an item momentarily outside the scene
    //     rect stays visible.
    //   - the visible viewport region is the decisive term: right after a file loads, sceneRect()
    //     is set to the tight item box (see WorkSpace load), so without this the minimap would
    //     stay zoomed. Including it guarantees the minimap is never more zoomed-in than the view.
    // Scene always contains a permanent (near-zero) rubber-band selection-rect item, so
    // itemsBoundingRect() never reports invalid/empty here in practice -- the final early return
    // exists only as a defensive guard for a Scene that isn't fully constructed the usual way.
    QRectF src = m_scene->sceneRect().united(m_scene->cachedItemsBoundingRect());
    if (m_view && m_view->viewport())
        src = src.united(m_view->mapToScene(m_view->viewport()->rect()).boundingRect());
    if (!src.isValid() || src.isEmpty()) // LCOV_EXCL_LINE — unreachable in practice: a real Scene always contains a permanent, non-empty rubber-band selection-rect item (see comment above), so this union is never invalid/empty for any Scene constructed the normal way.
        return false; // LCOV_EXCL_LINE — see above.

    const double w = static_cast<double>(width());
    const double h = static_cast<double>(height());

    // Expand the source to the widget's aspect ratio (growing the deficient axis symmetrically
    // about its centre) so the scene fills the whole widget instead of letterboxing with bars.
    // This stays aspect-correct -- it just shows a little extra empty canvas on the shorter axis,
    // and unlike cropping it never clips the overview. src is valid/non-empty (guarded above), so
    // its width/height are > 0.
    const double widgetAspect = w / h;
    const double srcAspect = src.width() / src.height();
    if (srcAspect < widgetAspect) {
        const double grow = (src.height() * widgetAspect - src.width()) / 2.0;
        src.adjust(-grow, 0.0, grow, 0.0);
    } else if (srcAspect > widgetAspect) {
        const double grow = (src.width() / widgetAspect - src.height()) / 2.0;
        src.adjust(0.0, -grow, 0.0, grow);
    }

    const double sx = src.width() > 0 ? w / src.width() : 1.0;
    const double sy = src.height() > 0 ? h / src.height() : 1.0;
    const double scale = qMin(sx, sy);
    const double usedW = src.width() * scale;
    const double usedH = src.height() * scale;
    const double dx = (w - usedW) * 0.5;
    const double dy = (h - usedH) * 0.5;

    srcOut = src;
    scaleOut = scale;
    dxOut = dx;
    dyOut = dy;
    usedWOut = usedW;
    usedHOut = usedH;
    return true;
}

QPointF MinimapWidget::widgetToScene(const QPointF &p) const
{
    QRectF src;
    double scale = 1.0, dx = 0.0, dy = 0.0, usedW = 0.0, usedH = 0.0;
    if (!computeTransform(src, scale, dx, dy, usedW, usedH))
        return QPointF();

    double x = (p.x() - dx) / scale + src.left();
    double y = (p.y() - dy) / scale + src.top();

    // Clamp to source rect
    x = qBound(src.left(), x, src.right());
    y = qBound(src.top(), y, src.bottom());
    return QPointF(x, y);
}

MinimapWidget::ResizeMode MinimapWidget::resizeModeAt(const QPoint &pos) const
{
    const int handleSize = 8;
    const QRect r = rect();
    const bool nearLeft = pos.x() <= handleSize;
    const bool nearRight = pos.x() >= r.width() - handleSize;
    const bool nearTop = pos.y() <= handleSize;
    const bool nearBottom = pos.y() >= r.height() - handleSize;

    if (nearTop && nearLeft) {
        return ResizeMode::TopLeft;
    }
    if (nearTop && nearRight) {
        return ResizeMode::TopRight;
    }
    if (nearBottom && nearLeft) {
        return ResizeMode::BottomLeft;
    }
    if (nearBottom && nearRight) {
        return ResizeMode::BottomRight;
    }
    if (nearLeft) {
        return ResizeMode::Left;
    }
    if (nearRight) {
        return ResizeMode::Right;
    }
    if (nearTop) {
        return ResizeMode::Top;
    }
    if (nearBottom) {
        return ResizeMode::Bottom;
    }
    return ResizeMode::None;
}

Qt::CursorShape MinimapWidget::cursorForResizeMode(ResizeMode mode) const
{
    switch (mode) {
    case ResizeMode::Top:
    case ResizeMode::Bottom:
        return Qt::SizeVerCursor;
    case ResizeMode::Left:
    case ResizeMode::Right:
        return Qt::SizeHorCursor;
    case ResizeMode::TopLeft:
    case ResizeMode::BottomRight:
        return Qt::SizeFDiagCursor;
    case ResizeMode::TopRight:
    case ResizeMode::BottomLeft:
        return Qt::SizeBDiagCursor;
    default:
        return Qt::ArrowCursor;
    }
}

void MinimapWidget::startHandleDrag(QMouseEvent *event)
{
    m_dragStart = event->globalPosition().toPoint();
    m_dragGeometry = geometry();
    grabMouse();
    event->accept();
}

void MinimapWidget::dragHandleTo(const QPoint &globalPos)
{
    // Always from the start of the drag, so the handle stays under the mouse after the mouse goes
    // past a limit and comes back
    const QPoint delta = globalPos - m_dragStart;
    const QRect limits = area();
    QRect geom = m_dragGeometry;

    if (m_moving) {
        setGeometry(MinimapPlacement::movedInside(limits, geom.translated(delta)));
        return;
    }

    const bool top = m_resizeMode == ResizeMode::Top || m_resizeMode == ResizeMode::TopLeft || m_resizeMode == ResizeMode::TopRight;
    const bool bottom = m_resizeMode == ResizeMode::Bottom || m_resizeMode == ResizeMode::BottomLeft || m_resizeMode == ResizeMode::BottomRight;
    const bool left = m_resizeMode == ResizeMode::Left || m_resizeMode == ResizeMode::TopLeft || m_resizeMode == ResizeMode::BottomLeft;
    const bool right = m_resizeMode == ResizeMode::Right || m_resizeMode == ResizeMode::TopRight || m_resizeMode == ResizeMode::BottomRight;

    // Only the sides that the user drags move, up to the end of the area or the smallest size
    if (left) {
        geom.setLeft(qMin(qMax(geom.left() + delta.x(), limits.left()), geom.right() - minimumWidth() + 1));
    }
    if (right) {
        geom.setRight(qMax(qMin(geom.right() + delta.x(), limits.right()), geom.left() + minimumWidth() - 1));
    }
    if (top) {
        geom.setTop(qMin(qMax(geom.top() + delta.y(), limits.top()), geom.bottom() - minimumHeight() + 1));
    }
    if (bottom) {
        geom.setBottom(qMax(qMin(geom.bottom() + delta.y(), limits.bottom()), geom.top() + minimumHeight() - 1));
    }
    setGeometry(geom);
    invalidateCache();
}

QRect MinimapWidget::moveHandleRect() const
{
    return QRect(0, 0, width(), 24);
}

bool MinimapWidget::isMoveHandle(const QPoint &pos) const
{
    return moveHandleRect().contains(pos);
}

void MinimapWidget::drawMoveHandle(QPainter &painter) const
{
    const QRect handle = moveHandleRect();
    const bool highlighted = m_moving || m_hoverMoveHandle;

    QColor bg = highlighted ? palette().highlight().color() : palette().windowText().color();
    bg.setAlpha(highlighted ? 90 : 35);
    painter.fillRect(handle, bg);

    // Grip dots (2 rows x 3 columns), the same affordance used for draggable strips/handles
    // elsewhere (e.g. splitter/dock handles) -- signals "grab here" at a glance.
    QColor dotColor = palette().windowText().color();
    dotColor.setAlpha(highlighted ? 230 : 140);
    painter.setPen(Qt::NoPen);
    painter.setBrush(dotColor);

    const QPointF center = handle.center();
    constexpr double dotRadius = 1.2;
    constexpr double spacingX = 6.0;
    constexpr double spacingY = 5.0;
    for (const double rowOffset : {-spacingY / 2.0, spacingY / 2.0}) {
        for (const double colOffset : {-spacingX, 0.0, spacingX}) {
            painter.drawEllipse(center + QPointF(colOffset, rowOffset), dotRadius, dotRadius);
        }
    }
}

void MinimapWidget::drawResizeGrips(QPainter &painter) const
{
    struct Corner {
        ResizeMode mode;
        QPoint origin;
        int armX; // arm direction along x: +1 rightwards, -1 leftwards
        int armY; // arm direction along y: +1 downwards, -1 upwards
    };

    constexpr int inset = 3;
    constexpr int armLength = 9;
    const QRect r = rect();
    const Corner corners[] = {
        {ResizeMode::TopLeft, QPoint(inset, inset), 1, 1},
        {ResizeMode::TopRight, QPoint(r.width() - 1 - inset, inset), -1, 1},
        {ResizeMode::BottomLeft, QPoint(inset, r.height() - 1 - inset), 1, -1},
        {ResizeMode::BottomRight, QPoint(r.width() - 1 - inset, r.height() - 1 - inset), -1, -1},
    };

    for (const Corner &corner : corners) {
        const bool highlighted = m_resizing ? m_resizeMode == corner.mode : m_hoverResizeMode == corner.mode;
        QColor color = highlighted ? palette().highlight().color() : palette().windowText().color();
        color.setAlpha(highlighted ? 230 : 130);
        QPen pen(color);
        pen.setWidthF(highlighted ? 2.0 : 1.4);
        painter.setPen(pen);
        painter.drawLine(corner.origin, corner.origin + QPoint(corner.armX * armLength, 0));
        painter.drawLine(corner.origin, corner.origin + QPoint(0, corner.armY * armLength));
    }
}

void MinimapWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_resizing || m_moving) {
        dragHandleTo(event->globalPosition().toPoint());
        event->accept();
        return;
    }

    if (!m_dragging) {
        updateHoverState(event->pos());
    }

    if (!m_dragging || !m_scene || !m_view) {
        QWidget::mouseMoveEvent(event);
        return;
    }

    m_view->centerOn(widgetToScene(event->pos()));
    updateOverlay();
    event->accept();
}

void MinimapWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_resizing || m_moving) {
        const bool resized = m_resizing;
        m_resizing = false;
        m_moving = false;
        m_resizeMode = ResizeMode::None;
        releaseMouse();
        event->accept();

        // A click on a handle is not a choice of a place, and a move is not a choice of a size
        if (geometry() != m_dragGeometry) {
            m_placement.setPosition(area(), geometry());
            if (resized) {
                m_placement.size = size();
            }
            emit placementChanged(m_placement);
        }
        return;
    }
    if (m_dragging) {
        m_dragging = false;
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}

void MinimapWidget::enterEvent(QEnterEvent *event)
{
    QWidget::enterEvent(event);
    updateHoverState(mapFromGlobal(QCursor::pos()));
}

void MinimapWidget::leaveEvent(QEvent *event)
{
    QWidget::leaveEvent(event);
    unsetCursor();
    if (m_hoverResizeMode != ResizeMode::None || m_hoverMoveHandle) {
        m_hoverResizeMode = ResizeMode::None;
        m_hoverMoveHandle = false;
        update();
    }
}

void MinimapWidget::updateHoverState(const QPoint &pos)
{
    const ResizeMode mode = resizeModeAt(pos);
    const bool onMoveHandle = mode == ResizeMode::None && isMoveHandle(pos);

    if (mode != ResizeMode::None) {
        setCursor(cursorForResizeMode(mode));
    } else if (onMoveHandle) {
        setCursor(Qt::OpenHandCursor);
    } else {
        unsetCursor();
    }

    if (mode != m_hoverResizeMode || onMoveHandle != m_hoverMoveHandle) {
        m_hoverResizeMode = mode;
        m_hoverMoveHandle = onMoveHandle;
        update(); // repaint so the corner/move-strip highlight tracks the hover state
    }
}
