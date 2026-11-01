// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementRecord: one element's new-format stream, read and checked before the element changes.
 */

#pragma once

#include <algorithm>

#include <QList>
#include <QMap>
#include <QString>
#include <QVariant>

/**
 * \struct ElementRecord
 * \brief The values one element's new-format stream holds, read out of it before any of them is applied.
 *
 * Element::readRecord() fills one from a stream and checks it; Element::applyRecord() sets the element
 * from it and cannot fail. A snapshot restore reads every element's record before it applies any, so a stream that
 * stops or holds a value no element can take changes nothing.
 */
struct ElementRecord
{
    /// The element's own metadata map: position, rotation, label, trigger, orientation and the saved id.
    QMap<QString, QVariant> map;
    /// The input port list, in the order the stream holds it.
    QList<QMap<QString, QVariant>> inputs;
    /// The output port list, in the order the stream holds it.
    QList<QMap<QString, QVariant>> outputs;
    /// The alternative appearance list, one entry per slot the stream names.
    QList<QMap<QString, QVariant>> appearances;
    /// The slot each entry of appearances applies to, by position in that list; -1 for an entry the type has no slot for.
    QList<int> appearanceSlots;
    /// The type's own fields, after the base ones, in the order its readTrailer() read them.
    QList<QVariant> trailer;
    /// Whether the type has keyed parameters, so applyParameters() applies them and the rules that follow.
    bool keyed = false;
    /// The keyed parameter map, as the stream holds it, which applyParameters() applies key by key.
    QMap<QString, QVariant> parameters;
    /// The number of input ports the element has once the record is applied.
    int inputCount = 0;
    /// The number of output ports the element has once the record is applied.
    int outputCount = 0;
};

/**
 * \brief The port count an element holds once a stream's list of \a count ports is loaded into it.
 *
 * The loader adds ports until the list is covered, then trims the surplus down to the list's count, but never below the
 * type's minimum: a list shorter than the minimum leaves the ports the element already has. \a existing is the
 * element's port count before the load.
 */
inline int loadedPortCount(const int existing, const qsizetype count, const int minimum)
{
    return (count >= minimum) ? static_cast<int>(count) : std::max(existing, static_cast<int>(count));
}
