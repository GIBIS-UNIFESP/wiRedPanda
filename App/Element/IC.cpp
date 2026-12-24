// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/IC.h"

#include <algorithm>
#include <utility>

#include <QDataStream>
#include <QFileInfo>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QStyleOptionGraphicsItem>

#include "App/Core/Common.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/Element/ICLoader.h"
#include "App/Element/ICRenderer.h"
#include "App/Element/ICSimulation.h"
#include "App/IO/ExternalFilePath.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Scene/Scene.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

template<>
struct ElementInfo<IC> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::IC,
        .group = ElementGroup::IC,
        .hasLabel = true,
    };
    static_assert(validate(constraints));

    static ElementTypeDescriptor describe()
    {
        auto descriptor = descriptorFromConstraints(constraints);
        descriptor.kernel = KernelKind::Instance;
        descriptor.pixmapPath = []{ return QString(); };
        descriptor.titleText = QT_TRANSLATE_NOOP("IC", "INTEGRATED CIRCUIT");
        descriptor.translatedName = QT_TRANSLATE_NOOP("IC", "IC");
        descriptor.trContext = "IC";
        descriptor.defaultAppearances = QStringList();
        return descriptor;
    }

    static inline const bool registered = []() {
        ElementTypeDescriptor::add(describe());
        ElementFactory::registerCreator(constraints.type, [] { return new IC(); });
        return true;
    }();
};

IC::IC(QGraphicsItem *parent)
    : Element(ElementType::IC, parent)
{
    // ICs display their label vertically alongside the chip body, matching the physical
    // convention of reading IC labels along the side of a physical DIP package
    m_label->setRotation(90);

    // Enable hover events so the preview popup can be shown/hidden
    setAcceptHoverEvents(true);
}

IC::~IC()
{
    // No popup teardown needed here: ICPreviewPopup tracks the pending IC through a
    // QPointer that auto-nulls on our destruction (and executeShow() guards on it), so a
    // pending/showing preview can never dereference a deleted IC. Emitting a signal from a
    // destructor is unsafe — Qt asserts "class destructor may have already run".
    qDeleteAll(m_internalConnections);
    qDeleteAll(m_internalElements);
}

QStringList IC::externalFiles() const
{
    QStringList result;
    if (!isEmbedded() && !m_file.isEmpty()) {
        result.append(m_file);
    }
    result.append(m_filesInside);
    return result;
} // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned QStringList, never reached after the return above.

void IC::save(QDataStream &stream, SerializationOptions options) const
{
    Element::save(stream, options);

    QMap<QString, QVariant> map;

    if (isEmbedded()) {
        map.insert("name", m_blobName);
    } else if (!m_file.isEmpty()) {
        map.insert("name", ExternalFilePath::forWriting(m_file, options.purpose));
    }

    // A snapshot carries the IC files the circuit read, so its restore loads one deleted since; a file never does
    if ((options.purpose == SerializationPurpose::InMemorySnapshot) && !m_filesRead.isEmpty()) {
        QByteArray files;
        QDataStream filesStream(&files, QIODevice::WriteOnly);
        filesStream.setVersion(QDataStream::Qt_5_12);
        filesStream << m_filesRead;
        map.insert("files", files);
    }

    stream << map;
}

