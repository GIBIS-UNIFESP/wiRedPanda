// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief AnnotationHandle: the small grip used to resize an annotation on the canvas.
 */

#pragma once

#include <functional>

#include <QGraphicsItem>

/**
 * \class AnnotationHandle
 * \brief A grip shown on a selected annotation, which reports how the user drags it.
 *
 * \details The handle doesn't move by itself. Its owner reacts to the callbacks, and places the
 * handle again after changing shape.
 */
class AnnotationHandle : public QGraphicsItem
{
public:
    enum { Type = QGraphicsItem::UserType + 5 };
    int type() const override { return Type; }

    explicit AnnotationHandle(QGraphicsItem *parent);

    std::function<void()> onPress;                       ///< The drag starts.
    std::function<void(const QPointF &scenePos)> onDrag; ///< The cursor moved to \a scenePos.
    std::function<void()> onRelease;                     ///< The drag ended.
    std::function<void()> onDoubleClick;                 ///< The handle was double-clicked.

    /// Draws a square instead of a circle, for handles that resize an area.
    void setSquare(const bool square) { m_square = square; }

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

private:
    bool m_dragging = false;
    bool m_square = false;
};
