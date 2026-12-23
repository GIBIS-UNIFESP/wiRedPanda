// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ICLoader.h"

#include <algorithm>
#include <optional>
#include <utility>

#include <QDataStream>
#include <QFile>
#include <QHash>
#include <QMap>
#include <QPixmap>
#include <QSaveFile>
#include <QScopeGuard>
#include <QSet>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/ICPreviewPopup.h"
#include "App/Element/ICRenderer.h"
#include "App/IO/ExternalFilePath.h"
#include "App/IO/FileUtils.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

namespace {

bool comparePorts(Port *port1, Port *port2)
{
    auto *elem1 = port1->graphicElement();
    auto *elem2 = port2->graphicElement();
    if (!elem1 || !elem2) {
        return false; // LCOV_EXCL_LINE — ElementPorts::addPort() unconditionally calls setGraphicElement() right after constructing a port, so every port reachable here already has a non-null owner.
    }

    // Primary sort: top-to-bottom by parent element Y, then left-to-right by X.
    // This gives an intuitive pin order that matches the visual layout in the sub-circuit.
    QPointF p1 = elem1->pos();
    QPointF p2 = elem2->pos();

    if (p1 != p2) {
        return (p1.y() < p2.y()) || (qFuzzyCompare(p1.y(), p2.y()) && (p1.x() < p2.x()));
    }

    // Secondary sort: when two ports share the same parent element position, sort by
    // the port's own local coordinates (left-to-right, top-to-bottom)
    p1 = port1->pos();
    p2 = port2->pos();

    return (p1.x() < p2.x()) || (qFuzzyCompare(p1.x(), p2.x()) && (p1.y() < p2.y()));
}

void sortPorts(QVector<Port *> &ports)
{
    std::stable_sort(ports.begin(), ports.end(), comparePorts);
}

// Builds each pin's label, and the same label in the source language from the ports' source names.
void buildPortLabels(const QVector<Port *> &ports, QVector<QString> &labels, QVector<QString> &sourceLabels)
{
    for (int i = 0; i < ports.size(); ++i) {
        auto *port = ports.at(i);
        auto *elm = port->graphicElement();
        if (!elm) {
            continue; // LCOV_EXCL_LINE — same invariant as comparePorts() above: every port has a non-null owner from construction onward.
        }
        QString lb = elm->label();
        QString sourceLb = lb;

        if (!port->name().isEmpty()) {
            lb += " " + port->name();
        }
        if (!port->sourceName().isEmpty()) {
            sourceLb += " " + port->sourceName();
        }

        // Append generic properties (e.g. clock frequency) in brackets so the IC pin tooltip
        // carries enough context for the user to identify the signal without opening the sub-circuit
        if (!elm->genericProperties().isEmpty()) {
            lb += " [" + elm->genericProperties() + "]";
            sourceLb += " [" + elm->genericProperties() + "]";
        }

        labels[i] = lb;
        sourceLabels[i] = sourceLb;
    }
}

// Maximum nesting depth for IC-within-IC blob loading.
// Each level deserializes a full panda stream; deep nesting exhausts the call stack.
constexpr int kMaxICNestingDepth = 16;
thread_local int s_icLoadDepth = 0;

// The IC files the loads under way have read; null outside a load.
thread_local ICLoader::Files *s_filesRead = nullptr;

// The files carried for a restore or a preview's read (ICLoader::withCarriedFiles()); null outside one.
thread_local const ICLoader::Files *s_carriedFiles = nullptr;

void recordFileRead(const QString &path, const QByteArray &bytes)
{
    if (s_filesRead) {
        s_filesRead->insert(path, bytes);
    }
}

/// Returns the file carried for one no longer on disk: where its stored name \a fileName resolved, or else where that
/// name points, since a snapshot's is absolute and a paste resolves it in another circuit's folder.
std::optional<QFileInfo> carriedFile(const QFileInfo &resolved, const QString &fileName)
{
    if (s_carriedFiles) {
        for (const QFileInfo &candidate : {resolved, QFileInfo(fileName)}) {
            if (s_carriedFiles->contains(candidate.absoluteFilePath())) {
                return candidate;
            }
        }
    }
    return std::nullopt;
}

} // anonymous namespace

