// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestElementBodySnapshot.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QImage>
#include <QLibraryInfo>
#include <QMetaEnum>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QSet>
#include <QStyleOptionGraphicsItem>
#include <QSvgRenderer>
#include <QTemporaryDir>
#include <QTest>
#include <QVersionNumber>

#include "App/Core/ThemeManager.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElementInput.h"
#include "App/Element/GraphicElements/Node.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

// A named namespace: a unity build can put this file in one translation unit with other snapshots' helpers.
namespace ElementBodySnapshotDetail {

/// The space around an element's extent in its atlas cell.
constexpr int kMargin = 4;

/// How far a mask reaches past what it covers.
constexpr int kMaskPadding = 2;

/// The side of a Text's picture, past which its bounds follow the hint and the label.
constexpr int kTextPictureSide = 64;

/// The corner radius of the selection outline every element draws over its bounds.
constexpr int kSelectionRadius = 5;

QString goldenDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/Integration/BodySnapshot/";
}

/// Where the atlases live that 32-bit x86 draws apart from every other platform.
QString i386GoldenDir()
{
    return goldenDir() + "i386/";
}

/**
 * \brief The golden atlas named \a name for this platform.
 * \details Debian's 32-bit x86 Qt does its floating point on the x87 unit, whose rounding differs from SSE2's, so its
 * rasteriser draws a few antialiased pixels apart (one per cell on the Mux's and Demux's round-joined corners, where the
 * same Qt on amd64 does not). Such an atlas has its own golden in i386GoldenDir(), compared there as exactly as the
 * shared one is everywhere else. Regenerating on 32-bit x86 rewrites those and every shared atlas it draws within the
 * tolerance, so the shared ones are regenerated on a 64-bit platform, and a new 32-bit x86 one is the run's actual
 * image of an atlas that fails there.
 */
QString atlasGolden(const QString &name)
{
#ifdef Q_PROCESSOR_X86_32
    if (const QString own = i386GoldenDir() + name; QFileInfo::exists(own)) {
        return own;
    }
#endif
    return goldenDir() + name;
}

/// An IC takes its body from its definition.
QString icFile()
{
    return TestUtils::fullAdderIcFile();
}

/// One state an element is put in before it is oriented.
struct BodyState {
    QString name;
    std::function<void(GraphicElement *)> apply;
};

/// A type, or an IC from one source, and the states its body is pinned in.
struct BodyCase {
    QString name;
    std::function<std::unique_ptr<GraphicElement>()> build;
    QList<BodyState> states;
    bool themed = false; ///< Whether its picture follows the theme, so it is pinned in both.
};

/// Custom appearances of another size than the built-in pictures, asymmetric so that every orientation shows.
class CustomPictures
{
public:
    CustomPictures()
    {
        QImage image(96, 48, QImage::Format_ARGB32);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        painter.fillRect(0, 0, 96, 48, QColor(40, 120, 200));
        painter.fillRect(8, 8, 40, 32, QColor(240, 200, 40));
        painter.fillRect(56, 8, 32, 16, QColor(200, 40, 80));
        painter.end();
        m_png = m_dir.filePath("custom.png");
        image.save(m_png, "PNG");

        m_svg = m_dir.filePath("custom.svg");
        QFile svg(m_svg);
        if (svg.open(QIODevice::WriteOnly)) {
            svg.write("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"80\" height=\"40\" viewBox=\"0 0 80 40\">"
                      "<rect x=\"1\" y=\"1\" width=\"78\" height=\"38\" fill=\"#33aa77\" stroke=\"#112233\" stroke-width=\"2\"/>"
                      "<circle cx=\"20\" cy=\"20\" r=\"10\" fill=\"#ffcc00\"/>"
                      "<rect x=\"50\" y=\"8\" width=\"20\" height=\"10\" fill=\"#cc2244\"/>"
                      "</svg>");
        }
    }

    bool isValid() const { return m_dir.isValid() && QFileInfo::exists(m_png) && QFileInfo::exists(m_svg); }
    const QString &png() const { return m_png; }
    const QString &svg() const { return m_svg; }

private:
    QTemporaryDir m_dir;
    QString m_png;
    QString m_svg;
};

const QStringList &colours()
{
    static const QStringList list{"White", "Red", "Green", "Blue", "Purple"};
    return list;
}

QString onOff(const bool on)
{
    return on ? QStringLiteral("on") : QStringLiteral("off");
}

