// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Where the user wants the minimap.
 */

#pragma once

#include <QPoint>
#include <QRect>
#include <QSize>

/**
 * \brief The place of the minimap, from the nearest corner of the area where it can be.
 * \details The distance to that corner stays the same when the area gets another size. The default
 * is the bottom right corner, with the usual size.
 */
struct MinimapPlacement
{
    Qt::Corner corner = Qt::BottomRightCorner;
    QPoint distance; ///< From that corner of the area to the same corner of the minimap. Never negative.
    QSize size;      ///< Not valid if the user never resized the minimap: it has its usual size.

    /// Returns this place in \a area for a minimap of \a actualSize.
    QRect geometry(const QRect &area, const QSize &actualSize) const;

    /// Sets the corner and the distance to the ones of a minimap that is at \a geometry in \a area.
    void setPosition(const QRect &area, const QRect &geometry);

    /// Returns \a geometry moved as little as possible to be in \a area.
    static QRect movedInside(const QRect &area, QRect geometry);

    bool operator==(const MinimapPlacement &other) const = default;
};
