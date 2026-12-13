// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestSystemVerilogExport.h"

#include <algorithm>
#include <memory>

#include <QBitArray>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QTextStream>

#include "App/CodeGen/SystemVerilogCodeGen.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Connection.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

// --- Sequential IC detection and testbench support ---

enum class SequentialICType { None, SRLatch, DLatch, DFlipFlop, JKFlipFlop };

static SequentialICType detectSequentialType(IC *ic)
{
    if (ic->outputSize() != 2) {
        return SequentialICType::None;
    }
    QString out0 = ic->outputPort(0)->name().toLower().trimmed();
    QString out1 = ic->outputPort(1)->name().toLower().trimmed();
    if (out0 != "q" || out1 != "q_bar") {
        return SequentialICType::None;
    }

    const int n = ic->inputSize();
    auto portName = [&](int i) { return ic->inputPort(i)->name().toLower().trimmed(); };

    if (n == 2 && portName(0) == "s" && portName(1) == "r") {
        return SequentialICType::SRLatch;
    }
    if (n == 2 && portName(0) == "d" && portName(1) == "enable") {
        return SequentialICType::DLatch;
    }
    if (n == 4 && portName(0) == "d" && portName(1) == "clock"
        && portName(2) == "preset" && portName(3) == "clear") {
        return SequentialICType::DFlipFlop;
    }
    if (n == 5 && portName(0) == "j" && portName(1) == "k" && portName(2) == "clock"
        && portName(3) == "preset" && portName(4) == "clear") {
        return SequentialICType::JKFlipFlop;
    }

    return SequentialICType::None;
}

// --- Generic sequential IC detection for categories A-F ---

struct PortRoles {
    int clockIdx = -1;
    int resetIdx = -1;      // active-HIGH reset
    int presetIdx = -1;     // active-LOW preset
    int weIdx = -1;         // write enable
    int loadIdx = -1;       // parallel load
    int enableIdx = -1;     // count/operation enable
    int directionIdx = -1;  // up/down direction
    int sinIdx = -1;        // serial input
    QVector<int> dataIdxs;  // everything else (data/address buses)
};

static PortRoles detectPortRoles(IC *ic)
{
    PortRoles roles;
    for (int i = 0; i < ic->inputSize(); ++i) {
        const QString name = ic->inputPort(i)->name().toLower().trimmed();
        if (name == "clock" || name == "clk") {
            roles.clockIdx = i;
        } else if (name == "reset" || name == "sp_reset" || name == "init") {
            // "init" is an active-HIGH seed input (e.g. Johnson/ring counters
            // load a known non-zero state). Treating it like a reset lets the
            // harness assert it to establish a defined power-on state, so the
            // engine and the exported SystemVerilog agree on the first sample
            // instead of diverging on the master-slave DFF's ambiguous cold
            // start.
            roles.resetIdx = i;
        } else if (name == "preset") {
            roles.presetIdx = i;
        } else if (name == "writeenable" || name == "write_enable") {
            roles.weIdx = i;
        } else if (name == "load") {
            roles.loadIdx = i;
        } else if (name == "enable") {
            roles.enableIdx = i;
        } else if (name == "direction") {
            roles.directionIdx = i;
        } else if (name == "sin") {
            roles.sinIdx = i;
        } else {
            roles.dataIdxs.append(i);
        }
    }
    return roles;
}

// Seeded-random differential stimulus parameters (deterministic across runs).
static constexpr quint32 kDiffSeed = 0x5EEDC0DEU;
static constexpr int kDiffSteps = 48;

// Inputs are stored one bit per switch (not packed into an int):
// wide ICs (16-bit ALU = 35 inputs, data forwarding unit = 34)
// exceed the 31 addressable bits of a packed int, so a packed
// representation silently truncates the vector space. Per-switch
// bits have no width limit and give uniform coverage on every lane.
struct CombinationalVector {
    QVector<int> inputBits;  // per-input bit
    QVector<int> outputBits; // per-output bit (supports >32 outputs)
};

// A testbench that drives module \a modName with each vector's inputs, in \a inputPins' order, and checks its outputs,
// in \a outputPins' order, failing with the count of mismatches
static QString combinationalTestbench(const QString &modName, const QVector<MappedPinSystemVerilog> &inputPins,
                                      const QVector<MappedPinSystemVerilog> &outputPins,
                                      const QVector<CombinationalVector> &testVectors)
{
    QString text;
    QTextStream tb(&text);
    tb << "`timescale 1ns/1ps\n";
    tb << "module testbench;\n";

    for (const auto &pin : inputPins) {
        tb << "    reg " << pin.m_varName << ";\n";
    }
    for (const auto &pin : outputPins) {
        tb << "    wire " << pin.m_varName << ";\n";
    }
    tb << "    integer errors;\n\n";

    tb << "    " << modName << " dut (\n";
    QStringList portConns;
    for (const auto &pin : inputPins) {
        portConns << QString("        .%1(%1)").arg(pin.m_varName);
    }
    for (const auto &pin : outputPins) {
        portConns << QString("        .%1(%1)").arg(pin.m_varName);
    }
    tb << portConns.join(",\n") << "\n";
    tb << "    );\n\n";

    tb << "    initial begin\n";
    tb << "        errors = 0;\n\n";

    for (int v = 0; v < testVectors.size(); ++v) {
        const auto &tv = testVectors[v];

        tb << "        ";
        for (int i = 0; i < inputPins.size(); ++i) {
            const int bit = tv.inputBits.value(i, 0);
            tb << inputPins[i].m_varName << " = " << bit << "; ";
        }
        tb << "#10;\n";

        QStringList checks;
        for (int o = 0; o < outputPins.size(); ++o) {
            int bit = tv.outputBits[o];
            checks << QString("%1 !== 1'b%2").arg(outputPins[o].m_varName).arg(bit);
        }

        tb << "        if (" << checks.join(" || ") << ") begin\n";
        tb << "            $display(\"FAIL vec " << v << ": in=%b"
           << " out=%b\", {";

        QStringList inputNames;
        for (int i = static_cast<int>(inputPins.size()) - 1; i >= 0; --i) {
            inputNames << inputPins[i].m_varName;
        }
        tb << inputNames.join(", ") << "}, {";

        QStringList outputNames;
        for (int o = static_cast<int>(outputPins.size()) - 1; o >= 0; --o) {
            outputNames << outputPins[o].m_varName;
        }
        tb << outputNames.join(", ") << "});\n";
        tb << "            errors = errors + 1;\n";
        tb << "        end\n\n";
    }

    tb << "        if (errors == 0)\n";
    tb << "            $display(\"PASS: %0d vectors\", " << testVectors.size() << ");\n";
    tb << "        else begin\n";
    tb << "            $display(\"FAIL: %0d/%0d vectors failed\", errors, " << testVectors.size() << ");\n";
    tb << "            $finish(1);\n";
    tb << "        end\n";
    tb << "        $finish;\n";
    tb << "    end\n";
    tb << "endmodule\n";
    tb.flush();
    return text;
}

// CI sets WIREDPANDA_REQUIRE_SV_TOOLS on the job that installs iverilog: a missing tool then fails the
// tests instead of skipping them.
static bool svToolsRequiredByCi()
{
    return !qEnvironmentVariableIsEmpty("WIREDPANDA_REQUIRE_SV_TOOLS");
}

/// A difference the export cannot reproduce, recorded with its cause (P8.D2). From \a firstStep on, the engine reads
/// Unknown on the outputs named here, and the export reads a level: its registers take their next value from the
/// pre-edge address and data, in an order the simulator does not share. The check holds only while that cause occurs.
struct RaceExplanation {
    QString circuit;   ///< The circuit file's name.
    int firstStep;     ///< The differential step at which the race first makes the engine read Unknown.
    QString cause;     ///< The race, named by the element it changes.
    QString output;    ///< The prefix of the outputs the race changes, the RAM's read bus; no other output is exempt.
};

static const QVector<RaceExplanation> kRaceExplanations = {
    {QStringLiteral("level6_stack_memory_interface.panda"), 8,
     QStringLiteral("the stack pointer commits on the clock edge, and its new value changes the RAM write address and "
                    "data in the same round: the cells the old and new address select read Unknown in the engine"),
     QStringLiteral("DataOut")},
};

