// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief SelectionHighlighter: shows what the selected items are connected to.
 */

#pragma once

#include <QList>
#include <QObject>
#include <QSet>

class Scene;
class WirelessLink;

/**
 * \class SelectionHighlighter
 * \brief Highlights what the selected wires and elements are connected to.
 *
 * \details A selected wire highlights the ports at its ends, and a selected element highlights its
 * wires. A wireless connection counts as part of the wire: from a receiver it goes back to the
 * sender of the channel, and from a sender on to every receiver, with their wires. So a receiver
 * shows where its signal comes from, and not the other receivers of the channel. A dashed line
 * joins each sender to the receivers that are reached.
 *
 * The highlights always come from the selection and the circuit as they are, so they also follow a
 * new wire, a deleted one, or a channel with another name.
 */
class SelectionHighlighter : public QObject
{
    Q_OBJECT

public:
    explicit SelectionHighlighter(Scene *scene);

    /// Updates the highlights when control returns to the event loop: once, however often this is called.
    void schedule();

private:
    void refresh();

    Scene *m_scene;
    bool m_scheduled = false;

    // What is highlighted now. By id, since undo and redo replace the items.
    QSet<int> m_wireIds;
    QSet<int> m_elementIds; ///< Wireless nodes, and the elements with highlighted ports.

    QList<WirelessLink *> m_links; ///< The dashed lines of the highlight, in the scene.
};
