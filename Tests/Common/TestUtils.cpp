// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Common/TestUtils.h"

#include <algorithm>
#include <limits>
#include <memory>
#include <vector>

#ifdef Q_OS_WIN
#include <windows.h>
#else
#include <ctime>
#endif

#include <QAbstractButton>
#include <QCoreApplication>
#include <QDir>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QLineEdit>
#include <QPainter>
#include <QRandomGenerator>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

#include "App/Core/Application.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"

namespace TestUtils {

void setupTestEnvironment()
{
#if defined(Q_OS_UNIX) && !defined(Q_OS_MACOS) && !defined(Q_OS_WASM)
    // Default to headless, but never clobber an explicit choice — CI workflows
    // and developers set QT_QPA_PLATFORM to pick the platform per-OS (e.g.
    // xcb to exercise native window-activation timing locally).
    //
    // Q_OS_UNIX rather than Q_OS_LINUX: GNU/Hurd is not Linux (Qt defines
    // Q_OS_HURD for __GNU__), so it was left running the gui suite against a
    // real platform plugin, and Debian's hurd-amd64 and hurd-i386 builds fail
    // there on exactly the test that stalled on Windows before that lane was
    // pinned offscreen. macOS keeps its current behaviour, where CI pins the
    // platform explicitly instead. Q_OS_WASM is excluded too -- Qt's own
    // qsystemdetection.h leaves it under Q_OS_UNIX (only Q_OS_WIN #undefs it),
    // and Emscripten has no offscreen platform plugin to select. Currently
    // moot (wasm.yml builds only the `wiredpanda` target, never
    // `test_wiredpanda`), but nothing should depend on that CI detail to stay
    // correct if a wasm test target is ever added.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    // Disable input method plugins — ibus daemon is single-threaded and serializes
    // parallel test startup, causing 8 processes to take 4s instead of 0.06s.
    if (!qEnvironmentVariableIsSet("QT_IM_MODULES")) {
        qputenv("QT_IM_MODULES", "none");
    }
#endif
    // Write the log to the process's own streams, never clobbering an explicit choice. Qt sends a process's output
    // elsewhere when it decides no terminal is attached -- on Windows a process without a console window, as Windows
    // CI and an agent's shell start it, prints nothing to stdout or stderr: ctest shows no output, and a test that
    // reads the output of a test run it starts finds none. Set here, it holds for every run, CI's included, and for
    // the processes a test starts, which inherit it.
    if (!qEnvironmentVariableIsSet("QT_FORCE_STDERR_LOGGING")) {
        qputenv("QT_FORCE_STDERR_LOGGING", "1");
    }
    // Redirect QSettings to a per-process temporary directory. Settings uses
    // IniFormat/UserScope, so without this every test that touches Settings::
    // (recent files, theme, language, autosave lists) reads and WRITES the
    // developer's real ~/.config/GIBIS-UNIFESP/wiRedPanda.ini. Must run before
    // the first QSettings instance is created (this function is called at the
    // top of runTestSuite(), before Application is constructed).
    static QTemporaryDir settingsDir;
    if (settingsDir.isValid()) {
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settingsDir.path());
    }

    // Redirect QStandardPaths::AppDataLocation (and the other locations Qt's test
    // mode covers) to a per-process sandbox. Without this, ExerciseTourResources::
    // managedContentDir() and anything else touching AppDataLocation creates and
    // writes into the developer's/CI runner's real
    // ~/.local/share/GIBIS-UNIFESP/wiRedPanda — confirmed accumulating thousands of
    // leaked autosave files and stray test-category folders across real test runs.
    QStandardPaths::setTestModeEnabled(true);

    // Force Qt's own dialog widgets everywhere. The AutoDismisser infrastructure drives
    // dialogs by qobject_cast-ing shown widgets -- QMessageBox here, QFileDialog in the
    // file-dialog tests -- which only works when Qt draws them itself. On Windows the platform's native file
    // dialog opens instead, no Qt widget is ever shown, the dismisser never fires, and the
    // test sits until QTEST_FUNCTION_TIMEOUT turns into a qFatal -- the whole class then
    // aborts, so the functions after it never run either. Linux passes today only because
    // the offscreen platform has no native dialogs to prefer; this states the requirement
    // rather than inheriting it from the QPA plugin.
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);

    Comment::setVerbosity(-1);
    Application::interactiveMode = false;   // Suppress UI dialogs in tests
    Application::renderingEnabled = false;  // Skip wire-geometry work — tests never paint
    Application::migrationEnabled = false;  // Preserve backward-compatibility test files as-is
}

