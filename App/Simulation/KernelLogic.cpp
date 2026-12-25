// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Simulation/KernelLogic.h"

#include <optional>

#include <QBitArray>

#include "App/Core/StatusOps.h"
#include "App/Element/Element.h"
#include "App/Element/WirelessNode.h"

namespace KernelLogicDetail {

/// A gate, whose output is one level folded out of all its inputs, or the inverse of that. The fold is given an input
/// that is Unknown or Error too, since the others may settle the output without it: a low one does for an AND.
template<Status (*fold)(const QVector<Status> &inputs), bool inverted = false>
void gate(Element &element)
{
    if (element.simUpdateInputsAllowUnknown()) {
        const Status folded = fold(element.simInputs());
        element.setOutputValue(inverted ? StatusOps::statusNot(folded) : folded);
    }
}

/// The fold of the gate with a single input, NOT.
Status onlyInput(const QVector<Status> &inputs)
{
    return inputs.constFirst();
}

/// The two outputs of a flip-flop or a latch.
struct Pair {
    Status q;
    Status notQ;
};

Pair outputsOf(const Element &element)
{
    return {.q = element.simOutputs().at(0), .notQ = element.simOutputs().at(1)};
}

void setOutputs(Element &element, const Pair &outputs)
{
    element.setOutputValue(0, outputs.q);
    element.setOutputValue(1, outputs.notQ);
}

/// The other level.
Status opposite(const Status level)
{
    return (level == Status::Active) ? Status::Inactive : Status::Active;
}

/// What a rising edge makes of a flip-flop's outputs \a now, by its data inputs. One that has a single data input gets
/// it as both.
using Edge = Pair (*)(const Pair &now, Status data, Status secondData);

/**
 * \brief A flip-flop, which differs from the others in its data inputs and in what an \a edge does with them.
 * \details Its ports are the first data input, the clock, the second data input if it has one, ~Preset and ~Clear. The
 * history it keeps (Element::kernelState()) is the clock and the data inputs as they were at the last evaluation. An
 * edge takes the data from there and not from the inputs, whose change at the same time as the clock comes too late: a
 * setup time of one evaluation.
 */
template<Edge edge>
void flipFlop(Element &element)
{
    QVector<Status> &history = element.kernelState();
    if (!element.simUpdateInputs()) {
        // The clock may be high once the inputs are levels again, which is no edge, for all that is known
        history[0] = Status::Unknown;
        return;
    }
    const QVector<Status> &inputs = element.simInputs();
    const Status clock = inputs.at(1);
    Pair outputs = outputsOf(element);
    if ((history.at(0) == Status::Inactive) && (clock == Status::Active)) {
        outputs = edge(outputs, history.at(1), history.constLast());
    }

    // The last two inputs act at once, whatever the clock does. Both low force both outputs high
    const Status notPreset = inputs.at(inputs.size() - 2);
    const Status notClear = inputs.constLast();
    if ((notPreset == Status::Inactive) || (notClear == Status::Inactive)) {
        outputs = {.q = opposite(notPreset), .notQ = opposite(notClear)};
    }
    setOutputs(element, outputs);

    history[0] = clock;
    history[1] = inputs.at(0);
    if (history.size() > 2) {
        history[2] = inputs.at(2);
    }
}

/// Takes D.
Pair dEdge(const Pair &, const Status d, Status)
{
    return {.q = d, .notQ = opposite(d)};
}

/// Toggles while T is high.
Pair tEdge(const Pair &now, const Status t, Status)
{
    return (t == Status::Active) ? Pair{.q = opposite(now.q), .notQ = opposite(now.notQ)} : now;
}

/// Sets with J, resets with K, and exchanges the outputs with both.
Pair jkEdge(const Pair &now, const Status j, const Status k)
{
    if (j != k) {
        return {.q = j, .notQ = k};
    }
    return (j == Status::Active) ? Pair{.q = now.notQ, .notQ = now.q} : now;
}

/// Sets with S and resets with R. Both, which a circuit should not give it, make both outputs high.
Pair srEdge(const Pair &now, const Status s, const Status r)
{
    const bool hold = (s == Status::Inactive) && (r == Status::Inactive);
    return hold ? now : Pair{.q = s, .notQ = r};
}

/// Lets D through while Enable is high, and holds it after.
void dLatch(Element &element)
{
    if (!element.simUpdateInputs()) {
        return;
    }
    const Status d = element.simInputs().at(0);
    const bool enabled = (element.simInputs().at(1) == Status::Active);
    setOutputs(element, enabled ? Pair{.q = d, .notQ = opposite(d)} : outputsOf(element));
}

/// Two NOR gates, each with the other's output for its second input: S or R high settles both outputs, low if both are.
void srLatch(Element &element)
{
    if (!element.simUpdateInputs()) {
        return;
    }
    const Status s = element.simInputs().at(0);
    const Status r = element.simInputs().at(1);
    const bool hold = (s == Status::Inactive) && (r == Status::Inactive);
    setOutputs(element, hold ? outputsOf(element) : Pair{.q = opposite(r), .notQ = opposite(s)});
}

// The routing kernels read their select lines as a number, the first of them its least significant bit
// (Element::decodeSelectValue()). A select line Unknown or Error makes the routing indeterminate, and so does a number
// that addresses no data input or output, possible whenever their count is not a power of two: what is routed then is
// Unknown, not a select line read back as data or an index past the ports.

/// Returns the first of the \a count select lines from \a offset on that is Unknown or Error, or nothing.
std::optional<Status> undefinedSelect(const Element &element, const int offset, const int count)
{
    for (int i = 0; i < count; ++i) {
        const Status select = element.simInputs().at(offset + i);
        if ((select == Status::Unknown) || (select == Status::Error)) {
            return select;
        }
    }
    return std::nullopt;
}

/// Sets every output of \a element to \a status.
void setEachOutput(Element &element, const Status status)
{
    for (int output = 0; output < element.outputSize(); ++output) {
        element.setOutputValue(output, status);
    }
}

void mux(Element &element)
{
    if (!element.simUpdateInputsAllowUnknown()) {
        return;
    }
    const int selectLines = KernelLogic::muxSelectLines(element.inputSize());
    const int dataInputs = element.inputSize() - selectLines;
    if (const auto undefined = undefinedSelect(element, dataInputs, selectLines)) {
        element.setOutputValue(*undefined);
        return;
    }
    const int selected = element.decodeSelectValue(dataInputs, selectLines);
    element.setOutputValue((selected < dataInputs) ? element.simInputs().at(selected) : Status::Unknown);
}

void demux(Element &element)
{
    if (!element.simUpdateInputsAllowUnknown()) {
        return;
    }
    const int selectLines = KernelLogic::demuxSelectLines(element.outputSize());
    if (const auto undefined = undefinedSelect(element, 1, selectLines)) {
        setEachOutput(element, *undefined);
        return;
    }
    const int selected = element.decodeSelectValue(1, selectLines);
    if (selected >= element.outputSize()) {
        setEachOutput(element, Status::Unknown);
        return;
    }
    for (int output = 0; output < element.outputSize(); ++output) {
        element.setOutputValue(output, (output == selected) ? element.simInputs().at(0) : Status::Inactive);
    }
}

void truthTable(Element &element)
{
    if (!element.simUpdateInputsAllowUnknown()) {
        return;
    }

    // The row is the inputs read MSB-first (input 0 the most significant bit); any of them Unknown or Error leaves it
    // undetermined
    qsizetype row = 0;
    for (const Status input : element.simInputs()) {
        if ((input == Status::Unknown) || (input == Status::Error)) {
            setEachOutput(element, input);
            return;
        }
        row = (row << 1) | ((input == Status::Active) ? 1 : 0);
    }

    // The table holds a full column of rows for each output in turn, one per pattern of the most inputs the type takes
    const qsizetype rows = qsizetype{1} << element.maxInputSize();
    const QBitArray &table = element.param<QBitArray>(ParamId::Table);
    for (int output = 0; output < element.outputSize(); ++output) {
        element.setOutputValue(output, table.at((rows * output) + row));
    }
}

/// The node passes on what it is given. A wireless one also keeps it as its parameter, for the waves drawn over it.
void node(Element &element)
{
    const bool given = element.simUpdateInputsAllowUnknown();
    const Status level = given ? element.simInputs().constFirst() : Status::Unknown;
    if (given) {
        element.setOutputValue(level);
    }
    if (WirelessNode::mode(element) != WirelessMode::None) {
        element.setParam(ParamId::Carried, static_cast<int>(level));
    }
}

} // namespace KernelLogicDetail

