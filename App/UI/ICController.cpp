// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/UI/ICController.h"

#include <exception>
#include <memory>
#include <utility>

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStringList>
#include <QUndoStack>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Enums.h"
#include "App/Core/SentryHelpers.h"
#include "App/Element/IC.h"
#include "App/Element/ICLoader.h"
#include "App/IO/FileUtils.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/UI/ElementPalette.h"
#include "App/UI/FileDialogProvider.h"
#include "App/UI/MainWindowHost.h"

namespace {

/// Copies into \a destDir the pictures and sounds that the circuit in \a source, and the ICs nested in it, use.
void copyFilesInside(const QFileInfo &source, const QString &destDir)
{
    QStringList files;
    try {
        files = ICLoader::externalFiles(source.absoluteFilePath());
    } catch (const std::exception &e) {
        // The circuit reports it where it is placed
        qCDebug(zero) << "The files inside" << source.fileName() << "are not known:" << e.what();
        return;
    }
    for (const QString &file : std::as_const(files)) {
        if (!file.endsWith(".panda")) {
            FileUtils::copyToDir(file, destDir);
        }
    }
}

} // namespace

ICController::ICController(MainWindowHost &host, QObject *parent)
    : QObject(parent)
    , m_host(host)
{
}

QList<IC *> ICController::selectedICs() const
{
    auto *tab = m_host.currentTab();
    if (!tab) {
        return {};
    }

    QList<IC *> ics;
    for (auto *element : tab->scene()->selectedElements()) {
        if (element->elementType() == ElementType::IC) {
            ics << static_cast<IC *>(element);
        }
    }
    return ics;
}

void ICController::runAsOneStep(Scene *scene, const QString &text, const std::function<void(QUndoCommand *)> &edits)
{
    auto group = std::make_unique<QUndoCommand>(text);
    const auto pushIfAny = [&] {
        if (group->childCount() > 0) {
            scene->receiveCommand(group.release());
        }
    };
    try {
        edits(group.get());
    } catch (...) {
        // The edits made before the throw are applied, so their step is pushed before the error goes on
        pushIfAny();
        throw;
    }
    pushIfAny();
}

void ICController::addICFromFile()
{
    Application::guardedSlot(this, [this] {
        sentryBreadcrumb("ic", QStringLiteral("Add IC"));
        auto *tab = m_host.currentTab();
        if (!tab) {
            return;
        }

        // The IC list is directory-relative. If the project hasn't been saved yet there's no
        // directory to copy into, so offer to save now instead of dead-ending on an error.
        if (!ensureProjectSaved(tab->scene())) {
            return;
        }

        const QString selectedFile = FileDialogs::provider()->getOpenFileName(m_host.widget(), tr("Open File"), QString(), tr("Panda") + " (*.panda)");

        if (selectedFile.isEmpty()) {
            return;
        }

        const QStringList files = {selectedFile};

        QMessageBox::information(m_host.widget(), tr("Info"), tr("Selected files (and their dependencies) will be copied to the current project folder."));

        // Copy the chosen .panda file (and any ICs it depends on transitively)
        // into the project's directory so that relative paths work when reopened.
        for (const auto &file : files) {
            const QFileInfo srcInfo(file);
            QFileInfo destPath(m_host.currentDir().absolutePath() + "/" + srcInfo.fileName());

            // A *different* file with the same name already in the project folder would make
            // copyPandaFile() skip the copy, silently binding the IC to that pre-existing
            // file's content. Warn and let the user replace it or keep the existing one.
            if (destPath.exists() && !FileUtils::filesHaveSameContent(srcInfo, destPath)) {
                QMessageBox box(QMessageBox::Warning, tr("File name conflict"),
                    tr("A different file named \"%1\" already exists in the project folder.").arg(srcInfo.fileName()),
                    QMessageBox::NoButton, m_host.widget());
                auto *replaceButton = box.addButton(tr("Replace"), QMessageBox::AcceptRole);
                auto *keepButton = box.addButton(tr("Keep Existing"), QMessageBox::RejectRole);
                box.addButton(QMessageBox::Cancel);
                box.exec();

                if (box.clickedButton() == replaceButton) {
                    QFile::remove(destPath.absoluteFilePath()); // let copyPandaFile write the new file
                } else if (box.clickedButton() == keepButton) {
                    continue; // bind to the existing file; don't overwrite or pull in the source's deps
                } else {
                    return; // Cancel
                }
            }

            Serialization::copyPandaFile(srcInfo, destPath);
            copyFilesInside(srcInfo, destPath.absolutePath());
        }

        m_host.palette()->updateICList(m_host.icListFile());
    });
}

