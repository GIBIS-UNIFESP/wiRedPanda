// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestICRegistry.h"

#include <QCoreApplication>
#include <QDataStream>
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QRectF>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QUndoStack>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "Tests/Common/TestUtils.h"

namespace {
// Writes a minimal .panda file: header + a metadata map referencing \a nextDep (if non-empty)
// as a file-backed IC dependency. Mirrors TestSerialization.cpp's writePandaWithFileBackedIC —
// just enough for makeBlobSelfContained()/copyPandaFile() to traverse.
void writeChainedPandaFile(const QString &path, const QString &nextDep)
{
    QFile out(path);
    QVERIFY(out.open(QIODevice::WriteOnly));
    QDataStream stream(&out);
    Serialization::writePandaHeader(stream);

    QMap<QString, QVariant> metadata;
    metadata["dolphinFileName"] = QString();
    metadata["sceneRect"] = QRectF();
    if (!nextDep.isEmpty()) {
        metadata["fileBackedICs"] = QStringList{nextDep};
    }

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    Serialization::writePayload(stream, payload);
}

// Builds an in-memory current-version blob: header + a metadata map (dolphinFileName/sceneRect
// plus whatever \a extraMetadata adds) + \a elementBytes appended raw after the metadata (empty
// by default, meaning a zero-element circuit). Reusable for any test that only needs
// makeBlobSelfContained()/registerBlob() to parse the metadata -- those never touch element data.
QByteArray buildBlobBytes(const QMap<QString, QVariant> &extraMetadata, const QByteArray &elementBytes = {})
{
    QMap<QString, QVariant> metadata;
    metadata["dolphinFileName"] = QString();
    metadata["sceneRect"] = QRectF();
    for (auto it = extraMetadata.constBegin(); it != extraMetadata.constEnd(); ++it) {
        metadata[it.key()] = it.value();
    }

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;
    payload += elementBytes;

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    Serialization::writePayload(stream, payload);
    return data;
}

// Builds a blob at QVersionNumber(4, 4) -- the last version before V_4_5 introduced metadata
// support -- so VersionInfo::hasMetadata() is false and makeBlobSelfContained() takes its
// early-return guard instead of parsing a (nonexistent) metadata map.
QByteArray buildOldFormatBlobPredatingMetadata()
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream << Serialization::MAGIC_HEADER_CIRCUIT;
    stream << quint32(2) << 4 << 4; // QVersionNumber(4, 4)
    stream << QString(); // dolphin filename (hasDolphinFilename is true at 4.4)
    stream << QRectF();  // scene rect (hasSceneRect is true at 4.4)
    return data;
}

// Saves a single-element circuit to \a path via the real production save path, so it's a
// genuinely loadable IC file/blob (mirrors the established "build a minimal IC via
// WorkSpace::save()" technique used throughout this sweep).
void saveMinimalCircuit(const QString &path)
{
    WorkSpace ws;
    ws.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
    QFile out(path);
    QVERIFY(out.open(QIODevice::WriteOnly));
    QDataStream stream(&out);
    Serialization::writePandaHeader(stream);
    ws.save(stream);
}

// Saves a circuit of \a count input switches, each driving its own LED: an IC of \a count inputs and outputs.
void saveSwitchesToLeds(const QString &path, const int count)
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    for (int i = 0; i < count; ++i) {
        auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
        auto *led = ElementFactory::buildElement(ElementType::Led);
        builder.add(sw, led);
        builder.connect(sw, 0, led, 0);
    }
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
}

QByteArray fileBytes(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

void writeBytes(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QVERIFY(file.write(bytes) == bytes.size());
}

Serialization::Preamble preambleOf(const QString &path)
{
    QByteArray bytes = fileBytes(path);
    QDataStream stream(&bytes, QIODevice::ReadOnly);
    return Serialization::readPreamble(stream);
}

// Loads \a path as an IC with migration on, as the application does: a file of an older format is written again.
void migrateByLoading(const QString &path)
{
    Application::migrationEnabled = true;
    const auto guard = qScopeGuard([] { Application::migrationEnabled = false; });
    IC ic;
    ic.loadFile(path, QFileInfo(path).absolutePath());
}

// Saves a circuit of one IC on each of \a files, which are in the directory of \a path.
void saveICsOnFiles(const QString &path, const QStringList &files)
{
    const QString directory = QFileInfo(path).absolutePath();
    WorkSpace workspace;
    workspace.scene()->setContextDir(directory);
    for (const QString &file : files) {
        auto *ic = new IC;
        ic->loadFile(file, directory);
        workspace.scene()->addItem(ic);
    }
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
}

// Gives \a path a modification time two seconds after \a earlier. Qt's Windows watcher compares a file's owner, group,
// permissions and modification time, never its size, so a rewrite within one tick of the first write is no change there.
void setTimeAfter(const QString &path, const QDateTime &earlier)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadWrite));
    QVERIFY(file.setFileTime(earlier.addSecs(2), QFileDevice::FileModificationTime));
}

// Reports \a path to \a registry as the file watcher's fileChanged() does, on this thread: any reload has run when this
// returns, so a check reads the state the report left, with no wait.
void reportChanged(ICRegistry *registry, const QString &path)
{
    QVERIFY(QMetaObject::invokeMethod(registry, "onFileChanged", Qt::DirectConnection, Q_ARG(QString, path)));
}

// A scene with one IC of a file, "ic.panda", of two inputs and two outputs, in a directory of its own.
struct FileICScene {
    QTemporaryDir dir;
    QString path = dir.filePath("ic.panda");
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    ICRegistry *registry = scene->icRegistry();
    QUndoStack *undoStack = scene->undoStack();
    IC *ic = new IC;