void IC::loadState(QDataStream &stream, SerializationContext &context)
{
    // The pins of the circuit this IC has, each with its source-language name, which a record does not hold
    using PinNames = QList<std::pair<QString, QString>>;
    const auto pinNames = [](const auto &ports) {
        PinNames names;
        for (const auto *port : ports) {
            names.append({port->name(), port->sourceName()});
        }
        return names;
    };
    const PinNames inputNames = pinNames(inputs());
    const PinNames outputNames = pinNames(outputs());

    Element::loadState(stream, context);

    // The circuit can be kept only where the record describes its pins: one of another circuit, or in another language,
    // has set this IC's pins to its own. A copy has no circuit whose pins could differ.
    const auto describesPins = [](const auto &ports, const PinNames &names) {
        return std::equal(ports.cbegin(), ports.cend(), names.cbegin(), names.cend(),
                          [](const auto *port, const auto &pin) { return port->name() == pin.first; });
    };
    const bool pinsUnchanged = !m_loaded || (describesPins(inputs(), inputNames) && describesPins(outputs(), outputNames));
    const auto keepCircuit = [&] {
        for (qsizetype i = 0; m_loaded && (i < inputNames.size()); ++i) {
            inputs().at(i)->setName(inputNames.at(i).first, inputNames.at(i).second);
        }
        for (qsizetype i = 0; m_loaded && (i < outputNames.size()); ++i) {
            outputs().at(i)->setName(outputNames.at(i).first, outputNames.at(i).second);
        }
    };

    // Save the portMap keys for each port that Element::loadState() just
    // registered.  Loading the sub-circuit below destroys and recreates all
    // ports, so we must re-register the new ports under the original keys
    // to keep the outer portMap valid for connection deserialization.
    // Old format uses ptr values as keys; new format uses serialIds.  The
    // keys come from the ones Element::loadState() just registered, never
    // from a search of the whole map: it holds every port loaded so far, so a
    // search per IC would make a load quadratic in the circuit's ICs.  A key
    // counts while it still names its port (a later port of the same element
    // listed under the same key takes it over).
    const auto keysStillNaming = [&context](const QList<quint64> &keys, const auto &ports) {
        QVector<quint64> kept;
        for (int i = 0; i < std::min(keys.size(), ports.size()); ++i) {
            if (context.portMap.value(keys.at(i)) == ports.at(i)) {
                kept.append(keys.at(i));
            }
        }
        return kept;
    };
    const QVector<quint64> savedInputKeys = keysStillNaming(context.loadedInputKeys, inputs());
    const QVector<quint64> savedOutputKeys = keysStillNaming(context.loadedOutputKeys, outputs());

    // Old format (V_1_2 to V_4_1): IC file path was written as a plain QString
    if ((VersionInfo::hasLabels(context.version)) && (!VersionInfo::hasQMapFormat(context.version))) {
        m_file = Serialization::readBoundedString(stream);

        // Old files may have stored absolute paths from the original machine; keep only the
        // filename so we can resolve it relative to the current context directory.
        // Normalize backslashes first — QFileInfo::fileName() doesn't treat '\' as a
        // separator on Unix, so a Windows path like "C:\...\sub.panda" would be kept as-is.
        m_file = QFileInfo(QString(m_file).replace('\\', '/')).fileName();

        loadFile(m_file, context.contextDir);
    }

    // New format (V_4_1+): IC data stored in a QMap for extensibility
    if (VersionInfo::hasQMapFormat(context.version)) {
        QMap<QString, QVariant> map = Serialization::readBoundedMetadata(stream);

        const QString name = map.contains("name")     ? map.value("name").toString()
                           : map.contains("fileName") ? map.value("fileName").toString()
                           : map.contains("blobName") ? map.value("blobName").toString()
                                                      : QString();

        if (name.isEmpty()) {
            throw PANDACEPTION("IC load: no IC name present in serialized data");
        }

        const auto loadCircuit = [&] {
            // Resolve: try exact name first (embedded blob names may contain dots),
            // then, in a circuit made self-contained, baseName ("chain_c.panda", whose
            // file it embeds under "chain_c"). An IC the circuit lists as on its file, and
            // one in a snapshot, which names an embedded IC's blob exactly, is on the file:
            // a blob of the same base name is another circuit.
            const QString baseName = QFileInfo(name).baseName();
            const bool exactMatch = context.blobRegistry && context.blobRegistry->contains(name);
            const bool standsForFile = (context.purpose == SerializationPurpose::PortableFile) && !context.fileBackedICs.contains(name);
            const bool baseMatch = !exactMatch && standsForFile && context.blobRegistry && context.blobRegistry->contains(baseName);

            if (exactMatch) {
                const QByteArray blobBytes = context.blobRegistry->value(name);

                // A change pushed as an UpdateCommand (a property change, and its undo and redo) re-serializes
                // and reloads this IC even though neither the blob reference nor its content actually changed. For a
                // large embedded sub-circuit, resetInternalState()+loadFromBlob() below is a full
                // teardown/rebuild of every internal element and connection -- skip it when
                // nothing this IC depends on has moved. Comparing blob bytes (not just the name)
                // is required for correctness: UpdateBlobCommand's undo/redo replaces the
                // registry's bytes under this same name to restore/reapply a sub-circuit edit, and
                // that must still reload.
                const bool blobUnchanged = (m_blobName == name) && (m_loaded || m_circuitAdopted) && pinsUnchanged
                                         && (m_loadedBlobSnapshot == blobBytes);

                m_blobName = name;
                if (blobUnchanged) {
                    keepCircuit();
                } else {
                    loadFromBlob(blobBytes, context.contextDir);
                }
            } else if (baseMatch) {
                m_blobName = baseName;
                loadFromBlob(context.blobRegistry->value(baseName), context.contextDir);
            } else {
                // Don't assign m_file until loadFile() has confirmed name actually resolves to a
                // real file — ICLoader::loadFile() itself sets ic.m_file, but only once validated,
                // so a name that resolves to neither a blob nor a file (e.g. an unrelated rename
                // elsewhere in the registry) throws cleanly without leaving m_file holding a
                // bogus non-path string. An IC whose files hold the bytes it was built from keeps its
                // circuit, as an embedded one does above.
                if (pinsUnchanged && ICLoader::filesUnchanged(*this, name, context.contextDir)) {
                    keepCircuit();
                } else {
                    loadFile(name, context.contextDir);
                }
            }
        };

        if (context.purpose == SerializationPurpose::InMemorySnapshot) {
            // A restore loads the IC files the snapshot carries in place of any deleted since it was taken
            ICLoader::Files carried;
            if (map.contains("files")) {
                QDataStream filesStream(map.value("files").toByteArray());
                filesStream.setVersion(QDataStream::Qt_5_12);
                carried = Serialization::readBoundedBlobMap(filesStream);
            }
            ICLoader::withCarriedFiles(carried, loadCircuit);
        } else {
            loadCircuit();
        }
    }

    // Re-register the new ports in the outer portMap under the original keys
    // so that subsequent connection deserialization can find them.
    //
    // When the embedded sub-circuit declares fewer ports than the outer
    // element header did (malformed/fuzzed input), the leftover keys still
    // resolved to ports that loadFromBlob() destroyed in setPortSize().
    // Evict those stale entries so a later Connection::load() cannot
    // dereference the freed pointer.  Surfaced by libFuzzer.
    for (int i = 0; i < savedInputKeys.size(); ++i) {
        if (i < inputs().size()) {
            context.portMap[savedInputKeys[i]] = inputs()[i];
        } else {
            context.portMap.remove(savedInputKeys[i]);
        }
    }
    for (int i = 0; i < savedOutputKeys.size(); ++i) {
        if (i < outputs().size()) {
            context.portMap[savedOutputKeys[i]] = outputs()[i];
        } else {
            context.portMap.remove(savedOutputKeys[i]);
        }
    }
}

