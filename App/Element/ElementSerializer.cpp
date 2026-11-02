// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/// \file
/// ElementSerializer: save/load implementation for Element.
/// Split out from Element so persistence is a collaborator (a friend class)
/// rather than a cluster of methods on the element, and to avoid a transitive
/// SerializationContext.h include for the 48+ files that depend on Element.h.

#include "App/Element/ElementSerializer.h"

#include <algorithm>
#include <cmath>
#include <optional>
#include <variant>

#include <QKeySequence>
#include <QMetaType>
#include <QVariant>

#include "App/Core/Common.h"
#include "App/Element/Element.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/IO/ExternalFilePath.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/IO/VersionInfo.h"
#include "App/Wiring/Port.h"

namespace {

/// Per-element port count ceiling enforced when deserializing.  QDataStream's
/// container operator>> reads a 32-bit count and immediately reserve()s that
/// many entries — a malformed/fuzzed stream can specify ~4 billion and OOM
/// the process before any element-level validation runs.  No real circuit
/// has thousands of ports on a single element; 1024 is comfortably above
/// the largest existing IC (8x8 register file, ~80 ports) and well below
/// any threat of memory exhaustion.  Surfaced by libFuzzer.
constexpr quint32 kMaxPortsPerElement = 1024;

} // namespace

// readPortList() and removePortFromMap() are static members (not file-local helpers) so their
// load-error PANDACEPTION throws extract under the GraphicElementSerializer tr context.

QList<QMap<QString, QVariant>> ElementSerializer::readPortList(QDataStream &stream, const char *label)
{
    const QString labelStr = QString::fromUtf8(label);
    quint32 count;
    stream >> count;
    if (stream.status() != QDataStream::Ok) {
        throw PANDACEPTION("Stream error reading %1 count at position %2",
                           labelStr, QString::number(stream.device()->pos()));
    }
    if (count > kMaxPortsPerElement) {
        throw PANDACEPTION("Refusing to read %1 with implausible count %2 (max %3)",
                           labelStr,
                           QString::number(count),
                           QString::number(kMaxPortsPerElement));
    }
    QList<QMap<QString, QVariant>> result;
    result.reserve(static_cast<int>(count));
    for (quint32 i = 0; i < count; ++i) {
        QMap<QString, QVariant> entry = Serialization::readBoundedMetadata(stream);
        if (stream.status() != QDataStream::Ok) {
            throw PANDACEPTION("Stream error reading %1 entry %2 at position %3",
                               labelStr,
                               QString::number(i),
                               QString::number(stream.device()->pos()));
        }
        result.append(std::move(entry));
    }
    return result;
}

void ElementSerializer::removePortFromMap(Port *deletedPort, QHash<quint64, Port *> &portMap)
{
    for (auto it = portMap.begin(); it != portMap.end();) {
        if (it.value() == deletedPort) {
            it = portMap.erase(it);
        } else {
            ++it;
        }
    }
}

// ========== Element entry points (delegate to the serializer) ==========

void Element::save(QDataStream &stream, SerializationOptions options) const
{
    ElementSerializer::save(*this, stream, options);
    ElementSerializer::saveParameters(*this, stream, options);
}

void Element::loadState(QDataStream &stream, SerializationContext &context)
{
    if (VersionInfo::hasQMapFormat(context.version)) {
        applyRecord(readRecord(stream, context), context);
        return;
    }

    // An older format is loaded field by field, the type's own fields after the base ones, as it always was
    ElementSerializer::load(*this, stream, context);
    ElementRecord record;
    record.inputCount = inputSize();
    record.outputCount = outputSize();
    readTrailer(stream, context, record);

    // The type refuses a state it cannot hold, checked before any of the record is applied
    if (m_descriptor.checkLoad) {
        m_descriptor.checkLoad(*this, record.inputCount, record.outputCount);
    }
    applyTrailer(record, context);
    ElementSerializer::loadParameters(*this, stream, context);
}

ElementRecord Element::readRecord(QDataStream &stream, const SerializationContext &context) const
{
    ElementRecord record = ElementSerializer::readRecord(*this, stream);
    readTrailer(stream, context, record);
    ElementSerializer::readParameters(*this, stream, context, record);

    // The type refuses a state it cannot hold, checked on the counts the record gives before anything is applied
    if (m_descriptor.checkLoad) {
        m_descriptor.checkLoad(*this, record.inputCount, record.outputCount);
    }
    return record;
}

void Element::applyRecord(const ElementRecord &record, SerializationContext &context)
{
    const ChangeBatch batch(*this, ElementChange::Placement | ElementChange::Parameter | ElementChange::Label | ElementChange::Ports);
    ElementSerializer::applyRecord(*this, record, context);
    applyTrailer(record, context);
    ElementSerializer::applyParameters(*this, record, context);
}