void configureApp()
{
    QCoreApplication::setOrganizationName("GIBIS-UNIFESP");
    QCoreApplication::setApplicationName("wiRedPanda");
    QCoreApplication::setApplicationVersion(APP_VERSION);
}

std::unique_ptr<WorkSpace> createWorkspace()
{
    return std::make_unique<WorkSpace>();
}

QString examplesDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/../Examples/";
}

QString backwardCompatibilityDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/../Tests/BackwardCompatibility/";
}

QString cpuComponentsDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/Integration/IC/Components/";
}

QString arduinoExpectedDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/Integration/Arduino/";
}

QString systemVerilogExpectedDir()
{
    return QString(QUOTE(CURRENTDIR)) + "/Integration/SystemVerilog/";
}

Status inputStatus(Element *elm, int port)
{
    // Unreachable in any correctly-written test: this guards against a test-author mistake
    // (wrong port index/element), and qFatal() aborts the whole process -- there is no way
    // to exercise it without crashing the test binary itself.
    auto *inputPort = elm->inputPort(port);
    if (!inputPort) {
        qFatal("FATAL ERROR in inputStatus():\n" // LCOV_EXCL_LINE
               "  Attempted to read input port %d from element %s\n" // LCOV_EXCL_LINE
               "  Element type: %s\n" // LCOV_EXCL_LINE
               "  Element has ZERO input ports!\n" // LCOV_EXCL_LINE
               "  This element may only have OUTPUT ports (e.g., InputSwitch)\n" // LCOV_EXCL_LINE
               "  Use outputStatus() to read output ports, or read downstream elements to verify signal propagation.", // LCOV_EXCL_LINE
               port, qPrintable(elm->translatedName()), elm->metaObject()->className()); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    return inputPort->status();
}

Status outputStatus(Element *elm, int port)
{
    // Unreachable in any correctly-written test: same class as inputStatus()'s guard above.
    auto *outputPort = elm->outputPort(port);
    if (!outputPort) {
        qFatal("FATAL ERROR in outputStatus():\n" // LCOV_EXCL_LINE
               "  Attempted to read output port %d from element %s\n" // LCOV_EXCL_LINE
               "  Element type: %s\n" // LCOV_EXCL_LINE
               "  Element has no output port at this index!\n" // LCOV_EXCL_LINE
               "  Check that the port index is within valid range for this element type", // LCOV_EXCL_LINE
               port, qPrintable(elm->translatedName()), elm->metaObject()->className()); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    return outputPort->status();
}

bool Bits::isLevel() const
{
    return std::all_of(m_statuses.cbegin(), m_statuses.cend(), [](const Status status) {
        return (status == Status::Active) || (status == Status::Inactive);
    });
}

int Bits::spelled() const
{
    int number = 0;
    for (int bit = 0; bit < m_statuses.size(); ++bit) {
        if (m_statuses.at(bit) == Status::Active) {
            number |= (1 << bit);
        }
    }
    return number;
}

int Bits::value() const
{
    if (!isLevel()) {
        QTest::qFail(qPrintable(QString("the bits %1 are not all levels").arg(text())), __FILE__, __LINE__);
        return -1;
    }
    return spelled();
}

QString statusText(const Status status)
{
    switch (status) {
    case Status::Inactive: return QStringLiteral("0");
    case Status::Active:   return QStringLiteral("1");
    case Status::Unknown:  return QStringLiteral("U");
    case Status::Error:    return QStringLiteral("E");
    }
    return QStringLiteral("?");
}

QString Bits::text() const
{
    QString text;
    for (auto it = m_statuses.crbegin(); it != m_statuses.crend(); ++it) {
        text += statusText(*it);
    }
    return text;
}

char *toString(const Bits &bits)
{
    return QTest::toString(bits.text());
}

int countConnections(Scene *scene)
{
    int count = 0;
    auto items = scene->items();
    for (auto *item : std::as_const(items)) {
        if (qgraphicsitem_cast<Connection *>(item)) {
            ++count;
        }
    }
    return count;
}

QList<Connection *> sceneConnections(Scene *scene)
{
    QList<Connection *> connections;
    auto items = scene->items();
    for (auto *item : std::as_const(items)) {
        if (auto *conn = qgraphicsitem_cast<Connection *>(item)) {
            connections.append(conn);
        }
    }
    return connections;
}

void setMultiBitInput(const QVector<Element *> &inputs, int value)
{
    for (int i = 0; i < inputs.size(); ++i) {
        const bool bit = (value >> i) & 1;
        inputs[i]->setParam(ParamId::On, bit);
    }
}

void clockCycle(Simulation *simulation, Element *clk)
{
    // Unreachable in any correctly-written test: same class as inputStatus()'s guard above.
    if (!simulation) {
        qFatal("FATAL ERROR in clockCycle(): Simulation pointer is nullptr"); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    if (!clk) {
        qFatal("FATAL ERROR in clockCycle(): Clock switch pointer is nullptr"); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    // Complete clock pulse: ensure rising edge followed by falling edge
    // This guarantees a rising edge occurs regardless of initial state
    clk->setParam(ParamId::On, true);  // Rising edge (triggers latch on edge-triggered flip-flops)
    simulation->update();
    clk->setParam(ParamId::On, false); // Falling edge (return to low for next cycle)
    simulation->update();
}

void initSrc(Element &elm) { elm.initSimulationVectors(0, 1); }
void initElm(Element &elm) { elm.initSimulationVectors(elm.inputSize(), elm.outputSize()); }

void clockToggle(Simulation *simulation, Element *clk)
{
    // Unreachable in any correctly-written test: same class as inputStatus()'s guard above.
    if (!simulation) {
        qFatal("FATAL ERROR in clockToggle(): Simulation pointer is nullptr"); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    if (!clk) {
        qFatal("FATAL ERROR in clockToggle(): Clock switch pointer is nullptr"); // LCOV_EXCL_LINE
    } // LCOV_EXCL_LINE
    // Single edge toggle for fine-grained clock control
    clk->setParam(ParamId::On, !clk->param<bool>(ParamId::On));
    simulation->update();
}

bool pixmapHasInk(const QPixmap &pixmap)
{
    const QImage image = pixmap.toImage();
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (qAlpha(image.pixel(x, y)) != 0) {
                return true;
            }
        }
    }
    return false;
}

bool waitFor(const std::function<bool()> &pred, int timeoutMs)
{
    return QTest::qWaitFor(pred, timeoutMs);
}

QString ThreadCpuTimer::unit()
{
#ifdef Q_OS_WIN
    return QStringLiteral("cycles");
#else
    return QStringLiteral("ns");
#endif
}

qint64 ThreadCpuTimer::now()
{
#ifdef Q_OS_WIN
    ULONG64 cycles = 0;
    QueryThreadCycleTime(GetCurrentThread(), &cycles);
    return static_cast<qint64>(cycles);
#else
    // A system without a clock for each thread gives the process's CPU time, the suite's other threads being idle while
    // a test times its own
    timespec time{};
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time) != 0) {
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &time);
    }
    return (static_cast<qint64>(time.tv_sec) * 1000000000) + time.tv_nsec;
#endif
}