void IC::resetInternalState()
{
    m_internalInputs.clear();
    m_internalOutputs.clear();
    // No setInputSize(0)/setOutputSize(0) here: after the first load,
    // loadBoundaryPorts locks min == max, making those calls silent no-ops —
    // the boundary port counts are re-established by the next load anyway.
    // Clear derived simulation state BEFORE freeing the elements those
    // vectors reference. If we freed first, a simulation tick between the
    // free and the clear (via Application::notify + QMessageBox spinning
    // a nested event loop) would dereference dangling pointers.
    m_sortedInternalElements.clear();
    m_boundaryInputElements.clear();
    m_internalHasFeedback = false;
    qDeleteAll(m_internalConnections);
    m_internalConnections.clear();
    qDeleteAll(m_internalElements);
    m_internalElements.clear();
    // Bug 1 / Bug 3 postcondition: every owned vector must be cleared atomically
    // with its parent. If a future change adds a new internal vector and forgets
    // to clear it here, this assert trips immediately.
    Q_ASSERT(m_internalElements.isEmpty());
    Q_ASSERT(m_sortedInternalElements.isEmpty());
    Q_ASSERT(m_internalConnections.isEmpty());
    Q_ASSERT(m_internalInputs.isEmpty());
    Q_ASSERT(m_internalOutputs.isEmpty());
    Q_ASSERT(m_boundaryInputElements.isEmpty());
}

void IC::adoptLoadedCircuit(const IC &live)
{
    m_blobName = live.m_blobName;
    m_loadedBlobSnapshot = live.m_loadedBlobSnapshot;
    m_file = live.m_file;
    m_filesRead = live.m_filesRead;
    m_circuitAdopted = live.m_loaded;
    m_filesScene = qobject_cast<Scene *>(live.scene());
}

void IC::loadFile(const QString &fileName, const QString &contextDir)
{
    // A definition replaces the ports and the body, and names the file: one change, also when the load throws.
    const ChangeBatch batch(*this, ElementChange::Parameter | ElementChange::Ports);
    m_filesRead = ICLoader::recordFilesRead([&] { ICLoader::loadFile(*this, fileName, contextDir); });
}