void ICLoader::loadFile(IC &ic, const QString &fileName, const QString &contextDir)
{
    qCDebug(zero) << "Reading IC.";

    QFileInfo fileInfo(ExternalFilePath::resolve(fileName, contextDir));

    if (!fileInfo.exists() || !fileInfo.isFile()) {
        if (const auto carried = carriedFile(fileInfo, fileName)) {
            loadFileBytes(ic, *carried, s_carriedFiles->value(carried->absoluteFilePath()));
            qCDebug(zero) << "Finished reading IC (carried, its file gone).";
            return;
        }
        throw PANDACEPTION("%1 not found.", fileInfo.absoluteFilePath());
    }

    // Clear blob name only after validation so the IC remains consistent if
    // the file is not found and an exception is thrown above.
    ic.m_blobName.clear();

    // Use cached file bytes from ICRegistry when available (avoids re-reading from disk)
    if (auto *scene_ = filesScene(ic)) {
        auto *reg = scene_->icRegistry();
        const QByteArray &cached = reg->cachedFileBytes(fileInfo.absoluteFilePath());
        if (!cached.isEmpty()) {
            loadFileBytes(ic, fileInfo, cached);
            qCDebug(zero) << "Finished reading IC (via cache).";
            return;
        }
    }

    // Fallback: direct file load (IC not yet in a scene, e.g. during deserialization).
    // loadFileDirectly() mirrors deserializeAndLoad()'s parse-first, reset-after shape:
    // a failed parse (corrupt file, missing dependency, circular reference) propagates
    // without ever leaving m_sortedInternalElements pointing at freed elements.
    loadFileDirectly(ic, fileInfo);
    ic.m_file = fileInfo.absoluteFilePath();

    qCDebug(zero) << "Finished reading IC.";
}

QStringList ICLoader::externalFiles(const QString &fileName)
{
    const bool migrationEnabled = std::exchange(Application::migrationEnabled, false);
    const auto migrationGuard = qScopeGuard([migrationEnabled] { Application::migrationEnabled = migrationEnabled; });
    IC ic;
    withCarriedFiles({}, [&] { loadFile(ic, fileName); });
    return ic.externalFiles();
}

Scene *ICLoader::filesScene(const IC &ic)
{
    auto *scene = qobject_cast<Scene *>(ic.scene());
    return scene ? scene : ic.m_filesScene.data();
}

bool ICLoader::filesUnchanged(const IC &ic, const QString &fileName, const QString &contextDir)
{
    if (!(ic.m_loaded || ic.m_circuitAdopted) || !ic.m_blobName.isEmpty()) {
        return false;
    }

    QFileInfo own(ExternalFilePath::resolve(fileName, contextDir));
    if (!own.isFile()) {
        const auto carried = carriedFile(own, fileName);
        if (!carried) {
            return false;
        }
        own = *carried;
    }
    if (own != QFileInfo(ic.m_file)) {
        return false;
    }

    // Each file's bytes from where a load would take them: the IC's own through the scene's cache, one inside it from
    // disk, and either from the carried files when it is not there
    const auto bytesNow = [&](const QString &path) {
        if (const QFileInfo info(path); info.isFile()) {
            if (auto *scene = filesScene(ic); scene && (path == ic.m_file)) {
                if (const QByteArray cached = scene->icRegistry()->cachedFileBytes(path); !cached.isEmpty()) {
                    return cached;
                }
            } else if (QFile file(path); file.open(QIODevice::ReadOnly)) {
                return file.readAll();
            }
        }
        return s_carriedFiles ? s_carriedFiles->value(path) : QByteArray();
    };
    return ic.m_filesRead.contains(ic.m_file)
        && std::all_of(ic.m_filesRead.constKeyValueBegin(), ic.m_filesRead.constKeyValueEnd(),
                       [&](const auto &read) { return bytesNow(read.first) == read.second; });
}

