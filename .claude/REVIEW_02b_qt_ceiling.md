# Review of `02b-qt-ceiling`: open findings

Line numbers are for `02b-qt-ceiling` unless marked `05`. They were last checked at `02b-qt-ceiling` `b3fdfc4311` and `05-semantics` `de807ca2c5`, before the restack. The Qt sources cited are Qt 6.9.3 (the only Qt sources installed here); Qt 6.12 sources are not available.

Status is given per tip. "Live" means the defect is present on that tip.

## Summary

- 14 open findings, listed in the Dispositions table.
- Rulings needed from the user: DRAG-2, COMPLETE-1, PLAN-1, TESTS-1.
- Items that this checkout cannot close (runs on other platforms or workflows) are listed at the end.

## Dispositions

Status values: **live** (present on the tip(s) given, fix planned); **needs-run** (depends on a run this checkout cannot make); **needs-ruling** (the user's decision).

| ID | Status | Fix / disposition |
|---|---|---|
| COMPLETE-2 | live (both); needs-run | Ledger row for the WebAssembly build; run it without publishing (do not push `wasm`). |
| HIST-1 | live (both) | `02b`: cite an on-branch commit; state that the measured commit is off-branch until QC.6 re-measures. |
| HIST-2 | live (both) | Restack pass: map change-naming citations to on-branch hashes; correct the 2026-12-10 log claim. |
| HIST-4 | live (`05`) | Reword `66b440b917`'s message to say the range-loop rule is in `CLAUDE.md`. |
| PLAN-5 | live (both) | As HIST-1. |
| PLAN-8 | live (both) | Add one dated 2026-11-02 log line (five restacks). |
| PLAN-9 | live (`05`) | As HIST-4. |
| DRAG-2 | live (both) | IC palette ghost built from the IC the drop creates, or narrow the claim to non-IC elements; test with >4 ports. |
| DRAG-3 | live (both); needs-run (macOS, Qt 6.12) | 1x1 transparent `QDrag` pixmap; the macOS marker check needs a run. |
| BUILD-1 | live (both); needs-run | Ledger rows for the WebAssembly and release runs; release dry run via `workflow_dispatch`. |
| PLAN-2 | live (both); needs-run | `fresh-deps.yml` run on `02b` recorded in QC.2a; blocked rows for WebAssembly and release. |
| COMPLETE-1 | live (both); needs-ruling | User's decision on the macOS floor; `vtool -show-build` on a macOS build to confirm the binary's minimum. |
| PLAN-1 | live (both); needs-ruling | Choose (a) amend `PLAN_rules.md` §1, or (b) reword ledger lines 12 and 51. |
| TESTS-1 | live (both); needs-ruling; needs-run | Comment and P2.59 row say what the ratio misses; a deterministic walk check, broken once. |

### Order of work

1. Hash pass over the stack (HIST-1, HIST-2, PLAN-5): map each change-naming citation to its on-branch copy, keep the validation citations, and correct the 2026-12-10 log line.
2. Log and commit messages: PLAN-8 (the dated 2026-11-02 line); HIST-4 and PLAN-9 (reword `66b440b917`'s message, rebasing `05-semantics` from it).
3. Runs, each recorded in a ledger row that stays blocked until run: COMPLETE-2, BUILD-1, PLAN-2, DRAG-3. Do not push to `wasm`.
4. Rulings: DRAG-2, COMPLETE-1, PLAN-1, TESTS-1.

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

### HIST-4

- **Status:** live on `05-semantics`.
- **Where:** `CLAUDE.md:119` (the GCC 13.3 `-Wrange-loop-construct` note); the commit that adds it, `66b440b917` ("fix(view): a zoom keeps the point it pivots on still"), has a message that does not mention it.
- **Problem:** The rule that the test's loop binds its pairs by reference for GCC 13.3 is recorded in `CLAUDE.md` but not in the commit message that adds it.
- **Fix:** Reword `66b440b917`'s message to say that the test's loop binds its pairs by reference for GCC 13.3, which `CLAUDE.md` records. Do this by rebasing `05-semantics` from that commit.

### PLAN-5

- **Status:** live on `02b-qt-ceiling`; on `05-semantics` the same as HIST-1.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26` and `:54`
- **Fix:** As HIST-1.

### PLAN-8

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:50-61` (the log)
- **Problem:** The log has no 2026-11 entry (`grep -c 2026-11` gives 0), although five record commits dated 2026-11-02 each rebased the stack and re-mapped hashes in the ledger: `48a8ee4848` (onto P1.41), `d3ff054452` (onto P1.42), `75205714d0` (onto the Qt floor's new hashes), and `6cdcaf59fb` and `afc6ae1230` (ledger re-maps). The log has the 2026-10-30 rebase but none of these. The rule at `PLAN_rules.md` on `05` (`ae9d94050`) requires a record commit to be named in the log.
- **Fix:** Add one dated 2026-11-02 log line naming the restacks and saying the hashes were re-mapped. Name each record commit in the log in the same pass if the rule applies to this ledger.

### PLAN-9

- **Status:** live on `05-semantics`.
- **Fix:** As HIST-4.

### DRAG-2

- **Status:** live on both tips.
- **Where:** `App/UI/ElementPalette.cpp:95` (IC files) and `:141` (embedded ICs)
- **Quote:** `const QPixmap pixmap(":/Components/Logic/ic-panda.svg");`
- **Problem:** The palette ghost for an IC is the label's 64x64 generic icon (`ic-panda.svg` has `width="64px" height="64px"`), placed at the snapped drop point (`ElementLabel::dragPicture()` returns `{pixmap(), QPointF(dragOffset()), QPointF()}`, `ElementLabel.cpp:151`). The IC the drop creates is sized by its ports. `IC::boundingRect()` is `renderBodyBounds()` (`IC.cpp:329-331`), which is `portsBoundingRect().united(QRectF(0, 0, 64, 64))` (`GraphicElement.cpp:192-195`). Ports are placed at `y = 32 - n*step + step` with `step = 8`, spaced 16 apart (`GraphicElement.cpp:296-313`). With 8 inputs the first port is at y = -24 and the last at y = 88, so the IC is taller than the ghost and extends above its origin. The plan (§2.1), the QC.1 row and the commit message say the ghost shows "the element at its size in the scene", which holds only for non-IC elements.
- **Evidence:** `TestSceneDropHandler.cpp:262-277` uses only `ElementType::And`, and compares the ghost with `label.pixmap()`, so it cannot see the mismatch.
- **Fix:** For IC labels, build the picture from the IC the drop will create: build it off-scene through `ElementFactory` and `loadFromDrop`/`initEmbeddedIC`, render it, and set `Picture::topLeft` to its `boundingRect().topLeft()`. Make the palette test compare the ghost's rect with the dropped element's `sceneBoundingRect()`, and add an IC case with more than four ports on a side. Or narrow the plan, ledger and commit-message claim to non-IC elements.

### DRAG-3

- **Status:** live on both tips. Confirmed on Qt 6.9.3's source; needs a macOS run on Qt 6.12 (see "Needs a run or a ruling").
- **Where:** `App/Element/ElementLabel.cpp:145` and `App/Scene/ClipboardManager.cpp:301`
- **Quote:** `drag->exec(Qt::CopyAction, Qt::CopyAction);`
- **Problem:** Both `QDrag`s have no pixmap and carry only the custom MIME formats (`MimeType::DragDrop`, `MimeType::CloneDrag`). On macOS, Qt's Cocoa backend substitutes `QPlatformDrag::defaultPixmap()`, a 13x9 dotted-rectangle XPM (`gui/kernel/qplatformdrag.cpp:153-173`), when the drag pixmap is null and the data has no image, text or URLs (`plugins/platforms/cocoa/qcocoadrag.mm:236-290` in 6.9.3). So a stray marker follows the cursor for the whole drag, next to the scene's own ghost. Windows and X11 do not show it.
- **Fix:** Give each `QDrag` an explicit 1x1 pixmap filled with `Qt::transparent`, so no platform substitutes its default. State this in the existing "QDrag is given no picture" comments (`ElementLabel.cpp:141`, `ClipboardManager.cpp:298`).

### BUILD-1

- **Status:** live on both tips. Needs a run.
- **Where:** `.github/workflows/wasm.yml:65`; `.github/workflows/deploy.yml:138` (`modules: qtmultimedia qtimageformats debug_info`)
- **Problem:** Two workflows changed for 6.12 have not run on this branch, and no ledger row records that. The WebAssembly build is COMPLETE-2 above. The release build (`deploy.yml`) runs only on `release: published` or `workflow_dispatch` (`deploy.yml:6-13`), and its `debug_info` module is not installed by `build.yml:107`, which installs only the two modules. Its upload and Sentry steps are gated on `github.event_name == 'release'` (`deploy.yml` `:478, :491, :677, :688, :984` on `02b`; `:498, :511, :697, :708, :1004, :1015` on `05`), so a dispatched dry run does not publish.
- **Fix:** Add rows for both runs, blocked until run. The release dry run: `gh workflow run deploy.yml --ref 02b-qt-ceiling -f version=<x>`. Record the run IDs.

### COMPLETE-1

- **Status:** live on both tips. Needs a ruling and a macOS binary check.
- **Where:** `.github/workflows/deploy.yml:33` (macos-26, Qt 6.12.1)
- **Problem:** The macOS release is built on Qt 6.12.1, whose `Qt6ConfigExtras.cmake:61` sets `QT_SUPPORTED_MIN_MACOS_VERSION` to 14.4 (6.9.3 sets 12). Nothing in the project declares a deployment target: there is no `CMAKE_OSX_DEPLOYMENT_TARGET` and no `LSMinimumSystemVersion` in `App/Resources/macOS/Info.plist.in`, and the release build uses a plain `cmake --preset sentry-breakpad` (`deploy.yml:705-708`, with no toolchain file). The Qt default is applied by `QtAutoDetectHelpers.cmake:420-430`, which a plain `find_package(Qt6)` does not load, so the mechanism that would set 14.4 is not established. The binary's real minimum is set by the runner's SDK and needs `vtool -show-build` on the built app to settle. The update checker picks the macOS asset by platform alone (`App/Core/UpdateChecker.cpp:56-58`), so it offers the DMG to any macOS version.
- **Fix:** A decision for the user (see "Needs a run or a ruling"). Either (a) declare the floor: set `CMAKE_OSX_DEPLOYMENT_TARGET` on Apple before `project()` and `LSMinimumSystemVersion` in `Info.plist.in` from the same value, and state the minimum macOS in the release notes and README; or (b) keep the floor undeclared and document it. Optionally have the update checker skip the offer below the declared minimum.

### PLAN-1

- **Status:** live on both tips. Needs the user's ruling.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:12` and `:51`; `.claude/PLAN_rules.md:37` and `:40-42`
- **Quote:** ledger line 51: "The ceiling has landed; QC.2b waits on the merge into `master`."
- **Problem:** The ledger declares the plan landed while QC.2b is `blocked`. `PLAN_rules.md` defines landing as "every row done, dropped, or carried", and `blocked` is none of those. QC.2b waits on the merge of the stack into `master`, which `PLAN_rules.md:37` says is not done ("nothing is merged into `master`").
- **Fix:** Decide between (a) amending `PLAN_rules.md` §1 so that a row blocked on a repository setting the user changes outside the plans' order does not hold up landing, and citing the amendment in the ledger's "has landed" line; and (b) rewording ledger lines 12 and 51 to say the ceiling's own work landed with QC.2b carried as the user's action at the merge.

### PLAN-2

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17` (the CI run list)
- **Problem:** Three workflows changed for 6.12 have no run on this branch and no row: `wasm.yml` (COMPLETE-2), `deploy.yml` (BUILD-1), and `fresh-deps.yml`. The fresh-distro run that the ledger cites (`894efd0bd`) is not an ancestor of `02b`, and `fresh-deps.yml` now reads its packages from `BUILD.md`, so a run must be made on the current tip.
- **Fix:** Run `gh workflow run fresh-deps.yml --ref 02b-qt-ceiling` and record the run ID in QC.2a. Add blocked rows for the WebAssembly and release runs (COMPLETE-2 and BUILD-1). Do not push to `wasm`, which publishes the site.

### TESTS-1

- **Status:** live on both tips. The bound cannot tell a cheap per-item walk from linear cost.
- **Where:** `Tests/Unit/Scene/TestScene.cpp:2230` (`QVERIFY2(growth < 5.0, ...)` on `02b`; `:2263` on `05`); the comment at `:2153` ("must stay linear in them")
- **Problem:** The test's only control shown to fail is Qt's own quadratic removal, which the undo runs into before the paint indexes the paste. P2.59's row (`.claude/LEDGER_02_master_fixes.md:86`) records that a removal walking a list of the scene's items once per removed item grew the ratio only 2.6 to 2.9 at 500 against 16,000, under the bound of 5. The bound therefore does not catch that regression. The comment says the undo "must stay linear", but the test bounds only a quadratic term the size of Qt's removal cost.
- **Fix:** Make the comment and P2.59's row say what the ratio catches (a removal whose per-item cost grows like Qt's unindexed-list search) and what it misses (a cheap per-item walk). Pin the walk with a deterministic check rather than timing: count the items `CommandUtils::deleteItems()` and `Scene::removeItem()` visit per removed item through a test hook, or assert that the undo makes no `scene->items()` query. Break the check with a walking removal and record the result in P2.59's row.

## Needs a run or a ruling

These cannot be closed in this checkout. Each needs a ledger row, left open until its run or decision.

- **COMPLETE-2, BUILD-1, PLAN-2:** the WebAssembly, release and fresh-distro workflows have not run on this configuration.
- **DRAG-3:** the macOS marker. The mechanism is confirmed on Qt 6.9.3's source only; it needs a macOS run on Qt 6.12.
- **TESTS-1:** the current growth of a cheap per-item walk, on a relwithdebinfo build.
- **HIST-1 / QC.6:** the baseline re-measurement at the tip.
- **COMPLETE-1:** the macOS floor. Needs the user's decision and `vtool -show-build` on a macOS build.
- **PLAN-1:** the landing rule. Needs the user's ruling.
