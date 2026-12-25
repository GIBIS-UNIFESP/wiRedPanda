// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestAppearanceKey.h"

#include <cmath>
#include <memory>

#include <QCoreApplication>
#include <QScopeGuard>
#include <QTest>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"

namespace TestAppearanceKeyDetail {

/// An element with its key at hand.
class Keyed
{
public:
    explicit Keyed(const ElementType type)
        : m_element(ElementFactory::buildElement(type))
    {
    }

    Element *operator->() const { return m_element.get(); }
    AppearanceKey key() const { return ElementPresenter::of(m_element->elementType()).appearanceKey(*m_element); }

private:
    std::unique_ptr<Element> m_element;
};

} // namespace TestAppearanceKeyDetail

using TestAppearanceKeyDetail::Keyed;

void TestAppearanceKey::testATextsKeyHasTheHintAsTranslated()
{
    const Keyed text(ElementType::Text);
    const AppearanceKey untranslated = text.key();
    QVERIFY(!untranslated.text.isEmpty());

    TestUtils::TagEveryStringTranslator translator;
    QCoreApplication::installTranslator(&translator);
    const auto remove = qScopeGuard([&translator] { QCoreApplication::removeTranslator(&translator); });
    QVERIFY(text.key() != untranslated);

    // With a label there is no hint, in any language, and what the label says is no matter
    text->setLabel("one");
    const AppearanceKey labelled = text.key();
    QVERIFY(labelled.text.isEmpty());
    text->setLabel("two");
    QVERIFY(text.key() == labelled);
}

void TestAppearanceKey::testADisplaysColourIsInItsKeyWhileASegmentIsLit()
{
    const Keyed display(ElementType::Display14);
    const auto keyIn = [&display](const QString &colour) {
        display->setParam(ParamId::Colour, colour);
        return display.key();
    };
    for (const bool lit : {false, true, false}) {
        display->inputPort(3)->setStatus(lit ? Status::Active : Status::Inactive);
        QCOMPARE(keyIn("Red") != keyIn("Blue"), lit);
    }
}

void TestAppearanceKey::testADialsKeyTellsHowManyMarksItHas()
{
    const Keyed dial(ElementType::InputRotary);
    dial->setOutputSize(6);
    dial->setParam(ParamId::Position, 2);
    const AppearanceKey ofSix = dial.key();
    dial->setOutputSize(10);
    dial->setParam(ParamId::Position, 2);
    QVERIFY(dial.key() != ofSix);
}

void TestAppearanceKey::testATurnIsTheSameHoweverManyTimesAround()
{
    // Of a picture with labels, and of a body with an icon
    for (const ElementType type : {ElementType::SRLatch, ElementType::TruthTable}) {
        const Keyed element(type);
        element->setRotation(90);
        const AppearanceKey quarter = element.key();
        QCOMPARE(quarter.rotation, 90.0);
        for (const int turns : {-3, -1, 2}) {
            element->setRotation(90 + (360 * turns));
            QVERIFY2(element.key() == quarter, qPrintable(QString::number(turns)));
        }
    }
    QCOMPARE(ElementPictures::canonicalTurn(-1e-20), 0.0);
}

void TestAppearanceKey::testKeysAreComparedExactly()
{
    // Each is apart from the next by less than Qt's comparison of rectangles sees
    AppearanceKey key;
    key.footprint = {-8, 0, 64, 128};
    for (const auto number : {0U, 2U, 3U}) {
        AppearanceKey other = key;
        other.footprint.at(number) = std::nextafter(key.footprint.at(number), 1000.0);
        QVERIFY2(other != key, qPrintable(QString::number(number)));
    }

    // 0 and -0 are equal, so they need one hash
    AppearanceKey negative = key;
    negative.footprint.at(1) = -0.0;
    negative.rotation = -0.0;
    QVERIFY(negative == key);
    QCOMPARE(qHash(negative, 1), qHash(key, 1));
}
