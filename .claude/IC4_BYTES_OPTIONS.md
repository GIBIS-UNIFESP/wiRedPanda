# IC-4: where IC file bytes are kept, and the two options

Analysis for `.claude/REVIEW_02c_exception_boundaries.md`, IC-4. Measured on the 05 tip with the debug build, heap
in use from `mallinfo2` (in-use plus mapped chunks), by a temporary probe that was reverted. The two options, as they
were named for IC-4:

- **(a) Minimal:** a file's bytes are shared, not copied per instance (read through the file cache, or taken from the
  definition's bytes); the record of bytes is kept only where a scene-level IC reads it, not in every nested IC.
- **(b) Full:** also carry each distinct file once in the undo snapshot and the clipboard payload, not once per IC.

## What the code does today

Every IC load records the bytes it read in `m_filesRead` (`IC.cpp`), a map of path to bytes. The map has three uses:

| Reader | What it needs | Scene-level only? |
|---|---|---|
| `IC::save` for an `InMemorySnapshot` (`IC.cpp:92`) | every file the IC's tree read, so an undo restores an IC whose file is gone | no: a snapshot of a nested IC's parent carries its nested files |
| `IC::nestedFiles()` (`IC.cpp:113`), used by the scene and the registry to watch nested files (P4.2a) | the outer IC's nested files | yes (scene-level ICs) |
| `IC::definitionFileBytes()` (`IC.cpp:108`), used by the document's copies (`Workspace.cpp:72`) | the IC's own file | yes |
| `IC::preview()` (`IC.cpp:384`), the hover preview's guard and cache key | the files the instance drew from | yes: only the hovered scene-level IC is previewed |

The review's reader list (IC.cpp:98, 102, 208, 271, 279, 286) is out of date: it predates the preview reader added by
`42cdfddba9`. That reader does not reach nested ICs, which are internal elements and are never hovered.

Where the bytes come from:

- **Direct load** (`ICLoader.cpp:240`): `loadFileDirectly` calls `file.readAll()` for every IC instance. Each instance gets
  its own buffer, and the record keeps it for the element's lifetime. This is the per-instance cost.
- **Cached load** (`ICLoader.cpp:155-160`): the scene's file cache (`ICFileCache`) already gives one shared buffer. The
  record only takes another handle to it, so this path costs nothing extra.
- **Definition** (`ICDefinition.cpp:101-103`): the cache key is `path + '\0' + bytes`, a new concatenated buffer. It holds
  its own copy of the bytes, so it cannot share the read buffer without a change.
- **Merging** (`ICLoader.cpp:460-472`): `recordFilesRead` merges each nested map into the outer map. The outer keeps one
  handle per path, the last read. Repeated reads of the same file in nested ICs each keep their own buffer until their
  map is freed.

## Measurements (heap in use, deltas)

| Case | Recording on | Recording off | Recording's share |
|---|---|---|---|
| Load: CPU circuit, `level9_cpu_16bit_risc.panda` (114 elements) | +87,290,480 B | +86,836,096 B | **454 KB** (0.5%) |
| Load: `ic_heavy.panda` (2,002 elements, 2,000 of one 321-byte IC) | +160,207,376 B | +158,840,352 B | **1.37 MB** (0.85%) |
| Select-all delete: CPU circuit | −83,571,136 B | −83,421,072 B | **150 KB** kept by the snapshot |
| Select-all delete: `ic_heavy.panda` | −153,533,520 B | −154,264,816 B | **731 KB** kept by the snapshot |

Read these as ceilings. Removing all recording would save at most these amounts, so neither option can save more than:

- on load: 454 KB (CPU) and 1.37 MB (`ic_heavy`);
- per undoable delete: 150 KB (CPU) and 731 KB (`ic_heavy`).

## Option (a): share the bytes, record at scene level

**What changes**

1. `loadFileDirectly` takes the bytes from the file cache when the IC has one, as the cached path already does, so the
   record shares one buffer per distinct file. Without a cache it can take the bytes the definition already holds.
2. A nested IC does not keep its own map. Its bytes still reach the outer IC's map through the merge, so the watcher
   (P4.2a) and the outer snapshot are unchanged.

**What it saves**

Most of the load ceilings: with one buffer per distinct file, what remains is about one copy of each file the circuit
reads (tens of KB for the CPU circuit). The saving is the per-instance and repeated-read buffers, which is most of the
454 KB and the 1.37 MB. The snapshot side does not change, since it still carries every IC's map.

**Risk and churn**