void ICController::showRemoveICHint()
{
    Application::guardedSlot(this, [this] {
        sentryBreadcrumb("ic", QStringLiteral("Remove IC"));
        QMessageBox::information(m_host.widget(), tr("Info"), tr("Drag here to remove."));
    });
}

void ICController::removeICFile(const QString &icFileName)
{
    auto *tab = m_host.currentTab();
    if (!tab) {
        return;
    }

    QList<QGraphicsItem *> toDelete;
    for (auto *element : tab->scene()->elements()) {
        if (element->elementType() != ElementType::IC) {
            continue;
        }
        const auto *ic = qobject_cast<IC *>(element);
        if (ic && !ic->isEmbedded() && QFileInfo(ic->file()).fileName().toLower() == icFileName.toLower()) {
            toDelete.append(element);
        }
    }

    // Move the source file to the system trash first: a mistaken removal stays recoverable
    // (unlike a hard delete), and bailing out here on failure means the scene instances are
    // never deleted while the file is still present. Undo takes it back out.
    const QString filePath = m_host.currentDir().absoluteFilePath(icFileName);
    QFile file(filePath);
    const bool existed = file.exists();
    QString pathInTrash;
    if (existed) {
        if (!file.moveToTrash()) {
            throw PANDACEPTION("Error moving file to trash: %1", file.errorString());
        }
        pathInTrash = file.fileName();
        if (pathInTrash.isEmpty()) {
            // The system did not say where the file went: the removal goes through, and its push reports this
            tab->scene()->keepCommandFailure(std::make_exception_ptr(PANDACEPTION(
                "The IC file \"%1\" went to the trash, but Undo cannot take it back.", icFileName)));
        }
    }

    const auto updatePalette = [&host = m_host] { host.palette()->updateICList(host.icListFile()); };
    if (existed || !toDelete.isEmpty()) {
        tab->scene()->receiveCommand(new RemoveICFileCommand(filePath, pathInTrash, toDelete, tab->scene(), updatePalette));
        tab->simulation()->invalidate();
    }

    updatePalette();
    // Auto-save after removal so the scene no longer references the removed file.
    m_host.requestSave();
}

QString ICController::resolveUniqueBlobName(const QString &initialName, Scene *scene)
{
    auto *reg = scene->icRegistry();
    QString blobName = reg->uniqueBlobName(initialName.trimmed());

    // If the auto-generated name differs from the initial, let the user confirm or override
    if (blobName != initialName.trimmed()) {
        bool ok = false;
        blobName = QInputDialog::getText(m_host.widget(),
            tr("Name Collision"),
            tr("An embedded IC named \"%1\" already exists.\nSuggested name:").arg(initialName.trimmed()),
            QLineEdit::Normal, blobName, &ok);
        blobName = blobName.trimmed();
        if (!ok || blobName.isEmpty()) {
            return {};
        }
        // Re-check in case the user typed a name that also collides
        if (reg->hasBlob(blobName)) {
            blobName = reg->uniqueBlobName(blobName);
        }
    }
    return blobName;
}