void IC::loadFromBlob(const QByteArray &blob, const QString &contextDir)
{
    const ChangeBatch batch(*this, ElementChange::Parameter | ElementChange::Ports);
    m_filesRead = ICLoader::recordFilesRead([&] { ICLoader::loadFromBlob(*this, blob, contextDir); });
    m_loadedBlobSnapshot = blob;
}

void IC::setBlobName(const QString &name)
{
    if (name == m_blobName) {
        return;
    }
    m_blobName = name;
    changed(ElementChange::Parameter);
}

const QPixmap &IC::preview()
{
    if (!m_previewRendered) {
        m_previewRendered = true;
        ICLoader::renderPreview(*this);
    }
    return m_previewPixmap;
}

void IC::loadFromDrop(const QString &fileName, const QString &contextDir)
{
    loadFile(fileName, contextDir);
}

IC::PortMetadata IC::buildPortMetadata(const QVector<Element *> &elements)
{
    return ICLoader::buildPortMetadata(elements);
}

QStringList IC::fileBackedICs(const QVector<Element *> &elements)
{
    QStringList files;
    for (const auto *elm : elements) {
        if (elm->elementType() != ElementType::IC || elm->isEmbedded()) {
            continue;
        }
        const QString file = QFileInfo(static_cast<const IC *>(elm)->file()).fileName();
        if (!file.isEmpty() && !files.contains(file)) {
            files.append(file);
        }
    }
    return files;
}

void IC::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    // Hide the preview popup immediately on double-click so it doesn't overlap the sub-circuit tab
    emit previewCancelRequested(this);
    event->accept();
    emit requestOpenSubCircuit(id(), m_blobName, m_file);
}

// --- Hover preview ---

QString IC::displayName() const
{
    if (!m_blobName.isEmpty()) {
        return m_blobName;
    }
    return m_file.isEmpty() ? QString() : QFileInfo(m_file).fileName();
}

bool IC::isCursorOverPort(const QPointF &localPos) const
{
    const auto ports = allPorts();
    return std::any_of(ports.cbegin(), ports.cend(), [&](const Port *port) {
        return port->contains(mapToItem(port, localPos));
    });
}

void IC::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    // The preview belongs to the IC body only — the ports are child items that
    // don't consume hover events, so the IC also receives them over the pins.
    if (isCursorOverPort(event->pos())) {
        emit previewHideRequested();
        return;
    }

    emit previewRequested(this, event->screenPos());
}

void IC::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    if (isCursorOverPort(event->pos())) {
        emit previewHideRequested();
        return;
    }

    // Over the body: keep tracking the cursor while a show is pending, but
    // re-arm the show when the cursor returns from a port within the same hover.
    // (The "already active" vs. "needs re-arming" distinction is made by whoever
    // drives the popup off this signal — see SceneUiBinder.)
    emit previewMoved(this, event->screenPos());
}

void IC::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event)
    emit previewHideRequested();
}

QRectF IC::measureBoundingRect() const
{
    return renderBodyBounds();
}

void IC::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)
    Q_UNUSED(option)

    if (isSelected()) {
        painter->save();
        painter->setBrush(m_appearance.selectionBrush());
        painter->setPen(QPen(m_appearance.selectionPen(), 0.5, Qt::SolidLine));
        painter->drawRoundedRect(boundingRect(), 5, 5);
        painter->restore();
    }

    // Draw the body as vectors (crisp at any zoom) rather than blitting a fixed-resolution pixmap.
    ICRenderer::drawBody(*this, painter);
}

void IC::initializeSimulation(const bool keepOutputs)
{
    ICSimulation::initialize(*this, keepOutputs);
}

void IC::updateLogic()
{
    ICSimulation::update(*this);
}

void IC::resettleCombinational()
{
    ICSimulation::resettle(*this);
}

void IC::saveSimState(QVector<Status> &out) const
{
    // Same reason resetSimState() recurses: the IC is only structure, but its internal
    // primitives are simulated directly by the flat netlist and hold the sequential state.
    Element::saveSimState(out);
    for (auto *internal : std::as_const(m_internalElements)) {
        if (internal) {
            internal->saveSimState(out);
        }
    }
}

void IC::restoreSimState(const QVector<Status> &in, int &cursor)
{
    Element::restoreSimState(in, cursor);
    for (auto *internal : std::as_const(m_internalElements)) {
        if (internal) {
            internal->restoreSimState(in, cursor);
        }
    }
}

void IC::refresh()
{
}

QString IC::helpText() const
{
    return m_loaded ? QString() : Element::helpText();
}
