// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/InputRotary.h"

#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QSvgRenderer>
#include <QTransform>

#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Wiring/Port.h"

template<>
struct ElementInfo<InputRotary> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::InputRotary,
        .group = ElementGroup::Input,
        .minOutputSize = 2,
        .maxOutputSize = 16,
        .canChangeAppearance = true,
        .hasTrigger = true,
        .hasLabel = true,
    };
    static_assert(validate(constraints));

    static ElementMetadata metadata()
    {
        auto meta = metadataFromConstraints(constraints);
        meta.pixmapPath = []{ return QStringLiteral(":/Components/Input/rotary_icon.svg"); };
        meta.titleText = QT_TRANSLATE_NOOP("InputRotary", "ROTARY SWITCH");
        meta.translatedName = QT_TRANSLATE_NOOP("InputRotary", "Rotary Switch");
        meta.trContext = "InputRotary";
        meta.defaultAppearances = QStringList({
            ":/Components/Input/rotary.svg",
            ":/Components/Input/rotary_arrow.svg",
        });
        return meta;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementMetadata's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementMetadataRegistry::registerMetadata(metadata());
        ElementFactory::registerCreator(constraints.type, [] { return new InputRotary(); });
        return true;
    }();
};

InputRotary::InputRotary(QGraphicsItem *parent)
    : GraphicElementInput(ElementType::InputRotary, parent)
{
    m_rotary = m_appearance.defaultAppearances().at(0);

    InputRotary::updatePortsProperties();

    // The dial starts at position 0, which drives HIGH while every other
    // position drives LOW: push those definite levels to the output ports,
    // which otherwise stay at the undriven Unknown default.
    InputRotary::setOn(true, 0);
}

void InputRotary::refresh()
{
    // Guard against stale currentPort if output size was reduced (e.g. via undo)
    if (m_currentPort >= InputRotary::outputSize()) {
        m_currentPort = 0;
    }

    update();
}

