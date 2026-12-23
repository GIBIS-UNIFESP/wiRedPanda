// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/Display14.h"

#include <QPainter>
#include <QSvgRenderer>

#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/Element/GraphicElements/Display7.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Wiring/Port.h"

template<>
struct ElementInfo<Display14> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::Display14,
        .group = ElementGroup::Output,
        .minInputSize = 15,
        .maxInputSize = 15,
        .canChangeAppearance = true,
        .hasColors = true,
        .hasLabel = true,
        .rotatesGraphic = false,
    };
    static_assert(validate(constraints));

    static ElementMetadata metadata()
    {
        auto meta = metadataFromConstraints(constraints);
        meta.pixmapPath = []{ return QStringLiteral(":/Components/Output/Counter/counter_14_on.svg"); };
        meta.titleText = QT_TRANSLATE_NOOP("Display14", "14-SEGMENT DISPLAY");
        meta.translatedName = QT_TRANSLATE_NOOP("Display14", "14-Segment Display");
        meta.trContext = "Display14";
        meta.defaultAppearances = QStringList({
            ":/Components/Output/Counter/counter_14_off.svg",
            ":/Components/Output/Counter/counter_a.svg",
            ":/Components/Output/Counter/counter_b.svg",
            ":/Components/Output/Counter/counter_c.svg",
            ":/Components/Output/Counter/counter_d.svg",
            ":/Components/Output/Counter/counter_e.svg",
            ":/Components/Output/Counter/counter_f.svg",
            ":/Components/Output/Counter/counter_g1.svg",
            ":/Components/Output/Counter/counter_g2.svg",
            ":/Components/Output/Counter/counter_h.svg",
            ":/Components/Output/Counter/counter_j.svg",
            ":/Components/Output/Counter/counter_k.svg",
            ":/Components/Output/Counter/counter_l.svg",
            ":/Components/Output/Counter/counter_m.svg",
            ":/Components/Output/Counter/counter_n.svg",
            ":/Components/Output/Counter/counter_dp.svg",
        });
        return meta;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementMetadata's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementMetadataRegistry::registerMetadata(metadata());
        ElementFactory::registerCreator(constraints.type, [] { return new Display14(); });
        return true;
    }();
};

Display14::Display14(QGraphicsItem *parent)
    : GraphicElement(ElementType::Display14, parent)
{
    a  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(1));
    b  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(2));
    c  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(3));
    d  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(4));
    e  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(5));
    f  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(6));
    g1 = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(7));
    g2 = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(8));
    h  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(9));
    j  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(10));
    k  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(11));
    l  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(12));
    m  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(13));
    n  = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(14));
    dp = Display7::cachedSegmentRenderers(m_appearance.defaultAppearances().at(15));

    Display14::updatePortsProperties();
}

void Display14::refresh()
{
    update();
}

void Display14::updatePortsProperties()
{
    // Left-side ports (x=0): G1, F, E, D (outer horizontal/vertical) + G2, H, J (diagonals/center)
    // Right-side ports (x=64): A, B, DP, C + K, L, M, N
    // This two-column layout mirrors the physical dual-inline-package pin arrangement.
    inputPort( 0)->setPos( 0,  -8);    setDescribedPortName(inputPort( 0), "G1", QT_TR_NOOP("middle left horizontal"));
    inputPort( 1)->setPos( 0,   8);    setDescribedPortName(inputPort( 1), "F",  QT_TR_NOOP("upper left vertical"));
    inputPort( 2)->setPos( 0,  24);    setDescribedPortName(inputPort( 2), "E",  QT_TR_NOOP("lower left vertical"));
    inputPort( 3)->setPos( 0,  40);    setDescribedPortName(inputPort( 3), "D",  QT_TR_NOOP("bottom"));
    inputPort( 4)->setPos(64,  -8);    setDescribedPortName(inputPort( 4), "A",  QT_TR_NOOP("top"));
    inputPort( 5)->setPos(64,   8);    setDescribedPortName(inputPort( 5), "B",  QT_TR_NOOP("upper right vertical"));
    inputPort( 6)->setPos(64,  24);    setDescribedPortName(inputPort( 6), "DP", QT_TR_NOOP("dot"));
    inputPort( 7)->setPos(64,  40);    setDescribedPortName(inputPort( 7), "C",  QT_TR_NOOP("lower right vertical"));
    inputPort( 8)->setPos( 0,  56);    setDescribedPortName(inputPort( 8), "G2", QT_TR_NOOP("middle right horizontal"));
    inputPort( 9)->setPos( 0,  72);    setDescribedPortName(inputPort( 9), "H",  QT_TR_NOOP("upper left diagonal"));
    inputPort(10)->setPos( 0,  88);    setDescribedPortName(inputPort(10), "J",  QT_TR_NOOP("upper center vertical"));
    inputPort(11)->setPos(64,  56);    setDescribedPortName(inputPort(11), "K",  QT_TR_NOOP("upper right diagonal"));
    inputPort(12)->setPos(64,  72);    setDescribedPortName(inputPort(12), "L",  QT_TR_NOOP("lower right diagonal"));
    inputPort(13)->setPos(64,  88);    setDescribedPortName(inputPort(13), "M",  QT_TR_NOOP("lower center vertical"));
    inputPort(14)->setPos(64, 104);    setDescribedPortName(inputPort(14), "N",  QT_TR_NOOP("lower left diagonal"));

    for (auto *port : inputs()) {
        port->setRequired(false);
        port->setDefaultStatus(Status::Inactive);
    }

    // This override doesn't chain to the base updatePortsProperties(), so re-apply the current
    // rotation/flip orientation to the freshly-positioned ports (keeps flip working on displays).
    rotatePorts();
}