    FileICScene()
    {
        saveSwitchesToLeds(path, 2);
        scene->setContextDir(dir.path());
        ic->loadFile(path, dir.path());
        scene->addItem(ic);
    }
};

// A saved project of two ICs: one embedded as "leaf", of one input, and one on the file leaf.panda, of two.
struct SameNameScene {
    QTemporaryDir dir;
    QString leaf = dir.filePath("leaf.panda");
    QString project = dir.filePath("project.panda");
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    IC *fileBacked = new IC;

    SameNameScene()
    {
        const QString other = dir.filePath("other.panda");
        saveSwitchesToLeds(other, 1);
        saveSwitchesToLeds(leaf, 2);
        scene->setContextDir(dir.path());
        scene->icRegistry()->createEmbeddedIC("leaf", fileBytes(other), dir.path());
        fileBacked->loadFile(leaf, dir.path());
        scene->addItem(fileBacked);
        workspace.save(project);
    }
};

// The input counts of \a scene's ICs, the embedded ones' and the file-backed ones' apart, each in ascending order.
QString inputsOfICs(const Scene *scene)
{
    QStringList embedded;
    QStringList onFiles;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::IC) {
            (elm->isEmbedded() ? embedded : onFiles).append(QString::number(elm->inputSize()));
        }
    }
    embedded.sort();
    onFiles.sort();
    return QString("embedded %1, on files %2").arg(embedded.join(' '), onFiles.join(' '));
}
} // namespace

void TestICRegistry::testICRegistration()
{
    WorkSpace workspace;
    ICRegistry registry(workspace.scene());
    QVERIFY(registry.blobMap().isEmpty());
}

void TestICRegistry::testICFileWatcher()
{
    // Registering a file for watching must not crash, and the registry's file cache — the copy
    // the watcher invalidates and re-reads on external change — must return the on-disk content.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("watched.panda");
    writeChainedPandaFile(path, QString());

    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();
    registry->watchFile(path);

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray onDisk = file.readAll();
    file.close();
    QCOMPARE(registry->cachedFileBytes(path), onDisk);

    // Now actually rewrite the file and confirm onFileChanged() (QFileSystemWatcher's
    // fileChanged signal, wired via Qt::QueuedConnection) invalidates the cache and
    // re-reads the new content -- no IC element references this file, so onFileChanged()
    // takes the "no targets" path and emits definitionChanged() synchronously after
    // invalidating, which QSignalSpy::wait() below robustly waits for.
    QSignalSpy definitionChangedSpy(registry, &ICRegistry::definitionChanged);
    const QDateTime firstWrite = QFileInfo(path).lastModified();
    writeChainedPandaFile(path, QStringLiteral("second_dep"));
    setTimeAfter(path, firstWrite);
    QVERIFY(definitionChangedSpy.wait());

    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray onDiskAfterChange = file.readAll();
    file.close();
    QVERIFY2(onDiskAfterChange != onDisk, "Rewritten fixture must actually differ from the original");
    QCOMPARE(registry->cachedFileBytes(path), onDiskAfterChange);
}

