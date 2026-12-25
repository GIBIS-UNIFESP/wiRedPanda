// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Factory/TestElementFactory.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <utility>

#include <QByteArray>
#include <QList>
#include <QMap>
#include <QMetaEnum>
#include <QSet>
#include <QString>

#include "App/Core/Common.h"
#include "App/Core/Enums.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Scene/Scene.h"
#include "App/Simulation/KernelLogic.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace TestElementFactoryHelpers {

/// The key and built-in picture of the slot at each position of a type's appearance list.
using AppearancePositions = QList<std::pair<QString, QString>>;

} // namespace TestElementFactoryHelpers

using TestElementFactoryHelpers::AppearancePositions;

void TestElementFactory::initTestCase()
{
    // Initialize Qt translation system if needed
}

namespace {
/// Every real, buildable ElementType (excludes the Unknown placeholder and the deprecated,
/// creator-less JKLatch) -- single source of truth shared by testBuildElement_data() and
/// testTypeToTextBidirectional() instead of two independently-maintained hard-coded lists.
QVector<ElementType> buildableElementTypes()
{
    QVector<ElementType> types;
    const QMetaEnum metaEnum = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(metaEnum.value(i));
        if (type == ElementType::Unknown || type == ElementType::JKLatch) {
            continue;
        }
        types.append(type);
    }
    return types;
}
} // namespace

// Element Creation Tests

void TestElementFactory::testBuildElement_data()
{
    // Every real, buildable ElementType gets this build-time invariant check, not just a
    // hand-picked subset (mirrors testAllElementTypesRegistered()'s own Unknown/JKLatch skip).
    QTest::addColumn<int>("elementType");

    const QMetaEnum metaEnum = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(metaEnum.value(i));
        if (type == ElementType::Unknown || type == ElementType::JKLatch) {
            continue;
        }
        QTest::newRow(metaEnum.key(i)) << metaEnum.value(i);
    }
}

void TestElementFactory::testBuildElement()
{
    QFETCH(int, elementType);
    const auto type = static_cast<ElementType>(elementType);

    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(type));
    QVERIFY2(elem != nullptr, qPrintable(QString("Failed to build %1").arg(ElementFactory::typeToText(type))));
    QCOMPARE(elem->elementType(), type);
    QVERIFY2(elem->inputSize() >= elem->minInputSize(),
             qPrintable(QString("%1 has %2 inputs but minimum is %3")
                       .arg(ElementFactory::typeToText(type), QString::number(elem->inputSize()),
                            QString::number(elem->minInputSize()))));
    QVERIFY2(elem->outputSize() >= elem->minOutputSize(),
             qPrintable(QString("%1 has %2 outputs but minimum is %3")
                       .arg(ElementFactory::typeToText(type), QString::number(elem->outputSize()),
                            QString::number(elem->minOutputSize()))));
}

void TestElementFactory::testBuildElementInvalidType()
{
    // A broken invariant: an assertion, and a throw in a release build
#ifndef QT_NO_DEBUG
    QSKIP("A debug build stops at the assertion");
#endif
    bool exceptionThrown = false;
    try {
        auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Unknown));
    } catch (const Pandaception &) {
        exceptionThrown = true;
    }
    QVERIFY2(exceptionThrown, "Expected exception for Unknown element type");
}

void TestElementFactory::testDescriptorLogicCreator()
{
    // Verify elements can be built and their descriptor has the type
    const QVector<ElementType> typesToTest{
        ElementType::And, ElementType::Or, ElementType::Not,
        ElementType::Nand, ElementType::Nor, ElementType::Xor
    };

    for (const auto type : typesToTest) {
        auto graphicElem = std::unique_ptr<Element>(ElementFactory::buildElement(type));
        QVERIFY2(graphicElem != nullptr, qPrintable(QString("Failed to build graphic element: %1").arg(ElementFactory::typeToText(type))));

        const auto &descriptor = ElementTypeDescriptor::of(type);
        QVERIFY2(descriptor.type == type, "Descriptor type should match requested type");
    }
}

// Type Conversion Tests

