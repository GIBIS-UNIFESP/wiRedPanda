# Reorganize the commits of `02-master-fixes`

## Context

`01-characterization..02-master-fixes` holds 312 commits: 162 change code, 150 only `.claude/`. It has three problems:

- **Late fixes sit at the tip.** The fixes from the review and from the third audit are appended instead of being in the commit they correct. Of the review's 53 code commits, 36 repair or complete one of this branch's own commits. The other 17 fix separate defects, two of them one defect in two places.
- **Half the history is bookkeeping.** There is a `docs: record P2.x` after nearly every fix, plus re-mapping and "mark done" commits.
- **Areas are interleaved.** Editor, IC, MCP and fuzz work alternate in the order they were found.

The result is **120 commits: 116 code + 4 docs**, one defect per commit, grouped by area. The tip's code stays as it is when the rewrite starts, **except for what is listed under "Changes at the tip"**: five commits and two parts of commits that belong here move down from `02b-qt-ceiling`, `02c-exception-boundaries` and `03-element-types`, and three stale texts are corrected. From 03's tip on, only those three texts differ. Branch 01 is the precedent: it went from 85 commits to 30.

**First, the leftovers on 02c to 05.** The other session's last restack left eight faults there. They are fixed in the commits that own them (step 1) before 02 is reorganized, so that the tips are a sound reference for the comparisons.

**Fuzzing is postponed** (the user, 2026-12-17) and blocks nothing here. FUZZ-1 to FUZZ-7 stay open in the review.

**State of the branches** (2026-12-17, 17:38): 01, 02, 02a and 02b have not moved since the analysis. 02c to 05 were rewritten that afternoon for the two-phase restore, and the hashes below are the new ones (05 at `8f9ea866e`). Step 1 rewrites 02c to 05 once more: from then on, find these commits by subject. All nine branches were pushed at 17:47, and every older backup ref was deleted.

This replaces the audit's rule in `LEDGER_02` ("a fix to code is a new commit"). `PLAN_rules.md` §3 already says to fold.

## What was checked

- **Code commits:** all 162 diffs read in full, tests included, each with a verdict. Every one is a single change except the IC file watch commit, which is split. Every fold below was checked against both diffs. `git blame` was then asked who wrote the lines each commit changes: where a commit kept on its own changes mostly lines an earlier commit of this branch wrote (26, 42, 44, 247, 252, 266, 284), the pair was read again. Each defect is `master`'s, not the earlier commit's, so they stay apart.
- **Not read line by line:** generated goldens (`.ino`, `.sv`) and part of the SVGs, checked by script or in part; binary fixtures (`.payload`, `.panda`, `.png`, `.bin`), known by name only.
- **Docs commits:** all 150 messages read; their diffs compared by script with the final records. 208 of 3,063 sentences are not in the final files. I read those 208: superseded wordings, waits that have ended, and P2.81's references to itself. Squashing loses nothing needed.
- **Branches 02a, 02b and 02c:** all 27 code commits read in full, tests included. Three commits and two parts of commits belong on 02 (see "Changes at the tip"). The rest is each plan's own work:
  - 02a is only the Qt 6.8 floor.
  - 02b's drag picture, Qt 6.12.1 and zlib commits exist because of how specific Qt versions behave.
  - 02c's fixes follow from its rule that no exception reaches Qt's frames. Two of them repair old `master` defects that could stand on 02 (the bare `%2` in stream errors, the drop payload leaked when it does not read). They stay, because 02c's inventory owns every throw site.
  - The two-phase restore, folded into 02c's `ca97fe64a`, was read in full. It replaces the double read that same commit adds, so it stays in 02c. Every rewritten commit of 02c to 05 was also compared with its old version: message, code and docs. On 03 to 05 the only differences are the restore carried up, the leftovers in step 1, and the exception inventory, whose row changes left 13 commits of 04 and 05 and 3 of 03 for the re-line commits at the tips.
