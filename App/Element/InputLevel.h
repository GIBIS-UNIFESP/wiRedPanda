// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief InputLevel: what the types the user operates (the switch, the button, the clock and the rotary) share.
 */

#pragma once

#include "App/Element/ElementTypeDescriptor.h"
#include "App/Element/Parameters.h"

/// The parts their descriptors are made of. The rotary takes only the lock: it has a position, and no level.
namespace InputLevel {

/// The lock (ParamId::Locked), with which the user cannot operate the input.
ParamSpec lockSpec();

/// The level (ParamId::On), which a file keeps under \a key, or not at all if that is null.
ParamSpec levelSpec(const char *key);

/// Makes the level what \a descriptor's type drives its output with, and what picks its picture: the first slot when
/// it is low, the second when it is high.
void drive(ElementTypeDescriptor &descriptor);

} // namespace InputLevel
