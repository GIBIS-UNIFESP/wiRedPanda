// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestWorkspace.h"

#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileDevice>
#include <QLayout>
#include <QResizeEvent>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/Settings.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Exercise/ExerciseEngine.h"
#include "App/Exercise/ExerciseOverlay.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Workspace.h"
#include "App/UI/MinimapWidget.h"
#include "App/Versions.h"
#include "Tests/Common/TestUtils.h"

namespace {
// Builds a hand-crafted load stream at QVersionNumber(4, 4) -- older than FormatRev::current
// and predating both hasUnifiedMetadata (V_4_6) and hasMetadata (V_4_5), so the payload is
// just a bare dolphinFileName + sceneRect with zero elements following. Also predates
// hasCompressedPayload (Rev100), so no qCompress() wrapping is needed.
QByteArray buildOldFormatLoadStream()
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << Serialization::MAGIC_HEADER_CIRCUIT;
    stream << quint32(2) << 4 << 4; // QVersionNumber(4, 4)
    stream << QString(); // dolphinFileName
    stream << QRectF();  // scene rect
    return data;
}

// Builds a hand-crafted load stream at QVersionNumber(999) -- newer than any real release, so
// past both hasUnifiedMetadata (V_4_6) and hasCompressedPayload (Rev100): the payload is a
// single compressed unit holding just the unified metadata map, zero elements following.
QByteArray buildNewerFormatLoadStream()
{
    QMap<QString, QVariant> metadata;
    metadata["dolphinFileName"] = QString();
    metadata["sceneRect"] = QRectF();

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << Serialization::MAGIC_HEADER_CIRCUIT;
    stream << quint32(1) << 999; // QVersionNumber(999)
    Serialization::writePayload(stream, payload);
    return data;
}
} // namespace

void TestWorkspaceUnit::testWorkspaceCreation()
{
    WorkSpace workspace;
    QVERIFY(workspace.scene() != nullptr);
}

void TestWorkspaceUnit::testTabManagement()
{
    WorkSpace workspace;
    QVERIFY(workspace.scene() != nullptr);
    QVERIFY(workspace.view() != nullptr);
}

void TestWorkspaceUnit::testModificationTracking()
{
    WorkSpace workspace;
    // An empty workspace should not be from a newer version
    QVERIFY(!workspace.isFromNewerVersion());
}

void TestWorkspaceUnit::testICEditing()
{
    WorkSpace workspace;
    QVERIFY(!workspace.isInlineIC());
    QVERIFY(workspace.parentWorkspace() == nullptr);
}

void TestWorkspaceUnit::testFullScreenHandling()
{
    WorkSpace workspace;
    QVERIFY(workspace.scene() != nullptr);
    QVERIFY(workspace.view() != nullptr);
    QVERIFY(workspace.simulation() != nullptr);
}

/// Gaps between the minimap and the sides of the canvas
static QMargins minimapGaps(const WorkSpace &workspace)
{
    QCoreApplication::processEvents();
    const QRect canvas = workspace.findChild<GraphicsView *>()->geometry();
    const QRect minimap = workspace.findChild<MinimapWidget *>()->geometry();
    return {minimap.left() - canvas.left(), minimap.top() - canvas.top(), canvas.right() - minimap.right(), canvas.bottom() - minimap.bottom()};
}

void TestWorkspaceUnit::testMinimapStaysAtItsCorner_data()
{
    QTest::addColumn<QPoint>("handle");
    QTest::addColumn<QPoint>("drag");
    QTest::addColumn<QPoint>("gaps"); // The smallest horizontal and vertical gap

    // From the bottom right corner, in a canvas of about 600x500
    const QPoint strip(100, 12);
    const QPoint topLeft(1, 1);
    QTest::newRow("untouched") << strip << QPoint() << QPoint(16, 16);
    QTest::newRow("clicked") << topLeft << QPoint() << QPoint(16, 16);
    QTest::newRow("resized") << topLeft << QPoint(-60, -40) << QPoint(16, 16);
    QTest::newRow("bottom left") << strip << QPoint(-900, 0) << QPoint(16, 16);
    QTest::newRow("top right") << strip << QPoint(0, -900) << QPoint(16, 16);
    QTest::newRow("top left") << strip << QPoint(-900, -900) << QPoint(16, 16);
    QTest::newRow("near the bottom right") << strip << QPoint(-30, -50) << QPoint(46, 66);
}

