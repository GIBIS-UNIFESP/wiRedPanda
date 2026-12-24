// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPresenters.h"

#include <memory>

#include <QList>
#include <QMetaEnum>
#include <QTest>

#include "App/Element/BodyMeasure.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Presentation/ElementPresenter.h"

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

void TestElementPresenters::testBuildingMeasuresOnceMoreThanThePicture()
{
    // A gate's first picture is measured for the pivot it gives. The ports, the theme and the picture are then one
    // change, measured as the constructor ends
    const TestElementPresentersDetail::MeasureCounter counter;
    const std::unique_ptr<Element> gate(ElementFactory::buildElement(ElementType::And));
    QCOMPARE(counter.measures(), 2);
}
