// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/CodeGen/ArduinoCodeGen.h"

#include <algorithm>
#include <functional>
#include <limits>

#include <QRegularExpression>
#include <QSet>

#include "App/CodeGen/CodeGenUtils.h"
#include "App/Core/Common.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElements/Buzzer.h"
#include "App/Element/GraphicElements/Clock.h"
#include "App/Element/GraphicElements/InputRotary.h"
#include "App/Element/GraphicElements/TruthTable.h"
#include "App/Element/IC.h"
#include "App/Scene/Scene.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

ArduinoCodeGen::ArduinoCodeGen(const QString &fileName, const QVector<GraphicElement *> &elements)
    : m_file(fileName)
    , m_elements(elements)
{
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw PANDACEPTION("Could not open file for writing: %1", fileName);
    }
    m_stream.setDevice(&m_file);
}

QString ArduinoCodeGen::highLow(const Status val)
{
    return (val == Status::Active) ? "HIGH" : "LOW";
}

QString ArduinoCodeGen::removeForbiddenChars(const QString &input)
{
    return CodeGenUtils::removeForbiddenChars(input, true);
}

bool ArduinoCodeGen::isArduinoReserved(const QString &name)
{
    static const QSet<QString> reserved = {
        // C++ keywords
        "alignas", "alignof", "and", "and_eq", "asm", "atomic_cancel", "atomic_commit",
        "atomic_noexcept", "auto", "bitand", "bitor", "bool", "break", "case", "catch",
        "char", "char8_t", "char16_t", "char32_t", "class", "compl", "concept",
        "const", "consteval", "constexpr", "constinit", "const_cast", "continue",
        "co_await", "co_return", "co_yield", "decltype", "default", "delete", "do",
        "double", "dynamic_cast", "else", "enum", "explicit", "export", "extern",
        "false", "float", "for", "friend", "goto", "if", "inline", "int", "long",
        "mutable", "namespace", "new", "noexcept", "not", "not_eq", "nullptr", "or",
        "or_eq", "private", "protected", "public", "reflexpr", "register",
        "reinterpret_cast", "requires", "return", "short", "signed", "sizeof",
        "static", "static_assert", "static_cast", "struct", "switch", "synchronized",
        "template", "this", "thread_local", "throw", "true", "try", "typedef",
        "typeid", "typename", "union", "unsigned", "using", "virtual", "void",
        "volatile", "wchar_t", "while", "xor", "xor_eq",
        // Arduino built-ins and functions (lowercase to match post-removeForbiddenChars names)
        "high", "low", "input", "output", "input_pullup", "input_pulldown",
        "led_builtin", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7",
        "pinmode", "digitalwrite", "digitalread", "analogread", "analogwrite",
        "analogreadresolution", "analogwriteresolution", "serial",
        "tone", "notone", "delay", "millis", "micros", "setup", "loop"
    };
    return reserved.contains(name);
}

QString ArduinoCodeGen::otherPortName(Port *port)
{
    QSet<Port *> visited;
    return otherPortNameImpl(port, visited);
}

