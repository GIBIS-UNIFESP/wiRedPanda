// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestMainWindowGui.h"

#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QMimeData>
#include <QMouseEvent>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QScreen>
#include <QScrollBar>
#include <QShortcut>
#include <QSignalSpy>
#include <QSlider>
#include <QStatusBar>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QToolBar>
#include <QTranslator>
#include <QWheelEvent>

#include "App/BeWavedDolphin/BeWavedDolphin.h"
#include "App/BeWavedDolphin/DolphinHost.h"
#include "App/Core/Application.h"
#include "App/Core/Settings.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/Clock.h"
#include "App/Element/GraphicElements/Frame.h"
#include "App/Element/GraphicElements/InputButton.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Node.h"
#include "App/Element/GraphicElements/Or.h"
#include "App/Element/IC.h"
#include "App/Exercise/ExerciseEngine.h"
#include "App/Exercise/ExerciseOverlay.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Tour/TourEngine.h"
#include "App/Tour/TourOverlay.h"
#include "App/UI/ElementEditor.h"
#include "App/UI/ElementPalette.h"
#include "App/UI/FileDialogProvider.h"
#include "App/UI/MainWindow.h"
#include "App/UI/TrashButton.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/StubFileDialogProvider.h"
#include "Tests/Common/TestUtils.h"

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

namespace MainWindowGuiHelpers {

/// A switch wired to an LED, so that as an IC its output follows its input.
static void createMWFixture(const QString &path)
{
    WorkSpace ws;
    auto *sw = new InputSwitch();
    auto *led = new Led();
    CircuitBuilder builder(ws.scene());
    builder.add(sw, led);
    builder.connect(sw, 0, led, 0);
    ws.save(path);
}

static QTabWidget *findTabs(QWidget *w)
{
    return w->findChild<QTabWidget *>("tab");
}

/// Creates a shown, focused MainWindow ready for keyboard/mouse input.
/// Forces English locale so that translated keyboard shortcuts match QTest key events.
/// Uses QApplication::setActiveWindow (deprecated but required for offscreen platform
/// where activateWindow() is a no-op since there is no window manager).
static MainWindow *createMW()
{
    Settings::setLanguage("en");
    auto *w = new MainWindow();
    w->show();
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
    QApplication::setActiveWindow(w);
QT_WARNING_POP
    return w;
}

/// Reproduces wpanda_es.ts's real "Del" -> "Supr" mistranslation without needing the
/// real .qm catalogs embedded (they aren't, see testLanguageChange), so a language
/// switch can still exercise MainWindowUi::retranslateUi() under a mistranslated
/// shortcut token.
class DelMistranslator : public QTranslator
{
public:
    QString translate(const char *context, const char *sourceText, const char *disambiguation = nullptr, int n = -1) const override
    {
        Q_UNUSED(disambiguation)
        Q_UNUSED(n)
        // Scoped to "MainWindow" only, like the real wpanda_es.ts entry -- must NOT
        // also answer Qt's own internal "QShortcut" context lookups (used by
        // QKeySequence's own PortableText parser), or the two would coincidentally
        // agree and mask the very bug this fakes.
        return (qstrcmp(context, "MainWindow") == 0 && qstrcmp(sourceText, "Del") == 0) ? QStringLiteral("Supr") : QString();
    }
};

/// A language in which every text has a mark. The names of the keys keep their meaning.
class MarkingTranslator : public QTranslator
{
public:
    static constexpr QChar kMark = u'\u00a4';

    bool isEmpty() const override { return false; }
    QString translate(const char *context, const char *sourceText, const char *disambiguation = nullptr, int n = -1) const override
    {
        Q_UNUSED(disambiguation)
        Q_UNUSED(n)
        return qstrcmp(context, "QShortcut") == 0 ? QString() : QString::fromUtf8(sourceText) + kMark;
    }
};

/// Sends a mouse click at the scene position of an element.
static void clickElement(GraphicsView *view, GraphicElement *elm, Qt::KeyboardModifiers mods = Qt::NoModifier)
{
    QPoint viewPos = view->mapFromScene(elm->scenePos());
    QTest::mouseClick(view->viewport(), Qt::LeftButton, mods, viewPos);
}

/// Sends a mouse click at a scene position.
static void clickScene(GraphicsView *view, QPointF scenePos)
{
    QPoint viewPos = view->mapFromScene(scenePos);
    QTest::mouseClick(view->viewport(), Qt::LeftButton, Qt::NoModifier, viewPos);
}

/// Sends a mouse drag from startScene to endScene in incremental steps.
static void dragElement(GraphicsView *view, QPointF startScene, QPointF endScene, int steps = 5)
{
    QPoint start = view->mapFromScene(startScene);
    QPoint end = view->mapFromScene(endScene);
    QPoint delta = (end - start) / steps;

    QTest::mousePress(view->viewport(), Qt::LeftButton, Qt::NoModifier, start);
    for (int i = 1; i <= steps; ++i) {
        QPoint pos = start + delta * i;
        QMouseEvent move(QEvent::MouseMove, pos, view->viewport()->mapToGlobal(pos),
                         Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(view->viewport(), &move);
    }
    QTest::mouseRelease(view->viewport(), Qt::LeftButton, Qt::NoModifier, end);
}

/// Sends a mouse wheel event with Ctrl held for zooming.
static void wheelZoom(GraphicsView *view, int delta)
{
    QPoint center = view->viewport()->rect().center();
    QWheelEvent wheel(QPointF(center), view->viewport()->mapToGlobal(center),
                      QPoint(0, 0), QPoint(0, delta),
                      Qt::NoButton, Qt::ControlModifier,
                      Qt::NoScrollPhase, false);
    QApplication::sendEvent(view->viewport(), &wheel);
}

// Modal dialogs are auto-dismissed via TestUtils::AutoDismisser — a polling
// RAII helper each test owns for the duration of the dialog-raising action.
// (The former one-shot singleShot(0)/activeModalWidget helpers silently
// no-op'd when the dialog wasn't active yet, leaving exec() blocked until
// Qt Test's function watchdog killed the binary.)

// Writes `content` to a fresh file under `dir` and returns its path -- used to build minimal
// hand-crafted Exercise/Tour JSON fixtures matching the real schema (App/Resources/*/README.md)
// without depending on the real bundled resources' exact content.
static QString writeJsonFixture(const QTemporaryDir &dir, const QString &name, const QString &content)
{
    QString path = dir.filePath(name);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return {};
    }
    file.write(content.toUtf8());
    file.close();
    return path;
}

} // namespace MainWindowGuiHelpers

using namespace MainWindowGuiHelpers;

namespace {

// QDesktopServices::setUrlHandler() needs a real, moc-processed slot -- a function-local class
// can't have one, so this capturer lives at namespace scope (mirrors TestExportController.cpp's
// identical helper). Requires TestMainWindowGui.moc at file end (CMake AUTOMOC convention for a
// Q_OBJECT class defined directly in a .cpp).
class MainWindowGuiUrlOpenCapturer : public QObject
{
    Q_OBJECT
public:
    QStringList urls;
public slots:
    void handle(const QUrl &url) { urls.append(url.toString()); }
};

} // namespace

// ---------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------

void TestMainWindowGui::initTestCase()
{
    QVERIFY(m_tempDir.isValid());
    m_fixtureDir = m_tempDir.path();
    createMWFixture(m_fixtureDir + "/test_circuit.panda");
}

void TestMainWindowGui::cleanup()
{
    FileDialogs::setProvider(nullptr);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCoreApplication::processEvents();
}

// ===========================================================================
// Tab management
// ===========================================================================

void TestMainWindowGui::testNewTabCreated()
{
    std::unique_ptr<MainWindow> window(createMW());
    QVERIFY(window->currentTab() != nullptr);

    auto *tabs = findTabs(window.get());
    QVERIFY(tabs);
    QCOMPARE(tabs->count(), 1);
}

void TestMainWindowGui::testCreateMultipleTabs()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    QCOMPARE(tabs->count(), 1);

    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 2);

    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 3);
}

void TestMainWindowGui::testNewTabsAreNumbered()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    QCOMPARE(tabs->tabText(0), QStringLiteral("New Project"));

    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 3);
    QCOMPARE(tabs->tabText(1), QStringLiteral("New Project 2"));
    QCOMPARE(tabs->tabText(2), QStringLiteral("New Project 3"));

    // Closing a tab frees its number; the next new tab reclaims the lowest unused one.
    tabs->tabCloseRequested(1); // removes "New Project 2"
    QCOMPARE(tabs->count(), 2);
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 3);
    QCOMPARE(tabs->tabText(tabs->currentIndex()), QStringLiteral("New Project 2"));
}

void TestMainWindowGui::testTabsMovableAndMiddleClickCloses()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->resize(1000, 700);
    QVERIFY(QTest::qWaitForWindowExposed(window.get()));
    auto *tabs = findTabs(window.get());

    // Tabs can be dragged to reorder.
    QVERIFY(tabs->isMovable());

    // Middle-clicking a tab closes it.
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 2);

    auto *bar = tabs->tabBar();
    const QRect tabRect = bar->tabRect(0);
    QVERIFY(tabRect.isValid());
    QTest::mouseClick(bar, Qt::MiddleButton, Qt::NoModifier, tabRect.center());
    QCoreApplication::processEvents();
    QCOMPARE(tabs->count(), 1);
}

void TestMainWindowGui::testRecoveredTabIsMarked()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    auto *tab = window->currentTab();

    // A fresh tab carries no recovery marker.
    QVERIFY2(!tabs->tabText(0).contains(QStringLiteral("recovered")), qPrintable(tabs->tabText(0)));

    // Simulate an autosave-recovered tab and force a title refresh via an undoable edit.
    tab->setRecovered(true);
    auto *scene = tab->scene();
    auto *view = tab->view();
    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_Delete); // dirties the stack -> title recompute
    QCoreApplication::processEvents();

    QVERIFY2(tabs->tabText(0).contains(QStringLiteral("(recovered)")), qPrintable(tabs->tabText(0)));
}

void TestMainWindowGui::testCloseTabReducesCount()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 2);

    tabs->tabCloseRequested(tabs->count() - 1);
    QCOMPARE(tabs->count(), 1);
}

void TestMainWindowGui::testSwitchTab()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    auto *firstTab = window->currentTab();
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    auto *secondTab = window->currentTab();
    QVERIFY(firstTab != secondTab);

    tabs->setCurrentIndex(0);
    QCOMPARE(window->currentTab(), firstTab);

    tabs->setCurrentIndex(1);
    QCOMPARE(window->currentTab(), secondTab);
}

void TestMainWindowGui::testCurrentTabReturnsActiveWorkspace()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tab = window->currentTab();
    QVERIFY(tab != nullptr);
    QVERIFY(tab->scene() != nullptr);
    QVERIFY(tab->simulation() != nullptr);
}

// ===========================================================================
// File operations
// ===========================================================================

void TestMainWindowGui::testOpenFile()
{
    std::unique_ptr<MainWindow> window(createMW());

    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";

    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

    QCOMPARE(guard.stub.openCallCount, 1);
    QVERIFY(!window->currentTab()->scene()->elements().isEmpty());
}

void TestMainWindowGui::testOpenCreatesNewTab()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    int countBefore = tabs->count();

    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

    QCOMPARE(tabs->count(), countBefore + 1);
}

void TestMainWindowGui::testSaveAndReload()
{
    const QString savePath = m_fixtureDir + "/save_reload.panda";

    {
        std::unique_ptr<MainWindow> window(createMW());
        auto *scene = window->currentTab()->scene();
        scene->addItem(new InputSwitch());
        scene->addItem(new And());

        ScopedFileDialogStub guard;
        guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
        QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);
        QVERIFY(QFile::exists(savePath));
    }

    {
        std::unique_ptr<MainWindow> window(createMW());
        ScopedFileDialogStub guard;
        guard.stub.openResult = savePath;
        QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

        QVERIFY(window->currentTab()->scene()->elements().size() >= 2);
    }

    QFile::remove(savePath);
}

void TestMainWindowGui::testSaveAsConflictBlocksSave()
{
    QTemporaryDir tmpDir;
    QVERIFY(tmpDir.isValid());
    const QString path1 = tmpDir.path() + "/file_a.panda";
    const QString path2 = tmpDir.path() + "/file_b.panda";
    createMWFixture(path1);
    createMWFixture(path2);

    std::unique_ptr<MainWindow> window(createMW());
    window->loadPandaFile(path1);
    window->loadPandaFile(path2);

    // Active tab is path2; attempt Save As into path1 which is open in another tab.
    ScopedFileDialogStub guard;
    guard.stub.saveResult = {path1, "Panda files (*.panda)"};

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox(); // dismiss conflict dialog with OK
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier | Qt::ShiftModifier);

    // Save was blocked: active tab is still path2.
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The Save As conflict dialog must have appeared");
    QCOMPARE(window->currentFile().absoluteFilePath(), QFileInfo(path2).absoluteFilePath());
}

void TestMainWindowGui::testSaveAsConflictSwitchToTab()
{
    QTemporaryDir tmpDir;
    QVERIFY(tmpDir.isValid());
    const QString path1 = tmpDir.path() + "/file_a.panda";
    const QString path2 = tmpDir.path() + "/file_b.panda";
    createMWFixture(path1);
    createMWFixture(path2);

    std::unique_ptr<MainWindow> window(createMW());
    window->loadPandaFile(path1);
    window->loadPandaFile(path2);

    // Active tab is path2; attempt Save As into path1 — a conflict.
    ScopedFileDialogStub guard;
    guard.stub.saveResult = {path1, "Panda files (*.panda)"};

    auto dismisser = TestUtils::AutoDismisser::clickMessageBoxButton("Switch to Tab");
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier | Qt::ShiftModifier);

    // "Switch to Tab" was clicked: the tab for path1 is now active.
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The Save As conflict dialog must have appeared");
    QCOMPARE(window->currentFile().absoluteFilePath(), QFileInfo(path1).absoluteFilePath());
}

void TestMainWindowGui::testReloadFile()
{
    std::unique_ptr<MainWindow> window(createMW());

    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

    QVERIFY(window->currentFile().exists());
    auto *scene = window->currentTab()->scene();
    int elemsBefore = static_cast<int>(scene->elements().size());

    scene->addItem(new And());
    QCOMPARE(static_cast<int>(scene->elements().size()), elemsBefore + 1);

    QTest::keyClick(window.get(), Qt::Key_F5, Qt::ControlModifier);

    QCOMPARE(static_cast<int>(window->currentTab()->scene()->elements().size()), elemsBefore);
}

// ===========================================================================
// Simulation controls
// ===========================================================================

void TestMainWindowGui::testPlayPauseToggle()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *sim = window->currentTab()->simulation();
    bool initialRunning = sim->isRunning();

    QTest::keyClick(window.get(), Qt::Key_F5);
    QVERIFY(sim->isRunning() != initialRunning);

    QTest::keyClick(window.get(), Qt::Key_F5);
    QCOMPARE(sim->isRunning(), initialRunning);
}

void TestMainWindowGui::testRestartSimulation()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);
    auto *sim = builder.initSimulation();
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);

    auto *action = window->findChild<QAction *>("actionRestart");
    QVERIFY2(action, "actionRestart not found");
    action->trigger();
    QVERIFY(window->currentTab()->simulation() != nullptr);
}

// ===========================================================================
// View toggles
// ===========================================================================

void TestMainWindowGui::testToggleWiresVisibility()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionWires");
    QVERIFY(action);
    bool initial = action->isChecked();

    QTest::keyClick(window.get(), Qt::Key_1, Qt::ControlModifier);
    QVERIFY(action->isChecked() != initial);

    QTest::keyClick(window.get(), Qt::Key_1, Qt::ControlModifier);
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testToggleGatesVisibility()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionGates");
    QVERIFY(action);
    bool initial = action->isChecked();

    QTest::keyClick(window.get(), Qt::Key_2, Qt::ControlModifier);
    QVERIFY(action->isChecked() != initial);

    QTest::keyClick(window.get(), Qt::Key_2, Qt::ControlModifier);
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testZoomInOutReset()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *view = window->currentTab()->view();

    QTest::keyClick(window.get(), Qt::Key_0, Qt::ControlModifier);
    QTransform baseTx = view->transform();

    QTest::keyClick(window.get(), Qt::Key_Equal, Qt::ControlModifier);
    QVERIFY(view->transform().m11() > baseTx.m11());

    QTest::keyClick(window.get(), Qt::Key_Minus, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_Minus, Qt::ControlModifier);
    QVERIFY(view->transform().m11() < baseTx.m11());

    QTest::keyClick(window.get(), Qt::Key_0, Qt::ControlModifier);
    QCOMPARE(view->transform().m11(), baseTx.m11());
}

void TestMainWindowGui::testZoomInAcceptsCtrlPlus()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *view = window->currentTab()->view();

    // The action advertises both Ctrl+= and Ctrl++.
    auto *action = window->findChild<QAction *>("actionZoomIn");
    QVERIFY(action);
    QVERIFY(action->shortcuts().contains(QKeySequence(QStringLiteral("Ctrl+="))));
    QVERIFY(action->shortcuts().contains(QKeySequence(QStringLiteral("Ctrl++"))));

    // And Ctrl++ actually zooms in.
    QTest::keyClick(window.get(), Qt::Key_0, Qt::ControlModifier);
    const qreal base = view->transform().m11();
    QTest::keyClick(window.get(), Qt::Key_Plus, Qt::ControlModifier);
    QVERIFY(view->transform().m11() > base);
}

void TestMainWindowGui::testFastModeToggle()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionFastMode");
    QVERIFY(action);

    bool initial = action->isChecked();
    action->trigger();
    QVERIFY(action->isChecked() != initial);

    action->trigger();
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testFullscreenToggle()
{
    std::unique_ptr<MainWindow> window(createMW());

    bool wasFull = window->isFullScreen();
    QTest::keyClick(window.get(), Qt::Key_F11);
    bool isFull = window->isFullScreen();

    if (isFull != wasFull) {
        // Confirmed empirically: this is the actual behavior under offscreen QPA on Linux
        // (isFullScreen() genuinely toggles) -- toggle back and confirm it round-trips cleanly.
        QTest::keyClick(window.get(), Qt::Key_F11);
        QCOMPARE(window->isFullScreen(), wasFull);
    } else {
        // Some platforms' headless CI doesn't honor window-state changes at all; when that's
        // the case the window must still be alive and visible, not silently broken.
        QVERIFY(window->isVisible());
    }
}

void TestMainWindowGui::testLabelsUnderIconsToggle()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionLabelsUnderIcons");
    QVERIFY(action);

    bool initial = action->isChecked();
    action->trigger();
    QVERIFY(action->isChecked() != initial);

    action->trigger();
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testUpdateChecksToggle()
{
    const bool original = Settings::updateChecksDisabled();

    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionCheckForUpdates");
    QVERIFY(action);
    QVERIFY(action->isCheckable());
    // The action reflects the (default-enabled) setting: checked == not-disabled.
    QCOMPARE(action->isChecked(), !Settings::updateChecksDisabled());

    // Toggling it flips the global opt-out and persists it.
    const bool wasDisabled = Settings::updateChecksDisabled();
    action->trigger();
    QCOMPARE(Settings::updateChecksDisabled(), !wasDisabled);
    action->trigger();
    QCOMPARE(Settings::updateChecksDisabled(), wasDisabled);

    Settings::setUpdateChecksDisabled(original);
}

// ===========================================================================
// Menu structure (#8: Exercises+Tours -> Learn; Report-Translation -> Help)
// ===========================================================================

void TestMainWindowGui::testLearnMenuHostsExercisesAndToursAsSubmenus()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *menuLearn = window->findChild<QMenu *>("menuLearn");
    QVERIFY2(menuLearn, "menuLearn not found -- Exercises/Tours consolidation missing");

    auto *menuExercises = window->findChild<QMenu *>("menuExercises");
    auto *menuTours = window->findChild<QMenu *>("menuTours");
    QVERIFY(menuExercises);
    QVERIFY(menuTours);

    // Re-parented as submenus, not flattened -- the two-category structure must survive.
    QCOMPARE(menuLearn->actions().contains(menuExercises->menuAction()), true);
    QCOMPARE(menuLearn->actions().contains(menuTours->menuAction()), true);

    // The old standalone menu no longer exists as a separate top-level menu.
    QVERIFY(!window->findChild<QMenu *>("menuTranslation"));

    // populateContentMenu() (MainWindow::setupExercisesMenu/setupToursMenu) still drives both
    // submenus via aboutToShow -- re-parenting under menuLearn must not have disturbed that
    // wiring, since it's keyed off object identity, not the menu's position in the menu bar.
    emit menuExercises->aboutToShow();
    QVERIFY2(!menuExercises->isEmpty(), "menuExercises did not populate after re-parenting under menuLearn");
    emit menuTours->aboutToShow();
    QVERIFY2(!menuTours->isEmpty(), "menuTours did not populate after re-parenting under menuLearn");
}

void TestMainWindowGui::testReportTranslationErrorReachableViaHelpMenu()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *menuHelp = window->findChild<QMenu *>("menuHelp");
    QVERIFY(menuHelp);

    auto *action = window->findChild<QAction *>("actionReportTranslationError");
    QVERIFY2(action, "actionReportTranslationError not found");

    QCOMPARE(menuHelp->actions().contains(action), true);
}

// ===========================================================================
// Element manipulation via keyboard
// ===========================================================================