/// Whether \a pin is one of the outputs \a race changes, so its readings may be excused.
static bool namesRaceOutput(const MappedPinSystemVerilog &pin, const RaceExplanation &race)
{
    return pin.m_pin.startsWith(race.output);
}

/// The explanation recorded for \a circuit, or null when the circuit has none.
static const RaceExplanation *raceExplanationFor(const QString &circuit)
{
    for (const RaceExplanation &e : kRaceExplanations) {
        if (e.circuit == circuit) {
            return &e;
        }
    }
    return nullptr;
}

void TestSystemVerilogExport::initTestCase()
{
    // Most tests in this class (testWirelessNodeGeneration, testWirelessOrphanedRxCodegen,
    // testEmbeddedICLabelWithNewlineDoesNotInjectCode) only check generated SystemVerilog text
    // content -- no external tool required. Only testSystemVerilogExportHelper()'s ~70+ callers
    // actually invoke iverilog/yosys/verilator, so the Linux/tool requirement is gated there
    // instead of skipping this entire class up front.
    TestUtils::setupTestEnvironment();
}

void TestSystemVerilogExport::cleanupTestCase()
{
    // Cleanup after all tests
}

void TestSystemVerilogExport::testWirelessRxReachedByAWireFollowsItsTx()
{
    // An Rx node reached both by a wire and by its Tx takes the Tx's signal in the simulation
    // (TestSimulation::testWirelessOverridesPhysicalWire); the module must assign the same driver.
    auto wired = std::make_unique<Element>(ElementType::InputSwitch);
    wired->setLabel("Wired");
    auto air = std::make_unique<Element>(ElementType::InputSwitch);
    air->setLabel("Air");
    auto txNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(txNode);
    txNode->setLabel("CH");
    WirelessNode::setMode(*txNode, WirelessMode::Tx);

    auto rxNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(rxNode);
    rxNode->setLabel("CH");
    WirelessNode::setMode(*rxNode, WirelessMode::Rx);

    auto led = std::make_unique<Element>(ElementType::Led);
    led->setLabel("Shown");

    const auto connect = [](OutputPort *start, InputPort *end) {
        auto connection = std::make_unique<Connection>();
        connection->setStartPort(start);
        connection->setEndPort(end);
        return connection;
    };
    const auto airToTx = connect(air->outputPort(0), txNode->inputPort(0));
    const auto wiredToRx = connect(wired->outputPort(0), rxNode->inputPort(0));
    const auto rxToLed = connect(rxNode->outputPort(0), led->inputPort(0));

    QVector<Element *> elements{wired.get(), air.get(), txNode.get(), rxNode.get(), led.get()};

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    const QString verilogPath = tempDir.filePath("wireless_over_wire.sv");
    SystemVerilogCodeGen generator(verilogPath, elements);
    generator.generate();

    QFile file(verilogPath);
    QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = QString::fromUtf8(file.readAll());

    // The LED reads the Rx node's variable, which is assigned the Tx's driver, never the wire's.
    const QRegularExpression ledAssign(R"(assign\s+\w*_shown\w*\s*=\s*(\w+);)");
    const auto match = ledAssign.match(content);
    QVERIFY2(match.hasMatch(), qPrintable(content));
    const auto rxAssign = QRegularExpression(R"(assign\s+)" + QRegularExpression::escape(match.captured(1))
                                             + R"(\s*=\s*(\w+);)").match(content);
    QVERIFY2(rxAssign.hasMatch(), qPrintable(content));
    QVERIFY2(rxAssign.captured(1).endsWith("_air"), qPrintable(content));
}

void TestSystemVerilogExport::testIcInternalWirelessIgnoresATxOutsideIt()
{
    // An Rx inside an IC takes its Tx from inside the IC, as the simulation does. A Tx outside the IC, with the same
    // label and driven by another switch, must not change the IC's module: the module is the same whatever surrounds it.
    const QString icFile = TestUtils::cpuComponentsDir() + "wireless_passthrough.panda";
    QVERIFY2(QFile::exists(icFile), qPrintable("IC file not found: " + icFile));

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    // Exports a circuit with a Tx labelled outerLabel outside the IC, and returns the IC's module from the file
    const auto icModule = [&](const QString &outerLabel, const QString &fileName) {
        auto ic = std::make_unique<IC>();
        try {
            ic->loadFile(icFile, QFileInfo(icFile).absolutePath());
        } catch (const std::exception &) {
            return QString();
        }
        auto outerSw = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputSwitch));
        auto txSw = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::InputSwitch));
        auto outerTx = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
        if (!outerTx) {
            return QString();
        }
        outerTx->setLabel(outerLabel);
        WirelessNode::setMode(*outerTx, WirelessMode::Tx);
        auto led = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Led));

        QVector<Element *> elements{outerSw.get(), txSw.get(), ic.get(), outerTx.get(), led.get()};
        auto toIc = std::make_unique<Connection>();
        toIc->setStartPort(outerSw->outputPort(0));
        toIc->setEndPort(ic->inputPort(0));
        auto toLed = std::make_unique<Connection>();
        toLed->setStartPort(ic->outputPort(0));
        toLed->setEndPort(led->inputPort(0));
        auto toTx = std::make_unique<Connection>();
        toTx->setStartPort(txSw->outputPort(0));
        toTx->setEndPort(outerTx->inputPort(0));

        const QString path = tempDir.filePath(fileName + ".sv");
        SystemVerilogCodeGen generator(path, elements);
        generator.generate();
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return QString();
        }
        const QString content = QString::fromUtf8(file.readAll());
        const auto match = QRegularExpression(R"((?s)// Module for .*?endmodule)").match(content);
        return match.hasMatch() ? match.captured(0) : QString();
    };

    const QString withOuterTx = icModule("W", "outer_w");
    const QString withoutOuterTx = icModule("Q", "outer_q");
    QVERIFY2(!withOuterTx.isEmpty(), "The IC must export a module");
    QCOMPARE(withOuterTx, withoutOuterTx);
}

void TestSystemVerilogExport::testWirelessNodeGeneration()
{
    // A Tx and Rx node pair on the same channel. The Rx node's variable should be assigned the InputSwitch signal
    // rather than the default 1'b0, and the LED should read it.
    auto sw = std::make_unique<Element>(ElementType::InputSwitch);
    auto txNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(txNode);
    txNode->setLabel("CLK");
    WirelessNode::setMode(*txNode, WirelessMode::Tx);

    auto rxNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(rxNode);
    rxNode->setLabel("CLK");
    WirelessNode::setMode(*rxNode, WirelessMode::Rx);

    auto led = std::make_unique<Element>(ElementType::Led);

    // Physical wire: InputSwitch → Tx node, Rx node → LED
    auto *swOut = sw->outputPort(0);
    auto *txIn = txNode->inputPort(0);
    auto conn1 = std::make_unique<Connection>();
    conn1->setStartPort(swOut);
    conn1->setEndPort(txIn);

    auto *rxOut = rxNode->outputPort(0);
    auto *ledIn = led->inputPort(0);
    auto conn2 = std::make_unique<Connection>();
    conn2->setStartPort(rxOut);
    conn2->setEndPort(ledIn);

    QVector<Element *> elements{sw.get(), txNode.get(), rxNode.get(), led.get()};

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString verilogPath = tempDir.filePath("test_wireless.sv");

    SystemVerilogCodeGen generator(verilogPath, elements);
    try {
        generator.generate();
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("SystemVerilog generation threw an exception for wireless circuit: %1").arg(e.what())));
    }

    QFile file(verilogPath);
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
             "Generated SystemVerilog file should be readable");
    const QString content = QString::fromUtf8(file.readAll());
    file.close();

    QVERIFY2(!content.isEmpty(), "Generated SystemVerilog should not be empty");

    // The output assignment section has the format:
    //   assign <output_var> = <rx_var>;
    // and the Rx node's own assignment, <rx_var> = <switch signal>.
    const qsizetype outputSection = content.indexOf("// Writing output data. //");
    QVERIFY2(outputSection >= 0, "Generated SV should contain output data section");
    const QString outputCode = content.mid(outputSection);

    QRegularExpression outputLow(R"(assign\s+\w+\s*=\s*1'b0;)");
    QVERIFY2(!outputLow.match(content).hasMatch(),
             "Wireless Rx node should not result in 1'b0 in any assignment");

    // Ruling out 1'b0 alone doesn't prove the wireless link resolved correctly -- it would
    // also pass for e.g. a stray constant or an unrelated signal. Positively confirm the LED
    // reads a variable that is assigned the InputSwitch's own declared signal name.
    QRegularExpression inputDecl(R"(input\s+(\w+)[,;])");
    const auto inputMatch = inputDecl.match(content);
    QVERIFY2(inputMatch.hasMatch(), "Generated SV should declare the InputSwitch as a module input");
    const QString switchSignal = inputMatch.captured(1);

    const auto ledAssign = QRegularExpression(R"(assign\s+\w+\s*=\s*(\w+);)").match(outputCode);
    QVERIFY2(ledAssign.hasMatch(), qPrintable(content));
    QRegularExpression rxAssignsFromSwitch(R"(assign\s+)" + QRegularExpression::escape(ledAssign.captured(1))
                                           + R"(\s*=\s*)" + QRegularExpression::escape(switchSignal) + ";");
    QVERIFY2(rxAssignsFromSwitch.match(content).hasMatch(),
             qPrintable(QString("The variable the LED reads must be assigned the InputSwitch signal '%1':\n%2")
                            .arg(switchSignal, content)));
}

