# 02c-exception-boundaries: restructure plan

Static analysis of the 97 commits in `02b-qt-ceiling..02c-exception-boundaries` (tip `1c11e985af`): 53 docs-only commits and 44 commits that change code, tests, scripts or `CLAUDE.md`. The full patch (14,818 lines) was read, every hunk. No builds or tests have been run for this analysis. The checks below that touch the tree were read-only (`git show`, `git grep`, `git blame`, and one run of `Scripts/check_exception_inventory.py` on a `git archive` export of the tip). Hash citations in the ledgers are stale by design and are not treated as findings.

## Current state

| Group | Commits | What it is |
|---|---|---|
| EB.1 inventory | 7 docs | `EXCEPTION_INVENTORY.md` and the EB.1 ledger rows |
| Exception-boundary fixes | 29 code | EB.3 to EB.14 and their follow-ups, most with a test |
| Checker | 3 code | `fc638c25f4` (the CI check), then `c69fa60e87` and `90ee9997ba` fixing its blind spots |
| Test, comment and string fixups | 9 code | Fixes to tests, comments and the translatable-strings golden, made after the code they test |
| Inventory re-lines | about 40 docs | Rows whose `path:line` moved after an edit or a restack; the hash re-maps in the ledgers are in the same group |
| Restack and ledger docs | about 13 docs | `record ... done`, `CI green`, `the hashes re-mapped`, `record the restack` |
| Misplaced | 3 | `a5dd9ba94a` and `d1231734a8` (not exception boundaries), `4942d42a1a` (`CLAUDE.md`) |

Census: 51 of the 97 commits touch `.claude/EXCEPTION_INVENTORY.md`.

## Findings from the full read

Each finding was checked at the tip (`1c11e985af`) with `git show`, `git grep` or `git blame`, unless it says otherwise.

1. **Two commits do not build on their own.** `8b4a0592c7` adds `FileUtils::writeHeldFiles()`, which calls `PANDACEPTION()`, and that macro calls `tr()`; a free function has no `tr()`. `87246273ec` adds throws in `SceneDropHandler`'s members, which have no `tr()` either. The commit `a38e627181` says "the build failed on both" and changes both to `PANDACEPTION_WITH_CONTEXT()`. Its fix belongs in those two commits, not after them. Bisect across this range lands on a commit that fails to compile.

2. **The strings golden lags the code.** `CLAUDE.md` says a change that adds or removes `tr()` strings updates the golden in the same commit, and that a build skipping it "compares a stale catalog and passes". `eb843bf726` adds, in one commit, the lines for strings added by `8efedc29a4` (ICController's "went to the trash" and RemoveICFileCommand's "Could not take the IC file"), `a38e627181` (FileUtils and SceneDropHandler), `87246273ec` (SceneDropHandler), and the three WorkSpace "Cannot save:" strings. Each line belongs in the commit that adds its string.

3. **A test name says one thing and tests another.** `TestElementHandler::testSetElementPropertiesRotatesAnICWhoseFileChangedKeepingItsCircuit` (`Tests/Unit/MCP/TestElementHandler.cpp:139`, added by `f9f43983468`) sends a `label` ("renamed"), not a rotation. It tests that a failing push keeps the undo stack, and the name should say so.

4. **The report tests could not fail.** `6fe8f466c7` says several "...ReportsIt" tests checked only that nothing threw and nothing was added, so a guarded slot that swallowed the failure passed them. The fix adds `TestUtils::ScopedInteractiveReports` and `visibleMessageBoxes()`, and it changes tests that the earlier commits added (`d1cbdcafc4`, `c2dcc28c4c`, `ea9401a057`, `dadc11365a`, `c20e8dd399`). Those tests should be right in the commit that adds them, so the helper and each assertion fold into its origin.

5. **`1a679f278f` has two subjects.** Its title is "a restore reads its ICs' circuits as a restore, and a preview shows a picture that is gone as its default". The restore flag (`withCarriedFiles(files, restoring, load)`, the `s_icRestoring` thread-local) and the preview's default are separate changes. `cf2b463b0b` then extends the preview to nested reads. Callers of `withCarriedFiles` at the tip: `IC.cpp:169` and `ICLoader.cpp:545` (`renderPreview`). Both are as the commit intends.

