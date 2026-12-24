// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPresenters.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>

#include <QCoreApplication>
#include <QFont>
#include <QGraphicsSimpleTextItem>
#include <QImage>
#include <QKeySequence>
#include <QList>
#include <QMetaEnum>
#include <QPainter>
#include <QProcess>
#include <QProcessEnvironment>
#include <QScopeGuard>
#include <QStringList>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryDir>
#include <QTest>

#include "App/Core/ThemeManager.h"
#include "App/Element/BodyMeasure.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/InputButton.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/Element/GraphicElements/TruthTable.h"
#include "App/Element/IC.h"
#include "App/Element/LabelMeasure.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Presentation/LabelMetrics.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace TestElementPresentersDetail {

/// Every value of ElementType, those no element can be built as included.
QList<ElementType> allTypes()
{
    const auto names = QMetaEnum::fromType<ElementType>();
    QList<ElementType> types;
    for (int key = 0; key < names.keyCount(); ++key) {
        types.append(static_cast<ElementType>(names.value(key)));
    }
    return types;
}

/// Counts the measures asked of the presenters while it is installed in front of them.
class MeasureCounter final : public BodyMeasure
{
public:
    MeasureCounter() { BodyMeasure::install(this); }
    ~MeasureCounter() override { installPresenters(); }

    Q_DISABLE_COPY_MOVE(MeasureCounter)

    BodyShape measure(const Element &element) const override
    {
        ++m_measures;
        return ElementPresenter::of(element.elementType()).measure(element);
    }

    int measures() const { return m_measures; }

private:
    mutable int m_measures = 0;
};

/// The body FixedMeasure gives, which no presenter does.
const BodyShape fixedShape{.body = {-3, -4, 30, 20}, .centre = {7, 5}};

/// Measures every element alike, as a test of the model without its presentation could.
class FixedMeasure final : public BodyMeasure
{
public:
    BodyShape measure(const Element &) const override { return fixedShape; }
};

/// In the environment of a process, has buildWithNoMeasure() run in it.
constexpr const char *childVariable = "WIREDPANDA_TEST_NO_MEASURE";

} // namespace TestElementPresentersDetail

void TestElementPresenters::testTheTypesWithAPresenterAreThoseThatCanBeBuilt()
{
    for (const ElementType type : TestElementPresentersDetail::allTypes()) {
        const bool presented = (ElementPresenter::find(type) != nullptr);
        QVERIFY2(presented == ElementFactory::hasCreator(type), qPrintable(ElementFactory::typeToText(type)));
    }
}

void TestElementPresenters::testAnElementIsBuiltWithTheBodyItsPresenterMeasures()
{
    for (const ElementType type : TestElementPresentersDetail::allTypes()) {
        if (!ElementFactory::hasCreator(type)) {
            continue;
        }
        const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
        const BodyShape body = ElementPresenter::of(type).measure(*element);
        const QByteArray name = ElementFactory::typeToText(type).toUtf8();
        QVERIFY2(BodyMeasure::installed().measure(*element) == body, name.constData());
        QVERIFY2(element->body() == body, name.constData());
        QVERIFY2(element->pixmapCenter() == body.centre, name.constData());
    }
}

