// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestICFixtureLayout.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <QDir>
#include <QGraphicsTextItem>
#include <QHash>
#include <QPainterPath>
#include <QScopeGuard>

#include "App/Core/Application.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElements/Frame.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// Two things may touch, but not by more than this many pixels.
constexpr qreal kTolerance = 2.0;

/// The size of a pin, as it is drawn. Pins are over the edges of their element.
constexpr qreal kPinRadius = 5.0;

/// How far inside an element its picture starts.
constexpr qreal kBodyInset = 10.0;

/// The dot of a node, which is smaller than its picture.
constexpr qreal kNodeRadius = 10.0;

/// Something that a wire must not pass over.
struct Zone {
    QRectF rect;
    QString what;
    const GraphicElement *body = nullptr; ///< Set if the zone is the picture of an element.
    const Port *pin = nullptr;            ///< Set if the zone is a pin.
};

QString describe(const GraphicElement *element)
{
    const QString label = element->label().section('\n', 0, 0).left(40);
    return QString("%1%2 at %3, %4")
        .arg(ElementFactory::typeToText(element->elementType()), label.isEmpty() ? QString() : QString(" '%1'").arg(label))
        .arg(element->pos().x()).arg(element->pos().y());
}

QString describe(const Connection *wire)
{
    return QString("wire from %1 (%2) to %3 (%4)")
        .arg(describe(wire->startPort()->graphicElement()), wire->startPort()->name(), describe(wire->endPort()->graphicElement()), wire->endPort()->name());
}

bool overlaps(const QRectF &a, const QRectF &b)
{
    const QRectF overlap = a.intersected(b);
    return overlap.width() > kTolerance && overlap.height() > kTolerance;
}

bool isWords(const GraphicElement *element)
{
    return element->elementType() == ElementType::Text;
}

/// Returns the picture of an element, without its pins.
QRectF bodyRect(const GraphicElement *element)
{
    if (isWords(element)) {
        // The element has an empty border around its words, and is never very narrow
        for (const auto *child : element->childItems()) {
            if (const auto *words = qgraphicsitem_cast<const QGraphicsTextItem *>(child)) {
                return words->sceneBoundingRect();
            }
        }
    }
    const QRectF rect = element->sceneBoundingRect();
    if (element->elementType() == ElementType::Node) {
        return {rect.center().x() - kNodeRadius, rect.center().y() - kNodeRadius, 2 * kNodeRadius, 2 * kNodeRadius};
    }
    return rect.adjusted(kBodyInset, kBodyInset, -kBodyInset, -kBodyInset);
}

/// Returns the space that an element takes, with half of its pins, so that a pin can touch another element.
QRectF spaceRect(const GraphicElement *element)
{
    const QRectF body = bodyRect(element);
    if (element->elementType() == ElementType::Node) {
        const bool level = element->sceneBoundingRect().width() > element->sceneBoundingRect().height();
        return level ? body.adjusted(-kPinRadius, 0, kPinRadius, 0) : body.adjusted(0, -kPinRadius, 0, kPinRadius);
    }
    return isWords(element) ? body : body.adjusted(-kPinRadius, -kPinRadius, kPinRadius, kPinRadius);
}

bool passesOver(const QPolygonF &wire, const QRectF &rect)
{
    for (qsizetype i = 1; i < wire.size(); ++i) {
        const QLineF line(wire.at(i - 1), wire.at(i));
        if (rect.contains(line.p1()) || rect.contains(line.p2())) {
            return true;
        }
        const std::array<QLineF, 4> sides{{{rect.topLeft(), rect.topRight()}, {rect.topRight(), rect.bottomRight()},
                                           {rect.bottomRight(), rect.bottomLeft()}, {rect.bottomLeft(), rect.topLeft()}}};
        if (std::any_of(sides.begin(), sides.end(), [&line](const QLineF &side) {
                return line.intersects(side) == QLineF::BoundedIntersection;
            })) {
            return true;
        }
    }
    return false;
}

QVector<Connection *> wiresOf(const QVector<GraphicElement *> &elements)
{
    QVector<Connection *> wires;
    for (const auto *element : elements) {
        for (const auto *port : element->outputs()) {
            for (auto *wire : port->connections()) {
                wires.append(wire);
            }
        }
    }
    return wires;
}

/// Finds elements, labels and frame titles that are over each other.
QStringList overlappingParts(const QVector<GraphicElement *> &elements)
{
    QStringList problems;
    for (qsizetype i = 0; i < elements.size(); ++i) {
        const auto *a = elements.at(i);
        const bool aIsFrame = a->elementType() == ElementType::Frame;
        const QRectF aLabel = isWords(a) || a->label().isEmpty() ? QRectF() : a->labelSceneBoundingRect();

        for (qsizetype j = 0; j < elements.size(); ++j) {
            if (i == j) {
                continue;
            }
            const auto *b = elements.at(j);
            // The parts of the circuit are over the frame that they are in. Only its title can't be.
            if (b->elementType() != ElementType::Frame) {
                if (j > i && !aIsFrame && overlaps(spaceRect(a), spaceRect(b))) {
                    problems << QString("%1 overlaps %2").arg(describe(a), describe(b));
                }
                if (overlaps(aLabel, spaceRect(b))) {
                    problems << QString("the label of %1 overlaps %2").arg(describe(a), describe(b));
                }
            }
            if (j > i && !isWords(b) && !b->label().isEmpty() && overlaps(aLabel, b->labelSceneBoundingRect())) {
                problems << QString("the label of %1 overlaps the one of %2").arg(describe(a), describe(b));
            }
        }
    }
    return problems;
}

