// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/Frame.h"

#include <algorithm>
#include <cmath>

#include <QFont>
#include <QFontMetricsF>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPainterPath>

#include "App/Core/Constants.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Wiring/Connection.h"

template<>
struct ElementInfo<Frame> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::Frame,
        .group = ElementGroup::Other,
        .hasColors = true,
        .hasLabel = true,
        .rotatesGraphic = false,
    };
    static_assert(validate(constraints));

    static ElementMetadata metadata()
    {
        auto meta = metadataFromConstraints(constraints);
        meta.pixmapPath = []{ return QStringLiteral(":/Components/Misc/frame.svg"); };
        meta.titleText = QT_TRANSLATE_NOOP("Frame", "FRAME");
        meta.translatedName = QT_TRANSLATE_NOOP("Frame", "Frame");
        meta.trContext = "Frame";
        meta.defaultAppearances = QStringList({":/Components/Misc/frame.svg"});
        // Frame is decorative and excluded from simulation.
        return meta;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementMetadata's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementMetadataRegistry::registerMetadata(metadata());
        ElementFactory::registerCreator(constraints.type, [] { return new Frame(); });
        return true;
    }();
};

namespace {

// Heights in the scene. Wires are at -1 and the other elements at 0.
constexpr qreal kBackdropZ = -2.0;
constexpr qreal kFrameZ = -0.25; ///< Of the smallest frame; larger ones go down to -0.75.

constexpr qreal kSizeStep = Constants::gridSize; ///< Sizes are multiples of this.
constexpr qreal kMinFrameWidth = 4 * kSizeStep;
constexpr qreal kMinFrameHeight = 3 * kSizeStep;
constexpr qreal kMaxSize = 1250 * kSizeStep;
constexpr qreal kCornerRadius = 8.0;
constexpr qreal kEdgeGrip = 6.0; ///< Distance to an edge, on both sides, where it can be held.
constexpr qreal kTabHeight = 26.0;
constexpr qreal kTabIndent = 14.0;
constexpr qreal kTabPadding = 10.0;

QFont tabFont(const bool hint)
{
    QFont font;
    font.setPixelSize(15);
    font.setWeight(hint ? QFont::Normal : QFont::DemiBold);
    font.setItalic(hint);
    return font;
}

/// Draws the color of a frame behind the wires. The mouse goes through it.
class Backdrop : public QGraphicsItem
{
public:
    Backdrop(const Frame *frame, QGraphicsItem *&pointer)
        : m_frame(frame)
        , m_pointer(pointer)
    {
        setAcceptedMouseButtons(Qt::NoButton);
        setZValue(kBackdropZ);
    }

    ~Backdrop() override { m_pointer = nullptr; }

    void sizeWillChange() { prepareGeometryChange(); }

    QRectF boundingRect() const override { return QRectF(QPointF(), m_frame->size()).adjusted(-1, -1, 1, 1); }
    QPainterPath shape() const override { return {}; }

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override
    {
        const QColor color = ThemeManager::attributes().annotationColor(m_frame->color());
        QColor fill = color;
        fill.setAlphaF(0.10f);
        QColor border = color;
        border.setAlphaF(0.75f);

        painter->setRenderHint(QPainter::Antialiasing);
        painter->setPen(QPen(border, 1.5));
        painter->setBrush(fill);
        painter->drawRoundedRect(QRectF(QPointF(), m_frame->size()), kCornerRadius, kCornerRadius);
    }

private:
    const Frame *m_frame;
    QGraphicsItem *&m_pointer;
};

} // namespace

Frame::Frame(QGraphicsItem *parent)
    : GraphicElement(ElementType::Frame, parent)
{
    // The title is drawn on the tab
    m_label->setVisible(false);
    // Drawn from vectors in a few calls, and a pixmap of it could be very large
    setCacheMode(QGraphicsItem::NoCache);

    m_backdrop = new Backdrop(this, m_backdrop);
    createHandles();
    setSize(m_size);
    updateTheme();
}

Frame::~Frame()
{
    delete m_backdrop;
}

void Frame::createHandles()
{
    // There is none in the middle of the top edge, where the tab may be
    constexpr std::array<std::pair<int, int>, 7> sides{{{-1, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}}};

    for (std::size_t i = 0; i < sides.size(); ++i) {
        const auto [x, y] = sides.at(i);
        auto *item = new AnnotationHandle(this);
        item->setSquare(true);
        item->setCursor((x == 0) ? Qt::SizeVerCursor : (y == 0) ? Qt::SizeHorCursor : (x == y) ? Qt::SizeFDiagCursor : Qt::SizeBDiagCursor);
        const Handle handle{item, x, y};
        m_handles.at(i) = handle;

        item->onPress = [this] {
            m_rectBeforeDrag = sceneRect();
            m_stateBeforeDrag.clear();
            QDataStream stream(&m_stateBeforeDrag, QIODevice::WriteOnly);
            Serialization::writePandaHeader(stream);
            save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
        };
        item->onDrag = [this, handle](const QPointF &scenePos) { dragHandle(handle, scenePos); };
        item->onRelease = [this] {
            if (sceneRect() != m_rectBeforeDrag) {
                emit editedOnCanvas(this, m_stateBeforeDrag);
            }
        };
    }
}

