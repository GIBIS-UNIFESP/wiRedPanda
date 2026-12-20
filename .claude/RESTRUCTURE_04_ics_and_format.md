# 04-ics-and-format: pending work

Branch `04-ics-and-format`: 32 commits above `03-element-types`. The per-commit inventory check passes on every one. `05-semantics` is restacked onto it (145 commits). Commits are named by subject below, since the rewrite changed their hashes.

## Commits to split

9. `test(undo): redo, ten-cycle, discard and reopen probes across the commands` contains probes outside plan 4's scope. Each moves to the branch it belongs to, after a run there:
   - `TestBewavedDolphinGui::testRedoCombinationalFillsTheCellsAgain`: tests the redo of the fix in `f79df06ab`, which is on `02-master-fixes`.
   - `TestWorkspace::testAutosaveLeavesTheUndoStackAsItWas`.
   - Both `TestICController` trash tests.
   - The `TestMainWindowGui` change.

   The commit keeps the core undo and redo probes: `TestCommands`, `TestSceneUndoredo`, `TestPropertyShortcutHandler`, and the IC probes in `TestICRegistry`. Moving these touches branches 02 and 03 as well.

## Defects in the commits

19. `feat(ic): an IC's hover preview is rendered once per definition and directory` now sets `m_previewElementCount` (moved there from `feat(ic): an IC's pin order is saved in the file…`). Run the preview tests at that commit to confirm: `TestICPreviewCache::testFirstAskRendersAndKeeps` and the `TestIC` preview asserts. Not run.

## Coverage gaps

24. **Nested reload at depth two.** `testUndoOfANestedFilesReloadRestoresIt` and the probes of `fix(ic): a change to a file an IC nests…` nest one file. `filesNesting` walks transitively, but no test nests a file two levels deep. Add a depth-two probe, and break the transitive walk once on purpose to confirm it fails.
25. **Off-grid load on a real file.** `feat(ic): an IC's pin order is saved in the file…` removes `offGridCase()`, which loaded real v2.3 compatibility files with off-grid elements. The replacement places an element by hand (`setPos(279.333, 311.5)`, `TestCommands.cpp`), because load now snaps every element. Restore a v2.3 file test that checks the snap, or record the trade-off in the commit message and the ledger.
26. **Untaken changes.** `fix(ic): a document's copy of an IC file…` has two probes, `testEmbedUndoAfterAnUntakenChangeOffersItOnReopen` and `testAnUntakenChangeANewInstanceTakesIsNotOfferedAgain`. Add a probe for a change no instance took on a file with two instances, and one for two changes in a row with none taken. Or record both as limits.

## Decisions needed

27. **`ICFileCache` pointer.** `QPointer<Scene> m_filesScene` became a raw `ICFileCache *m_filesCache` (`App/Element/IC.h`). The old pointer cleared itself when the scene was destroyed; the new one is cleared only on a scene change. No live bug is known: the copies in `CommandUtils::readCopies()` are locals. Choose one: restore a guard, or state the invariant at `IC.h` and in the commit message. The commit does not mention the change.
28. **Older-release reader.** The release notes (plan 4 section, "No format revision") say that files saved by this version open in the previous release. The only check is manual: release 5.2.2 (`git archive`, in scratch) opened the four documents the tip saves and the 21 bundled examples. Choose one: keep that as a recorded check, or add a fixture saved by this version and opened by the previous release, as a test.
29. **`testAnUndoRestoresTheSavedStateWithoutTheFile`.** Its expectation changed from "the undo throws" to "the undo succeeds". The same decision is open in the 02c plan.
30. **`TestICController` trash tests** move real files into the trash of the machine running the suite. `TestMainWindowGui` already does this, so this is a precedent. Decide whether to keep them.
31. **Decisions cited from another machine.** The validation record's "not decided here" list: P4.D1, P4.D5, D3, D8, the origin wording in spec §2.3, and F-14 and F-15 (not recoverable). Each needs a ledger row, or a note that it is closed.
32. **Out-of-scope probes (item 9).** Decide, per probe, whether it moves. None has been run on its target branch.
37. **`docs: the developer guide's IC and format sections…`** (`DEVELOPER_GUIDE.md` and the release-notes draft). Keep it as its own commit. Decide with 03 whether the release-notes draft stays until release.

## Ledger and docs

33. **P4.15 is open.** The row is `todo`, and `.claude/RENDERING_BASELINE.md` has no plan 4 row. Measure it, or record why it is skipped.
34. **Ledger-only commits: fold each record into the commit it records.** Seventeen commits change only `.claude/LEDGER_04_ics_and_format.md`. Each `docs: record P4.x done at <hash>` belongs in the feature commit it names. Open points before folding: (a) the records that cover several items (`e56b5c93cf`, `8624e34173`, `44add4446e`, `2c4fdf7acb`, `ffd8a51c0c`, `ca35ac3b67`, `9f26bd637b`) need one target each, which is a judgment; (b) a folded row would cite its own commit's hash, so the rows need either no hash or a stale one, which the repo accepts for ledgers; (c) the four feat commits that also edit the ledger (`266b1990f7`, `f91ce1d8d0`, `36eaa5c290`, `15eba1226e`) keep their own ledger hunks.
35. **Validation record.** `docs: the plan 4 review's validation record…` (`0a4ca1b0d3`) is the review's validation record. Keep it as its own commit (it holds the review's disposition of each finding); folding it or dropping it is a decision (see 34).

## Verification not yet run

38. **Windows.** `TestICRegistry::testLockedFileKeepsInstanceAndStack` runs only on Windows. The windows-11-arm failures of six `TestICRegistry` tests were not reproduced, and the later-mtime fix is supported by source reading only. Confirm it on a Windows run.
39. **Mutation and "failed before the fix" claims.** The ledger's "shown to fail" rows (P4.1 to P4.18) need a debug build and one deliberate break each. The commit messages' "fail before the fix" wording was removed, so the rows are the only remaining claims. None has been run.
