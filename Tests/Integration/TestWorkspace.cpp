// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/TestWorkspace.h"

#include <QDataStream>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTemporaryFile>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Settings.h"
#include "App/Element/AudioOutput.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/TestUtils.h"

void TestWorkspace::initTestCase()
{
    // Initialize test environment
    // ElementFactory is initialized by Qt test framework
}

void TestWorkspace::init()
{
    // Set up temporary directory for each test
    QVERIFY2(m_tempDir.isValid(), "Member temporary directory creation failed");
}

// ============================================================
// Autosave Triggering Tests
// ============================================================

void TestWorkspace::testAutosaveTriggersOnCircuitChange()
{
    // Regression: this test originally pushed a bare QUndoCommand, whose no-op redo() never
    // calls Scene::setCircuitUpdateRequired() (only real commands like AddItemsCommand do —
    // see AddItemsCommand::redo()), so autosave was never actually triggered; it also never
    // flushed the debounced write (testFlushPendingAutosaveRunsImmediatelyB3: the push only
    // schedules a 500ms timer) and compared with `>=`, which passes even when the list is
    // unchanged — so it never observed anything.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Initial state: undo stack should be clean
    QVERIFY2(undoStack->isClean(), "Undo stack should be in clean state");

    // Trigger circuit change via a real command to make undo stack dirty
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
    undoStack->push(new AddItemsCommand(items, scene));

    // undoStack->push() immediately dirties the undo stack (synchronous)
    // Verify undo stack is now dirty
    QVERIFY2(!undoStack->isClean(), "Undo stack should be dirty after circuit change");

    // Flush the debounced autosave write before checking Settings.
    workspace.flushPendingAutosave();

    QStringList autosavesAfter = Settings::autosaveFiles();
    QVERIFY2(!autosavesAfter.isEmpty(), "Autosave should be triggered when circuit changes");
}

void TestWorkspace::testAutosaveSkippedWhenClean()
{
    // WorkSpace::autosave() explicitly checks undoStack->isClean(): when clean, it deletes any
    // leftover autosave file/Settings entry instead of writing a new one. Drive the undo stack
    // back to clean (via undo(), which itself calls setCircuitUpdateRequired() and so restarts
    // the debounce timer) and verify the previously-written autosave entry gets removed.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *andGate = ElementFactory::buildElement(ElementType::And);
    undoStack->push(new AddItemsCommand({andGate}, scene));
    workspace.flushPendingAutosave();
    QVERIFY2(!Settings::autosaveFiles().isEmpty(), "Precondition: adding the element must have written an autosave entry");

    undoStack->undo();
    QVERIFY2(undoStack->isClean(), "Undo stack should be back in clean state after undo()");
    workspace.flushPendingAutosave();

    QVERIFY2(Settings::autosaveFiles().isEmpty(), "A clean undo stack must have its autosave entry removed, not skipped silently while stale");
}

void TestWorkspace::testAutosaveUpdatesSettings()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    QStringList autosaveBefore = Settings::autosaveFiles();

    QList<QGraphicsItem *> items;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    items.append(led);
    AddItemsCommand *cmd = new AddItemsCommand(items, scene);
    scene->undoStack()->push(cmd);
    workspace.flushPendingAutosave();

    QStringList autosaveAfter = Settings::autosaveFiles();
    QVERIFY2(autosaveAfter.size() > autosaveBefore.size(),
            "Adding element should trigger autosave and update settings");
}

void TestWorkspace::testAutosaveAfterElementAdd()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Clear autosave settings before test
    Settings::setAutosaveFiles({});

    // Add an element to make the circuit dirty and trigger autosave
    QList<QGraphicsItem *> items;
    items.append(ElementFactory::buildElement(ElementType::Led));
    undoStack->push(new AddItemsCommand(items, scene));
    workspace.flushPendingAutosave();

    // Verify undo stack is dirty
    QVERIFY2(!undoStack->isClean(), "Undo stack should be dirty after circuit change");

    // After autosave should have been triggered, Settings should have autosave entry
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "Adding an element should trigger autosave and update settings");
}

void TestWorkspace::testAutosaveAfterElementModify()
{
    // A bare QUndoCommand's no-op redo() never calls Scene::setCircuitUpdateRequired() (only
    // real commands do -- see testAutosaveTriggersOnCircuitChange's regression note), so a
    // real modification command (RotateCommand) is needed to actually exercise autosave.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    undoStack->push(new AddItemsCommand({led}, scene));
    workspace.flushPendingAutosave();

    Settings::setAutosaveFiles({});
    undoStack->push(new RotateCommand({led}, 90, scene));
    workspace.flushPendingAutosave();

    QVERIFY2(!undoStack->isClean(), "Undo stack should be dirty after circuit change");
    QVERIFY2(!Settings::autosaveFiles().isEmpty(), "Modifying an element should trigger autosave and update settings");
}

void TestWorkspace::testAutosaveAfterElementDelete()
{
    // Same bare-QUndoCommand gap as testAutosaveAfterElementModify -- use a real
    // DeleteItemsCommand so autosave is actually exercised.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    undoStack->push(new AddItemsCommand({led}, scene));
    workspace.flushPendingAutosave();

    Settings::setAutosaveFiles({});
    undoStack->push(new DeleteItemsCommand({led}, scene));
    workspace.flushPendingAutosave();

    QVERIFY2(!undoStack->isClean(), "Undo stack should be dirty after circuit change");
    QVERIFY2(!Settings::autosaveFiles().isEmpty(), "Deleting an element should trigger autosave and update settings");
}

