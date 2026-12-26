// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Per-element simulation runtime state (input/output values and the connection graph).
 */

#pragma once

#include <algorithm>

#include <QVector>

#include "App/Core/Enums.h"

class GraphicElement;
class InputPort;
class OutputPort;

/**
 * \class ElementSimState
 * \brief Owns a GraphicElement's simulation runtime state, decoupled from its graphics.
 *
 * \details Holds the cached input/output four-state values, the output-changed flag, and
 * the simulation-graph edges feeding each input.  The propagation logic reads the owning
 * element's ports only through parameters (no back-pointer), so this type carries no Qt
 * graphics dependency.  GraphicElement holds one as a value member and forwards its
 * direct-simulation interface to it.
 */
class ElementSimState
{
public:
    /// A single simulation-graph edge: which element/output port feeds one input slot.
    struct InputConnection {
        GraphicElement *sourceElement = nullptr;
        int sourceOutputIndex = 0;
    };

    /**
     * \brief Allocates the I/O vectors and starts the outputs from \a outputPorts default statuses.
     * \param inputCount Number of inputs.
     * \param outputCount Number of outputs.
     * \param outputPorts Output ports, read for their default statuses.
     * \param keepState Whether an element that was already simulated goes on from where it was: with the same number of
     * outputs, it keeps the ones that are Active or Inactive, and the inputs that clock edges are compared with.
     * \return true if the element kept its state; false if it starts afresh, as a new one always does.
     */
    bool initVectors(int inputCount, int outputCount, const QVector<OutputPort *> &outputPorts, bool keepState);

    /// Resets each output slot to its port's power-on default (Unknown coerced to Inactive), and forgets the inputs, so
    /// the next tick can't have a clock edge.
    void reset(const QVector<OutputPort *> &outputPorts);

    /// Records that simulation input \a inputIndex is driven by \a source output \a outputPort.
    void connectPredecessor(int inputIndex, GraphicElement *source, int outputPort);

    /**
     * \brief Snapshots each predecessor's output into the input cache, reading \a inputPorts
     * for unconnected-input defaults and multi-driver conflict detection.
     * \param inputPorts Input ports, read for unconnected-input defaults and multi-driver
     * conflict detection.
     * \param allowUnknown When true, only a truly unconnected Unknown input fails (combinational
     * domination rules can still short-circuit); when false any Unknown/Error fails.
     * \return true if simulation can proceed; false (all outputs set Unknown) otherwise.
     */
    bool updateInputs(bool allowUnknown, const QVector<InputPort *> &inputPorts);

    /**
     * \brief updateInputs() for an element that reacts to clock edges; see previousInputs().
     * \details Outside a deferred-commit window each call counts as a tick of its own.
     */
    bool updateClockedInputs(const QVector<InputPort *> &inputPorts)
    {
        if (!m_deferCommit) {
            rememberInputs();
        }
        return updateInputs(false, inputPorts);
    }

    /// Decodes \a count select-line statuses starting at \a offset into a binary index.
    int decodeSelectValue(int offset, int count) const;

    /// Returns the four-state value on output slot \a index (Unknown if out of range).
    Status outputValue(const int index = 0) const
    {
        if (index >= m_outputs.size()) { return Status::Unknown; }
        return m_outputs.at(index);
    }

    /// Sets output slot \a index to \a value, flagging a change when it differs.
    void setOutputValue(const int index, const Status value)
    {
        if (index >= m_outputs.size()) { return; }
        if (m_deferCommit) {
            // Synchronous sequential element mid-tick: stage the value so peers
            // still read the old output. commitDeferredOutputs() publishes it.
            m_staged[index] = value;
            return;
        }
        if (m_outputs[index] != value) { m_outputChanged = true; }
        m_outputs[index] = value;
    }

    /// Returns the number of simulation output slots.
    qsizetype outputSize() const { return m_outputs.size(); }