void InputRotary::updatePortsProperties()
{
    // Ports are placed around the perimeter of the 64x64 bounding box,
    // evenly distributed to match the visual rotary positions on the SVG.
    // Only specific output counts (2, 3, 4, 6, 8, 10, 12, 16) have defined
    // layouts; these correspond to standard rotary switch configurations.
    switch (InputRotary::outputSize()) {
    case 2: {
        outputPort(0)->setPos(32,  0);    outputPort(0)->setName("0");
        outputPort(1)->setPos(32, 64);    outputPort(1)->setName("1");
        break;
    }
    case 3: {
        outputPort(0)->setPos(32,  0);   outputPort( 0)->setName("0");
        outputPort(1)->setPos(64, 48);   outputPort( 1)->setName("1");
        outputPort(2)->setPos(0,  48);   outputPort( 2)->setName("2");
        break;
    }
    case 4: {
        outputPort(0)->setPos(32,  0);    outputPort(0)->setName("0");
        outputPort(1)->setPos(64, 32);    outputPort(1)->setName("1");
        outputPort(2)->setPos(32, 64);    outputPort(2)->setName("2");
        outputPort(3)->setPos( 0, 32);    outputPort(3)->setName("3");
        break;
    }
    case 6: {
        outputPort(0)->setPos(32,  0);   outputPort( 0)->setName("0");
        outputPort(1)->setPos(64, 16);   outputPort( 1)->setName("1");
        outputPort(2)->setPos(64, 48);   outputPort( 2)->setName("2");
        outputPort(3)->setPos(32, 64);   outputPort( 3)->setName("3");
        outputPort(4)->setPos( 0, 48);   outputPort( 4)->setName("4");
        outputPort(5)->setPos( 0, 16);   outputPort( 5)->setName("5");
        break;
    }
    case 8: {
        outputPort(0)->setPos(32,  0);    outputPort(0)->setName("0");
        outputPort(1)->setPos(64,  0);    outputPort(1)->setName("1");
        outputPort(2)->setPos(64, 32);    outputPort(2)->setName("2");
        outputPort(3)->setPos(64, 64);    outputPort(3)->setName("3");
        outputPort(4)->setPos(32, 64);    outputPort(4)->setName("4");
        outputPort(5)->setPos( 0, 64);    outputPort(5)->setName("5");
        outputPort(6)->setPos( 0, 32);    outputPort(6)->setName("6");
        outputPort(7)->setPos( 0,  0);    outputPort(7)->setName("7");
        break;
    }
    case 10: {
        outputPort(0)->setPos(32,  0);    outputPort(0)->setName("0");
        outputPort(1)->setPos(56,  0);    outputPort(1)->setName("1");
        outputPort(2)->setPos(64, 24);    outputPort(2)->setName("2");
        outputPort(3)->setPos(64, 40);    outputPort(3)->setName("3");
        outputPort(4)->setPos(56, 64);    outputPort(4)->setName("4");
        outputPort(5)->setPos(32, 64);    outputPort(5)->setName("5");
        outputPort(6)->setPos( 8, 64);    outputPort(6)->setName("6");
        outputPort(7)->setPos( 0, 40);    outputPort(7)->setName("7");
        outputPort(8)->setPos( 0, 24);    outputPort(8)->setName("8");
        outputPort(9)->setPos( 8,  0);    outputPort(9)->setName("9");
        break;
    }
    case 12: {
        outputPort( 0)->setPos(32,  0);   outputPort( 0)->setName("0");
        outputPort( 1)->setPos(48,  0);   outputPort( 1)->setName("1");
        outputPort( 2)->setPos(64, 16);   outputPort( 2)->setName("2");
        outputPort( 3)->setPos(64, 32);   outputPort( 3)->setName("3");
        outputPort( 4)->setPos(64, 48);   outputPort( 4)->setName("4");
        outputPort( 5)->setPos(48, 64);   outputPort( 5)->setName("5");
        outputPort( 6)->setPos(32, 64);   outputPort( 6)->setName("6");
        outputPort( 7)->setPos(16, 64);   outputPort( 7)->setName("7");
        outputPort( 8)->setPos( 0, 48);   outputPort( 8)->setName("8");
        outputPort( 9)->setPos( 0, 32);   outputPort( 9)->setName("9");
        // Ports >= 10 use hex labels (A, B, ...) to stay single-character
        outputPort(10)->setPos( 0, 16);   outputPort(10)->setName("A");
        outputPort(11)->setPos(16,  0);   outputPort(11)->setName("B");
        break;
    }
    case 16: {
        outputPort( 0)->setPos(32,  0);   outputPort( 0)->setName("0");
        outputPort( 1)->setPos(48,  0);   outputPort( 1)->setName("1");
        outputPort( 2)->setPos(64,  0);   outputPort( 2)->setName("2");
        outputPort( 3)->setPos(64, 16);   outputPort( 3)->setName("3");
        outputPort( 4)->setPos(64, 32);   outputPort( 4)->setName("4");
        outputPort( 5)->setPos(64, 48);   outputPort( 5)->setName("5");
        outputPort( 6)->setPos(64, 64);   outputPort( 6)->setName("6");
        outputPort( 7)->setPos(48, 64);   outputPort( 7)->setName("7");
        outputPort( 8)->setPos(32, 64);   outputPort( 8)->setName("8");
        outputPort( 9)->setPos(16, 64);   outputPort( 9)->setName("9");
        outputPort(10)->setPos( 0, 64);   outputPort(10)->setName("A");
        outputPort(11)->setPos( 0, 48);   outputPort(11)->setName("B");
        outputPort(12)->setPos( 0, 32);   outputPort(12)->setName("C");
        outputPort(13)->setPos( 0, 16);   outputPort(13)->setName("D");
        outputPort(14)->setPos( 0,  0);   outputPort(14)->setName("E");
        outputPort(15)->setPos(16,  0);   outputPort(15)->setName("F");
        break;
    }

    default:
        // Handle unexpected output sizes gracefully
        // For unhandled sizes, use a simple default positioning
        for (int i = 0; i < outputSize(); ++i) {
            outputPort(i)->setPos(32, i * 16);
            outputPort(i)->setName(QString::number(i + 1));
        }
        break;
    }

    InputRotary::refresh();
}

