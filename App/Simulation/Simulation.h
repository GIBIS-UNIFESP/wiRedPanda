// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Synchronous cycle-based simulation engine with event-driven clock support.
 */

#pragma once

#include <chrono>
#include <functional>
#include <memory>

#include <QGraphicsItem>
#include <QHash>
#include <QObject>
#include <QSet>
#include <QTimer>

class Clock;
class Element;
class ElementInput;
class InputPort;
class OutputPort;
class SimulationHost;

/**
 * \class Simulation
 * \brief Manages the digital circuit simulation loop.
 *
 * \details The simulation runs a 1 ms periodic QTimer.  On each tick it:
 * 1. Updates all ElementInput outputs (including clocks).
 * 2. Calls updateLogic() on all elements in priority order.
 * 3. Propagates values through connections to output elements.
 *
 * Feedback loops are detected during initialization and handled with an
 * iterative settling algorithm.
 */
class Simulation : public QObject
{
    Q_OBJECT

    friend class TestDanglingPointer;
    friend class TestSimulationUnit;

public:
    /// Maximum iteration count for post-commit combinational re-settle passes.
    /// Matches iterativeSettle()'s default and the "did not converge" warning threshold.
    static constexpr int kMaxSettleIterations = 10;

    // --- Lifecycle ---

    /**
     * \brief Constructs a Simulation bound to \a host.
     * \param host Scene (via the narrow SimulationHost interface) whose elements will be simulated.
     * \param parent QObject parent (the same Scene as \a host, passed separately since
     *               SimulationHost is not itself a QObject).
     */
    explicit Simulation(SimulationHost *host, QObject *parent = nullptr);

    /// Destructor; stops the simulation timer.
    ~Simulation() override = default; // LCOV_EXCL_LINE -- destructor-ABI-variant gcov gap (Itanium ABI's separate deleting/complete-object destructors), same class as other `= default` destructors across this sweep.

    // --- Control ---

    /// Starts the 1 ms simulation timer.
    void start();

    /// Stops the simulation timer.
    void stop();

    /// Sets whether the user has explicitly muted audio; persists across stop/start cycles.
    void setUserMuted(bool muted);

    /// Returns \c true if the user has explicitly muted audio.
    bool isUserMuted() const;

    /// Has \a element, an audio element (ParamId::Playing), play while it is valid and its input is Active, as the
    /// visual push does; returns \c true when that started or stopped it. Any other element is left as it is.
    static bool updatePlaying(Element *element);

    /// Invalidates the cached simulation topology after a structural edit: clears m_initialized
    /// and the hot-path element/connection vectors so no stale reference
    /// can be dereferenced on subsequent ticks. The next update() call
    /// re-runs initialize(), which keeps each existing clock's level and phase and each kept
    /// element's output levels, and starts only new ones. The QTimer's run state (running/stopped) is
    /// preserved — callers who also want to pause should use
    /// SimulationBlocker.
    void invalidate();

    /// Restarts the simulation, as the user's Restart action does: invalidate(), and the next
    /// initialize() starts every clock and every element's outputs afresh.
    void restart();

    /// Returns \c true if the simulation timer is currently running.
    bool isRunning();

    /// Returns \c true if \a element is part of a combinational feedback loop.
    bool isInFeedbackLoop(const Element *element) const;

    // --- Initialization ---

    /**
     * \brief Builds the simulation graph from the current scene elements.
     * \return \c true if initialization succeeded (all elements are valid).
     */
    bool initialize();

    // --- Step ---

    /// Executes one simulation step (used by tests to advance the simulation manually).
    void update();

    /// Enables or disables the visual refresh throttle.
    /// When disabled, phases 3–4 run on every update() call regardless of tick count.
    /// \sa SimulationThrottleDisabler
    void setVisualThrottleEnabled(bool enabled);

    /// The time the simulation reads: the clocks' phases and a pause's length.
    using TimeSource = std::function<std::chrono::steady_clock::time_point()>;

    /// Reads the time from \a source from now on, in place of the steady clock: a measurement that steps the time
    /// itself gets the same clock edges in every run, however slowly it runs.
    void setTimeSource(TimeSource source);

    // --- Static graph building (used by IC::initializeSimulation too) ---

    static void buildConnectionGraph(const QVector<Element *> &elements);
    /// Overrides physical predecessors on Rx nodes with their matching Tx node.
    /// Must be called after buildConnectionGraph() so wireless always wins, and before sort().
    static void connectWirelessElements(const QVector<Element *> &elements);

    /// Builds a label→element map for wireless Tx nodes. Per label, the Tx first by position (Y, then X) wins.
    static QHash<QString, Element *> buildTxMap(const QVector<Element *> &elements);

