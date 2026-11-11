// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>
#include <optional>

#include <QHash>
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
 * memory and loops take each of its levels for a whole branch (§2.8). A round that would start from a state an earlier
 * round of its instant started from trips: the memory that cycled stores Unknown. The round budget stops an instant,
 * its publications landing at the next (§2.9).
 *
 * Time (§2.10 to §2.12) is whole nanoseconds, wall time in functional mode and simulated time in temporal mode, from
 * the power-on instant at 0. A clock's delay is a phase (§2.11): its edges fall on the grid `d · P + k · half period`,
 * each run at its time; in functional mode every delay is zero, and in temporal mode each element's delay is its
 * caller's, since `master`'s elements carry none (§4.4). A delayed node schedules its result at `t + d`, superseding
 * the one it has pending (inertial delay), and a publication tied in an instant's first round with a change of one of
 * its inputs from another cause publishes their merge, the round's pass run again (§2.10). A rebuild keeps the state of
 * the nodes that survive it (§2.14).
 *
 * It is a value type: a copy is a snapshot that resumes exactly. The circuit's reading is shared by the copies and
 * never changes; the values, the memory's state, the clocks, the publications in flight, scheduled or due, and the
 * changes queued for the next instant are each copy's own.
 */
class ReferenceSimulator
{
public:
    /// Functional mode: every delay zero, the clocks and the user's changes on wall time; temporal mode: simulated time,
    /// each element at its delay (§2.1).
    enum class Mode { Functional, Temporal };

    /// Each element's delay in temporal mode, in nanoseconds; an element it does not name, and every element inside an
    /// IC, has none.
    using Delays = QHash<const Element *, qint64>;

    /// The round budget (§2.9): an instant stops after this many rounds, its publications still in flight.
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
        int instants = 0;            ///< Instants run, the power-on instant included.
        int rounds = 0;              ///< Rounds the last instant ran.
        int budgetStops = 0;         ///< Instants the round budget stopped, each with its warning (§2.9).
        int trips = 0;               ///< Rounds that repeated an earlier state of their instant (§2.9).
        int oscillationWarnings = 0; ///< The "oscillation" warning, given at the run's first trip only (§2.9).
        int unsupported = 0;         ///< Elements the reference does not compute, each read as Unknown.
        int loopSettles = 0;         ///< Zero-delay loop settles.
        int pastWorkLimit = 0;       ///< Loop settles past the work limit, which took the orders with A alone.
        int fallbackSettles = 0;     ///< Loop settles that took the fallback (§2.7).
        int unconvergedPasses = 0;   ///< Loop iterations stopped by their pass cap, never needed by a monotone settle.
        int ties = 0;                ///< Delayed publications tied with an input change, each merged (§2.10).
        int settleStops = 0;         ///< Settles their budget of instants stopped with an instant still due (§2.12).
    };

    /// Reads \a scene's circuit and runs its power-on instant (§2.4), in functional mode. Nothing is kept of the
    /// scene's state.
    explicit ReferenceSimulator(const Scene *scene);

    /// Reads \a scene's circuit and runs its power-on instant (§2.4) in \a mode, each element at its delay in
    /// \a delays in temporal mode.
    ReferenceSimulator(const Scene *scene, Mode mode, const Delays &delays = {});

    /// Queues output \a port of the source \a source to go to \a level, untimed: seeded at the start of the next tick,
    /// settle or instant, a cause of its own (§2.12). Queued back to its published level, it drops the change it had
    /// queued. A clock is driven by time, not by this.
    void set(const Element *source, bool level, int port = 0);

    /// Queues output \a port of the source \a source to go to \a level at \a time, the time the change was made: it
    /// waits for its time, and runs in the instant of that time (§2.12).
    void setAt(qint64 time, const Element *source, bool level, int port = 0);

    /// Runs one instant at the current time: the publications in flight and the queued untimed changes together, then
    /// the rounds until one publishes nothing (§2.5). Time does not move, and no clock is seeded.
    void runInstant();

    /**
     * \brief Runs a tick to \a time (§2.12).
     * \details Functional mode: everything due before \a time, in time order, each distinct time an instant: the
     * untimed changes at the tick's start, each clock edge at its time, once more than a half period has passed since
     * the clock's reference, and each timed change at its time. Temporal mode: the untimed changes first, as an instant
     * of their own, then the window from the current time to \a time drained, each clock edge, delayed publication and
     * timed change at its time; with no untimed change due, no instant of its own. A tick with nothing due does nothing
     * but move the time.
     */
    void tickTo(qint64 time);

    /**
     * \brief Runs instants while one is due, each at the earliest time something is due, within \a budget instants
     * (§2.12). Returns the instants it ran.
     * \details It seeds no clock. In temporal mode it advances the simulated time to each delayed publication or timed
     * change, and holds the clocks for the time it took, a locked one like the others (§2.11). In functional mode time
     * is wall time, which only a tick moves, so a settle runs what is due at the current time.
     */
    int settle(int budget);

    /**
     * \brief Reads \a scene's circuit again, each element at its delay in \a delays in temporal mode, keeping the state
     * of the nodes that survive (§2.14); the next tick's first instant, or the next settle's or runInstant()'s, seeds
     * every input.
     * \details A node is placed by its top-level element's id and type and its index path through the ICs nested in
     * it; a node inside an IC survives only when the IC keeps the definitions it was built from. A survivor keeps its
     * published outputs where its output count is unchanged, and a memory node its state where its port counts are too;
     * a new combinational node starts at its result against the published values, a new memory node fresh. A clock
     * unlocked by the rebuild drops the edges it missed (§2.11).
     */
    void rebuild(const Scene *scene, const Delays &delays = {});

    /// Switches to \a mode, each element at its delay in \a delays in temporal mode: every value is kept, Unknown
    /// included, and nothing is seeded (§2.14).
    void setMode(Mode mode, const Delays &delays = {});

    [[nodiscard]] Mode mode() const { return m_mode; }

    /// The time the run has reached, in nanoseconds.
    [[nodiscard]] qint64 time() const { return m_time; }

    /// What \a element drives: the values of its outputs, or, for an element that computes nothing (an LED), what its
    /// inputs read.
    [[nodiscard]] QVector<Status> observed(const Element *element) const;

    /// The value of output \a port of the computing element \a element.
    [[nodiscard]] Status output(const Element *element, int port = 0) const;

    [[nodiscard]] const Counters &counters() const { return m_counters; }

