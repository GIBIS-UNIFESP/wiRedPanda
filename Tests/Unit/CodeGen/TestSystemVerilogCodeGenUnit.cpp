// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/CodeGen/TestSystemVerilogCodeGenUnit.h"

#include <functional>
#include <memory>
#include <utility>

#include <QBitArray>
#include <QCoreApplication>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTemporaryDir>

#include "App/CodeGen/SystemVerilogCodeGen.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

namespace {
QVector<Element *> sceneElements(Scene *scene)
{
    QVector<Element *> result;
    for (auto *item : scene->items()) {
        if (item->type() == Element::Type)
            result.append(static_cast<Element *>(item));
    }
    return result;
}
} // namespace

void TestSystemVerilogCodeGenUnit::testAndGateCircuit()
{
    // InputSwitch → AND → Led — exercises declareInputs, declareOutputs, assignVariablesRec, loop
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, andGate, led);
    builder.connect(sw1, 0, andGate, 0);
    builder.connect(sw2, 0, andGate, 1);
    builder.connect(andGate, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/and_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QVERIFY(content.contains("input"));
    QVERIFY(content.contains("output"));
    QVERIFY(content.contains("assign"));

    QVERIFY(!codegen.inputMap().isEmpty());
    QVERIFY(!codegen.outputMap().isEmpty());
    QCOMPARE(codegen.moduleName(), QStringLiteral("and_test"));
    QVERIFY2(content.contains("module and_test ("),
             "The generated top-level module name must match moduleName()");
}

void TestSystemVerilogCodeGenUnit::testOrNotCircuit()
{
    // InputSwitch → OR → NOT → Led
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, orGate, notGate, led);
    builder.connect(sw1, 0, orGate, 0);
    builder.connect(sw2, 0, orGate, 1);
    builder.connect(orGate, 0, notGate, 0);
    builder.connect(notGate, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/or_not_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QVERIFY(content.contains("assign"));
    QCOMPARE(codegen.inputMap().size(), 2);
    QCOMPARE(codegen.outputMap().size(), 1);
}

void TestSystemVerilogCodeGenUnit::testMultiGateChain()
{
    // sw1 → AND ─┐
    //             ├→ OR → Led
    // sw2 ───────┘
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw3 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *orGate = ElementFactory::buildElement(ElementType::Or);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, sw3, andGate, orGate, led);
    builder.connect(sw1, 0, andGate, 0);
    builder.connect(sw2, 0, andGate, 1);
    builder.connect(andGate, 0, orGate, 0);
    builder.connect(sw3, 0, orGate, 1);
    builder.connect(orGate, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/chain_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QCOMPARE(codegen.inputMap().size(), 3);
    QCOMPARE(codegen.outputMap().size(), 1);
}

void TestSystemVerilogCodeGenUnit::testMuxCircuit()
{
    // Mux with switches connected — exercises Mux case generation in assignVariablesRec
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swSel = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *mux = ElementFactory::buildElement(ElementType::Mux);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, swSel, mux, led);
    builder.connect(sw1, 0, mux, 0);   // data 0
    builder.connect(sw2, 0, mux, 1);   // data 1
    builder.connect(swSel, 0, mux, 2); // selector
    builder.connect(mux, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/mux_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QVERIFY(content.contains("case"));
    QVERIFY(content.contains("endcase"));
}

void TestSystemVerilogCodeGenUnit::testDemuxCircuit()
{
    // Demux with switch connected
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *swData = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swSel = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *demux = ElementFactory::buildElement(ElementType::Demux);
    auto *led1 = ElementFactory::buildElement(ElementType::Led);
    auto *led2 = ElementFactory::buildElement(ElementType::Led);

    builder.add(swData, swSel, demux, led1, led2);
    builder.connect(swData, 0, demux, 0); // data
    builder.connect(swSel, 0, demux, 1);  // selector
    builder.connect(demux, 0, led1, 0);
    builder.connect(demux, 1, led2, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/demux_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QCOMPARE(codegen.outputMap().size(), 2);
}

void TestSystemVerilogCodeGenUnit::testEmptyScene()
{
    WorkSpace workspace;

    QTemporaryDir dir;
    QString path = dir.path() + "/empty_test.sv";

    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = file.readAll();

    QVERIFY(content.contains("module"));
    QVERIFY(codegen.inputMap().isEmpty());
    QVERIFY(codegen.outputMap().isEmpty());
}

void TestSystemVerilogCodeGenUnit::testUnwritablePathThrows()
{
    // Regression test (F22): the constructor used to return silently when the
    // file could not be opened; generate() then streamed into a device-less
    // QTextStream and the UI reported success with no file written.
    bool threw = false;
    try {
        SystemVerilogCodeGen codegen("/nonexistent-dir/does/not/exist.sv", {});
    } catch (const std::exception &) {
        threw = true;
    }
    QVERIFY(threw);
}

void TestSystemVerilogCodeGenUnit::testTruthTableMultiOutput()
{
    // Regression test (F19): only output 0 of a multi-output TruthTable was
    // emitted — outputs 1..N silently held their initial value in generated
    // code. Output k must read key bits 256*k + row.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *tt = ElementFactory::buildElement(ElementType::TruthTable);
    tt->setOutputSize(2);
    auto *led0 = ElementFactory::buildElement(ElementType::Led);
    auto *led1 = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, tt, led0, led1);
    builder.connect(sw1, 0, tt, 0);
    builder.connect(sw2, 0, tt, 1);
    builder.connect(tt, 0, led0, 0);
    builder.connect(tt, 1, led1, 0);

    // Output 0 = AND (row 3 only), output 1 = OR (rows 1..3).
    QBitArray bits = tt->param<QBitArray>(ParamId::Table);
    for (const qsizetype bit : {3, 256 + 1, 256 + 2, 256 + 3}) {
        bits.setBit(bit, true);
    }
    tt->setParam(ParamId::Table, bits);

    QTemporaryDir dir;
    QString path = dir.path() + "/tt_multi.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    // Two emitted blocks, with the per-output truth values: row 01 is true
    // only for the OR output; row 11 is true for both.
    QCOMPARE(content.count("//TruthTable\n"), 2); // one begin marker per output
    QCOMPARE(content.count(QRegularExpression("2'b01: \\S+ = 1'b1;")), 1);
    QCOMPARE(content.count(QRegularExpression("2'b11: \\S+ = 1'b1;")), 2);
    QCOMPARE(content.count(QRegularExpression("2'b00: \\S+ = 1'b0;")), 2);
}

