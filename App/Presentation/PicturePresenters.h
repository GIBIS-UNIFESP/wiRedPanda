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

    /// The picture alone. A presenter that draws over it adds what it draws.
    AppearanceKey appearanceKey(const Element &element) const override;

    /// The space of the picture \a element shows, in any theme, whose corner is the element's origin; empty while it
    /// shows none.
    static QRectF pictureRect(const Element &element);

protected:
    /// Called with the picture drawn: draws what the type has over it and around it. Nothing, unless overridden.
    virtual void paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const;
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

    /// Beside the body.
    LabelPlacement label(const Element &element) const override;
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
    AppearanceKey appearanceKey(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const override;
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
    AppearanceKey appearanceKey(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const override;

private:
    QList<int> m_segments;
};

/**
 * \brief Shows Node, and waves over the port that a wireless one does without, in the colour of the level it carries.
 * \details The waves are beyond the body (BodyShape::decoration): the node is not hit, selected or aligned by them.
 */
class NodePresenter final : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override;
    AppearanceKey appearanceKey(const Element &element) const override;

    /// Below the node's small body.
    LabelPlacement label(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const override;
};

/**
 * \brief Shows Text, with a hint to write something while its label is empty.
 * \details The label is an item of its own below the picture, and its box belongs to the body, so that a click on it is
 * on the text. So does the place of the hint, shown or not.
 */
class TextPresenter final : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override;
    AppearanceKey appearanceKey(const Element &element) const override;

protected:
    void paintOverlay(QPainter &painter, const Element &element, const BodyContext &context) const override;
};
