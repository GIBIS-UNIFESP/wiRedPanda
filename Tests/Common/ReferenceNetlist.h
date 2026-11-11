// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>

#include <QByteArray>
#include <QHash>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVector>

#include "App/Core/Enums.h"

class Element;
class Port;
class Scene;
class WorkSpace;

/// How an input's driver resolves: a computing element's output, the port's default, Unknown for a loop of aliases with
/// no node in it or a receiver with no transmitter, or Error for a net with two drivers.
enum class NetKind { Slot, Default, Unknown, Error };

/// The driver of one input, after the aliases are followed.
struct NetDriver
{
    NetKind kind = NetKind::Unknown;
    const Element *element = nullptr; ///< Slot: the computing element that drives the input.
    int port = -1;                    ///< Slot: that element's output index.
    Status status = Status::Unknown;  ///< Default: the port's default, or what an unconnected IC input reads (§2.13).
};

/**
 * \brief The reference's reading of a circuit's wiring: each input's driver, with junctions, transmitters, receivers
 * and IC boundaries followed to the computing element that drives it.
 * \details Written to be read, not to be fast. It reads the elements and their wires directly, in one place, so no
 * other reader of the circuit can share an error with it. Aliases are junctions (a buffer with no wireless mode), a
 * transmitter, and a receiver, which reads its scope's transmitter's driver; a transmitter or a receiver with an empty
 * label is on no channel, so such a receiver reads Unknown, as one with no transmitter does. Two wires into one input, a
 * label on more than one transmitter in one scope, and a receiver that a wire also reaches are nets with two drivers
 * and read Error; each such net is counted once.
 *
 * Each IC instance is flattened into its own scope. Its definition is read from its file by PandaFile, which has its
 * own reader, and built into a scene of its own with the app's element factory, ports and wireless setup, so the
 * reference never reads the instance's internal elements, and its pins are the file's pin order. An unconnected IC
 * input reads the level that the input element it stands for has inside the IC, as the file holds it, and a clock pin
 * reads Unknown (§2.13), so the reference takes nothing from the instance's ports. An IC with no file (an embedded
 * one) is not flattened: its outputs read Unknown and it is counted as an error.
 */
class ReferenceNetlist
{
public:
    /// Reads \a scene's wiring. Nothing is kept of the scene, so it may change after construction.
    explicit ReferenceNetlist(const Scene *scene);
    ~ReferenceNetlist();

    ReferenceNetlist(const ReferenceNetlist &) = delete;
    ReferenceNetlist &operator=(const ReferenceNetlist &) = delete;

    /// Returns the driver of \a element's input \a port.
    [[nodiscard]] NetDriver driver(const Element *element, int port) const;

    /// Returns how many nets with two drivers the circuit has, each counted once.
    [[nodiscard]] int errorNets() const { return static_cast<int>(m_errorNets.size()); }

    /// Returns every element of the flattened circuit: the top level's, then the inside of each IC instance, which is
    /// the netlist's own reading of its definition and lives as long as the netlist.
    [[nodiscard]] QVector<const Element *> elements() const;

    /// Whether \a element is one of the top level's elements, not one inside an IC.
    [[nodiscard]] bool isTopLevel(const Element *element) const;

    /// Where an element of the flattened circuit stands (§2.14): the top-level element it is or is inside, and the
    /// index path through the ICs nested in that one, each index the element's place in its definition's elements.
    struct Place
    {
        const Element *top = nullptr;
        QVector<int> path;
    };

    /// Returns where \a element stands in the flattened circuit.
    [[nodiscard]] Place place(const Element *element) const { return m_places.value(element); }

    /// Returns the definitions the top-level IC \a ic was built from: the bytes of each definition file read for it,
    /// nested ones included, in the order they were read. Empty for an IC that was not flattened.
    [[nodiscard]] QByteArray definitionsOf(const Element *ic) const { return m_definitionsRead.value(ic); }

private:
    /// A pin of an IC's inside: the element and the port of it the pin stands for.
    struct PinSlot
    {
        const Element *element = nullptr;
        int port = -1;
    };

    /// An IC definition read from its file: its own scene, and its pins in pin order.
    struct Definition
    {
        std::unique_ptr<WorkSpace> workspace;
        QVector<PinSlot> inputs;   ///< Pin k: the instance's input k drives this output port of an element inside.
        QVector<PinSlot> outputs;  ///< Pin k: the instance's output k reads this input port of an element inside.
        QVector<Status> openLevels; ///< Pin k: what the instance's input k reads when nothing is wired to it.
    };

    /// One level of the circuit: the top level, or the inside of one IC instance.
    struct Scope
    {
        const Scope *outer = nullptr;       ///< The scope the IC instance stands in; null at the top.
        const Element *instance = nullptr;  ///< The IC instance this scope is the inside of; null at the top.
        QVector<const Element *> elements;  ///< The elements of this scope.
        QHash<QString, QVector<const Element *>> transmitters; ///< The Tx nodes of this scope, by label.
        QVector<PinSlot> inputPins;   ///< The pins of an IC's inside, by pin index.
        QVector<PinSlot> outputPins;  ///< The output pins of an IC's inside, by pin index.
        QVector<Status> openLevels;   ///< What each input pin reads when the instance's input is unconnected.
    };

    const Scope *buildScope(const QVector<Element *> &elements, const Element *instance, const Scope *outer,
                            const Definition *definition, const Place &at);
    const Definition *loadDefinition(const QString &path);
    NetDriver resolveInput(const Element *element, int port, const Scope *scope, QSet<const Element *> path);
    NetDriver follow(const Element *element, int outPort, const Scope *scope, QSet<const Element *> path);
    void recordError(const QString &net);

    QString m_contextDir;
    QStringList m_loading;                            ///< The definition files being read, outermost first.
    std::vector<std::unique_ptr<Scope>> m_scopes;
    std::vector<std::unique_ptr<Definition>> m_definitions;
    QHash<const Element *, QString> m_icFiles;        ///< Each IC element's definition file, as an absolute path.
    QHash<const Element *, const Scope *> m_insides;  ///< Each IC instance's inside; null when it has none.
    QHash<const Element *, QVector<NetDriver>> m_drivers;
    QSet<QString> m_errorNets;
    QHash<const Element *, Place> m_places;             ///< Where each element of the flattened circuit stands.
    QHash<const Element *, QByteArray> m_definitionsRead; ///< The definition files each top-level IC was built from.
    const Element *m_readingFor = nullptr;              ///< The top-level IC whose definitions are being read.
};
