// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/ICRegistry.h"

#include <memory>

#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QThread>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/IC.h"
#include "App/IO/FileUtils.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Simulation/Simulation.h"
#include "App/Simulation/SimulationBlocker.h"
#include "App/Versions.h"

ICRegistry::ICRegistry(Scene *scene)
    : QObject(scene)
    , m_scene(scene)
{
    connect(&m_fileWatcher, &QFileSystemWatcher::fileChanged,
            this, &ICRegistry::onFileChanged, Qt::QueuedConnection);
    connect(&m_fileWatcher, &QFileSystemWatcher::directoryChanged,
            this, &ICRegistry::onDirectoryChanged, Qt::QueuedConnection);
}

const QByteArray &ICRegistry::cachedFileBytes(const QString &filePath)
{
    Q_ASSERT(QCoreApplication::instance()->thread() == QThread::currentThread());

    if (!m_fileCache.contains(filePath)) {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            m_fileCache[filePath] = file.readAll();
        } else {
            // Do NOT insert into m_fileCache on failure: QMap::operator[] would
            // default-construct and permanently cache an empty entry, silently
            // masking the failure on every subsequent lookup (including if the
            // file becomes readable later).
            qCWarning(zero) << "ICRegistry: cannot open IC file:" << filePath;
            static const QByteArray empty;
            return empty;
        }
    }
    return m_fileCache[filePath];
}

void ICRegistry::invalidate(const QString &filePath)
{
    m_fileCache.remove(filePath);
}

void ICRegistry::watchFile(const QString &filePath)
{
    // The bytes the instances were built from are cached here, so that a report whose bytes match them can be told apart
    // from a change. An instance built before it reached a scene was read from disk, not from this cache.
    cachedFileBytes(filePath);
    if (!m_fileWatcher.files().contains(filePath)) {
        m_fileWatcher.addPath(filePath);
    }
}

QList<GraphicElement *> ICRegistry::findICsByFile(const QString &fileName) const
{
    const QFileInfo target(fileName);
    QList<GraphicElement *> result;
    for (auto *elm : m_scene->elements()) {
        if (elm->elementType() == ElementType::IC) {
            auto *ic = static_cast<IC *>(elm);
            if (QFileInfo(ic->file()) == target) {
                result.append(elm);
            }
        }
    }
    return result;
}

void ICRegistry::onFileChanged(const QString &filePath)
{
    // Guarded because this is a queued slot that deliberately rethrows below, so an escaping
    // exception crosses Qt's signal-slot dispatch -- where the upstream catch in
    // Application::notify cannot be relied on. On macOS it is structurally unreachable (Qt's
    // Exception Safety documentation, and QTBUG-15197): the unwinder reaches std::terminate
    // mid-stack before any upstream frame runs. Debian's own buildd reproduces the same abort
    // natively on armhf, hppa and sparc64 with Qt 6.10.2 (issue #525) -- no emulation
    // involved -- while amd64 catches the same throw and carries on. Only the behaviour is
    // established off amd64, not the mechanism. Deleting a watched IC file therefore
    // terminated the application on those platforms instead of reporting the load error.
    Application::guardedSlot(this, [this, &filePath] {
        qCDebug(zero) << "IC file changed:" << filePath;

        // A report whose bytes are the ones the cache holds changes nothing: a touch, a second report of one save, or an
        // editor's save of the same circuit. The watch is kept, and no reload or undo step follows.
        const auto cached = m_fileCache.constFind(filePath);
        if (QFile file(filePath); (cached != m_fileCache.constEnd()) && file.open(QIODevice::ReadOnly)
                                  && (file.readAll() == cached.value())) {
            watchFile(filePath);
            return;
        }

        if (QFileInfo::exists(filePath)) {
            // Invalidate the cached definition so it's rebuilt on next access
            invalidate(filePath);

            // Re-add the watch (some OS remove it after a file change event)
            if (!m_fileWatcher.files().contains(filePath)) {
                m_fileWatcher.addPath(filePath);
            }
        } else {
            // A deleted file takes its watch with it, so its directory is watched for the file's return. The cached
            // bytes stay: the instances still show them, and a file back with the same bytes changes nothing.
            m_absentFiles.insert(filePath);
            const QString directory = QFileInfo(filePath).absolutePath();
            if (!m_fileWatcher.directories().contains(directory)) {
                m_fileWatcher.addPath(directory);
            }
        }

        // Reload all IC instances referencing this file
        const auto targets = findICsByFile(filePath);
        if (targets.isEmpty()) {
            emit definitionChanged(filePath);
            return;
        }

        // Capture pre-reload state so the undo command can restore both the
        // ICs' element data and the scene wires that touch their ports.
        // Without this the wires get cascade-deleted by setInputSize/setOutputSize
        // inside loadFile and Cluster D throws on the next undo lookup.
        const auto connections = UpdateBlobCommand::captureConnections(targets);
        const QByteArray oldData = captureSnapshot(targets);

        try {
            reloadTargetsAtomically(targets, oldData, [&](IC *ic) { ic->loadFile(filePath); });
        } catch (...) {
            m_scene->setCircuitUpdateRequired();
            emit definitionChanged(filePath);
            throw;
        }
        m_scene->setCircuitUpdateRequired();

        auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene);
        m_scene->undoStack()->push(cmd);

        emit definitionChanged(filePath);
    });
}

