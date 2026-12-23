// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief A structure-aware libFuzzer mutator for .panda files, shared by the harnesses whose input is one.
 *
 * libFuzzer's byte-level mutations are too coarse for the .panda format: a random bit-flip almost always corrupts the
 * WPCF magic or a length field, so the reader refuses the input before any interesting code. PandaMutator::mutate()
 * applies one structure-aware operation per call so the corpus stays parseable while still reaching deep paths:
 *
 *   - patch_version:      switch the input to a known version
 *   - patch_map_key:      splice a known map key (UTF-16-BE with its length prefix)
 *   - patch_type_id:      splice a known QMetaType wire typeId
 *   - patch_element_type: splice a valid ElementType quint64
 *   - patch_header:       write the WPCF magic and a known version at byte 0
 *   - patch_item_type:    splice a GraphicElement or Connection type discriminator
 *   - patch_element_seq:  splice a whole 12-byte element header (type and ElementType)
 *   - patch_appearance_entry: splice an appearances-list entry with a skinName key
 *   - fallback:           libFuzzer's own mutation (LLVMFuzzerMutate), two of the ten draws
 *
 * A WPCF input whose header and payload decode is mutated in its body, the bytes after the header, decompressed when
 * the version compresses them (Rev100 and later), and written back compressed again: a mutation of the raw bytes
 * would land in zlib's stream and be refused before any structure. For such an input patch_version and patch_header
 * switch it to another version, the current ones included, compressing or decompressing its body to match; of the
 * fallback's two draws one mutates the body and one its raw bytes, so the decompression guards see corrupt streams.
 * Any other input is mutated as raw bytes, which is safe even when it does not parse: the mutator writes into
 * whatever slice it picked.
 */

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <random>
#include <vector>

#include <QByteArray>
#include <QDataStream>
#include <QIODevice>
#include <QVersionNumber>

#include "App/IO/Serialization.h"
#include "App/IO/VersionInfo.h"
#include "App/Versions.h"

// libFuzzer's own mutator, declared (not defined) here so the mutator can call it
extern "C" size_t LLVMFuzzerMutate(uint8_t *Data, size_t Size, size_t MaxSize);

