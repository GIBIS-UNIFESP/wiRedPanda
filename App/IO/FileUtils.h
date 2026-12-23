// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMap>
#include <QSaveFile>
#include <QString>

#include "App/Core/Common.h"

namespace FileUtils {

/// Copies the file at \a srcPath into \a destDir if it does not already exist there.
/// No-op for empty paths, resource paths (":/..."), or files already in \a destDir.
inline void copyToDir(const QString &srcPath, const QString &destDir)
{
    if (srcPath.isEmpty() || srcPath.startsWith(":/") || destDir.isEmpty()) {
        return;
    }

    const QFileInfo srcInfo(srcPath);
    if (!srcInfo.exists()) {
        return;
    }

    if (srcInfo.absoluteDir() == QDir(destDir)) {
        return;
    }

    const QString dest = destDir + "/" + srcInfo.fileName();
    if (!QFile::exists(dest)) {
        QFile srcFile(srcPath);
        if (!srcFile.copy(dest)) {
            throw PANDACEPTION_WITH_CONTEXT(
                "FileUtils",
                QT_TRANSLATE_NOOP("FileUtils", "Could not copy %1 to %2: %3"),
                srcPath,
                dest,
                srcFile.errorString());
        }
    }
}

/**
 * \brief Commits \a file when every write reached it, and returns whether it did.
 * \details Qt defers a write's failure (a full disk, a quota) to the flush, and a commit after that failure can replace
 * the target with the truncated file; so a failed flush or a recorded error leaves the file uncommitted, and its
 * destructor discards it. errorString() says why.
 *
 * On Windows the written file takes the target's name with POSIX semantics, which replace a target that a reader holds
 * open with delete sharing. commit()'s MoveFileEx() is refused while any handle is open on the target, and Qt's file
 * watcher opens every watched file in a directory whenever that directory changes, as this save's own temporary file
 * makes it do. Where the file system has no POSIX semantics, commit() replaces the target as it always has. Windows
 * refuses a reader of the target until \a file is destroyed, so its scope ends before the target is read.
 */
bool commitWhenWritten(QSaveFile &file);

/// Puts in \a destDir each file of \a contents, by absolute path, whose name it has no file of: copied, or written from
/// \a contents when the file is gone from its path.
void copyOrWriteFiles(const QMap<QString, QByteArray> &contents, const QString &destDir);

/// Returns true if \a a and \a b are the same file on disk or hold identical bytes. Used to
/// tell a harmless "same file, same name" re-add from a genuine name collision (a different
/// file that happens to share a name), which would otherwise be silently mis-bound.
inline bool filesHaveSameContent(const QFileInfo &a, const QFileInfo &b)
{
    const QString canonicalA = a.canonicalFilePath();
    if (!canonicalA.isEmpty() && canonicalA == b.canonicalFilePath()) {
        return true; // literally the same file on disk
    }
    if (a.size() != b.size()) {
        return false;
    }
    QFile fileA(a.absoluteFilePath());
    QFile fileB(b.absoluteFilePath());
    if (!fileA.open(QIODevice::ReadOnly) || !fileB.open(QIODevice::ReadOnly)) {
        return false; // can't confirm identical → treat as different
    }
    return fileA.readAll() == fileB.readAll();
}

} // namespace FileUtils
