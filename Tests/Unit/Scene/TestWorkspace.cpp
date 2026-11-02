// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestWorkspace.h"

#include <QApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileDevice>
#include <QLayout>
#include <QMessageBox>
#include <QResizeEvent>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/Settings.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/PinOrder.h"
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

void TestWorkspaceUnit::testMinimapDefaultPositionWithoutPersistedGeometry()
{
    Settings::setMinimapGeometry(QRect()); // ensure a clean slate regardless of test order

    WorkSpace workspace;
    workspace.resize(400, 300);
    workspace.layout()->activate();
    // resizeEvent() isn't reliably delivered to a never-shown top-level widget in a headless
    // test run (layout activation still sizes m_view correctly via the layout engine, just
    // not through the event path) -- call the geometry logic directly, same as the app's
    // own resizeEvent() does.
    workspace.applyMinimapGeometry();

    const QRect viewGeom = workspace.m_view.geometry();
    const int margin = 12;
    const int minimapW = workspace.m_minimap->width();
    const int minimapH = workspace.m_minimap->height();

    // No persisted geometry: falls back to the widget's own default size, bottom-right.
    QCOMPARE(workspace.m_minimap->pos(), QPoint(viewGeom.right() - minimapW - margin, viewGeom.bottom() - minimapH - margin));
}

void TestWorkspaceUnit::testMinimapRestoresPersistedGeometry()
{
    const QRect persisted(30, 40, 200, 150);
    Settings::setMinimapGeometry(persisted);

    WorkSpace workspace;
    workspace.resize(400, 300);
    workspace.layout()->activate();
    workspace.applyMinimapGeometry();

    QCOMPARE(workspace.m_minimap->geometry(), persisted);
}

void TestWorkspaceUnit::testMinimapReclampsOnSubsequentResize()
{
    Settings::setMinimapGeometry(QRect(30, 40, 200, 150));

    WorkSpace workspace;
    workspace.resize(400, 300);
    workspace.layout()->activate();
    workspace.applyMinimapGeometry();
    QCOMPARE(workspace.m_minimap->geometry(), QRect(30, 40, 200, 150));

    // Change the persisted value mid-session: a later resize must re-clamp the minimap's
    // own current geometry, not re-read (and jump to) this new Settings value -- Settings
    // is only ever written *from* a user-driven move/resize, never read again after the
    // first layout.
    Settings::setMinimapGeometry(QRect(0, 0, 50, 50));

    // Shrunk drastically -- comfortably above the minimap's own 160x120 minimum (so this
    // exercises re-clamping the position, not the Qt-enforced size floor), but well below
    // where (30,40,200,150) still fits.
    workspace.resize(200, 180);
    workspace.layout()->activate();
    workspace.applyMinimapGeometry();

    const QRect viewGeom = workspace.m_view.geometry();
    const int margin = 12;
    const QRect result = workspace.m_minimap->geometry();

    QVERIFY2(result != QRect(0, 0, 50, 50), "must not have jumped to the changed Settings value");
    QVERIFY2(result.x() >= margin && result.x() + result.width() <= viewGeom.width() - margin,
             "x must be re-clamped within the shrunk view");
    QVERIFY2(result.y() >= margin && result.y() + result.height() <= viewGeom.height() - margin,
             "y must be re-clamped within the shrunk view");
}

void TestWorkspaceUnit::testMinimapRestoreClampsOversizedGeometry()
{
    // Persisted from a much larger window/monitor than the one being restored into.
    Settings::setMinimapGeometry(QRect(10, 10, 900, 700));

    WorkSpace workspace;
    workspace.resize(300, 200);
    workspace.layout()->activate();
    workspace.applyMinimapGeometry();

    const QRect viewGeom = workspace.m_view.geometry();
    const int margin = 12;
    QVERIFY2(workspace.m_minimap->width() <= viewGeom.width() - 2 * margin,
             "restored size must be clamped to fit the current view, not just repositioned");
    QVERIFY2(workspace.m_minimap->height() <= viewGeom.height() - 2 * margin,
             "restored size must be clamped to fit the current view, not just repositioned");
    QVERIFY(workspace.m_minimap->x() >= margin);
    QVERIFY(workspace.m_minimap->y() >= margin);
}