namespace FanOutGrowthDetail {

/// Not gates fed by wires, owned for as long as a test times them; each gate's ports delete its wires.
struct WiredGates {
    std::vector<std::unique_ptr<Element>> owned;
    QVector<Element *> elements;
};

/// Returns \a wires Not gates each fed by a wire: all from one source gate when \a fanOut, else each from its own.
WiredGates wireGates(const int wires, const bool fanOut)
{
    WiredGates gates;
    const auto add = [&gates] {
        gates.owned.emplace_back(ElementFactory::buildElement(ElementType::Not));
        gates.elements.append(gates.owned.back().get());
        return gates.elements.constLast();
    };
    Element *source = fanOut ? add() : nullptr;
    for (int i = 0; i < wires; ++i) {
        Element *from = fanOut ? source : add();
        Element *to = add();
        auto *wire = new Connection();
        wire->setStartPort(from->outputPort());
        wire->setEndPort(to->inputPort());
    }
    return gates;
}

} // namespace FanOutGrowthDetail

double fanOutGrowth(const std::function<bool(const QVector<Element *> &)> &pass, const int fewWires, const int manyWires)
{
    const auto bestRatio = [&pass](const int wires) {
        const auto fanOut = FanOutGrowthDetail::wireGates(wires, true);
        const auto spread = FanOutGrowthDetail::wireGates(wires, false);
        qint64 bestFanOut = std::numeric_limits<qint64>::max();
        qint64 bestSpread = std::numeric_limits<qint64>::max();
        ThreadCpuTimer timer;
        for (int run = 0; run < 9; ++run) {
            timer.start();
            const bool fanOutRight = pass(fanOut.elements);
            const qint64 fanOutTime = timer.elapsed();
            timer.start();
            const bool spreadRight = pass(spread.elements);
            const qint64 spreadTime = timer.elapsed();
            if (!fanOutRight || !spreadRight) {
                return 0.0;
            }
            bestFanOut = std::min(bestFanOut, fanOutTime);
            bestSpread = std::min(bestSpread, spreadTime);
        }
        return static_cast<double>(bestFanOut) / static_cast<double>(std::max<qint64>(bestSpread, 1));
    };
    const double fewRatio = bestRatio(fewWires);
    const double manyRatio = bestRatio(manyWires);
    return ((fewRatio > 0) && (manyRatio > 0)) ? (manyRatio / fewRatio) : 0.0;
}