void TestElementFactory::testTextToType_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<int>("expectedType");

    QTest::newRow("And") << "And" << static_cast<int>(ElementType::And);
    QTest::newRow("Or") << "Or" << static_cast<int>(ElementType::Or);
    QTest::newRow("Not") << "Not" << static_cast<int>(ElementType::Not);
    QTest::newRow("Nand") << "Nand" << static_cast<int>(ElementType::Nand);
    QTest::newRow("Nor") << "Nor" << static_cast<int>(ElementType::Nor);
    QTest::newRow("Xor") << "Xor" << static_cast<int>(ElementType::Xor);
    QTest::newRow("Xnor") << "Xnor" << static_cast<int>(ElementType::Xnor);
    QTest::newRow("InputButton") << "InputButton" << static_cast<int>(ElementType::InputButton);
    QTest::newRow("InputSwitch") << "InputSwitch" << static_cast<int>(ElementType::InputSwitch);
    QTest::newRow("InputRotary") << "InputRotary" << static_cast<int>(ElementType::InputRotary);
    QTest::newRow("Clock") << "Clock" << static_cast<int>(ElementType::Clock);
    QTest::newRow("Led") << "Led" << static_cast<int>(ElementType::Led);
    QTest::newRow("DFlipFlop") << "DFlipFlop" << static_cast<int>(ElementType::DFlipFlop);
    QTest::newRow("JKFlipFlop") << "JKFlipFlop" << static_cast<int>(ElementType::JKFlipFlop);
    QTest::newRow("Mux") << "Mux" << static_cast<int>(ElementType::Mux);
    QTest::newRow("Demux") << "Demux" << static_cast<int>(ElementType::Demux);
    QTest::newRow("Node") << "Node" << static_cast<int>(ElementType::Node);
    // Invalid input maps to Unknown (F9) so callers' `== Unknown` checks
    // catch it — keyToValue's raw -1 is not a valid ElementType.
    QTest::newRow("Invalid") << "NonexistentType" << static_cast<int>(ElementType::Unknown);
}

void TestElementFactory::testTextToType()
{
    QFETCH(QString, text);
    QFETCH(int, expectedType);

    const auto result = ElementFactory::textToType(text);
    QCOMPARE(static_cast<int>(result), expectedType);
}

void TestElementFactory::testTypeToTextBidirectional()
{
    // Test round-trip conversion for all valid element types -- shares buildableElementTypes()
    // with testBuildElement_data() instead of an independently-maintained duplicate list.
    for (const auto type : buildableElementTypes()) {
        const auto text = ElementFactory::typeToText(type);
        QVERIFY2(!text.isEmpty() && text != "Unknown",
                 qPrintable(QString("Type %1 should have valid name").arg(static_cast<int>(type))));

        // Round-trip: type → text → type
        const auto roundTrip = ElementFactory::textToType(text);
        QCOMPARE(roundTrip, type);
    }
}

// Registry Management Tests

void TestElementFactory::testItemRegistry()
{
    Scene scene;
    auto elem = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::And));
    QVERIFY(elem != nullptr);

    // Before adding to scene, ID is -1 (unassigned)
    QCOMPARE(elem->id(), -1);

    scene.addItem(elem.get());
    const int id = elem->id();
    QVERIFY2(id > 0, "Element ID should be positive after adding to scene");

    // Verify scene registry contains item
    QVERIFY2(scene.contains(id), qPrintable(QString("Registry missing ID: %1").arg(id)));
    QCOMPARE(scene.itemById(id), elem.get());

    // Remove and verify
    scene.removeItem(elem.get());
    QVERIFY2(!scene.contains(id), "Item should be removed from registry after removal from scene");
}

void TestElementFactory::testUniqueIdAssignment()
{
    Scene scene;
    QSet<int> ids;
    QVector<Element *> elements;

    // Create elements and add to scene to get IDs
    for (int i = 0; i < 20; ++i) {
        auto *elem = ElementFactory::buildElement(ElementType::Node);
        QVERIFY(elem != nullptr);
        scene.addItem(elem);
        elements.append(elem);

        const int id = elem->id();
        QVERIFY2(id > 0, "ID should be positive after adding to scene");
        QVERIFY2(!ids.contains(id), qPrintable(QString("Duplicate ID assigned: %1").arg(id)));
        ids.insert(id);
    }

    // Verify all IDs are unique
    QCOMPARE(ids.size(), 20);

    // Cleanup
    qDeleteAll(elements);
}