void TestWorkspaceUnit::testMinimapIgnoresPreShowResizeThenRestoresOnShow()
{
    const QRect persisted(30, 40, 200, 150);
    Settings::setMinimapGeometry(persisted);

    WorkSpace workspace;
    // Resize while still hidden, exactly like MainWindow does via restoreGeometry() before
    // it's ever shown (which, for a window that was maximized at quit, applies the smaller
    // pre-maximize "normal" size first). Whatever resizeEvent(s) this produces must not
    // consume the one-time restore -- otherwise it locks in geometry clamped against a size
    // the window never actually settles at.
    workspace.resize(160, 120);
    QVERIFY(!workspace.m_minimapPositioned);

    // Resize to the real final size and show it. Since nothing resizes again after becoming
    // visible (unlike a maximize, which would trigger a further visible resizeEvent), the
    // showEvent() backstop timer is what performs the restore here.
    workspace.resize(400, 300);
    workspace.show();
    QTest::qWait(300);

    QVERIFY(workspace.m_minimapPositioned);
    QCOMPARE(workspace.m_minimap->geometry(), persisted);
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

void TestWorkspaceUnit::testOnMinimapGeometryChangeFinishedPersistsSettings()
{
    WorkSpace workspace;
    const QRect geometry(11, 22, 333, 222);
    workspace.onMinimapGeometryChangeFinished(geometry);
    QCOMPARE(Settings::minimapGeometry(), geometry);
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

    QCOMPARE(static_cast<int>(outcome), static_cast<int>(WorkSpace::SaveOutcome::Saved));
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
    auto *gate = ElementFactory::buildElement(ElementType::And);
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
    auto *gate = ElementFactory::buildElement(ElementType::And);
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

void TestWorkspaceUnit::testLoadOfAnEmptyCircuitKeepsTheSceneRect()
{
    // An empty circuit has no bounds; a null scene rect would hand it back to Qt, which grows it over every item
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("empty.panda");
    {
        WorkSpace empty;
        QCOMPARE(static_cast<int>(empty.save(path)), static_cast<int>(WorkSpace::SaveOutcome::Saved));
    }

    WorkSpace fromFile;
    const QRectF initial = fromFile.scene()->sceneRect();
    QVERIFY(!initial.isNull());
    fromFile.load(path);
    QCOMPARE(fromFile.scene()->sceneRect(), initial);

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    WorkSpace parent;
    WorkSpace fromBlob;
    QCOMPARE(fromBlob.scene()->sceneRect(), initial);
    fromBlob.loadFromBlob(file.readAll(), &parent, 1, QString());
    QCOMPARE(fromBlob.scene()->sceneRect(), initial);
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

void TestWorkspaceUnit::testAWriteThatRecordsNothingKeepsTheLoadedPinOrder()
{
    // A file gives the order B then A, though A stands above B. B moved away and written, as an autosave writes, must
    // not keep the moved order: B back where it stood keeps the file's order
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("written_order.panda");
    const QString again = dir.filePath("written_order_again.panda");
    WorkSpace workspace;
    auto *a = ElementFactory::buildElement(ElementType::InputButton);
    a->setLabel(QStringLiteral("A"));
    a->setPos(QPointF(0, 20));
    auto *b = ElementFactory::buildElement(ElementType::InputButton);
    b->setLabel(QStringLiteral("B"));
    b->setPos(QPointF(100, 20));
    workspace.scene()->addItem(a);
    workspace.scene()->addItem(b);
    const quint64 idA = PinOrder::liveKey(a->outputPort(0));
    const quint64 idB = PinOrder::liveKey(b->outputPort(0));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);

    // The file's order puts B first
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QDataStream readStream(&file);
    auto preamble = Serialization::readPreamble(readStream);
    file.close();
    preamble.metadata[QStringLiteral("inputOrder")] = QStringList{QString::number(idB), QString::number(idA)};
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << preamble.metadata;
    payload.append(preamble.remainingPayload);
    QFile out(path);
    QVERIFY(out.open(QIODevice::WriteOnly | QIODevice::Truncate));
    QDataStream outStream(&out);
    Serialization::writePandaHeader(outStream);
    Serialization::writePayload(outStream, payload);
    out.close();

    WorkSpace loaded;
    loaded.load(path);
    Element *loadedB = nullptr;
    for (auto *elm : loaded.scene()->elements()) {
        if (elm->label() == QStringLiteral("B")) {
            loadedB = elm;
        }
    }
    QVERIFY(loadedB);
    const QPointF home = loadedB->pos();
    loadedB->setPos(home + QPointF(0, 180));

    // The write of an autosave: it writes the order the circuit holds and keeps none of it
    QByteArray written;
    QDataStream writer(&written, QIODevice::WriteOnly);
    loaded.save(writer);

    loadedB->setPos(home);
    QCOMPARE(loaded.save(again), WorkSpace::SaveOutcome::Saved);

    QFile saved(again);
    QVERIFY(saved.open(QIODevice::ReadOnly));
    QDataStream savedStream(&saved);
    const auto preambleSaved = Serialization::readPreamble(savedStream);
    const QStringList entries = preambleSaved.metadata.value(QStringLiteral("inputOrder")).toStringList();
    QVector<quint64> ids;
    for (const QString &entry : entries) {
        ids.append(entry.toULongLong());
    }
    QCOMPARE(ids, (QVector<quint64>{idB, idA}));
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
    auto *gate = ElementFactory::buildElement(ElementType::And);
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
    auto *gate = ElementFactory::buildElement(ElementType::And);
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

    auto *gate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));

    workspace.autosave();

    QVERIFY2(!QFile::exists(oldAutosavePath),
             "Changing project directories must remove the stale autosave file in the old location");
    QVERIFY2(!workspace.m_autosaveFileName.isEmpty() && workspace.m_autosaveFileName != oldAutosavePath,
             "A new autosave file must be created in the new project directory");

    QFile::remove(workspace.m_autosaveFileName);
}

