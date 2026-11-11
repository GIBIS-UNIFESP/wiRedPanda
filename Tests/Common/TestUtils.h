// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstddef>
#include <cstdio>
#include <deque>
#include <functional>
#include <iterator>
#include <memory>
#include <utility>

#include <QtGlobal> // defines Q_OS_WIN, needed before the platform check just below

#if defined(Q_OS_WIN)
#include <fcntl.h>
#include <io.h>
#include <share.h>
#else
#include <csignal>
#include <sys/resource.h>
#include <unistd.h>
#endif

#include <QApplication>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QFile>
#include <QImage>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QPixmap>
#include <QPoint>
#include <QTest>
#include <QTimer>

// Cross-platform wrappers over the raw fd-duplication primitives ScopedStdinRedirect/
// ScopedStdoutCapture below need -- POSIX's dup/dup2/close/fileno have no equivalent
// names on MSVC, which only provides the underscore-prefixed forms via <io.h>.
#if defined(Q_OS_WIN)
inline int testUtilsDupFd(int fd) { return _dup(fd); }
inline int testUtilsDup2Fd(int oldFd, int newFd) { return _dup2(oldFd, newFd); }
inline int testUtilsCloseFd(int fd) { return _close(fd); }
inline int testUtilsFilenoFd(FILE *f) { return _fileno(f); }
inline int testUtilsPipeFd(int fds[2]) { return _pipe(fds, 4096, _O_BINARY); }
inline qint64 testUtilsWriteFd(int fd, const void *buf, size_t count) { return _write(fd, buf, static_cast<unsigned int>(count)); }
// std::fopen()/freopen() trip MSVC's C4996 (deprecated in favour of fopen_s/freopen_s) under /WX.
// fopen_s() itself is NOT a drop-in replacement here, though: unlike plain fopen() (a thin
// wrapper over _fsopen(..., _SH_DENYNO) -- fully shareable), fopen_s() opens the file without
// that share flag, so a second handle (e.g. ScopedStdoutCapture::contents()'s QFile::open()
// while fd 1 is still dup2()'d onto the same file) fails outright with a Windows sharing
// violation -- confirmed against Microsoft's own documented fopen()/_fsopen() equivalence and a
// corroborating upstream report (tinyxml2 #914) of fopen_s()'s narrower default. _fsopen() with
// an explicit _SH_DENYNO restores fopen()'s original shareable behavior without tripping C4996
// (only fopen()/freopen() are deprecated, not the _fsopen()/_wfsopen() family).
inline FILE *testUtilsFopen(const char *path, const char *mode)
{
    return _fsopen(path, mode, _SH_DENYNO);
}
inline FILE *testUtilsFreopen(const char *path, const char *mode, FILE *stream)
{
    FILE *f = nullptr;
    freopen_s(&f, path, mode, stream);
    return f;
}
#else
inline int testUtilsDupFd(int fd) { return dup(fd); }
inline int testUtilsDup2Fd(int oldFd, int newFd) { return dup2(oldFd, newFd); }
inline int testUtilsCloseFd(int fd) { return close(fd); }
inline int testUtilsFilenoFd(FILE *f) { return fileno(f); }
inline int testUtilsPipeFd(int fds[2]) { return pipe(fds); }
inline qint64 testUtilsWriteFd(int fd, const void *buf, size_t count) { return write(fd, buf, count); }
inline FILE *testUtilsFopen(const char *path, const char *mode) { return std::fopen(path, mode); }
inline FILE *testUtilsFreopen(const char *path, const char *mode, FILE *stream) { return std::freopen(path, mode, stream); }
#endif

/// QDragEnterEvent's QPoint-taking constructor is deprecated in favour of a new QPointF-taking
/// overload -- which doesn't exist on older Qt (confirmed against the actual installed headers:
/// absent in 6.9.3, present -- and the QPoint overload deprecated -- in 6.12.0), so neither type
/// works unmodified across the versions this project supports. The deprecation attribute names
/// "6.16" as its target release, but that label doesn't track when the QPointF overload actually
/// shipped in this toolchain, so the version gate below is pinned to the verified boundary
/// instead of that label.
#if QT_VERSION >= QT_VERSION_CHECK(6, 12, 0)
inline QDragEnterEvent makeDragEnterEvent(QPoint pos, Qt::DropActions actions, const QMimeData *data,
                                           Qt::MouseButtons buttons, Qt::KeyboardModifiers modifiers)
{
    return QDragEnterEvent(QPointF(pos), actions, data, buttons, modifiers);
}

