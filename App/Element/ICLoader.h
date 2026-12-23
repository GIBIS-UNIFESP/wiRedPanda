// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ICLoader: loads an IC's sub-circuit from file or embedded blob.
 */

#pragma once

#include <functional>

#include <QByteArray>
#include <QCoreApplication>
#include <QFileInfo>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>

#include "App/Element/IC.h"
#include "App/IO/Serialization.h"

class GraphicElement;
class QGraphicsItem;
class Scene;

/**
 * \class ICLoader
 * \brief Loads an IC's sub-circuit (from file or embedded blob), migrates old-format
 * files, and builds the resulting boundary port lists.
 *
 * \details Extracted from IC so file/blob loading is a collaborator rather than a
 * cluster of methods on the element itself, mirroring the GraphicElement /
 * GraphicElementSerializer split. A friend of IC, it reaches the element's
 * internal-element/port vectors directly. All methods are static and take the IC
 * explicitly; IC keeps all state (it's already heavily friended by tests), so this
 * is a pure logic extraction, not a new owner-back-pointer collaborator.
 */
class ICLoader
{
    Q_DECLARE_TR_FUNCTIONS(ICLoader)

public:
    /// Loads \a ic's circuit from \a fileName and rebuilds the logic mapping.
    static void loadFile(IC &ic, const QString &fileName, const QString &contextDir = {});

    /// Loads \a ic from in-memory blob bytes (full .panda file format).
    static void loadFromBlob(IC &ic, const QByteArray &blob, const QString &contextDir);

    /// Returns every file the circuit in \a fileName depends on, itself first, those of the ICs nested in it included.
    /// No file is migrated, and a picture or a sound that is gone is left out. Throws if the circuit does not load.
    static QStringList externalFiles(const QString &fileName);

    /// Scans \a elements for Input/Output groups, sorts by Y/X position, and builds labels.
    static IC::PortMetadata buildPortMetadata(const QVector<GraphicElement *> &elements);

    /// IC files by absolute path, with their bytes.
    using Files = QMap<QString, QByteArray>;

    /// Runs \a load and returns every IC file it read, nested ones included; a load running around it records them too.
    static Files recordFilesRead(const std::function<void()> &load);

    /// Runs \a load, a snapshot's restore or a preview's read, with \a files in place of any of them no longer on disk:
    /// the IC a snapshot names loads what it had when the snapshot was taken. The circuits \a load reads show or play the
    /// default for a picture or a sound that does not load, unreported. A load inside one inherits both.
    static void withCarriedFiles(const Files &files, const std::function<void()> &load);

    /// Whether loading \a ic from \a fileName would build the circuit it has: it resolves to the file \a ic is on, and
    /// that file and every one inside it still hold the bytes \a ic was built from. One that is gone or cannot be read
    /// counts by the bytes carried for it.
    static bool filesUnchanged(const IC &ic, const QString &fileName, const QString &contextDir);

    /// Renders \a ic's hover preview from the definition it loaded last, read again: its bytes, or its file. A
    /// definition that no longer loads leaves the preview null.
    static void renderPreview(IC &ic);

private:
    /// The scene whose file cache \a ic reads through: its own, or for a copy outside one, that of the IC it stands for.
    static Scene *filesScene(const IC &ic);
    /// Loads \a ic as loadFile() does, from \a bytes read of \a fileInfo's file before.
    static void loadFileBytes(IC &ic, const QFileInfo &fileInfo, const QByteArray &bytes);
    static void loadFileDirectly(IC &ic, const QFileInfo &fileInfo);
    /// Re-saves \a fileInfo, read as \a items and \a preamble, in the current format, with the files its ICs are on and
    /// its waveform's name. Pure: touches only its parameters, no IC state.
    static void migrateFile(const QFileInfo &fileInfo, const QList<QGraphicsItem *> &items,
                             const Serialization::Preamble &preamble, const QMap<QString, QByteArray> &fileRegistry);
    static void deserializeAndLoad(IC &ic, const QByteArray &bytes, const QString &contextDir);

    /// Transfers ownership of \a items into ic's internal-element/connection vectors,
    /// deleting boundary Input/Output elements after their ports are proxied. Removes
    /// each pointer from \a items as ownership transfers so the caller's qScopeGuard
    /// only deletes still-owned items on throw (no double-free).
    static void processLoadedItems(IC &ic, QList<QGraphicsItem *> &items);
    static void loadBoundaryElement(IC &ic, GraphicElement *elm, bool isInput);
    /// Sizes ic's pins on one side to its boundary ports and names each from \a labels, in the source language from
    /// \a sourceLabels.
    static void loadBoundaryPorts(IC &ic, bool isInput, const QVector<QString> &labels, const QVector<QString> &sourceLabels);
};
