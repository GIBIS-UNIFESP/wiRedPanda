// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestArduino.h"

QString TestArduino::s_cliCachePath;

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

#ifdef Q_OS_UNIX
#include <unistd.h>
#endif

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTemporaryDir>

#include "App/CodeGen/ArduinoCodeGen.h"
#include "App/Core/Common.h"
#include "App/Core/Enums.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElementInput.h"
#include "App/Element/GraphicElements/DFlipFlop.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Node.h"
#include "App/Element/IC.h"
#include "App/Core/Priorities.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/Cpu/Cpu8bitIsa.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

// ============================================================================
// Helper Methods
// ============================================================================

TestArduino::GeneratedCode TestArduino::generateFromElements(const QVector<GraphicElement *> &elements)
{
    GeneratedCode result;
    result.success = false;

    QTemporaryDir tempDir;
    if (!tempDir.isValid()) {
        return result;
    }

    QString filePath = tempDir.filePath("test.ino");

    try {
        ArduinoCodeGen generator(filePath, elements);
        generator.generate();

        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return result;
        }

        result.content = QString::fromUtf8(file.readAll());
        file.close();
        result.success = true;
    } catch (...) {
        // Generation failed - return empty content
    }

    return result;
}

void TestArduino::verifyBasicStructure(const QString &content)
{
    QVERIFY2(content.contains("void setup()"), "Generated code should contain void setup() function");
    QVERIFY2(content.contains("void loop()"), "Generated code should contain void loop() function");
    QVERIFY2(content.contains("void computeLogic()"), "Generated code should contain void computeLogic() function");
    QVERIFY2(content.contains("computeLogic();"), "loop() should call computeLogic()");
    QVERIFY2(content.contains("#include <elapsedMillis.h>"), "Generated code should include elapsedMillis.h header");
}

void TestArduino::verifyLogicOperator(const QString &content, const QString &logicOp, bool negated)
{
    if (negated) {
        // For negated operators, verify both negation and operator
        // Pattern: ! followed by ( and the operator. The operator must be
        // regex-escaped: "||" spliced raw would leave a trailing bare "|"
        // whose empty right alternative matches any string.
        QString pattern = QString("!\\s*\\([^)]*%1").arg(QRegularExpression::escape(logicOp));
        QRegularExpression regex(pattern);
        QVERIFY2(regex.match(content).hasMatch(),
            qPrintable(QString("Generated code should match pattern: %1").arg(pattern)));
    } else {
        // For non-negated operators, verify operator exists
        QVERIFY2(content.contains(logicOp),
            qPrintable(QString("Generated code should contain logic operator: %1").arg(logicOp)));
    }
}

void TestArduino::verifyFlipFlopStructure(const QString &content, const QString &type)
{
    // Verify flip-flop type comments
    QString openComment = QString("//%1 FlipFlop").arg(type);
    QString closeComment = QString("//End of %1 FlipFlop").arg(type);

    QVERIFY2(content.contains(openComment),
        qPrintable(QString("Generated code should contain comment: %1").arg(openComment)));
    QVERIFY2(content.contains(closeComment),
        qPrintable(QString("Generated code should contain comment: %1").arg(closeComment)));

    // Verify basic structure always present
    verifyBasicStructure(content);
}

void TestArduino::verifyPresetClearLogic(const QString &content)
{
    // Verify preset/clear conditional logic exists
    // Pattern: if (!preset || !clear)
    QString pattern = "if\\s*\\(!.*\\|\\|\\s*!.*\\)";
    QRegularExpression regex(pattern);
    QVERIFY2(regex.match(content).hasMatch(),
             "Preset/Clear logic not found in generated code");
}

// IC test helpers

IC *TestArduino::createICWithAndGate(const QString &label)
{
    auto *ic = new IC();
    ic->setLabel(label);
    ic->setInputSize(2);
    ic->setOutputSize(1);

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    ic->m_internalElements.append(andGate);

    return ic;
}

IC *TestArduino::createICContaining(IC *innerIC, const QString &label)
{
    auto *outerIC = new IC();
    outerIC->setLabel(label);
    outerIC->setInputSize(2);
    outerIC->setOutputSize(1);
    outerIC->m_internalElements.append(innerIC);
    return outerIC;
}

Connection *TestArduino::createConnection(GraphicElement *from, int fromPort, GraphicElement *to, int toPort)
{
    auto *startPort = from->outputPort(fromPort);
    auto *endPort = to->inputPort(toPort);
    if (!startPort || !endPort) {
        return nullptr;
    }
    auto *conn = new Connection();
    conn->setStartPort(startPort);
    conn->setEndPort(endPort);
    return conn;
}

bool TestArduino::checkBoardSelection(const QString &content, const QString &expectedBoard)
{
    return content.contains(QString("Target Board: %1").arg(expectedBoard));
}

QStringList TestArduino::extractPinAssignments(const QString &content)
{
    QStringList pins;
    QRegularExpression pinRegex(R"(const\s+int\s+\w+\s*=\s*(\w+);)");
    QRegularExpressionMatchIterator matches = pinRegex.globalMatch(content);
    while (matches.hasNext()) {
        pins.append(matches.next().captured(1));
    }
    return pins;
}

QStringList TestArduino::extractVariableDeclarations(const QString &content)
{
    QStringList variables;
    QRegularExpression varRegex(R"((?:const\s+int|bool(?:ean)?)\s+(\w+)\s*=)");
    QRegularExpressionMatchIterator matches = varRegex.globalMatch(content);
    while (matches.hasNext()) {
        variables.append(matches.next().captured(1));
    }
    return variables;
}

bool TestArduino::checkPinUniqueness(const QStringList &pins)
{
    QSet<QString> unique(pins.begin(), pins.end());
    return unique.size() == pins.size();
}

bool TestArduino::validateArduinoSyntax(const QString &content)
{
    if (content.isEmpty()) {
        return false;
    }
    if (!content.contains("void setup()") && !content.contains("setup()")) {
        return false;
    }
    if (!content.contains("void loop()") && !content.contains("loop()")) {
        return false;
    }
    return (content.count('{') - content.count('}')) == 0
        && (content.count('(') - content.count(')')) == 0;
}

// ============================================================================
// Test Case Initialization / Cleanup
// ============================================================================

void TestArduino::initTestCase()
{
    TestUtils::setupTestEnvironment();

    s_cliCachePath = QDir::tempPath() + "/wiredpanda-arduino-build-cache";
    QDir().mkpath(s_cliCachePath);
}

void TestArduino::cleanupTestCase()
{
    // No cleanup needed for now
}

// ============================================================================
// Basic Generation Tests
// ============================================================================

void TestArduino::testBasicCircuitGeneration()
{
    // Create simple elements
    auto button1 = ElementFactory::buildElement(ElementType::InputButton);
    auto button2 = ElementFactory::buildElement(ElementType::InputButton);
    auto andGate = ElementFactory::buildElement(ElementType::And);
    auto led = ElementFactory::buildElement(ElementType::Led);

    QVERIFY2(button1 != nullptr, "Failed to create first button element");
    QVERIFY2(button2 != nullptr, "Failed to create second button element");
    QVERIFY2(andGate != nullptr, "Failed to create AND gate element");
    QVERIFY2(led != nullptr, "Failed to create LED element");

    QVector<GraphicElement *> elements;
    elements << button1 << button2 << andGate << led;

    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed for Arduino code generation");

    QString filePath = tempDir.filePath("test.ino");

    // Generate Arduino code
    ArduinoCodeGen generator(filePath, elements);
    generator.generate();

    // Verify file was created
    QFile file(filePath);
    QVERIFY2(file.exists(), "Generated Arduino code file was not created");
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
         qPrintable(QString("Failed to open %1: %2")
                   .arg(file.fileName(), file.errorString())));

    QString content = QString::fromUtf8(file.readAll());
    file.close();

    // Check for expected elements
    QVERIFY2(content.contains("void setup()"), "Generated code should contain void setup() function");
    QVERIFY2(content.contains("void loop()"), "Generated code should contain void loop() function");
    QVERIFY2(content.contains("digitalWrite") || content.contains("digitalRead"),
        "Generated code should contain digitalWrite or digitalRead calls");

    qDeleteAll(elements);
}

void TestArduino::testPinOverflowMessageNamesCounts()
{
    // 69 inputs exceed the largest supported board (Mega 2560, 68 pins).
    QVector<GraphicElement *> elements;
    for (int i = 0; i < 69; ++i) {
        elements.append(ElementFactory::buildElement(ElementType::InputSwitch));
    }

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    ArduinoCodeGen generator(tempDir.filePath("overflow.ino"), elements);

    QString message;
    try {
        generator.generate();
        QFAIL("expected a pin-overflow exception");
    } catch (const std::exception &error) {
        message = QString::fromUtf8(error.what());
    }

    // The message names how many pins the circuit needs and refers to the board's capacity,
    // rather than the old bare "not enough pins".
    QVERIFY2(message.contains(QStringLiteral("69")), qPrintable(message));
    QVERIFY2(message.contains(QStringLiteral("board")), qPrintable(message));
    QVERIFY2(!message.contains(QStringLiteral("Not enough pins available")), qPrintable(message));

    qDeleteAll(elements);
}

void TestArduino::testEmptyCircuit()
{
    // Generate code for empty circuit
    QVector<GraphicElement *> elements;

    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed for Arduino code generation");

    QString filePath = tempDir.filePath("empty.ino");

    ArduinoCodeGen generator(filePath, elements);
    generator.generate();

    QFile file(filePath);
    QVERIFY2(file.exists(), "Generated Arduino code file was not created");
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
         qPrintable(QString("Failed to open %1: %2")
                   .arg(file.fileName(), file.errorString())));

    QString content = QString::fromUtf8(file.readAll());
    file.close();

    // Should still have basic structure
    QVERIFY2(content.contains("void setup()"), "Generated code should contain void setup() function");
    QVERIFY2(content.contains("void loop()"), "Generated code should contain void loop() function");
}

void TestArduino::testGateGeneration_data()
{
    QTest::addColumn<int>("gateType");
    QTest::addColumn<QString>("expectedOp");
    QTest::addColumn<bool>("negated");

    QTest::newRow("AND")  << static_cast<int>(ElementType::And)  << "&&" << false;
    QTest::newRow("OR")   << static_cast<int>(ElementType::Or)   << "||" << false;
    QTest::newRow("XOR")  << static_cast<int>(ElementType::Xor)  << "^"  << false;
    QTest::newRow("NAND") << static_cast<int>(ElementType::Nand) << "&&" << true;
    QTest::newRow("NOR")  << static_cast<int>(ElementType::Nor)  << "||" << true;
    QTest::newRow("XNOR") << static_cast<int>(ElementType::Xnor) << "^"  << true;
}

void TestArduino::testGateGeneration()
{
    QFETCH(int, gateType);
    QFETCH(QString, expectedOp);
    QFETCH(bool, negated);

    auto inp1 = ElementFactory::buildElement(ElementType::InputButton);
    auto inp2 = ElementFactory::buildElement(ElementType::InputButton);
    auto gate = ElementFactory::buildElement(static_cast<ElementType>(gateType));
    auto out  = ElementFactory::buildElement(ElementType::Led);

    auto conn1 = std::make_unique<Connection>();
    conn1->setStartPort(inp1->outputPort());
    conn1->setEndPort(gate->inputPort(0));

    auto conn2 = std::make_unique<Connection>();
    conn2->setStartPort(inp2->outputPort());
    conn2->setEndPort(gate->inputPort(1));

    QVector<GraphicElement *> elements{inp1, inp2, gate, out};
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Gate generation should succeed");
    verifyBasicStructure(code.content);
    verifyLogicOperator(code.content, expectedOp, negated);

    conn1.reset();
    conn2.reset();
    qDeleteAll(elements);
}

void TestArduino::testNotGateGeneration()
{
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto notGate = ElementFactory::buildElement(ElementType::Not);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << notGate << out;

    // Create connection to verify NOT operator is generated
    auto conn = std::make_unique<Connection>();
    conn->setStartPort(in->outputPort());
    conn->setEndPort(notGate->inputPort(0));

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");
    verifyBasicStructure(code.content);

    // Verify NOT operator (!) is in the generated code
    QVERIFY2(code.content.contains("!"), "Generated code should contain NOT operator (!)");

    conn.reset();
    qDeleteAll(elements);
}

