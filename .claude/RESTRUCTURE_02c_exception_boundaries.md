# 02c-exception-boundaries: pending items

## Findings

1. **Two commits do not build on their own.** `c52c623b39` (save writes the bytes an IC holds) and `45e2798af6` (sub-circuit drop) carry the `PANDACEPTION_WITH_CONTEXT` fix. The per-commit compile is not run: EB.24, blocked.

5. **`d181476d79` has two subjects.** Its title covers both the restore flag and the preview's default. Pending: split it into a restore commit and a preview commit, so the restore flag does not depend on the preview change.

9. **Inventory check on each commit.** 31 of the 32 commits pass the checker on their own export. `1920ddce22` (the bottom docs record) has no inventory table. Pending: decide where the table starts.

20. **Release-notes behaviour list.** Blocked on your approval (EB.23).

## Open items

- **EB.21 (COMMANDS-5):** `abandon()` asserts on a record that a drop left diverged from the scene. Blocked on your decision.
- **EB.22 (IC-5):** the `files` entry travels with paste and clone drags as well as undo snapshots. Blocked on your decision.
- **Not traced (EB.19):** `receiveCommand()`'s guard against `ICRegistry::embedICsByFile()` and the test helpers that call it; the MCP caller of `embedICsByFile()` (`ICHandler.cpp`).
- **Test expectations to confirm by a run:**
  - `TestCommands::testAnUndoRestoresTheSavedStateWithoutTheFile` (renamed from `testAnUndoThatDropsDoesNotReadAsSaved` in `04-ics-and-format`, `c96d0bf9f3`) now expects `scene->undo()` to succeed and the stack to read as saved. Decide whether the undo should throw, as the exception inventory's UNDO row says it does, or restore without the file.
  - `TestICInline::testSceneDropEmbeddedEmptyBlobName` expects `addItem()` to throw. Check the same way.
- **GUI test classes:** not run.
- **`.claude/REVIEW_02c_exception_boundaries.md`:** exists on a later branch. Its open findings are not checked against this branch.
- **External claim:** the Qt 6.12 macOS floor is not verified here.