void TestWorkspace::testAutosaveSignalEmitted()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    // Create a spy for the fileChanged signal
    QSignalSpy fileSpy(&workspace, &WorkSpace::fileChanged);

    // Add element to trigger changes via undo stack (which triggers autosave)
    QList<QGraphicsItem *> items;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    items.append(led);
    AddItemsCommand *cmd = new AddItemsCommand(items, scene);
    scene->undoStack()->push(cmd);

    // Wait for signal (max 5 seconds, checking every 100ms)
    bool signalEmitted = fileSpy.wait(2000);

    // Verify that the signal was emitted at least once when autosave occurs
    QVERIFY2(signalEmitted || !fileSpy.isEmpty(),
            "fileChanged signal should be emitted when circuit is modified and autosave triggered");
}

void TestWorkspace::testMultipleAutosavesUpdateSettings()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    // Clear settings before test
    Settings::setAutosaveFiles({});

    // Workspace destruction discards its own autosave entry (mirroring the
    // pre-debounce QTemporaryFile semantics), so check Settings while each
    // workspace is still alive.
    WorkSpace workspace1;
    {
        Scene *scene = workspace1.scene();
        QList<QGraphicsItem *> items;
        auto *led = ElementFactory::buildElement(ElementType::Led);
        items.append(led);
        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace1.flushPendingAutosave();
    }

    QStringList autosavedAfterFirst = Settings::autosaveFiles();
    QVERIFY2(!autosavedAfterFirst.isEmpty(),
            "Settings should record autosave files after circuit changes");

    WorkSpace workspace2;
    {
        Scene *scene = workspace2.scene();
        QList<QGraphicsItem *> items;
        auto *and1 = ElementFactory::buildElement(ElementType::And);
        items.append(and1);
        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace2.flushPendingAutosave();
    }

    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(autosaves.size() >= 2,
            "Settings should record at least two autosave files (one per workspace)");
}

// ============================================================
// Autosave File Naming Tests
// ============================================================

void TestWorkspace::testAutosaveFileCreatedInAppData()
{
    // Regression: a bare QUndoCommand's no-op redo() never calls
    // Scene::setCircuitUpdateRequired() (only real commands like AddItemsCommand do), so
    // autosave was never triggered; and without flushPendingAutosave(), the 500ms debounce
    // means Settings::autosaveFiles() would still be empty even with a real command — the
    // loop below never executed and the test passed vacuously without checking anything.
    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // For new (unsaved) project, autosave should be in AppData/autosaves
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
    undoStack->push(new AddItemsCommand(items, scene));
    workspace.flushPendingAutosave();

    // Get the autosave files list from Settings
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "Circuit change should produce an autosave entry");

    // For new (unsaved) project, autosave should be in AppData/autosaves directory (matching
    // WorkSpace::setAutosaveFileName()'s own path construction) -- every autosave entry ends
    // with .panda regardless of directory, so that half alone can't distinguish a correct
    // AppData path from a wrong one.
    const QString appDataAutosaveDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/autosaves";
    for (const QString &autosave : std::as_const(autosaves)) {
        QVERIFY2(!autosave.isEmpty(), "Autosave entry should not be empty");
        QVERIFY2(QFileInfo(autosave).absolutePath() == QFileInfo(appDataAutosaveDir).absoluteFilePath(),
                 qPrintable(QString("Autosave path should be under the AppData autosaves directory: %1").arg(autosave)));
    }
}

void TestWorkspace::testAutosaveFileNameFormatNewProject()
{
    // New project: `.XXXXXX.panda` format
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Mark undo stack as dirty to test autosave file naming (real command — a bare
    // QUndoCommand's no-op redo() never calls Scene::setCircuitUpdateRequired())
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
    undoStack->push(new AddItemsCommand(items, scene));
    workspace.flushPendingAutosave();

    // Get autosave files
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "Circuit change should produce an autosave entry");

    // For new projects, autosave filename should follow .XXXXXX.panda pattern
    for (const QString &autosave : std::as_const(autosaves)) {
        // All autosave entries should be non-empty
        QVERIFY2(!autosave.isEmpty(), "Autosave entry should not be empty");
        // Check for .panda extension
        QVERIFY2(autosave.endsWith(".panda"),
                 qPrintable(QString("Autosave should end with .panda: %1").arg(autosave)));
    }
}

