// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Owns an Element's appearance lists and the pictures it can show.
 */

#pragma once

#include <optional>

#include <QCoreApplication>
#include <QList>
#include <QPixmap>
#include <QStringList>

#include "App/Element/PictureLibrary.h"

class Element;

/**
 * \class ElementAppearance
 * \brief Owns the pictures an Element can show: the default/alternative appearance lists and the picture each slot of
 * them loaded.
 *
 * \details The pictures are loaded, oriented, sized and drawn by presentation, through the installed PictureLibrary:
 * this keeps only the id each slot's picture is loaded as. Which slot an element shows is its presenter's to pick from
 * the element's state. Orientation state (rotation/flip) stays on the owning element; this type reaches it through a
 * narrow owner reference, which it also uses to report the picture's changes.
 */
class ElementAppearance
{
    Q_DECLARE_TR_FUNCTIONS(ElementAppearance)

public:
    /// Constructs the appearance bound to its owning \a owner element.
    explicit ElementAppearance(Element *owner);
    ~ElementAppearance();

    Q_DISABLE_COPY_MOVE(ElementAppearance)

    /// Starts both appearance lists as \a defaultAppearances, the type's built-in pictures, so each slot of the active
    /// list has a default to fall back to.
    void seed(const QStringList &defaultAppearances);

    // --- The pictures ---

    /// Returns the picture of slot \a slot, as the installed PictureLibrary loaded it; nothing for a slot out of range
    /// or one with no picture.
    std::optional<PictureId> picture(int slot) const
    {
        return ((slot >= 0) && (slot < m_slots.size())) ? m_slots.at(slot).picture : std::nullopt;
    }

    /// Returns the path of the picture of slot \a slot: the one asked for, or the slot's default when that did not
    /// load; empty for a slot out of range or one with no picture.
    QString picturePath(int slot) const { return m_slots.value(slot).shown; }

    /// Returns true if at least one default appearance is available.
    bool hasDefaultAppearances() const { return !m_defaultAppearances.isEmpty(); }

    /**
     * \brief Loads the picture of each slot of the active list whose path changed, and reports the pictures replaced.
     * \details Called whenever the lists change. A picture that does not load (its file gone, or not an image) gives
     * its slot the slot's default and the slot keeps its path: a state change or an undo goes on. Opening a file
     * reports it (reportFailedPicture()). A file loaded as another version than it last was, having been edited, gone or
     * come back, is shown so by every element that shows it, which this has them do.
     */
    void appearanceChanged();

    /// Throws a Pandaception naming the first slot's picture that did not load, and why.
    void reportFailedPicture() const;

    // --- Appearance list ---

    /// Switches the appearance: restores defaults or applies \a fileName at slot 0.
    void setAppearance(const bool defaultAppearance, const QString &fileName);

    /// Sets a custom appearance at \a index (empty \a fileName restores that slot's default).
    void setAppearanceAt(const int index, const QString &fileName);

    /// Returns the built-in default appearance paths.
    const QStringList &defaultAppearances() const { return m_defaultAppearances; }

    /// Returns the active (possibly user-customised) appearance paths.
    const QStringList &alternativeAppearances() const { return m_alternativeAppearances; }

    /// Copies the default appearances over the alternative list (restore-to-default).
    void resetAlternativeToDefault() { m_alternativeAppearances = m_defaultAppearances; }

    /// Sets one alternative-appearance slot without reloading the picture (serializer / subclass use).
    void setAlternativeAppearanceAt(const int index, const QString &path);

    /// Sets the "using built-in default appearance" flag.
    void setUsingDefaultAppearance(const bool value) { m_usingDefaultAppearance = value; }

    /// Returns true when the active appearance still matches the built-in default.
    bool usingDefaultAppearance() const { return m_usingDefaultAppearance; }

    /// Recomputes the using-default flag by comparing the alternative and default lists.
    void recomputeUsingDefault();

    /// Returns the external (non-resource) appearance file paths the element depends on.
    QStringList externalFiles() const;

private:
    friend class TestElementPictures;

    Element *m_owner = nullptr;

    /// One slot of the active list as it was last loaded.
    struct Slot {
        QString asked;                    ///< The path the slot had, which it is not loaded from twice.
        QString shown;                    ///< The path its picture comes from: that one, or its default when that fails.
        std::optional<PictureId> picture; ///< The picture, as the PictureLibrary loaded it.

        /// Shows what \a asked loaded as, or \a fallback's picture if it did not load.
        void show(std::optional<PictureId> loaded, const QString &fallback);
        /// Whether \a asked did not load.
        bool failed() const { return !asked.isEmpty() && (!picture || (shown != asked)); }
    };

    /// Loads \a slot from \a path if it was asked for another, or from \a fallback when that fails; returns whether its
    /// picture was replaced. An empty path leaves the picture as it is.
    static bool reload(Slot &slot, const QString &path, const QString &fallback);

    /// Has the files the slots show know this appearance as one that shows them.
    void enterFiles();
    /// Undoes enterFiles(), in a time that does not grow with how many appearances show the same files.
    void leaveFiles();
    /// How many appearances the file \a path knows; none for a resource, which never changes and so knows none.
    static qsizetype countShowing(const QString &path);

    /// Has every other appearance that shows the file \a path show \a version of it, if it last loaded as another.
    void tellOthers(const QString &path, std::optional<PictureId> version);
    /// Shows \a version of the file \a path, none if it did not load, in each slot that was asked for it.
    void takeVersion(const QString &path, std::optional<PictureId> version);

    QList<Slot> m_slots; ///< Each slot of the active list.

    QStringList m_defaultAppearances;     ///< Built-in appearance paths (resource files).
    QStringList m_alternativeAppearances; ///< Active appearance paths (user paths override defaults).
    bool m_usingDefaultAppearance = true; ///< True while the active appearance matches the default.
};