void TestElementFactory::testCrossSceneIsolation()
{
    // Core regression test for the per-scene ID refactoring.
    // Each scene has its own counter starting from 1, so two scenes will assign
    // the SAME numeric IDs to different elements. The isolation guarantee is:
    //   (a) A scene returns only ITS OWN element for a given ID.
    //   (b) A scene returns null for IDs that only exist in another scene.
    Scene scene1;
    Scene scene2;

    // Add two elements to scene1 (IDs 1 and 2)
    auto *e1a = ElementFactory::buildElement(ElementType::And);
    auto *e1b = ElementFactory::buildElement(ElementType::And);
    scene1.addItem(e1a);
    scene1.addItem(e1b);

    // Add one element to scene2 — its ID will also be 1 (independent counter)
    auto *e2a = ElementFactory::buildElement(ElementType::Or);
    scene2.addItem(e2a);

    const int s1_id1 = e1a->id(); // 1
    const int s1_id2 = e1b->id(); // 2
    const int s2_id1 = e2a->id(); // 1 (same numeric value, different scene)

    QCOMPARE(s1_id1, 1);
    QCOMPARE(s1_id2, 2);
    QCOMPARE(s2_id1, 1); // IDs collide by design — independent counters

    // (a) Each scene resolves its own ID to its own element
    QCOMPARE(scene1.itemById(s1_id1), e1a);
    QCOMPARE(scene1.itemById(s1_id2), e1b);
    QCOMPARE(scene2.itemById(s2_id1), e2a);

    // (a) scene1 resolves ID 1 to e1a, NOT to e2a
    QVERIFY2(scene1.itemById(1) != e2a,
             "scene1 must resolve ID 1 to its own element, not scene2's");

    // (a) scene2 resolves ID 1 to e2a, NOT to e1a
    QVERIFY2(scene2.itemById(1) != e1a,
             "scene2 must resolve ID 1 to its own element, not scene1's");

    // (b) scene2 returns null for ID 2 which only exists in scene1
    QVERIFY2(scene2.itemById(s1_id2) == nullptr,
             "scene2 must return null for IDs that only exist in scene1");
}

void TestElementFactory::testSceneCounterIndependence()
{
    // Each scene maintains its own monotonic ID counter starting from 1.
    // Adding elements to scene1 must not advance scene2's counter.
    Scene scene1;
    Scene scene2;

    // Add several elements to scene1
    QVector<Element *> s1elements;
    for (int i = 0; i < 5; ++i) {
        auto *e = ElementFactory::buildElement(ElementType::And);
        scene1.addItem(e);
        s1elements.append(e);
    }

    // scene1 counter is at 5; scene2 counter is still at 0
    auto elm2 = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Or));
    scene2.addItem(elm2.get());

    // scene2 should start its own counter from 1, not from 6
    QCOMPARE(elm2->id(), 1);
}

void TestElementFactory::testDescriptorRegistry()
{
    // Test that the descriptors' properties are non-empty and consistent
    const QVector<ElementType> typesToTest{
        ElementType::And, ElementType::Or, ElementType::Not,
        ElementType::Led, ElementType::InputSwitch, ElementType::Clock
    };

    // Test 1: Properties should be retrievable and non-empty via the descriptor registry
    for (const auto type : typesToTest) {
        const auto &descriptor = ElementTypeDescriptor::of(type);
        QVERIFY2(!descriptor.pixmapPath.isEmpty(),
                 qPrintable(QString("%1 should have non-empty pixmap path").arg(ElementFactory::typeToText(type))));
        QVERIFY2(descriptor.translatedName != nullptr && descriptor.translatedName[0] != '\0',
                 qPrintable(QString("%1 should have non-empty translated name").arg(ElementFactory::typeToText(type))));
    }

    // Test 2: Repeated calls return identical values (registry is stable)
    for (const auto type : typesToTest) {
        const auto &descriptor1 = ElementTypeDescriptor::of(type);
        const auto &descriptor2 = ElementTypeDescriptor::of(type);
        QCOMPARE(descriptor1.pixmapPath, descriptor2.pixmapPath);
        QCOMPARE(descriptor1.translatedName, descriptor2.translatedName);
    }

    // Test 3: Factory convenience methods match the descriptors' values
    for (const auto type : typesToTest) {
        const auto &descriptor = ElementTypeDescriptor::of(type);
        QCOMPARE(ElementFactory::translatedName(type), QString(descriptor.translatedName));
        QCOMPARE(ElementFactory::typeToTitleText(type), QString(descriptor.titleText));
    }
}