inline QDragMoveEvent makeDragMoveEvent(QPoint pos, Qt::DropActions actions, const QMimeData *data,
                                         Qt::MouseButtons buttons, Qt::KeyboardModifiers modifiers)
{
    return QDragMoveEvent(QPointF(pos), actions, data, buttons, modifiers);
}
#else
inline QDragEnterEvent makeDragEnterEvent(QPoint pos, Qt::DropActions actions, const QMimeData *data,
                                           Qt::MouseButtons buttons, Qt::KeyboardModifiers modifiers)
{
    return QDragEnterEvent(pos, actions, data, buttons, modifiers);
}

inline QDragMoveEvent makeDragMoveEvent(QPoint pos, Qt::DropActions actions, const QMimeData *data,
                                         Qt::MouseButtons buttons, Qt::KeyboardModifiers modifiers)
{
    return QDragMoveEvent(pos, actions, data, buttons, modifiers);
}
#endif

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Settings.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/Element.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"

class Connection;
class Simulation;
class QGraphicsScene;
class QLineEdit;

/**
 * @brief Macro for accessing test data directory
 */
#define TEST_DATA_DIR (QString(QUOTE(CURRENTDIR)) + "/../Examples/")

#define QUOTE(string) QUOTE_IMPL(string)
#define QUOTE_IMPL(string) #string

namespace TestUtils {

/**
 * @brief Set up the test environment (headless mode on Linux, register types)
 */
void setupTestEnvironment();

/**
 * @brief Configure QApplication settings
 */
void configureApp();

/**
 * @brief Create a workspace with an initialized scene
 * @return Unique pointer to the workspace
 */
std::unique_ptr<WorkSpace> createWorkspace();

/**
 * @brief Get the path to the examples directory
 * @return QString path to examples
 */
QString examplesDir();

/**
 * @brief Get the path to the backward compatibility test directory
 * @return QString path to Tests/BackwardCompatibility/
 */
QString backwardCompatibilityDir();

/**
 * @brief Get the path to CPU test components directory
 * @return QString path to Integration/IC/Components/
 */
QString cpuComponentsDir();

/**
 * @brief Get the path to expected Arduino output directory
 * @return QString path to Integration/Arduino/
 */
QString arduinoExpectedDir();

/**
 * @brief Get the path to expected SystemVerilog output directory
 * @return QString path to Integration/SystemVerilog/
 */
QString systemVerilogExpectedDir();

/**
 * @brief What an element's input port holds
 * @param elm Element to check
 * @param port Port index (default 0)
 * @return The port's status: a level, or Unknown or Error, which a test expecting 0 must not pass on
 */
Status inputStatus(Element *elm, int port = 0);

/**
 * @brief What an element's output port holds
 * @param elm Element to check
 * @param port Port index (default 0)
 * @return The port's status: a level, or Unknown or Error, which a test expecting 0 must not pass on
 */
Status outputStatus(Element *elm, int port = 0);

/// The level a test expects: Active for \a on, Inactive otherwise.
inline Status level(const bool on)
{
    return on ? Status::Active : Status::Inactive;
}

/// \a status as a message prints it: 0 and 1 for the levels, U for Unknown and E for Error.
QString statusText(Status status);

/**
 * @brief What a row of ports holds, bit 0 first: a number only when every bit is a level.
 *
 * Compares equal to a number only when every bit is Active or Inactive and the bits spell it, so a test expecting 0
 * fails on an Unknown or Error bit; a failed comparison prints the bits, most significant first (`01U1`).
 */
class Bits
{
public:
    explicit Bits(QVector<Status> statuses)
        : m_statuses(std::move(statuses))
    {
    }

    /// The bits' statuses, bit 0 first.
    const QVector<Status> &statuses() const { return m_statuses; }

    /// Whether every bit is Active or Inactive.
    bool isLevel() const;