namespace PandaMutator {

// ---- Known byte sequences for structure-aware mutation ----

// Version field of an old file: QList<int>{major,minor} = quint32(2) + quint32(maj) + quint32(min)
struct VersionPatch { uint8_t bytes[12]; };
inline constexpr VersionPatch kVersions[] = {
    {{0,0,0,2, 0,0,0,1, 0,0,0,1}},  // 1.1  (old format: hasClock)
    {{0,0,0,2, 0,0,0,1, 0,0,0,6}},  // 1.6  (old format: hasDisplay7Color)
    {{0,0,0,2, 0,0,0,2, 0,0,0,4}},  // 2.4  (old format: hasAudio)
    {{0,0,0,2, 0,0,0,3, 0,0,0,0}},  // 3.0  (old format: hasDolphinFilename)
    {{0,0,0,2, 0,0,0,3, 0,0,0,3}},  // 3.3  (old format: hasDolphinSentinelFix)
    {{0,0,0,2, 0,0,0,4, 0,0,0,0}},  // 4.0  (old format: just before QMap)
    {{0,0,0,2, 0,0,0,4, 0,0,0,1}},  // 4.1  (new format: first QMap version)
    {{0,0,0,2, 0,0,0,4, 0,0,0,4}},  // 4.4  (hasWirelessMode)
    {{0,0,0,2, 0,0,0,4, 0,0,0,7}},  // 4.7  (hasConnectionQMap)
    {{0,0,0,2, 0,0,0,5, 0,0,0,0}},  // 5.0
    {{0,0,0,2, 0,0,0,5, 0,0,0,1}},  // 5.1  (hasVersionedBlobRegistry)
};

// The versions a decoded input may be switched to: the old ones above, and the current ones, whose body encode()
// compresses
inline const QVersionNumber kDecodedVersions[] = {
    {1, 1}, {1, 6}, {2, 4}, {3, 0}, {3, 3}, {4, 0}, {4, 1}, {4, 4}, {4, 7}, {5, 0}, {5, 1},
    Versions::Rev100, Versions::Rev101,
};

// Item type discriminators (quint32 big-endian) for Serialization::deserialize() switch
// GraphicElement::Type = QGraphicsItem::UserType+3 = 65539 = 0x00010003
// Connection::Type  = QGraphicsItem::UserType+2 = 65538 = 0x00010002
inline constexpr uint8_t kItemTypes[][4] = {
    {0,1,0,3},  // GraphicElement::Type
    {0,1,0,2},  // Connection::Type
};

// Known QMetaType wire typeIds (4 bytes, big-endian) used in property maps
inline constexpr uint8_t kTypeIds[][4] = {
    {0,0,0, 1},   // Bool
    {0,0,0, 2},   // Int
    {0,0,0, 5},   // ULongLong
    {0,0,0, 6},   // Double
    {0,0,0,10},   // QString
    {0,0,0,11},   // QStringList
    {0,0,0,12},   // QByteArray
    {0,0,0,13},   // QBitArray
    {0,0,0,26},   // QPointF
    {0,0,0,75},   // QKeySequence (Qt_5_12 wire)
    {0,0,16,11},  // QKeySequence (Qt 6 native = 4107)
};

// Map keys as UTF-16-BE with quint32 byte-length prefix: {4-byte len}{utf16 bytes}
inline constexpr uint8_t kMapKeys[][40] = {
    // "pos"  (6 bytes of UTF-16)
    {0,0,0,6, 0,'p',0,'o',0,'s'},
    // "rotation"  (16 bytes)
    {0,0,0,16, 0,'r',0,'o',0,'t',0,'a',0,'t',0,'i',0,'o',0,'n'},
    // "label"  (10 bytes)
    {0,0,0,10, 0,'l',0,'a',0,'b',0,'e',0,'l'},
    // "trigger"  (14 bytes)
    {0,0,0,14, 0,'t',0,'r',0,'i',0,'g',0,'g',0,'e',0,'r'},
    // "isOn"  (8 bytes)
    {0,0,0,8, 0,'i',0,'s',0,'O',0,'n'},
    // "locked"  (12 bytes)
    {0,0,0,12, 0,'l',0,'o',0,'c',0,'k',0,'e',0,'d'},
    // "color"  (10 bytes)
    {0,0,0,10, 0,'c',0,'o',0,'l',0,'o',0,'r'},
    // "frequency"  (18 bytes)
    {0,0,0,18, 0,'f',0,'r',0,'e',0,'q',0,'u',0,'e',0,'n',0,'c',0,'y'},
    // "delay"  (10 bytes)
    {0,0,0,10, 0,'d',0,'e',0,'l',0,'a',0,'y'},
    // "name"  (8 bytes)
    {0,0,0,8, 0,'n',0,'a',0,'m',0,'e'},
    // "serialId"  (16 bytes)
    {0,0,0,16, 0,'s',0,'e',0,'r',0,'i',0,'a',0,'l',0,'I',0,'d'},
    // "skinName"  (16 bytes)
    {0,0,0,16, 0,'s',0,'k',0,'i',0,'n',0,'N',0,'a',0,'m',0,'e'},
    // "ptr"  (6 bytes)
    {0,0,0,6, 0,'p',0,'t',0,'r'},
    // "blobName"  (16 bytes)
    {0,0,0,16, 0,'b',0,'l',0,'o',0,'b',0,'N',0,'a',0,'m',0,'e'},
    // "startPortId"  (22 bytes)
    {0,0,0,22, 0,'s',0,'t',0,'a',0,'r',0,'t',0,'P',0,'o',0,'r',0,'t',0,'I',0,'d'},
    // "endPortId"  (18 bytes)
    {0,0,0,18, 0,'e',0,'n',0,'d',0,'P',0,'o',0,'r',0,'t',0,'I',0,'d'},
    // "flippedX"  (16 bytes)
    {0,0,0,16, 0,'f',0,'l',0,'i',0,'p',0,'p',0,'e',0,'d',0,'X'},
    // "flippedY"  (16 bytes)
    {0,0,0,16, 0,'f',0,'l',0,'i',0,'p',0,'p',0,'e',0,'d',0,'Y'},
    // "wirelessMode"  (24 bytes)
    {0,0,0,24, 0,'w',0,'i',0,'r',0,'e',0,'l',0,'e',0,'s',0,'s',0,'M',0,'o',0,'d',0,'e'},
    // "currentPort"  (22 bytes)
    {0,0,0,22, 0,'c',0,'u',0,'r',0,'r',0,'e',0,'n',0,'t',0,'P',0,'o',0,'r',0,'t'},
    // "audiobox"  (16 bytes)
    {0,0,0,16, 0,'a',0,'u',0,'d',0,'i',0,'o',0,'b',0,'o',0,'x'},
    // "volume"  (12 bytes)
    {0,0,0,12, 0,'v',0,'o',0,'l',0,'u',0,'m',0,'e'},
    // "key"  (6 bytes) — TruthTable output bit-array
    {0,0,0,6, 0,'k',0,'e',0,'y'},
    // "id"  (4 bytes) — a Rev101 element's id, from which its ports' serialIds derive
    {0,0,0,4, 0,'i',0,'d'},
    // "note"  (8 bytes) — a Buzzer's note name, read when there is no "frequency"
    {0,0,0,8, 0,'n',0,'o',0,'t',0,'e'},
    // "fileName"  (16 bytes) — an IC's file
    {0,0,0,16, 0,'f',0,'i',0,'l',0,'e',0,'N',0,'a',0,'m',0,'e'},
    // "embeddedICs"  (22 bytes) — the metadata's blob registry
    {0,0,0,22, 0,'e',0,'m',0,'b',0,'e',0,'d',0,'d',0,'e',0,'d',0,'I',0,'C',0,'s'},
    // "blobRegistry"  (24 bytes) — its older name
    {0,0,0,24, 0,'b',0,'l',0,'o',0,'b',0,'R',0,'e',0,'g',0,'i',0,'s',0,'t',0,'r',0,'y'},
    // "fileBackedICs"  (26 bytes)
    {0,0,0,26, 0,'f',0,'i',0,'l',0,'e',0,'B',0,'a',0,'c',0,'k',0,'e',0,'d',0,'I',0,'C',0,'s'},
    // "dolphinFileName"  (30 bytes)
    {0,0,0,30, 0,'d',0,'o',0,'l',0,'p',0,'h',0,'i',0,'n',0,'F',0,'i',0,'l',0,'e',0,'N',0,'a',0,'m',0,'e'},
};

// Appearances list entry: quint32(count=1) + QMap<"skinName": "test"> in Qt_5_12 wire format.
//
// Wire layout (45 bytes):
//   [0..3]   quint32(1)      — appearances count = 1
//   [4..7]   quint32(1)      — QMap size = 1 entry
//   [8..11]  quint32(16)     — "skinName" UTF-16 byte-length
//   [12..27] UTF-16-BE       — "skinName"
//   [28..31] quint32(10)     — QVariant typeId = QString
//   [32]     0x00            — isNull = false
//   [33..36] quint32(8)      — "test" UTF-16 byte-length
//   [37..44] UTF-16-BE       — "test"
//
// Splicing this sequence at the right position (after the output port list) exercises
// the skinName path in GraphicElementSerializer::applyRecord().
inline constexpr uint8_t kAppearanceEntry[] = {
    0,0,0,1,                                          // appearances count = 1
    0,0,0,1,                                          // QMap size = 1 entry
    0,0,0,16,                                         // "skinName" UTF-16 byte-length
    0,'s',0,'k',0,'i',0,'n',0,'N',0,'a',0,'m',0,'e', // "skinName" as UTF-16-BE
    0,0,0,10,                                         // QVariant typeId = QString (10)
    0,                                                // isNull = false
    0,0,0,8,                                          // "test" UTF-16 byte-length
    0,'t',0,'e',0,'s',0,'t',                          // "test" as UTF-16-BE
};

// Element type patches as quint64 big-endian (8 bytes each), and element sequence patches: 4-byte
// GraphicElement::Type + 8-byte ElementType. Splicing a 12-byte sequence at once creates a valid element header that
// guides the fuzzer to the element-loading code path in one mutation step. Built on first use.
struct ElementPatches {
    std::vector<std::vector<uint8_t>> types;
    std::vector<std::vector<uint8_t>> sequences;
};

inline const ElementPatches &elementPatches()
{
    static const ElementPatches patches = [] {
        ElementPatches built;
        // All valid ElementType enum values: InputButton (1) to Display16 (33)
        for (quint64 v = 1; v <= 33; ++v) {
            // 8-byte quint64 element-type patch
            std::vector<uint8_t> patch(8);
            patch[0] = uint8_t(v >> 56); patch[1] = uint8_t(v >> 48);
            patch[2] = uint8_t(v >> 40); patch[3] = uint8_t(v >> 32);
            patch[4] = uint8_t(v >> 24); patch[5] = uint8_t(v >> 16);
            patch[6] = uint8_t(v >>  8); patch[7] = uint8_t(v);

            // 12-byte sequence: GraphicElement::Type (0x00010003) + ElementType quint64
            std::vector<uint8_t> seq = {0, 1, 0, 3};
            seq.insert(seq.end(), patch.begin(), patch.end());

            built.types.push_back(std::move(patch));
            built.sequences.push_back(std::move(seq));
        }
        return built;
    }();
    return patches;
}

// Splice `patch` (of `patchLen` bytes) at position `pos` inside [Data, Data+Size],
// without exceeding MaxSize.  Returns new size.
inline size_t splice(uint8_t *Data, size_t Size, size_t MaxSize,
                     size_t pos, const uint8_t *patch, size_t patchLen)
{
    if (pos > Size || patchLen == 0) return Size;
    const size_t tail   = Size - pos;
    const size_t newEnd = std::min(pos + patchLen + tail, MaxSize);
    // Shift tail right to make room (may truncate if MaxSize is tight)
    const size_t keep = std::min(tail, newEnd - std::min(pos + patchLen, newEnd));
    if (pos + patchLen < newEnd)
        std::memmove(Data + pos + patchLen, Data + pos, keep);
    const size_t copy = std::min(patchLen, newEnd - pos);
    std::memcpy(Data + pos, patch, copy);
    return newEnd;
}

// One structure-aware operation on raw bytes (an undecoded input, or a decoded body); op 0 and 4 write an old
// version's header at byte 0, which only an undecoded input takes
inline size_t mutateRaw(uint8_t *Data, size_t Size, size_t MaxSize, std::mt19937 &rng, int op)
{
    if (Size == 0 || MaxSize == 0)
        return LLVMFuzzerMutate(Data, Size, MaxSize);

    const auto randomPos = [&] { return Size > 1 ? std::uniform_int_distribution<size_t>(0, Size - 1)(rng) : 0; };

    switch (op) {
    case 0: { // patch_version: write a known version field at byte 4
        const auto &vp = kVersions[rng() % std::size(kVersions)];
        const size_t patchOff = 4; // right after "WPCF"
        if (Size >= patchOff + sizeof(vp.bytes) && MaxSize >= patchOff + sizeof(vp.bytes)) {
            std::memcpy(Data + patchOff, vp.bytes, sizeof(vp.bytes));
            return Size;
        }
        break;
    }
    case 1: { // patch_map_key: splice a known key at a random byte offset
        const auto &key = kMapKeys[rng() % std::size(kMapKeys)];
        // Find how long this key is (4 byte-len header + key bytes)
        const uint32_t keyDataLen = (uint32_t(key[0])<<24)|(uint32_t(key[1])<<16)
                                   |(uint32_t(key[2])<<8)|key[3];
        const size_t totalLen = 4 + keyDataLen;
        return splice(Data, Size, MaxSize, randomPos(), key, totalLen);
    }
    case 2: { // patch_type_id: splice a known QMetaType typeId at a random position
        const auto *tid = kTypeIds[rng() % std::size(kTypeIds)];
        return splice(Data, Size, MaxSize, randomPos(), tid, 4);
    }
    case 3: { // patch_element_type: splice a valid ElementType as quint64 big-endian
        const auto &types = elementPatches().types;
        const auto &ep = types[rng() % types.size()];
        return splice(Data, Size, MaxSize, randomPos(), ep.data(), ep.size());
    }
    case 4: { // patch_header: write WPCF magic + version at byte 0 (whole preamble)
        const auto &vp = kVersions[rng() % std::size(kVersions)];
        // Full preamble: 4-byte magic + 12-byte version = 16 bytes
        constexpr uint8_t magic[4] = {0x57, 0x50, 0x43, 0x46}; // "WPCF"
        if (MaxSize >= 16) {
            const size_t newSize = std::max(Size, size_t(16));
            if (newSize > Size && newSize <= MaxSize) {
                std::memset(Data + Size, 0, newSize - Size);
            }
            std::memcpy(Data, magic, 4);
            std::memcpy(Data + 4, vp.bytes, 12);
            return std::max(newSize, Size);
        }
        break;
    }
    case 5: { // patch_item_type: splice a GraphicElement or Connection type discriminator
        // These 4-byte big-endian values are the switch keys in Serialization::deserialize().
        const auto *it = kItemTypes[rng() % std::size(kItemTypes)];
        return splice(Data, Size, MaxSize, randomPos(), it, 4);
    }
    case 6: { // patch_element_seq: splice 12-byte GraphicElement::Type + ElementType quint64
        const auto &sequences = elementPatches().sequences;
        const auto &seq = sequences[rng() % sequences.size()];
        return splice(Data, Size, MaxSize, randomPos(), seq.data(), seq.size());
    }
    case 7: { // patch_appearance_entry: splice a valid appearances list entry with a skinName key
        return splice(Data, Size, MaxSize, randomPos(), kAppearanceEntry, sizeof(kAppearanceEntry));
    }
    default:
        break;
    }

    // fallback: let libFuzzer do its own mutation
    return LLVMFuzzerMutate(Data, Size, MaxSize);
}

// A WPCF input as the reader sees it: its version, and its body (everything after the header), decompressed when the
// version compresses it
struct DecodedInput {
    QVersionNumber version;
    QByteArray body;
};

inline std::optional<DecodedInput> decode(const uint8_t *data, size_t size)
{
    const QByteArray bytes = QByteArray::fromRawData(reinterpret_cast<const char *>(data), static_cast<qsizetype>(size));
    if (!bytes.startsWith("WPCF")) {
        return std::nullopt;
    }
    QDataStream stream(bytes);
    try {
        const QVersionNumber version = Serialization::readPandaHeader(stream);
        return DecodedInput{version, Serialization::readPayload(stream, version)};
    } catch (...) {
        return std::nullopt;
    }
}

inline QByteArray encode(const DecodedInput &input)
{
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_12);
    stream.writeRawData("WPCF", 4);
    stream << input.version.segments();
    if (VersionInfo::hasCompressedPayload(input.version)) {
        Serialization::writePayload(stream, input.body);
    } else {
        stream.writeRawData(input.body.constData(), static_cast<int>(input.body.size()));
    }
    return bytes;
}