KernelLogic::Logic KernelLogic::of(const KernelKind kind)
{
    using namespace KernelLogicDetail;

    // Without a default, so that the compiler finds a new kind missing here
    switch (kind) {
    case KernelKind::And:  return gate<StatusOps::statusAndAll>;
    case KernelKind::Nand: return gate<StatusOps::statusAndAll, true>;
    case KernelKind::Or:   return gate<StatusOps::statusOrAll>;
    case KernelKind::Nor:  return gate<StatusOps::statusOrAll, true>;
    case KernelKind::Xor:  return gate<StatusOps::statusXorAll>;
    case KernelKind::Xnor: return gate<StatusOps::statusXorAll, true>;
    case KernelKind::Not:  return gate<onlyInput, true>;

    case KernelKind::DFlipFlop:  return flipFlop<dEdge>;
    case KernelKind::TFlipFlop:  return flipFlop<tEdge>;
    case KernelKind::JKFlipFlop: return flipFlop<jkEdge>;
    case KernelKind::SRFlipFlop: return flipFlop<srEdge>;
    case KernelKind::DLatch:     return dLatch;
    case KernelKind::SRLatch:    return srLatch;

    case KernelKind::Mux:        return mux;
    case KernelKind::Demux:      return demux;
    case KernelKind::TruthTable: return truthTable;
    case KernelKind::Node:       return node;

    // Not computed from inputs
    case KernelKind::Constant:
    case KernelKind::Input:
    case KernelKind::Clock:
    case KernelKind::Instance:
    case KernelKind::None:
        break;
    }
    return nullptr;
}

int KernelLogic::muxSelectLines(const int inputs)
{
    int lines = 1;
    while ((1 << lines) < inputs - lines) {
        ++lines;
    }
    return lines;
}

int KernelLogic::demuxSelectLines(const int outputs)
{
    int lines = 1;
    while ((1 << lines) < outputs) {
        ++lines;
    }
    return lines;
}

bool KernelLogic::isSource(const KernelKind kind)
{
    switch (kind) {
    case KernelKind::Constant:
    case KernelKind::Input:
    case KernelKind::Clock:
        return true;
    default:
        return false;
    }
}
