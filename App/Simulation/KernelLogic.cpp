// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Simulation/KernelLogic.h"

#include "App/Core/StatusOps.h"
#include "App/Element/Element.h"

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

    // In a class of the type's own
    case KernelKind::DLatch:
    case KernelKind::SRLatch:
    case KernelKind::DFlipFlop:
    case KernelKind::TFlipFlop:
    case KernelKind::JKFlipFlop:
    case KernelKind::SRFlipFlop:
    case KernelKind::Mux:
    case KernelKind::Demux:
    case KernelKind::TruthTable:
    case KernelKind::Node:
        break;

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