/**
 * \brief Drives \a element's inputs from the bits of \a pattern, port 0 the lowest, and redraws it as the simulation
 * does.
 * \details Each input is wired to a source in the element's scene, which owns them: a VCC where its bit is set, a GND
 * elsewhere. An input reads its wire wherever the element is turned or moved, while one without a wire goes back to
 * its default status each time its ports are laid out or moved.
 */
void driveInputs(GraphicElement *element, const quint32 pattern)
{
    CircuitBuilder builder(qobject_cast<Scene *>(element->scene()));
    for (int index = 0; index < element->inputSize(); ++index) {
        auto *source = ElementFactory::buildElement(((pattern >> index) & 1U) ? ElementType::InputVcc : ElementType::InputGnd);
        builder.add(source);
        builder.connect(source, 0, element, index);
    }
    element->refresh();
}

/// Has \a node's simulation see \a status on its input, which colours its wireless indicator.
void driveNode(Node *node, const Status status)
{
    const std::unique_ptr<GraphicElement> source(ElementFactory::buildElement(ElementType::InputVcc));
    source->initSimulationVectors(0, 1);
    source->setOutputValue(status);
    node->initSimulationVectors(1, 1);
    node->connectPredecessor(0, source.get(), 0);
    node->updateLogic();
    node->connectPredecessor(0, nullptr, 0);
}

QList<BodyState> inputCounts(const QList<int> &counts)
{
    QList<BodyState> states;
    for (const int count : counts) {
        states.append({QString("in=%1").arg(count), [count](GraphicElement *e) { e->setInputSize(count); }});
    }
    return states;
}

QList<BodyState> customAppearances(const CustomPictures &custom)
{
    return {{"custom.png", [&custom](GraphicElement *e) { e->setAppearance(false, custom.png()); }},
            {"custom.svg", [&custom](GraphicElement *e) { e->setAppearance(false, custom.svg()); }}};
}

QList<BodyState> defaultOnly()
{
    return {{"default", [](GraphicElement *) {}}};
}

QList<BodyState> switchable(const CustomPictures &custom)
{
    return {{"off", [](GraphicElement *e) { static_cast<GraphicElementInput *>(e)->setOn(false); }},
            {"on", [](GraphicElement *e) { static_cast<GraphicElementInput *>(e)->setOn(true); }},
            {"on custom.png", [&custom](GraphicElement *e) {
                 static_cast<GraphicElementInput *>(e)->setOn(true);
                 e->setAppearance(false, custom.png());
             }}};
}

QList<BodyState> ledStates(const CustomPictures &custom)
{
    QList<BodyState> states;
    for (const auto &colour : colours()) {
        for (const bool on : {false, true}) {
            states.append({QString("in=1 %1 %2").arg(colour, onOff(on)), [colour, on](GraphicElement *e) {
                               e->setColor(colour);
                               driveInputs(e, on ? 1U : 0U);
                           }});
        }
    }
    for (int inputs = 2; inputs <= 4; ++inputs) {
        for (quint32 code = 0; code < (1U << inputs); ++code) {
            states.append({QString("in=%1 code=%2").arg(inputs).arg(code), [inputs, code](GraphicElement *e) {
                               e->setInputSize(inputs);
                               driveInputs(e, code);
                           }});
        }
    }
    states.append({"in=1 Red on custom.png", [&custom](GraphicElement *e) {
                       e->setColor("Red");
                       driveInputs(e, 1U);
                       e->setAppearance(false, custom.png());
                   }});
    return states;
}

QList<BodyState> displayStates(const int inputs, const CustomPictures &custom)
{
    const quint32 all = (1U << inputs) - 1U;
    const QList<std::pair<QString, quint32>> patterns{{"none", 0U}, {"even", 0x55555555U & all}, {"odd", 0xAAAAAAAAU & all}};
    QList<BodyState> states;
    for (const auto &colour : colours()) {
        states.append({colour + " all", [colour, all](GraphicElement *e) {
                           e->setColor(colour);
                           driveInputs(e, all);
                       }});
    }
    for (const auto &[name, pattern] : patterns) {
        states.append({"Red " + name, [pattern](GraphicElement *e) {
                           e->setColor("Red");
                           driveInputs(e, pattern);
                       }});
    }
    states.append({"Red all custom.svg", [&custom, all](GraphicElement *e) {
                       e->setColor("Red");
                       driveInputs(e, all);
                       e->setAppearance(false, custom.svg());
                   }});
    return states;
}

/// An audio output's input is wired: one that is not is not valid, and stays silent whatever its input reads.
QList<BodyState> audioStates()
{
    return {{"stopped", [](GraphicElement *e) { driveInputs(e, 0U); }}, {"playing", [](GraphicElement *e) { driveInputs(e, 1U); }}};
}

