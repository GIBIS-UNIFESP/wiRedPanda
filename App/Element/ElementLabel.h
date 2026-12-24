// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Draggable element icon+label widget used in the element palette.
 */

#pragma once

#include <QFrame>
#include <QLabel>
#include <QMimeData>
#include <QPoint>

#include "App/Core/Enums.h"
#include "App/Scene/DragPreview.h"

/**
 * \class ElementLabel
 * \brief Icon and name widget shown in the left-panel element palette.
 *
 * \details Displays a small pixmap and the translated element name.
 * When dragged, it produces MIME data that the scene interprets to drop
 * a new element into the circuit.
 */
class ElementLabel : public QFrame
{
    Q_OBJECT

public:
    /**
     * \brief Constructs an ElementLabel from a pixmap.
     * \param pixmap     Icon image.
     * \param type       Element type identifier.
     * \param icFileName IC file path or blob name (for embedded ICs).
     * \param parent     Optional parent widget.
     * \param isEmbedded True if this label represents an embedded IC.
     */
    explicit ElementLabel(const QPixmap &pixmap, ElementType type, const QString &icFileName, QWidget *parent = nullptr, bool isEmbedded = false);

    // --- Queries ---

    /// Returns the element type identifier for this label.
    const ElementType &elementType() const;

    /// Returns the IC file path, or an empty string for built-in elements.
    QString icFileName() const;

    /// Returns true if this label represents an embedded IC.
    bool isEmbedded() const;

    /// Returns the displayed element name.
    QString name() const;

    /// Returns the icon pixmap shown in this label.
    const QPixmap &pixmap() const;

    // --- Drag support ---

    /// Creates and returns the MIME data payload used for drag-and-drop.
    QMimeData *mimeData() const;

    /// Returns the picture the scene draws while this label's element is dragged over it. Null for an IC, whose size its
    /// ports set: the scene draws the IC itself (SceneDropHandler::previewPicture()).
    DragPreview::Picture dragPicture() const;

    /// Initiates a drag operation carrying this label's element type.
    void startDrag();

    // --- Display updates ---

    /// Updates the displayed name to match the current application locale.
    void updateName();

    /// Shows \a pixmap as the element's icon: the palette's, as the theme changes.
    void setPixmap(const QPixmap &pixmap);

signals:
    /// Emitted on double-click so the palette can add this element to the active scene
    /// without a drag. Carries a fresh MIME payload (ownership passes to the receiver).
    void addToSceneRequested(QMimeData *mimeData);

protected:
    /// Records the press position; the drag itself only begins once the pointer moves
    /// (see mouseMoveEvent) so a double-click isn't pre-empted by a drag on the press.
    void mousePressEvent(QMouseEvent *event) override;

    /// Starts the drag once the pointer moves past the platform drag threshold.
    void mouseMoveEvent(QMouseEvent *event) override;

    /// Requests adding this element to the active scene (drag-free shortcut).
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    /// The point of the icon the drag holds, its centre: a drop puts the element's top-left corner this far from the
    /// cursor, snapped to the grid.
    QPoint dragOffset() const;

    // --- Members ---

    QPoint m_dragStartPos;            ///< Left-press position; drag starts when the pointer leaves it.
    ElementType m_elementType = ElementType::Unknown;
    QLabel m_iconLabel;
    QLabel m_nameLabel;
    QPixmap m_pixmap;
    QString m_icFileName;
    bool m_isEmbedded = false;
};
