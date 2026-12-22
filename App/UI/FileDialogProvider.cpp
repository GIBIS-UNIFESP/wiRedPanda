// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/UI/FileDialogProvider.h"

#include <QFileDialog>

#ifdef Q_OS_WASM
#include <QCoreApplication>
#include <QMessageBox>
#endif

// ---------------------------------------------------------------------------
// Global state
// ---------------------------------------------------------------------------

static RealFileDialogProvider s_realProvider;
static FileDialogProvider *s_provider = &s_realProvider;

FileDialogProvider *FileDialogs::provider()
{
    return s_provider;
}

FileDialogProvider *FileDialogs::setProvider(FileDialogProvider *newProvider)
{
    auto *old = s_provider;
    s_provider = newProvider ? newProvider : &s_realProvider;
    return old;
}

// ---------------------------------------------------------------------------
// RealFileDialogProvider
// ---------------------------------------------------------------------------

#ifdef Q_OS_WASM
// In a browser QFileDialog shows the app's in-memory file system, not the user's computer.
// Explain that instead of opening it, so that callers see a cancelled dialog.
static void explainUnavailableInBrowser(QWidget *parent, const QString &caption)
{
    QMessageBox::information(parent, caption,
        QCoreApplication::translate("FileDialogProvider",
            "This isn't available in the web version yet. Please use the desktop version of wiRedPanda."));
}
#endif

QString RealFileDialogProvider::getOpenFileName(
    QWidget *parent, const QString &caption,
    const QString &dir, const QString &filter)
{
#ifdef Q_OS_WASM
    // Circuits opened earlier in the session are in memory, so they can still be picked as ICs.
    // Images, sounds and waveforms never get there.
    if (!filter.contains("*.panda")) {
        explainUnavailableInBrowser(parent, caption);
        return {};
    }
#endif

    return QFileDialog::getOpenFileName(parent, caption, dir, filter);
}

FileDialogResult RealFileDialogProvider::getSaveFileName(
    QWidget *parent, const QString &caption,
    const QString &dir, const QString &filter)
{
#ifdef Q_OS_WASM
    // A file written to memory never reaches the user and is lost on reload. Circuits are
    // saved through the browser instead, by WorkspaceManager::saveFileAs().
    Q_UNUSED(dir)
    Q_UNUSED(filter)
    explainUnavailableInBrowser(parent, caption);
    return {};
#else
    QFileDialog dialog(parent, caption, dir, filter);
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setFileMode(QFileDialog::AnyFile);

    if (dialog.exec() == QDialog::Rejected) {
        return {};
    }

    const auto files = dialog.selectedFiles();
    if (files.isEmpty()) {
        // Unreachable via any real interaction with the dialog: QFileDialog::accept()
        // itself refuses to close (silently no-ops) when selectedFiles() would be empty,
        // confirmed empirically -- even force-enabling and clicking the accept button with
        // no filename selected leaves exec() blocked forever rather than returning Accepted.
        return {}; // LCOV_EXCL_LINE
    }

    return {files.constFirst(), dialog.selectedNameFilter()};
#endif
}
