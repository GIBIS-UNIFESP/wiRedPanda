// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/AnnotationHandle.h"

#include <QGraphicsSceneMouseEvent>
#include <QPainter>

#include "App/Core/ThemeManager.h"

namespace {

constexpr qreal kRadius = 5.0;     ///< Size of the drawn circle or square.
constexpr qreal kGrabRadius = 9.0; ///< Size of the area that reacts to the mouse.

} // namespace

AnnotationHandle::AnnotationHandle(QGraphicsItem *parent)
    : QGraphicsItem(parent)
{
    setAcceptedMouseButtons(Qt::LeftButton);
    setZValue(1);
    setVisible(false);
}

QRectF AnnotationHandle::boundingRect() const
{
    return {-kGrabRadius, -kGrabRadius, 2 * kGrabRadius, 2 * kGrabRadius};
}

void AnnotationHandle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    const auto &theme = ThemeManager::attributes();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(theme.m_sceneBgBrush);
    painter->setPen(QPen(theme.m_selectionPen, 2));
    if (m_square) {
        painter->drawRoundedRect(QRectF(-kRadius, -kRadius, 2 * kRadius, 2 * kRadius), 2, 2);
    } else {
        painter->drawEllipse(QPointF(), kRadius, kRadius);
    }
}

void AnnotationHandle::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    event->accept();
    m_dragging = true;
    if (onPress) {
        onPress();
    }
}

void AnnotationHandle::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_dragging && onDrag) {
        onDrag(event->scenePos());
    }
}

void AnnotationHandle::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event)
    if (m_dragging && onRelease) {
        onRelease();
    }
    m_dragging = false;
}

void AnnotationHandle::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    event->accept();
    if (onDoubleClick) {
        onDoubleClick();
    }
}