void TestICRegistry::testRecursiveICLoading()
{
    // A short, legitimate dependency chain (root -> dep1 -> dep2, well under the
    // nesting cap) must still resolve successfully, not be rejected.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    writeChainedPandaFile(dir.filePath("dep2.panda"), QString());
    writeChainedPandaFile(dir.filePath("dep1.panda"), "dep2.panda");
    writeChainedPandaFile(dir.filePath("root.panda"), "dep1.panda");

    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();

    QFile rootFile(dir.filePath("root.panda"));
    QVERIFY(rootFile.open(QIODevice::ReadOnly));
    const QByteArray rootBytes = rootFile.readAll();

    bool threw = false;
    try {
        registry->registerBlob("root", rootBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "A short, legitimate dependency chain must not be rejected");
    QVERIFY(registry->hasBlob("root"));
}

void TestICRegistry::testMakeBlobSelfContainedRejectsDeepDependencyChain()
{
    // A long but non-cyclic chain of distinct dependency files (each real, on disk,
    // never repeated) must be rejected once it exceeds the nesting depth cap, instead
    // of recursing until the call stack is exhausted.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    constexpr int chainLength = 20; // > ICRegistry::kMaxBlobNestingDepth (16)
    for (int i = 0; i < chainLength; ++i) {
        const QString nextDep = (i + 1 < chainLength) ? QString("dep%1.panda").arg(i + 1) : QString();
        writeChainedPandaFile(dir.filePath(QString("dep%1.panda").arg(i)), nextDep);
    }

    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();

    QFile firstFile(dir.filePath("dep0.panda"));
    QVERIFY(firstFile.open(QIODevice::ReadOnly));
    const QByteArray firstBytes = firstFile.readAll();

    bool threw = false;
    try {
        registry->registerBlob("dep0", firstBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(threw, "A dependency chain deeper than kMaxBlobNestingDepth must be rejected, not stack-overflow");
}

void TestICRegistry::testICValidation()
{
    WorkSpace workspace;
    ICRegistry registry(workspace.scene());
    QVERIFY(!registry.hasBlob("nonexistent"));
}

void TestICRegistry::testCachedFileBytesReturnsEmptyForMissingFile()
{
    WorkSpace workspace;
    ICRegistry registry(workspace.scene());

    // Do NOT insert an empty entry into the cache on failure -- a second lookup of the same
    // missing path must still report empty rather than a stale cached "empty" placeholder.
    QVERIFY(registry.cachedFileBytes("/nonexistent/path/does/not/exist.panda").isEmpty());
    QVERIFY(registry.cachedFileBytes("/nonexistent/path/does/not/exist.panda").isEmpty());
}

void TestICRegistry::testOnFileChangedRewatchesAndEmitsWhenNoTargets()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("unwatched.panda");
    writeChainedPandaFile(path, QString());

    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();

    // Never call watchFile() -- the path is exists-on-disk but not in the watcher's file list,
    // which is exactly the "some OS removed the watch after a change event" re-add condition.
    QSignalSpy definitionChangedSpy(registry, &ICRegistry::definitionChanged);
    reportChanged(registry, path);

    // No IC on the scene references this file, so onFileChanged() must emit immediately
    // without pushing an undo command.
    QCOMPARE(definitionChangedSpy.count(), 1);
    QCOMPARE(definitionChangedSpy.constFirst().at(0).toString(), path);
    QCOMPARE(workspace.scene()->undoStack()->count(), 0);
}

void TestICRegistry::testCreateEmbeddedICRegistersBlobAndAddsElement()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString leafPath = dir.filePath("leaf.panda");
    saveMinimalCircuit(leafPath);

    QFile leafFile(leafPath);
    QVERIFY(leafFile.open(QIODevice::ReadOnly));
    const QByteArray leafBytes = leafFile.readAll();

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    ICRegistry *registry = scene->icRegistry();

    IC *ic = registry->createEmbeddedIC("leaf_embedded", leafBytes, dir.path());

    QVERIFY(ic);
    QVERIFY(registry->hasBlob("leaf_embedded"));
    QCOMPARE(registry->blob("leaf_embedded"), leafBytes);
    QVERIFY(scene->elements().contains(ic));
    QVERIFY(scene->undoStack()->canUndo());

    // The whole operation (blob registration + element add) is one undo step.
    scene->undoStack()->undo();
    QVERIFY(!scene->elements().contains(ic));
    QVERIFY(!registry->hasBlob("leaf_embedded"));
}

void TestICRegistry::testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad_data()
{
    QTest::addColumn<QByteArray>("broken");

    // The first fails as the blob is made self-contained, the second as the IC loads its elements
    QTest::newRow("not a circuit") << QByteArrayLiteral("WPCF not a circuit");
    QTest::newRow("corrupt elements") << buildBlobBytes({}, QByteArray(64, '\x7f'));
}

void TestICRegistry::testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad()
{
    // The MCP server's instantiate_ic embeds whatever file it is given: bytes that do not load throw, and must leave
    // no blob registered, no step on the undo stack, and the stack able to take the next command as a step of its own.
    QFETCH(QByteArray, broken);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    ICRegistry *registry = scene->icRegistry();
    QUndoStack *undoStack = scene->undoStack();

    QVERIFY_THROWS_EXCEPTION(Pandaception, registry->createEmbeddedIC("broken", broken, dir.path()));

    QVERIFY(!registry->hasBlob("broken"));
    QVERIFY(scene->elements().isEmpty());
    QCOMPARE(undoStack->count(), 0);

    const QString leafPath = dir.filePath("leaf.panda");
    saveMinimalCircuit(leafPath);
    QFile leafFile(leafPath);
    QVERIFY(leafFile.open(QIODevice::ReadOnly));
    IC *ic = registry->createEmbeddedIC("leaf", leafFile.readAll(), dir.path());
    QVERIFY(ic);
    QCOMPARE(undoStack->count(), 1);
    QCOMPARE(undoStack->index(), 1);
    undoStack->undo();
    QVERIFY(!scene->elements().contains(ic));
    QVERIFY(!registry->hasBlob("leaf"));
}

void TestICRegistry::testCreateEmbeddedICResolvesDependenciesWhereItsInstanceDoes()
{
    // The MCP server's instantiate_ic takes a file from another directory than the scene's. A file-backed IC inside it
    // sits beside it, so the instance loads it from there; the registered blob must embed that dependency too, or a
    // reload from the registry would look for it in the scene's directory.
    QTemporaryDir sceneDir;
    QVERIFY(sceneDir.isValid());
    QTemporaryDir fileDir;
    QVERIFY(fileDir.isValid());
    saveMinimalCircuit(fileDir.filePath("leaf.panda"));
    const QByteArray parentBytes = buildBlobBytes({{"fileBackedICs", QStringList{"leaf.panda"}}});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->setContextDir(sceneDir.path());
    ICRegistry *registry = scene->icRegistry();

    QVERIFY(registry->createEmbeddedIC("parent", parentBytes, fileDir.path()));

    const QByteArray stored = registry->blob("parent");
    QDataStream storedStream(stored);
    const auto preamble = Serialization::readPreamble(storedStream);
    const auto embedded = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);
    QVERIFY2(embedded.contains("leaf"), "the registered blob must embed the dependency beside the instance's file");
}

void TestICRegistry::testEmbedICsByFileRollsBackOnLoadFailure()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("leaf.panda");
    saveMinimalCircuit(path);

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->setContextDir(dir.path());
    ICRegistry *registry = scene->icRegistry();

    auto *ic = new IC();
    ic->loadFile(path, dir.path());
    scene->addItem(ic);

    // Valid metadata (registerBlob()/makeBlobSelfContained() succeed) but the element section
    // is 2 stray bytes -- too short for deserialize()'s 4-byte element-type tag, so
    // ic->loadFromBlob() throws partway through the reload.
    const QByteArray corruptBytes = buildBlobBytes({}, QByteArray("\x01\x02"));

    bool threw = false;
    try {
        registry->embedICsByFile(path, corruptBytes, "myblob");
    } catch (...) {
        threw = true;
    }
    QVERIFY2(threw, "A corrupt element section must cause embedICsByFile() to throw");

    // The failed blob registration must be rolled back...
    QVERIFY(!registry->hasBlob("myblob"));
    // ...and the target IC must be left completely untouched: still file-backed, not
    // half-mutated into looking embedded (the bug this test also guards against).
    QCOMPARE(ic->file(), path);
    QVERIFY(ic->blobName().isEmpty());
}