void ICLoader::loadFileBytes(IC &ic, const QFileInfo &fileInfo, const QByteArray &bytes)
{
    ic.m_blobName.clear();
    deserializeAndLoad(ic, bytes, fileInfo.absolutePath());
    recordFileRead(fileInfo.absoluteFilePath(), bytes);
    ic.m_file = fileInfo.absoluteFilePath();
    if (ic.label().isEmpty()) {
        ic.setLabel(fileInfo.baseName().toUpper());
    }
}

void ICLoader::loadFileDirectly(IC &ic, const QFileInfo &fileInfo)
{
    // Depth cap: shares s_icLoadDepth/kMaxICNestingDepth with deserializeAndLoad() rather than
    // using a separate counter, so a chain that mixes file-backed and embedded-blob hops can't
    // bypass the limit by crossing between the two loading paths — depth bounds the overall
    // recursion, not "how many hops happened to go through this particular function." Cycle
    // detection (below) alone isn't enough: a long, non-cyclic chain of distinct legitimate
    // files (A embeds B embeds C embeds ... , no repeats) would otherwise recurse unbounded here
    // and exhaust the call stack.
    if (s_icLoadDepth >= kMaxICNestingDepth) {
        throw PANDACEPTION("IC nesting depth limit (%1) exceeded while loading %2",
                           QString::number(kMaxICNestingDepth), fileInfo.absoluteFilePath());
    }
    ++s_icLoadDepth;
    const auto depthGuard = qScopeGuard([] { --s_icLoadDepth; });

    // Cycle detection: if this file is already being loaded up the call stack,
    // a circular IC reference exists (A→B→A→…). Throw instead of stack-overflowing.
    static QSet<QString> s_loadingFiles;
    const QString canonicalPath = fileInfo.canonicalFilePath();
    if (s_loadingFiles.contains(canonicalPath)) {
        throw PANDACEPTION("Circular IC reference detected: %1", canonicalPath);
    }
    s_loadingFiles.insert(canonicalPath);
    auto removeGuard = qScopeGuard([&] { s_loadingFiles.remove(canonicalPath); });

    QFile file(fileInfo.absoluteFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        throw PANDACEPTION("Error opening file: %1", file.errorString());
    }
    const QByteArray bytes = file.readAll();
    file.close(); // must be closed before QSaveFile can write on Windows (mandatory file locking)
    recordFileRead(fileInfo.absoluteFilePath(), bytes);

    QDataStream stream(bytes);
    auto preamble = Serialization::readPreamble(stream);
    auto fileRegistry = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);

    QHash<quint64, Port *> portMap;
    SerializationContext subCtx = {.portMap = portMap, .version = preamble.version, .purpose = SerializationPurpose::PortableFile, .contextDir = fileInfo.absolutePath()};
    subCtx.blobRegistry = fileRegistry.isEmpty() ? nullptr : &fileRegistry;
    subCtx.fileBackedICs = Serialization::fileBackedICs(preamble.metadata);
    subCtx.fallBackOnFailedFiles = s_carriedFiles != nullptr;
    QDataStream elementsStream(&preamble.remainingPayload, QIODevice::ReadOnly);
    elementsStream.setVersion(QDataStream::Qt_5_12);
    QList<QGraphicsItem *> items = Serialization::deserialize(elementsStream, subCtx);

    // Cleans up whatever is still in `items` if an exception unwinds through
    // migrateFile()/processLoadedItems() below. processLoadedItems() drains
    // items via takeFirst() as ownership transfers, so on success this guard
    // finds an empty list and does nothing. Connections are nulled out before
    // qDeleteAll(): a Connection* still owned by an element's port at this
    // point would otherwise be deleted twice — once directly here, once via
    // that port's destructor (~InputPort/~OutputPort drain their
    // connections).
    auto itemsGuard = qScopeGuard([&items] {
        for (qsizetype i = 0; i < items.size(); ++i) {
            if (items[i] && items[i]->type() == Connection::Type) {
                delete items[i];
                items[i] = nullptr;
            }
        }
        qDeleteAll(items);
    });

    if ((preamble.version < FormatRev::current) && Application::migrationEnabled) {
        migrateFile(fileInfo, items, preamble, fileRegistry);
    }

    // Parsing (and migration, if triggered) succeeded — only now is it safe to
    // clear the old internal state and apply the freshly-parsed items. If any
    // step above had thrown, resetInternalState() would never have run and the
    // IC's previous internal graph would remain intact.
    ic.resetInternalState();
    processLoadedItems(ic, items);
    ic.m_previewSource.clear();
    ic.m_previewContextDir = fileInfo.absolutePath();

    if (ic.label().isEmpty()) {
        ic.setLabel(fileInfo.baseName().toUpper());
    }
}