void Element::readTrailer(QDataStream &stream, const SerializationContext &context, ElementRecord &record) const
{
    Q_UNUSED(stream)
    Q_UNUSED(context)
    Q_UNUSED(record)
}

void Element::applyTrailer(const ElementRecord &record, SerializationContext &context)
{
    Q_UNUSED(record)
    Q_UNUSED(context)
}

// ========== save / load ==========

void ElementSerializer::save(const Element &element, QDataStream &stream, SerializationOptions options)
{
    qCDebug(four) << "Saving element. Type: " << element.translatedName();

    // PortableFile streams elide everything the loader either derives or
    // reconstructs from constructor defaults (fresh elements only — see
    // applyRecord()'s contains() guards). InMemorySnapshot streams write every
    // field unconditionally: they are loaded back into EXISTING live elements
    // (undo, rollback), where a missing key would silently keep the current
    // value instead of restoring the snapshotted one.
    const bool slim = (options.purpose == SerializationPurpose::PortableFile);

    QMap<QString, QVariant> map;
    map.insert("pos", element.pos());
    if (slim) {
        // Ports carry no serialId in slim streams; the loader re-derives them
        // from this id + each port's list position (see Port::makeSerialId()).
        map.insert("id", element.id());
    }
    if (!slim || element.rotation() != 0.0) {
        map.insert("rotation", element.rotation());
    }
    if (!slim || !element.label().isEmpty()) {
        map.insert("label", element.label());
    }
    // min/max port sizes are class metadata, not per-instance state.
    // No longer written; old files that contain these keys are harmlessly
    // ignored on load (the QMap is read as a whole, unused keys are skipped).
    if (!slim || !element.trigger().isEmpty()) {
        map.insert("trigger", element.trigger());
    }
    if (element.isFlippedX()) { map.insert("flippedX", true); }
    if (element.isFlippedY()) { map.insert("flippedY", true); }
    stream << map;

    // -------------------------------------------

    // Port entries. Slim streams write empty maps for non-IC ports: the
    // serialId is derived from the element id above, and the loader ignores
    // non-IC port names anyway (updatePortsProperties() recomputes them at the
    // end of every load; no UI path renames ports). The list itself still
    // carries the port COUNT, which the loader needs to restore port sizes.
    const bool keepNames = !slim || (element.elementType() == ElementType::IC);

    QList<QMap<QString, QVariant>> inputMap;

    for (int i = 0; i < element.m_ports.inputs().size(); ++i) {
        auto *port = element.m_ports.inputs().at(i);
        QMap<QString, QVariant> tempMap;
        if (!slim) {
            // Note: We calculate but don't modify port state (no side effects in save())
            quint64 serialId = Port::makeSerialId(static_cast<quint64>(element.id()), port->globalIndex());
            tempMap.insert("serialId", serialId);
        }
        if (keepNames) {
            tempMap.insert("name", port->name());
        }

        inputMap << tempMap;
    }

    stream << inputMap;

    // -------------------------------------------

    QList<QMap<QString, QVariant>> outputMap;

    for (int i = 0; i < element.m_ports.outputs().size(); ++i) {
        auto *port = element.m_ports.outputs().at(i);
        QMap<QString, QVariant> tempMap;
        if (!slim) {
            // Note: We calculate but don't modify port state (no side effects in save())
            quint64 serialId = Port::makeSerialId(static_cast<quint64>(element.id()), port->globalIndex());
            tempMap.insert("serialId", serialId);
        }
        if (keepNames) {
            tempMap.insert("name", port->name());
        }

        outputMap << tempMap;
    }

    stream << outputMap;

    // -------------------------------------------

    // Appearance entries, each naming its slot by the key the type's descriptor gives it. A slim stream writes only
    // the slots showing a picture of the user's, a resource path standing for the slot's own default, which a load
    // keeps; an in-memory one writes every slot, so a snapshot restores the defaults too. Kept per slot, not gated on
    // usingDefaultAppearance(), which a stale value would make drop a live custom picture. Each entry sits at the
    // position its slot had before slots had keys, empty maps between, so a version that reads the list by position
    // reads each slot it knew as before. Such a version refuses an entry past its type's slots, so every slot has a
    // position (TestElementFactory); one without, a broken invariant, goes after them in a release build.
    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    const QStringList &appearances = element.m_appearance.alternativeAppearances();
    QList<QMap<QString, QVariant>> appearancesMap;
    QList<QMap<QString, QVariant>> unpositioned;

    for (qsizetype slot = 0; (slot < appearances.size()) && (slot < descriptor.appearanceSlots.size()); ++slot) {
        const QString &appearance = appearances.at(slot);
        if (slim && appearance.startsWith(":/")) {
            continue;
        }
        const QString &key = descriptor.appearanceSlots.at(slot).key;
        const QMap<QString, QVariant> entry{
            {"key", key},
            {"skinName", ExternalFilePath::forWriting(appearance, options.purpose)},
        };
        const qsizetype position = descriptor.appearancePosition(key);
        if (position < 0) {
            Q_ASSERT_X(false, "ElementSerializer::save()", "every appearance slot has a position in older files' lists");
            unpositioned << entry;
            continue;
        }
        if (appearancesMap.size() <= position) {
            appearancesMap.resize(position + 1);
        }
        appearancesMap[position] = entry;
    }
    appearancesMap << unpositioned;

    stream << appearancesMap;

    // -------------------------------------------

    qCDebug(four) << "Finished saving element.";
}

