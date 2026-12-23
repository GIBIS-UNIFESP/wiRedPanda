// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/IO/FileUtils.h"

#ifdef Q_OS_WIN
#include <cstring>
#include <io.h>
#include <string>
#include <vector>
#include <windows.h>
#endif

namespace FileUtils {

#ifdef Q_OS_WIN
namespace {

// FILE_RENAME_INFO as FileRenameInfoEx reads it, the class, and its flags: the SDK declares them only for a target of
// Windows 10 1607 or later, so they are spelled out here
struct RenameInfoEx {
    DWORD flags;
    HANDLE rootDirectory;
    DWORD fileNameLength;
    WCHAR fileName[1];
};
constexpr auto fileRenameInfoEx = static_cast<FILE_INFO_BY_HANDLE_CLASS>(22);
constexpr DWORD replaceIfExists = 0x1; // FILE_RENAME_FLAG_REPLACE_IF_EXISTS
constexpr DWORD posixSemantics = 0x2;  // FILE_RENAME_FLAG_POSIX_SEMANTICS

// The file QSaveFile replaces: a symbolic link's target, followed as QSaveFile::open() follows it
QString finalFileName(const QSaveFile &file)
{
    QFileInfo info(file.fileName());
    if (!info.isSymLink()) {
        return info.absoluteFilePath();
    }
    int maxDepth = 128;
    while ((--maxDepth > 0) && info.isSymLink()) {
        info.setFile(info.symLinkTarget());
    }
    return (maxDepth > 0) ? info.absoluteFilePath() : QFileInfo(file.fileName()).absoluteFilePath();
}

// Gives the written file the target's name, through its own handle, with POSIX semantics; returns whether it did
bool replaceWithPosixSemantics(QSaveFile &file, int fd)
{
    const auto handle = reinterpret_cast<HANDLE>(_get_osfhandle(fd));
    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }
    // commit() syncs the file before it replaces the target, and ignores a failure to, as here
    FlushFileBuffers(handle);

    const std::wstring target = QDir::toNativeSeparators(finalFileName(file)).toStdWString();
    const auto nameBytes = static_cast<DWORD>(target.size() * sizeof(wchar_t));
    std::vector<unsigned char> buffer(sizeof(RenameInfoEx) + nameBytes);
    auto *info = reinterpret_cast<RenameInfoEx *>(buffer.data());
    info->flags = replaceIfExists | posixSemantics;
    info->rootDirectory = nullptr;
    info->fileNameLength = nameBytes;
    std::memcpy(info->fileName, target.data(), nameBytes);
    return SetFileInformationByHandle(handle, fileRenameInfoEx, info, static_cast<DWORD>(buffer.size())) != 0;
}

} // namespace
#endif

bool commitWhenWritten(QSaveFile &file)
{
    if (!file.flush() || (file.error() != QFileDevice::NoError)) {
        return false;
    }
#ifdef Q_OS_WIN
    // With the direct-write fallback on, the file written may be the target itself; no call site turns it on
    const int fd = file.handle();
    if ((fd >= 0) && !file.directWriteFallback() && replaceWithPosixSemantics(file, fd)) {
        // The file has the target's name now, and QSaveFile must not discard it. Qt's temporary file engine keeps its
        // handle open through close() and releases it only when the QSaveFile is destroyed (commit() releases it in
        // renameOverwrite(), which this path replaces). That handle is opened without sharing, so it refuses every
        // reader of the target until then: the caller ends the QSaveFile's scope before it reads the target. Closing
        // the descriptor here instead would make the engine's destructor close it a second time.
        file.QFileDevice::close();
        return true;
    }
#endif
    return file.commit();
}

void copyOrWriteFiles(const QMap<QString, QByteArray> &contents, const QString &destDir)
{
    for (const auto &[path, bytes] : contents.asKeyValueRange()) {
        const QString target = QDir(destDir).absoluteFilePath(QFileInfo(path).fileName());
        if (QFile::exists(target)) {
            continue;
        }
        if (QFile::exists(path)) {
            copyToDir(path, destDir);
            continue;
        }
        QSaveFile file(target);
        if (!file.open(QIODevice::WriteOnly) || (file.write(bytes) != bytes.size()) || !commitWhenWritten(file)) {
            throw PANDACEPTION_WITH_CONTEXT("FileUtils", QT_TRANSLATE_NOOP("FileUtils", "Could not write %1: %2"),
                                            target, file.errorString());
        }
    }
}

} // namespace FileUtils
