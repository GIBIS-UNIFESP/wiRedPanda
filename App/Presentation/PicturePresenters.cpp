// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/PicturePresenters.h"

#include <algorithm>
#include <array>
#include <memory>
#include <optional>
#include <utility>

#include <QBrush>
#include <QColor>
#include <QCoreApplication>
#include <QFile>
#include <QFont>
#include <QHash>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QPointF>
#include <QRectF>
#include <QRegularExpression>
#include <QSvgRenderer>
#include <QTextLayout>
#include <QThread>
#include <QTransform>

#include "App/Core/ThemeManager.h"
#include "App/Element/Element.h"
#include "App/Element/ElementAppearance.h"
#include "App/Element/ElementColour.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Presentation/LabelMetrics.h"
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

/// The colours of the segments, in the order of ElementColour::names(): White, Red, Green, Blue, Purple.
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

/// The waves that mark a wireless node, in \a color. Each color, of which a theme has one for each level, is drawn once.
/// GUI-thread only.
const QPixmap &wirelessWaves(const QColor &color)
{
    Q_ASSERT(QCoreApplication::instance()->thread() == QThread::currentThread());

    static QHash<QRgb, QPixmap> drawn;
    QPixmap &waves = drawn[color.rgba()];
    if (waves.isNull()) {
        // Three quarter circles around a dot at the lower left
        QByteArray svg = R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16">
<circle cx="1.5" cy="14.5" r="1.5" fill="COLOR"/>
<g fill="none" stroke="COLOR" stroke-width="1.5" stroke-linecap="round">
<path d="M1.5,11 A3.5,3.5 0 0 1 5,14.5"/>
<path d="M1.5,7 A7.5,7.5 0 0 1 9,14.5"/>
<path d="M1.5,3 A11.5,11.5 0 0 1 13,14.5"/>
</g></svg>)";
        svg.replace("COLOR", color.name().toUtf8());
        waves = QPixmap(20, 20);
        waves.fill(Qt::transparent);
        QPainter painter(&waves);
        QSvgRenderer(svg).render(&painter);
    }
    return waves;
}

/// The place of the waves: over the port that \a mode does away with, on the right of a Tx and on the left of an Rx.
/// None for a node that is not wireless.
QRectF wavesRect(const WirelessMode mode)
{
    return (mode == WirelessMode::None) ? QRectF() : QRectF((mode == WirelessMode::Tx) ? 30 : -18, -6, 20, 20);
}

/// The color of a wire at \a level in \a theme.
QColor wireColor(const Status level, const ThemeAttributes &theme)
{
    switch (level) {
    case Status::Active:   return theme.m_connectionActive;
    case Status::Inactive: return theme.m_connectionInactive;
    case Status::Error:    return theme.m_connectionError;
    case Status::Unknown:  break;
    }
    return theme.m_connectionUnknown;
}

/// What an empty Text says to do with it, in the current language.
QString textHint()
{
    return QCoreApplication::translate("Text", "Double-click to add text").replace(u'\n', QChar::LineSeparator);
}

/// The hint laid out, in italics to tell it from a label.
struct HintLayout {
    HintLayout()
    {
        font.setItalic(true);
        layout.setFont(font);
        layout.setText(textHint());
        box = LabelMetrics::layOut(layout).translated(place);
    }

    static constexpr QPointF place{0, 64}; ///< Where the label goes that it stands in for.
    QFont font;
    QTextLayout layout;
    QRectF box; ///< The space it takes there.
};

} // namespace PicturePresentersDetail

BodyShape PicturePresenter::measure(const Element &element) const
{
    const QRectF picture = pictureRect(element);
    return {picture, picture.center()};
}

void PicturePresenter::paintBody(QPainter &painter, const Element &element, const BodyContext &context) const
{
    if (const PictureVariant *picture = ElementPictures::instance().shown(element, context.theme.theme())) {
        ElementPictures::draw(painter, *picture);
    }
    paintOverlay(painter, element, context);
}

AppearanceKey PicturePresenter::appearanceKey(const Element &element) const
{
    // No type: a picture looks the same whichever type shows it
    AppearanceKey key;
    const std::optional<ShownPicture> picture = ElementPictures::instance().shownPicture(element);
    if (!picture) {
        return key;
    }
    key.picture = picture->id;
    if (picture->oriented) {
        key.setOrientation(element);
    }
    return key;
}

QRectF PicturePresenter::pictureRect(const Element &element)
{
    // In whichever theme: both pictures are of one size
    const PictureVariant *picture = ElementPictures::instance().shown(element, Theme::Light);
    return picture ? QRectF(picture->pixmap.rect()) : QRectF();
}

void PicturePresenter::paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(painter)
    Q_UNUSED(element)
    Q_UNUSED(context)
}

int LevelPresenter::pictureSlot(const Element &element) const
{
    return element.param<bool>(ParamId::On) ? 1 : 0;
}

int AudioPresenter::pictureSlot(const Element &element) const
{
    return element.param<bool>(ParamId::Playing) ? 1 : 0;
}

