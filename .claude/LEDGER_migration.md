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
| MG.2 | `01-characterization`, with P1.50b, P1.51 and P1.53 | done | 23 commits, tip `414c37291c`; suite 228 of 228. Differences below |
| MG.2a | `02-master-fixes`, with P2.92a | doing | 124 commits change code |
| MG.2b | `02a-qt-floor`, with QF.13 | todo | 4 commits change code |
| MG.2c | `02b-qt-ceiling`, with QC.14; pushed once, QC.2g and QC.2h dispatched on that tip | todo | 3 commits change code |
| MG.2d | `02c-exception-boundaries` | todo | 33 commits change code |
| MG.3 | `03-element-model` and `04-element-presentation`, from `03-element-types` | todo | 68 commits change code (P3.31, P4.12) |
| MG.4 | `05-ics-and-format`, then P5.20, P5.21, P5.22, P5.11 | todo | 13 commits change code, besides the new steps (P5.23) |
| MG.5 | `06-semantics` | todo | 56 commits change code (P6.65) |
| MG.6 | Each finished branch pushed and green in CI | todo | The new names as new branches; the reused names replace the remote's |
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

## Log

- 2026-12-21: the migration approved by the user, with every commit recreated by hand and built in the main checkout.
  MG.1: `00-plans` made again from `master` `f404b5285e` with the redraft's documents, the validation's record beside
  them; the document changes that sat on the plans' own branches are in the files as the redraft left them.
- 2026-12-21: MG.0 done: `master`'s suite passes whole here. MG.2 begun.
- 2026-12-21: MG.2 done, every commit built and tested before the next. Nothing pushed. MG.2a begun.