void ICLoader::migrateFile(const QFileInfo &fileInfo, const QList<QGraphicsItem *> &items,
                            const Serialization::Preamble &preamble, const QMap<QString, QByteArray> &fileRegistry)
{
    Serialization::createVersionedBackup(fileInfo.absoluteFilePath(), preamble.version);

    // Build port metadata for the migrated file header
    QVector<GraphicElement *> elements;
    for (auto *item : items) {
        if (item->type() == GraphicElement::Type) {
            if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item)) {
                elements.append(elm);
            }
        }
    }
    const auto portMeta = buildPortMetadata(elements);

    QMap<QString, QVariant> migrationMeta;
    migrationMeta["inputCount"] = portMeta.inputCount;
    migrationMeta["outputCount"] = portMeta.outputCount;
    migrationMeta["inputLabels"] = portMeta.inputLabels;
    migrationMeta["outputLabels"] = portMeta.outputLabels;
    Serialization::serializeBlobRegistry(fileRegistry, migrationMeta);

    // The rest of what WorkSpace::save() keeps of a circuit beside its elements
    if (const QStringList files = IC::fileBackedICs(elements); !files.isEmpty()) {
        migrationMeta["fileBackedICs"] = files;
    }
    if (const QString dolphinFileName = preamble.metadata.value("dolphinFileName").toString(); !dolphinFileName.isEmpty()) {
        migrationMeta["dolphinFileName"] = dolphinFileName;
    }

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << migrationMeta;
    Serialization::serialize(items, payloadStream, {.purpose = SerializationPurpose::PortableFile});

    QSaveFile saveFile(fileInfo.absoluteFilePath());
    if (!saveFile.open(QIODevice::WriteOnly)) {
        throw PANDACEPTION("IC migration: cannot open file for writing: %1", fileInfo.absoluteFilePath());
    }
    QDataStream outStream(&saveFile);
    Serialization::writePandaHeader(outStream);
    Serialization::writePayload(outStream, payload);
    if (!FileUtils::commitWhenWritten(saveFile)) {
        // Covered: TestICUnit::testMigrateFileCommitFailureThrows() forces this via
        // RLIMIT_FSIZE (ScopedTinyFsizeLimit) -- Qt defers write() errors, so a failed
        // write during writePayload() above only surfaces here, at the flush before the commit.
        throw PANDACEPTION("IC migration: failed to commit re-saved file: %1", fileInfo.absoluteFilePath());
    }
}