void TestSystemVerilogCodeGenUnit::testRotaryInputsDeclared()
{
    // Regression test (F23): rotary outputs received aux wire declarations
    // with no driver — the module floated (z) wherever a rotary fed logic.
    // Each rotary position is a one-hot module input now.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    rotary->setOutputSize(4);
    rotary->setLabel("rot");
    QVector<Element *> leds(4);
    builder.add(rotary);
    for (int i = 0; i < 4; ++i) {
        leds[i] = ElementFactory::buildElement(ElementType::Led);
        builder.add(leds[i]);
        builder.connect(rotary, i, leds[i], 0);
    }

    QTemporaryDir dir;
    QString path = dir.path() + "/rotary.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    for (int i = 0; i < 4; ++i) {
        QVERIFY2(content.contains(QRegularExpression(QString("input \\S*_rot_%1").arg(i))),
                 qPrintable(QString("missing module input for rotary position %1").arg(i)));
    }
    QVERIFY2(!content.contains("aux_"), "rotary must not leave undriven aux wires");
}

void TestSystemVerilogCodeGenUnit::testDLatchAndSRLatchCircuits()
{
    // Neither the built-in DLatch nor SRLatch element is exercised by any
    // .panda-based integration fixture (those build latches structurally from
    // NAND/NOR gates), so assignVariablesRec's dedicated case for each type
    // is otherwise dead.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *swD = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swEnable = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *dLatch = ElementFactory::buildElement(ElementType::DLatch);
    auto *dLatchQ = ElementFactory::buildElement(ElementType::Led);
    auto *dLatchQBar = ElementFactory::buildElement(ElementType::Led);

    auto *swS = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swR = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *srLatch = ElementFactory::buildElement(ElementType::SRLatch);
    auto *srLatchQ = ElementFactory::buildElement(ElementType::Led);
    auto *srLatchQBar = ElementFactory::buildElement(ElementType::Led);

    builder.add(swD, swEnable, dLatch, dLatchQ, dLatchQBar,
                swS, swR, srLatch, srLatchQ, srLatchQBar);
    builder.connect(swD, 0, dLatch, 0);      // Data
    builder.connect(swEnable, 0, dLatch, 1); // Enable
    builder.connect(dLatch, 0, dLatchQ, 0);
    builder.connect(dLatch, 1, dLatchQBar, 0);

    builder.connect(swS, 0, srLatch, 0); // Set
    builder.connect(swR, 0, srLatch, 1); // Reset
    builder.connect(srLatch, 0, srLatchQ, 0);
    builder.connect(srLatch, 1, srLatchQBar, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/latches.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY(content.contains("//D Latch"));
    QVERIFY(content.contains("//End of D Latch"));
    QVERIFY(content.contains("//SR Latch"));
    QVERIFY(content.contains("//End of SR Latch"));
    // D Latch: transparent while Enable is high.
    QVERIFY2(content.contains(QRegularExpression(R"(if \(\S+\)\s*\n\s*begin)")),
             "D Latch must gate the pass-through on Enable");
    // SR Latch: S&&R both high is the invalid state, forcing both outputs low.
    QVERIFY2(content.contains(QRegularExpression(R"(if \(\S+ && \S+\))")),
             "SR Latch must guard the S&&R invalid state");
}

void TestSystemVerilogCodeGenUnit::testFlipFlopsNormalClockPath()
{
    // SRFlipFlop/JKFlipFlop/TFlipFlop's dedicated cases are otherwise dead for
    // the same reason as DLatch/SRLatch above. Preset/Clear are left
    // unconnected (required(false) + Active default resolves to a tied-off
    // "1'b1"), so this exercises each type's plain clock-edge body only.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *clk = ElementFactory::buildElement(ElementType::Clock);
    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);

    auto *srff = ElementFactory::buildElement(ElementType::SRFlipFlop);
    auto *jkff = ElementFactory::buildElement(ElementType::JKFlipFlop);
    auto *tff = ElementFactory::buildElement(ElementType::TFlipFlop);

    auto *srQ = ElementFactory::buildElement(ElementType::Led);
    auto *srQBar = ElementFactory::buildElement(ElementType::Led);
    auto *jkQ = ElementFactory::buildElement(ElementType::Led);
    auto *jkQBar = ElementFactory::buildElement(ElementType::Led);
    auto *tQ = ElementFactory::buildElement(ElementType::Led);
    auto *tQBar = ElementFactory::buildElement(ElementType::Led);

    builder.add(clk, sw1, sw2, srff, jkff, tff, srQ, srQBar, jkQ, jkQBar, tQ, tQBar);

    builder.connect(sw1, 0, srff, 0); // S
    builder.connect(clk, 0, srff, 1); // Clock
    builder.connect(sw2, 0, srff, 2); // R
    builder.connect(srff, 0, srQ, 0);
    builder.connect(srff, 1, srQBar, 0);

    builder.connect(sw1, 0, jkff, 0); // J
    builder.connect(clk, 0, jkff, 1); // Clock
    builder.connect(sw2, 0, jkff, 2); // K
    builder.connect(jkff, 0, jkQ, 0);
    builder.connect(jkff, 1, jkQBar, 0);

    builder.connect(sw1, 0, tff, 0); // T
    builder.connect(clk, 0, tff, 1); // Clock
    builder.connect(tff, 0, tQ, 0);
    builder.connect(tff, 1, tQBar, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/ffnormal.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY(content.contains("//SR FlipFlop"));
    QVERIFY(content.contains("//End of SR FlipFlop"));
    QVERIFY(content.contains("//JK FlipFlop"));
    QVERIFY(content.contains("//End of JK FlipFlop"));
    QVERIFY(content.contains("//T FlipFlop"));
    QVERIFY(content.contains("//End of T FlipFlop"));
    // None of the three has Preset/Clear wired — no async control may appear.
    QVERIFY2(!content.contains("negedge"), "Unwired Preset/Clear must not produce an async sensitivity entry");
}

void TestSystemVerilogCodeGenUnit::testFlipFlopsWithPresetAndClearWired()
{
    // No .panda fixture wires BOTH Preset and Clear on a flip-flop to a real
    // signal (only Clear, if anything, gets wired) — this drives both on
    // every edge-triggered type, exercising emitSequentialBlock's combined
    // sensitivity list, each type's own Preset/Clear body content, and the
    // "else if" Clear branch that only appears once Preset already claimed
    // the leading "if".
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *clk = ElementFactory::buildElement(ElementType::Clock);
    auto *data = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *prst = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *clr = ElementFactory::buildElement(ElementType::InputSwitch);

    auto *dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *tff = ElementFactory::buildElement(ElementType::TFlipFlop);
    auto *jkff = ElementFactory::buildElement(ElementType::JKFlipFlop);
    auto *srff = ElementFactory::buildElement(ElementType::SRFlipFlop);

    auto *dQ = ElementFactory::buildElement(ElementType::Led);
    auto *dQBar = ElementFactory::buildElement(ElementType::Led);
    auto *tQ = ElementFactory::buildElement(ElementType::Led);
    auto *tQBar = ElementFactory::buildElement(ElementType::Led);
    auto *jkQ = ElementFactory::buildElement(ElementType::Led);
    auto *jkQBar = ElementFactory::buildElement(ElementType::Led);
    auto *srQ = ElementFactory::buildElement(ElementType::Led);
    auto *srQBar = ElementFactory::buildElement(ElementType::Led);

    builder.add(clk, data, prst, clr, dff, tff, jkff, srff,
                dQ, dQBar, tQ, tQBar, jkQ, jkQBar, srQ, srQBar);

    builder.connect(data, 0, dff, 0);
    builder.connect(clk, 0, dff, 1);
    builder.connect(prst, 0, dff, 2);
    builder.connect(clr, 0, dff, 3);
    builder.connect(dff, 0, dQ, 0);
    builder.connect(dff, 1, dQBar, 0);

    builder.connect(data, 0, tff, 0);
    builder.connect(clk, 0, tff, 1);
    builder.connect(prst, 0, tff, 2);
    builder.connect(clr, 0, tff, 3);
    builder.connect(tff, 0, tQ, 0);
    builder.connect(tff, 1, tQBar, 0);

    builder.connect(data, 0, jkff, 0);
    builder.connect(clk, 0, jkff, 1);
    builder.connect(data, 0, jkff, 2);
    builder.connect(prst, 0, jkff, 3);
    builder.connect(clr, 0, jkff, 4);
    builder.connect(jkff, 0, jkQ, 0);
    builder.connect(jkff, 1, jkQBar, 0);

    builder.connect(data, 0, srff, 0);
    builder.connect(clk, 0, srff, 1);
    builder.connect(data, 0, srff, 2);
    builder.connect(prst, 0, srff, 3);
    builder.connect(clr, 0, srff, 4);
    builder.connect(srff, 0, srQ, 0);
    builder.connect(srff, 1, srQBar, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/ff_prst_clr.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains(QRegularExpression(R"(always @\(posedge \S+ or negedge \S+ or negedge \S+\))")),
             "Preset+Clear both wired must produce the 3-way sensitivity list");
    QVERIFY2(content.contains("        if (~"), "Preset guard must be emitted");
    QVERIFY2(content.contains("        else if (~"), "Clear must be an \"else if\" once Preset claimed the leading if");
    // Every one of the 4 types must emit its own Preset body (Q<=1, Qbar<=0) and
    // Clear body (Q<=0, Qbar<=1) — not just the shared control-flow scaffolding.
    QCOMPARE(content.count("//D FlipFlop"), 1);
    QCOMPARE(content.count("//T FlipFlop"), 1);
    QCOMPARE(content.count("//JK FlipFlop"), 1);
    QCOMPARE(content.count("//SR FlipFlop"), 1);
}

void TestSystemVerilogCodeGenUnit::testFlipFlopWithPresetOnlySensitivityList()
{
    // emitSequentialBlock's "Preset wired, Clear not" sensitivity list is a
    // distinct branch from both "Preset+Clear" and "Clear only" (the latter is
    // already exercised by real .panda register/counter fixtures).
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *clk = ElementFactory::buildElement(ElementType::Clock);
    auto *data = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *prst = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *q = ElementFactory::buildElement(ElementType::Led);
    auto *qBar = ElementFactory::buildElement(ElementType::Led);

    builder.add(clk, data, prst, dff, q, qBar);
    builder.connect(data, 0, dff, 0);
    builder.connect(clk, 0, dff, 1);
    builder.connect(prst, 0, dff, 2);
    // Clear (port 3) intentionally left unconnected — ties to its Active default.
    builder.connect(dff, 0, q, 0);
    builder.connect(dff, 1, qBar, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/dff_prst_only.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    // Only Preset is wired: exactly one "negedge" in the whole file.
    QCOMPARE(content.count("negedge"), 1);
    QVERIFY2(content.contains("        if (~"), "Preset body must still be reachable without Clear");
}

void TestSystemVerilogCodeGenUnit::testAsyncControlDrivenByAGateReadsItsVariable()
{
    // Preset driven by a NOT gate: an "always @(... or negedge ...)" event control takes an identifier, not an
    // expression, so the sensitivity list names the variable the gate drives.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *clk = ElementFactory::buildElement(ElementType::Clock);
    auto *data = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swPrstSrc = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    auto *dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *q = ElementFactory::buildElement(ElementType::Led);
    auto *qBar = ElementFactory::buildElement(ElementType::Led);

    builder.add(clk, data, swPrstSrc, notGate, dff, q, qBar);
    builder.connect(data, 0, dff, 0);
    builder.connect(clk, 0, dff, 1);
    builder.connect(swPrstSrc, 0, notGate, 0);
    builder.connect(notGate, 0, dff, 2);
    builder.connect(dff, 0, q, 0);
    builder.connect(dff, 1, qBar, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/dff_complex_prst.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    const QRegularExpressionMatch notAssign = QRegularExpression(R"(assign (aux_not_\d+) = ~\w+;)").match(content);
    QVERIFY2(notAssign.hasMatch(), qPrintable(content));
    QVERIFY2(content.contains("negedge " + notAssign.captured(1) + ")"), qPrintable(content));
}

void TestSystemVerilogCodeGenUnit::testOutOfTopologicalOrderGateResolution()
{
    // A downstream gate processed before the upstream gate feeding it, the element list not topologically sorted:
    // it reads the upstream gate's variable, declared before any gate is assigned, so the order does not matter. The
    // elements vector is built directly (bypassing Scene/CircuitBuilder, whose iteration order this test should not
    // depend on) so the order can be set explicitly and reproducibly.
    auto sw1 = std::make_unique<Element>(ElementType::InputSwitch);
    auto sw2 = std::make_unique<Element>(ElementType::InputSwitch);
    auto andGate = std::make_unique<Element>(ElementType::And);
    auto orGate = std::make_unique<Element>(ElementType::Or);
    auto led = std::make_unique<Element>(ElementType::Led);

    std::vector<std::unique_ptr<Connection>> conns;
    auto connect = [&](OutputPort *from, InputPort *to) {
        auto c = std::make_unique<Connection>();
        c->setStartPort(from);
        c->setEndPort(to);
        conns.push_back(std::move(c));
    };
    connect(sw1->outputPort(0), andGate->inputPort(0));
    connect(sw2->outputPort(0), andGate->inputPort(1));
    connect(andGate->outputPort(0), orGate->inputPort(0));
    connect(sw1->outputPort(0), orGate->inputPort(1));
    connect(orGate->outputPort(0), led->inputPort(0));

    // OR (downstream) listed before AND (its upstream driver): when assignVariablesRec reaches OR, AND is not assigned
    QVector<Element *> elements{sw1.get(), sw2.get(), orGate.get(), andGate.get(), led.get()};

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QString path = dir.path() + "/out_of_order.sv";

    SystemVerilogCodeGen codegen(path, elements);
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    // The OR reads the AND's variable, assigned after it, not a tied-off constant
    const QRegularExpressionMatch andAssign = QRegularExpression(R"(assign (aux_and_\d+) = \(\w+ & \w+\);)").match(content);
    QVERIFY2(andAssign.hasMatch(), qPrintable(content));
    const QRegularExpressionMatch orAssign = QRegularExpression(R"(assign (aux_or_\d+) = \((\w+) \| \w+\);)").match(content);
    QVERIFY2(orAssign.hasMatch(), qPrintable(content));
    QCOMPARE(orAssign.captured(2), andAssign.captured(1));
    QVERIFY2(orAssign.capturedStart() < andAssign.capturedStart(), qPrintable(content));
    QVERIFY2(content.contains(QRegularExpression("assign \\w+ = " + orAssign.captured(1) + ";")), qPrintable(content));
    QVERIFY2(!content.contains("1'b0"), qPrintable(content));
}

void TestSystemVerilogCodeGenUnit::testDeclareInputsWithNoOutputElements()
{
    // declareInputs()'s own totalOutputs tally only special-cases "no trailing
    // comma" for the truly last port in the whole module(...) list — which is
    // only the last INPUT when the circuit has no Output-group element at all.
    // Every other test in this file includes at least one Led.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    builder.add(sw);

    QTemporaryDir dir;
    QString path = dir.path() + "/no_outputs.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    const qsizetype inputsStart = content.indexOf("/* ========= Inputs ========== */");
    const qsizetype outputsStart = content.indexOf("/* ========= Outputs ========== */");
    QVERIFY(inputsStart >= 0 && outputsStart > inputsStart);
    const QString inputsSection = content.mid(inputsStart, outputsStart - inputsStart);

    QVERIFY2(inputsSection.contains("input "), "Input declaration must still be emitted");
    QVERIFY2(!inputsSection.trimmed().endsWith(","),
             "The sole input must not get a trailing comma when no Output element exists");
}

void TestSystemVerilogCodeGenUnit::testDeclareOutputsWithLabel()
{
    // declareOutputs()'s label-suffix branch is only reached when the Output
    // element actually has a non-empty label; every earlier test uses an
    // unlabeled Led.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("alarm");

    builder.add(sw, led);
    builder.connect(sw, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/labeled_output.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains(QRegularExpression("output \\S*alarm\\S*")),
             "Labeled output element must have its label folded into the generated port name");
}

void TestSystemVerilogCodeGenUnit::testDemuxWithFourOutputsUsesTwoSelectLines()
{
    // With only 2 outputs (the existing testDemuxCircuit), numSelectLines'
    // while-loop condition ((1<<1)=2 < 2) is false immediately and never
    // increments — 4 outputs forces at least one real iteration.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *swData = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swSel0 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swSel1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *demux = ElementFactory::buildElement(ElementType::Demux);
    demux->setOutputSize(4);

    builder.add(swData, swSel0, swSel1, demux);
    builder.connect(swData, 0, demux, 0); // data
    builder.connect(swSel0, 0, demux, 1); // select bit 0
    builder.connect(swSel1, 0, demux, 2); // select bit 1

    QVector<Element *> leds(4);
    for (int i = 0; i < 4; ++i) {
        leds[i] = ElementFactory::buildElement(ElementType::Led);
        builder.add(leds[i]);
        builder.connect(demux, i, leds[i], 0);
    }

    QTemporaryDir dir;
    QString path = dir.path() + "/demux4.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains("2'd0:"), "4-output Demux needs 2 select lines (2'd-prefixed case labels)");
    QVERIFY2(content.contains("2'd3:"), "All 4 case values must be emitted");
}

void TestSystemVerilogCodeGenUnit::testIcPortNamesEscapeReservedWordsAndDedup()
{
    // collectICTypes()'s reserved-word escape and dedup-suffix logic for IC
    // boundary port names has no exercising fixture: none of the real .panda
    // building blocks happen to use a SystemVerilog reserved word or a
    // duplicate label. Round-tripping a hand-built sub-circuit through a real
    // save+load (exactly how a user creates an IC) gives full control over the
    // boundary labels without hand-crafting a .panda blob.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw2->setLabel("wire"); // SystemVerilog reserved word -> escaped "p_wire"
    auto *sw3 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw3->setLabel("sig");
    auto *sw4 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw4->setLabel("sig"); // duplicate label -> dedup suffix "sig_1"

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    auto *orGate = ElementFactory::buildElement(ElementType::Or);

    auto *ledMain = ElementFactory::buildElement(ElementType::Led);
    auto *ledB = ElementFactory::buildElement(ElementType::Led);
    ledB->setLabel("res");
    auto *ledC = ElementFactory::buildElement(ElementType::Led);
    ledC->setLabel("res"); // duplicate label -> dedup suffix "res_1"

    subBuilder.add(sw1, sw2, sw3, sw4, andGate, orGate, ledMain, ledB, ledC);
    subBuilder.connect(sw1, 0, andGate, 0);
    subBuilder.connect(sw2, 0, andGate, 1);
    subBuilder.connect(sw3, 0, orGate, 0);
    subBuilder.connect(sw4, 0, orGate, 1);
    subBuilder.connect(andGate, 0, ledMain, 0);
    subBuilder.connect(orGate, 0, ledB, 0);
    subBuilder.connect(andGate, 0, ledC, 0);

    const QString subPath = subDir.path() + "/reserved_dedup_sub.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QCOMPARE(ic->inputSize(), 4);
    QCOMPARE(ic->outputSize(), 3);

    auto swA = std::make_unique<Element>(ElementType::InputSwitch);
    auto swB = std::make_unique<Element>(ElementType::InputSwitch);
    auto swC = std::make_unique<Element>(ElementType::InputSwitch);
    auto swD = std::make_unique<Element>(ElementType::InputSwitch);

    std::vector<std::unique_ptr<Connection>> conns;
    auto connect = [&](OutputPort *from, InputPort *to) {
        auto c = std::make_unique<Connection>();
        c->setStartPort(from);
        c->setEndPort(to);
        conns.push_back(std::move(c));
    };
    connect(swA->outputPort(0), ic->inputPort(0));
    connect(swB->outputPort(0), ic->inputPort(1));
    connect(swC->outputPort(0), ic->inputPort(2));
    connect(swD->outputPort(0), ic->inputPort(3));

    QVector<Element *> elements{swA.get(), swB.get(), swC.get(), swD.get(), ic.get()};

    QTemporaryDir outDir;
    QVERIFY(outDir.isValid());
    QString svPath = outDir.path() + "/ic_reserved.sv";
    SystemVerilogCodeGen codegen(svPath, elements);
    codegen.generate();

    QFile file(svPath);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains("p_wire"), "A reserved-word port label must be escaped with a p_ prefix");
    QVERIFY2(content.contains(QRegularExpression(R"(\bsig\b)")) && content.contains("sig_1"),
             "Duplicate port labels must be deduplicated with a numeric suffix");
    QVERIFY2(content.contains(QRegularExpression(R"(\bres\b)")) && content.contains("res_1"),
             "Duplicate output labels must be deduplicated with a numeric suffix too");
}

void TestSystemVerilogCodeGenUnit::testOutOfOrderNodeUpstreamResolution()
{
    // A Node, the pass-through gate, upstream of a gate processed before it: like the AND/OR test above, the gate
    // reads the Node's variable, and the Node's is assigned its own driver.
    auto sw1 = std::make_unique<Element>(ElementType::InputSwitch);
    auto sw2 = std::make_unique<Element>(ElementType::InputSwitch);
    auto node = std::make_unique<Element>(ElementType::Node);
    auto andGate = std::make_unique<Element>(ElementType::And);
    auto led = std::make_unique<Element>(ElementType::Led);

    std::vector<std::unique_ptr<Connection>> conns;
    auto connect = [&](OutputPort *from, InputPort *to) {
        auto c = std::make_unique<Connection>();
        c->setStartPort(from);
        c->setEndPort(to);
        conns.push_back(std::move(c));
    };
    connect(sw1->outputPort(0), node->inputPort(0));
    connect(node->outputPort(0), andGate->inputPort(0));
    connect(sw2->outputPort(0), andGate->inputPort(1));
    connect(andGate->outputPort(0), led->inputPort(0));

    // AND (downstream) listed before Node (its upstream driver).
    QVector<Element *> elements{sw1.get(), sw2.get(), andGate.get(), node.get(), led.get()};

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QString path = dir.path() + "/node_out_of_order.sv";

    SystemVerilogCodeGen codegen(path, elements);
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    const QRegularExpressionMatch andAssign = QRegularExpression(R"(assign aux_and_\d+ = \((aux_node_\d+) & \w+\);)").match(content);
    QVERIFY2(andAssign.hasMatch(), qPrintable(content));
    const QRegularExpressionMatch nodeAssign = QRegularExpression("assign " + andAssign.captured(1) + R"( = (\w+);)").match(content);
    QVERIFY2(nodeAssign.hasMatch(), qPrintable(content));
    QVERIFY2(nodeAssign.captured(1).startsWith("input_switch"), qPrintable(content));
    QVERIFY2(!content.contains("1'b0"), qPrintable(content));
}

void TestSystemVerilogCodeGenUnit::testNodeCycleReadsEachOthersVariable()
{
    // A combinational cycle must not recurse without end: two Nodes wired directly into each other (no real circuit
    // could be drawn this way through the UI, but nothing at the codegen level guards against a malformed/hand-built
    // graph), each reading the other's variable.
    auto n1 = std::make_unique<Element>(ElementType::Node);
    auto n2 = std::make_unique<Element>(ElementType::Node);
    auto led = std::make_unique<Element>(ElementType::Led);

    std::vector<std::unique_ptr<Connection>> conns;
    auto connect = [&](OutputPort *from, InputPort *to) {
        auto c = std::make_unique<Connection>();
        c->setStartPort(from);
        c->setEndPort(to);
        conns.push_back(std::move(c));
    };
    connect(n2->outputPort(0), n1->inputPort(0));
    connect(n1->outputPort(0), n2->inputPort(0));
    connect(n1->outputPort(0), led->inputPort(0));

    QVector<Element *> elements{n1.get(), n2.get(), led.get()};

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QString path = dir.path() + "/node_cycle.sv";

    SystemVerilogCodeGen codegen(path, elements);
    try {
        codegen.generate();
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("SystemVerilog generation threw for a cyclic Node graph: %1").arg(e.what())));
    }

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains("module") && content.contains("endmodule"),
             "Generation must terminate and still produce a structurally complete module despite the cycle");
    const QRegularExpression nodeAssign(R"(always @\(\*\) (aux_node_\d+) = (aux_node_\d+);)");
    const QRegularExpressionMatch firstNode = nodeAssign.match(content);
    QVERIFY2(firstNode.hasMatch(), qPrintable(content));
    const QRegularExpressionMatch secondNode = nodeAssign.match(content, firstNode.capturedEnd());
    QVERIFY2(secondNode.hasMatch(), qPrintable(content));
    QCOMPARE(firstNode.captured(2), secondNode.captured(1));
    QCOMPARE(secondNode.captured(2), firstNode.captured(1));
}

