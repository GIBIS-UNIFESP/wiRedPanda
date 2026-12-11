// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/ICRegistry.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <utility>

#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QScopeGuard>
#include <QThread>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Element/Element.h"
#include "App/Element/IC.h"
#include "App/Element/ICLoader.h"
#include "App/IO/ExternalFilePath.h"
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
    if (!QFileInfo::exists(filePath)) {
        // A file the document opened without, from its copy: its directory is watched for the file's return
        m_absentFiles.insert(filePath);
        const QString directory = QFileInfo(filePath).absolutePath();
        if (!m_fileWatcher.directories().contains(directory)) {
            m_fileWatcher.addPath(directory);
        }
        return;
    }
    if (!m_fileWatcher.files().contains(filePath)) {
        m_fileWatcher.addPath(filePath);
    }
}

void ICRegistry::watchAbsent(const QString &filePath)
{
    // A deleted file takes its watch with it, so its directory is watched for the file's return
    m_absentFiles.insert(filePath);
    const QString directory = QFileInfo(filePath).absolutePath();
    if (!m_fileWatcher.directories().contains(directory)) {
        m_fileWatcher.addPath(directory);
    }
}

const QByteArray &ICRegistry::takenFileBytes(const QString &filePath)
{
    const auto untaken = m_untaken.constFind(filePath);
    return (untaken != m_untaken.constEnd()) ? untaken.value() : cachedFileBytes(filePath);
}

void ICRegistry::takeFilesRead(const QMap<QString, QByteArray> &filesRead)
{
    for (auto it = filesRead.cbegin(); it != filesRead.cend(); ++it) {
        if (m_untaken.contains(it.key()) && (it.value() == cachedFileBytes(it.key()))) {
            m_untaken.remove(it.key());
        }
    }
}

QList<Element *> ICRegistry::findICsByFile(const QString &fileName) const
{
    const QFileInfo target(fileName);
    QList<Element *> result;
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
        // editor's save of the same text. The watch is kept, and no reload or undo step follows.
        if (QFileInfo::exists(filePath)) {
            QFile file(filePath);
            const QByteArray bytes = file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
            const auto cached = m_fileCache.constFind(filePath);
            if (cached != m_fileCache.constEnd() && cached.value() == bytes) {
                watchFile(filePath);
                return;
            }
        }

        // A deleted file takes its watch with it: the reloads below may throw on it, so its directory is watched first
        if (!QFileInfo::exists(filePath)) {
            watchAbsent(filePath);
        }

        // A file gone keeps the hash it was last read with, so a copy saved while it stays gone keeps that hash
        if (!QFileInfo::exists(filePath)) {
            const auto lastRead = m_fileCache.constFind(filePath);
            if (lastRead != m_fileCache.constEnd() && !lastRead.value().isEmpty()) {
                m_goneFileHashes.insert(QFileInfo(filePath).absoluteFilePath(), ICLoader::fileHash(lastRead.value()));
            }
        }

        // The change is real, so the cache gives up the reported file's bytes even when only the files nesting it reload:
        // it then holds what the instances read, and a later report of these bytes, or a change back, is told apart
        const auto previous = m_fileCache.constFind(filePath);
        const std::optional<QByteArray> taken = (previous != m_fileCache.constEnd())
                                                    ? std::optional<QByteArray>(previous.value()) : std::nullopt;
        invalidate(filePath);
        const auto recache = qScopeGuard([this, &filePath] {
            if (QFileInfo::exists(filePath)) {
                watchFile(filePath);
            }
        });
        bool tookIt = false;
        for (const auto &file : filesToReload(filePath)) {
            tookIt = reloadFile(file) || tookIt;
        }

        // A change no instance took leaves the bytes the document took before it, which its copy's hash keeps
        if (tookIt) {
            m_untaken.remove(filePath);
        } else if (taken && !m_untaken.contains(filePath)) {
            m_untaken.insert(filePath, *taken);
        }
    });
}

QStringList ICRegistry::filesNesting(const QString &filePath) const
{
    QStringList files;
    for (auto *elm : m_scene->elements()) {
        if (elm->elementType() != ElementType::IC) {
            continue;
        }
        const auto *ic = static_cast<IC *>(elm);
        if (!ic->file().isEmpty() && ic->file() != filePath && ic->nestedFiles().contains(filePath)
            && !files.contains(ic->file())) {
            files.append(ic->file());
        }
    }
    return files;
}

