// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Common/ReferenceKernels.h"

#include <algorithm>
#include <utility>

namespace ReferenceKernelsDetail {

/// The gate of \a type at levels: \a bits are its inputs, one level each.
bool gateLevel(const ElementType type, const QVector<bool> &bits)
{
    bool all = true;
    bool any = false;
    bool parity = false;
    for (const bool bit : bits) {
        all = all && bit;
        any = any || bit;
        parity = parity != bit;
    }
    switch (type) {
    case ElementType::And:
        return all;
    case ElementType::Or:
        return any;
    case ElementType::Nand:
        return !all;
    case ElementType::Nor:
        return !any;
    case ElementType::Xor:
        return parity;
    case ElementType::Xnor:
        return !parity;
    case ElementType::Not:
        return !bits.first();
    default:
        return false; // LCOV_EXCL_LINE -- referenceGate() is called for the gates it names only
    }
}

Status levelStatus(const bool high)
{
    return high ? Status::Active : Status::Inactive;
}

/// The two outputs of a memory kind in one reading: Q, then ~Q.
using Outputs = std::pair<Status, Status>;

/// The asynchronous overrides on \a outputs, both active low: an asserted ~Preset sets Q, an asserted ~Clear clears it,
/// and with both asserted both outputs are high. With neither, \a outputs stand.
Outputs withOverrides(const Outputs outputs, const bool presetLow, const bool clearLow)
{
    if (presetLow || clearLow) {
        return {levelStatus(presetLow), levelStatus(clearLow)};
    }
    return outputs;
}

/// A toggle of \a q and \a notQ: out of domain from Q = ~Q = 1 (§2.0), which only the two overrides together reach.
Outputs toggled(const bool q, const bool notQ)
{
    if (q && notQ) {
        return {Status::Unknown, Status::Unknown};
    }
    return {levelStatus(notQ), levelStatus(q)};
}

/// The index of a flip-flop's clock among its inputs; a latch has none.
int clockIndex(const ElementType type)
{
    switch (type) {
    case ElementType::DFlipFlop:
    case ElementType::TFlipFlop:
    case ElementType::JKFlipFlop:
    case ElementType::SRFlipFlop:
        return 1;
    default:
        return -1;
    }
}

/**
 * \brief Memory of \a type at levels. \a r holds the inputs in port order, then, for a flip-flop, the clock's level
 * before the step, then Q and ~Q.
 */
Outputs memoryLevels(const ElementType type, const QVector<bool> &r)
{
    const int inputs = static_cast<int>(r.size()) - ((clockIndex(type) >= 0) ? 3 : 2);
    const bool q = r.at(r.size() - 2);
    const bool notQ = r.at(r.size() - 1);
    const Outputs held{levelStatus(q), levelStatus(notQ)};
    switch (type) {
    case ElementType::DFlipFlop: {
        // Inputs: D, clock, ~Preset, ~Clear
        const bool rise = !r.at(inputs) && r.at(1);
        return withOverrides(rise ? Outputs{levelStatus(r.at(0)), levelStatus(!r.at(0))} : held, !r.at(2), !r.at(3));
    }
    case ElementType::TFlipFlop: {
        // Inputs: T, clock, ~Preset, ~Clear
        const bool rise = !r.at(inputs) && r.at(1);
        return withOverrides((rise && r.at(0)) ? toggled(q, notQ) : held, !r.at(2), !r.at(3));
    }
    case ElementType::JKFlipFlop: {
        // Inputs: J, clock, K, ~Preset, ~Clear
        const bool rise = !r.at(inputs) && r.at(1);
        Outputs next = held;
        if (rise && r.at(0) && r.at(2)) {
            next = toggled(q, notQ);
        } else if (rise && r.at(0)) {
            next = {Status::Active, Status::Inactive};
        } else if (rise && r.at(2)) {
            next = {Status::Inactive, Status::Active};
        }
        return withOverrides(next, !r.at(3), !r.at(4));
    }
    case ElementType::SRFlipFlop: {
        // Inputs: S, clock, R, ~Preset, ~Clear. S = R = 1 at an edge is out of domain (§2.0)
        const bool rise = !r.at(inputs) && r.at(1);
        Outputs next = held;
        if (rise && r.at(0) && r.at(2)) {
            next = {Status::Unknown, Status::Unknown};
        } else if (rise && r.at(0)) {
            next = {Status::Active, Status::Inactive};
        } else if (rise && r.at(2)) {
            next = {Status::Inactive, Status::Active};
        }
        return withOverrides(next, !r.at(3), !r.at(4));
    }
    case ElementType::DLatch:
        // Inputs: D, enable. Transparent while enabled
        return r.at(1) ? Outputs{levelStatus(r.at(0)), levelStatus(!r.at(0))} : held;
    case ElementType::SRLatch:
        // Inputs: S, R. S = R = 1 is the gate network's both outputs low, which is defined, not out of domain (§2.0)
        if (r.at(0) && r.at(1)) {
            return {Status::Inactive, Status::Inactive};
        }
        if (r.at(0) || r.at(1)) {
            return {levelStatus(r.at(0)), levelStatus(r.at(1))};
        }
        return held;
    default:
        return held; // LCOV_EXCL_LINE -- referenceMemoryStep() is called for the memory kinds only
    }
}

/// One step in which at most one input changes its value, read both ways (§2.3).
ReferenceMemory singleStep(const ElementType type, const QVector<Status> &previous, const QVector<Status> &current,
                           const ReferenceMemory state)
{
    QVector<Status> reads = current;
    const int clock = clockIndex(type);
    if (clock >= 0) {
        // A clock that is not a level before and after the step is kept and has no edge: it reads as one level both
        // times, high, so no reading rises (§2.3, §2.0)
        const bool kept = !isLevel(previous.at(clock)) && !isLevel(current.at(clock));
        reads.append(kept ? Status::Active : previous.at(clock));
    }
    reads.append(state.q);
    reads.append(state.notQ);
    ReferenceMemory next;
    next.q = readBothWays(reads, [type](const QVector<bool> &bits) { return memoryLevels(type, bits).first; });
    next.notQ = readBothWays(reads, [type](const QVector<bool> &bits) { return memoryLevels(type, bits).second; });
    return next;
}

/// What \a values agree on, Unknown where they disagree.
Status merged(const QVector<Status> &values)
{
    for (const Status value : values) {
        if (value != values.first()) {
            return Status::Unknown;
        }
    }
    return values.first();
}

} // namespace ReferenceKernelsDetail