QList<BodyState> rotaryStates(const CustomPictures &custom)
{
    QList<BodyState> states;
    QList<std::pair<int, int>> positions;
    for (int outputs = 2; outputs <= 16; ++outputs) {
        positions.append({outputs, outputs - 1});
    }
    positions.append({16, 0});
    for (const auto &[outputs, position] : std::as_const(positions)) {
        states.append({QString("out=%1 at=%2").arg(outputs).arg(position), [outputs, position](GraphicElement *e) {
                           e->setOutputSize(outputs);
                           static_cast<GraphicElementInput *>(e)->setOn(true, position);
                       }});
    }
    states.append({"out=4 at=1 custom.png", [&custom](GraphicElement *e) {
                       e->setOutputSize(4);
                       static_cast<GraphicElementInput *>(e)->setOn(true, 1);
                       e->setAppearance(false, custom.png());
                   }});
    return states;
}

QList<BodyState> muxStates()
{
    QList<BodyState> states;
    for (int data = 2; data <= 8; ++data) {
        int selectLines = 1;
        while ((1 << selectLines) < data) {
            ++selectLines;
        }
        const int inputs = data + selectLines;
        states.append({QString("data=%1 in=%2").arg(data).arg(inputs), [inputs](GraphicElement *e) { e->setInputSize(inputs); }});
    }
    return states;
}

QList<BodyState> demuxStates()
{
    QList<BodyState> states;
    for (int outputs = 2; outputs <= 8; ++outputs) {
        states.append({QString("out=%1").arg(outputs), [outputs](GraphicElement *e) { e->setOutputSize(outputs); }});
    }
    return states;
}

QList<BodyState> truthTableStates()
{
    QList<BodyState> states;
    for (int inputs = 2; inputs <= 8; ++inputs) {
        states.append({QString("in=%1 out=1").arg(inputs), [inputs](GraphicElement *e) { TestUtils::applyPortCounts(e, inputs, 1); }});
    }
    for (int outputs = 2; outputs <= 8; ++outputs) {
        states.append({QString("in=8 out=%1").arg(outputs), [outputs](GraphicElement *e) { TestUtils::applyPortCounts(e, 8, outputs); }});
    }
    return states;
}

QList<BodyState> nodeStates()
{
    QList<BodyState> states{{"none", [](GraphicElement *) {}}};
    for (const auto mode : {WirelessMode::Tx, WirelessMode::Rx}) {
        const QString modeName = (mode == WirelessMode::Tx) ? "Tx" : "Rx";
        states.append({modeName, [mode](GraphicElement *e) { static_cast<Node *>(e)->setWirelessMode(mode); }});
        for (const auto status : {Status::Inactive, Status::Active, Status::Error}) {
            states.append({modeName + ' ' + TestUtils::snapshotStatus(status), [mode, status](GraphicElement *e) {
                               auto *node = static_cast<Node *>(e);
                               node->setWirelessMode(mode);
                               driveNode(node, status);
                           }});
        }
    }
    return states;
}

QList<BodyState> textStates()
{
    return {{"empty", [](GraphicElement *) {}}, {"labelled", [](GraphicElement *e) { e->setLabel("Notes"); }}};
}

std::function<std::unique_ptr<GraphicElement>()> builderOf(const ElementType type)
{
    return [type] { return std::unique_ptr<GraphicElement>(ElementFactory::buildElement(type)); };
}