void TestMainWindowGui::testDeleteViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_Delete);

    QCOMPARE(static_cast<int>(scene->elements().size()), 0);
}

void TestMainWindowGui::testDeleteViaKeyboardSurvivesMistranslatedShortcut()
{
    std::unique_ptr<MainWindow> window(createMW());

    DelMistranslator mistranslator;
    qApp->installTranslator(&mistranslator);
    window->loadTranslation("es");
    qApp->removeTranslator(&mistranslator);

    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_Delete);

    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    window->loadTranslation("en");
}

void TestMainWindowGui::testCopyPasteViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_C, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);

    QCOMPARE(static_cast<int>(scene->elements().size()), 2);
}

void TestMainWindowGui::testDuplicateViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    // Duplicate must not disturb the system clipboard.
    QApplication::clipboard()->setText(QStringLiteral("sentinel-clipboard"));

    auto *andGate = new And();
    andGate->setPos(96, 96);
    scene->addItem(andGate);
    clickElement(view, andGate);

    QTest::keyClick(window.get(), Qt::Key_D, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 2);
    QCOMPARE(QApplication::clipboard()->text(), QStringLiteral("sentinel-clipboard"));

    // The copy becomes the selection, offset from (and leaving deselected) the original.
    QCOMPARE(scene->selectedElements().size(), 1);
    auto *copy = scene->selectedElements().first();
    QVERIFY(copy != andGate);
    QVERIFY(copy->pos() != andGate->pos());
    QVERIFY(!andGate->isSelected());

    // Duplicate is a single undoable step.
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);
}

void TestMainWindowGui::testCutPasteViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_X, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);
}

void TestMainWindowGui::testUndoRedoViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);

    QTest::keyClick(window.get(), Qt::Key_Y, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);
}

void TestMainWindowGui::testSelectAllViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    scene->addItem(new InputSwitch());
    scene->addItem(new And());
    scene->addItem(new Led());

    QTest::keyClick(window.get(), Qt::Key_A, Qt::ControlModifier);

    QCOMPARE(scene->selectedElements().size(), 3);
}

void TestMainWindowGui::testRotateRightViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    int id = andGate->id();

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_R, Qt::ControlModifier);

    auto *rotated = dynamic_cast<GraphicElement *>(scene->itemById(id));
    QVERIFY(rotated);
    QCOMPARE(rotated->rotation(), 90.0);
}

void TestMainWindowGui::testRotateLeftViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    int id = andGate->id();

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_R, Qt::ControlModifier | Qt::ShiftModifier);

    auto *rotated = dynamic_cast<GraphicElement *>(scene->itemById(id));
    QVERIFY(rotated);
    QCOMPARE(rotated->rotation(), -90.0);
}

void TestMainWindowGui::testFlipHorizontallyViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    int id = andGate->id();
    QVERIFY(!andGate->isFlippedX());

    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_H, Qt::ControlModifier);

    auto *flipped = dynamic_cast<GraphicElement *>(scene->itemById(id));
    QVERIFY(flipped);
    QVERIFY2(flipped->isFlippedX(), "Ctrl+H must flip the element horizontally");

    // Flip is recorded in the undo stack — verify undo restores original state
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    auto *unflipped = dynamic_cast<GraphicElement *>(scene->itemById(id));
    QVERIFY(unflipped);
    QVERIFY2(!unflipped->isFlippedX(), "Undo must restore the pre-flip state");
}

void TestMainWindowGui::testMuteViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionMute");
    QVERIFY(action);

    bool initial = action->isChecked();

    QTest::keyClick(window.get(), Qt::Key_M, Qt::ControlModifier);
    QVERIFY(action->isChecked() != initial);

    QTest::keyClick(window.get(), Qt::Key_M, Qt::ControlModifier);
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testPropertyCycleSecondary()
{
    // An And gate has no secondary property (PropertyShortcutHandler::adjustSecondaryProperty()'s
    // switch is a no-op for it), so it could never exercise an actual property change here.
    // Led does: its color cycles on the secondary shortcut.
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *led = new Led();
    led->setPos(100, 100);
    scene->addItem(led);

    clickElement(view, led);

    const QString colorBefore = led->color();
    const QString expectedNext = led->nextColor();

    QTest::keyClick(window.get(), Qt::Key_BraceRight);
    QCOMPARE(led->color(), expectedNext);
    QVERIFY2(led->color() != colorBefore, "Cycling the secondary property forward must change the LED's color");

    QTest::keyClick(window.get(), Qt::Key_BraceLeft);
    QCOMPARE(led->color(), colorBefore);
}

// ===========================================================================
// Element manipulation via mouse
// ===========================================================================

void TestMainWindowGui::testMouseClickSelectsElement()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);

    QCOMPARE(scene->selectedElements().size(), 1);
    QVERIFY(andGate->isSelected());
}

void TestMainWindowGui::testMouseCtrlClickMultiSelect()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *sw = new InputSwitch();
    auto *andGate = new And();
    sw->setPos(50, 100);
    andGate->setPos(200, 100);
    scene->addItem(sw);
    scene->addItem(andGate);

    clickElement(view, sw);
    QCOMPARE(scene->selectedElements().size(), 1);

    clickElement(view, andGate, Qt::ControlModifier);
    QCOMPARE(scene->selectedElements().size(), 2);
}

void TestMainWindowGui::testMouseDragMovesElement()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    int id = andGate->id();
    QPointF origPos = andGate->pos();

    clickElement(view, andGate);
    dragElement(view, andGate->scenePos(), andGate->scenePos() + QPointF(50, 0));

    auto *moved = dynamic_cast<GraphicElement *>(scene->itemById(id));
    QVERIFY(moved);
    QVERIFY(moved->pos().x() > origPos.x());
}

void TestMainWindowGui::testMouseWheelZoom()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *view = window->currentTab()->view();

    view->resetZoom();
    QTransform baseTx = view->transform();

    wheelZoom(view, 120);

    QVERIFY(view->transform().m11() > baseTx.m11());
}

void TestMainWindowGui::testMouseClickEmptyDeselects()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QCOMPARE(scene->selectedElements().size(), 1);

    clickScene(view, QPointF(-500, -500));
    QCOMPARE(scene->selectedElements().size(), 0);
}

void TestMainWindowGui::testMousePanWithSpace()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    // Panning only moves the viewport when there is a scrollable range, so
    // spread elements far beyond the viewport first and assert the range
    // exists — otherwise this test silently degrades into a no-op drag.
    auto *farGate = new And();
    farGate->setPos(4000, 3000);
    scene->addItem(farGate);
    auto *nearGate = new And();
    nearGate->setPos(-4000, -3000);
    scene->addItem(nearGate);
    QApplication::processEvents();
    QVERIFY2(view->horizontalScrollBar()->maximum() > view->horizontalScrollBar()->minimum(),
             "Precondition: view must have a horizontal scroll range to pan");

    // Start from a mid-range scroll position so the pan can move in either axis.
    view->horizontalScrollBar()->setValue(
        (view->horizontalScrollBar()->minimum() + view->horizontalScrollBar()->maximum()) / 2);
    view->verticalScrollBar()->setValue(
        (view->verticalScrollBar()->minimum() + view->verticalScrollBar()->maximum()) / 2);
    const QPoint scrollBefore(view->horizontalScrollBar()->value(), view->verticalScrollBar()->value());

    QTest::keyPress(view, Qt::Key_Space);

    QPoint center = view->viewport()->rect().center();
    QPoint end = center + QPoint(100, 50);

    QTest::mousePress(view->viewport(), Qt::LeftButton, Qt::NoModifier, center);
    for (int i = 1; i <= 5; ++i) {
        QPoint pos = center + (end - center) * i / 5;
        QMouseEvent move(QEvent::MouseMove, pos, view->viewport()->mapToGlobal(pos),
                         Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(view->viewport(), &move);
    }
    QTest::mouseRelease(view->viewport(), Qt::LeftButton, Qt::NoModifier, end);

    QTest::keyRelease(view, Qt::Key_Space);

    // The drag moved right/down, so the viewport must have scrolled.
    const QPoint scrollAfter(view->horizontalScrollBar()->value(), view->verticalScrollBar()->value());
    QVERIFY2(scrollAfter != scrollBefore,
             qPrintable(QString("Space+drag did not pan the view: scroll stayed at (%1, %2)")
                            .arg(scrollBefore.x())
                            .arg(scrollBefore.y())));
}

// ===========================================================================
// Export operations
// ===========================================================================

void TestMainWindowGui::testExportArduino()
{
    const QString exportPath = m_fixtureDir + "/direct_export.ino";
    std::unique_ptr<MainWindow> window(createMW());

    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

    guard.stub.saveResult = {exportPath, "Arduino file (*.ino)"};
    QTest::keyClick(window.get(), Qt::Key_I, Qt::ControlModifier | Qt::AltModifier);

    QVERIFY(QFile::exists(exportPath));
    QVERIFY(QFileInfo(exportPath).size() > 0);
    QFile::remove(exportPath);
}

void TestMainWindowGui::testExportSystemVerilog()
{
    const QString exportPath = m_fixtureDir + "/direct_export.sv";
    std::unique_ptr<MainWindow> window(createMW());

    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);

    guard.stub.saveResult = {exportPath, "SystemVerilog file (*.sv)"};
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier | Qt::AltModifier);

    QVERIFY(QFile::exists(exportPath));
    QVERIFY(QFileInfo(exportPath).size() > 0);
    QFile::remove(exportPath);
}

// ===========================================================================
// Remaining MainWindow operations
// ===========================================================================

void TestMainWindowGui::testExitViaKeyboard()
{
    // Verify Ctrl+Q triggers close. We auto-dismiss any save prompt.
    // Use unique_ptr to avoid leaks if any assertion fails.
    std::unique_ptr<MainWindow> window(createMW());
    window->setAttribute(Qt::WA_DeleteOnClose, false);
    QVERIFY(window->isVisible());

    // closeEvent shows "Are you sure?" even with no unsaved changes; the close
    // sequence can chain several confirmation boxes. The polling dismisser
    // answers each one for as long as it's alive (defensive — how many appear
    // depends on the close path taken).
    TestUtils::AutoDismisser dismisser([](QWidget *w) {
        auto *msgBox = qobject_cast<QMessageBox *>(w);
        if (!msgBox) {
            return false;
        }
        if (auto *btn = msgBox->button(QMessageBox::Yes)) { btn->click(); return true; }
        if (auto *btn = msgBox->button(QMessageBox::No)) { btn->click(); return true; }
        if (auto *btn = msgBox->button(QMessageBox::NoToAll)) { btn->click(); return true; }
        msgBox->accept();
        return true;
    });

    QTest::keyClick(window.get(), Qt::Key_Q, Qt::ControlModifier);

    QVERIFY(!window->isVisible());
}

void TestMainWindowGui::testOpenRecentFile()
{
    const QString savePath = m_fixtureDir + "/recent_test.panda";

    {
        std::unique_ptr<MainWindow> window(createMW());
        window->currentTab()->scene()->addItem(new InputSwitch());

        ScopedFileDialogStub guard;
        guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
        QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);
    }

    {
        std::unique_ptr<MainWindow> window(createMW());
        auto *menuRecentFiles = window->findChild<QMenu *>("menuRecentFiles");
        QVERIFY2(menuRecentFiles, "Recent files menu not found");

        // Recent files list may be empty if QSettings doesn't persist between test
        // MainWindow instances. Verify the menu exists and is accessible regardless.
        QVERIFY(menuRecentFiles->menuAction()->isEnabled());
        if (!menuRecentFiles->actions().isEmpty()) {
            auto *recentAction = menuRecentFiles->actions().first();
            QVERIFY(recentAction);
            recentAction->trigger();
            QVERIFY(!window->currentTab()->scene()->elements().isEmpty());
        }
    }

    QFile::remove(savePath);
}

void TestMainWindowGui::testBackgroundSimulation()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *action = window->findChild<QAction *>("actionBackground_Simulation");
    QVERIFY2(action, "actionBackground_Simulation not found");

    bool initial = action->isChecked();
    action->trigger();
    QVERIFY(action->isChecked() != initial);

    action->trigger();
    QCOMPARE(action->isChecked(), initial);
}

void TestMainWindowGui::testOpenWaveformEditor()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *sw = new InputSwitch();
    auto *led = new Led();
    window->currentTab()->scene()->addItem(sw);
    window->currentTab()->scene()->addItem(led);
    CircuitBuilder builder(window->currentTab()->scene());
    builder.connect(sw, 0, led, 0);

    // keyClick invokes on_actionWaveform_triggered synchronously, so m_bwd is
    // already set by the time it returns.
    QTest::keyClick(window.get(), Qt::Key_W, Qt::ControlModifier);

    QVERIFY2(window->m_bwd, "Ctrl+W should open the waveform editor");
    window->m_bwd->close();

    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCoreApplication::processEvents();
}

void TestMainWindowGui::testLanguageChange()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->loadTranslation("en");
    QString titleEn = window->windowTitle();
    QCOMPARE(Settings::language(), QStringLiteral("en"));

    // wpanda_pt_BR.qm isn't embedded into test_wiredpanda (see LanguageManager.cpp's matching
    // exclusion marker), so the visual title can't be expected to actually change here -- but
    // LanguageManager::loadTranslation() persists the requested language unconditionally
    // before that lookup even happens, which is real and always observable regardless of
    // whether the .qm resource exists.
    window->loadTranslation("pt_BR");
    QCOMPARE(Settings::language(), QStringLiteral("pt_BR"));

    window->loadTranslation("en");
    QCOMPARE(Settings::language(), QStringLiteral("en"));
    QCOMPARE(window->windowTitle(), titleEn);
}

void TestMainWindowGui::testLanguageChangeUpdatesEveryText()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    window->currentTab()->setRecovered(true);
    window->currentTab()->scene()->receiveCommand(new AddItemsCommand({new And()}, window->currentTab()->scene()));
    window->loadPandaFile(TestUtils::examplesDir() + "welcome/welcome.panda"); // It has a chip next to it
    QCoreApplication::processEvents();
    const QString total = QString::number(window->currentTab()->scene()->elements().size());
    QVERIFY(window->findChild<QLabel *>("statusInfoLabel")->text().endsWith("/ " + total));
    tabs->setCurrentIndex(1);

    // The first change is to a language, and the second one back from it
    MarkingTranslator marking;
    for (const bool marked : {true, false}) {
        marked ? qApp->installTranslator(&marking) : qApp->removeTranslator(&marking);
        window->loadTranslation(marked ? "es" : "en");
        QCoreApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete); // The old close buttons

        QStringList wrong;
        const auto check = [&](const QObject *object, const char *what, const QString &text) {
            if (!text.isEmpty() && text.contains(MarkingTranslator::kMark) != marked) {
                wrong << QStringLiteral("%1 %2 of %3: %4").arg(object->metaObject()->className(), what, object->objectName(), text);
            }
        };
        const QString mark = marked ? QString(MarkingTranslator::kMark) : QString();
        QCOMPARE(tabs->tabText(0), QStringLiteral("New Project") + mark);
        QCOMPARE(tabs->tabText(1), QStringLiteral("New Project 2") + mark + QStringLiteral(" (recovered)") + mark + '*');
        QCOMPARE(tabs->tabText(2), QStringLiteral("welcome.panda"));
        check(window.get(), "title", window->windowTitle());
        QVERIFY(window->windowTitle().contains(QStringLiteral("New Project 2") + mark));
        check(window.get(), "status bar", window->findChild<QLabel *>("statusInfoLabel")->text());
        const auto widgets = window->findChildren<QWidget *>();
        for (const auto *widget : widgets) {
            // Qt names the arrows of its tab bars only once, for screen readers
            if (widget->objectName() == "ScrollLeftButton" || widget->objectName() == "ScrollRightButton") {
                continue;
            }
            check(widget, "tooltip", widget->toolTip());
            check(widget, "accessible name", widget->accessibleName());
            check(widget, "description", widget->whatsThis());
        }
        QVERIFY2(wrong.isEmpty(), qPrintable('\n' + wrong.join('\n')));
    }
}

void TestMainWindowGui::testSetupLanguageAutoDetectExactMatch()
{
    // availableLanguages() only ever contains bare "en" in the test binary (translations
    // aren't embedded into test_wiredpanda -- see LanguageManager.cpp's matching exclusion
    // marker), so an exact match needs the auto-detected name to literally be "en".
    // QLocale::system() can never yield that itself (QLocale::name() always canonicalizes to
    // a language_TERRITORY form, e.g. QLocale("en").name() == "en_US"), hence the seam.
    Settings::setLanguage(QString());
    MainWindow::s_testSystemLocaleNameOverride = QStringLiteral("en");
    auto resetOverride = qScopeGuard([] { MainWindow::s_testSystemLocaleNameOverride.reset(); });

    std::unique_ptr<MainWindow> window(new MainWindow());
    window->show();

    // setupLanguage() doesn't persist its choice directly, but LanguageManager::loadTranslation()
    // (which it calls with the resolved language) does -- observable via Settings::language().
    QCOMPARE(Settings::language(), QStringLiteral("en"));
}

void TestMainWindowGui::testSetupLanguageAutoDetectBaseLanguageMatch()
{
    // "en_US" itself isn't in the test binary's available list ({"en"}), but its base
    // language "en" is -- exercises the available.contains(baseLang) fallback branch instead
    // of the exact-match one above.
    Settings::setLanguage(QString());
    MainWindow::s_testSystemLocaleNameOverride = QStringLiteral("en_US");
    auto resetOverride = qScopeGuard([] { MainWindow::s_testSystemLocaleNameOverride.reset(); });

    std::unique_ptr<MainWindow> window(new MainWindow());
    window->show();

    QCOMPARE(Settings::language(), QStringLiteral("en"));
}

// ===========================================================================
// Help dialogs
// ===========================================================================

void TestMainWindowGui::testAboutDialog()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    auto *action = window->findChild<QAction *>("actionAbout");
    QVERIFY(action);
    action->trigger();
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The About dialog must have appeared");
}

void TestMainWindowGui::testAboutQtDialog()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    auto *action = window->findChild<QAction *>("actionAboutQt");
    QVERIFY(action);
    action->trigger();
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The About Qt dialog must have appeared");
}

void TestMainWindowGui::testShortcutsDialog()
{
    std::unique_ptr<MainWindow> window(createMW());

    // The help body is generated from the live actions, so it must cover the real key
    // bindings (not the old hand-maintained subset) and pick up newly added actions.
    const QString html = window->shortcutsHelpHtml();
    // shortcutsHelpHtml() renders chords with QKeySequence::NativeText, deliberately: the
    // dialog shows the user their own platform's keys, which on macOS means ⌘C rather than
    // Ctrl+C. Build the expectations through the same conversion instead of pinning one
    // platform's spelling, or this asserts that macOS is wrong for being macOS.
    const auto chord = [](const char *portable) {
        const QString rendered = QKeySequence(QString::fromLatin1(portable)).toString(QKeySequence::NativeText).toHtmlEscaped();
        // Without this the test can go quietly vacuous: QString::contains("") is always true,
        // so a parse failure would turn every assertion below into a no-op that still passes.
        [&] { QVERIFY(!rendered.isEmpty()); }();
        return rendered;
    };
    QVERIFY(html.contains("Copy") && html.contains(chord("Ctrl+C")));
    QVERIFY(html.contains("Paste") && html.contains(chord("Ctrl+V")));
    QVERIFY(html.contains(chord("Ctrl+A"))); // Select All — was missing from the old list
    QVERIFY(html.contains("Undo") && html.contains(chord("Ctrl+Z"))); // injected per-scene action
    QVERIFY(html.contains("Redo"));
    QVERIFY(html.contains(chord("Ctrl+Shift+F"))); // Zoom to Fit — appears automatically
    QVERIFY(html.contains("Morph")); // curated property-navigation section
    QVERIFY(html.contains("arrow keys")); // curated tips section
    // The old hand-written "beWaveDolphin" typo is gone — the label now comes from the action.
    QVERIFY(!html.contains("beWaveDolphin"));

    // Triggering the action still opens (and closes) the dialog without crashing.
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    auto *action = window->findChild<QAction *>("actionShortcutsAndTips");
    QVERIFY2(action, "actionShortcutsAndTips not found");
    action->trigger();
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The shortcuts dialog must have appeared");
}

void TestMainWindowGui::testPaletteDoubleClickAddsElement()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view  = window->currentTab()->view();

    // Give the window a real size so the active palette tab's labels are laid out and
    // hit-testable, then pick one that is actually visible to double-click.
    window->resize(1400, 900);
    QVERIFY(QTest::qWaitForWindowExposed(window.get()));
    QCoreApplication::processEvents();
    ElementLabel *label = nullptr;
    for (auto *candidate : window->findChildren<ElementLabel *>()) {
        if (candidate->isVisible()) {
            label = candidate;
            break;
        }
    }
    QVERIFY2(label, "no visible ElementLabel in the palette");

    // Scroll the canvas away from the origin so centre-placement is distinguishable
    // from the default (0,0) position.
    view->centerOn(600, 400);
    const QPointF viewCenter = view->mapToScene(view->viewport()->rect().center());

    const auto before = scene->elements();

    // Double-click the palette entry. The press no longer starts a (blocking) drag, so the
    // double-click is detected and emits the add request.
    QSignalSpy spy(label, &ElementLabel::addToSceneRequested);
    QTest::mouseDClick(label, Qt::LeftButton, Qt::NoModifier, QPoint(10, 10));
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1); // the double-click emitted the add request

    const auto after = scene->elements();
    QCOMPARE(after.size(), before.size() + 1);

    GraphicElement *added = nullptr;
    for (auto *element : after) {
        if (!before.contains(element)) {
            added = element;
            break;
        }
    }
    QVERIFY(added);
    QVERIFY2((added->pos() - viewCenter).manhattanLength() <= 32.0,
             "double-clicked element should be placed at the view centre, not the origin");

    // The add is a single undoable step.
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), static_cast<int>(before.size()));
}