bool atMostInFlatOrder(const Status a, const Status b)
{
    return (a == b) || (a == Status::Unknown);
}

bool isLevel(const Status status)
{
    return (status == Status::Inactive) || (status == Status::Active);
}

bool sameValue(const Status a, const Status b)
{
    return (a == b) || (!isLevel(a) && !isLevel(b));
}

Status readBothWays(const QVector<Status> &inputs, const std::function<Status(const QVector<bool> &)> &levelFunction)
{
    // The inputs that are not levels, each read both ways: a reading is one choice of level for each of them
    QVector<int> open;
    for (int index = 0; index < inputs.size(); ++index) {
        if (!isLevel(inputs.at(index))) {
            open.append(index);
        }
    }
    const auto resultOf = [&inputs, &open, &levelFunction](const int reading) {
        QVector<bool> bits(inputs.size());
        for (int index = 0; index < inputs.size(); ++index) {
            bits[index] = (inputs.at(index) == Status::Active);
        }
        for (int slot = 0; slot < open.size(); ++slot) {
            bits[open.at(slot)] = ((reading >> slot) & 1) != 0;
        }
        return levelFunction(bits);
    };

    const int readings = 1 << open.size();
    const Status first = resultOf(0);
    bool agree = true;
    for (int reading = 1; agree && (reading < readings); ++reading) {
        agree = (resultOf(reading) == first);
    }
    if (agree) {
        return first;
    }

    // The readings disagree. The result is Unknown, tagged Error only if every input that decides it carries the tag;
    // an input decides when some reading of the others gives two results for its two levels
    for (int slot = 0; slot < open.size(); ++slot) {
        if (inputs.at(open.at(slot)) == Status::Error) {
            continue;
        }
        for (int reading = 0; reading < readings; ++reading) {
            if (((reading >> slot) & 1) == 0 && (resultOf(reading) != resultOf(reading | (1 << slot)))) {
                return Status::Unknown;
            }
        }
    }
    return Status::Error;
}

