// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for an arrow or a line that points at something (no simulation).
 */

#pragma once

#include "App/Element/GraphicElement.h"

class AnnotationHandle;

/**
 * \class Arrow
 * \brief Straight arrow used to point at a part of the circuit, or a plain line.
 *
 * \details Has no ports and is excluded from simulation. Each end is moved by dragging its
 * handle. The label, if there is one, is shown beside the middle of the arrow.
 *
 * It replaces the fixed horizontal line of older versions, and keeps its element type. The lines
 * in older files become arrows without heads, at the same place.
 *
 * The rotation and flip of the base class are not used: turning an arrow moves its ends.
 */
class Arrow : public GraphicElement
{
    Q_OBJECT

public:
    /// Which ends have an arrowhead. Saved by name.
    enum class Heads { End, Both, None };
    Q_ENUM(Heads)

    /// Length of the shortest arrow that can be made.
    static constexpr qreal kMinLength = 16.0;

    /// Constructs an Arrow element.
    explicit Arrow(QGraphicsItem *parent = nullptr);

    // --- Geometry ---

    QPointF sceneStart() const { return pos() + m_start; }
    QPointF sceneEnd() const { return pos() + m_end; }

    /// Moves both ends, in scene coordinates. Does nothing if they are too close together.
    void setSceneEnds(const QPointF &start, const QPointF &end);

    /// Returns \a scenePos moved to the nearest point where an end can be dragged.
    static QPointF snapped(const QPointF &scenePos);

    // --- Appearance ---

    Heads heads() const { return m_heads; }
    void setHeads(Heads heads);

    bool isDashed() const { return m_dashed; }
    void setDashed(bool dashed);

    QString color() const override { return m_color; }
    void setColor(const QString &color) override;
    QStringList availableColors() const override;
    bool hasArrowStyle() const override { return true; }

    // --- Overrides ---

    QPointF turningPoint() const override;
    void setTurningPoint(const QPointF &point) override;
    void turn(int angle) override;
    void mirror(int axis) override;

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

private:
    AnnotationHandle *createHandle(bool atStart);

    /// Returns the area of the label in local coordinates, also when there is no label yet.
    QRectF labelRect() const;

    /// Places the handles and the label after a change to the ends.
    void updateLayout();

    AnnotationHandle *m_startHandle = nullptr;
    AnnotationHandle *m_endHandle = nullptr;
    QByteArray m_stateBeforeDrag;
    QPointF m_startBeforeDrag;
    QPointF m_endBeforeDrag;

    // Local coordinates
    QPointF m_start{0, 32};
    QPointF m_end{96, 32};

    QString m_color = QStringLiteral("Default");
    Heads m_heads = Heads::End;
    bool m_dashed = false;
};