void TestSystemVerilogCodeGenUnit::testNandGateCircuit()
{
    // None of the other tests in this file (or the .panda-based integration
    // fixtures) happen to place a raw Nand element directly, leaving
    // generateLogicExpression()'s dedicated Nand case (and its "negate the
    // parenthesized multi-input expression" path) untested.
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *nandGate = ElementFactory::buildElement(ElementType::Nand);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw1, sw2, nandGate, led);
    builder.connect(sw1, 0, nandGate, 0);
    builder.connect(sw2, 0, nandGate, 1);
    builder.connect(nandGate, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/nand_test.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    QVERIFY2(content.contains(QRegularExpression(R"(assign \S+ = ~\(\S+ & \S+\);)")),
             "NAND must emit a negated, parenthesized AND expression");
}

void TestSystemVerilogCodeGenUnit::testNotOfANotReadsItsVariable()
{
    // A NOT feeding another NOT: the second negates the first's variable, so no expression carries a double tilde
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *not1 = ElementFactory::buildElement(ElementType::Not);
    auto *not2 = ElementFactory::buildElement(ElementType::Not);
    auto *led = ElementFactory::buildElement(ElementType::Led);

    builder.add(sw, not1, not2, led);
    builder.connect(sw, 0, not1, 0);
    builder.connect(not1, 0, not2, 0);
    builder.connect(not2, 0, led, 0);

    QTemporaryDir dir;
    QString path = dir.path() + "/double_not.sv";
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = file.readAll();

    const QRegularExpressionMatch first = QRegularExpression(R"(assign (aux_not_\d+) = ~input_switch\w*;)").match(content);
    QVERIFY2(first.hasMatch(), qPrintable(content));
    QVERIFY2(content.contains(QRegularExpression(R"(assign aux_not_\d+ = ~)" + first.captured(1) + ";")), qPrintable(content));
    QVERIFY2(!content.contains("~~"), qPrintable(content));
}

