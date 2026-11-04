// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Simulation/KernelLogic.h"

#include <initializer_list>
#include <utility>

#include <QBitArray>
#include <QVarLengthArray>

#include "App/Core/StatusOps.h"
#include "App/Element/Element.h"
#include "App/Element/WirelessNode.h"

namespace KernelLogicDetail {

/// The statuses a kernel reads, each one a reading: its inputs, then its history, then its stored outputs.
using Statuses = QVarLengthArray<Status, 16>;

/// One reading of those statuses: a level for each (true is Active).
using Readings = QVarLengthArray<bool, 16>;

/// The two outputs of a memory kernel in one reading: Q, then ~Q.
using Pair = std::pair<Status, Status>;

/// Returns whether \a s is Unknown, or Unknown carrying the Error tag.
inline bool isUnknownLike(const Status s)
{
    return (s == Status::Unknown) || (s == Status::Error);
}

/// Returns the status of a level.
inline Status levelStatus(const bool high)
{
    return high ? Status::Active : Status::Inactive;
}

/**
 * \brief Reads a kernel's inputs both ways (plan 5, §2.0 and §2.3).
 * \details \a kernel maps one reading, a level for every input, to the output, Unknown where the reading is outside
 * the element's domain. The result is the value every reading of the Unknown inputs agrees on. Where they disagree it
 * is Unknown, tagged Error only if every deciding input carries the tag (StatusOps::unknownFold, P5.36). An input
 * decides when some reading of the others gives two different outputs for its two levels.
 */
template <typename Inputs, typename Kernel>
Status readBothWays(const Inputs &inputs, const Kernel &kernel)
{
    QVarLengthArray<int, 16> open; // the Unknown and Error inputs
    Readings levels(inputs.size());
    for (int i = 0; i < static_cast<int>(inputs.size()); ++i) {
        if (isUnknownLike(inputs[i])) {
            open.append(i);
        } else {
            levels[i] = (inputs[i] == Status::Active);
        }
    }

    // Reading c gives the open input j the level of bit j of c
    const auto reading = [&](const quint64 c) {
        for (int j = 0; j < open.size(); ++j) {
            levels[open[j]] = (((c >> j) & 1U) != 0);
        }
        return kernel(levels);
    };
    const quint64 readings = quint64{1} << open.size();
    const Status first = reading(0);
    bool agree = true;
    for (quint64 c = 1; agree && (c < readings); ++c) {
        agree = (reading(c) == first);
    }
    if (agree) {
        return first;
    }

    bool allTagged = true;
    for (int j = 0; j < open.size(); ++j) {
        const quint64 bit = quint64{1} << j;
        bool decides = false;
        for (quint64 c = 0; !decides && (c < readings); ++c) {
            decides = ((c & bit) == 0) && (reading(c) != reading(c | bit));
        }
        if (decides && (inputs[open[j]] != Status::Error)) {
            allTagged = false;
        }
    }
    return StatusOps::unknownFold(allTagged);
}

// The gates keep their closed forms (a dominating value, parity), which are the same function as the both-ways
// reading: an Unknown input beside a dominating level decides the gate (AND(0, X) = 0)

void andGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusAndAll(element.simInputs()));
}

void orGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusOrAll(element.simInputs()));
}

void nandGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusNot(StatusOps::statusAndAll(element.simInputs())));
}

void norGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusNot(StatusOps::statusOrAll(element.simInputs())));
}

void xorGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusXorAll(element.simInputs()));
}

void xnorGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusNot(StatusOps::statusXorAll(element.simInputs())));
}

void notGate(Element &element)
{
    element.simUpdateInputs();
    element.setOutputValue(StatusOps::statusNot(element.simInputs().at(0)));
}

/// Returns the number that \a count select lines from \a offset read as, the first the least significant bit.
int selectValue(const Readings &levels, const int offset, const int count)
{
    int value = 0;
    for (int i = 0; i < count; ++i) {
        if (levels[offset + i]) {
            value |= (1 << i);
        }
    }
    return value;
}

// The memory kernels sample their data at their control inputs' levels or edges. Each one's history (its last clock,
// then the data inputs it last sampled) is the element's kernel state. A fresh node takes its history from its inputs,
// so its first sample fabricates no edge (plan 5, §2.6). Presets and clears are asynchronous and active low.