QStringList ICRegistry::filesToReload(const QString &filePath) const
{
    // The instances of the file reload, and so do the instances of the files that nest it
    QStringList files;
    const QStringList nesting = filesNesting(filePath);
    if (!findICsByFile(filePath).isEmpty() || nesting.isEmpty()) {
        files.append(filePath);
    }
    files.append(nesting);
    files.removeDuplicates();
    return files;
}

QByteArray ICRegistry::savedHashOfGoneFile(const QString &filePath) const
{
    return m_goneFileHashes.value(QFileInfo(filePath).absoluteFilePath());
}

bool ICRegistry::reloadFile(const QString &filePath)
{
    // Forget the file's cached bytes, so the next read is from disk
    invalidate(filePath);

    // A file back on disk is read again, so its hash is the one it reads now, not the one the copy was saved with
    if (QFileInfo::exists(filePath)) {
        m_goneFileHashes.remove(QFileInfo(filePath).absoluteFilePath());
    }

    // Re-add the watch (some OS remove it after a file change event)
    if (!m_fileWatcher.files().contains(filePath) && QFileInfo::exists(filePath)) {
        m_fileWatcher.addPath(filePath);
    }

    if (!QFileInfo::exists(filePath)) {
        watchAbsent(filePath);
    }

    // Reload all IC instances referencing this file
    const auto targets = findICsByFile(filePath);
    if (targets.isEmpty()) {
        emit definitionChanged(filePath);
        return false;
    }

    // Capture pre-reload state so the undo command can restore both the
    // ICs' element data and the scene wires that touch their ports.
    // Without this the wires get cascade-deleted by setInputSize/setOutputSize
    // inside loadFile and the undo's lookup of those wires throws.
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

    // The hover preview reads the nested files from disk, so each instance draws it again after the reload
    for (auto *elm : targets) {
        static_cast<IC *>(elm)->forgetPreview();
    }

    auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene);
    m_scene->receiveCommand(cmd);

    // The reload read the files the instances now nest; a change to one of those reloads them too
    for (auto *elm : targets) {
        for (const auto &nested : static_cast<IC *>(elm)->nestedFiles()) {
            watchFile(nested);
        }
    }

    // The instances took the file's change
    m_untaken.remove(filePath);
    emit definitionChanged(filePath);
    return true;
}

void ICRegistry::reloadChangedFileCopies(const QMap<QString, QByteArray> &copies, const QString &contextDir)
{
    // The changed files reload together, so a file that nests two of them reloads once
    QStringList reloads;
    for (auto it = copies.cbegin(); it != copies.cend(); ++it) {
        QByteArray savedHash;
        QByteArray savedBytes;
        if (!ICLoader::unpackFileCopy(it.value(), savedHash, savedBytes)) {
            continue;
        }
        const QString path = QFileInfo(ExternalFilePath::resolve(it.key(), contextDir)).absoluteFilePath();
        // A file that is gone keeps its copy, and a save writes the hash it was saved with back; one unchanged since
        // the save is the copy's own definition
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            m_goneFileHashes.insert(path, savedHash);
            continue;
        }
        if (ICLoader::fileHash(file.readAll()) == savedHash) {
            continue;
        }
        reloads.append(filesToReload(path));
    }
    reloads.removeDuplicates();
    for (const auto &file : std::as_const(reloads)) {
        // A changed file that no longer reads keeps its copy: reloadFile() rolls its instances back to it, and the
        // document still opens with what it saved
        try {
            reloadFile(file);
        } catch (const std::exception &e) {
            qCWarning(zero) << "open: changed IC file" << file << "kept as its document's copy, it does not read:"
                            << e.what();
        }
    }
}

