// DIAGNOSTIC branch only: who holds a file whose replace failed, and how long the hold lasts.

#include "App/Scene/DiagFileHolders.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>

#ifdef Q_OS_WIN
#include <vector>

#include <windows.h>

#include <restartmanager.h>

#pragma comment(lib, "Rstrtmgr.lib")

namespace {

QString holders(const QString &path)
{
    DWORD session = 0;
    WCHAR key[CCH_RM_SESSION_KEY + 1] = {};
    if (RmStartSession(&session, 0, key) != ERROR_SUCCESS) {
        return QStringLiteral("RmStartSession failed");
    }
    const std::wstring native = QDir::toNativeSeparators(path).toStdWString();
    LPCWSTR files[] = {native.c_str()};
    QString out;
    if (RmRegisterResources(session, 1, files, 0, nullptr, 0, nullptr) == ERROR_SUCCESS) {
        UINT needed = 0;
        UINT count = 0;
        DWORD reasons = 0;
        DWORD result = RmGetList(session, &needed, &count, nullptr, &reasons);
        if (result == ERROR_MORE_DATA) {
            std::vector<RM_PROCESS_INFO> info(needed);
            count = needed;
            result = RmGetList(session, &needed, &count, info.data(), &reasons);
            for (UINT i = 0; i < count; ++i) {
                out += QStringLiteral("[%1 pid %2 type %3]")
                           .arg(QString::fromWCharArray(info[i].strAppName))
                           .arg(info[i].Process.dwProcessId)
                           .arg(static_cast<int>(info[i].ApplicationType));
            }
            out += QStringLiteral(" (RmGetList %1)").arg(result);
        } else {
            out = QStringLiteral("none (RmGetList %1)").arg(result);
        }
    } else {
        out = QStringLiteral("RmRegisterResources failed");
    }
    RmEndSession(session);
    return out;
}

} // namespace

void diagReportFileHolders(const QString &path)
{
    const QString self = QString::number(GetCurrentProcessId());
    qWarning().noquote() << "DIAG holders now:" << holders(path) << "self pid" << self;

    // A copy of the target, put back over it until the replace succeeds: how long the hold lasts
    const std::wstring target = QDir::toNativeSeparators(path).toStdWString();
    const std::wstring copy = target + L".diagcopy";
    if (!CopyFileW(target.c_str(), copy.c_str(), FALSE)) {
        qWarning().noquote() << "DIAG copy failed, error" << GetLastError();
        return;
    }
    const qint64 start = QDateTime::currentMSecsSinceEpoch();
    for (int attempt = 1; attempt <= 80; ++attempt) {
        if (MoveFileExW(copy.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            qWarning().noquote() << "DIAG replace succeeded at attempt" << attempt << "after"
                                 << (QDateTime::currentMSecsSinceEpoch() - start) << "ms";
            return;
        }
        const DWORD error = GetLastError();
        if ((attempt == 1) || (attempt % 10 == 0)) {
            qWarning().noquote() << "DIAG replace attempt" << attempt << "error" << error << "holders"
                                 << holders(path);
        }
        Sleep(25);
    }
    qWarning().noquote() << "DIAG replace still failing after 2 s; holders" << holders(path);
    DeleteFileW(copy.c_str());
}

#else

void diagReportFileHolders(const QString &)
{
}

#endif
