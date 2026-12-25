// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Ui/TestWorkspaceManager.h"

#include <memory>

#include <QDataStream>
#include <QFile>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalSpy>
#include <QTabWidget>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/Settings.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/ElementPalette.h"
#include "App/UI/MainWindowUI.h"
#include "App/UI/WorkspaceManager.h"
#include "Tests/Common/StubFileDialogProvider.h"
#include "Tests/Common/StubMainWindowHost.h"
#include "Tests/Common/TestUtils.h"

namespace {

// Builds a real, directly-constructible WorkspaceManager plus the collaborators it needs
// (a real ElementPalette so palette()->updateICList()/updateEmbeddedICList() calls have
// somewhere real to land, and a stub host for the rest). Mirrors the established
// TestElementPalette/TestSceneUiBinder fixture pattern.
struct WorkspaceManagerFixture {
    QMainWindow window;
    MainWindowUi ui;
    QTabWidget tabWidget;
    StubMainWindowHost host;
    std::unique_ptr<ElementPalette> palette;
    WorkspaceManager manager{&tabWidget, host};

    WorkspaceManagerFixture()
    {
        ui.setupUi(&window);
        palette = std::make_unique<ElementPalette>(&ui);
        host.widgetValue = &window;
        host.paletteValue = palette.get();
        // Mirrors MainWindow.cpp's real wiring: WorkspaceManager itself never connects this.
        QObject::connect(&tabWidget, &QTabWidget::currentChanged, &manager, &WorkspaceManager::onCurrentIndexChanged);
    }
};

// Pushes a real undo command onto ws's scene so its undo stack is no longer clean --
// the same technique TestWorkspace.cpp uses to dirty a workspace deterministically.
void dirtyUndoStack(WorkSpace *ws)
{
    auto *gate = ElementFactory::buildElement(ElementType::And);
    ws->scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, ws->scene()));
}

// Writes an empty circuit stamped with a format version newer than any real release, which
// WorkSpace::save() refuses to overwrite.
void writeNewerFormatFile(const QString &path)
{
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << QMap<QString, QVariant>();

    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << Serialization::MAGIC_HEADER_CIRCUIT;
    stream << quint32(1) << 999; // QVersionNumber(999)
    Serialization::writePayload(stream, payload);
}

#ifndef Q_OS_WIN
// Shared setup for the closeTab() save-failure scenarios: a saved tab, its directory made
// read-only so the re-save throws instead of returning WorkSpace::SaveOutcome::ReadOnlyTarget
// (Application::interactiveMode stays false, the test-suite default), and a stubbed
// "modified"/"Close tab anyway" dialog sequence. `closeAnywayButton` selects Yes (discard and
// close) or No (keep open) on the "Close tab anyway" dialog. Only compiled on non-Windows --
// its two callers QSKIP() before reaching it on Windows (QFile::setPermissions can't make a
// directory unwritable there; it uses ACLs, not Unix permission bits).
void runCloseTabSaveFailureScenario(WorkspaceManagerFixture &f, QMessageBox::StandardButton closeAnywayButton, bool &closed)
{
    f.manager.createNewTab();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("project.panda");
    f.manager.save(path); // establish a real, already-saved file
    QVERIFY(QFile::exists(path));

    dirtyUndoStack(f.manager.currentTab());

    QVERIFY(QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    auto dismisser = TestUtils::AutoDismisser([closeAnywayButton](QWidget *w) {
        auto *box = qobject_cast<QMessageBox *>(w);
        if (!box) return false;
        if (box->text().contains(QStringLiteral("modified"))) {
            box->button(QMessageBox::Yes)->click();
        } else if (box->text().contains(QStringLiteral("Close tab anyway"))) {
            // NOLINTNEXTLINE(bugprone-branch-clone) -- two distinct dialog texts that can
            // appear on this path both need the same "Yes" response when closeAnywayButton is
            // Yes; not a copy-paste bug.
            box->button(closeAnywayButton)->click();
        } else {
            box->accept(); // the QMessageBox::critical() error dialog in between
        }
        return true;
    });

    closed = f.manager.closeTab(0);

    QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
}
#endif

} // namespace