/// Every case: each creatable type but IC under its own name, then an IC from a file and an embedded one.
QList<BodyCase> bodyCases(const CustomPictures &custom)
{
    QList<BodyCase> cases;
    const auto add = [&cases](const ElementType type, const QList<BodyState> &states, const bool themed = false) {
        cases.append({ElementFactory::typeToText(type), builderOf(type), states, themed});
    };

    for (const auto type : {ElementType::And, ElementType::Or, ElementType::Nand, ElementType::Nor, ElementType::Xor, ElementType::Xnor}) {
        add(type, inputCounts({2, 8}) + ((type == ElementType::And) ? customAppearances(custom) : QList<BodyState>{}));
    }
    add(ElementType::Not, defaultOnly());
    add(ElementType::InputVcc, defaultOnly());
    add(ElementType::InputGnd, defaultOnly());
    add(ElementType::InputButton, switchable(custom));
    add(ElementType::InputSwitch, switchable(custom));
    add(ElementType::Clock, switchable(custom));
    add(ElementType::InputRotary, rotaryStates(custom));
    add(ElementType::Led, ledStates(custom));
    add(ElementType::Display7, displayStates(8, custom));
    add(ElementType::Display14, displayStates(15, custom));
    add(ElementType::Display16, displayStates(17, custom));
    add(ElementType::Buzzer, audioStates());
    add(ElementType::AudioBox, audioStates());
    for (const auto type : {ElementType::DLatch, ElementType::SRLatch, ElementType::DFlipFlop, ElementType::JKFlipFlop,
                            ElementType::SRFlipFlop, ElementType::TFlipFlop}) {
        add(type, defaultOnly(), true);
    }
    add(ElementType::Mux, muxStates());
    add(ElementType::Demux, demuxStates());
    add(ElementType::TruthTable, truthTableStates());
    add(ElementType::Node, nodeStates());
    add(ElementType::Line, defaultOnly());
    add(ElementType::Text, textStates());

    const auto loadIc = [](IC *ic) { ic->loadFile(icFile(), QFileInfo(icFile()).absolutePath()); };
    cases.append({"IC-file",
                  [loadIc] {
                      auto ic = std::make_unique<IC>();
                      loadIc(ic.get());
                      return std::unique_ptr<GraphicElement>(std::move(ic));
                  },
                  defaultOnly()});
    cases.append({"IC-embedded",
                  [] {
                      auto ic = std::make_unique<IC>();
                      QFile file(icFile());
                      if (file.open(QIODevice::ReadOnly)) {
                          ic->loadFromBlob(file.readAll(), QFileInfo(icFile()).absolutePath());
                      }
                      ic->setBlobName("full_adder");
                      return std::unique_ptr<GraphicElement>(std::move(ic));
                  },
                  defaultOnly()});
    return cases;
}

/// The themes a case is pinned in, by the suffix of its golden.
QList<std::pair<Theme, QString>> themesOf(const BodyCase &bodyCase)
{
    QList<std::pair<Theme, QString>> themes{{Theme::Light, QString()}};
    if (bodyCase.themed) {
        themes.append({Theme::Dark, QStringLiteral("_dark")});
    }
    return themes;
}

/// The element of \a bodyCase in \a state and \a orientation, in \a scene.
std::unique_ptr<GraphicElement> configure(Scene *scene, const BodyCase &bodyCase, const BodyState &state, const TestUtils::Orientation &orientation)
{
    auto element = bodyCase.build();
    scene->addItem(element.get());
    state.apply(element.get());
    TestUtils::orient(element.get(), orientation);
    return element;
}

QString rectText(const QRectF &rect)
{
    return TestUtils::snapshotPoint(rect.topLeft()) + ',' + TestUtils::snapshotPoint({rect.width(), rect.height()});
}

/// The child items that draw with the element's body: the Node's wireless indicator and the Text's hint. The ports and
/// the label are left out, the port-layout and label goldens pinning them, and so is a child that draws nothing.
QList<QGraphicsItem *> drawingChildren(const GraphicElement *element)
{
    QList<QGraphicsItem *> children;
    const auto items = element->childItems();
    for (auto *child : items) {
        if (child->isVisible() && (child->type() != Port::Type) && (child != SnapshotAccess::label(element))
            && !child->boundingRect().isEmpty()) {
            children.append(child);
        }
    }
    return children;
}

/// Whether \a element's bounds follow the platform's font: a Text's take its hint's and its label's.
bool boundsFollowFont(const GraphicElement *element)
{
    return element->elementType() == ElementType::Text;
}

/// The geometry of \a element, on one line, with a line per child item that draws. Each transform is the item's whole
/// one, its rotation and flips, as the scene applies it to the element at the origin.
QStringList describe(const QString &state, const GraphicElement *element)
{
    QStringList lines;
    lines << QString("  %1 rot=%2 flipX=%3 flipY=%4 bounds=%5 centre=%6 xf=%7 pix=%8")
                 .arg(state,
                      TestUtils::snapshotNumber(element->rotation()),
                      QString::number(element->isFlippedX()),
                      QString::number(element->isFlippedY()),
                      boundsFollowFont(element) ? QStringLiteral("font") : rectText(element->boundingRect()),
                      TestUtils::snapshotPoint(element->pixmapCenter()),
                      TestUtils::snapshotTransform(element->sceneTransform()),
                      SnapshotAccess::pixmapIdentity(element));
    for (const auto *child : drawingChildren(element)) {
        const bool text = boundsFollowFont(element);
        lines << QString("    child z=%1 pos=%2 xf=%3 size=%4")
                     .arg(TestUtils::snapshotNumber(child->zValue()),
                          TestUtils::snapshotPoint(child->pos()),
                          TestUtils::snapshotTransform(child->sceneTransform()),
                          text ? QStringLiteral("font") : TestUtils::snapshotPoint({child->boundingRect().width(), child->boundingRect().height()}));
    }
    return lines;
}