void ElementSerializer::load(Element &element, QDataStream &stream, SerializationContext &context)
{
    qCDebug(four) << "Loading element. Type: " << element.translatedName();

    context.loadedInputKeys.clear();
    context.loadedOutputKeys.clear();

    // Files before 4.1 used a flat sequential binary format, read field by field; a keyed QMap (4.1+) goes through
    // readRecord() and applyRecord() instead, from Element::load()
    loadOldFormat(element, stream, context);
    validatePortCounts(element, element.inputSize(), element.outputSize());
    settle(element);
}

void ElementSerializer::settle(Element &element)
{
    qCDebug(four) << "Updating port positions.";
    element.updatePortsProperties();
    // Apply the deserialized angle after ports are positioned so any non-rotatable element
    // can apply its own rotatePorts() path correctly
    element.m_orientation.applyLoadedOrientation();

    qCDebug(four) << "Finished loading element.";
}

// ========== Keyed parameters ==========

namespace ElementSerializerDetail {

/// Returns whether \a schema has a parameter a file keeps.
bool hasKeyed(const QList<ParamSpec> &schema)
{
    return std::any_of(schema.cbegin(), schema.cend(), [](const ParamSpec &spec) { return spec.key != nullptr; });
}

/// Returns \a value as a file holds it.
QVariant toVariant(const ParamValue &value)
{
    return std::visit([](const auto &held) { return QVariant::fromValue(held); }, value);
}

/// Returns \a stored, a file's value, as \a spec's kind: nothing for a number that does not read as one, so the
/// parameter keeps its value; for a flag, a string or a bit array, whatever QVariant converts the value to.
std::optional<ParamValue> fromVariant(const ParamSpec &spec, const QVariant &stored)
{
    bool ok = true;
    switch (spec.defaultValue.index()) {
    case 0: return ParamValue(stored.toBool());
    case 1: {
        const int number = stored.toInt(&ok);
        return ok ? std::optional<ParamValue>(number) : std::nullopt;
    }
    case 2: {
        const double number = stored.toDouble(&ok);
        return ok ? std::optional<ParamValue>(number) : std::nullopt;
    }
    case 3: return ParamValue(stored.toString());
    case 4: return ParamValue(stored.toBitArray());
    case 5: {
        // A key sequence is stored as one, as the trigger is saved, or as its text by a file that held the text
        const bool held = stored.metaType() == QMetaType::fromType<QKeySequence>();
        return ParamValue(held ? stored.value<QKeySequence>() : QKeySequence(stored.toString()));
    }
    default: return std::nullopt;
    }
}

} // namespace ElementSerializerDetail

void ElementSerializer::saveParameters(const Element &element, QDataStream &stream, const SerializationOptions options)
{
    const QList<ParamSpec> &schema = ElementTypeDescriptor::of(element.elementType()).parameters;
    if (!ElementSerializerDetail::hasKeyed(schema)) {
        return;
    }

    // A portable file omits what a fresh element starts with; a snapshot is loaded back into a live element, where a
    // missing key would keep the current value
    const bool slim = (options.purpose == SerializationPurpose::PortableFile);
    QMap<QString, QVariant> map;
    for (const ParamSpec &spec : schema) {
        if (spec.key == nullptr) {
            continue;
        }
        const ParamValue &value = element.parameters().value(spec.id);
        if (spec.fileReference) {
            const QString path = ExternalFilePath::forWriting(std::get<QString>(value), options.purpose);
            if (!slim || !path.startsWith(":/")) {
                map.insert(spec.key, path);
            }
            continue;
        }
        if (!slim || spec.keepsDefault || (value != spec.defaultValue)) {
            map.insert(spec.key, ElementSerializerDetail::toVariant(value));
        }
    }
    stream << map;
}

void ElementSerializer::loadParameters(Element &element, QDataStream &stream, const SerializationContext &context)
{
    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    if (!ElementSerializerDetail::hasKeyed(descriptor.parameters)) {
        return;
    }

    if (context.version < descriptor.mapSince) {
        // A file older than the map holds what readBeforeMap reads, in its place
        if (descriptor.readBeforeMap) {
            descriptor.readBeforeMap(element, stream, context);
        }
        applyLoadedRules(element, descriptor);
        return;
    }

    ElementRecord record;
    readParameters(element, stream, context, record);
    applyParameters(element, record, context);
}

