# Ledger: plan 5, ICs and the document format

Tracks the items of `.claude/PLAN_05_ics_and_format.md`. The plan says what and why; this file says where each item
stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P5.4a`, `P5.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes) or `dropped` (why, with the user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every status change gets a dated line in the log.

**Branch:** `04-ics-and-format`, from `03-element-types` at `5aaa2e0dc` (the creation point; the merge-base with `03-element-types` is `590ac9737`, its tip after the 2026-12-10 restack; `d8f9e8765` was the value before it), created 2026-11-02. Hashes from before the restack that no longer resolve were replaced by the commit each row names; those replacements are unverified.

**Branch after the restructure:** `05-ics-and-format`, from `04-element-presentation` (the rules' §5).

**Open:** P5.11 and P5.20 to P5.22, the IC's model, this plan's since the stack's split (2026-12-21); P5.23, the
restack onto plan 4's branch; P5.15, the rendering baseline; P5.15b (F-14 and F-15, unrecoverable); P5.15c (the rulings from the other machine). D6 is fixed (P5.6, `81636b9ba`), D7 is fixed (P5.2a, `a0b27c6b9`, the nested-file change), D-S1 and D-C12
are fixed on plan 2 (P2.105, P2.106). D3 (a flaky plan 2 test) and D8 (an intermittent unhandled exception, not
reproduced) are discarded, as the user directed.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P5.1 | The reload's undo as a failing test on `master`: one input after the undo, the cut wire still cut (§2.1) | done | `dcf3a4557`, `499d9210c`, `a7a538357` | The probe run on plan 1's tip (`0b8290989`, the code before plan 2's fixes, with plan 1's MSVC warning flag, C4702, in a throwaway worktree): the one-input undo fails there, as §1.2 says. On plan 2's tip it passes, which checks the port count and the wire only (P5.8). The reopen defect remains on the tip, marked by a `QEXPECT_FAIL`, whose mark P5.6 removes. Edge probes in `TestICRegistry` (the same file): a growing reload, two reloads undone in turn, two instances of one file, undo then redo. Plan 1 fails all four; the tip passes the two instances and the shrinking undo (ports and wire only, P5.8), and fails the growing undo and the second reload's undo, marked until P5.5 |
| P5.2 | The shared definition, its cache keyed by path and bytes for a file and by bytes for a blob, and the loader reading through `ICFileCache` (§2.2) | done | `6d41176f7` | Shown to fail, each mutation once against `TestICDefinition` (14 passed on the tip), re-run on relwithdebinfo: the four mutations of `ICDefinition.cpp` ran on that file and `TestICDefinition.cpp` as they stand at `6d41176f7`, unchanged since; the three in `IC.cpp` and `ICLoader.cpp` ran on the branch's tip, named in P5.10's row, since those files changed after this commit: the IC not holding its definition (1 failed); eviction by insertion order rather than release order (1 failed); a definition exactly at the budget not kept (1 failed); the parse counted before it runs (1 failed); a held definition not found through its weak reference (3 failed); the loader ignoring the file cache (1 failed, then the process aborted on an unhandled exception); the cache kept on a scene change (1 failed). The bytes key's cost is P5.10's row. The charge is the records, the blobs and the key's path and bytes, counted once (measured on the tip before this change with `mallinfo2`, in-use plus mapped chunks: against each bundled and perf file's heap growth it is 1.0 to 1.5 times, nested.panda 3.3 times, where its blobs were held twice; the 21 bundled examples grow the heap by 200 KB and are charged 16.7 KB, so the 32 MiB budget is not reached by them; the three perf fixtures grow it by 1.85 MB). Shown to fail earlier, by design: eviction by insertion order, a failed read kept; a key of path, time and size, which reuses the definition of a file rewritten at the same size within the same millisecond. Shown to fail on the tip, each once: the charge counted as the bytes alone (C-12, 3 failed in `TestICDefinition`, among them `testChargeCountsTheBlobsItHolds`); the definition assigned before its elements parse (F-11, 1 failed, `testCorruptElementsKeepInstanceAndDropItsDefinition`) |
| P5.2a | A change to a file an IC nests reloads the instances that nest it: the scene watches each file-backed IC's nested files, and a reload watches the files it now reads (D7). The outer definition is keyed by its own bytes (§2.2), so a nested file's change leaves it stale until the outer instance reloads: the same staleness §2.2's key exists for | done | `a0b27c6b9` | Shown to fail on this branch, each break once, on relwithdebinfo: the nested reload removed from `ICRegistry::onFileChanged` fails `TestICRegistry::testNestedFileChangeReachesTheOuterInstance` at its `definitionChangedSpy.count() == 1` check (0 instead of 1, line 1642 at this commit and 1700 on the tip); the reload's undo cleared right after it fails the same test at its `canUndo()` check (line 1643 at this commit and 1701 on the tip). The expected failure's mark is removed by the fix, and the test passes on the fix, on relwithdebinfo: the function alone (3 passed) and the class `TestICRegistry` (53 passed, 1 skipped, on the tip, which adds a later test) |
| P5.3 | The preview per definition, rendered on first hover; its guard checks the origin (§2.3) | done | `2b1a19761` | Shown to fail, each mutation once against `TestICPreviewCache`, re-run on relwithdebinfo at `2b1a19761`, its `ICPreviewCache.cpp` and `TestICPreviewCache.cpp` unchanged since (the run that first showed them did not record its preset): no eviction past the 16 kept (1 failed); a theme change keeping every preview (1 failed); the directory left out of the key (1 failed); the definition left out of the key (1 failed); a null preview not kept (2 failed). Plan 1's preview goldens (`TestIcPreviewSnapshot`, 77 checks) unchanged. The origin check is tested by `TestICUnit::testGeneratePreviewPixmapWithANaNOriginIsNoOp`, a line at a NaN x, whose size is finite, so only the origin check refuses it. Measured before that test was written, on the branch's tip with a probe: a line or a text at a NaN x, y or both renders a preview, and an `And` or a wired connection renders none, with or without the origin check. Shown to fail on the tip: the origin check removed (F-17) fails `testGeneratePreviewPixmapWithANaNOriginIsNoOp` (1 failed) |
| P5.4 | Pin names from the circuit; the header in file order; no pin name saved in the interface language (§2.4) | done | `66abca3c8` | Shown to fail, each mutation once against `TestICUnit`: a pin name frozen at load (2 failed); the saved header holding the name as shown (1 failed); the generic-properties suffix back on a pin (2 failed, one of them an existing probe); a display pin copied from its port with the name frozen (2 failed). The four new probes: a pin is derived and shows the current language; a saved header holds no interface language; no clock frequency or LED colour in a pin name; an embedded IC's pins are derived too. Goldens: 410 saved payloads changed (`TestFiles`, `testSavedPayload`, which includes the backward-compatibility files): 368 drop a "[...]" suffix (the clock frequency or LED colour), and 42 hold no suffix and change because a pin's header name follows the pin's own naming (an unlabelled boundary takes its type's name, a single-pin element drops its port name), checked by comparing each payload's strings with the old ones: the rest is the length prefix shifting. The header.bin golden is unchanged. The generic-properties hook and its tests are removed. The header order is the pins' order, which `buildPortMetadata` already took from the positions. Shown to fail on the tip (F-21): an unlabelled boundary takes no type name (2 failed, `testSavedHeaderNamesAreThePinsSourceNames` and an existing probe); the pin-count guard off (1 failed, the same test) |
| P5.5 | The reload's undo restores the definition in memory (§2.5) | done | `f986dec5c` | Shown to fail: the four probes of `TestICRegistry` that the undo of a reload reaches (a growing reload, two reloads undone in turn, a change after an undo, two writes settled to the last), with their expected-failure marks removed, failed on the tip before the fix. The first fix, in the loader and the command, left them failing: `IC::loadState` skipped the reload when the IC's bytes matched the file's current bytes, so the skip also compares the snapshot's bytes (`ICLoader::fileBytes()`). The reopen part is P5.6 |
| P5.6 | The document's copies of file-backed definitions with their hash; the four cases on open (§2.6) | done | `81636b9ba` | The four cases on open, each tested: a file unchanged since the save keeps the copy (`testReopenAfterGrowingUndoKeepsTheRestoredDefinition`, `testReopenedDocumentSavesAgainByteForByte`); a file changed since comes in as an undoable reload (`testReopenChangedFileReloadsWithAnUndo`); a file missing keeps the copy (`testReopenMissingFileKeepsTheCopy`); no copies reads the files, as before (the backward-compatibility fixtures). The copy is kept out of the live registry (`testOpenedFileCopyStaysOutOfTheRegistry`). Each probe fails when broken: copies ignored, the reload skipped, the reload forced, no copy saved, the copy kept in the registry, the loaded file's bytes not recorded. The payload goldens of documents with file-backed ICs changed (180 files, each references an IC file). The copies sit in their own metadata entry, `fileCopies`, not the blob registry, so an earlier release lists no embedded IC for them. Checked on release 5.2.2 (`git archive` built into scratch): the documents the tip saves (a file-backed IC's copy, a nested file's copy) and the 21 bundled examples open with no exception and an empty blob registry. Shown to fail on the tip, each once: the copy's hash read from disk instead of the registry (F-01, 1 failed, `testCopyHashIsTheFileAsTheRegistryRead`); the copies saved in the blob registry (4 failed, among them `testFileCopyIsSavedInItsOwnEntry`). The developer guide describes the entry (P5.7) |
| P5.6a | The document's copies of the files a file-backed IC nests, under their own names, and their reload on open (§2.6, F-10) | done | `52f4cf000` | Shown to fail, each mutation once against `TestICRegistry` (the baseline clean): nested copies not saved (2 failed, the copy's entry missing and a gone file not opening); the copies not passed to the nested loader (1 failed: the open of a document whose nested file is gone throws); a changed nested file not reloaded (3 failed: the watcher's reload, the undo of a nested reload, and the reopen with its undo). Tests: a nested copy saved under its own name; a nested file gone keeps its copy and opens with the circuit it had; a nested file changed since the save reloads the outer instance as one undoable step, undone and redone; a document with nested copies saves again with the same bytes. Goldens: 70 saved payloads changed, all growing, 3,336,330 bytes before and 4,099,478 after (763,148 more), by the nested files' compressed bytes. Limits: a copy is kept per file, not per instance (the first instance's closure wins); a file nested only inside an embedded IC's blob is not copied |
| P5.7 | The developer guide's IC and format sections; the release notes' format changes | done | `9f4c90c46` | `DEVELOPER_GUIDE.md`: the IC classes (`ICDefinition`, `ICPreviewCache`, `PinOrder`) and the pin naming and order rules; the `.panda` metadata keys and the snap on load, with no format revision. Plan 5's section of `.claude/RELEASE_NOTES.md` is the draft: the files, the IC pins, the reload's undo, and the contributor notes, each item citing its row. The version and the final wording are set at release (as plan 3's P3.25) |
| P5.8 | The reload's undo behaves on `master` as probed on the branch (§5) | done | | Holds on plan 1, the code before plan 2 (P5.1): the one-input undo fails, as §1.2 says. Plan 2 made the shrinking case and the two-instance case pass by restoring the port count and the wire; the definition stayed the one saved until P5.5, so those probes check ports and wires only. Not bisected to a commit. Plan 5's §1.2 now scopes the one-input undo to the one-input case, as the tip shows it, and §2.5 states plan 5's design rather than the undo on `master`; the reopen case stands |
| P5.9 | Whether an IC's first reload in a scene always brings another definition (§5) | done | `aa5622da1` | Measured by `TestICRegistry::testFirstReloadBringsOneDefinition`: two instances of one file in a scene, the file rewritten with other bytes, one reload: exactly one definition parsed, shared by both instances. Shown to fail with the sharing turned off (1 failed: two parses). Answer: a reload brings one new definition when the file's bytes change, however many instances hold it; a reload that finds the bytes unchanged was not measured. Plan 7 checks its node ranges against this |
| P5.10 | The cost of keying a file's definition by its bytes, on the IC-heavy fixture's load (2,000 instances of one file) (§5) | done | | The user ruled the cost acceptable, so the bytes key stays. Measured under callgrind on the relwithdebinfo build (`Scripts/profile_probe.sh`, the load phase of `TestPerfProbe` on `Tests/Fixtures/Perf/ic_heavy.panda`), on the App code of `aa5622da1` (the P5.9 code commit, with the bytes key from P5.2 `6d41176f7`): 2,546,691,170 Ir in all; `ICDefinition::acquire`, the key included, 4,715,119 Ir inclusive (0.19%, 2,000 calls); `QFile::open` and `readAll` on the file's bytes, which a load outside a scene pays per instance, 8,322,919 Ir together (0.33%); `ICLoader::loadFile` 70.6%. The measurement came after P5.2 landed the key, against the plan's order (measure before it lands, §2.2 and P5.10). The plan gives no number for "shows", and the user ruled these shares acceptable, so the key stays. The path, time and size key is not built. The three row-22 mutations in `IC.cpp` and `ICLoader.cpp` ran on this tip, whose App and Tests are those of `4ea3e17e3`. Re-measured on the branch's tip (after P5.6a and the later fixes, App code of `ae9d94050`, the same callgrind probe): 2,546,125,298 Ir in all; `ICDefinition::acquire` 4,718,713 Ir inclusive (0.19%, 2,000 calls, as before); the file's open and read in `ICLoader::loadFile` 8,323,235 Ir (0.33%, as before), and a second open and read per instance in `loadFileDirectly`, 8,010,709 Ir (0.31%), which the earlier measurement did not list. The key's share is unchanged; the two read sites together are 0.64% |
| P5.11 | The reference a parameter of the schema, the IC's own `save()` and `load()` gone, the internal elements built as the reference's reaction; the definitions in the document's registry (§2.7) | todo | | First the hand-over of this work to plan 8's last step, carried (to P8.15); this plan's since the stack's split (2026-12-21). Needs P5.20. Shown to fail by a parameter writing another key (the payload goldens), and by an instance whose ports come from the built elements (a definition whose decoded pins and built pins differ) |
| P5.12 | The pin order saved in every file, keyed by each pin's port serial id, so a reload keeps it; a file without an order takes the order its positions gave before any snap; every element snapped on load; landing together (§2.9, P5.D5) | done | `9f1f197a6` | Shown to fail, each mutation once: the saved order ignored (3 failed); the IC path snapping before it takes its order (1 failed, the older-file probe); the workspace load snapping before it takes its order (1 failed, the same probe's workspace half); the save ignoring the order it kept (2 failed); a moved pin kept at its old place (1 failed, the moved-pin probe), and a new pin appended rather than placed by position (1 failed, the insertion probe), the last two together. Six probes in `TestICUnit`: an older file keeps its pins by position, and the workspace takes the same order; the load snaps every element; a saved order gives the pins' order; a saved order is kept on save; a moved pin is placed by position; a new pin is inserted by position. Goldens: 410 saved payloads changed, every one gaining the `inputOrder` and `outputOrder` keys (none of their parents held either); the other changes are the snapped positions: 13 of the 410 also move an off-grid element, 12 in the BackwardCompatibility files (v1.8-beta, v2.3, v2.3.3, v2.4.0, v4.0.0-rc and rc2) and one in ICComponents (`wireless_passthrough`), a text golden; every changed string is a key name or a key value, checked against HEAD. Two `TestSerialization` probes now expect the snapped position of an element saved off the grid; the `TestCommands` off-grid probe sets its element in the scene, since no load keeps one off the grid; `TestWorkspaceFileops::testSavePreservesElementData` expects the snapped position (100 to 104). The migration writes no order: its raw positions give the same order on the next load. The earlier design keyed pins by element id, which a file does not keep: the loaded elements had no id, so two proxy nodes collided. Shown to fail on the tip: the order map not pruned when a pin is removed (F-26, 1 failed, `TestWorkspaceUnit::testOrderMapHoldsOnlyThePinsPresent`) |
| P5.13 | Undo and redo across the application, probed item by item (the section below): the commands, the macros, the stack behaviours and the IC reload | done | `8427d8158`, `76c8b225d` | Each item marked checked is broken on purpose once and shown to fail, as the mutation table below records (35 mutations on the App code, and 2 on the release-only paths, 5B). The reload probes and the waveform's redo are checked by the mutations listed against them. No expected failure of plan 5's remains: D6 is fixed by P5.6 and D7 by P5.2a, D-S1 and D-C12 were fixed on plan 2 with no code mark here, and D5 is fixed by P5.5. Plan 2's fixes to the reload (D1 to D4) are P2.104, not here |
| P5.14 | The rollback of a failed IC save over the earlier targets, with a seam (`WorkSpace::saveChildICBlob`) to fail a later one | done | `76c8b225d` | Shown to fail: `seam-rollback-elements-removed` and `seam-rollback-registry-removed` (the seam probe is `testSaveChildICBlobFailureAtALaterTargetRollsBackTheEarlierOnes`). The seam is product code; its inventory rows move with its lines in the same commit |
| P5.15 | The rendering baseline and the memory probe at the plan's end (the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Found 2026-12-10 by the restack's census: plan 5 landed with no row there and no item here. Not measured then: the user's word of 2026-12-10, "i dont need remeasuring" |
| P5.15b | F-14 and F-15, which the outcome lists as unrecoverable | blocked | | The evidence is no longer on any branch, so no disposition can be checked from the records |
| P5.15c | The rulings the ledger cites from the implementer's other machine: P5.D1, P5.D5, D3, D8 ("as the user directed") and spec §2.3's origin wording | blocked | | Left as worded; they cannot be checked from this repository, so the user confirms them |
| P5.16 | A nested file's real change refreshes the registry's copy of it, so a second report of one save, a change back and a save after the reload behave as for an own file (the review's nested-cache finding; `.claude/CI_FAILURES_restack_20261210.md`, failure 3) | done | `5c24d5847` | Found on Windows x64 by the diagnostic runs of 2026-12-11: a save reported twice, the scenes' reloads in either order, gave `testUndoOfANestedFilesReloadRestoresIt` and `testNestedFileChangeReachesTheOuterInstance` a second, empty undo step (76 of the 80 failures under load). Shown to fail before the fix: three probes report the change directly (a second report, a change back, a reopen after the reload). Windows' own runs are CI's |
| P5.17 | Every undo, redo and rollback restores a file-backed IC from the files its snapshot carries, not from the file as it is now (the review's RELOAD-1) | done | `cddb3fb69` | Shown to fail before the fix: four probes comparing the definition's bytes (a wire's deletion undone, a label edit and its undo, a port-size change undone across a wire to the IC, a reopened document's label edit). Two TestCommands tests that pinned the rebuild from the file re-pinned: the label redo keeps its circuit; the dropping push is built from an embedded IC whose blob is gone. A paste and a drop still read the file |
| P5.18 | A document's copy of an IC file is hashed by the file as the document took it, so a change no instance took is offered on opening (the review's RELOAD-4) | done | `60122207f` | Shown to fail: the embed's undo after a change no instance took offers nothing on reopen without the fix; a change a new instance took is offered again without the added instance's clearing |
| P5.19 | A paste of a file-backed IC reads the file's current bytes, as on `master`, so a paste after an undo carries the new definition (§1.2) | dropped | | A decision, from the review's finding P04-3: no clipboard copy of the old definition in this plan; a later plan may choose one |
| P5.20 | The definition decoded once at parse: pins in order with names, required flags and levels; each element's kind, ports, parameters and levels; the element count; the nested files; instances' ports from it (§2.7, P5.D6) | todo | | The decode's cost on the IC-heavy fixture's load, once per definition, measured before it lands. Shown to fail by an instance whose pin order, names or levels differ from the built elements' on every IC component |
| P5.21 | Undo snapshots holding each definition's files once, keyed by name, the reader taking one entry per file (§2.7) | todo | | Measured first: the undo stack's growth over 100 blob edits of 100 copies of the 16-bit CPU, before and after (78 KB per copy per snapshot today, measured 2026-12-21). Shown to fail by a snapshot that stores a file per copy |
| P5.22 | The ten test files that read the internal elements moved onto the decoded definition: `TestICInline`, `TestIc`, `TestSimulation`, `TestCommands`, `TestComponents`, the unit `TestIC`, `TestICRegistry`, `TestElementHandler`, `FuzzCircuitDir.h`, `FuzzICRegistry.cpp` (§2.7) | todo | | Counted on `05-semantics`, 2026-12-21 (three on `master`). Checked by a search for the internal elements' accessors in `Tests/` finding none |
| P5.23 | The migration: `04-ics-and-format` recreated by intent as `05-ics-and-format` on `04-element-presentation` (the rules' §6; plan 3's P3.31) | todo | | Found by the redraft's validation, 2026-12-21 (F11). Checked as the rules' §3 has a rewrite checked: the tip tree equal to `04-ics-and-format`'s but for the differences named in the migration's ledger, every commit that changes code built on its own and the suite run on it (the user's ruling of 2026-12-21), CI green at the tip |
| P5.24 | What plan 2's §4.6 changes for this plan, settled as its branch is recreated | todo | | Added 2026-12-22. Read again `ANALYSIS_05_corrections.md`'s app rows, three of which plan 2 fixed with no format revision (P2.143 to P2.145): copies under a bare name, copies beneath a blob, nested files changed under a blob, `createEmbeddedIC()`. The snapshots that carry the files an IC read take the place of plan 2's `keptFiles`; `s_icRestoring` and plan 2's `s_readingForPreview` become one flag. The four rules of plan 2's §4.6 on names keep their tests |

## Undo and redo probes (P5.13, P5.14)

The probes check undo and redo across the application. Each item is **checked** (a probe fails under a mutation of its
behaviour, in the mutation table), **defect** (an expected failure holds the probe), **existing** (only tests that
predate this work cover it) or a **limit** (no product mutation can reach it).

**Audit first.** Every test that calls `undo()` or `redo()`, or triggers one through an action or key, was read: 482
functions in 24 classes, 233 of them undo tests. Families before this work: A do, undo and redo, 94 of 226 undo tests
covering redo, 132 undoing without redoing; B wires, thin for rotate, move, flip, truth table and blob commands; C several
elements, covered; D new edit after undo, three tests; E save and reopen, one test; F repetition, one test and no ten
cycles. The per-test verdicts are kept outside the repository, not committed.

**Items.**

| Item | Behaviour | Status | Mutation |
|---|---|---|---|
| C1 `AddItemsCommand` | undo | checked | `add-undo-noop` |
| C2 `DeleteItemsCommand` | undo; ten delete cycles; a new edit discards the redo | checked | `delete-undo-noop` |
| C3 `RotateCommand` | undo; ten cycles; wire ends across undo; discard | checked | `rotate-undo-noop` |
| C4 `MoveCommand` | undo; ten cycles; wire ends across undo; discard | checked | `move-undo-noop` |
| C5 `UpdateCommand` | undo | checked | `update-undo-noop` |
| C6 `SetPropertyCommand` | redo rewires the Rx label and the wireless channels | checked | `wireless-redo-no-rebuild` |
| C7 `SplitCommand` | redo; ten cycles; wire ends across undo and redo | checked | `split-redo-noop` |
| C8 `MorphCommand` | redo keeps frequency and colour; ten cycles; discard | checked | `morph-redo-noop` (see limits) |
| C9 `ChangePortSizeCommand` | ten cycles cut and restore the wire; discard | checked | `portsize-no-cut` |
| C10 `FlipCommand` | ten cycles; discard; wire ends | checked | `flip-undo-noop` |
| C11 `ToggleTruthTableOutputCommand` | the wire and the table's size across undo and redo | checked | `truthtable-undo-noop` |
| C12 `RegisterBlobCommand` | redo restores the bytes; undo over a name in use | checked (redo); undo fixed on plan 2 (D-C12, P2.106) | `register-redo-noop` |
| C13 `RemoveBlobCommand` | wire kept across undo and redo; embedded IC removed again on redo | checked (redo) | `removeblob-redo-noop` |
| C14 `RemoveICFileCommand` | trashed again on each redo; a refusal by the trash leaves no step (Windows) | checked (redo) | `trash-redo-noop` |
| C15 `RenameBlobCommand` | nested reference renamed and back; a collision changes nothing | checked | `rename-undo-noop`, `rename-collision-unguarded` |
| C16 `UpdateBlobCommand` | the reload probes below | checked | `update-blob-redo-old`, `update-blob-undo-new` |
| S1 `SetCellsCommand` (waveform fill) | redo fills again | checked (redo); undo fixed on plan 2 (D-S1, P2.105) | `setcells-redo-noop` |
| M1 paste with an embedded IC | existing tests only | existing | none |
| M2 embed | redo restores the blob and the instance | checked | `register-redo-noop` |
| M3 remove an embedded IC | redo removes it again | checked | `removeblob-redo-noop` |
| M4 cycle of element properties | one step each way over several elements; port-count change redo | checked | `cycle-no-macro`, `update-redo-noop`, `portsize-redo-noop` |
| M5 morph of several elements | next and previous morph are each one step | checked | `morph-next-no-macro`, `prev-morph-no-macro` |
| M6 appearance change | the tile grid hidden for a multi-selection (`TestElementEditor`) | checked | `tile-grid-multi` |
| M7 wireless mode change | undo and redo rebuild the channels | checked | `wireless-undo-no-rebuild`, `wireless-redo-no-rebuild` |
| M8 embed or extract with a child reload | a later target's failure rolls back the earlier ones (P5.14); undo of embed and extract | checked | `seam-rollback-elements-removed`, `seam-rollback-registry-removed`, `update-blob-undo-new` |
| U1 dropped command | leaves the stack and the scene as they were | checked | `drop-not-obsolete` |
| U2 a new command discards the redo | seven probes | limit: `QUndoStack` discards the redo itself; the probes push on the stack directly | none (`push-skip-after-undo` fails only the existing test) |
| U3 undo on an empty stack | existing | existing | none |
| U4 save makes the stack clean | undo back to the save is clean | checked | `save-not-clean` |
| U5 reopened document starts empty | six reopen probes | checked | `reopen-pushes-step` |
| U6 autosave leaves the stack as it was | the count, the position and the clean state after an autosave | checked | `autosave-clears-after-write` |
| U7 long history | 200 steps undone and redone | checked | `long-history-limit` |
| 5B release-only failure paths | `CommandUtils::abandon` and the truth table's bound (relwithdebinfo, where `QT_NO_DEBUG` leaves the tests running) | checked | `abandon-not-obsolete`, `truthtable-bounds-unguarded` |

**Reload probes** (`TestICRegistry`, C16, M2, M8 and the file watch): the probes cover a shrinking, growing and repeated
reload, two instances of one file, a change after an undo, a reopen after an undo, a locked, emptied, corrupt or deleted
file, a rename save, a change that goes back to its original, a simulation that runs during a reload, and a nested file.
The file-watch defects D1 to D4 are fixed on plan 2 (P2.104), and their probes are there.

**Defects found by the probes.** Plan 5 leaves no expected failure of its own: D6 is fixed (P5.6), D7 is fixed (`a0b27c6b9`), and D-S1 and D-C12 were fixed on plan 2 (`f79df06ab`, `9462a490a`); no code mark existed for them here. The one expected failure left in the tests, `TestPortReaders` (`value()` of bits that are not all levels), is outside plan 5.

| ID | Behaviour | Probe | Plan | Status |
|---|---|---|---|---|
| D1 to D4 | a rewrite with identical bytes, a touch, a save by rename and a file made again after deletion | plan 2's probes | plan 2 | fixed (P2.104); D3 is flaky (one failure in three `TestICRegistry` runs on the clean tree), discarded, as the user directed |
| D5 | the undo of a growing reload keeps the added input | expected failures in `TestICRegistry` (the growing undo, two reloads undone in turn, a change after an undo), and `testTwoWritesInARowSettleToTheLast` | plan 5, P5.5 | fixed (P5.5, `f986dec5c`) |
| D6 | a reopened document brings the file's new definition back after an undo | expected failure in `TestICRegistry` (the reopen part of the shrinking undo, and the growing reopen) | plan 5, P5.6 | fixed (P5.6, `81636b9ba`); mark removed here |
| D7 | a nested IC file's change is not reported to the outer instance | expected failure in `TestICRegistry` (mark removed) | plan 5, P5.2a | fixed (`a0b27c6b9`) |
| D8 | an intermittent "Caught unhandled exception" | none: reproduced once while the nested-file probe ran, not since | plan 2, if on the reload path | discarded, as the user directed; not reproduced |
| D-S1 | undoing a waveform fill keeps the columns it added | probes `testUndoCombinationalRevertsColumnGrowth` and `testUndoCombinationalRestoresColumnsItDrops` in `TestBewavedDolphinGui`, no mark | plan 2, P2.105 (`f79df06ab`) | fixed on plan 2 (`f79df06ab`); no code mark existed here |
| D-C12 | registering over a name in use loses that name's blob on undo | probe `testRegisterBlobCommandOverAnExistingNameKeepsIt` in `TestICInline`, no mark | plan 2, P2.106 (`9462a490a`) | fixed on plan 2 (`9462a490a`); no code mark existed here |

**Mutation record.** Each mutation changes one behaviour in `App/`, runs the listed classes and restores the file from a
backup. The failing tests are listed; counts are failing lines in the run's log.

| Mutation | Behaviour broken | Classes | Failing |
|---|---|---|---|
| `flip-undo-noop` | `FlipCommand::undo` does nothing | TestSceneUndoredo, TestCommands | 9 and 3 |
| `portsize-no-cut` | a shrink does not cut the wires of removed ports | TestSceneUndoredo | 6 |
| `rename-undo-noop` | `RenameBlobCommand::undo` does not rename back | TestICInline | 3 |
| `rename-collision-unguarded` | the registry's rename guard is removed | TestICInline | 2 |
| `truthtable-undo-noop` | `ToggleTruthTableOutputCommand::undo` does nothing | TestCommands | 2 |
| `removeblob-redo-noop` | `RemoveBlobCommand::redo` does not remove | TestICInline | 6 |
| `tile-grid-multi` | the tile grid shows for any selection | TestElementEditor | the new tile test |
| `save-not-clean` | a save does not mark the stack clean | TestSceneUndoredo, TestWorkspace | 3 and 1 |
| `wireless-redo-no-rebuild` | a redo of a wireless change does not rebuild the channels | TestCommands | 3 |
| `seam-rollback-elements-removed` | a failed later target leaves the earlier targets reloaded | TestICInline | the seam probe |
| `seam-rollback-registry-removed` | a failed save leaves the registry's blob changed | TestICInline | the seam probe and `testChildBlobSavedCorruptBlobTouchesNoTarget` |
| `update-blob-redo-old` | a redo of a file-driven update loads the old definition | TestICRegistry, TestICInline | 10 and 13 |
| `setcells-redo-noop` | a redo of the waveform fill writes nothing | TestBewavedDolphinGui | 8 |
| `trash-redo-noop` | a redo of an IC file removal does not trash the file again | TestICController, TestMainWindowGui | 2 and 1 |
| `morph-next-no-macro` | the next morph of several elements has no macro | TestPropertyShortcutHandler | 2 |
| `autosave-clears-after-write` | the stack is cleared after the autosave file is committed | TestWorkspace | 5 |
| `add-undo-noop` | `AddItemsCommand::undo` does nothing | TestSceneUndoredo, TestCommands | 10 and 3 |
| `delete-undo-noop` | `DeleteItemsCommand::undo` does nothing | TestSceneUndoredo, TestCommands | 13 and 7 |
| `rotate-undo-noop` | `RotateCommand::undo` does nothing | TestSceneUndoredo | 8 |
| `move-undo-noop` | `MoveCommand::undo` does nothing | TestSceneUndoredo | 7 |
| `update-undo-noop` | `UpdateCommand::undo` does nothing | TestCommands, TestSceneUndoredo | 11 and 8 |
| `split-redo-noop` | `SplitCommand::redo` does nothing | TestCommands | 5 |
| `morph-redo-noop` | `MorphCommand::redo` does nothing | TestCommands, TestSceneUndoredo | one unhandled exception per class, which stops the class |
| `register-redo-noop` | `RegisterBlobCommand::redo` does nothing | TestICInline, TestICRegistry | 5 and 3 |
| `update-blob-undo-new` | `UpdateBlobCommand::undo` loads the new definition | TestICRegistry, TestICInline | 13 and 3 |
| `setproperty-redo-noop` | a redo of `SetPropertyCommand` writes nothing | TestCommands | 6 |
| `update-redo-noop` | `UpdateCommand::redo` does nothing (the shortcut cycle's redo) | TestPropertyShortcutHandler, TestSceneUndoredo | 2 and 6 |
| `portsize-redo-noop` | `ChangePortSizeCommand::redo` does nothing (the port-count cycle's redo) | TestPropertyShortcutHandler, TestSceneUndoredo | 5 and 10 |
| `cycle-no-macro` | a property cycle over several elements has no macro | TestPropertyShortcutHandler | 2 |
| `prev-morph-no-macro` | the previous morph of several elements has no macro | TestPropertyShortcutHandler | 1 |
| `wireless-undo-no-rebuild` | an undo of a wireless change does not rebuild the channels | TestCommands | 3 |
| `drop-not-obsolete` | a dropped undo command is not marked obsolete | TestSceneUndoredo | 1 |
| `push-skip-after-undo` | a new command after an undo is not pushed (in `Scene::pushCommand`) | TestSceneUndoredo | 2, the existing test among them |
| `reopen-pushes-step` | loading a file records a step | TestSceneUndoredo | 4 |
| `long-history-limit` | the stack keeps at most 100 steps | TestSceneUndoredo | 1 |
| `abandon-not-obsolete` (5B) | `CommandUtils::abandon` does not mark the command obsolete | TestCommands | 6 |
| `truthtable-bounds-unguarded` (5B) | the truth table's position bound in redo is removed | TestCommands | 1 |

**Verification** (2026-11-02, after the comment cleanup, on `76c8b225d` and `8427d8158`, MSVC relwithdebinfo, every target
built first): TestICRegistry 47 passed, 2 skipped; TestICInline 172; TestCommands 107; TestSceneUndoredo 91;
TestPropertyShortcutHandler 22; TestWorkspace 38; TestICController 55, 1 skipped; TestBewavedDolphinGui 89; TestMainWindowGui
164. Zero failures. Before the restack, the whole suite ran class by class (236 processes) with 7358 passed, 0 failed,
154 skipped, and the expected failures listed in the sections above.

**Limits.** No product mutation checks U2, the discard of the redo, which is `QUndoStack`'s own behaviour. The morph's
redo mutation stops its class at the first unhandled exception, so only that probe per class is shown to fail. The five
abandon tests and the bounds test are skipped by design in a debug build, where `CommandUtils::abandon` asserts first; a
death test would be needed to check that assertion, and QTest has none. Not run: the debug preset, GCC and clang (MSVC
only). The single-process run of `test_wiredpanda` without a class name runs nothing and reports success, so only
per-class runs count. An expected failure that predates this work, `TestPortReaders::testValueFailsOnANonLevel`
(commit `0341f5bde`), is outside this section and not reviewed.

## Verification and limits at the tip

Run on the branch's tip (`ae9d94050`, the code of the review's fixes; the hash citations were re-mapped after the runs, the code did not change).

- **Builds:** `cmake --build --preset relwithdebinfo` (all targets) and `cmake --build --preset debug` (all targets): both exit 0.
- **Tests:** `ctest --preset relwithdebinfo` 239 of 239, and `ctest --preset debug` 239 of 239. The first runs failed `TestLanguageManager` on a stale translatable-strings catalog in the build tree (the golden is current, the catalog is not tracked): the catalog target was rebuilt, and the class and its dependents then pass. `TestFiles` with `GENERATE_EXPECTED_SNAPSHOTS=1` (once, on P5.6a's commit) passes 739 of 739.
- **Exception inventory:** `python3 Scripts/check_exception_inventory.py` passes: 124 throw, 53 catch and 94 `guardedSlot()` sites, each with a row. The P5.6a commit re-lined 29 rows and five notes' line references.
- **Style:** `Scripts/fix_style.py` changed one file, `Tests/Unit/Ui/TestICController.cpp` (the include order of a Windows-only block); the change is folded into its owner, `8427d8158`.
- **Mutations** (each once, unmutated baseline clean, the source restored after each): the copies' hash read from disk (1 failed); the definition assigned before its elements parse (1); the charge counted as the bytes alone (3); the origin check removed (1); the unlabelled boundary takes no type name (2) and the pin-count guard off (1); the order map not pruned (1); the copies saved in the blob registry (4); the copies not saved for nested files (2); the copies not passed to the nested loader (1); a changed nested file not reloaded (3); the comparison of a report's bytes with the cache off (24) and the directory watch off (1); the blob command's redo from the old blob (5), its undo from the new blob (3), and its registration's redo a no-op (3).
- **Measurements:** the IC-heavy load under callgrind (P5.10's row); the saved-payload split (P5.12's row, counted by a classifier on the commit against its parent, not the review's counts).
- **Previous release:** built `wiredpanda_lib` of release 5.2.2 (`git archive 5.2.2` in scratch). It opens the four documents the tip saves (a file-backed IC, its copy, a nested file and a nested IC) and the 21 bundled examples with no exception, and reports no embedded IC for the copies (`blobs=0`). The release notes' claim that files saved by this version open in the previous release is this check's result.

**Not run here:**

- The Windows-only locked-file test (`testLockedFileKeepsInstanceAndStack`) and the windows-11-arm timing of the `TestICRegistry` tests: CI is the check (F-02).
- Clang, ASan and UBSan: CI's Sanitizers workflow.
- The rulings the ledger cites from the implementer's other machine (P5.D1, P5.D5, D3 and D8's "as the user directed", the origin wording in spec §2.3): left as worded.
- A file nested only inside an embedded IC's blob is not copied; the copies are per file, not per instance.
- The measured-at citations (`4ea3e17e3`) name a commit before the fold; the branch does not contain it. `a7a538357` is dropped by the review and no longer exists on the branch.

## Adversarial validation, pass 2: plan 5 review (ledger v2)

Anchor: branch `04-ics-and-format` at 1352fb1bd. Probes ran in two scratch extracts of that commit, both Debug with asserts on: `p4val/tree` on Qt 6.9.3 (removed after the run), and `p4val/tree612` on Qt 6.12.0 (`/home/torres/Qt/6.12.0/gcc_64`; kept at the tip with the probe patch plus a rect print in `probeNonFiniteOriginOutputs` that is not in the patch file). The repo was not changed. Logs: `/var/tmp/wiredpanda-scratch/p4val/` (gone; only the `tree612` extract and an empty `adjusted` folder are left, checked 2026-12-21). Probe source: `/var/tmp/wiredpanda-scratch/p4_validation_probes.patch` (round-2 probes plus the new ones; gone).

Verdicts: CONFIRMED (holds as worded), REVISED (real, but wording, severity or mechanism changes), REFUTED (false as stated), UNRESOLVED (not decided; reason given).

### Findings

| ID | Verdict | Evidence (what was run or read) | Ledger change |
|---|---|---|---|
| F-01 | CONFIRMED | Spec §2.6: "a hash of the file as last read". `Workspace.cpp:468-469` hashes disk at save. Probe `probeStaleCopyHash`: with the hash fix reverted, reopened inputs 2 vs expected 1 (`TestICRegistry.cpp:1721`); with the fix, passes. | Keep. The window is narrow: the save must run before the watcher's report is dispatched. |
| F-02 | CONFIRMED (mechanism); attribution to the CI host UNRESOLVED | Qt 6.12.0 `qfilesystemwatcher_win_p.h`: `PathInfo::operator!=` compares owner, group, permissions and `lastModified` only; size is not compared. The test helper's comment (`TestICRegistry.cpp:171`) is right about size and omits the other fields. All six failing tests rewrite straight after the first save and watch with no later mtime (read: `:1052/1071`, `:1087/1107`, `:1166/1183`, `:958/975` (lock is taken after the rewrite, so the lock is not the cause), plus the ledger's reads of the other two). The passing counterexample `testChangedBackToItsOriginalUndoesToIt` has the same shape (rewrite at `:1038`). So the shape is necessary but not sufficient: whether a rewrite shares the snapshot's timestamp is timing. Timestamp granularity on the ARM VM was not checked. | Replace "match one shape" with the gate and the timing reading. The fix (a later mtime, as at `:175`) follows directly from the gate. |
| F-03 | CONFIRMED | Emulated bug7 across commits. #13 `000dc9a05`: `onFileChanged` has `reloadTargetsAtomically` (1 hit), no `reloadFile(`. #14 `81636b9ba`: `onFileChanged` has no `reloadTargetsAtomically`, calls `reloadFile(`; the test still requires `reloadTargetsAtomically` in `onFileChanged`, so it fails at #14. #16 `a0b27c6b9` changes the test to check `reloadFile(`. | None. Owner #14 is right. |
| F-04 | CONFIRMED | `git archive` + `Scripts/check_exception_inventory.py`: base, #10 and tip exit 0 (tip: "124 throw, 53 catch, 94 guardedSlot"); #8 and #9 exit 1, 32 mismatch lines plus 2 footer lines. | None. |
| F-05 | CONFIRMED | `p4_tip_ctest.log` and `p4_debug_ctest.log`: 239 of 239 each. The build log does not name the preset or compiler; the ledger's record of the command is the only evidence for RelWithDebInfo. | Note the compiler and preset are from the record. |
| F-06 | CONFIRMED | Repo ledger mutation table: 37 rows (35 App, 2 `(5B)`). P5.13's row says "19 mutations on the App code, 5A, and 2". No `5A` label exists. | Correct to 35 and 2. |
| F-07 | CONFIRMED | `TestPortReaders.cpp:131` `QEXPECT_FAIL` at base and tip (added by base commit `0341f5bde`); commit `9f7788ac1`'s subject says none remain. | Note only. |
| F-08 | CONFIRMED (wording); replacement partly UNRESOLVED | Ledger rows 100-101 say "mark removed here". No `QEXPECT_FAIL` and no reference to D-S1 or D-C12 exists at base or in its history. Fixes `f79df06ab` (P2.105) and `9462a490a` (P2.106) are ancestors of base. | Say "fixed on plan 2 (f79df06ab, 9462a490a); no code mark existed". |
| F-10 | REVISED (premise wrong; scope and a pre-existing open failure) | `Workspace.cpp:455-471` writes copies only for scene-level ICs (`m_scene.elements()`); nested files get no copy. Spec §2.6 covers "each file-backed IC's definition" and "a document with no copies reads its files, as now". Probe `probeNestedUndoSavedAndReopened`: reopened nested count 1 vs saved 2 at `:1784`. Probe `probeNestedFileMissingOnReopen`: with the nested file removed, `reopened.load()` throws "…probe_leaf_gone.panda not found." (the whole document fails to open). The nested load path has no copies in base either, so the open failure predates the branch (by code reading; base not built). | Rewrite as decision 3 (copy nested files, or accept). Note the open failure as pre-existing. Severity low for plan 5; medium if the user wants nested copies. |
| F-11 | CONFIRMED (real file, no injected throw) | Probe `probeCorruptFileKeepsElements`: a payload whose preamble parses and whose first 8 record bytes are 0xFF. `loadFile` throws "Invalid type. Data is possibly corrupted."; inputs stay 2; hover preview goes from non-null to null. `ICDefinition` parses only the preamble, and `ICLoader.cpp:224/:399` assigns `m_definition` before `deserialize` at :234/:408. | Keep. Name the observable effect: the hover preview is lost. The comment at `ICLoader.cpp:396-397` is wrong for `m_definition`. |
| F-12 | REFUTED as described | `ExternalFilePath::forWriting` (`App/IO/ExternalFilePath.h:54-55`) returns the path verbatim for `InMemorySnapshot`. Every current-format `m_file` is absolute (`ICLoader.cpp:119, :141, :155, :534`). The basename conversion (`IC.cpp:184`) runs only for pre-V_4_1 files (`IC.cpp:176-177`). `m_filesRead` is assigned with `m_file` on each path (`IC.cpp:127, :318, :326, :343`). So the carried lookup matches for every current snapshot. | Remove the context-directory route. The residual route (`m_file` set with no `m_filesRead`) has no assignment that produces it. |
| F-13 | CONFIRMED (lines and an overclaim corrected) | Stale in `App/Scene/ICRegistry.h`: :28, :42, :57, :60, :116; and `ICRegistry.cpp:150`. The ledger's :124 is not stale (:60 is). The claim "no code uses ICDefinition" is wrong: `ICLoader.cpp:223` uses `ICDefinition::acquire`; ICRegistry does not. | Correct the line list and the wording. |
| F-16 | CONFIRMED | Probe `probeNestedUndoSavedAndReopened`, with the nested fix reverted: after undo, nested count 1, expected 2 at `:1770`. With the fix: the undo step passes. `IC.cpp:251-253` compares only the IC's own file; the carried nested bytes (`IC.cpp:205-209`) are never compared. | Keep. The fix is validated (round 2) and the probe reproduces it. |
| F-17 | REVISED | Standalone (`p4val/nan_union.log` on 6.9.3; `nan_union_612.log` on 6.12.0, identical): a bare `QGraphicsRectItem` at a NaN x or y keeps a finite width and height (11) and a NaN origin; six of six multi-item cases give NaN width or height. The comment's example is the bare-item case, but `generatePreviewPixmap` never gets a bare item: it gets Elements. An Element has 4 child items (the scene holds 5), and on 6.12.0 its scene union is NaN in width (NaN x) or height (NaN y) in all three NaN cases (`probe612_rects.log`). So the comment is wrong for the Elements this function receives, and the P5.3 row holds for them. | Correct the comment to name the case it covers, or remove the origin test (F-18). |
| F-18 | CONFIRMED; mechanism measured on 6.12.0 | Qt 6.9.3 (Debug, asserts on, `QT_NO_DEBUG` absent): with the origin check removed, all 54 `TestICUnit` tests pass, including `testGeneratePreviewPixmapWithNonFiniteBoundsIsNoOp`; probe `probeNonFiniteOriginOutputs` gives null, 0×0 for x-NaN, y-NaN and both-NaN with and without the check. Qt 6.12.0 (`tree612`, asserts on): with the check removed, the five classes match the tip line for line (`mutant612_*.log` against `baseline612_*.log`): `TestICUnit` 55, `TestICPreviewCache` 11, `TestIcPreviewSnapshot` 77, `TestICInline` 172, all passing; `TestICRegistry` 56 passing, the same two expected probe failures, 1 skip. Mechanism (`probe612_rects.log`): the Element's scene holds 5 items (itself and 4 children); `itemsBoundingRect()` is NaN in width (x NaN) or height (y NaN) in all three cases, so the size check returns before the origin check. `QRectF::adjusted()` keeps a finite width with a NaN origin (`adjusted_nan.log`, Qt 6.7.3 to 6.12.0), so it is not the reason. Not measured: Connections at a NaN geometry, and the rect values on 6.9.3. | Decision 4 is now informed: for every Element input measured, the origin check is redundant. Keep it documented, or remove it. |
| F-19 | CONFIRMED (owner refined) | Qt's `Qt6::PlatformCommonInternal` adds `$<$<NOT:$<CONFIG:Debug>>:QT_NO_DEBUG>`. `build-relwithdebinfo/build.ninja`: 54 hits; `build/build.ninja` (Debug): 0. So `Q_ASSERT_X` (`Workspace.cpp:332`) is off in RelWithDebInfo. The `renamed.tmp` text is in `470f44301` (an earlier copy of the commit, off this branch, found with `--all`) and in the superseded `0eb46b493` (:854). `ab73d69a5` (on base) has `renamed-saving.panda` (:655). | Name `470f44301` as where the defect text lived; `ab73d69a5` is where the fix landed. |
| F-20 | CONFIRMED | `git grep` of `DEVELOPER_GUIDE.md` and plan 5's section of `.claude/RELEASE_NOTES.md`: no copy-format text. | None. |
| F-21 | CONFIRMED | `ICLoader.cpp:707/:710` store `pinNameOf(pin.port).sourceName`. `pinNameOf` (`:45`, `:51`) gives `label + " " + sourcePortName`, so an empty label yields a leading space (" 0"). The header key `inputLabels` (`:293-294`) has no reader: no string-literal reader, and `BeWavedDolphin` uses its own labels (`DolphinModelBuilder.cpp:126`). | None beyond the ledger's. |
| F-22 | CONFIRMED (resolved by a recorded check) | The claim is in plan 5's section of `.claude/RELEASE_NOTES.md`, wrapped across two lines. No test reads a new file with the previous release's reader. | Checked by hand: release 5.2.2's library opens the four documents the tip saves and the 21 bundled examples (see "Verification and limits at the tip"). Its application binary was not built. |
| F-25 | CONFIRMED (count revised) | Adjacency scan of `CMakeSources.cmake`: base 0 inversions, tip 2, both from plan 5: `PinOrder.cpp` (:180) before `ICPreviewPopup.cpp` (:181), and `PinOrder.h` (:263) before `ICPreviewPopup.h` (:264). The "18 violations" figure from the working notes is not reproduced. | Keep the two-line fix; drop any claim that the sort rule is generally unenforced. |
| F-26 | CONFIRMED (lifetime stated) | `m_orderedAt` (`Workspace.h:217`) is written at `Workspace.cpp:1024/:1054` and read at `:1016`; never erased. One `WorkSpace` per open tab (`WorkspaceManager.cpp:149`), removed with `deleteLater` (:736). | Say per open tab, not per process. |
| F-27 | CONFIRMED | `git show --numstat 9f1f197a6`: 16 lines removed and 16 added in the exception ledger. The repo ledger's log line says "re-lined by 20 rows". | Correct to 16. |
| F-28 | CONFIRMED | `TestICPreviewCache.cpp:174` `Element outerSw{...}` and `:177` `Element outerLed{...}` are stack objects; spec line 147 asks for heap objects the scene owns. Declared after the workspace, so destroyed first: safe today. | None. |
| F-29 | CONFIRMED | `p4_payload_model2.py` (commit 24, before the type-name fold: 368 payloads, 368 exact; commit 26: 410, 410 exact). Key split by a new count with UTF-16BE key names: 410 changed, all 410 gained both keys, and none of their parents held either. | None. |
| C-01 | CONFIRMED | `TestSceneUndoredo.cpp:2595` "Family F", `:2620` "Family D", `:2688/:2709/:2735/:2756` "E:". | None. |
| C-03 | REFUTED | Probe `probeChangedBackStepByStep`: wires from the switch 1 at start; after the reload to one input, 0; after the reload back to two, still 0; after undo 1, 0; after undo 2, 1. The first reload cuts the wire, and only the undo of that reload restores it. A no-op undo would leave 0 wires and fail the final `QCOMPARE`. | Drop the "would pass" claim. The test is stronger than the ledger says. |
| C-04 | CONFIRMED | `qWait(1500)` at `TestICRegistry.cpp:786` (settle) and `:1577`. | None. |
| C-05 | CONFIRMED | `qWait(50)` at `:1499`, `:1504`, `:1508`, `:1515`. | None. |
| C-07 | CONFIRMED | No `small`, `hyper`, `near`, `far` in added lines of the six changed files that include `windows.h`. `CMakeLists.txt:56` `add_compile_definitions(NOMINMAX)`. | None. |
| C-09 | CONFIRMED | 24 distinct 9-character hashes in the repo ledger; all resolve, each an ancestor of the tip or of base. | None. |
| C-10 | CONFIRMED | `ICLoader.cpp:599-600`: fallback is `ElementFactory::typeToText(elm->elementType())`. | None. |
| C-12 | CONFIRMED | `ICDefinition.cpp:19` `kDefaultBudget = 32 MiB`; `:82` `m_charge = bytes.size();` (the file bytes, compressed). | None. |
| C-13 | REVISED (premise wrong; conclusion holds) | `MCP/Server/Core/MCPProcessor.cpp:36-41`: `StdinReader : QThread`, inside `#ifdef Q_OS_WIN`. Its `run()` (:56-88) reads stdin and emits `dataReceived(QString)` (:81). No IC access. So "MCP/ creates no threads" is false, but the thread never reaches `ICDefinition`'s main-thread assertion. | Name `StdinReader` and its Windows-only scope. |
| C-14 | REVISED (wording) | The removed API is `previewPixmap()` (base `IC.h:94`) and the `const QPixmap &` return. No code uses `previewPixmap` at tip. The harnesses call `preview()` (`Tests/Fuzz/FuzzICBlob.cpp:193`, `FuzzICFile.cpp:210`), which still exists. | Name `previewPixmap()`; say the harnesses call `preview()`. |

Not re-validated in this pass: C-02 (merged into F-02), C-06 (closed; not re-read), C-08 (a user decision about folds), C-15 (withdrawn). F-14 and F-15 remain unrecoverable.

### Decisions, updated by this pass

1. F-01: the fix is validated (`probeStaleCopyHash` passes with it, fails without). Recommend applying it.
2. F-16: the fix is validated (undo restores the nested count; fails without it). Recommend applying it.
3. F-10 (nested copies): a spec question, not a plan-4 defect. Note the pre-existing failure to open a document whose nested file is gone.
4. F-18 (origin check): no measured output depends on it, on 6.9.3 or 6.12.0. For Elements the size check returns first (the scene union is NaN in size), so the origin test never decides a result. Keep it documented or remove it; either way the comment's justification (F-17) is wrong for Elements and should change. Connections at a NaN geometry were not measured.
5. C-12: unchanged.
6. F-02: the source supports the later-mtime fix; the Windows host was not available to confirm the timing.
7-14: unchanged; the history folds and wording items do not depend on this pass.

### Qt 6.12.0 re-run

- Build: `p4val/tree612` at the tip with the probe patch, Debug preset, `Qt6_DIR=/home/torres/Qt/6.12.0/gcc_64/lib/cmake/Qt6`. `test_wiredpanda` builds.
- Expected failures on the tip, with the 6.9.3 values: `probeStaleCopyHash` reopened inputs 2, expected 1 (F-01); `probeNestedUndoSavedAndReopened` nested inputs 1, expected 2 (F-16). Source: `baseline612_TestICRegistry.log`, lines 59-64.
- Probe outputs match the 6.9.3 record: inputs 2, 1, 2, 1, 2 and wires from the switch 1, 0, 0, 0, 1 across the C-03 steps; `probeNestedFileMissingOnReopen` throws "probe_leaf_gone.panda not found" (F-10); `probeCorruptFileKeepsElements` throws "Invalid type. Data is possibly corrupted.", with inputs 2 and the preview non-null before and null after (F-11).
- Origin check removed on 6.12.0: see F-18. The standalone NaN output is identical on 6.9.3 and 6.12.0.

### Limits

- Qt 6.7.3, 6.8.3, 6.9.3 and 6.12.0 are installed locally. Probes ran on 6.9.3 (outputs only; the rect values were not dumped there) and on 6.12.0 (rects too). CI's Build labels name Qt 6.8.3 and 6.12.0. 6.8.3 was not used for the probes; only the standalone `QRectF` check ran on it. The watcher source checked is 6.12.0.
- No Windows host: F-02's timing is not reproduced.
- Base (`0cc247005`) was not built: the "pre-existing" reading of F-10's open failure is from code.
- The previous release's application binary was not built; its library was, for F-22 (see "Verification and limits at the tip").
- Clang, ASan and UBSan were not run locally (project rule).
- The round-3 mutation table was not re-run.

### CI check (read-only `gh`, after "all CI issues have been resolved")

- Branch head `1352fb1bd`: local and remote match, unchanged since validation.
- Runs on `1352fb1bd`, all completed/success: Build 41558125827 (11 of 11 jobs, including windows-11-arm Qt6.12.0), Sanitizers 41558125741 (asan, ubsan), Lint 41558125739, Exception inventory 41558125959, API docs 41558125649.
- F-19, CI evidence: superseded `0eb46b493` (Sanitizers run 41555219524) failed asan and ubsan in `TestICRegistry::testRenameOverReloadsInstance` with QFATAL "ASSERT failure in WorkSpace::save: caller must resolve a non-empty, .panda-suffixed path first" (SIGABRT). That is the `renamed.tmp` assertion. The tip's rename to `renamed-saving.panda` removes it. Confirmed.
- F-02, CI evidence: superseded `0eb46b493` Build run 41555219784 (windows-11-arm) had the six TestICRegistry failures. The tip's windows-11-arm job passed once. The six tests are unchanged between the two commits (the only code change is `TestICRegistry.cpp:854`), so the race is still in the code. A pass shows it did not fire on that run; it is not a fix.
- Code difference `0eb46b493` to `1352fb1bd`: `Tests/Unit/Elements/TestICRegistry.cpp:854` plus seven `.claude/` ledger and doc files.

### Outcome of the review's fixes

Recorded at the branch's tip after the fixes (`ae9d94050`, the final record `df8862f2a`). Each finding is fixed in the commit that owns it, or dispositioned as below; the ledger's rows and log hold the commits.

- **Fixed in code, with a test that fails when the fix is reverted:** F-01 (the copy's hash is the registry's read), F-10 (a document copies the files its ICs nest, `P5.6a`), F-11 (the definition is assigned after the parse; the preview is kept on a failed load), F-16 (the carried files are compared in the undo), F-21 and C-10 (one function names the boundary pins, with the type name as the fallback), F-26 (the order map drops the pins that are gone), F-28 (the probe's elements are owned by the scene), the copies sit in their own metadata entry, not the blob registry (P5.6 and P5.D2), C-12 (the cache charges the memory its definition holds).
- **Fixed as written, with a check:** F-17 and F-18 (measured on the probe: a line or a text at a NaN position renders, so the origin check is tested by a line at a NaN x; the comment names those cases), F-25 (the sort of `CMakeSources.cmake`), F-02 and C-04 and C-05 (the tests that depended on the watcher's timing use a report seam or a later modification time).
- **Fixed in the records:** F-04 and C-08 (the inventory re-lined by the checker in the owning commit), F-06, F-08, F-27, F-29 (the counts re-measured: all 410 gained both keys on the P5.12 commit), F-05 (the final record's verification), F-13 and C-14 (comments), F-20 and F-22 (the developer guide and the release notes describe the copy format; the compatibility claim was checked on release 5.2.2).
- **Dispositioned without a change:** F-03 (the owner was right; its hunk moved to it), F-07 (the expected failure in `TestPortReaders` is outside plan 5; the subject says so), C-01 (the labels removed), C-03 (refuted: the test is stronger than the ledger said), C-07, C-09, C-13 (the thread is `StdinReader`, outside the definition's assertion), C-15.
- **Not decided here:** F-14 and F-15 (unrecoverable), the rulings the ledger cites from another machine (P5.D1, P5.D5, D3 and D8, spec §2.3's origin wording), and the Windows-only locked-file test and the windows-11-arm timing, which CI runs.

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-22: P5.12 added with P5.D5, at the user's ruling: an IC's pin order saved in the format and every element
  snapped on load, together, after plan 2 makes setting a position exact and every edit snap (P2.42).
- 2026-11-02: branch `04-ics-and-format` created from `03-element-types` (`5aaa2e0dc`).
- 2026-11-02: P5.1 done (`dcf3a4557`). P5.8 blocked: the undo restores the input and the wire in the session; the defect is the save-and-reopen case (the file's new definition comes back), which P5.6 addresses. §1.2's first claim needs the user's review before P5.5.
- 2026-11-02: P5.1 edge probes (`499d9210c`): on plan 1 all four fail; on the tip the shrinking undo and the two-instance undo pass, the growing undo and the second reload's undo fail, marked for P5.5. P5.8 done: plan 1 shows §1.2's one-input undo, and the tip fixed that case in plan 2.
- 2026-11-02: P5.13 and P5.14 done (`76c8b225d`, `8427d8158`): the undo and redo probes, the seam and its rollback probe,
  each probe mutation-checked. The defects they found are listed in the section above and none is fixed here.
- 2026-11-02: P5.5 done (`f986dec5c`): the undo and redo of a reload restore the definition their snapshot captured. The
  D5 probes, unmarked, failed before the fix and pass after it. The fix stays on plan 5 with the snapshot mechanism it
  uses on the exception-boundaries branch (EB.4, `f027faf0f`), which is not moved: the plan's own rule gives its
  inventory-found fixes their own rows, and that fix depends on its other commits.
- 2026-11-02: plan 2's watch fix re-lined the exception inventory's ICRegistry rows (`b11a69787` on 02c). The restack onto
  it reverted five of those rows on `03-element-types` and on this branch through its conflict resolution; they are
  re-lined on each (`ec8ce477c`, and this branch's re-line lands in a later commit). The inventory check passes on this branch.
- 2026-11-02: P5.6 done (`81636b9ba`): the document keeps a copy of each file-backed IC's definition with the hash of its file; the four cases on open are tested.
- 2026-11-02: P5.2a done (`a0b27c6b9`): D7, a change to a nested IC file, reloads the instances that nest it; the probe's expected-failure mark is removed.
- 2026-11-02: P5.2 done (`6d41176f7`): the shared definition, cached by path and bytes for a file and by bytes for a blob; each mutation of its probes is shown to fail.
- 2026-11-02: P5.3 done (`2b1a19761`): the preview per definition, rendered on first hover, with its guard checked against the origin.
- 2026-11-02: P5.4 done (`66abca3c8`): pin names from the circuit, the header in file order, and no pin name saved in the interface language.
- 2026-12-20: P5.4 re-checked (PLAN-01, PLAN-02): a portable save still wrote an IC's translated pin names, and a label edit's undo, which restores an existing IC, set them back to the snapshot's language. Fixed in the P5.4 commit: a portable stream writes no port name, and an existing port keeps its name. Probes `testPortableSaveHoldsNoTranslatedPinName` and `testLoadInputOutputPortKeepsExistingIcPortNames`, each to be broken once at validation.
- 2026-11-02: P5.12 done (`9f1f197a6`): the pin order keyed by the port's serial id, snapped loads, the goldens and two probe expectations changed as the row says. The exception inventory re-lined by 16 rows.
- 2026-11-02: P5.9 done (`aa5622da1`): a first reload with changed bytes parses one definition for every instance of the file; the probe fails with sharing off.
- 2026-11-02: P5.10 done on the user's ruling (in the session that measured it, 2026-11-02: "that seems rather small, it seems acceptable"): measured at `4ea3e17e3`, the bytes key's cost on the IC-heavy load, 0.19% in `ICDefinition::acquire` and 0.33% in the file reads; the user ruled it acceptable, so the key stays.
- 2026-11-02: P5.7 done (`9f4c90c46`): the guide's IC and format sections and the release-notes draft; no version was needed for the draft.
- 2026-11-03: P5.6a done (`52f4cf000`): the document keeps a copy of each file its file-backed ICs nest, under the nested file's own name; a nested file changed since the save reloads the outer instance on open as one undoable step.
- 2026-11-03: plan 5's review fixes complete on the branch: the copies under their own key and for nested files, the reload and load fixes, the test determinism, the records corrected to the tip's measurements and mutation runs (the section above). The commits above plan 3 carry new hashes, which the citations in these records follow.
- 2026-12-10: P5.15 added, `todo`: the plan's rendering baseline was never taken.
- 2026-12-11: P5.16 to P5.18 added and done (`5c24d5847`, `cddb3fb69`, `60122207f`), from the CI failures after the
  restack of 2026-12-10 (failure 3) and the review's RELOAD-1 and RELOAD-4. Checked on the branch: TestICRegistry 70 of
  70, TestCommands 107 of 107, and the 23 IC, undo, serialization and workspace classes with no failure.
- 2026-12-21: the stack split by concern, at the user's approval: this plan, plan 4 before, becomes plan 5 and takes
  the IC's model from plan 8's last step: P5.11 a step again (todo), with P5.20 (the decoded definition, the user's
  decision of 2026-12-21), P5.21 (undo snapshots naming definitions) and P5.22 (the tests off the internal
  elements). Every ID in this file renumbered by the rules' §5. Documentation only.
- 2026-12-21: P5.15 now names the memory probe beside the baseline (the rules' §3 runs both).
- 2026-12-21: the stack's validation. The restack's check follows the rules' §3 (the tip's tree, conflict markers,
  the ancestry pair by pair, every commit that changes code built and tested on its own, CI at the tip), and the
  header and the plan's steps name this plan's restack and end-of-plan rows. Documentation only.
- 2026-12-21: the stack's validation. The 2026-11-03 validation's logs and probe patch are marked gone. Documentation
  only.
- 2026-12-22: P5.24 added, from plan 2's recreated branch; §1.1's order of resolution and §2.6 follow plan 2's §4.6.
  Documentation only.
