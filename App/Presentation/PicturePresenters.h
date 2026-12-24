// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The presenters of the types that show a picture, some with a drawing of their state over it.
 */

#pragma once

#include <QList>

#include "App/Presentation/ElementPresenter.h"

class QRectF;

/// The presenter of a type whose body is its picture, and the base of those of the types that draw over theirs.
class PicturePresenter : public ElementPresenter
{
public:
    BodyShape measure(const Element &element) const override;
    void paintBody(QPainter &painter, const Element &element, const BodyContext &context) const override;

    /// The space of the picture \a element shows, whose corner is the element's origin; empty while it shows none.
    static QRectF pictureRect(const Element &element);

protected:
    /// Called with the picture drawn: draws what the type has over it. Nothing, unless overridden.
    virtual void paintOverlay(QPainter &painter, const Element &element) const;
};

/// Shows an input's level: InputButton, InputSwitch and Clock have a picture for off and one for on.
class LevelPresenter final : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override;
};

/// Shows whether an audio output plays: Buzzer and AudioBox have a picture for each.
class AudioPresenter final : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override;
};

/// Shows an LED in the colour it was last lit in, or as unlit.
class LedPresenter final : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override;
};

/**
 * \brief Shows InputRotary's positions as marks around the dial, and an arrow at the one selected.
 * \details They keep the places they have on the built-in dial, around the centre of whatever picture is shown. Past
 * the edges of a small one, they still belong to the body.
 */
class RotaryPresenter final : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element) const override;
};

/**
 * \brief Shows the lit segments of a Display7, Display14 or Display16 in its colour, over the picture of it unlit.
 * \details The segments' own pictures are 64x64, and belong to the body whatever the size of the one under them.
 */
class SegmentDisplayPresenter final : public PicturePresenter
{
public:
    /// \a segments is where each input's segment is in the display's default appearance list.
    explicit SegmentDisplayPresenter(QList<int> segments);

    BodyShape measure(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element) const override;

private:
    QList<int> m_segments;
};

/// Shows Text, whose label and hint are items of its own below its picture: a click on them is on the text.
class TextPresenter final : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override;
};