void ICRegistry::onDirectoryChanged(const QString &directory)
{
    bool stillAbsent = false;
    const auto absentFiles = m_absentFiles;
    for (const auto &path : absentFiles) {
        if (QFileInfo(path).absolutePath() != directory) {
            continue;
        }
        if (QFileInfo::exists(path)) {
            // Reloaded in a queued call of its own, guarded like any file change
            m_absentFiles.remove(path);
            QMetaObject::invokeMethod(this, [this, path] { onFileChanged(path); }, Qt::QueuedConnection);
        } else {
            stillAbsent = true;
        }
    }

    if (!stillAbsent) {
        m_fileWatcher.removePath(directory);
    }
}

// --- Embedded IC blob storage ---

bool ICRegistry::hasBlob(const QString &name) const
{
    return m_blobs.contains(name);
}

QByteArray ICRegistry::blob(const QString &name) const
{
    return m_blobs.value(name);
}

void ICRegistry::setBlob(const QString &name, const QByteArray &data)
{
    m_blobs[name] = data;
}

void ICRegistry::registerBlob(const QString &name, const QByteArray &data)
{
    m_blobs[name] = selfContainedBlob(name, data);
}

QByteArray ICRegistry::selfContainedBlob(const QString &name, const QByteArray &data)
{
    return selfContainedBlob(name, data, m_scene->contextDir());
}

QByteArray ICRegistry::selfContainedBlob(const QString &name, const QByteArray &data, const QString &contextDir)
{
    DependencyWalk walk{.contextDir = contextDir, .openFiles = {}, .files = {}};
    return makeBlobSelfContained(name, data, walk);
}

void ICRegistry::removeBlob(const QString &name)
{
    m_blobs.remove(name);
}

void ICRegistry::renameBlob(const QString &oldName, const QString &newName)
{
    // Defense in depth: the primary guard is at the caller (ElementEditor rejects a colliding
    // rename before ever constructing a command), but no-op here too rather than silently
    // overwriting an unrelated blob's bytes, so any future/other caller can't corrupt one IC's
    // data by renaming a different one onto it.
    if (!m_blobs.contains(oldName) || oldName == newName || m_blobs.contains(newName)) {
        return;
    }

    m_blobs[newName] = m_blobs.take(oldName);

    // Update all IC instances on the scene referencing the old name
    for (auto *elm : m_scene->elements()) {
        if (elm->isEmbedded() && elm->blobName() == oldName) {
            auto *ic = static_cast<IC *>(elm);
            ic->setBlobName(newName);
        }
    }

    // Update embedded IC references inside other blobs' metadata so that parent
    // blobs that contain the renamed blob as a nested dependency stay consistent.
    for (auto it = m_blobs.begin(); it != m_blobs.end(); ++it) {
        renameBlobReference(it.value(), oldName, newName);
    }

    emit blobRenamed(oldName, newName);
}

void ICRegistry::clearBlobs()
{
    m_blobs.clear();
}