void TestElementFactory::testAllElementTypesRegistered()
{
    // Verify that all ElementType values (except Unknown and deprecated ones)
    // have both a descriptor and a factory creator.
    const QMetaEnum metaEnum = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(metaEnum.value(i));

        // Skip special cases: Unknown type and deprecated JKLatch
        if (type == ElementType::Unknown) {
            continue;
        }
        if (type == ElementType::JKLatch) {
            continue;  // deprecated: JKLatch element no longer exists, kept for backward compatibility
        }

        // Verify the descriptor is added
        QVERIFY2(ElementTypeDescriptor::has(type),
                 qPrintable(QString("Missing ElementInfo<> for %1").arg(metaEnum.key(i))));

        // Verify factory creator is registered
        QVERIFY2(ElementFactory::hasCreator(type),
                 qPrintable(QString("Missing factory creator for %1").arg(metaEnum.key(i))));
    }
}

void TestElementFactory::testEachTypeNamesItsKernel_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::addColumn<int>("kernel");
    QTest::addColumn<QList<int>>("parameters");
    QTest::addColumn<bool>("readsLabel");

    const auto ids = [](const std::initializer_list<ParamId> list) {
        QList<int> result;
        for (const auto id : list) {
            result.append(static_cast<int>(id));
        }
        return result;
    };
    const QMap<ElementType, std::pair<KernelKind, QList<int>>> kernels{
        {ElementType::And, {KernelKind::And, {}}},
        {ElementType::AudioBox, {KernelKind::None, {}}},
        {ElementType::Buzzer, {KernelKind::None, {}}},
        {ElementType::Clock, {KernelKind::Clock, ids({ParamId::Frequency, ParamId::Delay, ParamId::Locked})}},
        {ElementType::DFlipFlop, {KernelKind::DFlipFlop, {}}},
        {ElementType::DLatch, {KernelKind::DLatch, {}}},
        {ElementType::Demux, {KernelKind::Demux, {}}},
        {ElementType::Display14, {KernelKind::None, {}}},
        {ElementType::Display16, {KernelKind::None, {}}},
        {ElementType::Display7, {KernelKind::None, {}}},
        {ElementType::IC, {KernelKind::Instance, {}}},
        {ElementType::InputButton, {KernelKind::Input, ids({ParamId::On})}},
        {ElementType::InputGnd, {KernelKind::Constant, {}}},
        {ElementType::InputRotary, {KernelKind::Input, ids({ParamId::Position})}},
        {ElementType::InputSwitch, {KernelKind::Input, ids({ParamId::On})}},
        {ElementType::InputVcc, {KernelKind::Constant, {}}},
        {ElementType::JKFlipFlop, {KernelKind::JKFlipFlop, {}}},
        {ElementType::Led, {KernelKind::None, {}}},
        {ElementType::Line, {KernelKind::None, {}}},
        {ElementType::Mux, {KernelKind::Mux, {}}},
        {ElementType::Nand, {KernelKind::Nand, {}}},
        {ElementType::Node, {KernelKind::Node, ids({ParamId::Wireless})}},
        {ElementType::Nor, {KernelKind::Nor, {}}},
        {ElementType::Not, {KernelKind::Not, {}}},
        {ElementType::Or, {KernelKind::Or, {}}},
        {ElementType::SRFlipFlop, {KernelKind::SRFlipFlop, {}}},
        {ElementType::SRLatch, {KernelKind::SRLatch, {}}},
        {ElementType::TFlipFlop, {KernelKind::TFlipFlop, {}}},
        {ElementType::Text, {KernelKind::None, {}}},
        {ElementType::TruthTable, {KernelKind::TruthTable, ids({ParamId::Table})}},
        {ElementType::Xnor, {KernelKind::Xnor, {}}},
        {ElementType::Xor, {KernelKind::Xor, {}}},
    };

    // Every registered type is in the table, so a new type is given its kernel here
    const QMetaEnum metaEnum = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(metaEnum.value(i));
        if (ElementTypeDescriptor::has(type)) {
            QVERIFY2(kernels.contains(type), metaEnum.key(i));
            const auto &[kernel, parameters] = kernels[type];
            // A wireless node pairs with the nodes its label names
            QTest::newRow(metaEnum.key(i)) << type << static_cast<int>(kernel) << parameters << (type == ElementType::Node);
        }
    }
}