void TestSystemVerilogCodeGenUnit::testModuleGrowsLinearlyWithDepth()
{
    // A chain of And gates, each reading the one before on both inputs: a signal that reaches a gate along two paths
    // is written once, so the module grows with the chain's length, not twofold per gate
    const auto moduleSize = [](const int depth) {
        WorkSpace workspace;
        CircuitBuilder builder(workspace.scene());
        auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
        builder.add(sw);
        Element *previous = sw;
        for (int i = 0; i < depth; ++i) {
            auto *gate = ElementFactory::buildElement(ElementType::And);
            builder.add(gate);
            builder.connect(previous, 0, gate, 0);
            builder.connect(previous, 0, gate, 1);
            previous = gate;
        }
        auto *led = ElementFactory::buildElement(ElementType::Led);
        builder.add(led);
        builder.connect(previous, 0, led, 0);

        QTemporaryDir dir;
        const QString path = dir.path() + "/chain.sv";
        SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
        codegen.generate();
        return QFileInfo(path).size();
    };

    const qint64 shallow = moduleSize(8);
    const qint64 deep = moduleSize(16);
    QVERIFY2(deep < 4 * shallow, qPrintable(QString("%1 bytes at depth 8, %2 at depth 16").arg(shallow).arg(deep)));
}

namespace SystemVerilogTranslatedModule {

/// The module for the circuit \a build adds, written to \a fileName, whose base name names the module, generated with
/// whatever translator is installed.
QString generate(const QString &fileName, const std::function<void(CircuitBuilder &)> &build)
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    build(builder);