/// Finds elements that are partly inside a frame and partly out of it, and frames that are too narrow for their title.
QStringList frameProblems(const QVector<GraphicElement *> &elements)
{
    QStringList problems;
    for (const auto *frame : elements) {
        if (frame->elementType() != ElementType::Frame) {
            continue;
        }
        const QRectF area = static_cast<const Frame *>(frame)->sceneRect();
        // The title is shortened when its tab would get closer than this to the right side
        const QRectF tab = frame->labelSceneBoundingRect();
        if (area.right() - tab.right() < tab.left() - area.left() + kTolerance) {
            problems << QString("the title of %1 doesn't fit").arg(describe(frame));
        }
        for (const auto *element : elements) {
            if (element == frame) {
                continue;
            }
            const bool isFrame = element->elementType() == ElementType::Frame;
            QRectF rect = isFrame ? static_cast<const Frame *>(element)->sceneRect() : bodyRect(element);
            if (!isFrame && !isWords(element) && !element->label().isEmpty()) {
                rect = rect.united(element->labelSceneBoundingRect());
            }
            if (overlaps(area, rect) && !area.adjusted(-kTolerance, -kTolerance, kTolerance, kTolerance).contains(rect) && !(isFrame && rect.contains(area))) {
                problems << QString("%1 is only partly in %2").arg(describe(element), describe(frame));
            }
        }
    }
    return problems;
}

/// Finds wires that pass over something that they don't belong to, so that it's not clear where they go.
QStringList hiddenWires(const QVector<GraphicElement *> &elements, const QVector<Connection *> &wires)
{
    QVector<Zone> zones;
    for (const auto *element : elements) {
        if (element->elementType() != ElementType::Frame && element->elementType() != ElementType::Arrow) {
            zones.append({bodyRect(element), describe(element), element});
        }
        if (!isWords(element) && !element->label().isEmpty()) {
            zones.append({element->labelSceneBoundingRect(), "the label of " + describe(element)});
        }
        const auto addPin = [&zones, element](const Port *port) {
            const QPointF center = port->scenePos();
            zones.append({{center.x() - kPinRadius, center.y() - kPinRadius, 2 * kPinRadius, 2 * kPinRadius}, "a pin of " + describe(element), nullptr, port});
        };
        for (const auto *port : element->inputs()) {
            addPin(port);
        }
        for (const auto *port : element->outputs()) {
            addPin(port);
        }
    }

    QStringList problems;
    QHash<std::pair<bool, qint64>, QVector<const Connection *>> straight;
    for (const auto *wire : wires) {
        const QPointF start = wire->startPort()->scenePos();
        const QPointF end = wire->endPort()->scenePos();
        for (const auto &polygon : wire->mapToScene(wire->path()).toSubpathPolygons()) {
            const QRectF area = polygon.boundingRect().adjusted(-1, -1, 1, 1);
            for (const auto &zone : zones) {
                const auto isOwn = [&zone](const Port *port) { return port == zone.pin || port->graphicElement() == zone.body; };
                if (isOwn(wire->startPort()) || isOwn(wire->endPort())) {
                    continue;
                }
                if (area.intersects(zone.rect) && passesOver(polygon, zone.rect)) {
                    problems << QString("the %1 passes over %2").arg(describe(wire), zone.what);
                }
            }
        }

        if (qFuzzyCompare(start.y(), end.y()) || qFuzzyCompare(start.x(), end.x())) {
            const bool level = qFuzzyCompare(start.y(), end.y());
            const auto sides = [level](const Connection *other) {
                const QPointF from = other->startPort()->scenePos();
                const QPointF to = other->endPort()->scenePos();
                return level ? std::minmax({from.x(), to.x()}) : std::minmax({from.y(), to.y()});
            };
            auto &others = straight[{level, std::llround(level ? start.y() : start.x())}];
            for (const auto *other : std::as_const(others)) {
                if (std::min(sides(wire).second, sides(other).second) - std::max(sides(wire).first, sides(other).first) > kTolerance) {
                    problems << QString("the %1 is on top of the %2").arg(describe(wire), describe(other));
                }
            }
            others.append(wire);
        }
    }
    return problems;
}

} // namespace

void TestICFixtureLayout::testLayout_data()
{
    QTest::addColumn<QString>("filePath");

    const QDir componentsDir(TestUtils::cpuComponentsDir());
    const auto files = componentsDir.entryInfoList(QStringList("*.panda"), QDir::Files, QDir::Name);
    QVERIFY2(!files.empty(), "No .panda fixtures found in IC Components directory");

    for (const auto &fileInfo : files) {
        QTest::newRow(qPrintable(fileInfo.baseName())) << fileInfo.absoluteFilePath();
    }
}

void TestICFixtureLayout::testLayout()
{
    QFETCH(QString, filePath);

    // The tests don't draw, so their wires have no shape unless this is on
    const auto restoreRendering = qScopeGuard([rendering = Application::renderingEnabled] { Application::renderingEnabled = rendering; });
    Application::renderingEnabled = true;

    QFile file(filePath);
    QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(QString("Could not open %1").arg(filePath)));

    QDataStream stream(&file);
    const QVersionNumber version = Serialization::readPandaHeader(stream);

    WorkSpace workspace;
    workspace.load(stream, version, QFileInfo(filePath).absolutePath());

    const auto elements = workspace.scene()->elements();
    const QStringList problems = overlappingParts(elements) + frameProblems(elements) + hiddenWires(elements, wiresOf(elements));
    QVERIFY2(problems.isEmpty(), qPrintable(QString("%1 problems:\n%2").arg(problems.size()).arg(problems.mid(0, 40).join('\n'))));
}