void TestWorkspace::testAutosaveFileNameFormatSavedProject()
{
    // Verify that a saved project file can be properly saved and loaded
    // The file should be a valid .panda file with correct content
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    QString testFile = tempDir.filePath("test_circuit.panda");

    // Create and populate workspace
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    QVERIFY2(scene != nullptr, "Failed to create workspace scene");

    auto *led = ElementFactory::buildElement(ElementType::Led);
    QVERIFY2(led != nullptr, "Failed to create LED element");
    scene->addItem(led);

    // Save the workspace to file - must succeed or test fails
    try {
        workspace.save(testFile);
    } catch (const Pandaception &ex) {
        QFAIL(qPrintable(QString("Failed to save workspace: %1").arg(ex.what())));
    } catch (const std::exception &ex) {
        QFAIL(qPrintable(QString("Unexpected exception during save: %1").arg(ex.what())));
    }

    // Verify file was created
    QVERIFY2(QFile::exists(testFile), qPrintable(QString("Save file should exist at: %1").arg(testFile)));

    // Verify file has content (minimum header size for valid .panda file)
    QFileInfo fileInfo(testFile);
    QVERIFY2(fileInfo.size() > 100, qPrintable(QString("Saved file should have content, got %1 bytes").arg(fileInfo.size())));

    // Verify file can be loaded back (round-trip test)
    WorkSpace workspace2;
    try {
        workspace2.load(testFile);
    } catch (const Pandaception &ex) {
        QFAIL(qPrintable(QString("Failed to load saved workspace: %1").arg(ex.what())));
    }

    // Verify loaded scene has the LED element we saved
    Scene *loadedScene = workspace2.scene();
    QVERIFY2(loadedScene != nullptr, "Failed to load scene from file");

    // Count LED elements in loaded scene
    int ledCount = 0;
    const auto items = loadedScene->items();
    for (auto *item : std::as_const(items)) {
        if (auto *element = qgraphicsitem_cast<Element *>(item);
            element && (element->elementType() == ElementType::Led)) {
            ledCount++;
        }
    }
    QCOMPARE(ledCount, 1);  // Should have exactly the LED we added
}

void TestWorkspace::testAutosaveFileRandomSuffixGeneration()
{
    // Verify that different workspaces create autosave files with different random suffixes
    // This prevents collisions when multiple projects are unsaved

    Settings::setAutosaveFiles({});

    // Create first workspace with actual element
    QString autosave1;
    {
        WorkSpace workspace1;
        Scene *scene = workspace1.scene();

        // Create and add an actual element to trigger autosave properly
        auto *led = ElementFactory::buildElement(ElementType::Led);
        QList<QGraphicsItem *> items;
        items.append(led);

        // Use proper command that triggers circuit update
        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace1.flushPendingAutosave();

        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "First workspace should create autosave file in settings");

        autosave1 = autosaves.first();
        QVERIFY2(!autosave1.isEmpty(), "First autosave filename should not be empty");
        QVERIFY2(autosave1.endsWith(".panda"),
                qPrintable(QString("Autosave should have .panda extension: %1").arg(autosave1)));

        QVERIFY2(QFile::exists(autosave1),
                qPrintable(QString("First autosave file should exist: %1").arg(autosave1)));
        QFileInfo info(autosave1);
        QVERIFY2(info.size() > 100, qPrintable(QString("Autosave should have content (%1 bytes)").arg(info.size())));
    }

    // Create second workspace with actual element
    QString autosave2;
    {
        WorkSpace workspace2;
        Scene *scene = workspace2.scene();

        // Create and add an actual element
        auto *led = ElementFactory::buildElement(ElementType::Led);
        QList<QGraphicsItem *> items;
        items.append(led);

        // Use proper command that triggers circuit update
        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace2.flushPendingAutosave();

        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "Second workspace should have autosave files");

        // Get the latest autosave (if multiple exist)
        autosave2 = autosaves.size() >= 2 ? autosaves.last() : autosaves.first();
        QVERIFY2(!autosave2.isEmpty(), "Second autosave filename should not be empty");
        QVERIFY2(autosave2.endsWith(".panda"),
                qPrintable(QString("Autosave should have .panda extension: %1").arg(autosave2)));

        QVERIFY2(QFile::exists(autosave2),
                qPrintable(QString("Second autosave file should exist: %1").arg(autosave2)));
    }

    // Verify the two autosaves are different (random suffix generation working)
    QVERIFY2(autosave1 != autosave2,
            qPrintable(QString("Different workspaces must have different autosave files.\n  File 1: %1\n  File 2: %2")
                      .arg(autosave1, autosave2)));

    // Verify the random suffix (XXXXXX part) is different
    // Extract just the random part from filenames like ".Ebcfrq.panda"
    QString base1 = QFileInfo(autosave1).completeBaseName();  // Gets "Ebcfrq.panda" or ".Ebcfrq"
    QString base2 = QFileInfo(autosave2).completeBaseName();

    QVERIFY2(base1 != base2,
            qPrintable(QString("Autosave basenames must differ (random suffixes).\n  File 1: %1\n  File 2: %2")
                      .arg(autosave1, autosave2)));
}

void TestWorkspace::testAutosavePathCreatedIfNotExists()
{
    // Verify that autosave directory and files are created when circuit is modified

    Settings::setAutosaveFiles({});

    // Create and modify workspace to trigger autosave
    {
        WorkSpace workspace;
        Scene *scene = workspace.scene();
        QVERIFY2(scene != nullptr, "Failed to create workspace scene");

        // Add an element using proper command to trigger autosave
        auto *led = ElementFactory::buildElement(ElementType::Led);
        QList<QGraphicsItem *> items;
        items.append(led);

        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace.flushPendingAutosave();

        // Verify autosave was triggered (check BEFORE workspace destruction)
        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "Modification should trigger autosave");

        const QString &autosaveFile = autosaves.first();
        QVERIFY2(!autosaveFile.isEmpty(), "Autosave filename should not be empty");

        // File must exist (check inside block while workspace still alive)
        QVERIFY2(QFile::exists(autosaveFile),
                qPrintable(QString("Autosave file must exist: %1").arg(autosaveFile)));

        // File must have content
        QFileInfo info(autosaveFile);
        QVERIFY2(info.size() > 100,
                qPrintable(QString("Autosave should have content (%1 bytes)").arg(info.size())));
    }

    // After workspace destroyed, verify file is still accessible in a new workspace
    // (Note: autosave file may be deleted by workspace destructor, but that's OK)
    // The key assertion above verified that autosave CREATED the file successfully
}

