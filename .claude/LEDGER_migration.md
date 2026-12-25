# Ledger: the migration to the new stack

Tracks the rules' §6 (`PLAN_rules.md`). Each phase's differences from the old branch are listed here with their cause.
Status: the rules' §3.

**Old tips:** the tags `archive/2026-12-21/<branch>`: 01 `0f9c290115`, 02 `90dcd81287`, 02a `c1d93ec91e`, 02b
`3240175df4`, 02c `83a04ccc2e`, 03 `7ff15d912a`, 04 `42735a0469`, 05 `b4f7297b64`, 00 `2609592136`, the redraft
`25957a740f`.

| ID | Item | Status | Notes |
|---|---|---|---|
| MG.0 | The old tips tagged; the local suite's baseline on `master` known, so a commit's failure is its own | done | `master`'s code (`83a5d1cec5`), relwithdebinfo, GCC 15, Qt 6.9.3: 216 of 216 pass, no warning. The `TestLanguageManager` failure of earlier logs is not `master`'s |
| MG.1 | Every document of `.claude/` on `00-plans`, recreated from `master` | done | `EXCEPTION_INVENTORY.md` stays with the code from plan 2c on (the rules' §1) |
| MG.2 | `01-characterization`, with P1.50b, P1.51 and P1.53 | done | 23 commits, tip `a741a6db18`; suite 228 of 228. Differences below |
| MG.2a | `02-master-fixes`, with P2.92a | done | 133 commits, then five more (P2.146, P2.148, P2.149), tip `b8c783deed`; suite 228 of 228, MCP client 111 of 111 (before the rebase of 2026-12-23). CI passed before that rebase (`LEDGER_02_master_fixes.md`'s log). Differences below |
| MG.2b | `02a-qt-floor`, with QF.13 | done | 4 commits, tip `e507d539b4`; suite 228 of 228 on the two that change code. Pushed and landed 2026-12-23. Differences below |
| MG.2c | `02b-qt-ceiling`, with QC.14; pushed once, QC.2g and QC.2h dispatched on that tip | done | 4 commits; suite 228 of 228 on the three that change code. Pushed 2026-12-23 at `771ed0307a`, then rebased, pushed at `9b4a26d9be`, then restacked and pushed, tip `cde8cd320c`: CI green but for macos-26, no runner, and the release dry run 51430657893 on every platform (QC.2g, QC.11). Differences below |
| MG.2d | `02c-exception-boundaries` | done | 15 commits; suite 229 of 229 on Qt 6.12.1 and 6.9.3. Its commands' tests written again from intent on 2026-12-24, tip `852786ce8a`, pushed. Differences below |
| MG.3 | `03-element-model` and `04-element-presentation`, from `03-element-types` | done | 03 has 34 commits that change code and two of documentation, tip `0d79e692fb`; 04 has 30 and one, tip `1cce27836b` (P3.31, P4.12). Suite 238 of 238 at the tip on Qt 6.12.1. Differences below |
| MG.4 | `05-ics-and-format`, then P5.20, P5.21, P5.22, P5.11 | todo | 13 commits change code, besides the new steps (P5.23) |
| MG.5 | `06-semantics` | todo | 56 commits change code (P6.65) |
| MG.6 | Each finished branch pushed and green in CI | todo | The new names as new branches; the reused names replace the remote's. To read on the first run of plan 2's code: on Windows, the replaced save target (`5080592d58`) and the zlib build; on wasm, the zlib build; on macOS, the growth the load-list test logs (`3ae3ab9086`). No push compiles with GCC 13 any more: the fresh distro workflow does, started by hand, and whether each finished branch gets that run is the user's to say (2026-12-25) |
| MG.7 | The open findings of the `REVIEW_`, `RESTRUCTURE_` and `ANALYSIS_` files and of the cross-check pointed at the new branches and commits, then fixed or closed | todo | After MG.5 (the user, 2026-12-21). Already fixed on plan 2, found 2026-12-25: SIM-CODEGEN-2 (P2.30a), VIEW-1 and VIEW-4 (P2.48a, P2.48b), DUPES-D57, FUZZ-1 to FUZZ-5 (P2.55, P2.63, P2.67, P2.70, P2.75), and on plan 2a `00-plans:P02a-9` (QF.3's search) |
| MG.8 | `CLAUDE.md` put right in the commits that wrote its lines, found by the validation of 2026-12-25; the file is outside `.claude/`, so each is a fold and a restack | todo | **`f073bdbb3c`, `00-plans`:** compiling a source alone is CI's (its no-unity/PCH job) and the fuzz harnesses run in coverage-guided rounds, as the rules' §3 has it, so `4764c6b6c7` and `68837f6d36` keep only what their code brings; a changed workflow is checked with `actionlint -shellcheck=`, Lint's third job; a GUI class goes in `GUI_TESTS`, which sets its label, lock, fixture and 60 s timeout, any other in `ALL_TESTS` and a label list, and what is silent is a missing label, a missing list entry or a class absent from `CMakeLists.txt` (a missing runner entry fails, "Unknown test class"; a missing `add_test` stops the configure); `GENERATE_EXPECTED_ARDUINO` and `GENERATE_EXPECTED_SYSTEMVERILOG` regenerate as `GENERATE_EXPECTED_SNAPSHOTS` does; QTest drops messages past 2,000 of any kind; a fuzz harness is registered in `merge-corpora.sh` too. **`4764c6b6c7`, plan 1, `master`'s own lines:** parallel runs and output on failure come from `CMakePresets.json`; latches follow the level of their inputs, flip-flops the clock's edge (two places); the clock's example is `Clock::updateClock()`, until plan 4 renames it; the release builds the Sentry SDK from its default branch in every job, with no cache; `fix_style.py` ends `.cpp` and `.h` files, Lint's ruff the Python ones, nothing the rest. **`d04e537ed3`, plan 1:** the strings golden fails on a catalog older than the test binary and skips without one, and reads it in the preset's build directory. **`7013db6678`, plan 2, and `0d79e692fb`, plan 3:** GCC 13.3 is the fresh distro workflow's `ubuntu:24.04` job and the dev container's, not a push's, since plan 1 moved the runners to Ubuntu 26.04 |
| MG.9 | The commits rewritten since their own build (the rules' §3): built and the suite run on each again, or the user's word that a restack which leaves a commit's own change alone is checked at the tip | todo | P1.54, P2.136, QF.14, QC.13 and EB.24 are true of the commits as the migration wrote them. The CI fixes of 2026-12-22, the rebases of 2026-12-22 and 23 and the restacks of 2026-12-23 and 24 then rewrote plans 1 to 2c, and only the tips, and the commits whose own change differed, were built again. The user's word covers the first rebase alone. CI is green on each tip as pushed, but for macOS jobs that got no runner. The fold the rows found on 2026-12-25 wait for rewrites all of them again, so the runs belong to it |
| MG.10 | Coverage-guided rounds of the harnesses changed since plan 2's (the rules' §3): `fuzz_undo` (its commands' refusals, `428121b61b` and `7b45f4c011`; its property edits, `ca0b180c4d`) and `fuzz_round_trip` (every keyed parameter compared, `8b58f79bab`), then a short round of each of the others, whose loads now read records (`8471dfe249`) and use the schema and the presenters | todo | Each was built and started once on its seeds; the rounds that LEDGER_03's P3.10 and P3.18a quote are the old line's. The user postponed rounds on 2026-12-17 and plan 2's ran on 2026-12-22, so these wait on the user's word. Run on `04-element-presentation`'s tip, recorded in `FUZZ_ROUNDS_02.md` |

## Differences from the old branches

### 01-characterization

Against `archive/2026-12-21/01-characterization`, outside `.claude/`. No application code differs.

- New: the body goldens with their masks (P1.50b), the memory probe with its script and README (P1.51), and the kind each
  baseline circuit is declared (P1.53), in the commit that counts the frames.
- `Scripts/check_stack.py`, on `00-plans`: the new branch names, and `00-plans` may move on under the stack while only
  documents change.
- The commit that read ports by status is three (the shared readers' groundwork came apart by intent), and the commit
  that made the tests' log go to its own streams gave its strings-test and main-window parts to the commits they fix.
- Tests corrected in place: a label's transform is also checked while its element turns (TestGoldens); the clone drop is
  skipped on the native Windows platform, where its drag would wait for a mouse (TestPointerSnapshot); two comments on the
  refused connection reworded (TestUpdateChecker, TestUpdateController); two messages no longer print `0x` before a
  value that may be no number (the 8-bit CPU tests).
- No behaviour: includes a source uses added and unused ones dropped, two functions of TestSceneSnapshot and one runner
  entry in their sorted or reading order, one CMake line wrapped, a blank line moved, `generate_perf_fixtures.py`
  executable, the wording of `CLAUDE.md`.

### 02-master-fixes

Against `archive/2026-12-21/02-master-fixes`, outside `.claude/`: 237 files. The old commit is in brackets.

**From plan 1:** the body goldens and their test, the memory probe with its script and README, the declared circuit
kinds and `check_stack.py` (P1.50b, P1.51, P1.53), and the wording corrected there.

**Fixes the old line does not have.** The old 02a to 05 were built on the old 02 without them, so a later plan's commit
that touches the code keeps the fix:

- `d94fc89545`: a press inside the inline label editor closed it (`commitForPressAt()`).
- `75733e98b7`: a scene the element editor had left still opened its truth table.
- `a67b47f47d`: the undo of a rotation past a full turn left another angle.
- `e58193759d`: a view following a point past int's range scrolled the wrong way (`GraphicsView::scrollByDrift()`).
- `754608c45a`: an IC on a file was replaced by an embedded one of the same name on a reopen, an undo or a tab's save.
- `cf737678a9`: a migrated IC file lost its list of files and its waveform's name.
- `d9c589fc50`: embedding a file told circuits apart by name, so a blob could hold the wrong circuit or lack one.
- `ee7e764969`: renaming an embedded IC renamed its key inside other blobs but not the elements naming it, and the
  project no longer opened. `renameBlobReference()` is gone, with the test of it.
- `0fe56c9142`: embedding a file of format 4.6 put a header on it under which its wires did not read.
- `f4b5ed5737`: the undo of a delete threw when an audio box's sound or an IC's file was gone. Plan 5's snapshots, which
  carry the files an IC read, take the place of its IC half (`keptFiles`).
- `ac081111ca` (P2.135): Set Length and Auto Crop are undo steps, through `SetGridCommand`; `setLength()` no longer runs
  the simulation itself.
- `893ab0bb31` (P2.150): an IC names the pictures and sounds used inside it, and a save, an added IC file and "Make
  self-contained" take them along.
- `64b4fd657f` (P2.146): the undo of a delete restores an IC when a file nested in it is gone.
- `befb43a2d2`, `30a99c9691` (P2.148): a refused Tx label takes back what was typed on the way to it; a pan at the end
  of int's range stays there.
- `b88a020c8e` (P2.149): `save_circuit` reports a save that wrote nothing.

**Commits that do more than the old one, or another thing:**

- `048d859f58`: a rotary's bounds take in only what it paints, so a plain rotary's do not grow: 208 lines of
  `layouts.txt` and two of `mcp_responses.txt`, every one an InputRotary's, stay as on `master`.
- `01e8ca12bd` (P2.92a): the bundled pin letters are marked `pin-label`, a name no drawing tool gives; the twelve Memory
  pictures and the check that a custom picture's group named `label` is turned once.
- `0f30eb3ec0`: a rebuild while stopped always records the pause, so `start()` has no branch that resets the clocks.
- `4055ec1be9`: a rebuild keeps only the outputs that are Active or Inactive, so a loop left Unknown settles after the
  edit that removes its cause. Plan 6's power-on Unknown goes over it.
- `cd3983ebe3`: an unwired output given the default it already has keeps its simulated value.
- `eb65d26575`: a change of language leaves no old placeholder in the audio and wireless combos.
- `ac75a38c52` (6d6098c868): the release of a key that went down as a trigger before the label editor opened still
  releases its button.
- `e2b6cd3a1f` (4117d82963): a trigger with a newline at its end is refused.
- `d2b234e3b4` (b9c089ef4e and d41215d186): an IC's preview too, and an extent far along one axis keeps a pixel along
  the other, without which the image export threw.
- `42586e4e7e` (e72757a5bf): a preview also falls back for a sound that is gone and for a file gone from a nested IC.
  Plan 5's `s_icRestoring` and this commit's `s_readingForPreview` do one job and become one flag.
- `67b95e1416` (827bdd514e): the cached bytes stay while a file is gone, so the same file back adds no undo step.
- `9604dfb1a1` (92efc8cc49): the ICs already on a file reload in the step that extracts over it.
- `69ebcb4182` (ef1cb7f688): selecting a waveform's row after an MCP client deleted its input crashed.
- `a82db7f0df` (9353460c38): `fresh-deps.yml` installs `zlib1g-dev`, and a payload one byte short is a case.
- `c1199949ce` (df9a251e5b) replaces that commit's way: it marked the rolled-back ICs as holding the old bytes while
  they held the new circuit, so they never reloaded. The registry now takes the blob after every IC has loaded it.

**Done another way, with the same result:** the combinational fill's undo is one command holding the length and the
values before and after (`SetGridCommand`, for `SetLengthCommand`); `MorphCommand` hands its elements over as owning
pointers; a blob replaced by a registration is one optional member; the rotary's mark and arrow are named constants; a
drag's hot spot is a function of its own (`dragHotSpot()`); `ElementHandler` checks its ranges through one helper; the
appearance tile grid's branch changes the one selected element, with no loop (P2.103).

**Commits split, merged or moved:** old 64a2ab9f95 is three (`e6b00166b6`, `e08a731cb5`, `ebfc229bf8`); f978415470 and
fc3d87a0d0 are one, as are 726e7d788e, 11255fa798 and 5f2670c6c5; d41215d186 is in `d2b234e3b4`. The wireless channel
scoped to its IC comes before an Rx read over a wire, and the position order before old b6ffab0d3a, so no commit between
exports a wrong channel. The clipboard and codegen seeding of the fuzz scripts is in the commits that add what it needs.
`b35a98cb0c` gives the graphics view's tests the offscreen platform in CTest; the old line did so in f978415470, and the
recreated commit had left it out.

**Tests:** 29 of the old names are gone. One went with `renameBlobReference()` and one now checks the opposite, that a
rename leaves the other blobs as they are; the rest have the same check under another name or as data rows (the table
below). Four fuzz harnesses (clipboard, ic_file, round_trip, undo) only load a circuit of more than 250 elements, and
`fuzz_ic_registry` a definition of more than 16 (`Tests/Fuzz/CircuitSize.h`; the old line bounded bytes, or 1,500, 2,500
and 50 elements); the others have no bound. `ic_heavy.panda` is out of the seed corpus, 409 files. `fuzz_round_trip` and
`fuzz_undo` compare more (properties set before the save, the state after everything is undone and redone, file-backed
ICs that are really loaded); two clipboard regression inputs stand for the old line's four, `fuzz_ic_file`'s one
unchanged.

| Old name | Now |
|---|---|
| `testAPreviewShowsTheDefaultForAPictureThatIsGone` | `testAPreviewShowsTheDefaultForAFileThatIsGone`, four rows |
| `testCommitWhenWrittenReplacesATargetTheWatcherHolds` | `testCommitWhenWrittenReplacesTheTarget`, a row |
| `testDeletedFileKeepsInstanceAndStack` | `testAFileMadeAgainReachesItsInstance`, two rows |
| `testEmbeddedICResolvesDependenciesWhereItsInstanceDoes` | `testCreateEmbeddedICResolvesDependenciesWhereItsInstanceDoes` |
| `testExtractToFileReloadsInstancesFromTheWrittenBytes` | `testExtractingOverAFileReloadsEveryInstanceOfIt` |
| `testExtractedFileIsWatchedSoLaterEditsReachTheInstances` | `testAChangeToAnExtractedFileReachesItsInstance` |
| `testFinishingOnAnotherTxsLabelWarnsAndRestoresTheField` | `testLeavingTheFieldOnAnotherTxsLabelWarnsAndRestoresIt` |
| `testGeneratePreviewPixmapScalesAnExtentBeyondIntRange` | `testGeneratePreviewPixmapFitsAnExtentBeyondIntRange`, 10:1 |
| `testHandleExportImageSvgOfAnElementFarAwayKeepsAPositiveSize` | `testHandleExportImageSvgOfAnElementFarAwayKeepsItsSize` |
| `testIdenticalRewriteAddsNoUndoStep`, `testTouchOnlyAddsNoUndoStep` | `testReportOfUnchangedBytesChangesNothing`, rows |
| `testKeyPressOnTheLabelEditorIsTextNotATrigger` | `testKeysTypedInTheInlineLabelEditorAreText` |
| `testMorphSelectsTheMorphedElementUnderALaterElement` | `testMorphSelectsTheMorphedElementWithAPortAtItsCorner` |
| `testPasteOfAWireWhoseFarEndIsNotCopiedAddsNoPortlessWire` | `testPasteOfAWireWhoseFarEndIsNotCopiedAddsNoWire` |
| `testRebuildWhileStoppedDoesNotReplayTheStoppedTime`, `testResumeAfterAPausedRebuildKeepsClockPhase` | `testRebuildWhileStoppedKeepsClockPhase`, four rows |
| `testRegisterBlobCommandOverAnExistingNameKeepsIt` (`TestICInline`) | `testUndoOfARegistrationGivesBackWhatTheNameHeld` (`TestICRegistry`), three rows |
| `testRenameBlobSkipsSiblingBlobPredatingMetadata` | gone with `renameBlobReference()` |
| `testRenameBlobUpdatesNestedMetadata` | `testRenameBlobLeavesOtherBlobsAsTheyAre`, the opposite |
| `testRenameOverReloadsInstance` | `testRenameOverAWatchedFileReloadsItsInstanceOnce` |
| `testSearchLabelsFollowTheTheme` | `testEveryLabelFollowsTheTheme` |
| `testSetElementPropertiesRefusesAPictureThatDoesNotLoad` | `testHandleSetElementPropertiesRejectsAPictureThatDoesNotLoad` |
| `testTriggerEditUndoRestoresAKeyWithNoText` | `testSetPropertyCommandRestoresAKeyWithNoText` |
| `testUndoAndRedoRefillTheColourField` | `testUndoAndRedoRefillTheFields` |
| `testUndoCombinationalRestoresColumnsItDrops`, `testUndoCombinationalRevertsColumnGrowth` | `testUndoRedoCombinational`, three rows |
| `testUndoOfAPasteMakesNoWholeSceneQuery` | `testUndoOfAPasteMakesNoWholeSceneQueryPerItem`, none asked for, one before |
| `testUpdateCommandKeepsAWiredOutputAtItsSimulatedValue` | `testUpdateCommandKeepsOutputsAtTheirSimulatedValues` |
| `testWirelessNodeCycleReadsEachOthersVariable` | `testNodeCycleReadsEachOthersVariable` |

**No behaviour:** comments that had gone stale, includes, line wrapping, the order of functions and declarations, the
wording of `CLAUDE.md`, `DEVELOPER_GUIDE.md`, `MCP/README.md` and the test and fuzz READMEs, and the MCP client's tests,
which report every failure they find. Figures of the old messages that were not measured again are not in the new ones.

### `02a-qt-floor`

Read change against change, the old line's on the old plan 2 and the new one's on the new, since plan 2 lies under both.

- `a0e588bb1c` also removes the blur masks of the body goldens (QF.13), two checks for an older Qt in tests the old line
  did not have (`TestSerialization`, `TestMinimapWidget`), `TestICRegistry`'s use of the wrapper, and the `TestUtils.h`
  include of `TestSceneDropHandler`. The three `setActiveWindow()` calls, in the old code commit, are here.
- `f3ccfd8342`: the paragraphs a later commit wrapped are wrapped; the developer guide's tools leave CMake to the
  recipe, which installs it.
- `e507d539b4`: `aqt` and `aqt-macos` are one job with a matrix, and the `ldd` check does not name the Qt version, so
  plan 2b's change of Qt leaves the workflow alone.
- The old closing commit, the plan's documents, is on `00-plans`.
- No behaviour: the wording of comments in `ThemeManager`, `CMakeLists.txt`, `build.yml` and three tests, and of the
  developer guide's theme and workflow passages.

### `02b-qt-ceiling`

Read change against change, as 02a.

- `a4fd699520`: previewing an IC turns the file migration off, where the old line's drag over the scene rewrote an
  old-format file on disk; a drag whose payload does not read, or a copy-drag from another process, shows nothing
  instead of throwing from the drag event; `ClipboardManager::dragHotSpot()`, which nothing calls any more, and its
  test are gone.
- `7d28aa6efe`: `libva2` and `libva-drm2` also in `BUILD.md`'s Ubuntu recipe, the dev container and the coverage and
  CodeQL jobs. The advice to use Qt 6.9.3 on a system with an older glibc is gone, never having been tried, and what
  6.12.1 needs is said instead. Qt SVG is named as part of the MSVC build in the three languages, two of which left it
  out. The old commit's warning in two truncated-stream tests is not needed, and `fresh-deps.yml` names no Qt version
  to change.
- `3006364638`, now `721f581841`: the version comparison is Qt's own; the test adds patch releases and macOS 26. The
  release builds the Sentry library with the same target, and its validation checks every binary of the bundle.
- `771ed0307a` is QC.14, new.
- The old closing commit's build documents are in `7d28aa6efe`; its plan documents are on `00-plans`.
- No behaviour: the wording of comments, of `CLAUDE.md` and of the developer guide.

### `02c-exception-boundaries`

Read change against change, as 02a. The old line's 33 commits that change code are 15; its later corrections are in the
commits they correct.

- Split and joined: EB.5's second slice is two commits, `8471dfe249` for reading an element whole and `870be7893b` for
  the commands, which has EB.13 too. The opening fixes are one commit, as are the paste, palette, drag and drop fixes
  and the missing sub-circuit's. EB.10 comes after EB.5.
- `e6855bb974`: `AudioBox::load()` has no `catch` of its own left.
- `c2e52d8fc2`: plan 2 kept each IC file's last bytes on the scene; the snapshot's replace them, so a restore gives what
  the file held at the snapshot and not later. A preview is built from them too, a nested file that is gone included.
- `870be7893b`: an IC keeps its circuit only when every file it read is unchanged, nested ones included, and the record
  has the same pins, whose names stay in the source language. `UpdateCommand` reads the old wireless state into copies.
- `968739f96a`: a redo after an undo that could not take the file back leaves another file at its path alone.
- `6c0bfd847b`: Reload loads the file into a new tab before it closes the old one. Tests for a cancelled and a clean
  reload are new.
- `3674af696d`: the scene refuses a drag that does not read, which it took before; the drop, the add and the drag's
  picture build the element in one place; the payload is tested cut at every length.
- `37378cb360`: the previous autosave outlives a failed write when the project changes directory too.
- `b32a901c05`: a save also copies the files nested ICs read, or writes those that are gone. The old line wrote only an
  IC's own file.
- `78a6e42878`: one function reads a stored type for both readers. The empty metadata a release build returns can be
  asked for a picture's path, which in the old line threw `std::bad_function_call`.
- `e7523cc95d`: the inventory names functions in its prose, since the check compares only the tables' first columns; the
  check also fails on a row given twice.
- Not brought: `c683199a7c` (EB.17), and its test, since P2.144 stopped the rename from reading other blobs; the
  rollback `e1ea6ead00` put around a sub-circuit save's push, whose first redo reads nothing and cannot fail; the inline
  label editor's and the MCP label's tests of a push that drops, for the same reason. Undo tests that plan 2 had already
  are not repeated.
- New tests besides those above: a refused load changes nothing, a wireless node whose old snapshot does not read, the
  history handler's answer for a step given up, a label's undo with a changed nested file and its pins' names.

### 03-element-model

Against the same work in `archive/2026-12-21/03-element-types`, outside `.claude/`. That branch held plans 3 and 4
together, so the trees are compared at the end of `04-element-presentation`; here is what plan 3's commits do
otherwise, by commit. A correction an old commit made to an earlier one of the plan is in the earlier one from the
start.

**Behaviour:**

- `5e484a7019`: the empty descriptor, which a release build gives for a type with none, has a picture path that can be
  called.
- `5e6599dc54`, `0c697bc68a`: the store's index, and `setParam()`'s assertion on a value of another kind, are there
  from the first commit, with `testSetParamRefusesAValueOfAnotherKind`.
- `8b58f79bab`: a record is checked before it is read (`checkRecord()`, `validateRead()`,
  `loadParametersBeforeMap()`), where the old code had trailers and `ElementRecord::keyed`. A truth table's version is
  checked too. New tests: a buzzer's note by name, and a colour an old file holds bare.
- `dbfd5adbf2`: an expectation of the pivot test is corrected, a change that throws is followed by one that is
  reported, and new tests hold a change of the ports alone and a momentary picture.
- `ca0b180c4d`: `SetPropertyCommand::putBack()` takes back an edit of the session, with its test.
- `ec20bf10be`: MCP's keyed properties are a type of the handler's header (`KeyedProperty`), and the client's
  `ElementInfo` has the wireless mode from this commit, which first reports it; `13f1535fe8` leaves its values
  unbounded, as the server reports what an element holds. New tests: a number out of `int`'s range and a mode of 3.
- `51f0d180dd`: the handler owns the property command until it pushes one, and asks whether the element changed before
  it makes a step. Its test of the snapshot rotates an IC whose file has changed, in place of a property that throws.
- `8135ddc01c`: `ParamId::Playing` comes with the audio service, whose `refresh()` sets the picture; a tone and a
  sound start through a function each. The sound test renames its files instead of removing them.
- `d7a989daf6`: `setKeyBit()` goes, and with it the cast to the audio box.

**Tests and wording only:** the undo text of a morph is a fix in `8642e94219`; the developer guide's switch example
changes in `0c697bc68a`; `testAClockTicksAtItsFrequency` is new in `761566c612`; the guide's table loses its flags in
`174fb16195`; `testLoadNoteName` is new in `7ca0142359`; the merged table of slot keys and positions, and the
older-names test's second file, in `7303afb20d`; `3e951dca84` holds the four scene tests that old commits added later;
`6e5d8a5656` has two more hover tests; figures of instructions measured on the old branch are left out of messages.

**Found as the commits' breaks ran, so in no old commit:** in `3c02b943be` the press test of a rotary also presses it
at its last output, which selects the first again; in `6e5d8a5656` two tests of the inline editor that plan 2 brought
open it on an LED, since the scene does not edit a gate's label, which it never shows; in `d7a989daf6` the toggle
command's check of the type is equivalent to its check of the position in a release build.

**Moved between the plans:** the presenter's `activationAt()` is plan 4's (P4.6a), not in `3c02b943be`; the assertion
in the old commit of the shared test helpers is in `5e6599dc54`, the rest in `6bdf42e2f3`.

### 04-element-presentation

Against `archive/2026-12-21/03-element-types`, outside `.claude/`, by commit, as above. The old branch's later
corrections to a commit of this plan are in that commit from the start: the variants' budget in bytes and the single
variant of a picture without labels in `e8cdd77e03`, the footprint drawn as measured in `ca714991cf`.

**Behaviour:**

- `e8cdd77e03`: past its budget the picture library drops the variant shown least recently; a picture larger than the
  whole budget has a test.
- `9ff3ba8713`: a file's entry goes with the last element showing it.
- `e023defc99`: an LED offers no state named "Default", which came from a branch no LED reached; its string goes from
  the catalog.
- `f1411ff5bf`: `restoreParam()` repaints once, as `setParam()` does.
- `f31ecc3299`: the README's example has two switches and two LEDs.
- `e81e405dab`: a morph copies no delay, which only a clock has.

**Done another way, with the same result:** `530a96b88d` the rotary's painted rectangle is a function of its own;
`d6fd9def5b` one list of `Slot`s; `fd0509d572` the rotary's geometry as named constants with one `rotaryTurn()`, the
displays' segments as lists; `ca714991cf` one helper draws the trapezoids of Mux and Demux; `ce19683700`
`drawPackage()` draws the truth table's and the IC's body; `cb783e5a7e` `wavesRect` and `HintLayout`; `9b6c1513e4` the
picture key is plain numbers with a defaulted comparison, a display's colour packed above its segments; `b8f42317c6`
one `gate<fold, inverted>` for the seven gates, `KernelLogic::of()` and `isSource()` as switches; `6d199ba4e4` one
`flipFlop<edge>` for the four flip-flops, the SR latch as two NOR gates; `66cd4519bd` `undefinedSelect()` and
`setEachOutput()`, no public `Element::descriptor()`; `e023defc99` `slotFor()` gives an LED's slots to the picture
shown and the states offered; `f1411ff5bf` `InputLevel::drive()` sets what the switch, the button and the clock share;
`04b8d240b6` a reset adds the delay to the phase's start, where the old code took its negative away; `e81e405dab`
`agree()`, `stepColour()` and `setFrequency()`. The constants of `AudioOutput` and `ClockTiming` are lowerCamel, as
the code's others.

**New tests:** `d6fd9def5b` a slot's default; `fd0509d572` a small picture; `ce19683700` an IC with ports on one side
turns about its footprint; `b6faf8b8f4` the label's font is bold; `87baf8798f` the glyph's outline is closed;
`4fc49ee4f5` the scene asks the presenter where a click acts (P4.6a); `66cd4519bd` each output of a truth table reads
the row its inputs name, the last one included, which no test on `master` or since did; `e023defc99` a custom picture
set after another colour shows at once; `04b8d240b6` the inputs' state names; `e81e405dab` numbers of a selection that
agree within rounding, a gate has none of the parameters some types have.

**Tests changed only in form:** `cb783e5a7e` the stacking snapshot; `b8f42317c6`, `66cd4519bd`, `f31ecc3299` loops
over the types that can be built, and arrays of elements in place of arrays of a class; `6d199ba4e4` to `f31ecc3299`
each test builds its element by type; `d70aed4bde` the scene's mute test has a name without the class that is gone
(the cause of DUPES-D75); `f1411ff5bf` the trace test tells inputs by their group, `fuzz_round_trip` by the lock they
have; `e81e405dab` the undo test of plan 2c with a snapshot that does not read sets the frequency of the clock alone,
since a parameter the type lacks now asserts.

**Moved between the plans:** `activationAt()` is `4fc49ee4f5`, a commit of its own, where the old branch had it with
plan 3's operations.

**Not brought:** `TestMux::testMuxUnknownSelectWithAgreeingDataReadsTheData`, which old `a45adfa975` took by mistake
from the semantics plan's work, whose rule it holds (P6.65's row names it). The figures of instructions measured on
the old branch are not in `92a43e9095`'s and `63dd72ae68`'s messages.

**MCP's schema** differs only in the order of keys (`enum` after `description`).

**After the whole tree was read against the old one (2026-12-25)** the commits of both branches were made again with
what that found, each fix in the commit that needed it: seven comments still said `GraphicElement` (`ba1bcb119c`);
nine descriptors kept a comment on a seeding that is gone (`7303afb20d`); ten includes and declarations were no longer
used; the element's methods that no class overrides any more stayed virtual, and are not now (`5237676cd9`,
`04b8d240b6`, `6147ea650a`, `f31ecc3299`), but `parameterChanged()`, which plan 5's P5.11 overrides. Every name in the
documents was looked up in the sources: `CLAUDE.md`'s clock read a member gone since `0c697bc68a`, and the guide and
the tests' README named a struct, a file and an accessor that were gone on `master` (`16780bc07e`). Each branch ends
in the developer guide's chapter (P3.25, P4.10), and plan 3's also in three pitfalls of `CLAUDE.md` that two old
commits had added (`7de65dc927`, `9d690fb81f`).

## Log

- 2026-12-21: the migration approved by the user, with every commit recreated by hand and built in the main checkout.
  MG.1: `00-plans` made again from `master` `f404b5285e` with the redraft's documents, the validation's record beside
  them; the document changes that sat on the plans' own branches are in the files as the redraft left them.
- 2026-12-21: MG.0 done: `master`'s suite passes whole here. MG.2 begun.
- 2026-12-21: MG.2 done, every commit built and tested before the next. Nothing pushed. MG.2a begun.
- 2026-12-22: MG.2a done, every commit built and tested before the next (`9fd601b09d` and `9588c80fa3`, which change
  different files, share a run of the suite; `b35a98cb0c` changes a CTest property and ran its class). Nothing pushed.
  MG.2b waits for the user's word.
- 2026-12-22: `00-plans`, `01-characterization` and `02-master-fixes` rebased on `master` at `4d994d1211`, 13 commits
  on; the old tips are tagged `archive/2026-12-22-before-rebase/<branch>`. Conflicts: `ccache-action` takes `master`'s
  commit, labelled v1.2.28; `dependabot.yml` keeps both sides' entries; one include in `TestWorkspaceManager.cpp`. The
  strings golden's commit takes `master`'s three new strings. No commit was built or tested again, by the user's word,
  so the results recorded here are those of the commits before the rebase. The hashes here and in the ledgers' rows are
  the new ones; the other documents keep the old.
- 2026-12-23: the three branches rebased on `master` at `0a0222f77f`, eight commits on; the old tips are tagged
  `archive/2026-12-23-before-rebase/<branch>`. Eight commits stopped or were changed by hand. In plan 1: the pinning
  commit keeps `master`'s `concurrency` block and pins the new `site-upkeep.yml` too; `TestGraphicsView.cpp` keeps both
  sides' helpers, and the view golden takes the fit row of `master`'s zoom-to-fit. In plan 2: the schema's one copy rule
  beside `master`'s start page; `Scene::circuitBoundingRect()` is `master`'s, which skips a wire with no path yet, with
  our comment; `zoomToFit()` and `showWholeCircuit()` are `master`'s, making room through `growSceneOver()` and bounding
  the level before it is an int; `testZoomToFitCentresTheTarget` asks for the centre at the scene's edge too. The
  messages of P2.33's, P2.48's, the cached bounds' and the resized view's commits say what `master` already does. Built
  and run: the suite on both tips (228 of 228 each) and the view's classes on the resized view's commit; the other
  commits were not built one by one. The hashes here and in the ledgers' rows are the new ones.
- 2026-12-23: MG.2b done, each commit that changes code built and tested before the next. Nothing of it pushed. MG.2c
  waits for the user's word.
- 2026-12-23: MG.2b pushed, and landed at the user's word, who starts MG.2c. Its four commits made, each that changes
  code built and tested before the next; not pushed.
- 2026-12-23: the five branches rebased on `master` at `2144602c2b`, four commits on (the ripple-counter fix, the
  repaired examples with `TestExamples`, an IC test's position); the old tips are tagged
  `archive/2026-12-23-before-rebase2/<branch>`. In plan 1, the three commits that add test classes to the lists take
  `TestExamples` too, and the goldens of the five changed examples (payload, scene, stacking) were generated again by
  the code of the commits that add them, no other golden changing; the simulation traces are the same. The tool pin
  moves to go-appimage's build 955, the digests read from the files and equal to GitHub's. In plan 2, the commit that
  makes an open S, R or T Inactive has its golden from its own code. The other commits are unchanged. Built and run:
  those commits with their classes, and the whole suite on the tip (229 of 229, Qt 6.12.1); the others were not built
  one by one. The ledgers' rows have the new hashes; this file's older entries keep the old.
- 2026-12-23: MG.2d done, each commit that changes code built and tested before the next. Not pushed.
- 2026-12-23: the user had the release build and P2.150 fixed before any push. Plan 1's pin commit packages glycin-ng in
  glycin's place, so the release's Linux jobs stay on `ubuntu-26.04` (QC.17); plan 2 gains P2.150; the Qt 6.12.1 commit
  builds go-appimage's tool with a patch. The five branches restacked by hand on their fixes, the old tips tagged
  `archive/2026-12-23-before-fixes/<branch>` and, before glycin-ng, `archive/2026-12-23-before-glycin-ng/<branch>`.
  Suite 229 of 229 on `02-master-fixes` before the restack (Qt 6.9.3), on `02b-qt-ceiling` (6.12.1) and on
  `02c-exception-boundaries` (both). `02a-qt-floor` was not built after it. The ledgers' rows have the new hashes.
- 2026-12-25: MG.3 done, each commit that changes code built and tested before the next. The user stopped copies of
  the old line's local commits on 2026-12-24, so the code and tests that read as copies, in plan 2c's commands' tests
  and in this phase's commits `530a96b88d` to `8827525aa9` and `b8f42317c6` to `f1411ff5bf`, were written again from
  what each does. The finished tree was then read against the old one to the end, and the commits made again with what
  that found. `6e5d8a5656` to `e81e405dab`, whose code that changed, were built and tested again, one by one.
- 2026-12-25: MG.8 and MG.9 added from the validation of `00-plans`; the old test names and what each is now listed
  under `02-master-fixes`; MG.7 names what plan 2 has fixed already. The baselines of plans 3 and 4 are in.
- 2026-12-25: the differences of `02-master-fixes` name P2.146, P2.148, P2.149 and P2.150, which the old line does not
  have. Documentation only.
- 2026-12-25: MG.10 added, the fuzz rounds owed since plan 2's. MG.2c names plan 2b's green runs, MG.7 one more finding
  closed. Documentation only.