void Frame::dragHandle(const Handle &handle, const QPointF &scenePos)
{
    // The side opposite to the handle stays where it is
    const auto length = [](const qreal wanted, const qreal minimum) {
        return std::clamp(std::round(wanted / kSizeStep) * kSizeStep, minimum, kMaxSize);
    };

    QRectF rect = sceneRect();
    if (handle.x > 0) {
        rect.setWidth(length(scenePos.x() - rect.left(), kMinFrameWidth));
    } else if (handle.x < 0) {
        rect.setLeft(rect.right() - length(rect.right() - scenePos.x(), kMinFrameWidth));
    }
    if (handle.y > 0) {
        rect.setHeight(length(scenePos.y() - rect.top(), kMinFrameHeight));
    } else if (handle.y < 0) {
        rect.setTop(rect.bottom() - length(rect.bottom() - scenePos.y(), kMinFrameHeight));
    }

    setPos(rect.topLeft());
    setSize(rect.size());
}

void Frame::placeHandles()
{
    for (const auto &handle : m_handles) {
        handle.item->setPos(m_size.width() * (handle.x + 1) / 2, m_size.height() * (handle.y + 1) / 2);
    }
}

void Frame::setSize(const QSizeF &size)
{
    const auto valid = [](const qreal value, const qreal minimum) {
        return std::isfinite(value) ? std::clamp(std::round(value / kSizeStep) * kSizeStep, minimum, kMaxSize) : minimum;
    };

    prepareGeometryChange();
    if (m_backdrop) {
        static_cast<Backdrop *>(m_backdrop)->sizeWillChange();
    }
    m_size = QSizeF(valid(size.width(), kMinFrameWidth), valid(size.height(), kMinFrameHeight));

    // A frame inside another one has to be in front of it to be reachable
    const qreal area = m_size.width() * m_size.height();
    setZValue(kFrameZ - 0.5 * area / (area + 1e6));

    placeHandles();
    updateTab();
}

void Frame::surround(const QRectF &area)
{
    // The tab takes some of the space at the top
    const QRectF wanted = area.adjusted(-kSizeStep, -2 * kSizeStep, kSizeStep, kSizeStep);
    const QPointF corner(std::floor(wanted.left() / kSizeStep) * kSizeStep, std::floor(wanted.top() / kSizeStep) * kSizeStep);
    setPos(corner);
    setSize({std::ceil((wanted.right() - corner.x()) / kSizeStep) * kSizeStep, std::ceil((wanted.bottom() - corner.y()) / kSizeStep) * kSizeStep});
}

QPointF Frame::turningPoint() const
{
    return sceneRect().center() - kBodyCenter;
}

void Frame::setTurningPoint(const QPointF &point)
{
    setPos(point + kBodyCenter - QPointF(m_size.width(), m_size.height()) / 2);
}

void Frame::turn(const int angle)
{
    // The title is always at the top: a quarter turn exchanges the width and the height
    GraphicElement::turn(angle);
    if (angle % 180 != 0) {
        setSize(m_size.transposed());
    }
}

bool Frame::isGrip(const QPointF &pos) const
{
    if (!label().isEmpty() && m_tab.contains(pos)) {
        return true;
    }
    const QRectF rect(QPointF(), m_size);
    return rect.adjusted(-kEdgeGrip, -kEdgeGrip, kEdgeGrip, kEdgeGrip).contains(pos)
           && !rect.adjusted(kEdgeGrip, kEdgeGrip, -kEdgeGrip, -kEdgeGrip).contains(pos);
}

bool Frame::encloses(const GraphicElement *element) const
{
    if (!element || element == this) {
        return false;
    }
    if (const auto *frame = qobject_cast<const Frame *>(element)) {
        return sceneRect().contains(frame->sceneRect());
    }
    return sceneRect().contains(element->sceneBoundingRect().center());
}

QList<GraphicElement *> Frame::contents() const
{
    QList<GraphicElement *> inside;
    if (!scene()) {
        return inside;
    }
    const auto items = scene()->items(sceneRect(), Qt::IntersectsItemBoundingRect);
    for (auto *item : items) {
        if (auto *element = qgraphicsitem_cast<GraphicElement *>(item); element && encloses(element)) {
            inside.append(element);
        }
    }
    return inside;
}

QList<GraphicElement *> Frame::withContents(const QList<GraphicElement *> &elements)
{
    QList<GraphicElement *> all = elements;
    QSet<GraphicElement *> known(elements.cbegin(), elements.cend());
    for (const auto *element : elements) {
        const auto *frame = qobject_cast<const Frame *>(element);
        if (!frame) {
            continue;
        }
        const auto inside = frame->contents();
        for (auto *item : inside) {
            if (!known.contains(item)) {
                known.insert(item);
                all.append(item);
            }
        }
    }
    return all;
}