bool ICController::ensureProjectSaved(Scene *scene)
{
    if (scene && !scene->contextDir().isEmpty()) {
        return true; // already backed by a real directory
    }

    const auto choice = QMessageBox::question(m_host.widget(), tr("Save required"),
        tr("This action needs the project saved to a file first, so IC paths can be resolved.\n\nSave it now?"),
        QMessageBox::Save | QMessageBox::Cancel, QMessageBox::Save);
    if (choice != QMessageBox::Save) {
        return false;
    }

    m_host.requestSave(); // modal; may prompt for a path and returns once done or cancelled
    return scene && !scene->contextDir().isEmpty();
}

void ICController::embedSelectedIC()
{
    Application::guardedSlot(this, [this] {
        sentryBreadcrumb("ic", QStringLiteral("Embed IC"));
        QStringList files;
        for (auto *ic : selectedICs()) {
            if (!ic->isEmbedded() && !ic->file().isEmpty() && !files.contains(ic->file())) {
                files << ic->file();
            }
        }
        if (files.isEmpty()) {
            return;
        }

        auto *scene = m_host.currentTab()->scene();

        if (!ensureProjectSaved(scene)) {
            return;
        }
        const QString contextDir = scene->contextDir();

        // A cancelled name or an unreadable file stops the run; the files embedded before it stay one step
        int embedded = 0;
        bool completed = false;
        const auto refreshPalette = [&] {
            if (embedded > 0) {
                m_host.palette()->updateEmbeddedICList(scene);
            }
        };
        const auto embed = [&](QUndoCommand *group) {
            for (const auto &icFile : std::as_const(files)) {
                QString blobName = resolveUniqueBlobName(QFileInfo(icFile).baseName(), scene);
                if (blobName.isEmpty()) {
                    return;
                }

                QFile file(QDir(contextDir).absoluteFilePath(icFile));
                if (!file.open(QIODevice::ReadOnly)) {
                    QMessageBox::warning(m_host.widget(), tr("Error"), tr("Could not read IC file: %1").arg(file.errorString()));
                    return;
                }
                QByteArray fileBytes = file.readAll();
                file.close();

                embedded += scene->icRegistry()->embedICsByFile(icFile, fileBytes, blobName, group);
            }
            completed = true;
        };
        try {
            runAsOneStep(scene, tr("Embed sub-circuit"), embed);
        } catch (...) {
            refreshPalette();
            throw;
        }

        refreshPalette();
        if (completed) {
            m_host.showStatusMessage(tr("IC embedded successfully."), 4000);
        }
    });
}

void ICController::extractSelectedIC()
{
    Application::guardedSlot(this, [this] {
        sentryBreadcrumb("ic", QStringLiteral("Extract IC"));
        QStringList blobNames;
        for (auto *ic : selectedICs()) {
            if (ic->isEmbedded() && !blobNames.contains(ic->blobName())) {
                blobNames << ic->blobName();
            }
        }
        if (blobNames.isEmpty()) {
            return;
        }

        auto *scene = m_host.currentTab()->scene();
        if (!ensureProjectSaved(scene)) {
            return;
        }
        const QString contextDir = scene->contextDir();

        // A cancelled save dialog stops the run; the blobs extracted before it stay one step
        QStringList written;
        const auto refreshPalette = [&] {
            if (!written.isEmpty()) {
                m_host.palette()->updateICList(m_host.icListFile());
                m_host.palette()->updateEmbeddedICList(scene);
            }
        };
        const auto extract = [&](QUndoCommand *group) {
            for (const auto &blobName : std::as_const(blobNames)) {
                const QString suggestion = QDir(contextDir).absoluteFilePath(blobName + ".panda");
                QString fileName = FileDialogs::provider()->getSaveFileName(m_host.widget(), tr("Extract IC to file..."), suggestion, tr("Panda files") + " (*.panda)").fileName;

                if (fileName.isEmpty()) {
                    return;
                }

                if (!fileName.endsWith(".panda")) {
                    fileName.append(".panda");
                }

                scene->icRegistry()->extractToFile(blobName, fileName, group);
                written << fileName;
            }
        };
        try {
            runAsOneStep(scene, tr("Extract to file"), extract);
        } catch (...) {
            refreshPalette();
            throw;
        }

        refreshPalette();
        if (!written.isEmpty()) {
            m_host.showStatusMessage(tr("IC extracted to %1").arg(written.join(", ")), 4000);
        }
    });
}