void TestWorkspace::testAutosaveFileExtensionCorrect()
{
    // Verify that all autosave files use the correct .panda extension
    Settings::setAutosaveFiles({});

    // Create workspace and trigger autosave with actual modification
    {
        WorkSpace workspace;
        Scene *scene = workspace.scene();
        QVERIFY2(scene != nullptr, "Failed to create workspace scene");

        // Add element using proper command
        auto *andGate = ElementFactory::buildElement(ElementType::And);
        QList<QGraphicsItem *> items;
        items.append(andGate);

        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);
        workspace.flushPendingAutosave();

        // Verify autosave was triggered (check BEFORE workspace destruction)
        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "Autosave should be triggered by element addition");

        // Verify ALL autosave files have correct extension and valid content
        // (Check while workspace still exists - QTemporaryFile may be auto-deleted on destruction)
        for (const QString &autosaveFile : std::as_const(autosaves)) {
            QVERIFY2(!autosaveFile.isEmpty(), "Autosave filename should not be empty");

            // CRITICAL ASSERTION: all autosave entries must end with .panda extension
            QVERIFY2(autosaveFile.endsWith(".panda"),
                    qPrintable(QString("FAIL: Autosave file must end with .panda: %1").arg(autosaveFile)));

            // File must exist on disk
            QVERIFY2(QFile::exists(autosaveFile),
                    qPrintable(QString("Autosave file must exist: %1").arg(autosaveFile)));

            // Verify file has content beyond the bare header (magic + version =
            // 16 bytes). The exact size is format-dependent — a one-element
            // circuit in the slim compressed format is only ~66 bytes — and the
            // loadability round-trip below is the real content check.
            QFileInfo info(autosaveFile);
            QVERIFY2(info.size() > 16,
                    qPrintable(QString("Autosave file must have content (%1 bytes): %2")
                              .arg(info.size()).arg(autosaveFile)));

            // Verify file is valid and loadable (round-trip test)
            WorkSpace workspace2;
            try {
                workspace2.load(autosaveFile);
            } catch (const Pandaception &ex) {
                QFAIL(qPrintable(QString("FAIL: Autosave file should be loadable: %1\nError: %2")
                                .arg(autosaveFile, ex.what())));
            }

            // Verify loaded file contains elements
            Scene *loadedScene = workspace2.scene();
            QVERIFY2(loadedScene != nullptr, "Loaded workspace should have valid scene");
            QVERIFY2(!loadedScene->items().isEmpty(), "Loaded workspace should contain elements");
        }
    }
}

void TestWorkspace::testAutosaveInCurrentDirForSavedProject()
{
    // A saved project's autosave should land next to its .panda file, not in the AppData
    // autosaves directory (that's testAutosaveInAppDataForNewProject's case, for a project
    // with no file yet).
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    const QString testFile = tempDir.filePath("circuit.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->addItem(led);

    // Real save (sets the workspace's own file location), not the raw stream helper.
    QCOMPARE(workspace.save(testFile), WorkSpace::SaveOutcome::Saved);
    QVERIFY2(QFile::exists(testFile), "Save must have written the project file");

    scene->undoStack()->push(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
    workspace.flushPendingAutosave();

    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "A dirtied saved project should still produce an autosave entry");

    const QString &autosavePath = autosaves.first();
    QVERIFY2(QFile::exists(autosavePath), qPrintable(QStringLiteral("Autosave file should exist: %1").arg(autosavePath)));
    QCOMPARE(QFileInfo(autosavePath).absolutePath(), QFileInfo(testFile).absolutePath());
}

void TestWorkspace::testAutosaveInAppDataForNewProject()
{
    // New (unsaved) project autosave should be in AppData directory
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    QVERIFY2(scene != nullptr, "Failed to create workspace scene");

    // Trigger autosave by modifying circuit
    QList<QGraphicsItem *> items;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    items.append(led);
    AddItemsCommand *cmd = new AddItemsCommand(items, scene);
    scene->undoStack()->push(cmd);
    workspace.flushPendingAutosave();

    // For new (unsaved) project, autosave should be in AppData/autosaves or similar location
    // The path should NOT be in the currentDir for a new project
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "New project should create autosave file");

    const QString &autosavePath = autosaves.first();
    QVERIFY2(QFile::exists(autosavePath),
            qPrintable(QString("Autosave file should exist: %1").arg(autosavePath)));
}

void TestWorkspace::testAutosaveFileTemplatePattern()
{
    // Test that autosave template follows correct pattern (.XXXXX.panda)
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    QList<QGraphicsItem *> items{ElementFactory::buildElement(ElementType::And)};
    scene->undoStack()->push(new AddItemsCommand(items, scene));
    workspace.flushPendingAutosave();

    // Check autosave pattern
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "Circuit change should produce an autosave entry");

    for (const QString &autosave : std::as_const(autosaves)) {
        // All entries should be non-empty
        QVERIFY2(!autosave.isEmpty(), "Autosave entry should not be empty");
        // Should end with .panda extension
        QVERIFY2(autosave.endsWith(".panda"),
                 qPrintable(QString("Autosave should end with .panda: %1").arg(autosave)));
        // Should contain .XXXXX pattern (hidden file with dots)
        QFileInfo info(autosave);
        QVERIFY2(info.fileName().startsWith("."),
                 qPrintable(QString("Autosave filename should start with dot: %1").arg(info.fileName())));
    }
}

