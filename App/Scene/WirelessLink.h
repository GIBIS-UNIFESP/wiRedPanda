// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief WirelessLink: a dashed line from a wireless sender to one of its receivers.
 */

#pragma once

#include <QGraphicsObject>
#include <QLineF>
#include <QPainterPath>
#include <QPointer>

class Node;

/**
 * \class WirelessLink
 * \brief Shows where a highlighted wireless connection goes, as a dashed line between two nodes.
 *
 * \details The line follows its nodes when they move, and is only there while both can be seen. It
 * lies between the wires and the elements, and the mouse goes through it. SelectionHighlighter adds
 * and removes the links.
 */
class WirelessLink : public QGraphicsObject
{
    Q_OBJECT

public:
    WirelessLink(Node *sender, Node *receiver);

    /// Returns the line that is drawn, from the sender to the receiver. Null if there is none.
    QLineF line() const { return m_line; }

    /// \reimp
    QRectF boundingRect() const override;
    /// \reimp Empty, so that a click reaches what is below.
    QPainterPath shape() const override { return {}; }
    /// \reimp
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    void followNodes();

    // An edit can delete a node before the highlight is updated
    QPointer<Node> m_sender;
    QPointer<Node> m_receiver;
    QLineF m_line;
};
