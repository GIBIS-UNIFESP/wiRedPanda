// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/SelectionHighlighter.h"

#include <optional>
#include <utility>

#include <QHash>

#include "App/Element/GraphicElements/Node.h"
#include "App/Scene/Scene.h"
#include "App/Scene/WirelessLink.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

namespace {

/// The wireless nodes that share a label.
struct Channel {
    Node *sender = nullptr;
    QList<Node *> receivers;
};

/// What a signal goes through on its way over wireless channels.
struct WirelessPath {
    QSet<Connection *> wires;
    QSet<std::pair<Node *, Node *>> hops; ///< From a sender to a receiver.
};

/// Follows signals through the wireless channels of a scene.
class WirelessTracer
{
public:
    explicit WirelessTracer(const Scene *scene) : m_scene(scene) {}

    /// Adds to \a path where the signal of \a element comes from, if it is a receiver.
    void traceBack(GraphicElement *element, WirelessPath &path)
    {
        QSet<Node *> seen;
        QList<Node *> pending;
        const auto visit = [&](GraphicElement *next) {
            if (auto *node = wirelessNode(next, WirelessMode::Rx); node && !seen.contains(node)) {
                seen.insert(node);
                pending.append(node);
            }
        };

        visit(element);
        while (!pending.isEmpty()) {
            auto *receiver = pending.takeLast();
            auto *sender = channel(receiver).sender;
            if (!sender) {
                continue;
            }
            path.hops.insert({sender, receiver});
            for (auto *wire : sender->inputPort()->connections()) {
                path.wires.insert(wire);
                if (auto *port = wire->startPort()) {
                    visit(port->graphicElement());
                }
            }
        }
    }

    /// Adds to \a path where the signal of \a element goes to, if it is a sender.
    void traceOn(GraphicElement *element, WirelessPath &path)
    {
        QSet<Node *> seen;
        QList<Node *> pending;
        const auto visit = [&](GraphicElement *next) {
            if (auto *node = wirelessNode(next, WirelessMode::Tx); node && !seen.contains(node)) {
                seen.insert(node);
                pending.append(node);
            }
        };

        visit(element);
        while (!pending.isEmpty()) {
            auto *sender = pending.takeLast();
            const Channel reached = channel(sender);
            if (reached.sender != sender) {
                continue;
            }
            for (auto *receiver : reached.receivers) {
                path.hops.insert({sender, receiver});
                for (auto *wire : receiver->outputPort()->connections()) {
                    path.wires.insert(wire);
                    if (auto *port = wire->endPort()) {
                        visit(port->graphicElement());
                    }
                }
            }
        }
    }

    /// Adds to \a path both sides of \a wire.
    void trace(const Connection *wire, WirelessPath &path)
    {
        if (auto *port = wire->startPort()) {
            traceBack(port->graphicElement(), path);
        }
        if (auto *port = wire->endPort()) {
            traceOn(port->graphicElement(), path);
        }
    }

private:
    static Node *wirelessNode(GraphicElement *element, const WirelessMode mode)
    {
        return (element && (element->wirelessMode() == mode)) ? qobject_cast<Node *>(element) : nullptr;
    }

    Channel channel(const Node *node)
    {
        if (!m_channels) {
            m_channels.emplace();
            const auto elements = m_scene->unsortedElements();
            for (auto *element : elements) {
                if (element->label().isEmpty()) {
                    continue; // no name, no channel
                }
                if (auto *receiver = wirelessNode(element, WirelessMode::Rx)) {
                    (*m_channels)[receiver->label()].receivers.append(receiver);
                } else if (auto *sender = wirelessNode(element, WirelessMode::Tx)) {
                    // Of two senders with the same name, the simulation listens to the topmost one
                    auto *&current = (*m_channels)[sender->label()].sender;
                    if (!current || (std::pair(sender->y(), sender->x()) < std::pair(current->y(), current->x()))) {
                        current = sender;
                    }
                }
            }
        }
        return m_channels->value(node->label());
    }

    const Scene *m_scene;
    std::optional<QHash<QString, Channel>> m_channels; ///< Only read from the scene if a signal gets to a channel.
};

} // namespace

SelectionHighlighter::SelectionHighlighter(Scene *scene)
    : m_scene(scene)
{
}

void SelectionHighlighter::schedule()
{
    if (!std::exchange(m_scheduled, true)) {
        QMetaObject::invokeMethod(this, &SelectionHighlighter::refresh, Qt::QueuedConnection);
    }
}

void SelectionHighlighter::refresh()
{
    m_scheduled = false;

    WirelessTracer tracer(m_scene);
    WirelessPath highlighted;
    QSet<Port *> ports;

    const auto selectedItems = m_scene->selectedItems();
    for (auto *item : selectedItems) {
        if (auto *wire = qgraphicsitem_cast<Connection *>(item)) {
            WirelessPath path;
            tracer.trace(wire, path);
            highlighted.hops.unite(path.hops);
            highlighted.wires.unite(path.wires);
            path.wires.insert(wire);
            for (const auto *piece : std::as_const(path.wires)) {
                ports << piece->startPort() << piece->endPort();
            }
        } else if (auto *element = qgraphicsitem_cast<GraphicElement *>(item)) {
            tracer.traceBack(element, highlighted);
            tracer.traceOn(element, highlighted);
            const auto elementPorts = element->allPorts();
            for (auto *port : elementPorts) {
                for (auto *connection : port->connections()) {
                    highlighted.wires.insert(connection);
                    tracer.trace(connection, highlighted);
                }
            }
        }
    }
    ports.remove(nullptr); // the loose end of a wire

    QSet<Node *> nodes;
    for (const auto &[sender, receiver] : std::as_const(highlighted.hops)) {
        nodes << sender << receiver;
    }

    // Turn off what is no longer reached
    qDeleteAll(std::exchange(m_links, {}));
    for (const int id : std::exchange(m_wireIds, {})) {
        if (auto *wire = dynamic_cast<Connection *>(m_scene->itemById(id)); wire && !highlighted.wires.contains(wire)) {
            wire->setHighLight(false);
        }
    }
    for (const int id : std::exchange(m_elementIds, {})) {
        auto *element = dynamic_cast<GraphicElement *>(m_scene->itemById(id));
        if (!element) {
            continue;
        }
        const auto elementPorts = element->allPorts();
        for (auto *port : elementPorts) {
            port->setHighLight(ports.contains(port));
        }
        if (auto *node = qobject_cast<Node *>(element)) {
            node->setHighLight(nodes.contains(node));
        }
    }

    for (auto *wire : std::as_const(highlighted.wires)) {
        wire->setHighLight(true);
        m_wireIds.insert(wire->id());
    }
    for (auto *node : std::as_const(nodes)) {
        node->setHighLight(true);
        m_elementIds.insert(node->id());
    }
    for (auto *port : std::as_const(ports)) {
        port->setHighLight(true);
        if (const auto *element = port->graphicElement()) {
            m_elementIds.insert(element->id());
        }
    }
    for (const auto &[sender, receiver] : std::as_const(highlighted.hops)) {
        auto *link = new WirelessLink(sender, receiver);
        m_scene->addItem(link);
        m_links.append(link);
    }
}
