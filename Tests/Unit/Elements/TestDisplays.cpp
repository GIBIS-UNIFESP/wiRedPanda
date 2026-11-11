// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestDisplays.h"

#include <utility>

#include <QCoreApplication>
#include <QGraphicsScene>
#include <QImage>
#include <QKeySequence>
#include <QPainter>
#include <QPointF>
#include <QSignalSpy>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryDir>

#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/IO/SerializationContext.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

namespace {
/// Hand-builds a v3.1-4.0 old-format element stream (bare-QString color, predating the
/// v4.1 QMap format) with \a inputPortCount ports and 0 outputs/appearances, mirroring
/// ElementSerializer::loadOldFormat()'s exact field order. Used for Display14/
/// Display16, whose bare-string color load path has no bundled backward-compatibility
/// fixture (unlike e.g. Buzzer's real notes.panda).
QByteArray buildOldFormatDisplayStream(int inputPortCount, const QString &color)
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << QPointF(0.0, 0.0);
    writeStream << 0.0; // rotation -- Displays skip the old-convention adjustment outright
    writeStream << QString("label");
    writeStream << quint64(inputPortCount) << quint64(inputPortCount) << quint64(0) << quint64(1);
    writeStream << QKeySequence(); // hasTrigger is true at V_4_0
    writeStream << quint64(inputPortCount);
    for (int i = 0; i < inputPortCount; ++i) {
        writeStream << quint64(i);
        writeStream << QString("old %1").arg(i);
        writeStream << 0;
    }
    writeStream << quint64(0); // outputSize = 0
    writeStream << quint64(0); // appearance-names count = 0 (hasAppearanceNames is true at V_4_0)
    writeStream << color;      // the bare color QString these two loaders are being tested for
    return data;
}
} // namespace

// Display_7 Tests

void TestDisplays::testDisplay7Configuration()
{
    Element display{ElementType::Display7};

    // Verify input/output counts
    QCOMPARE(display.inputSize(), 8);
    QCOMPARE(display.minInputSize(), 8);
    QCOMPARE(display.maxInputSize(), 8);  // Fixed size
    QCOMPARE(display.outputSize(), 0);
    QCOMPARE(display.minOutputSize(), 0);
    QCOMPARE(display.maxOutputSize(), 0);

    // Verify element type
    QCOMPARE(display.elementType(), ElementType::Display7);
    QCOMPARE(display.elementGroup(), ElementGroup::Output);

    // Verify color support
    QVERIFY(display.offersParam(ParamId::Colour));
    QCOMPARE(display.param<QString>(ParamId::Colour), QString("Red"));  // Default color

    // Verify all ports exist and are optional
    for (int i = 0; i < display.inputSize(); ++i) {
        auto *port = display.inputPort(i);
        QVERIFY2(port != nullptr, qPrintable(QString("Port %1 should exist").arg(i)));
        QVERIFY2(!port->isRequired(), qPrintable(QString("Port %1 should be optional").arg(i)));
        QCOMPARE(port->defaultValue(), Status::Inactive);
    }
}

void TestDisplays::testDisplay7SegmentControl()
{
    Element display{ElementType::Display7};

    // Verify segment count (7 segments + decimal point = 8 inputs)
    QCOMPARE(display.inputSize(), 8);

    // All inputs start inactive
    for (int i = 0; i < display.inputSize(); ++i) {
        QCOMPARE(display.inputPort(i)->status(), Status::Inactive);
    }
}

void TestDisplays::testDisplay7PortNames()
{
    Element display{ElementType::Display7};

    // Verify all ports exist and have proper names (not relying on translation)
    // Port order: 0=G, 1=F, 2=E, 3=D, 4=A, 5=B, 6=DP, 7=C (top, top-left, mid-left, bottom-left, top, top-right, decimal, bottom-right)
    // This verifies the segment pin configuration without depending on translations

    const int expectedCount = 8;  // 7 segments + 1 decimal point
    QCOMPARE(display.inputSize(), expectedCount);

    // Verify each port exists and is named (non-empty name)
    for (int i = 0; i < display.inputSize(); ++i) {
        auto *port = display.inputPort(i);
        QVERIFY2(port != nullptr, qPrintable(QString("Port %1 should exist").arg(i)));
        QVERIFY2(!port->name().isEmpty(), qPrintable(QString("Port %1 should have a name").arg(i)));

        // Port name should contain segment identifier (may be translated)
        // Common identifiers: A-G for segments, DP for decimal point
        const QString name = port->name().toUpper();
        bool hasSegmentIdentifier = name.contains("A") || name.contains("B") || name.contains("C") ||
                                   name.contains("D") || name.contains("E") || name.contains("F") ||
                                   name.contains("G") || name.contains("DP");
        QVERIFY2(hasSegmentIdentifier,
                 qPrintable(QString("Port %1 name '%2' should identify a segment (A-G or DP)")
                           .arg(i).arg(port->name())));
    }
}