/// The scene rectangle \a element draws in: its bounds and its child items'. A Text's are its picture's, the rest
/// following this platform's font.
QRectF extent(const GraphicElement *element)
{
    if (boundsFollowFont(element)) {
        return element->sceneTransform().mapRect(QRectF(0, 0, kTextPictureSide, kTextPictureSide));
    }
    QRectF rect = element->sceneBoundingRect();
    for (const auto *child : drawingChildren(element)) {
        rect |= child->sceneBoundingRect();
    }
    return rect;
}

/// The resource path of the SVG \a element displays, or empty when it displays another kind of picture.
QString displayedSvg(const GraphicElement *element)
{
    static const QRegularExpression oriented(QStringLiteral(":oriented$"));
    QString source = SnapshotAccess::pixmapIdentity(element).section(':', 1);
    source.remove(oriented);
    return (source.startsWith(':') && source.endsWith(".svg")) ? source : QString();
}

/// The SVG at \a path with an id on each <text> element that has none, as the pictures get one when they are
/// counter-oriented, so that a renderer can measure it; empty when the file cannot be read.
QString svgWithTextIds(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    static const QRegularExpression textTag(QStringLiteral("<text\\b[^>]*>"));
    static const QRegularExpression idAttribute(QStringLiteral("\\bid\\s*="));
    const QString svg = QString::fromUtf8(file.readAll());
    QString out;
    qsizetype last = 0;
    int generated = 0;
    auto matches = textTag.globalMatch(svg);
    while (matches.hasNext()) {
        const auto match = matches.next();
        out += svg.mid(last, match.capturedStart() - last);
        QString tag = match.captured(0);
        if (!idAttribute.match(tag).hasMatch()) {
            tag.insert(5, QString(" id=\"body-snapshot-text-%1\"").arg(generated++));
        }
        out += tag;
        last = match.capturedEnd();
    }
    return out + svg.mid(last);
}

/// One <text> of a picture: where its centre is and the mask over its glyphs, both in the picture's pixels.
struct TextInk {
    QPointF centre;     ///< The centre of the text's box, which the picture turns it about.
    QImage mask;        ///< kMaskColour over each pixel the glyphs paint and kMaskPadding around it, clear elsewhere.
    QPoint maskOrigin;  ///< Where the mask's top left corner is.
    bool inked = false; ///< Whether the glyphs paint any pixel.
    bool placed = true; ///< Whether nothing but the text's own box places it (no transform from the groups around it).
};

/// The <text> elements of the SVG at \a path, each drawn alone where the picture draws it, on this platform's fonts.
const QList<TextInk> &svgTextInk(const QString &path)
{
    static QHash<QString, QList<TextInk>> cache;
    if (const auto it = cache.constFind(path); it != cache.constEnd()) {
        return it.value();
    }

    const QString svg = svgWithTextIds(path);
    QSvgRenderer renderer(svg.toUtf8());
    QList<TextInk> texts;
    static const QRegularExpression textId(QStringLiteral("<text\\b[^>]*\\bid\\s*=\\s*\"([^\"]*)\""));
    auto matches = textId.globalMatch(svg);
    while (matches.hasNext()) {
        const QString id = matches.next().captured(1);
        const QRectF box = renderer.boundsOnElement(id);
        const QRect area = box.toAlignedRect().adjusted(-kMaskPadding, -kMaskPadding, kMaskPadding, kMaskPadding);

        QImage glyphs(area.size(), QImage::Format_ARGB32_Premultiplied);
        glyphs.fill(Qt::transparent);
        QPainter painter(&glyphs);
        painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
        renderer.render(&painter, id, box.translated(-area.topLeft()));
        painter.end();

        TextInk text{box.center(), QImage(area.size(), QImage::Format_ARGB32_Premultiplied), area.topLeft(), false,
                     renderer.transformForElement(id).isIdentity()};
        text.mask.fill(Qt::transparent);
        QPainter maskPainter(&text.mask);
        for (int y = 0; y < glyphs.height(); ++y) {
            for (int x = 0; x < glyphs.width(); ++x) {
                if (qAlpha(glyphs.pixel(x, y)) != 0) {
                    text.inked = true;
                    maskPainter.fillRect(QRect(x - kMaskPadding, y - kMaskPadding, 2 * kMaskPadding + 1, 2 * kMaskPadding + 1),
                                         QColor::fromRgb(TestUtils::kMaskColour));
                }
            }
        }
        maskPainter.end();
        texts.append(text);
    }
    return cache.insert(path, texts).value();
}