void TestElementPresenters::testANonFiniteFootprintIsDrawn()
{
    // A port at a position that is not finite (no file reaches one: the loader refuses it) makes a footprint that is not
    // finite. It is measured and drawn as it is, never converted to whole numbers (a cast of NaN to an int is undefined)
    for (const ElementType type : {ElementType::Mux, ElementType::Demux, ElementType::TruthTable, ElementType::IC}) {
        const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
        if (auto *ic = qobject_cast<IC *>(element.get())) {
            ic->loadFile(TestUtils::cpuComponentsDir() + "level1_d_latch.panda", TestUtils::cpuComponentsDir());
        }
        QVERIFY(element->inputSize() > 0);
        element->inputPort(0)->setPos(std::numeric_limits<qreal>::quiet_NaN(), 0);
        element->setFlippedX(true); // measures the body again

        QVERIFY2(std::isnan(element->body().body.width()), qPrintable(ElementFactory::typeToText(type)));
        QImage image(QSize(200, 200), QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOptionGraphicsItem option;
        element->paint(&painter, &option, nullptr);
        painter.end();
    }
}

void TestElementPresenters::testARotarysBodyHoldsItsDialPastASmallPicture()
{
    // The marks and the arrow keep their places whatever picture the dial shows: over a small clear one they are all
    // that is drawn, past its edges, and the body holds them
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("small.png");
    QImage clear(QSize(16, 16), QImage::Format_ARGB32);
    clear.fill(Qt::transparent);
    QVERIFY(clear.save(path, "PNG"));

    const std::unique_ptr<Element> rotary(ElementFactory::buildElement(ElementType::InputRotary));
    rotary->setAppearance(false, path);
    for (const int outputs : {2, 4, 8}) {
        rotary->setOutputSize(outputs);
        QImage canvas(QSize(256, 256), QImage::Format_ARGB32);
        canvas.fill(Qt::transparent);
        const QPoint origin(96, 96);
        QPainter painter(&canvas);
        painter.translate(origin);
        QStyleOptionGraphicsItem option;
        rotary->paint(&painter, &option, nullptr);
        painter.end();

        QRect drawn;
        for (int y = 0; y < canvas.height(); ++y) {
            for (int x = 0; x < canvas.width(); ++x) {
                if (canvas.pixelColor(x, y).alpha() != 0) {
                    drawn |= QRect(x, y, 1, 1);
                }
            }
        }
        drawn.translate(-origin);
        QVERIFY2(!QRect(0, 0, 16, 16).contains(drawn), "the dial is drawn past the picture");
        QVERIFY2(rotary->body().body.toAlignedRect().contains(drawn), qPrintable(QString::number(outputs)));
    }
}

void TestElementPresenters::testABodyIsWhatTheInstalledMeasureSays()
{
    static const TestElementPresentersDetail::FixedMeasure fixed;
    const auto restore = qScopeGuard([] { installPresenters(); });
    BodyMeasure::install(&fixed);
    for (const ElementType type : {ElementType::And, ElementType::Led, ElementType::Mux}) {
        const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
        QCOMPARE(element->body(), TestElementPresentersDetail::fixedShape);
        QCOMPARE(element->transformOriginPoint(), TestElementPresentersDetail::fixedShape.centre);
    }
}

void TestElementPresenters::testBuildingMeasuresOnceMoreThanThePicture()
{
    // A gate's first picture is measured for the pivot it gives. The ports, the theme and the picture are then one
    // change, measured as the constructor ends
    const TestElementPresentersDetail::MeasureCounter counter;
    const std::unique_ptr<Element> gate(ElementFactory::buildElement(ElementType::And));
    QCOMPARE(counter.measures(), 2);
}

void TestElementPresenters::testAProgramWithNoMeasureStopsInADebugBuild()
{
    // The assertion ends the process that fails it, so another one runs buildWithNoMeasure()
    QProcess child;
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    environment.insert(TestElementPresentersDetail::childVariable, "1");
    environment.insert("QTEST_DISABLE_STACK_DUMP", "1");
    child.setProcessEnvironment(environment);
    child.setProcessChannelMode(QProcess::MergedChannels);
    child.start(QCoreApplication::applicationFilePath(), {"TestElementPresenters", "buildWithNoMeasure"});
    QVERIFY2(child.waitForFinished(120000), qPrintable(child.errorString()));

    const QByteArray output = child.readAll();
    const bool passed = (child.exitStatus() == QProcess::NormalExit) && (child.exitCode() == 0);
#ifdef QT_NO_DEBUG
    QVERIFY2(passed, output.constData());
    // Passed, and not skipped
    QVERIFY2(output.contains("PASS   : TestElementPresenters::buildWithNoMeasure()"), output.constData());
#else
    QVERIFY2(!passed, output.constData());
    QVERIFY2(output.contains("no BodyMeasure is installed"), output.constData());
#endif
}

void TestElementPresenters::buildWithNoMeasure()
{
    if (!qEnvironmentVariableIsSet(TestElementPresentersDetail::childVariable)) {
        QSKIP("For the process testAProgramWithNoMeasureStopsInADebugBuild() starts");
    }
    BodyMeasure::install(nullptr);
    const std::unique_ptr<Element> gate(ElementFactory::buildElement(ElementType::And));
    QCOMPARE(gate->body(), BodyShape());
}

void TestElementPresenters::testTextDrawsItsHintAsASimpleTextItemDid()
{
    // The presenter draws an empty Text's hint pixel for pixel as a QGraphicsSimpleTextItem at the label's anchor draws
    // the same text in the same font and colour, and keeps its box in the body
    Text text;
    QGraphicsSimpleTextItem item(QCoreApplication::translate("Text", "Double-click to add text"));
    QFont font = item.font();
    font.setItalic(true);
    item.setFont(font);
    QColor color = ThemeManager::attributes().m_elementLabelColor;
    color.setAlpha(140);
    item.setBrush(color);
    const QPointF anchor(0, 64);

    QCOMPARE(text.body().body, QRectF(0, 0, 64, 64).united(item.boundingRect().translated(anchor)));

    // Drawn below the 64x64 picture, which the item does not cover
    const QSize size(400, 160);
    QStyleOptionGraphicsItem option;
    QImage drawn(size, QImage::Format_ARGB32_Premultiplied);
    drawn.fill(Qt::transparent);
    QPainter painter(&drawn);
    text.paint(&painter, &option, nullptr);
    painter.end();
    QImage expected(size, QImage::Format_ARGB32_Premultiplied);
    expected.fill(Qt::transparent);
    painter.begin(&expected);
    painter.translate(anchor);
    item.paint(&painter, &option, nullptr);
    painter.end();
    const QRect below(0, 64, size.width(), size.height() - 64);
    QImage blank(below.size(), QImage::Format_ARGB32_Premultiplied);
    blank.fill(Qt::transparent);
    QVERIFY2(expected.copy(below) != blank, "the item drew its text");
    QCOMPARE(drawn.copy(below), expected.copy(below));
}

void TestElementPresenters::testALabelGoesWhereItsTypePutsIt_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::addColumn<QPointF>("anchor");
    QTest::newRow("below a gate") << ElementType::And << QPointF(0, 64);
    QTest::newRow("below a multiplexer") << ElementType::Mux << QPointF(0, 64);
    QTest::newRow("below a node, half as high") << ElementType::Node << QPointF(0, 32);
    QTest::newRow("beside a buzzer") << ElementType::Buzzer << QPointF(64, 34);
    QTest::newRow("beside an audio box") << ElementType::AudioBox << QPointF(64, 34);
}