void ElementSerializer::readParameters(const Element &element, QDataStream &stream, const SerializationContext &context,
                                       ElementRecord &record)
{
    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    if (!ElementSerializerDetail::hasKeyed(descriptor.parameters)) {
        return;
    }
    record.keyed = true;

    // A type with readBeforeMap has the default map version, which every keyed-QMap stream meets, so the read below
    // never has to yield to one: a type whose map came later holds nothing for its older files
    if (context.version < descriptor.mapSince) {
        Q_ASSERT(!descriptor.readBeforeMap);
        return;
    }

    record.parameters = Serialization::readBoundedMetadata(stream);
    validateTrailer(stream);
}

void ElementSerializer::applyParameters(Element &element, const ElementRecord &record, const SerializationContext &context)
{
    if (!record.keyed) {
        return;
    }

    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    for (const ParamSpec &spec : descriptor.parameters) {
        if ((spec.key == nullptr) || !record.parameters.contains(spec.key) || (context.version < spec.since)) {
            continue;
        }
        const QVariant &stored = record.parameters.value(spec.key);
        if (spec.fileReference) {
            if (const auto path = ExternalFilePath::forReading(stored.toString(), context.contextDir, context.purpose)) {
                element.setParam(spec.id, *path);
            }
            continue;
        }
        if (const auto value = ElementSerializerDetail::fromVariant(spec, stored)) {
            element.setParam(spec.id, *value);
        }
    }
    if (descriptor.readOlderKeys) {
        descriptor.readOlderKeys(element, record.parameters);
    }

    applyLoadedRules(element, descriptor);
}

void ElementSerializer::applyLoadedRules(Element &element, const ElementTypeDescriptor &descriptor)
{
    // Every load drives an input's levels on its outputs, unchanged ones and those of ports the load added included
    if (descriptor.sourceLevel) {
        element.showSourceLevels();
    }
}

// ========== Old format (pre-4.1) ==========

void ElementSerializer::loadOldFormat(Element &element, QDataStream &stream, SerializationContext &context)
{
    loadPos(element, stream);
    loadRotation(element, stream, context.version);
    /* <Version1.2> */
    loadLabel(element, stream, context.version);
    /* <\Version1.2> */
    /* <Version1.3> */
    loadPortsSize(stream, context.version);
    /* <\Version1.3> */
    /* <Version1.9> */
    loadTrigger(element, stream, context.version);
    /* <\Version4.01> */
    if (VersionInfo::hasUnusedPriority(context.version)) {
        quint64 unusedPriority; stream >> unusedPriority;
    }
    /* <\Version1.9> */
    loadInputPorts(element, stream, context);
    loadOutputPorts(element, stream, context);
    /* <\Version2.7> */
    loadPixmapAppearanceNames(element, stream, context);
}

// ========== New format (4.1+) ==========