- **Branches 03 to 05:** by script, for rewrites of lines 02 wrote; then by message: every code commit of the three. Two commits of 03 belong on 02. `442bd5049` (a restart fabricates no edge) repairs a `master` defect too, but rests on plan 5's power-on rule, so it stays. Each of the 153 was also tried on the new 02 with the old names: of those that touch the application, only the successor fix, a rename follow-up and plan 5's status folds would stand there. Plan 3's fix and performance commits were read as diffs too: they act on code plan 3 creates, or save a constant factor. The other diffs were not read in full.
- **Branch 01:** the same check on 02's rewrites of 01's lines. Nothing has to move there.
- **The order:** replayed as a trial, outside the repository: all 115 commits, then everything moved down, then 02a to 05 on top:
  - 36 steps of 02 conflict, all in the places under "Hand merges". The code ends equal to today's tip except in those places.
  - In every intermediate tree: no name, local helper, test slot, source file or include is used before it exists, apart from what "Hand merges" lists. The check was proved with planted defects. No caller lands on the wrong side of a change to a function's parameters (22 such changes in headers and the Python client). Where two commits swap places and the tests of one call a function the other changes (104 pairs), no test was found to need the fix that now comes later.
  - The tests of the review's fixes, which move early, were read for fixes that now come after them: none depends on one. The 12 `.sv` goldens of 152 do not depend on 79, which changes only positions.
  - 10 steps of 02a to 05 conflict, listed in step 7. Repeated on the rewritten 02c to 05: the same 10 steps. The tips of 03, 04 and 05 end equal to today's except in the conflicting places, where the trial does not merge by hand.
  - The successor fix and the harness's teardown were tried at their own places in the order too.
  - Not compiled and not run.

## Rules used

- **Fold** when the late commit repairs, completes or re-comments what a branch commit wrote or claimed.
- **Keep** when the defect is `master`'s and distinct, placed beside its relatives.
- **Split** when one commit holds two defects, or its hunks belong to different commits.

## Folds

| Target commit | Folded in |
|---|---|
| mcp: client's command models and the schema follow the server | list_connections in the union; client refuses non-finite numbers |
| mcp-client: response longer than 64 KiB | stderr drain past the limit; long-response guard measures the compact line |
| mcp: one request per pass of the event loop | stdin pauses at 256 lines; the stdin test drains directly |
| mcp: validate every property before setting any | schema colour enum and trigger pattern; appearance_index past int |
| serial: refuse port counts a type never has | `ICLoader.cpp` half of docs(serial) |
| editor: many-triggers placeholder | own multi-character trigger shown as its name |
| editor: set only the field changed | slider without its handle held; trigger held as key sequence (App part); docs(editor) slot comments |
| scene: refuse a duplicate Tx label | perf: label edit does not walk the scene |
| editor: warn of a duplicate label when the field is left | leaving by Tab warns |
| scene: record every input operation | press commits the label first; before snapshot at the header's version |
| view: wheel zoom keeps the point | wheel test offscreen; right-to-left zoom; QC.4a from 02b (gives it its title) |
| scene: hit test answers the topmost item | morph shortcut selects by id |
| simulation: rebuild keeps each clock's level and phase | resume after a paused edit; rebuild while stopped counts as a pause |
| wiring: default leaves a connected input on its wire | reload keeps a connected output (title becomes "a connected port") |
| core: priority walk | `Priorities.h` half of docs(sim) |
| wiring: attach/detach refreshes one wire | docs(port) comment |
| scene: setting a position is exact | snap past int; snap to +0; MCP move and IC placement past int |
| commands: deduplicate in linear time | `Commands.cpp` half of docs(sim) |
| scene: rendering past int's range | clone drag's hot spot |
| scene: report shared Tx channels | load_circuit duplicate-label test |
| ic: preview rendered when first shown | only the loaded IC renders one (superseded by it); empty or oversized definition not read again; a picture gone since the load shows its default (part of EB.14, from 02c) |
| waveform: combinational fill's undo | dropped columns put back |
| serialization: five load tests | unknown element type refused by name |
| serialization: load drops a wire it cannot attach | `Serialization.cpp` half of docs(serial); paste test |
| serialization: fuzz regressions reach their defects | banner; header |
| fuzz: coverage round as a script | rounds rule (README, CLAUDE.md); peak memory; reseeding; seeds in their own folder |
| fuzz: `.panda` mutator | decoded body to libFuzzer |
| fuzz: ic_blob | preview |
| fuzz: ic_registry | raw.panda; path note |
| fuzz: codegen | throw list |
| fuzz: round_trip | trap on an unreadable first save |
| fuzz: copy_panda | naming files read back |
| fuzz: undo | `FuzzUndo.cpp` part of the trigger fix; the scene polished before its workspace goes (from 03) |
| fuzz: whole-file harnesses load beside the circuits | ic_blob does too |