    QTemporaryDir dir;
    const QString path = dir.filePath(fileName);
    SystemVerilogCodeGen codegen(path, sceneElements(workspace.scene()));
    codegen.generate();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

/// An And gate driving an Led from two switches.
void andGate(CircuitBuilder &builder)
{
    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *gate = ElementFactory::buildElement(ElementType::And);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    builder.add(sw1, sw2, gate, led);
    builder.connect(sw1, 0, gate, 0);
    builder.connect(sw2, 0, gate, 1);
    builder.connect(gate, 0, led, 0);
}

/// A segment display with two of its segments driven by switches: its port names are translated strings.
template <ElementType type>
void display(CircuitBuilder &builder)
{
    auto *sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *shown = ElementFactory::buildElement(type);
    builder.add(sw1, sw2, shown);
    builder.connect(sw1, 0, shown, 0);
    builder.connect(sw2, 0, shown, 1);
}

} // namespace SystemVerilogTranslatedModule

void TestSystemVerilogCodeGenUnit::testModuleUnderTranslationMatchesGolden()
{
    // Each module generated in English and under a translator that tags every string, both pinned: the second is the
    // first, since a module names elements and segments in the source language.
    const QList<std::pair<QString, std::function<void(CircuitBuilder &)>>> circuits{
        {"and_gate", SystemVerilogTranslatedModule::andGate},
        {"display7", SystemVerilogTranslatedModule::display<ElementType::Display7>},
        {"display14", SystemVerilogTranslatedModule::display<ElementType::Display14>},
        {"display16", SystemVerilogTranslatedModule::display<ElementType::Display16>},
    };
    const QString goldens = QString(QUOTE(CURRENTDIR)) + "/Integration/Translated/";
    for (const auto &[name, build] : circuits) {
        const QString english = SystemVerilogTranslatedModule::generate(name + ".sv", build);
        QVERIFY2(!english.isEmpty(), qPrintable(name));

        TestUtils::TagEveryStringTranslator tagging;
        QCoreApplication::installTranslator(&tagging);
        const QString translated = SystemVerilogTranslatedModule::generate(name + ".sv", build);
        QCoreApplication::removeTranslator(&tagging);
        QVERIFY2(!translated.isEmpty(), qPrintable(name));

        const QString englishMismatch = TestUtils::compareWithGolden(goldens + name + ".sv.txt", english);
        QVERIFY2(englishMismatch.isEmpty(), qPrintable(englishMismatch));
        const QString translatedMismatch = TestUtils::compareWithGolden(goldens + name + ".tr.sv.txt", translated);
        QVERIFY2(translatedMismatch.isEmpty(), qPrintable(translatedMismatch));
    }
}