// ===========================================================================
// ElementEditor operations
// ===========================================================================

void TestMainWindowGui::testChangeTriggerKey()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *button = new InputButton();
    workspace.scene()->addItem(button);
    button->setSelected(true);
    QCoreApplication::processEvents();

    auto *triggerEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY2(triggerEdit, "lineEditTrigger not found in ElementEditor");
    triggerEdit->setFocus();
    QTest::keyClick(triggerEdit, Qt::Key_A);
    QCoreApplication::processEvents();

    QCOMPARE(button->trigger(), QKeySequence(Qt::Key_A));
}

void TestMainWindowGui::testChangeSkin()
{
    ScopedFileDialogStub guard;
    guard.stub.openResult = QString(); // cancelled

    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *andGate = new And();
    workspace.scene()->addItem(andGate);
    andGate->setSelected(true);
    QCoreApplication::processEvents();

    auto *skinButton = editor.findChild<QPushButton *>("pushButtonChangeAppearance");
    QVERIFY2(skinButton, "pushButtonChangeAppearance not found");
    QTest::mouseClick(skinButton, Qt::LeftButton);

    QCOMPARE(guard.stub.openCallCount, 1);
    QVERIFY(guard.stub.lastOpenCall.filter.contains("Images"));
}

void TestMainWindowGui::testDefaultSkin()
{
    // Give the element a real custom appearance first, so clicking "Default" has something to
    // actually revert -- otherwise there's nothing observable to distinguish "reverted" from
    // "never touched at all".
    QTemporaryDir sourceDir;
    QVERIFY(sourceDir.isValid());
    const QString customImagePath = sourceDir.filePath("custom_and.svg");
    QVERIFY(QFile::copy(":/Components/Input/switchOff.svg", customImagePath));

    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *andGate = new And();
    workspace.scene()->addItem(andGate);
    andGate->setAppearance(false, customImagePath);
    andGate->setSelected(true);
    QCoreApplication::processEvents();

    QPoint centerBefore;
    const QImage customAppearance = TestUtils::renderElementForComparison(workspace.scene(), andGate, centerBefore);

    auto *defaultButton = editor.findChild<QPushButton *>("pushButtonDefaultAppearance");
    QVERIFY2(defaultButton, "pushButtonDefaultAppearance not found");

    QTest::mouseClick(defaultButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(andGate->isSelected());
    QPoint centerAfter;
    const QImage defaultAppearance = TestUtils::renderElementForComparison(workspace.scene(), andGate, centerAfter);
    QVERIFY2(customAppearance != defaultAppearance, "Clicking \"Default\" must actually revert the element's custom appearance");
}

void TestMainWindowGui::testChangeDelay()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *node = new Node();
    workspace.scene()->addItem(node);
    node->setSelected(true);
    QCoreApplication::processEvents();

    auto *slider = editor.findChild<QSlider *>();
    QVERIFY2(slider, "Delay slider not found");

    int target = slider->minimum() + 1;
    slider->setValue(target);
    QCoreApplication::processEvents();
    QCOMPARE(slider->value(), target);
}

// ===========================================================================
// Embedded IC operations via keyboard
// ===========================================================================

/// Adds an embedded IC to a scene for testing.
static IC *placeEmbeddedIC(Scene *scene, const QString &fixtureDir,
                           const QString &blobName, const QPointF &pos = {100, 100})
{
    const QString path = fixtureDir + "/test_circuit.panda";
    QByteArray blob = ICTestHelpers::readFile(path);
    auto *reg = scene->icRegistry();
    auto *ic = new IC();
    ICTestHelpers::embedIC(ic, blob, blobName, fixtureDir, reg);
    ic->setPos(pos);
    scene->addItem(ic);
    return ic;
}

static int countEmbeddedICsInScene(Scene *scene, const QString &blobName = {})
{
    int count = 0;
    for (auto *elm : scene->elements()) {
        if (elm->isEmbedded()) {
            if (blobName.isEmpty() || elm->blobName() == blobName) {
                ++count;
            }
        }
    }
    return count;
}

void TestMainWindowGui::testEmbeddedICCopyPaste()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "copy_test");
    QCOMPARE(countEmbeddedICsInScene(scene), 1);

    // Click to select, Ctrl+C, Ctrl+V
    clickElement(view, ic);
    QTest::keyClick(window.get(), Qt::Key_C, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);

    QCOMPARE(countEmbeddedICsInScene(scene, "copy_test"), 2);

    // Both should be functional
    for (auto *elm : scene->elements()) {
        if (elm->isEmbedded()) {
            QCOMPARE(elm->blobName(), QString("copy_test"));
            QVERIFY(elm->inputSize() > 0);
        }
    }
}

void TestMainWindowGui::testEmbeddedICCutPaste()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "cut_test");
    QCOMPARE(countEmbeddedICsInScene(scene), 1);

    // Click, Ctrl+X, verify gone, Ctrl+V, verify back
    clickElement(view, ic);
    QTest::keyClick(window.get(), Qt::Key_X, Qt::ControlModifier);
    QCOMPARE(countEmbeddedICsInScene(scene), 0);

    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);
    QCOMPARE(countEmbeddedICsInScene(scene, "cut_test"), 1);
}

void TestMainWindowGui::testEmbeddedICDeleteUndo()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "del_test");
    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, ic, 0);
    builder.connect(ic, 0, led, 0);

    int totalConns = TestUtils::countConnections(scene);
    QCOMPARE(totalConns, 2);

    // Click on IC center (scenePos + half bounding rect) to select, then Del
    QPointF icCenter = ic->scenePos() + ic->boundingRect().center();
    clickScene(view, icCenter);
    QCOMPARE(scene->selectedElements().size(), 1);
    QTest::keyClick(window.get(), Qt::Key_Delete);

    QCOMPARE(countEmbeddedICsInScene(scene), 0);
    QCOMPARE(TestUtils::countConnections(scene), 0);

    // Ctrl+Z to undo
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);

    QCOMPARE(countEmbeddedICsInScene(scene, "del_test"), 1);
    QCOMPARE(TestUtils::countConnections(scene), totalConns);
}

void TestMainWindowGui::testEmbeddedICSelectAllDeleteUndo()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    placeEmbeddedIC(scene, m_fixtureDir, "selall", {100, 100});
    scene->addItem(new And());
    scene->addItem(new Led());

    int origCount = static_cast<int>(scene->elements().size());
    QCOMPARE(origCount, 3);

    // Ctrl+A, Del
    QTest::keyClick(window.get(), Qt::Key_A, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    // Ctrl+Z
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), origCount);
    QCOMPARE(countEmbeddedICsInScene(scene), 1);
}

void TestMainWindowGui::testEmbeddedICRotatePreservesState()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "rot_test");
    int icId = ic->id();

    // Click, Ctrl+R
    clickElement(view, ic);
    QTest::keyClick(window.get(), Qt::Key_R, Qt::ControlModifier);

    auto *rotated = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(rotated);
    QCOMPARE(rotated->rotation(), 90.0);
    QVERIFY(rotated->isEmbedded());
    QCOMPARE(rotated->blobName(), QString("rot_test"));

    // Ctrl+Z, verify rotation reverted but still embedded
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    auto *undone = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(undone);
    QCOMPARE(undone->rotation(), 0.0);
    QVERIFY(undone->isEmbedded());
}

void TestMainWindowGui::testEmbeddedICSimulationAfterDeleteUndo()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *swA = new InputSwitch();
    auto *swB = new InputSwitch();
    auto *led = new Led();
    swA->setPos(50, 80);
    swB->setPos(50, 120);
    led->setPos(300, 100);
    scene->addItem(swA);
    scene->addItem(swB);
    scene->addItem(led);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "sim_test", {180, 100});

    CircuitBuilder builder(scene);
    builder.connect(swA, 0, ic, 0);
    if (ic->inputSize() > 1) {
        builder.connect(swB, 0, ic, 1);
    }
    builder.connect(ic, 0, led, 0);

    auto *sim = builder.initSimulation();
    swA->setOn(false);
    swB->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), false);

    // Also test with inputs ON to verify IC is actually processing signals
    swA->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);

    // Delete IC, undo, re-simulate
    clickElement(view, ic);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);

    sim = builder.initSimulation();
    swA->setOn(false);
    swB->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), false);

    // Verify with inputs ON — IC must be functionally processing signals
    swA->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);
}

void TestMainWindowGui::testEmbeddedICMultipleTypesDeleteOne()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *alpha1 = placeEmbeddedIC(scene, m_fixtureDir, "type_a", {100, 100});
    auto *alpha2 = placeEmbeddedIC(scene, m_fixtureDir, "type_a", {200, 100});
    placeEmbeddedIC(scene, m_fixtureDir, "type_b", {100, 200});

    QCOMPARE(countEmbeddedICsInScene(scene, "type_a"), 2);
    QCOMPARE(countEmbeddedICsInScene(scene, "type_b"), 1);

    // Click alpha1, Ctrl+click alpha2, Del
    clickElement(view, alpha1);
    clickElement(view, alpha2, Qt::ControlModifier);
    QTest::keyClick(window.get(), Qt::Key_Delete);

    QCOMPARE(countEmbeddedICsInScene(scene, "type_a"), 0);
    QCOMPARE(countEmbeddedICsInScene(scene, "type_b"), 1);

    // Ctrl+Z restores
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(countEmbeddedICsInScene(scene, "type_a"), 2);
    QCOMPARE(countEmbeddedICsInScene(scene, "type_b"), 1);
}

// ===========================================================================
// Embedded IC edge cases
// ===========================================================================

void TestMainWindowGui::testEmbeddedICCrossTabCopyPaste()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    // Tab 1: place an embedded IC
    auto *scene1 = window->currentTab()->scene();
    auto *view1 = window->currentTab()->view();
    scene1->setContextDir(m_fixtureDir);
    auto *ic = placeEmbeddedIC(scene1, m_fixtureDir, "cross_tab");
    QVERIFY(scene1->icRegistry()->hasBlob("cross_tab"));

    // Copy in tab 1
    clickElement(view1, ic);
    QTest::keyClick(window.get(), Qt::Key_C, Qt::ControlModifier);

    // Create tab 2
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QCOMPARE(tabs->count(), 2);
    auto *scene2 = window->currentTab()->scene();

    // Paste in tab 2
    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);

    // Verify blob was imported into tab 2's registry
    QVERIFY(scene2->icRegistry()->hasBlob("cross_tab"));
    QCOMPARE(countEmbeddedICsInScene(scene2, "cross_tab"), 1);
}

void TestMainWindowGui::testMakeSelfContainedWithFileICs()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    // Add a file-backed IC
    auto *ic = new IC();
    ic->loadFile("test_circuit.panda", m_fixtureDir);
    ic->setPos(100, 100);
    scene->addItem(ic);
    QVERIFY(!ic->isEmbedded());

    // Save first so contextDir is set
    ScopedFileDialogStub guard;
    const QString savePath = m_fixtureDir + "/self_contained_test.panda";
    guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);

    // Trigger makeSelfContained (defensive dismisser: the assertions below are
    // about the embedding outcome, not the success dialog)
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    QVERIFY(action);
    action->trigger();

    // All file-backed ICs should now be embedded
    bool allEmbedded = true;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::IC && !elm->isEmbedded()) {
            allEmbedded = false;
            break;
        }
    }
    QVERIFY2(allEmbedded, "Not all file-backed ICs were embedded by makeSelfContained");

    // Undo should restore file-backed state
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    bool anyFileBacked = false;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::IC && !elm->isEmbedded()) {
            anyFileBacked = true;
            break;
        }
    }
    QVERIFY2(anyFileBacked, "Undo after makeSelfContained did not restore file-backed ICs");

    QFile::remove(savePath);
}

void TestMainWindowGui::testMakeSelfContainedMixedScene()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    // Add one embedded IC
    placeEmbeddedIC(scene, m_fixtureDir, "already_embedded", {100, 100});

    // Add one file-backed IC
    auto *fileIC = new IC();
    fileIC->loadFile("test_circuit.panda", m_fixtureDir);
    fileIC->setPos(200, 100);
    scene->addItem(fileIC);

    QCOMPARE(countEmbeddedICsInScene(scene), 1);

    // Save first
    ScopedFileDialogStub guard;
    const QString savePath = m_fixtureDir + "/mixed_test.panda";
    guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);

    // makeSelfContained should only convert the file-backed IC
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    action->trigger();

    // Now all ICs should be embedded
    int embeddedCount = countEmbeddedICsInScene(scene);
    QCOMPARE(embeddedCount, 2);

    // Verify the originally-embedded IC kept its identity
    QCOMPARE(countEmbeddedICsInScene(scene, "already_embedded"), 1);

    QFile::remove(savePath);
}

void TestMainWindowGui::testMakeSelfContainedLabelsPreserved()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *ic1 = new IC();
    ic1->loadFile("test_circuit.panda", m_fixtureDir);
    ic1->setPos(100, 100);
    ic1->setLabel("LabelA");
    scene->addItem(ic1);

    auto *ic2 = new IC();
    ic2->loadFile("test_circuit.panda", m_fixtureDir);
    ic2->setPos(200, 100);
    ic2->setLabel("LabelB");
    scene->addItem(ic2);

    // Save
    ScopedFileDialogStub guard;
    const QString savePath = m_fixtureDir + "/labels_test.panda";
    guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    action->trigger();

    // Verify ICs are actually embedded AND labels preserved
    QStringList labels;
    int embeddedCount = 0;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::IC) {
            QVERIFY2(elm->isEmbedded(), "IC should be embedded after makeSelfContained");
            labels.append(elm->label());
            ++embeddedCount;
        }
    }
    QCOMPARE(embeddedCount, 2);
    QVERIFY(labels.contains("LabelA"));
    QVERIFY(labels.contains("LabelB"));

    QFile::remove(savePath);
}

void TestMainWindowGui::testMakeSelfContainedPartialDoesNotClaimSuccess()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    // A valid file-backed IC loaded from a throwaway copy of the fixture...
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    const QString icPath = tempDir.path() + "/temp_ic.panda";
    QVERIFY(QFile::copy(m_fixtureDir + "/test_circuit.panda", icPath));

    scene->setContextDir(tempDir.path());
    auto *ic = new IC();
    ic->loadFile("temp_ic.panda", tempDir.path());
    ic->setPos(100, 100);
    scene->addItem(ic);
    QVERIFY(!ic->isEmbedded());

    // ...whose source file then disappears, so the embed loop hits a read error and breaks.
    QVERIFY(QFile::remove(icPath));

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox(); // the "Could not read IC file" warning
    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    QVERIFY(action);
    action->trigger();
    QCoreApplication::processEvents();

    // The IC stayed file-based, and no "self-contained" success claim was shown.
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The read-error warning must have appeared");
    QVERIFY2(!ic->isEmbedded(), "IC should not be embedded after a read error");
    auto *statusBar = window->findChild<QStatusBar *>();
    QVERIFY(statusBar);
    QVERIFY2(!statusBar->currentMessage().contains(QStringLiteral("self-contained")),
             qPrintable(statusBar->currentMessage()));
}

void TestMainWindowGui::testMakeSelfContainedPromptsToSaveWhenUnsaved()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    // Fresh, unsaved project.
    QVERIFY(scene->contextDir().isEmpty());

    auto *ic = new IC();
    ic->loadFile("test_circuit.panda", m_fixtureDir);
    ic->setPos(100, 100);
    scene->addItem(ic);

    // Triggering an IC operation on an unsaved project now offers an inline "Save now?"
    // prompt instead of a dead-end error. Answering Save (with a stubbed path) saves and
    // lets the operation proceed rather than aborting.
    ScopedFileDialogStub guard;
    guard.stub.saveResult = {m_fixtureDir + "/save_prompt_test.panda", "Panda files (*.panda)"};
    auto dismisser = TestUtils::AutoDismisser::clickMessageBoxButton(QStringLiteral("Save"));

    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    QVERIFY(action);
    action->trigger();
    QCoreApplication::processEvents();

    // The save happened and the operation went through (IC embedded).
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The Save-now prompt must have appeared");
    QVERIFY2(!scene->contextDir().isEmpty(), "the Save-now prompt should have saved the project");
    QVERIFY2(ic->isEmbedded(), "make-self-contained should proceed after saving");

    QFile::remove(m_fixtureDir + "/save_prompt_test.panda");
}

void TestMainWindowGui::testEmbedExtractViaContextMenuCallback()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    // Add a file-backed IC
    auto *ic = new IC();
    ic->loadFile("test_circuit.panda", m_fixtureDir);
    ic->setPos(100, 100);
    scene->addItem(ic);
    QVERIFY(!ic->isEmbedded());
    int icId = ic->id();

    // Select the IC via mouse click (required for embedSelectedIC)
    clickElement(view, ic);
    QVERIFY(ic->isSelected());

    // Trigger embed via the ElementEditor signal (same path as context menu
    // "Embed sub-circuit" → ElementEditor::embedSubcircuitRequested → MainWindow::embedSelectedIC)
    auto *editor = window->findChild<ElementEditor *>();
    QVERIFY2(editor, "ElementEditor not found");
    emit editor->embedSubcircuitRequested();

    // Verify embedded
    auto *embeddedIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(embeddedIC);
    QVERIFY2(embeddedIC->isEmbedded(), "IC should be embedded after embed signal");
    QVERIFY(!embeddedIC->blobName().isEmpty());
    QString blobName = embeddedIC->blobName();
    QVERIFY(scene->icRegistry()->hasBlob(blobName));

    // Select the now-embedded IC for extraction
    clickElement(view, embeddedIC);
    QVERIFY(embeddedIC->isSelected());

    // Trigger extract via the ElementEditor signal (same path as context menu
    // "Extract to file" → ElementEditor::extractToFileRequested → MainWindow::extractSelectedIC)
    ScopedFileDialogStub guard;
    const QString extractPath = m_fixtureDir + "/extracted_test.panda";
    guard.stub.saveResult = {extractPath, "Panda files (*.panda)"};
    emit editor->extractToFileRequested();
    auto *extractedIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(extractedIC);
    QVERIFY2(!extractedIC->isEmbedded(), "IC should be file-backed after extract signal");
    QVERIFY(QFile::exists(extractPath));

    // Undo extract → should re-embed
    scene->undoStack()->undo();
    auto *undoneIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(undoneIC);
    QVERIFY2(undoneIC->isEmbedded(), "IC should be re-embedded after undo of extract");
    QVERIFY(scene->icRegistry()->hasBlob(blobName));

    // Undo embed → should restore file-backed
    scene->undoStack()->undo();
    auto *originalIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(originalIC);
    QVERIFY2(!originalIC->isEmbedded(), "IC should be file-backed after undo of embed");

    // Redo embed → should re-embed
    scene->undoStack()->redo();
    auto *redoneIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(redoneIC);
    QVERIFY2(redoneIC->isEmbedded(), "IC should be re-embedded after redo of embed");

    QFile::remove(extractPath);
}

void TestMainWindowGui::testDeleteLastEmbeddedInstanceUndo()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "last_one");
    QCOMPARE(countEmbeddedICsInScene(scene, "last_one"), 1);

    // Blob should be in registry
    QVERIFY(scene->icRegistry()->hasBlob("last_one"));

    // Delete the last (and only) instance
    clickElement(view, ic);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCOMPARE(countEmbeddedICsInScene(scene, "last_one"), 0);

    // Blob should still exist as orphan in registry (not removed by delete)
    QVERIFY(scene->icRegistry()->hasBlob("last_one"));

    // Undo should restore a functional IC
    QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(countEmbeddedICsInScene(scene, "last_one"), 1);

    // Verify restored IC is functional
    for (auto *elm : scene->elements()) {
        if (elm->isEmbedded() && elm->blobName() == "last_one") {
            QVERIFY(elm->inputSize() > 0);
            QVERIFY(elm->outputSize() > 0);
        }
    }
}

void TestMainWindowGui::testReEmbedAfterExtract()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    scene->setContextDir(m_fixtureDir);

    // Place an embedded IC
    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "reembed_test");
    int icId = ic->id();
    QVERIFY(ic->isEmbedded());

    // Extract via GUI signal
    clickElement(view, ic);
    ScopedFileDialogStub guard;
    const QString extractPath = m_fixtureDir + "/reembed_extracted.panda";
    guard.stub.saveResult = {extractPath, "Panda files (*.panda)"};
    auto *editor = window->findChild<ElementEditor *>();
    QVERIFY(editor);
    emit editor->extractToFileRequested();

    auto *extractedIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(extractedIC);
    QVERIFY2(!extractedIC->isEmbedded(), "IC should be file-backed after extract");
    QVERIFY(QFile::exists(extractPath));

    // Re-embed via GUI signal (select the now file-backed IC and embed it)
    clickElement(view, extractedIC);
    emit editor->embedSubcircuitRequested();

    auto *reembeddedIC = dynamic_cast<IC *>(scene->itemById(icId));
    QVERIFY(reembeddedIC);
    QVERIFY2(reembeddedIC->isEmbedded(), "IC should be re-embedded after embed signal");
    QVERIFY(reembeddedIC->inputSize() > 0);

    QFile::remove(extractPath);
}