void TestSystemVerilogExport::testWirelessOrphanedRxCodegen()
{
    // An Rx node with no matching Tx must not crash SystemVerilog code generation.
    auto rxNode = std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(rxNode);
    rxNode->setLabel("MISSING_TX");
    WirelessNode::setMode(*rxNode, WirelessMode::Rx);

    auto led = std::make_unique<Element>(ElementType::Led);

    auto conn = std::make_unique<Connection>();
    conn->setStartPort(rxNode->outputPort(0));
    conn->setEndPort(led->inputPort(0));

    QVector<Element *> elements{rxNode.get(), led.get()};

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString verilogPath = tempDir.filePath("test_orphan_rx.sv");

    SystemVerilogCodeGen generator(verilogPath, elements);
    try {
        generator.generate();
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("SystemVerilog generation threw an exception for orphaned Rx circuit: %1").arg(e.what())));
    }

    QFile file(verilogPath);
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
             "Generated SystemVerilog file should be readable");
    const QString content = file.readAll();
    QVERIFY2(!content.isEmpty(), "Generated SystemVerilog should not be empty");
}

void TestSystemVerilogExport::testEmbeddedICLabelWithNewlineDoesNotInjectCode()
{
    // Regression: an IC's label was written raw into "// Module for <label>" and
    // "// IC instance: <label>" comments. A label containing an embedded newline (settable via
    // a crafted .panda file's label field, or MCP's create_element/set_element_properties
    // "label" param — neither restricts content beyond length) could break out of the comment
    // and inject a real line into the generated SystemVerilog file.
    IC *icRaw = nullptr;
    try {
        icRaw = CPUTestUtils::loadBuildingBlockIC("level2_half_adder.panda");
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Failed to load IC: %1").arg(QString::fromStdString(ex.what()))));
        return;
    }
    std::unique_ptr<IC> ic(icRaw);
    ic->setLabel("Evil\nmodule injected_module; endmodule");

    std::vector<std::unique_ptr<Element>> switchOwners;
    std::vector<std::unique_ptr<Element>> ledOwners;
    std::vector<std::unique_ptr<Connection>> connOwners;
    QVector<Element *> elements{ic.get()};

    for (int i = 0; i < ic->inputSize(); ++i) {
        auto sw = std::make_unique<Element>(ElementType::InputSwitch);
        auto conn = std::make_unique<Connection>();
        conn->setStartPort(sw->outputPort(0));
        conn->setEndPort(ic->inputPort(i));
        elements.append(sw.get());
        connOwners.push_back(std::move(conn));
        switchOwners.push_back(std::move(sw));
    }

    for (int i = 0; i < ic->outputSize(); ++i) {
        auto led = std::make_unique<Element>(ElementType::Led);
        auto conn = std::make_unique<Connection>();
        conn->setStartPort(ic->outputPort(i));
        conn->setEndPort(led->inputPort(0));
        elements.append(led.get());
        connOwners.push_back(std::move(conn));
        ledOwners.push_back(std::move(led));
    }

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString verilogPath = tempDir.filePath("test_ic_label_injection.sv");

    SystemVerilogCodeGen generator(verilogPath, elements);
    try {
        generator.generate();
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("SystemVerilog generation threw an exception: %1").arg(e.what())));
    }

    QFile file(verilogPath);
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
             "Generated SystemVerilog file should be readable");
    const QString content = QString::fromUtf8(file.readAll());
    file.close();

    QVERIFY2(!content.isEmpty(), "Generated SystemVerilog should not be empty");
    QVERIFY2(!content.contains("\nmodule injected_module;"),
             "Label newline must not inject a bare module declaration into the generated file");
}

bool TestSystemVerilogExport::validateWithIverilog(const QString &verilogFile)
{
    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    process.start("iverilog", QStringList{"-g2012", "-o", "/dev/null", verilogFile});

    if (!process.waitForFinished(5000)) {
        process.kill();
        return false;
    }

    return (process.exitCode() == 0);
}

bool TestSystemVerilogExport::validateWithYosys(const QString &verilogFile, const QString &moduleName)
{
    QString modName = moduleName;
    if (modName.isEmpty()) {
        QFileInfo fileInfo(verilogFile);
        modName = fileInfo.completeBaseName();
    }

    QStringList commands;
    commands << "-p"
             << QString("read_verilog -sv %1; synth -top %2").arg(verilogFile, modName);

    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    process.start("yosys", commands);

    if (!process.waitForFinished(5000)) {
        process.kill();
        return false;
    }

    return (process.exitCode() == 0);
}

bool TestSystemVerilogExport::validateWithVerilator(const QString &verilogFile)
{
    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    process.start("verilator", QStringList{"--lint-only", verilogFile});

    if (!process.waitForFinished(5000)) {
        process.kill();
        return false;
    }

    return (process.exitCode() == 0);
}

bool TestSystemVerilogExport::validateWithTestbench(const QString &verilogFile,
                                              const QString &tbFile)
{
    QString simOut = verilogFile + ".sim";

    QProcess compile;
    compile.setProcessChannelMode(QProcess::MergedChannels);
    compile.start("iverilog", {"-g2012", "-o", simOut, tbFile, verilogFile});

    if (!compile.waitForFinished(30000) || compile.exitCode() != 0) {
        qWarning() << "Testbench compilation failed:" << compile.readAll();
        QFile::remove(simOut);
        return false;
    }

    QProcess run;
    run.setProcessChannelMode(QProcess::MergedChannels);
    run.start("vvp", {simOut});

    if (!run.waitForFinished(30000)) {
        run.kill();
        QFile::remove(simOut);
        return false;
    }

    QString output = QString::fromUtf8(run.readAllStandardOutput());
    QFile::remove(simOut);

    return output.contains("PASS") && !output.contains("FAIL");
}

