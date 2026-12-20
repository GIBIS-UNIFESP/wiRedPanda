# Review of `02-master-fixes`: open findings

Findings from `.claude/REVIEW_02_master_fixes.md` that are still open. Fixed, superseded and refuted findings are removed, as their Dispositions and labels record. The full review is in git history.

## Summary

- 7 of 77 findings are open: FUZZ-1 to FUZZ-7 (fixed in code, awaiting a fuzz round).
- The other 70 are fixed on this branch or a later one, superseded, or refuted, and are removed.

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

## Waiting on

- **FUZZ-1 to FUZZ-7:** fuzz rounds, one per harness. Postponed by the user (2026-12-17); the findings stay open until the rounds resume (`FUZZ_ROUNDS_02.md`).
