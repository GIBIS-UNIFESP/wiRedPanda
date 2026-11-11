// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestAudioBox : public QObject
{
    Q_OBJECT

private slots:
    // Constructor tests
    void testConstructorInitialization();

    // Audio accessor tests
    void testAudioPath();
    void testAudioPathEmpty();

    // Audio configuration tests
    void testSetAudioWithQRCPath();
    void testAResourcePathIsNeverReportedAsAFileThatFailed();
    void testSetAudioWithEmptyPath();
    void testSetAudioWithValidPath();
    void testAudioPathPreservedAfterMultipleSets();

    // Serialization tests
    void testSaveAudioPath();
    void testLoadVersionOld();
    void testLoadVersionNew();
    void testLoadBeforeAudioExisted();
    void testLoadOldFormatBareAudioPath();

    // Path resolution (mechanics tested directly in Tests/Unit/Core/TestExternalFilePath.cpp;
    // these confirm AudioBox itself is wired to it correctly)
    void testSetAudioWithAbsolutePath();
    void testSetAudioWithNonExistentPathKeepsItAndPlaysTheDefault();
    void testLoadResolvesBareFilenameAgainstContextDir();
    void testLoadResolvesForeignPathViaBareFilenameFallback();
    void testSaveStoresFilenameOnlyInProjectDir();

    // UpdateCommand undo/redo round-trip
    void testUpdateCommandUndoRedoPreservesFullAudioPath();

    /// Plays on Active only; its picture shows Unknown and Error by a mark, as an LED's (plan 5, §2.16).
    void testPlaysOnActiveOnlyAndMarksUnknownAndError();
};
