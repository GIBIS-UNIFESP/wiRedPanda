// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief SceneDropHandler: decodes drag-and-drop payloads into scene elements.
 */

#pragma once

#include <memory>
#include <optional>

#include <QCoreApplication>
#include <QPointF>

#include "App/Scene/DragPreview.h"

class GraphicElement;
class QGraphicsSceneDragDropEvent;
class QMimeData;
class Scene;
struct DragDropPayload;

/**
 * \class SceneDropHandler
 * \brief Decodes wiRedPanda drag-and-drop payloads (new element from the palette,
 * and clone-drag of an existing selection) and commits them to the owning Scene.
 *
 * \details Extracted from Scene, following the ConnectionManager pattern: it holds a
 * back-reference to the Scene and delegates element creation, undo commands, and
 * scene resizing back to it. Scene keeps the QGraphicsScene drag/drop event
 * overrides and forwards the payload handling here.
 */
class SceneDropHandler
{
    Q_DECLARE_TR_FUNCTIONS(SceneDropHandler)

public:
    explicit SceneDropHandler(Scene *scene);

    /// Returns \c true if \a mimeData carries a new element's payload that reads, or a clone's items, which are read
    /// when they are dropped.
    static bool isSupportedDropFormat(const QMimeData *mimeData);

    /// Builds a new element from a palette drag payload and adds it under the cursor. A payload that does not read adds
    /// nothing; an element that does not load from it throws, nothing added.
    void handleNewElementDrop(QGraphicsSceneDragDropEvent *event);

    /**
     * \brief Returns the picture of the IC that the palette's payload in \a mimeData names, drawn as the drop builds it.
     * \details Null for any other payload, and for one that does not read or an IC that does not load, which the drop
     * reports. The IC's file is read and never migrated: only a drop writes it.
     */
    DragPreview::Picture previewPicture(const QMimeData *mimeData);

    /// Re-instantiates a clone-dragged selection at the drop position.
    void handleCloneDrag(QGraphicsSceneDragDropEvent *event);

    /// Adds a new element from \a mimeData (palette add-without-drag path); takes ownership
    /// of \a mimeData. If \a scenePos is set, the element is placed there, snapped to the
    /// grid; otherwise it keeps its default position.
    void addFromMimeData(QMimeData *mimeData, std::optional<QPointF> scenePos = std::nullopt);

private:
    /// Builds the element \a payload names and loads it; throws when it does not load.
    std::unique_ptr<GraphicElement> buildElement(const DragDropPayload &payload);

    Scene *m_scene;
};
