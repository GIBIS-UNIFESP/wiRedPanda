// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/PicturePresenters.h"

#include <algorithm>
#include <array>
#include <memory>
#include <utility>

#include <QBrush>
#include <QColor>
#include <QCoreApplication>
#include <QFile>
#include <QHash>
#include <QPainter>
#include <QRectF>
#include <QRegularExpression>
#include <QSvgRenderer>
#include <QThread>
#include <QTransform>

#include "App/Element/Element.h"
#include "App/Element/ElementAppearance.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Wiring/Port.h"

namespace PicturePresentersDetail {

/// The box every segment's picture is drawn in, which the unlit display's picture shares.
constexpr QRectF segmentBox{0, 0, 64, 64};

/// The built-in dial, in whose coordinates the rotary's marks and arrow are drawn.
constexpr QRectF rotaryDial{0, 0, 64, 64};

/// A rotary position's mark, at the top position: a small pip sized to match the tick marks of the dial's artwork,
/// centred across the dial and near its rim rather than its hub, so it shows on the dial.
constexpr QRectF rotaryMark{30.2, 8.727, 3.6, 6.4};

/// What the arrow's picture paints of the dial, pointing to the top position.
constexpr QRectF rotaryArrow{23.7, 16.4, 16.6, 23.9};

/// The colours of the segments, in the order of Element::colorNameToIndex(): White, Red, Green, Blue, Purple.
constexpr std::array segmentColors{
    QColor(255, 255, 255), QColor(255, 0, 0), QColor(0, 255, 0), QColor(0, 0, 255), QColor(255, 0, 255),
};

/// Returns \a svgBytes with every solid fill colour replaced by \a color and each shape's fill-opacity kept: the
/// segment pictures are single shapes of one solid fill.
QByteArray recoloredSegmentSvg(const QByteArray &svgBytes, const QColor &color)
{
    static const QRegularExpression fillHex(QStringLiteral("fill:#[0-9a-fA-F]{6}"));
    QString svg = QString::fromUtf8(svgBytes);
    svg.replace(fillHex, QStringLiteral("fill:%1").arg(color.name()));
    return svg.toUtf8();
}

/// Returns the renderer of the segment picture at \a resourcePath in each of segmentColors, built the first time it is
/// asked for: a lit segment is drawn as vectors, crisp at any zoom. GUI-thread only.
const QList<std::shared_ptr<QSvgRenderer>> &segmentRenderers(const QString &resourcePath)
{
    Q_ASSERT(QCoreApplication::instance()->thread() == QThread::currentThread());

    static QHash<QString, QList<std::shared_ptr<QSvgRenderer>>> cache;
    if (const auto it = cache.constFind(resourcePath); it != cache.constEnd()) {
        return it.value();
    }

    QFile file(resourcePath);
    const QByteArray svgBytes = file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    QList<std::shared_ptr<QSvgRenderer>> renderers;
    renderers.reserve(static_cast<int>(segmentColors.size()));
    for (const QColor &color : segmentColors) {
        renderers.append(std::make_shared<QSvgRenderer>(recoloredSegmentSvg(svgBytes, color)));
    }
    return cache.insert(resourcePath, renderers).value();
}

/// Returns the renderer of the rotary's arrow, drawn as vectors so it stays crisp at any zoom. The arrow is a built-in
/// picture, never a custom one as the dial's can be, so one renderer serves every rotary. GUI-thread only.
QSvgRenderer &rotaryArrowRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Input/rotary_arrow.svg"));
    return renderer;
}

/// Returns the turn about \a centre that brings the top position to position \a port of \a positions, clockwise.
QTransform rotaryTurn(const QPointF centre, const int port, const int positions)
{
    QTransform turn;
    turn.translate(centre.x(), centre.y());
    turn.rotate(360. / positions * port);
    turn.translate(-centre.x(), -centre.y());
    return turn;
}

} // namespace PicturePresentersDetail