/// Shared, lazily-constructed vector renderer for the active-position arrow -- drawn directly in
/// paint() so it stays crisp at any zoom instead of blitting a fixed-resolution pixmap. The arrow
/// asset is a fixed built-in (never user-customizable, unlike the dial face), so one renderer
/// suffices for every InputRotary instance. GUI-thread only, like pixmapCache().
static QSvgRenderer &rotaryArrowRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Input/rotary_arrow.svg"));
    return renderer;
}

/// A position's mark, at the top position; each other one is it turned about the picture's centre.
/// 30.2, 8.727 = top-centre of the dial face (horizontally centred on the 64px body,
///               placed near the rim rather than the hub so it's visible on the SVG).
/// 3.6 × 6.4 = small rectangular pip sized to match the tick marks on the SVG artwork.
static constexpr QRectF rotaryMark{30.2, 8.727, 3.6, 6.4};

/// What the arrow asset paints of its 64x64 box, pointing to the top position.
static constexpr QRectF rotaryArrow{23.7, 16.4, 16.6, 23.9};

QRectF InputRotary::boundingRect() const
{
    // The marks and the arrow turn about the picture's centre in the built-in dial's coordinates whatever the picture,
    // so the bounds take in each turn of them. The built-in dial covers them all; a small picture does not.
    const QRectF painted = rotaryMark.adjusted(-0.5, -0.5, 0.5, 0.5).united(rotaryArrow); // the mark has a 1 px outline
    const QPointF center = pixmapCenter();
    QRectF bounds = GraphicElement::boundingRect();
    for (int port = 0; port < outputSize(); ++port) {
        QTransform turn;
        turn.translate(center.x(), center.y());
        turn.rotate(360. / outputSize() * port);
        turn.translate(-center.x(), -center.y());
        bounds = bounds.united(turn.mapRect(painted));
    }
    return bounds;
}

void InputRotary::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    GraphicElement::paint(painter, option, widget);

    // Draw a small position mark for every output port, evenly spaced around the dial.
    // The active port also gets the arrow overlay drawn on top.
    for (int port = 0; port < outputSize(); ++port) {
        painter->save();

        // Distribute marks evenly: port 0 is at the top (12 o'clock), increasing clockwise
        const double angle = 360. / outputSize() * port;
        const QPointF center = pixmapCenter();

        // Off-white / cream colour matches the dial face artwork, making the tick marks blend naturally
        painter->setBrush(QBrush{QColor{255, 246, 213}});
        // rotaryMark is in the top position: the painter transform turns the entire coordinate
        // system around the dial center.
        painter->translate(center.x(), center.y());
        painter->rotate(angle);
        painter->translate(-center.x(), -center.y());
        painter->drawRect(rotaryMark);

        painter->restore();

        if (m_currentPort != port) {
            continue;
        }

        // Overlay the arrow at the same rotation as the active mark
        painter->save();

        painter->translate(center.x(), center.y());
        painter->rotate(angle);
        painter->translate(-center.x(), -center.y());
        rotaryArrowRenderer().render(painter, QRectF(0, 0, 64, 64));

        painter->restore();
    }
}

bool InputRotary::isOn(const int port) const
{
    return (m_currentPort == port);
}

void InputRotary::setOff()
{
}

void InputRotary::setOn()
{
    // Advance the dial one position forward, wrapping around to 0 after the last port
    const int port = (outputValue() + 1) % outputSize();
    InputRotary::setOn(true, port);
}

void InputRotary::setOn(const bool value, const int port)
{
    // value is ignored — the rotary is not a simple toggle; the selected port determines state
    Q_UNUSED(value)
    m_currentPort = port;

    // Clamp both directions: load() feeds this raw values from the file, and
    // a negative position would otherwise leave no port selected at all.
    if (m_currentPort < 0 || m_currentPort >= outputSize()) {
        m_currentPort = 0;
    }

    update();

    // Exactly one output port is Active (the selected position); all others are Inactive
    for (int index = 0; index < outputSize(); ++index) {
        outputPort(index)->setStatus((m_currentPort == index) ? Status::Active : Status::Inactive);
    }
}