ElementRecord ElementSerializer::readRecord(const Element &element, QDataStream &stream)
{
    ElementRecord record;
    record.map = Serialization::readBoundedMetadata(stream);

    // Check stream integrity after reading element properties map
    if (stream.status() != QDataStream::Ok) {
        throw PANDACEPTION("Stream error reading element properties at position %1",
                           QString::number(stream.device()->pos()));
    }

    // Every value that could fail the load is checked here, before any element changes: applyRecord() cannot
    if (record.map.contains("pos")) {
        validateFinitePos(record.map.value("pos").toPointF());
    }

    if (record.map.contains("rotation")) {
        validateFiniteAngle(record.map.value("rotation").toReal());
    }

    record.inputs = readPortList(stream, "input ports");
    record.outputs = readPortList(stream, "output ports");
    record.appearances = readPortList(stream, "appearances");

    // Unreachable: unlike Serialization::readBoundedMetadata() (which silently `break`s out of
    // its per-entry loop on a stream error, leaving a bad status for its caller to notice),
    // readPortList()'s own per-entry loop throws immediately on the same condition -- it can
    // never return normally with a bad stream status for this redundant check to catch.
    if (stream.status() != QDataStream::Ok) { // LCOV_EXCL_LINE
        throw PANDACEPTION("Stream error reading appearances at position %1", // LCOV_EXCL_LINE
                           QString::number(stream.device()->pos())); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE

    // The counts the ports will have once applied: the loaders add and trim them, as applyRecord() does
    record.inputCount = loadedPortCount(element.inputSize(), record.inputs.size(), element.minInputSize());
    record.outputCount = loadedPortCount(element.outputSize(), record.outputs.size(), element.minOutputSize());
    validatePortCounts(element, record.inputCount, record.outputCount);

    // An entry names its slot by key; one written before slots had keys, by its position, which the descriptor reads as
    // the slot it named then. A position past those is refused, as a corrupt stream; a key the type has no slot for, one
    // dropped since or one a newer version added, is skipped. Resolved here, so applyRecord() cannot fail on it.
    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    for (qsizetype position = 0; position < record.appearances.size(); ++position) {
        const QMap<QString, QVariant> &entry = record.appearances.at(position);
        QString key;
        if (const auto saved = entry.constFind("key"); saved != entry.cend()) {
            key = saved->toString();
        } else if (const std::optional<QString> named = descriptor.appearanceKeyAt(position)) {
            key = *named;
        } else {
            throw PANDACEPTION("Appearance index %1 out of range (size=%2) — stream may be corrupt",
                               QString::number(position),
                               QString::number(element.m_appearance.alternativeAppearances().size()));
        }
        record.appearanceSlots << descriptor.appearanceSlot(key);
    }

    return record;
}

void ElementSerializer::applyRecord(Element &element, const ElementRecord &record, SerializationContext &context)
{
    const QMap<QString, QVariant> &map = record.map;

    // The position and the rotation were checked by readRecord()
    if (map.contains("pos")) {
        element.setPos(map.value("pos").toPointF());
    }

    if (map.contains("rotation")) {
        element.m_orientation.setAngleRaw(map.value("rotation").toReal());
    }

    if (map.contains("label")) {
        element.setLabel(map.value("label").toString());
    }

    // min/max port sizes are class metadata — ignore any stale saved values.
    // The actual port count is restored from the serialized port lists below.

    // -------------------------------------------

    if (map.contains("trigger")) {
        // save() writes the key sequence itself: read back through its text, one whose text does not parse back
        // (Qt::Key_unknown's is empty) would be lost
        const QVariant trigger = map.value("trigger");
        element.setTrigger((trigger.metaType() == QMetaType::fromType<QKeySequence>()) ? trigger.value<QKeySequence>()
                                                                                      : QKeySequence(trigger.toString()));
    }

    element.m_orientation.setFlippedXRaw(map.value("flippedX", false).toBool());
    element.m_orientation.setFlippedYRaw(map.value("flippedY", false).toBool());

    // Slim PortableFile streams store one "id" per element instead of a
    // serialId per port; the loops below re-derive each port's serialId from
    // it, mirroring what Port::makeSerialId() produced at save time. Converted
    // via toLongLong-then-cast so a negative id round-trips to the exact same
    // quint64 the save side computed with static_cast<quint64>(element.id()).
    const bool hasSavedId = map.contains("id");
    const quint64 savedId = static_cast<quint64>(map.value("id").toLongLong());

    // -------------------------------------------

    const QList<QMap<QString, QVariant>> &inputMap = record.inputs;

    int port = 0;

    for (const auto &input : std::as_const(inputMap)) {
        const QString name = input.value("name").toString();

        // Three shapes, newest first: explicit serialId (V4.4 through fat
        // Rev100, and every InMemorySnapshot), derivable element id (slim
        // Rev100), legacy neither (V4.1.9-V4.3, which carry "ptr" keys).
        quint64 serialId;
        if (input.contains("serialId")) {
            serialId = input.value("serialId").toULongLong();
        } else if (hasSavedId) {
            // Inputs' globalIndex() is their list position.
            serialId = Port::makeSerialId(savedId, port);
        } else {
            // Old format fallback: use context.nextLocalId as element basis so that
            // serialIds remain unique even when element IDs are -1 (unassigned).
            serialId = Port::makeSerialId(static_cast<quint64>(context.nextLocalId), port);
        }

        if (port < element.m_ports.inputs().size()) {
            quint64 oldPtr = input.value("ptr").toULongLong();
            // Map old pointer IDs to new serial IDs for backwards compatibility
            if (oldPtr != 0) {
                context.oldPtrToSerialId[oldPtr] = serialId;
            }

            if (element.elementType() == ElementType::IC) {
                element.m_ports.inputs().value(port)->setName(name);
            }
        } else {
            quint64 oldPtr = input.value("ptr").toULongLong();
            element.m_ports.addPort(name, false);
            // Map old pointer IDs to new serial IDs for backwards compatibility
            if (oldPtr != 0) {
                context.oldPtrToSerialId[oldPtr] = serialId;
            }
        }

        context.portMap[serialId] = element.m_ports.inputs().value(port);
        context.loadedInputKeys.append(serialId);

        ++port;
    }

    removeSurplusInputs(element, static_cast<quint64>(inputMap.size()), context);

    // -------------------------------------------

    const QList<QMap<QString, QVariant>> &outputMap = record.outputs;

    port = 0;

    for (const auto &output : std::as_const(outputMap)) {
        const QString name = output.value("name").toString();

        // Same three shapes as the input loop above.
        quint64 serialId;
        if (output.contains("serialId")) {
            serialId = output.value("serialId").toULongLong();
        } else if (hasSavedId) {
            // Outputs' globalIndex() is inputCount + list position; use the
            // file's own input count so derivation matches what save computed.
            serialId = Port::makeSerialId(savedId, static_cast<int>(inputMap.size()) + port);
        } else {
            // Old format fallback: use context.nextLocalId as element basis so that
            // serialIds remain unique even when element IDs are -1 (unassigned).
            serialId = Port::makeSerialId(static_cast<quint64>(context.nextLocalId), static_cast<int>(element.m_ports.inputs().size()) + port);
        }

        if (port < element.m_ports.outputs().size()) {
            quint64 oldPtr = output.value("ptr").toULongLong();
            // Map old pointer IDs to new serial IDs for backwards compatibility
            if (oldPtr != 0) {
                context.oldPtrToSerialId[oldPtr] = serialId;
            }

            if (element.elementType() == ElementType::IC) {
                element.m_ports.outputs().value(port)->setName(name);
            }
        } else {
            quint64 oldPtr = output.value("ptr").toULongLong();
            element.m_ports.addPort(name, true);
            // Map old pointer IDs to new serial IDs for backwards compatibility
            if (oldPtr != 0) {
                context.oldPtrToSerialId[oldPtr] = serialId;
            }
        }

        context.portMap[serialId] = element.m_ports.outputs().value(port);
        context.loadedOutputKeys.append(serialId);

        ++port;
    }

    removeSurplusOutputs(element, static_cast<quint64>(outputMap.size()), context);

    // -------------------------------------------

    const QList<QMap<QString, QVariant>> &appearancesMap = record.appearances;

    for (qsizetype position = 0; position < appearancesMap.size(); ++position) {
        const QMap<QString, QVariant> &entry = appearancesMap.at(position);
        const int index = record.appearanceSlots.at(position);
        const QString name = entry.value("skinName").toString();

        // A slim stream's empty map holds a position between custom slots; the slot keeps its default. Checked before
        // forReading(), which for PortableFile resolves "" to "" (not nullopt) and would clobber the slot.
        if ((index < 0) || name.isEmpty()) {
            continue;
        }

        // A resource path stands for the slot's built-in appearance: a snapshot restores the slot's default, as a file
        // leaves the slot at it
        if ((context.purpose == SerializationPurpose::InMemorySnapshot) && name.startsWith(":/")) {
            element.m_appearance.setAlternativeAppearanceAt(index, element.m_appearance.defaultAppearances().value(index, name));
            continue;
        }

        if (const auto resolved = ExternalFilePath::forReading(name, context.contextDir, context.purpose)) {
            element.m_appearance.setAlternativeAppearanceAt(index, *resolved);
        }
    }

    // If all alternative appearance slots still match the defaults, the user never
    // applied a custom appearance — record that so the "Reset to default" action works.
    element.m_appearance.recomputeUsingDefault();

    element.m_appearance.appearanceChanged();
    element.refresh();

    // Advance the per-element counter so that the next element's fallback serialIds
    // use a different base (only relevant for V4.1.9–V4.3 files lacking serialId keys).
    ++context.nextLocalId;

    settle(element);
}

// ========== Property loading helpers (old format) ==========

// validateFinitePos() is a static member (not a file-local helper) so its load-error
// PANDACEPTION throw extracts under the GraphicElementSerializer tr context.

/// Rejects a non-finite (NaN / ±inf) element position read from a crafted file.
/// A non-finite position makes the item's scene transform — and any bounding rect
/// computed from it — non-finite, tripping the qSaturateRound assertion in
/// QSizeF::toSize() and aborting the process.  Surfaced by libFuzzer (fuzz_ic_file).
void ElementSerializer::validateFinitePos(const QPointF &pos)
{
    if (!std::isfinite(pos.x()) || !std::isfinite(pos.y())) {
        throw PANDACEPTION("Non-finite element position — stream may be corrupt");
    }
}

void ElementSerializer::loadPos(Element &element, QDataStream &stream)
{
    QPointF pos; stream >> pos;
    validateFinitePos(pos);
    element.setPos(pos);
}

/// Rejects a non-finite (NaN / ±inf) element rotation read from a crafted file.
/// setAngleRaw(NaN) makes the item's scene transform NaN, so its bounding rect
/// is NaN and trips the same qSaturateRound assertion as a non-finite position
/// does.  Surfaced by libFuzzer (fuzz_ic_file).
void ElementSerializer::validateFiniteAngle(const qreal angle)
{
    if (!std::isfinite(angle)) {
        throw PANDACEPTION("Non-finite element rotation — stream may be corrupt");
    }
}

/// Rejects a port count above the element type's maximum. The port loaders add every port a
/// file lists and trim only down to the minimum, while element code indexes its ports within
/// the bounds: a truth table's key holds exactly the maximum rows and columns, so one more input
/// reads past it when simulated. An IC is exempt: its bounds and ports come from its definition,
/// which IC::loadState() reads after this.
void ElementSerializer::validatePortCounts(const Element &element, const int inputCount, const int outputCount)
{
    if (element.elementType() == ElementType::IC) {
        return;
    }

    if (inputCount > element.maxInputSize()) {
        throw PANDACEPTION("%1 with %2 input ports, above its maximum of %3 — stream may be corrupt",
                           element.translatedName(),
                           QString::number(inputCount),
                           QString::number(element.maxInputSize()));
    }

    if (outputCount > element.maxOutputSize()) {
        throw PANDACEPTION("%1 with %2 output ports, above its maximum of %3 — stream may be corrupt",
                           element.translatedName(),
                           QString::number(outputCount),
                           QString::number(element.maxOutputSize()));
    }
}

/// Rejects a record whose type-specific fields were cut short. readBoundedMetadata() stops at the end of the stream
/// without reporting it, so the stream's status is the only sign that a snapshot cut inside them was read.
void ElementSerializer::validateTrailer(const QDataStream &stream)
{
    if (stream.status() != QDataStream::Ok) {
        throw PANDACEPTION("Stream error reading parameters at position %1",
                           QString::number(stream.device()->pos()));
    }
}

void ElementSerializer::loadRotation(Element &element, QDataStream &stream, const QVersionNumber &version)
{
    qreal angle; stream >> angle;
    validateFiniteAngle(angle);
    element.m_orientation.setAngleRaw(angle);

    // In versions before 4.1 the coordinate system for inputs and outputs was
    // rotated 90° relative to the current convention.  Apply a compensating offset
    // so old files render correctly without migrating every saved angle.
    if (!VersionInfo::hasQMapFormat(version)) {
        if ((element.elementGroup() == ElementGroup::Input) || (element.elementGroup() == ElementGroup::StaticInput)) {
            element.m_orientation.setAngleRaw(element.m_orientation.angle() + 90);
        }

        if ((element.elementGroup() == ElementGroup::Output) || (element.elementGroup() == ElementGroup::IC) || (element.elementGroup() == ElementGroup::Gate)) {
            // Displays and Node never had the old convention applied, so skip them.
            if ((element.elementType() == ElementType::Display7) || (element.elementType() == ElementType::Display14) || (element.elementType() == ElementType::Display16) || (element.elementType() == ElementType::Node)) {
                return;
            }

            element.m_orientation.setAngleRaw(element.m_orientation.angle() - 90);
        }
    }
}

void ElementSerializer::loadLabel(Element &element, QDataStream &stream, const QVersionNumber &version)
{
    if (VersionInfo::hasLabels(version)) {
        element.setLabel(Serialization::readBoundedString(stream));
    }
}

void ElementSerializer::loadPortsSize(QDataStream &stream, const QVersionNumber &version)
{
    if (VersionInfo::hasPortSizes(version)) {
        // Drain the 4 saved values to advance the stream position.
        // min/max port sizes are class metadata — the compiled-in values are authoritative.
        quint64 unused; stream >> unused; stream >> unused; stream >> unused; stream >> unused;
    }
}

void ElementSerializer::loadTrigger(Element &element, QDataStream &stream, const QVersionNumber &version)
{
    if (VersionInfo::hasTrigger(version)) {
        const QKeySequence trigger = Serialization::readBoundedKeySequence(stream);
        element.setTrigger(trigger);
    }
}

// ========== Port loading (old format) ==========

void ElementSerializer::loadInputPorts(Element &element, QDataStream &stream, SerializationContext &context)
{
    qCDebug(four) << "Loading input ports.";
    quint64 inputSize; stream >> inputSize;
    if (inputSize > kMaxPortsPerElement) {
        throw PANDACEPTION("Refusing old-format input port list with implausible count %1 (max %2)",
                           QString::number(inputSize),
                           QString::number(kMaxPortsPerElement));
    }

    for (size_t port = 0; port < inputSize; ++port) {
        loadInputPort(element, stream, context, static_cast<int>(port));
    }

    removeSurplusInputs(element, inputSize, context);
}

void ElementSerializer::loadInputPort(Element &element, QDataStream &stream, SerializationContext &context, const int port)
{
    quint64 ptr;  stream >> ptr;
    const QString name = Serialization::readBoundedString(stream);
    int flags;    stream >> flags;

    if (port < element.m_ports.inputs().size()) {
        if (element.elementType() == ElementType::IC) {
            element.m_ports.inputs().value(port)->setName(name);
        }
    } else {
        element.m_ports.addPort(name, false);
    }

    context.portMap[ptr] = element.m_ports.inputs().value(port);
    context.loadedInputKeys.append(ptr);
}

void ElementSerializer::loadOutputPorts(Element &element, QDataStream &stream, SerializationContext &context)
{
    qCDebug(four) << "Loading output ports.";
    quint64 outputSize; stream >> outputSize;
    if (outputSize > kMaxPortsPerElement) {
        throw PANDACEPTION("Refusing old-format output port list with implausible count %1 (max %2)",
                           QString::number(outputSize),
                           QString::number(kMaxPortsPerElement));
    }

    for (size_t port = 0; port < outputSize; ++port) {
        loadOutputPort(element, stream, context, static_cast<int>(port));
    }

    removeSurplusOutputs(element, outputSize, context);
}

void ElementSerializer::loadOutputPort(Element &element, QDataStream &stream, SerializationContext &context, const int port)
{
    quint64 ptr;  stream >> ptr;
    const QString name = Serialization::readBoundedString(stream);
    int flags;    stream >> flags;

    if (port < element.m_ports.outputs().size()) {
        if (element.elementType() == ElementType::IC) {
            element.m_ports.outputs().value(port)->setName(name);
        }
    } else {
        element.m_ports.addPort(name, true);
    }

    context.portMap[ptr] = element.m_ports.outputs().value(port);
    context.loadedOutputKeys.append(ptr);
}

// ========== Surplus port removal ==========

void ElementSerializer::removeSurplusInputs(Element &element, const quint64 inputSize_, SerializationContext &context)
{
    // The element may have been constructed with more ports than are stored in the file
    // (e.g. default constructor creates minInputSize ports).  Trim the excess from the end,
    // but never go below minInputSize to avoid leaving an unusable element.
    while ((element.inputSize() > static_cast<int>(inputSize_)) && (inputSize_ >= static_cast<quint64>(element.minInputSize()))) {
        // Remove from the vector before deleting: a reentrant access during deserialization
        // must never observe a dangling pointer still present in m_ports.
        auto *deletedPort = element.m_ports.takeLastInput();
        removePortFromMap(deletedPort, context.portMap);
        delete deletedPort;
    }
}

void ElementSerializer::removeSurplusOutputs(Element &element, const quint64 outputSize_, SerializationContext &context)
{
    // Same trimming logic as removeSurplusInputs, applied to output ports
    while ((element.outputSize() > static_cast<int>(outputSize_)) && (outputSize_ >= static_cast<quint64>(element.minOutputSize()))) {
        // Remove from the vector before deleting: a reentrant access during deserialization
        // must never observe a dangling pointer still present in m_ports.
        auto *deletedPort = element.m_ports.takeLastOutput();
        removePortFromMap(deletedPort, context.portMap);
        delete deletedPort;
    }
}

// ========== Appearance loading ==========

void ElementSerializer::loadPixmapAppearanceNames(Element &element, QDataStream &stream, SerializationContext &context)
{
    if (VersionInfo::hasAppearanceNames(context.version)) {
        qCDebug(four) << "Loading pixmap appearance names.";
        quint64 outputSize; stream >> outputSize;
        if (outputSize > kMaxPortsPerElement) {
            throw PANDACEPTION("Refusing old-format appearance list with implausible count %1 (max %2)",
                               QString::number(outputSize),
                               QString::number(kMaxPortsPerElement));
        }

        if (element.elementType() == ElementType::IC) {
            // IC paints itself procedurally and has no appearance slots.
            // Drain the saved appearance names from old file formats to keep the stream position valid.
            for (quint64 i = 0; i < outputSize; ++i) {
                Serialization::readBoundedString(stream); // drain appearance name
            }
            return;
        }

        for (size_t i = 0; i < outputSize; ++i) {
            loadPixmapAppearanceName(element, stream, static_cast<int>(i), context);
        }

        element.m_appearance.recomputeUsingDefault();

        element.m_appearance.appearanceChanged();
        element.refresh();
    }
}

void ElementSerializer::loadPixmapAppearanceName(Element &element, QDataStream &stream, const int position, const SerializationContext &context)
{
    const QString name = Serialization::readBoundedString(stream);

    // The name at each position is the slot's the descriptor reads that position as; a slot dropped since is skipped
    const ElementTypeDescriptor &descriptor = ElementTypeDescriptor::of(element.elementType());
    const std::optional<QString> key = descriptor.appearanceKeyAt(position);
    if (!key) {
        throw PANDACEPTION("Appearance index %1 out of range (size=%2) for appearance name \"%3\" — stream may be corrupt",
                           QString::number(position), QString::number(element.m_appearance.alternativeAppearances().size()), name);
    }
    const int index = descriptor.appearanceSlot(*key);
    if (index < 0) {
        return;
    }

    if (const auto resolved = ExternalFilePath::forReading(name, context.contextDir, context.purpose)) {
        element.m_appearance.setAlternativeAppearanceAt(index, *resolved);
    }
}
