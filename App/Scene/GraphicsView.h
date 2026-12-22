// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Extended QGraphicsView with zoom, pan, and fast-rendering modes.
 */

#pragma once

#include <QGraphicsView>
#include <QPointF>

/**
 * \class GraphicsView
 * \brief Extended QGraphicsView with enhanced navigation capabilities.
 *
 * GraphicsView extends the QGraphicsView class to provide additional
 * functionality for zooming, panning, and keyboard navigation. It includes
 * signals to notify when zoom operations occur and supports redirect zoom
 * mode for delegating zoom operations to parent components.
 */
class GraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    // --- Lifecycle ---

    /// Constructs the view with optional \a parent.
    explicit GraphicsView(QWidget *parent = nullptr);

    // --- Zoom ---

    /// Returns \c true if zooming in further is possible.
    bool canZoomIn() const;

    /// Returns \c true if zooming out further is possible.
    bool canZoomOut() const;

    /// Resets the view scale to 1:1.
    void resetZoom();

    /// Scales and centres the view so the whole circuit — or the current selection, if any —
    /// fits, snapping to the nearest discrete zoom step that still fits so the level ladder
    /// (canZoomIn()/zoomIn()/zoomOut()) stays consistent.
    void zoomToFit();

    /// Shows the whole circuit, for when a file has just been opened. Like zoomToFit(), but never
    /// enlarges it above 1:1. If the view isn't visible yet, its size isn't known, so this
    /// waits until it is shown.
    void showWholeCircuit();

    /// Increases the view magnification by one zoom step.
    void zoomIn();

    /// Decreases the view magnification by one zoom step.
    void zoomOut();

    // --- Scrolling ---

    /**
     * \brief Scrolls \a view by \a drift, how far a scene point it keeps still moved, in viewport pixels.
     * \details By whole pixels, as the scroll position is, and to the end of the range for a drift past it: an element
     * may be at any finite position, so \a drift need not fit in an int. A right-to-left view counts from the other end.
     */
    static void scrollByDrift(QGraphicsView *view, const QPointF &drift);

    // --- Settings ---

    /**
     * \brief Enables or disables fast rendering mode (disables antialiasing).
     * \param fastMode \c true to use fast (non-antialiased) rendering.
     */
    void setFastMode(const bool fastMode);

signals:
    /// Emitted whenever the zoom level changes.
    void zoomChanged();

protected:
    // --- Event handlers ---

    /// \reimp Runs a showWholeCircuit() that was waiting for the view to be shown.
    void showEvent(QShowEvent *event) override;
    /// \reimp Times each pass and feeds Scene::recordWirePaintPass() so wire
    /// antialiasing can adapt to the measured paint workload (see Scene).
    void paintEvent(QPaintEvent *event) override;
    /// \reimp Grows the scene over the new viewport before Qt lays it out, so the view never centres a smaller rect.
    void resizeEvent(QResizeEvent *event) override;

    void keyPressEvent(QKeyEvent *event) override;
    /// \reimp
    void keyReleaseEvent(QKeyEvent *event) override;
    /// \reimp
    void mouseMoveEvent(QMouseEvent *event) override;
    /// \reimp
    void mousePressEvent(QMouseEvent *event) override;
    /// \reimp
    void mouseReleaseEvent(QMouseEvent *event) override;
    /// \reimp
    void wheelEvent(QWheelEvent *event) override;

    // --- Members ---

    int m_zoomLevel = 0;        ///< Current zoom step (0 = 1:1, positive = zoomed in).

private:
    // --- Zoom ---

    /// Fits \a target in the view, with a zoom level of at most \a maxLevel.
    void fitTarget(QRectF target, int maxLevel);

    /// Returns the area that the whole circuit covers.
    QRectF circuitRect() const;

    /// The viewport point a zoom keeps still: the cursor while it is over the view, else the viewport's centre.
    QPoint zoomPivot() const;

    /// Zooms to \a level's scale, keeping the scene point under the viewport point \a pivot under it.
    void zoomToLevel(int level, QPoint pivot);

    // --- Members ---

    bool m_showWholeCircuitWhenShown = false; ///< True while showWholeCircuit() waits for the view to be shown.
    bool m_pan = false;    ///< True while the user is middle-click or space-drag panning.
    bool m_space = false;  ///< True while the space bar is held (enables pan mode).
    int m_panStartX = 0;   ///< Mouse X at the start of the current pan gesture.
    int m_panStartY = 0;   ///< Mouse Y at the start of the current pan gesture.
};