void TestWorkspaceManager::testAccessorsAreSafeWithNoCurrentTab()
{
    WorkspaceManagerFixture f; // no createNewTab() -- m_currentTab is null

    QCOMPARE(f.manager.currentTabName(), QString());
    QVERIFY(f.manager.icListFile().filePath().isEmpty());
    QCOMPARE(f.manager.dolphinFileName(), QString());

    // No other observable effect when there's no tab -- the guard's whole contract is
    // "don't dereference a null m_currentTab," which not crashing here proves.
    f.manager.setDolphinFileName(QStringLiteral("x"));
}

void TestWorkspaceManager::testDolphinFileNameRoundTripsThroughCurrentTab()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    f.manager.setDolphinFileName(QStringLiteral("waveform.dolphin"));

    QCOMPARE(f.manager.dolphinFileName(), QStringLiteral("waveform.dolphin"));
}

void TestWorkspaceManager::testSaveWithNoExistingFileAndCancelledDialogIsNoOp()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString();

    f.manager.save();

    QCOMPARE(dialogStub.stub.saveCallCount, 1);
    QCOMPARE(f.host.statusMessages.size(), 0);
}

void TestWorkspaceManager::testSaveReadOnlyRetryCancelledReturnsEarly()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    QTemporaryDir readOnlyDir;
    QVERIFY(readOnlyDir.isValid());
    const QString readOnlyTarget = readOnlyDir.filePath("locked.panda");
    QVERIFY(QFile::setPermissions(readOnlyDir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString(); // cancel the "pick a writable location" re-prompt

    f.manager.save(readOnlyTarget);

    Application::interactiveMode = prevInteractive;
    QFile::setPermissions(readOnlyDir.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    QCOMPARE(dialogStub.stub.saveCallCount, 1);
    QVERIFY(!QFile::exists(readOnlyTarget));
    QCOMPARE(f.host.statusMessages.size(), 0);
#endif
}

void TestWorkspaceManager::testSaveRemovesAutosaveRecordOnSuccess()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("recovered.panda");

    // First save establishes the tab's real file path (currentFile() is no longer empty
    // afterward), so the second save below resolves the path directly instead of
    // re-triggering promptSavePath()'s "brand new + autosave-tracked" dialog prompt.
    f.manager.save(path);
    QVERIFY(QFile::exists(path));

    const QStringList prevAutosaves = Settings::autosaveFiles();
    Settings::setAutosaveFiles({path});

    f.manager.save(path);

    QVERIFY(!Settings::autosaveFiles().contains(path));

    Settings::setAutosaveFiles(prevAutosaves);
}

void TestWorkspaceManager::testCloseTabCancelledConfirmationReturnsFalse()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    dirtyUndoStack(f.manager.currentTab());

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Cancel);

    QVERIFY(!f.manager.closeTab(0));
    QCOMPARE(f.tabWidget.count(), 1);
}

void TestWorkspaceManager::testCloseTabDeclinedConfirmationClosesWithoutSaving()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    dirtyUndoStack(f.manager.currentTab());

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::No);

    QVERIFY(f.manager.closeTab(0));
    QCOMPARE(f.tabWidget.count(), 0);
}

void TestWorkspaceManager::testCloseTabKeepsTabWhenSaveDialogIsCancelled()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    dirtyUndoStack(f.manager.currentTab());

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString(); // cancel the "Save File" dialog

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Yes);

    QVERIFY2(!f.manager.closeTab(0), "Cancelling the file dialog must cancel the close");
    QCOMPARE(dialogStub.stub.saveCallCount, 1);
    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(f.tabWidget.count(), 1);
    QCOMPARE(f.manager.currentTab()->scene()->elements().size(), 1);
    QVERIFY(!f.manager.currentTab()->scene()->undoStack()->isClean());
}

void TestWorkspaceManager::testCloseFilesStopsWhenSaveDialogIsCancelled()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    f.manager.createNewTab();
    dirtyUndoStack(f.manager.currentTab());

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString();

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Yes);

    QVERIFY(!f.manager.closeFiles());
    QCOMPARE(f.tabWidget.count(), 2);
}