void TestICRegistry::testAFailedEmbedKeepsTheBlobOfItsName()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("leaf.panda");
    saveMinimalCircuit(path);

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->setContextDir(dir.path());
    ICRegistry *registry = scene->icRegistry();
    const QByteArray held = fileBytes(path);
    registry->setBlob("held", held);

    auto *ic = new IC();
    ic->loadFile(path, dir.path());
    scene->addItem(ic);

    // The metadata reads, the elements do not, so the blob fails when the IC loads it
    QVERIFY_THROWS_EXCEPTION(std::exception, registry->embedICsByFile(path, buildBlobBytes({}, QByteArray("\x01\x02")), "held"));
    QCOMPARE(registry->blob("held"), held);
    QVERIFY(!ic->isEmbedded());
}

void TestICRegistry::testARollbackRebuildsAnEmbeddedICFromTheRegistry()
{
    // A rollback restores the element's record and, for its circuit, reads the registry's blob: one built from other
    // bytes since is rebuilt from it
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    saveSwitchesToLeds(dir.filePath("one.panda"), 1);
    saveSwitchesToLeds(dir.filePath("two.panda"), 2);
    const QByteArray one = fileBytes(dir.filePath("one.panda"));
    const QByteArray two = fileBytes(dir.filePath("two.panda"));

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *ic = scene->icRegistry()->createEmbeddedIC("leaf", one, dir.path());
    QVERIFY(ic);
    QCOMPARE(ic->inputSize(), 1);
    const QByteArray snapshot = ICRegistry::captureSnapshot({ic});

    ic->loadFromBlob(two, dir.path());
    QCOMPARE(ic->inputSize(), 2);

    ICRegistry::rollbackElements({ic}, snapshot, scene);
    QCOMPARE(ic->inputSize(), 1);
    QCOMPARE(ic->blobName(), QString("leaf"));
}

void TestICRegistry::testUndoKeepsAFileBackedICBesideABlobOfItsName()
{
    SameNameScene f;
    f.scene->receiveCommand(new DeleteItemsCommand({f.fileBacked}, f.scene));
    QCOMPARE(inputsOfICs(f.scene), QString("embedded 1, on files "));
    f.scene->undoStack()->undo();
    QCOMPARE(inputsOfICs(f.scene), QString("embedded 1, on files 2"));
}

void TestICRegistry::testReopeningKeepsAFileBackedICBesideABlobOfItsName()
{
    SameNameScene f;
    WorkSpace reopened;
    reopened.load(f.project);
    QCOMPARE(inputsOfICs(reopened.scene()), QString("embedded 1, on files 2"));

    // An IC on the project's file reads both too, from the file and, once in a scene, from the bytes kept of it
    const auto inputsOfInnerICs = [](const IC &ic) {
        QStringList inputs;
        for (auto *elm : ic.internalElements()) {
            if (elm->elementType() == ElementType::IC) {
                inputs.append(QString::number(elm->inputSize()));
            }
        }
        inputs.sort();
        return inputs.join(' ');
    };
    WorkSpace host;
    auto *ic = new IC;
    ic->loadFile(f.project, f.dir.path());
    QCOMPARE(inputsOfInnerICs(*ic), QString("1 2"));
    host.scene()->addItem(ic);
    ic->loadFile(f.project, f.dir.path());
    QCOMPARE(inputsOfInnerICs(*ic), QString("1 2"));
}

void TestICRegistry::testEmbeddingKeepsAFileBackedICBesideABlobOfItsName()
{
    // The project embedded in another: its blob holds both circuits, and no longer needs the file
    SameNameScene f;
    WorkSpace host;
    host.scene()->setContextDir(f.dir.path());
    QVERIFY(host.scene()->icRegistry()->createEmbeddedIC("project", fileBytes(f.project), f.dir.path()));
    QVERIFY(QFile::remove(f.leaf));

    WorkSpace tab;
    tab.loadFromBlob(host.scene()->icRegistry()->blob("project"), nullptr, 0, f.dir.path());
    QCOMPARE(inputsOfICs(tab.scene()), QString("embedded 1 2, on files "));
}

