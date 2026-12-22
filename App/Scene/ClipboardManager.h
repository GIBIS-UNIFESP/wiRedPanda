// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ClipboardManager: handles copy, cut, paste and clone-drag operations.
 */

#pragma once

#include <optional>

#include <QByteArray>
#include <QCoreApplication>
#include <QDataStream>
#include <QList>
#include <QMap>
#include <QPoint>
#include <QPointF>
#include <QSize>
#include <QString>
#include <QVersionNumber>

class QGraphicsItem;
class QImage;
class QMimeData;
class QRectF;
class QTransform;
class Scene;

/**
 * \class ClipboardManager
 * \brief Manages clipboard operations (copy/cut/paste) and clone-drag for the circuit scene.
 *
 * Extracted from Scene to decouple clipboard serialization and blob-registry
 * handling from the main circuit scene.  Delegates item creation and undo
 * commands back to the owning Scene.
 */
class ClipboardManager
{
    Q_DECLARE_TR_FUNCTIONS(ClipboardManager)

public:
    explicit ClipboardManager(Scene *scene);

    /// Copies the currently selected items to the system clipboard.
    void copy();

    /// Cuts the currently selected items (copy + delete).
    void cut();

    /// Pastes items from the system clipboard into the scene.
    void paste();

    /// Duplicates the current selection in place (a grid step down-right), without touching
    /// the system clipboard, as a single undoable step; the copies become the new selection.
    void duplicate();

    /**
     * \brief Returns whether \a mimeData carries circuit data paste() accepts.
     * \details Single source of truth for paste gating (context menu, future
     * action enabling): paste() reads both the current and the legacy mime
     * format, so any gate that checks only one of them silently drifts.
     */
    static bool canPaste(const QMimeData *mimeData);

    /// Initiates a clone-drag (Ctrl+drag) of the current selection.
    void cloneDrag(const QPointF &mousePos);

    /// Maximum width/height (in device pixels) buildDragImage() will allocate. A drag ghost is
    /// a transient visual aid, not saved output, so a modest cap is enough — selection extent
    /// beyond this is scaled down to fit rather than sized proportionally.
    static constexpr int kMaxDragImageDimension = 1024;

    /**
     * \brief Renders \a sourceRect of \a scene, mapped through \a viewTransform, into a
     * transparent-filled QImage bounded by kMaxDragImageDimension.
     * \details \a sourceRect is a union of selected elements' scene bounding rects — unbounded
     * magnitude, since position validation on load only rejects non-finite coordinates, never
     * bounds them. Scaled down to fit rather than allocated proportionally. Exposed for testing.
     */
    static QImage buildDragImage(Scene *scene, const QTransform &viewTransform, const QRectF &sourceRect);

    /**
     * \brief Returns the drag cursor's hot spot in a drag image of \a imageSize for a press \a offset from its corner.
     * \details The press is on the selection, so its offset normally lies within the image; it is held there before it
     * becomes an int, since a selection spread past int's range gives an offset that does not fit. Exposed for testing.
     */
    static QPoint dragHotSpot(const QPointF &offset, const QSize &imageSize);

private:
    /// Serializes \a items into \a stream (centroid + element data).
    static void serializeItems(const QList<QGraphicsItem *> &items, QDataStream &stream);

    /// Serializes \a items and then deletes them from the scene.
    void serializeAndDelete(const QList<QGraphicsItem *> &items, QDataStream &stream);

    /// Reads the selection's centre into \a center and the items after it from \a stream, embedded ICs resolved
    /// against \a blobRegistry, and returns the items, not yet in the scene. If reading throws, nothing read is kept.
    QList<QGraphicsItem *> readItems(QDataStream &stream, const QVersionNumber &version,
                                     QMap<QString, QByteArray> &blobRegistry, QPointF &center);

    /// Adds \a items, read by readItems() with their selection's \a center, to the scene. Without \a fixedOffset the
    /// new items are placed relative to the cursor (paste); with it they are shifted by exactly that vector from the
    /// originals (duplicate).
    void addItems(const QList<QGraphicsItem *> &items, const QPointF &center,
                  std::optional<QPointF> fixedOffset = std::nullopt);

    Scene *m_scene = nullptr;
};