void TestSystemVerilogExport::testSystemVerilogExportHelper(const QString &icFile)
{
#ifndef Q_OS_LINUX
    QSKIP("SystemVerilog export tests require iverilog/yosys/verilator (Linux only)");
#endif

    // Create workspace and circuit builder
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    QVERIFY(workspace != nullptr);

    auto *scene = workspace->scene();
    QVERIFY(scene != nullptr);

    // Create circuit builder
    CircuitBuilder builder(scene);

    // Load IC from test components directory
    IC *ic = nullptr;
    try {
        ic = CPUTestUtils::loadBuildingBlockIC(icFile);
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Failed to load IC: %1").arg(QString::fromStdString(ex.what()))));
        return;
    }

    builder.add(ic);

    // Create input switches (one per IC input)
    QVector<Element *> switches;
    for (int i = 0; i < ic->inputSize(); ++i) {
        auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
        builder.add(sw);
        switches.append(sw);
        builder.connect(sw, 0, ic, i);
    }

    // Create LEDs (one per IC output)
    QVector<Element *> leds;
    for (int i = 0; i < ic->outputSize(); ++i) {
        auto *led = ElementFactory::buildElement(ElementType::Led);
        builder.add(led);
        leds.append(led);
        builder.connect(ic, i, led, 0);
    }

    // Initialize simulation
    Simulation *sim = nullptr;
    try {
        sim = builder.initSimulation();
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Simulation initialization failed: %1").arg(QString::fromStdString(ex.what()))));
        return;
    }
    QVERIFY(sim != nullptr);

    // Detect sequential IC type for clock-aware testbenches
    SequentialICType seqType = detectSequentialType(ic);

    // Get all elements from scene
    QVector<Element *> allElements;
    for (auto *item : scene->items()) {
        if (auto *elm = qgraphicsitem_cast<Element *>(item)) {
            allElements.append(elm);
        }
    }

    QVERIFY2(!allElements.isEmpty(), "Scene should contain elements");

    // Create SystemVerilog file in a persistent debug directory
    QDir debugDir = QDir::home();
    debugDir.mkpath(".wiredpanda_systemverilog_debug");
    debugDir.cd(".wiredpanda_systemverilog_debug");

    // Use IC filename for easier debugging
    QFileInfo icInfo(icFile);
    QString verilogPath = debugDir.filePath(icInfo.baseName() + ".sv");

    // Generate SystemVerilog code
    SystemVerilogCodeGen generator(verilogPath, allElements);
    try {
        generator.generate();
    } catch (const std::exception &ex) {
        QFile::remove(verilogPath);
        QFAIL(qPrintable(QString("SystemVerilog generation failed: %1").arg(QString::fromStdString(ex.what()))));
        return;
    } catch (...) {
        QFile::remove(verilogPath);
        QFAIL("SystemVerilog generation threw unknown exception");
        return;
    }

    // Verify file was created and read generated content
    QVERIFY2(QFileInfo::exists(verilogPath), "SystemVerilog file should be created");

    QFile generatedFile(verilogPath);
    QVERIFY2(generatedFile.open(QIODevice::ReadOnly | QIODevice::Text),
        qPrintable(QString("Could not read generated file: %1").arg(verilogPath)));
    const QString content = QString::fromUtf8(generatedFile.readAll());
    generatedFile.close();
    QVERIFY2(!content.isEmpty(), "Generated SystemVerilog should not be empty");

    // Generate or compare against expected SystemVerilog output
    const bool generateMode = qEnvironmentVariableIsSet("GENERATE_EXPECTED_SYSTEMVERILOG");
    const QString expectedDir = TestUtils::systemVerilogExpectedDir();
    const QString baseName = icFile.split('/').last().replace(".panda", "");
    const QString expectedPath = expectedDir + baseName + ".sv";

    // The differential against iverilog runs on every run where iverilog is installed, so a CI job that installs
    // it checks each export. yosys and verilator run only in generate mode, as before.
    const bool iverilogPresent = !QStandardPaths::findExecutable("iverilog").isEmpty()
        && !QStandardPaths::findExecutable("vvp").isEmpty();
    if (!iverilogPresent && svToolsRequiredByCi()) {
        QFAIL("iverilog and vvp are required by WIREDPANDA_REQUIRE_SV_TOOLS");
    }

    if (generateMode || iverilogPresent) {
        QVERIFY2(validateWithIverilog(verilogPath), qPrintable(QString("iverilog validation failed for %1").arg(icFile)));
        if (generateMode) {
            QVERIFY2(validateWithYosys(verilogPath), qPrintable(QString("yosys validation failed for %1").arg(icFile)));
            QVERIFY2(validateWithVerilator(verilogPath), qPrintable(QString("verilator validation failed for %1").arg(icFile)));
        }

        const auto &inputPins = generator.inputMap();
        const auto &outputPins = generator.outputMap();
        const QString &modName = generator.moduleName();

        // Sequential stimulus: seeded-random differential vectors driven through
        // the engine oracle (replaces the old hand-written per-type tables). The
        // clock (if any) is pulsed with a mid-pulse sample, which makes the check
        // edge-polarity sensitive. A circuit is sequential if it is a recognised
        // latch or exposes a clock.
        QVector<TestUtils::DiffStep> seqSteps;
        // Active-low async controls (preset/clear) held inactive throughout the
        // differential run: two of them low is the forbidden state, whose
        // metastable release is undefined and resolves differently in the engine
        // vs a faithful gate-level export — so the check stays out of it. The
        // testbench's t=0 init must hold these HIGH too, else SV starts inside
        // the forbidden state while the engine never does.
        QVector<int> holdInactive;
        QVector<int> asyncHighReset;
        {
            const PortRoles roles = detectPortRoles(ic);
            const bool isSequential = (seqType != SequentialICType::None) || (roles.clockIdx >= 0);
            if (isSequential) {
                for (int i = 0; i < ic->inputSize(); ++i) {
                    const QString nm = ic->inputPort(i)->name().toLower().trimmed();
                    if (nm == "preset" || nm == "clear") {
                        holdInactive.append(i);
                    } else if (nm == "reset" || nm == "sp_reset" || nm == "init") {
                        // Active-high boundary reset/seed: the preamble pulses it
                        // to put the embedded flip-flops in a defined state both
                        // the engine and the export agree on (else the run starts
                        // from the flip-flops' ambiguous power-on value).
                        asyncHighReset.append(i);
                    }
                }
                seqSteps = TestUtils::generateDifferentialVectors(
                    switches, leds, sim, roles.clockIdx, holdInactive, asyncHighReset, kDiffSeed, kDiffSteps);
            }
        }

        if (!seqSteps.isEmpty()) {
            // --- Sequential testbench: clock-aware multi-step validation ---
            QString tbPath = debugDir.filePath(icInfo.baseName() + "_tb.sv");
            QFile tbFile(tbPath);
            if (tbFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream tb(&tbFile);
                tb << "`timescale 1ns/1ps\n";
                tb << "module testbench;\n";

                for (const auto &pin : inputPins) {
                    tb << "    reg " << pin.m_varName << ";\n";
                }
                for (const auto &pin : outputPins) {
                    tb << "    wire " << pin.m_varName << ";\n";
                }
                tb << "    integer errors;\n\n";

                // Instantiate DUT
                tb << "    " << modName << " dut (\n";
                QStringList portConns;
                for (const auto &pin : inputPins) {
                    portConns << QString("        .%1(%1)").arg(pin.m_varName);
                }
                for (const auto &pin : outputPins) {
                    portConns << QString("        .%1(%1)").arg(pin.m_varName);
                }
                tb << portConns.join(",\n") << "\n";
                tb << "    );\n\n";

                tb << "    initial begin\n";
                tb << "        errors = 0;\n";

                // Initialize inputs at t=0 to prevent x→1 being seen as a spurious
                // posedge. Held async controls (preset/clear) start HIGH (inactive)
                // to match the engine — otherwise SV would power on in the
                // forbidden state and resolve differently from the oracle.
                tb << "        ";
                for (int i = 0; i < inputPins.size(); ++i) {
                    tb << inputPins[i].m_varName << " = " << (holdInactive.contains(i) ? 1 : 0) << "; ";
                }
                tb << "#10;\n\n";

                // A recorded race (P8.D2) holds only while its cause occurs: the engine must first read Unknown at the
                // recorded step, or the record fails. Its explained readings are not compared; every other reading is.
                const RaceExplanation *race = raceExplanationFor(icInfo.fileName());
                int raceFirstUnknown = -1;
                for (int s = 0; race && s < seqSteps.size() && raceFirstUnknown < 0; ++s) {
                    for (int o = 0; o < seqSteps[s].expectedOut.size(); ++o) {
                        if ((seqSteps[s].expectedOut[o] < 0) && namesRaceOutput(outputPins[o], *race)) {
                            raceFirstUnknown = s;
                            break;
                        }
                    }
                }
                if (race) {
                    QVERIFY2(raceFirstUnknown == race->firstStep,
                             qPrintable(QString("Recorded race no longer occurs for \"%1\": the engine first reads "
                                                "Unknown at step %2, the record says step %3 (%4)")
                                            .arg(icInfo.fileName()).arg(raceFirstUnknown).arg(race->firstStep)
                                            .arg(race->cause)));
                }

                int checkCount = 0;
                int explainedReadings = 0;
                QVector<int> comparedReadings(outputPins.size(), 0);
                for (int s = 0; s < seqSteps.size(); ++s) {
                    const auto &step = seqSteps[s];
                    const bool isCheck = !step.expectedOut.isEmpty();

                    // Set all inputs for this step
                    tb << "        ";
                    for (int i = 0; i < inputPins.size(); ++i) {
                        tb << inputPins[i].m_varName << " = " << step.inputBits[i] << "; ";
                    }
                    tb << "#10;\n";

                    if (isCheck) {
                        // Check outputs — generic format for any number of outputs
                        QStringList checks;
                        for (int o = 0; o < outputPins.size(); ++o) {
                            const int expected = step.expectedOut[o];
                            if (race && expected < 0 && s >= race->firstStep
                                && namesRaceOutput(outputPins[o], *race)) {
                                ++explainedReadings;
                                continue;
                            }
                            ++comparedReadings[o];
                            checks << QString("%1 !== %2").arg(outputPins[o].m_varName,
                                                               expected < 0 ? QString("1'bx") : QString("1'b%1").arg(expected));
                        }
                        if (!checks.isEmpty()) {
                            tb << "        if (" << checks.join(" || ") << ") begin\n";

                            // Build generic display with all output names and values
                            QStringList fmtParts;
                            QStringList expectedArgs, gotArgs;
                            for (int o = 0; o < outputPins.size(); ++o) {
                                fmtParts << (outputPins[o].m_varName + "=%0b");
                                expectedArgs << (step.expectedOut[o] < 0 ? QString("1'bx") : QString::number(step.expectedOut[o]));
                                gotArgs << outputPins[o].m_varName;
                            }
                            tb << "            $display(\"FAIL step " << s
                               << ": expected " << fmtParts.join(" ")
                               << " got " << fmtParts.join(" ") << "\",\n";
                            tb << "                " << expectedArgs.join(", ") << ", "
                               << gotArgs.join(", ") << ");\n";

                            tb << "            errors = errors + 1;\n";
                            tb << "        end\n";
                            ++checkCount;
                        }
                    }
                    tb << "\n";
                }

                if (race) {
                    // A floor (P8.D2): every output keeps the readings it had before the race, compared as before.
                    int preRace = 0;
                    for (int s = 0; s < race->firstStep; ++s) {
                        if (!seqSteps[s].expectedOut.isEmpty()) {
                            ++preRace;
                        }
                    }
                    for (int o = 0; o < outputPins.size(); ++o) {
                        QVERIFY2(comparedReadings[o] >= preRace,
                                 qPrintable(QString("\"%1\": output %2 compared %3 readings, the floor is %4")
                                                .arg(icInfo.fileName(), outputPins[o].m_varName)
                                                .arg(comparedReadings[o]).arg(preRace)));
                    }
                    qInfo("%s: %d readings explained by the recorded race (%s)", qPrintable(icInfo.fileName()),
                          explainedReadings, qPrintable(race->cause));
                }

                tb << "        if (errors == 0)\n";
                tb << "            $display(\"PASS: %0d steps\", " << checkCount << ");\n";
                tb << "        else begin\n";
                tb << "            $display(\"FAIL: %0d/%0d steps failed\", errors, " << checkCount << ");\n";
                tb << "            $finish(1);\n";
                tb << "        end\n";
                tb << "        $finish;\n";
                tb << "    end\n";
                tb << "endmodule\n";
                tbFile.close();

                bool tbValid = validateWithTestbench(verilogPath, tbPath);
                if (!tbValid) {
                    QFAIL(qPrintable(QString("Sequential testbench mismatch for \"%1\""
                        " (SystemVerilog output differs from wiRedPanda simulation)"
                        " - DUT: \"%2\" TB: \"%3\"").arg(icFile, verilogPath, tbPath)));
                }
                QFile::remove(tbPath);
            }
        } else {
            // --- Combinational testbench: exhaustive or random vectors ---
            const int numInputs = static_cast<int>(switches.size());
            const int numOutputs = static_cast<int>(leds.size());

            int numPatterns;
            if (numInputs <= 12) {
                numPatterns = 1 << numInputs;
            } else {
                numPatterns = 258;
            }

            QVector<CombinationalVector> testVectors;
            testVectors.reserve(numPatterns);

            // The export is checked against a level, so an Unknown or Error output is the engine's, not a 0.
            QString nonLevelOutput;
            auto collectOutputBits = [&]() {
                QVector<int> bits(numOutputs);
                for (int o = 0; o < numOutputs; ++o) {
                    const Status status = TestUtils::inputStatus(leds[o], 0);
                    if ((status != Status::Active) && (status != Status::Inactive) && nonLevelOutput.isEmpty()) {
                        nonLevelOutput = leds[o]->translatedName();
                    }
                    bits[o] = (status == Status::Active) ? 1 : 0;
                }
                return bits;
            };

            auto collectVector = [&](const QVector<int> &bits) {
                for (int i = 0; i < numInputs; ++i) {
                    switches[i]->setParam(ParamId::On, bits.at(i) != 0);
                }
                sim->update();
                testVectors.append({bits, collectOutputBits()});
            };

            if (numInputs <= 12) {
                for (int v = 0; v < numPatterns; ++v) {
                    QVector<int> bits(numInputs);
                    for (int i = 0; i < numInputs; ++i) {
                        bits[i] = (v >> i) & 1;
                    }
                    collectVector(bits);
                }
            } else {
                // Seeded so regeneration is reproducible (the sequential path
                // uses the same seed for its differential vectors).
                QRandomGenerator rng(kDiffSeed);

                collectVector(QVector<int>(numInputs, 0));  // all-zeros
                collectVector(QVector<int>(numInputs, 1));  // all-ones
                for (int i = 0; i < 256; ++i) {
                    QVector<int> bits(numInputs);
                    for (int b = 0; b < numInputs; ++b) {
                        bits[b] = rng.bounded(2);
                    }
                    collectVector(bits);
                }
            }
            QVERIFY2(nonLevelOutput.isEmpty(),
                     qPrintable(QString("the engine's output %1 is not a level").arg(nonLevelOutput)));

            if (!testVectors.isEmpty()) {
                QString tbPath = debugDir.filePath(icInfo.baseName() + "_tb.sv");
                QFile tbFile(tbPath);
                if (tbFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                    tbFile.write(combinationalTestbench(modName, inputPins, outputPins, testVectors).toUtf8());
                    tbFile.close();

                    bool tbValid = validateWithTestbench(verilogPath, tbPath);
                    if (!tbValid) {
                        QFAIL(qPrintable(QString("Functional testbench mismatch for \"%1\""
                            " (SystemVerilog output differs from wiRedPanda simulation)"
                            " - DUT: \"%2\" TB: \"%3\"").arg(icFile, verilogPath, tbPath)));
                    }
                    QFile::remove(tbPath);
                }
            }
        }

        if (generateMode) {
            // Save validated code as reference
            QDir().mkpath(expectedDir);
            QFile expectedFile(expectedPath);
            QVERIFY2(expectedFile.open(QIODevice::WriteOnly | QIODevice::Text),
                qPrintable(QString("Could not write expected file: %1").arg(expectedPath)));
            expectedFile.write(content.toUtf8());
            expectedFile.close();
            qInfo() << "Generated expected SystemVerilog file:" << expectedPath;
        }
    }

    if (!generateMode) {
        // Compare against expected output (fast, no external tools)
        if (QFileInfo::exists(expectedPath)) {
            QFile expectedFile(expectedPath);
            QVERIFY2(expectedFile.open(QIODevice::ReadOnly | QIODevice::Text),
                qPrintable(QString("Could not read expected file: %1").arg(expectedPath)));
            const QString expectedContent = QString::fromUtf8(expectedFile.readAll());
            expectedFile.close();
            QCOMPARE(content, expectedContent);
        } else {
            QFAIL(qPrintable(QString("Reference file missing: %1 — run with GENERATE_EXPECTED_SYSTEMVERILOG=1 to create it").arg(expectedPath)));
        }
    }

    QFile::remove(verilogPath);
}