void TestWorkspaceManager::testCloseTabAsksBeforeDiscardingWhenSaveIsRefused()
{
    WorkspaceManagerFixture f;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("newer.panda");
    writeNewerFormatFile(path);
    f.manager.loadPandaFile(path);
    QVERIFY(f.manager.currentTab()->isFromNewerVersion());
    dirtyUndoStack(f.manager.currentTab());
    f.host.statusMessages.clear();

    bool askedToDiscard = false;
    auto dismisser = TestUtils::AutoDismisser([&askedToDiscard](QWidget *w) {
        auto *box = qobject_cast<QMessageBox *>(w);
        if (!box) return false;
        if (box->text().contains(QStringLiteral("Close tab anyway"))) {
            askedToDiscard = true;
            box->button(QMessageBox::No)->click();
        } else {
            box->button(QMessageBox::Yes)->click();
        }
        return true;
    });

    QVERIFY(!f.manager.closeTab(0));
    QVERIFY(askedToDiscard);
    QCOMPARE(f.tabWidget.count(), 1);
    // Must not claim "File saved successfully."
    QCOMPARE(f.host.statusMessages.size(), 1);
    QCOMPARE(f.host.statusMessages.first().message, QStringLiteral("Cannot save."));
}

void TestWorkspaceManager::testCloseTabAsksBeforeDiscardingWhenSaveThrows()
{
    // Unlike the permission-based scenarios below, a deleted project folder also makes the
    // save throw on Windows.
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    f.manager.save(dir.filePath("project.panda"));
    dirtyUndoStack(f.manager.currentTab());
    QVERIFY(dir.remove());

    auto answer = QMessageBox::No;
    int askedToDiscard = 0;
    auto dismisser = TestUtils::AutoDismisser([&](QWidget *w) {
        auto *box = qobject_cast<QMessageBox *>(w);
        if (!box) return false;
        if (box->text().contains(QStringLiteral("Close tab anyway"))) {
            ++askedToDiscard;
            box->button(answer)->click();
        } else if (box->text().contains(QStringLiteral("modified"))) {
            box->button(QMessageBox::Yes)->click();
        } else {
            box->accept(); // the error message
        }
        return true;
    });

    QVERIFY(!f.manager.closeTab(0));
    QCOMPARE(f.tabWidget.count(), 1);

    answer = QMessageBox::Yes;
    QVERIFY(f.manager.closeTab(0));
    QCOMPARE(f.tabWidget.count(), 0);
    QCOMPARE(askedToDiscard, 2);
}

void TestWorkspaceManager::testCloseTabSaveFailureThenCloseAnywayDiscards()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    WorkspaceManagerFixture f;
    bool closed = false;
    runCloseTabSaveFailureScenario(f, QMessageBox::Yes, closed);

    QVERIFY(closed);
    QCOMPARE(f.tabWidget.count(), 0);
#endif
}

void TestWorkspaceManager::testCloseTabSaveFailureThenCloseAnywayKeepsOpen()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    WorkspaceManagerFixture f;
    bool closed = false;
    runCloseTabSaveFailureScenario(f, QMessageBox::No, closed);

    QVERIFY(!closed);
    QCOMPARE(f.tabWidget.count(), 1);
#endif
}