    /// The number the bits spell; a bit that is not a level fails the running test, and the value is then -1.
    int value() const;

    /// The bits, most significant first: 0 and 1 for the levels, U for Unknown and E for Error.
    QString text() const;

    friend bool operator==(const Bits &bits, const int number)
    {
        return bits.isLevel() && (bits.spelled() == number);
    }

    /// The same statuses bit by bit, as a reading compared with an earlier one.
    friend bool operator==(const Bits &a, const Bits &b) { return a.m_statuses == b.m_statuses; }

private:
    int spelled() const;

    QVector<Status> m_statuses;
};

/// QTest's printer for Bits, found by argument-dependent lookup.
char *toString(const Bits &bits);

/**
 * @brief Count the number of connections in a scene
 * @param scene Scene to count connections in
 * @return Number of Connection items in the scene
 */
int countConnections(Scene *scene);

/**
 * @brief Get all connections in a scene
 * @param scene Scene to get connections from
 * @return List of all Connection items in the scene
 */
QList<Connection *> sceneConnections(Scene *scene);

/**
 * @brief Set multiple input bits from an integer value
 *
 * Useful for sequential and memory tests where you need to set N bits at once.
 * Example: setMultiBitInput({sw0, sw1, sw2, sw3}, 0b1010) sets:
 *   sw0=0, sw1=1, sw2=0, sw3=1 (bit order matches array order)
 *
 * @param inputs Switches in bit order (index 0 = LSB), each set by its level (ParamId::On)
 * @param value Integer value to decompose into bits
 */
void setMultiBitInput(const QVector<Element *> &inputs, int value);

/**
 * @brief Read multiple output bits from graphic elements
 *
 * Reads what each element's input port holds, bit 0 first.
 * Example: readMultiBitOutput({led0, led1, led2, led3}, 0) reads 4 bits
 *   Bit pattern: led3|led2|led1|led0 (MSB to LSB)
 *
 * @param elements Vector of Element pointers in bit order (index 0 = LSB)
 * @param port Input port index to read from each element (default 0)
 * @return The bits, equal to a number only when every one is a level
 */
template<typename T>
inline Bits readMultiBitOutput(const QVector<T *> &elements, int port = 0)
{
    QVector<Status> statuses;
    statuses.reserve(elements.size());
    for (int i = 0; i < elements.size(); ++i) {
        if (!elements[i]) {
            qFatal("FATAL ERROR in readMultiBitOutput(): Element at index %d is nullptr", i);
        }
        statuses << inputStatus(static_cast<Element *>(elements[i]), port);
    }
    return Bits(std::move(statuses));
}

/// readMultiBitOutput() over a C array of elements, bit 0 first.
template<typename T, std::size_t N>
inline Bits readMultiBitOutput(T *const (&elements)[N], int port = 0)
{
    return readMultiBitOutput(QVector<T *>(std::begin(elements), std::end(elements)), port);
}

/**
 * @brief Execute a complete clock pulse (rising edge + falling edge)
 *
 * For sequential logic testing, this performs a complete clock cycle:
 * LOW → HIGH (rising edge, triggers latch) → LOW (falling edge, ready for next)
 *
 * Usage:
 *   Element clk{ElementType::InputSwitch};
 *   clockCycle(sim, &clk);  // Complete pulse: 0→1→0
 *   // Flip-flop has latched on the rising edge
 *
 * @param simulation Simulation to run
 * @param clk Clock input switch, driven by its level (ParamId::On)
 */
void clockCycle(Simulation *simulation, Element *clk);

/**
 * @brief Toggle the clock signal once (single edge)
 *
 * For cases that need fine-grained clock control (multi-phase clocking,
 * level-sensitive latches, testing specific clock states).
 *
 * Usage:
 *   Element clk{ElementType::InputSwitch};  // starts LOW
 *   clockToggle(sim, &clk);  // LOW → HIGH (rising edge)
 *   // ... do something while clock is HIGH ...
 *   clockToggle(sim, &clk);  // HIGH → LOW (falling edge)
 *
 * @param simulation Simulation to run
 * @param clk Clock input switch to toggle, by its level (ParamId::On)
 */
void clockToggle(Simulation *simulation, Element *clk);
/**
 * @brief Initialize a source element for direct-logic testing (0 inputs, 1 output)
 */
void initSrc(Element &elm);

/**
 * @brief Initialize an element for direct-logic testing using its own port counts
 */
void initElm(Element &elm);

/**
 * @brief True if any pixel of @a pixmap has non-zero alpha (i.e. paint() drew something)
 */
bool pixmapHasInk(const QPixmap &pixmap);

/**
 * @brief Waits (pumping the event loop) until @a pred returns true or @a timeoutMs elapses.
 *
 * Thin wrapper over QTest::qWaitFor. Preferred over the QTRY_* macros, whose
 * chrono-default internals trip this project's -Werror=conversion before Qt 6.10.
 */
bool waitFor(const std::function<bool()> &pred, int timeoutMs = 5000);

/**
 * \brief Times the calling thread's work, for the tests that compare how long operations take as they grow.
 * \details The thread's CPU time, not the wall clock: CTest runs more jobs than a runner has cores, so a call longer
 * than a scheduler time slice is preempted on each try and its wall time takes in other processes' work, while a short
 * one mostly runs whole, and a ratio of the two read on the wall clock grows with the load. On Windows, whose thread
 * times tick every 15.6 ms, it counts the thread's cycles instead, so it is read only in ratios.
 */
class ThreadCpuTimer
{
public:
    /// Starts timing from now.
    void start() { m_start = now(); }

