// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for a titled area behind a part of the circuit (no simulation).
 */

#pragma once

#include <array>

#include "App/Element/GraphicElement.h"

class AnnotationHandle;

/**
 * \class Frame
 * \brief Titled, colored rectangle that groups a part of the circuit.
 *
 * \details Has no ports and is excluded from simulation. The title is the element's label, shown
 * on a tab over the top edge. The color is drawn behind the wires, and the tab in front of them.
 * Since those are two different heights in the scene, the color is a separate item that follows
 * the frame (see m_backdrop).
 *
 * The frame is held by its tab or its edges. Its inside belongs to the canvas, so the circuit in
 * it can be selected as usual, until the frame is selected: then it can be held anywhere.
 */
class Frame : public GraphicElement
{
    Q_OBJECT

public:
    /// Constructs a Frame element.
    explicit Frame(QGraphicsItem *parent = nullptr);
    ~Frame() override;

    // --- Geometry ---

    QSizeF size() const { return m_size; }
    void setSize(const QSizeF &size);

    /// Returns the rectangle of the frame in scene coordinates, without the tab.
    QRectF sceneRect() const { return {pos(), m_size}; }

    /// Moves and resizes the frame so that \a area, in scene coordinates, fits in it with a margin.
    void surround(const QRectF &area);

    /// Returns \c true if the frame can be held at \a pos (local coordinates) while not selected.
    bool isGrip(const QPointF &pos) const;

    // --- Contents ---

    /// Returns \c true if \a element is inside this frame: its center for most elements, and all
    /// of it for another frame.
    bool encloses(const GraphicElement *element) const;

    /// Returns the elements of the scene that are inside this frame.
    QList<GraphicElement *> contents() const;

    /// Returns \a elements followed by whatever is inside the frames among them.
    static QList<GraphicElement *> withContents(const QList<GraphicElement *> &elements);

    // --- Overrides ---

    QPointF turningPoint() const override;
    void setTurningPoint(const QPointF &point) override;
    void turn(int angle) override;
    QString color() const override { return m_color; }
    void setColor(const QString &color) override;
    QStringList availableColors() const override;
    QRectF labelSceneBoundingRect() const override;
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void updateTheme() override;
    void refresh() override {}
    QPointF dropAnchor(const QPointF &grabPoint) const override;
    void saveProperties(QMap<QString, QVariant> &map) const override;
    void loadProperties(const QMap<QString, QVariant> &map) override;

protected:
    void labelContentChanged() override;
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    /// A handle, and which sides of the frame it moves: -1 is left or top, 1 is right or bottom.
    struct Handle {
        AnnotationHandle *item;
        int x;
        int y;
    };

    void createHandles();
    void dragHandle(const Handle &handle, const QPointF &scenePos);
    void placeHandles();

    /// Recomputes the tab after a change to the title or to the width.
    void updateTab();

    std::array<Handle, 7> m_handles{};
    QGraphicsItem *m_backdrop = nullptr; ///< Draws the color. Becomes null if the scene deletes it.
    QByteArray m_stateBeforeDrag;
    QRectF m_rectBeforeDrag;

    QString m_color = QStringLiteral("Blue");
    QString m_tabText; ///< The title as shown, shortened if it doesn't fit.
    QRectF m_tab;      ///< Area of the tab in local coordinates.
    QSizeF m_size{320, 192};
};