void ICLoader::processLoadedItems(IC &ic, QList<QGraphicsItem *> &items)
{
    // The preview is rendered when first shown (IC::preview()), from the definition read again: only a hovered IC
    // shows one, and a circuit holding thousands of instances of one IC would hold a copy for each. One with no
    // elements, or more than the popup draws, is never shown: marking it rendered now keeps the hover from reading the
    // definition again to find that out (ICRenderer::generatePreviewPixmap() applies the same limit).
    const auto elementCount = std::count_if(items.cbegin(), items.cend(), [](const QGraphicsItem *item) {
        return item->type() == GraphicElement::Type;
    });
    ic.m_previewPixmap = QPixmap();
    ic.m_previewRendered = (elementCount == 0) || (elementCount > ICPreviewPopup::MaxElementCount);

    // An input or an output element, such as a switch with its pictures or an AudioBox with its sound, is gone below
    ic.m_filesInside.clear();
    for (const auto *item : std::as_const(items)) {
        if (const auto *elm = qgraphicsitem_cast<const GraphicElement *>(item)) {
            for (const QString &file : elm->externalFiles()) {
                if (!ic.m_filesInside.contains(file)) {
                    ic.m_filesInside.append(file);
                }
            }
        }
    }

    // Drain items one at a time: as ownership of each transfers (to
    // m_internalConnections/m_internalElements) or the item is deleted
    // (loadBoundaryElement()'s original Input/Output element), remove it from
    // `items` immediately. This keeps the invariant that `items` only ever
    // holds pointers this function has NOT yet taken ownership of — the
    // caller's qScopeGuard relies on that to avoid double-deleting/deleting a
    // dangling pointer if an exception unwinds through this loop.
    while (!items.isEmpty()) {
        auto *item = items.takeFirst();

        if (auto *conn = qgraphicsitem_cast<Connection *>(item)) {
            ic.m_internalConnections.append(conn);
            continue;
        }

        auto *elm = qgraphicsitem_cast<GraphicElement *>(item);
        if (!elm) {
            continue; // LCOV_EXCL_LINE — the Connection case above already handled the only other type Serialization::deserialize() ever produces; every remaining item is a GraphicElement.
        }

        // Input/Output elements become the IC's external ports; everything else is internal logic
        switch (elm->elementGroup()) {
        case ElementGroup::Input:  loadBoundaryElement(ic, elm, true);  break;
        case ElementGroup::Output: loadBoundaryElement(ic, elm, false); break;
        default:                   ic.m_internalElements.append(elm);  break;
        }
    }

    // --- Build sorted, labelled port lists ---
    // Sort top-to-bottom by Y position so port order on the IC body matches visual layout
    sortPorts(ic.m_internalInputs);
    sortPorts(ic.m_internalOutputs);

    QVector<QString> inputLabels(ic.m_internalInputs.size());
    QVector<QString> outputLabels(ic.m_internalOutputs.size());
    QVector<QString> inputSourceLabels(ic.m_internalInputs.size());
    QVector<QString> outputSourceLabels(ic.m_internalOutputs.size());
    buildPortLabels(ic.m_internalInputs, inputLabels, inputSourceLabels);
    buildPortLabels(ic.m_internalOutputs, outputLabels, outputSourceLabels);
    loadBoundaryPorts(ic, true, inputLabels, inputSourceLabels);
    loadBoundaryPorts(ic, false, outputLabels, outputSourceLabels);

    // --- Update visual representation ---
    // Position label just below the IC body, which grows with port count
    const qreal bottom = ic.renderBodyBounds().bottom();
    ic.setLabelAnchor(QPointF(30, bottom + 5));

    ICRenderer::generatePixmap(ic);

    // No Qt tooltip: the hover preview popup (ICPreviewPopup) names a loaded IC, so the two don't overlap. Clear the
    // base class's translated-name tooltip; IC::retranslate() keeps it clear.
    ic.setToolTip(QString());
    ic.m_loaded = true;
}