    /// Returns the thread's work since start(): nanoseconds, or cycles on Windows (unit()).
    qint64 elapsed() const { return now() - m_start; }

    /// Returns the unit elapsed() counts in, "ns" or "cycles", for a test's log.
    static QString unit();

private:
    static qint64 now();

    qint64 m_start = 0;
};

/**
 * \brief How a pass over gates and their wires grows with a fan-out, for the tests that keep such passes linear.
 * \details Times \a pass over Not gates fed by wires from one source, as a clock or a bus drives the gates inside an
 * IC, against the same wires one per source, which do the same work in lists of one, at \a fewWires and at
 * \a manyWires wires, and returns how the fan-out's time over the spread's grows between the two: about 1 for a pass
 * linear in its wires, about \a manyWires / \a fewWires for one quadratic in a fan-out. The thread's CPU time
 * (ThreadCpuTimer), each the best of nine runs, the fan-out and the spread timed in turn within each run, so that a
 * load which comes and goes falls on both. Returns 0 if \a pass returns false, a wrong result, on either.
 */
double fanOutGrowth(const std::function<bool(const QVector<Element *> &)> &pass, int fewWires, int manyWires);

/// Draws \a element's body as its presenter paints it in \a theme, at twice its size, on a transparent image of its
/// bounds; in gray levels when \a gray, so that two bodies told apart by their hue alone draw alike.
QImage drawBody(const Element &element, Theme theme, bool gray = false);

/**
 * @brief RAII poller that dismisses modal dialogs/message boxes for as long as it lives.
 *
 * Replaces the one-shot `QTimer::singleShot(0, ...)` + `activeModalWidget()`
 * dismissal pattern, which silently no-ops when the dialog isn't active yet —
 * leaving the dialog's exec() loop blocked until Qt Test's function watchdog
 * kills the binary (the TestDialogs hang on the Intel macOS runner). A
 * repeating timer polls every 10 ms and scans QApplication::topLevelWidgets()
 * for visible modal widgets, so it neither depends on window-activation timing
 * (asynchronous on native macOS) nor on being scheduled after the dialog opens.
 *
 * dismissCount() lets tests assert the dialog actually appeared:
 *
 *     TestUtils::AutoDismisser dismisser = TestUtils::AutoDismisser::closeAnyModal();
 *     triggerActionThatShowsDialog();
 *     QTRY_VERIFY(dismisser.dismissCount() >= 1);   // when the dialog is mandatory
 */
class AutoDismisser
{
public:
    /// @param handler Called for each visible modal widget found; return true if handled
    ///                (counts toward dismissCount()).
    explicit AutoDismisser(std::function<bool(QWidget *)> handler);

    /// Number of widgets the handler reported as handled so far.
    int dismissCount() const { return m_dismissCount; }

