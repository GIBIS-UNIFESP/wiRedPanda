# Review of `02-master-fixes`: open findings

Findings from `.claude/REVIEW_02_master_fixes.md` that are still open. Fixed, superseded and refuted findings are removed, as their Dispositions and labels record. The full review is in git history.

## Summary

- 10 of 77 findings are open: FUZZ-1 to FUZZ-7 (fixed in code, awaiting a fuzz round), SCENE-UNDO-9 (fixed, no test), MCP-6 (partly: the Windows reader is unbounded), DOCS-2 (waiting on CI runs).
- Removed (67): fixed on this branch or a later one, superseded, or refuted. On 2026-12-14, DOCS-6 and DOCS-10 were checked against the code and the plans and removed (see "Closed on 2026-12-14").

## Open findings

### FUZZ-1 to FUZZ-7 (fixed in code; awaiting a fuzz round)

Each fix was checked by reading the code on `02-master-fixes` and on `05-semantics`. None has run in a fuzz round, and CLAUDE.md says a change that adds or changes a harness lands after its rounds.

- FUZZ-1, `fuzz_ic_blob` loads its input beside the repository's circuits: `43adb9eac`. `g_dir` is passed to `loadFromBlob()`.
- FUZZ-2, the round trip traps when the application's first save does not reload: `0f6db1dc9`. Phase 3 traps on a header or load failure, as Phase 4 does.
- FUZZ-3, coverage rounds build their seeds into their own emptied folder: `99c2a5ee2`.
- FUZZ-4, `ic_registry` removes its `raw.panda` with the other per-input files: `68664411a`.
- FUZZ-5, `copy_panda` reads its naming files back before it fuzzes, and the README lists five harnesses: `e4e51ae3d`.
- FUZZ-6 and FUZZ-7, the registry's path note and the codegen harness's throw list match the code: `6be3bda1c`.

**Open:** a fuzz round for each of the seven harnesses (a short run, the corpus replayed through `fuzzer-coverage`, `llvm-cov`, then the harness fixed until a round adds nothing). FUZZ-2 may now discard fewer inputs, or trap on existing ones; only a run shows which.

### SCENE-UNDO-9 (fixed; no test)

- **Where:** `App/Scene/Scene.cpp`, the snapshot lambda in `recordOperation()`.
- **Fix:** `stream.setVersion(QDataStream::Qt_5_12)` in the lambda, `bebe5fe6a` (`Scene.cpp:668` on `02-master-fixes`).
- **Open:** no test. A break-once check cannot be built on the current data: `QKeySequence`, the only version-sensitive value a snapshot carries today, decodes either way, so removing the fix does not fail anything. A test needs a field whose stream form changes with the version, or a check on the bytes written.
- **Decision needed:** either move the version into a `Serialization` helper that every snapshot writer uses, with a test that the helper's bytes match a `Qt_5_12` writer (the review's better fix), or accept the one-line fix with no test.

### MCP-6 (partly; the Windows reader is unbounded)

- **Fixed on POSIX:** `4062877c6`. The stdin notifier pauses at 256 queued lines and resumes when the queue drains (`MCPProcessor.cpp:211`, `:286`).
- **Open:** on Windows, the reader posts each line with `enqueueLines({line})` and no limit (`MCPProcessor.cpp:155-157`), as on master. The review's fix asks for the same bound there.
- **Decision needed:** whether to bound the Windows queue, and how (the reader waits, or the queue drops), since the Windows path cannot be run here.

### DOCS-2 (waiting on CI runs)

- **Where:** `.claude/LEDGER_02_master_fixes.md`, rows P2.97, P2.98 and P2.100 to P2.106.
- **Status:** all of them are `doing`, as the review's fix asked. The header's rule makes a row `done` only when its tip is checked and CI is green with the runs named. P2.103 and P2.104 to P2.106 still carry no tip check on `02`.
- **Open:** name the green Build, Sanitizers and API-docs runs on plan 2's tips, and add the missing tip checks. This needs a push and its CI runs, which are not yet done.

## Closed on 2026-12-14

- **DOCS-6, later §2 fixes named by the plans that keep them.** Plan 2's §13 names §2.29, §2.32, §2.33 and §2.34 in the commit `ef7ceee25` (plan 2 on `02-master-fixes`). Plan 7's Depends-on now names §2.33 (the combinational fill's undo), in the `00-plans` commit `a4288dfb8`. Plan 4's Depends-on already covers plan 2's loader, registry, preview and IC-controller fixes it keeps, and §13 now names §2.32 and §2.34 for it, so no plan header needed more.
- **DOCS-10, Set Length and Auto Crop have no undo step.** The defect has a row, AU.40 in `LEDGER_02_master_fixes.md`, added in `2dcdd1f07`. No plan in the stack owns the fix, so the defect itself is still unfixed; the finding was about the missing row.

## Waiting on

- **FUZZ-1 to FUZZ-7:** fuzz rounds, one per harness.
- **SCENE-UNDO-9:** the decision on a test (above).
- **MCP-6:** the decision on the Windows queue bound (above).
- **DOCS-2:** CI runs on plan 2's tips, after the push.