Status referenceGate(const ElementType type, const QVector<Status> &inputs)
{
    return readBothWays(inputs, [type](const QVector<bool> &bits) {
        return ReferenceKernelsDetail::levelStatus(ReferenceKernelsDetail::gateLevel(type, bits));
    });
}

bool isReferenceMemory(const ElementType type)
{
    switch (type) {
    case ElementType::DFlipFlop:
    case ElementType::TFlipFlop:
    case ElementType::JKFlipFlop:
    case ElementType::SRFlipFlop:
    case ElementType::DLatch:
    case ElementType::SRLatch:
        return true;
    default:
        return false;
    }
}

ReferenceMemory referenceMemoryStep(const ElementType type, const QVector<Status> &previous,
                                    const QVector<Status> &current, const ReferenceMemory state)
{
    // A change of the tag alone takes effect at once; the changes of value are the step's orders
    QVector<Status> start = previous;
    QVector<int> changed;
    for (int index = 0; index < current.size(); ++index) {
        if (sameValue(previous.at(index), current.at(index))) {
            start[index] = current.at(index);
        } else {
            changed.append(index);
        }
    }
    if (changed.size() <= 1) {
        return ReferenceKernelsDetail::singleStep(type, previous, current, state);
    }

    // Every order of the changes, one at a time, each order's state carried on (§2.6)
    QVector<Status> qs;
    QVector<Status> notQs;
    std::sort(changed.begin(), changed.end());
    do {
        QVector<Status> values = start;
        ReferenceMemory reached = state;
        for (const int index : std::as_const(changed)) {
            QVector<Status> next = values;
            next[index] = current.at(index);
            reached = ReferenceKernelsDetail::singleStep(type, values, next, reached);
            values = next;
        }
        qs.append(reached.q);
        notQs.append(reached.notQ);
    } while (std::next_permutation(changed.begin(), changed.end()));
    return {ReferenceKernelsDetail::merged(qs), ReferenceKernelsDetail::merged(notQs)};
}

Status referenceDFlipFlop(const QVector<Status> &inputs)
{
    // Order: data, clock, the clock's last level, stored output; the preset and clear are not asserted
    const Status data = inputs.at(0);
    const ReferenceMemory stored{inputs.at(3), referenceGate(ElementType::Not, {inputs.at(3)})};
    return referenceMemoryStep(ElementType::DFlipFlop, {data, inputs.at(2), Status::Active, Status::Active},
                               {data, inputs.at(1), Status::Active, Status::Active}, stored)
        .q;
}

Status referenceDFlipFlopChangingData(const Status oldData, const Status newData, const Status clock,
                                      const Status lastClock, const Status stored)
{
    const Status before = referenceDFlipFlop({oldData, clock, lastClock, stored});
    const Status after = referenceDFlipFlop({newData, clock, lastClock, stored});
    return (before == after) ? before : Status::Unknown;
}

Status referenceDLatch(const QVector<Status> &inputs)
{
    // Order: enable, data, stored output. The rule is memoryLevels' DLatch case, which takes data, enable, Q, ~Q
    return readBothWays(inputs, [](const QVector<bool> &bits) {
        return ReferenceKernelsDetail::memoryLevels(ElementType::DLatch, {bits[1], bits[0], bits[2], !bits[2]}).first;
    });
}