- **Split by directory:** "harnesses remove their temporary directories" goes to the commit that created each directory. `FuzzCodeGen.cpp` has two: `g_dir` goes to codegen (189b), `g_circuitDir` to the whole-file commit (189g), which creates it.
- **Merged siblings:** "key typed into the inline label editor is text" + "space typed into a focused widget is text, not a pan". New title: "fix(scene): a key or a space typed into a focused text field is text, not a trigger or a pan".
- **Hunks moved to the commit that first wrote the same code by hand:**
  - `FuzzCircuitDir.h` and copy_panda's `FuzzICFile.cpp` hunk go to ic_file.
  - `PandaMutator::isPandaFile()` and undo's `FuzzICRegistry.cpp` hunk go to ic_registry; undo's `FuzzCodeGen.cpp` hunk goes to codegen.
- **Split in two:** "a report of unchanged bytes pushes no undo step, and an IC file made again reaches its instances" (`ICRegistry.cpp`):
  - (a) the byte comparison in `onFileChanged()`, `cachedFileBytes()` in `watchFile()`, the test helpers, `TestICInline`'s rewrite, and the identical, touch and rename tests;
  - (b) `m_absentFiles`, `onDirectoryChanged()` and `testDeletedFileKeepsInstanceAndStack`.

## Changes at the tip

**Moved down from `02b-qt-ceiling`, `02c-exception-boundaries` and `03-element-types`**, where they were found. They repair `master` or this branch and need nothing from the later branches:

- **QC.4**, "resizing the scene keeps the view where it is": a commit of its own. Its tests need the `sendDragEvent()` helper, which "the scene draws the drag's picture" (02a to 02b) adds to `TestSceneDropHandler.cpp`: the helper comes along, the rest of that feature stays.
- **QC.4a**, "a zoom keeps the point it pivots on still": folded into 72, whose wheel-only correction it replaces with `zoomToLevel()`. 72 takes its title. Its `CLAUDE.md` note on GCC 13.3 comes with its test.
- **QC.2d**, "the two growth tests over a paste's undo and loadList() report their times on every run": its `TestCommands.cpp` part goes to 113, its `TestScene.cpp` part to 200.
- **The blocker tests' leak**, part of 02b's "use Qt 6.12.1" (`471ad1cbd`), whose message does not mention it: the `TestSimulationBlocker.cpp` hunks become a commit of their own, "the blocker tests free their scene". Four tests leak their scene because a comment says `Simulation` owns it; it never has. The file is the same on 02, so the hunks apply as they are.
- **The preview part of EB.14**, from 02c's `abf2dc0cf`: folded into 146, which caused the defect. `master` drew an IC's preview as it loaded; 146 reads the file again at the first hover, where a picture deleted since is reported and the IC loses its preview. What moves: `SerializationContext::fallBackOnFailedFiles` with its check in `deserialize()` (calling `reportFailedPicture()`, its name on 02), `renderPreview()` setting it, and `testAPreviewShowsTheDefaultForAPictureThatIsGone`. Its comments on 02 name only the preview. The restore part stays in 02c, since it is built on that branch's `withCarriedFiles()`; that commit's title and message lose the preview.
- **The successor lists** (SUCC), 03's `8ad0651ca`, "list each source's successors in time linear in its wires": a commit of its own after 113, whose `ThreadCpuTimer` its tests use. `master` finds a repeated successor by searching the list, in `Scene::sortByTopology()` and `Simulation::buildSuccessorGraph()`, quadratic in a fan-out like the defects 113, 123 and 138 fix. On 02 it uses the old names (`GraphicElement`, `graphicElement()`, `Node::setWirelessMode()`).
- **The harness's teardown** (POLISH), 03's `7b7ffad9a`, "polish fuzz_undo's scene before its workspace goes": folded into 148, which wrote the harness.

