// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/Arrow.h"

#include <algorithm>
#include <cmath>

#include <QLineF>
#include <QMetaEnum>
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QTransform>

#include "App/Core/Constants.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"

template<>
struct ElementInfo<Arrow> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::Arrow,
        .group = ElementGroup::Other,
        .hasColors = true,
        .hasLabel = true,
        .rotatesGraphic = false,
    };
    static_assert(validate(constraints));

    static ElementMetadata metadata()
    {
        auto meta = metadataFromConstraints(constraints);
        meta.pixmapPath = []{ return QStringLiteral(":/Components/Misc/arrow.svg"); };
        meta.titleText = QT_TRANSLATE_NOOP("Arrow", "ARROW");
        meta.translatedName = QT_TRANSLATE_NOOP("Arrow", "Arrow");
        meta.trContext = "Arrow";
        // The element draws itself and never shows this image. The list is part of the file
        // format, which has one entry for this type.
        meta.defaultAppearances = QStringList({":/Components/Misc/arrow.svg"});
        // Arrow is decorative and excluded from simulation.
        return meta;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementMetadata's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementMetadataRegistry::registerMetadata(metadata());
        ElementFactory::registerCreator(constraints.type, [] { return new Arrow(); });
        return true;
    }();
};

namespace {

constexpr qreal kEndStep = Constants::gridSize / 2; ///< The ends are dragged in steps of this size.
constexpr qreal kThickness = 2.5;
constexpr qreal kHeadLength = 14.0;
constexpr qreal kHeadHalfWidth = 5.5;
constexpr qreal kGripWidth = 14.0;    ///< Width of the area around the line where it can be held.
constexpr qreal kHandleRoom = 7.0;    ///< Left free at the ends while the handles are there.
constexpr qreal kLabelDistance = 6.0; ///< Between the line and its label.
constexpr qreal kMaxOffset = 20000.0;

/// Position of the start in local coordinates, for arrows made or moved in this version.
constexpr QPointF kStart(0, 32);

// The line of older versions, with a position in the corner of a 64 px body
constexpr QPointF kOldLineStart(6.4, 32);
constexpr QPointF kOldLineEnd(57.6, 32);

bool isUsable(const QPointF &start, const QPointF &end)
{
    const auto valid = [](const QPointF &p) {
        return std::isfinite(p.x()) && std::isfinite(p.y()) && std::abs(p.x()) <= kMaxOffset && std::abs(p.y()) <= kMaxOffset;
    };
    return valid(start) && valid(end) && QLineF(start, end).length() >= Arrow::kMinLength;
}

} // namespace

Arrow::Arrow(QGraphicsItem *parent)
    : GraphicElement(ElementType::Arrow, parent)
{
    // Drawn from vectors in a few calls, and a pixmap of it could be very large
    setCacheMode(QGraphicsItem::NoCache);

    m_startHandle = createHandle(true);
    m_endHandle = createHandle(false);
    updateTheme();
    updateLayout();
}

AnnotationHandle *Arrow::createHandle(const bool atStart)
{
    auto *handle = new AnnotationHandle(this);
    handle->setCursor(Qt::CrossCursor);

    handle->onPress = [this] {
        m_startBeforeDrag = sceneStart();
        m_endBeforeDrag = sceneEnd();
        m_stateBeforeDrag.clear();
        QDataStream stream(&m_stateBeforeDrag, QIODevice::WriteOnly);
        Serialization::writePandaHeader(stream);
        save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    };
    handle->onDrag = [this, atStart](const QPointF &scenePos) {
        // The other end stays exactly where it is, also when it is not on the grid
        atStart ? setSceneEnds(snapped(scenePos), m_endBeforeDrag) : setSceneEnds(m_startBeforeDrag, snapped(scenePos));
    };
    handle->onRelease = [this] {
        if (sceneStart() != m_startBeforeDrag || sceneEnd() != m_endBeforeDrag) {
            emit editedOnCanvas(this, m_stateBeforeDrag);
        }
    };
    return handle;
}