void TestWorkspaceUnit::testMinimapStaysAtItsCorner()
{
    QFETCH(const QPoint, handle);
    QFETCH(const QPoint, drag);
    QFETCH(const QPoint, gaps);
    Settings::setMinimapPlacement({});
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    WorkSpace workspace;
    workspace.resize(620, 520);
    workspace.show();
    QCoreApplication::processEvents();
    TestUtils::dragWidget(workspace.m_minimap, handle, drag);
    const QSize size = workspace.m_minimap->size();
    const QMargins before = minimapGaps(workspace);
    QCOMPARE(QPoint(qMin(before.left(), before.right()), qMin(before.top(), before.bottom())), gaps);

    for (const QSize &tab : {QSize(1500, 1000), QSize(620, 520), QSize(900, 520)}) {
        workspace.resize(tab);
        const QMargins now = minimapGaps(workspace);
        QCOMPARE(workspace.m_minimap->size(), size);
        QCOMPARE(before.left() < before.right() ? now.left() : now.right(), gaps.x());
        QCOMPARE(before.top() < before.bottom() ? now.top() : now.bottom(), gaps.y());
    }
}

void TestWorkspaceUnit::testMinimapIsAtItsCornerInTheNextTab()
{
    Settings::setMinimapPlacement({});
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    WorkSpace first;
    first.resize(620, 520);
    first.show();
    QCoreApplication::processEvents();
    TestUtils::dragWidget(first.m_minimap, {1, 1}, {-60, -40});
    TestUtils::dragWidget(first.m_minimap, {100, 12}, {0, -900});
    const QSize size = first.m_minimap->size();
    QCOMPARE(size, QSize(280, 200));

    // The window can have another size at the next start
    WorkSpace next;
    next.resize(1500, 1000);
    next.show();
    const QMargins gaps = minimapGaps(next);
    QCOMPARE(gaps.right(), 16);
    QCOMPARE(gaps.top(), 16);
    QCOMPARE(next.m_minimap->size(), size);
}

void TestWorkspaceUnit::testMinimapFitsInASmallerCanvas()
{
    // From a much larger window
    const MinimapPlacement placement{Qt::BottomLeftCorner, QPoint(200, 100), QSize(900, 700)};
    Settings::setMinimapPlacement(placement);
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    WorkSpace workspace;
    workspace.resize(300, 240);
    workspace.show();
    QCOMPARE(minimapGaps(workspace), QMargins(16, 16, 16, 16));

    // The user didn't choose that place: it is still the same in a large window
    workspace.resize(1500, 1000);
    const QMargins gaps = minimapGaps(workspace);
    QCOMPARE(workspace.m_minimap->size(), placement.size);
    QCOMPARE(QPoint(gaps.left(), gaps.bottom()), QPoint(216, 116));
    QCOMPARE(Settings::minimapPlacement(), placement);
}

void TestWorkspaceUnit::testMinimapTakesTheOldGeometry()
{
    // Version 5.2.2 saved it from the top left. This one was at the left, in a tab of 1500x1000.
    const QRect old(40, 700, 300, 200);
    TestUtils::saveOldMinimapGeometry(old);
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    // A window that opens maximized gives its widgets a smaller size before the user sees them
    WorkSpace workspace;
    workspace.resize(400, 300);
    workspace.show();
    QVERIFY(Settings::oldMinimapGeometry().isValid());
    workspace.resize(1500, 1000);
    QVERIFY(QTest::qWaitForWindowExposed(&workspace));
    QVERIFY(TestUtils::waitFor([] { return !Settings::oldMinimapGeometry().isValid(); })); // It's converted when the user sees it
    QCOMPARE(workspace.m_minimap->geometry(), old);
    QCOMPARE(Settings::minimapPlacement().corner, Qt::BottomLeftCorner);

    const QMargins before = minimapGaps(workspace);
    workspace.resize(900, 700);
    const QMargins after = minimapGaps(workspace);
    QCOMPARE(QPoint(after.left(), after.bottom()), QPoint(before.left(), before.bottom()));
}