    // --- Convenience factories ---

    /// Dismisses any visible modal widget via close().
    static AutoDismisser closeAnyModal();
    /// Accepts any visible modal QMessageBox.
    static AutoDismisser acceptMessageBox();
    /// Clicks the button with the given text on any visible modal QMessageBox.
    static AutoDismisser clickMessageBoxButton(const QString &text);
    /// Clicks the given standard button on any visible modal QMessageBox.
    static AutoDismisser answerMessageBox(QMessageBox::StandardButton answer);

private:
    QTimer m_timer;
    int m_dismissCount = 0;
};

/**
 * @brief Redirects the process's real stdin to read from @a path's content for the guard's
 * lifetime, restoring the exact original file descriptor afterward (dup/dup2, not freopen() to
 * a fixed fallback -- freopen()'ing stdin to e.g. /dev/null on restore would permanently sever
 * it from wherever it really pointed). Needed for code with no injection seam that reads the
 * real stdin directly (e.g. BewavedDolphin::createWaveform()'s QTextStream cin(stdin) overload)
 * -- redirecting the actual fd is the only way to drive it deterministically without risking a
 * hang on an unredirected/interactive stdin.
 */
struct ScopedStdinRedirect {
    int savedFd;

    explicit ScopedStdinRedirect(const QString &path)
        : savedFd(testUtilsDupFd(0))
    {
        std::fflush(stdin);
        FILE *f = testUtilsFopen(qPrintable(path), "r");
        if (!f) {
            qFatal("ScopedStdinRedirect: failed to open '%s'", qPrintable(path));
        }
        testUtilsDup2Fd(testUtilsFilenoFd(f), 0);
        std::fclose(f);
        std::clearerr(stdin);
    }

    ~ScopedStdinRedirect()
    {
        testUtilsDup2Fd(savedFd, 0);
        testUtilsCloseFd(savedFd);
        std::clearerr(stdin);
    }
};

/**
 * @brief Same idea as ScopedStdinRedirect, for capturing real stdout writes (e.g.
 * BewavedDolphin::print()'s QTextStream(stdout), MCPProcessor::sendResponse()) without
 * disturbing QTestLib's own use of stdout for the rest of the test run.
 */
struct ScopedStdoutCapture {
    QString path;
    int savedFd;

    explicit ScopedStdoutCapture(const QString &capturePath)
        : path(capturePath)
        , savedFd(testUtilsDupFd(1))
    {
        std::fflush(stdout);
        FILE *f = testUtilsFopen(qPrintable(path), "w");
        if (!f) {
            qFatal("ScopedStdoutCapture: failed to open '%s'", qPrintable(path));
        }
        testUtilsDup2Fd(testUtilsFilenoFd(f), 1);
        std::fclose(f);
    }

    ~ScopedStdoutCapture()
    {
        std::fflush(stdout);
        testUtilsDup2Fd(savedFd, 1);
        testUtilsCloseFd(savedFd);
    }

    QString contents() const
    {
        std::fflush(stdout);
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            return {};
        }
        return QString::fromUtf8(file.readAll());
    }

    /// Convenience for callers capturing a JSON-RPC response.
    QJsonObject json() const
    {
        return QJsonDocument::fromJson(contents().toUtf8()).object();
    }
};

#if !defined(Q_OS_WIN)
/**
 * @brief RAII guard that caps the process's own max file size (RLIMIT_FSIZE) to a few
 * bytes for its lifetime, ignoring SIGXFSZ so an over-limit write() fails with EFBIG
 * instead of killing the process. Lets a test deterministically force a QSaveFile (or
 * any other) write to fail without needing a second OS user, root, or a full disk --
 * e.g. to exercise QSaveFile::commit()'s deferred-write-failure path, since Qt buffers
 * writes and only surfaces the failure when the buffer is actually flushed to the real
 * fd (at commit()/close(), not at the write() call itself).
 *
 * POSIX-only; RLIMIT_FSIZE has no Windows equivalent, so tests using this guard must
 * QSKIP there. The limit is process-wide (RLIMIT_FSIZE applies to every write the
 * process makes, including its own stdout/stderr if a test harness captures those via a
 * regular file), so the guard restores the previous limit on destruction rather than
 * lifting it back to unlimited -- letting a nested/later part of the same test process
 * keep whatever limit it had before.
 */