QList<GraphicElement *> ICRegistry::findICsByBlobName(const QString &blobName) const
{
    QList<GraphicElement *> result;
    for (auto *elm : m_scene->elements()) {
        if (elm->isEmbedded() && elm->blobName() == blobName) {
            result.append(elm);
        }
    }
    return result;
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned QList<GraphicElement *>, never reached after the return above.

bool ICRegistry::initEmbeddedIC(IC *ic, const QString &blobName)
{
    if (!hasBlob(blobName)) {
        return false;
    }
    ic->setBlobName(blobName);
    ic->loadFromBlob(blob(blobName), m_scene->contextDir());
    if (ic->label().isEmpty()) {
        ic->setLabel(blobName.toUpper());
    }
    return true;
}

QString ICRegistry::uniqueBlobName(const QString &baseName) const
{
    if (!hasBlob(baseName)) {
        return baseName;
    }
    for (int i = 2; ; ++i) {
        const QString candidate = baseName + "_" + QString::number(i);
        if (!hasBlob(candidate)) {
            return candidate;
        }
    }
}

IC *ICRegistry::createEmbeddedIC(const QString &blobName, const QByteArray &fileBytes, const QString &contextDir)
{
    // What can throw runs before the macro opens: the blob made self-contained, and the IC loaded from it. A throw
    // inside the macro would leave it open, every later command a step of it. The dependencies are resolved against
    // contextDir, where the instance loads them, and the instance and the registry then hold the same bytes.
    const QByteArray contained = selfContainedBlob(blobName, fileBytes, contextDir);
    auto ic = std::make_unique<IC>();
    ic->loadFromBlob(contained, contextDir);
    ic->setBlobName(blobName);

    m_scene->undoStack()->beginMacro(QCoreApplication::tr("Add embedded IC"));
    m_scene->receiveCommand(new RegisterBlobCommand(blobName, contained, m_scene));
    auto *added = ic.release();
    m_scene->receiveCommand(new AddItemsCommand({added}, m_scene));
    m_scene->undoStack()->endMacro();

    return added;
}

int ICRegistry::embedICsByFile(const QString &fileName, const QByteArray &fileBytes,
                               const QString &blobName, QUndoCommand *parent)
{
    const auto targets = findICsByFile(fileName);
    if (targets.isEmpty()) {
        return 0;
    }

    const auto connections = UpdateBlobCommand::captureConnections(targets);
    const QByteArray oldData = captureSnapshot(targets);

    // The registry takes the blob once every target has loaded it: a load that fails leaves the registry as it was, and
    // the rollback, which restores each target from the registry's blobs, reads the ones the targets were built from.
    const QByteArray contained = selfContainedBlob(blobName, fileBytes);
    reloadTargetsAtomically(targets, oldData, [&](IC *ic) {
        // loadFromBlob() first: if it throws, the element must stay fully untouched
        // (reloadTargetsAtomically only rolls back targets whose mutate() call
        // completed) -- setting the blob name first would leave a throwing element
        // half-mutated (isEmbedded() flipped true, blobName changed) with no rollback.
        ic->loadFromBlob(contained, m_scene->contextDir());
        ic->setBlobName(blobName);
    });
    setBlob(blobName, contained);

    auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene, parent);
    // This blob is newly registered above (registerBlob() at a name these targets weren't
    // already using), not replacing prior content — leave m_oldBlob at its default-empty so
    // undo() removes it rather than restoring bytes that never existed. Explicit rather than
    // relying on the constructor default, unlike every other UpdateBlobCommand call site.
    cmd->setOldBlob(QByteArray());
    if (!parent) {
        m_scene->undoStack()->push(cmd);
    }
    return static_cast<int>(targets.size());
}