// Display_14 Tests

void TestDisplays::testDisplay14Configuration()
{
    Element display{ElementType::Display14};

    // Verify input/output counts
    QCOMPARE(display.inputSize(), 15);
    QCOMPARE(display.minInputSize(), 15);
    QCOMPARE(display.maxInputSize(), 15);  // Fixed size
    QCOMPARE(display.outputSize(), 0);
    QCOMPARE(display.minOutputSize(), 0);
    QCOMPARE(display.maxOutputSize(), 0);

    // Verify element type
    QCOMPARE(display.elementType(), ElementType::Display14);
    QCOMPARE(display.elementGroup(), ElementGroup::Output);

    // Verify color support
    QVERIFY(display.offersParam(ParamId::Colour));
    QCOMPARE(display.param<QString>(ParamId::Colour), QString("Red"));  // Default color

    // Verify all ports are optional
    for (int i = 0; i < display.inputSize(); ++i) {
        auto *port = display.inputPort(i);
        QVERIFY2(port != nullptr, qPrintable(QString("Port %1 should exist").arg(i)));
        QVERIFY2(!port->isRequired(), qPrintable(QString("Port %1 should be optional").arg(i)));
        QCOMPARE(port->defaultValue(), Status::Inactive);
    }
}

void TestDisplays::testDisplay14SegmentControl()
{
    Element display{ElementType::Display14};

    // Verify 14 segments + 1 decimal point = 15 inputs
    QCOMPARE(display.inputSize(), 15);

    // All inputs start inactive
    for (int i = 0; i < display.inputSize(); ++i) {
        QCOMPARE(display.inputPort(i)->status(), Status::Inactive);
    }
}

// Display_16 Tests

void TestDisplays::testDisplay16Configuration()
{
    Element display{ElementType::Display16};

    // Verify input/output counts
    QCOMPARE(display.inputSize(), 17);
    QCOMPARE(display.minInputSize(), 17);
    QCOMPARE(display.maxInputSize(), 17);  // Fixed size
    QCOMPARE(display.outputSize(), 0);
    QCOMPARE(display.minOutputSize(), 0);
    QCOMPARE(display.maxOutputSize(), 0);

    // Verify element type
    QCOMPARE(display.elementType(), ElementType::Display16);
    QCOMPARE(display.elementGroup(), ElementGroup::Output);

    // Verify color support
    QVERIFY(display.offersParam(ParamId::Colour));
    QCOMPARE(display.param<QString>(ParamId::Colour), QString("Red"));  // Default color

    // Verify all ports are optional
    for (int i = 0; i < display.inputSize(); ++i) {
        auto *port = display.inputPort(i);
        QVERIFY2(port != nullptr, qPrintable(QString("Port %1 should exist").arg(i)));
        QVERIFY2(!port->isRequired(), qPrintable(QString("Port %1 should be optional").arg(i)));
        QCOMPARE(port->defaultValue(), Status::Inactive);
    }
}

void TestDisplays::testDisplay16SegmentControl()
{
    Element display{ElementType::Display16};

    // Verify 16 segments + 1 decimal point = 17 inputs
    QCOMPARE(display.inputSize(), 17);

    // All inputs start inactive
    for (int i = 0; i < display.inputSize(); ++i) {
        QCOMPARE(display.inputPort(i)->status(), Status::Inactive);
    }
}

// Color Tests

