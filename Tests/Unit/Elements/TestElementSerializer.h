// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestElementSerializer : public QObject
{
    Q_OBJECT

private slots:
    // Port counts the element's type never has
    void testLoadRefusesPortCountsAboveTheTypeMaximum();
    void testLoadRefusesDemuxInputsItsOutputsDoNotNeed();

    // readPortList() truncated-stream guards
    void testReadPortListCountReadFailureThrows();
    void testReadPortListEntryReadFailureThrows();

    // removePortFromMap()
    void testRemovePortFromMapErasesMatchingEntries();

    // loadOldFormat()'s pre-4.0.1 unused-priority field
    void testLoadOldFormatDrainsUnusedPriorityField();

    // readRecord()'s truncated-properties-map guard and appearance-index guard
    void testReadRecordPropertiesStreamErrorThrows();
    void testReadRecordAppearanceIndexOutOfRangeThrows();
    void testReadRecordCutShortInATypesOwnFieldsThrows();
    // What readRecord() refuses changes nothing: a Demux's inputs, which its type checks, and the position
    void testReadRecordDemuxPortCountMismatchChangesNothing();
    void testLoadThatIsRefusedChangesNothing();

    // loadInputPorts()/loadOutputPorts()'s implausible-count guards (old format)
    void testLoadInputPortsImplausibleCountThrows();
    void testLoadOutputPortsImplausibleCountThrows();

    // loadPixmapAppearanceNames()'s implausible-count and index-range guards, and the
    // successful (non-IC) apply path
    void testLoadPixmapAppearanceNamesImplausibleCountThrows();
    void testLoadPixmapAppearanceNamesIndexOutOfRangeThrows();
    void testLoadPixmapAppearanceNamesAppliesResolvedPath();

    // loadInputPort()/loadOutputPort()'s IC-only rename-existing-port branch
    void testLoadInputOutputPortRenamesExistingIcPorts();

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
