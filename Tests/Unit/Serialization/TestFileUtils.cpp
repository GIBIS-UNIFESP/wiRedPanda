// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Serialization/TestFileUtils.h"

#include <QDir>
#include <QFile>
#include <QFileDevice>
#include <QSaveFile>
#include <QTemporaryDir>

#include "App/IO/FileUtils.h"
#include "Tests/Common/TestUtils.h"

void TestFileUtils::testCopyToDirEmptyPath()
{
    // An empty source path is a no-op: nothing is written into the destination directory.
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    FileUtils::copyToDir("", tempDir.path());
    QVERIFY(QDir(tempDir.path()).entryList(QDir::Files | QDir::NoDotAndDotDot).isEmpty());
}

void TestFileUtils::testCopyToDirValidFile()
{
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;

    QString sourceFile = sourceDir.path() + "/test.txt";
    QFile file(sourceFile);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("test content");
    file.close();

    FileUtils::copyToDir(sourceFile, destDir.path());
    QVERIFY(QFile::exists(destDir.path() + "/test.txt"));
}

void TestFileUtils::testCopyToDirFileAlreadyExists()
{
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;

    QString sourceFile = sourceDir.path() + "/source.txt";
    QString destFile = destDir.path() + "/source.txt";

    QFile source(sourceFile);
    QVERIFY(source.open(QIODevice::WriteOnly));
    source.write("source");
    source.close();

    QFile dest(destFile);
    QVERIFY(dest.open(QIODevice::WriteOnly));
    dest.write("dest");
    dest.close();

    // copyToDir skips when file already exists in dest
    FileUtils::copyToDir(sourceFile, destDir.path());
    QVERIFY(QFile::exists(destFile));
}

void TestFileUtils::testCopyToDirResourcePath()
{
    // A ":/"-prefixed resource path is a no-op: resources are already embedded, so nothing
    // is copied into the destination directory.
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    FileUtils::copyToDir(":/nonexistent", tempDir.path());
    QVERIFY(QDir(tempDir.path()).entryList(QDir::Files | QDir::NoDotAndDotDot).isEmpty());
}

void TestFileUtils::testCopyToDirThrowsOnFailure()
{
    // Pre-fix QFile::copy's bool return was discarded; a failed copy left the
    // .panda referencing missing external files with no signal to the user.
    QTemporaryDir sourceDir;
    QVERIFY(sourceDir.isValid());

    const QString sourceFile = sourceDir.path() + "/payload.txt";
    QFile f(sourceFile);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("data");
    f.close();

    // Destination directory does not exist — QFile::copy returns false.
    const QString badDest = sourceDir.path() + "/no/such/subdirectory";
    QVERIFY_THROWS_EXCEPTION(std::exception, FileUtils::copyToDir(sourceFile, badDest));
}

void TestFileUtils::testCopyToDirNonExistentSourceIsNoOp()
{
    // A real (non-resource, non-empty) path whose file doesn't actually exist on disk is a
    // no-op — nothing to copy, and nothing must be written into destDir.
    QTemporaryDir sourceDir;
    QTemporaryDir destDir;
    QVERIFY(sourceDir.isValid());
    QVERIFY(destDir.isValid());

    FileUtils::copyToDir(sourceDir.path() + "/does_not_exist.txt", destDir.path());

    QVERIFY(QDir(destDir.path()).entryList(QDir::Files | QDir::NoDotAndDotDot).isEmpty());
}

void TestFileUtils::testCopyToDirSourceAlreadyInDestDirIsNoOp()
{
    // A source file that already lives inside destDir needs no copy -- confirmed by verifying
    // the file's content is untouched (a self-copy attempt would at least touch mtime, and
    // QFile::copy() onto an existing destination would fail outright).
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString path = dir.path() + "/already_here.txt";
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("original content");
    file.close();

    FileUtils::copyToDir(path, dir.path());

    QFile check(path);
    QVERIFY(check.open(QIODevice::ReadOnly));
    QCOMPARE(check.readAll(), QByteArray("original content"));
}

void TestFileUtils::testFilesHaveSameContent()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const auto write = [&](const QString &path, const QByteArray &bytes) {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(bytes);
        file.close();
    };

    const QString original          = dir.path() + "/a.panda";
    const QString identicalCopy     = dir.path() + "/copy.panda";
    const QString differentSameSize = dir.path() + "/b.panda";
    const QString differentSize     = dir.path() + "/c.panda";
    write(original, "hello world");
    write(identicalCopy, "hello world");
    write(differentSameSize, "HELLO WORLD"); // same length, different bytes
    write(differentSize, "hi");

    // The very same file on disk.
    QVERIFY(FileUtils::filesHaveSameContent(QFileInfo(original), QFileInfo(original)));
    // A different path with identical bytes — a harmless re-add, not a collision.
    QVERIFY(FileUtils::filesHaveSameContent(QFileInfo(original), QFileInfo(identicalCopy)));
    // Same size but different content — the silent-mis-bind case that must be flagged.
    QVERIFY(!FileUtils::filesHaveSameContent(QFileInfo(original), QFileInfo(differentSameSize)));
    // Different size.
    QVERIFY(!FileUtils::filesHaveSameContent(QFileInfo(original), QFileInfo(differentSize)));
}

