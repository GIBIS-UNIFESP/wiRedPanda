// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief IC definition registry with file watching and embedded blob storage.
 */

#pragma once

#include <functional>

#include <QFileSystemWatcher>
#include <QMap>
#include <QObject>
#include <QSet>

#include "App/Element/ICFileCache.h"

class Element;
class IC;
class QUndoCommand;
class Scene;

/**
 * \class ICRegistry
 * \brief Manages IC definitions, file watching, and embedded blob storage.
 *
 * \details Owned by Scene. Keeps the bytes each IC file was last read as, keyed by
 * path, and the blob registry. Watches IC files for changes and reloads all IC
 * instances referencing a changed file.
 */
class ICRegistry : public QObject, public ICFileCache
{
    Q_OBJECT

public:
    explicit ICRegistry(Scene *scene);

    /// Returns cached file bytes, reading from disk on first access. Returns empty on failure.
    const QByteArray &cachedFileBytes(const QString &filePath) override;

    /// Forgets the cached bytes of \a filePath, so the next read is from disk (e.g., after a file change).
    void invalidate(const QString &filePath);

    /// Registers a file for watching. Called when an IC element is added to the scene.
    void watchFile(const QString &filePath);

    /// Records a deleted IC file, \a filePath, and watches its directory for the file's return. A deleted file takes
    /// its own watch with it, and the reload of the instances that nest it may throw before any watch is added again.
    void watchAbsent(const QString &filePath);

    /// Returns the bytes of \a filePath as the document last took them: what its instances last loaded from the file,
    /// or were given by a reload. A change no instance took leaves them, so a copy hashed by them shows the change on
    /// opening.
    const QByteArray &takenFileBytes(const QString &filePath);

    /// Marks each of \a filesRead, the files an instance added to the scene read, as taken where its bytes are the
    /// file's as it now reads: the instance took a change no other instance had.
    void takeFilesRead(const QMap<QString, QByteArray> &filesRead);

    /// Finds all IC elements in the scene that reference \a fileName.
    QList<Element *> findICsByFile(const QString &fileName) const;

    // --- Embedded IC blob storage ---

    /// Returns \c true if a blob named \a name is stored in the registry.
    bool hasBlob(const QString &name) const;
    /// Returns the raw .panda bytes for the embedded IC named \a name.
    QByteArray blob(const QString &name) const;
    /// Stores or replaces the blob \a data under \a name.
    void setBlob(const QString &name, const QByteArray &data);
    /// Stores blob \a data under \a name, made self-contained (selfContainedBlob()).
    void registerBlob(const QString &name, const QByteArray &data);
    /// Returns blob \a data, named \a name, with every IC it depends on embedded in it, as registerBlob() stores it,
    /// without storing it; throws if \a data or a dependency does not read.
    QByteArray selfContainedBlob(const QString &name, const QByteArray &data);
    /// As selfContainedBlob(), resolving the file-backed dependencies against \a contextDir rather than the scene's
    /// directory: the directory an instance loads its own dependencies from.
    QByteArray selfContainedBlob(const QString &name, const QByteArray &data, const QString &contextDir);
    /// Removes the blob named \a name from the registry.
    void removeBlob(const QString &name);
    /// Renames a blob from \a oldName to \a newName, and the IC instances that embed it.
    void renameBlob(const QString &oldName, const QString &newName);
    /// Returns a const reference to the full blob map (name → .panda bytes).
    const QMap<QString, QByteArray> &blobMap() const { return m_blobs; }
    /// Returns a mutable reference to the blob map (used by serialization).
    /// Prefer setBlob() for individual updates.
    /// Use blobMapRef() only when the whole map is being replaced atomically
    /// (e.g., during deserialization of a .panda file).
    QMap<QString, QByteArray> &blobMapRef() { return m_blobs; }
    /// Removes all stored blobs.
    void clearBlobs();

    /// Finds all embedded IC elements with \a blobName.
    QList<Element *> findICsByBlobName(const QString &blobName) const;

    /// Initializes an embedded IC by looking up its blob in the registry.
    bool initEmbeddedIC(IC *ic, const QString &blobName);

    /// Returns \a baseName if available, or appends a numeric suffix to avoid collision.
    QString uniqueBlobName(const QString &baseName) const;

    // --- Batch operations (undo-aware) ---

    /// Creates a new embedded IC from file bytes, registers the blob, and pushes an undo command.
    IC *createEmbeddedIC(const QString &blobName, const QByteArray &fileBytes, const QString &contextDir);

    /// Converts all file-backed IC elements referencing \a fileName to embedded ICs using \a blobName. Its undo command
    /// is pushed, or made a child of \a parent, which the caller pushes as one step with its other children.
    int embedICsByFile(const QString &fileName, const QByteArray &fileBytes,
                       const QString &blobName, QUndoCommand *parent = nullptr);

    /// Writes the blob to disk and converts all embedded ICs with \a blobName to file-backed. Its undo command is
    /// pushed, or made a child of \a parent, which the caller pushes as one step with its other children.
    int extractToFile(const QString &blobName, const QString &filePath, QUndoCommand *parent = nullptr);

