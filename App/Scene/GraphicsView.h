// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Extended QGraphicsView with zoom, pan, and fast-rendering modes.
 */

#pragma once

#include <QGraphicsView>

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
    /// fills it, whether or not that is one of the steps of zoomIn() and zoomOut().
    void zoomToFit();

    /// Shows the whole circuit, for when a file has just been opened. Like zoomToFit(), but never
    /// enlarges it above 1:1. If the view isn't visible yet, its size isn't known, so this
    /// waits until it is shown. It runs again when the view is resized, until the user zooms
    /// or scrolls.
    void showWholeCircuit();

    /// Updates the texts to the current language.
    void retranslateUi();

    /// Increases the view magnification to the next zoom step.
    void zoomIn();

    /// Decreases the view magnification to the next zoom step.
    void zoomOut();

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

    /// \reimp Keeps the whole circuit in the view if that is what it shows.
    void resizeEvent(QResizeEvent *event) override;
    /// \reimp Runs a showWholeCircuit() that was waiting for the view to be shown.
    void showEvent(QShowEvent *event) override;
    /// \reimp Times each pass and feeds Scene::recordWirePaintPass() so wire
    /// antialiasing can adapt to the measured paint workload (see Scene).
    void paintEvent(QPaintEvent *event) override;

    /// \reimp Makes sure that Qt knows where the mouse is before any item asks.
    void enterEvent(QEnterEvent *event) override;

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

private:
    /// Returns the current zoom in steps: 0 is 1:1, and more is zoomed in. It is between two steps
    /// after a fit.
    double zoomLevel() const;

    /// Scales the view to \a level, or as near as the zoom goes.
    void setZoomLevel(double level);

    /// Fits \a target in the view, with a zoom level of at most \a maxLevel.
    void fitTarget(const QRectF &target, double maxLevel);

    /// Returns the area that the whole circuit covers.
    QRectF circuitRect() const;

    /// Returns the values of the scrollbars.
    QPoint scrollPosition() const;

    // --- Members ---

    bool m_showWholeCircuitWhenShown = false; ///< True while showWholeCircuit() waits for the view to be shown.
    QSize m_wholeCircuitSize;                 ///< Size of the view at the last showWholeCircuit(). Not valid before the first.
    QTransform m_wholeCircuitTransform;       ///< What that call set, to tell if the user has zoomed since then.
    QPoint m_wholeCircuitScroll;              ///< The same, to tell if the user has scrolled.
    bool m_pan = false;    ///< True while the user is middle-click or space-drag panning.
    bool m_space = false;  ///< True while the space bar is held (enables pan mode).
    int m_panStartX = 0;   ///< Mouse X at the start of the current pan gesture.
    int m_panStartY = 0;   ///< Mouse Y at the start of the current pan gesture.
};