struct ScopedTinyFsizeLimit {
    struct rlimit previousLimit {};
    void (*previousHandler)(int) = nullptr;

    ScopedTinyFsizeLimit()
    {
        previousHandler = std::signal(SIGXFSZ, SIG_IGN);
        getrlimit(RLIMIT_FSIZE, &previousLimit);
        struct rlimit tiny = previousLimit;
        tiny.rlim_cur = 16;
        setrlimit(RLIMIT_FSIZE, &tiny);
    }

    ~ScopedTinyFsizeLimit()
    {
        setrlimit(RLIMIT_FSIZE, &previousLimit);
        std::signal(SIGXFSZ, previousHandler);
    }
};
#endif

/**
 * @brief Holds a file open for its lifetime as Qt's file watcher opens a watched file. On Windows the watcher opens
 * every watched file in a directory whenever that directory changes, for its attributes alone, sharing reading,
 * writing and deletion; elsewhere it holds no file open, so this opens the file for reading.
 */
class ScopedWatcherOpen
{
public:
    explicit ScopedWatcherOpen(const QString &path);
    ~ScopedWatcherOpen();
    Q_DISABLE_COPY_MOVE(ScopedWatcherOpen)

    bool isOpen() const
    {
        return m_open;
    }

private:
#if defined(Q_OS_WIN)
    void *m_handle = nullptr;
#else
    QFile m_file;
#endif
    bool m_open = false;
};

/**
 * @brief Saves Settings::language() on construction and restores it on destruction (including
 * on an early return from a failed QVERIFY/QCOMPARE mid-test), instead of a plain trailing
 * restore statement that a failed assertion between the mutation and the restore would skip --
 * Settings is process-wide and not reset between tests, so a skipped restore leaks into every
 * later test in the run.
 */
struct ScopedSettingsLanguage {
    QString original = Settings::language();

    ~ScopedSettingsLanguage()
    {
        Settings::setLanguage(original);
    }
};

/**
 * @brief Same idea as ScopedSettingsLanguage, for ThemeManager::theme().
 */
struct ScopedThemeOverride {
    Theme original = ThemeManager::theme();

    ~ScopedThemeOverride()
    {
        ThemeManager::setTheme(original);
    }
};

/**
 * @brief Same idea as ScopedSettingsLanguage, for Application::interactiveMode -- forced false
 * globally for the test suite; a test that toggles it must restore it even on a failed assertion.
 */
struct ScopedInteractiveMode {
    bool original = Application::interactiveMode;

    ~ScopedInteractiveMode()
    {
        Application::interactiveMode = original;
    }
};

/**
 * @brief Renders @a elm's scene footprint into an image; @a centerOut receives the centre of
 * the element's body (where its presenter centres a logo/icon) in image coordinates.
 */
QImage renderElementForComparison(QGraphicsScene *scene, Element *elm, QPoint &centerOut);

/**
 * @brief Compares @a halfSize-radius crops of @a a around @a ca and @a b around @a cb, trying
 * small alignment offsets so sub-pixel crop rounding can't fail the comparison. Returns the
 * smallest count of pixels whose channels differ by more than @a tolerance.
 */
int alignedMismatch(const QImage &a, const QPoint ca, const QImage &b, const QPoint cb,
                     int halfSize, int tolerance);

/**
 * @brief One step of an engine-differential test vector: the inputs driven and
 *        the outputs the wiRedPanda engine produced (the oracle).
 */
struct DiffStep {
    QVector<int> inputBits;   ///< Value driven on each input switch (caller order).
    QVector<int> expectedOut; ///< Engine output on each LED (caller order) — the reference.
};