void ICLoader::deserializeAndLoad(IC &ic, const QByteArray &bytes, const QString &contextDir)
{
    if (s_icLoadDepth >= kMaxICNestingDepth) {
        throw PANDACEPTION("IC nesting depth limit (%1) exceeded — blob may be maliciously crafted",
                           QString::number(kMaxICNestingDepth));
    }

    ++s_icLoadDepth;
    const auto depthGuard = qScopeGuard([] { --s_icLoadDepth; });

    // Parse the bytes before clearing state so a corrupt input leaves the IC unchanged.
    QByteArray data(bytes);
    QDataStream stream(&data, QIODevice::ReadOnly);

    auto preamble = Serialization::readPreamble(stream);
    auto blobRegistry = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);

    QHash<quint64, Port *> portMap;
    SerializationContext subCtx = {.portMap = portMap, .version = preamble.version, .purpose = SerializationPurpose::PortableFile, .contextDir = contextDir};
    subCtx.blobRegistry = blobRegistry.isEmpty() ? nullptr : &blobRegistry;
    subCtx.fileBackedICs = Serialization::fileBackedICs(preamble.metadata);
    subCtx.fallBackOnFailedFiles = s_carriedFiles != nullptr;
    QDataStream elementsStream(&preamble.remainingPayload, QIODevice::ReadOnly);
    elementsStream.setVersion(QDataStream::Qt_5_12);
    QList<QGraphicsItem *> items = Serialization::deserialize(elementsStream, subCtx);

    // See loadFileDirectly()'s itemsGuard for why this nulls connections
    // before qDeleteAll() and why it's a no-op on the success path. Unlike
    // loadFileDirectly() (whose migrateFile() call can throw between items being
    // populated and processLoadedItems() draining them), nothing on this path can
    // currently throw in that window: resetInternalState() only asserts already-
    // guaranteed invariants, and processLoadedItems()'s steps before its drain
    // loop have no throwing path of their own. The
    // Connection-first deletion order below is therefore unreached today — kept
    // for structural symmetry with loadFileDirectly()'s identical-purpose guard,
    // which genuinely needs it.
    auto itemsGuard = qScopeGuard([&items] {
        for (qsizetype i = 0; i < items.size(); ++i) {
            if (items[i] && items[i]->type() == Connection::Type) { // LCOV_EXCL_LINE
                delete items[i]; // LCOV_EXCL_LINE
                items[i] = nullptr; // LCOV_EXCL_LINE
            }
        }
        qDeleteAll(items);
    });

    // Parsing succeeded — now clear old state and apply
    ic.resetInternalState();
    processLoadedItems(ic, items);
    ic.m_previewSource = bytes;
    ic.m_previewContextDir = contextDir;
}

ICLoader::Files ICLoader::recordFilesRead(const std::function<void()> &load)
{
    Files files;
    auto *outer = std::exchange(s_filesRead, &files);
    {
        const auto guard = qScopeGuard([outer] { s_filesRead = outer; });
        load();
    }
    if (outer) {
        outer->insert(files);
    }
    return files;
}

void ICLoader::withCarriedFiles(const Files &files, const std::function<void()> &load)
{
    Files carried = s_carriedFiles ? *s_carriedFiles : Files();
    carried.insert(files);
    const auto *outer = std::exchange(s_carriedFiles, &carried);
    const auto guard = qScopeGuard([outer] { s_carriedFiles = outer; });
    load();
}