void TestElementFactory::testEachTypeNamesItsKernel()
{
    QFETCH(ElementType, type);
    QFETCH(int, kernel);
    QFETCH(QList<int>, parameters);
    QFETCH(bool, readsLabel);

    const auto &descriptor = ElementTypeDescriptor::of(type);
    QCOMPARE(static_cast<int>(descriptor.kernel), kernel);
    QList<int> read;
    for (const auto id : descriptor.kernelParameters) {
        read.append(static_cast<int>(id));
    }
    QCOMPARE(read, parameters);
    QCOMPARE(descriptor.kernelReadsLabel, readsLabel);
    // An input the user operates, a clock among them, drives its outputs from its levels and sets them
    const bool operated = (descriptor.kernel == KernelKind::Input) || (descriptor.kernel == KernelKind::Clock);
    QCOMPARE(descriptor.sourceLevel != nullptr, operated);
    QCOMPARE(descriptor.setLevel != nullptr, operated);

    // Each parameter the kernel reads is one the type has
    for (const auto id : descriptor.kernelParameters) {
        QVERIFY(std::any_of(descriptor.parameters.cbegin(), descriptor.parameters.cend(),
                            [id](const ParamSpec &spec) { return spec.id == id; }));
    }

    // A type whose elements have outputs computes them, an IC through its definition; one without computes nothing
    const auto element = std::unique_ptr<Element>(ElementFactory::buildElement(type));
    QCOMPARE(descriptor.kernel != KernelKind::None, (element->outputSize() > 0) || (type == ElementType::IC));
}

void TestElementFactory::testEachKernelIsComputedByItsLogicOrDrivesItself()
{
    // A kind updateLogic() computes has its logic (KernelLogic), or an element class of its own that computes it. A
    // source drives its outputs itself, by its rule, with no logic: a constant by its outputs' defaults, each a level,
    // an input by its source level (testEachTypeNamesItsKernel), a clock by its phase. None and Instance have no
    // logic: a decoration or an output computes nothing, an IC its definition.
    for (const auto type : buildableElementTypes()) {
        const QByteArray name = ElementFactory::typeToText(type).toUtf8();
        const KernelKind kind = ElementTypeDescriptor::of(type).kernel;
        const auto element = std::unique_ptr<Element>(ElementFactory::buildElement(type));
        const bool ownClass = (element->metaObject() != &Element::staticMetaObject);

        if (KernelLogic::isSource(kind) || (kind == KernelKind::None) || (kind == KernelKind::Instance)) {
            QVERIFY2(!KernelLogic::of(kind), name.constData());
        } else {
            QVERIFY2(KernelLogic::of(kind) || ownClass, name.constData());
        }
        if (kind == KernelKind::Constant) {
            for (const auto *port : element->outputs()) {
                QVERIFY2((port->defaultValue() == Status::Active) || (port->defaultValue() == Status::Inactive),
                         name.constData());
            }
        }

        // A flip-flop's kernel keeps its last clock and the data inputs it last sampled, which its logic reads by
        // place; no other kind keeps a history
        const QMap<KernelKind, qsizetype> history{
            {KernelKind::DFlipFlop, 2},
            {KernelKind::TFlipFlop, 2},
            {KernelKind::JKFlipFlop, 3},
            {KernelKind::SRFlipFlop, 3},
        };
        QVERIFY2(ElementTypeDescriptor::of(type).kernelState.size() == history.value(kind, 0), name.constData());
    }
}

void TestElementFactory::testInputsThatFollowTheOutputsStayInTheirRange()
{
    // A type whose inputs follow its outputs takes them from its outputs alone, so every output count it allows gives
    // an input count it allows, and its minimums agree, which an element is built with
    int following = 0;
    for (const auto type : buildableElementTypes()) {
        const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(type);
        if (!descriptor.inputsForOutputs) {
            continue;
        }
        ++following;
        const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
        QCOMPARE(element->inputSize(), element->minInputSize());
        QCOMPARE(element->outputSize(), element->minOutputSize());
        for (int outputs = element->minOutputSize(); outputs <= element->maxOutputSize(); ++outputs) {
            const int inputs = descriptor.inputsForOutputs(outputs);
            QVERIFY(inputs >= element->minInputSize());
            QVERIFY(inputs <= element->maxInputSize());
            element->setOutputSize(outputs);
            QCOMPARE(element->outputSize(), outputs);
            QCOMPARE(element->inputSize(), inputs);
        }
        QCOMPARE(descriptor.inputsForOutputs(element->minOutputSize()), element->minInputSize());
    }
    QCOMPARE(following, 1); // the Demux
}