void TestWorkspaceUnit::testOrderMapHoldsOnlyThePinsPresent()
{
    // A pin deleted takes its entry in the pin order map with it, so after a save the map holds the pins that remain
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *first = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *second = ElementFactory::buildElement(ElementType::InputSwitch);
    first->setPos(0, 0);
    second->setPos(0, 100);
    builder.add(first, second);
    QCOMPARE(workspace.save(dir.filePath("pins.panda")), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(workspace.m_orderedAt.size(), qsizetype(2));

    workspace.scene()->removeItem(second);
    delete second;
    QCOMPARE(workspace.save(dir.filePath("pins_after.panda")), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(workspace.m_orderedAt.size(), qsizetype(1));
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

    auto *gate = ElementFactory::buildElement(ElementType::And);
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
    auto *gate = ElementFactory::buildElement(ElementType::And);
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

void TestWorkspaceUnit::testAFailedAutosaveKeepsThePreviousFileRecorded()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    // The previous autosave is still on disk after a write that fails, so it must stay in the recovery list too
    const auto previousList = Settings::autosaveFiles();
    const auto restoreList = qScopeGuard([previousList] { Settings::setAutosaveFiles(previousList); });

    WorkSpace workspace;
    auto *gate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, workspace.scene()));
    workspace.autosave();
    const QString autosavePath = workspace.m_autosaveFileName;
    QVERIFY(QFile::exists(autosavePath));
    QVERIFY(Settings::autosaveFiles().contains(autosavePath));

    auto *second = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{second}, workspace.scene()));
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        QVERIFY_THROWS_EXCEPTION(std::exception, workspace.autosave());
    }

    QVERIFY2(QFile::exists(autosavePath), "The previous autosave must still be on disk");
    QVERIFY2(Settings::autosaveFiles().contains(autosavePath),
             "A failed write must not drop the previous autosave from the recovery list");
#endif
}

void TestWorkspaceUnit::testAutosaveTimerReportsAFailureOnceAndTriesAgain()
{
    // The debounce timer's slot, which Qt calls: an autosave that cannot be written is reported the first time and
    // thrown nowhere, a second failure is not reported again, and a change once the cause is gone writes the file
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString autosavePath = dir.filePath("preset_autosave.panda");
    // A directory, not a file: QSaveFile cannot open it for writing
    QVERIFY(QDir(dir.path()).mkdir("preset_autosave.panda"));

    WorkSpace workspace;
    workspace.m_fileInfo = QFileInfo(dir.filePath("project.panda"));
    workspace.m_autosaveFileName = autosavePath;
    auto *scene = workspace.scene();

    const bool interactive = Application::interactiveMode;
    Application::interactiveMode = true;
    const auto reports = [] {
        QList<QMessageBox *> boxes;
        for (auto *widget : QApplication::topLevelWidgets()) {
            if (auto *box = qobject_cast<QMessageBox *>(widget); box && box->isVisible()) {
                boxes.append(box);
            }
        }
        return boxes;
    };
    const auto restore = qScopeGuard([&] {
        Application::interactiveMode = interactive;
        for (auto *box : reports()) {
            box->close();
        }
    });
    const auto changeAndAutosave = [&] {
        auto *gate = ElementFactory::buildElement(ElementType::And);
        scene->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{gate}, scene));
        QVERIFY(TestUtils::waitFor([&] { return workspace.m_autosaveDebounceTimer.isActive(); }));
        QVERIFY(TestUtils::waitFor([&] { return !workspace.m_autosaveDebounceTimer.isActive(); }));
    };

    changeAndAutosave();
    QCOMPARE(reports().size(), 1);
    changeAndAutosave();
    QCOMPARE(reports().size(), 1);

    QVERIFY(QDir(dir.path()).rmdir("preset_autosave.panda"));
    changeAndAutosave();
    QVERIFY(QFileInfo(autosavePath).isFile());
}
