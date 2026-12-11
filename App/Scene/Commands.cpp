// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/Commands.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <memory>
#include <utility>
#include <vector>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QIODevice>
#include <QKeySequence>
#include <QSet>

#include "App/Core/Common.h"
#include "App/Core/Constants.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/ICLoader.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Simulation/Simulation.h"
#include "App/Simulation/SimulationBlocker.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

namespace CommandUtils {

void storeIds(const QList<QGraphicsItem *> &items, QList<int> &ids)
{
    ids.reserve(items.size());

    for (auto *item : items) {
        if (auto *itemId = dynamic_cast<ItemWithId *>(item)) {
            ids.append(itemId->id());
        }
    }
}

void storeOtherIds(const QList<QGraphicsItem *> &connections, const QList<int> &ids, QList<int> &otherIds)
{
    // Track elements on the opposite end of connections that are NOT being deleted.
    // These elements must be re-saved/re-loaded during undo so their port state
    // (connected/disconnected) is correctly restored after the operation.
    const QSet<int> idSet(ids.cbegin(), ids.cend());
    for (auto *item : connections) {
        if (auto *conn = qgraphicsitem_cast<Connection *>(item)) {
            if (auto *port1 = conn->startPort(); port1 && port1->element() && !idSet.contains(port1->element()->id())) {
                otherIds.append(port1->element()->id());
            }

            if (auto *port2 = conn->endPort(); port2 && port2->element() && !idSet.contains(port2->element()->id())) {
                otherIds.append(port2->element()->id());
            }
        }
    }
}

const QList<QGraphicsItem *> loadList(const QList<QGraphicsItem *> &items, QList<int> &ids, QList<int> &otherIds)
{
    // Each list keeps its items' first-seen order; its set answers membership, so a command over n items costs n,
    // not n squared. The set and the element list are sized for the items up front: a large block reallocated as it
    // grows is a fresh one to fault in on every call, which on macOS costs more than the list's walk. The wires are
    // not sized, and both can still grow when a wire is reached only through its port
    QSet<QGraphicsItem *> listed;
    listed.reserve(items.size());

    // --- Collect elements in the operation ---
    QList<QGraphicsItem *> elements;
    elements.reserve(items.size());
    /* Stores selected elements */
    for (auto *item : items) {
        if (item->type() == Element::Type) {
            if (!listed.contains(item)) {
                listed.insert(item);
                elements.append(item);
            }
        }
    }

    // --- Collect all wires attached to those elements ---
    // Always include the wires connected to the affected elements, even if the
    // user only selected the element body; this keeps the topology consistent
    QList<QGraphicsItem *> connections;
    /* Stores all the wires linked to these elements */
    for (auto *item : elements) {
        if (auto *elm = qgraphicsitem_cast<Element *>(item)) {
            for (auto *port : elm->inputs()) {
                for (auto *conn : port->connections()) {
                    if (!listed.contains(conn)) {
                        listed.insert(conn);
                        connections.append(conn);
                    }
                }
            }

            for (auto *port : elm->outputs()) {
                for (auto *conn : port->connections()) {
                    if (!listed.contains(conn)) {
                        listed.insert(conn);
                        connections.append(conn);
                    }
                }
            }
        }
    }

    /* Stores the other wires selected */
    for (auto *item : items) {
        if (item->type() == Connection::Type) {
            if (!listed.contains(item)) {
                listed.insert(item);
                connections.append(item);
            }
        }
    }

    // The list returned: the elements, then their wires
    elements.append(connections);
    // Store the ids of all elements listed in items.
    storeIds(elements, ids);
    // Store all elements linked to each connection that will not be deleted.
    storeOtherIds(connections, ids, otherIds);
    return elements;
}

std::optional<QList<QGraphicsItem *>> findItems(Scene *scene, const QList<int> &ids)
{
    QList<QGraphicsItem *> items;
    items.reserve(ids.size());

    for (const int id : ids) {
        auto *item = dynamic_cast<QGraphicsItem *>(scene->itemById(id));
        if (!item) {
            return std::nullopt;
        }
        items.append(item);
    }

    return items;
}

std::optional<QList<Element *>> findElements(Scene *scene, const QList<int> &ids)
{
    QList<Element *> items;
    items.reserve(ids.size());

    for (const int id : ids) {
        auto *item = dynamic_cast<Element *>(scene->itemById(id));
        if (!item) {
            return std::nullopt;
        }
        items.append(item);
    }

    return items;
}

void abandon(QUndoCommand *command, Scene *scene, const char *what)
{
    qCWarning(zero) << "Undo command" << command->text() << "abandoned:" << what;
    if (!scene->historyDiverged()) {
        Q_ASSERT_X(false, "CommandUtils::abandon", what);
    } else {
        // Past a drop, the records below may be out of step with the scene: the step changes nothing, and its failure is
        // thrown where the user acted, as a drop's is
        scene->keepCommandFailure(std::make_exception_ptr(PANDACEPTION_WITH_CONTEXT(
            "CommandUtils", QT_TRANSLATE_NOOP("CommandUtils", "The step could not be applied: "
                                                              "an element it changes is gone."))));
    }
    command->setObsolete(true);
}

void drop(QUndoCommand *command, Scene *scene)
{
    qCWarning(zero) << "Undo command" << command->text() << "dropped: its snapshot does not read";
    command->setObsolete(true);
    scene->keepCommandFailure(std::current_exception());
}

std::vector<std::unique_ptr<Element>> copiesOf(const QList<Element *> &elements)
{
    std::vector<std::unique_ptr<Element>> copies;
    copies.reserve(static_cast<std::size_t>(elements.size()));
    for (const auto *elm : elements) {
        copies.emplace_back(ElementFactory::buildElement(elm->elementType()));
        // An IC's copy keeps the circuit the live one built when the snapshot names the same bytes: only bytes that
        // differ are built twice
        if (const auto *ic = qobject_cast<const IC *>(elm)) {
            static_cast<IC *>(copies.back().get())->adoptLoadedCircuit(*ic);
        }
    }
    return copies;
}

QList<Element *> pointers(const std::vector<std::unique_ptr<Element>> &copies)
{
    QList<Element *> elements;
    elements.reserve(static_cast<qsizetype>(copies.size()));
    for (const auto &copy : copies) {
        elements.append(copy.get());
    }
    return elements;
}

void readElements(Scene *scene, QByteArray &itemData, const QList<Element *> &targets)
{
    QDataStream stream(&itemData, QIODevice::ReadOnly);
    const QVersionNumber version = Serialization::readPandaHeader(stream);

    QHash<quint64, Port *> portMap;
    auto context = scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    context.restoresCaptured = true;

    for (auto *elm : targets) {
        elm->load(stream, context);
    }
}

void readCopies(Scene *scene, QByteArray &itemData, const QList<Element *> &elements)
{
    const auto copies = copiesOf(elements);
    readElements(scene, itemData, pointers(copies));
}

/// Restores \a elements from \a itemData, the snapshot an update took of them.
///
/// In the keyed-QMap format every element's record is read and checked before any element changes, and then the records
/// are applied, which cannot fail: a snapshot that does not read changes nothing. An IC's load builds its circuit as it
/// reads, and an older format reads field by field, so a snapshot holding an IC, or in an older format, is read into
/// copies first, as before: a read that throws does so before a live element changes.
void restoreElements(Scene *scene, QByteArray &itemData, const QList<Element *> &elements)
{
    QDataStream stream(&itemData, QIODevice::ReadOnly);
    const QVersionNumber version = Serialization::readPandaHeader(stream);

    const bool holdsIC = std::any_of(elements.cbegin(), elements.cend(),
                                     [](const Element *elm) { return elm->elementType() == ElementType::IC; });
    if (holdsIC || !VersionInfo::hasQMapFormat(version)) {
        readCopies(scene, itemData, elements);
        readElements(scene, itemData, elements);
        return;
    }

    QHash<quint64, Port *> portMap;
    auto context = scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);

    QList<ElementRecord> records;
    records.reserve(elements.size());
    for (const auto *elm : elements) {
        records.append(elm->readRecord(stream, context));
    }

    for (qsizetype index = 0; index < elements.size(); ++index) {
        elements.at(index)->applyRecord(records.at(index), context);
    }
}

Connection *findConn(Scene *scene, const int id)
{
    return dynamic_cast<Connection *>(scene->itemById(id));
}