/**
 * \brief Masks what this platform's font decides in \a element's cell \a cell of the atlas \a painter draws on,
 * \a offset taking the scene to the atlas.
 * \details In a picture, the glyphs of each <text> of its SVG, which stand upright where the element's transform takes
 * the text's centre, since the picture turns each one about its centre against the element's orientation. Of a Text's
 * cell, all but its picture's inside: its bounds hold its hint and its label, so the selection outline drawn over them,
 * rounded corners and all, falls where the font puts it, on any side of the picture and up to the corners' radius into
 * it.
 */
void maskText(QPainter &painter, const GraphicElement *element, const QTransform &offset, const QRect &cell)
{
    const QTransform toAtlas = element->sceneTransform() * offset;

    if (boundsFollowFont(element)) {
        const qreal inset = kSelectionRadius + kMaskPadding;
        const QRectF picture = QRectF(0, 0, kTextPictureSide, kTextPictureSide).adjusted(inset, inset, -inset, -inset);
        QPainterPath masked;
        masked.addRect(cell);
        QPainterPath kept;
        kept.addRect(toAtlas.mapRect(picture));
        painter.fillPath(masked.subtracted(kept), QColor::fromRgb(TestUtils::kMaskColour));
        return;
    }

    const QString svgPath = displayedSvg(element);
    if (svgPath.isEmpty()) {
        return;
    }
    for (const TextInk &text : svgTextInk(svgPath)) {
        const QPointF shift = toAtlas.map(text.centre) - text.centre;
        painter.drawImage(text.maskOrigin + QPoint(qRound(shift.x()), qRound(shift.y())), text.mask);
    }
}

/// Whether this Qt's SVG renderer draws a filter as the goldens' does: before 6.8, Qt SVG spreads a Gaussian blur
/// differently, by up to 12 per channel.
bool filtersDrawAsGoldens()
{
    return QLibraryInfo::version() >= QVersionNumber(6, 8);
}