void TestMainWindowGui::testInlineTabDeduplication()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "dedup_test");
    QByteArray blob = scene->icRegistry()->blob("dedup_test");

    int initialTabs = tabs->count();

    // Open inline tab for the embedded IC
    window->openICInTab("dedup_test", ic->id(), blob);
    int afterFirst = tabs->count();
    QCOMPARE(afterFirst, initialTabs + 1);

    // Try to open the same blob again — should switch to existing tab, not create new
    // Switch back to the parent tab first
    tabs->setCurrentIndex(0);
    window->openICInTab("dedup_test", ic->id(), blob);
    QCOMPARE(tabs->count(), afterFirst);
}

void TestMainWindowGui::testInlineTabTitleUpdatesAfterBlobRename()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "rename_tab_test");
    QByteArray blob = scene->icRegistry()->blob("rename_tab_test");

    window->openICInTab("rename_tab_test", ic->id(), blob);
    const int inlineTabIndex = tabs->currentIndex();
    QCOMPARE(tabs->tabText(inlineTabIndex), QString("[rename_tab_test]"));

    // Rename the blob from the parent scene (the tab stays open throughout).
    scene->icRegistry()->renameBlob("rename_tab_test", "renamed_tab_test");

    QCOMPARE(tabs->tabText(inlineTabIndex), QString("[renamed_tab_test]"));
    QCOMPARE(window->currentTab()->inlineBlobName(), QString("renamed_tab_test"));
}

void TestMainWindowGui::testEmbeddedICSaveReloadRoundTrip()
{
    const QString savePath = m_fixtureDir + "/save_reload_test.panda";

    // Create a MainWindow, place an embedded IC, save the project
    {
        std::unique_ptr<MainWindow> window(createMW());
        auto *scene = window->currentTab()->scene();
        scene->setContextDir(m_fixtureDir);
        placeEmbeddedIC(scene, m_fixtureDir, "save_reload");

        ScopedFileDialogStub guard;
        guard.stub.saveResult = {savePath, "Panda files (*.panda)"};
        QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);
    }

    // Reload in a new MainWindow
    {
        std::unique_ptr<MainWindow> window2(createMW());
        window2->loadPandaFile(savePath);
        auto *scene2 = window2->currentTab()->scene();

        // Verify embedded IC survived the round-trip
        QVERIFY(scene2->icRegistry()->hasBlob("save_reload"));
        int found = 0;
        for (auto *elm : scene2->elements()) {
            if (elm->isEmbedded() && elm->blobName() == "save_reload") {
                ++found;
                QVERIFY(elm->inputSize() > 0);
                QVERIFY(elm->outputSize() > 0);
            }
        }
        QCOMPARE(found, 1);
    }

    QFile::remove(savePath);
}

// ===========================================================================
// Inline IC tab operations
// ===========================================================================

void TestMainWindowGui::testInlineICDropSaveCloseReopen()
{
    // Reproduces the user-reported bug:
    // 1. Open a project with an embedded IC
    // 2. Double-click the IC → opens inline tab (via connectTab/openICInTab)
    // 3. Drop a file-based IC into the inline tab
    // 4. Save (Ctrl+S) → file-based IC should be converted to embedded
    // 5. Close the inline tab
    // 6. Re-open the same IC → should NOT give "Invalid file format"
    //
    // The bug was caused by stale icOpenRequested connections accumulating
    // because disconnectTab() didn't disconnect them. This test exercises
    // the full MainWindow tab lifecycle that unit-level WorkSpace tests miss.

    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    // Step 1: Place an embedded IC in the root scene.
    // Use a second fixture as the "file-based IC to drop later".
    auto *embeddedIC = placeEmbeddedIC(scene, m_fixtureDir, "parent_ic");
    const int embeddedICId = embeddedIC->id();
    QByteArray blob = scene->icRegistry()->blob("parent_ic");
    QVERIFY(!blob.isEmpty());

    // Create a second fixture file to act as a file-based IC we will drop.
    const QString dropFile = m_fixtureDir + "/drop_target.panda";
    MainWindowGuiHelpers::createMWFixture(dropFile);

    const int rootTabIndex = tabs->currentIndex();
    auto *rootTab = window->currentTab();

    // Step 2: Open the embedded IC in an inline tab.
    window->openICInTab("parent_ic", embeddedICId, blob);
    QCOMPARE(tabs->count(), 2);
    auto *inlineTab = window->currentTab();
    QVERIFY(inlineTab->isInlineIC());

    // Step 3: Drop a file-based IC into the inline tab's scene.
    auto *droppedIC = new IC();
    droppedIC->loadFile(dropFile, m_fixtureDir);
    droppedIC->setPos(200, 200);
    inlineTab->scene()->addItem(droppedIC);
    QVERIFY2(!droppedIC->isEmbedded(), "Dropped IC should be file-backed before save");
    QVERIFY(droppedIC->inputSize() > 0);

    // Step 4: Save via Ctrl+S — should NOT open a file dialog.
    ScopedFileDialogStub guard;
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);
    QCOMPARE(guard.stub.saveCallCount, 0);
    QCOMPARE(guard.stub.openCallCount, 0);

    // The dropped IC should now be embedded.
    QVERIFY2(droppedIC->isEmbedded(), "IC should be embedded after inline save");
    QCOMPARE(droppedIC->blobName(), QString("drop_target"));

    // Inline tab title must stay "[parent_ic]", not change to the parent filename.
    QCOMPARE(tabs->tabText(tabs->indexOf(inlineTab)), QString("[parent_ic]"));

    // The parent tab should be marked dirty (asterisk) because onChildICBlobSaved
    // pushed an UpdateBlobCommand to the root scene's undo stack.
    const QString rootTitle = tabs->tabText(rootTabIndex);
    QVERIFY2(rootTitle.endsWith("*"), qPrintable("Root tab should be dirty: " + rootTitle));

    // The parent's registry should have been updated.
    QByteArray updatedBlob = rootTab->scene()->icRegistry()->blob("parent_ic");
    QVERIFY2(!updatedBlob.isEmpty(), "Root registry should have updated parent_ic blob");

    // Step 5: Close the inline tab.
    const int inlineTabIndex = tabs->indexOf(inlineTab);
    tabs->setCurrentIndex(inlineTabIndex);
    // Process deferred delete events from tab close
    inlineTab->deleteLater();
    tabs->removeTab(inlineTabIndex);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCoreApplication::processEvents();

    // Switch back to root tab.
    tabs->setCurrentIndex(rootTabIndex);
    QCOMPARE(window->currentTab(), rootTab);

    // Step 6: Re-open the same embedded IC — should NOT throw "Invalid file format".
    updatedBlob = rootTab->scene()->icRegistry()->blob("parent_ic");
    QVERIFY(!updatedBlob.isEmpty());

    bool reopenOK = false;
    try {
        window->openICInTab("parent_ic", embeddedICId, updatedBlob);
        reopenOK = true;
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QString("Reopen threw: %1").arg(e.what())));
    }
    QVERIFY(reopenOK);
    QCOMPARE(tabs->count(), 2);

    auto *reopenedTab = window->currentTab();
    QVERIFY(reopenedTab->isInlineIC());

    // The drop_target IC should be present and embedded in the reopened tab.
    bool foundDropped = false;
    for (auto *elm : reopenedTab->scene()->elements()) {
        if (elm->isEmbedded() && elm->blobName() == "drop_target") {
            foundDropped = true;
            QVERIFY(elm->inputSize() > 0);
        }
    }
    QVERIFY2(foundDropped, "Reopened inline tab should contain the embedded drop_target IC");

    QFile::remove(dropFile);
}

void TestMainWindowGui::testInlineICSaveNoFileDialog()
{
    // Verifies that Ctrl+S on an inline IC tab does NOT open a file dialog.
    // Before the fix, on_actionSave_triggered checked currentFile() which is
    // empty for inline tabs, causing it to show a Save-As dialog.

    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "no_dialog_test");
    QByteArray blob = scene->icRegistry()->blob("no_dialog_test");

    // Open inline tab
    window->openICInTab("no_dialog_test", ic->id(), blob);
    QVERIFY(window->currentTab()->isInlineIC());

    // Add an element so there's something to save
    window->currentTab()->scene()->addItem(new And());

    // Save — stub should NOT be called
    ScopedFileDialogStub guard;
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);

    QCOMPARE(guard.stub.saveCallCount, 0);
    QCOMPARE(guard.stub.openCallCount, 0);
}

void TestMainWindowGui::testInlineICSaveMarksRootDirty()
{
    // When an inline IC tab saves, onChildICBlobSaved pushes an
    // UpdateBlobCommand to the root scene's undo stack, which should
    // mark the root tab as dirty (not clean).

    std::unique_ptr<MainWindow> window(createMW());
    auto *rootScene = window->currentTab()->scene();
    rootScene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(rootScene, m_fixtureDir, "dirty_test");
    QByteArray blob = rootScene->icRegistry()->blob("dirty_test");

    // Save root so its undo stack is clean
    const QString rootPath = m_fixtureDir + "/dirty_root.panda";
    window->save(rootPath);
    QVERIFY(rootScene->undoStack()->isClean());

    // Open inline tab
    window->openICInTab("dirty_test", ic->id(), blob);
    QVERIFY(window->currentTab()->isInlineIC());

    // Add an element and save inline tab
    window->currentTab()->scene()->addItem(new Led());

    ScopedFileDialogStub guard;
    QTest::keyClick(window.get(), Qt::Key_S, Qt::ControlModifier);
    QCOMPARE(guard.stub.saveCallCount, 0);

    // Root tab's undo stack should now be dirty
    QVERIFY2(!rootScene->undoStack()->isClean(),
             "Root undo stack should be dirty after inline IC child save");

    QFile::remove(rootPath);
}

// ===========================================================================
// Edge cases & missing coverage
// ===========================================================================

void TestMainWindowGui::testClearSelectionViaEscape()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    scene->addItem(new InputSwitch());
    scene->addItem(new And());
    scene->addItem(new Led());

    scene->selectAll();
    QCOMPARE(scene->selectedElements().size(), 3);

    auto *action = window->findChild<QAction *>("actionClearSelection");
    QVERIFY2(action, "actionClearSelection not found");
    action->trigger();
    QCOMPARE(scene->selectedElements().size(), 0);
}

void TestMainWindowGui::testFlipVertically()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);

    clickElement(view, andGate);
    QVERIFY(andGate->isSelected());

    // Flip via scene API and verify undo stack recorded the command
    QVERIFY(scene->undoStack());
    int stackBefore = scene->undoStack()->count();

    scene->flipVertically();

    QCOMPARE(scene->undoStack()->count(), stackBefore + 1);
}

void TestMainWindowGui::testCloseLastTab()
{
    // WorkspaceManager::closeTab() has no "keep at least one tab open" logic of its own --
    // it just removes the tab -- so closing the only tab must actually reach 0, not silently
    // leave it at 1 (or some other count) while the assertion only checked window visibility.
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    QCOMPARE(tabs->count(), 1);

    // Closing the last tab should not crash
    tabs->tabCloseRequested(0);

    QCOMPARE(tabs->count(), 0);
    QVERIFY(window->isVisible());
}

void TestMainWindowGui::testEmptySceneDelete()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    // Delete with nothing selected should be a no-op
    QCOMPARE(scene->selectedElements().size(), 0);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);
}

void TestMainWindowGui::testEmptySceneCopyPaste()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    // Copy with nothing selected — should be a no-op
    scene->copyAction();

    // Paste from the empty-selection copy — should be a no-op without crash
    scene->pasteAction();

    QCOMPARE(static_cast<int>(scene->elements().size()), 0);
}

void TestMainWindowGui::testMaxZoom()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *view = window->currentTab()->view();

    // Zoom in only while allowed, so we stop exactly at the cap.
    int steps = 0;
    while (view->canZoomIn() && steps < 50) {
        view->zoomIn();
        ++steps;
    }

    // Should cap at maximum zoom without crash...
    QVERIFY(!view->canZoomIn());
    QVERIFY(view->canZoomOut());
    // ...and the ceiling now reaches well past the old ~1.95x limit so small ports/pins
    // can be wired comfortably.
    QVERIFY2(view->transform().m11() > 3.0, "zoom-in should exceed the old ~2x cap");
}

void TestMainWindowGui::testMinZoom()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *view = window->currentTab()->view();

    // Zoom out repeatedly past the limit using direct API
    for (int i = 0; i < 20; ++i) {
        view->zoomOut();
    }

    // Should cap at minimum zoom without crash
    QVERIFY(view->canZoomIn());
    QVERIFY(!view->canZoomOut());
}

void TestMainWindowGui::testUndoPastStack()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *undoStack = window->currentTab()->scene()->undoStack();
    QVERIFY(!undoStack->canUndo());

    // Undo with empty stack should be a real no-op, not just non-crashing: the stack must
    // stay at index 0 and still unable to undo, not go negative or otherwise get corrupted.
    for (int i = 0; i < 5; ++i) {
        QTest::keyClick(window.get(), Qt::Key_Z, Qt::ControlModifier);
    }
    QCOMPARE(undoStack->index(), 0);
    QVERIFY(!undoStack->canUndo());

    // The scene must still be genuinely usable afterward, not left in a broken state.
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(undoStack->canUndo());
    undoStack->undo();
    QVERIFY(!undoStack->canUndo());
}

void TestMainWindowGui::testToolbarHasUndoRedoActions()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *toolbar = window->findChild<QToolBar *>();
    QVERIFY(toolbar);

    // The active tab's per-scene undo/redo actions are mirrored onto the toolbar (not only the
    // Edit menu), so undo/redo are reachable from the toolbar and track the active stack.
    const auto actions = toolbar->actions();
    QVERIFY2(actions.contains(scene->undoAction()), "toolbar must carry the active tab's undo action");
    QVERIFY2(actions.contains(scene->redoAction()), "toolbar must carry the active tab's redo action");

    // On a clean stack undo is disabled; an undoable edit enables it (the toolbar button follows
    // the same action, so it enables too).
    QVERIFY(!scene->undoAction()->isEnabled());
    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);
    scene->deleteAction();
    QVERIFY(scene->undoAction()->isEnabled());
}

void TestMainWindowGui::testStatusBarShowsZoomAndSelection()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *statusInfo = window->findChild<QLabel *>("statusInfoLabel");
    QVERIFY(statusInfo);

    // Two elements, one selected — the indicator reports the current zoom and selection.
    auto *a = new And();
    a->setPos(0, 0);
    scene->addItem(a);
    auto *b = new And();
    b->setPos(200, 0);
    scene->addItem(b);
    scene->clearSelection();
    a->setSelected(true);

    QVERIFY2(statusInfo->text().contains(QStringLiteral("100%")), qPrintable(statusInfo->text()));
    QVERIFY2(statusInfo->text().contains(QStringLiteral("Selected: 1 /")), qPrintable(statusInfo->text()));

    // Zooming in updates the reported percentage.
    view->zoomIn();
    QVERIFY2(statusInfo->text().contains(QStringLiteral("125%")), qPrintable(statusInfo->text()));
}

void TestMainWindowGui::testRedoAfterNewAction()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    // Add element, select, delete via action
    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);
    scene->deleteAction();
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    // Undo via scene's undo action
    auto *undoAction = scene->undoAction();
    QVERIFY(undoAction);
    undoAction->trigger();
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);

    // Perform a NEW delete — this should clear the redo stack
    auto *led = new Led();
    led->setPos(200, 200);
    scene->addItem(led);
    clickElement(view, led);
    scene->deleteAction();

    undoAction->trigger();
    QCOMPARE(static_cast<int>(scene->elements().size()), 2);

    // Redo should only redo the LED delete
    auto *redoAction = scene->redoAction();
    QVERIFY(redoAction);
    redoAction->trigger();
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);

    // Another redo should be a no-op
    redoAction->trigger();
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);
}

void TestMainWindowGui::testWireCreationViaMouse()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(sw);
    scene->addItem(led);

    // Get port scene positions
    QPointF outPortPos = sw->outputPort(0)->scenePos();
    QPointF inPortPos = led->inputPort(0)->scenePos();

    // Drag from output port to input port
    dragElement(view, outPortPos, inPortPos);

    // Verify connection was created
    QCOMPARE(TestUtils::countConnections(scene), 1);

    // Verify the connection is functional
    CircuitBuilder builder(scene);
    auto *sim = builder.initSimulation();
    sw->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);
}

void TestMainWindowGui::testRubberBandSelection()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *sw = new InputSwitch();
    auto *andGate = new And();
    auto *led = new Led();
    sw->setPos(100, 100);
    andGate->setPos(150, 100);
    led->setPos(200, 100);
    scene->addItem(sw);
    scene->addItem(andGate);
    scene->addItem(led);

    // Drag a selection rectangle encompassing all elements
    // Start above-left and end below-right of all elements
    dragElement(view, QPointF(50, 50), QPointF(250, 150));

    // All three elements should be selected
    QCOMPARE(scene->selectedElements().size(), 3);
}

void TestMainWindowGui::testDeleteConnection()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    auto *conn = builder.connect(sw, 0, led, 0);
    QCOMPARE(TestUtils::countConnections(scene), 1);

    // Select the connection directly and delete via action
    conn->setSelected(true);
    scene->deleteAction();

    // Connection should be removed but elements remain
    QCOMPARE(TestUtils::countConnections(scene), 0);
    QCOMPARE(static_cast<int>(scene->elements().size()), 2);
}

void TestMainWindowGui::testCopyPasteConnectedCircuit()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);
    QCOMPARE(static_cast<int>(scene->elements().size()), 2);
    QCOMPARE(TestUtils::countConnections(scene), 1);

    // Select all, copy, paste via actions
    scene->selectAll();
    QCOMPARE(scene->selectedElements().size(), 2);

    scene->copyAction();
    scene->pasteAction();

    // Should have duplicated elements AND connections
    QCOMPARE(static_cast<int>(scene->elements().size()), 4);
    QCOMPARE(TestUtils::countConnections(scene), 2);
}

void TestMainWindowGui::testPropertyCycleMain()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    int initInputSize = andGate->inputSize();

    clickElement(view, andGate);

    // Cycle main property via scene API (input count for AND gate)
    scene->nextMainPropShortcut();
    QVERIFY(andGate->inputSize() != initInputSize);

    // Cycle back
    scene->prevMainPropShortcut();
    QCOMPARE(andGate->inputSize(), initInputSize);
}

void TestMainWindowGui::testToggleInputDuringSimulation()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(sw, 0, led, 0);
    auto *sim = builder.initSimulation();
    sim->update();

    // LED should be off initially
    QCOMPARE(TestUtils::inputStatus(led), false);

    // Click the switch to toggle it
    clickElement(view, sw);

    // Update simulation
    sim->update();

    // After toggling, LED state depends on whether click toggles the switch.
    // InputSwitch toggles on click, so LED should now be on.
    QCOMPARE(TestUtils::inputStatus(led), true);
}

void TestMainWindowGui::testInputButtonMomentary()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *button = new InputButton();
    auto *led = new Led();
    button->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(button);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(button, 0, led, 0);
    auto *sim = builder.initSimulation();
    sim->update();

    // Button is off initially
    QCOMPARE(TestUtils::inputStatus(led), false);

    // Simulate key press (button has default trigger key)
    button->setOn(true);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), true);

    // Release — button is momentary, should return to 0
    button->setOn(false);
    sim->update();
    QCOMPARE(TestUtils::inputStatus(led), false);
}

void TestMainWindowGui::testInputButtonMousePressReleaseIsMomentary()
{
    // Drives InputButton::mousePressEvent()/mouseReleaseEvent() through the real
    // QGraphicsView/Scene event pipeline (unlike testInputButtonMomentary() above,
    // which calls setOn() directly and never reaches those overrides at all).
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *button = new InputButton();
    auto *led = new Led();
    button->setPos(50, 100);
    led->setPos(250, 100);
    scene->addItem(button);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    builder.connect(button, 0, led, 0);
    auto *sim = builder.initSimulation();
    sim->update();

    QCOMPARE(TestUtils::inputStatus(led), false);

    const QPoint viewPos = view->mapFromScene(button->scenePos());
    QTest::mousePress(view->viewport(), Qt::LeftButton, Qt::NoModifier, viewPos);
    sim->update();
    QVERIFY2(button->isOn(), "InputButton must go ON while the mouse button is held down");
    QCOMPARE(TestUtils::inputStatus(led), true);

    QTest::mouseRelease(view->viewport(), Qt::LeftButton, Qt::NoModifier, viewPos);
    sim->update();
    QVERIFY2(!button->isOn(), "InputButton must return OFF as soon as the mouse button is released");
    QCOMPARE(TestUtils::inputStatus(led), false);
}

void TestMainWindowGui::testRapidSimulationToggle()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *sim = window->currentTab()->simulation();
    bool initialRunning = sim->isRunning();

    // Rapidly toggle simulation 10 times
    for (int i = 0; i < 10; ++i) {
        QTest::keyClick(window.get(), Qt::Key_F5);
    }

    // After even number of toggles, state should match initial
    QCOMPARE(sim->isRunning(), initialRunning);

    // Scene should still be functional
    QVERIFY(window->currentTab()->scene() != nullptr);
}