AutoDismisser::AutoDismisser(std::function<bool(QWidget *)> handler)
{
    // Scan all top-level widgets rather than only activeModalWidget():
    // window activation is asynchronous on native platforms (macOS), so a
    // dialog can be visible and modal-blocking before it becomes "active".
    // Each handler applies its own widget filter — QMessageBox::about(), for
    // example, is shown NON-modal on native macOS, so a blanket modality
    // check here would skip it.
    m_timer.setInterval(10);
    QObject::connect(&m_timer, &QTimer::timeout, &m_timer, [this, handler = std::move(handler)] {
        const auto widgets = QApplication::topLevelWidgets();
        for (QWidget *w : widgets) {
            if (w->isVisible() && handler(w)) {
                ++m_dismissCount;
            }
        }
    });
    m_timer.start();
}

AutoDismisser AutoDismisser::closeAnyModal()
{
    return AutoDismisser([](QWidget *w) {
        // Message boxes included regardless of modality (macOS About boxes);
        // anything else only when it's actually modal-blocking.
        if (w->isModal() || qobject_cast<QMessageBox *>(w)) {
            w->close();
            return true;
        }
        return false;
    });
}

AutoDismisser AutoDismisser::acceptMessageBox()
{
    return AutoDismisser([](QWidget *w) {
        if (auto *msgBox = qobject_cast<QMessageBox *>(w)) {
            msgBox->accept();
            return true;
        }
        return false;
    });
}

AutoDismisser AutoDismisser::clickMessageBoxButton(const QString &text)
{
    return AutoDismisser([text](QWidget *w) {
        auto *msgBox = qobject_cast<QMessageBox *>(w);
        if (!msgBox) {
            return false;
        }
        // Qt mnemonic-decorates some standard buttons (e.g. "&Yes", "N&o to All"):
        // strip the marker on both sides so callers can pass the plain label.
        QString target = text;
        target.remove(u'&');
        const auto buttons = msgBox->buttons();
        for (auto *btn : buttons) {
            QString btnText = btn->text();
            btnText.remove(u'&');
            if (btnText == target) {
                btn->click();
                return true;
            }
        }
        return false;
    });
}

AutoDismisser AutoDismisser::answerMessageBox(QMessageBox::StandardButton answer)
{
    return AutoDismisser([answer](QWidget *w) {
        auto *msgBox = qobject_cast<QMessageBox *>(w);
        if (!msgBox) {
            return false;
        }
        if (auto *btn = msgBox->button(answer)) {
            btn->click();
            return true;
        }
        return false;
    });
}

QImage renderElementForComparison(QGraphicsScene *scene, Element *elm, QPoint &centerOut)
{
    // Render 1:1 from an integer-aligned source rect so every orientation rasterises scene
    // content at the same scale and sub-pixel phase — a fractional source origin would shift
    // antialiasing between renders and defeat pixel comparison.
    const QRect source = elm->sceneBoundingRect().toAlignedRect();
    QImage image(source.size(), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);

    QPainter painter(&image);
    scene->render(&painter, QRectF(image.rect()), source);
    painter.end();

    // pixmapCenter() is already an absolute point in the element's local frame (it derives from
    // boundingRect().center() for procedural-render elements like IC/TruthTable) — no topLeft
    // offset needed on top of it.
    const QPointF centerScene = elm->mapToScene(elm->pixmapCenter());
    centerOut = (centerScene - source.topLeft()).toPoint();
    return image;
}