/// The SVG \a svg rendered as a body draws it, at its own size.
QImage renderSvg(const QByteArray &svg)
{
    QSvgRenderer renderer(svg);
    QImage image(renderer.defaultSize(), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    renderer.render(&painter, QRectF(QPointF(0, 0), QSizeF(renderer.defaultSize())));
    painter.end();
    return image;
}

/// kMaskColour over each pixel the filtered elements of the SVG at \a path change, and as far around it as the widest
/// of its blurs reaches (three standard deviations, past which a blur adds less than the pixel tolerance) and
/// kMaskPadding beyond, clear elsewhere, in the picture's pixels; null when it has no filtered element or cannot be
/// read.
const QImage &svgFilterMask(const QString &path)
{
    static QHash<QString, QImage> cache;
    if (const auto it = cache.constFind(path); it != cache.constEnd()) {
        return it.value();
    }

    QImage mask;
    QFile file(path);
    if (file.open(QIODevice::ReadOnly)) {
        static const QRegularExpression filterStyle(QStringLiteral("\\bfilter\\s*:\\s*url\\([^)]*\\)"));
        static const QRegularExpression filterAttribute(QStringLiteral("\\bfilter\\s*=\\s*\"url\\([^\"]*\\)\""));
        const QByteArray svg = file.readAll();
        const QString source = QString::fromUtf8(svg);
        QString unfiltered = source;
        unfiltered.replace(filterStyle, QStringLiteral("display:none"));
        unfiltered.replace(filterAttribute, QStringLiteral("display=\"none\""));
        if (unfiltered != source) {
            static const QRegularExpression deviation(QStringLiteral("\\bstdDeviation\\s*=\\s*\"([^\"]*)\""));
            static const QRegularExpression separator(QStringLiteral("[\\s,]+"));
            double widest = 0.0;
            for (auto matches = deviation.globalMatch(source); matches.hasNext();) {
                const QStringList values = matches.next().captured(1).split(separator, Qt::SkipEmptyParts);
                for (const QString &value : values) {
                    widest = std::max(widest, value.toDouble());
                }
            }
            const QSvgRenderer renderer(svg);
            const double scale = std::max(renderer.defaultSize().width() / renderer.viewBoxF().width(),
                                          renderer.defaultSize().height() / renderer.viewBoxF().height());
            const int reach = static_cast<int>(std::ceil(3.0 * widest * scale)) + kMaskPadding;

            const QImage filtered = renderSvg(svg);
            const QImage plain = renderSvg(unfiltered.toUtf8());
            mask = QImage(filtered.size(), QImage::Format_ARGB32_Premultiplied);
            mask.fill(Qt::transparent);
            QPainter maskPainter(&mask);
            const int side = 2 * reach + 1;
            for (int y = 0; y < filtered.height(); ++y) {
                for (int x = 0; x < filtered.width(); ++x) {
                    if (filtered.pixel(x, y) != plain.pixel(x, y)) {
                        maskPainter.fillRect(QRect(x - reach, y - reach, side, side), QColor::fromRgb(TestUtils::kMaskColour));
                    }
                }
            }
        }
    }
    return cache.insert(path, mask).value();
}

/// Masks what the SVG filters of the picture \a element displays paint, turned with the element as the picture is,
/// \a offset taking the scene to the atlas; only where filtersDrawAsGoldens() does not hold.
void maskFilters(QPainter &painter, const GraphicElement *element, const QTransform &offset)
{
    if (filtersDrawAsGoldens()) {
        return;
    }
    const QString svgPath = displayedSvg(element);
    if (svgPath.isEmpty()) {
        return;
    }
    if (const QImage &mask = svgFilterMask(svgPath); !mask.isNull()) {
        painter.save();
        painter.setTransform(element->sceneTransform() * offset);
        painter.drawImage(QPoint(0, 0), mask);
        painter.restore();
    }
}

/// Paints \a element and its child items that draw onto \a painter, \a offset taking the scene to the image, as a
/// view does with antialiasing on (fast mode off). A Text's children, its hint, are this platform's font, and are not
/// painted.
void drawBody(QPainter &painter, GraphicElement *element, const QTransform &offset)
{
    QStyleOptionGraphicsItem option;
    painter.save();
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    painter.setTransform(element->sceneTransform() * offset);
    option.exposedRect = element->boundingRect();
    element->paint(&painter, &option, nullptr);
    const auto children = boundsFollowFont(element) ? QList<QGraphicsItem *>() : drawingChildren(element);
    for (auto *child : children) {
        painter.setTransform(child->sceneTransform() * offset);
        option.exposedRect = child->boundingRect();
        child->paint(&painter, &option, nullptr);
    }
    painter.restore();
}

/// The atlas of \a bodyCase: a row per state and selection (unselected above selected), a column per orientation,
/// text masked, and SVG filters where filtersDrawAsGoldens() does not hold.
QImage drawAtlas(const BodyCase &bodyCase)
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    const auto orientations = TestUtils::orientations();

    std::vector<std::unique_ptr<GraphicElement>> elements;
    QSizeF largest;
    for (const auto &state : bodyCase.states) {
        for (const auto &orientation : orientations) {
            elements.push_back(configure(scene, bodyCase, state, orientation));
            largest = largest.expandedTo(extent(elements.back().get()).size());
        }
    }

    const QSize cell(static_cast<int>(std::ceil(largest.width())) + 2 * kMargin, static_cast<int>(std::ceil(largest.height())) + 2 * kMargin);
    QImage atlas(cell.width() * static_cast<int>(orientations.size()), cell.height() * static_cast<int>(bodyCase.states.size()) * 2,
                 QImage::Format_ARGB32_Premultiplied);
    atlas.fill(Qt::white);

    QPainter painter(&atlas);
    for (qsizetype index = 0; index < static_cast<qsizetype>(elements.size()); ++index) {
        GraphicElement *element = elements.at(static_cast<std::size_t>(index)).get();
        const auto row = static_cast<int>(index / orientations.size());
        const auto column = static_cast<int>(index % orientations.size());
        for (const bool selected : {false, true}) {
            element->setSelected(selected);
            const QPoint corner(column * cell.width(), (row * 2 + (selected ? 1 : 0)) * cell.height());
            const QPointF origin = extent(element).topLeft();
            const QTransform offset = QTransform::fromTranslate(corner.x() + kMargin - origin.x(), corner.y() + kMargin - origin.y());
            // Clipped to the cell: a selected Text's outline follows its font-sized bounds past its picture
            painter.save();
            painter.setClipRect(QRect(corner, cell));
            drawBody(painter, element, offset);
            maskText(painter, element, offset, QRect(corner, cell));
            maskFilters(painter, element, offset);
            painter.restore();
        }
    }
    painter.end();

    for (auto &element : elements) {
        scene->removeItem(element.get());
    }
    return atlas;
}

} // namespace ElementBodySnapshotDetail

using namespace ElementBodySnapshotDetail;