void TestMainWindowGui::testOpenSameFileTwice()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    const int initialCount = tabs->count();

    window->loadPandaFile(m_fixtureDir + "/test_circuit.panda");
    QCOMPARE(tabs->count(), initialCount + 1);
    const int firstTabIndex = tabs->currentIndex();

    // Loading the same file again must reuse the existing tab, not open a new one.
    window->loadPandaFile(m_fixtureDir + "/test_circuit.panda");
    QCOMPARE(tabs->count(), initialCount + 1);
    QCOMPARE(tabs->currentIndex(), firstTabIndex);
}

void TestMainWindowGui::testOpenSameFileFromDifferentDirs()
{
    QTemporaryDir dir1, dir2;
    QVERIFY(dir1.isValid() && dir2.isValid());
    const QString path1 = dir1.path() + "/circuit.panda";
    const QString path2 = dir2.path() + "/circuit.panda";
    createMWFixture(path1);
    createMWFixture(path2);

    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    const int initialCount = tabs->count();

    window->loadPandaFile(path1);
    QCOMPARE(tabs->count(), initialCount + 1);

    // A different file that shares only the basename must open a separate tab.
    window->loadPandaFile(path2);
    QCOMPARE(tabs->count(), initialCount + 2);
}

// ===========================================================================
// Context menu operations
// ===========================================================================

void TestMainWindowGui::testContextMenuRealRightClickRotatesElement()
{
    // The 5 tests this replaced (RotateLeft/Right, Copy, Cut, Delete) never actually opened a
    // context menu -- they called scene->rotateLeft()/rotateRight() or the Ctrl+C/X/V/Delete
    // keyboard paths directly, duplicating testRotateLeftViaKeyboard/testRotateRightViaKeyboard
    // (with a weaker != check) and testCopyPasteViaKeyboard/testCutPasteViaKeyboard/
    // testDeleteViaKeyboard exactly. TestElementContextMenu.cpp already exhaustively covers
    // ElementContextMenu::exec()'s own action matrix directly. What nothing else tests is the
    // real end-to-end wiring: a right-click on the canvas actually opens the menu
    // (SceneInteraction::mousePress() -> Scene::contextMenu() -> ElementEditor::contextMenu()
    // -> ElementContextMenu::exec()), and clicking an action in it does the right thing.
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);

    const int rotationBefore = static_cast<int>(andGate->rotation());

    auto dismisser = TestUtils::AutoDismisser([](QWidget *w) {
        auto *menu = qobject_cast<QMenu *>(w);
        if (!menu) return false;
        for (auto *action : menu->actions()) {
            if (action->text() == QStringLiteral("Rotate right")) {
                const QPoint pos = menu->actionGeometry(action).center();
                QTest::mouseClick(menu, Qt::LeftButton, Qt::NoModifier, pos);
                return true;
            }
        }
        return false;
    });

    const QPoint viewPos = view->mapFromScene(andGate->scenePos());
    QTest::mouseClick(view->viewport(), Qt::RightButton, Qt::NoModifier, viewPos);

    QVERIFY2(dismisser.dismissCount() >= 1, "The right-click must have opened a real context menu with a \"Rotate right\" action");
    QCOMPARE(static_cast<int>(andGate->rotation()), (rotationBefore + 90) % 360);
}

void TestMainWindowGui::testContextMenuPasteOnEmpty()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    // First add and copy an element
    auto *sw = new InputSwitch();
    sw->setPos(100, 100);
    scene->addItem(sw);
    clickElement(view, sw);
    QTest::keyClick(window.get(), Qt::Key_C, Qt::ControlModifier);

    // Delete original
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCOMPARE(static_cast<int>(scene->elements().size()), 0);

    // Paste on empty canvas
    QTest::keyClick(window.get(), Qt::Key_V, Qt::ControlModifier);
    QCOMPARE(static_cast<int>(scene->elements().size()), 1);
}

void TestMainWindowGui::testContextMenuRename()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    // Use Led since it supports labels (And gates don't have hasLabel=true)
    auto *led = new Led();
    workspace.scene()->addItem(led);
    led->setSelected(true);
    QCoreApplication::processEvents();

    auto *labelEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY2(labelEdit, "lineEditElementLabel not found");

    // Set label text via the ElementEditor widget (same path as context menu rename)
    labelEdit->setText("MyLED");
    QCoreApplication::processEvents();
    QCOMPARE(led->label(), QString("MyLED"));
}

void TestMainWindowGui::testContextMenuChangeTrigger()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *sw = new InputSwitch();
    workspace.scene()->addItem(sw);
    sw->setSelected(true);
    QCoreApplication::processEvents();

    auto *triggerEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY2(triggerEdit, "lineEditTrigger not found");

    editor.changeTriggerAction();
    QVERIFY(triggerEdit->hasFocus());
}

void TestMainWindowGui::testContextMenuChangeColor()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *andGate = new And();
    workspace.scene()->addItem(andGate);
    andGate->setSelected(true);
    QCoreApplication::processEvents();

    auto *colorCombo = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY2(colorCombo, "comboBoxColor not found");
    QVERIFY(colorCombo->count() > 1);

    // Change color to index 1 (Red)
    colorCombo->setCurrentIndex(1);
    QCoreApplication::processEvents();
    QCOMPARE(colorCombo->currentIndex(), 1);
}

void TestMainWindowGui::testContextMenuChangeFrequency()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *clock = new Clock();
    workspace.scene()->addItem(clock);
    clock->setSelected(true);
    QCoreApplication::processEvents();

    auto *slider = editor.findChild<QSlider *>();
    if (!slider) {
        QSKIP("Frequency slider not found for Clock element");
    }

    int initial = slider->value();
    int target = (initial + slider->minimum() + 1 <= slider->maximum()) ? initial + 1 : initial - 1;
    slider->setValue(target);
    QCoreApplication::processEvents();
    QCOMPARE(slider->value(), target);
}

// ===========================================================================
// Keyboard shortcuts (additional)
// ===========================================================================

void TestMainWindowGui::testSearchFocusViaCtrlF()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *searchBox = window->findChild<QLineEdit *>("lineEditSearch");
    QVERIFY2(searchBox, "lineEditSearch not found");

    // Ctrl+F should focus the search box
    QTest::keyClick(window.get(), Qt::Key_F, Qt::ControlModifier);
    QVERIFY(searchBox->hasFocus());
}

void TestMainWindowGui::testMorphPrevNextViaKeyboard()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();

    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);

    ElementType beforeType = andGate->elementType();

    // Morph to next element via scene API (bound to '>' shortcut)
    scene->nextElm();

    auto elements = scene->elements();
    QCOMPARE(static_cast<int>(elements.size()), 1);
    auto *morphed = elements.first();
    QVERIFY(morphed->elementType() != beforeType);

    // Morph back via scene API (bound to '<' shortcut)
    ElementType afterType = morphed->elementType();
    clickElement(view, morphed);
    scene->prevElm();

    elements = scene->elements();
    QCOMPARE(static_cast<int>(elements.size()), 1);
    QVERIFY(elements.first()->elementType() != afterType);
}

// ===========================================================================
// Mouse interactions (additional)
// ===========================================================================

void TestMainWindowGui::testDoubleClickWireSplit()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *sw = new InputSwitch();
    auto *led = new Led();
    sw->setPos(50, 100);
    led->setPos(350, 100);
    scene->addItem(sw);
    scene->addItem(led);

    CircuitBuilder builder(scene);
    auto *conn = builder.connect(sw, 0, led, 0);
    QCOMPARE(TestUtils::countConnections(scene), 1);
    QVERIFY(conn->startPort());
    QVERIFY(conn->endPort());

    // SplitCommand is what Scene::mouseDoubleClickEvent dispatches when
    // double-clicking a fully connected wire. Test the command directly
    // since hit-testing a thin Bezier curve is unreliable in headless mode.
    QPointF splitPos = (conn->startPort()->scenePos() + conn->endPort()->scenePos()) / 2.0;
    scene->receiveCommand(new SplitCommand(conn, splitPos, scene));

    // After split, there should be 2 connections and a Node element
    QVERIFY(TestUtils::countConnections(scene) >= 2);
    bool hasNode = false;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::Node) {
            hasNode = true;
            break;
        }
    }
    QVERIFY2(hasNode, "No Node element created after wire split");
}

void TestMainWindowGui::testDragElementFromPalette()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    int initialCount = static_cast<int>(scene->elements().size());

    // Type into search box to find an element
    auto *searchBox = window->findChild<QLineEdit *>("lineEditSearch");
    QVERIFY2(searchBox, "lineEditSearch not found");

    // Set search text directly and trigger returnPressed — QTest::keyClicks
    // may not be accepted by the search box on headless/offscreen platforms.
    searchBox->setText("AND");
    QCoreApplication::processEvents();

    emit searchBox->returnPressed();
    QCoreApplication::processEvents();

    // An element should have been added
    QVERIFY(static_cast<int>(scene->elements().size()) > initialCount);
}

// ===========================================================================
// View/Help operations
// ===========================================================================

void TestMainWindowGui::testThemeSwitching()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *darkAction = window->findChild<QAction *>("actionDarkTheme");
    auto *lightAction = window->findChild<QAction *>("actionLightTheme");
    auto *systemAction = window->findChild<QAction *>("actionSystemTheme");
    QVERIFY2(darkAction, "actionDarkTheme not found");
    QVERIFY2(lightAction, "actionLightTheme not found");
    QVERIFY2(systemAction, "actionSystemTheme not found");

    darkAction->trigger();
    QCOMPARE(ThemeManager::theme(), Theme::Dark);

    lightAction->trigger();
    QCOMPARE(ThemeManager::theme(), Theme::Light);

    systemAction->trigger();
    QCOMPARE(ThemeManager::theme(), Theme::System);

    // Restore to light for other tests
    lightAction->trigger();
}

void TestMainWindowGui::testAboutThisVersionDialog()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *action = window->findChild<QAction *>("actionAboutThisVersion");
    QVERIFY2(action, "actionAboutThisVersion not found");

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    action->trigger();

    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"The About This Version dialog must have appeared");
}

void TestMainWindowGui::testOpenExample()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *menuExamples = window->findChild<QMenu *>("menuExamples");
    if (!menuExamples || menuExamples->actions().isEmpty()) {
        QSKIP("Examples menu not found or empty (no Examples/ directory in test environment)");
    }

    auto *tabs = findTabs(window.get());
    int initialCount = tabs->count();

    // The label is a prettified title (no ".panda", no hyphens); the real path lives in
    // data() so the lookup doesn't depend on the (translatable) label.
    auto *first = menuExamples->actions().first();
    QVERIFY2(!first->text().contains(QStringLiteral(".panda")), qPrintable(first->text()));
    QVERIFY2(!first->text().contains(QLatin1Char('-')), qPrintable(first->text()));
    QVERIFY2(first->data().toString().endsWith(QStringLiteral(".panda")), qPrintable(first->data().toString()));

    // Trigger the first example
    first->trigger();
    QVERIFY(tabs->count() > initialCount);
}

void TestMainWindowGui::testWindowTitleShowsFile()
{
    std::unique_ptr<MainWindow> window(createMW());

    // A fresh unsaved tab: the title names it (not just the bare app name), unmodified.
    QVERIFY2(window->windowTitle().contains(QStringLiteral("New Project")), qPrintable(window->windowTitle()));
    QVERIFY2(window->windowTitle().contains(QStringLiteral("wiRedPanda")), qPrintable(window->windowTitle()));
    QVERIFY(!window->isWindowModified());

    // An undoable edit marks the window modified.
    auto *scene = window->currentTab()->scene();
    auto *view = window->currentTab()->view();
    auto *andGate = new And();
    andGate->setPos(100, 100);
    scene->addItem(andGate);
    clickElement(view, andGate);
    QTest::keyClick(window.get(), Qt::Key_Delete);
    QCoreApplication::processEvents();
    QVERIFY(window->isWindowModified());

    // Opening a file names the window after it.
    ScopedFileDialogStub guard;
    guard.stub.openResult = m_fixtureDir + "/test_circuit.panda";
    QTest::keyClick(window.get(), Qt::Key_O, Qt::ControlModifier);
    QCoreApplication::processEvents();
    QVERIFY2(window->windowTitle().contains(QStringLiteral("test_circuit")), qPrintable(window->windowTitle()));
}

void TestMainWindowGui::testMakeSelfContained()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *action = window->findChild<QAction *>("actionMakeSelfContained");
    QVERIFY2(action, "actionMakeSelfContained not found");

    // On an empty, never-saved project, ICController::makeSelfContained() calls
    // ensureProjectSaved() first (before it ever gets to the "no file-backed ICs" check),
    // which shows a real "This action needs the project saved..." dialog since contextDir()
    // is empty.
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    action->trigger();

    QVERIFY2(dismisser.dismissCount() >= 1, "makeSelfContained() on an unsaved project must show the \"needs saving\" dialog");
    QCOMPARE(window->currentTab()->scene()->elements().size(), 0);
}

// ===========================================================================
// ElementEditor operations
// ===========================================================================

void TestMainWindowGui::testElementLabelRename()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *led = new Led();
    workspace.scene()->addItem(led);
    led->setSelected(true);
    QCoreApplication::processEvents();

    auto *labelEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY2(labelEdit, "lineEditElementLabel not found");

    labelEdit->setText("TestLabel123");
    QCoreApplication::processEvents();
    QCOMPARE(led->label(), QString("TestLabel123"));
}

void TestMainWindowGui::testElementColorChange()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *andGate = new And();
    workspace.scene()->addItem(andGate);
    andGate->setSelected(true);
    QCoreApplication::processEvents();

    auto *colorCombo = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY2(colorCombo, "comboBoxColor not found");

    if (colorCombo->count() < 2) {
        QSKIP("Color combo has fewer than 2 entries");
    }

    colorCombo->setCurrentIndex(0);
    QCoreApplication::processEvents();
    QString firstColor = colorCombo->currentText();

    colorCombo->setCurrentIndex(1);
    QCoreApplication::processEvents();
    QVERIFY(colorCombo->currentText() != firstColor);
}

void TestMainWindowGui::testElementInputCountChange()
{
    WorkSpace workspace;
    ElementEditor editor;
    editor.setScene(workspace.scene());

    auto *andGate = new And();
    workspace.scene()->addItem(andGate);
    andGate->setSelected(true);
    QCoreApplication::processEvents();

    auto *inputCombo = editor.findChild<QComboBox *>("comboBoxInputSize");
    QVERIFY2(inputCombo, "comboBoxInputSize not found");

    if (inputCombo->count() < 2) {
        QSKIP("Input size combo has fewer than 2 entries");
    }

    int initialInputs = andGate->inputSize();
    // Select a different input count
    int targetIdx = (inputCombo->currentIndex() + 1) % inputCombo->count();
    inputCombo->setCurrentIndex(targetIdx);
    QCoreApplication::processEvents();

    QVERIFY(andGate->inputSize() != initialInputs);
}

// ===========================================================================
// Embedded IC: embedICByFile / extractICByBlobName
// ===========================================================================

static QByteArray makeICDropMime(ElementType type, const QString &icFileName,
                                 bool isEmbedded, const QString &blobName = {})
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    stream << QPoint(32, 32) << type << icFileName << isEmbedded
           << (isEmbedded ? blobName : QString());
    return data;
}

