// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementPresenter: how the elements of each type look.
 */

#pragma once

#include <QPointF>

#include "App/Core/Enums.h"
#include "App/Element/BodyMeasure.h"

class Element;
class QPainter;
class ThemeAttributes;

/// What a body is drawn in, apart from its element.
struct BodyContext {
    const ThemeAttributes &theme;
};

/// Where a type puts its elements' labels.
struct LabelPlacement {
    QPointF anchor;   ///< The place of the label's top left corner, in the element's coordinates before a turn or flip.
    int rotation = 0; ///< The degrees it is turned by about that.
};

/**
 * \class ElementPresenter
 * \brief Measures and draws the body of any element of the types it is registered for.
 * \details It has no state: all it needs it reads from the element it is handed, each time. The model reaches the
 * presenters through BodyMeasure, LabelMeasure and BodyPainter alone, the last by way of ElementPainter.
 */
class ElementPresenter
{
public:
    virtual ~ElementPresenter() = default; // LCOV_EXCL_LINE -- the presenters are never destroyed

    /// Measures the body \a element has in its present state.
    virtual BodyShape measure(const Element &element) const = 0;

    /// Draws the body of \a element in \a context with \a painter, whose origin is the element's. The selection is no
    /// part of it.
    virtual void paintBody(QPainter &painter, const Element &element, const BodyContext &context) const = 0;

    /// The slot of the appearance list whose picture \a element shows in its present state: the first, unless its type
    /// has more. Only its parameters may be read for it, since the first measure comes before the element is built.
    virtual int pictureSlot(const Element &element) const;

    /// Where the label of \a element goes: by default, right below a body of 64x64.
    virtual LabelPlacement label(const Element &element) const;

    /// The presenter registered for \a type; null for a type no element can be built as.
    static const ElementPresenter *find(ElementType type);

    /// The presenter registered for \a type, which an element has. Were one missing, a debug build stops and a release
    /// build shows such elements as their picture.
    static const ElementPresenter &of(ElementType type);
};

/// Registers a presenter for every type and installs what the model measures and draws elements through. Each program
/// that has elements calls it as it starts, before it makes the first.
void installPresenters();
