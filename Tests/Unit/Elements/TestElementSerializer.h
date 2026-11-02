// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestElementSerializer : public QObject
{
    Q_OBJECT

private slots:
    // readPortList() truncated-stream guards
    void testLoadRefusesPortCountsAboveTheTypeMaximum();
    void testLoadRefusesDemuxInputsItsOutputsDoNotNeed();
    void testReadPortListCountReadFailureThrows();
    void testReadPortListEntryReadFailureThrows();

    // removePortFromMap()
    void testRemovePortFromMapErasesMatchingEntries();

    // loadOldFormat()'s pre-4.0.1 unused-priority field
    void testLoadOldFormatDrainsUnusedPriorityField();

    // readRecord()'s truncated-properties-map guard and appearance-index guard
    void testReadRecordPropertiesStreamErrorThrows();
    void testReadRecordAppearanceIndexOutOfRangeThrows();
    // Demux's record-level input count check (its readTrailer() reads the counts the record holds)
    void testReadRecordDemuxPortCountMismatchThrows();

    // loadInputPorts()/loadOutputPorts()'s implausible-count guards (old format)
    void testLoadInputPortsImplausibleCountThrows();
    void testLoadOutputPortsImplausibleCountThrows();

    // loadPixmapAppearanceNames()'s implausible-count and index-range guards, and the
    // successful (non-IC) apply path
    void testLoadPixmapAppearanceNamesImplausibleCountThrows();
    void testLoadPixmapAppearanceNamesIndexOutOfRangeThrows();
    void testLoadPixmapAppearanceNamesAppliesResolvedPath();

    // loadInputPort()/loadOutputPort() keep an existing IC pin's name; a saved name goes only to a port the load adds
    void testLoadInputOutputPortKeepsExistingIcPortNames();

    // Appearance slots saved by key, at the positions older versions read them by
    void testAFileSavesACustomSlotByKeyAtItsPosition();
    void testASnapshotSavesEverySlotByKey();
    void testAKeyedEntryIsReadByItsKey();
    void testAKeyNoSlotHasIsSkipped();
    void testAnOlderFilesPositionsReadAsTheSlotsTheyNamed();
    void testOlderAppearanceNamesReadAsTheSlotsTheyNamed();
    void testAppearancesSaveAgainByteForByte_data();
    void testAppearancesSaveAgainByteForByte();
};
