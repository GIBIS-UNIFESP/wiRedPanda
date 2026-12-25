// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief DisplaySegments: the inputs of the 7-, 14- and 16-segment displays, one for each segment.
 */

#pragma once

#include <optional>
#include <span>

#include <QtGlobal>

#include "App/Element/PortAttributes.h"

class Element;

/// A segment, as a display's table lists it. Its texts are literals.
struct DisplaySegment {
    qreal x; ///< The place of its port.
    qreal y;
    const char *letter;      ///< What data sheets call it, the same in every language.
    const char *description; ///< Where it is on the display, marked for translation in the context of the type.
};

namespace DisplaySegments {

/// What \a display sets on its input \a index, whose segment is the one of that index in \a segments; nothing past the
/// last. The input's name is the segment's letter and, in parentheses, its description in the current language. One
/// left unconnected is no fault, and leaves the segment dark.
std::optional<PortAttributes> input(const Element &display, std::span<const DisplaySegment> segments, int index);

} // namespace DisplaySegments