void TestWorkspace::testMultipleAutosaveFilesNonConflicting()
{
    // Multiple autosave files shouldn't have identical names.
    // Regression: without flushPendingAutosave(), the 500ms debounce meant both autosave
    // lists were still empty here, and the final comparison was itself guarded behind an
    // "if both are non-empty" check — so the test never actually verified anything.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    QString autosave1;
    {
        WorkSpace ws1;
        QList<QGraphicsItem *> items1{ElementFactory::buildElement(ElementType::And)};
        ws1.scene()->undoStack()->push(new AddItemsCommand(items1, ws1.scene()));
        ws1.flushPendingAutosave();

        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "First workspace should produce an autosave entry");
        autosave1 = autosaves.first();
    }

    QString autosave2;
    {
        WorkSpace ws2;
        QList<QGraphicsItem *> items2{ElementFactory::buildElement(ElementType::Or)};
        ws2.scene()->undoStack()->push(new AddItemsCommand(items2, ws2.scene()));
        ws2.flushPendingAutosave();

        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.isEmpty(), "Second workspace should produce an autosave entry");
        autosave2 = (autosaves.size() >= 2) ? autosaves.last() : autosaves.first();
    }

    QVERIFY2(!autosave1.isEmpty() && !autosave2.isEmpty(), "Both autosave paths must be captured");
    QVERIFY2(autosave1 != autosave2, "Different workspaces should have different autosave files");
}

void TestWorkspace::testAutosaveFilePermissions()
{
    // Autosave files should have correct permissions (readable/writable by owner)
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    QVERIFY2(scene != nullptr, "Failed to create workspace scene");

    // Trigger autosave
    QList<QGraphicsItem *> items;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    items.append(led);
    AddItemsCommand *cmd = new AddItemsCommand(items, scene);
    scene->undoStack()->push(cmd);
    workspace.flushPendingAutosave();

    // Check autosave file permissions
    QStringList autosaves = Settings::autosaveFiles();
    QVERIFY2(!autosaves.isEmpty(), "Workspace should create autosave file");

    const QString &autosavePath = autosaves.first();
    QVERIFY2(QFile::exists(autosavePath),
            qPrintable(QString("Autosave file should exist: %1").arg(autosavePath)));

    // Verify file is readable
    QFileInfo fileInfo(autosavePath);
    QVERIFY2(fileInfo.isReadable(), "Autosave file should be readable");
    QVERIFY2(fileInfo.isWritable(), "Autosave file should be writable");
}

// ============================================================
// Autosave Cleanup Tests
// ============================================================

void TestWorkspace::testAutosaveDeletedOnExplicitSave()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    QString saveFile = tempDir.filePath("test.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *undoStack = scene->undoStack();

    // Make undoStack dirty via command
    undoStack->push(new QUndoCommand("Add element"));
    QVERIFY2(!undoStack->isClean(), "Undo stack should be dirty after circuit change");

    // Save the file
    try {
        workspace.save(saveFile);
        // After save, undoStack should be clean
        QVERIFY2(undoStack->isClean(), "Undo stack should be in clean state");

        // Verify file was actually created
        QFileInfo fileInfo(saveFile);
        QVERIFY2(fileInfo.exists(), "Expected autosave file should exist");
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save file: %1").arg(e.what())));
    }
}

void TestWorkspace::testAutosaveRemovedFromSettingsOnSave()
{
    // scene->addItem() alone never dirties the undo stack (only real commands do), and a loose
    // <= comparison on the count would pass even if no autosave existed on either side of the
    // save -- neither actually exercises "removed on save". Push a real command and flush
    // first so there is a genuine tracked autosave entry to remove.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    QString saveFile = tempDir.filePath("test.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->undoStack()->push(new AddItemsCommand({led}, scene));
    workspace.flushPendingAutosave();

    QStringList autosavesBefore = Settings::autosaveFiles();
    QVERIFY2(!autosavesBefore.isEmpty(), "Precondition: dirtying the project must have written an autosave entry");
    const QString trackedAutosave = autosavesBefore.first();

    try {
        workspace.save(saveFile);

        QStringList autosavesAfter = Settings::autosaveFiles();
        QVERIFY2(!autosavesAfter.contains(trackedAutosave),
                 "The previously-tracked autosave entry must be removed after an explicit save");
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save file: %1").arg(e.what())));
    }
}

void TestWorkspace::testRecoveredFileRemovedFromSettings()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    QString recoveryFile = tempDir.filePath("recovery.panda");

    // Create a test recovery file with actual content
    {
        WorkSpace workspace;
        Scene *scene = workspace.scene();

        auto *led = ElementFactory::buildElement(ElementType::Led);
        QList<QGraphicsItem *> items;
        items.append(led);
        AddItemsCommand *cmd = new AddItemsCommand(items, scene);
        scene->undoStack()->push(cmd);

        // Save as recovery file
        try {
            workspace.save(recoveryFile);
        } catch (const Pandaception &e) {
            QFAIL(qPrintable(QString("Failed to save recovery file: %1").arg(e.what())));
        }
    }

    // Now load and re-save the recovery file
    {
        WorkSpace workspace;
        try {
            workspace.load(recoveryFile);

            // Re-save to different location (not as autosave)
            QString newFile = tempDir.filePath("saved.panda");
            workspace.save(newFile);

            // After re-saving, the original recovery file should be removed or not listed in autosaves
            // The new file should be loaded and saved, establishing a new save point
            QFileInfo newFileInfo(newFile);
            QVERIFY2(newFileInfo.exists(), "New saved file should exist after save");

            // Verify workspace now has the new file as its current file
            QFileInfo currentFile = workspace.fileInfo();
            QVERIFY2(currentFile.absolutePath() == newFileInfo.absolutePath() ||
                    currentFile.fileName() == newFileInfo.fileName(),
                    "WorkSpace should have the newly saved file as current file");
        } catch (const Pandaception &e) {
            QFAIL(qPrintable(QString("Failed to load and save recovery file: %1").arg(e.what())));
        }
    }
}

