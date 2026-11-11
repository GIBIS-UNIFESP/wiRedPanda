// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>

#include <QVector>

#include "App/Core/Enums.h"
#include "Tests/Common/ReferenceKernels.h"

class Element;
class Scene;

namespace ReferenceSimulatorDetail {
struct Topology;
}

/**
 * \brief The reference simulator of plan 5 (§4.4), in functional mode: the spec's rounds by cause, written to be read,
 * not to be fast.
 * \details The circuit is read once, by ReferenceNetlist, into nodes (sources, gates, routing, memory), each output a
 * slot. An instant runs rounds (§2.5): the publications due apply, each changed slot with its publisher as its cause;
 * the combinational nodes outside the zero-delay loops run in topological order, each read over every order of the
 * causes of its changing inputs; the memory nodes whose inputs changed sample, once the round's logic has settled, over
 * every order of their input changes (§2.6); the zero-delay loops, found by Kosaraju's algorithm, settle by ternary
 * iteration over every order of their events (§2.7); memory nodes and loops publish after the round, which starts the
 * next; and the instant ends when a round publishes nothing, once each fresh memory node has sampled. Every round
 * visits every unit. Memory and loops follow each way to every output and publish as a pulse one that some way moves
 * twice; an Unknown merged from ways that disagree is divergent, one level per order, until the instant ends, and
 * memory and loops take each of its levels for a whole branch (§2.8).
 *
 * It is a value type: a copy is a snapshot that resumes exactly. The circuit's reading is shared by the copies and
 * never changes; the values, the memory's state and the changes queued for the next instant are each copy's own.
 */
class ReferenceSimulator
{
public:
    /// The round budget (§2.9): an instant stops after this many rounds.
    static constexpr int kRoundBudget = 1000;

    /// A loop settle's work limit (§2.7), in member evaluations; its value is provisional (P5.24). The tier that
    /// follows the orders with A alone between events has a limit of its own, which the spec does not state, so it
    /// takes the same value.
    static constexpr int kLoopWorkLimit = 1 << 18;

    /// The most events a loop settle follows by enumerating their orders; past it, by a search over their subsets.
    static constexpr int kOrderedEvents = 5;

    /// The most inputs that move at will, pulses, a loop settle follows; past it, the fallback (§2.7).
    static constexpr int kMovingInputs = 4;

    /// What the runs so far have counted.
    struct Counters
    {
        int instants = 0;          ///< Instants run, the power-on instant included.
        int rounds = 0;            ///< Rounds the last instant ran.
        int budgetStops = 0;       ///< Instants the round budget stopped.
        int unsupported = 0;       ///< Elements the reference does not compute, each read as Unknown.
        int loopSettles = 0;       ///< Zero-delay loop settles.
        int pastWorkLimit = 0;     ///< Loop settles past the work limit, which took the orders with A alone.
        int fallbackSettles = 0;   ///< Loop settles that took the fallback (§2.7).
        int unconvergedPasses = 0; ///< Loop iterations stopped by their pass cap, which a monotone settle never needs.
    };

    /// Reads \a scene's circuit and runs its power-on instant (§2.4). Nothing is kept of the scene's state.
    explicit ReferenceSimulator(const Scene *scene);

    /// Queues output \a port of the source \a source to go to \a level at the next instant, a cause of its own.
    void set(const Element *source, bool level, int port = 0);

    /// Runs one instant: the queued changes together, then the rounds until one publishes nothing (§2.5).
    void runInstant();

    /// What \a element drives: the values of its outputs, or, for an element that computes nothing (an LED), what its
    /// inputs read.
    [[nodiscard]] QVector<Status> observed(const Element *element) const;

    /// The value of output \a port of the computing element \a element.
    [[nodiscard]] Status output(const Element *element, int port = 0) const;

    [[nodiscard]] const Counters &counters() const { return m_counters; }

private:
    /// A slot's reading in one round: its value at the round's start and now, the cause of its change, whether it may
    /// pulse, and whether its Unknown is divergent now and was at the round's start (§2.8).
    struct Reading
    {
        Status before = Status::Unknown;
        Status now = Status::Unknown;
        int cause = -1;
        bool pulse = false;
        bool divergent = false;
        bool wasDivergent = false;
    };

    /// A slot's new value, published at the start of a round by \a cause, with its divergent mark.
    struct Publication
    {
        int slot = -1;
        Status value = Status::Unknown;
        bool pulse = false;
        int cause = -1;
        bool divergent = false;
    };

    /// A memory node's state: its stored outputs, the inputs it last sampled, and whether it has not yet sampled.
    struct MemoryState
    {
        ReferenceMemory stored;
        QVector<Status> last;
        bool fresh = true;
    };

    void runRounds(QVector<Publication> changes, bool visitAll);
    QVector<Publication> runRound(const QVector<Publication> &applied);
    void evaluateCombinational(int index, QVector<Reading> &round) const;
    void sampleMemory(int index, const QVector<Reading> &round, QVector<Publication> &published);
    void settleLoop(int loop, const QVector<Reading> &round, QVector<Publication> &published);
    QVector<Publication> sampleFresh();
    [[nodiscard]] Reading readingOf(int input, int index, const QVector<Reading> &round) const;

    std::shared_ptr<const ReferenceSimulatorDetail::Topology> m_topology;
    QVector<Status> m_values;        ///< Each slot's value.
    QVector<bool> m_divergent;       ///< Whether each slot's Unknown is divergent, until the instant ends (§2.8).
    QVector<MemoryState> m_memory;   ///< Each node's memory state; only memory nodes use theirs.
    QVector<Publication> m_changes;  ///< The source changes queued for the next instant.
    Counters m_counters;
};
