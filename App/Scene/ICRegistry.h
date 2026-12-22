// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief IC definition registry with file watching and embedded blob storage.
 */

#pragma once

#include <functional>

#include <QFileSystemWatcher>
#include <QHash>
#include <QMap>
#include <QObject>
#include <QSet>

class GraphicElement;
class IC;
class QUndoCommand;
class Scene;

/**
 * \class ICRegistry
 * \brief Manages IC definitions, file watching, and embedded blob storage.
 *
 * \details Owned by Scene. Caches ICDefinition objects keyed by canonical file
 * path. Watches IC files for changes and reloads all IC instances referencing
 * a changed file.
 */
class ICRegistry : public QObject
{
    Q_OBJECT

public:
    explicit ICRegistry(Scene *scene);

    /// Returns cached file bytes, reading from disk on first access. Returns empty on failure.
    const QByteArray &cachedFileBytes(const QString &filePath);
    /// Returns the bytes last read of each file an IC of the scene is built from, the files nested in its own included,
    /// by absolute path. They stay when the file is deleted.
    const QMap<QString, QByteArray> &keptFiles() const { return m_keptFiles; }
    /// Keeps \a files, the bytes by absolute path that an IC was built from, for keptFiles().
    void keepFiles(const QMap<QString, QByteArray> &files);

    /// Invalidates a cached definition (e.g., after file change).
    void invalidate(const QString &filePath);

    /// Registers a file for watching, and caches its bytes to tell a change from a report of the same bytes. Called when
    /// an IC element is added to the scene.
    void watchFile(const QString &filePath);

    /// Finds all IC elements in the scene that reference \a fileName.
    QList<GraphicElement *> findICsByFile(const QString &fileName) const;

    // --- Embedded IC blob storage ---

    /// Returns \c true if a blob named \a name is stored in the registry.
    bool hasBlob(const QString &name) const;
    /// Returns the raw .panda bytes for the embedded IC named \a name.
    QByteArray blob(const QString &name) const;
    /// Stores or replaces the blob \a data under \a name and invalidates the cached definition.
    void setBlob(const QString &name, const QByteArray &data);
    /// Stores blob \a data under \a name, made self-contained (selfContainedBlob()), without invalidating the
    /// definition cache.
    void registerBlob(const QString &name, const QByteArray &data);
    /// Returns blob \a data, named \a name, with every IC it depends on embedded in it, as registerBlob() stores it,
    /// without storing it; throws if \a data or a dependency does not read.
    QByteArray selfContainedBlob(const QString &name, const QByteArray &data);
    /// As selfContainedBlob(), resolving the file-backed dependencies against \a contextDir rather than the scene's
    /// directory: the directory an instance loads its own dependencies from.
    QByteArray selfContainedBlob(const QString &name, const QByteArray &data, const QString &contextDir);
    /// Removes the blob named \a name from the registry.
    void removeBlob(const QString &name);
    /// Renames a blob from \a oldName to \a newName, updating the cache key.
    void renameBlob(const QString &oldName, const QString &newName);
    /// Returns a const reference to the full blob map (name → .panda bytes).
    const QMap<QString, QByteArray> &blobMap() const { return m_blobs; }
    /// Returns a mutable reference to the blob map (used by serialization).
    /// Prefer setBlob() for individual updates — it triggers cache invalidation.
    /// Use blobMapRef() only when the whole map is being replaced atomically
    /// (e.g., during deserialization of a .panda file).
    QMap<QString, QByteArray> &blobMapRef() { return m_blobs; }
    /// Removes all stored blobs.
    void clearBlobs();

    /// Finds all embedded IC elements with \a blobName.
    QList<GraphicElement *> findICsByBlobName(const QString &blobName) const;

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
    static QByteArray captureSnapshot(const QList<GraphicElement *> &targets);

    /// Restores \a elements from a previously captured \a snapshot (used for atomic rollback). An embedded IC is rebuilt
    /// from the registry's blob of its name, so the registry must hold the blob the snapshot was captured with.
    static void rollbackElements(const QList<GraphicElement *> &elements, const QByteArray &snapshot,
                                 Scene *scene);

signals:
    /// Emitted when an IC definition file changes on disk and its cached definition is invalidated.
    void definitionChanged(const QString &filePath);

    /// Emitted when renameBlob() actually renames a blob (not on its no-op guard cases), so
    /// listeners tracking a blob by name (e.g. an open sub-circuit tab's title) can follow the rename.
    void blobRenamed(const QString &oldName, const QString &newName);

private slots:
    /// Handles QFileSystemWatcher notifications; invalidates the definition and reloads IC instances.
    void onFileChanged(const QString &filePath);

    /// Handles directory notifications for a watched IC file that was deleted: once the file is back, it is reloaded.
    void onDirectoryChanged(const QString &directory);

private:
    /// Maximum recursion depth for makeBlobSelfContained()'s dependency walk. Cycle detection via
    /// DependencyWalk::openFiles alone doesn't bound a long, non-cyclic chain of distinct legitimate
    /// files (A embeds B embeds C embeds ..., no repeats) — mirrors ICLoader's
    /// kMaxICNestingDepth, which exists for the identical failure mode on the file-load path.
    static constexpr int kMaxBlobNestingDepth = 16;

    /// One walk of makeBlobSelfContained(). Circuits are told apart by file, never by name: circuits nested in one
    /// another may share a name.
    struct DependencyWalk {
        QString contextDir;                ///< Where file-backed dependencies are looked for.
        QSet<QString> openFiles;           ///< The files the walk is inside of; one met again depends on itself.
        QHash<QString, QByteArray> files;  ///< Each file read so far, made self-contained: read once however often used.
    };

    /// Returns blob \a data, named \a name in messages, with every IC it depends on embedded in it, recursively, so it
    /// has no external file references; \a data itself when there is nothing to embed.
    /// \a depth counts recursion levels from the initial call (0) and throws once it would exceed
    /// kMaxBlobNestingDepth, so a long chain of distinct dependency files can't exhaust the stack.
    static QByteArray makeBlobSelfContained(const QString &name, const QByteArray &data, DependencyWalk &walk, int depth = 0);

    /// Runs \a mutate on each of \a targets, atomically: if any call throws, every target already
    /// mutated is rolled back to \a oldData before the exception propagates. The whole loop runs
    /// under one SimulationBlocker — each mutation frees and rebuilds an IC's internal graph, and a
    /// tick observing that between iterations (not just within one) would still dereference freed
    /// memory via Simulation's cached vectors, so the guard must span the entire loop, not each
    /// iteration.
    void reloadTargetsAtomically(const QList<GraphicElement *> &targets, const QByteArray &oldData,
                                 const std::function<void(IC *)> &mutate);

    Scene *m_scene;                          ///< Owning scene.
    QMap<QString, QByteArray> m_fileCache;   ///< Cached file reads for file-backed ICs (path → bytes).
    QMap<QString, QByteArray> m_keptFiles;   ///< See keptFiles(). Unlike the cache, never read for a file that exists.
    QSet<QString> m_absentFiles;             ///< Watched IC files that are deleted; their directories are watched for their return.
    QMap<QString, QByteArray> m_blobs;       ///< Embedded IC blob storage (name → .panda bytes).
    QFileSystemWatcher m_fileWatcher;        ///< Watches IC source files for external modifications.
};
