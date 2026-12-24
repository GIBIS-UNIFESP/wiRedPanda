// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The interface an element has itself drawn through, as the graphics item it is.
 */

#pragma once

class Element;
class QPainter;

/**
 * \class BodyPainter
 * \brief What an element's paint() hands the drawing to.
 * \details The graphics view paints the model's elements, which know nothing of how they look. Presentation, which
 * does, implements this and installs it with BodyMeasure (installPresenters()), before the program makes an element.
 */
class BodyPainter
{
public:
    virtual ~BodyPainter() = default; // LCOV_EXCL_LINE -- what is installed is never destroyed

    /// Draws \a element with \a painter, whose origin is the element's: its selection, if it is selected, and its body.
    virtual void paint(QPainter &painter, const Element &element) const = 0;

    /// Makes \a painter the one installed() returns. It has to outlive every element.
    static void install(const BodyPainter *painter);

    /// The painter installed. With none, a debug build stops: the program did not call installPresenters(). A release
    /// build goes on and draws nothing.
    static const BodyPainter &installed();
};
