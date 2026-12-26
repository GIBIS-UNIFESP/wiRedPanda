// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QEnterEvent>
#include <QPixmap>
#include <QRect>
#include <QTimer>
#include <QWidget>

#include "App/Core/MinimapPlacement.h"

class Scene;
class GraphicsView;
class QPainter;

class MinimapWidget : public QWidget
{
    Q_OBJECT

    friend class TestMinimapWidget;

public:
    explicit MinimapWidget(Scene *scene, GraphicsView *view, QWidget *parent = nullptr);

    QSize sizeHint() const override;

    /// Tells the minimap where the canvas is in its parent. It stays at the same distance from its
    /// corner, as far as the canvas allows.
    void setCanvas(const QRect &canvas);

    /// Sets where the user wants the minimap, in place of what setOldGeometry() has set.
    void setPlacement(const MinimapPlacement &placement);

    /// Sets the place that an older version saved, see Settings::oldMinimapGeometry(). It becomes
    /// a MinimapPlacement in the first canvas that the user sees.
    void setOldGeometry(const QRect &geometry);

    /// Updates the texts to the current language.
    void retranslateUi();

public slots:
    void invalidateCache();
    void onThrottleTimeout();
    void updateOverlay();

signals:
    /// The user has given the minimap another place or size. Emitted at the end of the drag.
    void placementChanged(const MinimapPlacement &placement);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override; // swallow wheel events so main view doesn't zoom
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    enum class ResizeMode {
        None,
        Top,
        Bottom,
        Left,
        Right,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };

    Scene *m_scene = nullptr;
    GraphicsView *m_view = nullptr;
    QPixmap m_cache;           ///< cached rendering of the scene for fast repaints
    bool m_cacheDirty = true;  ///< whether cache needs to be regenerated
    QRectF m_cacheSrc;         ///< source rect the cache was rendered from; a change invalidates it
    bool m_dragging = false;
    bool m_resizing = false;
    bool m_moving = false;
    QPoint m_dragStart;      ///< where the mouse was when the user grabbed a handle, on the screen
    QRect m_dragGeometry;    ///< geometry at that moment
    QRect m_canvas;          ///< see setCanvas()
    MinimapPlacement m_placement;
    QRect m_oldGeometry;     ///< see setOldGeometry(); not valid once it's converted
    ResizeMode m_resizeMode = ResizeMode::None;
    ResizeMode m_hoverResizeMode = ResizeMode::None; ///< handle under the cursor, when not dragging
    bool m_hoverMoveHandle = false;                  ///< move strip under the cursor, when not dragging
    QTimer m_throttle;        ///< throttle timer to limit redraws

    // Compute mapping parameters used by both paint and mouse handling.
    bool computeTransform(QRectF &srcOut, double &scaleOut, double &dxOut, double &dyOut, double &usedWOut, double &usedHOut) const;
    QPointF widgetToScene(const QPointF &p) const;

    // Edge/corner resize handles.
    ResizeMode resizeModeAt(const QPoint &pos) const;
    Qt::CursorShape cursorForResizeMode(ResizeMode mode) const;

    // Move handle: a strip along the top of the widget, dragged to reposition it freely.
    QRect moveHandleRect() const;
    bool isMoveHandle(const QPoint &pos) const;

    // A drag of one of the handles.
    void startHandleDrag(QMouseEvent *event);
    void dragHandleTo(const QPoint &globalPos);

    /// Part of the canvas where the minimap can be: all but a margin.
    QRect area() const;
    /// Puts the minimap where the user wants it, as far as the canvas allows.
    void applyPlacement();

    // Cursor + hover-highlight state for the handles at pos, shared by mouseMoveEvent()
    // and enterEvent() (and called directly by tests, since it takes a plain QPoint).
    void updateHoverState(const QPoint &pos);

    // Visual affordances painted so the handles are discoverable without hovering first.
    void drawMoveHandle(QPainter &painter) const;
    void drawResizeGrips(QPainter &painter) const;
};
