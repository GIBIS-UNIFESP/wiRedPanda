// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The space an element's body takes, and the interface the model has it measured through.
 */

#pragma once

#include <QPointF>
#include <QRectF>

class Element;

/// The space an element's body takes, in the element's coordinates.
struct BodyShape {
    QRectF body;            ///< What is hit, selected and aligned.
    QPointF centre;         ///< The point the element turns and flips about.
    QRectF decoration = {}; ///< What is drawn beyond that and is none of it (a wireless node's indicator); mostly none.

    friend bool operator==(const BodyShape &, const BodyShape &) = default;
};

/**
 * \class BodyMeasure
 * \brief What the model asks for the shape of an element's body.
 * \details An element needs to know its shape to be hit, selected and turned, but how it looks is presentation's
 * business. So presentation implements this and installs it (installPresenters()) before the program makes an element,
 * and the model depends on nothing of presentation. An element keeps the last shape it was given.
 */
class BodyMeasure
{
public:
    virtual ~BodyMeasure() = default; // LCOV_EXCL_LINE -- what is installed is never destroyed

    /// Measures the body \a element has in its present state.
    virtual BodyShape measure(const Element &element) const = 0;

    /// Makes \a measure the one installed() returns. It has to outlive every element.
    static void install(const BodyMeasure *measure);

    /// The measure installed. With none, a debug build stops: the program did not call installPresenters(). A release
    /// build goes on with bodies of no size.
    static const BodyMeasure &installed();
};