void TestWorkspaceManager::testConfirmSaveSingleOffersBasicButtons()
{
    WorkspaceManagerFixture f;
    QMessageBox::StandardButtons seenButtons;
    auto dismisser = TestUtils::AutoDismisser([&seenButtons](QWidget *w) {
        auto *box = qobject_cast<QMessageBox *>(w);
        if (!box) return false;
        seenButtons = box->standardButtons();
        box->button(QMessageBox::Yes)->click();
        return true;
    });

    const int result = f.manager.confirmSave(false);

    QCOMPARE(result, static_cast<int>(QMessageBox::Yes));
    QCOMPARE(seenButtons, QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
}

void TestWorkspaceManager::testConfirmSaveMultipleOffersAllButtons()
{
    WorkspaceManagerFixture f;
    QMessageBox::StandardButtons seenButtons;
    auto dismisser = TestUtils::AutoDismisser([&seenButtons](QWidget *w) {
        auto *box = qobject_cast<QMessageBox *>(w);
        if (!box) return false;
        seenButtons = box->standardButtons();
        box->button(QMessageBox::YesToAll)->click();
        return true;
    });

    const int result = f.manager.confirmSave(true);

    QCOMPARE(result, static_cast<int>(QMessageBox::YesToAll));
    QCOMPARE(seenButtons, QMessageBox::Yes | QMessageBox::YesToAll | QMessageBox::No | QMessageBox::NoToAll | QMessageBox::Cancel);
}

void TestWorkspaceManager::testOpenICInTabIsNoOpWithNoCurrentTab()
{
    WorkspaceManagerFixture f;
    f.manager.openICInTab(QStringLiteral("blob"), 0, QByteArray());
    QCOMPARE(f.host.setICButtonsVisibleCallCount, 0);
    QCOMPARE(f.tabWidget.count(), 0);
}

namespace TestWorkspaceManagerTxHelpers {

// Saves a circuit whose Tx nodes hold \a labels, in order, to \a path
void saveTxNodes(const QString &path, const QStringList &labels)
{
    WorkSpace workspace;
    for (int i = 0; i < labels.size(); ++i) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        WirelessNode::setMode(*node, WirelessMode::Tx);
        node->setLabel(labels.at(i));
        node->setPos(64 * i, 0);
        workspace.scene()->addItem(node);
    }
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
}

} // namespace TestWorkspaceManagerTxHelpers

void TestWorkspaceManager::testLoadReportsDuplicateTxLabels()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString unique = dir.filePath("unique.panda");
    const QString shared = dir.filePath("shared.panda");
    TestWorkspaceManagerTxHelpers::saveTxNodes(unique, {"a", "b"});
    TestWorkspaceManagerTxHelpers::saveTxNodes(shared, {"b", "a", "b", "a", "c"});

    WorkspaceManagerFixture f;
    f.manager.loadPandaFile(unique);
    QCOMPARE(f.host.statusMessages.size(), 1);
    QCOMPARE(f.host.statusMessages.constLast().message, QStringLiteral("File loaded successfully."));

    // The file loads as it is, and its message names each shared channel
    f.manager.loadPandaFile(shared);
    QCOMPARE(f.manager.currentTab()->scene()->elements().size(), 5);
    QCOMPARE(f.host.statusMessages.size(), 2);
    const QString message = f.host.statusMessages.constLast().message;
    QVERIFY2(message.startsWith(QStringLiteral("File loaded successfully. ")), qPrintable(message));
    QVERIFY2(message.contains("\"a\", \"b\"") && !message.contains("\"c\""), qPrintable(message));
}

void TestWorkspaceManager::testOpenICInTabReportsDuplicateTxLabels()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("ic.panda");
    TestWorkspaceManagerTxHelpers::saveTxNodes(path, {"a", "a"});
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray blob = file.readAll();

    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    f.manager.openICInTab(QStringLiteral("blob"), 0, blob);

    QCOMPARE(f.tabWidget.count(), 2);
    QCOMPARE(f.manager.currentTab()->scene()->elements().size(), 2);
    QCOMPARE(f.host.statusMessages.size(), 1);
    const QString message = f.host.statusMessages.constLast().message;
    QVERIFY2(message.contains("\"a\""), qPrintable(message));
}

void TestWorkspaceManager::testSaveFileCancelledDialogIsNoOp()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString();

    f.manager.saveFile();

    QCOMPARE(dialogStub.stub.saveCallCount, 1);
    QVERIFY(f.manager.currentFile().fileName().isEmpty());
}

void TestWorkspaceManager::testSaveFileAppendsExtensionWhenDialogOmitsIt()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString pathNoExt = dir.filePath("myproject");

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = pathNoExt;

    f.manager.saveFile();

    QVERIFY(QFile::exists(pathNoExt + ".panda"));
}