    /// Builds a successor adjacency list from connection graph + wireless Tx→Rx edges.
    static QHash<Element *, QVector<Element *>> buildSuccessorGraph(
        const QVector<Element *> &elements,
        const QHash<QString, Element *> &txMap);

    /// Result of topological sort with feedback detection.
    struct SortResult {
        QVector<Element *> sorted;                ///< Elements in priority order (highest first).
        QHash<Element *, int> priorities;                 ///< Priority per element.
        QSet<Element *> feedbackNodes;                    ///< Elements in feedback loops.
    };

    /// Topologically sorts elements using the successor graph, detects feedback loops.
    static SortResult topologicalSort(const QVector<Element *> &elements,
                                      const QHash<Element *, QVector<Element *>> &successors);

    /// Runs updateLogic() iteratively on \a elements until outputs converge or \a maxIterations is reached.
    /// \return \c true if the circuit converged.
    static bool iterativeSettle(const QVector<Element *> &elements, int maxIterations = kMaxSettleIterations);

signals:
    /// Emitted (at most once per initialize()) when a feedback circuit fails to converge.
    void simulationWarning(const QString &message);

private:
    Q_DISABLE_COPY(Simulation)

    // --- Helpers ---

    static void updatePort(InputPort *port);
    static void updatePort(OutputPort *port);
    /// Returns \c true when the feedback circuit converged within the iteration budget.
    bool updateWithIterativeSettling(const QVector<Element *> &elements);
    void sortSimElements(const QVector<Element *> &elements);

    /// Phases 3-4: pushes computed logic values onto port/output-element visuals.
    void pushVisualStatuses(const QVector<Element *> &elements, const QVector<Element *> &outputs);

    /// Recursively appends every ElementGroup::Memory element in \a elements
    /// (descending into ICs) to m_sequentialElements. These get non-blocking
    /// (deferred) output commits so synchronous logic matches SystemVerilog.
    void collectSequentialElements(const QVector<Element *> &elements);

    // --- Members: Timer & element lists ---

    QTimer m_timer;
    TimeSource m_now = [] { return std::chrono::steady_clock::now(); };
    /// When the clocks stopped: stop() paused a running simulation, or initialize() built one that is not
    /// running. start() shifts each clock's phase
    /// reference by the elapsed pause instead of resetting it, so a pause/resume cycle
    /// (SimulationBlocker around every UpdateCommand, or the user's Play toggle) neither
    /// injects a spurious clock edge nor loses the phase. A rebuild while paused keeps it and starts new
    /// clocks at it, so the resume's shift brings them to the moment the simulation runs again.
    std::chrono::steady_clock::time_point m_pausedAt;
    bool m_hasPausedAt = false;
    QVector<Clock *> m_clocks;
    QVector<Element *> m_outputs;
    QVector<ElementInput *> m_inputs;

    // --- Members: Host & state ---

    SimulationHost *m_host;

    // --- Members: State flags ---

    bool m_initialized = false;
    /// Set by restart(): the next initialize() starts every clock and every element's outputs afresh, not only new
    /// ones.
    bool m_freshStart = false;
    bool m_convergenceWarned = false;
    bool m_userMuted = false;

    /// \c true after a completed sweep whose settle passes converged: outputs are a fixed
    /// point of the (deterministic) element functions, so a tick where no clock and no
    /// input element changed is a provable no-op and update() skips the sweep entirely.
    /// Cleared by invalidate() (structural edits) and by any non-converging settle
    /// (oscillating feedback must keep sweeping).
    bool m_atFixedPoint = false;

    /// Set by every sweep; lets a skipped tick know the throttled visual phases still
    /// owe a flush (the display-rate boundary may land on a skipped tick).
    bool m_visualsDirty = true;

    // --- Members: Visual refresh throttle ---

    int m_visualTickCount = 0;
    int m_visualTickInterval = 16;    ///< Visual update every N simulation ticks (derived from monitor refresh rate, default ~60 fps).
    bool m_visualThrottleEnabled = true; ///< When false, phases 3–4 always run (used by SimulationThrottleDisabler).

    // --- Members: Direct simulation graph ---

    QVector<Element *> m_sortedElements;
    /// All synchronous sequential elements (flip-flops, latches) across the whole
    /// hierarchy, including those nested inside ICs. Bracketed each tick with
    /// beginDeferredCommit()/commitDeferredOutputs() for non-blocking semantics.
    QVector<Element *> m_sequentialElements;
    QHash<const Element *, int> m_simPriorities;
    QSet<const Element *> m_simFeedbackNodes;
    bool m_simHasFeedbackElements = false;
};
