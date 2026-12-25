// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief PropertyShortcutHandler: dispatches keyboard shortcuts that cycle element properties.
 */

#pragma once

#include <functional>

#include <QCoreApplication>

class Element;
class Scene;

/**
 * \class PropertyShortcutHandler
 * \brief Dispatches keyboard shortcuts that cycle element properties and types.
 *
 * Extracted from Scene to decouple property-cycling dispatch logic (input count,
 * frequency, color, element morphing) from the main circuit scene.
 */
class PropertyShortcutHandler
{
    Q_DECLARE_TR_FUNCTIONS(PropertyShortcutHandler)

public:
    explicit PropertyShortcutHandler(Scene *scene);

    /// Decrements the primary property of each selected element.
    void prevMainProperty();
    /// Increments the primary property of each selected element.
    void nextMainProperty();
    /// Decrements the secondary property of each selected element.
    void prevSecondaryProperty();
    /// Increments the secondary property of each selected element.
    void nextSecondaryProperty();
    /// Morphs each selected element to the next type in the cycle.
    void nextElement();
    /// Morphs each selected element to the previous type in the cycle.
    void prevElement();

private:
    Scene *m_scene = nullptr;

    /// Shared implementation for prev/nextMainProperty(); \a dir is -1 (prev) or +1 (next).
    void adjustMainProperty(int dir);
    /// Shared implementation for prev/nextSecondaryProperty(); \a dir is -1 or +1.
    void adjustSecondaryProperty(int dir);
    /// Snapshots \a element, applies \a mutate, then pushes an UpdateCommand so the
    /// change is undoable. Shared by adjustMainProperty() and adjustSecondaryProperty().
    void applyWithUndo(Element *element, const std::function<void()> &mutate);
    /// Steps the colour of \a element to the one before it, or after it when \a dir is +1, if the element offers one.
    void stepColour(Element *element, int dir);
    /// Sets the frequency of \a element to \a frequency Hz, as its spec takes it.
    void setFrequency(Element *element, double frequency);
};
