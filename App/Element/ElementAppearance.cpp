// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementAppearance.h"

#include <algorithm>
#include <utility>

#include <QFileInfo>
#include <QHash>
#include <QSet>

#include "App/Core/Common.h"
#include "App/Element/Element.h"

namespace ElementAppearanceDetail {

/// A picture file that elements show, by the path they have for it.
struct ShownFile {
    std::optional<PictureId> version;  ///< What it last loaded as; none if it did not load.
    QSet<ElementAppearance *> shownBy; ///< The appearances with a slot for it.
};

/// The files shown, on the GUI thread alone. One is dropped as the last element showing it goes, there being none left
/// to tell of another version.
QHash<QString, ShownFile> &shownFiles()
{
    static QHash<QString, ShownFile> files;
    return files;
}

/// Whether \a path is that of a file, which can change under the program. A resource cannot.
bool isFile(const QString &path)
{
    return !path.isEmpty() && !path.startsWith(QLatin1String(":/"));
}

} // namespace ElementAppearanceDetail

ElementAppearance::ElementAppearance(Element *owner)
    : m_owner(owner)
{
}

ElementAppearance::~ElementAppearance()
{
    leaveFiles();
}

void ElementAppearance::enterFiles()
{
    for (const Slot &slot : std::as_const(m_slots)) {
        if (ElementAppearanceDetail::isFile(slot.asked)) {
            ElementAppearanceDetail::shownFiles()[slot.asked].shownBy.insert(this);
        }
    }
}

void ElementAppearance::leaveFiles()
{
    auto &files = ElementAppearanceDetail::shownFiles();
    for (const Slot &slot : std::as_const(m_slots)) {
        // Not there for a resource, nor for a file that an earlier slot shows too and was the last to
        const auto file = files.find(slot.asked);
        if (file == files.end()) {
            continue;
        }
        file->shownBy.remove(this);
        if (file->shownBy.isEmpty()) {
            files.erase(file);
        }
    }
}

qsizetype ElementAppearance::countShowing(const QString &path)
{
    return ElementAppearanceDetail::shownFiles().value(path).shownBy.size();
}

void ElementAppearance::seed(const QStringList &defaultAppearances)
{
    m_defaultAppearances = defaultAppearances;
    m_alternativeAppearances = defaultAppearances;
}

void ElementAppearance::Slot::show(const std::optional<PictureId> loaded, const QString &fallback)
{
    shown = asked;
    picture = loaded;
    if (!picture) {
        qCDebug(zero) << "Picture does not load, its slot shows the default:" << asked;
        if (!fallback.isEmpty()) {
            shown = fallback;
            picture = PictureLibrary::installed().load(fallback);
        }
    }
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
    slot.show(PictureLibrary::installed().load(path), fallback);
    return true;
}

void ElementAppearance::tellOthers(const QString &path, const std::optional<PictureId> version)
{
    ElementAppearanceDetail::ShownFile &file = ElementAppearanceDetail::shownFiles()[path];
    if (file.version == version) {
        return;
    }
    file.version = version;
    // A copy, which stays as it is whatever a change of an element leads to
    const QSet<ElementAppearance *> shownBy = file.shownBy;
    for (ElementAppearance *other : shownBy) {
        if (other != this) {
            other->takeVersion(path, version);
        }
    }
}

void ElementAppearance::takeVersion(const QString &path, const std::optional<PictureId> version)
{
    const Element::ChangeBatch batch(*m_owner);
    for (qsizetype i = 0; i < m_slots.size(); ++i) {
        if (m_slots.at(i).asked == path) {
            m_slots[i].show(version, m_defaultAppearances.value(i));
        }
    }
    m_owner->pictureReplaced();
}

void ElementAppearance::appearanceChanged()
{
    const QStringList &paths = m_usingDefaultAppearance ? m_defaultAppearances : m_alternativeAppearances;

    leaveFiles();
    m_slots.resize(paths.size());
    QHash<QString, std::optional<PictureId>> loaded; // The files among what is loaded now, and as what
    bool replaced = false;
    for (qsizetype i = 0; i < paths.size(); ++i) {
        Slot &slot = m_slots[i];
        if (!reload(slot, paths.at(i), m_defaultAppearances.value(i))) {
            continue;
        }
        replaced = true;
        if (ElementAppearanceDetail::isFile(slot.asked)) {
            loaded.insert(slot.asked, slot.failed() ? std::nullopt : slot.picture);
        }
    }
    enterFiles();
    if (!replaced) {
        return;
    }

    {
        // The new pictures, the body they give and the pivot it moves are one change
        const Element::ChangeBatch batch(*m_owner);
        m_owner->pictureReplaced();
    }
    for (auto file = loaded.cbegin(); file != loaded.cend(); ++file) {
        tellOthers(file.key(), file.value());
    }
}

void ElementAppearance::reportFailedPicture() const
{
    for (const Slot &slot : m_slots) {
        if (!slot.failed()) {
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
    // InputRotary (hardcoded 0), Element::applyAppearance() (the descriptor's shownSlot, an
    // LED's within its 26 slots), and ElementSerializer's two appearance loaders (which already
    // refuse or skip an entry that names no slot *before* ever reaching this call).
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