void TestWorkspaceManager::testSaveFileWarnsWhenTargetOpenInAnotherTab()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab(); // tab A

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("shared.panda");
    f.manager.save(path); // tab A now owns `path`

    f.manager.createNewTab(); // tab B, brand new, becomes current

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = path;

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    f.manager.saveFile();

    QVERIFY2(dismisser.dismissCount() >= 1, "the file-conflict warning must have appeared");
    // The warn-and-abort happened before save() was ever reached for tab B.
    QVERIFY(f.manager.currentFile().fileName().isEmpty());
}

void TestWorkspaceManager::testSaveFileAsCancelledIsNoOp()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.saveResult.fileName = QString();

    f.manager.saveFileAs();

    QCOMPARE(dialogStub.stub.saveCallCount, 1);
    QVERIFY(f.manager.currentFile().fileName().isEmpty());
}

void TestWorkspaceManager::testConfirmSaveIsShownAsADialog()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    dirtyUndoStack(f.manager.currentTab());

    // Qt for WebAssembly draws a sheet in the corner of a gray screen.
    bool isSheet = true;
    bool isDefault = false;
    QMessageBox::StandardButton focused = QMessageBox::NoButton;
    TestUtils::AutoDismisser dismisser([&](QWidget *widget) {
        auto *box = qobject_cast<QMessageBox *>(widget);
        if (!box) {
            return false;
        }
        isSheet = box->windowType() == Qt::Sheet;
        focused = box->focusWidget() ? box->standardButton(qobject_cast<QAbstractButton *>(box->focusWidget())) : QMessageBox::NoButton;
        isDefault = box->defaultButton() == box->button(QMessageBox::Yes);
        box->button(QMessageBox::Cancel)->click();
        return true;
    });

    QVERIFY(!f.manager.closeTab(0));
    QCOMPARE(dismisser.dismissCount(), 1);
    QVERIFY(!isSheet);
    // Enter must not discard the circuit.
    QVERIFY(isDefault);
    QCOMPARE(focused, QMessageBox::Yes);
}

void TestWorkspaceManager::testReloadFileIsNoOpWithoutAnExistingFile()
{
    WorkspaceManagerFixture f; // no tab at all
    f.manager.reloadFile();
    QCOMPARE(f.tabWidget.count(), 0);
}

void TestWorkspaceManager::testReloadOfACleanFileReplacesItsTab()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("reload.panda");
    TestWorkspaceManagerTxHelpers::saveTxNodes(path, {"a", "b"});

    WorkspaceManagerFixture f;
    f.manager.loadPandaFile(path);
    f.manager.createNewTab();
    f.tabWidget.setCurrentIndex(0);
    TestWorkspaceManagerTxHelpers::saveTxNodes(path, {"a", "b", "c"});

    f.manager.reloadFile();
    QCOMPARE(f.tabWidget.count(), 2);
    QCOMPARE(f.manager.currentTab()->fileInfo(), QFileInfo(path));
    QCOMPARE(f.manager.currentTab()->scene()->elements().size(), 3);
}

void TestWorkspaceManager::testReloadOfAFileThatNoLongerReadsKeepsTheCircuit()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("reload.panda");
    TestWorkspaceManagerTxHelpers::saveTxNodes(path, {"a", "b"});

    WorkspaceManagerFixture f;
    f.manager.loadPandaFile(path);
    {
        QFile broken(path);
        QVERIFY(broken.open(QIODevice::WriteOnly | QIODevice::Truncate));
        broken.write("not a circuit");
    }

    TestUtils::ScopedInteractiveReports reporting;
    f.manager.reloadFile();
    QCOMPARE(TestUtils::visibleMessageBoxes().size(), 1);
    QCOMPARE(f.tabWidget.count(), 1);
    QCOMPARE(f.manager.currentTab()->scene()->elements().size(), 2);
}

