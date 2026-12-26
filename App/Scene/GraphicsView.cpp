// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/GraphicsView.h"

#include <cmath>

#include <QApplication>
#include <QDebug>
#include <QElapsedTimer>
#include <QEnterEvent>
#include <QGraphicsItem>
#include <QKeyEvent>
#include <QScrollBar>

#include "App/Core/SentryHelpers.h"
#include "App/Scene/Scene.h"

namespace {
// Zoom step ladder (factor 1.25 per step). The range is deliberately asymmetric: elements
// stay useful when tiny, so we allow far more zoom-out than in.
constexpr int kMaxViewZoomLevel = 7;   ///< 1.25^7 ≈ 4.8× — close enough to wire small ports/pins.
constexpr int kMinViewZoomLevel = -9;  ///< 0.8^9 ≈ 0.13× — below this the grid dots merge.
} // namespace

GraphicsView::GraphicsView(QWidget *parent)
    : QGraphicsView(parent)
{
    retranslateUi();

    setAcceptDrops(true);
    // MouseTracking is needed so the scene receives mouseMoveEvents even when
    // no button is pressed (required for wire-routing cursor feedback)
    setMouseTracking(true);

    // AnchorUnderMouse keeps the point under the cursor fixed during zoom/resize,
    // giving the intuitive "zoom into where you're looking" behavior
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    // MinimalViewport mode repaints each dirty item's rect individually rather than
    // merging them into one large bounding rect, reducing pixel fill when changed
    // items are spread across the scene.
    setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);

    setCacheMode(QGraphicsView::CacheBackground);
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

void GraphicsView::enterEvent(QEnterEvent *event)
{
    QGraphicsView::enterEvent(event);

    // From version 6.9 on, Qt crashes if the item under the mouse loses its cursor before the view has had any
    // mouse event: QGraphicsViewPrivate::lastMouseEvent is read while it's still empty. This happens when a
    // window opens under a mouse that doesn't move, and a text is edited in it.
    QMouseEvent move(QEvent::MouseMove, viewport()->mapFromGlobal(event->globalPosition()), event->globalPosition(),
                     Qt::NoButton, Qt::NoButton, event->modifiers());
    QGraphicsView::mouseMoveEvent(&move);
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
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - (event->pos().x() - m_panStartX));
        verticalScrollBar()->setValue(verticalScrollBar()->value() - (event->pos().y() - m_panStartY));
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

    const auto *circuit = qobject_cast<Scene *>(scene());
    if (event->key() == Qt::Key_Space && !(circuit && circuit->isInlineEditing())) {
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
    bool zoomed = false;

    if (zoomDirection > 0 && canZoomIn()) {
        zoomIn();
        zoomed = true;
    } else if (zoomDirection < 0 && canZoomOut()) {
        zoomOut();
        zoomed = true;
    }

    // AnchorUnderMouse handles the scale transform, but scroll bars may shift after
    // the scale is applied; centerOn() corrects any residual drift so the scene point
    // that was under the cursor before the wheel event remains under it afterwards.
    if (zoomed) {
        centerOn(mapToScene(event->position().toPoint()));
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
    // 1.25 and 0.8 are reciprocals (1/1.25 == 0.8) so zoom-in then zoom-out
    // returns to exactly the original scale without floating-point drift
    scale(1.25, 1.25);
    ++m_zoomLevel;
    sentryBreadcrumb("ui", QStringLiteral("Zoom in: level %1").arg(m_zoomLevel));
    emit zoomChanged();
}

void GraphicsView::zoomOut()
{
    scale(0.8, 0.8);
    m_zoomLevel--;
    sentryBreadcrumb("ui", QStringLiteral("Zoom out: level %1").arg(m_zoomLevel));
    emit zoomChanged();
}

void GraphicsView::resetZoom()
{
    resetTransform();
    m_zoomLevel = 0;
    sentryBreadcrumb("ui", QStringLiteral("Zoom reset"));
    emit zoomChanged();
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
        target |= item->sceneBoundingRect();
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
        m_wholeCircuitSize = size();
        m_wholeCircuitTransform = transform();
        m_wholeCircuitScroll = scrollPosition();
    }
}

void GraphicsView::retranslateUi()
{
    setAccessibleName(tr("Circuit canvas"));
    setWhatsThis(tr("The circuit canvas. Drag elements here from the palette to build a "
                     "circuit, drag between ports to wire them together, and drag a "
                     "selection to move it."));
}

QPoint GraphicsView::scrollPosition() const
{
    return {horizontalScrollBar()->value(), verticalScrollBar()->value()};
}

void GraphicsView::resizeEvent(QResizeEvent *event)
{
    // The size of the whole view, because the scrollbars that a new zoom shows or hides resize the viewport
    const bool keepWhole = m_wholeCircuitSize.isValid() && m_wholeCircuitSize != size()
                           && m_wholeCircuitTransform == transform() && m_wholeCircuitScroll == scrollPosition();

    QGraphicsView::resizeEvent(event);

    if (keepWhole) {
        showWholeCircuit();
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
    const int level = qBound(kMinViewZoomLevel, static_cast<int>(std::floor(std::log(fitScale) / std::log(1.25))), maxLevel);

    resetTransform();
    const double scaleFactor = std::pow(1.25, level);
    scale(scaleFactor, scaleFactor);
    m_zoomLevel = level;

    // The view can't scroll past the scene rect, so make sure that there is room to centre the
    // target. The margin keeps the scrollbars usable: see Scene::resizeScene().
    constexpr qreal margin = 100.0;
    QRectF visible(QPointF(), QSizeF(viewport()->size()) / scaleFactor);
    visible.moveCenter(target.center());
    scene()->setSceneRect(scene()->sceneRect().united(visible.adjusted(-margin, -margin, margin, margin)));
    centerOn(target.center());

    sentryBreadcrumb("ui", QStringLiteral("Zoom to fit: level %1").arg(m_zoomLevel));
    emit zoomChanged();
}