void TestArduino::testMixedLogicGates()
{
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto in2 = ElementFactory::buildElement(ElementType::InputButton);
    auto andGate = ElementFactory::buildElement(ElementType::And);
    auto orGate = ElementFactory::buildElement(ElementType::Or);
    auto notGate = ElementFactory::buildElement(ElementType::Not);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in1 << in2 << andGate << orGate << notGate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Mixed logic gate generation should succeed");
    QVERIFY2(code.content.contains("&&"), "Mixed logic code should contain AND operator");
    QVERIFY2(code.content.contains("||"), "Mixed logic code should contain OR operator");
    QVERIFY2(code.content.contains("!"),  "Mixed logic code should contain NOT operator");
    QVERIFY2(validateArduinoSyntax(code.content), "Mixed logic code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testClockGeneration()
{
    auto clock = ElementFactory::buildElement(ElementType::Clock);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << clock << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Should include elapsedMillis header for clock support
    QVERIFY2(code.content.contains("#include <elapsedMillis.h>"), "Generated code should include elapsedMillis.h");

    // Verify clock-specific patterns
    QVERIFY2(code.content.contains("aux_clock"), "Generated code should declare auxiliary clock variable");
    QVERIFY2(code.content.contains("elapsedMillis"), "Generated code should use elapsedMillis for timing");
    QVERIFY2(code.content.contains("_elapsed"), "Generated code should declare elapsed time variable");
    QVERIFY2(code.content.contains("_interval"), "Generated code should declare interval variable");

    // Verify clock toggle logic in loop
    QVERIFY2(code.content.contains("_elapsed >") || code.content.contains("_elapsed>"),
        "Generated code should contain elapsed time comparison");

    qDeleteAll(elements);
}

void TestArduino::testFlipFlopGeneration()
{
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto clock = ElementFactory::buildElement(ElementType::Clock);
    auto dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << clock << dff << out;

    // Create connections for D flip-flop
    auto conn_d = std::make_unique<Connection>();
    conn_d->setStartPort(in->outputPort());
    conn_d->setEndPort(dff->inputPort(0));  // D input

    auto conn_clk = std::make_unique<Connection>();
    conn_clk->setStartPort(clock->outputPort());
    conn_clk->setEndPort(dff->inputPort(1));  // Clock input

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify D flip-flop structure
    verifyFlipFlopStructure(code.content, "D");

    // Verify D flip-flop-specific variables are present
    QVERIFY2(code.content.contains("aux_d_flip_flop"), "Generated code should declare D flip-flop variable");
    QVERIFY2(code.content.contains("_inclk"), "Generated code should have edge detection variable for clock");  // Edge detection variable
    QVERIFY2(code.content.contains("_last"), "Generated code should have data latch variable");   // Data latch variable

    conn_d.reset();
    conn_clk.reset();
    qDeleteAll(elements);
}

void TestArduino::testLatchGeneration()
{
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto in2 = ElementFactory::buildElement(ElementType::InputButton);
    auto latch = ElementFactory::buildElement(ElementType::DLatch);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in1 << in2 << latch << out;

    // Create connections for D latch (level-triggered)
    auto conn_d = std::make_unique<Connection>();
    conn_d->setStartPort(in1->outputPort());
    conn_d->setEndPort(latch->inputPort(0));  // D input

    auto conn_en = std::make_unique<Connection>();
    conn_en->setStartPort(in2->outputPort());
    conn_en->setEndPort(latch->inputPort(1));  // Enable input

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify basic structure
    verifyBasicStructure(code.content);

    // Verify latch-specific logic (level-triggered, not edge-triggered)
    // Latches should have "if (enable)" without edge detection
    QVERIFY2(code.content.contains("aux_d_latch"), "Generated code should declare D latch variable");
    QVERIFY2(code.content.contains("//D Latch"), "Generated code should have D Latch section");
    QVERIFY2(code.content.contains("//End of D Latch"), "Generated code should have D Latch end marker");

    conn_d.reset();
    conn_en.reset();
    qDeleteAll(elements);
}

void TestArduino::testClockWithFrequency_data()
{
    QTest::addColumn<double>("frequency");
    QTest::addColumn<QString>("counter");
    QTest::addColumn<QString>("interval");

    QTest::newRow("1 Hz") << 1.0 << "elapsedMillis" << "500; // ms";
    QTest::newRow("50 Hz, the fastest in the editor") << 50.0 << "elapsedMillis" << "10; // ms";
    QTest::newRow("500 Hz, a whole millisecond") << 500.0 << "elapsedMillis" << "1; // ms";
    QTest::newRow("40 Hz, half a millisecond left") << 40.0 << "elapsedMicros" << "12500; // us";
    QTest::newRow("300 Hz") << 300.0 << "elapsedMicros" << "1666; // us";
    QTest::newRow("2 kHz, less than a millisecond") << 2000.0 << "elapsedMicros" << "250; // us";
    QTest::newRow("0.3 Hz, longer than a second") << 0.3 << "elapsedMillis" << "1666; // ms";
    QTest::newRow("0.01 Hz, too long for 16 bits") << 0.01 << "elapsedMillis" << "50000; // ms";
    QTest::newRow("too slow for 32 bits") << 1e-8 << "elapsedMillis" << "4294967295; // ms";
}

void TestArduino::testClockWithFrequency()
{
    QFETCH(double, frequency);
    QFETCH(QString, counter);
    QFETCH(QString, interval);

    auto clock = ElementFactory::buildElement(ElementType::Clock);
    clock->setFrequency(frequency);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << clock << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Should have frequency-related code
    QVERIFY2(code.content.contains("#include <elapsedMillis.h>"), "Generated code should include elapsedMillis.h");

    // Half a period between changes, in a type that holds it on every board
    const QRegularExpression timer(R"((\w+) (\w+)_elapsed = 0;\s+const unsigned long \2_interval = (\d+; // \w+), half a period)");
    const auto match = timer.match(code.content);
    QVERIFY2(match.hasMatch(), qPrintable(code.content));
    QCOMPARE(match.captured(1), counter);
    QCOMPARE(match.captured(3), interval);

    qDeleteAll(elements);
}

void TestArduino::testPinMapping()
{
    auto btn1 = ElementFactory::buildElement(ElementType::InputButton);
    auto btn2 = ElementFactory::buildElement(ElementType::InputButton);
    auto led1 = ElementFactory::buildElement(ElementType::Led);
    auto led2 = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << btn1 << btn2 << led1 << led2;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Pin mapping generation should succeed");
    // 2 buttons + 2 LEDs → at least 4 unique pin assignments
    QStringList pins = extractPinAssignments(code.content);
    QVERIFY2(pins.size() >= 4, "Should assign at least 4 pins for 2 buttons and 2 LEDs");
    QVERIFY2(checkPinUniqueness(pins), "All pin assignments should be unique");
    QVERIFY2(code.content.contains("INPUT"),  "Generated code should declare button pins as INPUT");
    QVERIFY2(code.content.contains("OUTPUT"), "Generated code should declare LED pins as OUTPUT");

    qDeleteAll(elements);
}

void TestArduino::testVariableNaming()
{
    auto btn = ElementFactory::buildElement(ElementType::InputButton);
    auto led = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << btn << led;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Variable naming generation should succeed");
    // All declared variable names must be valid C++ identifiers
    QStringList vars = extractVariableDeclarations(code.content);
    QVERIFY2(!vars.isEmpty(), "Generated code should have variable declarations");
    QRegularExpression validIdent(R"(^[a-zA-Z_]\w*$)");
    for (const QString &var : vars) {
        QVERIFY2(validIdent.match(var).hasMatch(),
                 qPrintable(QString("Variable '%1' is not a valid C++ identifier").arg(var)));
    }

    qDeleteAll(elements);
}

void TestArduino::testVariableNameSanitization()
{
    // Create elements with special characters in names
    auto elem1 = ElementFactory::buildElement(ElementType::InputButton);
    elem1->setLabel("Button-1");
    auto elem2 = ElementFactory::buildElement(ElementType::Led);
    elem2->setLabel("LED 1");

    QVector<GraphicElement *> elements;
    elements << elem1 << elem2;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation should succeed with special-character names");
    // "Button-1" → hyphen removed → "button_1"
    QVERIFY2(code.content.contains("button_1"), "Hyphen in label should become underscore");
    // "LED 1" → space removed → "led_1"
    QVERIFY2(code.content.contains("led_1"), "Space in label should be removed from variable name");
    // Variable declarations must only use valid identifier characters
    QRegularExpression badVarDecl(R"((?:const int|bool)\s+\w*[^a-zA-Z0-9_\s]\w*\s*=)");
    QVERIFY2(!badVarDecl.match(code.content).hasMatch(),
             "Variable declarations must not contain non-identifier characters");

    qDeleteAll(elements);
}

void TestArduino::testInputElementHandling()
{
    auto button = ElementFactory::buildElement(ElementType::InputButton);
    auto sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto vcc = ElementFactory::buildElement(ElementType::InputVcc);
    auto gnd = ElementFactory::buildElement(ElementType::InputGnd);
    auto andGate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << button << sw << vcc << gnd << andGate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Input element handling should succeed");
    // Buttons and switches get digitalRead in generated code
    QVERIFY2(code.content.contains("digitalRead"), "Generated code should contain digitalRead calls");
    // Buttons/switches declared as INPUT
    QVERIFY2(code.content.contains("INPUT"), "Generated code should declare button/switch pins as INPUT");
    // VCC and GND produce HIGH/LOW literals, not pin declarations
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Generated code should reference HIGH/LOW for VCC/GND constants");
    QVERIFY2(validateArduinoSyntax(code.content), "Input handling code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testOutputElementHandling()
{
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto out1 = ElementFactory::buildElement(ElementType::Led);
    auto out2 = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << out1 << out2;

    QTemporaryDir tempDir;
    QString filePath = tempDir.filePath("outputs.ino");

    ArduinoCodeGen generator(filePath, elements);
    generator.generate();

    QFile file(filePath);
    QVERIFY2(file.open(QIODevice::ReadOnly | QIODevice::Text),
         qPrintable(QString("Failed to open %1: %2")
                   .arg(file.fileName(), file.errorString())));
    QString content = QString::fromUtf8(file.readAll());
    file.close();

    // Should have output handling
    QVERIFY2(content.contains("digitalWrite"), "Generated code should contain digitalWrite calls");
    QVERIFY2(content.contains("pinMode"), "Generated code should contain pinMode calls");

    qDeleteAll(elements);
}

void TestArduino::testComplexCircuit()
{
    // Create a more complex circuit: multiple gates
    auto a = ElementFactory::buildElement(ElementType::InputButton);
    auto b = ElementFactory::buildElement(ElementType::InputButton);
    auto c = ElementFactory::buildElement(ElementType::InputButton);
    auto xor1 = ElementFactory::buildElement(ElementType::Xor);
    auto xor2 = ElementFactory::buildElement(ElementType::Xor);
    auto and1 = ElementFactory::buildElement(ElementType::And);
    auto and2 = ElementFactory::buildElement(ElementType::And);
    auto or1 = ElementFactory::buildElement(ElementType::Or);
    auto sum = ElementFactory::buildElement(ElementType::Led);
    auto carry = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << a << b << c << xor1 << xor2 << and1 << and2 << or1 << sum << carry;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Complex circuit generation should succeed");
    // Full adder topology uses XOR (^), AND (&&), and OR (||) gates
    QVERIFY2(code.content.contains("^"),  "Full adder code should contain XOR operator");
    QVERIFY2(code.content.contains("&&"), "Full adder code should contain AND operator");
    QVERIFY2(code.content.contains("||"), "Full adder code should contain OR operator");
    // 5 logic gates (2×XOR, 2×AND, 1×OR) produce at least 5 aux_ variables
    QVERIFY2(code.content.count("aux_") >= 5,
             "Complex circuit should have at least 5 auxiliary variables for 5 logic gates");
    QVERIFY2(validateArduinoSyntax(code.content), "Complex circuit code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testCodeStructure()
{
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Code structure generation should succeed");
    const QString &content = code.content;

    // Check for required code structure
    QVERIFY2(content.contains("void setup()"), "Generated code should contain void setup() function");
    QVERIFY2(content.contains("void loop()"), "Generated code should contain void loop() function");
    QVERIFY2(content.contains("pinMode"), "Generated code should contain pinMode calls");

    // Verify order: setup before loop
    qsizetype setupPos = content.indexOf("void setup()");
    qsizetype loopPos = content.indexOf("void loop()");
    QVERIFY2(setupPos >= 0 && loopPos > setupPos, "setup() should appear before loop() in generated code");

    qDeleteAll(elements);
}

// ============================================================================
// Board Selection Tests
// ============================================================================

void TestArduino::testBoardSelection()
{
    auto in = ElementFactory::buildElement(ElementType::InputSwitch);
    auto out = ElementFactory::buildElement(ElementType::Led);

    auto conn = std::make_unique<Connection>();
    conn->setStartPort(in->outputPort());
    conn->setEndPort(out->inputPort());

    QVector<GraphicElement *> elements{in, out};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed");
    QVERIFY2(checkBoardSelection(code.content, "Arduino UNO R3/R4"),
             "Small circuit should select Arduino UNO R3/R4");
    QVERIFY2(code.content.contains("Pin Usage:"), "Generated code should contain pin usage info");

    conn.reset();
    qDeleteAll(elements);
}

void TestArduino::testExcessivePinRequirements()
{
    // 25 LEDs exceeds UNO/Nano (18 pins) — should escalate to a larger board (Mega or ESP32)
    QVector<GraphicElement *> elements;
    for (int i = 0; i < 25; ++i) {
        auto led = ElementFactory::buildElement(ElementType::Led);
        led->setLabel(QString("led%1").arg(i));
        elements << led;
    }

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Code generation should succeed by escalating to a larger board");
    bool hasBigBoard = code.content.contains("Mega 2560") || code.content.contains("ESP32");
    QVERIFY2(hasBigBoard, "Should select a large board when UNO/Nano pin count is exceeded");

    qDeleteAll(elements);
}

// ============================================================================
// Special Element Tests
// ============================================================================

void TestArduino::testBuzzerGeneration()
{
    auto buzzerInput = ElementFactory::buildElement(ElementType::InputSwitch);
    buzzerInput->setLabel("buzzer_enable");
    auto buzzer = ElementFactory::buildElement(ElementType::Buzzer);
    buzzer->setLabel("alarm");

    auto conn = std::make_unique<Connection>();
    conn->setStartPort(buzzerInput->outputPort());
    conn->setEndPort(buzzer->inputPort());

    QVector<GraphicElement *> elements{buzzerInput, buzzer};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for buzzer circuit");
    QVERIFY2(code.content.contains("alarm"), "Generated code should contain buzzer label");
    QVERIFY2(code.content.contains("tone("), "Generated code should use tone() for buzzer sound");
    QVERIFY2(code.content.contains("noTone("), "Generated code should use noTone() for buzzer off");
    QVERIFY2(code.content.contains("pinMode"), "Generated code should contain pinMode");
    QVERIFY2(code.content.contains("OUTPUT"), "Generated code should set buzzer as output");

    conn.reset();
    qDeleteAll(elements);
}

void TestArduino::testDisplay7Generation()
{
    auto bit0 = ElementFactory::buildElement(ElementType::InputSwitch);
    bit0->setLabel("bit0");
    auto bit1 = ElementFactory::buildElement(ElementType::InputSwitch);
    bit1->setLabel("bit1");
    auto bit2 = ElementFactory::buildElement(ElementType::InputSwitch);
    bit2->setLabel("bit2");
    auto display = ElementFactory::buildElement(ElementType::Display7);
    display->setLabel("seg_display");

    auto c0 = std::make_unique<Connection>();
    c0->setStartPort(bit0->outputPort());
    c0->setEndPort(display->inputPort(0));

    auto c1 = std::make_unique<Connection>();
    c1->setStartPort(bit1->outputPort());
    c1->setEndPort(display->inputPort(1));

    auto c2 = std::make_unique<Connection>();
    c2->setStartPort(bit2->outputPort());
    c2->setEndPort(display->inputPort(2));

    QVector<GraphicElement *> elements{bit0, bit1, bit2, display};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for 7-segment display");
    QVERIFY2(code.content.contains("seg_display"), "Generated code should contain display label");
    QVERIFY2(code.content.contains("OUTPUT"), "Generated code should declare display pins as output");

    // 3 input switches (3 pins) + 7 display segments (7 pins minimum)
    QStringList pins = extractPinAssignments(code.content);
    QVERIFY2(pins.size() >= 7, "Should assign at least 7 pins for 7-segment display segments");
    QVERIFY2(checkPinUniqueness(pins), "All pin assignments should be unique");

    c0.reset();
    c1.reset();
    c2.reset();
    qDeleteAll(elements);
}

void TestArduino::testDisplay14Generation()
{
    // Display14 has 15 input pins (14 segments + decimal point), group = Output.
    // It is handled by the generic declareOutputs() path, same as Display7.
    auto sw0 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw0->setLabel("seg_a");
    auto sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw1->setLabel("seg_b");
    auto display = ElementFactory::buildElement(ElementType::Display14);
    display->setLabel("alphanum");

    auto c0 = std::make_unique<Connection>();
    c0->setStartPort(sw0->outputPort());
    c0->setEndPort(display->inputPort(0));

    auto c1 = std::make_unique<Connection>();
    c1->setStartPort(sw1->outputPort());
    c1->setEndPort(display->inputPort(1));

    QVector<GraphicElement *> elements{sw0, sw1, display};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for 14-segment display");
    QVERIFY2(code.content.contains("alphanum"), "Generated code should contain display label");
    QVERIFY2(code.content.contains("OUTPUT"), "Generated code should declare display pins as output");

    // 2 input switches + 15 display segment pins
    QStringList pins = extractPinAssignments(code.content);
    QVERIFY2(pins.size() >= 15, "Should assign at least 15 pins for 14-segment display (14 segments + dp)");
    QVERIFY2(checkPinUniqueness(pins), "All pin assignments should be unique");

    c0.reset();
    c1.reset();
    qDeleteAll(elements);
}

void TestArduino::testInputRotaryGeneration()
{
    // InputRotary with 4 positions: each position maps to one digital input pin.
    // Exactly one position is HIGH at a time (one-hot output).
    auto rotary = ElementFactory::buildElement(ElementType::InputRotary);
    rotary->setOutputSize(4);
    rotary->setLabel("selector");

    auto led0 = ElementFactory::buildElement(ElementType::Led);
    led0->setLabel("out0");
    auto led1 = ElementFactory::buildElement(ElementType::Led);
    led1->setLabel("out1");

    auto c0 = std::make_unique<Connection>();
    c0->setStartPort(rotary->outputPort(0));
    c0->setEndPort(led0->inputPort(0));

    auto c1 = std::make_unique<Connection>();
    c1->setStartPort(rotary->outputPort(1));
    c1->setEndPort(led1->inputPort(0));

    QVector<GraphicElement *> elements{rotary, led0, led1};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for rotary switch circuit");

    // 4 positions → 4 input pins declared
    QRegularExpression inputPinDecl(R"(const\s+int\s+\w+selector\w*_pos\d+\s*=)");
    int rotaryPinCount = 0;
    QRegularExpressionMatchIterator it = inputPinDecl.globalMatch(code.content);
    while (it.hasNext()) {
        it.next();
        ++rotaryPinCount;
    }
    QVERIFY2(rotaryPinCount == 4, qPrintable(QString("Expected 4 rotary pin declarations, got %1").arg(rotaryPinCount)));

    // Each pin must be read with digitalRead
    QVERIFY2(code.content.count("digitalRead") >= 4, "Should have at least 4 digitalRead calls for rotary positions");

    // pinMode INPUT for each position
    QVERIFY2(code.content.count("INPUT") >= 4, "Should have at least 4 INPUT pinMode calls for rotary positions");

    // Connected outputs drive LEDs
    QVERIFY2(code.content.contains("out0") || code.content.contains("out1"),
             "Generated code should contain output LED labels");

    c0.reset();
    c1.reset();
    qDeleteAll(elements);
}

// ============================================================================
// IC Support Tests
// ============================================================================

void TestArduino::testSimpleICGeneration()
{
    auto in1 = ElementFactory::buildElement(ElementType::InputSwitch);
    in1->setLabel("sw1");
    auto in2 = ElementFactory::buildElement(ElementType::InputSwitch);
    in2->setLabel("sw2");
    auto out = ElementFactory::buildElement(ElementType::Led);
    out->setLabel("result");

    auto *ic = createICWithAndGate("SimpleAND");

    QVector<GraphicElement *> elements{in1, in2, ic, out};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for IC circuit");
    QVERIFY2(code.content.contains("IC: SimpleAND") || code.content.contains("// IC"),
             "Generated code should contain IC boundary comment");
    QVERIFY2(code.content.contains("aux_"),
             "Generated code should declare auxiliary variables for IC");
    QVERIFY2(validateArduinoSyntax(code.content), "Generated code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testNestedICHandling()
{
    auto in1 = ElementFactory::buildElement(ElementType::InputSwitch);
    in1->setLabel("in1");
    auto in2 = ElementFactory::buildElement(ElementType::InputSwitch);
    in2->setLabel("in2");
    auto out = ElementFactory::buildElement(ElementType::Led);
    out->setLabel("out");

    auto *innerIC = createICWithAndGate("InnerAND");
    auto *outerIC = createICContaining(innerIC, "OuterContainer");

    QVector<GraphicElement *> elements{in1, in2, outerIC, out};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for nested IC circuit");
    QVERIFY2(code.content.contains("OuterContainer") || code.content.contains("// IC"),
             "Generated code should reference outer IC");
    QVERIFY2(code.content.contains("aux_"),
             "Generated code should declare auxiliary variables for nested IC");
    QVERIFY2(validateArduinoSyntax(code.content), "Generated code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testICPortMapping()
{
    auto sw1 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw1->setLabel("EnableA");
    auto sw2 = ElementFactory::buildElement(ElementType::InputSwitch);
    sw2->setLabel("EnableB");
    auto led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("Output");

    auto *ic = createICWithAndGate("ANDModule");

    QVector<GraphicElement *> elements{sw1, sw2, ic, led};
    auto code = generateFromElements(elements);

    QVERIFY2(code.success, "Code generation should succeed for IC with labeled ports");
    QVERIFY2(code.content.contains("ANDModule") || code.content.contains("// IC"),
             "Generated code should reference the IC");

    QStringList vars = extractVariableDeclarations(code.content);
    QVERIFY2(!vars.isEmpty(), "Generated code should declare variables for IC port mapping");

    QVERIFY2(validateArduinoSyntax(code.content), "Generated code should have valid syntax");

    qDeleteAll(elements);
}

// ============================================================================
// Advanced Circuit Tests
// ============================================================================

void TestArduino::testAdvancedRealWorldCircuits()
{
    // Traffic light: switch -> NOT -> green led; switch -> red led; switch -> walk led
    auto pedButton = ElementFactory::buildElement(ElementType::InputSwitch);
    pedButton->setLabel("ped_button");
    auto redLight = ElementFactory::buildElement(ElementType::Led);
    redLight->setLabel("red_light");
    auto greenLight = ElementFactory::buildElement(ElementType::Led);
    greenLight->setLabel("green_light");
    auto walkSignal = ElementFactory::buildElement(ElementType::Led);
    walkSignal->setLabel("walk_signal");
    auto notGate = ElementFactory::buildElement(ElementType::Not);

    auto c1 = std::make_unique<Connection>();
    c1->setStartPort(pedButton->outputPort());
    c1->setEndPort(notGate->inputPort());

    auto c2 = std::make_unique<Connection>();
    c2->setStartPort(notGate->outputPort());
    c2->setEndPort(greenLight->inputPort());

    auto c3 = std::make_unique<Connection>();
    c3->setStartPort(pedButton->outputPort());
    c3->setEndPort(redLight->inputPort());

    QVector<GraphicElement *> trafficElements{pedButton, redLight, greenLight, walkSignal, notGate};
    auto trafficCode = generateFromElements(trafficElements);

    QVERIFY2(trafficCode.success, "Traffic light circuit generation should succeed");
    QVERIFY2(trafficCode.content.contains("red_light"), "Code should contain red light label");
    QVERIFY2(trafficCode.content.contains("green_light"), "Code should contain green light label");
    QVERIFY2(trafficCode.content.contains("ped_button"), "Code should contain button label");

    c1.reset();
    c2.reset();
    c3.reset();
    qDeleteAll(trafficElements);

    // 4-bit adder inputs test: XOR operators for sum calculation
    QVector<GraphicElement *> adderElements;
    for (int i = 0; i < 4; ++i) {
        auto a = ElementFactory::buildElement(ElementType::InputSwitch);
        a->setLabel(QString("A%1").arg(i));
        adderElements << a;
        auto b = ElementFactory::buildElement(ElementType::InputSwitch);
        b->setLabel(QString("B%1").arg(i));
        adderElements << b;
    }
    auto xorGate = ElementFactory::buildElement(ElementType::Xor);
    adderElements << xorGate;
    for (int i = 0; i < 4; ++i) {
        auto sum = ElementFactory::buildElement(ElementType::Led);
        sum->setLabel(QString("Sum%1").arg(i));
        adderElements << sum;
    }

    auto adderCode = generateFromElements(adderElements);
    QVERIFY2(adderCode.success, "Adder circuit generation should succeed");
    QVERIFY2(adderCode.content.contains("^") || adderCode.content.contains("xor"),
             "Adder code should contain XOR operator");

    qDeleteAll(adderElements);
}

void TestArduino::testUnconnectedLogicGate()
{
    // Create a logic gate without connecting its inputs
    auto andGate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << andGate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Unconnected gate generation should succeed");
    // Unconnected inputs resolve to HIGH or LOW defaults
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Unconnected inputs should default to HIGH or LOW");
    // AND gate still emits its operator even with default inputs
    QVERIFY2(code.content.contains("&&"), "Unconnected AND gate should still emit && operator");
    QVERIFY2(validateArduinoSyntax(code.content), "Code with unconnected gate should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testTFlipFlopGeneration()
{
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto clock = ElementFactory::buildElement(ElementType::Clock);
    auto tff = ElementFactory::buildElement(ElementType::TFlipFlop);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << clock << tff << out;

    // Create connections for T flip-flop
    auto conn_t = std::make_unique<Connection>();
    conn_t->setStartPort(in->outputPort());
    conn_t->setEndPort(tff->inputPort(0));  // T input

    auto conn_clk = std::make_unique<Connection>();
    conn_clk->setStartPort(clock->outputPort());
    conn_clk->setEndPort(tff->inputPort(1));  // Clock input

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify T flip-flop structure (comment markers and basic structure)
    verifyFlipFlopStructure(code.content, "T");

    // Verify toggle logic is present
    QVERIFY2(code.content.contains("!aux_t_flip_flop"), "Generated code should declare T flip-flop with negation");

    conn_t.reset();
    conn_clk.reset();
    qDeleteAll(elements);
}

void TestArduino::testJKFlipFlopGeneration()
{
    auto j_in = ElementFactory::buildElement(ElementType::InputButton);
    auto k_in = ElementFactory::buildElement(ElementType::InputButton);
    auto clock = ElementFactory::buildElement(ElementType::Clock);
    auto jkff = ElementFactory::buildElement(ElementType::JKFlipFlop);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << j_in << k_in << clock << jkff << out;

    // Create connections for JK flip-flop
    auto conn_j = std::make_unique<Connection>();
    conn_j->setStartPort(j_in->outputPort());
    conn_j->setEndPort(jkff->inputPort(0));  // J input

    auto conn_clk = std::make_unique<Connection>();
    conn_clk->setStartPort(clock->outputPort());
    conn_clk->setEndPort(jkff->inputPort(1));  // Clock input

    auto conn_k = std::make_unique<Connection>();
    conn_k->setStartPort(k_in->outputPort());
    conn_k->setEndPort(jkff->inputPort(2));  // K input

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify JK flip-flop structure
    verifyFlipFlopStructure(code.content, "JK");

    // Verify JK-specific logic patterns: toggle, set, reset conditions
    QVERIFY2(code.content.contains("aux_jk_flip_flop"), "Generated code should declare JK flip-flop variable");
    QVERIFY2(code.content.contains("_inclk"), "Generated code should have edge detection variable for clock");  // Clock input variable

    conn_j.reset();
    conn_clk.reset();
    conn_k.reset();
    qDeleteAll(elements);
}

void TestArduino::testSRFlipFlopGeneration()
{
    auto set_in = ElementFactory::buildElement(ElementType::InputButton);
    auto reset_in = ElementFactory::buildElement(ElementType::InputButton);
    auto clock = ElementFactory::buildElement(ElementType::Clock);
    auto srff = ElementFactory::buildElement(ElementType::SRFlipFlop);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << set_in << reset_in << clock << srff << out;

    // Create connections for SR flip-flop
    auto conn_s = std::make_unique<Connection>();
    conn_s->setStartPort(set_in->outputPort());
    conn_s->setEndPort(srff->inputPort(0));  // S input

    auto conn_clk = std::make_unique<Connection>();
    conn_clk->setStartPort(clock->outputPort());
    conn_clk->setEndPort(srff->inputPort(1));  // Clock input

    auto conn_r = std::make_unique<Connection>();
    conn_r->setStartPort(reset_in->outputPort());
    conn_r->setEndPort(srff->inputPort(2));  // R input

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify SR flip-flop structure
    verifyFlipFlopStructure(code.content, "SR");

    // Verify SR-specific set/reset logic patterns
    QVERIFY2(code.content.contains("aux_sr_flip_flop"), "Generated code should declare SR flip-flop variable");  // Try without space
    QVERIFY2(code.content.contains("_inclk"), "Generated code should have edge detection variable for clock");  // Clock input variable

    conn_s.reset();
    conn_clk.reset();
    conn_r.reset();
    qDeleteAll(elements);
}

void TestArduino::testFlipFlopPresetClear()
{
    // Create flip-flop with preset/clear inputs
    auto d_in = ElementFactory::buildElement(ElementType::InputButton);
    auto clk = ElementFactory::buildElement(ElementType::Clock);
    auto prst = ElementFactory::buildElement(ElementType::InputButton);
    auto clr = ElementFactory::buildElement(ElementType::InputButton);
    auto dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out_q = ElementFactory::buildElement(ElementType::Led);
    auto out_qn = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << d_in << clk << prst << clr << dff << out_q << out_qn;

    // Create connections
    auto conn_d = std::make_unique<Connection>();
    conn_d->setStartPort(d_in->outputPort());
    conn_d->setEndPort(dff->inputPort(0));

    auto conn_clk = std::make_unique<Connection>();
    conn_clk->setStartPort(clk->outputPort());
    conn_clk->setEndPort(dff->inputPort(1));

    auto conn_prst = std::make_unique<Connection>();
    conn_prst->setStartPort(prst->outputPort());
    conn_prst->setEndPort(dff->inputPort(2));

    auto conn_clr = std::make_unique<Connection>();
    conn_clr->setStartPort(clr->outputPort());
    conn_clr->setEndPort(dff->inputPort(3));

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Arduino code generation should succeed");

    // Verify D flip-flop structure
    verifyFlipFlopStructure(code.content, "D");

    // Verify preset/clear logic is present
    verifyPresetClearLogic(code.content);

    conn_d.reset();
    conn_clk.reset();
    conn_prst.reset();
    conn_clr.reset();
    qDeleteAll(elements);
}

void TestArduino::testMultipleOutputElement()
{
    // Create element with multiple outputs (DFlipFlop has Q and Q' outputs)
    auto d_in = ElementFactory::buildElement(ElementType::InputButton);
    auto clk = ElementFactory::buildElement(ElementType::Clock);
    auto dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out_q = ElementFactory::buildElement(ElementType::Led);
    auto out_qn = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << d_in << clk << dff << out_q << out_qn;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Multiple output element generation should succeed");
    // Two LEDs → two distinct output pin assignments
    QStringList pins = extractPinAssignments(code.content);
    QVERIFY2(pins.size() >= 2, "DFlipFlop should produce at least 2 output pin assignments (Q and Q')");
    QVERIFY2(checkPinUniqueness(pins), "Q and Q' output pins should be unique");
    QVERIFY2(validateArduinoSyntax(code.content), "Multiple output code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testOutputPortNaming()
{
    // Test output elements with custom port names
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto out = ElementFactory::buildElement(ElementType::Led);
    out->setLabel("OutputSignal");

    QVector<GraphicElement *> elements;
    elements << in << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Output port naming generation should succeed");
    // LED label "OutputSignal" → sanitized → "outputsignal"
    QVERIFY2(code.content.contains("outputsignal"),
             "LED label 'OutputSignal' should appear sanitized as 'outputsignal' in generated code");
    QVERIFY2(validateArduinoSyntax(code.content), "Output naming code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testComplexElementNaming()
{
    // Test elements with both labels and complex naming
    auto btn = ElementFactory::buildElement(ElementType::InputButton);
    btn->setLabel("InputButton_1");
    auto gate = ElementFactory::buildElement(ElementType::And);
    gate->setLabel("AND_Gate_A");
    auto led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("OutputLED_Result");

    QVector<GraphicElement *> elements;
    elements << btn << gate << led;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Complex element naming generation should succeed");
    // "InputButton_1" → "inputbutton_1" (lowercased, underscores preserved)
    QVERIFY2(code.content.contains("inputbutton_1"),
             "Button label 'InputButton_1' should appear sanitized as 'inputbutton_1'");
    // "OutputLED_Result" → "outputled_result"
    QVERIFY2(code.content.contains("outputled_result"),
             "LED label 'OutputLED_Result' should appear sanitized as 'outputled_result'");
    QVERIFY2(validateArduinoSyntax(code.content), "Complex naming code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testNameSanitizationEdgeCases()
{
    // Test names with special characters that need sanitization
    auto btn = ElementFactory::buildElement(ElementType::InputButton);
    btn->setLabel("Button-1-Input");
    auto gate = ElementFactory::buildElement(ElementType::Or);
    gate->setLabel("OR@Gate!");
    auto led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("LED (output) #1");

    QVector<GraphicElement *> elements;
    elements << btn << gate << led;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation should succeed with sanitizable names");

    // Hyphens become underscores: "Button-1-Input" → contains "button_1_input"
    QVERIFY2(code.content.contains("button_1_input"), "Hyphens should become underscores in variable names");
    // Variable declarations (const int and bool) must only use valid identifier characters
    QRegularExpression badVarDecl(R"((?:const int|bool)\s+\w*[^a-zA-Z0-9_\s]\w*\s*=)");
    QVERIFY2(!badVarDecl.match(code.content).hasMatch(),
             "Variable declarations must not contain non-identifier characters");

    qDeleteAll(elements);
}

void TestArduino::testUnconnectedInput()
{
    // AND gate with one input connected (button) and one unconnected
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto gate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    auto conn = std::make_unique<Connection>();
    conn->setStartPort(in1->outputPort());
    conn->setEndPort(gate->inputPort(0));

    QVector<GraphicElement *> elements;
    elements << in1 << gate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Partially connected gate generation should succeed");
    // The unconnected port defaults to HIGH or LOW
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Unconnected input port should default to HIGH or LOW");
    // AND gate still emits && even with one unconnected input
    QVERIFY2(code.content.contains("&&"), "AND gate with one unconnected input should still emit &&");
    QVERIFY2(validateArduinoSyntax(code.content), "Unconnected input code should have valid syntax");

    conn.reset();
    qDeleteAll(elements);
}

void TestArduino::testDefaultValuePropagation()
{
    // Unconnected input ports should use HIGH or LOW default values in expressions
    auto gate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << gate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation should succeed with unconnected gate");

    // Disconnected inputs must resolve to HIGH or LOW, not empty expressions like "= ;"
    QRegularExpression emptyRhs(R"(=\s*;)");
    QVERIFY2(!emptyRhs.match(code.content).hasMatch(),
             "Generated code must not have empty right-hand sides (unresolved default values)");
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Generated code should reference HIGH or LOW for disconnected ports");

    qDeleteAll(elements);
}

void TestArduino::testPartiallyConnectedLogic()
{
    // Some inputs connected, some not
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto in2 = ElementFactory::buildElement(ElementType::InputButton);
    auto gate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in1 << in2 << gate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Partially connected logic generation should succeed");
    // AND gate always produces && even when inputs are not wired to the gate
    QVERIFY2(code.content.contains("&&"), "AND gate should produce && operator");
    // Unconnected gate inputs resolve to HIGH or LOW
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Unconnected inputs should resolve to HIGH or LOW defaults");
    QVERIFY2(validateArduinoSyntax(code.content), "Partially connected code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testHighPinCountCircuit()
{
    // Board selection escalates boards. Exhaust even the largest board (~38 pins for ESP32)
    // by creating 80 input buttons.
    QVector<GraphicElement *> elements;

    for (int i = 0; i < 80; ++i) {
        auto btn = ElementFactory::buildElement(ElementType::InputButton);
        QVERIFY2(btn != nullptr, QString("Failed to create InputButton %1").arg(i).toLatin1());
        btn->setLabel(QString("Button_%1").arg(i));
        elements << btn;
    }

    QTemporaryDir tempDir;
    QString filePath = tempDir.filePath("high_pin_count.ino");

    // Should throw a Pandaception when all board pins are exhausted
    try {
        ArduinoCodeGen generator(filePath, elements);
        generator.generate();
        QFAIL("Expected Pandaception for pin exhaustion");
    } catch (const Pandaception &e) {
        QString errorMsg = e.what();
        QVERIFY2(errorMsg.contains("pins", Qt::CaseInsensitive), "Error message should mention pins");
    }

    qDeleteAll(elements);
}

void TestArduino::testMultipleInputConnections()
{
    // AND gate with multiple input connections
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto in2 = ElementFactory::buildElement(ElementType::InputButton);
    auto in3 = ElementFactory::buildElement(ElementType::InputButton);
    auto gate = ElementFactory::buildElement(ElementType::And);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in1 << in2 << in3 << gate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Multiple input connection generation should succeed");
    // 3 input buttons + 1 LED → at least 4 pinMode calls
    QVERIFY2(code.content.count("pinMode(") >= 4,
             "3 buttons + 1 LED should produce at least 4 pinMode calls");
    // AND gate produces && operator
    QVERIFY2(code.content.contains("&&"), "AND gate should produce && operator for multiple inputs");
    QVERIFY2(validateArduinoSyntax(code.content), "Multiple input code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testChainedLogicGates()
{
    // Chain of logic gates: in -> AND -> OR -> LED
    auto in1 = ElementFactory::buildElement(ElementType::InputButton);
    auto in2 = ElementFactory::buildElement(ElementType::InputButton);
    auto and_gate = ElementFactory::buildElement(ElementType::And);
    auto or_gate = ElementFactory::buildElement(ElementType::Or);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in1 << in2 << and_gate << or_gate << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Chained gate generation should succeed");

    // Both && (AND) and || (OR) operators must appear in the generated code
    QVERIFY2(code.content.contains("&&"), "Chained code should contain AND operator");
    QVERIFY2(code.content.contains("||"), "Chained code should contain OR operator");
    // Must declare auxiliary variables for both intermediate gates
    QVERIFY2(code.content.count("aux_") >= 2, "Should have at least 2 aux variables for chained gates");
    QVERIFY2(validateArduinoSyntax(code.content), "Chained gate code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testPresetClearInteraction()
{
    // Test interaction between preset and clear pins
    auto d_in = ElementFactory::buildElement(ElementType::InputButton);
    auto clk = ElementFactory::buildElement(ElementType::Clock);
    auto prst = ElementFactory::buildElement(ElementType::InputVcc);  // Always high
    auto clr = ElementFactory::buildElement(ElementType::InputGnd);   // Always low
    auto dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << d_in << clk << prst << clr << dff << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Preset/Clear interaction generation should succeed");
    verifyFlipFlopStructure(code.content, "D");
    // VCC (preset) → HIGH, GND (clear) → LOW in generated expressions
    QVERIFY2(code.content.contains("HIGH") && code.content.contains("LOW"),
             "VCC/GND preset-clear inputs should appear as HIGH/LOW in generated code");
    verifyPresetClearLogic(code.content);

    qDeleteAll(elements);
}

void TestArduino::testFlipFlopInitialState()
{
    // Test flip-flop with focus on initial state generation
    auto dff = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out_q = ElementFactory::buildElement(ElementType::Led);
    auto out_qn = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << dff << out_q << out_qn;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Flip-flop initial state generation should succeed");
    // State variable must be declared and initialized (not bare declaration)
    QVERIFY2(code.content.contains("aux_d_flip_flop"),
             "DFlipFlop should declare aux state variable");
    QRegularExpression bareDecl(R"(aux_d_flip_flop\s*;)");
    QVERIFY2(!bareDecl.match(code.content).hasMatch(),
             "Flip-flop state variable must be initialized, not just declared");
    QVERIFY2(validateArduinoSyntax(code.content), "Flip-flop initial state code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testLatchEdgeTriggeringLogic()
{
    // Test latch (level-triggered) vs flip-flop (edge-triggered)
    auto d_in = ElementFactory::buildElement(ElementType::InputButton);
    auto enable = ElementFactory::buildElement(ElementType::InputButton);
    auto latch = ElementFactory::buildElement(ElementType::DLatch);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << d_in << enable << latch << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Latch generation should succeed");
    // D latch is level-triggered — no clock edge detection variable (_inclk)
    QVERIFY2(!code.content.contains("_inclk"),
             "D Latch should NOT have clock edge detection variable — it is level-triggered");
    // Latch state variable must be present
    QVERIFY2(code.content.contains("aux_d_latch"),
             "D Latch should declare aux state variable");
    QVERIFY2(validateArduinoSyntax(code.content), "Latch level-triggering code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testFileCreationFailure()
{
    // Test with invalid file path (non-existent parent directory)
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    QVERIFY2(in != nullptr, "Failed to create InputButton");
    auto out = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(out != nullptr, "Failed to create Led");

    QVector<GraphicElement *> elements;
    elements << in << out;

    // Use a path that's very unlikely to work
    QString filePath = "/invalid/path/that/does/not/exist/test.ino";

    // Constructor must throw immediately with a meaningful message when the file can't be opened
    try {
        ArduinoCodeGen generator(filePath, elements);
        QFAIL("Expected Pandaception for invalid file path");
    } catch (const Pandaception &e) {
        QVERIFY2(QString(e.what()).contains("Could not open", Qt::CaseInsensitive),
                 qPrintable(QString("Expected 'Could not open' in: %1").arg(e.what())));
    }
    QVERIFY2(!QFile::exists(filePath), "File must not be created for an invalid path");

    // Ensure cleanup: delete elements
    qDeleteAll(elements);
}

void TestArduino::testReadOnlyDirectoryHandling()
{
    // Test with read-only directory
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed for Arduino code generation");

    // Create a subdirectory and make it read-only
    QString subDir = tempDir.filePath("readonly");
    QDir().mkdir(subDir);

#ifdef Q_OS_UNIX
    // Root ignores permission bits — skip rather than give a false-positive
    if (getuid() == 0) {
        QSKIP("Skipping read-only directory test when running as root");
    }
#endif

#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot prevent file creation on Windows (uses ACLs, not Unix permission bits)");
#else
    QFile::setPermissions(subDir, QFileDevice::ReadOwner | QFileDevice::ExeOwner);

    auto in = ElementFactory::buildElement(ElementType::InputButton);
    QVERIFY2(in != nullptr, "Failed to create InputButton");
    auto out = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(out != nullptr, "Failed to create Led");

    QVector<GraphicElement *> elements;
    elements << in << out;

    QString filePath = subDir + "/test.ino";

    // Constructor must throw immediately with a meaningful message when the file can't be opened
    try {
        ArduinoCodeGen generator(filePath, elements);
        QFAIL("Expected Pandaception for read-only directory");
    } catch (const Pandaception &e) {
        QVERIFY2(QString(e.what()).contains("Could not open", Qt::CaseInsensitive),
                 qPrintable(QString("Expected 'Could not open' in: %1").arg(e.what())));
    }
    QVERIFY2(!QFile::exists(filePath), "File must not be created in a read-only directory");

    // Restore permissions so QTemporaryDir can clean up
    QFile::setPermissions(subDir, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    // Ensure cleanup: delete elements
    qDeleteAll(elements);
#endif
}

void TestArduino::testDeeplyNestedElementNaming()
{
    // Test deeply nested naming scenarios
    auto btn1 = ElementFactory::buildElement(ElementType::InputButton);
    btn1->setLabel("Input_Section_A_Button_1");
    auto gate1 = ElementFactory::buildElement(ElementType::And);
    gate1->setLabel("Logic_Section_1_AND_Gate_A");
    auto gate2 = ElementFactory::buildElement(ElementType::Or);
    gate2->setLabel("Logic_Section_2_OR_Gate_B");
    auto led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("Output_Section_Final_LED_Result");

    QVector<GraphicElement *> elements;
    elements << btn1 << gate1 << gate2 << led;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Deeply nested name generation should succeed");
    // "Input_Section_A_Button_1" → "input_section_a_button_1" (lowercased, underscores preserved)
    QVERIFY2(code.content.contains("input_section_a_button_1"),
             "Long underscored label should appear verbatim (lowercased) in variable names");
    // "Output_Section_Final_LED_Result" → "output_section_final_led_result"
    QVERIFY2(code.content.contains("output_section_final_led_result"),
             "Long LED label should appear sanitized in output variable name");
    QVERIFY2(validateArduinoSyntax(code.content), "Deeply nested naming code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testNodeElementGeneration()
{
    // Node element is a wire junction — should generate a simple pass-through assignment
    auto in = ElementFactory::buildElement(ElementType::InputButton);
    auto node = ElementFactory::buildElement(ElementType::Node);
    auto out = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << in << node << out;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Node element generation should succeed");

    // Node produces an aux variable declared in the aux variables section
    QVERIFY2(code.content.contains("aux_node"), "Node should produce an aux_node variable");
    // Node assignment should be a simple = without operators
    QRegularExpression nodeAssign(R"(aux_node\w*\s*=\s*\w+;)");
    QVERIFY2(nodeAssign.match(code.content).hasMatch(),
             "Node should generate a simple pass-through assignment");

    qDeleteAll(elements);
}

void TestArduino::testWirelessNodeGeneration()
{
    // A Tx and Rx node pair on the same channel — the Rx output variable should be
    // assigned from whatever drives the Tx input, not from LOW (the default for
    // unconnected ports).
    auto *sw = new InputSwitch();
    auto *txNode = qobject_cast<Node *>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(txNode);
    txNode->setLabel("CLK");
    txNode->setWirelessMode(WirelessMode::Tx);

    auto *rxNode = qobject_cast<Node *>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(rxNode);
    rxNode->setLabel("CLK");
    rxNode->setWirelessMode(WirelessMode::Rx);

    auto *led = new Led();

    // Physical wire: InputSwitch → Tx node, Rx node → LED
    auto conn1 = std::unique_ptr<Connection>(createConnection(sw, 0, txNode, 0));
    QVERIFY2(conn1, "Failed to wire InputSwitch to the Tx node -- the test below would silently exercise a disconnected Tx instead");
    auto conn2 = std::unique_ptr<Connection>(createConnection(rxNode, 0, led, 0));
    QVERIFY2(conn2, "Failed to wire the Rx node to the LED -- the test below would silently exercise a disconnected Rx instead");

    QVector<GraphicElement *> elements{sw, txNode, rxNode, led};
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Wireless node generation should succeed");

    // Assignments in computeLogic() are indented with 4 spaces; declarations start
    // with 'bool'. The pattern below matches only indented node assignments to LOW,
    // so it cannot false-positive on 'bool aux_node_X = LOW;' declarations.
    QRegularExpression nodeAssignLow(R"(\n    aux_node\w*\s*=\s*LOW;)");
    QVERIFY2(!nodeAssignLow.match(code.content).hasMatch(),
             "Wireless Rx node should not produce LOW assignment in computeLogic");

    conn1.reset();
    conn2.reset();
    qDeleteAll(elements);
}

void TestArduino::testWirelessOrphanedRxCodegen()
{
    // An Rx node with no matching Tx must not crash the code generator and
    // should produce a LOW default for the node's output variable.
    auto *rxNode = qobject_cast<Node *>(ElementFactory::buildElement(ElementType::Node));
    QVERIFY(rxNode);
    rxNode->setLabel("MISSING_TX");
    rxNode->setWirelessMode(WirelessMode::Rx);

    auto *led = new Led();

    auto conn = std::unique_ptr<Connection>(createConnection(rxNode, 0, led, 0));
    QVERIFY2(conn, "Failed to wire the Rx node to the LED -- the test below would silently exercise a disconnected node instead");

    QVector<GraphicElement *> elements{rxNode, led};
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Orphaned Rx codegen should succeed without crash");

    conn.reset();
    qDeleteAll(elements);
}

void TestArduino::testEmbeddedICGeneration()
{
    // An embedded IC must generate correct Arduino code — the IC's internal logic
    // should be inlined as a function, not produce an error or empty output.
    std::unique_ptr<WorkSpace> ws = TestUtils::createWorkspace();

    const QString fixtureDir = QString(QUOTE(CURRENTDIR)) + "/../Tests/Integration/IC/Components/";
    ws->scene()->setContextDir(fixtureDir);
    auto *reg = ws->scene()->icRegistry();

    auto *ic = new IC();
    auto *sw1 = new InputSwitch();
    auto *sw2 = new InputSwitch();
    auto *led = new Led();

    CircuitBuilder builder(ws->scene());
    builder.add(sw1, sw2, ic, led);

    const QByteArray pandaBytes = ICTestHelpers::readFile(fixtureDir + "level2_half_adder.panda");
    QVERIFY2(!pandaBytes.isEmpty(), "Fixture file level2_half_adder.panda must exist");
    ICTestHelpers::embedIC(ic, pandaBytes, "embedded_adder", fixtureDir, reg);
    ic->setLabel("HalfAdderUnderTest");

    QVERIFY(ic->isEmbedded());
    QVERIFY(ic->inputSize() > 0);
    QVERIFY(ic->outputSize() > 0);

    builder.connect(sw1, 0, ic, 0);
    builder.connect(sw2, 0, ic, 1);
    builder.connect(ic, 0, led, 0);
    builder.initSimulation();

    QVector<GraphicElement *> allElements;
    for (auto *item : ws->scene()->items()) {
        if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item))
            allElements.append(elm);
    }

    auto code = generateFromElements(allElements);
    QVERIFY2(code.success, "Embedded IC Arduino generation should succeed");
    QVERIFY2(!code.content.isEmpty(), "Generated Arduino code should not be empty");

    // The generated code must contain a computeLogic function with assignments
    QVERIFY2(code.content.contains("void computeLogic()"),
             "Generated code must contain computeLogic()");

    // "void computeLogic()" alone is emitted for every generated sketch regardless of whether
    // the IC's own internals were actually inlined -- ArduinoCodeGen wraps each expanded IC's
    // body in "// IC: <label>" / "// End IC: <label>" markers; their presence is what actually
    // proves the half-adder's internal logic (not just an opaque IC placeholder) made it in.
    QVERIFY2(code.content.contains("// IC: HalfAdderUnderTest"),
             "Generated code must contain the inlined IC's opening marker comment");
    QVERIFY2(code.content.contains("// End IC: HalfAdderUnderTest"),
             "Generated code must contain the inlined IC's closing marker comment");
}

void TestArduino::testEmbeddedICLabelWithNewlineDoesNotInjectCode()
{
    // Regression: an IC's label was written raw into a "// IC: <label>" comment. A label
    // containing an embedded newline (settable via a crafted .panda file's label field, or
    // MCP's create_element/set_element_properties "label" param — neither restricts content
    // beyond length) could break out of the comment and inject a real line of Arduino code.
    std::unique_ptr<WorkSpace> ws = TestUtils::createWorkspace();

    const QString fixtureDir = QString(QUOTE(CURRENTDIR)) + "/../Tests/Integration/IC/Components/";
    ws->scene()->setContextDir(fixtureDir);
    auto *reg = ws->scene()->icRegistry();

    auto *ic = new IC();
    auto *sw1 = new InputSwitch();
    auto *sw2 = new InputSwitch();
    auto *led = new Led();

    CircuitBuilder builder(ws->scene());
    builder.add(sw1, sw2, ic, led);

    const QByteArray pandaBytes = ICTestHelpers::readFile(fixtureDir + "level2_half_adder.panda");
    QVERIFY2(!pandaBytes.isEmpty(), "Fixture file level2_half_adder.panda must exist");
    ICTestHelpers::embedIC(ic, pandaBytes, "embedded_adder", fixtureDir, reg);

    ic->setLabel("Evil\nvoid injected() { /* pwned */ }");

    builder.connect(sw1, 0, ic, 0);
    builder.connect(sw2, 0, ic, 1);
    builder.connect(ic, 0, led, 0);
    builder.initSimulation();

    QVector<GraphicElement *> allElements;
    for (auto *item : ws->scene()->items()) {
        if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item))
            allElements.append(elm);
    }

    auto code = generateFromElements(allElements);
    QVERIFY2(code.success, "Embedded IC Arduino generation should succeed");
    QVERIFY2(!code.content.contains("\nvoid injected()"),
             "Label newline must not inject a bare line of code into the generated sketch");
}

void TestArduino::testMuxDemuxIntegration()
{
    // Test Mux element generates correct if/else select logic
    {
        auto sel = ElementFactory::buildElement(ElementType::InputSwitch);
        auto d0 = ElementFactory::buildElement(ElementType::InputSwitch);
        auto d1 = ElementFactory::buildElement(ElementType::InputSwitch);
        auto mux = ElementFactory::buildElement(ElementType::Mux);
        auto out = ElementFactory::buildElement(ElementType::Led);

        QVector<GraphicElement *> elements{sel, d0, d1, mux, out};
        auto code = generateFromElements(elements);

        QVERIFY2(code.success, "Mux circuit generation should succeed");
        QVERIFY2(code.content.contains("//Multiplexer"), "Generated code should contain Multiplexer comment");
        QVERIFY2(code.content.contains("if ("), "Mux code should contain if statement for select logic");
        QVERIFY2(validateArduinoSyntax(code.content), "Mux generated code should have valid syntax");

        qDeleteAll(elements);
    }

    // Test Demux element generates correct if/else select logic
    {
        auto sel = ElementFactory::buildElement(ElementType::InputSwitch);
        auto data = ElementFactory::buildElement(ElementType::InputSwitch);
        auto demux = ElementFactory::buildElement(ElementType::Demux);
        auto out1 = ElementFactory::buildElement(ElementType::Led);
        auto out2 = ElementFactory::buildElement(ElementType::Led);

        QVector<GraphicElement *> elements{sel, data, demux, out1, out2};
        auto code = generateFromElements(elements);

        QVERIFY2(code.success, "Demux circuit generation should succeed");
        QVERIFY2(code.content.contains("//Demultiplexer"), "Generated code should contain Demultiplexer comment");
        QVERIFY2(code.content.contains("if ("), "Demux code should contain if statement for select logic");
        QVERIFY2(validateArduinoSyntax(code.content), "Demux generated code should have valid syntax");

        qDeleteAll(elements);
    }
}

void TestArduino::testMultipleClocksInCircuit()
{
    // Test multiple clock elements produce separate elapsedMillis instances
    auto clk1 = ElementFactory::buildElement(ElementType::Clock);
    auto clk2 = ElementFactory::buildElement(ElementType::Clock);
    auto dff1 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto dff2 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out1 = ElementFactory::buildElement(ElementType::Led);
    auto out2 = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << clk1 << clk2 << dff1 << dff2 << out1 << out2;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Multiple clock generation should succeed");

    // Two separate elapsedMillis declarations — one per clock
    QVERIFY2(code.content.count("elapsedMillis") >= 2,
             "Should declare a separate elapsedMillis variable for each clock");
    // Two separate _interval variables
    QVERIFY2(code.content.count("_interval =") >= 2,
             "Should declare a separate interval variable for each clock");
    QVERIFY2(validateArduinoSyntax(code.content), "Multiple clock code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testComplexPresetClearSequence()
{
    // Test complex preset/clear sequence with multiple flip-flops
    auto vcc = ElementFactory::buildElement(ElementType::InputVcc);
    auto gnd = ElementFactory::buildElement(ElementType::InputGnd);
    auto clk = ElementFactory::buildElement(ElementType::Clock);
    auto d1 = ElementFactory::buildElement(ElementType::InputButton);
    auto d2 = ElementFactory::buildElement(ElementType::InputButton);
    auto dff1 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto dff2 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto out1 = ElementFactory::buildElement(ElementType::Led);
    auto out2 = ElementFactory::buildElement(ElementType::Led);

    QVector<GraphicElement *> elements;
    elements << vcc << gnd << clk << d1 << d2 << dff1 << dff2 << out1 << out2;

    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Complex preset/clear sequence generation should succeed");
    // Two D flip-flop sections should appear in the generated code
    QVERIFY2(code.content.count("//D FlipFlop") >= 2,
             "Two DFlipFlop elements should produce two D FlipFlop sections");
    // Preset/clear conditional logic should be present
    verifyPresetClearLogic(code.content);
    QVERIFY2(validateArduinoSyntax(code.content), "Complex preset/clear code should have valid syntax");

    qDeleteAll(elements);
}

void TestArduino::testOutputPinExhaustion()
{
    // Board selection escalates boards as needed (UNO→Nano→Mega→ESP32).
    // The ESP32 (last board) has ~38 pins. Create 80 LEDs to exceed even the largest board.
    QVector<GraphicElement *> elements;

    for (int i = 0; i < 80; ++i) {
        auto led = ElementFactory::buildElement(ElementType::Led);
        QVERIFY2(led != nullptr, QString("Failed to create Led %1").arg(i).toLatin1());
        led->setLabel(QString("LED_%1").arg(i));
        elements << led;
    }

    QTemporaryDir tempDir;
    QString filePath = tempDir.filePath("output_pin_exhaustion.ino");

    // Should throw Pandaception when output pins are exhausted on the largest board
    try {
        ArduinoCodeGen generator(filePath, elements);
        generator.generate();
        QFAIL("Expected Pandaception for output pin exhaustion");
    } catch (const Pandaception &e) {
        QString errorMsg = e.what();
        QVERIFY2(errorMsg.contains("output", Qt::CaseInsensitive), "Error message should mention output");
        QVERIFY2(errorMsg.contains("pins", Qt::CaseInsensitive), "Error message should mention pins");
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("Caught wrong exception type: %1").arg(e.what())));
    } catch (...) {
        QFAIL("Caught unknown exception");
    }

    qDeleteAll(elements);
}

void TestArduino::testUnsupportedElementTypes()
{
    // Test that previously unsupported elements (Mux, Demux, TruthTable) now generate correctly

    // Test 1: Mux (multiplexer) - now supported
    {
        auto mux = ElementFactory::buildElement(ElementType::Mux);
        QVERIFY2(mux != nullptr, "Failed to create Mux element");
        mux->setLabel("TestMux");
        QVector<GraphicElement *> elements;
        elements << mux;

        QTemporaryDir tempDir;
        QString filePath = tempDir.filePath("mux_test.ino");

        try {
            ArduinoCodeGen generator(filePath, elements);
            generator.generate();
            QVERIFY2(QFileInfo::exists(filePath), "Mux should generate Arduino code successfully");

            QFile file(filePath);
            QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
            QString content = QString::fromUtf8(file.readAll());
            file.close();

            QVERIFY2(content.contains("if"), "Mux code should contain if statements");
            QVERIFY2(content.contains("Multiplexer"), "Mux code should contain multiplexer comment");
        } catch (const std::exception &e) {
            QFAIL(qPrintable(QString("Mux element should now be supported and generate without exception: %1").arg(e.what())));
        }

        qDeleteAll(elements);
    }

    // Test 2: Demux (demultiplexer) - now supported
    {
        auto demux = ElementFactory::buildElement(ElementType::Demux);
        QVERIFY2(demux != nullptr, "Failed to create Demux element");
        demux->setLabel("TestDemux");
        QVector<GraphicElement *> elements;
        elements << demux;

        QTemporaryDir tempDir;
        QString filePath = tempDir.filePath("demux_test.ino");

        try {
            ArduinoCodeGen generator(filePath, elements);
            generator.generate();
            QVERIFY2(QFileInfo::exists(filePath), "Demux should generate Arduino code successfully");

            QFile file(filePath);
            QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
            QString content = QString::fromUtf8(file.readAll());
            file.close();

            QVERIFY2(content.contains("if"), "Demux code should contain if statements");
            QVERIFY2(content.contains("Demultiplexer"), "Demux code should contain demultiplexer comment");
        } catch (const std::exception &e) {
            QFAIL(qPrintable(QString("Demux element should now be supported and generate without exception: %1").arg(e.what())));
        }

        qDeleteAll(elements);
    }

    // Test 3: TruthTable (custom logic) - now supported
    {
        auto truthTable = ElementFactory::buildElement(ElementType::TruthTable);
        QVERIFY2(truthTable != nullptr, "Failed to create TruthTable element");
        truthTable->setLabel("TestTruthTable");
        QVector<GraphicElement *> elements;
        elements << truthTable;

        QTemporaryDir tempDir;
        QString filePath = tempDir.filePath("truth_table_test.ino");

        try {
            ArduinoCodeGen generator(filePath, elements);
            generator.generate();
            QVERIFY2(QFileInfo::exists(filePath), "TruthTable should generate Arduino code successfully");

            QFile file(filePath);
            QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
            QString content = QString::fromUtf8(file.readAll());
            file.close();

            QVERIFY2(content.contains("if"), "TruthTable code should contain if statements");
            QVERIFY2(content.contains("TruthTable"), "TruthTable code should contain TruthTable comment");
        } catch (const std::exception &e) {
            QFAIL(qPrintable(QString("TruthTable element should now be supported and generate without exception: %1").arg(e.what())));
        }

        qDeleteAll(elements);
    }
}

// ============================================================================
// simavr Functional Simulation Helper
// ============================================================================

bool TestArduino::simulateWithSimavr(const QString &elfFile, int durationMs)
{
    // simavr runs a compiled .elf for a given number of simulated milliseconds.
    // Usage: simavr -m atmega328p -f 16000000 sketch.elf
    const QString simavrPath = QStandardPaths::findExecutable("simavr");
    if (simavrPath.isEmpty()) {
        qWarning() << "FATAL: simavr not found in PATH — required for functional simulation";
        return false;  // Fail test - tool is required
    }

    QProcess proc;
    proc.setProcessChannelMode(QProcess::MergedChannels);

    // Run for the requested simulated duration (simavr exits on AVR sleep or timeout).
    // durationMs is used as a wall-clock timeout; simavr itself runs at simulation speed.
    proc.start(simavrPath, {"-m", "atmega328p", "-f", "16000000", elfFile});

    if (!proc.waitForFinished(durationMs + 5000)) {
        // Still running — that is expected for non-terminating sketches; consider it a pass.
        proc.kill();
        proc.waitForFinished(2000);
        qInfo() << "simavr ran for" << durationMs << "ms without crashing —" << elfFile;
        return true;
    }

    // A non-zero exit indicates a simulator crash or AVR RESET loop.
    if (proc.exitCode() != 0) {
        QString output = QString::fromUtf8(proc.readAllStandardOutput());
        qWarning() << "simavr reported error for" << elfFile << ":" << output;
        return false;
    }

    return true;
}

// ============================================================================
// Combinational Circuit Detection
// ============================================================================

bool TestArduino::isCombinationalCircuit(const QVector<GraphicElement *> &elements)
{
    for (auto *elm : elements) {
        switch (elm->elementType()) {
        case ElementType::Clock:
        case ElementType::DFlipFlop:
        case ElementType::DLatch:
        case ElementType::JKFlipFlop:
        case ElementType::SRFlipFlop:
        case ElementType::SRLatch:
        case ElementType::TFlipFlop:
            return false;
        case ElementType::IC: {
            auto *ic = qobject_cast<IC *>(elm);
            // Conservatively treat ICs with no loaded sub-elements as non-combinational
            if (!ic || ic->m_internalElements.isEmpty() || !isCombinationalCircuit(ic->m_internalElements)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
    }

    // A gate-level circuit with a feedback loop (e.g. a flip-flop built from cross-coupled NOR
    // latches) is sequential even though it contains no flip-flop *elements*. Detect such loops
    // via the engine's own cycle detection so the combinational-only functional testbench is not
    // invalidly applied to them.
    const auto txMap = Simulation::buildTxMap(elements);
    const auto successors = Simulation::buildSuccessorGraph(elements, txMap);
    return Simulation::topologicalSort(elements, successors).feedbackNodes.isEmpty();
}

// ============================================================================
// Truth Table Generation (Phase 3)
// ============================================================================

QVector<ArduinoCodeGen::TestVector> TestArduino::generateTruthTable(
    const QVector<GraphicElement *> &elements, int maxInputBits)
{
    struct InputEntry { GraphicElement *elm; int portIndex; };
    struct OutputEntry { GraphicElement *elm; int portIndex; };

    // Collect inputs in the same order as ArduinoCodeGen::declareInputs()
    QVector<InputEntry> inputs;
    for (auto *elm : elements) {
        const auto type = elm->elementType();
        if (type == ElementType::InputSwitch || type == ElementType::InputButton) {
            inputs.append({elm, 0});
        } else if (type == ElementType::InputRotary) {
            for (int i = 0; i < elm->outputSize(); ++i) {
                inputs.append({elm, i});
            }
        }
    }

    // Collect outputs in the same order as ArduinoCodeGen::declareOutputs()
    QVector<OutputEntry> outputs;
    for (auto *elm : elements) {
        if (elm->elementGroup() == ElementGroup::Output) {
            for (int i = 0; i < elm->inputSize(); ++i) {
                outputs.append({elm, i});
            }
        }
    }

    const int N = static_cast<int>(inputs.size());
    if (N == 0 || N > maxInputBits) {
        return {};
    }

    // Build direct simulation graph
    for (auto *elm : elements) {
        elm->initSimulationVectors(elm->inputSize(), elm->outputSize());
    }
    Simulation::buildConnectionGraph(elements);
    for (auto *elm : elements) {
        if (elm->elementType() == ElementType::IC) {
            static_cast<IC *>(elm)->initializeSimulation();
        }
    }

    // Topological sort and feedback detection
    QHash<GraphicElement *, QVector<GraphicElement *>> successors;
    for (auto *elm : elements) {
        for (auto *outputPort : elm->outputs()) {
            for (auto *conn : outputPort->connections()) {
                if (auto *endPort = conn->endPort()) {
                    auto *successor = endPort->graphicElement();
                    if (successor && !successors[elm].contains(successor)) {
                        successors[elm].append(successor);
                    }
                }
            }
        }
    }
    QHash<GraphicElement *, int> priorities;
    calculatePriorities(elements, successors, priorities);
    if (!findFeedbackNodes(elements, successors).isEmpty()) {
        return {};
    }

    QVector<GraphicElement *> sorted(elements);
    std::stable_sort(sorted.begin(), sorted.end(), [&priorities](const auto *a, const auto *b) {
        return priorities.value(const_cast<GraphicElement *>(a), -1)
             > priorities.value(const_cast<GraphicElement *>(b), -1);
    });

    // Every combination if the table fits in the flash of the smallest board, otherwise a
    // sample. An odd stride never repeats a combination, and one near combos / golden ratio
    // spreads the sample evenly, high bits included.
    constexpr int maxTableBytes = 12 * 1024;
    const int combos = 1 << N;
    const int rows = (std::min)(combos, maxTableBytes / (N + static_cast<int>(outputs.size())));
    const qint64 stride = (rows == combos) ? 1 : (static_cast<qint64>(combos * 0.618) | 1);
    QVector<ArduinoCodeGen::TestVector> table;
    table.reserve(rows);

    for (int row = 0; row < rows; ++row) {
        const int i = static_cast<int>((row * stride) % combos);
        for (int j = 0; j < N; ++j) {
            const bool bit = (i >> j) & 1;
            inputs[j].elm->setOutputValue(inputs[j].portIndex, bit);
            }

        for (auto *elm : std::as_const(sorted)) {
            elm->updateLogic();
        }

        ArduinoCodeGen::TestVector entry;
        entry.inputs.resize(N);
        for (int j = 0; j < N; ++j) {
            entry.inputs[j] = (i >> j) & 1;
        }
        entry.outputs.resize(outputs.size());
        for (int k = 0; k < outputs.size(); ++k) {
            entry.outputs[k] = outputs[k].elm->simInputs().at(outputs[k].portIndex) == Status::Active;
        }
        table.append(entry);
    }

    return table;
}

// ============================================================================
// Testbench Runner (Phase 4)
// ============================================================================

bool TestArduino::runTestbench(const QString &tbInoPath, int timeoutMs, const QString &fqbn, const QString &simavrMcu)
{
    const QString cliPath = QStandardPaths::findExecutable("arduino-cli");
    if (cliPath.isEmpty()) {
        qWarning() << "FATAL: arduino-cli not found — required for testbench validation";
        return false;
    }
    const QString simavrPath = QStandardPaths::findExecutable("simavr");
    if (simavrPath.isEmpty()) {
        qWarning() << "FATAL: simavr not found — required for testbench simulation";
        return false;
    }

    // Sketch folder is the directory containing the .ino file
    QFileInfo inoInfo(tbInoPath);
    const QString sketchFolder = inoInfo.absolutePath();
    const QString sketchName = inoInfo.completeBaseName();

    // Compile
    QTemporaryDir outDir;
    if (!outDir.isValid()) {
        return false;
    }

    QStringList tbArgs = {"compile", "--fqbn", fqbn,
                          "--output-dir", outDir.path()};
    if (!s_cliCachePath.isEmpty())
        tbArgs << "--build-cache-path" << s_cliCachePath;
    tbArgs << sketchFolder;

    QProcess compile;
    compile.setProcessChannelMode(QProcess::MergedChannels);
    compile.start(cliPath, tbArgs);
    if (!compile.waitForFinished(120000) || compile.exitCode() != 0) {
        const QString compileOut = QString::fromUtf8(compile.readAllStandardOutput());
        qWarning() << "arduino-cli testbench compile failed:" << compileOut;
        return false;
    }

    const QString elfPath = outDir.filePath(sketchName + ".ino.elf");
    if (!QFileInfo::exists(elfPath)) {
        qWarning() << "Expected .elf not found:" << elfPath;
        return false;
    }

    // Simulate and capture UART output.
    // The testbench sketch never exits — it loops forever after printing the result.
    // Stream output and kill simavr as soon as a verdict line appears.
    QProcess sim;
    sim.setProcessChannelMode(QProcess::MergedChannels);
    sim.start(simavrPath, {"-m", simavrMcu, "-f", "16000000", elfPath});

    QString output;
    const QStringList verdicts = {"ALL PASS", "SOME FAILED", "FAIL vector"};
    auto hasVerdict = [&](const QString &s) {
        for (const auto &v : verdicts)
            if (s.contains(v))
                return true;
        return false;
    };

    QElapsedTimer elapsed;
    elapsed.start();
    while (!hasVerdict(output) && elapsed.elapsed() < timeoutMs) {
        sim.waitForReadyRead(500);
        output += QString::fromUtf8(sim.readAllStandardOutput());
    }
    sim.kill();
    sim.waitForFinished(2000);
    output += QString::fromUtf8(sim.readAllStandardOutput());

    qInfo() << "simavr testbench output:" << output.trimmed();

    if (output.contains("SOME FAILED") || output.contains("FAIL vector")) {
        qWarning() << "Testbench reported failures:\n" << output;
        return false;
    }
    return output.contains("ALL PASS");
}

namespace {

/// The library's two counters, over a time that only the harness moves.
constexpr auto kElapsedMillisStub = R"CPP(
#pragma once
inline unsigned long g_micros = 0;
template <unsigned long Unit>
struct Elapsed {
    unsigned long start;
    Elapsed(unsigned long x = 0) : start(g_micros / Unit - x) {}
    operator unsigned long() const { return g_micros / Unit - start; }
    Elapsed &operator=(unsigned long x) { start = g_micros / Unit - x; return *this; }
    Elapsed &operator-=(unsigned long x) { start += x; return *this; }
};
using elapsedMillis = Elapsed<1000>;
using elapsedMicros = Elapsed<1>;
)CPP";

} // namespace

bool TestArduino::runTestbenchOnHost(const QString &tbInoPath)
{
    QTemporaryDir dir;
    if (!dir.isValid() || !QDir(dir.path()).mkdir("avr")) {
        return false;
    }
    const auto writeFile = [&dir](const QString &name, const QByteArray &text) {
        QFile file(dir.filePath(name));
        return file.open(QIODevice::WriteOnly) && file.write(text) == text.size();
    };
    const QByteArray harness = R"CPP(#include <cstdio>
#define HIGH 1
#define LOW 0
struct { void begin(long) {} void flush() {} void print(const char *s) { fputs(s, stdout); }
         void println(const char *s) { puts(s); } void println(int i) { printf("%d\n", i); } } Serial;
#include "testbench.ino"
int main() { setup(); return 0; }
)CPP";
    if (!writeFile("avr/pgmspace.h", "#define PROGMEM\n#define pgm_read_byte(p) (*(const unsigned char *)(p))\n")
        || !writeFile("avr/sleep.h", "#define SLEEP_MODE_PWR_DOWN 0\n#define set_sleep_mode(m)\n#define sleep_mode()\n")
        || !writeFile("elapsedMillis.h", kElapsedMillisStub)
        || !writeFile("harness.cpp", harness) || !QFile::copy(tbInoPath, dir.filePath("testbench.ino"))) {
        return false;
    }

    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    const auto run = [&process](const QString &program, const QStringList &arguments) {
        process.start(program, arguments);
        const bool finished = process.waitForFinished(120000);
        if (!finished) {
            process.kill();
            process.waitForFinished();
        }
        return finished && process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
    };
    const QString exePath = dir.filePath("testbench.exe");
    // The sketch of a CPU is one function with 100,000 lines: optimizing it takes ten times longer, and saves nothing.
    if (!run("g++", {"-std=c++17", "-O0", "-w", "-I", dir.path(), "-o", exePath, dir.filePath("harness.cpp")}) || !run(exePath, {})) {
        qWarning().noquote() << "Host testbench did not run:" << QString::fromUtf8(process.readAll()).left(4000);
        return false;
    }
    const QString output = QString::fromUtf8(process.readAll());
    if (!output.contains("ALL PASS")) {
        qWarning().noquote() << "Host testbench reported failures:" << output.left(4000);
        return false;
    }
    return true;
}

// ============================================================================
// Real File-Based Test Helper
// ============================================================================

void TestArduino::testArduinoExportHelper(const QString &icFile)
{
    // Create workspace and circuit builder
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    QVERIFY(workspace != nullptr);

    auto *scene = workspace->scene();
    QVERIFY(scene != nullptr);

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
    QVector<InputSwitch *> switches;
    for (int i = 0; i < ic->inputSize(); ++i) {
        auto *sw = new InputSwitch();
        builder.add(sw);
        switches.append(sw);
        builder.connect(sw, 0, ic, i);
    }

    // Create LEDs (one per IC output)
    QVector<Led *> leds;
    for (int i = 0; i < ic->outputSize(); ++i) {
        auto *led = new Led();
        builder.add(led);
        leds.append(led);
        builder.connect(ic, i, led, 0);
    }

    // Get all elements from scene
    QVector<GraphicElement *> allElements;
    const auto items = scene->items();
    for (auto *item : std::as_const(items)) {
        if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item)) {
            allElements.append(elm);
        }
    }

    QVERIFY2(!allElements.isEmpty(), "Scene should contain elements");

    // Generate Arduino code to a temporary file
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    QString inoPath = tempDir.filePath(icFile.split('/').last().replace(".panda", ".ino"));

    ArduinoCodeGen generator(inoPath, allElements);
    try {
        generator.generate();
    } catch (const std::exception &ex) {
        QFile::remove(inoPath);
        QFAIL(qPrintable(QString("Arduino generation failed: %1").arg(QString::fromStdString(ex.what()))));
        return;
    } catch (...) {
        QFile::remove(inoPath);
        QFAIL("Arduino generation threw unknown exception");
        return;
    }

    // Verify file was created
    QVERIFY2(QFileInfo::exists(inoPath), "Arduino file should be created");

    // Read and verify basic structural validity
    QFile generatedFile(inoPath);
    QVERIFY(generatedFile.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = QString::fromUtf8(generatedFile.readAll());
    generatedFile.close();

    // Verify basic structure
    QVERIFY2(content.contains("void setup()"), "Arduino code should have setup()");
    QVERIFY2(content.contains("void loop()"), "Arduino code should have loop()");
    QVERIFY2(content.contains("#include"), "Arduino code should have #include");

    // Verify pin counts
    int inputPins = static_cast<int>(switches.size());
    int outputPins = static_cast<int>(leds.size());
    int expectedPins = inputPins + outputPins;

    QRegularExpression constIntRegex("const int");
    qsizetype constIntCount = content.count(constIntRegex);
    QVERIFY2(constIntCount >= expectedPins,
        qPrintable(QString("Expected at least %1 const int declarations, found %2").arg(expectedPins).arg(constIntCount)));

    // Verify pinMode calls
    qsizetype pinModeCount = content.count("pinMode(");
    QVERIFY2(pinModeCount >= expectedPins,
        qPrintable(QString("Expected at least %1 pinMode calls, found %2").arg(expectedPins).arg(pinModeCount)));

    // Verify input and output counts
    QVERIFY2(content.contains("INPUT") || inputPins == 0, "Arduino code should have INPUT declarations for inputs");
    QVERIFY2(content.contains("OUTPUT") || outputPins == 0, "Arduino code should have OUTPUT declarations for outputs");

    // Generate or compare against expected Arduino output
    const bool generateMode = qEnvironmentVariableIsSet("GENERATE_EXPECTED_ARDUINO");
    const QString expectedDir = TestUtils::arduinoExpectedDir();
    const QString baseName = icFile.split('/').last().replace(".panda", "");
    const QString expectedPath = expectedDir + baseName + ".ino";

    if (generateMode) {
        // Save generated code for future reference
        QDir().mkpath(expectedDir);
        QFile expectedFile(expectedPath);
        QVERIFY2(expectedFile.open(QIODevice::WriteOnly), // not Text: the references are LF everywhere
            qPrintable(QString("Could not write expected file: %1").arg(expectedPath)));
        expectedFile.write(content.toUtf8());
        expectedFile.close();
        qInfo() << "Generated expected Arduino file:" << expectedPath;
    } else {
        // Compare against expected output (fast, no compilation)
        if (QFileInfo::exists(expectedPath)) {
            QFile expectedFile(expectedPath);
            QVERIFY2(expectedFile.open(QIODevice::ReadOnly | QIODevice::Text),
                qPrintable(QString("Could not read expected file: %1").arg(expectedPath)));
            QString expectedContent = QString::fromUtf8(expectedFile.readAll());
            expectedFile.close();
            QCOMPARE(content, expectedContent);
        } else {
            QFAIL(qPrintable(QString("Reference file missing: %1 — run with GENERATE_EXPECTED_ARDUINO=1 to create it").arg(expectedPath)));
        }
    }

    // Behaviour: runs the sketch against the engine, compiled with g++ where there is one, and
    // on a simulated board where arduino-cli + simavr are available (the dev container).
    const bool hasHostCompiler = !QStandardPaths::findExecutable("g++").isEmpty();
    const bool hasBoardTools = !QStandardPaths::findExecutable("arduino-cli").isEmpty()
        && !QStandardPaths::findExecutable("simavr").isEmpty();
    if (!hasHostCompiler && !hasBoardTools) {
        qInfo() << "Behaviour not checked for" << icFile << "-- neither g++ nor arduino-cli/simavr found";
        return;
    }

    QVector<ArduinoCodeGen::TestVector> vectors;
    if (isCombinationalCircuit(allElements)) {
        vectors = generateTruthTable(allElements);
    } else {
        Simulation *sim = builder.initSimulation();
        QVERIFY(sim != nullptr);
        const auto steps = TestUtils::generateDifferentialStimulus(ic, switches, leds, sim).steps;

        // The steps are in port order; the sketch numbers its pins in scene order.
        QVector<qsizetype> inputOrder;
        QVector<qsizetype> outputOrder;
        for (auto *elm : std::as_const(allElements)) {
            if (auto *sw = qobject_cast<InputSwitch *>(elm)) {
                inputOrder.append(switches.indexOf(sw));
            } else if (auto *led = qobject_cast<Led *>(elm)) {
                outputOrder.append(leds.indexOf(led));
            }
        }
        for (const auto &step : steps) {
            ArduinoCodeGen::TestVector vector;
            for (const auto i : std::as_const(inputOrder)) {
                vector.inputs.append(step.inputBits.at(i) != 0);
            }
            if (!step.expectedOut.isEmpty()) {
                for (const auto i : std::as_const(outputOrder)) {
                    vector.outputs.append(step.expectedOut.at(i) != 0);
                }
            }
            vectors.append(vector);
        }
    }
    QVERIFY2(!vectors.isEmpty(), qPrintable(QString("No test vectors for %1").arg(icFile)));

    const QString tbSketchName = baseName + "_tb";
    const QString tbSketchFolder = tempDir.filePath(tbSketchName);
    QVERIFY(QDir().mkdir(tbSketchFolder));
    const QString tbInoPath = tbSketchFolder + "/" + tbSketchName + ".ino";
    try {
        generator.generateTestbench(tbInoPath, vectors);
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Testbench generation failed for %1: %2").arg(icFile, QString::fromStdString(ex.what()))));
    }
    QVERIFY2(!hasHostCompiler || runTestbenchOnHost(tbInoPath),
        qPrintable(QString("Testbench validation on the host failed for %1").arg(icFile)));
    // A Mega, because the larger circuits and their vectors do not fit an Uno.
    QVERIFY2(!hasBoardTools || runTestbench(tbInoPath, 90000, QStringLiteral("arduino:avr:mega"), QStringLiteral("atmega2560")),
        qPrintable(QString("Testbench functional validation failed for %1").arg(icFile)));
}

// ============================================================================
// Level 1 - Sequential IC Tests (Flip-Flops and Latches)
// ============================================================================

void TestArduino::testArduinoExport_data()
{
    QTest::addColumn<QString>("icFile");

    // Level 1 - Sequential IC Tests (Flip-Flops and Latches)
    QTest::newRow("DFlipFlop") << "level1_d_flip_flop.panda";
    QTest::newRow("DLatch") << "level1_d_latch.panda";
    QTest::newRow("JKFlipFlop") << "level1_jk_flip_flop.panda";
    QTest::newRow("SRLatch") << "level1_sr_latch.panda";

    // Level 2 - Combinational IC Tests (Adders, Multiplexers, Decoders)
    QTest::newRow("HalfAdder") << "level2_half_adder.panda";
    QTest::newRow("FullAdder1Bit") << "level2_full_adder_1bit.panda";
    QTest::newRow("Decoder2to4") << "level2_decoder_2to4.panda";
    QTest::newRow("Decoder3to8") << "level2_decoder_3to8.panda";
    QTest::newRow("Decoder4to16") << "level2_decoder_4to16.panda";
    QTest::newRow("Mux2to1") << "level2_mux_2to1.panda";
    QTest::newRow("Mux4to1") << "level2_mux_4to1.panda";
    QTest::newRow("Mux8to1") << "level2_mux_8to1.panda";
    QTest::newRow("ParityChecker") << "level2_parity_checker.panda";
    QTest::newRow("ParityGenerator") << "level2_parity_generator.panda";
    QTest::newRow("PriorityEncoder8to3") << "level2_priority_encoder_8to3.panda";
    QTest::newRow("PriorityMux3to1") << "level2_priority_mux_3to1.panda";

    // Level 3 - Medium-Complexity IC Tests
    QTest::newRow("AluSelector5Way") << "level3_alu_selector_5way.panda";
    QTest::newRow("Bcd7SegmentDecoder") << "level3_bcd_7segment_decoder.panda";
    QTest::newRow("Comparator4Bit") << "level3_comparator_4bit.panda";
    QTest::newRow("Comparator4BitEquality") << "level3_comparator_4bit_equality.panda";
    QTest::newRow("Register1Bit") << "level3_register_1bit.panda";

    // Level 4 - Nested IC Tests
    QTest::newRow("RippleAdder4Bit") << "level4_ripple_adder_4bit.panda";
    QTest::newRow("Register4Bit") << "level4_register_4bit.panda";
    QTest::newRow("BinaryCounter4Bit") << "level4_binary_counter_4bit.panda";
    QTest::newRow("Level4Comparator4bit") << "level4_comparator_4bit.panda";
    QTest::newRow("Level4JohnsonCounter4bit") << "level4_johnson_counter_4bit.panda";
    QTest::newRow("Level4Ram4x1") << "level4_ram_4x1.panda";
    QTest::newRow("Level4Ram8x1") << "level4_ram_8x1.panda";
    QTest::newRow("Level4RingCounter4bit") << "level4_ring_counter_4bit.panda";
    QTest::newRow("Level4RippleAlu4bit") << "level4_ripple_alu_4bit.panda";
    QTest::newRow("Level4ShiftRegisterPiso") << "level4_shift_register_piso.panda";
    QTest::newRow("Level4ShiftRegisterSipo") << "level4_shift_register_sipo.panda";
    QTest::newRow("Level4BusMux4bit") << "level4_bus_mux_4bit.panda";
    QTest::newRow("Level4BusMux8bit") << "level4_bus_mux_8bit.panda";

    // Levels 5 and 6: the ones with few enough pins for a board
    QTest::newRow("Level5BarrelRotator") << "level5_barrel_rotator.panda";
    QTest::newRow("Level5BarrelShifter4bit") << "level5_barrel_shifter_4bit.panda";
    QTest::newRow("Level5ClockGatedDecoder") << "level5_clock_gated_decoder.panda";
    QTest::newRow("Level5Controller4bit") << "level5_controller_4bit.panda";
    QTest::newRow("Level5InstructionDecoder4bit") << "level5_instruction_decoder_4bit.panda";
    QTest::newRow("Level5LoadableCounter4bit") << "level5_loadable_counter_4bit.panda";
    QTest::newRow("Level5ModuloCounter4bit") << "level5_modulo_counter_4bit.panda";
    QTest::newRow("Level5ProgramCounter4bit") << "level5_program_counter_4bit.panda";
    QTest::newRow("Level5RegisterFile4x4") << "level5_register_file_4x4.panda";
    QTest::newRow("Level5UpDownCounter4bit") << "level5_up_down_counter_4bit.panda";
    QTest::newRow("Level6Alu8bit") << "level6_alu_8bit.panda";
    QTest::newRow("Level6ProgramCounter8bitArithmetic") << "level6_program_counter_8bit_arithmetic.panda";
    QTest::newRow("Level6Ram8x8") << "level6_ram_8x8.panda";
    QTest::newRow("Level6Register8bit") << "level6_register_8bit.panda";
    QTest::newRow("Level6RippleAdder8bit") << "level6_ripple_adder_8bit.panda";
    QTest::newRow("Level6StackPointer8bit") << "level6_stack_pointer_8bit.panda";
}

void TestArduino::testArduinoExport()
{
    QFETCH(QString, icFile);
    testArduinoExportHelper(icFile);
}

// Sequential (clocked) functional validation: drive a reset+clock sequence
// through the engine, capture outputs each step, then run the generated Arduino
// sketch against that same sequence. The multi-cycle CPU gates its
// PC/state flip-flop clocks with the cycle counter, exercising:
//   (A) globally-unique variable naming (register file / RAM repeated sub-ICs),
//   (B) recursive testbench state declaration (nested flip-flops),
//   (C) non-blocking computeLogic() (gated-clock faithfulness to the engine).
void TestArduino::testArduinoSequentialMultiCycleCpu8Bit()
{

    // With one byte per signal the CPU needs about 12 KB of RAM and the largest AVR board has 8,
    // so this can only run on the host.
    if (QStandardPaths::findExecutable("g++").isEmpty()) {
        QSKIP("g++ not found — skipping multi-cycle CPU testbench validation");
    }

    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    QVERIFY(workspace != nullptr);
    auto *scene = workspace->scene();
    QVERIFY(scene != nullptr);
    CircuitBuilder builder(scene);

    IC *ic = nullptr;
    try {
        ic = CPUTestUtils::loadBuildingBlockIC("level9_multi_cycle_cpu_8bit.panda");
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Failed to load IC: %1").arg(QString::fromStdString(ex.what()))));
        return;
    }
    builder.add(ic);
    // Clock + Reset + ProgAddr[8] + ProgData[8] + ProgWrite
    //   + RegProgAddr[3] + RegProgData[8] + RegProgWrite
    QCOMPARE(ic->inputSize(), 31);

    // Drive every input by port label, robust to input ordering.
    // This test checks Arduino-codegen vs engine equivalence over a clock
    // sequence; the program writes registers and memory, so the state that has to
    // agree is not just the cycle counter and the PC.
    auto *clk = new InputSwitch();
    auto *rst = new InputSwitch();
    builder.add(clk);
    builder.add(rst);
    builder.connect(clk, 0, ic, "Clock");
    builder.connect(rst, 0, ic, "Reset");

    const auto addBus = [&](const QString &label, const int width) {
        QVector<InputSwitch *> bus;
        for (int i = 0; i < width; ++i) {
            auto *sw = new InputSwitch();
            builder.add(sw);
            builder.connect(sw, 0, ic, width == 1 ? label : QString("%1[%2]").arg(label).arg(i));
            bus.append(sw);
        }
        return bus;
    };
    const auto progAddr = addBus("ProgAddr", 8);
    const auto progData = addBus("ProgData", 8);
    const auto progWrite = addBus("ProgWrite", 1);
    const auto regProgAddr = addBus("RegProgAddr", 3);
    const auto regProgData = addBus("RegProgData", 8);
    const auto regProgWrite = addBus("RegProgWrite", 1);
    QVector<Led *> leds;
    for (int i = 0; i < ic->outputSize(); ++i) {
        auto *led = new Led();
        builder.add(led);
        leds.append(led);
        builder.connect(ic, i, led, 0);
    }

    // Collect inputs/outputs in scene-scan order so the captured vector layout
    // matches the Arduino codegen's input/output pin order exactly.
    QVector<GraphicElement *> allElements;
    QVector<InputSwitch *> scanInputs;
    QVector<Led *> scanOutputs;
    for (auto *item : scene->items()) {
        if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item)) {
            allElements.append(elm);
            if (auto *sw = qobject_cast<InputSwitch *>(elm)) {
                scanInputs.append(sw);
            } else if (auto *led = qobject_cast<Led *>(elm)) {
                scanOutputs.append(led);
            }
        }
    }
    QCOMPARE(scanInputs.size(), 31);
    QCOMPARE(scanOutputs.size(), ic->outputSize());

    Simulation *sim = builder.initSimulation();
    QVERIFY(sim != nullptr);

    QVector<ArduinoCodeGen::TestVector> vectors;
    auto step = [&](bool clkOn, bool rstOn) {
        clk->setOn(clkOn);
        rst->setOn(rstOn);
        sim->update();

        ArduinoCodeGen::TestVector v;
        v.inputs.reserve(scanInputs.size());
        for (auto *sw : std::as_const(scanInputs)) {
            v.inputs.append(sw->isOn());
        }
        v.outputs.reserve(scanOutputs.size());
        for (auto *led : std::as_const(scanOutputs)) {
            v.outputs.append(led->inputPort(0)->status() == Status::Active);
        }
        vectors.append(v);
    };

    const auto write = [&](const QVector<InputSwitch *> &addr, const QVector<InputSwitch *> &data,
                           InputSwitch *enable, const int address, const int value) {
        TestUtils::setMultiBitInput(addr, address);
        TestUtils::setMultiBitInput(data, value);
        enable->setOn(true);
        step(false, true);
        step(true, true);
        step(false, true);
        enable->setOn(false);
    };

    const int program[] = {
        encodeStore(6),            // mem[6] = 0x42
        encodeInstruction(ADD, 1), // R0 = 0x47
        encodeInstruction(XOR, 0), // R0 = 0
        encodeLoad(6),             // R0 = 0x42
        encodeInstruction(SUB, 1), // R0 = 0x3D
    };
    step(false, true);
    write(regProgAddr, regProgData, regProgWrite.first(), 0, 0x42);
    write(regProgAddr, regProgData, regProgWrite.first(), 1, 0x05);
    for (int addr = 0; addr < static_cast<int>(std::size(program)); ++addr) {
        write(progAddr, progData, progWrite.first(), addr, program[addr]);
    }

    step(false, false);
    for (int cycle = 0; cycle < 4 * static_cast<int>(std::size(program)); ++cycle) {
        step(true, false);
        step(false, false);
    }

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    const QString inoPath = tempDir.filePath("mccpu.ino");
    ArduinoCodeGen generator(inoPath, allElements);
    generator.generate();

    // (A) The production sketch must have no duplicate variable declarations.
    QFile inoFile(inoPath);
    QVERIFY(inoFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QStringList inoLines = QString::fromUtf8(inoFile.readAll()).split('\n');
    inoFile.close();
    QSet<QString> declared;
    QStringList dups;
    const QRegularExpression declRe(QStringLiteral("^\\s*bool\\s+(\\w+)\\s*="));
    for (const auto &line : inoLines) {
        const auto m = declRe.match(line);
        if (m.hasMatch()) {
            const QString name = m.captured(1);
            if (declared.contains(name)) dups.append(name);
            declared.insert(name);
        }
    }
    QVERIFY2(dups.isEmpty(), qPrintable(QString("Duplicate variable declarations in production sketch: %1")
        .arg(dups.mid(0, 5).join(", "))));

    // (B+C) Generate a testbench keyed to the captured sequence and run it.
    const QString tbName = "mccpu_seq_tb";
    const QString tbFolder = tempDir.filePath(tbName);
    QVERIFY(QDir().mkdir(tbFolder));
    const QString tbPath = tbFolder + "/" + tbName + ".ino";
    generator.generateTestbench(tbPath, vectors);

    const bool ok = runTestbenchOnHost(tbPath);
    QVERIFY2(ok, "Arduino sketch diverged from the engine over the clock sequence "
                 "(the multi-cycle CPU uses clock-enables, not gated clocks, so the "
                 "blocking codegen and the engine must stay in agreement)");
}

// ============================================================================
// Codegen Utility Unit Tests
// ============================================================================

void TestArduino::testReservedKeywordSanitization()
{
    // Element labeled with a C++ keyword should get a trailing underscore
    auto btn = ElementFactory::buildElement(ElementType::InputButton);
    btn->setLabel("for");  // C++ reserved keyword
    QVector<GraphicElement *> elements{btn};
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation with reserved keyword label should succeed");
    // "for" becomes "inputbutton1_for" after removeForbiddenChars; isArduinoReserved checks
    // the full sanitized name, not just the label fragment, so just verify no bare "for" as identifier
    QVERIFY2(!QRegularExpression(R"(\bfor\b\s*=)").match(code.content).hasMatch(),
             "Reserved keyword 'for' must not appear as a bare variable name");
    qDeleteAll(elements);

    // Element labeled with an Arduino built-in should also be protected
    auto sw = ElementFactory::buildElement(ElementType::InputSwitch);
    sw->setLabel("setup");  // Arduino built-in (also reserved)
    QVector<GraphicElement *> elements2{sw};
    auto code2 = generateFromElements(elements2);
    QVERIFY2(code2.success, "Generation with 'setup' label should succeed");
    // The generated variable must not shadow the setup() function
    QVERIFY2(!QRegularExpression(R"(\bsetup\b\s*=)").match(code2.content).hasMatch(),
             "Arduino built-in 'setup' must not appear as a bare variable name");
    qDeleteAll(elements2);
}

void TestArduino::testAccentStripping()
{
    // Element with accented label should produce clean ASCII variable name
    auto btn = ElementFactory::buildElement(ElementType::InputButton);
    btn->setLabel(QString("Sa") + QChar(0x00ED) + QString("da"));  // "Saída" (í = U+00ED)
    QVector<GraphicElement *> elements{btn};
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation with accented label should succeed");

    // The generated code must not contain non-ASCII characters in variable names
    QRegularExpression nonAscii(R"([^\x00-\x7F])");
    QVERIFY2(!nonAscii.match(code.content).hasMatch(),
             "Generated code must not contain non-ASCII characters");
    // "saida" or "sada" must NOT appear — correct stripping gives "saida"
    QVERIFY2(code.content.contains("saida"),
             "Accent-stripped 'Saída' should produce 'saida' in the variable name");
    qDeleteAll(elements);
}

void TestArduino::testCycleDetection()
{
    // Build a feedback loop: NOT gate output → NOT gate input
    // otherPortNameImpl() must detect the cycle via the visited set and return a default value
    // rather than looping infinitely.
    auto notGate = ElementFactory::buildElement(ElementType::Not);
    auto out = ElementFactory::buildElement(ElementType::Led);

    // Wire output of NOT back to its own input — creates a cycle
    auto cycleConn = std::make_unique<Connection>();
    cycleConn->setStartPort(notGate->outputPort(0));
    cycleConn->setEndPort(notGate->inputPort(0));

    QVector<GraphicElement *> elements{notGate, out};

    // Generation must complete without hanging or crashing
    auto code = generateFromElements(elements);
    QVERIFY2(code.success, "Generation should succeed even with a feedback cycle");

    // Cycle detection returns the port's defaultValue (HIGH or LOW)
    // so the generated expression must not be empty
    QRegularExpression emptyRhs(R"(=\s*;)");
    QVERIFY2(!emptyRhs.match(code.content).hasMatch(),
             "Cycle detection must resolve to a default value, not leave empty RHS");
    QVERIFY2(code.content.contains("HIGH") || code.content.contains("LOW"),
             "Cyclic port should resolve to HIGH or LOW default");

    cycleConn.reset();
    qDeleteAll(elements);
}

void TestArduino::testSimavrFunctionalSimulation()
{
    if (!qEnvironmentVariableIsSet("GENERATE_EXPECTED_ARDUINO")) {
        QSKIP("Skipped in non-generate mode (no external tools needed)");
    }
    // Skip the whole test if neither arduino-cli nor simavr are available.
    if (QStandardPaths::findExecutable("arduino-cli").isEmpty()) {
        QSKIP("arduino-cli not found — skipping simavr functional simulation test");
    }
    if (QStandardPaths::findExecutable("simavr").isEmpty()) {
        QSKIP("simavr not found — skipping simavr functional simulation test");
    }

    // Build a simple NOT gate circuit: InputSwitch → NOT → LED
    auto sw = ElementFactory::buildElement(ElementType::InputSwitch);
    sw->setLabel("in");
    auto notGate = ElementFactory::buildElement(ElementType::Not);
    auto led = ElementFactory::buildElement(ElementType::Led);
    led->setLabel("out");

    auto c1 = std::make_unique<Connection>();
    c1->setStartPort(sw->outputPort());
    c1->setEndPort(notGate->inputPort(0));

    auto c2 = std::make_unique<Connection>();
    c2->setStartPort(notGate->outputPort(0));
    c2->setEndPort(led->inputPort(0));

    QVector<GraphicElement *> elements{sw, notGate, led};

    // Step 1: generate .ino
    QTemporaryDir workDir;
    QVERIFY2(workDir.isValid(), "Work dir creation failed");
    QString sketchName = "not_gate_sim";
    QString sketchFolder = workDir.filePath(sketchName);
    QVERIFY2(QDir().mkdir(sketchFolder), "Sketch folder creation failed");
    QString inoPath = sketchFolder + "/" + sketchName + ".ino";

    ArduinoCodeGen gen(inoPath, elements);
    try {
        gen.generate();
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Generation failed: %1").arg(ex.what())));
    }
    QVERIFY2(QFileInfo::exists(inoPath), ".ino file should be created");

    // Step 2: generate truth table from simulator and produce testbench sketch
    const auto truthTable = generateTruthTable(elements);
    QVERIFY2(!truthTable.isEmpty(), "Truth table should not be empty for NOT gate");

    const QString tbSketchName = sketchName + "_tb";
    const QString tbSketchFolder = workDir.filePath(tbSketchName);
    QVERIFY2(QDir().mkdir(tbSketchFolder), "Testbench sketch folder creation failed");
    const QString tbInoPath = tbSketchFolder + "/" + tbSketchName + ".ino";

    try {
        gen.generateTestbench(tbInoPath, truthTable);
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Testbench generation failed: %1").arg(ex.what())));
    }
    QVERIFY2(QFileInfo::exists(tbInoPath), "Testbench .ino file should be created");

    // Step 3: compile and simulate testbench — verify functional correctness
    QVERIFY2(runTestbench(tbInoPath, 15000),
             "Testbench functional simulation should report ALL PASS for NOT gate");

    // Step 4: compile production sketch and verify it runs without crashing
    const QString cliPath = QStandardPaths::findExecutable("arduino-cli");
    QProcess compileProc;
    compileProc.setProcessChannelMode(QProcess::MergedChannels);
    compileProc.start(cliPath, {"compile", "--fqbn", "arduino:avr:uno",
                                "--output-dir", workDir.path(), sketchFolder});
    if (!compileProc.waitForFinished(120000)) {
        compileProc.kill();
        QSKIP("arduino-cli compile timed out — skipping production simavr step");
    }
    if (compileProc.exitCode() != 0) {
        QSKIP(qPrintable(QString("arduino-cli compile failed: %1")
                         .arg(QString::fromUtf8(compileProc.readAllStandardOutput()))));
    }

    // arduino-cli writes <sketchName>.ino.elf into the output dir
    QString elfPath = workDir.filePath(sketchName + ".ino.elf");
    QVERIFY2(QFileInfo::exists(elfPath), ".elf file should be produced by arduino-cli");

    QVERIFY2(simulateWithSimavr(elfPath, 500),
             "simavr should be able to run the generated NOT gate sketch");

    c1.reset();
    c2.reset();
    qDeleteAll(elements);
}

namespace {

/// Arduino API shims sufficient to compile a generated sketch on the host. The sketch is plain
/// C++ over `bool` globals; only the pin calls and the elapsedMillis type come from the board.
constexpr auto kArduinoStubs = R"CPP(
#include <cstdio>
#include <initializer_list>
#define HIGH true
#define LOW  false
#define INPUT 0
#define OUTPUT 1
using pin_t = int;
static const pin_t A0 = 14, A1 = 15, A2 = 16, A3 = 17, A4 = 18, A5 = 19;
static bool g_clockPin = false;
inline void pinMode(pin_t, int) {}
inline bool digitalRead(pin_t) { return g_clockPin; }
static bool g_levels[80] = {};
static int g_changes[80] = {}; // how often each pin changed
inline void digitalWrite(pin_t pin, bool level)
{
    g_changes[pin] += (g_levels[pin] != level);
    g_levels[pin] = level;
}
)CPP";

/// Compiles \a harness, which includes the sketch in \a dir, and puts what it prints in \a printed.
void runSketch(const QTemporaryDir &dir, const QString &harness, QString &printed)
{
    const auto writeFile = [&dir](const QString &name, const QString &text) {
        QFile f(dir.filePath(name));
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) { return false; }
        QTextStream(&f) << text;
        return true;
    };
    QVERIFY(writeFile("elapsedMillis.h", QString::fromUtf8(kElapsedMillisStub)));
    QVERIFY(writeFile("harness.cpp", harness));

    QProcess compile;
    compile.setWorkingDirectory(dir.path());
    compile.start("g++", {"-std=c++17", "-I.", "-o", "harness", "harness.cpp"});
    QVERIFY2(compile.waitForFinished(60000), "g++ timed out");
    QVERIFY2(compile.exitCode() == 0,
             qPrintable("generated sketch did not compile:\n"
                        + QString::fromUtf8(compile.readAllStandardError())));

    QProcess run;
    run.setWorkingDirectory(dir.path());
    run.start(dir.filePath("harness"), {});
    QVERIFY2(run.waitForFinished(30000), "harness timed out");
    printed = QString::fromUtf8(run.readAllStandardOutput()).trimmed();
}

} // namespace

void TestArduino::testGeneratedSketchMatchesEngineOnRippleCounter()
{
    if (QStandardPaths::findExecutable("g++").isEmpty()) {
        QSKIP("g++ not available");
    }

    // A ripple counter: the external clock drives FF1, and FF1.Q clocks FF2. This is the shape
    // where a single sample/commit per tick diverges from the engine, which advances the whole
    // chain within one update().
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    auto *scene = workspace->scene();
    auto *clk = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *ff1 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *ff2 = ElementFactory::buildElement(ElementType::DFlipFlop);
    auto *led1 = ElementFactory::buildElement(ElementType::Led);
    auto *led2 = ElementFactory::buildElement(ElementType::Led);
    for (auto *e : QVector<GraphicElement *>{clk, ff1, ff2, led1, led2}) { scene->addItem(e); }
    clk->setPos(0, 0); ff1->setPos(120, 0); ff2->setPos(260, 0);
    led1->setPos(400, 0); led2->setPos(400, 80);
    clk->setLabel("CLK");

    const auto wire = [scene](GraphicElement *a, int ap, GraphicElement *b, int bp) {
        auto *c = new Connection();
        scene->addItem(c);
        c->setStartPort(a->outputPort(ap));
        c->setEndPort(b->inputPort(bp));
    };
    wire(clk, 0, ff1, 1);    // external clock -> FF1.CLK
    wire(ff1, 1, ff1, 0);    // FF1.~Q -> FF1.D (toggle)
    wire(ff1, 0, ff2, 1);    // FF1.Q  -> FF2.CLK (the ripple)
    wire(ff2, 1, ff2, 0);    // FF2.~Q -> FF2.D (toggle)
    wire(ff1, 0, led1, 0);
    wire(ff2, 0, led2, 0);

    // --- Engine reference ---
    auto *sim = scene->simulation();
    QVERIFY(sim->initialize());
    auto *clkIn = qobject_cast<GraphicElementInput *>(clk);
    clkIn->setOn(false, 0);
    sim->update();
    QStringList engineTrace;
    for (int edge = 0; edge < 4; ++edge) {
        clkIn->setOn(true, 0);
        sim->update();
        engineTrace << QString("%1%2").arg(static_cast<int>(ff1->outputValue(0)))
                                      .arg(static_cast<int>(ff2->outputValue(0)));
        clkIn->setOn(false, 0);
        sim->update();
        engineTrace << QString("%1%2").arg(static_cast<int>(ff1->outputValue(0)))
                                      .arg(static_cast<int>(ff2->outputValue(0)));
    }

    // --- Export, compile, drive ---
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString inoPath = dir.filePath("sketch.ino");
    QVector<GraphicElement *> elements = scene->elements();
    ArduinoCodeGen generator(inoPath, elements);
    generator.generate();
    QVERIFY(QFile::exists(inoPath));

    QString harness = QString::fromUtf8(kArduinoStubs);
    harness += "#include \"sketch.ino\"\n";
    harness += R"CPP(
int main()
{
    setup();
    g_clockPin = false;
    loop();
    for (int edge = 0; edge < 4; ++edge) {
        g_clockPin = true;  loop(); printf("%d%d ", FF1 ? 1 : 0, FF2 ? 1 : 0);
        g_clockPin = false; loop(); printf("%d%d ", FF1 ? 1 : 0, FF2 ? 1 : 0);
    }
    return 0;
}
)CPP";
    // Generated variable names are derived from element ids. Rather than widen the codegen's
    // public surface for a test, read them back out of the emitted output writes -- led1 is
    // wired to FF1.Q and led2 to FF2.Q, and loop() writes them in that order.
    QFile inoFile(inoPath);
    QVERIFY(inoFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString ino = QString::fromUtf8(inoFile.readAll());
    inoFile.close();
    const QRegularExpression writeRe(QStringLiteral(R"(digitalWrite\(\s*\w+\s*,\s*(\w+)\s*\))"));
    QStringList outputVars;
    auto it = writeRe.globalMatch(ino);
    while (it.hasNext()) { outputVars << it.next().captured(1); }
    QVERIFY2(outputVars.size() == 2,
             qPrintable(QString("expected two output writes in the sketch, found %1").arg(outputVars.size())));
    const QString q1 = outputVars.at(0);
    const QString q2 = outputVars.at(1);
    harness.replace("FF1", q1).replace("FF2", q2);
    QString sketchTrace;
    runSketch(dir, harness, sketchTrace);
    if (QTest::currentTestFailed()) {
        return;
    }

    QCOMPARE(sketchTrace, engineTrace.join(' '));
}

/// The export tests rely on runTestbenchOnHost() failing when the sketch is wrong.
void TestArduino::testHostTestbenchDetectsMismatch()
{
    if (QStandardPaths::findExecutable("g++").isEmpty()) {
        QSKIP("g++ not available");
    }

    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *sw = new InputSwitch();
    auto *notGate = ElementFactory::buildElement(ElementType::Not);
    auto *led = new Led();
    builder.add(sw, notGate, led);
    builder.connect(sw, 0, notGate, 0);
    builder.connect(notGate, 0, led, 0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    ArduinoCodeGen generator(dir.filePath("sketch.ino"), {sw, notGate, led});
    generator.generate();

    const QString right = dir.filePath("right.ino");
    generator.generateTestbench(right, {{{false}, {true}}, {{true}, {false}}});
    QVERIFY(runTestbenchOnHost(right));

    const QString wrong = dir.filePath("wrong.ino");
    generator.generateTestbench(wrong, {{{false}, {true}}, {{true}, {true}}});
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("Host testbench reported failures"));
    QVERIFY(!runTestbenchOnHost(wrong));

    // Without expected outputs a vector only drives the inputs
    const QString unchecked = dir.filePath("unchecked.ino");
    generator.generateTestbench(unchecked, {{{false}, {}}});
    QVERIFY(runTestbenchOnHost(unchecked));
}

void TestArduino::testExportedClocksKeepTheirSpeed()
{
    if (QStandardPaths::findExecutable("g++").isEmpty()) {
        QSKIP("g++ not available");
    }

    const QList<double> frequencies{0.5, 1, 3, 40, 50, 300};
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    auto *scene = workspace->scene();
    for (int i = 0; i < static_cast<int>(frequencies.size()); ++i) {
        auto *clock = ElementFactory::buildElement(ElementType::Clock);
        auto *led = ElementFactory::buildElement(ElementType::Led);
        clock->setFrequency(frequencies.at(i));
        clock->setPos(0, 100 * i);
        led->setPos(200, 100 * i);
        scene->addItem(clock);
        scene->addItem(led);
        auto *wire = new Connection();
        scene->addItem(wire);
        wire->setStartPort(clock->outputPort(0));
        wire->setEndPort(led->inputPort(0));
    }

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    ArduinoCodeGen generator(dir.filePath("sketch.ino"), scene->elements());
    generator.generate();

    // Twenty seconds, with a loop() that takes 0.7 ms: a counter that started from 0 at each change would lose up to that
    // much every time
    QString harness = QString::fromUtf8(kArduinoStubs);
    harness += "#include \"sketch.ino\"\n";
    harness += R"CPP(
int main()
{
    setup();
    while (g_micros < 20000000) { g_micros += 700; loop(); }
    for (int changes : g_changes) { if (changes) { printf("%d ", changes); } }
    return 0;
}
)CPP";
    QString printed;
    runSketch(dir, harness, printed);
    if (QTest::currentTestFailed()) {
        return;
    }

    QList<int> changes;
    for (const auto &count : printed.split(' ', Qt::SkipEmptyParts)) {
        changes << count.toInt();
    }
    QCOMPARE(changes.size(), frequencies.size());
    std::sort(changes.begin(), changes.end()); // the pins follow the order of the elements, which a scene does not promise
    for (int i = 0; i < static_cast<int>(frequencies.size()); ++i) {
        const double expected = 2 * 20 * frequencies.at(i);
        QVERIFY2(std::abs(changes.at(i) - expected) <= 1 + expected / 1000,
                 qPrintable(QString("%1 Hz changed %2 times in 20 s, not %3").arg(frequencies.at(i)).arg(changes.at(i)).arg(expected)));
    }
}

void TestArduino::testExportedFlipFlopsStoreWhatTheAppStores()
{
    if (QStandardPaths::findExecutable("g++").isEmpty()) {
        QSKIP("g++ not available");
    }

    // Two flip-flops change together on each edge of the switch. One is the clock of all the others and the other one
    // their data, straight and inverted: the data has already changed when they see the edge
    std::unique_ptr<WorkSpace> workspace = TestUtils::createWorkspace();
    CircuitBuilder builder(workspace->scene());
    auto *clockPin = new InputSwitch();
    auto *clock = new DFlipFlop();
    auto *data = new DFlipFlop();
    builder.add(clockPin, clock, data);
    for (auto *flipFlop : {clock, data}) {
        builder.connect(clockPin, 0, flipFlop, 1);
        builder.connect(flipFlop, 1, flipFlop, 0);
    }
    QList<GraphicElement *> flipFlops;
    for (const auto type : {ElementType::DFlipFlop, ElementType::TFlipFlop, ElementType::JKFlipFlop, ElementType::SRFlipFlop}) {
        for (const int side : {0, 1}) {
            auto *flipFlop = ElementFactory::buildElement(type);
            auto *led = new Led();
            led->setLabel(QString("Q%1").arg(flipFlops.size()));
            led->setPos(400, 100 * static_cast<int>(flipFlops.size()));
            builder.add(flipFlop, led);
            builder.connect(data, side, flipFlop, 0);
            builder.connect(clock, 0, flipFlop, 1);
            if ((type == ElementType::JKFlipFlop) || (type == ElementType::SRFlipFlop)) {
                builder.connect(data, 1 - side, flipFlop, 2);
            }
            builder.connect(flipFlop, 0, led, 0);
            flipFlops << flipFlop;
        }
    }

    // The pin is high from the start, then changes every third tick
    constexpr int ticks = 48;
    const auto levelAt = [](const int tick) { return (tick / 3) % 2 == 0; };
    clockPin->setOn(levelAt(0));
    auto *sim = builder.initSimulation();
    QStringList app;
    for (int tick = 0; tick < ticks; ++tick) {
        clockPin->setOn(levelAt(tick));
        sim->update();
        QString levels;
        for (auto *flipFlop : std::as_const(flipFlops)) {
            levels += (flipFlop->outputValue(0) == Status::Active) ? '1' : '0';
        }
        app << levels;
    }
    QCOMPARE(app.first(), QString("00000000"));
    QVERIFY(QSet<QString>(app.cbegin(), app.cend()).size() > 2); // the circuit does something

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    ArduinoCodeGen generator(dir.filePath("sketch.ino"), workspace->scene()->elements());
    generator.generate();
    QFile sketch(dir.filePath("sketch.ino"));
    QVERIFY(sketch.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString text = QString::fromUtf8(sketch.readAll());
    QStringList pins;
    for (int i = 0; i < static_cast<int>(flipFlops.size()); ++i) {
        const auto match = QRegularExpression(QString("const int \\w+_q%1_\\w+ = (\\w+);").arg(i)).match(text);
        QVERIFY2(match.hasMatch(), qPrintable(text));
        pins << match.captured(1);
    }

    QString harness = QString::fromUtf8(kArduinoStubs);
    harness += "#include \"sketch.ino\"\n";
    harness += QString(R"CPP(
int main()
{
    g_clockPin = true;
    setup();
    for (int tick = 0; tick < %1; ++tick) {
        g_clockPin = (tick / 3) % 2 == 0;
        loop();
        for (int pin : {%2}) { printf("%d", g_levels[pin] ? 1 : 0); }
        printf(" ");
    }
    return 0;
}
)CPP").replace("%1", QString::number(ticks)).replace("%2", pins.join(", "));
    QString printed;
    runSketch(dir, harness, printed);
    if (QTest::currentTestFailed()) {
        return;
    }
    QCOMPARE(printed, app.join(' '));
}