static void simulateDrop(QWidget *dropZone, const QByteArray &mimePayload)
{
    QMimeData mime;
    mime.setData("application/x-wiredpanda-dragdrop", mimePayload);

    QDragEnterEvent enterEv = makeDragEnterEvent(QPoint(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(dropZone, &enterEv);

    QDropEvent dropEv(QPointF(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(dropZone, &dropEv);
}

void TestMainWindowGui::testEmbedICByFileNoInstances()
{
    // When a file-based IC is dragged to the embedded palette zone and no instances
    // of that file exist in the scene, embedICByFile must register the blob
    // (RegisterBlobCommand) without adding any IC element to the scene.

    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *dropZone = window->findChild<QWidget *>("dropZoneEmbedded");
    QVERIFY2(dropZone, "dropZoneEmbedded widget not found");

    const int elementsBefore = static_cast<int>(scene->elements().size());

    simulateDrop(dropZone, makeICDropMime(ElementType::IC, "test_circuit.panda", false));

    QCOMPARE(scene->elements().size(), elementsBefore); // no IC instantiated
    QVERIFY(scene->icRegistry()->hasBlob("test_circuit"));
    QVERIFY(scene->undoStack()->canUndo());

    scene->undoStack()->undo();
    QVERIFY(!scene->icRegistry()->hasBlob("test_circuit"));
    QCOMPARE(scene->elements().size(), elementsBefore);
}

void TestMainWindowGui::testEmbedICByFileWithInstances()
{
    // When file-backed ICs referencing the file already exist in the scene,
    // a drop on the embedded palette zone must convert them to embedded without
    // adding extra elements.

    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *dropZone = window->findChild<QWidget *>("dropZoneEmbedded");
    QVERIFY2(dropZone, "dropZoneEmbedded widget not found");

    auto *ic1 = new IC();
    ic1->loadFile("test_circuit.panda", m_fixtureDir);
    ic1->setPos(100, 100);
    scene->addItem(ic1);

    auto *ic2 = new IC();
    ic2->loadFile("test_circuit.panda", m_fixtureDir);
    ic2->setPos(200, 100);
    scene->addItem(ic2);

    const int elementsBefore = static_cast<int>(scene->elements().size());
    QVERIFY(!ic1->isEmbedded());
    QVERIFY(!ic2->isEmbedded());

    simulateDrop(dropZone, makeICDropMime(ElementType::IC, "test_circuit.panda", false));

    QCOMPARE(scene->elements().size(), elementsBefore); // conversion, not addition
    QVERIFY(ic1->isEmbedded());
    QVERIFY(ic2->isEmbedded());
    QVERIFY(scene->icRegistry()->hasBlob("test_circuit"));

    scene->undoStack()->undo();
    QVERIFY(!ic1->isEmbedded());
    QVERIFY(!ic2->isEmbedded());
    QVERIFY(!scene->icRegistry()->hasBlob("test_circuit"));
}

void TestMainWindowGui::testExtractICByBlobNameEndToEnd()
{
    // Dragging an embedded IC to the file-based palette zone must write the blob
    // to the dialog-chosen path, remove it from the registry, and convert the IC
    // to file-backed. Undo must reinstate the embedded state.

    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *dropZone = window->findChild<QWidget *>("dropZoneFileBased");
    QVERIFY2(dropZone, "dropZoneFileBased widget not found");

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "extract_test");
    QVERIFY(ic->isEmbedded());
    QVERIFY(scene->icRegistry()->hasBlob("extract_test"));

    const QString outPath = m_fixtureDir + "/extracted_output.panda";
    QFile::remove(outPath);

    ScopedFileDialogStub guard;
    guard.stub.saveResult = {outPath, "Panda files (*.panda)"};

    simulateDrop(dropZone, makeICDropMime(ElementType::IC, "extract_test", true, "extract_test"));

    QVERIFY2(QFile::exists(outPath), "Extracted file should exist on disk");
    QVERIFY2(QFile(outPath).size() > 0, "Extracted file should be non-empty");
    QVERIFY(!scene->icRegistry()->hasBlob("extract_test"));
    QVERIFY(!ic->isEmbedded());
    QVERIFY2(ic->file().contains("extracted_output"), "IC file path should point to extracted file");

    scene->undoStack()->undo();
    QVERIFY(ic->isEmbedded());
    QVERIFY(scene->icRegistry()->hasBlob("extract_test"));

    QFile::remove(outPath);
}

// ===========================================================================
// Sentry triage regressions
// ===========================================================================

void TestMainWindowGui::testSetupShortcutsRegistersOnceD18()
{
    // Pre-fix the constructor called setupShortcuts() twice, leaking the
    // first batch's seven QShortcut objects and registering [, ], {, }, <, >
    // under two QShortcut children each.
    std::unique_ptr<MainWindow> window(createMW());

    const QList<QKeySequence> bracketKeys = {
        QKeySequence("["),
        QKeySequence("]"),
        QKeySequence("{"),
        QKeySequence("}"),
        QKeySequence("<"),
        QKeySequence(">"),
    };

    const auto shortcuts = window->findChildren<QShortcut *>();
    for (const auto &key : bracketKeys) {
        int matches = 0;
        for (auto *sc : shortcuts) {
            if (sc->key() == key) {
                ++matches;
            }
        }
        QCOMPARE(matches, 1);
    }
}

void TestMainWindowGui::testAddICDisabledWhenUnsavedC9()
{
    // The Add IC button needs a saved-project directory to copy the chosen
    // .panda into. Pre-fix it was always clickable and the click threw
    // "Save file first." straight into a modal error.
    std::unique_ptr<MainWindow> window(createMW());

    auto *addBtn = window->findChild<QPushButton *>("pushButtonAddIC");
    QVERIFY(addBtn);

    // Fresh tab — fileInfo is not readable, so Add IC is gated off.
    QVERIFY(!window->currentTab()->fileInfo().isReadable());
    QVERIFY(!addBtn->isEnabled());

    // Saving the project flips the precondition; the button must enable.
    StubFileDialogProvider stub;
    stub.saveResult = {m_fixtureDir + "/c9_proj.panda", "Panda files (*.panda)"};
    auto *prevProvider = FileDialogs::setProvider(&stub);

    // Drive the save through the public MainWindow API (-> WorkspaceManager) so the
    // brand-new-project path prompt fires: WorkSpace::save() is pure now and requires an
    // already-resolved path, so the prompt-on-empty-path logic lives in WorkspaceManager.
    window->save({});
    QVERIFY(window->currentTab()->fileInfo().isReadable());

    QVERIFY(addBtn->isEnabled());

    FileDialogs::setProvider(prevProvider);
}

void TestMainWindowGui::testRotateFlipZoomBreadcrumbsB23()
{
    // The behavior change is "MainWindow's Rotate/Flip/Zoom slots stop
    // emitting their own sentryBreadcrumb because Scene/View already do".
    // sentryBreadcrumb is a no-op without HAVE_SENTRY linked, so we verify
    // the regression at the source level: the seven affected slots must not
    // contain a sentryBreadcrumb call any more.
    // CURRENTDIR is defined at compile time as ${CMAKE_CURRENT_SOURCE_DIR}/Tests
    const QString sourcePath = QString(QUOTE(CURRENTDIR)) + "/../App/UI/MainWindow.cpp";
    QFile src(sourcePath);
    QVERIFY2(src.open(QIODevice::ReadOnly),
             qPrintable(QString("Cannot open %1").arg(src.fileName())));
    const QString source = QString::fromUtf8(src.readAll());
    src.close();

    const QStringList slotsThatLostBreadcrumbs = {
        "MainWindow::on_actionRotateRight_triggered",
        "MainWindow::on_actionRotateLeft_triggered",
        "MainWindow::on_actionFlipHorizontally_triggered",
        "MainWindow::on_actionFlipVertically_triggered",
        "MainWindow::on_actionZoomIn_triggered",
        "MainWindow::on_actionZoomOut_triggered",
        "MainWindow::on_actionResetZoom_triggered",
    };

    for (const QString &slotName : slotsThatLostBreadcrumbs) {
        const qsizetype start = source.indexOf(slotName);
        QVERIFY2(start >= 0, qPrintable("Could not find " + slotName));

        // Walk to the opening brace then balance to the closing brace.
        const qsizetype openBrace = source.indexOf('{', start);
        QVERIFY(openBrace > start);
        int depth = 0;
        qsizetype closeBrace = -1;
        for (qsizetype i = openBrace; i < source.size(); ++i) {
            if (source[i] == '{') ++depth;
            else if (source[i] == '}') {
                --depth;
                if (depth == 0) { closeBrace = i; break; }
            }
        }
        QVERIFY(closeBrace > openBrace);
        const QString body = source.mid(openBrace, closeBrace - openBrace + 1);

        QVERIFY2(!body.contains("sentryBreadcrumb"),
                 qPrintable(slotName + " still emits sentryBreadcrumb — Scene/View "
                            "already emits a richer breadcrumb for the same action; "
                            "MainWindow's emit duplicates it and pollutes the buffer."));
    }
}

void TestMainWindowGui::testLoadPandaFileClosesOrphanedTabB11()
{
    // Pre-fix loadPandaFile created a tab unconditionally, then called load().
    // When load threw (corrupt file, missing IC dep, garbage trailing tail
    // from the autosave bug) the empty tab stayed in the tab bar — three bad
    // autosaves at startup left three orphan empty tabs. The try/catch +
    // closeTab in B11 keeps the tab count flat across a failed load.
    QTemporaryDir tmp;
    QVERIFY(tmp.isValid());
    // A non-existent file is the simplest path that makes WorkSpace::load
    // throw — it covers the bug class (load throws AFTER the tab is added)
    // without depending on the parser's exact failure mode for malformed bytes.
    const QString badPath = tmp.path() + "/missing.panda";

    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    QVERIFY(tabs);
    const int countBefore = tabs->count();

    bool threw = false;
    try {
        window->loadPandaFile(badPath);
    } catch (const std::exception &) {
        threw = true;
    }

    QVERIFY2(threw, "Expected loadPandaFile to propagate the parse failure");
    QCOMPARE(tabs->count(), countBefore);
}

void TestMainWindowGui::testRemoveICFileIsUndoableA14()
{
    // Pre-fix removeICFile freed each matching IC via removeItem + delete and
    // never touched the undo stack — undo couldn't bring the IC back, and the
    // freed pointer stayed in m_sortedElements until the next sim tick faulted
    // on it (the H2-shape escape #1 from the triage). The fix routes through
    // DeleteItemsCommand + simulation->restart() so undo works and m_sortedElements
    // is rebuilt cleanly.
    QTemporaryDir tmp;
    QVERIFY(tmp.isValid());
    const QString projPath = tmp.path() + "/proj.panda";
    const QString icPath = tmp.path() + "/sub.panda";
    createMWFixture(projPath);
    createMWFixture(icPath);

    StubFileDialogProvider stub;
    stub.openResult = projPath;
    stub.saveResult = {projPath, "Panda files (*.panda)"};
    auto *prevProvider = FileDialogs::setProvider(&stub);
    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = false;

    std::unique_ptr<MainWindow> window(createMW());
    window->loadPandaFile(projPath);

    auto *scene = window->currentTab()->scene();
    auto *ic = new IC();
    ic->loadFile(icPath, tmp.path());
    ic->setLabel("sub");  // label + ".panda" must equal the icFileName arg
    scene->addItem(ic);

    auto countMatchingICs = [&]() {
        int n = 0;
        for (auto *elm : scene->elements()) {
            if (elm->elementType() == ElementType::IC
                && elm->label().append(".panda").toLower() == "sub.panda") {
                ++n;
            }
        }
        return n;
    };

    auto *undoStack = scene->undoStack();
    const int stackBefore = undoStack->count();

    QCOMPARE(countMatchingICs(), 1);

    // removeICFile is private; the user-facing trigger is the TrashButton
    // (pushButtonRemoveIC) emitting its removeICFile signal. Find the
    // button and emit the signal directly to drive the same code path.
    auto *trashBtn = window->findChild<TrashButton *>("pushButtonRemoveIC");
    QVERIFY(trashBtn);
    emit trashBtn->removeICFile("sub.panda");

    QCOMPARE(countMatchingICs(), 0);
    QVERIFY2(!QFile::exists(icPath), "removeICFile must delete the .panda file");

    // The load-bearing regression: the IC removal went through the undo
    // stack — pre-fix it was a bare removeItem + delete with no command
    // pushed. The file-restoration on undo is out of scope (the .panda was
    // deleted by QFile::remove and isn't part of the undo command).
    QVERIFY2(undoStack->count() > stackBefore,
             "removeICFile must push a DeleteItemsCommand on the undo stack");

    Application::interactiveMode = prevInteractive;
    FileDialogs::setProvider(prevProvider);
}

void TestMainWindowGui::testWaveformOnEmptySceneShowsWarningHQ()
{
    // Regression for WIREDPANDA-HQ on macOS arm64.
    //
    // Pre-fix: triggering actionWaveform on an empty scene drove
    // DolphinModelBuilder::collect() to throw PANDACEPTION. On macOS arm64
    // the exception escaped Application::notify and the process aborted with
    // SIGABRT (captured as a Sentry minidump). The fix wraps
    // on_actionWaveform_triggered's body in the existing generic
    // Application::guardedSlot (used by nearly every slot in the app), so the
    // PANDACEPTION is caught and reported via handleException instead of
    // escaping and calling std::terminate. There's no empty-scene-specific
    // pre-check — the catch is entirely generic.
    //
    // This GUI variant exercises the exact user path. The trigger is posted
    // via Qt::QueuedConnection so the slot is invoked through the platform
    // event dispatcher — on macOS that is QCocoaEventDispatcherPrivate
    // ::postedEventsSourceCallback, the same dispatch frame as the original
    // crash. A direct action->trigger() would call the slot synchronously
    // and bypass Application::notify entirely.
    //
    // The non-GUI catch infrastructure is verified separately by
    // TestNotifyCatch; this test exercises the path with a real MainWindow.
    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;

    std::unique_ptr<MainWindow> window(createMW());

    QVERIFY2(window->currentTab()->scene()->elements().isEmpty(),
             "Fresh tab must have an empty scene to reproduce WIREDPANDA-HQ");

    // Poll-and-dismiss the QMessageBox guardedSlot's handleException shows
    // once it catches the PANDACEPTION. A one-shot singleShot(0) can't work
    // here — it fires before the queued action trigger runs, so it would see
    // no dialog and hang on QDialog::exec.
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    auto *action = window->findChild<QAction *>("actionWaveform");
    QVERIFY(action);
    QMetaObject::invokeMethod(action, "trigger", Qt::QueuedConnection);

    // The dialog appearing (and being dismissed) IS the pass condition: no
    // abort — guardedSlot caught the PANDACEPTION and handleException showed a
    // dialog instead of letting it escape to std::terminate. On macOS, a
    // SIGABRT here is the WIREDPANDA-HQ signature.
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),"handleException's dialog must have appeared");
    QVERIFY(window->isVisible());

    Application::interactiveMode = prevInteractive;
}

void TestMainWindowGui::testRecoveredAutosaveCountsAsModifiedF6()
{
    // Regression test (F6): hasModifiedFiles() compared the workspace's
    // *basename* against Settings::autosaveFiles(), which stores *absolute*
    // paths — the "recovered autosave counts as modified" check could never
    // match. After autosave recovery (clean undo stack), closing the app
    // skipped the save prompt and ~WorkSpace deleted the autosave file: the
    // crash-recovered work vanished silently.
    const QString savePath = m_fixtureDir + "/recovered_autosave.panda";
    createMWFixture(savePath);

    const QStringList previousAutosaves = Settings::autosaveFiles();
    Settings::setAutosaveFiles({QFileInfo(savePath).absoluteFilePath()});

    {
        std::unique_ptr<MainWindow> window(createMW());
        window->loadPandaFile(savePath);

        // Freshly loaded: clean undo stack, so only the autosave-list check
        // can (and must) report the recovered file as modified.
        QVERIFY(window->currentTab()->scene()->undoStack()->isClean());
        QVERIFY(window->hasModifiedFiles());
    }

    Settings::setAutosaveFiles(previousAutosaves);
    QFile::remove(savePath);
}

// ===========================================================================
// MainWindow.cpp coverage completion
// ===========================================================================

void TestMainWindowGui::testConstructorWithFileNameArgumentLoadsFile()
{
    const QString path = m_fixtureDir + "/ctor_load_test.panda";
    createMWFixture(path);

    Settings::setLanguage("en");
    std::unique_ptr<MainWindow> window(new MainWindow(path));
    window->show();

    QVERIFY(window->currentTab());
    QCOMPARE(window->currentTab()->fileInfo().absoluteFilePath(), QFileInfo(path).absoluteFilePath());
}

void TestMainWindowGui::testExamplesMenuHiddenWhenNoExamplesDirectoryFound()
{
    // InstallRelativePaths::candidates("Examples")'s only candidate that matches in this build
    // (no Examples/ next to the built binary) is the bare-CWD fallback -- this repo's own root
    // has a real top-level Examples/ directory, which is why every other test here finds real
    // examples. Temporarily running from an empty directory forces every candidate to miss,
    // deterministically reproducing setupExamplesMenu()'s "hide the empty menu" branch without
    // touching any real shared resource (each ctest test is its own process; this only affects
    // this one process's CWD, restored before returning).
    const QString originalCwd = QDir::currentPath();
    QTemporaryDir emptyDir;
    QVERIFY(emptyDir.isValid());
    QVERIFY(QDir::setCurrent(emptyDir.path()));

    Settings::setLanguage("en");
    std::unique_ptr<MainWindow> window(new MainWindow());
    window->show();

    QVERIFY(QDir::setCurrent(originalCwd));

    auto *menuExamples = window->findChild<QMenu *>("menuExamples");
    QVERIFY(menuExamples);
    QVERIFY(menuExamples->isEmpty());
    QVERIFY(!menuExamples->menuAction()->isVisible());
}

void TestMainWindowGui::testExamplesMenuListsFoldersAsOneExample()
{
    // The menu looks for Examples/ from the current directory: give it one of our own
    const QString originalCwd = QDir::currentPath();
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    for (const auto *folder : {"Examples/big-game", "Examples/only-chips"}) {
        QVERIFY(QDir(dir.path()).mkpath(folder));
    }
    for (const auto *name : {"adder.panda", "zebra.panda", "big-game/big-game.panda", "big-game/chip.panda",
                             "only-chips/chip.panda"}) {
        QFile file(dir.path() + "/Examples/" + name);
        QVERIFY(file.open(QIODevice::WriteOnly));
    }
    QVERIFY(QDir::setCurrent(dir.path()));

    Settings::setLanguage("en");
    std::unique_ptr<MainWindow> window(new MainWindow());

    QVERIFY(QDir::setCurrent(originalCwd));

    auto *menuExamples = window->findChild<QMenu *>("menuExamples");
    QVERIFY(menuExamples);
    QStringList titles;
    QStringList files;
    const auto actions = menuExamples->actions();
    for (const auto *action : actions) {
        titles.append(action->text());
        files.append(action->data().toString());
    }
    QCOMPARE(titles, QStringList({"Adder", "Big Game", "Zebra"}));
    QCOMPARE(files.at(1), QString("Examples/big-game/big-game.panda"));
}

void TestMainWindowGui::testPopulateContentMenuOpenFolderAction()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *menuExercises = window->findChild<QMenu *>("menuExercises");
    QVERIFY(menuExercises);
    emit menuExercises->aboutToShow(); // populateContentMenu() rebuilds the menu on demand

    auto *openFolderAction = menuExercises->actions().constFirst();
    QVERIFY2(openFolderAction->text().contains("Exercises"), qPrintable(openFolderAction->text()));

    MainWindowGuiUrlOpenCapturer capturer;
    QDesktopServices::setUrlHandler(QStringLiteral("file"), &capturer, "handle");

    openFolderAction->trigger();

    QDesktopServices::unsetUrlHandler(QStringLiteral("file"));

    QCOMPARE(capturer.urls.size(), 1);
}

void TestMainWindowGui::testPopulateContentMenuOpenFolderActionShowsWarningWhenUnwritable()
{
    // preferredContentDir() always resolves to a real writable directory in a normal test
    // environment (falls back to Documents/wiRedPanda/Exercises, created on demand), so the
    // "could not create or access a folder" warning branch needs
    // m_preferredContentDirForTesting's dedicated seam rather than real OS permission
    // manipulation -- mirrors ExerciseTourResources::resolveWritableDir()'s own testable seam
    // for the same "nothing is writable" case.
    std::unique_ptr<MainWindow> window(createMW());
    window->m_preferredContentDirForTesting = [](const QString &) { return QString(); };

    auto *menuExercises = window->findChild<QMenu *>("menuExercises");
    QVERIFY(menuExercises);
    emit menuExercises->aboutToShow();

    auto *openFolderAction = menuExercises->actions().constFirst();
    QVERIFY2(openFolderAction->text().contains("Exercises"), qPrintable(openFolderAction->text()));

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    openFolderAction->trigger();
    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }),
              "The 'could not open folder' warning must have appeared");
}

void TestMainWindowGui::testEditSubcircuitRequestedOpensICTab()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->setContextDir(m_fixtureDir);

    auto *ic = placeEmbeddedIC(scene, m_fixtureDir, "edit_subcircuit_test");

    auto *editor = window->findChild<ElementEditor *>();
    QVERIFY(editor);

    auto *tabs = findTabs(window.get());
    const int countBefore = tabs->count();

    emit editor->editSubcircuitRequested(ic->blobName(), ic->id());

    QCOMPARE(tabs->count(), countBefore + 1);
}

void TestMainWindowGui::testReportTranslationErrorOpensWeblate()
{
    std::unique_ptr<MainWindow> window(createMW());

    MainWindowGuiUrlOpenCapturer capturer;
    QDesktopServices::setUrlHandler(QStringLiteral("https"), &capturer, "handle");

    auto *action = window->findChild<QAction *>("actionReportTranslationError");
    QVERIFY(action);
    action->trigger();

    QDesktopServices::unsetUrlHandler(QStringLiteral("https"));

    QCOMPARE(capturer.urls.size(), 1);
    QCOMPARE(capturer.urls.constFirst(), QStringLiteral("https://hosted.weblate.org/projects/wiredpanda/wiredpanda"));
}

void TestMainWindowGui::testCloseEventClosesAfterConfirmedSave()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->setAttribute(Qt::WA_DeleteOnClose, false);

    // Dirty the tab's undo stack so hasModifiedFiles() is true, driving closeEvent() into the
    // closeFiles() branch rather than the plain "Are you sure?" one.
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(!scene->undoStack()->isClean());

    // Discard (don't save) so closeTab()/closeFiles() succeed without needing a real path.
    TestUtils::AutoDismisser dismisser([](QWidget *w) {
        auto *msgBox = qobject_cast<QMessageBox *>(w);
        if (!msgBox) return false;
        if (auto *btn = msgBox->button(QMessageBox::No)) { btn->click(); return true; }
        return false;
    });

    window->close();

    QVERIFY2(TestUtils::waitFor([&] { return !window->isVisible(); }), "window must have closed after discarding");
}

void TestMainWindowGui::testCloseEventIgnoredWhenCancelled()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->setAttribute(Qt::WA_DeleteOnClose, false);
    QVERIFY(window->currentTab()->scene()->undoStack()->isClean());

    TestUtils::AutoDismisser dismisser([](QWidget *w) {
        auto *msgBox = qobject_cast<QMessageBox *>(w);
        if (!msgBox) return false;
        if (auto *btn = msgBox->button(QMessageBox::Cancel)) { btn->click(); return true; }
        return false;
    });

    window->close();

    QVERIFY2(TestUtils::waitFor([&] { return dismisser.dismissCount() >= 1; }), "the \"Are you sure?\" dialog must have appeared");
    QVERIFY(window->isVisible());
}

void TestMainWindowGui::testWidgetAndDolphinHostAccessors()
{
    std::unique_ptr<MainWindow> window(createMW());
    QCOMPARE(window->widget(), static_cast<QWidget *>(window.get()));
    QCOMPARE(window->dolphinHost(), static_cast<DolphinHost *>(window.get()));
}

void TestMainWindowGui::testActionsAreNoOpsWithNoCurrentTab()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    tabs->tabCloseRequested(0);
    QCOMPARE(window->currentTab(), nullptr);

    const QStringList actionNames = {
        "actionSelectAll", "actionGates", "actionZoomIn", "actionZoomOut",
        "actionResetZoom", "actionZoomToFit", "actionRestart",
        "actionFlipHorizontally", "actionFlipVertically",
        "actionAlignLeft", "actionAlignRight", "actionAlignTop", "actionAlignBottom",
        "actionAlignHorizontalCenter", "actionAlignVerticalCenter",
        "actionDistributeHorizontally", "actionDistributeVertically",
        "actionMute", "actionWaveform",
    };
    for (const QString &name : actionNames) {
        auto *action = window->findChild<QAction *>(name);
        QVERIFY2(action, qPrintable(name));
        action->trigger();
    }
    QVERIFY2(!window->m_bwd, "actionWaveform must be a no-op with no current tab and no existing m_bwd");

    // ElementPalette::addElementRequested's no-tab guard: deletes the payload and returns.
    emit window->palette()->addElementRequested(new QMimeData());

    // clickTarget()'s own no-tab guard.
    window->clickTarget(QStringLiteral("select:Clock"));

    QVERIFY(window->isVisible());
    QCOMPARE(window->currentTab(), nullptr);
}

void TestMainWindowGui::testOpenedFilesAreShownWhole()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->resize(1000, 700);

    const auto files = QDir(TestUtils::examplesDir()).entryList({"*.panda"}, QDir::Files);
    QVERIFY(!files.isEmpty());
    for (const QString &file : files) {
        window->loadPandaFile(TestUtils::examplesDir() + file);

        const auto *view = window->currentTab()->view();
        const QRect circuit = view->mapFromScene(window->currentTab()->scene()->circuitBoundingRect()).boundingRect();
        QVERIFY2(view->viewport()->rect().contains(circuit), qPrintable(file));
        QVERIFY2(view->transform().m11() <= 1.0, qPrintable(file));
    }
}

void TestMainWindowGui::testAlignDistributeFlipZoomToFitActionsWithTab()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();

    auto *and1 = new And();
    auto *and2 = new And();
    auto *and3 = new And();
    and1->setPos(0, 0);
    and2->setPos(200, 80);
    and3->setPos(400, 160);
    scene->receiveCommand(new AddItemsCommand({and1, and2, and3}, scene));

    auto *undoStack = scene->undoStack();

    // Each of these delegates unconditionally to a Scene method that only pushes an undo
    // command with a real (3-element, for distribute) selection -- reselect before every
    // trigger since some of these can shift positions enough to matter for the next one.
    const QStringList actionsToCheck = {
        "actionFlipVertically",
        "actionAlignLeft", "actionAlignRight", "actionAlignTop", "actionAlignBottom",
        "actionAlignHorizontalCenter", "actionAlignVerticalCenter",
        "actionDistributeHorizontally", "actionDistributeVertically",
    };
    for (const QString &name : actionsToCheck) {
        scene->clearSelection();
        and1->setSelected(true);
        and2->setSelected(true);
        and3->setSelected(true);

        auto *action = window->findChild<QAction *>(name);
        QVERIFY2(action, qPrintable(name));
        const int countBefore = undoStack->count();
        action->trigger();
        QVERIFY2(undoStack->count() > countBefore, qPrintable(name));
    }

    auto *zoomToFitAction = window->findChild<QAction *>("actionZoomToFit");
    QVERIFY(zoomToFitAction);
    auto *view = window->currentTab()->view();
    const QTransform transformBefore = view->transform();
    view->scale(5.0, 5.0); // zoom in first so zoomToFit has a real change to make
    zoomToFitAction->trigger();
    QVERIFY(view->transform() != transformBefore * QTransform().scale(5.0, 5.0));

    auto *minimapAction = window->findChild<QAction *>("actionShowMinimap");
    QVERIFY(minimapAction);
    const bool checkedBefore = minimapAction->isChecked();
    minimapAction->trigger();
    QCOMPARE(Settings::minimapVisible(), !checkedBefore);
}

