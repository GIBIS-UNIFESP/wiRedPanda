// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief InlineLabelEditor: on-canvas inline editing of an element's label.
 */

#pragma once

#include <QMetaObject>
#include <QPointer>

#include "App/Element/GraphicElement.h"

class QGraphicsProxyWidget;
class QPointF;
class Scene;
class Text;
class TextToolBar;

/**
 * \class InlineLabelEditor
 * \brief Hosts a temporary QLineEdit directly on the canvas to rename an element's label
 * in place, in response to GraphicElement::inlineEditRequested().
 *
 * \details Follows the SceneDropHandler/ConnectionManager pattern: holds a back-reference to
 * the owning Scene and delegates the undo command back to it. Only one inline edit is ever
 * active at a time; starting a new one commits whatever was already in progress.
 *
 * A Text element is edited in place instead, since it can hold several lines: it shows its own
 * text cursor, and this class only starts the edit, shows the toolbar with the formatting, and
 * pushes the undo command.
 */
class InlineLabelEditor
{
public:
    explicit InlineLabelEditor(Scene *scene);
    ~InlineLabelEditor();

    /// Starts inline-editing \a element's label, committing any already-in-progress edit first.
    void start(GraphicElement *element);

    /// Commits the current edit (if any): pushes an UpdateCommand only if the text actually
    /// changed, then closes the editor. Safe to call when nothing is being edited (no-op).
    void commit();

    /// Returns \c true while the keyboard belongs to an edit in progress.
    bool isActive() const { return m_active; }

    /// Returns \c true if \a scenePos is inside the text being edited.
    bool contains(const QPointF &scenePos) const;

    /// Discards the current edit (if any) and closes the editor without changing anything.
    void cancel();

private:
    void close();

    Scene *m_scene;
    QPointer<GraphicElement> m_target; ///< Cleared by itself if the element is deleted meanwhile.
    QPointer<Text> m_text;             ///< The same element, when it is edited in place.
    QPointer<TextToolBar> m_toolBar;   ///< Shown while m_text is edited.
    QGraphicsProxyWidget *m_proxy = nullptr;
    QMetaObject::Connection m_finishedConnection;
    bool m_active = false;
};