/**
 * @brief Seeded-random differential stimulus driven through the engine oracle.
 *
 * Backend-agnostic: the returned steps feed either the SystemVerilog (iverilog)
 * or Arduino (simavr) testbench, which must reproduce @c expectedOut for every
 * step. Deterministic for a given @a seed (uses a local QRandomGenerator, not the
 * global one).
 *
 * For clocked circuits (@a clockIdx >= 0) each step randomizes the non-clock
 * inputs while the clock is LOW, then pulses the clock, sampling the engine three
 * times: with the new data (clock LOW), at the rising edge (clock HIGH, mid-pulse
 * — deterministically exercises clock-edge polarity), and at the falling edge
 * (clock LOW). The engine is settled to a fixed point before each sample. For
 * latches (@a clockIdx < 0) each step randomizes all inputs and samples once.
 *
 * Inputs listed in @a asyncLowIdx are treated as active-low async controls
 * (preset/clear). A cross-coupled flip-flop powers on into a free-running
 * bistable state the engine and a faithful gate-level export resolve oppositely,
 * so the run opens with a RECORDED reset preamble: assert ALL async controls
 * (the input events drive the export's seeded latch off its metastable (0,0)
 * point — a single assert can't, and a clock pulse there only corrupts it), then
 * release all but one, leaving one control asserted to force a defined state both
 * agree on. During random stimulus at most ONE of them is asserted per step —
 * never the forbidden both-low contention, whose release is undefined. The
 * synchronous data path (where edge polarity matters) is fully exercised.
 *
 * @param switches     Input switches (the IC's inputs, in codegen order).
 * @param leds         Output LEDs (the IC's outputs, in codegen order).
 * @param sim          Initialised simulation to drive.
 * @param clockIdx     Index of the clock input in @a switches, or -1 if none.
 * @param asyncLowIdx  Indices of active-low async controls (preset/clear).
 * @param asyncHighIdx Indices of active-high reset/seed controls (reset/init): a
 *                     boundary input that drives the embedded flip-flops to a
 *                     defined state when asserted HIGH. The preamble pulses them
 *                     to establish that state (which the engine and a faithful
 *                     gate-level export agree on) before the checked stimulus,
 *                     then holds them inactive (LOW) through the random body.
 * @param seed         RNG seed for reproducibility.
 * @param numSteps     Number of stimulus steps (each clocked step emits three samples).
 */
QVector<DiffStep> generateDifferentialVectors(
    const QVector<Element *> &switches,
    const QVector<Element *> &leds,
    Simulation *sim,
    int clockIdx,
    const QVector<int> &asyncLowIdx,
    const QVector<int> &asyncHighIdx,
    quint32 seed,
    int numSteps);

/**
 * @brief The message boxes on screen now: what Application::handleException() shows in interactive mode.
 */
inline QList<QMessageBox *> visibleMessageBoxes()
{
    QList<QMessageBox *> boxes;
    for (auto *widget : QApplication::topLevelWidgets()) {
        if (auto *box = qobject_cast<QMessageBox *>(widget); box && box->isVisible()) {
            boxes.append(box);
        }
    }
    return boxes;
}

/**
 * @brief Turns Application::interactiveMode on for its lifetime, so a failure that a guarded slot reports is shown as
 * a message box a test can count. The destructor restores the mode and closes the boxes shown meanwhile.
 *
 * Without it, the suite's default (interactiveMode off) makes a swallowed failure look the same as a reported one.
 */
struct ScopedInteractiveReports {
    ScopedInteractiveReports() : m_previous(Application::interactiveMode)
    {
        Application::interactiveMode = true;
    }

    ~ScopedInteractiveReports()
    {
        Application::interactiveMode = m_previous;
        for (auto *box : visibleMessageBoxes()) {
            box->close();
        }
    }

    ScopedInteractiveReports(const ScopedInteractiveReports &) = delete;
    ScopedInteractiveReports &operator=(const ScopedInteractiveReports &) = delete;

private:
    bool m_previous;
};

/// Returns the line edit of the label edit open in \a scene (InlineLabelEditor), or null when none is.
QLineEdit *inlineLabelEditor(Scene *scene);

} // namespace TestUtils

/// Elements of one type built in place, each at a fixed address: what a C array of one element class was. An element
/// can be neither copied nor moved, so they live in a deque, which never moves what it holds.
class ElementArray
{
public:
    /// Builds \a count elements of \a type.
    ElementArray(const ElementType type, const int count)
    {
        for (int i = 0; i < count; ++i) {
            m_elements.emplace_back(type);
        }
    }