void TestWorkspaceUnit::testMinimapIsSmallerOnANarrowCanvas()
{
    Settings::setMinimapPlacement({});
    const auto restore = qScopeGuard([] { Settings::setMinimapPlacement({}); });

    WorkSpace workspace;
    workspace.resize(326, 500); // The narrowest canvas in the main window
    workspace.show();
    QCoreApplication::processEvents();
    QCOMPARE(workspace.m_minimap->size(), workspace.m_minimap->minimumSize());

    // The user can move it there without choosing that size for a wide canvas too
    TestUtils::dragWidget(workspace.m_minimap, {80, 12}, {0, -60});

    workspace.resize(700, 500);
    QCoreApplication::processEvents();
    QCOMPARE(workspace.m_minimap->size(), workspace.m_minimap->sizeHint());
}

void TestWorkspaceUnit::testResizeRepositionsVisibleExerciseOverlay()
{
    WorkSpace workspace;
    workspace.resize(500, 400);
    workspace.show();
    QVERIFY(QTest::qWaitForWindowExposed(&workspace));

    ExerciseEngine engine;
    auto *overlay = new ExerciseOverlay(&engine, &workspace);
    overlay->show();
    QVERIFY(overlay->isVisible());
    workspace.setExerciseOverlay(overlay);

    const QSize oldSize = workspace.size();
    workspace.resize(700, 550);
    QResizeEvent event(workspace.size(), oldSize);
    workspace.resizeEvent(&event);

    const int expectedX = (workspace.width() - overlay->width()) / 2;
    const int expectedY = workspace.height() - overlay->height() - 12;
    QCOMPARE(overlay->pos(), QPoint(expectedX, expectedY));
}

void TestWorkspaceUnit::testSaveWarnsAndNoOpsForNewerVersionFile()
{
    WorkSpace workspace;
    workspace.m_loadedVersion = QVersionNumber(999);

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("out.panda");
    const auto outcome = workspace.save(path);

    Application::interactiveMode = prevInteractive;

    QCOMPARE(static_cast<int>(outcome), static_cast<int>(WorkSpace::SaveOutcome::Refused));
    QCOMPARE(dismisser.dismissCount(), 1);
    QVERIFY2(!QFile::exists(path), "A newer-version file must not actually be written to disk");
}

void TestWorkspaceUnit::testSaveCopiesAssociatedDolphinFile()
{
    QTemporaryDir oldDir;
    QTemporaryDir newDir;
    QVERIFY(oldDir.isValid() && newDir.isValid());

    QFile dolphinFile(oldDir.filePath("waveform.dolphin"));
    QVERIFY(dolphinFile.open(QIODevice::WriteOnly));
    dolphinFile.write("dummy");
    dolphinFile.close();

    WorkSpace workspace;
    workspace.scene()->setContextDir(oldDir.path());
    workspace.setDolphinFileName("waveform.dolphin");

    const auto outcome = workspace.save(newDir.filePath("out.panda"));
    QCOMPARE(static_cast<int>(outcome), static_cast<int>(WorkSpace::SaveOutcome::Saved));
    QVERIFY2(QFile::exists(newDir.filePath("waveform.dolphin")),
             "The associated dolphin waveform file must be copied alongside the .panda file");
}

void TestWorkspaceUnit::testSaveRemovesStaleAutosaveFile()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString autosavePath = dir.filePath("stale_autosave.panda");
    QFile autosaveFile(autosavePath);
    QVERIFY(autosaveFile.open(QIODevice::WriteOnly));
    autosaveFile.write("dummy");
    autosaveFile.close();

    WorkSpace workspace;
    workspace.m_autosaveFileName = autosavePath;
    Settings::setAutosaveFiles(QStringList{autosavePath});

    const auto outcome = workspace.save(dir.filePath("out.panda"));
    QCOMPARE(static_cast<int>(outcome), static_cast<int>(WorkSpace::SaveOutcome::Saved));
    QVERIFY2(!QFile::exists(autosavePath), "A successful save must remove the now-redundant autosave file");
    QVERIFY(!Settings::autosaveFiles().contains(autosavePath));
    QVERIFY(workspace.m_autosaveFileName.isEmpty());
}