void ICRegistry::onDirectoryChanged(const QString &directory)
{
    // Each returned file is reloaded in a queued call of its own, so the reload is guarded like any file change
    QStringList returned;
    for (const auto &path : std::as_const(m_absentFiles)) {
        if (QFileInfo(path).absolutePath() == directory && QFileInfo::exists(path)) {
            returned.append(path);
        }
    }
    for (const auto &path : std::as_const(returned)) {
        m_absentFiles.remove(path);
        QMetaObject::invokeMethod(this, [this, path] { onFileChanged(path); }, Qt::QueuedConnection);
    }

    const bool stillAbsent = std::any_of(m_absentFiles.cbegin(), m_absentFiles.cend(), [&directory](const QString &path) {
        return QFileInfo(path).absolutePath() == directory;
    });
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
    QSet<QString> visited;
    QMap<QString, QByteArray> workingBlobs;
    workingBlobs[name] = data;
    makeBlobSelfContained(name, visited, workingBlobs, contextDir);
    return workingBlobs[name];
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

    // Every rewrite is made into a copy first, and the registry takes the copy only once all of them are made, so a
    // throw part way through leaves the registry as it was
    QMap<QString, QByteArray> renamed = m_blobs;
    renamed[newName] = renamed.take(oldName);

    // Update embedded IC references inside other blobs' metadata so that parent
    // blobs that contain the renamed blob as a nested dependency stay consistent.
    for (auto it = renamed.begin(); it != renamed.end(); ++it) {
        try {
            renameBlobReference(it.value(), oldName, newName);
        } catch (const std::exception &e) {
            // A blob that does not read cannot name the renamed blob in a form to rewrite: it stays as it is. Refusing
            // it would throw out of a rename the user made on another IC, through the undo stack.
            qCWarning(zero) << "renameBlob: blob" << it.key() << "left as it is, it does not read:" << e.what();
        }
    }
    m_blobs = std::move(renamed);

    // Update all IC instances on the scene referencing the old name
    for (auto *elm : m_scene->elements()) {
        if (elm->isEmbedded() && elm->blobName() == oldName) {
            auto *ic = static_cast<IC *>(elm);
            ic->setBlobName(newName);
        }
    }

    emit blobRenamed(oldName, newName);
}

void ICRegistry::clearBlobs()
{
    m_blobs.clear();
}

QList<Element *> ICRegistry::findICsByBlobName(const QString &blobName) const
{
    QList<Element *> result;
    for (auto *elm : m_scene->elements()) {
        if (elm->isEmbedded() && elm->blobName() == blobName) {
            result.append(elm);
        }
    }
    return result;
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned QList<Element *>, never reached after the return above.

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

    registerBlob(blobName, fileBytes);

    try {
        reloadTargetsAtomically(targets, oldData, [&](IC *ic) {
            // loadFromBlob() first: if it throws, the element must stay fully untouched
            // (reloadTargetsAtomically only rolls back targets whose mutate() call
            // completed) -- setting the blob name first would leave a throwing element
            // half-mutated (isEmbedded() flipped true, blobName changed) with no rollback.
            ic->loadFromBlob(m_blobs[blobName], m_scene->contextDir());
            ic->setBlobName(blobName);
        });
    } catch (...) {
        removeBlob(blobName);
        throw;
    }

    auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene, parent);
    // This blob is newly registered above (registerBlob() at a name these targets weren't
    // already using), not replacing prior content — leave m_oldBlob at its default-empty so
    // undo() removes it rather than restoring bytes that never existed. Explicit rather than
    // relying on the constructor default, unlike every other UpdateBlobCommand call site.
    cmd->setOldBlob(QByteArray());
    if (!parent) {
        m_scene->receiveCommand(cmd);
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
    invalidate(filePath);

    // Convert all embedded ICs with this blobName to file-backed
    const auto targets = findICsByBlobName(blobName);
    if (targets.isEmpty()) {
        return 0;
    }

    const auto connections = UpdateBlobCommand::captureConnections(targets);
    const QByteArray oldData = captureSnapshot(targets);
    const QByteArray oldBlob = blob(blobName);

    const QString fileDir = QFileInfo(filePath).absolutePath();
    reloadTargetsAtomically(targets, oldData, [&](IC *ic) { ic->loadFile(filePath, fileDir); });
    // The instances are file-backed now, so later edits to the file must reach them.
    watchFile(filePath);

    removeBlob(blobName);

    auto *cmd = new UpdateBlobCommand(targets, oldData, connections, m_scene, parent);
    cmd->setOldBlob(oldBlob);
    cmd->setBlobName(blobName);
    if (!parent) {
        m_scene->receiveCommand(cmd);
    }
    return static_cast<int>(targets.size());
}