void TestICRegistry::testSavingATabKeepsAFileBackedICBesideABlobOfItsName()
{
    // A tab open on a circuit that embeds a "leaf", given two ICs on leaf.panda. Its save embeds their file once
    SameNameScene f;
    WorkSpace nested;
    nested.scene()->icRegistry()->createEmbeddedIC("leaf", fileBytes(f.dir.filePath("other.panda")), f.dir.path());
    const QString nestedFile = f.dir.filePath("nested.panda");
    QCOMPARE(nested.save(nestedFile), WorkSpace::SaveOutcome::Saved);
    auto *parentIC = f.scene->icRegistry()->createEmbeddedIC("nested", fileBytes(nestedFile), f.dir.path());

    WorkSpace tab;
    tab.loadFromBlob(f.scene->icRegistry()->blob("nested"), &f.workspace, parentIC->id(), f.dir.path());
    for (int i = 0; i < 2; ++i) {
        auto *added = new IC;
        added->loadFile(f.leaf, f.dir.path());
        tab.scene()->addItem(added);
    }
    QSignalSpy saved(&tab, &WorkSpace::icBlobSaved);
    QCOMPARE(tab.save(QString()), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(saved.size(), 1);
    QCOMPARE(tab.scene()->icRegistry()->blobMap().size(), 2);

    WorkSpace reopened;
    reopened.loadFromBlob(saved.first().at(1).toByteArray(), &f.workspace, parentIC->id(), f.dir.path());
    QCOMPARE(inputsOfICs(reopened.scene()), QString("embedded 1 2 2, on files "));
}

void TestICRegistry::testMigratingAFileKeepsItsFilesAndItsWaveform()
{
    // An older project with an IC on a file and a waveform, migrated as an IC loads it
    SameNameScene f;
    f.workspace.setDolphinFileName("wave.dolphin");
    QCOMPARE(f.workspace.save(f.project), WorkSpace::SaveOutcome::Saved);
    QByteArray bytes = fileBytes(f.project);
    const qsizetype revision = QByteArray("WPCF").size() + 7; // the magic, the count of segments, and one big-endian int
    QCOMPARE(int(bytes.at(revision)), FormatRev::current.majorVersion());
    bytes[revision] = static_cast<char>(Versions::Rev100.majorVersion());
    writeBytes(f.project, bytes);

    migrateByLoading(f.project);

    const auto preamble = preambleOf(f.project);
    QCOMPARE(preamble.version, FormatRev::current);
    QCOMPARE(Serialization::fileBackedICs(preamble.metadata), QStringList("leaf.panda"));
    QCOMPARE(preamble.metadata.value("dolphinFileName").toString(), QString("wave.dolphin"));

    WorkSpace reopened;
    reopened.load(f.project);
    QCOMPARE(inputsOfICs(reopened.scene()), QString("embedded 1, on files 2"));
    QCOMPARE(reopened.dolphinFileName(), QString("wave.dolphin"));
}

void TestICRegistry::testMigratingAFileWithoutMetadataKeepsItsWaveform()
{
    // Before the metadata map, the waveform's name and the scene rect came first
    QTemporaryDir dir;
    const QString path = dir.filePath("old.panda");
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream.writeRawData("WPCF", 4);
    stream << Versions::V_4_4 << QString("wave.dolphin") << QRectF();
    writeBytes(path, bytes);

    migrateByLoading(path);

    const auto preamble = preambleOf(path);
    QCOMPARE(preamble.version, FormatRev::current);
    QCOMPARE(preamble.metadata.value("dolphinFileName").toString(), QString("wave.dolphin"));
}

void TestICRegistry::testEmbeddingAFileEmbedsWhatEachOfItsFilesNeeds()
{
    // Two files that both use mid.panda, which uses leaf.panda: embedded, neither needs a file any more
    QTemporaryDir dir;
    const auto path = [&dir](const char *name) { return dir.filePath(name); };
    saveSwitchesToLeds(path("leaf.panda"), 1);
    saveICsOnFiles(path("mid.panda"), {path("leaf.panda")});
    saveICsOnFiles(path("first.panda"), {path("mid.panda")});
    saveICsOnFiles(path("second.panda"), {path("mid.panda")});
    saveICsOnFiles(path("top.panda"), {path("first.panda"), path("second.panda")});

    WorkSpace host;
    host.scene()->setContextDir(dir.path());
    QVERIFY(host.scene()->icRegistry()->createEmbeddedIC("top", fileBytes(path("top.panda")), dir.path()));
    const QString project = path("project.panda");
    QCOMPARE(host.save(project), WorkSpace::SaveOutcome::Saved);

    // The project alone, in another directory
    QTemporaryDir elsewhere;
    QVERIFY(QFile::copy(project, elsewhere.filePath("project.panda")));
    WorkSpace moved;
    moved.load(elsewhere.filePath("project.panda"));
    QCOMPARE(inputsOfICs(moved.scene()), QString("embedded 0, on files "));
}

void TestICRegistry::testEmbeddingAFileThatEmbedsAnICOfItsName()
{
    // leaf.panda, of three inputs, itself embeds a "leaf" of one
    QTemporaryDir dir;
    const QString inner = dir.filePath("inner.panda");
    const QString leaf = dir.filePath("leaf.panda");
    saveSwitchesToLeds(inner, 1);
    WorkSpace outer;
    outer.scene()->setContextDir(dir.path());
    QVERIFY(outer.scene()->icRegistry()->createEmbeddedIC("leaf", fileBytes(inner), dir.path()));
    for (int i = 0; i < 3; ++i) {
        outer.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
    }
    QCOMPARE(outer.save(leaf), WorkSpace::SaveOutcome::Saved);

    WorkSpace host;
    host.scene()->setContextDir(dir.path());
    const auto *ic = host.scene()->icRegistry()->createEmbeddedIC("leaf", fileBytes(leaf), dir.path());
    QVERIFY(ic);
    QCOMPARE(ic->inputSize(), 3);
}

void TestICRegistry::testEmbeddingEmbedsWhatAnEmbeddedICNeeds()
{
    // The parent embeds "nested", which still lists a file
    QTemporaryDir dir;
    writeChainedPandaFile(dir.filePath("dep.panda"), {});
    QMap<QString, QVariant> metadata;
    Serialization::serializeBlobRegistry({{"nested", buildBlobBytes({{"fileBackedICs", QStringList("dep.panda")}})}}, metadata);

    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();
    registry->registerBlob("parent", buildBlobBytes(metadata));

    const auto embeddedIn = [](QByteArray blob) {
        QDataStream stream(&blob, QIODevice::ReadOnly);
        const auto preamble = Serialization::readPreamble(stream);
        return Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);
    };
    const auto nested = embeddedIn(registry->blob("parent")).value("nested");
    QCOMPARE(embeddedIn(nested).keys(), QStringList("dep"));
}

void TestICRegistry::testEmbeddingFilesThatUseEachOtherEnds()
{
    QTemporaryDir dir;
    writeChainedPandaFile(dir.filePath("one.panda"), "two.panda");
    writeChainedPandaFile(dir.filePath("two.panda"), "one.panda");
    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();
    registry->registerBlob("one", fileBytes(dir.filePath("one.panda")));
    QVERIFY(registry->hasBlob("one"));
}

