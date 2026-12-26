// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Arduino sketch code generator: translates a circuit into an uploadable .ino file.
 */

#pragma once

#include <functional>
#include <utility>

#include <QCoreApplication>
#include <QFile>
#include <QHash>
#include <QTextStream>
#include <QVector>

#include "App/Core/Enums.h"

class GraphicElement;
class IC;
class InputPort;
class Port;

/**
 * \class MappedPin
 * \brief Associates a circuit port with its generated Arduino variable name and physical pin.
 */
class MappedPin
{
public:
    /// Constructs a default (empty) MappedPin.
    MappedPin() = default;
    /**
     * \brief Constructs a MappedPin for a given element port.
     * \param elm        Owning graphic element.
     * \param pin        Arduino physical pin label (e.g. "A0", "2").
     * \param varName    Generated variable name used in the sketch.
     * \param port       The Port this mapping refers to.
     * \param portNumber Index of the port within the element (default 0).
     */
    MappedPin(GraphicElement *elm, const QString &pin, const QString &varName, Port *port, const int portNumber = 0)
        : m_elm(elm)
        , m_port(port)
        , m_pin(pin)
        , m_varName(varName)
        , m_portNumber(portNumber)
    {
    }

    GraphicElement *m_elm = nullptr;
    Port *m_port = nullptr;
    QString m_pin;
    QString m_varName;
    int m_portNumber = 0;
};

/**
 * \struct ArduinoBoardConfig
 * \brief Describes an Arduino board's available GPIO pins.
 */
struct ArduinoBoardConfig
{
    QString name;          ///< Board name (e.g. "Arduino Uno").
    QStringList availablePins; ///< Ordered list of usable pin labels.
    QString description;   ///< Human-readable board description.
    /// Returns the total number of available pins.
    qsizetype maxPins() const { return availablePins.size(); }
};

/**
 * \class ArduinoCodeGen
 * \brief Generates an Arduino sketch from a flattened list of circuit elements.
 *
 * \details Translates combinational and simple sequential logic into C++ code
 * suitable for upload to an Arduino-compatible microcontroller.
 */
class ArduinoCodeGen
{
    Q_DECLARE_TR_FUNCTIONS(ArduinoCodeGen)

public:
    // --- Lifecycle ---

    /**
     * \brief Describes a single test vector for testbench generation.
     */
    struct TestVector {
        QVector<bool> inputs;   ///< Input pin values.
        QVector<bool> outputs;  ///< Expected output pin values; empty to only drive the inputs.
    };

    /**
     * \brief Constructs the code generator targeting \a fileName.
     * \param fileName  Output file path for the generated sketch.
     * \param elements  Ordered list of graphic elements to translate.
     */
    ArduinoCodeGen(const QString &fileName, const QVector<GraphicElement *> &elements);

    // --- Code Generation ---

    /// Generates the Arduino sketch and writes it to the output file.
    void generate();
    void generateTestbench(const QString &tbFileName, const QVector<TestVector> &vectors);

private:
    // --- String Utilities ---

    /// Returns "HIGH" or "LOW" for Active/Inactive status values.
    static QString highLow(Status val);
    /// Strips characters that are illegal in C++ identifiers.
    static QString removeForbiddenChars(const QString &input);
    /// Returns \c true if \a name collides with an Arduino built-in identifier.
    static bool isArduinoReserved(const QString &name);

    // --- Board Selection ---

    /// Returns a board configuration with at least \a requiredPins available GPIO pins.
    ArduinoBoardConfig selectBoard(int requiredPins);
    /// Returns the list of known Arduino board configurations.
    QVector<ArduinoBoardConfig> availableBoards() const;

    // --- Signal Name Resolution ---