6. **Two commits are not exception boundaries.** `a5dd9ba94a` (a `QString::arg` bug in a stream error message) and `d1231734a8` (a leak when an added element's payload does not read) are defects that may exist on `master`. If so, they belong in `02-master-fixes`. Verify on `master` before moving (see Open items).

7. **`CLAUDE.md` changed on this branch.** `4942d42a1a` adds the GCC 13 `-O3` null-dereference lesson to the project rules. It is a rule change with no exception-boundary content, so it does not belong in this branch's history as a 02c commit.

8. **The push no longer reads its snapshot (`ddd83e91b7`).** `UpdateCommand` and `UpdateBlobCommand` skip the snapshot read on the first redo, so the caller must have made the change before the push. Every production call site was read: `InlineLabelEditor.cpp:117` (sets the label, then pushes), `PropertyShortcutHandler.cpp:32` (`mutate()`, then pushes), `ElementEditor.cpp:259`, `:773` and `:1022` (apply, then push), `Scene.cpp:755` (`recordOperation()` runs `operation()` first), `ICRegistry.cpp:159`, `:356`, `:406` and `Workspace.cpp:896` (reload or load, then push). `MCP ElementHandler.cpp:628` pushes after its element changes, but its order was not re-read. The contract is sound at every site read. It should be stated on `UpdateCommand`'s constructor, since a new caller that pushes first would record a change without its snapshot.

9. **Most inventory commits exist because rows were not moved with the code.** `CLAUDE.md` says a change that moves a line in a source file updates its inventory rows in the same commit. About 40 of the 51 inventory commits are re-lines that followed code commits. The restructure should move each re-line into the commit that moved the line, so each commit passes the checker. The checker is static and can be run on every commit of the restack without building.

10. **The checker's fixes came after its introduction.** `fc638c25f4` adds the checker without `rethrow_exception()` (it reported no rows for the rethrows in `Scene::throwCommandFailure()` and the autosave timer), without the template-argument and multi-line matching, and without the source suffixes `.hpp`, `.cc`, `.mm` and `.inl`. `c69fa60e87` and `90ee9997ba` fix each. Those fixes belong in `fc638c25f4`, so the checker is correct where it first lands.

11. **Tip checker run is clean, but the header counts are stale.** On an export of `1c11e985af`, `python3 Scripts/check_exception_inventory.py` exits 0 and reports 136 throw, 55 catch and 94 `guardedSlot()` sites. The inventory's header says 135, 42 and 82. The header is a dated snapshot (2026-10-29), and the checker does not compare it, so this is a nit: the header should say it is a snapshot or be updated.

12. **`IC::m_filesScene` is a raw `Scene *`.** `IC::adoptLoadedCircuit()` sets it from `live.scene()` (`IC.cpp:281`, `IC.h:196`). `ICLoader::filesScene()` (`ICLoader.cpp:183`) returns it when the copy is not on a scene. Nothing in this range shows the scene outliving the copy or the reverse. The rest of the code holds scene-owned objects through `QPointer`. Suggested change: `QPointer<Scene>`. Medium-low; the lifetime was not traced through the undo stack.

13. **`RegisterBlobCommand::redo()` now stores bytes as given (`setBlob`).** Its caller must make them self-contained. All production callers do so: `ClipboardManager.cpp:186` (bytes from `selfContainedBlob` at `:163`), `ICRegistry.cpp:321`, `ICController.cpp:387` and `:536`, and `Tests/Fuzz/FuzzUndo.cpp:216`. `Commands.h:583` states the contract. Three integration tests (`TestICInline.cpp` 5234, 5255, 6257) push raw `simple_and.panda` bytes. They pass because that fixture has no file dependencies; a fixture with dependencies would exercise a different state.

14. **A failed `renameBlob` rewrite leaves a stale reference.** `d9c102a074` makes a blob that does not read stay as it is and lets the rename complete, with a warning. The commit says so. The blob keeps the old name for the IC it embeds, and it will fail to load later. This is an accepted trade-off, but it is a silent state the user cannot see, and the ledger should name it.

15. **Two design points checked and found sound.** `writeHeldFiles()` skips a file already in the save folder, as `copyToDir()` and `copyPandaFile()` already do ("already-present files are no-ops"), so it is consistent. `Scene::undo()` resets the clean state when the count drops or a failure is kept, so a dropped undo does not read as saved.

16. **Wrapper callers reached.** Checked at the tip: `Scene::undo()`, `redo()` and `pushCommand()` are the only callers of `m_undoStack`'s undo, redo and push in `App/` and `MCP/` (BeWavedDolphin has its own stack). `closeTab()` returns `bool` and its `save()` call is in a `try`. `reloadFile()`'s `closeTab(oldIndex)` return is ignored, which is safe because the tab is clean and no prompt runs. `Scene::dropEvent()` runs both drop handlers inside `guardedSlot()`. `Scene::addItem(QMimeData*)` has one production caller, `MainWindow.cpp:419`, inside `guardedSlot()`. `WorkSpace::save()` callers are `WorkspaceManager::save()` (`WorkspaceManager.cpp:199`, `:217`), reached from `saveFile()` (guarded) and `closeTab()` (in a `try`), and `MainWindow::save()`, which forwards to `WorkspaceManager::save()`. `saveChildICBlob()` has one caller, `WorkSpace::save()` at `Workspace.cpp:325`.

17. **The autosave list is persisted after the write, as the commit says.** `Workspace.cpp` ~745: `autosaves.append(...)` and `Settings::setAutosaveFiles()` come after `commitWhenWritten()`. The clean-stack branches remove and persist, with no write.

18. **The EB.D6 decision is implemented.** `IC.cpp:188` to `:209` keep a circuit whose bytes are unchanged (`blobUnchanged`, `fileUnchanged`), so a label undo builds nothing.

19. **Ledger consistency.** The plan's EB.D4 to EB.D7 entries have ledger rows (blame: `9adac9af508`, `5ee179520d`, `61eb898efe`). The table lists them in the order D5, D6, D7, D4 (nit). The ledger has no "first redo reads" claim that contradicts `ddd83e91b7`; its only mention is the EB.4 row's history.

20. **Behaviour changes to list in the release notes, once.** A sub-circuit tab whose parent is gone now fails its save with a message (it was a silent no-op). A drag whose payload does not read is refused while it hovers. An IC whose file was deleted outside the application saves from the bytes it holds (`8b4a0592c7`). An undo that cannot restore a removed IC file reports it (`8efedc29a4`). A type the build cannot create is refused as stored (`bf3ab91467`).

## Per-commit verdicts (the 44 non-docs commits)

| Commit | Subject (short) | Verdict | Note |
|---|---|---|---|
| `f0bb8b62d7` | AudioBox default sound (EB.3) | keep | |
| `e960d802e6` | IC file removal undo takes the file back (EB.10) | keep | fold `4e18c9a817` (comment) |
| `723c04dc0c` | snapshot carries the IC files (EB.4) | keep | |
| `b3aae4fa4d` | command whose record no longer matches is given up (EB.5a) | keep | |
| `eb741f7227` | snapshot that does not read drops its command (EB.5b) | keep | 53 code files; one commit, as its ledger row |
| `d1cbdcafc4` | file opened from menu, drop or link reported (EB.6) | keep | take in the `6fe8f466c7` helper and assertions for its tests |
| `c2dcc28c4c` | clipboard reported where Paste was chosen (EB.6) | keep | take in the `6fe8f466c7` assertions |
| `a5dd9ba94a` | stream error names its status | **move** to `02-master-fixes` | verify on `master` |
| `d1231734a8` | added element's unreadable payload leaked | **move** to `02-master-fixes` if it leaks on `master` | otherwise its own commit in this branch |
| `ea9401a057` | IC from palette whose file is gone reported (EB.6) | keep | take in the `6fe8f466c7` assertions |
| `c20e8dd399` | sub-circuit save its parent cannot take fails (EB.6) | keep | take in `6fe8f466c7` and `78f3e8deca` |
| `dadc11365a` | sub-circuit that does not read reported (EB.6) | keep | take in the `6fe8f466c7` assertions |
| `f9f4398346` | push that drops is reported (EB.13) | keep | |
| `abd685e07e` | autosave failure reported once by its timer (EB.7) | keep | |
| `c75cce8db1` | drag that does not read refused (EB.8) | keep | fold `ed35c98855` (comment naming EB.8) |
| `93ef1e8426` | broken invariants are assertions; refuse unknown type (EB.9) | keep | |
| `fc638c25f4` | CI checks the inventory | keep | absorb `c69fa60e87` and `90ee9997ba` |
| `c69fa60e87` | `rethrow_exception()` counts as a throw | **fold** into `fc638c25f4` | with its two rows |
| `90ee9997ba` | checker finds split sites, suffixes | **fold** into `fc638c25f4` | with the rows it moves |
| `1a679f278f` | restore flag and preview default | **split** into restore and preview | see finding 5 |
| `7f073ee008` | embedded IC's blob made self-contained before push | keep | finding 13; fold `9fdd1da5ee` (its UNDO rows) |
| `ddd83e91b7` | push does not read its snapshot | keep | finding 8: state the contract on the constructor |
| `d9c102a074` | blob rename completes next to a bad blob | keep | finding 14: name the stale reference in the ledger |
| `bfee2b15f3` | start-up file that does not read reported | keep | |
| `e14252185c` | failed open shows the previous tab again | keep | |
| `dc07608f1e` | sub-circuit save with nowhere to go fails | keep | absorb `58bcc41289`, `78f3e8deca`, and the orphan and non-embedded hunks of `1c11e985af` |
| `f1b95cce0c` | failed autosave keeps the previous file recorded | keep | |
| `c8b401d98b` | reload of a clean file that does not read keeps the circuit | keep | |
| `87246273ec` | sub-circuit the circuit does not hold reported | keep | absorb `a38e627181`'s SceneDropHandler hunk, `eb843bf726`'s line, and the drop hunk of `1c11e985af` (finding 1) |
| `6fe8f466c7` | report tests count the message box | **fold** into the commits that added those tests | finding 4 |
| `8b4a0592c7` | save writes the bytes an IC holds when its file is gone | keep | absorb `a38e627181`'s `writeHeldFiles` hunk and `eb843bf726`'s line (finding 1) |
| `cf2b463b0b` | preview's nested reads fall back | keep | |
| `8efedc29a4` | IC file that cannot come back from the trash reported | keep | absorb its two golden lines from `eb843bf726` |
| `ed35c98855` | trash-button test comment | **fold** into `c75cce8db1` | comment only |
| `bf3ab91467` | element type wider than the enum refused as stored | keep | absorb `90e382e357` |
| `4e18c9a817` | trash record comment | **fold** into `e960d802e6` | comment only |
| `3f2188743e` | MCP type with no creator refused before the build | keep | |
| `90e382e357` | cast cleanup in the wide-type test | **fold** into `bf3ab91467` | |
| `58bcc41289` | orphan save test expects the throw | **fold** into `dc07608f1e` | |
| `a38e627181` | drop and copy throws name their context | **fold** into `8b4a0592c7` and `87246273ec` | finding 1; the commit must not stand alone |
| `eb843bf726` | golden lists the review's strings | **fold** into each string-adding commit | finding 2 |
| `1c11e985af` | saves and drops that fail report it | **fold** into `dc07608f1e` and `87246273ec` | the tests they change |
| `4942d42a1a` | `CLAUDE.md`: GCC 13 null dereference | **move out** of this branch | finding 7 |

The docs-only commits that remain (plan and ledger text, restack records, hash re-maps) are covered below. `78f3e8deca` (`Workspace.h` save contract) is a code-touching commit with a comment-only change; fold it into `dc07608f1e`, which added the throws the contract describes.

## Docs commits (53)

- **Inventory re-lines (about 40).** Each row move goes into the commit whose edit moved its line (finding 9). Rows that are only re-lined by a later restack are regenerated once the stack is final, and each commit is checked with `python3 Scripts/check_exception_inventory.py` on its own export. The row rewrites that carry content (`9fdd1da5ee` for the UNDO rows, `c6dad15e60` for the inline save, `d126999370` for the BUILD row, `c53ab42bd2` for sibling references, `53a1bb3b9f` for the testbench and Scene rows) fold into the commit whose behaviour they describe.
- **Ledger and restack records (about 13).** `record ... done`, `CI green`, `the hashes re-mapped`, `record the restack`, `record the command-step test's use after free, folded into its fix`, `record the exception boundaries' branch, EB.1 begun`. These squash into one final docs commit, placed last on the branch, as 02a and 02b did. Hash re-maps are not findings.
- **EB.1 inventory (7 docs commits at the bottom).** `2aac182ed6` to `650c9d72a6` and `362f5f4bda` squash into one commit that creates the inventory and records EB.1. The inventory must exist before the first code commit that adds sites to it.
- **Plan (`ddbf6672bc`).** Keeps its place in the final docs commit. Its EB.D4 to EB.D7 entries match the ledger.
- **`0947c70c3e` and `1e4aea3e18`** (BeWavedDolphin reaches no throw site; the audit's counts and paths). Final docs commit.

## Proposed final order (bottom to top)

1. EB.1 inventory and record (one docs commit).
2. `f0bb8b62d7`, `e960d802e6` (+ `4e18c9a817`), `723c04dc0c`, `b3aae4fa4d`, `eb741f7227`.
3. `d1cbdcafc4` (+ its test fixups), `c2dcc28c4c`, `ea9401a057`, `c20e8dd399` (+ `78f3e8deca`), `dadc11365a`.
4. `f9f4398346`, `abd685e07e`, `c75cce8db1` (+ `ed35c98855`), `93ef1e8426`.
5. `fc638c25f4` (+ `c69fa60e87`, `90ee9997ba`).
6. `1a679f278f` split: restore flag, then preview default. `7f073ee008` (+ `9fdd1da5ee`). `ddd83e91b7` (with the constructor contract). `d9c102a074`.
7. `bfee2b15f3`, `e14252185c`, `dc07608f1e` (+ `58bcc41289`, the orphan and non-embedded hunks of `1c11e985af`), `f1b95cce0c`, `c8b401d98b`.
8. `87246273ec` (+ `a38e627181` hunk, drop hunk of `1c11e985af`, the golden line from `eb843bf726`).
9. `8b4a0592c7` (+ `a38e627181` hunk, the golden line from `eb843bf726`), `cf2b463b0b`, `8efedc29a4` (+ its golden lines), `bf3ab91467` (+ `90e382e357`), `3f2188743e`.
10. Final docs commit: ledger, plan, restack records, the rest of the inventory's content rows.

Not in this branch: `a5dd9ba94a` and `d1231734a8` (to `02-master-fixes`, if verified on `master`), `4942d42a1a` (its own docs or rules commit).

## Consequences

- Moving `a5dd9ba94a` and `d1231734a8` below 02a means 02a and every branch above it restack. The stack is restacked by intent, not by cherry-pick of stale commits (memory `feedback_recreate_commits_by_intent`).
- Every fold moves a commit's hunks, so the inventory rows and the golden must move with them. Each rewritten commit is checked by the checker on its own export before the stack is pushed.
- The ledger's hash citations go stale. That is expected.
- `1a679f278f`'s split creates a commit that must build by itself: the restore flag must not depend on the preview change.

## Verification required

The analysis is static. Each restructured commit must build and pass its own scoped tests at its position; that is the user's call to run, since this analysis ran no builds. Checks that matter for this split:

- `8b4a0592c7` and `87246273ec` compile after the `PANDACEPTION_WITH_CONTEXT` change is folded into them (finding 1).
- The golden matches the strings in each commit that adds them (finding 2). The translatable-strings target refreshes it.
- The report tests fail when the guarded slot swallows the failure: break one on purpose before trusting it (finding 4; project rule: every new check is broken on purpose once).
- `testSetElementPropertiesRotatesAnICWhoseFileChangedKeepingItsCircuit` passes under its corrected name.
- `python3 Scripts/check_exception_inventory.py` exits 0 on every commit of the restack (static, no build).
- `UpdateCommand`'s constructor comment states the caller-mutates contract (finding 8).

## Open items

- **Verify on `master`:** whether `a5dd9ba94a` and `d1231734a8` reproduce there. They decide whether they move to `02-master-fixes`.
- **`IC::m_filesScene` lifetime** (finding 12): trace whether a copy outlives its scene.
- **Not verified in this read:** `Commands.cpp` `loadItems()`'s trial read and the scene registry IDs; `receiveCommand()`'s guard against `ICRegistry::embedICsByFile()` and the test helpers that call it; the old-format trailer read order in `GraphicElement::load`; `MCP ElementHandler.cpp:628` order of mutation before its push; `ICController.cpp:387` and `:536` sit inside guarded slots (the callers were not traced).
- **`.claude/REVIEW_02c_exception_boundaries.md`** exists on a later branch's tree, not at this tip. Its open findings (44 at the time of the earlier note) were not checked against this branch.
- **Carried from before this read, still open:** `TestCommands::testAnUndoThatDropsDoesNotReadAsSaved` expectation (changed by `ddd83e91b7`, which says the drop is recorded, not reported); `TestICInline::testSceneDropEmbeddedEmptyBlobName` expectation; GUI test classes "Not Run"; COMMANDS-5 and IC-5 (user decisions).
- **External claims not verified here:** the Qt 6.12 macOS floor; the release notes' behaviour list (finding 20) reads as the user's to approve.