void TestWorkspace::testAutosaveCleanupAfterSaveAs()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    QString file1 = tempDir.filePath("file1.panda");
    QString file2 = tempDir.filePath("file2.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->addItem(led);

    try {
        // Save to first file
        workspace.save(file1);
        QVERIFY2(scene->undoStack()->isClean(), "Undo stack should be in clean state");

        // Modify and save to second file
        auto *led2 = ElementFactory::buildElement(ElementType::Led);
        scene->addItem(led2);

        workspace.save(file2);
        QVERIFY2(scene->undoStack()->isClean(), "Undo stack should be in clean state");
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save files: %1").arg(e.what())));
    }
}

void TestWorkspace::testAutosaveListCorrectAfterCleanup()
{
    // A real save must remove this workspace's own previously-tracked autosave entry (see
    // WorkSpace::save()'s "Clean up this workspace's own tracked autosave file now that it has
    // a real save" comment) -- exercise that by actually creating an autosave entry first.
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    QString saveFile = tempDir.filePath("test.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->undoStack()->push(new AddItemsCommand({led}, scene));
    workspace.flushPendingAutosave();

    const QStringList autosavesBeforeSave = Settings::autosaveFiles();
    QVERIFY2(!autosavesBeforeSave.isEmpty(), "Precondition: dirtying the project must have written an autosave entry");
    const QString trackedAutosave = autosavesBeforeSave.first();

    try {
        workspace.save(saveFile);

        QStringList autosaves = Settings::autosaveFiles();
        QVERIFY2(!autosaves.contains(trackedAutosave),
                 "A real save must remove this workspace's previously-tracked autosave entry");
        QVERIFY2(!QFile::exists(trackedAutosave), "A real save must delete the leftover autosave file, not just its Settings entry");
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save file: %1").arg(e.what())));
    }
}

void TestWorkspace::testMultipleAutosavesCleanedUp()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    QString file1 = tempDir.filePath("file1.panda");
    QString file2 = tempDir.filePath("file2.panda");

    WorkSpace ws1;
    WorkSpace ws2;

    auto *led1 = ElementFactory::buildElement(ElementType::Led);
    auto *led2 = ElementFactory::buildElement(ElementType::Led);

    ws1.scene()->addItem(led1);
    ws2.scene()->addItem(led2);

    try {
        ws1.save(file1);
        ws2.save(file2);

        // Both should be cleaned
        QVERIFY(ws1.scene()->undoStack()->isClean());
        QVERIFY(ws2.scene()->undoStack()->isClean());
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save files: %1").arg(e.what())));
    }
}

void TestWorkspace::testAutosaveCleanupWithEmptySettings()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    Settings::setAutosaveFiles({});

    QString saveFile = tempDir.filePath("test.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    // Trigger autosave first by modifying circuit
    QList<QGraphicsItem *> items;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    items.append(led);
    AddItemsCommand *cmd = new AddItemsCommand(items, scene);
    scene->undoStack()->push(cmd);

    QStringList autosavesBefore = Settings::autosaveFiles();

    try {
        // Save explicitly to proper file
        workspace.save(saveFile);

        // After explicit save, autosaves should be cleaned/managed
        // The saved file should now be the current file (not autosave)
        QStringList autosavesAfter = Settings::autosaveFiles();
        // After explicit save, autosaves should be cleared
        QVERIFY2(autosavesAfter.size() <= autosavesBefore.size(),
                "Autosave files should be cleaned after explicit save");

        // Verify settings are properly maintained
        QVERIFY2(workspace.fileInfo().filePath() == saveFile,
                "Saved file should become the workspace's current file");
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save file: %1").arg(e.what())));
    }
}

// ============================================================
// File Operation Edge Cases
// ============================================================

void TestWorkspace::testLoadNonExistentFileThrows()
{
    WorkSpace workspace;

    QString nonExistentFile = "/this/path/does/not/exist/file.panda";

    try {
        workspace.load(nonExistentFile);
        QFAIL("Should have thrown exception for non-existent file");
    } catch (const Pandaception &e) {
        QVERIFY2(QString::fromStdString(e.what()).contains("does not exist", Qt::CaseInsensitive),
            "Exception message should indicate file does not exist");
    } catch (...) {
        QFAIL("Caught wrong exception type");
    }
}

void TestWorkspace::testSaveToInvalidPathThrows()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->addItem(led);

    // Use a path that definitely cannot be created (read-only filesystem path)
    QString invalidPath = "/root/definitely/invalid/path/that/cannot/be/created/file.panda";

    bool exceptionThrown = false;
    try {
        workspace.save(invalidPath);
        // If we get here without exception, the save failed silently (which is also a failure)
        QFAIL("save() should either throw an exception or fail gracefully for invalid path");
    } catch (const Pandaception &) {
        // Expected - invalid path should cause exception
        exceptionThrown = true;
    }

    QVERIFY2(exceptionThrown, "Saving to invalid path should throw Pandaception");
}