QPointF Arrow::snapped(const QPointF &scenePos)
{
    return {std::round(scenePos.x() / kEndStep) * kEndStep, std::round(scenePos.y() / kEndStep) * kEndStep};
}

void Arrow::setSceneEnds(const QPointF &start, const QPointF &end)
{
    // An element is always on the grid, but turning an arrow can leave its ends between two
    // points of it. What is left over goes to the local coordinates.
    const auto toGrid = [](const qreal value) { return std::floor(value / kEndStep + 1e-6) * kEndStep; };
    const QPointF corner(toGrid(start.x() - kStart.x()), toGrid(start.y() - kStart.y()));
    if (!isUsable(start - corner, end - corner)) {
        return;
    }

    prepareGeometryChange();
    m_start = start - corner;
    m_end = end - corner;
    setPos(corner);
    updateLayout();
}

void Arrow::updateLayout()
{
    m_startHandle->setPos(m_start);
    m_endHandle->setPos(m_end);
    m_label->setPos(labelRect().topLeft());
    update();
}

QRectF Arrow::labelRect() const
{
    const QSizeF size = m_label->text().isEmpty() ? QSizeF(80, 20) : m_label->boundingRect().size();
    const QLineF line(m_start, m_end);

    // Below the line, or to the right of a vertical one, at the distance where they don't touch
    QPointF side(-line.dy() / line.length(), line.dx() / line.length());
    if (side.y() < -1e-6 || (std::abs(side.y()) <= 1e-6 && side.x() < 0)) {
        side = -side;
    }
    const qreal distance = kLabelDistance + (std::abs(side.x()) * size.width() + std::abs(side.y()) * size.height()) / 2;
    const QPointF center = line.center() + side * distance;
    return {center - QPointF(size.width(), size.height()) / 2, size};
}

void Arrow::labelContentChanged()
{
    m_label->setPos(labelRect().topLeft());
}

QRectF Arrow::labelSceneBoundingRect() const
{
    return mapRectToScene(labelRect());
}

void Arrow::setHeads(const Heads heads)
{
    m_heads = heads;
    update();
}

void Arrow::setDashed(const bool dashed)
{
    m_dashed = dashed;
    update();
}

QStringList Arrow::availableColors() const
{
    return ThemeAttributes::annotationColorNames();
}

void Arrow::setColor(const QString &color)
{
    m_color = availableColors().contains(color) ? color : QStringLiteral("Default");
    updateTheme();
}

void Arrow::updateTheme()
{
    GraphicElement::updateTheme();
    m_label->setBrush(ThemeManager::attributes().annotationColor(m_color));
}

QPointF Arrow::turningPoint() const
{
    return (sceneStart() + sceneEnd()) / 2 - kBodyCenter;
}

void Arrow::setTurningPoint(const QPointF &point)
{
    const QPointF offset = point - turningPoint();
    setSceneEnds(sceneStart() + offset, sceneEnd() + offset);
}

void Arrow::turn(const int angle)
{
    const QPointF center = (sceneStart() + sceneEnd()) / 2;
    QTransform transform;
    transform.rotate(angle);
    setSceneEnds(center + transform.map(sceneStart() - center), center + transform.map(sceneEnd() - center));
}

void Arrow::mirror(const int axis)
{
    const QPointF start = sceneStart();
    const QPointF end = sceneEnd();
    (axis == 0) ? setSceneEnds({end.x(), start.y()}, {start.x(), end.y()})
                : setSceneEnds({start.x(), end.y()}, {end.x(), start.y()});
}

QPointF Arrow::dropAnchor(const QPointF &grabPoint) const
{
    Q_UNUSED(grabPoint)
    return (m_start + m_end) / 2;
}

QRectF Arrow::boundingRect() const
{
    constexpr qreal margin = kGripWidth / 2 + 1;
    return QRectF(m_start, m_end).normalized().adjusted(-margin, -margin, margin, margin);
}