void TestWorkspaceUnit::testSaveReturnsReadOnlyTargetWhenCommitFailsInteractive()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    // isReadOnlyFailure() treats QFileDevice::WriteError (what a deferred QSaveFile
    // write failure surfaces as at commit()) the same as an open()-time permission
    // failure, so in interactive mode this must return ReadOnlyTarget, not throw.
    WorkSpace workspace;
    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("out.panda");

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;

    WorkSpace::SaveOutcome outcome;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        outcome = workspace.save(path);
    }
    Application::interactiveMode = prevInteractive;

    QCOMPARE(static_cast<int>(outcome), static_cast<int>(WorkSpace::SaveOutcome::ReadOnlyTarget));
    QVERIFY2(!QFile::exists(path), "A failed commit() must not leave a partial file behind");
#endif
}

void TestWorkspaceUnit::testSaveThrowsWhenCommitFailsNonInteractive()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    // Application::interactiveMode stays false (the test-suite default), so save()'s
    // commit()-failure guard takes the throw branch instead of ReadOnlyTarget.
    WorkSpace workspace;
    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("out.panda");

    bool threw = false;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        try {
            workspace.save(path);
        } catch (const std::exception &) {
            threw = true;
        }
    }
    QVERIFY2(threw, "save() must throw when commit() fails outside interactive mode");
    QVERIFY2(!QFile::exists(path), "A failed commit() must not leave a partial file behind");
#endif
}

void TestWorkspaceUnit::testLoadThrowsWhenFileCannotBeOpened()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot simulate an unreadable file on Windows (uses ACLs, not Unix permission bits)");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("unreadable.panda");
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("dummy");
    file.close();
    QVERIFY(QFile::setPermissions(path, QFileDevice::Permissions()));

    WorkSpace workspace;
    bool threw = false;
    try {
        workspace.load(path);
    } catch (const std::exception &) {
        threw = true;
    }
    QVERIFY2(threw, "load() must throw when an existing file cannot be opened for reading");

    QFile::setPermissions(path, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
}

void TestWorkspaceUnit::testLoadMigratesNonPandaSuffixedFileName()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("old_circuit"); // deliberately no .panda suffix

    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(buildOldFormatLoadStream());
    file.close();

    const bool prevMigration = Application::migrationEnabled;
    Application::migrationEnabled = true;

    WorkSpace workspace;
    workspace.load(path);

    Application::migrationEnabled = prevMigration;

    QVERIFY2(QFile::exists(path + ".panda"),
             "Migrating a non-.panda-suffixed file must append the suffix before re-saving");
}

void TestWorkspaceUnit::testLoadWarnsWhenMigrationTargetIsReadOnly()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString path = dir.filePath("old_circuit.panda");
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(buildOldFormatLoadStream());
    file.close();

    // Pre-create the versioned backup file load() would otherwise try to write during
    // migration, so createVersionedBackup()'s own QFile::exists() check short-circuits it as
    // a no-op -- otherwise it would throw when the directory below is locked, before ever
    // reaching the read-only re-save this test targets.
    QVERIFY(QFile::copy(path, dir.filePath("old_circuit.v4.4.panda")));

    // Lock the directory only after the fixtures are written -- mirrors the established
    // locked-dir technique used elsewhere in this suite (e.g. TestDolphinFile).
    QVERIFY(QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    const bool prevMigration = Application::migrationEnabled;
    const bool prevInteractive = Application::interactiveMode;
    Application::migrationEnabled = true;
    Application::interactiveMode = true;
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    WorkSpace workspace;
    workspace.load(path);

    Application::migrationEnabled = prevMigration;
    Application::interactiveMode = prevInteractive;

    // One dialog for the older-format upgrade notice; the migration re-save then silently
    // finds the target read-only (logged via qCWarning, not a second dialog).
    QCOMPARE(dismisser.dismissCount(), 1);

    QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
#endif
}

