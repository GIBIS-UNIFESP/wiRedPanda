// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementPainter: an element drawn whole, in a theme.
 */

#pragma once

class BodyPainter;
class Element;
class QPainter;
class ThemeAttributes;

/**
 * \namespace ElementPainter
 * \brief Draws elements, each in its own coordinates and in the theme its caller hands over.
 *
 * \details A selected element's selection comes first, the same for every type, so that nothing of the body is hidden
 * by it; then its presenter draws the body, which does not know whether the element is selected.
 */
namespace ElementPainter {

/// Draws \a element with \a painter in \a theme: its selection, if it is selected, over its outline, and its body.
void paint(QPainter &painter, const Element &element, const ThemeAttributes &theme);

/// The BodyPainter the model's elements draw themselves with, as graphics items do: paint(), in whichever theme is
/// current as they are painted.
const BodyPainter &inCurrentTheme();

} // namespace ElementPainter