void InputRotary::resetSimState()
{
    GraphicElement::resetSimState();
    m_currentPort = 0;
}

void InputRotary::restoreSimState(const QVector<Status> &in, int &cursor)
{
    GraphicElement::restoreSimState(in, cursor);

    // The base restores the one-hot output values, but isOn() answers from m_currentPort and
    // GraphicElementInput::updateOutputs() pushes that onto the outputs on the very next tick --
    // so without this the restore is undone before anything reads it. Derive the selection back
    // out of the outputs rather than smuggling an int through a QVector<Status>, whose enum has
    // no fixed underlying type and no room for a port index.
    for (int i = 0; i < outputSize(); ++i) {
        if (GraphicElement::outputValue(i) == Status::Active) {
            m_currentPort = i;
            break;
        }
    }
}

void InputRotary::setWaveformValue(const bool value, const int port)
{
    // Only a high cell selects this port; a low cell is implicit (writing it would wrongly
    // re-select that port, since setOn ignores the value and selects by port index).
    if (value) {
        setOn(true, port);
    }
}

void InputRotary::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (!m_locked && (event->button() == Qt::LeftButton)) {
        setOn(true, (m_currentPort + 1) % outputSize());
        event->accept();
    }

    QGraphicsItem::mousePressEvent(event);
}

void InputRotary::save(QDataStream &stream, SerializationOptions options) const
{
    GraphicElement::save(stream, options);

    const bool slim = (options.purpose == SerializationPurpose::PortableFile);

    QMap<QString, QVariant> map;
    // PortableFile streams omit defaults; fresh-loaded elements start there
    // anyway. Snapshots write unconditionally (reloaded into live elements).
    if (!slim || m_currentPort != 0) {
        map.insert("currentPort", m_currentPort);
    }
    if (!slim || m_locked) {
        map.insert("locked", m_locked);
    }

    stream << map;
}

void InputRotary::readTrailer(QDataStream &stream, const SerializationContext &context, GraphicElementRecord &record) const
{
    if (!VersionInfo::hasQMapFormat(context.version)) {
        // v1.x–4.0 stored currentPort as a bare int; locked added in v3.1
        int currentPort = m_currentPort;
        stream >> currentPort;
        record.trailer.append(currentPort);

        if (VersionInfo::hasLockState(context.version)) {
            bool locked = m_locked;
            stream >> locked;
            record.trailer.append(locked);
        }
    }

    if (VersionInfo::hasQMapFormat(context.version)) {
        // v4.1+ uses a key-value map, so a property can be added without breaking old files
        record.trailer.append(QVariant::fromValue(Serialization::readBoundedMetadata(stream)));
    }
}

void InputRotary::applyTrailer(const GraphicElementRecord &record, SerializationContext &context)
{
    if (!VersionInfo::hasQMapFormat(context.version)) {
        m_currentPort = record.trailer.constFirst().toInt();

        if (VersionInfo::hasLockState(context.version)) {
            m_locked = record.trailer.at(1).toBool();
        }
    }

    if (VersionInfo::hasQMapFormat(context.version)) {
        const auto map = record.trailer.constFirst().value<QMap<QString, QVariant>>();

        if (map.contains("currentPort")) {
            m_currentPort = map.value("currentPort").toInt();
        }

        if (map.contains("locked")) {
            m_locked = map.value("locked").toBool();
        }
    }

    // Apply loaded state to ports so the simulation reflects the saved position
    setOn(true, m_currentPort);
}

void InputRotary::setAppearance(const bool defaultAppearance, const QString &fileName)
{
    if (defaultAppearance) {
        m_appearance.resetAlternativeToDefault();
    } else {
        m_appearance.setAlternativeAppearanceAt(0, fileName);
    }

    m_appearance.setUsingDefaultAppearance(defaultAppearance);
    setPixmap(0);
}

int InputRotary::outputSize() const
{
    return static_cast<int>(outputs().size());
}

int InputRotary::outputValue() const
{
    return m_currentPort;
}
