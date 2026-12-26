// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/WirelessLink.h"

#include <QPainter>

#include "App/Core/ThemeManager.h"
#include "App/Element/GraphicElements/Node.h"
#include "App/Scene/Scene.h"

namespace {

constexpr qreal kWidth = 3.0; ///< The same as a wire.

} // namespace

WirelessLink::WirelessLink(Node *sender, Node *receiver)
    : m_sender(sender)
    , m_receiver(receiver)
{
    // Just above the wires, which are at -1, and below everything else
    setZValue(-0.9);

    for (const auto *node : {sender, receiver}) {
        connect(node, &QGraphicsObject::xChanged, this, &WirelessLink::followNodes);
        connect(node, &QGraphicsObject::yChanged, this, &WirelessLink::followNodes);
        connect(node, &QGraphicsObject::visibleChanged, this, &WirelessLink::followNodes);
    }
    followNodes();
}

void WirelessLink::followNodes()
{
    prepareGeometryChange();
    m_line = {};
    if (!m_sender || !m_receiver || !m_sender->isVisible() || !m_receiver->isVisible()) {
        return;
    }

    const QLineF line(m_sender->mapToScene(m_sender->pixmapCenter()), m_receiver->mapToScene(m_receiver->pixmapCenter()));
    // From the edge of one halo to the edge of the other, if they don't touch
    if (const qreal length = line.length(); length > 2 * Node::haloRadius) {
        const qreal edge = Node::haloRadius / length;
        m_line = QLineF(line.pointAt(edge), line.pointAt(1 - edge));
    }
}

QRectF WirelessLink::boundingRect() const
{
    if (m_line.isNull()) {
        return {};
    }
    return QRectF(m_line.p1(), m_line.p2()).normalized().adjusted(-kWidth, -kWidth, kWidth, kWidth);
}

void WirelessLink::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    if (m_line.isNull()) {
        return;
    }

    // Without smooth edges while painting is too slow, like the wires
    if (const auto *scene_ = qobject_cast<Scene *>(scene()); scene_ && !scene_->wireAntialiasingEnabled()) {
        painter->setRenderHint(QPainter::Antialiasing, false);
    }

    painter->setPen(QPen(ThemeManager::attributes().m_highlight, kWidth, Qt::DashLine, Qt::RoundCap));
    painter->drawLine(m_line);
}
