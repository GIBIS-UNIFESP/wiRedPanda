// Copyright 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief A node's wireless mode, read and set as its enum.
 */

#pragma once

#include "App/Core/Enums.h"

class Element;

/**
 * \namespace WirelessNode
 * \brief The wireless mode of a node (ParamId::Wireless), which the parameter keeps as a number.
 */
namespace WirelessNode {

/// Returns the mode of \a element; WirelessMode::None for a type without one.
WirelessMode mode(const Element &element);

/// Sets the mode of \a node, whose type has one, to \a mode; a mode out of range is WirelessMode::None.
void setMode(Element &node, WirelessMode mode);

} // namespace WirelessNode