/// Returns whether [data, data + size] starts as a .panda file does: the WPCF magic, a legacy text header, or the
/// zero high byte of a legacy header's length.
inline bool isPandaFile(const uint8_t *data, size_t size)
{
    const QByteArray head = QByteArray::fromRawData(reinterpret_cast<const char *>(data),
                                                    static_cast<qsizetype>(std::min<size_t>(size, 10)));
    return head.startsWith("WPCF") || head.startsWith("WiredPanda") || head.startsWith("WiRedPanda")
        || (size > 0 && data[0] == 0);
}

/// Mutates the .panda file in [Data, Data + Size], within MaxSize, as LLVMFuzzerCustomMutator does: a WPCF input in
/// its decoded body (or switched to another version) and written back, anything else as raw bytes.
inline size_t mutate(uint8_t *Data, size_t Size, size_t MaxSize, unsigned int Seed)
{
    if (Size == 0 || MaxSize == 0)
        return LLVMFuzzerMutate(Data, Size, MaxSize);

    std::mt19937 rng(Seed);
    // Ops 0 to 7 are the structure-aware ones; 8 and 9 are libFuzzer's own mutation, of a decoded input's raw bytes
    // and of its body
    const int op = std::uniform_int_distribution<int>(0, 9)(rng);

    auto decoded = decode(Data, Size);
    if (!decoded) {
        return mutateRaw(Data, Size, MaxSize, rng, op);
    }
    // Op 8 mutates even a decoded input's raw bytes, so the header and the compressed stream still reach the reader
    // corrupt: its decompression and size guards stay fuzzed. Op 9 reaches mutateRaw()'s fallback below, libFuzzer's
    // own mutation of the decompressed body.
    if (op == 8) {
        return LLVMFuzzerMutate(Data, Size, MaxSize);
    }

    if ((op == 0) || (op == 4)) {
        decoded->version = kDecodedVersions[rng() % std::size(kDecodedVersions)];
    } else {
        // Room for the longest splice, or for libFuzzer's own mutation to grow the body
        QByteArray &body = decoded->body;
        const size_t bodySize = static_cast<size_t>(body.size());
        const size_t bodyMax = bodySize + 256;
        body.resize(static_cast<qsizetype>(bodyMax));
        const size_t newSize = mutateRaw(reinterpret_cast<uint8_t *>(body.data()), bodySize, bodyMax, rng, op);
        body.resize(static_cast<qsizetype>(newSize));
    }

    const QByteArray encoded = encode(*decoded);
    if (static_cast<size_t>(encoded.size()) > MaxSize) {
        return LLVMFuzzerMutate(Data, Size, MaxSize);
    }
    std::memcpy(Data, encoded.constData(), static_cast<size_t>(encoded.size()));
    return static_cast<size_t>(encoded.size());
}

} // namespace PandaMutator
