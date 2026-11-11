// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <functional>

#include <QVector>

#include "App/Core/Enums.h"

/**
 * \brief Whether \a a is at most \a b in the flat order of §2.1: Unknown is below every value, and the two levels and
 * Error are unordered among themselves.
 */
bool atMostInFlatOrder(Status a, Status b);

/// Whether \a status is a level, Inactive or Active, and not Unknown, tagged Error or not.
bool isLevel(Status status);

/// Whether \a a and \a b are one value of §2.1, the tag aside: a change between Unknown and Error is no event (§2.0).
bool sameValue(Status a, Status b);

/**
 * \brief Reads \a inputs both ways (§2.0, §2.3): each Unknown or Error input is read as Inactive and as Active, and
 * \a levelFunction gives the result of one reading, Unknown where the reading is out of the element's domain.
 * \details Where every reading agrees the result is that value. Where they disagree it is Unknown, tagged Error only if
 * every deciding input carries the tag (P5.36); an input decides when some reading of the others gives two results for
 * its two levels, so an out-of-domain reading is an Unknown with no tag of its own (P5.36a). Written to be read, not to
 * be fast: it enumerates the readings. The oracle keeps its own copy, since it must not share code with the kernel in
 * App/Simulation/KernelLogic.cpp, which reads both ways the same way.
 */
Status readBothWays(const QVector<Status> &inputs, const std::function<Status(const QVector<bool> &)> &levelFunction);

/**
 * \brief The value of a combinational gate of \a type on \a inputs, by the rule of §2.3 written out.
 * \details Each Unknown or Error input is read both ways, as Inactive and as Active, and every reading is computed at
 * levels. Where the readings agree the gate outputs that value. Where they disagree it outputs Unknown if an Unknown
 * input decides it, that is, some setting of the other open inputs makes its own level change the output; else Error
 * (IEEE 1164 ranks Unknown first). Written to be read, not to be fast: it enumerates the readings.
 */
Status referenceGate(ElementType type, const QVector<Status> &inputs);

/// The stored outputs of a memory node, Q and ~Q; a fresh node holds Q low and ~Q high (§2.4).
struct ReferenceMemory
{
    Status q = Status::Inactive;
    Status notQ = Status::Active;

    friend bool operator==(const ReferenceMemory &, const ReferenceMemory &) = default;
};

/// Whether \a type is one of the six memory kinds: the D, T, JK and SR flip-flops, the D latch and the SR latch.
bool isReferenceMemory(ElementType type);

/**
 * \brief One step of a memory node of \a type: its inputs, in the element's port order, go from \a previous to
 * \a current, from the stored outputs \a state.
 * \details A single change is read both ways (§2.3): a flip-flop's clock rises where it goes from Inactive to Active,
 * and a clock that is not a level before and after the step is kept and has no edge, a change between Unknown and Error
 * included (§2.0); ~Preset and ~Clear are active low and override; the latches are level-sensitive. The out-of-domain
 * rows give Unknown (§2.0): a T or a JK flip-flop toggled from Q = ~Q = 1, and an SR flip-flop clocked with S = R = 1.
 * Where more than one input changes in the step, the step is every order of those changes, one at a time, and it
 * stores what the orders agree on, Unknown where they disagree (§2.6). A change of the tag alone is no change of the
 * value: it takes effect with no order of its own.
 */
ReferenceMemory referenceMemoryStep(ElementType type, const QVector<Status> &previous, const QVector<Status> &current,
                                    ReferenceMemory state);

/**
 * \brief The value of a D flip-flop on \a inputs, ordered data, clock, the clock's last level, and the stored output.
 * \details Stores the data on a rising edge, the clock having gone from Inactive to Active since it last sampled. A
 * clock that is not a level, both last time and now, is kept and has no edge, Unknown and Error both times included.
 */
Status referenceDFlipFlop(const QVector<Status> &inputs);

/**
 * \brief The value of a D flip-flop whose data changes in the clock's round, on \a oldData and \a newData, ordered as
 * referenceDFlipFlop() orders its inputs but with the data given twice: the outcome is what the two data readings agree
 * on, and Unknown where they give different outcomes (§2.6).
 */
Status referenceDFlipFlopChangingData(Status oldData, Status newData, Status clock, Status lastClock, Status stored);

/**
 * \brief The value of a D latch on \a inputs, ordered enable, data, and the stored output: transparent while enabled.
 */
Status referenceDLatch(const QVector<Status> &inputs);