/// Applies the asynchronous overrides to \a q: an asserted ~Preset sets Q, an asserted ~Clear clears it, and with both
/// asserted both outputs are Active (the state plan 5 §2.0 names as out of domain for a JK). With neither, \a q stands.
Pair withOverrides(const Pair q, const bool presetLow, const bool clearLow)
{
    if (presetLow || clearLow) {
        return {levelStatus(presetLow), levelStatus(clearLow)};
    }
    return q;
}

/// The edge a memory kernel's data is sampled on: a flip-flop on its clock's rise, a latch on its enable's fall (closing)
enum class Sampling { Rise, Close };

/**
 * \brief Runs a memory kernel: \a step gives its two outputs for one reading of its statuses.
 * \param element    The memory element, whose inputs are read and whose history and outputs are kept and set.
 * \param inputCount The number of inputs, which the readings list first.
 * \param history    The input each history entry samples: the last clock first (input 1 for a flip-flop).
 * \param step       The kernel's rule: the two outputs for one reading.
 * \param sampling   The edge the data is sampled on (§2.6): the clock's rise, or a latch's closing.
 * \details The readings are the inputs, the history and the stored outputs, each one a reading (§2.3). The clock and
 * its last level are one signal: when both are Unknown the clock did not rise (§2.3), so the last level reads Active.
 */
template <typename Step>
void runMemory(Element &element, const int inputCount, const std::initializer_list<int> history, const Step &step,
               const Sampling sampling = Sampling::Rise)
{
    element.simUpdateInputs();
    const QVector<Status> &inputs = element.simInputs();
    QVector<Status> &kept = element.kernelState();
    if (element.takeKernelFresh()) {
        int k = 0;
        for (const int source : history) {
            kept[k++] = inputs.at(source);
        }
    }

    Statuses reads;
    for (const Status s : inputs) {
        reads.append(s);
    }
    for (const Status s : kept) {
        reads.append(s);
    }
    for (const Status s : element.simOutputs()) {
        reads.append(s);
    }
    if ((history.size() > 0) && isUnknownLike(reads[inputCount]) && isUnknownLike(inputs.at(1))) {
        reads[inputCount] = Status::Active;
    }

    // A clock that rises in this round samples the data it last saw. Data that changed in the same round reads Unknown
    // where its old and new levels differ: the sample the kernel takes is Unknown there, so the readings disagree and
    // the stored value is Unknown (plan 5, §2.6, P5.30).
    if ((sampling == Sampling::Rise) && (history.size() > 0) && (inputs.at(1) == Status::Active)
        && (kept[0] == Status::Inactive)) {
        int k = 0;
        for (const int source : history) {
            if ((k > 0) && !isUnknownLike(inputs.at(source)) && !isUnknownLike(kept[k])
                && (inputs.at(source) != kept[k])) {
                reads[inputs.size() + k] = Status::Unknown;
            }
            ++k;
        }
    }

    // A latch that closes in this round, where its data changed, stores Unknown: its held outputs read Unknown, so
    // both readings of each output agree on nothing (plan 5, §2.6, P5.30a). The data is the history's second entry.
    if ((sampling == Sampling::Close) && (history.size() > 0) && (inputs.at(1) == Status::Inactive)
        && (kept[0] == Status::Active)) {
        const int stored = static_cast<int>(inputs.size() + kept.size());
        if (!isUnknownLike(inputs.at(0)) && !isUnknownLike(kept[1]) && (inputs.at(0) != kept[1])) {
            reads[stored] = Status::Unknown;
            reads[stored + 1] = Status::Unknown;
        }
    }

    const auto first = [&step](const Readings &levels) { return step(levels).first; };
    const auto second = [&step](const Readings &levels) { return step(levels).second; };
    const Status q0 = readBothWays(reads, first);
    const Status q1 = readBothWays(reads, second);

    int k = 0;
    for (const int source : history) {
        kept[k++] = inputs.at(source);
    }
    element.setOutputValue(0, q0);
    element.setOutputValue(1, q1);
}

void dFlipFlop(Element &element)
{
    // Inputs: data, clock, ~Preset, ~Clear. History: last clock, last data.
    runMemory(element, 4, {1, 0}, [](const Readings &r) -> Pair {
        // r: 0 data, 1 clock, 2 ~Preset, 3 ~Clear, 4 last clock, 5 last data, 6 Q, 7 ~Q
        const bool rise = !r[4] && r[1];
        Pair q{levelStatus(r[6]), levelStatus(r[7])};
        if (rise) {
            q = {levelStatus(r[5]), levelStatus(!r[5])};
        }
        return withOverrides(q, !r[2], !r[3]);
    });
}

