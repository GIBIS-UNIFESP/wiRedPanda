// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementSimState.h"

#include "App/Element/Element.h"
#include "App/Wiring/Port.h"

namespace {

/// Sets each output to its port's power-on default; an output with no port starts Unknown until its inputs decide it
/// (§2.4).
void seedOutputs(QVector<Status> &outputs, const QVector<OutputPort *> &outputPorts)
{
    for (int i = 0; i < outputs.size(); ++i) {
        outputs[i] = (i < outputPorts.size()) ? outputPorts.at(i)->defaultValue() : Status::Unknown;
    }
}

} // namespace

void ElementSimState::reset(const QVector<OutputPort *> &outputPorts)
{
    // Reset each output slot to the port's power-on default so that the next
    // BeWavedDolphin sweep starts from a known, reproducible state. The kernel's history is
    // Element::resetSimState()'s, which takes it from the type's descriptor.
    seedOutputs(m_outputs, outputPorts);
    m_outputChanged = true;
}

void ElementSimState::connectPredecessor(int inputIndex, Element *source, int outputPort)
{
    if (inputIndex >= m_connections.size()) {
        return;
    }
    m_connections[inputIndex] = {source, outputPort};
}

bool ElementSimState::initVectors(int inputCount, int outputCount, const QVector<OutputPort *> &outputPorts,
                                  bool keepOutputs)
{
    m_connections.fill({}, inputCount);
    m_inputs.fill(Status::Inactive, inputCount);
    m_deferCommit = false;
    // A rebuild keeps a surviving element's outputs, so a flip-flop keeps its Q through a structural edit; a new
    // element has no outputs yet, so its count differs and it starts from the defaults below.
    if (keepOutputs && (m_outputs.size() == outputCount)) {
        m_staged.resize(outputCount);
        m_outputChanged = false;
        return true;
    }
    m_outputs.resize(outputCount);
    m_staged.resize(outputCount);
    // Initialize outputs from port default statuses when they're explicitly set (e.g., flip-flop Q'=Active),
    // otherwise Unknown: a combinational output is Unknown until its inputs decide it (§2.4).
    seedOutputs(m_outputs, outputPorts);
    m_outputChanged = false;
    return false;
}

void ElementSimState::updateInputs(const QVector<InputPort *> &inputPorts)
{
    for (int index = 0; index < m_connections.size(); ++index) {
        auto *pred = m_connections.at(index).sourceElement;
        Status val;
        if (pred) {
            val = pred->outputValue(m_connections.at(index).sourceOutputIndex);
        } else {
            if (index < inputPorts.size() && inputPorts.at(index)->connections().size() > 1) {
                val = Status::Error;  // multi-driver bus conflict
            } else {
                // Unconnected input: use port's default status (replaces global GND/VCC).
                val = (index < inputPorts.size()) ? inputPorts.at(index)->defaultValue() : Status::Unknown;
            }
        }

        // No input fails the node: every kernel reads an Unknown or Error input both ways (plan 5, §2.0)
        m_inputs[index] = val;
    }
}