void ICController::embedICByFile(const QString &fileName)
{
    Application::guardedSlot(this, [this, &fileName] {
        auto *tab = m_host.currentTab();
        if (!tab) {
            return;
        }

        auto *scene = tab->scene();
        if (!ensureProjectSaved(scene)) {
            return;
        }
        const QString contextDir = scene->contextDir();

        const QString absolutePath = QDir(contextDir).absoluteFilePath(fileName);
        QFile file(absolutePath);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(m_host.widget(), tr("Error"), tr("Could not read IC file: %1").arg(file.errorString()));
            return;
        }
        QByteArray fileBytes = file.readAll();
        file.close();

        QString blobName = resolveUniqueBlobName(QFileInfo(absolutePath).baseName(), scene);
        if (blobName.isEmpty()) {
            return;
        }

        auto *reg = scene->icRegistry();
        if (reg->embedICsByFile(absolutePath, fileBytes, blobName) == 0) {
            // No existing instances — register the blob only; don't add to scene.
            scene->receiveCommand(new RegisterBlobCommand(blobName, reg->selfContainedBlob(blobName, fileBytes), scene));
        }

        m_host.palette()->updateEmbeddedICList(scene);
        m_host.showStatusMessage(tr("IC embedded successfully."), 4000);
    });
}

void ICController::extractICByBlobName(const QString &blobName)
{
    Application::guardedSlot(this, [this, &blobName] {
        auto *tab = m_host.currentTab();
        if (!tab) {
            return;
        }

        auto *scene = tab->scene();
        if (!ensureProjectSaved(scene)) {
            return;
        }
        const QString contextDir = scene->contextDir();

        // Find any embedded IC with this blobName to get the blob data
        auto *reg = scene->icRegistry();
        if (!reg->hasBlob(blobName)) {
            return;
        }

        const QString suggestion = QDir(contextDir).absoluteFilePath(blobName + ".panda");
        QString fileName = FileDialogs::provider()->getSaveFileName(m_host.widget(), tr("Extract IC to file..."), suggestion, tr("Panda files") + " (*.panda)").fileName;

        if (fileName.isEmpty()) {
            return;
        }

        if (!fileName.endsWith(".panda")) {
            fileName.append(".panda");
        }

        reg->extractToFile(blobName, fileName);
        m_host.palette()->updateICList(m_host.icListFile());
        m_host.palette()->updateEmbeddedICList(scene);
        m_host.showStatusMessage(tr("IC extracted to %1").arg(fileName), 4000);
    });
}