void ICRegistry::rollbackElements(const QList<Element *> &elements, const QByteArray &snapshot,
                                   Scene *scene)
{
    QByteArray data(snapshot);
    QDataStream stream(&data, QIODevice::ReadOnly);
    const auto version = Serialization::readPandaHeader(stream);
    QHash<quint64, Port *> portMap;
    auto ctx = scene->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    ctx.restoresCaptured = true;
    for (auto *elm : elements) {
        elm->load(stream, ctx); // LCOV_EXCL_LINE — reloadTargetsAtomically()'s three current callers (reloadFile/embedICsByFile/extractToFile) all apply the SAME file or blob bytes to every target in a batch, and a parse failure depends only on those bytes/contextDir, never on which target element is being mutated -- so within one batch either every target's mutate() call succeeds or the very first one throws. "elements" (the already-mutated subset needing rollback) can therefore never be non-empty in practice; kept for the case where a future caller passes heterogeneous per-target mutations.
    }
}

void ICRegistry::reloadTargetsAtomically(const QList<Element *> &targets, const QByteArray &oldData,
                                          const std::function<void(IC *)> &mutate)
{
    // Stop the simulation for the entire loop, not just each individual mutation. Between
    // freeing one IC's old internal graph and rebuilding it, the scene's sorted vectors hold
    // dangling pointers; ticking on that state would fault — and that stale state persists
    // across the whole loop, since setCircuitUpdateRequired() only runs once, after every
    // target has been reloaded, not after each one.
    QList<Element *> updated;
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

void ICRegistry::makeBlobSelfContained(const QString &name, QSet<QString> &visited,
                                       QMap<QString, QByteArray> &blobs, const QString &contextDir, int depth)
{
    if (depth >= kMaxBlobNestingDepth) {
        throw PANDACEPTION("Embedded IC dependency chain exceeds the maximum nesting depth (%1) while resolving '%2'",
                           QString::number(kMaxBlobNestingDepth), name);
    }

    if (visited.contains(name)) {
        qCWarning(zero) << "Circular blob reference detected:" << name << "— skipping.";
        return;
    }
    visited.insert(name);

    QByteArray blobData(blobs[name]);
    QDataStream readStream(&blobData, QIODevice::ReadOnly);
    const auto preamble = Serialization::readPreamble(readStream);

    if (!VersionInfo::hasMetadata(preamble.version)) {
        return;
    }

    auto metadata = preamble.metadata;
    auto embeddedICs = Serialization::deserializeBlobRegistry(metadata, preamble.version);
    bool modified = false;

    // Recurse into already-embedded blobs to ensure they are self-contained
    for (auto it = embeddedICs.begin(); it != embeddedICs.end(); ++it) {
        const QString &depName = it.key();
        blobs[depName] = it.value();
        makeBlobSelfContained(depName, visited, blobs, contextDir, depth + 1);
        it.value() = blobs[depName];
    }

    // Resolve file-backed IC dependencies from disk and embed them
    if (metadata.contains("fileBackedICs")) {
        const QStringList files = metadata.value("fileBackedICs").toStringList();

        for (const QString &fileName : files) {
            const QString baseName = QFileInfo(fileName).baseName();
            if (embeddedICs.contains(baseName)) {
                continue;
            }

            QFileInfo fi(QDir(contextDir), fileName);
            if (!fi.exists()) {
                qCWarning(zero) << "makeBlobSelfContained: dependency" << fileName << "not found for blob" << name << "— skipping.";
                continue;
            }

            QFile file(fi.absoluteFilePath());
            if (!file.open(QIODevice::ReadOnly)) {
                qCWarning(zero) << "makeBlobSelfContained: cannot open dependency" << fi.absoluteFilePath() << "for blob" << name << "— blob will be incomplete.";
                continue;
            }
            QByteArray fileBytes = file.readAll();
            file.close();

            // Recursively make the dep self-contained before embedding
            blobs[baseName] = fileBytes;
            makeBlobSelfContained(baseName, visited, blobs, contextDir, depth + 1);
            embeddedICs[baseName] = blobs[baseName];
        }

        metadata.remove("fileBackedICs");
        modified = true;
    }

    if (!modified) {
        return;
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

    blobs[name] = newBlob;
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

QByteArray ICRegistry::captureSnapshot(const QList<Element *> &targets)
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    for (auto *elm : targets) {
        elm->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    }
    return data;
}

void ICRegistry::rollbackCaptured(const QList<Element *> &elements, const QByteArray &snapshot, Scene *scene,
                                  const QByteArray &blob)
{
    rollbackElements(elements, snapshot, scene);
    for (auto *elm : elements) {
        static_cast<IC *>(elm)->setLoadedBlob(blob);
    }
}