void tFlipFlop(Element &element)
{
    // Inputs: toggle, clock, ~Preset, ~Clear. History: last clock, last toggle.
    runMemory(element, 4, {1, 0}, [](const Readings &r) -> Pair {
        // r: 0 toggle, 1 clock, 2 ~Preset, 3 ~Clear, 4 last clock, 5 last toggle, 6 Q, 7 ~Q
        const bool rise = !r[4] && r[1];
        Pair q{levelStatus(r[6]), levelStatus(r[7])};
        if (rise && r[5]) {
            // From Q = ~Q = 1, which a preset and a clear reach, the toggle is out of domain (§2.0), as in the JK
            q = (r[6] && r[7]) ? Pair{Status::Unknown, Status::Unknown}
                               : Pair{levelStatus(!r[6]), levelStatus(!r[7])};
        }
        return withOverrides(q, !r[2], !r[3]);
    });
}

void jkFlipFlop(Element &element)
{
    // Inputs: J, clock, K, ~Preset, ~Clear. History: last clock, last J, last K.
    runMemory(element, 5, {1, 0, 2}, [](const Readings &r) -> Pair {
        // r: 0 J, 1 clock, 2 K, 3 ~Preset, 4 ~Clear, 5 last clock, 6 last J, 7 last K, 8 Q, 9 ~Q
        const bool rise = !r[5] && r[1];
        Pair q{levelStatus(r[8]), levelStatus(r[9])};
        if (rise) {
            if (r[6] && r[7]) {
                // From Q = ~Q = 1, which a preset and a clear reach, the toggle is out of domain (§2.0)
                q = (r[8] && r[9]) ? Pair{Status::Unknown, Status::Unknown}
                                   : Pair{levelStatus(r[9]), levelStatus(r[8])};
            } else if (r[6]) {
                q = {Status::Active, Status::Inactive};
            } else if (r[7]) {
                q = {Status::Inactive, Status::Active};
            }
        }
        return withOverrides(q, !r[3], !r[4]);
    });
}

void srFlipFlop(Element &element)
{
    // Inputs: S, clock, R, ~Preset, ~Clear. History: last clock, last S, last R.
    runMemory(element, 5, {1, 0, 2}, [](const Readings &r) -> Pair {
        // r: 0 S, 1 clock, 2 R, 3 ~Preset, 4 ~Clear, 5 last clock, 6 last S, 7 last R, 8 Q, 9 ~Q
        const bool rise = !r[5] && r[1];
        Pair q{levelStatus(r[8]), levelStatus(r[9])};
        if (rise) {
            if (r[6] && r[7]) {
                q = {Status::Unknown, Status::Unknown}; // S = R = 1 is out of domain (§2.0)
            } else if (r[6] != r[7]) {
                q = {levelStatus(r[6]), levelStatus(r[7])};
            }
        }
        return withOverrides(q, !r[3], !r[4]);
    });
}

void dLatch(Element &element)
{
    // Inputs: data, enable. Level-sensitive: Q follows D while Enable is high.
    // History: last enable, last data. Closing is the enable's fall, where the data's old level is the one it held.
    runMemory(element, 2, {1, 0}, [](const Readings &r) -> Pair {
        // r: 0 data, 1 enable, 2 last enable, 3 last data, 4 Q, 5 ~Q
        if (r[1]) {
            return {levelStatus(r[0]), levelStatus(!r[0])};
        }
        return {levelStatus(r[4]), levelStatus(r[5])};
    }, Sampling::Close);
}

void srLatch(Element &element)
{
    // Inputs: set, reset. S = R = 1 is the gate network's both outputs low, which is defined, not out of domain.
    runMemory(element, 2, {}, [](const Readings &r) -> Pair {
        // r: 0 set, 1 reset, 2 Q, 3 ~Q
        if (r[0] && r[1]) {
            return {Status::Inactive, Status::Inactive};
        }
        if (r[0]) {
            return {Status::Active, Status::Inactive};
        }
        if (r[1]) {
            return {Status::Inactive, Status::Active};
        }
        return {levelStatus(r[2]), levelStatus(r[3])};
    });
}