void TestDisplays::testDisplayColors()
{
    // Test Display_7
    Element display7{ElementType::Display7};
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("Red"));
    display7.setParam(ParamId::Colour, QStringLiteral("Green"));
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("Green"));
    display7.setParam(ParamId::Colour, QStringLiteral("Blue"));
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("Blue"));
    display7.setParam(ParamId::Colour, QStringLiteral("Purple"));
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("Purple"));
    display7.setParam(ParamId::Colour, QStringLiteral("White"));
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("White"));
    display7.setParam(ParamId::Colour, QStringLiteral("Red"));  // Back to default
    QCOMPARE(display7.param<QString>(ParamId::Colour), QString("Red"));

    // Test Display_14
    Element display14{ElementType::Display14};
    QCOMPARE(display14.param<QString>(ParamId::Colour), QString("Red"));
    display14.setParam(ParamId::Colour, QStringLiteral("Green"));
    QCOMPARE(display14.param<QString>(ParamId::Colour), QString("Green"));
    display14.setParam(ParamId::Colour, QStringLiteral("Blue"));
    QCOMPARE(display14.param<QString>(ParamId::Colour), QString("Blue"));

    // Test Display_16
    Element display16{ElementType::Display16};
    QCOMPARE(display16.param<QString>(ParamId::Colour), QString("Red"));
    display16.setParam(ParamId::Colour, QStringLiteral("Purple"));
    QCOMPARE(display16.param<QString>(ParamId::Colour), QString("Purple"));
    display16.setParam(ParamId::Colour, QStringLiteral("White"));
    QCOMPARE(display16.param<QString>(ParamId::Colour), QString("White"));
}

// Integration Tests

void TestDisplays::testDisplay7InCircuit()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    // Create circuit: 8 InputSwitches → Display_7
    Element sw0{ElementType::InputSwitch};
    Element sw1{ElementType::InputSwitch};
    Element sw2{ElementType::InputSwitch};
    Element sw3{ElementType::InputSwitch};
    Element sw4{ElementType::InputSwitch};
    Element sw5{ElementType::InputSwitch};
    Element sw6{ElementType::InputSwitch};
    Element sw7{ElementType::InputSwitch};
    Element display{ElementType::Display7};

    builder.add(&sw0, &sw1, &sw2, &sw3, &sw4, &sw5, &sw6, &sw7, &display);

    // Connect switches to display segments
    builder.connect(&sw0, 0, &display, 0);  // G
    builder.connect(&sw1, 0, &display, 1);  // F
    builder.connect(&sw2, 0, &display, 2);  // E
    builder.connect(&sw3, 0, &display, 3);  // D
    builder.connect(&sw4, 0, &display, 4);  // A
    builder.connect(&sw5, 0, &display, 5);  // B
    builder.connect(&sw6, 0, &display, 6);  // DP
    builder.connect(&sw7, 0, &display, 7);  // C

    // Initialize simulation
    auto *sim = builder.initSimulation();
    QVERIFY(sim != nullptr);

    // Verify all connections established
    for (int i = 0; i < display.inputSize(); ++i) {
        QVERIFY2(!display.inputPort(i)->connections().isEmpty(),
                 qPrintable(QString("Port %1 should be connected").arg(i)));
    }

    // Test: All switches OFF → all segments inactive
    sw0.setOn(false); sw1.setOn(false); sw2.setOn(false); sw3.setOn(false);
    sw4.setOn(false); sw5.setOn(false); sw6.setOn(false); sw7.setOn(false);
    sim->update();

    for (int i = 0; i < display.inputSize(); ++i) {
        QCOMPARE(display.inputPort(i)->status(), Status::Inactive);
    }

    // Test: Turn on segment A (top horizontal)
    sw4.setOn(true);
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Active);

    // Test: Turn on multiple segments (display "7" segments: A, B, C)
    sw4.setOn(true);   // A (top)
    sw5.setOn(true);   // B (upper right)
    sw7.setOn(true);   // C (lower right)
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Active);
    QCOMPARE(display.inputPort(5)->status(), Status::Active);
    QCOMPARE(display.inputPort(7)->status(), Status::Active);
    QCOMPARE(display.inputPort(0)->status(), Status::Inactive);  // G still off
}

