// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The place and the size of an element's label, and the interface the model has them measured through.
 */

#pragma once

#include <QFont>
#include <QPointF>
#include <QSizeF>
#include <QString>

class Element;

/// An element's label as it was measured: its text, the room that takes, and where it goes.
struct LabelShape {
    QPointF anchor;   ///< Where the label's top left corner goes, in the element's coordinates before a turn or flip.
    int rotation = 0; ///< The degrees the label turns by about that corner, whatever the element's own turn.
    QSizeF box;       ///< The room the text takes, unturned; empty for no text.
    QString text;     ///< The text shown, whose room \a box is.

    friend bool operator==(const LabelShape &, const LabelShape &) = default;
};

/**
 * \class LabelMeasure
 * \brief What the model asks for the shape and the font of an element's label.
 * \details Where a label goes depends on the element's type, and the room it takes on the font: both are
 * presentation's, which implements this and installs it with the other measures (installPresenters()) before the
 * program makes an element. An element keeps the last shape it was given, Element::labelShape().
 */
class LabelMeasure
{
public:
    virtual ~LabelMeasure() = default; // LCOV_EXCL_LINE -- what is installed is never destroyed

    /// Measures the label \a element shows in its present state.
    virtual LabelShape measure(const Element &element) const = 0;

    /// The font every label is measured and drawn in.
    virtual const QFont &font() const = 0;

    /// Makes \a measure the one installed() returns. It has to outlive every element.
    static void install(const LabelMeasure *measure);

    /// The measure installed. With none, a debug build stops: the program did not call installPresenters(). A release
    /// build goes on with labels of no size.
    static const LabelMeasure &installed();
};