void TestFileUtils::testFilesHaveSameContentUnreadableFileTreatedAsDifferent()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot simulate an unreadable file on Windows (uses ACLs, not Unix permission bits)");
#else
    // Same size, distinct paths (so the canonical-path/size shortcuts don't short-circuit
    // first), but one file can't actually be opened for reading -- must be treated as
    // "different" (can't confirm identical) rather than throwing or crashing.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString readablePath = dir.path() + "/readable.panda";
    const QString unreadablePath = dir.path() + "/unreadable.panda";
    {
        QFile a(readablePath);
        QVERIFY(a.open(QIODevice::WriteOnly));
        a.write("same size");
        a.close();
        QFile b(unreadablePath);
        QVERIFY(b.open(QIODevice::WriteOnly));
        b.write("same size");
        b.close();
    }
    QVERIFY(QFile::setPermissions(unreadablePath, QFileDevice::Permissions()));

    // Sanity: confirm the file really can't be opened for reading under this permission set.
    {
        QFile probe(unreadablePath);
        QVERIFY(!probe.open(QIODevice::ReadOnly));
    }

    QVERIFY(!FileUtils::filesHaveSameContent(QFileInfo(readablePath), QFileInfo(unreadablePath)));

    QFile::setPermissions(unreadablePath, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
}

void TestFileUtils::testCommitWhenWrittenReplacesTheTarget()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("target.txt");
    QFile existing(path);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    existing.write("old contents");
    existing.close();

    {
        QSaveFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("new contents");
        QVERIFY(FileUtils::commitWhenWritten(file));
    }

    QFile result(path);
    QVERIFY(result.open(QIODevice::ReadOnly));
    QCOMPARE(result.readAll(), QByteArray("new contents"));
}

void TestFileUtils::testCommitWhenWrittenKeepsTheTargetWhenAWriteFails()
{
    // A write past the file size limit fails at the flush; the commit is refused and the target keeps its contents.
    // The flush check keeps the target: commit() alone must not replace it with the truncated file.
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("target.txt");
    QFile existing(path);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    existing.write("old contents");
    existing.close();

    bool committed = true;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        QSaveFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QByteArray(64, 'x'));
        committed = FileUtils::commitWhenWritten(file);
    }
    QVERIFY(!committed);

    QFile result(path);
    QVERIFY(result.open(QIODevice::ReadOnly));
    QCOMPARE(result.readAll(), QByteArray("old contents"));
    QCOMPARE(QDir(dir.path()).entryList(QDir::Files).size(), 1);
#endif
}

void TestFileUtils::testCommitWhenWrittenReplacesATargetTheWatcherHolds()
{
    // Qt's file watcher on Windows opens a watched file whenever its directory changes, as the save's own temporary
    // file makes it change: the save replaces the target while the watcher holds it.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("target.txt");
    QFile existing(path);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    existing.write("old contents");
    existing.close();

    const TestUtils::ScopedWatcherOpen held(path);
    QVERIFY(held.isOpen());
    {
        QSaveFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("new contents");
        QVERIFY2(FileUtils::commitWhenWritten(file), qPrintable(file.errorString()));
    }

    QFile result(path);
    QVERIFY(result.open(QIODevice::ReadOnly));
    QCOMPARE(result.readAll(), QByteArray("new contents"));
    QCOMPARE(QDir(dir.path()).entryList(QDir::Files).size(), 1);
}

void TestFileUtils::testCommitWhenWrittenKeepsATargetHeldWithoutDeleteSharing()
{
    // A reader that does not share deletion, as QFile reads on Windows, keeps the target: the save fails, says why,
    // and leaves no temporary file.
#ifndef Q_OS_WIN
    QSKIP("Only Windows refuses to replace a file a reader holds open");
#else
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("target.txt");
    QFile existing(path);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    existing.write("old contents");
    existing.close();

    QFile reader(path);
    QVERIFY(reader.open(QIODevice::ReadOnly));
    bool committed = true;
    QString why;
    {
        QSaveFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("new contents");
        committed = FileUtils::commitWhenWritten(file);
        why = file.errorString();
    }
    reader.close();
    QVERIFY(!committed);
    QVERIFY(!why.isEmpty());

    QFile result(path);
    QVERIFY(result.open(QIODevice::ReadOnly));
    QCOMPARE(result.readAll(), QByteArray("old contents"));
    QCOMPARE(QDir(dir.path()).entryList(QDir::Files).size(), 1);
#endif
}