void TestSystemVerilogExport::testSystemVerilogExportFlat_data()
{
    QTest::addColumn<QString>("file");
    for (const char *file : {"level2_decoder_2to4.panda", "level2_decoder_3to8.panda", "level2_decoder_4to16.panda",
                             "level2_decoder_5to32.panda", "level2_full_adder_1bit.panda", "level2_half_adder.panda",
                             "level2_mux_2to1.panda", "level2_mux_4to1.panda", "level2_mux_8to1.panda",
                             "level2_parity_checker.panda", "level2_parity_generator.panda",
                             "level2_priority_encoder_8to3.panda"}) {
        QTest::newRow(file) << QString(file);
    }
}

void TestSystemVerilogExport::testSystemVerilogExportFlat()
{
    // A building block's own circuit exported as the top-level module, its gates at the top level rather than inside
    // an IC's module, and checked against the engine running the same circuit: its switches are the module's
    // inputs and its LEDs the outputs, driven and read in the generator's pin order.
#ifndef Q_OS_LINUX
    QSKIP("SystemVerilog export tests require iverilog/yosys/verilator (Linux only)");
#endif
    QFETCH(QString, file);

    WorkSpace workspace;
    workspace.load(TestUtils::cpuComponentsDir() + file);
    const QVector<Element *> elements = workspace.scene()->elements();
    const bool hasTopLevelGate = std::any_of(elements.cbegin(), elements.cend(), [](const Element *elm) {
        const ElementType type = elm->elementType();
        return (type == ElementType::And) || (type == ElementType::Or) || (type == ElementType::Not)
            || (type == ElementType::Nand) || (type == ElementType::Nor) || (type == ElementType::Xor)
            || (type == ElementType::Xnor);
    });
    QVERIFY2(hasTopLevelGate, "the circuit's gates sit at its top level");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString baseName = "flat_" + QFileInfo(file).completeBaseName();
    const QString verilogPath = dir.filePath(baseName + ".sv");
    SystemVerilogCodeGen generator(verilogPath, elements);
    generator.generate();

    QFile generatedFile(verilogPath);
    QVERIFY(generatedFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString content = QString::fromUtf8(generatedFile.readAll());
    generatedFile.close();

    const QString expectedPath = TestUtils::systemVerilogExpectedDir() + baseName + ".sv";
    if (!qEnvironmentVariableIsSet("GENERATE_EXPECTED_SYSTEMVERILOG")) {
        QFile expectedFile(expectedPath);
        QVERIFY2(expectedFile.open(QIODevice::ReadOnly | QIODevice::Text),
                 qPrintable(QString("Reference file missing: %1 — run with GENERATE_EXPECTED_SYSTEMVERILOG=1 to create it")
                                .arg(expectedPath)));
        QCOMPARE(content, QString::fromUtf8(expectedFile.readAll()));
        return;
    }

    QVERIFY2(validateWithIverilog(verilogPath), qPrintable(verilogPath));
    QVERIFY2(validateWithYosys(verilogPath), qPrintable(verilogPath));
    QVERIFY2(validateWithVerilator(verilogPath), qPrintable(verilogPath));

    const auto &inputPins = generator.inputMap();
    const auto &outputPins = generator.outputMap();
    QVector<Element *> switches;
    for (const auto &pin : inputPins) {
        QVERIFY2(pin.m_elm->elementType() == ElementType::InputSwitch, "every input of a building block is a switch");
        switches.append(pin.m_elm);
    }

    Simulation *sim = workspace.scene()->simulation();
    sim->initialize();
    QVector<CombinationalVector> testVectors;
    QString nonLevelOutput;
    const auto collectVector = [&](const QVector<int> &bits) {
        for (int i = 0; i < switches.size(); ++i) {
            switches[i]->setParam(ParamId::On, bits.at(i) != 0);
        }
        sim->update();
        QVector<int> outputBits;
        for (const auto &pin : outputPins) {
            const Status status = TestUtils::inputStatus(pin.m_elm, pin.m_portNumber);
            if ((status != Status::Active) && (status != Status::Inactive) && nonLevelOutput.isEmpty()) {
                nonLevelOutput = pin.m_varName;
            }
            outputBits.append((status == Status::Active) ? 1 : 0);
        }
        testVectors.append({bits, outputBits});
    };
    const auto numInputs = static_cast<int>(switches.size());
    if (numInputs <= 12) {
        for (int v = 0; v < (1 << numInputs); ++v) {
            QVector<int> bits(numInputs);
            for (int i = 0; i < numInputs; ++i) {
                bits[i] = (v >> i) & 1;
            }
            collectVector(bits);
        }
    } else {
        QRandomGenerator rng(kDiffSeed);
        for (int v = 0; v < 258; ++v) {
            QVector<int> bits(numInputs);
            for (int i = 0; i < numInputs; ++i) {
                bits[i] = rng.bounded(2);
            }
            collectVector(bits);
        }
    }
    QVERIFY2(nonLevelOutput.isEmpty(), qPrintable(QString("the engine's output %1 is not a level").arg(nonLevelOutput)));

    const QString tbPath = dir.filePath(baseName + "_tb.sv");
    QFile tbFile(tbPath);
    QVERIFY(tbFile.open(QIODevice::WriteOnly | QIODevice::Text));
    tbFile.write(combinationalTestbench(generator.moduleName(), inputPins, outputPins, testVectors).toUtf8());
    tbFile.close();
    QVERIFY2(validateWithTestbench(verilogPath, tbPath),
             qPrintable(QString("the module differs from the engine - DUT: \"%1\" TB: \"%2\"").arg(verilogPath, tbPath)));

    QFile expectedFile(expectedPath);
    QVERIFY(expectedFile.open(QIODevice::WriteOnly | QIODevice::Text));
    expectedFile.write(content.toUtf8());
}

// Level 2 - Combinational circuits

void TestSystemVerilogExport::testSystemVerilogExportHalfAdder()
{
    testSystemVerilogExportHelper("level2_half_adder.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportFullAdder1Bit()
{
    testSystemVerilogExportHelper("level2_full_adder_1bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDecoder2to4()
{
    testSystemVerilogExportHelper("level2_decoder_2to4.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMux2to1()
{
    testSystemVerilogExportHelper("level2_mux_2to1.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDecoder3to8()
{
    testSystemVerilogExportHelper("level2_decoder_3to8.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportParityChecker()
{
    testSystemVerilogExportHelper("level2_parity_checker.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDecoder4to16()
{
    testSystemVerilogExportHelper("level2_decoder_4to16.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDecoder5to32()
{
    testSystemVerilogExportHelper("level2_decoder_5to32.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMux4to1()
{
    testSystemVerilogExportHelper("level2_mux_4to1.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMux8to1()
{
    testSystemVerilogExportHelper("level2_mux_8to1.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportParityGenerator()
{
    testSystemVerilogExportHelper("level2_parity_generator.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportPriorityEncoder8to3()
{
    testSystemVerilogExportHelper("level2_priority_encoder_8to3.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportPriorityMux3to1()
{
    testSystemVerilogExportHelper("level2_priority_mux_3to1.panda");
}

// Level 1 - Sequential circuits

void TestSystemVerilogExport::testSystemVerilogExportDFlipFlop()
{
    testSystemVerilogExportHelper("level1_d_flip_flop.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDLatch()
{
    testSystemVerilogExportHelper("level1_d_latch.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportJKFlipFlop()
{
    testSystemVerilogExportHelper("level1_jk_flip_flop.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportSRLatch()
{
    testSystemVerilogExportHelper("level1_sr_latch.panda");
}

// Level 3 - Medium combinational

void TestSystemVerilogExport::testSystemVerilogExportAluSelector5Way()
{
    testSystemVerilogExportHelper("level3_alu_selector_5way.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportBcd7SegmentDecoder()
{
    testSystemVerilogExportHelper("level3_bcd_7segment_decoder.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportComparator4Bit()
{
    testSystemVerilogExportHelper("level3_comparator_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportComparator4BitEquality()
{
    testSystemVerilogExportHelper("level3_comparator_4bit_equality.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegister1Bit()
{
    testSystemVerilogExportHelper("level3_register_1bit.panda");
}

// Level 4 - 4-bit datapaths

void TestSystemVerilogExport::testSystemVerilogExportRippleAdder4Bit()
{
    // Note: Uses level 2 full adders which are combinational - should work
    testSystemVerilogExportHelper("level4_ripple_adder_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegister4Bit()
{
    testSystemVerilogExportHelper("level4_register_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportBinaryCounter4Bit()
{
    testSystemVerilogExportHelper("level4_binary_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportBusMux4Bit()
{
    testSystemVerilogExportHelper("level4_bus_mux_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportBusMux8Bit()
{
    testSystemVerilogExportHelper("level4_bus_mux_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportComparator4BitLevel4()
{
    testSystemVerilogExportHelper("level4_comparator_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportJohnsonCounter4Bit()
{
    testSystemVerilogExportHelper("level4_johnson_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRam4x1()
{
    testSystemVerilogExportHelper("level4_ram_4x1.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRam8x1()
{
    testSystemVerilogExportHelper("level4_ram_8x1.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRingCounter4Bit()
{
    testSystemVerilogExportHelper("level4_ring_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRippleAlu4Bit()
{
    testSystemVerilogExportHelper("level4_ripple_alu_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportShiftRegisterPiso()
{
    testSystemVerilogExportHelper("level4_shift_register_piso.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportShiftRegisterSipo()
{
    testSystemVerilogExportHelper("level4_shift_register_sipo.panda");
}

// Level 5 - Advanced 4-bit

void TestSystemVerilogExport::testSystemVerilogExportBarrelRotator()
{
    testSystemVerilogExportHelper("level5_barrel_rotator.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportBarrelShifter4Bit()
{
    testSystemVerilogExportHelper("level5_barrel_shifter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportClockGatedDecoder()
{
    testSystemVerilogExportHelper("level5_clock_gated_decoder.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportController4Bit()
{
    testSystemVerilogExportHelper("level5_controller_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportInstructionDecoder4Bit()
{
    testSystemVerilogExportHelper("level5_instruction_decoder_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportLoadableCounter4Bit()
{
    testSystemVerilogExportHelper("level5_loadable_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportModuloCounter4Bit()
{
    testSystemVerilogExportHelper("level5_modulo_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportProgramCounter4Bit()
{
    testSystemVerilogExportHelper("level5_program_counter_4bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegisterFile4x4()
{
    testSystemVerilogExportHelper("level5_register_file_4x4.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegisterFile8x8Level5()
{
    testSystemVerilogExportHelper("level5_register_file_8x8.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportUpDownCounter4Bit()
{
    testSystemVerilogExportHelper("level5_up_down_counter_4bit.panda");
}

// Level 6 - 8-bit subsystems

void TestSystemVerilogExport::testSystemVerilogExportRippleAdder8Bit()
{
    testSystemVerilogExportHelper("level6_ripple_adder_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportALU8Bit()
{
    testSystemVerilogExportHelper("level6_alu_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportProgramCounter8BitArithmetic()
{
    testSystemVerilogExportHelper("level6_program_counter_8bit_arithmetic.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRam8x8()
{
    testSystemVerilogExportHelper("level6_ram_8x8.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegister8Bit()
{
    testSystemVerilogExportHelper("level6_register_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegisterFile8x8Level6()
{
    testSystemVerilogExportHelper("level6_register_file_8x8.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportStackPointer8Bit()
{
    testSystemVerilogExportHelper("level6_stack_pointer_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportStackMemoryInterface()
{
    testSystemVerilogExportHelper("level6_stack_memory_interface.panda");
}

// Level 7 - 16-bit and CPU subsystems

void TestSystemVerilogExport::testSystemVerilogExportAlu16Bit()
{
    testSystemVerilogExportHelper("level7_alu_16bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportCpuProgramCounter8Bit()
{
    testSystemVerilogExportHelper("level7_cpu_program_counter_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportDataForwardingUnit()
{
    testSystemVerilogExportHelper("level7_data_forwarding_unit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportExecutionDatapath()
{
    testSystemVerilogExportHelper("level7_execution_datapath.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportFlagRegister()
{
    testSystemVerilogExportHelper("level7_flag_register.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportInstructionDecoder8Bit()
{
    testSystemVerilogExportHelper("level7_instruction_decoder_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportInstructionMemoryInterface()
{
    testSystemVerilogExportHelper("level7_instruction_memory_interface.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportInstructionRegister8Bit()
{
    testSystemVerilogExportHelper("level7_instruction_register_8bit.panda");
}

// Level 8 - CPU pipeline stages

void TestSystemVerilogExport::testSystemVerilogExportDecodeStage()
{
    testSystemVerilogExportHelper("level8_decode_stage.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportExecuteStage()
{
    testSystemVerilogExportHelper("level8_execute_stage.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportFetchStage()
{
    testSystemVerilogExportHelper("level8_fetch_stage.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMemoryStage()
{
    testSystemVerilogExportHelper("level8_memory_stage.panda");
}

// Level 9 - Full CPUs

void TestSystemVerilogExport::testSystemVerilogExportCpu16BitRisc()
{
    testSystemVerilogExportHelper("level9_cpu_16bit_risc.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportFetchStage16Bit()
{
    testSystemVerilogExportHelper("level9_fetch_stage_16bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMemoryStage16Bit()
{
    testSystemVerilogExportHelper("level9_memory_stage_16bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportMultiCycleCpu8Bit()
{
    testSystemVerilogExportHelper("level9_multi_cycle_cpu_8bit.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportRegisterFile32x16()
{
    testSystemVerilogExportHelper("level9_register_file_32x16.panda");
}

void TestSystemVerilogExport::testSystemVerilogExportSingleCycleCpu8Bit()
{
    testSystemVerilogExportHelper("level9_single_cycle_cpu_8bit.panda");
}

void TestSystemVerilogExport::testTruthTablesCompileAndSimulate()
{
#ifndef Q_OS_LINUX
    QSKIP("SystemVerilog export tests require iverilog (Linux only)");
#endif
    if (QStandardPaths::findExecutable("iverilog").isEmpty()
        || QStandardPaths::findExecutable("vvp").isEmpty()) {
        if (svToolsRequiredByCi()) {
            QFAIL("iverilog/vvp required by WIREDPANDA_REQUIRE_SV_TOOLS");
        }
        QSKIP("iverilog/vvp not available");
    }

    // Two truth tables on the same two inputs: one AND, and one with two outputs, OR and XOR.
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    auto *scene = workspace->scene();
    CircuitBuilder builder(scene);
    auto *swA = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swB = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *andTable = ElementFactory::buildElement(ElementType::TruthTable);
    auto *orXorTable = ElementFactory::buildElement(ElementType::TruthTable);
    orXorTable->setOutputSize(2);
    auto *ledAnd = ElementFactory::buildElement(ElementType::Led);
    auto *ledOr = ElementFactory::buildElement(ElementType::Led);
    auto *ledXor = ElementFactory::buildElement(ElementType::Led);
    builder.add(swA, swB, andTable, orXorTable, ledAnd, ledOr, ledXor);
    swA->setLabel("A");
    swB->setLabel("B");
    ledAnd->setLabel("ANDOUT");
    ledOr->setLabel("OROUT");
    ledXor->setLabel("XOROUT");
    for (auto *table : {andTable, orXorTable}) {
        builder.connect(swA, 0, table, 0);
        builder.connect(swB, 0, table, 1);
    }
    builder.connect(andTable, 0, ledAnd, 0);
    builder.connect(orXorTable, 0, ledOr, 0);
    builder.connect(orXorTable, 1, ledXor, 0);
    // Row r is the inputs read as a number; output k's rows start at bit 256 * k.
    QBitArray andBits = andTable->param<QBitArray>(ParamId::Table);
    andBits.setBit(3, true);
    andTable->setParam(ParamId::Table, andBits);
    QBitArray orXorBits = orXorTable->param<QBitArray>(ParamId::Table);
    for (const int row : {1, 2, 3}) {
        orXorBits.setBit(row, true);
    }
    for (const int row : {1, 2}) {
        orXorBits.setBit(256 + row, true);
    }
    orXorTable->setParam(ParamId::Table, orXorBits);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString svPath = dir.filePath("truth_tables.sv");
    SystemVerilogCodeGen generator(svPath, scene->elements());
    generator.generate();
    QFile svFile(svPath);
    QVERIFY(svFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString sv = QString::fromUtf8(svFile.readAll());
    svFile.close();

    // Resolve the generated port names from the module header by the labels they carry.
    const auto portNamed = [&sv](const QString &direction, const QString &label) {
        const QRegularExpression re(QString(R"(%1\s+(\w*%2\w*))").arg(direction, label),
                                    QRegularExpression::CaseInsensitiveOption);
        return re.match(sv).captured(1);
    };
    const QString a = portNamed("input", "A");
    const QString b = portNamed("input", "B");
    const QString andOut = portNamed("output", "ANDOUT");
    const QString orOut = portNamed("output", "OROUT");
    const QString xorOut = portNamed("output", "XOROUT");
    QVERIFY2(!a.isEmpty() && !b.isEmpty() && !andOut.isEmpty() && !orOut.isEmpty() && !xorOut.isEmpty(),
             qPrintable(QString("unexpected module interface:\n%1").arg(sv)));

    QString tb;
    QTextStream ts(&tb);
    ts << "`timescale 1ns/1ps\n"
       << "module tb;\n"
       << "    reg " << a << ", " << b << ";\n"
       << "    wire " << andOut << ", " << orOut << ", " << xorOut << ";\n"
       << "    integer errors = 0;\n"
       << "    integer row;\n"
       << "    truth_tables dut(." << a << "(" << a << "), ." << b << "(" << b << "), ." << andOut << "(" << andOut
       << "), ." << orOut << "(" << orOut << "), ." << xorOut << "(" << xorOut << "));\n"
       << "    initial begin\n"
       << "        for (row = 0; row < 4; row = row + 1) begin\n"
       << "            {" << a << ", " << b << "} = row[1:0]; #5;\n"
       << "            if (" << andOut << " !== (" << a << " & " << b << ") || " << orOut << " !== (" << a << " | " << b
       << ") || " << xorOut << " !== (" << a << " ^ " << b << ")) begin\n"
       << "                errors = errors + 1;\n"
       << "                $display(\"FAIL row %0d: and %b or %b xor %b\", row, " << andOut << ", " << orOut << ", "
       << xorOut << ");\n"
       << "            end\n"
       << "        end\n"
       << "        if (errors == 0) $display(\"PASS\"); else $display(\"FAILED %0d\", errors);\n"
       << "        $finish;\n"
       << "    end\n"
       << "endmodule\n";
    ts.flush();

    const QString tbPath = dir.filePath("tb.sv");
    QFile tbFile(tbPath);
    QVERIFY(tbFile.open(QIODevice::WriteOnly | QIODevice::Text));
    QTextStream(&tbFile) << tb;
    tbFile.close();

    const QString simOut = dir.filePath("sim.out");
    QProcess compile;
    compile.setProcessChannelMode(QProcess::MergedChannels);
    compile.start("iverilog", {"-g2012", "-o", simOut, tbPath, svPath});
    QVERIFY2(compile.waitForFinished(30000), "iverilog timed out");
    QVERIFY2(compile.exitCode() == 0,
             qPrintable(QString("the exported truth tables did not compile:\n%1\n--- sv ---\n%2")
                            .arg(QString::fromUtf8(compile.readAll()), sv)));

    QProcess run;
    run.start(simOut, {});
    QVERIFY2(run.waitForFinished(30000), "vvp timed out");
    const QString out = QString::fromUtf8(run.readAllStandardOutput());
    QVERIFY2(out.contains("PASS") && !out.contains("FAIL"),
             qPrintable(QString("the exported truth tables compute the wrong rows:\n%1\n--- sv ---\n%2").arg(out, sv)));
}

void TestSystemVerilogExport::testTopLevelFeedbackLatchHoldsStateInExport()
{
#ifndef Q_OS_LINUX
    QSKIP("SystemVerilog export tests require iverilog (Linux only)");
#endif
    if (QStandardPaths::findExecutable("iverilog").isEmpty()
        || QStandardPaths::findExecutable("vvp").isEmpty()) {
        if (svToolsRequiredByCi()) {
            QFAIL("iverilog/vvp required by WIREDPANDA_REQUIRE_SV_TOOLS");
        }
        QSKIP("iverilog/vvp not available");
    }

    // A cross-coupled NAND SR latch drawn at TOP LEVEL -- no IC anywhere in the scene.
    // Active-low: nS=0 sets, nR=0 resets, both high holds.
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    auto *scene = workspace->scene();
    CircuitBuilder builder(scene);

    auto *swS = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *swR = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *nandQ = ElementFactory::buildElement(ElementType::Nand);
    auto *nandQBar = ElementFactory::buildElement(ElementType::Nand);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    builder.add(swS, swR, nandQ, nandQBar, led);
    swS->setLabel("NS");
    swR->setLabel("NR");

    builder.connect(swS, 0, nandQ, 0);        // nS -> NAND_Q
    builder.connect(nandQBar, 0, nandQ, 1);   // ~Q -> NAND_Q   (feedback)
    builder.connect(swR, 0, nandQBar, 1);     // nR -> NAND_QBAR
    builder.connect(nandQ, 0, nandQBar, 0);   //  Q -> NAND_QBAR (feedback)
    builder.connect(nandQ, 0, led, 0);

    Simulation *sim = builder.initSimulation();
    QVERIFY(sim != nullptr);
    QVERIFY2(sim->isInFeedbackLoop(nandQ), "precondition: the engine must see this as a loop");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString svPath = dir.filePath("toplevel_latch.sv");
    QVector<Element *> elements = scene->elements();
    SystemVerilogCodeGen generator(svPath, elements);
    generator.generate();
    QVERIFY(QFile::exists(svPath));

    QFile svFile(svPath);
    QVERIFY(svFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString sv = QString::fromUtf8(svFile.readAll());
    svFile.close();

    // Resolve the generated port names from the module header rather than guessing.
    const QRegularExpression inRe(QStringLiteral(R"(input\s+(\w+))"));
    const QRegularExpression outRe(QStringLiteral(R"(output\s+(\w+))"));
    QStringList inputs;
    auto it = inRe.globalMatch(sv);
    while (it.hasNext()) { inputs << it.next().captured(1); }
    const auto outMatch = outRe.match(sv);
    QVERIFY2(inputs.size() == 2 && outMatch.hasMatch(),
             qPrintable(QString("unexpected module interface:\n%1").arg(sv)));
    const QString nS = inputs.at(0);
    const QString nR = inputs.at(1);
    const QString q = outMatch.captured(1);

    // Drive the latch: set, hold, reset, hold. The hold steps are the whole point -- a module
    // whose feedback was folded to a constant has no memory and cannot pass them.
    QString tb;
    QTextStream ts(&tb);
    ts << "`timescale 1ns/1ps\n"
       << "module tb;\n"
       << "    reg " << nS << ", " << nR << ";\n"
       << "    wire " << q << ";\n"
       << "    integer errors = 0;\n"
       << "    toplevel_latch dut(." << nS << "(" << nS << "), ." << nR << "(" << nR << "), ."
       << q << "(" << q << "));\n"
       << "    task chk(input exp, input [63:0] tag);\n"
       << "        begin if (" << q << " !== exp) begin errors = errors + 1;"
       << " $display(\"FAIL %0s: got %b want %b\", tag, " << q << ", exp); end end\n"
       << "    endtask\n"
       << "    initial begin\n"
       << "        " << nS << " = 1; " << nR << " = 1; #5;\n"
       << "        " << nS << " = 0; " << nR << " = 1; #5; chk(1'b1, \"set\");\n"
       << "        " << nS << " = 1; " << nR << " = 1; #5; chk(1'b1, \"hold1\");\n"
       << "        " << nS << " = 1; " << nR << " = 0; #5; chk(1'b0, \"reset\");\n"
       << "        " << nS << " = 1; " << nR << " = 1; #5; chk(1'b0, \"hold0\");\n"
       << "        if (errors == 0) $display(\"PASS\"); else $display(\"FAILED %0d\", errors);\n"
       << "        $finish;\n"
       << "    end\n"
       << "endmodule\n";
    ts.flush();

    const QString tbPath = dir.filePath("tb.sv");
    QFile tbFile(tbPath);
    QVERIFY(tbFile.open(QIODevice::WriteOnly | QIODevice::Text));
    QTextStream(&tbFile) << tb;
    tbFile.close();

    const QString simOut = dir.filePath("sim.out");
    QProcess compile;
    compile.setProcessChannelMode(QProcess::MergedChannels);
    compile.start("iverilog", {"-g2012", "-o", simOut, tbPath, svPath});
    QVERIFY2(compile.waitForFinished(30000), "iverilog timed out");
    QVERIFY2(compile.exitCode() == 0,
             qPrintable(QString("generated top-level module did not compile:\n%1\n--- sv ---\n%2")
                            .arg(QString::fromUtf8(compile.readAll()), sv)));

    QProcess run;
    run.start(simOut, {});
    QVERIFY2(run.waitForFinished(30000), "vvp timed out");
    const QString out = QString::fromUtf8(run.readAllStandardOutput());

    QVERIFY2(out.contains("PASS") && !out.contains("FAIL"),
             qPrintable(QString("the exported top-level latch does not hold state:\n%1\n--- sv ---\n%2")
                            .arg(out, sv)));
}