void TestElementBodySnapshot::testEveryTypeHasACase()
{
    const CustomPictures custom;
    QVERIFY(custom.isValid());
    QSet<QString> named;
    QSet<QString> atlases;
    const auto cases = bodyCases(custom);
    for (const auto &bodyCase : cases) {
        named.insert(bodyCase.name);
        for (const auto &[theme, suffix] : themesOf(bodyCase)) {
            atlases.insert(bodyCase.name + suffix + ".png");
        }
    }

    const QMetaEnum types = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < types.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(types.value(i));
        if (TestUtils::leftOutOfDumps(type)) {
            continue;
        }
        QVERIFY2(named.contains(ElementFactory::typeToText(type)), types.key(i));
    }
    QVERIFY(named.contains("IC-file"));
    QVERIFY(named.contains("IC-embedded"));

    // Each 32-bit x86 atlas is a case's, in a theme it is pinned in, and still differs from the shared one: one equal
    // to it would hide that its renderer now draws alike
    const QStringList own = QDir(i386GoldenDir()).entryList(QDir::Files);
    for (const QString &name : own) {
        QVERIFY2(atlases.contains(name), qPrintable(name));
        const QImage shared(goldenDir() + name);
        const QImage i386(i386GoldenDir() + name);
        QVERIFY2(!shared.isNull() && !i386.isNull(), qPrintable(name));
        QVERIFY2(shared.convertToFormat(QImage::Format_ARGB32) != i386.convertToFormat(QImage::Format_ARGB32), qPrintable(name));
    }
}

void TestElementBodySnapshot::testTextMasksFindEveryLetter()
{
    // The pictures that have letters: each one's glyphs are found, paint something, and are placed by their own box, so
    // the mask falls where the picture draws them
    for (const QString &theme : {QStringLiteral("Light"), QStringLiteral("Dark")}) {
        for (const char *picture : {"D-latch", "SR-latch", "D-flipflop", "JK-flipflop", "SR-flipflop", "T-flipflop"}) {
            const QString path = ":/Components/Memory/" + theme + '/' + QString::fromLatin1(picture) + ".svg";
            const QList<TextInk> &texts = svgTextInk(path);
            QVERIFY2(!texts.isEmpty(), qPrintable(path));
            QCOMPARE(texts.size(), svgWithTextIds(path).count(QRegularExpression(QStringLiteral("<text\\b"))));
            for (const TextInk &text : texts) {
                QVERIFY2(text.placed, qPrintable(path));
                QVERIFY2(text.inked, qPrintable(path));
            }
        }
    }
}

void TestElementBodySnapshot::testGeometryMatchesGolden()
{
    TestUtils::ScopedThemeOverride themeOverride;
    const CustomPictures custom;
    QVERIFY(custom.isValid());

    QStringList lines;
    const auto cases = bodyCases(custom);
    for (const auto &bodyCase : cases) {
        for (const auto &[theme, suffix] : themesOf(bodyCase)) {
            ThemeManager::setTheme(theme);
            WorkSpace workspace;
            Scene *scene = workspace.scene();
            lines << "T " + bodyCase.name + suffix;
            for (const auto &state : bodyCase.states) {
                for (const auto &orientation : TestUtils::orientations()) {
                    const auto element = configure(scene, bodyCase, state, orientation);
                    lines << describe(state.name, element.get());
                    scene->removeItem(element.get());
                }
            }
        }
    }

    const QString mismatch = TestUtils::compareWithGolden(goldenDir() + "bodies.txt", lines.join('\n') + '\n');
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void TestElementBodySnapshot::testPixelsMatchGoldens_data()
{
    QTest::addColumn<QString>("caseName");
    QTest::addColumn<int>("theme");
    QTest::addColumn<QString>("suffix");

    const CustomPictures custom;
    const auto cases = bodyCases(custom);
    for (const auto &bodyCase : cases) {
        for (const auto &[theme, suffix] : themesOf(bodyCase)) {
            QTest::newRow(qPrintable(bodyCase.name + suffix)) << bodyCase.name << static_cast<int>(theme) << suffix;
        }
    }
}

void TestElementBodySnapshot::testPixelsMatchGoldens()
{
    QFETCH(QString, caseName);
    QFETCH(int, theme);
    QFETCH(QString, suffix);

    TestUtils::ScopedThemeOverride themeOverride;
    ThemeManager::setTheme(static_cast<Theme>(theme));
    const CustomPictures custom;
    QVERIFY(custom.isValid());

    const auto cases = bodyCases(custom);
    const auto found = std::find_if(cases.cbegin(), cases.cend(), [&caseName](const BodyCase &c) { return c.name == caseName; });
    QVERIFY(found != cases.cend());

    const QString mismatch = TestUtils::compareWithGoldenImage(atlasGolden(caseName + suffix + ".png"), drawAtlas(*found));
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}