void TestDisplays::testDisplayWithDecoder()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    // Create simple 2-bit decoder → Display_7
    // This simulates a partial BCD decoder for digit display
    Element bit0{ElementType::InputSwitch};
    Element bit1{ElementType::InputSwitch};
    Element display{ElementType::Display7};
    Element andGate{ElementType::And};

    builder.add(&bit0, &bit1, &andGate, &display);

    // Simple logic: bit0 AND bit1 → segment A
    builder.connect(&bit0, 0, &andGate, 0);
    builder.connect(&bit1, 0, &andGate, 1);
    builder.connect(&andGate, 0, &display, 4);  // Connect AND output to segment A

    auto *sim = builder.initSimulation();
    QVERIFY(sim != nullptr);

    // Verify connection established
    QVERIFY(!display.inputPort(4)->connections().isEmpty());

    // Test: 00 → segment A off
    bit0.setOn(false); bit1.setOn(false);
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Inactive);

    // Test: 11 → segment A on
    bit0.setOn(true); bit1.setOn(true);
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Active);

    // Test: 01 → segment A off (AND result is false)
    bit0.setOn(true); bit1.setOn(false);
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Inactive);

    // Test: 10 → segment A off (AND result is false)
    bit0.setOn(false); bit1.setOn(true);
    sim->update();
    QCOMPARE(display.inputPort(4)->status(), Status::Inactive);
}

// ============================================================================
// Basic Display7 Test (migrated from testelements.cpp)
// ============================================================================

void TestDisplays::testDisplay7()
{
    Element elm{ElementType::Display7};
    // 7-segment display has 8 inputs: a, b, c, d, e, f, g, dp (decimal point)
    QCOMPARE(elm.inputSize(), 8);
    QCOMPARE(elm.outputSize(), 0);
    QCOMPARE(elm.elementType(), ElementType::Display7);

    // Test color property
    QCOMPARE(elm.param<QString>(ParamId::Colour), QString("Red"));  // Default color
    elm.setParam(ParamId::Colour, QStringLiteral("Green"));
    QCOMPARE(elm.param<QString>(ParamId::Colour), QString("Green"));
    elm.setParam(ParamId::Colour, QStringLiteral("Blue"));
    QCOMPARE(elm.param<QString>(ParamId::Colour), QString("Blue"));
}

// ============================================================================
// Bare-QString Color Load Path (v3.1-4.0)
// ============================================================================

void TestDisplays::testDisplay14LoadOldFormatBareColor()
{
    Element display{ElementType::Display14};
    const QByteArray data = buildOldFormatDisplayStream(display.inputSize(), "Green");

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, Versions::V_4_0, SerializationPurpose::PortableFile};
    QDataStream readStream(data);
    display.load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
    QCOMPARE(display.param<QString>(ParamId::Colour), QString("Green"));
}

void TestDisplays::testDisplay16LoadOldFormatBareColor()
{
    Element display{ElementType::Display16};
    const QByteArray data = buildOldFormatDisplayStream(display.inputSize(), "Blue");

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, Versions::V_4_0, SerializationPurpose::PortableFile};
    QDataStream readStream(data);
    display.load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
    QCOMPARE(display.param<QString>(ParamId::Colour), QString("Blue"));
}

void TestDisplays::testDisplay16SaveLoadCurrentFormat()
{
    Element display1{ElementType::Display16};
    display1.setParam(ParamId::Colour, QStringLiteral("Purple"));

    QByteArray data;
    QDataStream saveStream(&data, QIODevice::WriteOnly);
    display1.save(saveStream, {.purpose = SerializationPurpose::PortableFile});

    Element display2{ElementType::Display16};
    QDataStream loadStream(data);
    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, FormatRev::current, SerializationPurpose::PortableFile};
    display2.load(loadStream, context);

    QCOMPARE(display2.param<QString>(ParamId::Colour), QString("Purple"));
}

void TestDisplays::testLitSegmentsPastACustomPictureStayInTheBounds_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::newRow("Display7") << ElementType::Display7;
    QTest::newRow("Display14") << ElementType::Display14;
    QTest::newRow("Display16") << ElementType::Display16;
}

