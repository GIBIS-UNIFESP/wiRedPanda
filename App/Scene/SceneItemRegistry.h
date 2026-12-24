// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief SceneItemRegistry: maps stable integer IDs to the scene's identifiable items.
 */

#pragma once

#include <map>
#include <optional>

#include <QHash>
#include <QSet>
#include <QVector>

class ItemWithId;

/**
 * \class SceneItemRegistry
 * \brief Owns the id↔item bookkeeping for a Scene: the id-to-item map and the
 * monotonically increasing last-assigned id.
 *
 * \details Extracted from Scene. Pure data structure with no back-reference to the
 * scene; Scene forwards its itemById/nextId/register/… API here. Keeping the
 * invariant (one id ↔ one live item) local makes the registry independently testable.
 */
class SceneItemRegistry
{
public:
    /// What a registered item is, given when it is registered, since an item being
    /// destroyed can no longer report it.
    enum class ItemKind { Element, Other };

    /// Nulls the registry back-pointer on every item still mapped, so a later cascade-delete
    /// (e.g. Qt's ~QGraphicsScene teardown of remaining items, which runs after this
    /// registry -- a Scene member -- has already been destroyed) can't call back into a
    /// dangling SceneItemRegistry via ItemWithId's destructor.
    ~SceneItemRegistry();

    /// Returns the item registered under \a id, or nullptr.
    [[nodiscard]] ItemWithId *itemById(int id) const;

    /// Returns \c true if an item is registered under \a id.
    [[nodiscard]] bool contains(int id) const;

    /// Returns the item of \a kind registered under the smallest id above \a id, or nullptr.
    [[nodiscard]] ItemWithId *nextOfKind(int id, ItemKind kind) const;

    /// Returns how many registered items are elements: the scene's element count, kept as
    /// items are registered, unregistered and destroyed.
    [[nodiscard]] qsizetype elementCount() const;

    /// Returns the registered elements in id order; nothing if one counted by elementCount() has no id on file: its id
    /// forgotten, or another registered under it.
    [[nodiscard]] std::optional<QVector<ItemWithId *>> elementsInIdOrder() const;

    /// Returns the highest id assigned so far.
    int lastId() const;

    /// Raises the last-assigned id to \a newLastId (never lowers it).
    void setLastId(int newLastId);

    /// Returns a fresh, previously unused id.
    int nextId();

    /// Pre-assigns \a newId to \a item before it is added (undo/redo restore path).
    void updateItemId(ItemWithId *item, int newId);

    /// Removes the mapping for \a id, clearing the mapped item's registry back-pointer
    /// if one is still found, unless it is an element: an element stays in elementCount(),
    /// only its id is forgotten, and its destruction still takes it out. Safe
    /// unconditionally: the RAII self-unregistration in ItemWithId's destructor guarantees
    /// this registry never holds an entry pointing at an already-destroyed item, so
    /// whatever is found here (if anything) is live.
    void forgetItemId(int id);

    /// Registers \a item under its current id; an item of \a kind Element is counted by elementCount().
    void registerItem(ItemWithId *item, ItemKind kind);

    /// Removes \a item's mapping from the registry.
    void unregisterItem(ItemWithId *item);

    /// Removes \a item's mapping if it is still the one on file, identity-checked so a
    /// reused id that a new item has since claimed is never evicted. Called from
    /// ItemWithId's own destructor -- this is the structural fix for the WIREDPANDA-HC
    /// stale-registry-entry bug family, working on ANY destruction path, not just the
    /// ones that happen to route through unregisterItem()/forgetItemId() explicitly.
    void forget(ItemWithId *item);

private:
    QHash<int, ItemWithId *> m_elementRegistry;
    /// The registered elements, by identity rather than id, so an id collision or a
    /// forgotten id cannot drop one from the count.
    QSet<ItemWithId *> m_countedElements;
    /// The registered items of each kind in id order: nextOfKind() reads them, and elementsInIdOrder() gives
    /// Scene::unsortedElements() the elements from them, so this order must match the scene's stacking.
    std::map<int, ItemWithId *> m_elementsInIdOrder;
    std::map<int, ItemWithId *> m_othersInIdOrder;
    int m_lastId = 0;

    /// Removes \a id from the id-ordered maps, if it maps to \a item there, or whatever it maps to when \a item is null.
    void forgetOrder(int id, const ItemWithId *item);
};