int alignedMismatch(const QImage &a, const QPoint ca, const QImage &b, const QPoint cb,
                     const int halfSize, const int tolerance)
{
    int best = std::numeric_limits<int>::max();

    for (int oy = -2; oy <= 2; ++oy) {
        for (int ox = -2; ox <= 2; ++ox) {
            int count = 0;
            for (int dy = -halfSize; dy < halfSize; ++dy) {
                for (int dx = -halfSize; dx < halfSize; ++dx) {
                    const QColor pa = a.pixelColor(ca + QPoint(dx, dy));
                    const QColor pb = b.pixelColor(cb + QPoint(dx + ox, dy + oy));
                    if (qAbs(pa.red() - pb.red()) > tolerance
                        || qAbs(pa.green() - pb.green()) > tolerance
                        || qAbs(pa.blue() - pb.blue()) > tolerance) {
                        ++count;
                    }
                }
            }
            best = qMin(best, count);
        }
    }

    return best;
}

QVector<DiffStep> generateDifferentialVectors(
    const QVector<Element *> &switches,
    const QVector<Element *> &leds,
    Simulation *sim,
    const int clockIdx,
    const QVector<int> &asyncLowIdx,
    const QVector<int> &asyncHighIdx,
    const quint32 seed,
    const int numSteps)
{
    QVector<DiffStep> steps;
    QRandomGenerator rng(seed);
    const QSet<int> asyncSet(asyncLowIdx.cbegin(), asyncLowIdx.cend());
    const QSet<int> asyncHighSet(asyncHighIdx.cbegin(), asyncHighIdx.cend());

    auto captureInputs = [&]() {
        QVector<int> bits;
        bits.reserve(switches.size());
        for (auto *sw : switches) {
            bits.append(sw->param<bool>(ParamId::On) ? 1 : 0);
        }
        return bits;
    };
    auto captureOutputs = [&]() {
        QVector<int> bits;
        bits.reserve(leds.size());
        for (auto *led : leds) {
            // The export is checked against a level, so an Unknown or Error output is the engine's, not a 0.
            const Status status = inputStatus(led, 0);
            if ((status != Status::Active) && (status != Status::Inactive)) {
                QTest::qFail(qPrintable(QString("the engine's output %1 is not a level").arg(led->translatedName())),
                             __FILE__, __LINE__);
            }
            bits.append((status == Status::Active) ? 1 : 0);
        }
        return bits;
    };
    auto record = [&]() {
        steps.append({captureInputs(), captureOutputs()});
    };
    // A setup step drives inputs but records no expected output, so the testbench
    // replays it without checking. Used for the reset preamble, which brings a
    // freshly seeded comb-loop latch to a defined state both the engine and the
    // export agree on before the checked stimulus begins.
    auto recordSetup = [&]() {
        steps.append({captureInputs(), {}});
    };
    // Settle the engine to a fixed point after each input change before sampling.
    // A SINGLE update is not enough for gated-clock multi-cycle designs: the
    // combinational path that feeds the flip-flops (cycle-counter → decode →
    // enable) needs several passes to converge, and a non-settled D would be
    // captured at the next clock edge, drifting the engine's state one cycle off
    // the exported (non-blocking) SystemVerilog. The committed engine semantics
    // are validated against iverilog only at the settled fixed point, so we
    // reproduce the same multi-pass settle the original stimulus used.
    constexpr int kSettleIterations = 20;
    auto settle = [&]() {
        for (int u = 0; u < kSettleIterations; ++u) {
            sim->update();
        }
    };

    // Initial (unrecorded) settle: clock and data LOW, active-low async controls
    // HIGH (inactive). This matches the testbench's t=0 init.
    for (int i = 0; i < switches.size(); ++i) {
        switches[i]->setParam(ParamId::On, asyncSet.contains(i));
    }
    settle();

    // Reset preamble (SETUP, not checked): a cross-coupled flip-flop powers on
    // into a free-running bistable state the engine and a faithful gate-level
    // export resolve to *opposite* values. The export's seeded latch regs start
    // at the metastable (0,0) point, and a *single* async assert can't climb out
    // of it (and a clock pulse there only corrupts it). Asserting BOTH controls
    // at once injects the input events that drive the latch off (0,0); releasing
    // all but one then leaves a single async control asserted, which forces a
    // defined state the engine and export agree on. No clock pulse is needed —
    // async preset/clear set the latch directly. These steps are replayed by the
    // testbench but not checked, so checks begin from the settled state.
    if (!asyncLowIdx.isEmpty()) {
        for (const int idx : asyncLowIdx) {
            switches[idx]->setParam(ParamId::On, false);              // assert all (active-low)
        }
        settle();
        recordSetup();
        for (int i = 1; i < asyncLowIdx.size(); ++i) {
            switches[asyncLowIdx[i]]->setParam(ParamId::On, true); // release all but the first
        }
        settle();
        recordSetup();
        switches[asyncLowIdx.first()]->setParam(ParamId::On, true);   // release; state now held
        settle();
        recordSetup();
    }

    // Active-high reset/seed preamble (SETUP, not checked): a counter or register
    // exposes an active-HIGH Reset/Init that drives its embedded flip-flops to a
    // defined state (0 for Reset, the seed pattern for Init). Without it the
    // run starts from the flip-flops' ambiguous power-on value, which the engine
    // (settles q=1) and a faithful gate-level export (settles q=0) resolve
    // oppositely. Pulse it HIGH then release so both begin the checked stimulus
    // from the same defined state; it stays inactive (LOW) for the random body.
    // A synchronous reset (one gated into a D path) acts only on a clock edge, so
    // the clock is pulsed while it is asserted; an asynchronous one ignores the edge.
    if (!asyncHighIdx.isEmpty()) {
        for (const int idx : asyncHighIdx) {
            switches[idx]->setParam(ParamId::On, true);               // assert reset/seed
        }
        settle();
        recordSetup();
        if (clockIdx >= 0) {
            switches[clockIdx]->setParam(ParamId::On, true);          // rising edge under reset
            settle();
            recordSetup();
            switches[clockIdx]->setParam(ParamId::On, false);
            settle();
            recordSetup();
        }
        for (const int idx : asyncHighIdx) {
            switches[idx]->setParam(ParamId::On, false);              // release; state now held
        }
        settle();
        recordSetup();
    }

    // One random stimulus step; `sample` takes each state the step passes through.
    auto randomStep = [&](const auto &sample) {
        // Randomise non-clock, non-async inputs (stable across the clock pulse so
        // an edge-triggered element captures a defined value).
        for (int i = 0; i < switches.size(); ++i) {
            if (i == clockIdx || asyncSet.contains(i) || asyncHighSet.contains(i)) {
                continue;
            }
            switches[i]->setParam(ParamId::On, (rng.generate() & 1U) != 0U);
        }
        // Hold async controls inactive during synchronous operation: the preamble
        // already established a defined state, so the random body exercises the
        // clocked data path. (Asserting async mid-run only adds metastable corners
        // where iverilog's comb-loop evaluation and the engine's settle diverge on
        // undefined behaviour — not export defects.)
        for (const int idx : asyncLowIdx) {
            switches[idx]->setParam(ParamId::On, true);
        }
        // Hold active-high reset/seed inactive (LOW) during synchronous operation.
        for (const int idx : asyncHighIdx) {
            switches[idx]->setParam(ParamId::On, false);
        }

        if (clockIdx >= 0) {
            // Change data ONLY while the clock is stable (currently LOW), then
            // pulse the clock. This keeps every clock edge — rising AND falling —
            // free of a simultaneous data change, so an edge-triggered element
            // captures deterministically (no setup-time race between the engine's
            // and the export's evaluation order). Sampling at clock-HIGH also
            // makes the check edge-polarity sensitive.
            settle();
            sample();                       // new data, clock LOW
            switches[clockIdx]->setParam(ParamId::On, true);
            settle();
            sample();                       // rising edge (data stable)
            switches[clockIdx]->setParam(ParamId::On, false);
            settle();
            sample();                       // falling edge (data stable)
        } else {
            settle();
            sample();
        }
    };
    const auto allLevels = [&]() {
        for (auto *led : leds) {
            const Status status = inputStatus(led, 0);
            if ((status != Status::Active) && (status != Status::Inactive)) {
                return false;
            }
        }
        return true;
    };

    // Warm-up (SETUP, not checked): a circuit with no reset (a counter loaded
    // only by its Load input, a shift register) reads Unknown until its random
    // stimulus has driven it to a defined state, so those steps run unrecorded
    // until every output is a level. Bounded: a circuit still Unknown after the
    // bound fails in the checked run below.
    constexpr int kWarmupSteps = 64;
    for (int w = 0; (w < kWarmupSteps) && !allLevels(); ++w) {
        randomStep(recordSetup);
    }

    for (int s = 0; s < numSteps; ++s) {
        randomStep(record);
    }

    return steps;
}