void TestWorkspaceManager::testReloadThatIsCancelledKeepsTheTab()
{
    // Unsaved changes: the prompt's Cancel keeps the tab, changes included, and loads nothing
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("reload.panda");
    TestWorkspaceManagerTxHelpers::saveTxNodes(path, {"a", "b"});

    WorkspaceManagerFixture f;
    f.manager.loadPandaFile(path);
    dirtyUndoStack(f.manager.currentTab());
    const auto *tab = f.manager.currentTab();

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Cancel);
    f.manager.reloadFile();
    QCOMPARE(f.tabWidget.count(), 1);
    QCOMPARE(f.manager.currentTab(), tab);
    QCOMPARE(tab->scene()->elements().size(), 3);
}

void TestWorkspaceManager::testCloseFilesClosesEveryTab()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    f.manager.createNewTab();
    QCOMPARE(f.tabWidget.count(), 2);

    QVERIFY(f.manager.closeFiles());
    QCOMPARE(f.tabWidget.count(), 0);
}

void TestWorkspaceManager::testCloseFilesStopsWhenATabCancels()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();
    f.manager.createNewTab();

    // closeFiles() closes from last to first; dirty the current (last) tab so its
    // close attempt prompts for confirmation.
    dirtyUndoStack(f.manager.currentTab());

    auto dismisser = TestUtils::AutoDismisser::answerMessageBox(QMessageBox::Cancel);

    QVERIFY(!f.manager.closeFiles());
    QCOMPARE(f.tabWidget.count(), 2);
}

void TestWorkspaceManager::testLoadAutosaveFilesRemovesMissingFile()
{
    WorkspaceManagerFixture f;
    const QStringList prevAutosaves = Settings::autosaveFiles();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString missingPath = dir.filePath("gone.panda"); // never actually created

    Settings::setAutosaveFiles({missingPath});

    f.manager.loadAutosaveFiles();

    QVERIFY(!Settings::autosaveFiles().contains(missingPath));
    QCOMPARE(f.tabWidget.count(), 0);

    Settings::setAutosaveFiles(prevAutosaves);
}

void TestWorkspaceManager::testLoadAutosaveFilesRemovesCorruptedFile()
{
    WorkspaceManagerFixture f;
    const QStringList prevAutosaves = Settings::autosaveFiles();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString corruptPath = dir.filePath("corrupt.panda");
    QFile file(corruptPath);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("not a real panda file");
    file.close();

    Settings::setAutosaveFiles({corruptPath});

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    f.manager.loadAutosaveFiles();

    Application::interactiveMode = prevInteractive;

    QVERIFY(!Settings::autosaveFiles().contains(corruptPath));
    QCOMPARE(f.tabWidget.count(), 0);
    QVERIFY2(dismisser.dismissCount() >= 1, "the corrupted-autosave error dialog must have appeared");

    Settings::setAutosaveFiles(prevAutosaves);
}

void TestWorkspaceManager::testSetCurrentFileFallsBackToCurrentTabWhenNotCalledAsSlot()
{
    WorkspaceManagerFixture f;
    f.manager.createNewTab();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("renamed.panda");
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.close();

    // Calling setCurrentFile() as a plain function call (not via a real signal emission)
    // makes QObject::sender() return null, exercising the "fall back to m_currentTab"
    // branch instead of the normal signal-driven path.
    f.manager.setCurrentFile(QFileInfo(path));

    QCOMPARE(f.tabWidget.tabText(0), QStringLiteral("renamed.panda"));
}

void TestWorkspaceManager::testSetCurrentFileIsNoOpWithNoSenderAndNoCurrentTab()
{
    WorkspaceManagerFixture f; // no tab at all
    f.manager.setCurrentFile(QFileInfo());
    QCOMPARE(f.tabWidget.count(), 0);
}

void TestWorkspaceManager::testSetCurrentFileIsNoOpWhenSenderTabNotInTabWidget()
{
    WorkspaceManagerFixture f;
    WorkSpace orphan; // never added to f.tabWidget
    connect(&orphan, &WorkSpace::fileChanged, &f.manager, &WorkspaceManager::setCurrentFile);

    emit orphan.fileChanged(QFileInfo());

    QCOMPARE(f.tabWidget.count(), 0);
}
