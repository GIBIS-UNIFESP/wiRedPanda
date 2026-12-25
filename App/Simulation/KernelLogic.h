// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief KernelLogic: how each kind of kernel computes an element's outputs.
 */

#pragma once

#include "App/Element/ElementTypeDescriptor.h"

class Element;

/**
 * \brief The logic that a type gets by naming a kernel in its descriptor (ElementTypeDescriptor::kernel).
 * \details Element::updateLogic() runs it. Of the kinds without any, the sources (isSource()) have their outputs from
 * elsewhere: a constant from its port's default, an input from the user and a clock from the time. An Instance is
 * computed by the circuit inside it, and None by nothing.
 */
namespace KernelLogic {

/// Computes the outputs of an element from its inputs.
using Logic = void (*)(Element &element);

/// The logic of \a kind; null if it has none, or if a class of the type's own has it.
Logic of(KernelKind kind);

/// Returns the select lines a multiplexer with \a inputs ports reads: the fewest, k, that address the other inputs
/// (2^k >= inputs - k), which are its data.
int muxSelectLines(int inputs);

/// Returns the select lines a demultiplexer with \a outputs ports reads: the fewest, k, that address them (2^k >=
/// outputs).
int demuxSelectLines(int outputs);

/// Whether elements of \a kind have outputs that no logic computes.
bool isSource(KernelKind kind);

} // namespace KernelLogic