Element *findElm(Scene *scene, const int id)
{
    return dynamic_cast<Element *>(scene->itemById(id));
}

void saveItems(QByteArray &itemData, const QList<Element *> &others, const QList<QGraphicsItem *> &items)
{
    itemData.clear();
    QDataStream stream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);

    for (auto *elm : others) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }

    Serialization::serialize(items, stream, {.purpose = SerializationPurpose::InMemorySnapshot});
}

void addItems(Scene *scene, const QList<QGraphicsItem *> &items)
{
    for (auto *item : items) {
        if (item->scene() != scene) {
            scene->addItem(item);
        }

        if (item->type() == Element::Type) {
            item->setSelected(true);
        }
    }
}

// Reads \a itemData: \a others, the elements wired to its items, in place, then its items, built afresh
static QList<QGraphicsItem *> readItems(Scene *scene, QByteArray &itemData, const QList<Element *> &others)
{
    QDataStream stream(&itemData, QIODevice::ReadOnly);
    QVersionNumber version = Serialization::readPandaHeader(stream);

    QHash<quint64, Port *> portMap;
    auto context = scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    context.restoresCaptured = true;

    for (auto *elm : others) {
        elm->load(stream, context);
    }

    /* Assuming that all connections are stored after the elements, we will deserialize the elements first.
     * We will store one additional information: The element IDs! */
    return Serialization::deserialize(stream, context);
}

// Frees items read and never added to a scene, the wires first: a wire still on a port is freed with it
static void freeRead(QList<QGraphicsItem *> &items)
{
    for (auto *&item : items) {
        if (item->type() == Connection::Type) {
            delete item;
            item = nullptr;
        }
    }
    qDeleteAll(items);
    items.clear();
}

std::optional<QList<QGraphicsItem *>> loadItems(Scene *scene, QByteArray &itemData, const QList<int> &ids, QList<int> &otherIds)
{
    if (itemData.isEmpty()) {
        return QList<QGraphicsItem *>();
    }

    const auto others = CommandUtils::findElements(scene, otherIds);
    if (!others) {
        return std::nullopt;
    }

    // Read first into copies of the elements wired to the items, the items read with them then freed: a record that
    // does not read throws, and one that holds other than ids' items is refused, before the scene changes
    {
        const auto copies = copiesOf(*others);
        auto read = readItems(scene, itemData, pointers(copies));
        const bool matches = (read.size() == ids.size());
        freeRead(read);
        if (!matches) {
            return std::nullopt;
        }
    }

    const auto items = readItems(scene, itemData, *others);

    // Re-assign the original IDs so undo/redo chains that store IDs remain valid
    for (int i = 0; i < items.size(); ++i) {
        if (auto *itemId = dynamic_cast<ItemWithId *>(items.at(i))) {
            scene->updateItemId(itemId, ids.at(i));
        }
    }

    // Added in id order, the elements before the wires, so each lands above the restored items of its kind and is
    // restacked only below an item still in the scene
    auto ordered = items;
    const auto key = [](const QGraphicsItem *item) {
        const auto *itemId = dynamic_cast<const ItemWithId *>(item);
        return std::pair(item->type() == Connection::Type, itemId ? itemId->id() : -1);
    };
    std::stable_sort(ordered.begin(), ordered.end(), [&key](const QGraphicsItem *a, const QGraphicsItem *b) {
        return key(a) < key(b);
    });
    addItems(scene, ordered);
    return items;
}

void deleteItems(Scene *scene, const QList<QGraphicsItem *> &items)
{
    /* Delete items on reverse order */
    for (auto it = items.rbegin(); it != items.rend(); ++it) {
        scene->removeItem(*it);
        delete *it;
    }
}

void drainPortConnections(Element *elm, int fromPort, int toPort,
                          bool isInput, QDataStream &stream, Scene *scene)
{
    int connCount = 0;
    for (int port = fromPort; port < toPort; ++port) {
        Port *p = isInput ? static_cast<Port *>(elm->inputPort(port)) : static_cast<Port *>(elm->outputPort(port));
        connCount += static_cast<int>(p->connections().size());
    }
    stream << connCount;

    for (int port = fromPort; port < toPort; ++port) {
        Port *p = isInput ? static_cast<Port *>(elm->inputPort(port)) : static_cast<Port *>(elm->outputPort(port));
        while (!p->connections().isEmpty()) {
            auto *conn = p->connections().constFirst();
            stream << conn->id();
            conn->save(stream);
            conn->setStartPort(nullptr);
            conn->setEndPort(nullptr);
            scene->removeItem(conn);
            delete conn;
        }
    }
}

}  // namespace CommandUtils

ElementsCommand::ElementsCommand(const QList<Element *> &elements, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
{
    m_ids.reserve(elements.size());
    for (auto *elm : elements) {
        m_ids.append(elm->id());
    }
}

std::optional<QList<Element *>> ElementsCommand::elements()
{
    auto found = CommandUtils::findElements(m_scene, m_ids);
    if (!found) {
        CommandUtils::abandon(this, m_scene, "an element it recorded is not on the scene");
    }
    return found;
}

AddItemsCommand::AddItemsCommand(const QList<QGraphicsItem *> &items, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
{
    // Simulation must be paused while items are added to avoid a partial-topology update
    SimulationBlocker blocker(m_scene->simulation());
    // Add items to scene first so they receive positive scene-local IDs before
    // loadList captures them in storeIds. Items already in scene are skipped.
    CommandUtils::addItems(m_scene, items);
    // Collect canonical list (elements + attached wires) and store their IDs.
    // The second addItems call handles any wires discovered via port traversal.
    const auto items_ = CommandUtils::loadList(items, m_ids, m_otherIds);
    CommandUtils::addItems(m_scene, items_);
    setText(tr("Add %1 elements").arg(items_.size()));
}

void AddItemsCommand::undo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    const auto items = CommandUtils::findItems(m_scene, m_ids);
    const auto others = CommandUtils::findElements(m_scene, m_otherIds);
    if (!items || !others) {
        CommandUtils::abandon(this, m_scene, "an item it added, or an element wired to one, is not on the scene");
        return;
    }
    CommandUtils::saveItems(m_itemData, *others, *items);
    CommandUtils::deleteItems(m_scene, *items);
    m_scene->setCircuitUpdateRequired();
}

void AddItemsCommand::redo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    try {
        if (!CommandUtils::loadItems(m_scene, m_itemData, m_ids, m_otherIds)) {
            CommandUtils::abandon(this, m_scene, "an element wired to its items is not on the scene, or its record holds others");
            return;
        }
    } catch (const std::exception &) {
        CommandUtils::drop(this, m_scene);
        return;
    }
    m_scene->setCircuitUpdateRequired();
}

DeleteItemsCommand::DeleteItemsCommand(const QList<QGraphicsItem *> &items, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
{
    const auto items_ = CommandUtils::loadList(items, m_ids, m_otherIds);
    setText(tr("Delete %1 elements").arg(items_.size()));
}

void DeleteItemsCommand::undo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    try {
        if (!CommandUtils::loadItems(m_scene, m_itemData, m_ids, m_otherIds)) {
            CommandUtils::abandon(this, m_scene, "an element wired to its items is not on the scene, or its record holds others");
            return;
        }
    } catch (const std::exception &) {
        CommandUtils::drop(this, m_scene);
        return;
    }
    m_scene->setCircuitUpdateRequired();
}

void DeleteItemsCommand::redo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    const auto items = CommandUtils::findItems(m_scene, m_ids);
    const auto others = CommandUtils::findElements(m_scene, m_otherIds);
    if (!items || !others) {
        CommandUtils::abandon(this, m_scene, "an item it deletes, or an element wired to one, is not on the scene");
        return;
    }
    CommandUtils::saveItems(m_itemData, *others, *items);
    CommandUtils::deleteItems(m_scene, *items);
    m_scene->setCircuitUpdateRequired();
}