void TestElementFactory::testAnInputsSourceLevelComesFromItsParameters()
{
    // The level of each port is the one the element drives it with and answers for, which the core has to reproduce
    const auto agrees = [](const Element &element, const int port, const bool on) {
        const bool driven = element.outputPort(port)->status() == Status::Active;
        return (element.elementGroup() == ElementGroup::Input)
            && (ElementTypeDescriptor::of(element.elementType()).sourceLevel(element, port) == on)
            && (driven == on) && (element.isOn(port) == on);
    };

    // A switch's, a button's and a clock's port follows its level
    for (const auto type : {ElementType::InputSwitch, ElementType::InputButton, ElementType::Clock}) {
        const auto element = std::unique_ptr<Element>(ElementFactory::buildElement(type));
        QVERIFY(agrees(*element, 0, false));
        QVERIFY(element->setParam(ParamId::On, true));
        QVERIFY(agrees(*element, 0, true));
        QVERIFY(element->setParam(ParamId::On, false));
        QVERIFY(agrees(*element, 0, false));
    }

    // A rotary switch's ports are on one at a time, at its position
    const auto rotary = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputRotary));
    rotary->setOutputSize(4);
    QCOMPARE(rotary->outputSize(), 4);
    for (const int position : {2, 0, 3}) {
        QVERIFY(rotary->setParam(ParamId::Position, position));
        for (int port = 0; port < rotary->outputSize(); ++port) {
            QVERIFY2(agrees(*rotary, port, port == position), qPrintable(QStringLiteral("%1 at %2").arg(port).arg(position)));
        }
    }
}