void TestElementPresenters::testALabelGoesWhereItsTypePutsIt()
{
    QFETCH(ElementType, type);
    QFETCH(QPointF, anchor);
    const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
    element->setLabel("name");
    QCOMPARE(element->labelShape().anchor, anchor);
    QCOMPARE(element->labelShape().rotation, 0);
    QCOMPARE(element->labelSceneBoundingRect().topLeft(), anchor);
}

void TestElementPresenters::testAFootprintsLabelGoesBelowIt()
{
    const auto below = [](const Element &element) { return QPointF(30, element.renderBodyBounds().bottom() + 5); };
    TruthTable table;
    QCOMPARE(table.labelShape().anchor, below(table));
    QCOMPARE(table.labelShape().rotation, 0);

    // An IC's reads down the page, loaded or not
    IC ic;
    for (const bool loaded : {false, true}) {
        if (loaded) {
            ic.loadFile(TestUtils::cpuComponentsDir() + "level1_d_latch.panda", TestUtils::cpuComponentsDir());
        }
        ic.setLabel("a long name");
        QCOMPARE(ic.labelShape().anchor, below(ic));
        QCOMPARE(ic.labelShape().rotation, 90);
        QVERIFY(ic.labelSceneBoundingRect().height() > ic.labelSceneBoundingRect().width());
    }
}

void TestElementPresenters::testALabelsBoxIsTheRoomItsTextIsDrawnIn_data()
{
    QTest::addColumn<QString>("text");
    QTest::newRow("a word") << "carry";
    QTest::newRow("lines of two lengths") << "a\nlonger one\nb";
    QTest::newRow("a line left empty") << "a\n\nb";
    QTest::newRow("marks over their letters") << QString::fromUtf8("a\xCC\x81 \xE0\xA4\x95\xE0\xA5\x8D\xE0\xA4\xB7");
}

