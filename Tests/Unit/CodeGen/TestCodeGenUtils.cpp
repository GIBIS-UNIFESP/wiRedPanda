// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/CodeGen/TestCodeGenUtils.h"

#include <QTemporaryDir>

#include "App/CodeGen/ArduinoCodeGen.h"
#include "App/CodeGen/CodeGenUtils.h"
#include "App/CodeGen/SystemVerilogCodeGen.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/Arrow.h"
#include "App/Element/GraphicElements/DFlipFlop.h"
#include "App/Element/GraphicElements/Frame.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// Adds a text, a frame and an arrow to the circuit of \a builder, and returns them.
QVector<GraphicElement *> addAnnotations(CircuitBuilder &builder)
{
    auto *text = new Text;
    auto *frame = new Frame;
    auto *arrow = new Arrow;
    builder.add(text, frame, arrow);
    return {text, frame, arrow};
}

/// Exports a flip-flop that stores the output of a chip with an AND gate. With \a annotated, the chip and the circuit
/// around it have a text, a frame and an arrow before their other elements.
template<typename CodeGen>
QStringList exportCircuit(const bool annotated)
{
    const QTemporaryDir dir;
    const QString chipPath = dir.filePath("chip.panda");
    const QString exportPath = dir.filePath("circuit.txt");

    WorkSpace chip;
    CircuitBuilder chipBuilder(chip.scene());
    if (annotated) {
        addAnnotations(chipBuilder);
    }
    auto *in1 = new InputSwitch;
    auto *in2 = new InputSwitch;
    auto *andGate = new And;
    auto *out = new Led;
    chipBuilder.add(in1, in2, andGate, out);
    chipBuilder.connect(in1, 0, andGate, 0);
    chipBuilder.connect(in2, 0, andGate, 1);
    chipBuilder.connect(andGate, 0, out, 0);
    if (chip.save(chipPath) != WorkSpace::SaveOutcome::Saved) {
        return {};
    }

    WorkSpace circuit;
    CircuitBuilder builder(circuit.scene());
    QVector<GraphicElement *> elements;
    if (annotated) {
        elements = addAnnotations(builder);
    }
    auto *sw1 = new InputSwitch;
    auto *sw2 = new InputSwitch;
    auto *clock = new InputSwitch;
    auto *ic = new IC;
    auto *flipFlop = new DFlipFlop;
    auto *led = new Led;
    ic->loadFile(chipPath, dir.path());
    builder.add(sw1, sw2, clock, ic, flipFlop, led);
    builder.connect(sw1, 0, ic, 0);
    builder.connect(sw2, 0, ic, 1);
    builder.connect(ic, 0, flipFlop, 0);
    builder.connect(clock, 0, flipFlop, 1);
    builder.connect(flipFlop, 0, led, 0);
    elements << sw1 << sw2 << clock << ic << flipFlop << led;

    CodeGen(exportPath, elements).generate();
    return QString::fromUtf8(ICTestHelpers::readFile(exportPath)).split('\n');
}

} // namespace

void TestCodeGenUtils::testSanitizeCommentStripsLineBreaks()
{
    // Regression: a label containing an embedded newline, written raw into a "// IC: <label>"
    // comment by ArduinoCodeGen/SystemVerilogCodeGen, could break out of the comment and
    // inject an arbitrary line into the generated file. sanitizeComment() must neutralize any
    // line-break character so the label can never span more than the one comment line.
    const QString malicious = QStringLiteral("Evil\ndigitalWrite(13, HIGH); //");
    const QString sanitized = CodeGenUtils::sanitizeComment(malicious);

    QVERIFY(!sanitized.contains(QLatin1Char('\n')));
    QVERIFY(!sanitized.contains(QLatin1Char('\r')));

    const QString withCarriageReturn = QStringLiteral("Evil\r\ninjected();");
    QVERIFY(!CodeGenUtils::sanitizeComment(withCarriageReturn).contains(QLatin1Char('\n')));
    QVERIFY(!CodeGenUtils::sanitizeComment(withCarriageReturn).contains(QLatin1Char('\r')));
}

void TestCodeGenUtils::testSanitizeCommentLeavesCleanTextUnchanged()
{
    const QString clean = QStringLiteral("Half Adder (4-bit)");
    QCOMPARE(CodeGenUtils::sanitizeComment(clean), clean);
}

void TestCodeGenUtils::testAnnotationsDoNotRenameVariables_data()
{
    QTest::addColumn<bool>("arduino");

    QTest::newRow("Arduino") << true;
    QTest::newRow("SystemVerilog") << false;
}

void TestCodeGenUtils::testAnnotationsDoNotRenameVariables()
{
    // The exporters number the variables. They counted the elements that have none too, so a text added to a chip
    // changed the exported code of every circuit that uses it.
    QFETCH(bool, arduino);

    const auto exported = arduino ? exportCircuit<ArduinoCodeGen> : exportCircuit<SystemVerilogCodeGen>;
    const QStringList plain = exported(false);

    QVERIFY(!plain.filter("and").isEmpty());
    QCOMPARE(exported(true), plain);
}
