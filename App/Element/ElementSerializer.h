// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief ElementSerializer: reads/writes an Element to a versioned QDataStream.
 */

#pragma once

#include <QCoreApplication>
#include <QHash>
#include <QList>
#include <QMap>
#include <QString>
#include <QtGlobal>
#include <QVariant>

class Element;
struct ElementRecord;
class Port;
class QDataStream;
class QPointF;
class QVersionNumber;
struct SerializationContext;
struct SerializationOptions;

/**
 * \class ElementSerializer
 * \brief Serializes an Element to/from a versioned QDataStream.
 *
 * \details Extracted from Element so persistence is a collaborator rather than a
 * cluster of methods on the element itself. A friend of Element, it reaches the
 * element's ports/orientation/appearance/context-directory state through that friendship.
 * The element keeps thin virtual save()/load() entry points that delegate here; a type's own
 * fields are its keyed parameters, saved and loaded by its schema (ElementTypeDescriptor). All
 * methods are static and take the element explicitly; no serializer instance state is needed.
 */
class ElementSerializer
{
    // tr context for the load-error PANDACEPTION throws. lupdate extracts the plain
    // PANDACEPTION(...) calls below under the "GraphicElementSerializer" context (the
    // tr+=PANDACEPTION alias resolves via this class scope); PANDACEPTION_WITH_CONTEXT needs its
    // message marked at each site (see Common.h).
    Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer)

    // Test-only seam: several load-error throws (truncated-stream / implausible-count guards)
    // are private helpers one level below the public load() entry point. Precisely truncating a
    // full element stream at the exact byte offset each one needs is far more fragile than
    // calling the helper directly with a minimal hand-built stream.
    friend class TestElementSerializer;

public:
    /// Writes \a element to \a stream (current keyed-QMap format).
    static void save(const Element &element, QDataStream &stream, SerializationOptions options);

    /// Reads \a element's base fields from \a stream, in a format before the keyed QMap (4.1): flat and sequential, so
    /// each field is set as it is read.
    static void loadOldFormat(Element &element, QDataStream &stream, SerializationContext &context);

    /// Reads \a element's base fields from \a stream, in the keyed-QMap format (4.1 on), checks each, and changes nothing.
    static ElementRecord readRecord(const Element &element, QDataStream &stream);

    /// Rejects a record the end of \a stream cut short, once all its fields are read.
    static void validateRead(const QDataStream &stream);

    /// Sets \a element's base fields from \a record, which readRecord() checked: it reads nothing and cannot fail.
    static void applyRecord(Element &element, const ElementRecord &record, SerializationContext &context);

    /**
     * \brief Writes \a element's keyed parameters as a map after the base fields, when its type has any.
     * \details A snapshot writes every key; a portable file omits a default its spec does not keep, and a file
     * reference to a resource.
     */
    static void saveParameters(const Element &element, QDataStream &stream, SerializationOptions options);

    /// Reads \a element's keyed parameters from \a stream into \a record, in the keyed-QMap format (4.1 on), and changes
    /// nothing. A type without any, or a file older than the type's map (ElementTypeDescriptor::mapSince), has none.
    static void readParameters(const Element &element, QDataStream &stream, const SerializationContext &context,
                               ElementRecord &record);

    /**
     * \brief Sets \a element's keyed parameters from \a record, each through Element::setParam().
     * \details A key is read from the version its spec means something, as its spec's kind: a number that does not
     * read as one keeps the element's value; a flag, a string and a bit array are what QVariant converts the value to.
     * The descriptor's readOlderKeys follows; then an input the user operates (a type with a sourceLevel) shows its
     * levels on its outputs (Element::showSourceLevels()).
     */
    static void applyParameters(Element &element, const ElementRecord &record, const SerializationContext &context);

    /// Reads and sets \a element's parameters as a format before the keyed QMap (4.1) holds them, by its descriptor's
    /// readBeforeMap; an input the user operates then shows its levels, as above.
    static void loadParametersBeforeMap(Element &element, QDataStream &stream, const SerializationContext &context);

private:
    /// Brings \a element's ports and orientation up to date once its fields are set, as every load ends.
    static void settle(Element &element);

    /// Rejects a non-finite (NaN / ±inf) element position read from a crafted file
    /// (fuzz-hardening) — see the .cpp for why this must abort load rather than proceed.
    static void validateFinitePos(const QPointF &pos);

    /// Rejects a non-finite (NaN / ±inf) element rotation read from a crafted file
    /// (fuzz-hardening) — see the .cpp for why this must abort load rather than proceed.
    static void validateFiniteAngle(qreal angle);

    /// Rejects a port count above the element type's maximum, which no save writes
    /// (fuzz-hardening) — see the .cpp for why this must abort load rather than proceed.
    static void validatePortCounts(const Element &element, int inputCount, int outputCount);

    static void loadPos(Element &element, QDataStream &stream);
    static void loadRotation(Element &element, QDataStream &stream, const QVersionNumber &version);
    static void loadLabel(Element &element, QDataStream &stream, const QVersionNumber &version);
    static void loadPortsSize(QDataStream &stream, const QVersionNumber &version);
    static void loadTrigger(Element &element, QDataStream &stream, const QVersionNumber &version);

    static void loadInputPorts(Element &element, QDataStream &stream, SerializationContext &context);
    static void loadInputPort(Element &element, QDataStream &stream, SerializationContext &context, int port);
    static void loadOutputPorts(Element &element, QDataStream &stream, SerializationContext &context);
    static void loadOutputPort(Element &element, QDataStream &stream, SerializationContext &context, int port);

    static void removeSurplusInputs(Element &element, quint64 inputSize_, SerializationContext &context);
    static void removeSurplusOutputs(Element &element, quint64 outputSize_, SerializationContext &context);

    static void loadPixmapAppearanceNames(Element &element, QDataStream &stream, SerializationContext &context);
    static void loadPixmapAppearanceName(Element &element, QDataStream &stream, int position, const SerializationContext &context);

    /// Reads a `QList<QMap<QString, QVariant>>` from \a stream, rejecting implausible counts up
    /// front (fuzz-hardening). A member (not a file-local helper) so its load-error throws extract
    /// under this class's tr context.
    static QList<QMap<QString, QVariant>> readPortList(QDataStream &stream, const char *label);

    /// Erases \a deletedPort's serial-ID entry from \a portMap during deserialization.
    static void removePortFromMap(Port *deletedPort, QHash<quint64, Port *> &portMap);
};