QPainterPath Arrow::shape() const
{
    QPainterPath line(m_start);
    line.lineTo(m_end);
    QPainterPathStroker stroker;
    stroker.setWidth(kGripWidth);
    stroker.setCapStyle(Qt::RoundCap);
    return stroker.createStroke(line);
}

void Arrow::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    const qreal length = QLineF(m_start, m_end).length();
    const QPointF direction = (m_end - m_start) / length;
    const QPointF side(-direction.y(), direction.x());

    // The handles would hide the heads, so the line ends before them
    const qreal room = isSelected() ? (std::min)(kHandleRoom, length / 4) : 0.0;
    const QPointF start = m_start + direction * room;
    const QPointF end = m_end - direction * room;

    // The heads of a very short arrow shrink, and always leave some line between them
    const qreal headLength = (std::min)(kHeadLength, (length - 2 * room) * 0.4);
    const qreal headHalfWidth = kHeadHalfWidth * headLength / kHeadLength;
    const auto drawHead = [&](const QPointF &tip, const QPointF &forward) {
        const QPointF base = tip - forward * headLength;
        painter->drawPolygon(QPolygonF{tip, base + side * headHalfWidth, base - side * headHalfWidth});
    };

    const QColor color = ThemeManager::attributes().annotationColor(m_color);
    painter->setRenderHint(QPainter::Antialiasing);

    // The line goes under the heads, but not up to their tips
    QPen pen(color, kThickness, Qt::SolidLine, Qt::FlatCap);
    if (m_dashed) {
        pen.setDashPattern({3.5, 2.5});
    }
    painter->setPen(pen);
    painter->drawLine(m_heads == Heads::Both ? start + direction * headLength * 0.8 : start,
                      m_heads == Heads::None ? end : end - direction * headLength * 0.8);

    painter->setPen(Qt::NoPen);
    painter->setBrush(color);
    if (m_heads != Heads::None) {
        drawHead(end, direction);
    }
    if (m_heads == Heads::Both) {
        drawHead(start, -direction);
    }
}

QVariant Arrow::itemChange(const GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemSelectedHasChanged && m_endHandle) {
        m_startHandle->setVisible(value.toBool());
        m_endHandle->setVisible(value.toBool());
    }
    return GraphicElement::itemChange(change, value);
}

void Arrow::saveProperties(QMap<QString, QVariant> &map) const
{
    // Always written, because one without them is a line from an older version
    map.insert("arrowStart", m_start);
    map.insert("arrowEnd", m_end);
    map.insert("arrowHeads", QVariant::fromValue(m_heads).toString());
    map.insert("arrowDashed", m_dashed);
    map.insert("arrowColor", m_color);
}

void Arrow::loadProperties(const QMap<QString, QVariant> &map)
{
    prepareGeometryChange();

    if (map.contains("arrowEnd")) {
        m_start = map.value("arrowStart", kStart).toPointF();
        m_end = map.value("arrowEnd").toPointF();
        if (!isUsable(m_start, m_end)) {
            m_start = kStart;
            m_end = kStart + QPointF(96, 0);
        }
    } else {
        // An old line was turned and mirrored as a whole, around the center of its body
        QTransform transform;
        transform.translate(kBodyCenter.x(), kBodyCenter.y());
        transform.scale(isFlippedX() ? -1 : 1, isFlippedY() ? -1 : 1);
        transform.rotate(rotation());
        transform.translate(-kBodyCenter.x(), -kBodyCenter.y());
        m_start = transform.map(kOldLineStart);
        m_end = transform.map(kOldLineEnd);
    }
    setRotation(0);
    setFlippedX(false);
    setFlippedY(false);

    bool known = false;
    const int heads = QMetaEnum::fromType<Heads>().keyToValue(map.value("arrowHeads").toString().toLatin1().constData(), &known);
    m_heads = known ? static_cast<Heads>(heads) : Heads::None;
    m_dashed = map.value("arrowDashed", false).toBool();
    setColor(map.value("arrowColor").toString());
    updateLayout();
}