LabelPlacement AudioPresenter::label(const Element &element) const
{
    // Halfway down the 64x64 body, on its right, where no port is
    Q_UNUSED(element)
    return {.anchor = {64, 34}};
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

AppearanceKey RotaryPresenter::appearanceKey(const Element &element) const
{
    // The marks around the dial, and which of them the arrow is on
    const auto marks = static_cast<quint32>(element.outputSize());
    const auto position = static_cast<quint32>(element.param<int>(ParamId::Position));
    AppearanceKey key = PicturePresenter::appearanceKey(element);
    key.type = element.elementType();
    key.state = (position << 16) | marks;
    return key;
}

void RotaryPresenter::paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(context)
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

AppearanceKey SegmentDisplayPresenter::appearanceKey(const Element &element) const
{
    AppearanceKey key = PicturePresenter::appearanceKey(element);
    for (int segment = 0; segment < std::min(int(m_segments.size()), element.inputSize()); ++segment) {
        const bool lit = (element.inputPort(segment)->status() == Status::Active);
        key.state |= lit ? (1U << segment) : 0U;
    }
    if (key.state == 0) {
        // Nothing is drawn over the picture, so neither the type nor the colour shows
        return key;
    }
    // The colour goes above the segments' bits, one for each input
    key.type = element.elementType();
    key.state |= static_cast<quint32>(ElementColour::indexOf(element.param<QString>(ParamId::Colour))) << m_segments.size();
    return key;
}

void SegmentDisplayPresenter::paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const
{
    Q_UNUSED(context)
    using namespace PicturePresentersDetail;

    // A lit segment is the built-in one whatever picture the display shows
    Q_ASSERT_X(m_segments.size() == element.inputSize(), "SegmentDisplayPresenter::paintOverlay()",
               "a display's inputs are fixed, one for each segment of its table");
    const int color = ElementColour::indexOf(element.param<QString>(ParamId::Colour));
    const QStringList &pictures = element.appearance().defaultAppearances();
    const int inputs = std::min(static_cast<int>(m_segments.size()), element.inputSize());
    for (int input = 0; input < inputs; ++input) {
        if (element.inputPort(input)->status() == Status::Active) {
            segmentRenderers(pictures.at(m_segments.at(input))).at(color)->render(&painter, segmentBox);
        }
    }
}

BodyShape NodePresenter::measure(const Element &element) const
{
    BodyShape shape = PicturePresenter::measure(element);
    shape.decoration = PicturePresentersDetail::wavesRect(WirelessMode(element.param<int>(ParamId::Wireless)));
    return shape;
}

AppearanceKey NodePresenter::appearanceKey(const Element &element) const
{
    AppearanceKey key = PicturePresenter::appearanceKey(element);
    const auto mode = static_cast<WirelessMode>(element.param<int>(ParamId::Wireless));
    if (mode == WirelessMode::None) {
        return key;
    }
    // An indicator is placed by the mode and coloured by the level it carries, which is negative when it is unknown
    const auto carried = static_cast<quint8>(element.param<int>(ParamId::Carried));
    key.type = element.elementType();
    key.state = (static_cast<quint32>(carried) << 8) | static_cast<quint32>(mode);
    return key;
}

LabelPlacement NodePresenter::label(const Element &element) const
{
    // A node is 32x32
    Q_UNUSED(element)
    return {.anchor = {0, 32}};
}

void NodePresenter::paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const
{
    using namespace PicturePresentersDetail;

    const WirelessMode mode{element.param<int>(ParamId::Wireless)};
    if (mode == WirelessMode::None) {
        return;
    }
    const Status carried{element.param<int>(ParamId::Carried)};
    const QRectF waves = wavesRect(mode);

    painter.save();
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
    painter.translate(waves.topLeft());
    if (mode == WirelessMode::Rx) {
        // They come in from the left: the same picture, mirrored in its place
        painter.translate(waves.width(), 0);
        painter.scale(-1, 1);
    }
    painter.drawPixmap(0, 0, wirelessWaves(wireColor(carried, context.theme)));
    painter.restore();
}

BodyShape TextPresenter::measure(const Element &element) const
{
    // With the hint's place even while there is a label, whose text may be short
    const PicturePresentersDetail::HintLayout hint;
    BodyShape shape = PicturePresenter::measure(element);
    shape.body |= element.labelBoundingRect();
    shape.body |= hint.box;
    return shape;
}

AppearanceKey TextPresenter::appearanceKey(const Element &element) const
{
    // The label is an item of its own; the hint that stands in for an empty one is in the body
    AppearanceKey key = PicturePresenter::appearanceKey(element);
    if (element.label().isEmpty()) {
        key.type = element.elementType();
        key.text = PicturePresentersDetail::textHint();
    }
    return key;
}

void TextPresenter::paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const
{
    if (!element.label().isEmpty()) {
        return;
    }
    // Fainter than a label, so that it does not pass for one
    QColor color = context.theme.m_elementLabelColor;
    color.setAlpha(140);

    const PicturePresentersDetail::HintLayout hint;
    painter.save();
    painter.setFont(hint.font);
    painter.setPen(color);
    painter.setBrush(Qt::NoBrush);
    hint.layout.draw(&painter, hint.place);
    painter.restore();
}