    Element &operator[](const int index) { return m_elements[static_cast<std::size_t>(index)]; }
    const Element &operator[](const int index) const { return m_elements[static_cast<std::size_t>(index)]; }
    int size() const { return static_cast<int>(m_elements.size()); }

private:
    std::deque<Element> m_elements;
};

/**
 * @brief Helper class for building test circuits with less boilerplate
 *
 * Usage:
 *   WorkSpace workspace;
 *   CircuitBuilder builder(workspace.scene());
 *
 *   Element sw1{ElementType::InputSwitch};
 *   Element sw2{ElementType::InputSwitch};
 *   Element andGate{ElementType::And};
 *   Element led{ElementType::Led};
 *
 *   builder.add(&sw1, &sw2, &andGate, &led);
 *   builder.connect(&sw1, 0, &andGate, 0);
 *   builder.connect(&sw2, 0, &andGate, 1);
 *   builder.connect(&andGate, 0, &led, 0);
 */
class CircuitBuilder
{
public:
    explicit CircuitBuilder(Scene *scene);

    /**
     * @brief Add a single element to the scene
     */
    void addElement(Element *elm);

    /**
     * @brief Add multiple elements to the scene (variadic template)
     */
    template<typename... Args>
    void add(Args *...elements)
    {
        (addElement(elements), ...);
    }

    /**
     * @brief Create a connection between two elements and add to scene
     * @param from Source element
     * @param fromPort Output port index
     * @param to Destination element
     * @param toPort Input port index
     * @return Pointer to created connection
     */
    Connection *connect(Element *from, int fromPort,
                           Element *to, int toPort);

    /**
     * @brief Get the scene
     */
    Scene *scene() const { return m_scene; }

    /**
     * @brief Get the simulation from the scene
     */
    Simulation *simulation() const;

    /**
     * @brief Initialize and return simulation
     */
    Simulation *initSimulation();

    /**
     * @brief Create a connection using output port label
     * @param from Source element
     * @param fromLabel Output port label on source element
     * @param to Destination element
     * @param toPort Input port index on destination element
     * @return Pointer to created connection
     */
    Connection *connect(Element *from, const QString &fromLabel,
                           Element *to, int toPort);

    /**
     * @brief Create a connection using input port label
     * @param from Source element
     * @param fromPort Output port index on source element
     * @param to Destination element
     * @param toLabel Input port label on destination element
     * @return Pointer to created connection
     */
    Connection *connect(Element *from, int fromPort,
                           Element *to, const QString &toLabel);

    /**
     * @brief Create a connection using both port labels
     * @param from Source element
     * @param fromLabel Output port label on source element
     * @param to Destination element
     * @param toLabel Input port label on destination element
     * @return Pointer to created connection
     */
    Connection *connect(Element *from, const QString &fromLabel,
                           Element *to, const QString &toLabel);

private:
    Scene *m_scene;

    /**
     * @brief Port direction traits for template-based port access
     */
    struct InputPortTraits
    {
        static int count(Element *elm);
        static class Port *port(Element *elm, int idx);
        static const char *portType();
        static const char *noPortsMessage();
    };

    struct OutputPortTraits
    {
        static int count(Element *elm);
        static class Port *port(Element *elm, int idx);
        static const char *portType();
        static const char *noPortsMessage();
    };

    /**
     * @brief Generic implementation for finding port by label
     * @tparam PortTraits Traits specifying input or output port access
     */
    template<typename PortTraits>
    int portByLabelImpl(Element *element, const QString &label);

    /**
     * @brief Generic implementation for getting available ports list
     * @tparam PortTraits Traits specifying input or output port access
     */
    template<typename PortTraits>
    QString availablePortsImpl(Element *element) const;

    /**
     * @brief Find input port index by label (for IC elements)
     * @param element The IC element
     * @param label Port label to search for
     * @return Port index (0-based)
     * @throws std::runtime_error if port not found
     */
    int inputPortByLabel(Element *element, const QString &label);

    /**
     * @brief Find output port index by label (for IC elements)
     * @param element The IC element
     * @param label Port label to search for
     * @return Port index (0-based)
     * @throws std::runtime_error if port not found
     */
    int outputPortByLabel(Element *element, const QString &label);
};