void TestWorkspace::testSaveEmptyCircuit()
{
    QTemporaryDir tempDir;
    QVERIFY2(tempDir.isValid(), "Temporary directory creation failed");

    QString saveFile = tempDir.filePath("empty.panda");

    WorkSpace workspace;

    // Don't add any elements - circuit is empty

    try {
        workspace.save(saveFile);

        QFileInfo fileInfo(saveFile);
        QVERIFY2(fileInfo.exists(), "Expected autosave file should exist");
        QVERIFY2(fileInfo.size() > 0, "Autosave file should contain data"); // Should have at least header
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Failed to save empty circuit: %1").arg(e.what())));
    }
}

void TestWorkspace::testAutosaveTruncatesOnShrinkB2()
{
    // Pre-fix the autosave was a QTemporaryFile opened ReadWrite without
    // Truncate. A circuit that shrank between writes left the previous
    // run's trailing bytes intact, and Serialization::deserialize either
    // parsed them as a "valid" element or threw the corruption signature
    // (D2/CR/FJ). QSaveFile commits via atomic rename and truncates as
    // part of the rename, so a shrunk circuit must produce a strictly
    // smaller autosave file.
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    Settings::setAutosaveFiles({});

    WorkSpace ws;

    // Big circuit — many elements. Capture the autosave size after the write.
    QList<QGraphicsItem *> bigItems;
    for (int i = 0; i < 25; ++i) {
        bigItems.append(ElementFactory::buildElement(ElementType::Led));
    }
    ws.scene()->undoStack()->push(new AddItemsCommand(bigItems, ws.scene()));
    ws.flushPendingAutosave();

    const QStringList autosavesBig = Settings::autosaveFiles();
    QVERIFY(!autosavesBig.isEmpty());
    const QString &autosavePath = autosavesBig.first();
    const qint64 sizeBig = QFileInfo(autosavePath).size();
    QVERIFY(sizeBig > 0);

    // Drop most of the elements to shrink the serialized payload.
    QList<QGraphicsItem *> toRemove;
    int kept = 0;
    for (auto *elm : ws.scene()->elements()) {
        if (kept >= 2) {
            toRemove.append(elm);
        } else {
            ++kept;
        }
    }
    QVERIFY(!toRemove.isEmpty());
    ws.scene()->undoStack()->push(new DeleteItemsCommand(toRemove, ws.scene()));
    ws.flushPendingAutosave();

    const qint64 sizeSmall = QFileInfo(autosavePath).size();
    QVERIFY2(sizeSmall < sizeBig,
             qPrintable(QString("Shrunk autosave (%1 bytes) must be smaller than "
                                "the prior write (%2 bytes) — pre-fix QTemporaryFile "
                                "left the trailing tail in place.").arg(sizeSmall).arg(sizeBig)));
}

void TestWorkspace::testFlushPendingAutosaveRunsImmediatelyB3()
{
    // The 500ms autosave debounce delays writes; flushPendingAutosave runs
    // the deferred handler synchronously. The B3 commit added it both for
    // tests and so the destructor and explicit Save flows don't drop a
    // pending autosave on the floor.
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    Settings::setAutosaveFiles({});

    WorkSpace ws;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    QList<QGraphicsItem *> items{led};
    ws.scene()->undoStack()->push(new AddItemsCommand(items, ws.scene()));

    // The push fires Scene::circuitHasChanged immediately, which only
    // schedules the debounce timer — Settings should not have updated yet.
    QCOMPARE(Settings::autosaveFiles().size(), 0);

    ws.flushPendingAutosave();

    // Now the autosave write happened.
    QVERIFY(!Settings::autosaveFiles().isEmpty());
}

void TestWorkspace::testFirstSaveCopiesExternalAppearanceFile()
{
    // A custom LED appearance picked before the project has ever been saved lives
    // somewhere unrelated to the eventual project folder. The first real "Save" must
    // copy it alongside the .panda file — otherwise ElementSerializer::save()'s
    // bare-filename reference can never be resolved again after a reload.
    QTemporaryDir sourceDir;
    QVERIFY2(sourceDir.isValid(), "Source temporary directory creation failed");
    const QString imagePath = sourceDir.filePath("custom_led.svg");
    QVERIFY(QFile::copy(":/Components/Output/Led/WhiteLed.svg", imagePath));

    QTemporaryDir projectDir;
    QVERIFY2(projectDir.isValid(), "Project temporary directory creation failed");
    const QString saveFile = projectDir.filePath("circuit.panda");

    WorkSpace workspace;
    Scene *scene = workspace.scene();

    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->addItem(led);
    led->setAppearance(false, imagePath);

    try {
        workspace.save(saveFile);
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("First save should not throw: %1").arg(e.what())));
    }

    const QString copiedImagePath = projectDir.filePath("custom_led.svg");
    QVERIFY2(QFile::exists(copiedImagePath),
             "Custom appearance file should be copied next to the project on its first save");

    // Reloading must resolve the now-bare-filename reference against the copy that
    // was just placed alongside it.
    WorkSpace reloaded;
    try {
        reloaded.load(saveFile);
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("Reloading the saved project should not throw: %1").arg(e.what())));
    }
}

void TestWorkspace::testSaveCopiesTheFilesInsideAnIC_data()
{
    QTest::addColumn<QString>("file");
    QTest::addColumn<bool>("embedded");

    QTest::newRow("file") << "inner.panda" << false;
    QTest::newRow("file, one IC deeper") << "outer.panda" << false;
    QTest::newRow("embedded") << "inner.panda" << true;
    QTest::newRow("embedded, one IC deeper") << "outer.panda" << true;
}