void TestDisplays::testLitSegmentsPastACustomPictureStayInTheBounds()
{
    QFETCH(ElementType, type);

    // A custom picture shorter than the segments' 64x64 box, which the segments are drawn in whatever it is.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("short.png");
    QImage picture(80, 40, QImage::Format_ARGB32);
    picture.fill(QColor(40, 120, 200));
    QVERIFY(picture.save(path, "PNG"));

    WorkSpace workspace;
    auto *display = ElementFactory::buildElement(type);
    workspace.scene()->addItem(display);
    display->setAppearance(false, path);
    QVERIFY(display->boundingRect().contains(QRectF(0, 0, 80, 40)));

    for (const qreal rotation : {0.0, 90.0, 180.0, 270.0}) {
        for (const bool flipX : {false, true}) {
            for (const bool flipY : {false, true}) {
                display->setRotation(rotation);
                display->setFlippedX(flipX);
                display->setFlippedY(flipY);
                for (int i = 0; i < display->inputSize(); ++i) {
                    display->inputPort(i)->setStatus(Status::Active);
                }
                display->refresh();

                const QRect bounds = display->boundingRect().toAlignedRect();
                const QRect canvas = bounds.adjusted(-16, -16, 16, 16);
                QImage image(canvas.size(), QImage::Format_ARGB32_Premultiplied);
                image.fill(Qt::transparent);
                QPainter painter(&image);
                painter.translate(-canvas.topLeft());
                QStyleOptionGraphicsItem option;
                display->paint(&painter, &option, nullptr);
                painter.end();

                // Every pixel it draws is within its bounds, give or take the pixel antialiasing reaches past them,
                // and the segments are drawn below the picture.
                const QRect allowed = bounds.adjusted(-1, -1, 1, 1).translated(-canvas.topLeft());
                bool belowPicture = false;
                for (int y = 0; y < image.height(); ++y) {
                    for (int x = 0; x < image.width(); ++x) {
                        if (qAlpha(image.pixel(x, y)) == 0) {
                            continue;
                        }
                        QVERIFY2(allowed.contains(x, y), qPrintable(QString("rot=%1 flipX=%2 flipY=%3 at %4,%5")
                                                                        .arg(rotation)
                                                                        .arg(flipX)
                                                                        .arg(flipY)
                                                                        .arg(x + canvas.left())
                                                                        .arg(y + canvas.top())));
                        belowPicture = belowPicture || (y + canvas.top() > 44);
                    }
                }
                QVERIFY(belowPicture);
            }
        }
    }
}

void TestDisplays::testRotaryMarksPastACustomPictureStayInTheBounds()
{
    // A dial picture smaller than the 64x64 dial the marks and the arrow are drawn in, with the second position active,
    // so the arrow is drawn too
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("dial.png");
    QImage picture(20, 20, QImage::Format_ARGB32);
    picture.fill(QColor(40, 120, 200));
    QVERIFY(picture.save(path, "PNG"));

    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    QVERIFY(rotary);
    workspace.scene()->addItem(rotary);
    rotary->setAppearance(false, path);
    rotary->setOutputSize(2);
    rotary->setOn(true, 1);
    QVERIFY(rotary->boundingRect().contains(QRectF(0, 0, 20, 20)));

    for (const qreal rotation : {0.0, 90.0, 180.0, 270.0}) {
        rotary->setRotation(rotation);
        rotary->refresh();

        const QRect bounds = rotary->boundingRect().toAlignedRect();
        const QRect canvas = bounds.adjusted(-16, -16, 16, 16);
        QImage image(canvas.size(), QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        painter.translate(-canvas.topLeft());
        QStyleOptionGraphicsItem option;
        rotary->paint(&painter, &option, nullptr);
        painter.end();

        // Every pixel it draws is within its bounds, give or take the pixel antialiasing reaches past them
        const QRect allowed = bounds.adjusted(-1, -1, 1, 1).translated(-canvas.topLeft());
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                if (qAlpha(image.pixel(x, y)) == 0) {
                    continue;
                }
                QVERIFY2(allowed.contains(x, y), qPrintable(QString("rot=%1 at %2,%3")
                                                                .arg(rotation)
                                                                .arg(x + canvas.left())
                                                                .arg(y + canvas.top())));
            }
        }
    }
}

void TestDisplays::testASegmentsNewLevelRepaintsTheDisplay_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::newRow("Display7") << ElementType::Display7;
    QTest::newRow("Display14") << ElementType::Display14;
    QTest::newRow("Display16") << ElementType::Display16;
}