The rows QC.2d, QC.4 and QC.4a of `LEDGER_02b_qt_ceiling.md`, the preview half of EB.14 in `LEDGER_02c_exception_boundaries.md`, and these two commits in P3.9j of `LEDGER_03_element_types.md`, then say that the fix moved to 02, naming its row there. The open VIEW findings of `REVIEW_02b_qt_ceiling.md` about the two view fixes are not solved by this move, but their fixes then belong on 02.

**Stale texts**, each corrected in the commit that wrote it or made it false:

- **235:** the comment in `testTileGridHiddenForAMultiSelectionOfMultiStateElements` (`TestElementEditor.cpp`) points at a `beginMacro` that 235 itself removes. Keep the invariant, drop the pointer.
- **78:** the comment in `TestMinimapWidget.cpp` says a position in a scene snaps to the grid. 14 wrote it when that was true; 78 makes it false, so 78 removes it.
- **216:** the misaligned "retired" cells in the regressions table of `Tests/Fuzz/README.md`.

## Final order

Numbers are positions in `git log --reverse 01-characterization..21ba7b58f` (today's tip). Each bracket is one new commit, its target first. Letters are parts of a split commit. QC.4 and QC.4a are the two view fixes from 02b, "leak" the blocker tests' fix from 02b, EB.14p the preview part from 02c, SUCC and POLISH the two commits from 03. *Italic* = the 16 standalone review fixes.

1. **Build, MCP client and transport** (10): [97] [3] [4] [5] [9] [7 278 279] [10] [87 280 281] [16] [197 282 310]
2. **Elements** (10): [12] [18] [21 263a] [32] [50] [52] *[285]* [54] [208] [218]
3. **Simulation and wiring** (6): [58 181 267] [60] [62 271] [64 264a] [85 261] [leak]
4. **Undo and the property editor** (15): [23] *[252]* [25] [26 276] [28] [39] [35] [37 183 273a 275] [42 191] [44 283] [48] *[251]* *[253]* *[286]* [235]
5. **Scene bounds and input** (5): [13] [14] [30 257 274] [74 298] [76]
6. **Code generation** (6): [66] [68] [70] [152] *[268]* *[270]*
7. **Placement and view** (9): [78 115 187 249] [79] [81] [92] [111] *[284]* [QC.4] [72 206 297 QC.4a] *[272 300]*
8. **MCP server** (4): [46 258 277] *[256]* [245] *[287]*
9. **Commands, clipboard, int range** (8): [109] [113 264b] [SUCC] [123] [117 296] *[288]* [200] [202 289]
10. **ICs** (12): [56] [83] [134] [138] [146 136 295 EB.14p] [144] [237a] [237b] *[259]* *[260]* *[266]* [240]
11. **Saving, audio, waveform, interface** (11): [89] [247] [129] [90] [233] [1] [239 250] *[269]* [227] [229] [210]
12. **Fuzz harnesses** (17): [94] [95] [100 99 164 167 293] [101] [103 185] [105 156] [107] [119] [121] [125 292 262a 189a 148a] [127 262b 189b 148b] [131 255] [140 189c 142a] [142 294 189d] [148 273b 189e POLISH] [154 254 189f 189g] [161]
13. **Load tests** (3): [213 291] [215 263b 309] [216 290 308]
14. **Docs** (4): `PLAN_02` (with the `.claude/` parts of 99 and 247); release notes; rendering baseline; last, `LEDGER_02` with the audits and one log line for this reorganization.

The standalone review fixes have no ledger rows today, so they get P2.110 to P2.125. QC.4, QC.4a, the test leak, SUCC and POLISH get P2.126 to P2.130.

**Order that must hold:**
- 58 and 60 before 37, which 58 partly rewrites, and 39 before 35, whose test it inverts.
- 14 and 78 before QC.4, which rewrites `resizeScene()` and uses `snapToGrid()`; QC.4 before 72 + QC.4a, which builds on it; 72 before 300, which uses its test helper.
- 39 before 146 + EB.14p, which needs the report 39 adds to `deserialize()`.
- 64 before 79, for the shared `.payload` goldens.
- 161 (the kept fuzz inputs) after the harnesses: its inputs are in the layouts 119 and 140 introduce, so they cannot go with the fixes they guard.
- 13 before 14, 14 before 78, 76 before 83, 109 before 144, 113 before SUCC, 123, 138 and 200, 129 before 131, 89 before 247, 213 before 215.

## Hand merges

- **Neighbouring tests:** reordered commits that insert tests side by side (`TestCommands`, `TestScene`, `TestIC`, `TestElementEditor`, `TestSimulation`, `TestSerialization`, `TestGraphicElement`, `TestElementAppearance`, `TestSceneDropHandler`, `TestGraphicsView`).
- **Shared text and goldens:** `Tests/Fuzz/README.md`, `coverage-round.sh`, `strings.txt`, `mcp_responses.txt`. Take golden lines from the change that causes them.
- **35:** its morph test is written with the result 39 already gives, without the "§12 of plan 2" comment.
- **189a, 189b, 154:** 189's hunks quote what 154 adds later. 125 and 127 take only the change to `g_dir`; 154 writes its comment and `g_circuitDir` in the final form.
- **37:** its no-rebuild comment and test name are written as 58 leaves them.
- **58:** the flag is `m_freshStart` from the start (60 renames it today).
- **62 + 271:** the comment in `Port::setDefaultStatus()` names `updateConnections()` until 85 + 261 change it to `revalidateStatus()`.
- **213 + 291:** bring the `loadErrorOf()` test helper forward from 216.
- **7 + 278:** the fields 46 changes later keep their older types.
- **EB.14p:** the comment above the check in `Serialization::deserialize()` stays two lines long on 02, so 02c's exception inventory keeps its line numbers.
- **QC.4:** the view behaviours' golden (`Tests/Integration/GraphicsView/behaviours.txt`) has never existed in this state, since QC.4 now comes before 72. Build this one commit and generate it by running its test. After 72 + QC.4a it must equal 02b's current file.

## Steps

1. **Fix the leftovers on 02c to 05.** Check first that no branch has moved and that the other session is not working on them. Back up 02c to 05 as `refs/backup/leftovers-pre/<branch>`. Make the fixups in a scratch clone and fold them in one rebase from `02b-qt-ceiling` with `--autosquash --update-refs`.
   - **`ca97fe64a`** (02c, the two-phase restore):
     - **The check.** A snapshot cut inside a type's own fields is taken as read: `readBoundedMetadata()` stops silently and nobody looks at the stream afterwards. `GraphicElement::readRecord()` checks after `readTrailer()`, through a new `GraphicElementSerializer::validateTrailer()` beside the other `validate*()` functions, with the message 03 already uses ("Stream error reading parameters at position %1"). The path through copies needs nothing more: it loads through the same `readRecord()`, and an IC's name is the last entry of its map, so a cut there is already refused. 03 to 05 have the check in `readParameters()`.
     - **Test** in `TestCommands`: `testUndoWithAParameterBlockThatDoesNotReadChangesNothing`, brought forward from 03. It must fail with the check removed.
     - **Comments** that name the removed `loadNewFormat()`: in `GraphicElementSerializer::save()` and `FuzzStructured.cpp`. They name the function that does the work now, without line numbers.
     - **Records:** the new string's line in the translatable-strings golden, and a row for the new throw in the exception inventory, with its counts.
     - **Message:** one text. The `squash!` line goes, and so does the paragraph saying every snapshot is read twice.
   - **`83cc5be79`** (03, the rename): the 15 golden lines go back to the contexts the code keeps, `GraphicElement` and `GraphicElementSerializer` (`Tests/Integration/TranslatableStrings/strings.txt`). The include order is corrected in `FuzzOldFormat.cpp`, `FuzzStructured.cpp` and `ICLoader.cpp`.
   - **`0f0082d69`** (03, parameters by schema): `validateTrailer()` becomes the check this commit has in `readParameters()`. Its test replaces the body of the one from 02c.
   - **`95d989778`** (03, "the rename reaches the names the 02 branch added") is dropped, since `83cc5be79` does its work now. Its include order goes there; its line in `TestElementHandler.cpp` goes to `f36748715`, which removes the other casts of that kind.
   - **Exception inventory:** each branch's last re-line commit (`0f9c220c8`, `b870ce5b8`, `846946222`, `5da160b4b`) holds the lines at its branch's tip, which repairs the four stale rows at 02c's. `c30ce928c`, 05's re-line for 02's snapshot and stdin fixes, is then dropped. It also changes line numbers inside the prose, which the script does not check: those go to the same four commits.
   - **Docs:** `FUZZ_ROUNDS_02.md` and `REVIEW_02_master_fixes.md` on 05 say that the rounds are postponed by the user, and the six missing harnesses get their round 2 rows. `LEDGER_02c` logs the restore and its check under EB.5.
   - **CI:** the runs of the 17:47 push are read if they have finished. A failure there is fixed here, in the commit that owns it. Nothing waits for them.
   - **Verify** before going on, as under "Verification".
2. **Work in a scratch clone** under `/var/tmp/wiredpanda-scratch/reorg02/`, as on 2026-12-10. Back up 02 to 05, as step 1 leaves them, as `refs/backup/reorg02-pre/<branch>`.
3. **Prepare:** split the mixed commits by file or hunk; drop `.claude/` from 99 and 247.
4. **Rebase** 02 onto `01-characterization` with the order above (`GIT_SEQUENCE_EDITOR`). Resolve each conflict to the content that commit's message describes. First do it without the changes at the tip and compare the result with the old tip. Then fold those changes in.
5. **Rewrite the targets' messages** so each describes the whole commit. Drop what is stale: "Windows reader still queues", "No test" on the snapshot fix, "five" load tests (now six), and the two in-message hashes. Also what the new order makes false:
   - **35** says a restore whose picture is gone throws until plan 3, and describes that test. 39 now comes first, so the undo shows the default.
   - **39** counts the morph's undo and "four tests"; the morph's test is now 35's.
   - **58** counts three fast-path tests; the `SetPropertyCommand` one is now 37's.
   - **146** says 136's test becomes another; with 136 folded in, only the new test exists.
6. **Write the docs commits:**
   - `LEDGER_02`: rows P2.110 to P2.130, the preview in P2.77's row, and the audit's "new commit" rule corrected.
   - `PLAN_02`: a section for each new row, added at the end of its chapter so no section is renumbered; its line in §9 (goldens); and its place in §13, which lists the fixes each later plan keeps.
   - `RELEASE_NOTES`: an item for each of the 16 standalone review fixes, the two view fixes, the successor lists, and P2.109 (the save on Windows). The notes have none of them today. P2.77's item says what the preview shows when a picture is gone.
7. **Restack 02a to 05** with `git rebase --onto <new 02> <old 02> 05-semantics --update-refs`. Drop the three moved commits from 02b; "the scene draws the drag's picture" loses the test helper that moved, and "use Qt 6.12.1" the blocker-test hunks. In 02c, `143e76461` (which renames `reportFailedPicture()`) keeps the new check, and `abf2dc0cf` keeps only its restore part. Drop the two moved commits from 03, and from its `51fcd2ec6` the line "A buzzer's teardown no longer crashes", a leftover under plan 2's notes that repeats their item for P2.6. 03's rename commit (`83cc5be79`) renames their lines too. The successor fix loses its inventory hunk as it moves to 02. Conflicts to expect in the code, from the trial:
   - `TestSceneDropHandler` (`a34f4188e`, `c28405c2a`) and `TestSimulation.h` (`442bd5049`): tests side by side.
   - `CLAUDE.md` (`471ad1cbd`, `7a33c28a2`): keep the GCC 13.3, C4702 and `windows.h` notes, in today's order.
   - `Serialization.cpp` (`143e76461`) and `SerializationContext.h` (`abf2dc0cf`, `e3cac356b`): the preview check.
   - `Scene.cpp`, `Simulation.cpp` and `TestUtils.cpp` (`83cc5be79`, `8bbddf240`): the successor lists under the new names.

   Update the plans and ledgers of 02b, 02c and 03 for the moves.

   **Exception inventory:** the successor fix moves six sites in `Scene.cpp` and `Simulation.cpp` on 02c and three on 03 to 05. The four re-line commits at the tips take in the new lines. Commits between them that rewrite those rows conflict; keep their text and the new line numbers.
8. **Move the local branches** 02 to 05 and verify. Done locally. Both steps' backups were deleted on 2026-12-18 at the user's request, with the `refs/import/` references: the post-step-1 comparison reference was `s1-05` at `721c21afa`, which is still an object, so the comparisons can be redone by that hash.

## Verification

**After step 1**, in the scratch clone:
- Build 02c's tip and run `TestCommands`, `TestGraphicElementSerializer` and `TestSerialization`. Remove the check once: its test must fail.
- Build all targets and `translatable_strings_lupdate` at 05's tip, then run the full suite with `WIREDPANDA_REQUIRE_STRINGS_CATALOG=1`, so that the golden is compared instead of skipped.
- `python3 Scripts/check_exception_inventory.py` passes at the tips of 02c, 03, 04 and 05, and `Scripts/fix_style.py` changes nothing in the files touched.
- The code at 05's tip differs from `8f9ea866e` only by the two comments, the include order and the golden.

**After the reorganization:**
- Before the changes at the tip are folded in, `git diff <old 02> <new 02> -- . ':!.claude'` is empty. Afterwards it shows only the moved commits and parts, and the three stale texts.
- The code at the tips of 03, 04 and 05 differs from the old tips only by the three stale texts. 02c's tip also shows the two commits from 03, 02b's the preview part too, and 02a's everything that moved.
- Every old code commit is in exactly one new commit (a split one, once per part).
- `git grep` finds no conflict marker in any rewritten commit.
- On each new commit, every QTest slot declared in a header is defined in its source, and every test its message names exists.
- `python3 Scripts/check_exception_inventory.py` passes again at those four tips. Commits inside the branches are not held to it: most fail it today.
- Only QC.4's commit is built in this part, to generate its golden. The other checks compare code and text.

## Not in this plan

- **AU.40** (Set Length and Auto Crop push no undo step) is open with no owner. Plan 2 cannot land until it is fixed, dropped or given to a later plan.
- **The fuzz rounds**, postponed, and the three decisions open in `.claude/FUZZ_ROUNDS_02.md`: the undo's replay cost, the harnesses' 30 s limit and the `llvm-cov` names. When they resume, a harness change belongs to its harness's commit in block 12, a new limit to 100, and a cheaper replay to 02c's restore commit. If the layout of `fuzz_clipboard` or `fuzz_ic_file` changes, 161's inputs are checked again.
- **Pushing:** the seven branches 02 to 05 were force-pushed on 2026-12-18, each with a lease on its remote SHA (the user's request). `00-plans` and `01-characterization` already matched, and `master` was not pushed.
- **Hashes cited in `.claude/`** and in the messages of 02a to 05: left as they are. Only the new rows P2.110 to P2.130 name their commits. Exception: `6cdf0cf4c`, `40ba0bde3` and `abc46451c` on 02 correct citations that were wrong (92926e1ca is not master's commit; a docs commit is not cited in a Commits column). The plan's docs count of 4 becomes 8 with them.
- Reorganizing 02a to 05 themselves.
