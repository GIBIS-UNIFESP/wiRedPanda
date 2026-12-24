// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/GraphicsView.h"

#include <cmath>

#include <QApplication>
#include <QCursor>
#include <QDebug>
#include <QElapsedTimer>
#include <QGraphicsItem>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QScrollBar>

#include "App/Core/SentryHelpers.h"
#include "App/Element/Element.h"
#include "App/Scene/Scene.h"

namespace {
// Zoom step ladder (factor 1.25 per step). The range is deliberately asymmetric: elements
// stay useful when tiny, so we allow far more zoom-out than in.
constexpr int kMaxViewZoomLevel = 7;   ///< 1.25^7 ≈ 4.8× — close enough to wire small ports/pins.
constexpr int kMinViewZoomLevel = -9;  ///< 0.8^9 ≈ 0.13× — below this the grid dots merge.

/// Moves \a bar by \a pixels, no further than its end: bounded in floating point, before it is converted to int.
void scrollBarBy(QScrollBar *bar, const qreal pixels)
{
    const qreal value = bar->value() + std::round(pixels);
    bar->setValue(static_cast<int>(qBound<qreal>(bar->minimum(), value, bar->maximum())));
}
} // namespace

GraphicsView::GraphicsView(QWidget *parent)
    : QGraphicsView(parent)
{
    setAccessibleName(tr("Circuit canvas"));
    setWhatsThis(tr("The circuit canvas. Drag elements here from the palette to build a "
                     "circuit, drag between ports to wire them together, and drag a "
                     "selection to move it."));

    setAcceptDrops(true);
    // MouseTracking is needed so the scene receives mouseMoveEvents even when
    // no button is pressed (required for wire-routing cursor feedback)
    setMouseTracking(true);

    // A resize keeps the point under the cursor fixed; a zoom keeps its own pivot (zoomToLevel())
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    // MinimalViewport mode repaints each dirty item's rect individually rather than
    // merging them into one large bounding rect, reducing pixel fill when changed
    // items are spread across the scene.
    setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);

    setCacheMode(QGraphicsView::CacheBackground);
}

void GraphicsView::resizeEvent(QResizeEvent *event)
{
    // Qt delivers the viewport's resize here, and the view's own resize goes to QAbstractScrollArea alone. The viewport
    // already has its new size, and the transform and scroll offsets still describe the old one. The scene point at the
    // old centre is taken before anything moves: growing the rect sets the scroll bars, and that moves the centre Qt
    // then restores. With the mouse outside the view the centre is re-applied after the base class, once the rect covers
    // the new viewport, since Qt centres a rect smaller than the viewport and zeroes its scroll ranges.
    auto *scene_ = qobject_cast<Scene *>(scene());
    const QSizeF oldSize = event->oldSize();
    const QPointF oldCentre = viewportTransform().inverted().map(QPointF(oldSize.width() / 2.0, oldSize.height() / 2.0));
    if (scene_) {
        const QSizeF shownSize = QSizeF(event->size()) / transform().m11();
        const QRectF centred(oldCentre - QPointF(shownSize.width(), shownSize.height()) / 2, shownSize);
        scene_->growSceneOver(mapToScene(QRect(QPoint(0, 0), event->oldSize())).boundingRect().united(centred));
    }

    QGraphicsView::resizeEvent(event);
    if (scene_ && !underMouse()) {
        centerOn(oldCentre);
    }
}

void GraphicsView::paintEvent(QPaintEvent *event)
{
    // Time the pass so Scene can adapt wire antialiasing to the measured paint workload
    // (see Scene's wire-antialiasing accessors).
    QElapsedTimer timer;
    timer.start();

    QGraphicsView::paintEvent(event);

    if (auto *scene_ = qobject_cast<Scene *>(scene())) {
        scene_->recordWirePaintPass(timer.nsecsElapsed());
    }
}

bool GraphicsView::canZoomIn() const
{
    return m_zoomLevel < kMaxViewZoomLevel;
}

bool GraphicsView::canZoomOut() const
{
    return m_zoomLevel > kMinViewZoomLevel;
}

void GraphicsView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) {
        // Middle-button drag pans the canvas; capture the start position so
        // mouseMoveEvent can compute the delta to scroll by
        m_pan = true;
        m_panStartX = event->pos().x();
        m_panStartY = event->pos().y();
        viewport()->setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    QGraphicsView::mousePressEvent(event);
}

void GraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_pan || m_space) {
        // Subtract delta from scroll values: moving right decreases scrollbar value
        // because scene coordinates grow leftward as the view scrolls right
        scrollBarBy(horizontalScrollBar(), m_panStartX - event->pos().x());
        scrollBarBy(verticalScrollBar(), m_panStartY - event->pos().y());
        // Update the anchor each frame so the next delta is relative to this position
        m_panStartX = event->pos().x();
        m_panStartY = event->pos().y();
        event->accept();
        return;
    }

    // Keep panStart updated even when not panning so that panning can begin
    // correctly mid-drag without a position jump
    m_panStartX = event->pos().x();
    m_panStartY = event->pos().y();

    QGraphicsView::mouseMoveEvent(event);
}

void GraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) {
        m_pan = false;
        viewport()->unsetCursor();
        event->accept();
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void GraphicsView::keyPressEvent(QKeyEvent *event)
{
    // Ignore auto-repeat so a held key counts as one logical press (matches Scene's trigger
    // handling and avoids spacebar-pan churn on X11, where auto-repeat arrives as release/press
    // pairs).
    if (event->isAutoRepeat()) {
        QGraphicsView::keyPressEvent(event);
        return;
    }

    // A widget in the scene that holds the keyboard (the inline label editor) takes the space as text, not as pan
    const bool widgetHasKeyboard = scene() && scene()->focusItem() && scene()->focusItem()->isWidget();
    if ((event->key() == Qt::Key_Space) && !widgetHasKeyboard) {
        // Spacebar held = pan mode (same as middle-mouse drag), a common convention
        // in design tools; the flag is checked in mouseMoveEvent
        m_space = true;
        viewport()->setCursor(Qt::ClosedHandCursor);
        event->accept();
    }

    QGraphicsView::keyPressEvent(event);
}

void GraphicsView::keyReleaseEvent(QKeyEvent *event)
{
    // Ignore auto-repeat releases (X11 emits them mid-hold) so pan mode isn't dropped while the
    // spacebar is still physically held.
    if (event->isAutoRepeat()) {
        QGraphicsView::keyReleaseEvent(event);
        return;
    }

    if (event->key() == Qt::Key_Space) {
        m_space = false;
        viewport()->unsetCursor();
        event->accept();
    }

    QGraphicsView::keyReleaseEvent(event);
}

void GraphicsView::wheelEvent(QWheelEvent *event)
{
    const int zoomDirection = event->angleDelta().y();
    const QPoint cursor = event->position().toPoint();

    if (zoomDirection > 0 && canZoomIn()) {
        zoomToLevel(m_zoomLevel + 1, cursor);
        sentryBreadcrumb("ui", QStringLiteral("Zoom in: level %1").arg(m_zoomLevel));
    } else if (zoomDirection < 0 && canZoomOut()) {
        zoomToLevel(m_zoomLevel - 1, cursor);
        sentryBreadcrumb("ui", QStringLiteral("Zoom out: level %1").arg(m_zoomLevel));
    }

    event->accept();
}

void GraphicsView::setFastMode(const bool fastMode)
{
    // Fast mode disables expensive rendering hints to maintain frame rate when
    // the circuit is large or the machine is slow; used during active simulation
    setRenderHint(QPainter::Antialiasing, !fastMode);
    setRenderHint(QPainter::TextAntialiasing, !fastMode);
    setRenderHint(QPainter::SmoothPixmapTransform, !fastMode);
}

void GraphicsView::zoomIn()
{
    zoomToLevel(m_zoomLevel + 1, zoomPivot());
    sentryBreadcrumb("ui", QStringLiteral("Zoom in: level %1").arg(m_zoomLevel));
}

void GraphicsView::zoomOut()
{
    zoomToLevel(m_zoomLevel - 1, zoomPivot());
    sentryBreadcrumb("ui", QStringLiteral("Zoom out: level %1").arg(m_zoomLevel));
}

void GraphicsView::resetZoom()
{
    zoomToLevel(0, zoomPivot());
    sentryBreadcrumb("ui", QStringLiteral("Zoom reset"));
}

QPoint GraphicsView::zoomPivot() const
{
    // The cursor while it is over the view, as AnchorUnderMouse reads it, else the viewport's centre
    if (underMouse()) {
        return viewport()->mapFromGlobal(QCursor::pos());
    }
    return viewport()->rect().center();
}

void GraphicsView::zoomToLevel(const int level, const QPoint pivot)
{
    // The scene point under the pivot stays under it. The scale is the level's power of 1.25, so a level is always the
    // same scale however it was reached; the scene first grows over what the view will show, since Qt clamps the
    // scroll bars to the scene rect, and setTransform() pivots elsewhere (AnchorUnderMouse: the last mouse move's point,
    // or the last centre), so the view scrolls by however far the pinned point drifted from the pivot
    const QPointF pinned = mapToScene(pivot);
    const qreal scaleFactor = std::pow(1.25, level);
    if (auto *scene_ = qobject_cast<Scene *>(scene())) {
        scene_->growSceneOver(QRectF(pinned - (QPointF(pivot) / scaleFactor), QSizeF(viewport()->size()) / scaleFactor));
    }

    setTransform(QTransform::fromScale(scaleFactor, scaleFactor));
    m_zoomLevel = level;

    scrollByDrift(this, viewportTransform().map(pinned) - QPointF(pivot));
    emit zoomChanged();
}

void GraphicsView::scrollByDrift(QGraphicsView *view, const QPointF &drift)
{
    scrollBarBy(view->horizontalScrollBar(), view->isRightToLeft() ? -drift.x() : drift.x());
    scrollBarBy(view->verticalScrollBar(), drift.y());
}

void GraphicsView::zoomToFit()
{
    if (!scene()) {
        return;
    }

    // Fit the current selection if there is one (zoom-to-selection); otherwise the whole circuit.
    const auto selected = scene()->selectedItems();
    if (selected.isEmpty()) {
        fitTarget(circuitRect(), kMaxViewZoomLevel);
        return;
    }

    QRectF target;
    for (auto *item : selected) {
        // An element's outline, without what its body draws beyond it (a wireless node's indicator)
        const auto *element = qgraphicsitem_cast<Element *>(item);
        target |= element ? element->sceneOutlineRect() : item->sceneBoundingRect();
    }
    fitTarget(target, kMaxViewZoomLevel);
}

void GraphicsView::showWholeCircuit()
{
    if (!scene()) {
        return;
    }

    m_showWholeCircuitWhenShown = !isVisible();
    if (!m_showWholeCircuitWhenShown) {
        fitTarget(circuitRect(), 0);
    }
}

void GraphicsView::showEvent(QShowEvent *event)
{
    QGraphicsView::showEvent(event);

    if (m_showWholeCircuitWhenShown) {
        // Queued, because the window may still be giving its widgets their sizes
        QMetaObject::invokeMethod(this, [this] {
            if (m_showWholeCircuitWhenShown) {
                showWholeCircuit();
            }
        }, Qt::QueuedConnection);
    }
}

QRectF GraphicsView::circuitRect() const
{
    const auto *scene_ = qobject_cast<Scene *>(scene());
    return scene_ ? scene_->circuitBoundingRect() : scene()->itemsBoundingRect();
}

void GraphicsView::fitTarget(QRectF target, const int maxLevel)
{
    if (!target.isValid() || target.isEmpty()) {
        return;
    }

    // A little breathing room around the content.
    target.adjust(-16.0, -16.0, 16.0, 16.0);

    // fitInView gives the ideal continuous scale; snap it DOWN to the nearest discrete zoom step
    // so the whole target still fits (floor never overshoots the viewport) and the level ladder
    // stays consistent with zoomIn()/zoomOut()/canZoom*(). The step is clamped to the same range
    // those methods enforce.
    fitInView(target, Qt::KeepAspectRatio);
    const double fitScale = transform().m11();
    // Bounded before it is converted to int: a circuit wider than a double holds fits at no scale, a level of -infinity.
    const double fitLevel = std::floor(std::log(fitScale) / std::log(1.25));
    const int level = static_cast<int>(qBound<double>(kMinViewZoomLevel, fitLevel, maxLevel));

    resetTransform();
    const double scaleFactor = std::pow(1.25, level);
    scale(scaleFactor, scaleFactor);
    m_zoomLevel = level;

    // The view can't scroll past the scene rect, so make sure that there is room to centre the target.
    if (auto *scene_ = qobject_cast<Scene *>(scene())) {
        QRectF visible(QPointF(), QSizeF(viewport()->size()) / scaleFactor);
        visible.moveCenter(target.center());
        scene_->growSceneOver(visible);
    }
    centerOn(target.center());

    sentryBreadcrumb("ui", QStringLiteral("Zoom to fit: level %1").arg(m_zoomLevel));
    emit zoomChanged();
}