void TestDisplays::testASegmentsNewLevelRepaintsTheDisplay()
{
    QFETCH(ElementType, type);

    // The presenter lights the segments from the inputs' levels, so a new level repaints the body, not only the port
    // that took it: the body's centre, which no port covers, is in the region the scene reports changed. A scene with
    // no view reports it; a view would take the update itself.
    Scene scene;
    CircuitBuilder builder(&scene);
    Element input{ElementType::InputSwitch};
    auto *display = ElementFactory::buildElement(type);
    // Away from the switch, whose own repaint would cover it, and before the scene has it: a move in a scene with no
    // view stays pending, and is reported with the next change near it.
    display->setPos(200, 0);
    builder.add(&input, display);
    builder.connect(&input, 0, display, 0);
    auto *simulation = builder.initSimulation();
    QVERIFY(simulation != nullptr);
    simulation->update();
    QCoreApplication::processEvents();

    const QPointF centre = display->sceneBoundingRect().center();
    QVERIFY(!input.sceneBoundingRect().contains(centre));
    for (int i = 0; i < display->inputSize(); ++i) {
        QVERIFY(!display->inputPort(i)->sceneBoundingRect().contains(centre));
    }

    QSignalSpy changed(&scene, &QGraphicsScene::changed);
    for (const bool on : {true, false}) {
        changed.clear();
        input.setOn(on);
        simulation->update();
        QCOMPARE(display->inputPort(0)->status(), on ? Status::Active : Status::Inactive);
        QCoreApplication::processEvents();
        bool repainted = false;
        for (const auto &arguments : std::as_const(changed)) {
            for (const QRectF &region : arguments.at(0).value<QList<QRectF>>()) {
                repainted = repainted || region.contains(centre);
            }
        }
        QVERIFY2(repainted, on ? "the display was not repainted on a segment lit"
                               : "the display was not repainted on a segment cleared");
    }
}

void TestDisplays::testASegmentShowsItsOwnValue_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::newRow("Display7") << ElementType::Display7;
    QTest::newRow("Display14") << ElementType::Display14;
    QTest::newRow("Display16") << ElementType::Display16;
}

void TestDisplays::testASegmentShowsItsOwnValue()
{
    QFETCH(ElementType, type);

    // The first segment at one value, the second at another and the third lit, the rest unlit
    const auto show = [](Element &display, const Status first, const Status second) {
        for (int i = 0; i < display.inputSize(); ++i) {
            display.inputPort(i)->setStatus(Status::Inactive);
        }
        display.inputPort(0)->setStatus(first);
        display.inputPort(1)->setStatus(second);
        display.inputPort(2)->setStatus(Status::Active);
        display.refresh();
    };

    // One segment Unknown and one Error draws otherwise, in gray levels, where a hue alone tells none apart, than with
    // either at a level, both at one non-level or the two swapped, and has a key of its own
    const QList<std::pair<Status, Status>> others{
        {Status::Inactive, Status::Inactive}, {Status::Active, Status::Active}, {Status::Unknown, Status::Inactive},
        {Status::Inactive, Status::Error},    {Status::Unknown, Status::Unknown}, {Status::Error, Status::Error},
        {Status::Error, Status::Unknown},
    };
    Element display{type};
    Element other{type};
    const ElementPresenter &presenter = ElementPresenter::of(type);
    for (const Theme theme : {Theme::Light, Theme::Dark}) {
        show(display, Status::Unknown, Status::Error);
        const QImage shown = TestUtils::drawBody(display, theme, true);
        const AppearanceKey key = presenter.appearanceKey(display);
        for (const auto &[first, second] : others) {
            show(other, first, second);
            const QString where = QString("%1 %2, theme %3")
                                      .arg(TestUtils::snapshotStatus(first), TestUtils::snapshotStatus(second))
                                      .arg(static_cast<int>(theme));
            QVERIFY2(TestUtils::drawBody(other, theme, true) != shown, qPrintable("Unknown Error draws as " + where));
            QVERIFY2(!(presenter.appearanceKey(other) == key), qPrintable("Unknown Error has the key of " + where));
        }
    }
}
