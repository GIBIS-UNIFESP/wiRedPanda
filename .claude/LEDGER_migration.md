# Ledger: the migration to the new stack

Tracks the rules' §6 (`PLAN_rules.md`). Each phase's differences from the old branch are listed here with their cause.
Status: `todo`, `doing`, `done`, `blocked`, `dropped`.

**Old tips:** the tags `archive/2026-12-21/<branch>`: 01 `0f9c290115`, 02 `90dcd81287`, 02a `c1d93ec91e`, 02b
`3240175df4`, 02c `83a04ccc2e`, 03 `7ff15d912a`, 04 `42735a0469`, 05 `b4f7297b64`, 00 `2609592136`, the redraft
`25957a740f`.

| ID | Item | Status | Notes |
|---|---|---|---|
| MG.0 | The old tips tagged; the local suite's baseline on `master` known, so a commit's failure is its own | done | `master`'s code (`83a5d1cec5`), relwithdebinfo, GCC 15, Qt 6.9.3: 216 of 216 pass, no warning. The `TestLanguageManager` failure of earlier logs is not `master`'s |
| MG.1 | Every document of `.claude/` on `00-plans`, recreated from `master` | done | `EXCEPTION_INVENTORY.md` stays with the code from plan 2c on (the rules' §1) |
| MG.2 | `01-characterization`, with P1.50b, P1.51 and P1.53 | done | 23 commits, tip `3bc7decddb`; suite 228 of 228. Differences below |
| MG.2a | `02-master-fixes`, with P2.92a | done | 133 commits, then five more (P2.146, P2.148, P2.149), tip `dce461f1d0`; suite 228 of 228, MCP client 111 of 111. Not pushed, so no CI run. Differences below |
| MG.2b | `02a-qt-floor`, with QF.13 | todo | 4 commits change code |
| MG.2c | `02b-qt-ceiling`, with QC.14; pushed once, QC.2g and QC.2h dispatched on that tip | todo | 3 commits change code |
| MG.2d | `02c-exception-boundaries` | todo | 33 commits change code |
| MG.3 | `03-element-model` and `04-element-presentation`, from `03-element-types` | todo | 68 commits change code (P3.31, P4.12) |
| MG.4 | `05-ics-and-format`, then P5.20, P5.21, P5.22, P5.11 | todo | 13 commits change code, besides the new steps (P5.23) |
| MG.5 | `06-semantics` | todo | 56 commits change code (P6.65) |
| MG.6 | Each finished branch pushed and green in CI | todo | The new names as new branches; the reused names replace the remote's. To read on the first run of plan 2's code: on Windows, the replaced save target (`4830dbad38`) and the zlib build; on wasm, the zlib build; on macOS, the growth the load-list test logs (`92e7f0d0c5`) |
| MG.7 | The open findings of the `REVIEW_`, `RESTRUCTURE_` and `ANALYSIS_` files and of the cross-check pointed at the new branches and commits, then fixed or closed | todo | After MG.5 (the user, 2026-12-21) |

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

- `6a293ef4fb`: a press inside the inline label editor closed it (`commitForPressAt()`).
- `3adbc46e76`: a scene the element editor had left still opened its truth table.
- `05ae8806df`: the undo of a rotation past a full turn left another angle.
- `535becef5c`: a view following a point past int's range scrolled the wrong way (`GraphicsView::scrollByDrift()`).
- `77514430c9`: an IC on a file was replaced by an embedded one of the same name on a reopen, an undo or a tab's save.
- `130e41ff6a`: a migrated IC file lost its list of files and its waveform's name.
- `4bc97c33f1`: embedding a file told circuits apart by name, so a blob could hold the wrong circuit or lack one.
- `192e4f8963`: renaming an embedded IC renamed its key inside other blobs but not the elements naming it, and the
  project no longer opened. `renameBlobReference()` is gone, with the test of it.
- `578d432090`: embedding a file of format 4.6 put a header on it under which its wires did not read.
- `06b0e44f48`: the undo of a delete threw when an audio box's sound or an IC's file was gone. Plan 5's snapshots, which
  carry the files an IC read, take the place of its IC half (`keptFiles`).
- `cd100079ef` (P2.135): Set Length and Auto Crop are undo steps, through `SetGridCommand`; `setLength()` no longer runs
  the simulation itself.

**Commits that do more than the old one, or another thing:**

- `c11a1c4fe9`: a rotary's bounds take in only what it paints, so a plain rotary's do not grow: 208 lines of
  `layouts.txt` and two of `mcp_responses.txt`, every one an InputRotary's, stay as on `master`.
- `8256b4c93e` (P2.92a): the bundled pin letters are marked `pin-label`, a name no drawing tool gives; the twelve Memory
  pictures and the check that a custom picture's group named `label` is turned once.
- `6844b79bf2`: a rebuild while stopped always records the pause, so `start()` has no branch that resets the clocks.
- `5407f5e838`: a rebuild keeps only the outputs that are Active or Inactive, so a loop left Unknown settles after the
  edit that removes its cause. Plan 6's power-on Unknown goes over it.
- `e0925817eb`: an unwired output given the default it already has keeps its simulated value.
- `69384a07ac`: a change of language leaves no old placeholder in the audio and wireless combos.
- `fc1b663edc` (6d6098c868): the release of a key that went down as a trigger before the label editor opened still
  releases its button.
- `5f5dc6daeb` (4117d82963): a trigger with a newline at its end is refused.
- `def51d46dc` (b9c089ef4e and d41215d186): an IC's preview too, and an extent far along one axis keeps a pixel along
  the other, without which the image export threw.
- `057f26d98d` (e72757a5bf): a preview also falls back for a sound that is gone and for a file gone from a nested IC.
  Plan 5's `s_icRestoring` and this commit's `s_readingForPreview` do one job and become one flag.
- `0137a1d987` (827bdd514e): the cached bytes stay while a file is gone, so the same file back adds no undo step.
- `dbe72d30ca` (92efc8cc49): the ICs already on a file reload in the step that extracts over it.
- `d6ac025cd7` (ef1cb7f688): selecting a waveform's row after an MCP client deleted its input crashed.
- `3f7f1d686e` (9353460c38): `fresh-deps.yml` installs `zlib1g-dev`, and a payload one byte short is a case.
- `85473443ff` (df9a251e5b) replaces that commit's way: it marked the rolled-back ICs as holding the old bytes while
  they held the new circuit, so they never reloaded. The registry now takes the blob after every IC has loaded it.

**Done another way, with the same result:** the combinational fill's undo is one command holding the length and the
values before and after (`SetGridCommand`, for `SetLengthCommand`); `MorphCommand` hands its elements over as owning
pointers; a blob replaced by a registration is one optional member; the rotary's mark and arrow are named constants; a
drag's hot spot is a function of its own (`dragHotSpot()`); `ElementHandler` checks its ranges through one helper.

**Commits split, merged or moved:** old 64a2ab9f95 is three (`f12be09773`, `270c5b929b`, `35539118ce`); f978415470 and
fc3d87a0d0 are one, as are 726e7d788e, 11255fa798 and 5f2670c6c5; d41215d186 is in `def51d46dc`. The wireless channel
scoped to its IC comes before an Rx read over a wire, and the position order before old b6ffab0d3a, so no commit between
exports a wrong channel. The clipboard and codegen seeding of the fuzz scripts is in the commits that add what it needs.
`e74842b7f8` gives the graphics view's tests the offscreen platform in CTest; the old line did so in f978415470, and the
recreated commit had left it out.

**Tests:** 29 of the old names are gone. One went with `renameBlobReference()` and one now checks the opposite, that a
rename leaves the other blobs as they are; the rest have the same check under another name or as data rows. The fuzz
harnesses load a circuit of more than 250 elements without simulating it (`Tests/Fuzz/CircuitSize.h`; the old line
bounded bytes, or 1,500 and 2,500 elements); `fuzz_round_trip` and `fuzz_undo` compare more (properties set before the
save, the state after everything is undone and redone, file-backed ICs that are really loaded); three clipboard
regression inputs stand for the old line's five.

**No behaviour:** comments that had gone stale, includes, line wrapping, the order of functions and declarations, the
wording of `CLAUDE.md`, `DEVELOPER_GUIDE.md`, `MCP/README.md` and the test and fuzz READMEs, and the MCP client's tests,
which report every failure they find. Figures of the old messages that were not measured again are not in the new ones.

## Log

- 2026-12-21: the migration approved by the user, with every commit recreated by hand and built in the main checkout.
  MG.1: `00-plans` made again from `master` `f404b5285e` with the redraft's documents, the validation's record beside
  them; the document changes that sat on the plans' own branches are in the files as the redraft left them.
- 2026-12-21: MG.0 done: `master`'s suite passes whole here. MG.2 begun.
- 2026-12-21: MG.2 done, every commit built and tested before the next. Nothing pushed. MG.2a begun.
- 2026-12-22: MG.2a done, every commit built and tested before the next (`571689f02f` and `3f764fb00c`, which change
  different files, share a run of the suite; `e74842b7f8` changes a CTest property and ran its class). Nothing pushed.
  MG.2b waits for the user's word.
- 2026-12-22: `00-plans`, `01-characterization` and `02-master-fixes` rebased on `master` at `4d994d1211`, 13 commits
  on; the old tips are tagged `archive/2026-12-22-before-rebase/<branch>`. Conflicts: `ccache-action` takes `master`'s
  commit, labelled v1.2.28; `dependabot.yml` keeps both sides' entries; one include in `TestWorkspaceManager.cpp`. The
  strings golden's commit takes `master`'s three new strings. No commit was built or tested again, by the user's word,
  so the results recorded here are those of the commits before the rebase. The hashes here and in the ledgers' rows are
  the new ones; the other documents keep the old.
