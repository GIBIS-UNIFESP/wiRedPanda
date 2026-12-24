// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementPictures: the pictures elements show, and how each is drawn in an orientation.
 */

#pragma once

#include <memory>
#include <optional>

#include <QPixmap>

#include "App/Core/Enums.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/PictureLibrary.h"

class Element;
class QPainter;
class QSize;
class QSvgRenderer;

/// A picture made ready to draw in one orientation.
struct PictureVariant {
    QPixmap pixmap;                         ///< Its pixels, whose size is the picture's.
    std::shared_ptr<QSvgRenderer> renderer; ///< Draws an SVG sharp at any zoom; null for a picture that is not one.
    bool oriented = false;                  ///< Whether its labels were turned, rather than left as the file has them.
};

/// The picture an element shows, by what tells it from another: which it is, and whether labels in it are turned to
/// stay upright, without which it is the same in every orientation.
struct ShownPicture {
    PictureId id;
    bool oriented = false;
};

/**
 * \class ElementPictures
 * \brief The pictures of every element: the PictureLibrary installPresenters() installs, and what draws them.
 * \details A file is read once, however many elements show it, and again when it is loaded after it changed.
 *
 * An element that is turned or flipped takes its picture along, and the letters in it with it. So that they stay
 * readable, each label of an SVG (a `<text>`, or whatever is marked `class="pin-label"`) is turned back about its own
 * centre first: such a picture has a variant for each orientation it is shown in, and any other has one. An angle can
 * be any number, as MCP can set it, so the variants are kept within variantBudget. All of it is the GUI thread's.
 *
 * Of the built-in pictures, the latches' and the flip-flops' are drawn once for each theme. An element names the one for
 * Light, and is shown the other in the Dark theme (themed()). Both are of one size, so its body stays the same.
 */
class ElementPictures final : public PictureLibrary
{
public:
    static const ElementPictures &instance();

    std::optional<PictureId> load(const QString &path) const override;

    /// The picture \a element shows in \a theme, as its orientation needs it; null if it shows none. The next call may
    /// drop what this one returned.
    const PictureVariant *shown(const Element &element, Theme theme) const;

    /// The picture \a element shows now, for its appearance key; none while it shows none. In the Dark theme the id is
    /// still the Light one's, whose sibling is shown (themed()).
    std::optional<ShownPicture> shownPicture(const Element &element) const;

    /// Draws \a variant with \a painter, its corner at the origin.
    static void draw(QPainter &painter, const PictureVariant &variant);

    /// The picture at \a path in \a theme, as large as fits in \a size; null if it does not load.
    static QPixmap preview(const QString &path, Theme theme, const QSize &size);

    /// The picture that \a theme shows for the one at \a path. For Dark, that is the file of the same name in the Dark
    /// folder next to the Light one that holds it, if the program was built with both; for anything else, \a path itself.
    static QString themed(const QString &path, Theme theme);

    /// The turn of \a degrees as one from 0 up to 360, so that -90 and 270, which look the same, are the same: to a
    /// picture's variants and to an appearance key.
    static qreal canonicalTurn(qreal degrees);

    /// The picture that stands for \a type in the palette and the menus, in the current theme; null for one that has
    /// none, as IC, and for ElementType::Unknown.
    static QPixmap typePicture(ElementType type);

    /// The bytes all variants may take together, past which those not shown for the longest go, and are made again when
    /// they are next shown. Every bundled picture fits in the sixteen orientations the editor can give it, with room
    /// to spare.
    static constexpr qsizetype variantBudget = 16 * 1024 * 1024;

private:
    friend class TestElementPictures;

    ElementPictures() = default;

    /// Whether the picture \a id is an SVG with labels in it, which are turned to stay upright.
    static bool isLabelled(PictureId id);

    /// How many variants of the picture \a id there are now.
    static qsizetype variantCount(PictureId id);
    /// The bytes that all variants there are now take of variantBudget.
    static qsizetype variantBytes();
    /// The bytes that those of the picture \a id take.
    static qsizetype variantBytes(PictureId id);
};