    /// Builds a nested ternary expression for multiplexer select lines starting at \a startIndex.
    QString buildSelectExpression(GraphicElement *elm, int startIndex, int numSelectLines);
    /// Returns the variable name of the signal driving \a port.
    QString otherPortName(Port *port);
    QString otherPortNameImpl(Port *port, QSet<Port *> &visited);
    /// Emits one evaluation of a flip-flop or latch, whose \a rules write each output's `<out>_next`.
    void emitMemoryBlock(GraphicElement *elm, const QString &typeName, const std::function<void()> &rules);
    /// Emits an edge-triggered flip-flop: \a edgeLogic on a rising clock, then preset and clear.
    void emitFlipFlopBlock(GraphicElement *elm, const QString &typeName, const QString &firstOut,
                           const QString &secondOut, int clockInputIndex, int presetInputIndex,
                           int clearInputIndex, const std::function<void()> &edgeLogic);
    /// Returns every native sequential element (ElementGroup::Memory) in \a elements, through ICs too.
    /// With any, the sketch uses the non-blocking tick driver (sample → commit → re-settle).
    static QVector<GraphicElement *> nativeMemory(const QVector<GraphicElement *> &elements);
    /// Emits the commitFlipFlops() function, which ends a tick: it keeps the inputs that
    /// the next one compares with, and publishes every staged `<out>_next` onto `<out>`
    /// across the hierarchy (the Arduino analogue of the engine's synchronous
    /// sequential commit).
    void emitCommitFlipFlops();
    /// Emits the per-tick driver (settle computeLogic → commitFlipFlops →
    /// re-settle) for sequential sketches, or a single computeLogic() otherwise.
    void emitTickDriver();
    void emitDFlipFlop(GraphicElement *elm, const QString &firstOut);
    void emitDLatch(GraphicElement *elm, const QString &firstOut);
    void emitJKFlipFlop(GraphicElement *elm, const QString &firstOut);
    void emitSRFlipFlop(GraphicElement *elm, const QString &firstOut);
    void emitTFlipFlop(GraphicElement *elm, const QString &firstOut);
    void emitSRLatch(GraphicElement *elm, const QString &firstOut);
    void emitMux(GraphicElement *elm);
    void emitDemux(GraphicElement *elm);
    void emitTruthTable(GraphicElement *elm);
    void assignLogicOperator(GraphicElement *elm);

    // --- Variable / Declaration Emission ---

    /// Assigns variable names to all element ports in topological order.
    void assignVariablesRec(const QVector<GraphicElement *> &elements);
    /// Emits `bool` declarations for auxiliary internal variables.
    void declareAuxVariables();
    /// Recursive helper: emits auxiliary variable declarations for \a elements.
    void declareAuxVariablesRec(const QVector<GraphicElement *> &elements, const bool isBox, const QString &icPrefix);
    /// Emits the declaration of a variable, unless it already has one, and keeps it for the testbench.
    void declareVariable(const QString &name, Status initial);
    /// The inputs that a flip-flop of \a type compares with, or captures, as the previous tick left them: the index of
    /// each, and the suffix of its variable. A latch has none.
    static QList<std::pair<int, QString>> previousInputs(ElementType type);
    /// Emits the declarations of previousInputs() for \a elm, named after its first output.
    void declarePreviousInputs(const GraphicElement *elm);
    /// Emits the time counter of \a clock and the time between its changes, named after \a varName.
    void declareClockTimer(const GraphicElement *clock, const QString &varName);
    /// Recursive helper: emits the per-element sequential state variables
    /// (_inclk/_last for flip-flops, _elapsed/_interval for top-level clocks),
    /// descending into ICs. The testbench's computeLogic() recurses into nested
    /// flip-flops, so their state must be declared at every depth.
    void declareSequentialStateRec(const QVector<GraphicElement *> &elements, bool topLevel);
    void declareInputs();
    /// Emits `pinMode(OUTPUT)` calls and variable declarations for circuit outputs.
    void declareOutputs();
    void emitComputeLogicFunction();
    void loop();
    /// Emits the `setup()` function: pin modes and serial initialization.
    void setup();

    // --- Members ---

    QFile m_file;                              ///< Output file handle.
    QHash<Port *, QString> m_varMap;        ///< Port → generated variable name mapping.
    QHash<QString, InputPort *> m_txInputPorts; ///< Wireless Tx label → input port mapping.
    QStringList m_availablePins;               ///< Remaining unassigned GPIO pin labels.
    QList<std::pair<QString, QString>> m_declaredVariables; ///< Already-declared variables and the values they start with.
    QTextStream m_stream;                      ///< Text stream writing to m_file.
    QVector<MappedPin> m_inputMap;             ///< Final input pin mappings.
    QVector<MappedPin> m_outputMap;            ///< Final output pin mappings.
    const QVector<GraphicElement *> m_elements; ///< Topologically sorted circuit elements.
    IC *m_currentIC = nullptr;                 ///< IC currently being flattened (null at top level).
    ArduinoBoardConfig m_selectedBoard;        ///< Board configuration selected during generation.
    int m_totalRequiredPins = 0;               ///< I/O pins the circuit needs (for the overflow message).
    bool m_hasSequential = false;              ///< True when the circuit has native flip-flops/latches (enables the non-blocking tick driver).

    /// Throws with a message naming how many pins the circuit needs and how many the largest
    /// supported board provides, instead of a bare "not enough pins".
    [[noreturn]] void throwPinOverflow() const;
};
