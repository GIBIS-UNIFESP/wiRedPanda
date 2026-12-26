// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Core/MinimapPlacement.h"

QRect MinimapPlacement::geometry(const QRect &area, const QSize &actualSize) const
{
    const bool atRight = corner == Qt::TopRightCorner || corner == Qt::BottomRightCorner;
    const bool atBottom = corner == Qt::BottomLeftCorner || corner == Qt::BottomRightCorner;

    QRect geometry(area.topLeft() + distance, actualSize);
    if (atRight) {
        geometry.moveRight(area.right() - distance.x());
    }
    if (atBottom) {
        geometry.moveBottom(area.bottom() - distance.y());
    }
    return movedInside(area, geometry);
}

void MinimapPlacement::setPosition(const QRect &area, const QRect &geometry)
{
    const int left = geometry.left() - area.left();
    const int top = geometry.top() - area.top();
    const int right = area.right() - geometry.right();
    const int bottom = area.bottom() - geometry.bottom();

    const bool atRight = right <= left;
    const bool atBottom = bottom <= top;
    corner = atBottom ? (atRight ? Qt::BottomRightCorner : Qt::BottomLeftCorner)
                      : (atRight ? Qt::TopRightCorner : Qt::TopLeftCorner);
    distance = QPoint(qMax(0, atRight ? right : left), qMax(0, atBottom ? bottom : top));
}

QRect MinimapPlacement::movedInside(const QRect &area, QRect geometry)
{
    // If it doesn't fit, its top left has to be visible: that is where the user can grab it
    geometry.moveRight(qMin(geometry.right(), area.right()));
    geometry.moveBottom(qMin(geometry.bottom(), area.bottom()));
    geometry.moveLeft(qMax(geometry.left(), area.left()));
    geometry.moveTop(qMax(geometry.top(), area.top()));
    return geometry;
}
