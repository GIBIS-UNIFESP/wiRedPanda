# Review of `02-master-fixes`: open findings

Findings from `.claude/REVIEW_02_master_fixes.md` that are still open. Fixed, superseded and refuted findings are removed, as their Dispositions and labels record. The full review is in git history.

## Summary

- 7 of 77 findings are open: FUZZ-1 to FUZZ-7 (fixed in code, awaiting a fuzz round).
- Removed (70): fixed on this branch or a later one, superseded, or refuted. On 2026-12-14, DOCS-2, DOCS-6 and DOCS-10 were checked and removed (see "Closed on 2026-12-14"). On 2026-12-17, SCENE-UNDO-9 and MCP-6 were fixed on `02-master-fixes` (see "Closed on 2026-12-17").

## Open findings

### FUZZ-1 to FUZZ-7 (fixed in code; awaiting a fuzz round)

Each fix was checked by reading the code on `02-master-fixes` and on `05-semantics`. None has run in a fuzz round, and CLAUDE.md says a change that adds or changes a harness lands after its rounds.

- FUZZ-1, `fuzz_ic_blob` loads its input beside the repository's circuits: `43adb9eac`. `g_dir` is passed to `loadFromBlob()`.
- FUZZ-2, the round trip traps when the application's first save does not reload: `0f6db1dc9`. Phase 3 traps on a header or load failure, as Phase 4 does.
- FUZZ-3, coverage rounds build their seeds into their own emptied folder: `c15bc583a`.
- FUZZ-4, `ic_registry` removes its `raw.panda` with the other per-input files: `a55080e5d`.
- FUZZ-5, `copy_panda` reads its naming files back before it fuzzes, and the README lists five harnesses: `694eaa24b`.
- FUZZ-6 and FUZZ-7, the registry's path note and the codegen harness's throw list match the code: `6be3bda1c`.

**Open:** a fuzz round for each of the seven harnesses (a short run, the corpus replayed through `fuzzer-coverage`, `llvm-cov`, then the harness fixed until a round adds nothing). FUZZ-2 may now discard fewer inputs, or trap on existing ones; only a run shows which.

## Closed on 2026-12-14

- **DOCS-2, rows left `doing` with no CI run named.** Rows P2.97, P2.98 and P2.100 to P2.106 are `done` in the ledger's commit `21ba7b58f` (plan 2), each naming the green Build, Sanitizers, API docs and Lint runs on the tested tip `a5d08c5fc` (2026-12-14). The plans' rules take CI as the tip check, and the tree that run tested differs from the branch's only in the probe assertion, which the runs compile but skip, a `LEDGER_01` log line, and the plan's §2.33 line.
- **DOCS-6, later §2 fixes named by the plans that keep them.** Plan 2's §13 names §2.29, §2.32, §2.33 and §2.34 in the commit `bf1549453` (plan 2 on `02-master-fixes`). Plan 7's Depends-on now names §2.33 (the combinational fill's undo), in the `00-plans` commit `a4288dfb8`. Plan 4's Depends-on already covers plan 2's loader, registry, preview and IC-controller fixes it keeps, and §13 now names §2.32 and §2.34 for it, so no plan header needed more.
- **DOCS-10, Set Length and Auto Crop have no undo step.** The defect has a row, AU.40 in `LEDGER_02_master_fixes.md`, added in `9a8192b08`. No plan in the stack owns the fix, so the defect itself is still unfixed; the finding was about the missing row.

## Closed on 2026-12-17

- **SCENE-UNDO-9, an operation's before snapshot at the wrong stream version.** Decided: the review's better fix. `Serialization::elementSnapshot()` writes an element's snapshot at the version `writePandaHeader()` sets, and `Scene::recordOperation()` takes every before-snapshot through it. The test `TestSerialization::testElementSnapshotUsesPandaStreamVersion` compares the helper's bytes with a `Qt_5_12` writer's for an `InputSwitch` with a trigger, and fails with the helper's version line removed. Fixed in `09e7334a0`, which carries the helper and its test. The other snapshot writers already write after a panda header at `Qt_5_12`, so they were not moved onto the helper.
- **MCP-6, the Windows stdin queue has no bound.** Decided: the reader waits, as the review proposed. `StdinReader` takes a slot from a `QSemaphore` (of `kMaxPendingStdinLines`) before it emits a line, and `processNextLine()` returns one for each line it takes. The reader wakes every 50 ms to see a stop request, so `stopProcessing()` cannot wait on a parked reader. Fixed in `a6be15e93`. **Unverified on Windows:** the Windows path cannot be compiled or run here; it is checked by reading and by the Windows CI build.

## Waiting on

- **FUZZ-1 to FUZZ-7:** fuzz rounds, one per harness.