/// The minimap of the current tab, after the window has done its layout
static QWidget *currentMinimap(MainWindow *window)
{
    QCoreApplication::processEvents();
    return window->currentTab()->findChild<QWidget *>("minimap");
}

void TestMainWindowGui::testTabsShareThePlaceOfTheMinimap()
{
    Settings::setMinimapPlacement({});
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    std::unique_ptr<MainWindow> window(createMW());
    window->resize(1300, 900);
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    auto *tabs = findTabs(window.get());
    QCOMPARE(tabs->count(), 2);

    // Both tabs have already shown theirs
    const QRect first = currentMinimap(window.get())->geometry();
    tabs->setCurrentIndex(0);
    QCOMPARE(currentMinimap(window.get())->geometry(), first);

    TestUtils::dragWidget(currentMinimap(window.get()), {100, 12}, {-2000, -2000});
    const QRect moved = currentMinimap(window.get())->geometry();
    QVERIFY(moved != first);
    tabs->setCurrentIndex(1);
    QCOMPARE(currentMinimap(window.get())->geometry(), moved);

    TestUtils::dragWidget(currentMinimap(window.get()), {moved.width() - 2, moved.height() - 2}, {60, 40});
    const QRect resized = currentMinimap(window.get())->geometry();
    QCOMPARE(resized, moved.adjusted(0, 0, 60, 40));
    tabs->setCurrentIndex(0);
    QCOMPARE(currentMinimap(window.get())->geometry(), resized);

    // The other tab gets the new size of the window only when it's shown
    TestUtils::dragWidget(currentMinimap(window.get()), {100, 12}, {2000, 2000});
    window->resize(1100, 700);
    const QRect corner = currentMinimap(window.get())->geometry();
    QCOMPARE(corner.size(), resized.size());
    tabs->setCurrentIndex(1);
    QCOMPARE(currentMinimap(window.get())->geometry(), corner);
}

void TestMainWindowGui::testOldPlaceOfTheMinimapIsUsedOnce()
{
    // Version 5.2.2 saved it, and the user had hidden the minimap
    TestUtils::saveOldMinimapGeometry(QRect(40, 60, 300, 200));
    Settings::setMinimapVisible(false);
    const auto restore = qScopeGuard([] {
        Settings::setMinimapPlacement({});
        Settings::setMinimapVisible(true);
    });

    std::unique_ptr<MainWindow> window(createMW());
    window->resize(1300, 900);
    QTest::keyClick(window.get(), Qt::Key_N, Qt::ControlModifier);
    QVERIFY(!currentMinimap(window.get())->isVisible());

    window->findChild<QAction *>("actionShowMinimap")->trigger();
    QVERIFY(TestUtils::waitFor([] { return !Settings::oldMinimapGeometry().isValid(); })); // It's converted when the user sees it
    QCOMPARE(currentMinimap(window.get())->geometry(), QRect(40, 60, 300, 200));

    // The first tab was made before that, and must not bring the old place back
    TestUtils::dragWidget(currentMinimap(window.get()), {100, 12}, {2000, 2000});
    const QRect moved = currentMinimap(window.get())->geometry();
    const MinimapPlacement placement = Settings::minimapPlacement();
    QCOMPARE(placement.corner, Qt::BottomRightCorner);
    findTabs(window.get())->setCurrentIndex(0);
    QCOMPARE(currentMinimap(window.get())->geometry(), moved);
    currentMinimap(window.get())->grab(); // Paints it now
    QCOMPARE(Settings::minimapPlacement(), placement);
}

void TestMainWindowGui::testExerciseOverlayDetachesAndReattachesAcrossTabSwitch()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    const QString exercisePath = writeJsonFixture(m_tempDir, "tabswitch_exercise.json", R"({
        "id": "test-mw-tabswitch",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "instruction": "i", "hint": "h", "requiredElements": [], "requiredConnections": [] }
        ]
    })");

    window->startExercise(exercisePath);
    QVERIFY(window->m_exerciseEngine->isActive());
    QVERIFY(window->m_exerciseOverlay);
    QCOMPARE(window->m_exerciseOverlay->parentWidget(), tabs->widget(0));

    auto *newTabAction = window->findChild<QAction *>("actionNew");
    QVERIFY(newTabAction);
    newTabAction->trigger();
    QCOMPARE(tabs->count(), 2);
    tabs->setCurrentIndex(1);

    // Detached from tab0, reattached to tab1 by onCurrentTabChanged() since the exercise is
    // still active.
    QCOMPARE(window->m_exerciseOverlay->parentWidget(), tabs->widget(1));
    QVERIFY(window->m_exerciseOverlay->isVisible());
}

void TestMainWindowGui::testExportWrapperMethodsDelegateToController()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new InputSwitch(), new Led()}, scene));

    const QString arduinoPath = m_fixtureDir + "/wrapper_test.ino";
    window->exportToArduino(arduinoPath);
    QVERIFY(QFile::exists(arduinoPath));

    const QString svPath = m_fixtureDir + "/wrapper_test.sv";
    window->exportToSystemVerilog(svPath);
    QVERIFY(QFile::exists(svPath));

    {
        TestUtils::ScopedStdoutCapture capture(m_fixtureDir + "/wrapper_stdout1.txt");
        window->exportToWaveFormFile(QStringLiteral("nonexistent_waveform.dolphin"));
        QVERIFY2(!capture.contents().isEmpty(), "exportToWaveFormFile's print() must have written CSV output");
    }

    {
        const QString stdinPath = m_fixtureDir + "/wrapper_stdin.txt";
        QFile stdinFile(stdinPath);
        QVERIFY(stdinFile.open(QIODevice::WriteOnly));
        stdinFile.write("1,1\n0\n");
        stdinFile.close();

        TestUtils::ScopedStdoutCapture capture(m_fixtureDir + "/wrapper_stdout2.txt");
        TestUtils::ScopedStdinRedirect stdinRedirect(stdinPath);
        window->exportToWaveFormTerminal();
        QVERIFY2(!capture.contents().isEmpty(), "exportToWaveFormTerminal's print() must have written CSV output");
    }
}

void TestMainWindowGui::testRetranslateUiHandlesInlineIcAndElementsAndEngines()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));

    const QString exercisePath = writeJsonFixture(m_tempDir, "retranslate_exercise.json", R"({
        "id": "test-mw-retranslate-ex",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "instruction": "i", "hint": "h", "requiredElements": [], "requiredConnections": [] }
        ]
    })");
    window->startExercise(exercisePath);
    QVERIFY(window->m_exerciseEngine->isActive());

    const QString tourPath = writeJsonFixture(m_tempDir, "retranslate_tour.json", R"({
        "id": "test-mw-retranslate-tour",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "title": "T", "body": "B", "target": "" }
        ]
    })");
    window->startTour(tourPath);
    QVERIFY(window->m_tourEngine->isActive());

    // Exercises a real inline-IC tab's "[blobName]" tab-title branch alongside the regular
    // fileInfo-based one already exercised elsewhere.
    window->openICInTab("inline_blob", -1, ICTestHelpers::readFile(m_fixtureDir + "/test_circuit.panda"));

    window->retranslateUi(); // must not crash with a real element, an inline-IC tab, and both engines active.

    QVERIFY(window->isVisible());
}

void TestMainWindowGui::testPopulateLanguageMenuSwitchesLanguage()
{
    std::unique_ptr<MainWindow> window(createMW());

    auto *menuLanguage = window->findChild<QMenu *>("menuLanguage");
    QVERIFY(menuLanguage);
    QVERIFY(!menuLanguage->actions().isEmpty());

    auto *action = menuLanguage->actions().constFirst();
    action->trigger();

    QCOMPARE(Settings::language(), action->data().toString());
}

void TestMainWindowGui::testWaveformActionRaisesExistingWindow()
{
    std::unique_ptr<MainWindow> window(createMW());
    // BewavedDolphin requires at least one input and one output element.
    window->currentTab()->scene()->addItem(new InputSwitch());
    window->currentTab()->scene()->addItem(new Led());
    auto *action = window->findChild<QAction *>("actionWaveform");
    QVERIFY(action);

    action->trigger();
    QVERIFY(window->m_bwd);
    BewavedDolphin *firstInstance = window->m_bwd;

    action->trigger(); // already open -- must raise/activate the same instance, not recreate it.
    QCOMPARE(window->m_bwd, firstInstance);
}

void TestMainWindowGui::testWindowActivateDeactivateTogglesSimulation()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *sim = window->currentTab()->simulation();
    QVERIFY(sim->isRunning());

    QEvent deactivate(QEvent::WindowDeactivate);
    QApplication::sendEvent(window.get(), &deactivate);
    QVERIFY(!sim->isRunning());

    QEvent activate(QEvent::WindowActivate);
    QApplication::sendEvent(window.get(), &activate);
    QVERIFY(sim->isRunning());
}

void TestMainWindowGui::testDolphinFileNameAccessors()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->setDolphinFileName(QStringLiteral("myWave.dolphin"));
    QCOMPARE(window->dolphinFileName(), QStringLiteral("myWave.dolphin"));
}

void TestMainWindowGui::testActionICPreviewTogglesSetting()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *action = window->findChild<QAction *>("actionICPreview");
    QVERIFY(action);

    action->trigger();

    QCOMPARE(Settings::icPreviewDisabled(), !action->isChecked());
}

void TestMainWindowGui::testClickTargetDrivesEachKnownId()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabElements = window->findChild<QTabWidget *>("tabElements");
    QVERIFY(tabElements);
    auto *scene = window->currentTab()->scene();
    // BewavedDolphin requires at least one input and one output element.
    scene->addItem(new InputSwitch());
    scene->addItem(new Led());

    window->clickTarget(QStringLiteral("ioTab"));
    QCOMPARE(tabElements->currentIndex(), 0);
    window->clickTarget(QStringLiteral("gatesTab"));
    QCOMPARE(tabElements->currentIndex(), 1);
    window->clickTarget(QStringLiteral("combinational"));
    QCOMPARE(tabElements->currentIndex(), 2);
    window->clickTarget(QStringLiteral("memoryTab"));
    QCOMPARE(tabElements->currentIndex(), 3);

    auto *playAction = window->findChild<QAction *>("actionPlay");
    QVERIFY(playAction);
    const bool checkedBefore = playAction->isChecked();
    window->clickTarget(QStringLiteral("actionPlay"));
    QCOMPARE(playAction->isChecked(), !checkedBefore);

    window->clickTarget(QStringLiteral("actionWaveform"));
    QVERIFY(window->m_bwd);

    window->clickTarget(QStringLiteral("bwd:actionCombinational")); // m_bwd is valid now.

    // Selects only the first element of the type, and nothing if there is none.
    scene->addItem(new Led());
    window->clickTarget(QStringLiteral("select:Led"));
    QCOMPARE(scene->selectedElements().size(), 1);
    QCOMPARE(scene->selectedElements().constFirst()->elementType(), ElementType::Led);
    window->clickTarget(QStringLiteral("select:none"));
    QVERIFY(scene->selectedElements().isEmpty());

    // Unknown id: must be a real no-op, not just non-crashing.
    const int elementsBeforeUnknown = static_cast<int>(scene->elements().size());
    window->clickTarget(QStringLiteral("not-a-real-target"));
    QCOMPARE(scene->elements().size(), elementsBeforeUnknown);
}

void TestMainWindowGui::testResolveTourTargetForEachKnownId()
{
    std::unique_ptr<MainWindow> window(createMW());

    // Guard: no active tour overlay yet.
    QCOMPARE(window->resolveTourTarget(QStringLiteral("toolbar")), QRect());

    const QString tourPath = writeJsonFixture(m_tempDir, "resolve_targets_tour.json", R"({
        "id": "test-mw-resolve-targets",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "title": "T", "body": "B", "target": "" }
        ]
    })");
    window->startTour(tourPath);
    QVERIFY(window->m_tourOverlay);

    // Guard variants: empty id / literal "none".
    QCOMPARE(window->resolveTourTarget(QStringLiteral("")), QRect());
    QCOMPARE(window->resolveTourTarget(QStringLiteral("none")), QRect());

    // Widget-based targets: each must resolve to a real, non-null rect.
    const QStringList widgetIds = {"toolbar", "elementPalette", "gatesTab", "ioTab", "canvasArea", "elementEditor", "searchBar"};
    for (const QString &id : widgetIds) {
        QVERIFY2(!window->resolveTourTarget(id).isNull(), qPrintable(id));
    }

    // "bwd:" targets need a real BewavedDolphin instance first.
    window->currentTab()->scene()->addItem(new InputSwitch());
    window->currentTab()->scene()->addItem(new Led());
    auto *waveformAction = window->findChild<QAction *>("actionWaveform");
    QVERIFY(waveformAction);
    waveformAction->trigger();
    QVERIFY(window->m_bwd);

    QVERIFY2(!window->resolveTourTarget(QStringLiteral("bwd:tableView")).isNull(), "bwd:tableView");
    QVERIFY2(!window->resolveTourTarget(QStringLiteral("bwd:toolbar")).isNull(), "bwd:toolbar");
    QVERIFY2(!window->resolveTourTarget(QStringLiteral("bwd:menuBar")).isNull(), "bwd:menuBar");

    // A frame of the circuit, by its title.
    auto *frame = new Frame();
    frame->setLabel(QStringLiteral("Part 1"));
    window->currentTab()->scene()->addItem(frame);
    window->currentTab()->view()->showWholeCircuit();
    QVERIFY(!window->resolveTourTarget(QStringLiteral("frame:Part 1")).isEmpty());
    QCOMPARE(window->resolveTourTarget(QStringLiteral("frame:Part 2")), QRect());

    // Unknown "bwd:" sub-target and unknown plain id both fall through to the empty rect.
    QCOMPARE(window->resolveTourTarget(QStringLiteral("bwd:notreal")), QRect());
    QCOMPARE(window->resolveTourTarget(QStringLiteral("not-a-real-target")), QRect());
}

void TestMainWindowGui::testStartExerciseDrivesClickTargetsAndOverlayParenting()
{
    std::unique_ptr<MainWindow> window(createMW());
    window->currentTab()->scene()->addItem(new Led()); // BewavedDolphin requires at least one output element
    auto *tabElements = window->findChild<QTabWidget *>("tabElements");
    QVERIFY(tabElements);

    // Guards: empty resourcePath, and (separately) a load failure with a real tab.
    window->startExercise(QString());
    QVERIFY(!window->m_exerciseEngine->isActive());
    window->startExercise(QStringLiteral(":/does/not/exist.json"));
    QVERIFY(!window->m_exerciseEngine->isActive());

    const QString path = writeJsonFixture(m_tempDir, "start_exercise.json", R"({
        "id": "test-mw-start-exercise",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "instruction": "i", "hint": "h", "requiredElements": [{"type":"InputSwitch","minCount":1}], "requiredConnections": [], "click": ["ioTab"] },
            { "key": "s1", "instruction": "i", "hint": "h", "requiredElements": [{"type":"InputSwitch","minCount":1}], "requiredConnections": [], "click": ["actionWaveform"], "context": "bwd" },
            { "key": "s2", "instruction": "i", "hint": "h", "requiredElements": [{"type":"InputSwitch","minCount":1}], "requiredConnections": [], "click": [] }
        ]
    })");

    window->startExercise(path);
    QVERIFY(window->m_exerciseEngine->isActive());
    QVERIFY(window->m_exerciseOverlay);
    QCOMPARE(tabElements->currentIndex(), 0); // step 0's click ["ioTab"] ran immediately on start().

    // Satisfy step 0's requirement to advance to step 1, whose click opens the waveform dialog
    // (context "bwd") -- exercises the wantBwd && m_bwd overlay-reparenting branch.
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new InputSwitch()}, scene));

    QVERIFY2(TestUtils::waitFor([&] { return window->m_bwd != nullptr; }), "step 1's actionWaveform click must have opened BeWavedDolphin");
    QVERIFY(window->m_exerciseOverlay);
    QCOMPARE(window->m_exerciseOverlay->parentWidget(), window->m_bwd->centralWidget());

    // Step 1's requirement is already satisfied -- any further circuit change advances to
    // step 2 (context ""), exercising the "!wantBwd && currentTab()" branch's m_bwd-detach line.
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY2(TestUtils::waitFor([&] { return window->m_exerciseOverlay && window->m_exerciseOverlay->parentWidget() == static_cast<QWidget *>(window->currentTab()); }),
             "step 2 must have reparented the overlay back onto the current tab");

    // Closing bwd (still open, now detached from the exercise overlay) while the exercise is
    // still active must hide the overlay and null out bwd's own reference to it.
    ExerciseOverlay *overlay = window->m_exerciseOverlay;
    window->m_bwd->close();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QCoreApplication::processEvents();
    QVERIFY(overlay->isHidden());

    // closeRequested: tears down the overlay (real handler, while it's still valid).
    emit overlay->closeRequested();
    QVERIFY(!window->m_exerciseEngine->isActive());

    // Separately, on a fresh run: force the "overlay already gone" guard by nulling the member
    // directly (friend access) before a circuit change fires stepChanged again -- the handler
    // must return before touching it.
    const QString guardPath = writeJsonFixture(m_tempDir, "start_exercise_guard.json", R"({
        "id": "test-mw-start-exercise-guard",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "g0", "instruction": "i", "hint": "h", "requiredElements": [{"type":"Or","minCount":1}], "requiredConnections": [] },
            { "key": "g1", "instruction": "i", "hint": "h", "requiredElements": [{"type":"Or","minCount":1}], "requiredConnections": [] }
        ]
    })");
    window->startExercise(guardPath);
    QVERIFY(window->m_exerciseEngine->isActive());
    QCOMPARE(window->m_exerciseEngine->currentStep(), 0);
    window->m_exerciseOverlay = nullptr;
    scene->receiveCommand(new AddItemsCommand({new Or()}, scene)); // satisfies g0 -> advances to g1

    // The guard must only skip the overlay-touching part of the handler, not the rest of it --
    // the engine itself must still have advanced to g1 despite the null overlay.
    QVERIFY(window->isVisible());
    QCOMPARE(window->m_exerciseEngine->currentStep(), 1);
}

void TestMainWindowGui::testExerciseCloseRequestedDetachesOverlayFromOpenBewavedDolphin()
{
    std::unique_ptr<MainWindow> window(createMW());
    // BewavedDolphin requires at least one input and one output element.
    window->currentTab()->scene()->addItem(new InputSwitch());
    window->currentTab()->scene()->addItem(new Led());

    const QString path = writeJsonFixture(m_tempDir, "close_requested_bwd_open.json", R"({
        "id": "test-mw-close-requested-bwd-open",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "instruction": "i", "hint": "h", "requiredElements": [], "requiredConnections": [], "click": ["actionWaveform"], "context": "bwd" }
        ]
    })");

    window->startExercise(path);
    QVERIFY(window->m_exerciseEngine->isActive());
    QVERIFY2(TestUtils::waitFor([&] { return window->m_bwd != nullptr; }), "step 0's actionWaveform click must have opened BeWavedDolphin");
    QVERIFY(window->m_exerciseOverlay);

    // Closing the exercise overlay via its real closeRequested handler *while bwd is still
    // open* exercises the "if (m_bwd) m_bwd->setExerciseOverlay(nullptr)" teardown line --
    // distinct from testStartExerciseDrivesClickTargetsAndOverlayParenting()'s scenario, which
    // closes bwd (nulling the QPointer) before ever emitting closeRequested().
    emit window->m_exerciseOverlay->closeRequested();

    QVERIFY(!window->m_exerciseEngine->isActive());
    QVERIFY(window->m_bwd); // bwd itself stays open; only its overlay reference is cleared.
}

