// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPresenters.h"

#include <cmath>
#include <limits>
#include <memory>

#include <QCoreApplication>
#include <QFont>
#include <QGraphicsSimpleTextItem>
#include <QImage>
#include <QList>
#include <QMetaEnum>
#include <QPainter>
#include <QScopeGuard>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryDir>
#include <QTest>

#include "App/Core/ThemeManager.h"
#include "App/Element/BodyMeasure.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/Element/IC.h"
#include "App/Presentation/ElementPresenter.h"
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

void TestElementPresenters::testBuildingMeasuresOnceMoreThanThePicture()
{
    // A gate's first picture is measured for the pivot it gives. The ports, the theme and the picture are then one
    // change, measured as the constructor ends
    const TestElementPresentersDetail::MeasureCounter counter;
    const std::unique_ptr<Element> gate(ElementFactory::buildElement(ElementType::And));
    QCOMPARE(counter.measures(), 2);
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
