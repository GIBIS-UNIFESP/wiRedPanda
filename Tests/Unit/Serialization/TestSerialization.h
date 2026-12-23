// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <functional>

#include <QByteArray>
#include <QDataStream>
#include <QMap>
#include <QObject>
#include <QString>
#include <QTemporaryDir>
#include <QVariant>
#include <QVersionNumber>

#include "App/Core/Enums.h"

class WorkSpace;
class GraphicElement;

class TestSerialization : public QObject
{
    Q_OBJECT

private slots:
    // Lifecycle
    void init();

    // Basic round-trip tests
    void testSingleElementRoundTrip();
    void testMultipleElementsRoundTrip();
    void testConnectionPersistence();
    void testElementPropertiesPreserved_data();
    void testElementPropertiesPreserved();

    // Complex circuits
    void testComplexCircuitSaveLoad();
    void testICSerializationBasic();

    // File format
    void testFileFormatHeader();
    void testCompressedPayloadRoundTrip();
    void testLegacyUncompressedPayloadLoads();
    void testImplausibleCompressedSizeRejected();
    void testEmptyPayloadDeclaringASizeIsRefusedBeforeAllocating();
    void testAnElementOfATypeThisVersionDoesNotHaveIsRefused_data();
    void testAnElementOfATypeThisVersionDoesNotHaveIsRefused();
    void testCompressedPayloadMustFillItsDeclaredSize_data();
    void testCompressedPayloadMustFillItsDeclaredSize();
    void testCompressedPayloadRoundTrips();
    void testSlimFormatElidesDefaults();
    void testNonDefaultValuesRoundTrip();
    void testTriggerLoadsAsSaved_data();
    void testTriggerLoadsAsSaved();
    void testElementSnapshotUsesPandaStreamVersion();
    void testDolphinFilenamePreserved();
    void testSceneRectPreserved();

    // Error handling
    void testInvalidMagicHeader();
    void testCorruptedStream();

    // Property persistence
    void testRotationPreserved_data();
    void testRotationPreserved();
    void testLabelPreserved_data();
    void testLabelPreserved();
    void testInputSizePreserved();
    void testOutputSizePreserved();

    // Special cases
    void testEmptyCircuit();

    void testLargeCircuitWith100Elements();
    void testLargeCircuitWith500Elements();

    void testUnicodeInLabels();
    void testSpecialCharactersInLabels();
    void testExtendedAsciiCharacters();

    void testMissingRequiredAttributes();
    void testInvalidElementTypeInStream();
    void testNegativePositionValues();
    void testExtremelyLargeValues();
    void testNullElementHandling();

    void testOldVersionHeaderFormat();
    void testMissingVersionHeader();

    void testTruncatedFileRecovery();
    void testInvalidUTF8InLabels();
    void testPayloadEndingInsideAnElement();
    void testMultiGateChainSerialization();
    void testExtremelyLongLabels();
    void testStreamPositionValidation();
    void testConnectionSurvivesSaveLoadRoundTrip();
    void testMalformedConnectionData();
    void testMalformedEmbeddedICsRegistryRejected();

    // Wireless node serialization (4 tests)
    void testWirelessTxNodePreservedInScene();
    void testWirelessRxNodePreservedInScene();
    void testWirelessPairCircuit();
    void testWirelessNoneNodeInScene();

    // Versioned backup utility (Serialization::createVersionedBackup)
    void testVersionedBackupNamingPattern();    // backup name: basename.vX.Y.Z.ext
    void testVersionedBackupIsIdempotent();     // second call does not overwrite existing backup
    void testVersionedBackupPreservesOriginal();// original file content unchanged after backup
    void testVersionedBackupMultiVersions();    // different versions produce different backup files

    // File-copy utility (Serialization::copyPandaFile)
    void testCopyPandaFileCopiesNonPandaContent();          // non-panda content still gets copied, no recursion
    void testCopyPandaFileCopiesFileBackedDependency();     // a real fileBackedICs entry is also copied
    // Regression: D16 — circular fileBackedICs metadata must not infinite-recurse
    void testCopyPandaFileTerminatesOnCircularMetadata();
    // Regression: a long, non-cyclic chain of distinct fileBackedICs dependencies must be
    // rejected past a fixed nesting depth, not recurse until the call stack is exhausted.
    void testCopyPandaFileRejectsDeepDependencyChain();