void TestMainWindowGui::testStartTourDrivesClickTargetsAndOverlayParenting()
{
    std::unique_ptr<MainWindow> window(createMW());
    // BewavedDolphin requires at least one input and one output element.
    window->currentTab()->scene()->addItem(new InputSwitch());
    window->currentTab()->scene()->addItem(new Led());

    // Guards: empty resourcePath, and (separately) a load failure.
    window->startTour(QString());
    QVERIFY(!window->m_tourEngine->isActive());
    window->startTour(QStringLiteral(":/does/not/exist.json"));
    QVERIFY(!window->m_tourEngine->isActive());

    const QString path = writeJsonFixture(m_tempDir, "start_tour.json", R"({
        "id": "test-mw-start-tour",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "s0", "title": "T", "body": "B", "target": "elementPalette", "click": ["gatesTab"] },
            { "key": "s1", "title": "T", "body": "B", "target": "bwd:tableView", "click": ["actionWaveform"] },
            { "key": "s2", "title": "T", "body": "B", "target": "elementPalette" }
        ]
    })");

    window->startTour(path);
    QVERIFY(window->m_tourEngine->isActive());
    QVERIFY(window->m_tourOverlay);

    auto *tabElements = window->findChild<QTabWidget *>("tabElements");
    QVERIFY(tabElements);
    QCOMPARE(tabElements->currentIndex(), 1); // step 0's click ["gatesTab"] ran on start().
    QCOMPARE(window->m_tourOverlay->parentWidget(), static_cast<QWidget *>(window.get()));

    window->m_tourEngine->advanceStep();

    // step 1's click opens the waveform dialog, then its "bwd:" target reparents the overlay.
    QVERIFY2(TestUtils::waitFor([&] { return window->m_bwd != nullptr; }), "step 1's actionWaveform click must have opened BeWavedDolphin");
    // GCC's -O3 inliner flags the parentWidget() call below as a potential null dereference --
    // a false positive: it fires on evaluating parentWidget() itself, not on anything this
    // lambda does with the result (the preceding null-guard doesn't change the warning), and
    // Clang/MSVC don't see it.
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnull-dereference"
#endif
    QVERIFY2(TestUtils::waitFor([&] { return window->m_tourOverlay && window->m_tourOverlay->parentWidget() == static_cast<QWidget *>(window->m_bwd); }),
             "tour overlay must have reparented onto the bwd window");

    window->m_tourEngine->advanceStep();

    // step 2's non-"bwd:" target reparents the overlay back onto MainWindow itself.
    QVERIFY2(TestUtils::waitFor([&] { return window->m_tourOverlay && window->m_tourOverlay->parentWidget() == static_cast<QWidget *>(window.get()); }),
             "tour overlay must have reparented back onto MainWindow for a non-bwd target");
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif

    // closeRequested: tears down the overlay (real handler, while it's still valid).
    emit window->m_tourOverlay->closeRequested();
    QVERIFY(!window->m_tourEngine->isActive());

    // Separately, on a fresh run: force the "overlay already gone" guard by nulling the member
    // directly (friend access) before advancing -- the handler must return before touching it.
    const QString guardPath = writeJsonFixture(m_tempDir, "start_tour_guard.json", R"({
        "id": "test-mw-start-tour-guard",
        "title": "T",
        "description": "T",
        "steps": [
            { "key": "g0", "title": "T", "body": "B", "target": "elementPalette" },
            { "key": "g1", "title": "T", "body": "B", "target": "elementPalette" }
        ]
    })");
    window->startTour(guardPath);
    QVERIFY(window->m_tourEngine->isActive());
    QCOMPARE(window->m_tourEngine->currentStep(), 0);
    window->m_tourOverlay = nullptr;
    window->m_tourEngine->advanceStep();

    // The guard must only skip the overlay-touching part of the handler, not the rest of it --
    // the engine itself must still have advanced to g1 despite the null overlay.
    QVERIFY(window->isVisible());
    QCOMPARE(window->m_tourEngine->currentStep(), 1);
}

void TestMainWindowGui::startBuiltInTour(MainWindow *window, const QString &name)
{
    const QString previousDir = QDir::currentPath();
    const auto restoreDir = qScopeGuard([&previousDir] { QDir::setCurrent(previousDir); });
    QDir::setCurrent(TestUtils::examplesDir() + "..");
    Settings::setTourProgress(name, 0);
    window->startTour(":/Tours/" + name + ".json");
    QCoreApplication::processEvents(); // The window may still be getting its final size
    // The circuit's path is relative to that directory
    QVERIFY(window->m_tourCircuit);
}

void TestMainWindowGui::testEveryStepOfTheToursHasItsTarget_data()
{
    QTest::addColumn<QString>("name");
    const auto files = QDir(":/Tours").entryInfoList({"*.json"}, QDir::Files);
    QVERIFY(files.size() >= 2);
    for (const auto &file : files) {
        QTest::newRow(qPrintable(file.completeBaseName())) << file.completeBaseName();
    }
}

void TestMainWindowGui::testEveryStepOfTheToursHasItsTarget()
{
    QFETCH(QString, name);
    std::unique_ptr<MainWindow> window(createMW());
    startBuiltInTour(window.get(), name);
    const auto *circuit = window->currentTab();

    const int total = window->m_tourEngine->totalSteps();
    for (int step = 0; step < total; ++step) {
        QCOMPARE(window->m_tourEngine->currentStep(), step);
        QCoreApplication::processEvents();
        const TourOverlay *overlay = window->m_tourOverlay;
        QVERIFY(overlay);

        const TourStep &data = window->m_tourEngine->currentStepData();
        QVERIFY2(!data.title.isEmpty() && !data.body.isEmpty(), qPrintable(data.title));
        if (!data.target.isEmpty()) {
            const QRect target = window->resolveTourTarget(data.target);
            QVERIFY2(!target.isEmpty() && overlay->rect().intersects(target), qPrintable(data.target));
        }
        QCOMPARE(window->currentTab(), circuit);
        window->m_tourEngine->advanceStep();
    }

    QVERIFY(!window->m_tourOverlay);
    QVERIFY(Settings::completedTours().contains(name));
    if (window->m_bwd) {
        window->m_bwd->close(); // Doesn't ask about the values that the tour changed
    }
}

void TestMainWindowGui::testTourLeavesNothingBehindOnTheScreen_data()
{
    testEveryStepOfTheToursHasItsTarget_data();
}

void TestMainWindowGui::testTourLeavesNothingBehindOnTheScreen()
{
    QFETCH(QString, name);
    std::unique_ptr<MainWindow> window(createMW());
    window->setWindowState(Qt::WindowNoState);
    window->resize(1000, 760);
    startBuiltInTour(window.get(), name);
    window->currentTab()->simulation()->stop(); // Nothing else may change between the two pictures

    const auto check = [&] {
        QTest::qWait(50);
        TourOverlay *overlay = window->m_tourOverlay;
        QWidget *top = overlay->window();
        if (auto *focused = top->focusWidget()) {
            focused->clearFocus(); // A text cursor blinks
        }
        QTest::qWait(50);

        // What was painted step by step, and the same painted at once
        const QImage onScreen = top->screen()->grabWindow(top->winId()).toImage().convertToFormat(QImage::Format_RGB32);
        const QImage expected = top->grab().toImage().convertToFormat(QImage::Format_RGB32);
        QCOMPARE(onScreen.size(), expected.size());
        QRect different;
        for (int y = 0; y < expected.height(); ++y) {
            for (int x = 0; x < expected.width(); ++x) {
                const QRgb a = onScreen.pixel(x, y), b = expected.pixel(x, y);
                // Smoothed edges may differ a little. The shadow of the tour differs much more.
                if (qAbs(qRed(a) - qRed(b)) + qAbs(qGreen(a) - qGreen(b)) + qAbs(qBlue(a) - qBlue(b)) > 90) {
                    different |= QRect(x, y, 1, 1);
                }
            }
        }
        QVERIFY2(different.isEmpty(), qPrintable(QString("%1: %2,%3 %4x%5").arg(window->m_tourEngine->currentStepData().title)
                                                     .arg(different.x()).arg(different.y()).arg(different.width()).arg(different.height())));
    };

    const int total = window->m_tourEngine->totalSteps();
    for (int step = 0; step < total; ++step) {
        check();
        if (QTest::currentTestFailed()) {
            break;
        }
        if (step < total - 1) {
            window->m_tourEngine->advanceStep();
        }
    }
    if (window->m_bwd) {
        window->m_bwd->close();
    }
}

void TestMainWindowGui::testTourCircuitIsNotUnsavedWork()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    auto *usersTab = window->currentTab();

    startBuiltInTour(window.get(), "welcome");
    QCOMPARE(tabs->count(), 2);
    QVERIFY(window->currentTab() != usersTab);
    QVERIFY(usersTab->scene()->elements().isEmpty());

    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(!window->hasModifiedFiles());
    QVERIFY(!window->isWindowModified());
    QCOMPARE(tabs->tabText(1), QStringLiteral("welcome.panda"));

    // The same after the tour, but from there on it is a circuit like any other
    emit window->m_tourOverlay->closeRequested();
    QVERIFY(!window->m_tourEngine->isActive());
    QVERIFY(!window->hasModifiedFiles());
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(window->hasModifiedFiles());
    QCOMPARE(tabs->tabText(1), QStringLiteral("welcome.panda*"));
}

void TestMainWindowGui::testTourOpensItsCircuitAgain()
{
    const QString previousDir = QDir::currentPath();
    const auto restoreDir = qScopeGuard([&previousDir] { QDir::setCurrent(previousDir); });
    QVERIFY(QDir::setCurrent(TestUtils::examplesDir() + ".."));

    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    startBuiltInTour(window.get(), "welcome");
    const auto elements = window->currentTab()->scene()->elements().size();
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));

    // What the user did in the previous tour isn't there anymore
    startBuiltInTour(window.get(), "welcome");
    QCOMPARE(tabs->count(), 2);
    QCOMPARE(window->currentTab()->scene()->elements().size(), elements);

    // Work done after the tour isn't thrown away without asking
    emit window->m_tourOverlay->closeRequested();
    scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    {
        auto cancel = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Cancel);
        window->startTour(":/Tours/welcome.json");
        QCOMPARE(cancel.dismissCount(), 1);
    }
    QVERIFY(!window->m_tourEngine->isActive());
    QVERIFY(!window->m_tourOverlay);
    QCOMPARE(window->currentTab()->scene(), scene);
    QCOMPARE(scene->elements().size(), elements + 1);
}

void TestMainWindowGui::testTourFollowsTheUserIntoAChip()
{
    std::unique_ptr<MainWindow> window(createMW());
    startBuiltInTour(window.get(), "welcome");
    const TourOverlay *overlay = window->m_tourOverlay; // The same one until the tour ends
    QVERIFY(overlay);
    auto *circuit = window->currentTab();
    while (window->m_tourEngine->currentStepData().target != "frame:2. Look inside") {
        QVERIFY(window->m_tourEngine->isActive());
        window->m_tourEngine->advanceStep();
    }
    const QRect frame = window->resolveTourTarget("frame:2. Look inside");

    window->loadPandaFile(TestUtils::examplesDir() + "welcome/counter.panda");
    QCoreApplication::processEvents();
    QVERIFY(window->currentTab() != circuit);
    const QRect canvas = window->resolveTourTarget("canvasArea");
    QCOMPARE(overlay->m_highlightRect, canvas);

    // The next step is about the first circuit
    window->m_tourEngine->advanceStep();
    QCOMPARE(window->currentTab(), circuit);
    window->m_tourEngine->goToPreviousStep();
    QCOMPARE(overlay->m_highlightRect, frame);

    // The spotlight stays on the frame when the user zooms, and the next step shows it whole
    circuit->view()->zoomOut();
    QVERIFY(overlay->m_highlightRect.width() < frame.width());
    for (int k = 0; k < 6; ++k) {
        circuit->view()->zoomIn();
    }
    window->m_tourEngine->advanceStep();
    window->m_tourEngine->goToPreviousStep();
    QCOMPARE(overlay->m_highlightRect.size(), frame.size());
}

void TestMainWindowGui::testTourEndsWithItsCircuitOrItsWindow()
{
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());

    startBuiltInTour(window.get(), "welcome");
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    tabs->tabCloseRequested(tabs->currentIndex()); // Doesn't ask
    QCOMPARE(tabs->count(), 1);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(!window->m_tourEngine->isActive());
    QVERIFY(!window->m_tourOverlay);

    startBuiltInTour(window.get(), "waveforms");
    while (!window->m_bwd) {
        QVERIFY(window->m_tourEngine->isActive());
        window->m_tourEngine->advanceStep();
    }
    window->m_tourEngine->advanceStep(); // Its button changes the values
    window->m_bwd->close();              // Doesn't ask either
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(!window->m_bwd);
    QVERIFY(!window->m_tourEngine->isActive());
    QVERIFY(!window->hasModifiedFiles());
}

void TestMainWindowGui::testTourGoesOnWhenTheUserOpensTheWaveforms()
{
    std::unique_ptr<MainWindow> window(createMW());
    startBuiltInTour(window.get(), "waveforms");
    while (window->m_tourEngine->currentStepData().target != "toolbar") {
        QVERIFY(window->m_tourEngine->isActive());
        window->m_tourEngine->advanceStep();
    }
    const int step = window->m_tourEngine->currentStep();

    window->findChild<QAction *>("actionWaveform")->trigger();
    QVERIFY(window->m_bwd);
    QCOMPARE(window->m_tourEngine->currentStep(), step + 1);
    QCOMPARE(window->m_tourOverlay->parentWidget(), static_cast<QWidget *>(window->m_bwd));

    // Back to this window, which the other one would block
    window->m_tourEngine->goToPreviousStep();
    QVERIFY(!window->m_bwd);
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(window->m_tourEngine->isActive());
    QCOMPARE(window->m_tourOverlay->parentWidget(), static_cast<QWidget *>(window.get()));

    // And forward again, with a new window
    window->m_tourEngine->advanceStep();
    QVERIFY(window->m_bwd);
    QCOMPARE(window->m_tourOverlay->parentWidget(), static_cast<QWidget *>(window->m_bwd));
}

void TestMainWindowGui::testTourLetsAPartBeDroppedOnTheCanvas()
{
    std::unique_ptr<MainWindow> window(createMW());
    startBuiltInTour(window.get(), "welcome");
    while (window->m_tourEngine->currentStepData().target != "elementPalette") {
        QVERIFY(window->m_tourEngine->isActive());
        window->m_tourEngine->advanceStep();
    }
    TourOverlay *overlay = window->m_tourOverlay;
    auto *search = window->findChild<QLineEdit *>("lineEditSearch");
    QCOMPARE(window->childAt(search->mapTo(window.get(), search->rect().center())), search);

    // The canvas isn't in the spotlight, so Qt gives the overlay what is dragged over it
    auto *viewport = window->currentTab()->view()->viewport();
    const QPoint canvasPos = viewport->mapTo(window.get(), viewport->rect().center());
    QCOMPARE(window->childAt(canvasPos), overlay);

    std::unique_ptr<QMimeData> data(ElementLabel(QPixmap(16, 16), ElementType::Or, "").mimeData());
    const QPoint pos = overlay->mapFrom(window.get(), canvasPos);
    QDragEnterEvent enter = makeDragEnterEvent(pos, Qt::CopyAction, data.get(), Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(overlay, &enter);
    QVERIFY(!enter.isAccepted());
    QVERIFY2(window->childAt(canvasPos) == overlay, "This drag has no source, as one from another program");

    // Qt gives the drag to what childAt() finds, and the overlay is back when the drag ends
    overlay->stepAsideFor(data.get());
    QCOMPARE(window->childAt(canvasPos), viewport);
    data.reset();
    QCOMPARE(window->childAt(canvasPos), overlay);
}

void TestMainWindowGui::testExerciseStartsOnAnEmptyTab()
{
    const QString id = QStringLiteral("basic-and-gate");
    const int progress = Settings::exerciseProgress(id);
    const auto restore = qScopeGuard([&] { Settings::setExerciseProgress(id, progress); });
    Settings::setExerciseProgress(id, 0);

    // The circuit of the tour has everything that this exercise asks for
    std::unique_ptr<MainWindow> window(createMW());
    auto *tabs = findTabs(window.get());
    startBuiltInTour(window.get(), "welcome");
    QCOMPARE(tabs->count(), 2);
    window->startExercise(":/Exercises/basic-and-gate.json");
    QCoreApplication::processEvents();

    QVERIFY(!window->m_tourEngine->isActive());
    QCOMPARE(tabs->count(), 3);
    QVERIFY(window->currentTab()->scene()->elements().isEmpty());
    QVERIFY(window->m_exerciseEngine->isActive());
    QCOMPARE(window->m_exerciseEngine->currentStep(), 0);

    // An empty tab is good as it is, and so is the one where the user goes on
    window->startExercise(":/Exercises/basic-and-gate.json");
    QCOMPARE(tabs->count(), 3);
    auto *scene = window->currentTab()->scene();
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(TestUtils::waitFor([&] { return window->m_exerciseEngine->currentStep() == 1; }));
    window->startExercise(":/Exercises/basic-and-gate.json");
    QCOMPARE(tabs->count(), 3);
    QCOMPARE(window->currentTab()->scene(), scene);
}

void TestMainWindowGui::testFirstWindowSizeComesFromTheScreen_data()
{
    // The screens without their taskbar
    QTest::addColumn<QRect>("available");
    QTest::addColumn<QRect>("expected");
    QTest::addColumn<bool>("maximized");
    QTest::newRow("1366x768") << QRect(0, 0, 1366, 728) << QRect(137, 30, 1092, 669) << true;
    QTest::newRow("1600x900") << QRect(0, 0, 1600, 860) << QRect(160, 35, 1280, 791) << true;
    QTest::newRow("1920x1080") << QRect(0, 0, 1920, 1040) << QRect(192, 42, 1536, 956) << false;
    QTest::newRow("4096x2160") << QRect(0, 0, 4096, 2120) << QRect(1248, 560, 1600, 1000) << false;
    QTest::newRow("taskbar at the left") << QRect(60, 0, 1860, 1080) << QRect(246, 44, 1488, 993) << false;
}

void TestMainWindowGui::testFirstWindowSizeComesFromTheScreen()
{
    QFETCH(QRect, available);
    QFETCH(QRect, expected);
    QFETCH(bool, maximized);

    MainWindow window;
    window.setWindowState(Qt::WindowNoState);
    window.setFirstGeometry(available);
    QCOMPARE(window.isMaximized(), maximized);
    window.setWindowState(Qt::WindowNoState);
    QCOMPARE(window.geometry(), expected);
}

void TestMainWindowGui::testSavedWindowSizeIsKept()
{
    const QByteArray saved = Settings::mainWindowGeometry();
    const auto restore = qScopeGuard([&saved] { Settings::setMainWindowGeometry(saved); });

    QByteArray geometry;
    {
        MainWindow window;
        window.setWindowState(Qt::WindowNoState);
        window.setGeometry(20, 40, 780, 640); // The screen of the tests has 800x800
        geometry = window.saveGeometry();
    }
    Settings::setMainWindowGeometry(geometry);

    // This screen is short, so a first start would have opened it maximized
    MainWindow window;
    QVERIFY(!window.isMaximized());
    QCOMPARE(window.size(), QSize(780, 640));
}

void TestMainWindowGui::testCanvasFitsInANarrowWindow()
{
    // Half of a 1280 px wide screen, or of a 1920 px wide one at 150 %
    std::unique_ptr<MainWindow> window(createMW());
    window->setWindowState(Qt::WindowNoState);
    window->resize(640, 600);
    QCoreApplication::processEvents();
    QCOMPARE(window->width(), 640);

    const auto inWindow = [&window](const QWidget *widget) {
        return QRect(widget->mapTo(window.get(), QPoint()), widget->size());
    };
    const auto *view = window->currentTab()->view();
    QVERIFY(window->rect().contains(inWindow(view)));
    QVERIFY(window->rect().contains(inWindow(view->verticalScrollBar())));
    QVERIFY(!inWindow(view).intersects(inWindow(window->findChild<QTabWidget *>("tabElements"))));
}

void TestMainWindowGui::testWelcomeTourStartsOnlyOnce()
{
    const bool shown = Settings::welcomeTourShown();
    const QString previousDir = QDir::currentPath();
    const auto restore = qScopeGuard([&] {
        Settings::setWelcomeTourShown(shown);
        QDir::setCurrent(previousDir);
    });
    QVERIFY(QDir::setCurrent(TestUtils::examplesDir() + ".."));
    Settings::setTourProgress("welcome", 0);

    Settings::setWelcomeTourShown(false);
    {
        std::unique_ptr<MainWindow> window(createMW());
        window->startWelcomeTour();
        QVERIFY(window->m_tourEngine->isActive());
        QCOMPARE(window->m_tourEngine->tourId(), QStringLiteral("welcome"));
        QCOMPARE(window->currentTab()->fileInfo().fileName(), QStringLiteral("welcome.panda"));
    }
    QVERIFY(Settings::welcomeTourShown());
    {
        std::unique_ptr<MainWindow> window(createMW());
        window->startWelcomeTour();
        QVERIFY(!window->m_tourEngine->isActive());
        QCOMPARE(findTabs(window.get())->count(), 1);
    }

    // Without the examples there is no tour, and no error or half open tab either
    Settings::setWelcomeTourShown(false);
    QVERIFY(QDir::setCurrent(m_tempDir.path()));
    std::unique_ptr<MainWindow> window(createMW());
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("The welcome tour can't start"));
    window->startWelcomeTour();
    QVERIFY(!window->m_tourEngine->isActive());
    QCOMPARE(findTabs(window.get())->count(), 1);
}

void TestMainWindowGui::testWelcomeTourWaitsForRecoveredWork()
{
    const bool shown = Settings::welcomeTourShown();
    const auto restore = qScopeGuard([shown] { Settings::setWelcomeTourShown(shown); });
    Settings::setWelcomeTourShown(false);

    std::unique_ptr<MainWindow> window(createMW());
    window->loadPandaFile(m_fixtureDir + "/test_circuit.panda");
    window->startWelcomeTour();
    QVERIFY(!window->m_tourEngine->isActive());
    QVERIFY(!Settings::welcomeTourShown());
}

#include "TestMainWindowGui.moc"