- Files: `ICLoader.cpp` (the read in `loadFileDirectly`, possibly `recordFilesRead`), `IC.cpp` (clearing a nested IC's map),
  maybe `ICDefinition` if the definition is the source. No file format, clipboard format or command change.
- Tests: `TestICRegistry` (the nested reload and undo tests of P4.2a and P4.6a), `TestICDefinition` (the budget and
  charge tests, if the definition's bytes change), `TestICUnit`, `TestICPreviewCache`. No golden moves, because saved
  files do not change.
- Unknown to check first: how a nested IC is constructed, and whether it ever goes through `IC::loadFile`. If it does not,
  the depth-0 clearing is simpler than described above. If it does, the clearing must happen after the outer merge.
- Inventory: `ICLoader.cpp` and `IC.cpp` rows move with their lines; re-line with the checker.

## Option (b): carry each distinct file once in snapshots and the clipboard

**What changes**

The `files` entry (`IC.cpp:92-98`, read at `IC.cpp:212-219`) stops holding one map per IC. It holds one table per undo
step, and each IC refers to its files by name. The clipboard payload gets the same table, next to the blob registry it
already dedupes (`ClipboardManager.cpp:50-74`).

**What it saves**

Only where many instances of one file sit in one undo step or one paste. `ic_heavy`'s 731 KB per delete becomes about
one copy of 321 bytes. The CPU circuit's 150 KB is one instance's file set, which the map already holds once, so (b) saves
little there.

**Risk and churn**

- Files: `IC.cpp` (serialize and read), `SerializationContext.h` (a new table), `ClipboardManager.cpp`, and every command
  that stores snapshot data (`Commands.cpp`: `AddItemsCommand`, `DeleteItemsCommand`, `UpdateCommand`, `MorphCommand`,
  `UpdateBlobCommand`, and the others that restore ICs).
- **Clipboard compatibility:** another wiRedPanda instance, or an older build, reads the same clipboard. A new payload
  layout must be readable by the old builds, or it needs a new MIME type with a fallback. This is the risk that matters
  most for the two-instance case you raised.
- Tests: `TestCommands`, `TestClipboard`, `TestICRegistry`, each restore path, and a compatibility test that reads the
  old payload.
- The payload gains a shared table, so the EB.22 decision (paste keeps the carried files) must still hold after it.

## Comparison

| | (a) share the bytes | (b) carry once per step |
|---|---|---|
| Ceiling on load | 454 KB (CPU), 1.37 MB (`ic_heavy`) | none (load is not touched) |
| Ceiling per undo step | none | 150 KB (CPU), 731 KB (`ic_heavy`), mostly for many instances |
| Clipboard or file format change | no | yes |
| Cross-instance and cross-version risk | none | yes: an older build reads the new payload |
| Files touched | about 2 to 3 | about 6 to 10, including every snapshot command |
| Tests to move | the IC registry and definition tests | the command, clipboard and registry tests |

## Recommendation

Option (a), since it has no format change and touches few files. Its gain is real but small: under 1% of the heap for these
fixtures. Option (b) costs a format change and a clipboard compatibility risk for a saving that matters only with many
instances of one file. If the 1 MB is not worth any change, leaving IC-4 as it is also fits the review's low severity.

## Open questions

1. How a nested IC is constructed, and whether it goes through `IC::loadFile`. Check before implementing (a).
2. Whether the definition's cache key can hold the read buffer without changing its charge, or whether (a) should read
   through the file cache only.

## Worst case: many copies of one IC (measured)

Measured with a temporary probe (reverted) that places copies of `level9_cpu_16bit_risc.panda` into the scene the way the
palette does: loaded from the file first, then added. The base circuit is `perf_ic_4gate.panda`.

| Copies | Load, heap in use | Clipboard payload |
|---|---|---|
| 10 | 827,695,104 B (about 83 MB each) | 786,979 B (about 79 KB each) |
| 100 | 8,262,314,512 B (about 83 MB each) | 7,810,759 B |
| 1,000 | not run: stopped, the run would need about 80 GB | not run |

With the recording off (10 copies): load 823,322,096 B, clipboard 86,189 B.

What this says:

- **The per-instance internal circuit dominates.** Each copy holds about 83 MB, most of it the instance's own internal
  elements (the CPU circuit's 114 elements and their nested ICs), not the recorded bytes. The recording is about
  4.4 MB of the 828 MB for 10 copies (0.5%), so (a) cannot change the worst case much.
- **The clipboard is mostly carried files.** For 10 copies, 701 KB of the 787 KB payload is the files: about 70 KB per copy.
  Without them the payload is 86 KB. This is the cost of the EB.22 decision (paste keeps the carried files): a 1,000-copy
  copy would carry about 70 MB, where (b) would carry about one file set plus references.
- **The undo snapshot was not isolated.** The heap falls on delete, because the deleted instances are freed, so the
  retained cost of the undo entry is not measured here. The snapshot carries the same per-IC files as the clipboard,
  so it is likely of the same order, about 70 KB per copy. This needs a separate measurement.

Open questions for the worst case:

1. Whether the per-instance internal circuit (about 83 MB for the CPU IC) is intended. It is outside IC-4: the shared
   definition shares the parsed bytes, not the instances' internal elements.
2. Whether the clipboard should carry files at all (EB.22), or only once per payload (option (b)).