    // Malformed .panda inputs, from Tests/Fuzz/regressions/ or built by the test, that once crashed the load or made it
    // allocate without bound. Each test reaches the check its input needs and requires that check's message, or what
    // the input loads as.
    void testFuzzRegressionCleanupUAF();
    void testFuzzRegressionICBlobShrink();
    void testFuzzRegressionUnboundedPortList();
    void testFuzzRegressionConnectionStreamMapOOM();
    void testFuzzRegressionICBoundaryOrphanConns();
    void testFuzzRegressionUnknownTypeIdMetadataOOM();
    void testFuzzRegressionElementStreamMapOOM();
    void testFuzzRegressionOldFormatV11Elements();
    void testFuzzRegressionOldFormatICSkinRef();
    void testFuzzRegressionDolphinFilenameOOM();
    void testFuzzRegressionPandaHeaderAppNameOOM();
    void testFuzzRegressionNonFinitePosition();
    void testFuzzRegressionNonFiniteRotation();

    // Regression: GraphicElementSerializer::loadTrigger() (old-format, version 1.9-4.0)
    // used raw, unbounded QKeySequence deserialization instead of the bounded reader
    // already used by the new-format path.
    void testReadBoundedKeySequenceRoundTrip();
    void testReadBoundedKeySequenceAcceptsMaxFourKeys();
    void testReadBoundedKeySequenceRejectsImplausibleCount();

    // Bounded-reader implausible-size/count guards not otherwise exercised
    void testReadVersionNumberRejectsImplausibleSegmentCount();
    void testReadBoundedByteArrayRejectsImplausibleLength();
    void testReadBoundedStringListRejectsImplausibleCount();
    void testReadBoundedBitArrayRejectsImplausibleNumBits();
    void testReadBoundedVariantTooShortForHeaderFallsBackToRawRead();
    void testReadBoundedVariantRejectsVariantListType();
    void testReadBoundedMetadataRejectsImplausibleCount();
    void testReadBoundedBlobMapRejectsTruncatedCount();

    // readPayload()'s compressed-size sanity guard
    void testReadPayloadRejectsTooShortCompressedPayload();

    // readPandaHeader()/readDolphinHeader()'s "no device" and malformed-legacy-header guards
    void testReadPandaHeaderNoDeviceThrows();
    void testReadPandaHeaderLegacyHeaderMissingVersionPartThrows();
    void testReadDolphinHeaderNoDeviceThrows();
    void testReadDolphinHeaderTruncatedLegacyHeaderThrows();
    void testReadDolphinHeaderWrongAppNameThrows();

    // deserialize()'s own truncation guards, for reads it makes directly (not delegated to a
    // sub-loader with its own check)
    void testDeserializeTruncatedTypeTagThrows();
    void testDeserializeTruncatedElementTypeThrows();
    void testDeserializeTruncatedOldFormatElementLoadThrows();

    // loadDolphinFileName()'s pre-3.2 "none" sentinel normalization
    void testLoadDolphinFileNameNormalizesNoneSentinelForOldVersions();

    // createVersionedBackup()'s copy-failure guard
    void testCreateVersionedBackupCopyFailureThrows();

    // readPreamble()'s own post-metadata stream-status check
    void testReadPreambleTruncatedMetadataThrows();

    // typeName() -- reached only via a qCDebug() argument, which the disabled-by-default
    // logging category never evaluates in tests; call it directly instead.
    void testTypeNameMapsKnownTypesAndDefaultsForUnknown();

    // copyPandaFile()'s error/early-return branches beyond what's already tested
    void testCopyPandaFileCopyFailureThrows();
    void testCopyPandaFileTruncatedLegacyHeaderIsSkipped();
    void testCopyPandaFileNonWiredPandaTextHeaderIsSkipped();
    void testCopyPandaFileCorruptButPlausibleHeaderIsSkipped();
    void testCopyPandaFileOldVersionWithoutMetadataSupportIsSkipped();

private:
    // Helper methods
    QByteArray saveToMemory(WorkSpace &workspace);
    void loadFromMemory(WorkSpace &workspace, const QByteArray &data);
    /// What loading \a data into \a workspace throws, or an empty string when it loads.
    QString loadErrorOf(WorkSpace &workspace, const QByteArray &data);
    void verifyElementEquality(GraphicElement *original, GraphicElement *loaded);

    /// A file in the current format: its header, then the metadata and what \a writeItems writes, compressed as one
    /// payload.
    static QByteArray currentFormatFile(const std::function<void(QDataStream &)> &writeItems,
                                        const QMap<QString, QVariant> &metadata = {});
    /// One element's record as a file's save writes it, with \a inputs and \a outputs ports.
    static void writeElement(QDataStream &stream, ElementType type, const QMap<QString, QVariant> &properties, int inputs,
                             int outputs);
    /// How many wires of \a workspace's scene lack a port at either end.
    static int wiresWithoutPorts(const WorkSpace &workspace);
    /// \a file with its embedded IC \a name's circuit replaced by \a blob, everything else as saved.
    static QByteArray withBlobReplaced(const QByteArray &file, const QString &name, const QByteArray &blob);

    QTemporaryDir m_tempDir;
};