void ICController::makeSelfContained()
{
    Application::guardedSlot(this, [this] {
        sentryBreadcrumb("ic", QStringLiteral("Make self-contained"));
        auto *tab = m_host.currentTab();
        if (!tab) {
            return;
        }

        auto *scene = tab->scene();
        if (!ensureProjectSaved(scene)) {
            return;
        }
        const QString contextDir = scene->contextDir();

        // Collect unique file paths from all file-backed ICs
        QStringList uniqueFiles;
        for (auto *elm : scene->elements()) {
            if (elm->elementType() != ElementType::IC || elm->isEmbedded()) {
                continue;
            }
            const QString icFile = static_cast<IC *>(elm)->file();
            if (!icFile.isEmpty() && !uniqueFiles.contains(icFile)) {
                uniqueFiles.append(icFile);
            }
        }

        if (uniqueFiles.isEmpty()) {
            m_host.showStatusMessage(tr("No file-based ICs to embed."), 4000);
            return;
        }

        int totalEmbedded = 0;
        bool completed = false;
        auto *reg = scene->icRegistry();

        const auto embed = [&](QUndoCommand *group) {
            for (const QString &icFile : std::as_const(uniqueFiles)) {
                const QString fullPath = QDir(contextDir).absoluteFilePath(icFile);
                QFile file(fullPath);
                if (!file.open(QIODevice::ReadOnly)) {
                    QMessageBox::warning(m_host.widget(), tr("Error"), tr("Could not read IC file: %1").arg(file.errorString()));
                    return;
                }
                QByteArray fileBytes = file.readAll();
                file.close();

                QString blobName = resolveUniqueBlobName(QFileInfo(icFile).baseName(), scene);
                if (blobName.isEmpty()) {
                    return; // User cancelled
                }

                totalEmbedded += reg->embedICsByFile(fullPath, fileBytes, blobName, group);
            }
            completed = true;
        };
        try {
            runAsOneStep(scene, tr("Make file self-contained"), embed);
        } catch (...) {
            m_host.palette()->updateEmbeddedICList(scene);
            throw;
        }

        m_host.palette()->updateEmbeddedICList(scene);
        // Only claim the circuit is self-contained when every file-based IC was embedded. On a
        // read error or a cancelled prompt the run stops early, so report the partial result
        // honestly (or stay quiet if nothing was embedded — the error/cancel already spoke).
        if (completed) {
            // Only ICs can be embedded: images, sounds and the waveform stay separate files.
            QStringList separateFiles;
            for (auto *elm : scene->elements()) {
                const QStringList paths = elm->externalFiles();
                for (const QString &path : paths) {
                    separateFiles << QFileInfo(path).fileName();
                }
            }
            if (!tab->dolphinFileName().isEmpty()) {
                separateFiles << QFileInfo(tab->dolphinFileName()).fileName();
            }
            separateFiles.removeDuplicates();

            if (separateFiles.isEmpty()) {
                m_host.showStatusMessage(tr("Embedded %1 IC(s). Circuit is now self-contained.").arg(totalEmbedded), 4000);
            } else {
                m_host.showStatusMessage(tr("Embedded %1 IC(s). The circuit still needs these files: %2")
                                             .arg(QString::number(totalEmbedded), separateFiles.join(", ")), 8000);
            }
        } else if (totalEmbedded > 0) {
            m_host.showStatusMessage(tr("Embedded %1 IC(s); some file-based ICs remain.").arg(totalEmbedded), 4000);
        }
    });
}

void ICController::addEmbeddedICFromFile()
{
    Application::guardedSlot(this, [this] {
        auto *tab = m_host.currentTab();
        if (!tab) {
            return;
        }
        QString fileName = FileDialogs::provider()->getOpenFileName(m_host.widget(), tr("Select IC file to embed"), m_host.currentDir().absolutePath(), tr("Panda files") + " (*.panda)");
        if (fileName.isEmpty()) {
            return;
        }

        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(m_host.widget(), tr("Error"), tr("Could not read file: %1").arg(file.errorString()));
            return;
        }
        QByteArray fileBytes = file.readAll();
        file.close();

        auto *scene = tab->scene();
        QString blobName = resolveUniqueBlobName(QFileInfo(fileName).baseName(), scene);
        if (blobName.isEmpty()) {
            return;
        }

        const QByteArray contained = scene->icRegistry()->selfContainedBlob(blobName, fileBytes);
        scene->receiveCommand(new RegisterBlobCommand(blobName, contained, scene));
        m_host.palette()->updateEmbeddedICList(scene);
    });
}

void ICController::removeEmbeddedIC(const QString &blobName)
{
    Application::guardedSlot(this, [this, &blobName] {
        auto *tab = m_host.currentTab();
        if (tab) {
            tab->removeEmbeddedIC(blobName);
            m_host.palette()->updateEmbeddedICList(tab->scene());
        }
    });
}