// The routing kernels read their select lines as a number, input 0 of them the least significant bit
// (selectValue()). A select line that is Unknown reads both ways, and so does a value that addresses no data input or
// output, possible whenever their count is not a power of two: what is routed then is Unknown.

void mux(Element &element)
{
    element.simUpdateInputs();
    const int selectLines = KernelLogic::muxSelectLines(element.inputSize());
    const int dataInputs = element.inputSize() - selectLines;
    element.setOutputValue(readBothWays(element.simInputs(), [&](const Readings &levels) {
        const int selected = selectValue(levels, dataInputs, selectLines);
        return (selected < dataInputs) ? levelStatus(levels[selected]) : Status::Unknown;
    }));
}

void demux(Element &element)
{
    element.simUpdateInputs();
    const int outputs = element.outputSize();
    const int selectLines = KernelLogic::demuxSelectLines(outputs);
    for (int output = 0; output < outputs; ++output) {
        element.setOutputValue(output, readBothWays(element.simInputs(), [&](const Readings &levels) {
            const int selected = selectValue(levels, 1, selectLines);
            if (selected >= outputs) {
                return Status::Unknown;
            }
            return (selected == output) ? levelStatus(levels[0]) : Status::Inactive;
        }));
    }
}

void truthTable(Element &element)
{
    element.simUpdateInputs();

    // The row is the inputs read MSB-first (input 0 the most significant bit). The table holds a full column of rows,
    // one per pattern of the most inputs the type takes (its descriptor's, as the table's size is), for each output in
    // turn
    const qsizetype rows = qsizetype{1} << element.descriptor().maxInputSize;
    const QBitArray &table = element.param<QBitArray>(ParamId::Table);
    for (int output = 0; output < element.outputSize(); ++output) {
        element.setOutputValue(output, readBothWays(element.simInputs(), [&](const Readings &levels) {
            quint32 row = 0;
            for (const bool level : levels) {
                row = (row << 1) | (level ? 1U : 0U);
            }
            return levelStatus(table.at((rows * output) + static_cast<qsizetype>(row)));
        }));
    }
}

// The node passes its input on, an Unknown or Error one included; a wireless node keeps the level it carries
// (ParamId::Carried), which its indicator shows

void node(Element &element)
{
    element.simUpdateInputs();
    const Status status = element.simInputs().at(0);
    element.setOutputValue(status);
    if (WirelessNode::mode(element) != WirelessMode::None) {
        element.setParam(ParamId::Carried, static_cast<int>(status));
    }
}

} // namespace KernelLogicDetail

KernelLogic::Logic KernelLogic::of(const KernelKind kind)
{
    switch (kind) {
    case KernelKind::And:  return &KernelLogicDetail::andGate;
    case KernelKind::Or:   return &KernelLogicDetail::orGate;
    case KernelKind::Nand: return &KernelLogicDetail::nandGate;
    case KernelKind::Nor:  return &KernelLogicDetail::norGate;
    case KernelKind::Xor:  return &KernelLogicDetail::xorGate;
    case KernelKind::Xnor: return &KernelLogicDetail::xnorGate;
    case KernelKind::Not:  return &KernelLogicDetail::notGate;

    case KernelKind::DLatch:     return &KernelLogicDetail::dLatch;
    case KernelKind::SRLatch:    return &KernelLogicDetail::srLatch;
    case KernelKind::DFlipFlop:  return &KernelLogicDetail::dFlipFlop;
    case KernelKind::TFlipFlop:  return &KernelLogicDetail::tFlipFlop;
    case KernelKind::JKFlipFlop: return &KernelLogicDetail::jkFlipFlop;
    case KernelKind::SRFlipFlop: return &KernelLogicDetail::srFlipFlop;

    case KernelKind::Mux:        return &KernelLogicDetail::mux;
    case KernelKind::Demux:      return &KernelLogicDetail::demux;
    case KernelKind::TruthTable: return &KernelLogicDetail::truthTable;

    case KernelKind::Node: return &KernelLogicDetail::node;

    // Not computed by logic: the sources drive their outputs themselves, and an IC is computed by its own subclass
    case KernelKind::None:
    case KernelKind::Instance:
    case KernelKind::Constant:
    case KernelKind::Input:
    case KernelKind::Clock:
        return nullptr;
    }
    return nullptr;
}

bool KernelLogic::isSource(const KernelKind kind)
{
    return (kind == KernelKind::Constant) || (kind == KernelKind::Input) || (kind == KernelKind::Clock);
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