QStringList Frame::availableColors() const
{
    return ThemeAttributes::annotationColorNames();
}

void Frame::setColor(const QString &color)
{
    m_color = availableColors().contains(color) ? color : QStringLiteral("Blue");
    updateTheme();
}

void Frame::labelContentChanged()
{
    // Even hidden, the base class label would count in the area the circuit takes
    m_label->setText({});
    updateTab();
}

void Frame::updateTab()
{
    // Without a title, a selected frame shows where to add one
    const bool hint = label().isEmpty();
    const QFontMetricsF metrics(tabFont(hint));
    const qreal room = m_size.width() - 2 * (kTabIndent + kTabPadding);
    m_tabText = metrics.elidedText(hint ? tr("Double-click to add a title") : label().simplified(), Qt::ElideRight, room);
    const qreal width = (std::min)(metrics.horizontalAdvance(m_tabText), room) + 2 * kTabPadding;
    m_tab = QRectF(kTabIndent, -kTabHeight / 2, width, kTabHeight);
    update();
}

QRectF Frame::labelSceneBoundingRect() const
{
    return mapRectToScene(m_tab);
}

QRectF Frame::boundingRect() const
{
    // The same with and without a title, so that typing one doesn't change the size
    constexpr qreal margin = kEdgeGrip + 1;
    return QRectF(QPointF(), m_size).adjusted(-margin, -kTabHeight / 2 - 1, margin, margin);
}

QPainterPath Frame::shape() const
{
    const QRectF rect(QPointF(), m_size);
    QPainterPath path;
    path.addRect(rect.adjusted(-kEdgeGrip, -kEdgeGrip, kEdgeGrip, kEdgeGrip));
    if (!isSelected()) {
        QPainterPath inside;
        inside.addRect(rect.adjusted(kEdgeGrip, kEdgeGrip, -kEdgeGrip, -kEdgeGrip));
        path = path.subtracted(inside);
    }
    if (isSelected() || !label().isEmpty()) {
        QPainterPath tab;
        tab.addRect(m_tab);
        path = path.united(tab);
    }
    return path;
}

void Frame::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    const auto &theme = ThemeManager::attributes();
    painter->setRenderHint(QPainter::Antialiasing);

    if (isSelected()) {
        painter->setPen(QPen(theme.m_selectionPen, 2));
        painter->setBrush(Qt::NoBrush);
        painter->drawRoundedRect(QRectF(QPointF(), m_size), kCornerRadius, kCornerRadius);
    }

    const bool hint = label().isEmpty();
    if (hint && !isSelected()) {
        return;
    }

    const QColor color = theme.annotationColor(m_color);
    painter->setPen(hint ? QPen(color, 1, Qt::DashLine) : QPen(Qt::NoPen));
    painter->setBrush(hint ? QColor(theme.m_sceneBgBrush) : color);
    painter->drawRoundedRect(m_tab, 5, 5);
    painter->setFont(tabFont(hint));
    painter->setPen(hint ? color : QColor(theme.m_sceneBgBrush));
    painter->drawText(m_tab, Qt::AlignCenter, m_tabText);
}

void Frame::updateTheme()
{
    GraphicElement::updateTheme();
    if (m_backdrop) {
        m_backdrop->update();
    }
    updateTab();
}

QPointF Frame::dropAnchor(const QPointF &grabPoint) const
{
    Q_UNUSED(grabPoint)
    return {m_size.width() / 2, m_size.height() / 2};
}

QVariant Frame::itemChange(const GraphicsItemChange change, const QVariant &value)
{
    if (m_backdrop) {
        if (change == ItemSceneHasChanged) {
            if (auto *oldScene = m_backdrop->scene(); oldScene && oldScene != scene()) {
                oldScene->removeItem(m_backdrop);
            }
            if (scene()) {
                m_backdrop->setPos(pos());
                scene()->addItem(m_backdrop);
            }
        } else if (change == ItemPositionHasChanged) {
            m_backdrop->setPos(pos());
        } else if (change == ItemVisibleHasChanged) {
            m_backdrop->setVisible(isVisible());
        }
    }

    if (change == ItemSelectedHasChanged) {
        for (const auto &handle : m_handles) {
            handle.item->setVisible(value.toBool());
        }
    }
    return GraphicElement::itemChange(change, value);
}

void Frame::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    // A selected frame can be held anywhere, except where it covers a wire
    if (!isGrip(event->pos())) {
        const auto items = scene()->items(event->scenePos());
        if (std::any_of(items.cbegin(), items.cend(), [](const auto *item) { return item->type() == Connection::Type; })) {
            event->ignore();
            return;
        }
    }
    GraphicElement::mousePressEvent(event);
}

void Frame::saveProperties(QMap<QString, QVariant> &map) const
{
    map.insert("frameColor", m_color);
    map.insert("frameSize", m_size);
}

void Frame::loadProperties(const QMap<QString, QVariant> &map)
{
    setColor(map.value("frameColor").toString());
    setSize(map.value("frameSize", m_size).toSizeF());
}