void TestICRegistry::testExtractToFileThrowsWhenFileCannotBeOpened()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();
    registry->setBlob("some_blob", QByteArray("fake bytes"));

    // A path inside a nonexistent subdirectory: QSaveFile::open() rejects it deterministically,
    // unlike commit()-only failures which need a second OS user or root (see the tracking doc's
    // DolphinFile::save() exclusion for the same class of failure mode).
    const QString badPath = dir.filePath("no/such/dir/out.panda");

    bool threw = false;
    try {
        registry->extractToFile("some_blob", badPath);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(threw, "extractToFile() must throw when the destination file cannot be opened");
}

void TestICRegistry::testExtractToFileThrowsWhenCommitFails()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();
    // Bigger than ScopedTinyFsizeLimit's cap, so the write is guaranteed to force
    // QSaveFile::commit() to fail rather than open() (already covered above).
    registry->setBlob("some_blob", QByteArray(64, 'x'));

    const QString path = dir.filePath("out.panda");

    bool threw = false;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        try {
            registry->extractToFile("some_blob", path);
        } catch (...) {
            threw = true;
        }
    }
    QVERIFY2(threw, "extractToFile() must throw when commit() fails");
    QVERIFY2(!QFile::exists(path), "A failed commit() must not leave a partial file behind");
#endif
}

