// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Counts the elements a loaded circuit holds, for the harnesses that load their input several times.
 *
 * A load costs time linear in the elements it loads, not in the file's bytes: a few kilobytes name thousands of
 * elements through nested ICs. A harness that loads its input several times in a unit bounds loadedElementCount(), to
 * stay well inside the 30 s timeout of a round and to spend the round on mutations, not on reading its corpus.
 */

#pragma once

#include <QObject>
#include <QVector>

#include "App/Element/GraphicElement.h"
#include "App/Element/IC.h"

namespace CircuitSize {

/// The number of \a elements and of the elements every IC among them loaded, nested ICs' included
inline qsizetype loadedElementCount(const QVector<GraphicElement *> &elements)
{
    qsizetype count = elements.size();
    for (const GraphicElement *element : elements) {
        if (const auto *ic = qobject_cast<const IC *>(element)) {
            count += loadedElementCount(ic->internalElements());
        }
    }
    return count;
}

} // namespace CircuitSize