QRectF Display14::boundingRect() const
{
    return GraphicElement::boundingRect().united(QRectF(0, 0, 64, 64));
}

void Display14::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    // Base class paints the off-state background; active segments are overlaid as vector
    // renders on top, crisp at any zoom.
    GraphicElement::paint(painter, option, widget);

    const QRectF body(0, 0, 64, 64);
    if (inputPort(0)->status() == Status::Active)  { g1.at(m_colorNumber)->render(painter, body); }
    if (inputPort(1)->status() == Status::Active)  { f.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(2)->status() == Status::Active)  { e.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(3)->status() == Status::Active)  { d.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(4)->status() == Status::Active)  { a.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(5)->status() == Status::Active)  { b.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(6)->status() == Status::Active)  { dp.at(m_colorNumber)->render(painter, body); }
    if (inputPort(7)->status() == Status::Active)  { c.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(8)->status() == Status::Active)  { g2.at(m_colorNumber)->render(painter, body); }
    if (inputPort(9)->status() == Status::Active)  { h.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(10)->status() == Status::Active) { j.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(11)->status() == Status::Active) { k.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(12)->status() == Status::Active) { l.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(13)->status() == Status::Active) { m.at(m_colorNumber)->render(painter, body);  }
    if (inputPort(14)->status() == Status::Active) { n.at(m_colorNumber)->render(painter, body);  }
}

void Display14::setColor(const QString &color)
{
    m_color = color;
    m_colorNumber = colorNameToIndex(color);
}

QString Display14::color() const
{
    return m_color;
}

void Display14::save(QDataStream &stream, SerializationOptions options) const
{
    GraphicElement::save(stream, options);

    QMap<QString, QVariant> map;
    // PortableFile streams omit the default; fresh-loaded elements start there
    // anyway. Snapshots write unconditionally (reloaded into live elements).
    if (options.purpose != SerializationPurpose::PortableFile || color() != kDefaultColor) {
        map.insert("color", color());
    }

    stream << map;
}

void Display14::readTrailer(QDataStream &stream, const SerializationContext &context, GraphicElementRecord &record) const
{
    if ((VersionInfo::hasLockState(context.version)) && (!VersionInfo::hasQMapFormat(context.version))) {
        // v3.1–4.0 stored color as a bare QString
        record.trailer.append(Serialization::readBoundedString(stream));
    }

    if (VersionInfo::hasQMapFormat(context.version)) {
        // v4.1+ uses a key-value map, so a property can be added without breaking old files
        record.trailer.append(QVariant::fromValue(Serialization::readBoundedMetadata(stream)));
    }
}

void Display14::applyTrailer(const GraphicElementRecord &record, SerializationContext &context)
{
    if ((VersionInfo::hasLockState(context.version)) && (!VersionInfo::hasQMapFormat(context.version))) {
        setColor(record.trailer.constFirst().toString());
    }

    if (VersionInfo::hasQMapFormat(context.version)) {
        const auto map = record.trailer.constFirst().value<QMap<QString, QVariant>>();

        if (map.contains("color")) {
            setColor(map.value("color").toString());
        }
    }
}