void TestElementPresenters::testALabelsBoxIsTheRoomItsTextIsDrawnIn()
{
    QFETCH(QString, text);
    And gate;
    gate.setLabel(text);
    QGraphicsSimpleTextItem drawn(text);
    drawn.setFont(LabelMeasure::installed().font());
    QVERIFY(drawn.font().bold());
    QCOMPARE(gate.labelShape().box, drawn.boundingRect().size());
    QCOMPARE(gate.labelBoundingRect(), gate.labelSceneBoundingRect());

    gate.setLabel({});
    QVERIFY(gate.labelShape().box.isEmpty());
    QVERIFY(gate.labelBoundingRect().isNull());
}

void TestElementPresenters::testALabelsBoxGoesWithItsText()
{
    // The text the box was measured for is kept with it, and a change of anything else leaves both
    And gate;
    const auto measuredFor = [&gate](const QString &text) {
        return (gate.labelShape().text == text) && (gate.labelShape().box == LabelMetrics::size(text));
    };
    gate.setLabel("sum");
    QVERIFY(measuredFor("sum"));
    gate.setInputSize(6);
    gate.setRotation(180);
    QVERIFY(measuredFor("sum"));
    gate.setLabel("the sum of both");
    QVERIFY(measuredFor("the sum of both"));

    // The key that works an input is part of the text
    InputButton button;
    button.setLabel("reset");
    const qreal width = button.labelShape().box.width();
    button.setTrigger(Qt::Key_R);
    QCOMPARE(button.labelShape().text, "reset (R)");
    QVERIFY(button.labelShape().box.width() > width);
}

void TestElementPresenters::testATextMeasuredBeforeIsNotLaidOutAgain()
{
    // By how long the same texts take a second time, against the first; the least of several runs, each with texts of
    // its own
    using TestUtils::ThreadCpuTimer;
    const auto timeToMeasure = [](const QStringList &texts) {
        ThreadCpuTimer timer;
        timer.start();
        for (const QString &text : texts) {
            LabelMetrics::size(text);
        }
        return std::max<qint64>(timer.elapsed(), 1);
    };

    // Texts no other run in this process had, were the test repeated
    static int next = 0;
    qint64 first = std::numeric_limits<qint64>::max();
    qint64 second = first;
    for (int run = 0; run < 9; ++run) {
        QStringList texts;
        for (int i = 0; i < 500; ++i) {
            texts.append(QString("register %1").arg(next++));
        }
        first = std::min(first, timeToMeasure(texts));
        second = std::min(second, timeToMeasure(texts));
    }
    QVERIFY2(first > second * 5, qPrintable(QString("%1 the first time, %2 the second").arg(first).arg(second)));
}

void TestElementPresenters::testTheBoxesKeptTakeNoMoreThanTheirBudget()
{
    const QString early = "measured early";
    const QSizeF box = LabelMetrics::size(early);

    // Four budgets' worth of texts, counting their characters alone
    const QString padding(512, 'x');
    const qsizetype count = 4 * LabelMetrics::boxesBudget / (padding.size() * qsizetype(sizeof(QChar)));
    qsizetype most = 0;
    for (qsizetype i = 0; i < count; ++i) {
        LabelMetrics::size(padding + QString::number(i));
        most = std::max(most, LabelMetrics::boxesHeld());
    }
    QVERIFY2(most <= LabelMetrics::boxesBudget, qPrintable(QString::number(most)));
    QVERIFY2(most > LabelMetrics::boxesBudget * 9 / 10, qPrintable(QString::number(most)));

    // The early one was given up, and measures the same again
    const qsizetype held = LabelMetrics::boxesHeld();
    QCOMPARE(LabelMetrics::size(early), box);
    QVERIFY(LabelMetrics::boxesHeld() != held);
    QCOMPARE(LabelMetrics::size("early").height(), box.height());
}

void TestElementPresenters::testATextsBodyGrowsWithItsLabel()
{
    // So that a click anywhere on the text is on the element
    Text text;
    const QRectF body = text.body().body;
    text.setLabel(QString(100, 'w'));
    QVERIFY(!body.contains(text.labelBoundingRect()));
    QVERIFY(text.body().body.contains(text.labelBoundingRect()));
}