int ICRegistry::extractToFile(const QString &blobName, const QString &filePath, QUndoCommand *parent)
{
    // Write blob to disk. The save ends before the file is loaded: Windows refuses a reader of the file while the
    // QSaveFile that wrote it is alive (see FileUtils::commitWhenWritten()).
    {
        QSaveFile saveFile(filePath);
        if (!saveFile.open(QIODevice::WriteOnly)) {
            throw PANDACEPTION("Could not open file: %1", saveFile.errorString());
        }
        saveFile.write(blob(blobName));
        if (!FileUtils::commitWhenWritten(saveFile)) {
            // Covered: TestICRegistry::testExtractToFileThrowsWhenCommitFails() forces this via
            // RLIMIT_FSIZE (ScopedTinyFsizeLimit) -- Qt defers write() errors, so a failed
            // write() above only surfaces here, at the flush before the commit.
            throw PANDACEPTION("Could not save file: %1", saveFile.errorString());
        }
    }

    // The file now holds new bytes. Drop any cached copy of the old ones, or the reload below reads them.
    const QString absolutePath = QFileInfo(filePath).absoluteFilePath();
    invalidate(absolutePath);

    // Convert all embedded ICs with this blobName to file-backed
    const auto extracted = findICsByBlobName(blobName);
    if (extracted.isEmpty()) {
        return 0;
    }

    // The ICs the file already had reload with them. The reload caches the new bytes, so the file watcher's report of
    // this write matches the cache and reloads nothing.
    const auto targets = extracted + findICsByFile(filePath);

    const auto connections = UpdateBlobCommand::captureConnections(targets);
    const QByteArray oldData = captureSnapshot(targets);
    const QByteArray oldBlob = blob(blobName);

    const QString fileDir = QFileInfo(filePath).absolutePath();
    reloadTargetsAtomically(targets, oldData, [&](IC *ic) { ic->loadFile(filePath, fileDir); });
    // The extracted ICs are on the file now, so later changes to it must reach them
    watchFile(absolutePath);

    removeBlob(blobName);

    auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene, parent);
    cmd->setOldBlob(oldBlob);
    cmd->setBlobName(blobName);
    if (!parent) {
        m_scene->undoStack()->push(cmd);
    }
    return static_cast<int>(extracted.size());
}

void ICRegistry::rollbackElements(const QList<GraphicElement *> &elements, const QByteArray &snapshot,
                                   Scene *scene)
{
    QByteArray data(snapshot);
    QDataStream stream(&data, QIODevice::ReadOnly);
    const auto version = Serialization::readPandaHeader(stream);
    QHash<quint64, Port *> portMap;
    auto ctx = scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    for (auto *elm : elements) {
        elm->load(stream, ctx); // LCOV_EXCL_LINE — reloadTargetsAtomically()'s three current callers (onFileChanged/embedICsByFile/extractToFile) all apply the SAME file or blob bytes to every target in a batch, and a parse failure depends only on those bytes/contextDir, never on which target element is being mutated -- so within one batch either every target's mutate() call succeeds or the very first one throws. "elements" (the already-mutated subset needing rollback) can therefore never be non-empty in practice; kept for the case where a future caller passes heterogeneous per-target mutations.
    }
}

void ICRegistry::reloadTargetsAtomically(const QList<GraphicElement *> &targets, const QByteArray &oldData,
                                          const std::function<void(IC *)> &mutate)
{
    // Stop the simulation for the entire loop, not just each individual mutation. Between
    // freeing one IC's old internal graph and rebuilding it, the scene's sorted vectors hold
    // dangling pointers; ticking on that state would fault — and that stale state persists
    // across the whole loop, since setCircuitUpdateRequired() only runs once, after every
    // target has been reloaded, not after each one.
    QList<GraphicElement *> updated;
    SimulationBlocker blocker(m_scene->simulation());
    try {
        for (auto *elm : targets) {
            mutate(static_cast<IC *>(elm));
            updated.append(elm);
        }
    } catch (...) {
        rollbackElements(updated, oldData, m_scene);
        throw;
    }
}

