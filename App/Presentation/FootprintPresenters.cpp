// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/FootprintPresenters.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QSvgRenderer>

#include "App/Element/Element.h"

namespace FootprintPresentersDetail {

/// Returns the renderer of the truth table's icon, drawn as vectors so it stays crisp at any zoom. GUI-thread only.
QSvgRenderer &truthTableLogoRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Logic/truthtable-rotated.svg"));
    return renderer;
}

/// Returns the renderer of the IC's mascot, drawn as vectors so it stays crisp at any zoom. GUI-thread only.
QSvgRenderer &icLogoRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Logic/ic-panda2.svg"));
    return renderer;
}

/// Draws \a element's body in \a footprint as a DIP package of colour \a fill outlined in \a outline, with \a logo in
/// the middle and a shadow along the bottom. Leaves the painter with the outline's pen and brush.
void drawPackage(QPainter &painter, const Element &element, const QRectF &footprint, const QColor &fill,
                 const QColor &outline, QSvgRenderer &logo)
{
    painter.setRenderHints(QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);

    // A rounded rectangle inset 7 on each side, so the ports' connectors sit on top of the body's border rather than
    // floating in empty space
    painter.setBrush(fill);
    painter.setPen(QPen(outline, 0.5, Qt::SolidLine));
    const QRectF body(7, 0, footprint.width() - 14, footprint.height());
    painter.drawRoundedRect(body, 3, 3);

    // The logo at its native size, centred in the body. It is decoration, like the pin text of a picture, so it is
    // counter-oriented about its own centre (rotate outer, flip inner: the inverse of the item's Flip∘Rotate) and reads
    // upright at any orientation of the element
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
    painter.setBrush(outline);
    painter.drawRoundedRect(QRectF(body.left(), body.bottom() - 3, body.width(), 3), 3, 3);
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

/// A label's place below a package, which reaches as far down as its ports need, in from its left side.
QPointF belowTheFootprint(const Element &element)
{
    return {30, element.renderBodyBounds().bottom() + 5};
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

AppearanceKey FootprintPresenter::appearanceKey(const Element &element) const
{
    const QRectF body = element.body().body;
    AppearanceKey key;
    key.type = element.elementType();
    key.footprint = {body.x(), body.y(), body.width(), body.height()};
    return key;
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

AppearanceKey TruthTablePresenter::appearanceKey(const Element &element) const
{
    // Its icon stays upright
    AppearanceKey key = FootprintPresenter::appearanceKey(element);
    key.setOrientation(element);
    return key;
}

LabelPlacement TruthTablePresenter::label(const Element &element) const
{
    return {.anchor = FootprintPresentersDetail::belowTheFootprint(element)};
}

void TruthTablePresenter::paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const
{
    using namespace FootprintPresentersDetail;
    drawPackage(painter, element, footprint, QColor(126, 126, 126), QColor(78, 78, 78), truthTableLogoRenderer());
}

AppearanceKey ICPresenter::appearanceKey(const Element &element) const
{
    // The mascot stays upright, and an embedded circuit's package is of another colour
    AppearanceKey key = FootprintPresenter::appearanceKey(element);
    key.setOrientation(element);
    key.state = element.isEmbedded() ? 1 : 0;
    return key;
}

LabelPlacement ICPresenter::label(const Element &element) const
{
    return {.anchor = FootprintPresentersDetail::belowTheFootprint(element), .rotation = 90};
}

void ICPresenter::paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const
{
    using namespace FootprintPresentersDetail;

    const bool embedded = element.isEmbedded();
    const QColor outline = embedded ? QColor(58, 82, 110) : QColor(78, 78, 78);
    drawPackage(painter, element, footprint, embedded ? QColor(90, 126, 160) : QColor(126, 126, 126), outline,
                icLogoRenderer());

    // The pin-1 notch of a DIP package, the lower half of a circle at the middle of the top (Qt's angles are in
    // sixteenths of a degree), in the outline's colour as the shadow was
    painter.drawChord(QRectF(25, -12, 24, 24), 0, -180 * 16);
}