void ICLoader::renderPreview(IC &ic)
{
    ic.m_previewPixmap = QPixmap();
    if (!ic.m_loaded) {
        return;
    }

    QByteArray bytes = ic.m_previewSource;
    if (bytes.isEmpty()) {
        QFile file(ic.m_file);
        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }
        bytes = file.readAll();
    }

    // Read as a load reads it, at the same depth, so the ICs nested in it meet the same nesting limit: the original
    // Input/Output elements, which the load replaced with proxy Nodes, are drawn as placed
    ++s_icLoadDepth;
    const auto depthGuard = qScopeGuard([] { --s_icLoadDepth; });

    QList<QGraphicsItem *> items;
    // Connections first: deleting an element first would delete its wires through its ports
    const auto itemsGuard = qScopeGuard([&items] {
        for (auto *&item : items) {
            if (item->type() == Connection::Type) {
                delete item;
                item = nullptr;
            }
        }
        qDeleteAll(items);
    });
    try {
        QDataStream stream(&bytes, QIODevice::ReadOnly);
        auto preamble = Serialization::readPreamble(stream);
        auto blobRegistry = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);

        QHash<quint64, Port *> portMap;
        SerializationContext context = {.portMap = portMap, .version = preamble.version, .purpose = SerializationPurpose::PortableFile, .contextDir = ic.m_previewContextDir};
        context.blobRegistry = blobRegistry.isEmpty() ? nullptr : &blobRegistry;
        context.fileBackedICs = Serialization::fileBackedICs(preamble.metadata);
        context.fallBackOnFailedFiles = true;
        QDataStream elementsStream(&preamble.remainingPayload, QIODevice::ReadOnly);
        elementsStream.setVersion(QDataStream::Qt_5_12);
        // The ICs nested in it are built from the files the load read, where one is gone since
        withCarriedFiles(ic.m_filesRead, [&] { items = Serialization::deserialize(elementsStream, context); });
    } catch (const Pandaception &error) {
        // The definition no longer loads (its file changed, or one it names is gone): no preview
        qCDebug(zero) << "No preview:" << error.what();
        return;
    }

    ICRenderer::generatePreviewPixmap(ic, items);
}

void ICLoader::loadFromBlob(IC &ic, const QByteArray &blob, const QString &contextDir)
{
    qCDebug(zero) << "Loading IC from blob.";

    deserializeAndLoad(ic, blob, contextDir);
    ic.m_file.clear(); // switching to blob-backed, no file association

    qCDebug(zero) << "Finished loading IC from blob.";
}

void ICLoader::loadBoundaryElement(IC &ic, GraphicElement *elm, const bool isInput)
{
    // Each port of a boundary element (input or output) becomes one external pin on the IC.
    // A proxy Node element is inserted as a bridge between the IC's external port and the
    // internal sub-circuit wiring.
    //
    // Input elements:  [IC external input] → Node.input → Node.output → [internal wires]
    // Output elements: [internal wires] → Node.input → Node.output → [IC external output]
    const int portCount = isInput ? elm->outputSize() : elm->inputSize();

    for (int p = 0; p < portCount; ++p) {
        auto *nodeElm = ElementFactory::buildElement(ElementType::Node);
        nodeElm->setPos(elm->pos());
        nodeElm->setLabel(elm->label().isEmpty()
                              ? ElementFactory::typeToText(elm->elementType())
                              : elm->label());

        if (isInput) {
            auto *srcPort = elm->outputPort(p);
            auto *nodeInput = nodeElm->inputPort();
            if (portCount > 1) {
                nodeInput->setName(srcPort->name(), srcPort->sourceName());
            }
            nodeInput->setRequired(elm->elementType() == ElementType::Clock);
            nodeInput->setDefaultStatus(srcPort->status());
            nodeInput->setStatus(srcPort->status());
            ic.m_internalInputs.append(nodeInput);

            // Re-route connections from original output to proxy Node's output
            const auto conns = srcPort->connections();
            for (auto *conn : conns) {
                conn->setStartPort(nodeElm->outputPort());
            }
        } else {
            auto *srcPort = elm->inputPort(p);
            auto *nodeOutput = nodeElm->outputPort();
            if (portCount > 1) {
                nodeOutput->setName(srcPort->name(), srcPort->sourceName());
            }
            ic.m_internalOutputs.append(nodeOutput);

            // Re-route connections from original input to proxy Node's input
            for (auto *conn : srcPort->connections()) {
                conn->setEndPort(nodeElm->inputPort());
            }
        }

        ic.m_internalElements.append(nodeElm);
    }

    // Detach any connections still attached to elm's ports before deleting it. A boundary element's
    // unrouted ports hold no wires, because the load refuses an input element with an input port and
    // an output element with an output port. This loop is a guard for that invariant: drainConnections()
    // in the port destructor would free such a wire while its pointer is still in the items list
    // passed to processLoadedItems(). setEndPort / setStartPort(nullptr) detaches it without deleting it.
    for (int p = 0; p < elm->inputSize(); ++p) {
        const auto conns = elm->inputPort(p)->connections();
        for (auto *c : conns) { c->setEndPort(nullptr); }
    }
    for (int p = 0; p < elm->outputSize(); ++p) {
        const auto conns = elm->outputPort(p)->connections();
        for (auto *c : conns) { c->setStartPort(nullptr); }
    }

    delete elm;
}