private:
    /// A slot's reading in one round: its value at the round's start and now, the cause of its change, whether it may
    /// pulse, whether its Unknown is divergent now and was at the round's start (§2.8), and whether its Unknown
    /// descends from a divergent one, one level in each order (§2.10).
    struct Reading
    {
        Status before = Status::Unknown;
        Status now = Status::Unknown;
        int cause = -1;
        bool pulse = false;
        bool divergent = false;
        bool wasDivergent = false;
        bool covering = false;
    };

    /// A slot's new value, published at the start of a round by \a cause, with its divergent and covering marks.
    struct Publication
    {
        int slot = -1;
        Status value = Status::Unknown;
        bool pulse = false;
        int cause = -1;
        bool divergent = false;
        bool covering = false;

        friend bool operator==(const Publication &, const Publication &) = default;
    };

    /// A delayed node's pending publication: its outputs' values, with their covering marks, due at \a time (§2.10).
    struct Scheduled
    {
        qint64 time = 0;
        QVector<Status> values;
        QVector<bool> covering;

        friend bool operator==(const Scheduled &, const Scheduled &) = default;
    };

    /// A clock's state: the start of its current half period, its reference (§2.11). Its level is its slot's value.
    struct ClockState
    {
        qint64 reference = 0;

        friend bool operator==(const ClockState &, const ClockState &) = default;
    };

    /// A change the user made at \a time (§2.12).
    struct TimedChange
    {
        qint64 time = 0;
        Publication change;
    };

    /// A memory node's state: its stored outputs, the inputs it last sampled, and whether it has not yet sampled.
    struct MemoryState
    {
        ReferenceMemory stored;
        QVector<Status> last;
        bool fresh = true;

        friend bool operator==(const MemoryState &, const MemoryState &) = default;
    };

    /// The state a round starts from: every slot's value and marks, every memory node's state, the publications due,
    /// with their pulses (§2.9), and the delayed nodes' pending publications.
    struct RoundState
    {
        QVector<Status> values;
        QVector<bool> divergent;
        QVector<bool> covering;
        QVector<MemoryState> memory;
        QVector<Publication> pending;
        QVector<std::optional<Scheduled>> scheduled;

        friend bool operator==(const RoundState &, const RoundState &) = default;
    };

    void powerOn();
    void runInstantAt(qint64 time, QVector<Publication> changes, bool visitAll);
    [[nodiscard]] bool seedsDue() const;
    void runSeeds(QVector<Publication> alsoDue);
    [[nodiscard]] std::optional<qint64> nextDue(bool clocks) const;
    QVector<Publication> dueAt(qint64 time, bool clocks);
    void runRounds(QVector<Publication> changes, bool visitAll);
    QVector<Publication> runRound(const QVector<Publication> &applied, bool firstRound);
    QVector<Publication> trip(const QVector<RoundState> &cycle, const QVector<Publication> &pending);
    [[nodiscard]] QVector<Publication> withoutPulses(const QVector<Publication> &pending, bool keepMarks) const;
    void evaluateCombinational(int index, QVector<Reading> &round) const;
    void evaluateDelayed(int index, const QVector<Reading> &round);
    void sampleMemory(int index, const QVector<Reading> &round, QVector<Publication> &published);
    void settleLoop(int loop, const QVector<Reading> &round, QVector<Publication> &published);
    QVector<Publication> sampleFresh();
    void schedule(int index, const QVector<Status> &values, const QVector<bool> &covering,
                  const QVector<Status> &published);
    [[nodiscard]] Reading readingOf(int input, int index, const QVector<Reading> &round) const;
    void queue(const Element *source, bool level, int port, std::optional<qint64> time);

    std::shared_ptr<const ReferenceSimulatorDetail::Topology> m_topology;
    Mode m_mode = Mode::Functional;
    qint64 m_time = 0;                   ///< The time the run has reached (§2.1).
    QVector<Status> m_values;            ///< Each slot's value.
    QVector<bool> m_divergent;           ///< Whether each slot's Unknown is divergent, until the instant ends (§2.8).
    QVector<bool> m_covering;            ///< Whether each slot's Unknown descends from a divergent one (§2.10).
    QVector<MemoryState> m_memory;       ///< Each node's memory state; only memory nodes use theirs.
    QVector<ClockState> m_clocks;        ///< Each node's clock state; only clocks use theirs.
    QVector<std::optional<Scheduled>> m_scheduled; ///< Each delayed node's pending publication (§2.10).
    QVector<Publication> m_changes;      ///< The untimed source changes queued for the next instant.
    QVector<TimedChange> m_timed;        ///< The timed source changes waiting for their time.
    QVector<Publication> m_inFlight;     ///< The publications an instant the budget stopped left due.
    bool m_rebuilt = false;              ///< Whether a rebuild waits for its instant, which seeds every input.
    Counters m_counters;
};
