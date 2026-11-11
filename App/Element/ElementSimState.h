// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Per-element simulation runtime state (input/output values and the connection graph).
 */

#pragma once

#include <algorithm>
#include <chrono>

#include <QVector>

#include "App/Core/Enums.h"

class Element;
class InputPort;
class OutputPort;

/**
 * \class ElementSimState
 * \brief Owns a Element's simulation runtime state, decoupled from its graphics.
 *
 * \details Holds the cached input/output four-state values, the output-changed flag, and
 * the simulation-graph edges feeding each input.  The propagation logic reads the owning
 * element's ports only through parameters (no back-pointer), so this type carries no Qt
 * graphics dependency.  Element holds one as a value member and forwards its
 * direct-simulation interface to it.
 */
class ElementSimState
{
public:
    /// A clock's phase (ClockTiming): when its current half-period started, once a reset has given it one. A rebuild
    /// of the simulation keeps it, as it keeps the element.
    struct ClockPhase {
        std::chrono::steady_clock::time_point start{};
        bool set = false;
    };

    /// A single simulation-graph edge: which element/output port feeds one input slot.
    struct InputConnection {
        Element *sourceElement = nullptr;
        int sourceOutputIndex = 0;
    };

    /// Allocates the I/O vectors and seeds outputs from \a outputPorts default statuses, unless \a keepOutputs and the
    /// output count is unchanged: a rebuild keeps the outputs of an element it keeps. Returns whether it kept them.
    bool initVectors(int inputCount, int outputCount, const QVector<OutputPort *> &outputPorts, bool keepOutputs);

    /// The history the element's kernel keeps between evaluations (ElementTypeDescriptor::kernelState).
    QVector<Status> &kernelState() { return m_kernelState; }
    const QVector<Status> &kernelState() const { return m_kernelState; }

    /// A clock's phase, which no reset of the outputs touches.
    ClockPhase &clockPhase() { return m_clockPhase; }
    const ClockPhase &clockPhase() const { return m_clockPhase; }

    /// Resets each output slot to its port's power-on default: Unknown for an output with no default (§2.4).
    void reset(const QVector<OutputPort *> &outputPorts);

    /// Records that simulation input \a inputIndex is driven by \a source output \a outputPort.
    void connectPredecessor(int inputIndex, Element *source, int outputPort);

    /**
     * \brief Snapshots each predecessor's output into the input cache, reading \a inputPorts
     * for unconnected-input defaults and multi-driver conflict detection.
     * \param inputPorts Input ports, read for unconnected-input defaults and multi-driver
     * conflict detection.
     * \details No input fails the node: an Unknown or Error input reaches its kernel, which reads it both ways.
     */
    void updateInputs(const QVector<InputPort *> &inputPorts);

    /// Whether the kernel has not evaluated since its history was set (a new or reset node): its first sample takes
    /// the history from the inputs, so the node fabricates no edge (plan 5, §2.6). Returns the flag and clears it.
    bool takeKernelFresh()
    {
        const bool fresh = m_kernelFresh;
        m_kernelFresh = false;
        return fresh;
    }

    /// Sets whether the next evaluation is the node's first (see takeKernelFresh()).
    void setKernelFresh(const bool fresh) { m_kernelFresh = fresh; }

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

    /// Read-only view of the current simulation output values.
    /// During a deferred-commit window returns the staged (in-progress) outputs
    /// so a sequential element re-evaluated multiple times within one tick sees
    /// the value it already staged rather than its stale committed output.
    const QVector<Status> &outputs() const { return m_deferCommit ? m_staged : m_outputs; }

    /// Begins a deferred (non-blocking) commit window: seeds the staging buffer
    /// from current outputs and routes subsequent setOutputValue() calls to it.
    void beginDeferredCommit()
    {
        // Element-wise copy into persistent storage, deliberately NOT `m_staged =
        // m_outputs`: assignment CoW-shares the two buffers, so every staged write and
        // every commit write into m_outputs pays a detach (malloc + deep copy) -- per
        // sequential element, per simulation tick, even when nothing changed. The copy
        // keeps both buffers owned and the whole tick allocation-free. The resize is a
        // no-op in steady state (initVectors() sizes m_staged); it only guards a
        // mid-run port-count change.
        m_staged.resize(m_outputs.size());
        std::copy(m_outputs.cbegin(), m_outputs.cend(), m_staged.begin());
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
    QVector<InputConnection> m_connections;
    QVector<Status> m_inputs;
    QVector<Status> m_outputs;
    /// Staging buffer for non-blocking (synchronous) sequential commit. While
    /// m_deferCommit is true, setOutputValue() writes here so peers keep reading
    /// the pre-tick value until commitDeferredOutputs() publishes the snapshot.
    QVector<Status> m_staged;
    QVector<Status> m_kernelState; ///< ElementTypeDescriptor::kernelState, as the element's evaluations left it.
    ClockPhase m_clockPhase;
    bool m_outputChanged = false;
    bool m_deferCommit = false;
    bool m_kernelFresh = true; ///< The kernel has not evaluated since its history was set (takeKernelFresh()).
};
