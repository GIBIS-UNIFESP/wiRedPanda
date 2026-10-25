// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementOrientation.h"

#include <cmath>

#include "App/Element/GraphicElement.h"
#include "App/Wiring/Port.h"

void ElementOrientation::setRotation(const qreal angle)
{
    // Keep angle in [0, 360) to avoid accumulated floating-point drift across many rotations
    m_angle = std::fmod(angle, 360);
    // Rotatable elements rotate the entire QGraphicsItem (pixmap + ports move together), then
    // swap in a pixmap whose baked-in SVG labels are counter-rotated so the labels stay upright.
    // Non-rotatable elements (inputs/outputs) keep the pixmap fixed and only spin ports
    // around the element centre so connections track the correct positions.
    if (m_owner->rotatesGraphic()) {
        m_owner->QGraphicsItem::setRotation(m_angle);
        m_owner->reapplyAppearanceOrientation();
    } else {
        rotatePorts();
    }
}

void ElementOrientation::rotatePorts()
{
    for (auto *port : m_owner->allPorts()) {
        orientPort(port);
    }
}

void ElementOrientation::orientPort(Port *port)
{
    // Non-rotatable elements keep their pixmap fixed and instead transform each port about the
    // pixmap centre, so the port moves to the rotated/mirrored side while the graphic stays
    // upright. The single combined transform encodes both rotation and the flip flags, so all
    // three triggers (updatePortsProperties, setRotation, setFlippedX/Y) produce the same result.
    port->setRotation(0);
    port->setTransformOriginPoint(QPointF());

    // pixmapCenter() expressed in the port's local frame. port->pos() is the port's base
    // position — flip and rotation use the transform and never move pos — so this is stable
    // and independent of any transform already on the port (keeps the operation involutive).
    m_appliedCentre = m_owner->pixmapCenter();
    const QPointF origin = m_appliedCentre - port->pos();

    QTransform t;
    t.translate(origin.x(), origin.y());
    t.rotate(m_angle);
    t.scale(m_flippedX ? -1 : 1, m_flippedY ? -1 : 1);
    t.translate(-origin.x(), -origin.y());
    // A port in a scene sends ItemScenePositionHasChanged when its transform changes, and
    // Port::itemChange() re-routes its wires there
    port->setTransform(t);
}

void ElementOrientation::setFlippedX(const bool flipped)
{
    m_flippedX = flipped;
    applyFlipTransform();
}

void ElementOrientation::setFlippedY(const bool flipped)
{
    m_flippedY = flipped;
    applyFlipTransform();
}

void ElementOrientation::applyFlipTransform()
{
    // Non-rotatable elements (inputs/outputs) keep their pixmap fixed and mirror only their
    // ports — exactly as rotation does for them — so a flipped pushbutton/display never renders
    // its graphic reversed. rotatePorts() re-applies the combined rotation+flip orientation.
    if (!m_owner->rotatesGraphic()) {
        rotatePorts();
        return;
    }

    setFlipMatrix();

    // The item transform above mirrors the whole pixmap (and moves the ports). Swap in a pixmap
    // whose baked-in SVG labels are pre-counter-oriented so the glyphs read upright after the
    // rotation + flip while still moving to the opposite side. No-op for an upright, unflipped or
    // non-SVG pixmap.
    m_owner->reapplyAppearanceOrientation();
    m_owner->update();
}

void ElementOrientation::setFlipMatrix()
{
    m_appliedCentre = m_owner->pixmapCenter();
    if (!m_flippedX && !m_flippedY) {
        m_owner->setTransform(QTransform());
    } else {
        const auto center = m_appliedCentre;
        QTransform t;
        t.translate(center.x(), center.y());
        t.scale(m_flippedX ? -1 : 1, m_flippedY ? -1 : 1);
        t.translate(-center.x(), -center.y());
        m_owner->setTransform(t);
    }
}

bool ElementOrientation::recentre()
{
    // The appearance calls this after every pixmap change, which already re-derived its oriented variant, so only
    // the geometry about the centre is re-applied here, and only when the centre moved: an element's centre can
    // follow its ports (an IC, a Mux), which move before its pixmap is regenerated.
    if (m_owner->pixmapCenter() == m_appliedCentre) {
        return false;
    }
    if (m_owner->rotatesGraphic()) {
        setFlipMatrix();
    } else {
        rotatePorts();
    }
    return true;
}