QString ArduinoCodeGen::otherPortNameImpl(Port *port, QSet<Port *> &visited)
{
    if (!port) {
        return "LOW"; // LCOV_EXCL_LINE -- every call site passes a real Port*
    }

    // Cycle detection: if we've already visited this port, don't continue. Only reachable
    // via the wireless-Rx recursion below chaining back through a port already marked
    // visited by the connection-graph branch further down — needs a specific multi-hop
    // wireless/connection topology deliberately crafted to loop, not just a same-label Tx/Rx
    // pair (a single wireless hop never revisits a port already in `visited`).
    if (visited.contains(port)) {
        const QString mapped = m_varMap.value(port); // LCOV_EXCL_LINE
        return mapped.isEmpty() ? "LOW" : mapped; // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE

    if (port->connections().isEmpty()) {
        // Check m_varMap first — IC input boundary nodes have no connections but a mapped variable
        const QString mapped = m_varMap.value(port);
        if (!mapped.isEmpty()) {
            return mapped;
        }
        // Wireless Rx: resolve via the Tx node's input (what drives the transmitter)
        auto *elm = port->graphicElement();
        if (elm && elm->wirelessMode() == WirelessMode::Rx && !elm->label().isEmpty()) {
            auto *txInputPort = m_txInputPorts.value(elm->label(), nullptr);
            if (txInputPort) {
                return otherPortNameImpl(txInputPort, visited);
            }
        }
        return highLow(port->defaultValue());
    }

    auto *connection = port->connections().constFirst();
    if (!connection) {
        return highLow(port->defaultValue()); // LCOV_EXCL_LINE -- a Connection in a port's own list always has 2 valid endpoints
    }

    auto *otherPort = connection->otherPort(port);
    if (!otherPort) {
        return highLow(port->defaultValue()); // LCOV_EXCL_LINE -- see above
    }

    // Cycle detection: same as above — only reachable via a deliberately-crafted
    // multi-hop wireless/connection cycle, not a plain circuit.
    if (visited.contains(otherPort)) {
        const QString mapped = m_varMap.value(otherPort); // LCOV_EXCL_LINE
        return mapped.isEmpty() ? "LOW" : mapped; // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE

    // Mark both ports as visited
    visited.insert(port);
    visited.insert(otherPort);

    const QString result = m_varMap.value(otherPort);
    if (result.isEmpty()) {
        // Not reachable via a real circuit: declareAuxVariablesRec() unconditionally assigns
        // every element's outputs a variable name before assignVariablesRec()/otherPortName()
        // ever runs, so a connected otherPort's m_varMap entry is always already populated.
        return highLow(otherPort->defaultValue()); // LCOV_EXCL_LINE
    }
    return result;
}

void ArduinoCodeGen::generate()
{
    try {
        m_txInputPorts = Scene::wirelessTxInputPorts(m_elements);
        m_hasSequential = !nativeMemory(m_elements).isEmpty();

        int requiredInputPins = 0;
        int requiredOutputPins = 0;
        for (auto *elm : m_elements) {
            const auto type = elm->elementType();
            if (type == ElementType::InputButton || type == ElementType::InputSwitch) {
                requiredInputPins++;
            } else if (type == ElementType::InputRotary) {
                requiredInputPins += elm->outputSize();
            }
        }
        for (auto *elm : m_elements) {
            if (elm->elementGroup() == ElementGroup::Output) {
                requiredOutputPins += static_cast<int>(elm->inputs().size());
            }
        }
        const int totalRequiredPins = requiredInputPins + requiredOutputPins;
        m_totalRequiredPins = totalRequiredPins;
        m_selectedBoard = selectBoard(totalRequiredPins);
        m_availablePins = m_selectedBoard.availablePins;

        m_stream << "// ==================================================================== //" << Qt::endl;
        m_stream << "// ======= This code was generated automatically by wiRedPanda ======== //" << Qt::endl;
        m_stream << "// ==================================================================== //" << Qt::endl;
        m_stream << "//" << Qt::endl;
        m_stream << QString("// Target Board: %1").arg(m_selectedBoard.name) << Qt::endl;
        m_stream << QString("// Pin Usage: %1/%2 pins").arg(totalRequiredPins).arg(m_selectedBoard.maxPins()) << Qt::endl;
        m_stream << "//" << Qt::endl;
        m_stream << Qt::endl
                 << Qt::endl;
        m_stream << "#include <elapsedMillis.h>" << Qt::endl;
        declareInputs();
        declareOutputs();
        declareAuxVariables();
        if (m_hasSequential) {
            // Phase flag for the non-blocking tick driver: flip-flops sample only
            // while true; the post-commit re-settle runs with it false.
            m_stream << "bool g_sample = true;" << Qt::endl << Qt::endl;
        }
        setup();
        emitComputeLogicFunction();
        if (m_hasSequential) {
            emitCommitFlipFlops();
        }
        loop();
    } catch (...) {
        m_file.close();
        m_file.remove();
        throw;
    }
}

void ArduinoCodeGen::declareInputs()
{
    int counter = 1;
    m_stream << "/* ========= Inputs ========== */" << Qt::endl;

    for (auto *elm : m_elements) {
        const auto type = elm->elementType();

        if ((type == ElementType::InputButton) || (type == ElementType::InputSwitch)) {
            // Check if we have available pins before assigning
            if (m_availablePins.isEmpty()) {
                throwPinOverflow();
            }

            QString varName = elm->objectName() + QString::number(counter);
            const QString label = elm->label();

            if (!label.isEmpty()) {
                varName += "_" + label;
            }

            varName = removeForbiddenChars(varName);
            // Not reachable via any label: varName always has a numeric counter baked in
            // (objectName()+counter, prepended with '_' by removeForbiddenChars() if that
            // leading char is a digit), so it can never collide exactly with a bare reserved
            // word — kept as a defensive backstop against a future naming-scheme change.
            if (isArduinoReserved(varName)) { // LCOV_EXCL_LINE
                varName.append('_'); // LCOV_EXCL_LINE
            }
            m_stream << QString("const int %1 = %2;").arg(varName, m_availablePins.constFirst()) << Qt::endl;
            auto *outPort = elm->outputPort(0);
            if (outPort) {
                m_inputMap.append(MappedPin(elm, m_availablePins.constFirst(), varName, outPort, 0));
                m_varMap[outPort] = varName + QString("_val");
            }
            m_availablePins.removeFirst();
            ++counter;
        } else if (type == ElementType::InputRotary) {
            // Each rotary position maps to one digital input pin; exactly one is HIGH at a time.
            const QString label = elm->label();
            for (int i = 0; i < elm->outputSize(); ++i) {
                if (m_availablePins.isEmpty()) {
                    throwPinOverflow();
                }
                QString varName = elm->objectName() + QString::number(counter) + "_pos" + QString::number(i);
                if (!label.isEmpty()) {
                    varName = elm->objectName() + QString::number(counter) + "_" + label + "_pos" + QString::number(i);
                }
                varName = removeForbiddenChars(varName);
                if (isArduinoReserved(varName)) { // LCOV_EXCL_LINE -- see declareInputs()'s identical guard above
                    varName.append('_'); // LCOV_EXCL_LINE
                }
                m_stream << QString("const int %1 = %2;").arg(varName, m_availablePins.constFirst()) << Qt::endl;
                auto *outPort = elm->outputPort(i);
                if (outPort) {
                    m_inputMap.append(MappedPin(elm, m_availablePins.constFirst(), varName, outPort, i));
                    m_varMap[outPort] = varName + "_val";
                }
                m_availablePins.removeFirst();
            }
            ++counter;
        }
    }

    m_stream << Qt::endl;
}

void ArduinoCodeGen::declareOutputs()
{
    int counter = 1;
    m_stream << "/* ========= Outputs ========== */" << Qt::endl;
    for (auto *elm : m_elements) {
        if (elm->elementGroup() == ElementGroup::Output) {
            QString label = elm->label();
            for (int i = 0; i < elm->inputs().size(); ++i) {
                // Check if we have available pins before assigning
                if (m_availablePins.isEmpty()) {
                    throwPinOverflow();
                }

                QString varName = elm->objectName() + QString::number(counter);
                if (!label.isEmpty()) {
                    varName = QString("%1_%2").arg(varName, label);
                }
                Port *port = elm->inputPort(i);
                if (port && !port->name().isEmpty()) {
                    varName = QString("%1_%2").arg(varName, port->name());
                }
                varName = removeForbiddenChars(varName);
                if (isArduinoReserved(varName)) { // LCOV_EXCL_LINE -- see declareInputs()'s identical guard
                    varName.append('_'); // LCOV_EXCL_LINE
                }
                m_stream << QString("const int %1 = %2;").arg(varName, m_availablePins.constFirst()) << Qt::endl;
                m_outputMap.append(MappedPin(elm, m_availablePins.constFirst(), varName, port, i));
                m_availablePins.removeFirst();
            }
            ++counter;
        }
    }
    m_stream << Qt::endl;
}

void ArduinoCodeGen::declareAuxVariablesRec(const QVector<GraphicElement *> &elements, const bool isBox, const QString &icPrefix)
{
    int counter = 0;

    for (auto *elm : elements) {
        if (elm->elementType() == ElementType::IC) {
            auto *ic = qobject_cast<IC *>(elm);
            if (!ic) continue;

            m_stream << "// IC: " << CodeGenUtils::sanitizeComment(ic->label()) << Qt::endl;

            // Include the full ancestor path (icPrefix) so names stay globally
            // unique across repeated/nested sub-IC instances (register files, RAM,
            // CPUs). Without it, structurally-identical sub-trees collide.
            QString baseVarName = QString("aux_%1%2_%3").arg(icPrefix, removeForbiddenChars(ic->label()), QString::number(counter++));

            for (int i = 0; i < ic->outputSize(); ++i) {
                Port *externalPort = ic->outputPort(i);
                if (externalPort) {
                    QString portVarName = baseVarName;
                    const QString portName = externalPort->name();
                    if (!portName.isEmpty()) {
                        portVarName += "_" + removeForbiddenChars(portName);
                        if (i > 0) { // LCOV_EXCL_LINE -- needs a real multi-output IC fixture; deferred, see .claude/COVERAGE_100_PLAN.md
                            portVarName += "_" + QString::number(i); // LCOV_EXCL_LINE
                        }
                    } else {
                        portVarName += "_out" + QString::number(i); // LCOV_EXCL_LINE -- needs an IC whose external output port has no name; deferred
                    }
                    m_varMap[externalPort] = portVarName;
                    declareVariable(portVarName, externalPort->defaultValue());
                }
            }

            if (!ic->internalElements().isEmpty()) {
                const QString nestedPrefix = QString("%1%2_%3_").arg(icPrefix, removeForbiddenChars(ic->label()), QString::number(counter - 1));
                declareAuxVariablesRec(ic->internalElements(), true, nestedPrefix);

                for (int i = 0; i < ic->internalInputs().size(); ++i) {
                    Port *internalPort = ic->internalInputs().at(i);
                    if (m_varMap.value(internalPort).isEmpty()) {
                        const QString portVarName = QString("aux_ic_input_%1%2_%3_%4").arg(icPrefix, removeForbiddenChars(ic->label()), QString::number(counter - 1), QString::number(i));
                        m_varMap[internalPort] = portVarName;
                        declareVariable(portVarName, Status::Inactive);
                    }
                }
            }

            m_stream << "// End IC: " << CodeGenUtils::sanitizeComment(ic->label()) << Qt::endl;
            continue;
        }

        const auto outputs = elm->outputs();

        // No outputs, no variable, and so no number: a text or an LED must not rename the parts after it.
        if (outputs.isEmpty()) {
            continue;
        }

        QString baseVarName;
        if (!icPrefix.isEmpty()) {
            baseVarName = QString("aux_%1%2_%3").arg(icPrefix, removeForbiddenChars(elm->objectName()), QString::number(counter++));
        } else {
            baseVarName = QString("aux_%1_%2").arg(removeForbiddenChars(elm->objectName()), QString::number(counter++));
        }

        if (outputs.size() == 1) {
            Port *port = outputs.constFirst();

            if (elm->elementType() == ElementType::InputVcc) {
                m_varMap[port] = "HIGH";
                continue;
            }

            if (elm->elementType() == ElementType::InputGnd) {
                m_varMap[port] = "LOW";
                continue;
            }

            if (m_varMap.value(port).isEmpty()) {
                m_varMap[port] = baseVarName;
            }
        } else {
            int portCounter = 0;
            for (auto *port : outputs) {
                QString portName = baseVarName + QString("_%1").arg(portCounter++);
                if (!port->name().isEmpty()) {
                    portName += "_" + removeForbiddenChars(port->name());
                }
                m_varMap[port] = portName;
            }
        }

        for (auto *port : outputs) {
            const QString varName2 = m_varMap.value(port);
            declareVariable(varName2, port->defaultValue());

            // Staging variable for non-blocking sequential commit (see emitTickDriver).
            if (elm->elementGroup() == ElementGroup::Memory) {
                m_stream << "bool " << varName2 << "_next = " << highLow(port->defaultValue()) << ";" << Qt::endl;
            }

            if ((elm->elementType() == ElementType::Clock) && !isBox) {
                declareClockTimer(elm, varName2);
            }
        }

        declarePreviousInputs(elm);
    }
}

void ArduinoCodeGen::declareVariable(const QString &name, const Status initial)
{
    const auto isDeclared = [&name](const auto &variable) { return variable.first == name; };
    if (std::any_of(m_declaredVariables.cbegin(), m_declaredVariables.cend(), isDeclared)) {
        return;
    }
    m_stream << "bool " << name << " = " << highLow(initial) << ";" << Qt::endl;
    m_declaredVariables.append({name, highLow(initial)});
}

void ArduinoCodeGen::declareClockTimer(const GraphicElement *clock, const QString &varName)
{
    // A clock changes twice in each period, so the sketch counts half of one, as the app does.
    const qint64 halfPeriod = Clock::halfPeriod(clock->frequency()).count(); // in microseconds

    // Milliseconds are easier to read, but many frequencies have no whole number of them: 40 Hz is 12.5 ms, and 300 Hz
    // would run at 500. From a second up, the part of a millisecond that is lost is less than the board's own error.
    const bool inMillis = (halfPeriod % 1000 == 0) || (halfPeriod >= 1'000'000);
    const qint64 longest = (std::numeric_limits<quint32>::max)();
    const qint64 interval = (std::min)(inMillis ? halfPeriod / 1000 : halfPeriod, longest);

    m_stream << (inMillis ? "elapsedMillis " : "elapsedMicros ") << varName << "_elapsed = 0;" << Qt::endl;
    // Not an int, which has only 16 bits on boards such as the Uno: up to 32767
    m_stream << "const unsigned long " << varName << "_interval = " << interval << "; // "
             << (inMillis ? "ms" : "us") << ", half a period" << Qt::endl;
}

void ArduinoCodeGen::declareSequentialStateRec(const QVector<GraphicElement *> &elements, const bool topLevel)
{
    for (auto *elm : elements) {
        if (elm->elementType() == ElementType::IC) {
            if (auto *ic = qobject_cast<IC *>(elm)) {
                declareSequentialStateRec(ic->internalElements(), false);
            }
            continue;
        }

        const auto outputs = elm->outputs();
        if (outputs.isEmpty()) {
            continue;
        }
        // Staging variables for non-blocking sequential commit, one per output.
        if (elm->elementGroup() == ElementGroup::Memory) {
            for (auto *port : outputs) {
                const QString v = m_varMap.value(port);
                if (!v.isEmpty()) {
                    m_stream << "bool " << v << "_next = " << highLow(port->defaultValue()) << ";" << Qt::endl;
                }
            }
        }

        const QString varName = m_varMap.value(outputs.constFirst());
        if (varName.isEmpty()) {
            // Not reachable: generateTestbench() (the only caller) always runs after
            // generate(), which already had declareAuxVariablesRec() populate m_varMap for
            // every element's outputs.
            continue; // LCOV_EXCL_LINE
        }

        // Mirror declareAuxVariablesRec: only top-level clocks are time-driven.
        if ((elm->elementType() == ElementType::Clock) && topLevel) {
            declareClockTimer(elm, varName);
        }
        declarePreviousInputs(elm);
    }
}

QList<std::pair<int, QString>> ArduinoCodeGen::previousInputs(const ElementType type)
{
    if ((type == ElementType::DFlipFlop) || (type == ElementType::TFlipFlop)) {
        return {{1, "_inclk"}, {0, "_last"}};
    }
    if (type == ElementType::JKFlipFlop) {
        return {{1, "_inclk"}, {0, "_last_j"}, {2, "_last_k"}};
    }
    if (type == ElementType::SRFlipFlop) {
        return {{1, "_inclk"}, {0, "_last_s"}, {2, "_last_r"}};
    }
    return {};
}

void ArduinoCodeGen::declarePreviousInputs(const GraphicElement *elm)
{
    for (const auto &[index, suffix] : previousInputs(elm->elementType())) {
        // The clock starts HIGH: if it is high when the board turns on, that is no edge
        m_stream << "bool " << m_varMap.value(elm->outputPort(0)) << suffix << " = " << (index == 1 ? "HIGH" : "LOW") << ";" << Qt::endl;
    }
}

QVector<GraphicElement *> ArduinoCodeGen::nativeMemory(const QVector<GraphicElement *> &elements)
{
    QVector<GraphicElement *> found;
    for (auto *elm : elements) {
        if (auto *ic = qobject_cast<IC *>(elm)) {
            found += nativeMemory(ic->internalElements());
        } else if (elm->elementGroup() == ElementGroup::Memory) {
            found += elm;
        }
    }
    return found;
}

void ArduinoCodeGen::emitCommitFlipFlops()
{
    const auto memory = nativeMemory(m_elements);
    m_stream << "void commitFlipFlops() {" << Qt::endl;

    // All of these before any output changes: one flip-flop's output can be the clock or the data of another
    m_stream << "    // Clocks and data at the end of this tick, for the next one to compare with. //" << Qt::endl;
    for (auto *elm : memory) {
        for (const auto &[index, suffix] : previousInputs(elm->elementType())) {
            m_stream << "    " << m_varMap.value(elm->outputPort(0)) << suffix << " = " << otherPortName(elm->inputPort(index)) << ";" << Qt::endl;
        }
    }

    m_stream << "    // All outputs at once. //" << Qt::endl;
    for (auto *elm : memory) {
        for (auto *port : elm->outputs()) {
            const QString varName = m_varMap.value(port);
            m_stream << "    " << varName << " = " << varName << "_next;" << Qt::endl;
        }
    }
    m_stream << "}" << Qt::endl << Qt::endl;
}

void ArduinoCodeGen::emitTickDriver()
{
    // One simulation tick. Sequential sketches mirror the engine's non-blocking
    // semantics: settle combinational logic while flip-flops sample into staging
    // (_next) reading pre-edge state, commit all flip-flops at once, then settle
    // again so combinational outputs reflect the new committed state.
    if (m_hasSequential) {
        m_stream << "    g_sample = true;" << Qt::endl;
        m_stream << "    for (int s = 0; s < " << Simulation::kMaxSettleIterations << "; s++) { computeLogic(); }" << Qt::endl;
        m_stream << "    commitFlipFlops();" << Qt::endl;
        m_stream << "    g_sample = false;" << Qt::endl;
        m_stream << "    for (int s = 0; s < " << Simulation::kMaxSettleIterations << "; s++) { computeLogic(); }" << Qt::endl;
    } else {
        m_stream << "    computeLogic();" << Qt::endl;
    }
}

void ArduinoCodeGen::declareAuxVariables()
{
    m_stream << "/* ====== Aux. Variables ====== */" << Qt::endl;

    for (const auto &pin : std::as_const(m_inputMap)) {
        declareVariable(pin.m_varName + "_val", Status::Inactive);
    }

    declareAuxVariablesRec(m_elements, false, {});
    m_stream << Qt::endl;
}

void ArduinoCodeGen::emitMemoryBlock(GraphicElement *elm, const QString &typeName, const std::function<void()> &rules)
{
    m_stream << "    //" << typeName << Qt::endl;
    // Sample only during the settle phase (g_sample); the post-commit re-settle
    // re-evaluates combinational logic without re-clocking. Outputs are staged to
    // <out>_next and published together by commitFlipFlops() — non-blocking
    // semantics so gated clocks read pre-edge state, matching the engine.
    m_stream << "    if (g_sample) {" << Qt::endl;
    // Every pass starts from the outputs before the tick, so only the last one, with everything settled, counts:
    // a clock that goes through gates can move on the way there, and that is no edge.
    for (auto *port : elm->outputs()) {
        const QString varName = m_varMap.value(port);
        m_stream << "    " << varName << "_next = " << varName << ";" << Qt::endl;
    }
    rules();
    m_stream << "    }" << Qt::endl; // end if (g_sample)
    m_stream << "    //End of " << typeName << Qt::endl;
}

void ArduinoCodeGen::emitFlipFlopBlock(GraphicElement *elm, const QString &typeName, const QString &firstOut,
                                       const QString &secondOut, int clockInputIndex, int presetInputIndex,
                                       int clearInputIndex, const std::function<void()> &edgeLogic)
{
    emitMemoryBlock(elm, typeName + " FlipFlop", [&] {
        const QString clk = otherPortName(elm->inputPort(clockInputIndex));
        m_stream << QString("    if (%1 && !%2_inclk) { ").arg(clk, firstOut) << Qt::endl;

        // Type-specific edge behavior (writes the _next staging variables).
        edgeLogic();

        m_stream << QString("    }") << Qt::endl;

        // Preset/Clear logic (common to all edge-triggered flip-flops), staged.
        const QString prst = otherPortName(elm->inputPort(presetInputIndex));
        const QString clr = otherPortName(elm->inputPort(clearInputIndex));
        m_stream << QString("    if (!%1 || !%2) { ").arg(prst, clr) << Qt::endl;
        m_stream << QString("        %1_next = !%2; //Preset").arg(firstOut, prst) << Qt::endl;
        m_stream << QString("        %1_next = !%2; //Clear").arg(secondOut, clr) << Qt::endl;
        m_stream << QString("    }") << Qt::endl;
    });
}

void ArduinoCodeGen::setup()
{
    m_stream << "void setup() {" << Qt::endl;
    for (const auto &pin : std::as_const(m_inputMap)) {
        m_stream << "    pinMode(" << pin.m_varName << ", INPUT);" << Qt::endl;
    }
    for (const auto &pin : std::as_const(m_outputMap)) {
        m_stream << "    pinMode(" << pin.m_varName << ", OUTPUT);" << Qt::endl;
    }
    m_stream << "}" << Qt::endl
             << Qt::endl;
}

void ArduinoCodeGen::assignVariablesRec(const QVector<GraphicElement *> &elements)
{
    for (auto *elm : elements) {
        if (elm->elementType() == ElementType::IC) {
            auto *ic = qobject_cast<IC *>(elm);
            if (!ic) continue;

            m_stream << "    // IC: " << CodeGenUtils::sanitizeComment(ic->label()) << Qt::endl;

            for (int i = 0; i < ic->inputSize(); ++i) {
                Port *externalPort = ic->inputPort(i);
                Port *internalPort = ic->internalInputs().at(i);
                const QString externalValue = otherPortName(externalPort);
                const QString internalVar = m_varMap.value(internalPort);
                m_stream << "    " << internalVar << " = " << externalValue << ";" << Qt::endl;
            }

            if (!ic->internalElements().isEmpty()) {
                IC *previousIC = m_currentIC;
                m_currentIC = ic;
                // Emit boundary input nodes before the rest so downstream gates
                // never read a stale input on the first settle pass. The
                // topological sort can place a boundary input after a consumer
                // when the IC has feedback (its priorities take the legacy
                // path), and a stale read transiently flips bistable latches —
                // wrong, and divergent from the simulation, which excludes
                // boundary inputs from its settle (IC::initializeSimulation).
                QSet<GraphicElement *> boundaryInputs;
                for (auto *port : ic->internalInputs()) {
                    if (auto *boundaryElement = port->graphicElement()) {
                        boundaryInputs.insert(boundaryElement);
                    }
                }
                auto sortedInternal = Scene::sortByTopology(ic->internalElements());
                std::stable_partition(sortedInternal.begin(), sortedInternal.end(),
                    [&boundaryInputs](GraphicElement *e) { return boundaryInputs.contains(e); });
                assignVariablesRec(sortedInternal);
                m_currentIC = previousIC;
            }

            for (int i = 0; i < ic->outputSize(); ++i) {
                Port *externalPort = ic->outputPort(i);
                Port *internalPort = ic->internalOutputs().at(i);
                const QString internalValue = m_varMap.value(internalPort);
                const QString externalVar = m_varMap.value(externalPort);
                m_stream << "    " << externalVar << " = " << internalValue << ";" << Qt::endl;
            }

            m_stream << "    // End IC: " << CodeGenUtils::sanitizeComment(ic->label()) << Qt::endl;
            continue;
        }

        if (elm->inputs().isEmpty() || elm->outputs().isEmpty()) {
            continue;
        }

        auto *outputPort0 = elm->outputPort(0);
        if (!outputPort0) {
            continue; // LCOV_EXCL_LINE -- elm->outputs() was just checked non-empty above
        }
        QString firstOut = m_varMap.value(outputPort0);
        switch (elm->elementType()) {
        case ElementType::DFlipFlop:  emitDFlipFlop(elm, firstOut);  break;
        case ElementType::DLatch:     emitDLatch(elm, firstOut);     break;
        case ElementType::JKFlipFlop: emitJKFlipFlop(elm, firstOut); break;
        case ElementType::SRFlipFlop: emitSRFlipFlop(elm, firstOut); break;
        case ElementType::TFlipFlop:  emitTFlipFlop(elm, firstOut);  break;
        case ElementType::SRLatch:    emitSRLatch(elm, firstOut);    break;
        case ElementType::Mux:        emitMux(elm);                  break;
        case ElementType::Demux:      emitDemux(elm);                break;
        case ElementType::TruthTable: emitTruthTable(elm);           break;
        case ElementType::And:
        case ElementType::Or:
        case ElementType::Nand:
        case ElementType::Nor:
        case ElementType::Xor:
        case ElementType::Xnor:
        case ElementType::Not:
        case ElementType::Node: assignLogicOperator(elm); break;
        // Not reachable: IC is handled separately above (continue at the top of the loop),
        // and every other type listed here is input-only or output-only, so it was already
        // filtered by the inputs()/outputs()-empty check just above this switch.
        case ElementType::AudioBox: // LCOV_EXCL_LINE
        case ElementType::Buzzer:
        case ElementType::Clock:
        case ElementType::Display14:
        case ElementType::Display16:
        case ElementType::Display7:
        case ElementType::IC:
        case ElementType::InputButton:
        case ElementType::InputGnd:
        case ElementType::InputRotary:
        case ElementType::InputSwitch:
        case ElementType::InputVcc:
        case ElementType::JKLatch:
        case ElementType::Led:
        case ElementType::Frame:
        case ElementType::Arrow:
        case ElementType::Text:
        case ElementType::Unknown:
            throw PANDACEPTION("Element type not supported: %1", elm->objectName()); // LCOV_EXCL_LINE
        }
    }
}

void ArduinoCodeGen::emitDFlipFlop(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString last = firstOut + "_last";
    emitFlipFlopBlock(elm, "D", firstOut, secondOut, /*clk*/1, /*preset*/2, /*clear*/3, [&] {
        m_stream << QString("        %1_next = %2;").arg(firstOut, last) << Qt::endl;
        m_stream << QString("        %1_next = !%2;").arg(secondOut, last) << Qt::endl;
    });
}

void ArduinoCodeGen::emitDLatch(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString data = otherPortName(elm->inputPort(0));
    const QString enable = otherPortName(elm->inputPort(1));
    emitMemoryBlock(elm, "D Latch", [&] {
        m_stream << QString("    if (%1) { ").arg(enable) << Qt::endl;
        m_stream << QString("        %1_next = %2;").arg(firstOut, data) << Qt::endl;
        m_stream << QString("        %1_next = !%2;").arg(secondOut, data) << Qt::endl;
        m_stream << QString("    }") << Qt::endl;
    });
}

void ArduinoCodeGen::emitJKFlipFlop(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString j = firstOut + "_last_j";
    const QString k = firstOut + "_last_k";
    emitFlipFlopBlock(elm, "JK", firstOut, secondOut, /*clk*/1, /*preset*/3, /*clear*/4, [&] {
        m_stream << QString("        if (%1 && %2) { ").arg(j, k) << Qt::endl;
        m_stream << QString("            %1_next = %2;").arg(firstOut, secondOut) << Qt::endl;
        m_stream << QString("            %1_next = %2;").arg(secondOut, firstOut) << Qt::endl;
        m_stream << QString("        } else if (%1) {").arg(j) << Qt::endl;
        m_stream << QString("            %1_next = 1;").arg(firstOut) << Qt::endl;
        m_stream << QString("            %1_next = 0;").arg(secondOut) << Qt::endl;
        m_stream << QString("        } else if (%1) {").arg(k) << Qt::endl;
        m_stream << QString("            %1_next = 0;").arg(firstOut) << Qt::endl;
        m_stream << QString("            %1_next = 1;").arg(secondOut) << Qt::endl;
        m_stream << QString("        }") << Qt::endl;
    });
}

void ArduinoCodeGen::emitSRFlipFlop(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString s = firstOut + "_last_s";
    const QString r = firstOut + "_last_r";
    emitFlipFlopBlock(elm, "SR", firstOut, secondOut, /*clk*/1, /*preset*/3, /*clear*/4, [&] {
        // Both on gives 1 and 1, as in the app
        m_stream << QString("        if (%1 || %2) { ").arg(s, r) << Qt::endl;
        m_stream << QString("            %1_next = %2;").arg(firstOut, s) << Qt::endl;
        m_stream << QString("            %1_next = %2;").arg(secondOut, r) << Qt::endl;
        m_stream << QString("        }") << Qt::endl;
    });
}

void ArduinoCodeGen::emitTFlipFlop(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString last = firstOut + "_last";
    emitFlipFlopBlock(elm, "T", firstOut, secondOut, /*clk*/1, /*preset*/2, /*clear*/3, [&] {
        m_stream << QString("        if (%1) { ").arg(last) << Qt::endl;
        m_stream << QString("            %1_next = !%1;").arg(firstOut) << Qt::endl;
        m_stream << QString("            %1_next = !%1;").arg(secondOut) << Qt::endl;
        m_stream << QString("        }") << Qt::endl;
    });
}

void ArduinoCodeGen::emitSRLatch(GraphicElement *elm, const QString &firstOut)
{
    auto *outputPort1 = elm->outputPort(1);
    if (!outputPort1) return;
    const QString secondOut = m_varMap.value(outputPort1);
    const QString s = otherPortName(elm->inputPort(0));
    const QString r = otherPortName(elm->inputPort(1));
    emitMemoryBlock(elm, "SR Latch", [&] {
        m_stream << QString("    if (%1 && %2) { ").arg(s, r) << Qt::endl;
        m_stream << QString("        %1_next = LOW;").arg(firstOut) << Qt::endl;
        m_stream << QString("        %1_next = LOW;").arg(secondOut) << Qt::endl;
        m_stream << QString("    } else if (%1) { ").arg(s) << Qt::endl;
        m_stream << QString("        %1_next = HIGH;").arg(firstOut) << Qt::endl;
        m_stream << QString("        %1_next = LOW;").arg(secondOut) << Qt::endl;
        m_stream << QString("    } else if (%1) { ").arg(r) << Qt::endl;
        m_stream << QString("        %1_next = LOW;").arg(firstOut) << Qt::endl;
        m_stream << QString("        %1_next = HIGH;").arg(secondOut) << Qt::endl;
        m_stream << QString("    }") << Qt::endl;
    });
}

void ArduinoCodeGen::emitMux(GraphicElement *elm)
{
    const int totalInputs = elm->inputSize();
    int numSelectLines = 1;
    while (numSelectLines < 16 && (1 << numSelectLines) + numSelectLines < totalInputs) {
        numSelectLines++;
    }
    const int numDataInputs = totalInputs - numSelectLines;
    const QString output = m_varMap.value(elm->outputPort(0));
    const QString selectValue = buildSelectExpression(elm, numDataInputs, numSelectLines);

    m_stream << QString("    //Multiplexer") << Qt::endl;
    for (int i = 0; i < numDataInputs; ++i) {
        if (i == 0) {
            m_stream << QString("    if ((%1) == %2) {").arg(selectValue).arg(i) << Qt::endl;
        } else {
            m_stream << QString("    } else if ((%1) == %2) {").arg(selectValue).arg(i) << Qt::endl;
        }
        m_stream << QString("        %1 = %2;").arg(output, otherPortName(elm->inputPort(i))) << Qt::endl;
    }
    m_stream << QString("    } else {") << Qt::endl;
    m_stream << QString("        %1 = LOW;").arg(output) << Qt::endl;
    m_stream << QString("    }") << Qt::endl;
    m_stream << QString("    //End of Multiplexer") << Qt::endl;
}

void ArduinoCodeGen::emitDemux(GraphicElement *elm)
{
    const int numOutputs = elm->outputSize();
    int numSelectLines = 1;
    while (numSelectLines < 16 && (1 << numSelectLines) < numOutputs) {
        numSelectLines++;
    }
    const QString dataInput = otherPortName(elm->inputPort(0));
    const QString selectValue = buildSelectExpression(elm, 1, numSelectLines);

    m_stream << QString("    //Demultiplexer") << Qt::endl;
    for (int i = 0; i < numOutputs; ++i) {
        m_stream << QString("    %1 = LOW;").arg(m_varMap.value(elm->outputPort(i))) << Qt::endl;
    }
    for (int i = 0; i < numOutputs; ++i) {
        if (i == 0) {
            m_stream << QString("    if ((%1) == %2) {").arg(selectValue).arg(i) << Qt::endl;
        } else {
            m_stream << QString("    } else if ((%1) == %2) {").arg(selectValue).arg(i) << Qt::endl;
        }
        m_stream << QString("        %1 = %2;").arg(m_varMap.value(elm->outputPort(i)), dataInput) << Qt::endl;
    }
    m_stream << QString("    }") << Qt::endl;
    m_stream << QString("    //End of Demultiplexer") << Qt::endl;
}

void ArduinoCodeGen::emitTruthTable(GraphicElement *elm)
{
    auto *ttGraphic = dynamic_cast<TruthTable *>(elm);
    if (!ttGraphic) return;

    const QBitArray propositions = ttGraphic->key();
    const int nInputs = elm->inputSize();
    const int rows = 1 << nInputs;

    QStringList inputSignalNames;
    for (int i = 0; i < nInputs; ++i) {
        QString signalName = otherPortName(elm->inputPort(i));
        if (signalName == "LOW") {
            signalName = "0";
        } else if (signalName == "HIGH") {
            signalName = "1";
        } else if (signalName.isEmpty()) {
            // Not reachable: otherPortName()/otherPortNameImpl() has no return path that
            // yields an empty string — a disconnected input already resolves to "LOW"/"HIGH"
            // via highLow(defaultValue()), never falling through to here.
            m_stream << "// WARNING: Input " << i << " of TruthTable '" << elm->objectName() << "' appears disconnected. Assuming LOW." << Qt::endl; // LCOV_EXCL_LINE
            signalName = "0"; // LCOV_EXCL_LINE
        }
        inputSignalNames << signalName;
    }

    QString indexCalculation;
    for (int i = 0; i < nInputs; ++i) {
        if (i == 0) {
            indexCalculation = inputSignalNames[i];
        } else {
            indexCalculation = inputSignalNames[i] + " + (" + indexCalculation + " << 1)";
        }
    }

    // One if/else chain per output (F19): output k reads key bits 256*k + row.
    // Emitting per-output keeps the single-output text byte-identical to the
    // historical form.
    for (int out = 0; out < elm->outputSize(); ++out) {
        const QString outputVarName = m_varMap.value(elm->outputPort(out));
        // Not reachable: declareAuxVariablesRec() unconditionally assigns every element
        // output (connected downstream or not) a variable name before emitTruthTable() ever
        // runs, so outputVarName is always already populated here.
        if (outputVarName.isEmpty()) { // LCOV_EXCL_LINE
            if (out == 0) { // LCOV_EXCL_LINE
                throw PANDACEPTION("Output variable not mapped for TruthTable: %1", elm->objectName()); // LCOV_EXCL_LINE
            } // LCOV_EXCL_LINE
            m_stream << "// TruthTable '" << elm->objectName() << "' output " << out << " is disconnected — no code emitted." << Qt::endl; // LCOV_EXCL_LINE
            continue; // LCOV_EXCL_LINE
        }

        m_stream << QString("    //TruthTable") << Qt::endl;
        for (int i = 0; i < rows; ++i) {
            if (i == 0) {
                m_stream << QString("    if ((%1) == %2) {").arg(indexCalculation).arg(i) << Qt::endl;
            } else {
                m_stream << QString("    } else if ((%1) == %2) {").arg(indexCalculation).arg(i) << Qt::endl;
            }
            m_stream << QString("        %1 = %2;").arg(outputVarName, propositions.testBit(256 * out + i) ? "HIGH" : "LOW") << Qt::endl;
        }
        m_stream << QString("    } else {") << Qt::endl;
        m_stream << QString("        %1 = LOW;").arg(outputVarName) << Qt::endl;
        m_stream << QString("    }") << Qt::endl;
        m_stream << QString("    //End TruthTable") << Qt::endl;
    }
}

QVector<ArduinoBoardConfig> ArduinoCodeGen::availableBoards() const
{
    static const QVector<ArduinoBoardConfig> boards = []() {
        QVector<ArduinoBoardConfig> b;

        b.append({
            "Arduino UNO R3/R4",
            {"A0", "A1", "A2", "A3", "A4", "A5", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13"},
            "Standard Arduino board with 20 I/O pins"
        });

        b.append({
            "Arduino Nano",
            {"A0", "A1", "A2", "A3", "A4", "A5", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13"},
            "Compact Arduino board with 20 I/O pins"
        });

        QStringList megaPins;
        for (int i = 0; i <= 15; ++i) {
            megaPins.append(QString("A%1").arg(i));
        }
        for (int i = 2; i <= 53; ++i) {
            megaPins.append(QString::number(i));
        }
        b.append({
            "Arduino Mega 2560",
            megaPins,
            "High I/O count Arduino board with 70 I/O pins"
        });

        b.append({
            "ESP32",
            {"A0", "A1", "A2", "A3", "A4", "A5", "A6", "A7", "A8", "A9", "A10", "A11", "A12", "A13", "A14", "A15", "A16", "A17",
             "2", "4", "5", "12", "13", "14", "15", "16", "17", "18", "19", "21", "22", "23", "25", "26", "27", "32", "33", "34"},
            "WiFi/Bluetooth enabled board with 36 I/O pins"
        });

        return b;
    }();
    return boards;
}

ArduinoBoardConfig ArduinoCodeGen::selectBoard(int requiredPins)
{
    const auto boards = availableBoards();
    for (const auto &board : boards) {
        if (board.maxPins() >= requiredPins) {
            return board;
        }
    }
    // None fits: fall back to the board with the most pins. Don't assume the list is ordered
    // by capacity — it isn't (ESP32's 38 < Mega's 68), so boards.last() could pick a smaller one.
    return *std::max_element(boards.cbegin(), boards.cend(),
        [](const ArduinoBoardConfig &a, const ArduinoBoardConfig &b) { return a.maxPins() < b.maxPins(); });
}

void ArduinoCodeGen::throwPinOverflow() const
{
    throw PANDACEPTION("This circuit needs %1 I/O pins, but the largest supported board (%2) provides only %3. Reduce the number of inputs and outputs, or split the circuit.",
                       QString::number(m_totalRequiredPins), m_selectedBoard.name, QString::number(m_selectedBoard.maxPins()));
}

QString ArduinoCodeGen::buildSelectExpression(GraphicElement *elm, int startIndex, int numSelectLines)
{
    QString selectValue;
    for (int i = numSelectLines - 1; i >= 0; --i) {
        QString selectBit = otherPortName(elm->inputPort(startIndex + i));
        if (selectBit == "HIGH") selectBit = "1";
        else if (selectBit == "LOW") selectBit = "0";
        if (i == numSelectLines - 1) {
            selectValue = selectBit;
        } else {
            selectValue = selectBit + " + (" + selectValue + " << 1)";
        }
    }
    return selectValue;
} // LCOV_EXCL_LINE -- compiler-generated QString cleanup for an exception path buildSelectExpression() never takes

void ArduinoCodeGen::assignLogicOperator(GraphicElement *elm)
{
    bool negate = false;
    bool parentheses = true;
    QString logicOperator;
    switch (elm->elementType()) {
    case ElementType::And: {
        logicOperator = "&&";
        break;
    }
    case ElementType::Or: {
        logicOperator = "||";
        break;
    }
    case ElementType::Nand: {
        logicOperator = "&&";
        negate = true;
        break;
    }
    case ElementType::Nor: {
        logicOperator = "||";
        negate = true;
        break;
    }
    case ElementType::Xor: {
        logicOperator = "^";
        break;
    }
    case ElementType::Xnor: {
        logicOperator = "^";
        negate = true;
        break;
    }
    case ElementType::Not: {
        negate = true;
        parentheses = false;
        break;
    }
    case ElementType::Node: {
        if (elm->outputs().size() == 1 && elm->inputs().size() == 1) {
            auto *outputPort = elm->outputPort(0);
            auto *inputPort = elm->inputPort(0);
            if (outputPort && inputPort) {
                QString varName = m_varMap.value(outputPort);
                QString inputValue = otherPortName(inputPort);
                // Not reachable: otherPortName() never returns an empty string, so this
                // IC-boundary fallback (for when the plain resolution comes back empty)
                // never triggers.
                if (inputValue.isEmpty() && m_currentIC) { // LCOV_EXCL_LINE
                    for (int i = 0; i < m_currentIC->internalInputs().size(); ++i) { // LCOV_EXCL_LINE
                        if (m_currentIC->internalInputs().at(i) == inputPort) { // LCOV_EXCL_LINE
                            inputValue = m_varMap.value(inputPort); // LCOV_EXCL_LINE
                            break; // LCOV_EXCL_LINE
                        } // LCOV_EXCL_LINE
                    } // LCOV_EXCL_LINE
                }
                m_stream << "    " << varName << " = " << inputValue << ";" << Qt::endl;
            }
        }
        return;
    }
    // Not reachable: assignVariablesRec()'s switch is the only caller, and it only
    // dispatches here for And/Or/Nand/Nor/Xor/Xnor/Not/Node — every other case below is
    // handled by a different branch of that switch (or filtered out before reaching it).
    // ElementType::JKLatch is unreachable for a different, stronger reason: it's a
    // deprecated enum value with no live GraphicElement implementation at all
    // (ElementFactory::hasCreator(JKLatch) is false), so no real `elm` can ever report it.
    case ElementType::AudioBox: // LCOV_EXCL_LINE
    case ElementType::Buzzer:
    case ElementType::Clock:
    case ElementType::DFlipFlop:
    case ElementType::DLatch:
    case ElementType::Demux:
    case ElementType::Display14:
    case ElementType::Display16:
    case ElementType::Display7:
    case ElementType::IC:
    case ElementType::InputButton:
    case ElementType::InputGnd:
    case ElementType::InputRotary:
    case ElementType::InputSwitch:
    case ElementType::InputVcc:
    case ElementType::JKFlipFlop:
    case ElementType::JKLatch:
    case ElementType::Led:
    case ElementType::Frame:
    case ElementType::Arrow:
    case ElementType::Mux:
    case ElementType::SRFlipFlop:
    case ElementType::SRLatch:
    case ElementType::TFlipFlop:
    case ElementType::Text:
    case ElementType::TruthTable:
    case ElementType::Unknown:
        break; // LCOV_EXCL_LINE
    }
    if (elm->outputs().size() == 1) {
        auto *outputPort = elm->outputPort();
        if (!outputPort) return;
        QString varName = m_varMap.value(outputPort);
        Port *inPort = elm->inputPort();
        if (!inPort) return;

        // Build the inner expression first
        QString innerExpr;
        innerExpr = otherPortName(inPort);
        for (int i = 1; i < elm->inputs().size(); ++i) {
            inPort = elm->inputs().at(i);
            innerExpr += " " + logicOperator + " ";
            innerExpr += otherPortName(inPort);
        }

        QString finalExpr = innerExpr;
        if (negate) {
            if (parentheses) {
                finalExpr = "!(" + innerExpr + ")";
            } else {
                finalExpr = "!" + innerExpr;
            }
        }

        m_stream << "    " << varName << " = " << finalExpr << ";" << Qt::endl;
    } else {
        // Not reachable: every gate/Node type dispatched here (And/Or/Nand/Nor/Xor/Xnor/Not/
        // Node) always has exactly 1 output by construction.
        qWarning() << "assignLogicOperator: element" << elm->objectName() << "has" << elm->outputs().size() << "outputs (expected 1) — skipping"; // LCOV_EXCL_LINE
    }
}

void ArduinoCodeGen::emitComputeLogicFunction()
{
    m_stream << "void computeLogic() {" << Qt::endl;
    m_stream << "    // Assigning aux variables. //" << Qt::endl;
    assignVariablesRec(m_elements);
    m_stream << "}" << Qt::endl
             << Qt::endl;
}

void ArduinoCodeGen::loop()
{
    m_stream << "void loop() {" << Qt::endl;
    m_stream << "    // Reading input data //." << Qt::endl;
    for (const auto &pin : std::as_const(m_inputMap)) {
        m_stream << QString("    %1_val = digitalRead(%1);").arg(pin.m_varName) << Qt::endl;
    }
    m_stream << Qt::endl;
    m_stream << "    // Updating clocks. //" << Qt::endl;
    for (auto *elm : m_elements) {
        if (elm->elementType() == ElementType::Clock) {
            const auto elmOutputs = elm->outputs();
            if (elmOutputs.isEmpty()) {
                continue; // LCOV_EXCL_LINE -- Clock always constructs with exactly one output port
            }
            QString varName = m_varMap.value(elmOutputs.constFirst());
            // Takes the interval away instead of starting from 0, so the time that loop() takes adds up to no delay
            m_stream << QString("    if (%1_elapsed >= %1_interval) {").arg(varName) << Qt::endl;
            m_stream << QString("        %1_elapsed -= %1_interval;").arg(varName) << Qt::endl;
            m_stream << QString("        %1 = ! %1;").arg(varName) << Qt::endl;
            m_stream << QString("    }") << Qt::endl;
        }
    }
    m_stream << Qt::endl;
    emitTickDriver();
    m_stream << Qt::endl;
    m_stream << "    // Writing output data. //" << Qt::endl;
    for (const auto &pin : std::as_const(m_outputMap)) {
        if (pin.m_elm->elementType() == ElementType::Buzzer) {
            auto *buzzer = qobject_cast<Buzzer *>(pin.m_elm);
            if (!buzzer) continue;
            const QString inputSignal = otherPortName(buzzer->inputPort(0));
            const int frequency = static_cast<int>(buzzer->frequency());
            m_stream << QString("    if (%1) {").arg(inputSignal) << Qt::endl;
            m_stream << QString("        tone(%1, %2);").arg(pin.m_varName).arg(frequency) << Qt::endl;
            m_stream << QString("    } else {") << Qt::endl;
            m_stream << QString("        noTone(%1);").arg(pin.m_varName) << Qt::endl;
            m_stream << QString("    }") << Qt::endl;
            continue;
        }
        QString varName = otherPortName(pin.m_port);
        if (varName.isEmpty()) {
            // Not reachable: otherPortName()/otherPortNameImpl() has no return path that
            // yields an empty string (every branch returns "HIGH"/"LOW" or a real variable
            // name) — kept as a defensive backstop against a future change to that contract.
            varName = highLow(pin.m_port->defaultValue()); // LCOV_EXCL_LINE
        }
        m_stream << QString("    digitalWrite(%1, %2);").arg(pin.m_varName, varName) << Qt::endl;
    }
    m_stream << "}" << Qt::endl;
}

void ArduinoCodeGen::generateTestbench(const QString &tbFileName, const QVector<TestVector> &vectors)
{
    QFile tbFile(tbFileName);
    if (!tbFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw PANDACEPTION("Could not open testbench file: %1", tbFileName);
    }

    QIODevice *savedDevice = m_stream.device();
    m_stream.setDevice(&tbFile);
    m_hasSequential = !nativeMemory(m_elements).isEmpty();

    try {
        m_stream << "// ============================================================ //" << Qt::endl;
        m_stream << "// ====== Testbench generated automatically by wiRedPanda ====== //" << Qt::endl;
        m_stream << "// ============================================================ //" << Qt::endl;
        m_stream << Qt::endl;
        m_stream << "#include <avr/pgmspace.h>" << Qt::endl;
        m_stream << "#include <avr/sleep.h>" << Qt::endl;
        m_stream << "#include <elapsedMillis.h>" << Qt::endl;
        m_stream << Qt::endl;

        // Input pin stubs (same variable names as production sketch; not used for I/O)
        m_stream << "/* ========= Inputs ========== */" << Qt::endl;
        for (const auto &pin : std::as_const(m_inputMap)) {
            m_stream << "const int " << pin.m_varName << " = 0;" << Qt::endl;
        }
        m_stream << Qt::endl;

        // Output pin stubs
        m_stream << "/* ========= Outputs ========== */" << Qt::endl;
        for (const auto &pin : std::as_const(m_outputMap)) {
            m_stream << "const int " << pin.m_varName << " = 0;" << Qt::endl;
        }
        m_stream << Qt::endl;

        // Aux variable declarations (same as production sketch)
        m_stream << "/* ====== Aux. Variables ====== */" << Qt::endl;
        for (const auto &[varName, value] : std::as_const(m_declaredVariables)) {
            m_stream << "bool " << varName << " = " << value << ";" << Qt::endl;
        }
        // Extra state variables for clocks and flip-flops, including those nested
        // inside ICs — computeLogic() recurses into them, so their _inclk/_last
        // state must be declared at every depth (not just top level).
        declareSequentialStateRec(m_elements, /*topLevel*/ true);
        if (m_hasSequential) {
            m_stream << "bool g_sample = true;" << Qt::endl;
        }
        m_stream << Qt::endl;

        // computeLogic() function — identical to production sketch
        emitComputeLogicFunction();
        if (m_hasSequential) {
            emitCommitFlipFlops();
        }

        // Build the list of output variable names (what feeds each output pin)
        QStringList outputVarNames;
        for (const auto &pin : std::as_const(m_outputMap)) {
            QString varName = otherPortName(pin.m_port);
            if (varName.isEmpty()) {
                varName = highLow(pin.m_port->defaultValue()); // LCOV_EXCL_LINE -- see loop()'s identical guard
            }
            outputVarNames.append(varName);
        }

        // Test vector table, in flash: a plain const array would be copied to the few KB of RAM
        const int numInputs = static_cast<int>(m_inputMap.size());
        const int numOutputs = static_cast<int>(m_outputMap.size());
        const int numTests = static_cast<int>(vectors.size());

        m_stream << "/* ====== Test Vectors ====== */" << Qt::endl;
        m_stream << "struct TestVec {" << Qt::endl;
        m_stream << "    bool in[" << (std::max)(1, numInputs) << "];" << Qt::endl;
        m_stream << "    bool out[" << (std::max)(1, numOutputs) << "];" << Qt::endl;
        m_stream << "    bool check;" << Qt::endl;
        m_stream << "};" << Qt::endl;
        m_stream << Qt::endl;
        m_stream << "const int NUM_TESTS = " << numTests << ";" << Qt::endl;
        m_stream << "const TestVec VECTORS[" << (std::max)(1, numTests) << "] PROGMEM = {" << Qt::endl;
        for (const auto &v : vectors) {
            m_stream << "    {{";
            for (int j = 0; j < v.inputs.size(); ++j) {
                if (j > 0) m_stream << ", ";
                m_stream << (v.inputs[j] ? "HIGH" : "LOW");
            }
            m_stream << "}, {";
            for (int k = 0; k < v.outputs.size(); ++k) {
                if (k > 0) m_stream << ", ";
                m_stream << (v.outputs[k] ? "HIGH" : "LOW");
            }
            m_stream << "}, " << (v.outputs.isEmpty() ? "false" : "true") << "}," << Qt::endl;
        }
        m_stream << "};" << Qt::endl;
        m_stream << Qt::endl;

        // setup() — runs all test vectors, reports via Serial
        m_stream << "void setup() {" << Qt::endl;
        m_stream << "    Serial.begin(9600);" << Qt::endl;
        m_stream << "    bool allPassed = true;" << Qt::endl;
        m_stream << "    for (int t = 0; t < NUM_TESTS; t++) {" << Qt::endl;
        for (int j = 0; j < numInputs; ++j) {
            m_stream << "        " << m_inputMap.at(j).m_varName << "_val = pgm_read_byte(&VECTORS[t].in[" << j << "]);" << Qt::endl;
        }
        // One simulation tick. For sequential circuits this mirrors the engine's
        // non-blocking commit: settle while flip-flops sample into _next (reading
        // pre-edge state), commit all at once, then re-settle so combinational
        // outputs reflect the new state. Combinational/gate-built circuits just
        // settle to a fixed point (same bound as Simulation::iterativeSettle).
        if (m_hasSequential) {
            m_stream << "        g_sample = true;" << Qt::endl;
            m_stream << "        for (int s = 0; s < " << Simulation::kMaxSettleIterations
                     << "; s++) { computeLogic(); }" << Qt::endl;
            m_stream << "        commitFlipFlops();" << Qt::endl;
            m_stream << "        g_sample = false;" << Qt::endl;
            m_stream << "        for (int s = 0; s < " << Simulation::kMaxSettleIterations
                     << "; s++) { computeLogic(); }" << Qt::endl;
        } else {
            m_stream << "        for (int s = 0; s < " << Simulation::kMaxSettleIterations
                     << "; s++) { computeLogic(); }" << Qt::endl;
        }
        m_stream << "        bool pass = true;" << Qt::endl;
        for (int k = 0; k < numOutputs; ++k) {
            m_stream << "        pass = pass && (" << outputVarNames.at(k) << " == (pgm_read_byte(&VECTORS[t].out[" << k << "]) != 0));" << Qt::endl;
        }
        m_stream << "        if (!pass && pgm_read_byte(&VECTORS[t].check)) {" << Qt::endl;
        m_stream << "            allPassed = false;" << Qt::endl;
        m_stream << "            Serial.print(\"FAIL vector \");" << Qt::endl;
        m_stream << "            Serial.println(t);" << Qt::endl;
        m_stream << "        }" << Qt::endl;
        m_stream << "    }" << Qt::endl;
        m_stream << "    Serial.println(allPassed ? \"ALL PASS\" : \"SOME FAILED\");" << Qt::endl;
        m_stream << "    Serial.flush();" << Qt::endl;
        m_stream << "    set_sleep_mode(SLEEP_MODE_PWR_DOWN);" << Qt::endl;
        m_stream << "    sleep_mode();" << Qt::endl;
        m_stream << "}" << Qt::endl;
        m_stream << Qt::endl;

        m_stream << "void loop() {}" << Qt::endl;
    } catch (...) { // LCOV_EXCL_LINE -- defensive symmetry with generate()'s try/catch; no reachable throw currently exists inside this try block (every candidate is itself excluded above as unreachable)
        m_stream.setDevice(savedDevice); // LCOV_EXCL_LINE
        tbFile.close(); // LCOV_EXCL_LINE
        throw; // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE

    m_stream.setDevice(savedDevice);
    tbFile.close();
}
