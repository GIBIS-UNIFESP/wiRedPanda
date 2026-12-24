// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementAppearance.h"

#include <algorithm>

#include <QFileInfo>

#include "App/Core/Common.h"
#include "App/Element/Element.h"

ElementAppearance::ElementAppearance(Element *owner)
    : m_owner(owner)
{
}

void ElementAppearance::seed(const QStringList &defaultAppearances)
{
    m_defaultAppearances = defaultAppearances;
    m_alternativeAppearances = defaultAppearances;
}

bool ElementAppearance::reload(Slot &slot, const QString &path, const QString &fallback)
{
    if (path == slot.asked) {
        return false;
    }
    slot.asked = path;
    if (path.isEmpty()) {
        return false;
    }

    // The path is ready to use: a resource, or a file where it is now. A saved file's paths were resolved as it was
    // read (ExternalFilePath::forReading()), and a file picker's are absolute. A failure is no exception: this runs in
    // Qt's event handlers and in QUndoStack, which none may pass on macOS. The slot shows its default, and having been
    // asked for this path, does not try it again.
    slot.shown = path;
    slot.picture = PictureLibrary::installed().load(path);
    if (!slot.picture) {
        qCDebug(zero) << "Picture does not load, its slot shows the default:" << path;
        if (!fallback.isEmpty()) {
            slot.shown = fallback;
            slot.picture = PictureLibrary::installed().load(fallback);
        }
    }
    return true;
}

void ElementAppearance::appearanceChanged()
{
    const QStringList &paths = m_usingDefaultAppearance ? m_defaultAppearances : m_alternativeAppearances;
    m_slots.resize(paths.size());

    bool replaced = false;
    for (qsizetype i = 0; i < paths.size(); ++i) {
        replaced |= reload(m_slots[i], paths.at(i), m_defaultAppearances.value(i));
    }
    if (!replaced) {
        return;
    }

    // The element shows a picture again, not a body drawn as vectors. That, the picture's body and the pivot it moves
    // are one change.
    const Element::ChangeBatch batch(*m_owner);
    m_hasCustomRenderPixmap = false;
    m_owner->pictureReplaced();
}

void ElementAppearance::reportFailedPicture() const
{
    for (const Slot &slot : m_slots) {
        if (slot.asked.isEmpty() || (slot.picture && (slot.shown == slot.asked))) {
            continue;
        }
        const QFileInfo info(slot.asked);
        const QString reason = !info.exists()
                                   ? tr("File does not exist")
                                   : !info.isReadable()
                                         ? tr("File is not readable")
                                         : tr("Unknown reason");
        throw PANDACEPTION("Couldn't load pixmap: %1 (%2)", slot.asked, reason);
    }
}

void ElementAppearance::setRenderPixmap(const QPixmap &pixmap)
{
    // As in appearanceChanged(): the new picture, its body and the pivot it moves are one change.
    const Element::ChangeBatch batch(*m_owner);
    m_renderPixmap = pixmap;
    m_hasCustomRenderPixmap = true;
    // The owner's body is drawn from this footprint, so rotation must pivot on its centre —
    // the picture flow gets the same guarantee from appearanceChanged().
    m_owner->pictureReplaced();
}

void ElementAppearance::setDefaultPixmapPath(const QString &pixmapPath)
{
    if (pixmapPath.isEmpty() || (m_defaultAppearances == QStringList{pixmapPath})) {
        return;
    }

    const QString previous = m_defaultAppearances.value(0);
    m_defaultAppearances = QStringList{pixmapPath};
    if (m_alternativeAppearances.value(0) == previous) {
        m_alternativeAppearances = m_defaultAppearances;
    }
    appearanceChanged();
}

void ElementAppearance::setAppearance(const bool defaultAppearance, const QString &fileName)
{
    if (defaultAppearance) {
        m_alternativeAppearances = m_defaultAppearances;
    } else {
        m_alternativeAppearances[0] = fileName;
    }

    m_usingDefaultAppearance = defaultAppearance;
    appearanceChanged();
}

void ElementAppearance::setAppearanceAt(const int index, const QString &fileName)
{
    if (index < 0 || index >= m_alternativeAppearances.size()) {
        return;
    }

    if (fileName.isEmpty()) {
        m_alternativeAppearances[index] = m_defaultAppearances.at(index);
    } else {
        m_alternativeAppearances[index] = fileName;
    }

    m_usingDefaultAppearance = (m_alternativeAppearances == m_defaultAppearances);
    appearanceChanged();
}

void ElementAppearance::setAlternativeAppearanceAt(const int index, const QString &path)
{
    // Unreachable: every call site passes a provably in-range index -- ElementInput
    // (static_cast<int>(isOn()), always 0/1 for its always-2-slot appearance list),
    // InputRotary (hardcoded 0), Led (colorIndex(), always in its own valid range), and
    // ElementSerializer's two appearance loaders (which already refuse or skip an entry
    // that names no slot *before* ever reaching this call).
    if (index < 0 || index >= m_alternativeAppearances.size()) { // LCOV_EXCL_LINE
        return; // LCOV_EXCL_LINE
    }
    m_alternativeAppearances[index] = path;
}

void ElementAppearance::recomputeUsingDefault()
{
    m_usingDefaultAppearance = std::equal(
        m_defaultAppearances.begin(), m_defaultAppearances.end(),
        m_alternativeAppearances.begin(), m_alternativeAppearances.end()
        );
}

QStringList ElementAppearance::externalFiles() const
{
    QStringList result;
    for (int i = 0; i < m_alternativeAppearances.size() && i < m_defaultAppearances.size(); ++i) {
        const QString &appearance = m_alternativeAppearances.at(i);
        if (appearance != m_defaultAppearances.at(i) && !appearance.startsWith(":/")) {
            result.append(appearance);
        }
    }
    return result;
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned QStringList, never reached after the return above.