void TestElementFactory::testEachTypesAppearancePositionsAndKeysAreFixed_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::addColumn<AppearancePositions>("positions");
    QTest::addColumn<QStringList>("dropped");

    // The slot at each position of each type's appearance list when files saved it by position, before slots had keys:
    // its key, and its picture then, empty for the theme's. This table is the released format: a key renamed loses that
    // slot's picture from every file saved before, and a row extended is a slot added, which every older version
    // refuses a file customising, not a stale fixture brought up to date
    const QMap<ElementType, AppearancePositions> table{
        {ElementType::And, {{"body", "Logic/and.svg"}}},
        {ElementType::AudioBox, {{"off", "Output/AudioBox/audioboxOff.svg"}, {"on", "Output/AudioBox/audioboxOn.svg"}}},
        {ElementType::Buzzer, {{"off", "Output/Buzzer/BuzzerOff.svg"}, {"on", "Output/Buzzer/BuzzerOn.svg"}}},
        {ElementType::Clock, {{"off", "Input/clock0.svg"}, {"on", "Input/clock1.svg"}}},
        {ElementType::DFlipFlop, {{"body", "Memory/Light/D-flipflop.svg"}}},
        {ElementType::DLatch, {{"body", "Memory/Light/D-latch.svg"}}},
        {ElementType::Demux, {{"body", "Logic/demux.svg"}}},
        {ElementType::Display14, {
            {"off", "Output/Counter/counter_14_off.svg"},
            {"a", "Output/Counter/counter_a.svg"},
            {"b", "Output/Counter/counter_b.svg"},
            {"c", "Output/Counter/counter_c.svg"},
            {"d", "Output/Counter/counter_d.svg"},
            {"e", "Output/Counter/counter_e.svg"},
            {"f", "Output/Counter/counter_f.svg"},
            {"g1", "Output/Counter/counter_g1.svg"},
            {"g2", "Output/Counter/counter_g2.svg"},
            {"h", "Output/Counter/counter_h.svg"},
            {"j", "Output/Counter/counter_j.svg"},
            {"k", "Output/Counter/counter_k.svg"},
            {"l", "Output/Counter/counter_l.svg"},
            {"m", "Output/Counter/counter_m.svg"},
            {"n", "Output/Counter/counter_n.svg"},
            {"dp", "Output/Counter/counter_dp.svg"},
        }},
        {ElementType::Display16, {
            {"off", "Output/Counter/counter_16_off.svg"},
            {"a1", "Output/Counter/counter_a1.svg"},
            {"a2", "Output/Counter/counter_a2.svg"},
            {"b", "Output/Counter/counter_b.svg"},
            {"c", "Output/Counter/counter_c.svg"},
            {"d1", "Output/Counter/counter_d1.svg"},
            {"d2", "Output/Counter/counter_d2.svg"},
            {"e", "Output/Counter/counter_e.svg"},
            {"f", "Output/Counter/counter_f.svg"},
            {"g1", "Output/Counter/counter_g1.svg"},
            {"g2", "Output/Counter/counter_g2.svg"},
            {"h", "Output/Counter/counter_h.svg"},
            {"j", "Output/Counter/counter_j.svg"},
            {"k", "Output/Counter/counter_k.svg"},
            {"l", "Output/Counter/counter_l.svg"},
            {"m", "Output/Counter/counter_m.svg"},
            {"n", "Output/Counter/counter_n.svg"},
            {"dp", "Output/Counter/counter_dp.svg"},
        }},
        {ElementType::Display7, {
            {"off", "Output/Counter/counter_off.svg"},
            {"a", "Output/Counter/counter_a.svg"},
            {"b", "Output/Counter/counter_b.svg"},
            {"c", "Output/Counter/counter_c.svg"},
            {"d", "Output/Counter/counter_d.svg"},
            {"e", "Output/Counter/counter_e.svg"},
            {"f", "Output/Counter/counter_f.svg"},
            {"g", "Output/Counter/counter_g.svg"},
            {"dp", "Output/Counter/counter_dp.svg"},
        }},
        {ElementType::IC, {}},
        {ElementType::InputButton, {{"off", "Input/buttonOff.svg"}, {"on", "Input/buttonOn.svg"}}},
        {ElementType::InputGnd, {{"body", "Input/0.svg"}}},
        {ElementType::InputRotary, {{"body", "Input/rotary.svg"}, {"arrow", "Input/rotary_arrow.svg"}}},
        {ElementType::InputSwitch, {{"off", "Input/switchOff.svg"}, {"on", "Input/switchOn.svg"}}},
        {ElementType::InputVcc, {{"body", "Input/1.svg"}}},
        {ElementType::JKFlipFlop, {{"body", "Memory/Light/JK-flipflop.svg"}}},
        {ElementType::Led, {
            {"white-off", "Output/Led/LedOff.svg"},
            {"white-on", "Output/Led/WhiteLed.svg"},
            {"red-off", "Output/Led/LedOff.svg"},
            {"red-on", "Output/Led/RedLed.svg"},
            {"green-off", "Output/Led/LedOff.svg"},
            {"green-on", "Output/Led/GreenLed.svg"},
            {"blue-off", "Output/Led/LedOff.svg"},
            {"blue-on", "Output/Led/BlueLed.svg"},
            {"purple-off", "Output/Led/LedOff.svg"},
            {"purple-on", "Output/Led/PurpleLed.svg"},
            {"code-0", "Output/Led//BlackLed.png"},
            {"code-1", "Output/Led//NavyBlueLed.png"},
            {"code-2", "Output/Led//GreenLed.png"},
            {"code-3", "Output/Led//TealLed.png"},
            {"code-4", "Output/Led//DarkRedLed.png"},
            {"code-5", "Output/Led//MagentaLed.png"},
            {"code-6", "Output/Led//OrangeLed.png"},
            {"code-7", "Output/Led//LightGrayLed.png"},
            {"code-8", "Output/Led/LedOff.svg"},
            {"code-9", "Output/Led/RoyalLed.png"},
            {"code-10", "Output/Led/LimeGreenLed.png"},
            {"code-11", "Output/Led/AquaLightLed.png"},
            {"code-12", "Output/Led/RedLed.png"},
            {"code-13", "Output/Led/HotPinkLed.png"},
            {"code-14", "Output/Led/YellowLed.png"},
            {"code-15", "Output/Led/WhiteLed.png"},
        }},
        {ElementType::Line, {{"body", "Misc/line.svg"}}},
        {ElementType::Mux, {{"body", "Logic/mux.svg"}}},
        {ElementType::Nand, {{"body", "Logic/nand.svg"}}},
        {ElementType::Node, {{"body", "Logic/node.svg"}}},
        {ElementType::Nor, {{"body", "Logic/nor.svg"}}},
        {ElementType::Not, {{"body", "Logic/not.svg"}}},
        {ElementType::Or, {{"body", "Logic/or.svg"}}},
        {ElementType::SRFlipFlop, {{"body", "Memory/Light/SR-flipflop.svg"}}},
        {ElementType::SRLatch, {{"body", "Memory/Light/SR-latch.svg"}}},
        {ElementType::TFlipFlop, {{"body", "Memory/Light/T-flipflop.svg"}}},
        {ElementType::Text, {{"body", "Misc/no_text.png"}, {"text", "Misc/text.png"}}},
        {ElementType::TruthTable, {{"body", "Logic/truthtable-rotated.svg"}}},
        {ElementType::Xnor, {{"body", "Logic/xnor.svg"}}},
        {ElementType::Xor, {{"body", "Logic/xor.svg"}}},
    };
    // The slots dropped since, whose keys an older file's positions still read as
    const QMap<ElementType, QStringList> droppedSlots{{ElementType::InputRotary, {"arrow"}}, {ElementType::Text, {"text"}}};

    // Every registered type is in the table: older files hold its positions
    const QMetaEnum metaEnum = QMetaEnum::fromType<ElementType>();
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        const auto type = static_cast<ElementType>(metaEnum.value(i));
        if (ElementTypeDescriptor::has(type)) {
            QVERIFY2(table.contains(type), metaEnum.key(i));
            QTest::newRow(metaEnum.key(i)) << type << table.value(type) << droppedSlots.value(type);
        }
    }
}

