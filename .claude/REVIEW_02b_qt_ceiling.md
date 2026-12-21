# Review of `02b-qt-ceiling`: open findings

Line numbers are for `02b-qt-ceiling` unless marked `05`. They were last checked at `02b-qt-ceiling` `b3fdfc4311` and `05-semantics` `de807ca2c5`, before the restack. The Qt sources cited are Qt 6.9.3 (the only Qt sources installed here); Qt 6.12 sources are not available.

Status is given per tip. "Live" means the defect is present on that tip.

## Summary

- 3 open findings, the hash citations HIST-1, HIST-2 and PLAN-5, postponed by the user.
- 5 items need a run that this checkout cannot make (runs on other platforms or workflows), listed at the end. No ruling is pending.

## Dispositions

Status values: **live** (present on the tip(s) given, fix planned); **needs-run** (depends on a run this checkout cannot make).

| ID | Status | Fix / disposition |
|---|---|---|
| COMPLETE-2 | needs-run | Ledger row QC.2f, blocked; run the WebAssembly build without publishing (do not push `wasm`). |
| HIST-1 | live (both); postponed | `02b`: cite an on-branch commit; state that the measured commit is off-branch until QC.6 re-measures. |
| HIST-2 | live (both); postponed | Restack pass: map change-naming citations to on-branch hashes; correct the 2026-12-10 log claim. |
| PLAN-5 | live (both); postponed | As HIST-1. |
| BUILD-1 | needs-run | Ledger row QC.2g, blocked; release dry run via `workflow_dispatch`. |
| PLAN-2 | needs-run | Ledger row QC.2h, blocked; `fresh-deps.yml` run on the tip. |
| DRAG-3 | needs-run | macOS marker check on Qt 6.12 (ledger row QC.12, blocked). |
| COMPLETE-1 | needs-run | `vtool -show-build` on a macOS build to confirm the binary's minimum (QC.11). |

### Order of work

1. Hash pass over the stack (HIST-1, HIST-2, PLAN-5), postponed by the user: map each change-naming citation to its on-branch copy, keep the validation citations, and correct the 2026-12-10 log line.
2. Runs, each recorded in a ledger row that stays blocked until run: COMPLETE-2 (QC.2f), BUILD-1 (QC.2g), PLAN-2 (QC.2h), DRAG-3 (QC.12), COMPLETE-1 (QC.11). Do not push to `wasm`.

## Findings

### COMPLETE-2

- **Status:** live on both tips.
- **Where:** `.github/workflows/wasm.yml:65`
- **Quote:** `git clone --depth 1 --branch 5.0.5 https://github.com/emscripten-core/emsdk`
- **Problem:** The WebAssembly build has not run on this configuration. It uses Qt 6.12.1 `wasm_multithread` (`wasm.yml:56-57`),
  Emscripten 5.0.5 (`wasm.yml:65-67`), and the zlib built from source under `EMSCRIPTEN` (`CMakeLists.txt:276-289`, FetchContent of
  zlib `v1.3.2` at `:284`). `wasm.yml` runs only on a push to the `wasm` branch (`:6-9`). A successful run commits the build to `site`
  and pushes it (`:84-112`), so the first run of this configuration is also a publish.
- **Evidence:** QC.2 (`LEDGER_02b_qt_ceiling.md:17`) lists CI runs for Build, Sanitizers, Lint and API docs only. QC.2a's note says
  the zlib path was "checked on Linux with its condition forced", which does not exercise the emcc build. No ledger row marks the
  WebAssembly build as unverified. `PLAN_02b_qt_ceiling.md` §6 checks only the Emscripten version against Qt's documentation.
- **Fix:** Add a ledger row for the WebAssembly build, `blocked` until it runs. Run it without publishing: either a
  `workflow_dispatch` trigger on `wasm.yml` whose site steps run only for ref `wasm`, or a local build (emsdk 5.0.5, Qt 6.12.1
  `wasm_multithread` through `qt-cmake`, then `cmake --build` on the `wiredpanda` target). Do not push to `wasm`. Record the run in the row.

### HIST-1

- **Status:** live on `02b-qt-ceiling`. On `05-semantics` the ledger and `RENDERING_BASELINE.md` agree, but on a commit that is not on the branch.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26` (QC.5 row) and `:54` (2026-10-31 log line); `.claude/RENDERING_BASELINE.md:15`
- **Quote:** `| QC.5 | ... | done | | Measured 2026-10-31 at \`59d41bbcd\`, after plan 1's P1.40 put the baseline in:`
- **Problem:** On `02b`, the QC.5 row and its log line cite `59d41bbcd`, while `RENDERING_BASELINE.md:15` cites `b060c198a`. Neither is an
  ancestor of `02b-qt-ceiling`. `b060c198a` is not an ancestor of `05-semantics` either. On `05` the ledger and the baseline cite
  `b060c198a` in both places, so the records agree, but the cited commit is off the branch.