    // --- Serialization helpers ---

    /// Serializes \a targets into a self-contained .panda byte array (used for embedding).
    static QByteArray captureSnapshot(const QList<Element *> &targets);

    /// Restores \a elements from a previously captured \a snapshot (used for atomic rollback).
    static void rollbackElements(const QList<Element *> &elements, const QByteArray &snapshot,
                                 Scene *scene);

    /// Restores \a elements as rollbackElements() does, then records \a blob as the bytes each restored IC holds.
    static void rollbackCaptured(const QList<Element *> &elements, const QByteArray &snapshot, Scene *scene,
                                 const QByteArray &blob);

    /// Reloads each file-backed IC whose file a document's copy shows changed on disk, and the files nesting it, as a
    /// change in the session does, so the undo of the reload returns to the copy. A file gone or unchanged keeps its copy.
    void reloadChangedFileCopies(const QMap<QString, QByteArray> &copies, const QString &contextDir);

    /// Returns the hash of \a filePath while it stays gone: the hash it was last read with, or the one its copy was
    /// saved with when the document opened without it. Empty when neither is known.
    QByteArray savedHashOfGoneFile(const QString &filePath) const;

signals:
    /// Emitted when an IC definition file changes on disk, after the IC instances built from it are reloaded.
    void definitionChanged(const QString &filePath);

    /// Emitted when renameBlob() actually renames a blob (not on its no-op guard cases), so
    /// listeners tracking a blob by name (e.g. an open sub-circuit tab's title) can follow the rename.
    void blobRenamed(const QString &oldName, const QString &newName);

private slots:
    /// Handles QFileSystemWatcher notifications; forgets the file's cached bytes and reloads IC instances.
    void onFileChanged(const QString &filePath);

    /// Handles directory notifications for a watched IC file that was deleted: once the file is back, it is reloaded.
    void onDirectoryChanged(const QString &directory);

private:
    /// Reloads every IC instance of \a filePath from the file, after the file changed on disk; the undo of the reload
    /// returns the instances to their definitions before it. Returns whether any instance took the change.
    bool reloadFile(const QString &filePath);

    /// Returns the files of the scene's IC instances whose circuits nest \a filePath, other than \a filePath itself.
    QStringList filesNesting(const QString &filePath) const;

    /// Returns the files to reload after \a filePath changed: its own when it has instances (or nothing nests it), and
    /// the files that nest it, each once.
    QStringList filesToReload(const QString &filePath) const;

    /// Maximum recursion depth for makeBlobSelfContained()'s dependency walk. Cycle detection via
    /// its \c visited set alone doesn't bound a long, non-cyclic chain of distinct legitimate
    /// files (A embeds B embeds C embeds ..., no repeats) — mirrors ICLoader's
    /// kMaxICNestingDepth, which exists for the identical failure mode on the file-load path.
    static constexpr int kMaxBlobNestingDepth = 16;

    /// Recursively inlines all IC dependencies of blob \a name so it has no external file references.
    /// Uses \a blobs as working storage instead of m_blobs to avoid corrupting state on failure.
    /// \a depth counts recursion levels from the initial call (0) and throws once it would exceed
    /// kMaxBlobNestingDepth, so a long chain of distinct dependency files can't exhaust the stack.
    void makeBlobSelfContained(const QString &name, QSet<QString> &visited,
                               QMap<QString, QByteArray> &blobs, const QString &contextDir, int depth = 0);

    /// Renames a nested blob reference from \a oldName to \a newName inside \a blobData's metadata.
    static void renameBlobReference(QByteArray &blobData, const QString &oldName, const QString &newName);

    /// Runs \a mutate on each of \a targets, atomically: if any call throws, every target already
    /// mutated is rolled back to \a oldData before the exception propagates. The whole loop runs
    /// under one SimulationBlocker — each mutation frees and rebuilds an IC's internal graph, and a
    /// tick observing that between iterations (not just within one) would still dereference freed
    /// memory via Simulation's cached vectors, so the guard must span the entire loop, not each
    /// iteration.
    void reloadTargetsAtomically(const QList<Element *> &targets, const QByteArray &oldData,
                                 const std::function<void(IC *)> &mutate);

    Scene *m_scene;                          ///< Owning scene.
    QMap<QString, QByteArray> m_fileCache;   ///< Cached file reads for file-backed ICs (path → bytes).
    QSet<QString> m_absentFiles;             ///< Watched IC files that are deleted; their directories are watched for their return.
    QMap<QString, QByteArray> m_goneFileHashes; ///< Saved hash of each copy whose file was gone (path → hash).
    QMap<QString, QByteArray> m_untaken;     ///< Files changed while no instance took the change: the bytes taken before it.
    QMap<QString, QByteArray> m_blobs;       ///< Embedded IC blob storage (name → .panda bytes).
    QFileSystemWatcher m_fileWatcher;        ///< Watches IC source files for external modifications.
};
