// DIAGNOSTIC branch only.

#pragma once

#include <QString>

/// Logs which processes hold \a path, then how long until a replace over it succeeds.
void diagReportFileHolders(const QString &path);