void TestICRegistry::testMakeBlobSelfContainedSkipsBlobPredatingMetadata()
{
    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();

    const QByteArray oldBytes = buildOldFormatBlobPredatingMetadata();

    bool threw = false;
    try {
        registry->registerBlob("old", oldBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "A blob predating metadata support must be accepted, not rejected");
    QVERIFY(registry->hasBlob("old"));
    // Nothing to inline (the format has no metadata to hold dependencies), so the bytes must
    // pass through completely unchanged.
    QCOMPARE(registry->blob("old"), oldBytes);
}

void TestICRegistry::testMakeBlobSelfContainedRecursesIntoAlreadyEmbeddedBlob()
{
    // A nested blob that's already embedded in the parent's metadata (as opposed to a
    // file-backed dependency) must still be walked recursively to ensure it's self-contained.
    const QByteArray nestedBytes = buildBlobBytes({});

    QMap<QString, QByteArray> nestedRegistry;
    nestedRegistry["nested_leaf"] = nestedBytes;
    QByteArray regBytes;
    QDataStream regStream(&regBytes, QIODevice::WriteOnly);
    regStream.setVersion(QDataStream::Qt_5_12);
    regStream << nestedRegistry;

    const QByteArray parentBytes = buildBlobBytes({{"embeddedICs", regBytes}});

    WorkSpace workspace;
    ICRegistry *registry = workspace.scene()->icRegistry();

    bool threw = false;
    try {
        registry->registerBlob("parent", parentBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "An already-self-contained nested blob must not be rejected");
    QVERIFY(registry->hasBlob("parent"));
    // The nested blob was already self-contained, so nothing needed re-serializing.
    QCOMPARE(registry->blob("parent"), parentBytes);
}

void TestICRegistry::testMakeBlobSelfContainedSkipsDuplicateFileBackedDependency()
{
    // "dep" is already present as an embedded IC in the parent's own metadata; a fileBackedICs
    // entry for the SAME baseName must be skipped rather than re-resolved from disk.
    const QByteArray nestedBytes = buildBlobBytes({});
    QMap<QString, QByteArray> nestedRegistry;
    nestedRegistry["dep"] = nestedBytes;
    QByteArray regBytes;
    QDataStream regStream(&regBytes, QIODevice::WriteOnly);
    regStream.setVersion(QDataStream::Qt_5_12);
    regStream << nestedRegistry;

    // "dep.panda" deliberately does not exist on disk -- the duplicate check must short-circuit
    // before the file-existence check ever runs.
    const QByteArray parentBytes = buildBlobBytes({{"embeddedICs", regBytes},
                                                    {"fileBackedICs", QStringList{"dep.panda"}}});

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();

    bool threw = false;
    try {
        registry->registerBlob("parent", parentBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "A fileBackedICs entry duplicating an already-embedded dependency must be skipped, not fail");
    QVERIFY(registry->hasBlob("parent"));
}

void TestICRegistry::testMakeBlobSelfContainedWarnsWhenDependencyFileMissing()
{
    const QByteArray parentBytes = buildBlobBytes({{"fileBackedICs", QStringList{"missing.panda"}}});

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();

    bool threw = false;
    try {
        registry->registerBlob("parent", parentBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "A missing dependency file must be skipped with a warning, not fail the whole blob");
    QVERIFY(registry->hasBlob("parent"));
}

void TestICRegistry::testMakeBlobSelfContainedWarnsWhenDependencyFileUnreadable()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot simulate an unreadable file on Windows (uses ACLs, not Unix permission bits)");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString depPath = dir.filePath("unreadable.panda");
    writeChainedPandaFile(depPath, QString());
    QVERIFY(QFile::setPermissions(depPath, QFileDevice::Permissions()));

    const QByteArray parentBytes = buildBlobBytes({{"fileBackedICs", QStringList{"unreadable.panda"}}});

    WorkSpace workspace;
    workspace.scene()->setContextDir(dir.path());
    ICRegistry *registry = workspace.scene()->icRegistry();

    bool threw = false;
    try {
        registry->registerBlob("parent", parentBytes);
    } catch (...) {
        threw = true;
    }
    QVERIFY2(!threw, "An unreadable dependency file must be skipped with a warning, not fail the whole blob");
    QVERIFY(registry->hasBlob("parent"));

    // Restore permissions so QTemporaryDir can clean up.
    QFile::setPermissions(depPath, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
}

void TestICRegistry::testRenamingAnICLeavesAnotherThatEmbedsOneOfItsNameWorking()
{
    // "leaf" beside "mid", whose circuit embeds a "leaf" of its own
    QTemporaryDir dir;
    const QString leaf = dir.filePath("leaf.panda");
    const QString mid = dir.filePath("mid.panda");
    saveSwitchesToLeds(leaf, 1);
    saveICsOnFiles(mid, {leaf});
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->setContextDir(dir.path());
    scene->icRegistry()->createEmbeddedIC("leaf", fileBytes(leaf), dir.path());
    QVERIFY(scene->icRegistry()->createEmbeddedIC("mid", fileBytes(mid), dir.path()));

    scene->receiveCommand(new RenameBlobCommand("leaf", "renamed", scene));
    const QString project = dir.filePath("project.panda");
    QCOMPARE(workspace.save(project), WorkSpace::SaveOutcome::Saved);

    // The project holds all it needs: the files are not there to fall back on
    QVERIFY(QFile::remove(leaf));
    QVERIFY(QFile::remove(mid));
    WorkSpace reopened;
    reopened.load(project);
    QStringList names;
    for (auto *elm : reopened.scene()->elements()) {
        names.append(elm->blobName());
        QVERIFY(!static_cast<IC *>(elm)->internalElements().isEmpty());
    }
    names.sort();
    QCOMPARE(names, QStringList({"mid", "renamed"}));
}

void TestICRegistry::testEmbeddingAnOlderFileKeepsItsCircuit_data()
{
    QTest::addColumn<QString>("version");

    for (const char *version : {"v4.6.0", "v4.7.0", "v5.0.0", "v5.1.0", "v100.0"}) {
        QTest::newRow(version) << version;
    }
}

void TestICRegistry::testEmbeddingAnOlderFileKeepsItsCircuit()
{
    // sequential.panda lists files it uses: embedding it writes its blob again, its elements and wires as they were
    QFETCH(QString, version);
    const QString dir = TestUtils::backwardCompatibilityDir() + version;
    const QString path = dir + "/sequential.panda";
    QVERIFY(!Serialization::fileBackedICs(preambleOf(path).metadata).isEmpty());
    WorkSpace file;
    file.load(path);

    WorkSpace host;
    host.scene()->setContextDir(dir);
    auto *embedded = host.scene()->icRegistry()->createEmbeddedIC("sequential", fileBytes(path), dir);
    QVERIFY(embedded);
    WorkSpace tab;
    tab.loadFromBlob(host.scene()->icRegistry()->blob("sequential"), &host, embedded->id(), dir);
    QCOMPARE(tab.scene()->elements().size(), file.scene()->elements().size());
    QVERIFY(TestUtils::countConnections(file.scene()) > 0);
    QCOMPARE(TestUtils::countConnections(tab.scene()), TestUtils::countConnections(file.scene()));
}

void TestICRegistry::testReportOfUnchangedBytesChangesNothing_data()
{
    QTest::addColumn<QString>("change");

    QTest::newRow("rewritten with the same bytes") << "rewrite";
    QTest::newRow("touched") << "touch";
    QTest::newRow("a second report of one save") << "report";
}

void TestICRegistry::testReportOfUnchangedBytesChangesNothing()
{
    QFETCH(QString, change);

    FileICScene f;
    int steps = 0;
    if (change == "rewrite") {
        const QByteArray bytes = fileBytes(f.path);
        QVERIFY(QFile::remove(f.path));
        QFile file(f.path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(bytes), bytes.size());
    } else if (change == "touch") {
        setTimeAfter(f.path, QFileInfo(f.path).lastModified());
    } else {
        saveSwitchesToLeds(f.path, 1);
        reportChanged(f.registry, f.path);
        steps = 1;
    }
    QCOMPARE(f.undoStack->count(), steps);
    const auto *internal = f.ic->internalElements().constFirst();
    QSignalSpy definitionChangedSpy(f.registry, &ICRegistry::definitionChanged);

    reportChanged(f.registry, f.path);

    QCOMPARE(f.undoStack->count(), steps);
    QCOMPARE(f.ic->internalElements().constFirst(), internal); // the instance was not rebuilt
    QCOMPARE(definitionChangedSpy.count(), 0);

    // The watch is kept: a change after it reaches the instance
    saveSwitchesToLeds(f.path, 3);
    setTimeAfter(f.path, QFileInfo(f.path).lastModified().addSecs(2));
    QVERIFY(TestUtils::waitFor([&] { return f.ic->inputSize() == 3; }));
    QCOMPARE(f.undoStack->count(), steps + 1);
}

void TestICRegistry::testRenameOverAWatchedFileReloadsItsInstanceOnce()
{
    // An editor's save: the new bytes go to a temporary file, which is renamed over the original. The saved file
    // carries a later time than the original's, as a later save does: the watcher compares times.
    FileICScene f;
    const QString temporary = f.dir.filePath("saving.panda");
    saveSwitchesToLeds(temporary, 1);
    setTimeAfter(temporary, QFileInfo(f.path).lastModified());
    QVERIFY(QFile::remove(f.path));
    QVERIFY(QFile::rename(temporary, f.path));

    QVERIFY2(TestUtils::waitFor([&] { return f.ic->inputSize() == 1; }),
             "the rename over the file must reach the instance");
    reportChanged(f.registry, f.path); // however many times the watcher reports it
    QCOMPARE(f.undoStack->count(), 1);
}

void TestICRegistry::testAFileMadeAgainReachesItsInstance_data()
{
    QTest::addColumn<int>("inputs");
    QTest::addColumn<int>("steps");

    QTest::newRow("with another circuit") << 1 << 1;
    QTest::newRow("with the same circuit") << 2 << 0;
}

void TestICRegistry::testAFileMadeAgainReachesItsInstance()
{
    // The file is deleted, then made again: the instance keeps its circuit meanwhile, and the new file reaches it.
    QFETCH(int, inputs);
    QFETCH(int, steps);

    FileICScene f;
    const QString other = f.dir.filePath("other.panda");
    QVERIFY(QFile::copy(f.path, other));
    if (inputs != 2) {
        QVERIFY(QFile::remove(other));
        saveSwitchesToLeds(other, inputs);
    }

    QSignalSpy definitionChangedSpy(f.registry, &ICRegistry::definitionChanged);
    QVERIFY(QFile::remove(f.path));
    QVERIFY(definitionChangedSpy.wait());
    QCOMPARE(f.ic->inputSize(), 2);
    QCOMPARE(f.undoStack->count(), 0);

    QVERIFY(QFile::rename(other, f.path));
    if (steps == 0) {
        // Nothing to wait for: the directory is reported here, and the reload it queues runs
        QVERIFY(QMetaObject::invokeMethod(f.registry, "onDirectoryChanged", Qt::DirectConnection,
                                          Q_ARG(QString, QFileInfo(f.path).absolutePath())));
        QCoreApplication::processEvents();
    } else {
        QVERIFY2(TestUtils::waitFor([&] { return f.ic->inputSize() == inputs; }), "the new file must reach the instance");
    }
    QCOMPARE(f.ic->inputSize(), inputs);
    QCOMPARE(f.undoStack->count(), steps);

    // The watch is back: a later change reaches the instance too
    saveSwitchesToLeds(f.path, 3);
    setTimeAfter(f.path, QFileInfo(f.path).lastModified().addSecs(2));
    QVERIFY(TestUtils::waitFor([&] { return f.ic->inputSize() == 3; }));
    QCOMPARE(f.undoStack->count(), steps + 1);
}

void TestICRegistry::testExtractingOverAFileReloadsEveryInstanceOfIt()
{
    // The scene has an IC of a file of two inputs, whose bytes are cached. An embedded IC of one input is extracted
    // over that file: both instances show the bytes just written, in one step.
    FileICScene f;
    const QString onePath = f.dir.filePath("one.panda");
    saveSwitchesToLeds(onePath, 1);
    IC *embedded = f.registry->createEmbeddedIC("one", fileBytes(onePath), f.dir.path());
    QVERIFY(embedded);
    QCOMPARE(embedded->inputSize(), 1);
    const int steps = f.undoStack->count();

    QCOMPARE(f.registry->extractToFile("one", f.path), 1); // the file's own instance is not an extracted one

    QCOMPARE(embedded->inputSize(), 1);
    QVERIFY(!embedded->isEmbedded());
    QCOMPARE(f.ic->inputSize(), 1);
    reportChanged(f.registry, f.path);
    QCOMPARE(f.ic->inputSize(), 1);
    QCOMPARE(f.undoStack->count(), steps + 1);

    // The undo embeds the extracted IC again. The file keeps what was written, and so does its instance.
    f.undoStack->undo();
    QVERIFY(embedded->isEmbedded());
    QVERIFY(f.registry->hasBlob("one"));
    QCOMPARE(embedded->inputSize(), 1);
    QCOMPARE(f.ic->inputSize(), 1);
    QCOMPARE(QFileInfo(f.ic->file()), QFileInfo(f.path));
}

void TestICRegistry::testAChangeToAnExtractedFileReachesItsInstance()
{
    // After an extraction the instance is on the new file, so a change made to that file from outside the application
    // must reach it.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString twoPath = dir.filePath("two.panda");
    saveSwitchesToLeds(twoPath, 2);
    const QString onePath = dir.filePath("one.panda");
    saveSwitchesToLeds(onePath, 1);

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->setContextDir(dir.path());
    IC *ic = scene->icRegistry()->createEmbeddedIC("two", fileBytes(twoPath), dir.path());
    QVERIFY(ic);
    const QString path = dir.filePath("extracted.panda");
    QCOMPARE(scene->icRegistry()->extractToFile("two", path), 1);
    QCOMPARE(ic->inputSize(), 2);

    // Written in place, as an outside editor may
    const QDateTime extractedAt = QFileInfo(path).lastModified();
    const QByteArray oneBytes = fileBytes(onePath);
    QFile edited(path);
    QVERIFY(edited.open(QIODevice::WriteOnly | QIODevice::Truncate));
    QCOMPARE(edited.write(oneBytes), oneBytes.size());
    edited.close();
    setTimeAfter(path, extractedAt);
    QVERIFY2(TestUtils::waitFor([&] { return ic->inputSize() == 1; }),
             "a change to the extracted file must reach the instance");
}

void TestICRegistry::testUndoOfARegistrationGivesBackWhatTheNameHeld_data()
{
    QTest::addColumn<bool>("inUse");
    QTest::addColumn<QByteArray>("held");

    QTest::newRow("a free name") << false << QByteArray();
    QTest::newRow("a name in use") << true << buildBlobBytes({{"held", 1}});
    QTest::newRow("a name in use by an empty blob") << true << QByteArray();
}

void TestICRegistry::testUndoOfARegistrationGivesBackWhatTheNameHeld()
{
    QFETCH(bool, inUse);
    QFETCH(QByteArray, held);

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    ICRegistry *registry = scene->icRegistry();
    if (inUse) {
        registry->setBlob("name", held);
    }
    const QByteArray registered = buildBlobBytes({{"registered", 1}});

    scene->undoStack()->push(new RegisterBlobCommand("name", registered, scene));
    for (int pass = 0; pass < 2; ++pass) {
        QCOMPARE(registry->blob("name"), registered);
        scene->undoStack()->undo();
        QCOMPARE(registry->hasBlob("name"), inUse);
        QCOMPARE(registry->blob("name"), held);
        scene->undoStack()->redo();
    }
}
