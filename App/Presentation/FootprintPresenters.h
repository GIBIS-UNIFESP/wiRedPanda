// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The presenters of the types drawn as vectors, in whatever size their ports need.
 */

#pragma once

#include "App/Presentation/ElementPresenter.h"

class QRectF;

/**
 * \class FootprintPresenter
 * \brief The base of the presenters of Mux, Demux, TruthTable and IC, whose body is their footprint.
 * \details That is a square of 64x64, larger where the ports reach past it (Element::renderBodyBounds()). It changes
 * only as the ports do, which the element reports once it has laid them out.
 */
class FootprintPresenter : public ElementPresenter
{
public:
    BodyShape measure(const Element &element) const override;
    void paintBody(QPainter &painter, const Element &element, const BodyContext &context) const override;

    /// The type and the footprint, which is all a plain package is drawn from.
    AppearanceKey appearanceKey(const Element &element) const override;

protected:
    /// Draws the body of \a element, with antialiasing, in \a footprint, whose corner is the painter's origin. Its size
    /// may not be finite, in a corrupted circuit, which is why nothing in it may be converted to int.
    virtual void paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const = 0;
};

/// Draws Mux as a trapezoid that narrows from its many inputs to its output.
class MuxPresenter final : public FootprintPresenter
{
protected:
    void paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const override;
};

/// Draws Demux as a trapezoid that widens from its input to its many outputs.
class DemuxPresenter final : public FootprintPresenter
{
protected:
    void paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const override;
};

/// Draws TruthTable as a grey package with a table on it, kept upright.
class TruthTablePresenter final : public FootprintPresenter
{
public:
    AppearanceKey appearanceKey(const Element &element) const override;

    /// Below the footprint.
    LabelPlacement label(const Element &element) const override;

protected:
    void paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const override;
};

/// Draws IC as a chip: a package with its first pin marked by a notch and the panda on it, kept upright. The colour of an
/// embedded one tells it from one read from a file. One with no circuit yet is the empty square.
class ICPresenter final : public FootprintPresenter
{
public:
    AppearanceKey appearanceKey(const Element &element) const override;

    /// Below the footprint, turned 90 degrees to stand along the side of the chip, as a package's name does.
    LabelPlacement label(const Element &element) const override;

protected:
    void paintFootprint(QPainter &painter, const Element &element, const QRectF &footprint) const override;
};
