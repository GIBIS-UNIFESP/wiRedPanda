// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The font of the labels, and the room a text takes in it.
 */

#pragma once

#include <QRectF>
#include <QSizeF>

class QFont;
class QString;
class QTextLayout;

/// The font of the labels, and texts laid out as QGraphicsSimpleTextItem, which draws the labels, lays them out.
namespace LabelMetrics {

/// The labels' font: bold, of the platform's own sans-serif family.
const QFont &font();

/// Gives \a layout its lines, one below the other from the origin, and returns the rectangle they fill.
QRectF layOut(QTextLayout &layout);

/// The room \a text takes in font(), each line feed in it ending a line; empty for no text.
QSizeF size(const QString &text);

} // namespace LabelMetrics