void TestWorkspace::testSaveCopiesTheFilesInsideAnIC()
{
    // A project saved in another folder takes along the pictures and sounds of its ICs' circuits, and opens there
    // when the first folder is gone
    QFETCH(QString, file);
    QFETCH(bool, embedded);

    QTemporaryDir projectDir;
    QVERIFY(projectDir.isValid());
    const QString saveFile = projectDir.filePath("circuit.panda");
    {
        QTemporaryDir sourceDir;
        QVERIFY(sourceDir.isValid());
        QVERIFY(!ICTestHelpers::writeCircuitsWithFilesInside(QDir(sourceDir.path())).isEmpty());

        WorkSpace workspace;
        auto *scene = workspace.scene();
        scene->setContextDir(sourceDir.path());
        auto *ic = new IC;
        scene->addItem(ic);
        if (embedded) {
            QFile source(sourceDir.filePath(file));
            QVERIFY(source.open(QIODevice::ReadOnly));
            const QByteArray blob = scene->icRegistry()->selfContainedBlob("circuit", source.readAll());
            ICTestHelpers::embedIC(ic, blob, "circuit", sourceDir.path(), scene->icRegistry());
        } else {
            ic->loadFile(sourceDir.filePath(file), sourceDir.path());
        }
        QCOMPARE(workspace.save(saveFile), WorkSpace::SaveOutcome::Saved);
    }

    QVERIFY2(QFile::exists(projectDir.filePath("picture.svg")), "the picture inside the IC was left out");
    QVERIFY2(QFile::exists(projectDir.filePath("sound.wav")), "the sound inside the IC was left out");

    WorkSpace reloaded;
    try {
        reloaded.load(saveFile);
    } catch (const Pandaception &e) {
        QFAIL(qPrintable(QString("the saved project does not open: %1").arg(e.what())));
    }
}

void TestWorkspace::testOpeningAFileWithAPictureThatIsGoneReportsIt()
{
    // An undo shows the slot's default in place of a picture that is gone, but opening a file reports it
    QTemporaryDir projectDir;
    QVERIFY(projectDir.isValid());
    const QString imagePath = projectDir.filePath("custom_led.svg");
    QVERIFY(QFile::copy(":/Components/Output/Led/WhiteLed.svg", imagePath));
    // The copy keeps the resource's read-only permissions, and Windows does not remove a read-only file
    QVERIFY(QFile::setPermissions(imagePath, QFileDevice::ReadOwner | QFileDevice::WriteOwner));
    const QString saveFile = projectDir.filePath("circuit.panda");

    {
        WorkSpace workspace;
        auto *led = ElementFactory::buildElement(ElementType::Led);
        workspace.scene()->addItem(led);
        led->setAppearance(false, imagePath);
        workspace.save(saveFile);
    }
    QVERIFY(QFile::remove(imagePath));

    WorkSpace reloaded;
    QString message;
    try {
        reloaded.load(saveFile);
    } catch (const Pandaception &e) {
        message = QString::fromUtf8(e.what());
    }
    QVERIFY2(message.contains("custom_led.svg") && message.contains("does not exist"), qPrintable(message));
}

void TestWorkspace::testOpeningAFileReportsAGonePictureOfASlotNotShown()
{
    // The buzzer is silent as the file opens, and what is gone is the picture it would show while it plays
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString picture = dir.filePath("ringing.png");
    const QString circuit = dir.filePath("bell.panda");
    QImage image(64, 64, QImage::Format_RGB32);
    image.fill(Qt::yellow);
    QVERIFY(image.save(picture));
    {
        WorkSpace saved;
        auto *buzzer = ElementFactory::buildElement(ElementType::Buzzer);
        buzzer->setAppearanceAt(1, picture);
        saved.scene()->addItem(buzzer);
        saved.save(circuit);
    }
    QVERIFY(QFile::remove(picture));

    QString report;
    WorkSpace opened;
    try {
        opened.load(circuit);
    } catch (const Pandaception &e) {
        report = e.what();
    }
    QVERIFY2(report.contains("ringing.png"), qPrintable(report));
}

void TestWorkspace::testOpeningAFileWithASoundThatIsGoneReportsIt()
{
    // An undo plays the default in place of a sound that is gone, but opening a file reports it
    QTemporaryDir projectDir;
    QVERIFY(projectDir.isValid());
    const QString sound = projectDir.filePath("custom.wav");
    QVERIFY(QFile::copy(AudioOutput::builtInSound, sound));
    const QString saveFile = projectDir.filePath("circuit.panda");

    {
        WorkSpace workspace;
        auto *audioBox = ElementFactory::buildElement(ElementType::AudioBox);
        workspace.scene()->addItem(audioBox);
        audioBox->setParam(ParamId::AudioFile, sound);
        QCOMPARE(workspace.save(saveFile), WorkSpace::SaveOutcome::Saved);
    }
    QFile::setPermissions(sound, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    QVERIFY(QFile::remove(sound));

    WorkSpace reloaded;
    QString message;
    try {
        reloaded.load(saveFile);
    } catch (const Pandaception &e) {
        message = QString::fromUtf8(e.what());
    }
    QVERIFY2(message.contains("custom.wav") && message.contains("does not exist"), qPrintable(message));
}