void TestWorkspaceUnit::testLoadWarnsForNewerVersionFile()
{
    QByteArray data = buildNewerFormatLoadStream();
    QDataStream stream(&data, QIODevice::ReadOnly);
    QVersionNumber version = Serialization::readPandaHeader(stream);

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo("dummy.panda");

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    workspace.load(stream, version, QString());

    Application::interactiveMode = prevInteractive;
    QCOMPARE(dismisser.dismissCount(), 1);
}

void TestWorkspaceUnit::testLoadInfoForOlderVersionFile()
{
    QByteArray data = buildOldFormatLoadStream();
    QDataStream stream(&data, QIODevice::ReadOnly);
    QVersionNumber version = Serialization::readPandaHeader(stream);

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo("dummy.panda");

    const bool prevInteractive = Application::interactiveMode;
    Application::interactiveMode = true;
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();

    workspace.load(stream, version, QString());

    Application::interactiveMode = prevInteractive;
    QCOMPARE(dismisser.dismissCount(), 1);
}

void TestWorkspaceUnit::testAutosaveSkipsInlineICTabs()
{
    WorkSpace workspace;
    workspace.m_isInlineIC = true;
    workspace.m_autosaveFileName.clear();
    workspace.autosave();
    QVERIFY(workspace.m_autosaveFileName.isEmpty());
}

void TestWorkspaceUnit::testAutosaveSkipsNewerVersionFile()
{
    WorkSpace workspace;
    workspace.m_loadedVersion = QVersionNumber(999);
    workspace.m_autosaveFileName.clear();
    workspace.autosave();
    QVERIFY(workspace.m_autosaveFileName.isEmpty());
}

void TestWorkspaceUnit::testAutosaveRemovesFileWhenUndoStackIsClean()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString autosavePath = dir.filePath("stale.panda");
    QFile file(autosavePath);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("dummy");
    file.close();

    WorkSpace workspace;
    workspace.m_autosaveFileName = autosavePath;
    Settings::setAutosaveFiles(QStringList{autosavePath});
    QVERIFY(workspace.scene()->undoStack()->isClean());

    QSignalSpy spy(&workspace, &WorkSpace::fileChanged);
    workspace.autosave();

    QVERIFY2(!QFile::exists(autosavePath), "autosave() on a clean undo stack must remove the stale autosave file");
    QVERIFY(!Settings::autosaveFiles().contains(autosavePath));
    QVERIFY(workspace.m_autosaveFileName.isEmpty());
    QCOMPARE(spy.count(), 1);
}

void TestWorkspaceUnit::testAutosaveFallsBackToAppDataWhenProjectDirIsReadOnly()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QVERIFY(QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo(dir.filePath("project.panda"));
    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));
    QVERIFY(!workspace.scene()->undoStack()->isClean());

    workspace.autosave();

    QVERIFY2(!workspace.m_autosaveFileName.isEmpty(), "autosave() must still produce a file even when the project dir is read-only");
    QVERIFY2(!workspace.m_autosaveFileName.startsWith(dir.path()),
             "must fall back to the AppData autosaves dir, not the read-only project dir");
    QVERIFY(QFile::exists(workspace.m_autosaveFileName));

    QFile::setPermissions(dir.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
    QFile::remove(workspace.m_autosaveFileName);
#endif
}

void TestWorkspaceUnit::testAutosaveFallsBackToAppDataForBundledExamplesDir()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QVERIFY(QDir(dir.path()).mkpath(QStringLiteral("Examples")));
    const QString examplesDir = QDir(dir.path()).absoluteFilePath(QStringLiteral("Examples"));

    // Deliberately left WRITABLE: this is the dev-checkout shape, where the read-only
    // check passes, so writability is not what keeps the autosave out.
    QVERIFY(QFileInfo(examplesDir).isWritable());

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo(examplesDir + QStringLiteral("/counter.panda"));
    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));
    QVERIFY(!workspace.scene()->undoStack()->isClean());

    // Make that directory the bare-category CWD candidate, which is how a dev checkout's
    // Examples/ is actually reached.
    const QString previousCwd = QDir::currentPath();
    QVERIFY(QDir::setCurrent(dir.path()));
    workspace.autosave();
    QVERIFY(QDir::setCurrent(previousCwd));

    QVERIFY2(!workspace.m_autosaveFileName.isEmpty(),
             "autosave() must still protect the work -- the file is relocated, not skipped");
    QVERIFY2(!workspace.m_autosaveFileName.startsWith(examplesDir),
             "must not write an autosave into the bundled Examples directory");
    QVERIFY(QFile::exists(workspace.m_autosaveFileName));
    QVERIFY2(QDir(examplesDir).entryList(QDir::Files | QDir::Hidden).isEmpty(),
             "the bundled Examples directory must be left completely untouched");

    QFile::remove(workspace.m_autosaveFileName);
}