ScopedWatcherOpen::ScopedWatcherOpen(const QString &path)
#if !defined(Q_OS_WIN)
    : m_file(path)
#endif
{
#if defined(Q_OS_WIN)
    const QString native = QDir::toNativeSeparators(path);
    const HANDLE handle = CreateFileW(reinterpret_cast<const wchar_t *>(native.utf16()), FILE_READ_ATTRIBUTES,
                                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                      FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    m_handle = (handle == INVALID_HANDLE_VALUE) ? nullptr : handle;
    m_open = (m_handle != nullptr);
#else
    m_open = m_file.open(QIODevice::ReadOnly);
#endif
}

ScopedWatcherOpen::~ScopedWatcherOpen()
{
#if defined(Q_OS_WIN)
    if (m_handle) {
        CloseHandle(m_handle);
    }
#endif
}

QImage drawBody(const Element &element, const Theme theme, const bool gray)
{
    ThemeAttributes attributes;
    {
        // ThemeAttributes::setTheme() sets the application's palette too, which the guard puts back
        const ScopedThemeOverride guard;
        attributes.setTheme(theme);
    }
    const QRect bounds = element.boundingRect().toAlignedRect();
    QImage image(bounds.size() * 2, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    painter.scale(2, 2);
    painter.translate(-bounds.topLeft());
    ElementPresenter::of(element.elementType()).paintBody(painter, element, BodyContext{attributes});
    painter.end();
    return gray ? image.convertToFormat(QImage::Format_Grayscale8) : image;
}

QLineEdit *inlineLabelEditor(Scene *scene)
{
    for (auto *item : scene->items()) {
        if (auto *proxy = qgraphicsitem_cast<QGraphicsProxyWidget *>(item)) {
            if (auto *lineEdit = qobject_cast<QLineEdit *>(proxy->widget())) {
                return lineEdit;
            }
        }
    }
    return nullptr;
}
} // namespace TestUtils

// CircuitBuilder implementation

CircuitBuilder::CircuitBuilder(Scene *scene)
    : m_scene(scene)
{
}

// Trait implementations
int CircuitBuilder::InputPortTraits::count(Element *elm)
{
    return elm->inputSize();
}

Port *CircuitBuilder::InputPortTraits::port(Element *elm, int idx)
{
    return elm->inputPort(idx);
}

const char *CircuitBuilder::InputPortTraits::portType()
{
    return "input";
}

const char *CircuitBuilder::InputPortTraits::noPortsMessage()
{
    return "[No input ports available]";
}

int CircuitBuilder::OutputPortTraits::count(Element *elm)
{
    return elm->outputSize();
}

Port *CircuitBuilder::OutputPortTraits::port(Element *elm, int idx)
{
    return elm->outputPort(idx);
}

const char *CircuitBuilder::OutputPortTraits::portType()
{
    return "output";
}

const char *CircuitBuilder::OutputPortTraits::noPortsMessage()
{
    return "[No output ports available]";
}

// Generic template implementations
template<typename PortTraits>
int CircuitBuilder::portByLabelImpl(Element *element, const QString &label)
{
    if (!element) {
        qFatal("FATAL ERROR in CircuitBuilder::portByLabel(): Element is nullptr");
    }

    int portCount = PortTraits::count(element);
    for (int i = 0; i < portCount; ++i) {
        auto *port = PortTraits::port(element, i);
        if (port && port->name() == label) {
            return i;
        }
    }

    QString errorMsg = QString(
        "FATAL ERROR in CircuitBuilder::portByLabel():\n"
        "  %1 port '%2' not found on element '%3'\n"
        "  Available %1 ports:\n    %4"
    ).arg(PortTraits::portType(),
          label,
          element->translatedName(),
          availablePortsImpl<PortTraits>(element));

    qFatal("%s", qPrintable(errorMsg));
    return -1;
}

template<typename PortTraits>
QString CircuitBuilder::availablePortsImpl(Element *element) const
{
    if (!element) {
        return "ERROR: Element is nullptr";
    }

    QStringList ports;
    int portCount = PortTraits::count(element);

    if (portCount == 0) {
        return PortTraits::noPortsMessage();
    }

    for (int i = 0; i < portCount; ++i) {
        auto *port = PortTraits::port(element, i);
        if (port) {
            QString portName = port->name().isEmpty() ? "(unnamed)" : port->name();
            ports.append(QString("[%1] %2").arg(i).arg(portName));
        } else {
            ports.append(QString("[%1] (port is null)").arg(i));
        }
    }

    return ports.join("\n    ");
}

void CircuitBuilder::addElement(Element *elm)
{
    if (!m_scene) {
        qFatal("FATAL ERROR in CircuitBuilder::addElement(): Scene is nullptr");
    }
    if (!elm) {
        qFatal("FATAL ERROR in CircuitBuilder::addElement(): Element is nullptr");
    }
    m_scene->addItem(elm);
}

Connection *CircuitBuilder::connect(Element *from, int fromPort,
                                        Element *to, int toPort)
{
    if (!m_scene) {
        qFatal("FATAL ERROR in CircuitBuilder::connect(): Scene is nullptr");
    }
    if (!from) {
        qFatal("FATAL ERROR in CircuitBuilder::connect(): 'from' element is nullptr");
    }
    if (!to) {
        qFatal("FATAL ERROR in CircuitBuilder::connect(): 'to' element is nullptr");
    }

    auto *fromOutput = from->outputPort(fromPort);
    if (!fromOutput) {
        qFatal("FATAL ERROR in CircuitBuilder::connect():\n"
               "  'from' element %s (type: %s) has no output port %d\n"
               "  Check that the port index is within valid range for this element type",
               qPrintable(from->translatedName()),
               from->metaObject()->className(),
               fromPort);
    }

    auto *toInput = to->inputPort(toPort);
    if (!toInput) {
        qFatal("FATAL ERROR in CircuitBuilder::connect():\n"
               "  'to' element %s (type: %s) has no input port %d\n"
               "  Check that the port index is within valid range for this element type",
               qPrintable(to->translatedName()),
               to->metaObject()->className(),
               toPort);
    }

    auto *conn = new Connection();
    conn->setStartPort(fromOutput);
    conn->setEndPort(toInput);
    m_scene->addItem(conn);
    return conn;
}

Simulation *CircuitBuilder::simulation() const
{
    if (!m_scene) {
        qWarning("WARNING in CircuitBuilder::simulation(): Scene is nullptr");
        return nullptr;
    }
    auto *sim = m_scene->simulation();
    if (!sim) {
        qWarning("WARNING in CircuitBuilder::simulation(): Scene has no simulation");
    }
    return sim;
}

Simulation *CircuitBuilder::initSimulation()
{
    if (!m_scene) {
        qFatal("FATAL ERROR in CircuitBuilder::initSimulation(): Scene is nullptr");
    }
    auto *sim = m_scene->simulation();
    if (!sim) {
        qFatal("FATAL ERROR in CircuitBuilder::initSimulation(): Scene has no simulation");
    }
    sim->initialize();
    return sim;
}

int CircuitBuilder::inputPortByLabel(Element *element, const QString &label)
{
    return portByLabelImpl<InputPortTraits>(element, label);
}

int CircuitBuilder::outputPortByLabel(Element *element, const QString &label)
{
    return portByLabelImpl<OutputPortTraits>(element, label);
}

Connection *CircuitBuilder::connect(Element *from, const QString &fromLabel,
                                        Element *to, int toPort)
{
    int fromPort = outputPortByLabel(from, fromLabel);
    return connect(from, fromPort, to, toPort);
}

Connection *CircuitBuilder::connect(Element *from, int fromPort,
                                        Element *to, const QString &toLabel)
{
    int toPortIndex = inputPortByLabel(to, toLabel);
    return connect(from, fromPort, to, toPortIndex);
}

Connection *CircuitBuilder::connect(Element *from, const QString &fromLabel,
                                        Element *to, const QString &toLabel)
{
    int fromPort = outputPortByLabel(from, fromLabel);
    int toPort = inputPortByLabel(to, toLabel);
    return connect(from, fromPort, to, toPort);
}