QByteArray ICRegistry::makeBlobSelfContained(const QString &name, const QByteArray &data, DependencyWalk &walk, int depth)
{
    if (depth >= kMaxBlobNestingDepth) {
        throw PANDACEPTION("Embedded IC dependency chain exceeds the maximum nesting depth (%1) while resolving '%2'",
                           QString::number(kMaxBlobNestingDepth), name);
    }

    QByteArray blobData(data);
    QDataStream readStream(&blobData, QIODevice::ReadOnly);
    const auto preamble = Serialization::readPreamble(readStream);

    if (!VersionInfo::hasMetadata(preamble.version)) {
        return data;
    }

    auto metadata = preamble.metadata;
    auto embeddedICs = Serialization::deserializeBlobRegistry(metadata, preamble.version);
    bool modified = false;

    // Recurse into already-embedded blobs to ensure they are self-contained
    for (auto it = embeddedICs.begin(); it != embeddedICs.end(); ++it) {
        const QByteArray contained = makeBlobSelfContained(it.key(), it.value(), walk, depth + 1);
        if (contained != it.value()) {
            it.value() = contained;
            modified = true;
        }
    }

    // Resolve file-backed IC dependencies from disk and embed them
    if (metadata.contains("fileBackedICs")) {
        QStringList files = Serialization::fileBackedICs(metadata);
        files.removeDuplicates();

        for (const QString &fileName : std::as_const(files)) {
            const QFileInfo fi(QDir(walk.contextDir), fileName);
            const QString path = fi.absoluteFilePath();

            if (!walk.files.contains(path)) {
                if (walk.openFiles.contains(path)) {
                    qCWarning(zero) << "Circular IC reference detected:" << path << "— skipping.";
                    continue;
                }
                if (!fi.exists()) {
                    qCWarning(zero) << "makeBlobSelfContained: dependency" << fileName << "not found for blob" << name << "— skipping.";
                    continue;
                }

                QFile file(path);
                if (!file.open(QIODevice::ReadOnly)) {
                    qCWarning(zero) << "makeBlobSelfContained: cannot open dependency" << path << "for blob" << name << "— blob will be incomplete.";
                    continue;
                }
                const QByteArray fileBytes = file.readAll();
                file.close();

                // Recursively make the dep self-contained before embedding
                walk.openFiles.insert(path);
                walk.files.insert(path, makeBlobSelfContained(fi.baseName(), fileBytes, walk, depth + 1));
                walk.openFiles.remove(path);
            }

            // The file is embedded under its base name, or, when another circuit has that name, under its own whole
            // name, which is how its ICs name it: a load looks for the whole name first (IC::load()).
            const QByteArray &contained = walk.files[path];
            const QString baseName = fi.baseName();
            if (!embeddedICs.contains(baseName)) {
                embeddedICs[baseName] = contained;
            } else if (embeddedICs[baseName] != contained) {
                embeddedICs[fileName] = contained;
            }
        }

        metadata.remove("fileBackedICs");
        modified = true;
    }

    if (!modified) {
        return data;
    }

    // Re-serialize the blob with updated metadata, preserving the elements/connections
    // tail byte-for-byte. Read that tail from the already-decompressed
    // preamble.remainingPayload, not readStream's device -- readPreamble() fully
    // consumed the live device to do that decompression, so the device has
    // nothing left to offer here.
    const QByteArray elements = preamble.remainingPayload;

    Serialization::serializeBlobRegistry(embeddedICs, metadata);

    // Metadata and the elements tail must be compressed together as one payload
    // (see Serialization::writePayload()), not written as two independent raw
    // writes -- readPreamble() on the other end decompresses the whole thing in
    // one shot.
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    payloadStream.writeRawData(elements.constData(), static_cast<int>(elements.size()));

    QByteArray newBlob;
    QDataStream writeStream(&newBlob, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    Serialization::writePayload(writeStream, payload);

    return newBlob;
}

void ICRegistry::renameBlobReference(QByteArray &blobData, const QString &oldName, const QString &newName)
{
    QDataStream readStream(&blobData, QIODevice::ReadOnly);
    const auto preamble = Serialization::readPreamble(readStream);

    if (!VersionInfo::hasMetadata(preamble.version)) {
        return;
    }

    auto embeddedICs = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);
    if (!embeddedICs.contains(oldName)) {
        return;
    }

    // Rename the key in the embedded IC map
    embeddedICs[newName] = embeddedICs.take(oldName);

    // Re-serialize the blob with updated metadata, preserving the elements/connections
    // tail byte-for-byte. Read that tail from the already-decompressed
    // preamble.remainingPayload, not readStream's device -- readPreamble() fully
    // consumed the live device to do that decompression, so the device has
    // nothing left to offer here.
    const QByteArray elements = preamble.remainingPayload;
    auto metadata = preamble.metadata;
    Serialization::serializeBlobRegistry(embeddedICs, metadata);

    // Metadata and the elements tail must be compressed together as one payload
    // (see Serialization::writePayload()), not written as two independent raw
    // writes -- readPreamble() on the other end decompresses the whole thing in
    // one shot.
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    payloadStream.writeRawData(elements.constData(), static_cast<int>(elements.size()));

    QByteArray newBlob;
    QDataStream writeStream(&newBlob, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    Serialization::writePayload(writeStream, payload);

    blobData = newBlob;
}

QByteArray ICRegistry::captureSnapshot(const QList<GraphicElement *> &targets)
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    for (auto *elm : targets) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }
    return data;
}