    /// Returns true if any output changed since the flag was last cleared.
    bool outputChanged() const { return m_outputChanged; }

    /// Clears the output-changed flag.
    void clearOutputChanged() { m_outputChanged = false; }

    /// Read-only view of the cached simulation input values.
    const QVector<Status> &inputs() const { return m_inputs; }

    /**
     * \brief The inputs that the previous tick ended with; all Unknown if there is none, or if they were not valid.
     * \details A clock edge is a change between ticks. Within one, a circuit with a loop is evaluated several times
     * until it settles, and a clock that goes through gates can move on the way: that is no edge.
     */
    const QVector<Status> &previousInputs() const { return m_previousInputs; }

    /// The inputs that the last tick ended with, as the next one's previousInputs() will give them.
    Status settledInput(const int index) const { return m_inputsValid ? m_inputs.at(index) : Status::Unknown; }

    /// Puts back what settledInput() gave for input \a index.
    void restoreSettledInput(const int index, const Status value)
    {
        m_inputs[index] = value;
        m_inputsValid = true;
    }

    /// Read-only view of the current simulation output values.
    /// During a deferred-commit window these are the outputs from before the tick, so
    /// each evaluation of a sequential element starts from them, and only the last
    /// one, made with the settled inputs, counts.
    const QVector<Status> &outputs() const { return m_deferCommit ? m_beforeTick : m_outputs; }

    /// Begins a deferred (non-blocking) commit window: seeds the staging buffer
    /// from current outputs and routes subsequent setOutputValue() calls to it.
    void beginDeferredCommit()
    {
        rememberInputs();
        // Element-wise copy into persistent storage, deliberately NOT `m_staged =
        // m_outputs`: assignment CoW-shares the two buffers, so every staged write and
        // every commit write into m_outputs pays a detach (malloc + deep copy) -- per
        // sequential element, per simulation tick, even when nothing changed. The copy
        // keeps all the buffers owned and the whole tick allocation-free. The resizes are
        // no-ops in steady state (initVectors() sizes the buffers); they only guard a
        // mid-run port-count change.
        m_staged.resize(m_outputs.size());
        std::copy(m_outputs.cbegin(), m_outputs.cend(), m_staged.begin());
        m_beforeTick.resize(m_outputs.size());
        std::copy(m_outputs.cbegin(), m_outputs.cend(), m_beforeTick.begin());
        m_deferCommit = true;
    }

    /// Ends the deferred-commit window and publishes staged outputs via the
    /// normal change-detecting path so visuals refresh correctly.
    void commitDeferredOutputs()
    {
        m_deferCommit = false;
        for (int i = 0; i < m_staged.size() && i < m_outputs.size(); ++i) {
            setOutputValue(i, m_staged.at(i));
        }
    }

private:
    /// Makes the inputs of the last tick the previous ones, as a new tick begins.
    void rememberInputs()
    {
        m_previousInputs.resize(m_inputs.size());
        if (m_inputsValid) {
            std::copy(m_inputs.cbegin(), m_inputs.cend(), m_previousInputs.begin());
        } else {
            std::fill(m_previousInputs.begin(), m_previousInputs.end(), Status::Unknown);
        }
    }

    QVector<InputConnection> m_connections;
    QVector<Status> m_inputs;
    /// See previousInputs(). Only elements that are clocked, or deferred, have them.
    QVector<Status> m_previousInputs;
    /// Whether the last updateInputs() succeeded, and so filled all of m_inputs.
    bool m_inputsValid = false;
    QVector<Status> m_outputs;
    /// The outputs as a deferred-commit window began.
    QVector<Status> m_beforeTick;
    /// Staging buffer for non-blocking (synchronous) sequential commit. While
    /// m_deferCommit is true, setOutputValue() writes here so peers keep reading
    /// the pre-tick value until commitDeferredOutputs() publishes the snapshot.
    QVector<Status> m_staged;
    bool m_outputChanged = false;
    bool m_deferCommit = false;
};
