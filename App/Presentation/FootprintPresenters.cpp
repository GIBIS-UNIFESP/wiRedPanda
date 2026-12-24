// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/FootprintPresenters.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPolygonF>
#include <QRectF>
#include <QSvgRenderer>

#include "App/Element/Element.h"
#include "App/Element/ElementAppearance.h"
#include "App/Presentation/PicturePresenters.h"

namespace FootprintPresentersDetail {

/// Returns the renderer of the truth table's icon, drawn as vectors so it stays crisp at any zoom. GUI-thread only.
QSvgRenderer &truthTableLogoRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Logic/truthtable-rotated.svg"));
    return renderer;
}

/// Draws a multiplexer's trapezoid between x = 22 and x = 42, from \a top to \a bottom: its narrow side, the right one
/// when \a narrowOnRight, is 8 shorter at each end than the other. The outline is dark, the inside white.
void drawTrapezoid(QPainter &painter, const qreal top, const qreal bottom, const bool narrowOnRight)
{
    const qreal left = narrowOnRight ? 0 : 8;
    const qreal right = narrowOnRight ? 8 : 0;

    painter.setBrush(QColor(38, 38, 38));
    painter.setPen(QPen(QColor(38, 38, 38), 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolygon(QPolygonF({
        {22, top + left}, {22, bottom - left}, {42, bottom - right}, {42, top + right},
    }));

    // The white inside lies 4 within the outline, 2 at the ends of the narrow side
    const qreal fillLeft = narrowOnRight ? 4 : 2;
    const qreal fillRight = narrowOnRight ? 2 : 4;
    painter.setBrush(QColor(252, 252, 252));
    painter.setPen(QPen(QColor(252, 252, 252), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolygon(QPolygonF({
        {26, top + left + fillLeft}, {26, bottom - left - fillLeft},
        {38, bottom - right - fillRight}, {38, top + right + fillRight},
    }));
}

} // namespace FootprintPresentersDetail

BodyShape FootprintPresenter::measure(const Element &element) const
{
    const QRectF footprint = element.renderBodyBounds();
    return {footprint, footprint.center()};
}

void FootprintPresenter::paintBody(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(context)
    const QRectF footprint = element.body().body;
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    // The footprint's top-left is negative where ports reach past the 64x64 square
    painter.translate(footprint.topLeft());
    paintFootprint(painter, element, QRectF(QPointF(), footprint.size()));
    painter.restore();
}

void MuxPresenter::paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const
{
    Q_UNUSED(element)
    FootprintPresentersDetail::drawTrapezoid(painter, 8, footprint.height() - 10, true);
}

void DemuxPresenter::paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const
{
    Q_UNUSED(element)
    FootprintPresentersDetail::drawTrapezoid(painter, 8, footprint.height() - 10, false);
}

void TruthTablePresenter::paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const
{
    painter.setRenderHints(QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);

    // Main body: mid-gray rounded rectangle inset 7 on each side, so the ports' connectors sit on top of the body's
    // border rather than floating in empty space
    painter.setBrush(QColor(126, 126, 126));
    painter.setPen(QPen(QColor(78, 78, 78), 0.5, Qt::SolidLine));
    const QRectF body(7, 0, footprint.width() - 14, footprint.height());
    painter.drawRoundedRect(body, 3, 3);

    // The table's icon at its native size, centred in the body. It is decoration, like the pin text of a picture, so it
    // is counter-oriented about its own centre (rotate outer, flip inner: the inverse of the item's Flip∘Rotate) and
    // reads upright at any orientation of the element
    QSvgRenderer &logo = FootprintPresentersDetail::truthTableLogoRenderer();
    QRectF logoRect(QPointF(), QSizeF(logo.defaultSize()));
    logoRect.moveCenter(body.center());
    painter.save();
    painter.translate(logoRect.center());
    painter.rotate(-element.rotation());
    painter.scale(element.isFlippedX() ? -1 : 1, element.isFlippedY() ? -1 : 1);
    painter.translate(-logoRect.center());
    logo.render(&painter, logoRect);
    painter.restore();

    // A strip along the bottom of the body as its shadow, for a subtle depth
    painter.setBrush(QColor(78, 78, 78));
    painter.drawRoundedRect(QRectF(body.left(), body.bottom() - 3, body.width(), 3), 3, 3);
}

BodyShape ICPresenter::measure(const Element &element) const
{
    const QRectF footprint = element.renderBodyBounds();
    const bool rendered = element.appearance().hasRenderPixmap();
    return {footprint, rendered ? footprint.center() : PicturePresenter::pictureRect(element).center()};
}

void ICPresenter::paintBody(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(context)
    element.drawBody(painter);
}