void ICLoader::loadBoundaryPorts(IC &ic, const bool isInput, const QVector<QString> &labels, const QVector<QString> &sourceLabels)
{
    const auto &internalPorts = isInput ? ic.m_internalInputs : ic.m_internalOutputs;
    const int count = static_cast<int>(internalPorts.size());

    // Lock port count to exactly the number found in the sub-circuit file;
    // min == max == actual count prevents the user from adding/removing IC ports
    if (isInput) {
        ic.setMaxInputSize(count);
        ic.setMinInputSize(count);
        ic.setInputSize(count);
    } else {
        ic.setMaxOutputSize(count);
        ic.setMinOutputSize(count);
        ic.setOutputSize(count);
    }

    for (int i = 0; i < count; ++i) {
        if (isInput) {
            auto *port = ic.inputPort(i);
            port->setName(labels.at(i), sourceLabels.at(i));
            // Mirror required/default-status from the sub-circuit's input elements so that
            // unconnected optional inputs (e.g. enable lines) don't flag the IC as invalid
            port->setRequired(internalPorts.at(i)->isRequired());
            port->setDefaultStatus(internalPorts.at(i)->status());
            port->setStatus(internalPorts.at(i)->status());
        } else {
            ic.outputPort(i)->setName(labels.at(i), sourceLabels.at(i));
        }
    }

    qCDebug(three) << "IC" << ic.m_file << "->" << (isInput ? "Inputs" : "Outputs")
                    << "min:" << (isInput ? ic.minInputSize() : ic.minOutputSize())
                    << "max:" << (isInput ? ic.maxInputSize() : ic.maxOutputSize())
                    << "current:" << (isInput ? ic.inputSize() : ic.outputSize());
}

IC::PortMetadata ICLoader::buildPortMetadata(const QVector<GraphicElement *> &elements)
{
    IC::PortMetadata meta;
    QVector<Port *> inputPorts, outputPorts;

    for (auto *elm : elements) {
        if (elm->elementGroup() == ElementGroup::Input) {
            for (auto *port : elm->outputs()) { inputPorts.append(port); }
        } else if (elm->elementGroup() == ElementGroup::Output) {
            for (auto *port : elm->inputs()) { outputPorts.append(port); }
        }
    }

    sortPorts(inputPorts);
    sortPorts(outputPorts);

    meta.inputCount = static_cast<int>(inputPorts.size());
    meta.outputCount = static_cast<int>(outputPorts.size());

    QVector<QString> inLabels(inputPorts.size());
    QVector<QString> outLabels(outputPorts.size());
    // The header names the pins as they are shown; naming them in the source language changes the file format.
    QVector<QString> inSourceLabels(inputPorts.size());
    QVector<QString> outSourceLabels(outputPorts.size());
    buildPortLabels(inputPorts, inLabels, inSourceLabels);
    buildPortLabels(outputPorts, outLabels, outSourceLabels);

    meta.inputLabels = QStringList(inLabels.begin(), inLabels.end());
    meta.outputLabels = QStringList(outLabels.begin(), outLabels.end());

    return meta;
}