- **Evidence:** `git merge-base --is-ancestor` fails for both hashes against both tips. `b060c198a`'s tree differs from the `02b` tip in
  `App`, `Scripts`, `CMakeLists.txt` and `Tests`.
- **Fix:** Cite a commit that is on the branch. The baseline is re-measured by QC.6 at the plan's tip (see "Needs a run or a ruling");
  until then the row states that the measured commit is off the branch and cites the on-branch commit that adds the baseline row.

### HIST-2

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:56-61` (the 2026-12-10 log line and the restack lines that follow it)
- **Quote:** "2026-12-10: Every branch rewritten ... every hash cited re-mapped to its rewritten copy where one exists, and a citation with no copy kept as it was."
- **Problem:** The log's claim is not true on the branch. Of the 97 hash citations in the commits of `02a..02b` (table at `/tmp/claude-1000/s/398213735754/scratchpad/adv/cited-hashes-02b.tsv`, pure-digit CI run IDs excluded), 79 name commits that are not ancestors of the commit that cites them, and 17 name objects the repository does not contain. `076e1659807d` is external (aqtinstall). `b060c198a` is an empty commit (its diff changes no files), while its subject says the hashes were re-mapped; it is cited by `RENDERING_BASELINE.md`. Validation citations (CI run IDs, probe commits, and named earlier copies that are explained as such) are legitimate off-branch references. Citations of changed commits are not.
- **Fix:** After the restack, map each change-naming citation to its on-branch replacement and keep the validation citations. Correct the log line so it describes what the map did. The map is produced in one pass over the stack, not per commit.

### PLAN-5

- **Status:** live on `02b-qt-ceiling`; on `05-semantics` the same as HIST-1.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26` and `:54`
- **Fix:** As HIST-1.

### BUILD-1

- **Status:** live on both tips. Needs a run.
- **Where:** `.github/workflows/wasm.yml:65`; `.github/workflows/deploy.yml:138` (`modules: qtmultimedia qtimageformats debug_info`)
- **Problem:** Two workflows changed for 6.12 have not run on this branch, and no ledger row records that. The WebAssembly build is COMPLETE-2 above. The release build (`deploy.yml`) runs only on `release: published` or `workflow_dispatch` (`deploy.yml:6-13`), and its `debug_info` module is not installed by `build.yml:107`, which installs only the two modules. Its upload and Sentry steps are gated on `github.event_name == 'release'` (`deploy.yml` `:478, :491, :677, :688, :984` on `02b`; `:498, :511, :697, :708, :1004, :1015` on `05`), so a dispatched dry run does not publish.
- **Fix:** Add rows for both runs, blocked until run. The release dry run: `gh workflow run deploy.yml --ref 02b-qt-ceiling -f version=<x>`. Record the run IDs.

### COMPLETE-1

- **Status:** needs-run. The floor is declared on both tips (QC.10).
- **Fix:** `vtool -show-build` on a macOS release build must report a minimum of 14.4 (QC.11, blocked until a macOS build).

### PLAN-2

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17` (the CI run list)
- **Problem:** Three workflows changed for 6.12 have no run on this branch and no row: `wasm.yml` (COMPLETE-2), `deploy.yml` (BUILD-1), and `fresh-deps.yml`. The fresh-distro run that the ledger cites (`894efd0bd`) is not an ancestor of `02b`, and `fresh-deps.yml` now reads its packages from `BUILD.md`, so a run must be made on the current tip.
- **Fix:** Run `gh workflow run fresh-deps.yml --ref 02b-qt-ceiling` and record the run ID in QC.2a. Add blocked rows for the WebAssembly and release runs (COMPLETE-2 and BUILD-1). Do not push to `wasm`, which publishes the site.

## Needs a run or a ruling

These cannot be closed in this checkout. Each needs a ledger row, left open until its run or decision.

- **COMPLETE-2, BUILD-1, PLAN-2:** the WebAssembly, release and fresh-distro workflows have not run on this configuration.
- **DRAG-3:** the macOS marker. The mechanism is confirmed on Qt 6.9.3's source only; it needs a macOS run on Qt 6.12.
- **HIST-1 / QC.6:** the baseline re-measurement at the tip.
- **COMPLETE-1:** the binary's minimum on macOS: `vtool -show-build` on a macOS build (QC.11).