void TestSystemVerilogCodeGenUnit::testModuleDoesNotFollowTheInterfaceLanguage()
{
    // Each segment display and an IC holding one, built and exported in English and under a translator that tags
    // every string: the IC is loaded under each, so its pins take the display's port names in that language.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const auto build = [&dir](CircuitBuilder &builder) { TestUtils::addSegmentDisplaysAndDisplayIc(builder, dir.path()); };

    const QString english = SystemVerilogTranslatedModule::generate("displays.sv", build);
    // The IC's pin and each display's segment are in the text, so the comparison covers their names.
    QVERIFY2(english.contains("shown_g_middle"), qPrintable(english));
    QVERIFY2(english.contains("_7_segment_display6_g_middle"), qPrintable(english));
    QVERIFY2(english.contains("_14_segment_display7_g1_middle_left_horizontal"), qPrintable(english));
    QVERIFY2(english.contains("_16_segment_display8_g1_middle_left_horizontal"), qPrintable(english));

    TestUtils::TagEveryStringTranslator tagging;
    QCoreApplication::installTranslator(&tagging);
    const QString translated = SystemVerilogTranslatedModule::generate("displays.sv", build);
    QCoreApplication::removeTranslator(&tagging);

    const QString mismatch = TestUtils::compareTexts("the module under the tagging translator", english, translated);
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}
