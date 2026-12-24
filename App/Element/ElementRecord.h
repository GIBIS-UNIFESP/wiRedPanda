// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementRecord: one element's stream, read and checked before the element changes.
 */

#pragma once

#include <algorithm>

#include <QList>
#include <QMap>
#include <QString>
#include <QVariant>

/**
 * \struct ElementRecord
 * \brief The values one element's keyed-QMap stream (4.1 on) holds, read out of it before any of them is applied.
 *
 * \details Element::readRecord() fills one from a stream and checks it; Element::applyRecord() sets the
 * element from it and cannot fail. A restore that reads every element's record before it applies any changes nothing
 * when the stream stops or holds a value no element can take.
 */
struct ElementRecord
{
    /// The element's own metadata map: position, rotation, label, trigger, orientation and the saved id.
    QMap<QString, QVariant> map;
    QList<QMap<QString, QVariant>> inputs;      ///< The input ports, in the order the stream holds them.
    QList<QMap<QString, QVariant>> outputs;     ///< The output ports, in the order the stream holds them.
    QList<QMap<QString, QVariant>> appearances; ///< The appearance list, an entry or an empty map per position.
    /// The slot each entry of appearances applies to, by position in that list; -1 for an entry the type has no slot for.
    QList<int> appearanceSlots;
    QMap<QString, QVariant> parameters;         ///< The type's keyed parameters, by key; none for a type without.
    int inputCount = 0;                         ///< The input ports the element has once the record is applied.
    int outputCount = 0;                        ///< The output ports the element has once the record is applied.
};

/**
 * \brief The port count an element holds once a stream's list of \a count ports is loaded into it.
 * \details The load adds ports until the list is covered, then trims the surplus down to the list's count, but only when
 * that is not below the type's minimum: a shorter list leaves the ports the element already has. \a existing is the
 * element's port count before the load.
 */
inline int loadedPortCount(const int existing, const qsizetype count, const int minimum)
{
    return (count >= minimum) ? static_cast<int>(count) : std::max(existing, static_cast<int>(count));
}