void TestElementFactory::testEachTypesAppearancePositionsAndKeysAreFixed()
{
    QFETCH(ElementType, type);
    QFETCH(AppearancePositions, positions);
    QFETCH(QStringList, dropped);

    // Each position reads as the key of the slot it named, and that slot, unless dropped since, still has the picture
    // and the position; a position past them reads as nothing
    const auto &descriptor = ElementTypeDescriptor::of(type);
    for (qsizetype position = 0; position < positions.size(); ++position) {
        const auto &[key, picture] = positions.at(position);
        QCOMPARE(descriptor.appearanceKeyAt(position), std::optional(key));
        const int slot = descriptor.appearanceSlot(key);
        QCOMPARE(slot < 0, dropped.contains(key));
        if (slot >= 0) {
            QCOMPARE(descriptor.appearanceSlots.at(slot).picture, ":/Components/" + picture);
            QCOMPARE(descriptor.appearancePosition(key), position);
        }
    }
    QVERIFY(!descriptor.appearanceKeyAt(positions.size()).has_value());

    // Each slot has a key of its own, and a position: a released version refuses a file holding an entry past its
    // type's slots, so a slot added with no position would make every older version refuse a file customising it
    QSet<QString> keys;
    for (const AppearanceSlot &slot : descriptor.appearanceSlots) {
        QVERIFY(!slot.key.isEmpty());
        QVERIFY2(!keys.contains(slot.key), qPrintable(slot.key));
        keys.insert(slot.key);
        QVERIFY2(descriptor.appearancePosition(slot.key) >= 0, qPrintable(slot.key));
    }
}

void TestElementFactory::testDescriptorForUnknownTypeIsEmpty()
{
    QVERIFY(!ElementTypeDescriptor::has(ElementType::Unknown));
    // A broken invariant: an assertion, and an empty descriptor in a release build
#ifndef QT_NO_DEBUG
    QSKIP("A debug build stops at the assertion");
#endif

    const auto &descriptor = ElementTypeDescriptor::of(ElementType::Unknown);
    QCOMPARE(descriptor.type, ElementType::Unknown);
    QCOMPARE(descriptor.translatedName, nullptr);
    QVERIFY(ElementPictures::typePicture(ElementType::JKLatch).isNull());
    QVERIFY(ElementFactory::translatedName(ElementType::JKLatch).isEmpty());
}

void TestElementFactory::testTranslatedNameForUnknownType()
{
    QCOMPARE(ElementFactory::translatedName(ElementType::Unknown), QString("Unknown"));
}

void TestElementFactory::testDescriptionForTypeWithoutOwnCase()
{
    // IC is a real, always-registered type, but description()'s switch has no case for it --
    // it falls into the default (empty description), unlike every element type listed there.
    QVERIFY(ElementFactory::description(ElementType::IC).isEmpty());
}

void TestElementFactory::testBuildElementForRegisteredEnumValueWithNoCreatorThrows()
{
    // JKLatch is a real (if deprecated) ElementType enum value kept only for backward
    // compatibility -- no ElementInfo<> registers a creator for it.
    QVERIFY(!ElementFactory::hasCreator(ElementType::JKLatch));
#ifndef QT_NO_DEBUG
    QSKIP("A debug build stops at the assertion");
#endif

    bool threw = false;
    try {
        ElementFactory::buildElement(ElementType::JKLatch);
    } catch (const Pandaception &) {
        threw = true;
    }
    QVERIFY2(threw, "buildElement() must throw for a registered enum value with no creator");
}