RotateCommand::RotateCommand(const QList<Element *> &items, const int angle, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(items, scene, parent)
    , m_angle(angle)
{
    setText(tr("Rotate %1 degrees").arg(m_angle));
    m_positions.reserve(items.size());

    for (auto *item : items) {
        m_positions.append(item->pos());
    }
}

void RotateCommand::undo()
{
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;

    for (int i = 0; i < elements.size(); ++i) {
        auto *elm = elements.at(i);
        elm->setRotation(elm->rotation() - m_angle);
        elm->setPos(m_positions.at(i));
        elm->setSelected(true);
    }

    m_scene->setPlacementChanged();
}

void RotateCommand::redo()
{
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;
    double cx = 0;
    double cy = 0;
    int sz = 0;

    for (auto *elm : elements) {
        cx += elm->pos().x();
        cy += elm->pos().y();
        ++sz;
    }

    if (sz != 0) {
        cx /= sz;
        cy /= sz;
    }

    // --- Apply group rotation via 2D transform ---
    // Translate-rotate-translate-back maps each element position around the centroid
    QTransform transform;
    transform.translate(cx, cy);
    transform.rotate(m_angle);
    transform.translate(-cx, -cy);

    // The rotated places snap to the grid; undo() puts back the exact ones
    for (auto *elm : elements) {
        elm->setPos(Element::snapToGrid(transform.map(elm->pos())));
        elm->setRotation(elm->rotation() + m_angle);
    }

    m_scene->setPlacementChanged();
}

MoveCommand::MoveCommand(const QList<Element *> &list, const QList<QPointF> &oldPositions, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(list, scene, parent)
    , m_oldPositions(oldPositions)
{
    m_newPositions.reserve(list.size());

    for (auto *elm : list) {
        m_newPositions.append(elm->pos());
    }

    setText(tr("Move elements"));
}

void MoveCommand::undo()
{
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;

    for (int i = 0; i < elements.size(); ++i) {
        elements.at(i)->setPos(m_oldPositions.at(i));
    }

    m_scene->setPlacementChanged();
}

void MoveCommand::redo()
{
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;

    for (int i = 0; i < elements.size(); ++i) {
        elements.at(i)->setPos(m_newPositions.at(i));
    }

    m_scene->setPlacementChanged();
}

UpdateCommand::UpdateCommand(const QList<Element *> &elements, const QByteArray &oldData, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(elements, scene, parent)
    // oldData must be captured by the caller *before* applying the change, so that
    // undo() can restore the previous state; the constructor cannot capture it here
    // because the change has already been applied by the time construction runs.
    , m_oldData(oldData)
{
    QDataStream stream(&m_newData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);

    // Snapshot the current (post-change) state as the "new" data used by redo()
    for (auto *elm : elements) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }

    // Precompute once whether old→new changes wireless routing (a mode, or the label of a
    // Tx/Rx node — the label IS the channel). The live elements currently hold the NEW
    // state, so briefly round-trip through oldData to observe the OLD one. This cannot be
    // detected inside redo()/undo() around loadData(): the first redo()'s load is a no-op
    // (the caller mutated the elements before pushing), so old and new would compare equal
    // exactly when the escalation matters most. Only selections containing a
    // wireless-capable element pay for the round-trip.
    const auto newState = snapshotWirelessState(elements);
    if (!newState.isEmpty()) {
        SimulationBlocker blocker(m_scene->simulation());
        loadData(elements, m_oldData);
        m_wirelessTopologyChange = wirelessStateDiffers(snapshotWirelessState(elements), newState);
        loadData(elements, m_newData);
    }

    setText(tr("Update %1 elements").arg(elements.size()));
}

void UpdateCommand::undo()
{
    qCDebug(zero) << text();
    // elm->load() can free and replace an IC's internal graph; a simulation
    // tick firing between that free and setPropertyUpdateRequired() (via
    // Application::notify + QMessageBox nested event loop) would fault.
    SimulationBlocker blocker(m_scene->simulation());
    const auto found = elements();
    if (!found) {
        return;
    }
    try {
        loadData(*found, m_oldData);
    } catch (const std::exception &) {
        CommandUtils::drop(this, m_scene);
        return;
    }
    refreshRuntimeState();
}

void UpdateCommand::redo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    const auto found = elements();
    if (!found) {
        return;
    }
    // The first redo() runs inside push(), after the caller changed the elements (see the constructor): they already
    // hold m_newData, so nothing is read here, and a push cannot drop
    if (std::exchange(m_firstRedo, false)) {
        selectElements(*found);
    } else {
        try {
            loadData(*found, m_newData);
        } catch (const std::exception &) {
            CommandUtils::drop(this, m_scene);
            return;
        }
    }
    refreshRuntimeState();
}

QVector<UpdateCommand::WirelessState> UpdateCommand::snapshotWirelessState(const QList<Element *> &elements)
{
    QVector<WirelessState> state;
    for (auto *elm : elements) {
        if (elm && elm->offersParam(ParamId::Wireless)) {
            state.append({elm, WirelessNode::mode(*elm), elm->label()});
        }
    }
    return state;
}

bool UpdateCommand::wirelessStateDiffers(const QVector<WirelessState> &before,
                                         const QVector<WirelessState> &after)
{
    // The wireless channel graph is built only inside Simulation::initialize()
    // (buildTxMap()/connectWirelessElements() read labels and modes there and nowhere
    // else), so a change here re-routes nothing until a full rebuild. A label change on
    // a node whose mode is None on both sides is decorative and keeps the fast path.
    if (before.size() != after.size()) {
        return true; // LCOV_EXCL_LINE — offersParam(ParamId::Wireless) is purely type-based (Node always true, every other type false) and never reads instance state elm->load() could change; the same fixed elements() list can't change size between the before/after captures, so this can't currently be reached. Defensive: the set of wireless-capable elements itself changed.
    }
    for (int i = 0; i < before.size(); ++i) {
        const auto &b = before.at(i);
        const auto &a = after.at(i);
        if (b.element != a.element || b.mode != a.mode) {
            return true;
        }
        if (b.label != a.label && a.mode != WirelessMode::None) {
            return true;
        }
    }
    return false;
}

void UpdateCommand::refreshRuntimeState()
{
    // A wireless mode/label edit IS a topology change (the label is the Tx→Rx channel),
    // and the running simulation resolves channels only during initialize() — without a
    // full rebuild the old routing silently stays live.
    if (m_wirelessTopologyChange) {
        m_scene->setCircuitUpdateRequired();
        return;
    }

    // Everything else this command carries is property-only (label, color, ...) — never
    // topology — so it must not force a full Simulation::initialize(), which rebuilds the
    // whole simulation over an unrelated edit. setPropertyUpdateRequired() refreshes
    // visuals/dirty-state only.
    m_scene->setPropertyUpdateRequired();
}

void UpdateCommand::loadData(const QList<Element *> &elements, QByteArray &itemData)
{
    if (elements.isEmpty()) {
        return;
    }

    CommandUtils::restoreElements(m_scene, itemData, elements);
    selectElements(elements);
}

void UpdateCommand::selectElements(const QList<Element *> &elements)
{
    for (auto *elm : elements) {
        elm->setSelected(true);
    }
}

namespace SetPropertyCommandHelpers {

/// The id under which SetPropertyCommands of a session merge.
constexpr int mergeId = 1;

} // namespace SetPropertyCommandHelpers

bool SetPropertyCommand::appliesTo(const Element &element, const ElementProperty property)
{
    switch (property.kind) {
    case ElementProperty::Kind::Parameter: return element.offersParam(property.id);
    case ElementProperty::Kind::Label:     return true;
    case ElementProperty::Kind::Trigger:   return element.hasTrigger();
    }
    return false;
}

std::optional<ElementProperty> SetPropertyCommand::valueProperty(const Element &element)
{
    // A button's level follows the pointer, so it has no value to set
    if (element.offersParam(ParamId::Position)) {
        return ElementProperty::parameter(ParamId::Position);
    }
    if ((element.elementGroup() == ElementGroup::Input) && (element.elementType() != ElementType::InputButton)
        && element.offersParam(ParamId::On)) {
        return ElementProperty::parameter(ParamId::On);
    }
    return std::nullopt;
}

ParamValue SetPropertyCommand::read(const Element &element, const ElementProperty property)
{
    switch (property.kind) {
    case ElementProperty::Kind::Parameter: return element.parameters().value(property.id);
    case ElementProperty::Kind::Label:     return element.label();
    case ElementProperty::Kind::Trigger:   return element.trigger();
    }
    return {};
}

void SetPropertyCommand::write(Element &element, const ElementProperty property, const ParamValue &value)
{
    switch (property.kind) {
    case ElementProperty::Kind::Parameter:
        element.setParam(property.id, value);
        return;
    case ElementProperty::Kind::Label:
        if (const auto *text = std::get_if<QString>(&value)) {
            element.setLabel(*text);
        }
        return;
    case ElementProperty::Kind::Trigger:
        if (const auto *key = std::get_if<QKeySequence>(&value)) {
            element.setTrigger(*key);
        }
        return;
    }
}

SetPropertyCommand::Applied SetPropertyCommand::apply(const QList<PropertyEdit> &edits, Scene *scene, const int session)
{
    QList<Element *> reached;
    QList<ElementProperty> properties;
    QList<ParamValue> before;
    QList<ParamValue> after;
    // The channel of each node an edit gives a label or a mode, as it was before its first edit, in the edits' order
    QList<Scene::WirelessEdit> channels;
    QSet<const Element *> channelled;
    for (const PropertyEdit &edit : edits) {
        // Every caller asks only for a property the element has
        if (!appliesTo(*edit.element, edit.property)) {
            Q_ASSERT_X(false, "SetPropertyCommand::apply()", "an edit names a property its element does not have");
            continue;
        }
        // A value of another kind would set nothing, silently: each caller gives the property's own kind
        const ParamValue current = read(*edit.element, edit.property);
        if (edit.value.index() != current.index()) {
            Q_ASSERT_X(false, "SetPropertyCommand::apply()", "an edit's value is not of its property's kind");
            continue;
        }
        if (edit.element->offersParam(ParamId::Wireless)
            && ((edit.property == ElementProperty::label()) || (edit.property == ElementProperty::parameter(ParamId::Wireless)))
            && !channelled.contains(edit.element)) {
            channelled.insert(edit.element);
            channels.append({edit.element, edit.element->label(), WirelessNode::mode(*edit.element)});
        }
        reached.append(edit.element);
        properties.append(edit.property);
        before.append(current);
        write(*edit.element, edit.property, edit.value);
        after.append(read(*edit.element, edit.property));
    }

    // A Tx node's label is its channel, and a channel has one Tx: the nodes whose channel moved, as the edits left them
    QList<Scene::WirelessEdit> moved;
    for (const Scene::WirelessEdit &channel : std::as_const(channels)) {
        if ((channel.node->label() != channel.label) || (WirelessNode::mode(*channel.node) != channel.mode)) {
            moved.append({channel.node, channel.node->label(), WirelessNode::mode(*channel.node)});
        }
    }
    if (const QString duplicate = scene->duplicateTxLabel(moved); !duplicate.isEmpty()) {
        // Undone in the reverse order, so an element edited twice ends at its first value
        for (qsizetype i = reached.size() - 1; i >= 0; --i) {
            write(*reached.at(i), properties.at(i), before.at(i));
        }
        return {nullptr, duplicate};
    }

    // Every edit stays in the command, one that changed no value included, so each step of an edit session names the
    // same elements and properties and the steps merge. An edit that changed nothing pushes nothing.
    return {(before != after) ? new SetPropertyCommand(reached, properties, before, after, scene, session) : nullptr, {}};
}

SetPropertyCommand::Applied SetPropertyCommand::apply(const QList<Element *> &elements, const ElementProperty property,
                                                     const ParamValue &value, Scene *scene, const int session)
{
    QList<PropertyEdit> edits;
    for (auto *element : elements) {
        if (appliesTo(*element, property)) {
            edits.append({element, property, value});
        }
    }
    return apply(edits, scene, session);
}

SetPropertyCommand::SetPropertyCommand(const QList<Element *> &elements, const QList<ElementProperty> &properties,
                                       const QList<ParamValue> &before, const QList<ParamValue> &after, Scene *scene,
                                       const int session)
    : ElementsCommand(elements, scene)
    , m_properties(properties)
    , m_before(before)
    , m_after(after)
    , m_session(session)
{
    // A node's mode is its wireless channel's direction and its label the channel's name; a label change of a node
    // with no mode moves no channel.
    for (qsizetype i = 0; i < elements.size(); ++i) {
        const ElementProperty property = properties.at(i);
        const Element *element = elements.at(i);
        m_wirelessTopologyChange = m_wirelessTopologyChange
            || (property == ElementProperty::parameter(ParamId::Wireless))
            || ((property == ElementProperty::label()) && element->offersParam(ParamId::Wireless)
                && (WirelessNode::mode(*element) != WirelessMode::None));
    }

    QList<int> distinct = m_ids;
    std::sort(distinct.begin(), distinct.end());
    distinct.erase(std::unique(distinct.begin(), distinct.end()), distinct.end());
    setText(QCoreApplication::translate("UpdateCommand", "Update %1 elements").arg(distinct.size()));
}

void SetPropertyCommand::redo()
{
    qCDebug(zero) << text();
    write(true);
}

void SetPropertyCommand::undo()
{
    qCDebug(zero) << text();
    write(false);
}

void SetPropertyCommand::write(const bool after)
{
    SimulationBlocker blocker(m_scene->simulation());
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;
    if (!std::exchange(m_firstRedo, false)) {
        const QList<ParamValue> &values = after ? m_after : m_before;
        // Undone in the reverse order, so an element edited twice ends at its first value before
        if (after) {
            for (qsizetype i = 0; i < elements.size(); ++i) {
                write(*elements.at(i), m_properties.at(i), values.at(i));
            }
        } else {
            for (qsizetype i = elements.size() - 1; i >= 0; --i) {
                write(*elements.at(i), m_properties.at(i), values.at(i));
            }
        }
    }
    for (auto *element : elements) {
        element->setSelected(true);
    }

    // A wireless channel lives in the simulation's topology, which only a rebuild reads; any other property is no
    // change of the topology, and needs no rebuild of the whole simulation.
    if (m_wirelessTopologyChange) {
        m_scene->setCircuitUpdateRequired();
    } else {
        m_scene->setPropertyUpdateRequired();
    }
}

int SetPropertyCommand::id() const
{
    return (m_session < 0) ? -1 : SetPropertyCommandHelpers::mergeId;
}

bool SetPropertyCommand::mergeWith(const QUndoCommand *other)
{
    // Only a SetPropertyCommand has its merge id
    const auto *next = static_cast<const SetPropertyCommand *>(other);
    if ((next->m_session != m_session) || (next->m_properties != m_properties) || (next->m_ids != m_ids)) {
        return false;
    }

    m_after = next->m_after;
    m_wirelessTopologyChange = m_wirelessTopologyChange || next->m_wirelessTopologyChange;
    setObsolete(m_after == m_before);
    return true;
}

SplitCommand::SplitCommand(Connection *conn, QPointF mousePos, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
{
    auto *node = ElementFactory::buildElement(ElementType::Node);

    /* Align node to Grid */
    // Subtract pixmapCenter so the node's visual center lands on the mouse click,
    // then snap to the nearest grid intersection: a whole grid step, coarser than an element's half step
    m_nodePos = Element::snapToGrid(mousePos - node->pixmapCenter(), Constants::gridSize);

    /* Rotate line according to angle between p1 and p2 */
    // QLineF::angle() is counter-clockwise from the positive X axis (0–360°).
    // Dividing by 90 and rounding quantises to the nearest cardinal direction (0–3),
    // then (360 − 90*step) converts that back to a clockwise Qt rotation angle so
    // the node's arrow graphic points in the correct direction along the wire.
    const int angle = static_cast<int>(conn->angle());
    m_nodeAngle = static_cast<int>(360 - 90 * (std::round(angle / 90.0)));

    /* Assigning class attributes */
    // Both callers (SceneInteraction::mouseDoubleClick(), MCP ConnectionHandler::handleSplitConnection()) split only a
    // wire with both ports, and every port has its element from construction (ElementPorts::addPort())
    auto *startPort = conn->startPort();
    auto *endPort = conn->endPort();
    auto *startElement = startPort ? startPort->element() : nullptr;
    auto *endElement = endPort ? endPort->element() : nullptr;
    if (!startElement || !endElement) {
        delete node; // LCOV_EXCL_LINE — unreachable, as above
        setText(tr("Wire split")); // LCOV_EXCL_LINE
        CommandUtils::abandon(this, m_scene, "the wire it splits lacks a port or an element"); // LCOV_EXCL_LINE
        return; // LCOV_EXCL_LINE
    }

    m_elm1Id = startElement->id();
    m_elm2Id = endElement->id();

    m_c1Id = conn->id();

    // Reserve a stable ID for the second wire segment (conn2) by briefly registering
    // it in the scene so it receives a real scene-local ID, then removing it.
    // redo() will recreate conn2 using updateItemId() to restore this same ID.
    auto *conn2 = new Connection();
    m_scene->addItem(conn2);
    m_c2Id = conn2->id();
    m_scene->removeItem(conn2);
    delete conn2;

    // Reserve a stable ID for the node the same way.
    m_scene->addItem(node);
    m_nodeId = node->id();
    m_scene->removeItem(node);
    delete node;

    setText(tr("Wire split"));
}

void SplitCommand::redo()
{
    qCDebug(zero) << text();
    // Block the 1 ms timer while connections and the split node are
    // deleted/rewired: a tick observing the scene mid-mutation could read a
    // momentarily detached port or a not-yet-fully-wired element.
    SimulationBlocker blocker(m_scene->simulation());
    auto *conn1 = CommandUtils::findConn(m_scene, m_c1Id);
    auto *elm1 = CommandUtils::findElm(m_scene, m_elm1Id);
    auto *elm2 = CommandUtils::findElm(m_scene, m_elm2Id);

    // Checked before anything is built or changed, so an abandoned redo leaves the scene as it was
    auto *endPort = conn1 ? conn1->endPort() : nullptr;
    if (!endPort || !elm1 || !elm2) {
        CommandUtils::abandon(this, m_scene, "the wire it splits, its end port or an element it joins is not on the scene");
        return;
    }

    auto *conn2 = CommandUtils::findConn(m_scene, m_c2Id);
    auto *node = CommandUtils::findElm(m_scene, m_nodeId);

    // After undo(), conn2 and node were deleted; recreate them with the same
    // stable IDs so subsequent redo() calls find them correctly via findConn/findElm
    if (!conn2) {
        conn2 = new Connection();
        m_scene->updateItemId(conn2, m_c2Id);
    }

    if (!node) {
        node = ElementFactory::buildElement(ElementType::Node);
        m_scene->updateItemId(node, m_nodeId);
    }

    node->setPos(m_nodePos);
    node->setRotation(m_nodeAngle);

    // Wire topology after split: elm1 → conn1 → node → conn2 → elm2
    conn2->setStartPort(node->outputPort());
    conn2->setEndPort(endPort);
    conn1->setEndPort(node->inputPort());

    m_scene->addItem(node);
    m_scene->addItem(conn2);

    conn1->updatePosFromPorts();
    conn2->updatePosFromPorts();

    m_scene->setCircuitUpdateRequired();
}

void SplitCommand::undo()
{
    qCDebug(zero) << text();
    // delete conn2 / delete node below must not race with the simulation tick.
    SimulationBlocker blocker(m_scene->simulation());
    auto *conn1 = CommandUtils::findConn(m_scene, m_c1Id);
    auto *conn2 = CommandUtils::findConn(m_scene, m_c2Id);
    auto *node = CommandUtils::findElm(m_scene, m_nodeId);
    auto *elm1 = CommandUtils::findElm(m_scene, m_elm1Id);
    auto *elm2 = CommandUtils::findElm(m_scene, m_elm2Id);

    if (!conn1 || !conn2 || !elm1 || !elm2 || !node) {
        CommandUtils::abandon(this, m_scene, "a wire, the node or an element of the split is not on the scene");
        return;
    }

    // Restore the original direct wire: conn1 skips the node and connects straight to elm2
    conn1->setEndPort(conn2->endPort());

    conn1->updatePosFromPorts();

    // Remove the node and the second wire segment introduced by the split
    m_scene->removeItem(conn2);
    m_scene->removeItem(node);

    delete conn2;
    delete node;

    m_scene->setCircuitUpdateRequired();
}

MorphCommand::MorphCommand(const QList<Element *> &elements, ElementType type, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(elements, scene, parent)
    , m_newType(type)
{
    m_types.reserve(elements.size());

    for (auto *oldElm : elements) {
        // Store both the ID and the original type so undo() can rebuild the old element
        // with the correct type and then re-assign the same ID via updateItemId()
        m_types.append(oldElm->elementType());
    }

    setText(tr("Morph %1 elements to %2").arg(elements.size()).arg(ElementFactory::translatedName(type)));
}

void MorphCommand::restoreDeletedConnections(const QList<DeletedConnectionInfo> &deleted)
{
    // By this point replaceElements has already placed the restored elements in the
    // scene under their original IDs, so itemById() resolves correctly.
    for (const auto &info : deleted) {
        auto *morphedElm = dynamic_cast<Element *>(m_scene->itemById(info.morphedElementId));
        auto *otherElm   = dynamic_cast<Element *>(m_scene->itemById(info.otherElementId));
        if (!morphedElm || !otherElm) {
            continue;
        }

        auto *conn = new Connection();
        if (info.isInput) {
            conn->setStartPort(otherElm->outputPort(info.otherPortIndex));
            conn->setEndPort(morphedElm->inputPort(info.portIndex));
        } else {
            conn->setStartPort(morphedElm->outputPort(info.portIndex));
            conn->setEndPort(otherElm->inputPort(info.otherPortIndex));
        }
        // Restore the original ID so any undo command that stored this connection's
        // ID (e.g. DeleteItemsCommand) can still find it via scene->itemById().
        m_scene->updateItemId(conn, info.connectionId);
        m_scene->addItem(conn);
    }
}

void MorphCommand::undo()
{
    // replaceElements() deletes the current elements; a sim tick on
    // the torn state between delete and setCircuitUpdateRequired() faults.
    SimulationBlocker blocker(m_scene->simulation());

    const auto found = elements();
    if (!found) {
        return;
    }
    auto newElms = *found;
    decltype(newElms) oldElms;
    oldElms.reserve(m_ids.size());

    // The originals come back whole, from what redo() saved: what the new type does not share (a delay, a lock, a
    // picture, inputs it cannot have) is not lost
    QDataStream stream(&m_originals, QIODevice::ReadOnly);
    const QVersionNumber version = Serialization::readPandaHeader(stream);
    QHash<quint64, Port *> portMap;
    auto context = m_scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    context.restoresCaptured = true;

    // The rebuilt originals belong to this function until replaceElements() takes them into the scene, so a load that
    // throws frees the ones already rebuilt and leaves the scene as it was
    std::vector<std::unique_ptr<Element>> rebuilt;
    rebuilt.reserve(static_cast<std::size_t>(m_ids.size()));
    try {
        for (int i = 0; i < m_ids.size(); ++i) {
            rebuilt.emplace_back(ElementFactory::buildElement(m_types.at(i)));
            rebuilt.back()->load(stream, context);
            oldElms << rebuilt.back().get();
        }
    } catch (const std::exception &) {
        CommandUtils::drop(this, m_scene);
        return;
    }

    m_deletedConnectionsOnUndo.clear();
    replaceElements(newElms, oldElms, &m_deletedConnectionsOnUndo);
    for (auto &elm : rebuilt) {
        elm.release(); // the scene owns them now
    }

    // Restore connections that were deleted when the last redo() morphed to a smaller element.
    restoreDeletedConnections(m_deletedConnections);

    m_scene->setCircuitUpdateRequired();
}

void MorphCommand::redo()
{
    SimulationBlocker blocker(m_scene->simulation());

    const auto found = elements();
    if (!found) {
        return;
    }
    auto oldElms = *found;
    decltype(oldElms) newElms;
    newElms.reserve(m_ids.size());

    m_originals.clear();
    QDataStream stream(&m_originals, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);

    // As in undo(): owned until replaceElements() takes them into the scene
    std::vector<std::unique_ptr<Element>> rebuilt;
    rebuilt.reserve(static_cast<std::size_t>(m_ids.size()));
    for (int i = 0; i < m_ids.size(); ++i) {
        oldElms.at(i)->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
        rebuilt.emplace_back(ElementFactory::buildElement(m_newType));
        copyProperties(oldElms.at(i), rebuilt.back().get());
        newElms << rebuilt.back().get();
    }

    m_deletedConnections.clear();
    replaceElements(oldElms, newElms, &m_deletedConnections);
    for (auto &elm : rebuilt) {
        elm.release(); // the scene owns them now
    }

    // Restore connections that were deleted when the last undo() reverted to a smaller
    // original type — symmetric with undo()'s restoration above, so a connection added
    // while morphed and later dropped by undo() isn't lost permanently.
    restoreDeletedConnections(m_deletedConnectionsOnUndo);

    m_scene->setCircuitUpdateRequired();
}

void MorphCommand::copyProperties(const Element *oldElm, Element *newElm)
{
    newElm->setInputSize(oldElm->inputSize());
    newElm->setPos(oldElm->pos());

    // Not↔Node morphs need a 16px position adjustment because the two element
    // types have different pixmap sizes and their visual centers differ by that amount
    if ((oldElm->elementType() == ElementType::Not) && (newElm->elementType() == ElementType::Node)) {
        newElm->moveBy(16, 16);
    }

    if ((oldElm->elementType() == ElementType::Node) && (newElm->elementType() == ElementType::Not)) {
        newElm->moveBy(-16, -16);
    }

    // Copy over all compatible properties; each is guarded by capability checks
    // so that mismatched element types are silently skipped
    if (newElm->rotatesGraphic() && oldElm->rotatesGraphic()) {
        newElm->setRotation(oldElm->rotation());
    }

    if (newElm->hasLabel() && oldElm->hasLabel()) {
        newElm->setLabel(oldElm->label());
    }

    if (newElm->offersParam(ParamId::Colour) && oldElm->offersParam(ParamId::Colour)) {
        newElm->setParam(ParamId::Colour, oldElm->param<QString>(ParamId::Colour));
    }

    if (newElm->offersParam(ParamId::Frequency) && oldElm->offersParam(ParamId::Frequency)) {
        newElm->setParam(ParamId::Frequency, oldElm->param<double>(ParamId::Frequency));
    }

    if (newElm->hasTrigger() && oldElm->hasTrigger()) {
        newElm->setTrigger(oldElm->trigger());
    }

    // Mirror state is a base property of every element (not type-specific), so it is
    // always carried over — otherwise morphing a flipped element silently un-flips it.
    newElm->setFlippedX(oldElm->isFlippedX());
    newElm->setFlippedY(oldElm->isFlippedY());

    if (newElm->offersParam(ParamId::Volume) && oldElm->offersParam(ParamId::Volume)) {
        newElm->setParam(ParamId::Volume, oldElm->param<double>(ParamId::Volume));
    }

    if (newElm->offersParam(ParamId::Delay) && oldElm->offersParam(ParamId::Delay)) {
        newElm->setParam(ParamId::Delay, oldElm->param<double>(ParamId::Delay)); // LCOV_EXCL_LINE — Clock is the only element type with a Delay, so no two distinct types can both satisfy this check.
    }
}

void MorphCommand::replaceElements(const QList<Element *> &from, const QList<Element *> &to,
                                   QList<DeletedConnectionInfo> *deleted)
{
    for (int elm = 0; elm < from.size(); ++elm) {
        auto *oldElm = from.at(elm);
        auto *newElm = to.at(elm);

        // --- Migrate existing wires to the new element's ports ---
        // The while loop drains the connection list; setEndPort/setStartPort calls
        // internally detach from oldElm and attach to newElm, so the list shrinks.
        // When the new element has fewer ports (e.g. Display14→Display7), connections
        // on the removed ports are deleted to avoid leaving dangling wires in the scene.
        transferPortConnections(oldElm, newElm, true, deleted);
        transferPortConnections(oldElm, newElm, false, deleted);

        // Reuse the old element's ID on the new element so that any external
        // references (e.g. undo commands) remain valid after the morph
        const int oldId = oldElm->id();
        m_scene->removeItem(oldElm);
        delete oldElm;

        m_scene->updateItemId(newElm, oldId);
        m_scene->addItem(newElm);
        newElm->updatePortsProperties();
    }
}

void MorphCommand::transferPortConnections(Element *oldElm, Element *newElm,
                                           bool isInput, QList<DeletedConnectionInfo> *deleted)
{
    const int portCount = isInput ? oldElm->inputSize() : oldElm->outputSize();
    for (int port = 0; port < portCount; ++port) {
        Port *oldPort = isInput ? static_cast<Port *>(oldElm->inputPort(port))
                                   : static_cast<Port *>(oldElm->outputPort(port));
        while (!oldPort->connections().isEmpty()) {
            auto *conn = oldPort->connections().constFirst();
            if (!conn) { break; }
            const bool ownsSide = isInput ? (conn->endPort() == oldElm->inputPort(port))
                                          : (conn->startPort() == oldElm->outputPort(port));
            if (!ownsSide) { break; }
            Port *newPort = isInput ? static_cast<Port *>(newElm->inputPort(port))
                                       : static_cast<Port *>(newElm->outputPort(port));
            if (newPort) {
                if (isInput) {
                    conn->setEndPort(static_cast<InputPort *>(newPort));
                } else {
                    conn->setStartPort(static_cast<OutputPort *>(newPort));
                }
                conn->setHighLight(false);
            } else {
                // Port no longer exists on the morphed element — record before deleting
                Port *otherPort = isInput ? static_cast<Port *>(conn->startPort())
                                             : static_cast<Port *>(conn->endPort());
                if (deleted && otherPort && otherPort->element()) {
                    deleted->append({conn->id(), oldElm->id(), port, isInput, otherPort->element()->id(), otherPort->index()});
                }
                conn->setStartPort(nullptr);
                conn->setEndPort(nullptr);
                m_scene->removeItem(conn);
                delete conn;
            }
        }
    }
}

FlipCommand::FlipCommand(const QList<Element *> &items, const int axis, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(items, scene, parent)
    , m_axis(axis)
{
    if (items.isEmpty()) {
        return;
    }

    setText(tr("Flip %1 elements in axis %2").arg(items.size()).arg(axis));
    m_positions.reserve(items.size());

    // Compute the bounding box of all selected elements so redo() can mirror
    // each position about the selection's own axis rather than the scene origin
    double xmin = items.constFirst()->pos().rx();
    double ymin = items.constFirst()->pos().ry();
    double xmax = xmin;
    double ymax = ymin;

    for (auto *item : items) {
        m_positions.append(item->pos());
        xmin = (std::min)(xmin, item->pos().rx());
        ymin = (std::min)(ymin, item->pos().ry());
        xmax = (std::max)(xmax, item->pos().rx());
        ymax = (std::max)(ymax, item->pos().ry());
    }

    m_minPos = QPointF(xmin, ymin);
    m_maxPos = QPointF(xmax, ymax);
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the constructor's local QList<Element *>/QPointF members' exception-unwind path, never reached after the return above (both the empty-items early return and the full non-empty body are independently exercised).

void FlipCommand::undo()
{
    qCDebug(zero) << text();
    // The mirror flags toggle back (an involution), and each element returns to its exact place: a mirrored place
    // snaps to the grid, so mirroring again would not bring an off-grid element back
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;
    for (int i = 0; i < elements.size(); ++i) {
        auto *elm = elements.at(i);
        elm->setPos(m_positions.at(i));
        (m_axis == 0) ? elm->setFlippedX(!elm->isFlippedX())
                      : elm->setFlippedY(!elm->isFlippedY());
    }

    m_scene->setPlacementChanged();
}

void FlipCommand::redo()
{
    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;
    for (int i = 0; i < elements.size(); ++i) {
        auto *elm = elements.at(i);
        auto pos = m_positions.at(i);

        // axis == 0: mirror across the vertical axis (flip horizontally)
        // axis == 1: mirror across the horizontal axis (flip vertically)
        // The formula reflects the coordinate: newX = xmin + (xmax - oldX)
        (m_axis == 0) ? pos.setX(m_minPos.rx() + (m_maxPos.rx() - pos.rx()))
                      : pos.setY(m_minPos.ry() + (m_maxPos.ry() - pos.ry()));

        elm->setPos(Element::snapToGrid(pos));

        // Toggle the element's mirror flag for the appropriate axis. Rotatable elements get a
        // true single-axis reflection of the whole item (scale(-1) about the pixmap centre);
        // non-rotatable input/output elements mirror only their ports, keeping the graphic
        // upright. Toggling is an involution, so undo() toggles it back.
        (m_axis == 0) ? elm->setFlippedX(!elm->isFlippedX())
                      : elm->setFlippedY(!elm->isFlippedY());
    }

    m_scene->setPlacementChanged();
}

ChangePortSizeCommand::ChangePortSizeCommand(const QList<Element *> &elements, const int newPortSize, Scene *scene, const bool isInput, QUndoCommand *parent)
    : ElementsCommand(elements, scene, parent)
    , m_newPortSize(newPortSize)
    , m_isInput(isInput)
{
    setText(isInput ? tr("Change input size to %1").arg(newPortSize)
                    : tr("Change output size to %1").arg(newPortSize));
}

void ChangePortSizeCommand::redo()
{
    // drainPortConnections() deletes Connections for removed ports; a
    // simulation tick between that delete and setCircuitUpdateRequired()
    // could still read a freed port/connection via a live element's
    // now-stale port list before the topology is rebuilt.
    SimulationBlocker blocker(m_scene->simulation());

    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;

    QList<Element *> serializationOrder;
    serializationOrder.reserve(elements.size());
    m_oldData.clear();

    QDataStream stream(&m_oldData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);

    for (auto *elm : elements) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
        serializationOrder.append(elm);

        const int oldSize = m_isInput ? elm->inputSize() : elm->outputSize();

        for (int port = m_newPortSize; port < oldSize; ++port) {
            Port *nport = m_isInput ? static_cast<Port *>(elm->inputPort(port)) : elm->outputPort(port);
            for (auto *conn : nport->connections()) {
                Port *otherPort = m_isInput ? static_cast<Port *>(conn->startPort()) : conn->endPort();
                otherPort->element()->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
                serializationOrder.append(otherPort->element());
            }
        }
    }

    for (auto *elm : elements) {
        CommandUtils::drainPortConnections(elm, m_newPortSize, m_isInput ? elm->inputSize() : elm->outputSize(), m_isInput, stream, m_scene);
        if (m_isInput) {
            elm->setInputSize(m_newPortSize);
        } else {
            elm->setOutputSize(m_newPortSize);
            elm->setSelected(true);
        }
    }

    m_order.clear();

    for (auto *elm : serializationOrder) {
        m_order.append(elm->id());
    }

    m_scene->setCircuitUpdateRequired();
}

void ChangePortSizeCommand::undo()
{
    SimulationBlocker blocker(m_scene->simulation());

    const auto found = this->elements();
    if (!found) {
        return;
    }
    const auto &elements = *found;
    const auto serializationOrder = CommandUtils::findElements(m_scene, m_order);
    if (!serializationOrder) {
        CommandUtils::abandon(this, m_scene, "an element whose wires it removed is not on the scene");
        return;
    }

    try {
        // Copies first, the wires read onto them freed before them: a snapshot that does not read throws before a
        // live element changes
        const auto copies = CommandUtils::copiesOf(*serializationOrder);
        readSaved(CommandUtils::pointers(copies), elements.size());
    } catch (const std::exception &) {
        CommandUtils::drop(this, m_scene);
        return;
    }

    for (auto &[connId, conn] : readSaved(*serializationOrder, elements.size())) {
        m_scene->updateItemId(conn.get(), connId);
        m_scene->addItem(conn.release());
    }
    for (auto *elm : elements) {
        elm->setSelected(true);
    }

    m_scene->setCircuitUpdateRequired();
}

std::vector<std::pair<int, std::unique_ptr<Connection>>> ChangePortSizeCommand::readSaved(
    const QList<Element *> &saved, const qsizetype resized)
{
    QDataStream stream(&m_oldData, QIODevice::ReadOnly);
    QVersionNumber version = Serialization::readPandaHeader(stream);

    QHash<quint64, Port *> portMap;
    auto context = m_scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    context.restoresCaptured = true;

    for (auto *elm : saved) {
        elm->load(stream, context);
    }

    // Each resized element's removed wires, with their ids
    std::vector<std::pair<int, std::unique_ptr<Connection>>> wires;
    for (qsizetype e = 0; e < resized; ++e) {
        int connCount; stream >> connCount;
        for (int i = 0; i < connCount; ++i) {
            int connId; stream >> connId;
            wires.emplace_back(connId, std::make_unique<Connection>());
            wires.back().second->load(stream, context);
        }
    }
    return wires;
}

ToggleTruthTableOutputCommand::ToggleTruthTableOutputCommand(Element *element, int pos, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_pos(pos)
{
    m_id = element->id();
    m_scene = scene;
    setText(tr("Toggle TruthTable Output at position: %1").arg(m_pos));
}

void ToggleTruthTableOutputCommand::redo()
{
    qCDebug(zero) << text();

    auto *truthtable = CommandUtils::findElm(m_scene, m_id);
    if (!truthtable || (truthtable->elementType() != ElementType::TruthTable)) {
        CommandUtils::abandon(this, m_scene, "the truth table it toggles is not on the scene");
        return;
    }

    // The key holds a fixed number of bits, derived from the element's port limits in
    // TruthTable.cpp; a bit set outside it is an out-of-bounds write. Both callers (the editor and the MCP server)
    // bound the position first, and undo() == redo(), so the bound is checked here regardless of caller.
    QBitArray table = truthtable->param<QBitArray>(ParamId::Table);
    if (m_pos < 0 || m_pos >= table.size()) {
        CommandUtils::abandon(this, m_scene, "the position it toggles is outside the truth table's key");
        return;
    }

    table.toggleBit(m_pos);
    truthtable->setParam(ParamId::Table, table);

    m_scene->setCircuitUpdateRequired();
    emit m_scene->truthTableElementChanged(truthtable);
}

void ToggleTruthTableOutputCommand::undo()
{
    // A toggle is self-inverse: undo == redo
    redo();
}

// --- UpdateBlobCommand ---

QList<UpdateBlobCommand::ConnectionInfo> UpdateBlobCommand::captureConnections(const QList<Element *> &targets)
{
    QList<ConnectionInfo> connections;
    for (auto *target : targets) {
        for (int i = 0; i < target->inputSize(); ++i) {
            for (auto *conn : target->inputPort(i)->connections()) {
                auto *otherPort = conn->startPort();
                if (otherPort && otherPort->element()) {
                    connections.append({conn->id(), target->id(), i, true,
                                        otherPort->element()->id(), otherPort->index()});
                }
            }
        }
        for (int i = 0; i < target->outputSize(); ++i) {
            for (auto *conn : target->outputPort(i)->connections()) {
                auto *otherPort = conn->endPort();
                if (otherPort && otherPort->element()) {
                    connections.append({conn->id(), target->id(), i, false,
                                        otherPort->element()->id(), otherPort->index()});
                }
            }
        }
    }
    return connections;
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned QList<ConnectionInfo>, never reached after the return above.

// --- RegisterBlobCommand ---

RegisterBlobCommand::RegisterBlobCommand(const QString &blobName, const QByteArray &selfContainedData, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_blobName(blobName)
    , m_data(selfContainedData)
    , m_scene(scene)
{
    setText(tr("Register blob \"%1\"").arg(blobName));

    // A name already in use: the blob there is what the undo gives back
    m_replacesBlob = m_scene->icRegistry()->hasBlob(m_blobName);
    if (m_replacesBlob) {
        m_replacedBlob = m_scene->icRegistry()->blob(m_blobName);
    }
}

void RegisterBlobCommand::redo()
{
    // The bytes were made self-contained before the command was built, so storing them reads nothing and cannot throw
    m_scene->icRegistry()->setBlob(m_blobName, m_data);
}

void RegisterBlobCommand::undo()
{
    if (m_replacesBlob) {
        m_scene->icRegistry()->setBlob(m_blobName, m_replacedBlob);
    } else {
        m_scene->icRegistry()->removeBlob(m_blobName);
    }
}

// --- RemoveBlobCommand ---

RemoveBlobCommand::RemoveBlobCommand(const QString &blobName, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_blobName(blobName)
    // Snapshot the blob bytes at construction so undo can restore them even
    // if the registry has been mutated in the meantime.
    , m_data(scene->icRegistry()->blob(blobName))
    , m_scene(scene)
{
    setText(tr("Remove blob \"%1\"").arg(blobName));
}

void RemoveBlobCommand::redo()
{
    m_scene->icRegistry()->removeBlob(m_blobName);
}

void RemoveBlobCommand::undo()
{
    m_scene->icRegistry()->setBlob(m_blobName, m_data);
}

// --- RemoveICFileCommand ---

RemoveICFileCommand::RemoveICFileCommand(const QString &filePath, const QString &pathInTrash,
                                         const QList<QGraphicsItem *> &instances, Scene *scene,
                                         std::function<void()> filesChanged, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_filePath(filePath)
    , m_pathInTrash(pathInTrash)
    , m_scene(scene)
    , m_filesChanged(std::move(filesChanged))
{
    setText(tr("Remove IC file \"%1\"").arg(QFileInfo(filePath).fileName()));
    if (!instances.isEmpty()) {
        new DeleteItemsCommand(instances, scene, this);
    }
}

void RemoveICFileCommand::redo()
{
    QUndoCommand::redo();

    // The caller moved the file before the first redo
    if (!m_firstRedo && QFileInfo::exists(m_filePath)) {
        QFile file(m_filePath);
        if (const bool moved = file.moveToTrash(); moved && !file.fileName().isEmpty()) {
            m_pathInTrash = file.fileName();
        } else {
            reportTrashFailure(file.errorString(), moved);
        }
    }
    m_firstRedo = false;

    if (m_filesChanged) {
        m_filesChanged();
    }
}

void RemoveICFileCommand::undo()
{
    // The file first, so the instances restored next load it. A file that cannot come back stays in the trash, so
    // undo can try again, and the scene keeps the report for Scene::undo() to throw
    if (!m_pathInTrash.isEmpty()) {
        if (!QFileInfo::exists(m_filePath) && QFile::rename(m_pathInTrash, m_filePath)) {
            forgetTrashRecord(m_pathInTrash);
            m_pathInTrash.clear();
        } else {
            qCWarning(zero) << "Could not take the IC file back out of the trash:" << m_pathInTrash;
            m_scene->keepCommandFailure(std::make_exception_ptr(PANDACEPTION(
                "Could not take the IC file \"%1\" back out of the trash. The restored sub-circuits load what is at its "
                "path now: another file, or their own copies when there is none.",
                QFileInfo(m_filePath).fileName())));
        }
    }

    QUndoCommand::undo();

    if (m_filesChanged) {
        m_filesChanged();
    }
}

void RemoveICFileCommand::forgetTrashRecord(const QString &pathInTrash)
{
    // freedesktop.org's trash keeps each file under files/ and a record of where it came from under info/; Windows'
    // recycle bin and macOS's trash leave their record behind, which this does not remove
    const QFileInfo inTrash(pathInTrash);
    QDir trash = inTrash.dir();
    if ((trash.dirName() != QLatin1String("files")) || !trash.cdUp()) {
        return;
    }
    QFile::remove(trash.filePath(QStringLiteral("info/%1.trashinfo").arg(inTrash.fileName())));
}

// --- RenameBlobCommand ---

RenameBlobCommand::RenameBlobCommand(const QString &oldName, const QString &newName, Scene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_oldName(oldName)
    , m_newName(newName)
    , m_scene(scene)
{
    setText(tr("Rename IC \"%1\" to \"%2\"").arg(oldName, newName));
}

void RenameBlobCommand::redo()
{
    m_scene->icRegistry()->renameBlob(m_oldName, m_newName);
}

void RenameBlobCommand::undo()
{
    m_scene->icRegistry()->renameBlob(m_newName, m_oldName);
}

// --- UpdateBlobCommand ---

UpdateBlobCommand::UpdateBlobCommand(const QList<Element *> &elements, const QByteArray &oldData,
                                     const QList<ConnectionInfo> &connections, Scene *scene, QUndoCommand *parent)
    : ElementsCommand(elements, scene, parent)
    , m_oldData(oldData)
    , m_connections(connections)
{
    QDataStream stream(&m_newData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);

    for (auto *elm : elements) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }

    if (!elements.isEmpty()) {
        m_blobName = elements.first()->blobName();
        m_newBlob = m_scene->icRegistry()->blob(m_blobName);
    }

    setText(tr("Update %1 IC blobs").arg(elements.size()));
}

void UpdateBlobCommand::redo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    const auto found = elements();
    if (!found) {
        return;
    }

    setBlob(m_newBlob);
    // The first redo() runs inside push(), after the caller loaded the targets with the new circuit: they already hold
    // it, so nothing is read here, and a push cannot drop
    if (std::exchange(m_firstRedo, false)) {
        for (auto *elm : *found) {
            elm->setSelected(true);
        }
    } else {
        try {
            loadData(*found, m_newData);
        } catch (const std::exception &) {
            // The registry back as it was, with the elements, which the read did not reach
            setBlob(m_oldBlob);
            CommandUtils::drop(this, m_scene);
            return;
        }
    }
    reconnectConnections();
    m_scene->setCircuitUpdateRequired();
}

void UpdateBlobCommand::undo()
{
    qCDebug(zero) << text();
    SimulationBlocker blocker(m_scene->simulation());
    const auto found = elements();
    if (!found) {
        return;
    }

    setBlob(m_oldBlob);
    try {
        loadData(*found, m_oldData);
    } catch (const std::exception &) {
        // The registry back as it was, with the elements, which the read did not reach
        setBlob(m_newBlob);
        CommandUtils::drop(this, m_scene);
        return;
    }
    reconnectConnections();
    m_scene->setCircuitUpdateRequired();
}

void UpdateBlobCommand::loadData(const QList<Element *> &elements, QByteArray &itemData)
{
    if (elements.isEmpty()) {
        return;
    }

    // Copies first, against the registry as it now holds the blob: a snapshot that does not read throws before a live
    // element changes
    CommandUtils::readCopies(m_scene, itemData, elements);
    CommandUtils::readElements(m_scene, itemData, elements);
    for (auto *elm : elements) {
        elm->setSelected(true);
    }
}

void UpdateBlobCommand::setBlob(const QByteArray &blob)
{
    if (m_blobName.isEmpty()) {
        return;
    }
    auto *reg = m_scene->icRegistry();
    if (blob.isEmpty()) {
        reg->removeBlob(m_blobName);
    } else {
        reg->setBlob(m_blobName, blob);
    }
}

void UpdateBlobCommand::reconnectConnections()
{
    for (const auto &ci : std::as_const(m_connections)) {
        auto *elm = dynamic_cast<Element *>(m_scene->itemById(ci.elementId));
        auto *otherElm = dynamic_cast<Element *>(m_scene->itemById(ci.otherElementId));
        if (!elm || !otherElm) {
            continue;
        }

        InputPort *inPort = nullptr;
        OutputPort *outPort = nullptr;

        if (ci.isInput) {
            inPort = (ci.portIndex >= 0 && ci.portIndex < elm->inputSize()) ? elm->inputPort(ci.portIndex) : nullptr;
            outPort = (ci.otherPortIndex >= 0 && ci.otherPortIndex < otherElm->outputSize()) ? otherElm->outputPort(ci.otherPortIndex) : nullptr;
        } else {
            outPort = (ci.portIndex >= 0 && ci.portIndex < elm->outputSize()) ? elm->outputPort(ci.portIndex) : nullptr;
            inPort = (ci.otherPortIndex >= 0 && ci.otherPortIndex < otherElm->inputSize()) ? otherElm->inputPort(ci.otherPortIndex) : nullptr;
        }

        if (!inPort || !outPort) {
            // Port shrunk: the Connection that occupied this slot was
            // cascade-deleted by Qt when the IC's port was destroyed. Its
            // registry entry is already gone -- ItemWithId self-unregisters
            // from the registry in its own destructor, on any destruction
            // path. Undo restores the IC's port count and recreates the
            // connection with the original ID below.
            continue;
        }

        bool alreadyConnected = false;
        for (auto *conn : inPort->connections()) {
            if (conn->startPort() == outPort) {
                alreadyConnected = true;
                break;
            }
        }
        if (alreadyConnected) {
            continue;
        }

        auto *conn = new Connection();
        conn->setStartPort(outPort);
        conn->setEndPort(inPort);
        m_scene->updateItemId(conn, ci.connectionId);
        m_scene->addItem(conn);
    }
}

void RemoveICFileCommand::reportTrashFailure(const QString &error, bool moved)
{
    const QString name = QFileInfo(m_filePath).fileName();
    if (moved) {
        // The system did not report where the file went, so undo has no path to take it back from
        qCWarning(zero) << "The system did not report where the IC file went:" << m_filePath;
        m_scene->keepCommandFailure(std::make_exception_ptr(PANDACEPTION(
            "The IC file \"%1\" went to the trash, but the system did not say where, so undo cannot bring it back.",
            name)));
        return;
    }
    qCWarning(zero) << "Could not move the IC file to the trash again:" << m_filePath << error;
    m_scene->keepCommandFailure(std::make_exception_ptr(PANDACEPTION(
        "Could not move the IC file \"%1\" to the trash. It stays on disk.", name)));
}