BodyShape PicturePresenter::measure(const Element &element) const
{
    const QRectF picture = pictureRect(element);
    return {picture, picture.center()};
}

void PicturePresenter::paintBody(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(context)
    if (const PictureVariant *picture = ElementPictures::instance().shown(element)) {
        ElementPictures::draw(painter, *picture);
    }
    paintOverlay(painter, element);
}

QRectF PicturePresenter::pictureRect(const Element &element)
{
    const PictureVariant *picture = ElementPictures::instance().shown(element);
    return picture ? QRectF(picture->pixmap.rect()) : QRectF();
}

void PicturePresenter::paintOverlay(QPainter &painter, const Element &element) const
{
    Q_UNUSED(painter)
    Q_UNUSED(element)
}

int LevelPresenter::pictureSlot(const Element &element) const
{
    return element.param<bool>(ParamId::On) ? 1 : 0;
}

int AudioPresenter::pictureSlot(const Element &element) const
{
    return element.param<bool>(ParamId::Playing) ? 1 : 0;
}

int LedPresenter::pictureSlot(const Element &element) const
{
    return element.param<int>(ParamId::Lit);
}

BodyShape RotaryPresenter::measure(const Element &element) const
{
    using namespace PicturePresentersDetail;

    // The mark has an outline 1 wide
    const QRectF painted = rotaryMark.adjusted(-0.5, -0.5, 0.5, 0.5).united(rotaryArrow);
    const QRectF picture = pictureRect(element);
    QRectF body = picture;
    for (int port = 0; port < element.outputSize(); ++port) {
        body = body.united(rotaryTurn(picture.center(), port, element.outputSize()).mapRect(painted));
    }
    return {body, picture.center()};
}

void RotaryPresenter::paintOverlay(QPainter &painter, const Element &element) const
{
    using namespace PicturePresentersDetail;

    // A mark for every position, evenly spaced around the dial from the top; the selected one gets the arrow over it
    const QPointF centre = pictureRect(element).center();
    const int selected = element.param<int>(ParamId::Position);
    for (int port = 0; port < element.outputSize(); ++port) {
        painter.save();
        painter.setTransform(rotaryTurn(centre, port, element.outputSize()), true);

        // The off-white of the dial's artwork, so the marks blend into it
        painter.setBrush(QBrush(QColor(255, 246, 213)));
        painter.drawRect(rotaryMark);
        if (port == selected) {
            rotaryArrowRenderer().render(&painter, rotaryDial);
        }
        painter.restore();
    }
}

SegmentDisplayPresenter::SegmentDisplayPresenter(QList<int> segments)
    : m_segments(std::move(segments))
{
}

BodyShape SegmentDisplayPresenter::measure(const Element &element) const
{
    const QRectF picture = pictureRect(element);
    return {picture.united(PicturePresentersDetail::segmentBox), picture.center()};
}

void SegmentDisplayPresenter::paintOverlay(QPainter &painter, const Element &element) const
{
    using namespace PicturePresentersDetail;

    // A lit segment is the built-in one whatever picture the display shows
    Q_ASSERT_X(m_segments.size() == element.inputSize(), "SegmentDisplayPresenter::paintOverlay()",
               "a display's inputs are fixed, one for each segment of its table");
    const int color = Element::colorNameToIndex(element.color());
    const QStringList &pictures = element.appearance().defaultAppearances();
    const int inputs = std::min(static_cast<int>(m_segments.size()), element.inputSize());
    for (int input = 0; input < inputs; ++input) {
        if (element.inputPort(input)->status() == Status::Active) {
            segmentRenderers(pictures.at(m_segments.at(input))).at(color)->render(&painter, segmentBox);
        }
    }
}

BodyShape TextPresenter::measure(const Element &element) const
{
    const QRectF picture = pictureRect(element);
    return {picture.united(element.childrenBoundingRect()), picture.center()};
}