void TestWorkspaceUnit::testAutosaveRemovesPreviousFileWhenProjectDirChanges()
{
    QTemporaryDir oldDir;
    QTemporaryDir newDir;
    QVERIFY(oldDir.isValid() && newDir.isValid());

    const QString oldAutosavePath = oldDir.filePath(".old_autosave.panda");
    QFile oldFile(oldAutosavePath);
    QVERIFY(oldFile.open(QIODevice::WriteOnly));
    oldFile.write("dummy");
    oldFile.close();

    WorkSpace workspace;
    workspace.m_autosaveFileName = oldAutosavePath;
    workspace.m_fileInfo = QFileInfo(newDir.filePath("project.panda"));

    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    workspace.autosave();

    QVERIFY2(!QFile::exists(oldAutosavePath),
             "Changing project directories must remove the stale autosave file in the old location");
    QVERIFY2(!workspace.m_autosaveFileName.isEmpty() && workspace.m_autosaveFileName != oldAutosavePath,
             "A new autosave file must be created in the new project directory");

    QFile::remove(workspace.m_autosaveFileName);
}

void TestWorkspaceUnit::testAutosaveThrowsWhenFileCannotBeOpened()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString autosavePath = dir.filePath("preset_autosave.panda");
    // A directory, not a file -- QSaveFile::open(WriteOnly) can't open it for writing.
    QVERIFY(QDir(dir.path()).mkdir("preset_autosave.panda"));

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo(dir.filePath("project.panda"));
    workspace.m_autosaveFileName = autosavePath;

    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    bool threw = false;
    try {
        workspace.autosave();
    } catch (const std::exception &) {
        threw = true;
    }
    QVERIFY2(threw, "autosave() must throw when the autosave file cannot be opened");
}

void TestWorkspaceUnit::testAutosaveThrowsWhenCommitFails()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    WorkSpace workspace;
    auto *gate = new And();
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    bool threw = false;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        try {
            workspace.autosave();
        } catch (const std::exception &) {
            threw = true;
        }
    }
    QVERIFY2(threw, "autosave() must throw when commit() fails");
#endif
}

void TestWorkspaceUnit::testPracticeChangesAreNotUnsavedWork()
{
    Settings::setAutosaveFiles({});
    WorkSpace workspace;
    Scene *scene = workspace.scene();

    workspace.setPractice(true);
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    workspace.flushPendingAutosave();
    QVERIFY(!scene->undoStack()->isClean());
    QVERIFY(!workspace.isModified());
    QVERIFY(Settings::autosaveFiles().isEmpty());

    // What was done until now doesn't count later either, but new changes do
    workspace.setPractice(false);
    QVERIFY(!workspace.isModified());
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    workspace.flushPendingAutosave();
    QVERIFY(workspace.isModified());
    QCOMPARE(Settings::autosaveFiles().size(), 1);
}

void TestWorkspaceUnit::testSavingEndsThePractice()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    Scene *scene = workspace.scene();

    workspace.setPractice(true);
    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QCOMPARE(workspace.save(dir.filePath("mine.panda")), WorkSpace::SaveOutcome::Saved);
    QVERIFY(!workspace.isPractice());

    scene->receiveCommand(new AddItemsCommand({new And()}, scene));
    QVERIFY(workspace.isModified());

    // The end of the tour must not accept changes made after the save
    workspace.setPractice(false);
    QVERIFY(workspace.isModified());
}
