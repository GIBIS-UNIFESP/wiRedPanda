// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementPresenter: how the elements of each type look.
 */

#pragma once

#include <array>
#include <optional>

#include <QPointF>
#include <QString>

#include "App/Core/Enums.h"
#include "App/Element/BodyMeasure.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/Element/PictureLibrary.h"

class Element;
class QPainter;
class ThemeAttributes;

/// What a body is drawn in, apart from its element.
struct BodyContext {
    const ThemeAttributes &theme;
};

/**
 * \brief Everything paintBody() draws an element's body from, but the theme.
 * \details Two elements whose keys are equal draw the same body in the same theme, so one drawing does for both. A
 * presenter sets what its body depends on and leaves the rest alone; it leaves out what does not show, so that bodies
 * that look the same in an orientation share a key. An element's place and its selection, which ElementPainter draws,
 * are no part of its body. The key is these values and not a hash of them, since two bodies of one hash would show one
 * for the other, and they are compared exactly.
 */
struct AppearanceKey {
    ElementType type = ElementType::Unknown; ///< The type, where it draws more than a picture.
    std::optional<PictureId> picture;        ///< The picture the element names, the one for the Light theme.
    quint32 state = 0;                       ///< What the presenter draws by the element's state, as it packs it.
    std::array<qreal, 4> footprint{};        ///< Left, top, width and height of a body drawn to fit its ports.
    qreal rotation = 0;                      ///< The turn that labels or an icon in the body are kept upright in.
    bool flipX = false;                      ///< Likewise, the flips.
    bool flipY = false;
    QString text;                            ///< A text drawn in the body, as translated.

    /// Takes the turn and the flips of \a element, for a body with something in it to keep upright.
    void setOrientation(const Element &element);

    friend bool operator==(const AppearanceKey &, const AppearanceKey &) = default;
};

size_t qHash(const AppearanceKey &key, size_t seed = 0);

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

    /// What paintBody() draws \a element from as it is now.
    virtual AppearanceKey appearanceKey(const Element &element) const = 0;

    /// The slot of the appearance list whose picture \a element shows in its present state: the first, unless its type
    /// has more. Only its parameters may be read for it, since the first measure comes before the element is built.
    virtual int pictureSlot(const Element &element) const;

    /// Where the label of \a element goes: by default, right below a body of 64x64.
    virtual LabelPlacement label(const Element &element) const;

    /// Returns the operation a click at \a point, in \a element's own coordinates, triggers: the press operation
    /// anywhere by default, none for a type without one.
    virtual std::optional<Operation> activationAt(const Element &element, const QPointF &point) const;

    /// Registers \a presenter for the elements of \a type, in place of any it has; \a presenter outlives them.
    static void add(ElementType type, const ElementPresenter *presenter);

    /// The presenter registered for \a type; null for a type no element can be built as.
    static const ElementPresenter *find(ElementType type);

    /// The presenter registered for \a type, which an element has. Were one missing, a debug build stops and a release
    /// build shows such elements as their picture.
    static const ElementPresenter &of(ElementType type);
};

/// Registers a presenter for every type and installs what the model measures and draws elements through. Each program
/// that has elements calls it as it starts, before it makes the first.
void installPresenters();
