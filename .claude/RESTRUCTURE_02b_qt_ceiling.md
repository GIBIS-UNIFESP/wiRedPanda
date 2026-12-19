# 02b-qt-ceiling: restructure plan

Static analysis of the 24 commits in `02a-qt-floor..02b-qt-ceiling`: 4 code commits and 20 docs commits. The full patch was read, every hunk. No builds or tests have been run for this analysis. Hash citations in the ledger are stale by design and are not treated as findings.

## Current state

| Commit | Files | Kind | Subject |
|---|---|---|---|
| `ddb0107180` | 13 | code | feat: the scene draws the drag's picture where the drop will put it |
| `3b49dd13e8` | 32 | code, mixed | build: use Qt 6.12.1 |
| `587a75db5c` | 17 | code | fix: the loader inflates a file's payload with zlib, not qUncompress() |
| `f77445ad4d` | 1 | code (CI) | ci: the fresh-distro job reads its packages from BUILD.md and pins CMake to the minimum |
| 20 docs commits | 1 to 2 each | docs | ledger rows, plan text, `BUILD*.md` (`3a868b240f`), `RENDERING_BASELINE.md` (`28aa1f4bc6`), restack notes |

Findings from the full read:

- **`ddb0107180` is coherent.** Its feature, its four tests and its message agree. No defect found by reading. It is not run.
- **`3b49dd13e8` holds three unrelated changes:**
  1. The Qt 6.12.1 bump: CI workflows, devcontainer, recipes, `/wd4702` in `CMakeLists.txt`, the `ThemeManager.cpp` and `Serialization.cpp` comments, the `TestUtils.h` comment, and the `TestSerialization.cpp` changes that rewrite the truncated-stream warning expectation.
  2. The macOS 14.4 floor, which the message does not mention: the `CMAKE_OSX_DEPLOYMENT_TARGET` default and the comment that names Qt's floor in `CMakeLists.txt`, `LSMinimumSystemVersion` in `Info.plist.in`, `macOsMeetsFloor()` in `UpdateChecker.{h,cpp}` with its test, and the README line in three languages. It is user-visible: users on macOS 13 are no longer offered updates.
  3. Planning docs: `PLAN_10_gpu_canvas.md` and `PLAN_rules.md`.
- **`587a75db5c` is a master fix, not a ceiling change.** Its message says the defect is in Qt 6.8 to 6.11.2, and `master` builds with Qt 6.9.3 today, so `master` has the defect now. Its fix does not depend on 6.12. The ledger files it under QC.2a, which is a ceiling row.
- **`f77445ad4d` repairs a CI job the floor created.** It rewrites `fresh-deps.yml`, which the 02a floor commit introduced.
- **The `coverage.yml` job name is `Ubuntu-Qt6_12_0-Code_Coverage`**, while the version it installs is `6.12.1`. The commit that introduced the version rename also introduced this mismatch.

## Decisions

1. **Move `587a75db5c` to `02-master-fixes`**, below 02a. This is the recommended home. The ledger's QC.2a row then moves to a master-fix row. The commit's `CMakeLists.txt`, CI, recipe and test hunks land in files the master and floor lines already touch, so the restack must resolve them.
2. **Move `f77445ad4d` into 02a's CI commit**, once 02a is restructured. It reads `BUILD.md`'s Debian 13 and Ubuntu 26.04 line, and that line must already name `zlib1g-dev`, which the moved zlib fix adds.
3. **Split `3b49dd13e8` into two commits**, and keep the planning docs out of both:
   1. **Qt 6.12.1 bump.** CI workflows, devcontainer, the three `BUILD*.md` recipes and `DEVELOPER_GUIDE.md`, `README*.md` version text, `CMakeLists.txt` `/wd4702`, the `ThemeManager.cpp` and `Serialization.cpp` comments, `TestUtils.h`, `CLAUDE.md` (kept here because its Qt version claims are part of the bump). The `coverage.yml` job name becomes `Ubuntu-Qt6_12_1-Code_Coverage`. The `TestSerialization.cpp` hunks are dropped, because the moved zlib fix removes the qUncompress path they test.
   2. **macOS 14.4 floor.** `CMakeLists.txt` top block, `Info.plist.in`, `UpdateChecker.{h,cpp}`, `TestUpdateChecker.{h,cpp}`, the three README macOS lines. Its message must say it changes which macOS releases get update offers.
   - `PLAN_10_gpu_canvas.md` and `PLAN_rules.md` move to the final docs commit.
4. **Keep `ddb0107180` as it is.**
5. **Squash the 20 docs commits into one final docs commit**, placed last on the branch. It carries the `BUILD*.md` installer text from `3a868b240f`, the ledger, the `RENDERING_BASELINE.md` row, the release-notes section and the two plan files.

Resulting 02b, bottom to top: `ddb0107180`, Qt 6.12.1 bump, macOS 14.4 floor, final docs.

## Consequences

- The zlib fix moves below 02a, so 02a, 02b, and every branch above them must be restacked. That includes the 02a restructure.
- Hash citations in the ledger go stale again. That is expected.
- The ledger's QC.2a row and the release notes' zlib wording need the move reflected in the final docs commit.

## Verification required

The analysis is static. Each new commit must build and pass its tests at its own position. The checks that matter for this split:
- the moved zlib fix builds and passes on `02-master-fixes`, where the floor is not yet raised;
- the bump commit builds after the zlib fix lands, with its `TestSerialization.cpp` hunks dropped and the remaining serialization tests passing;
- `testMacOsFloor` passes on Linux, where `QOperatingSystemVersion` is constructible;
- the `coverage.yml` rename does not break a required check. That is a repository setting, which needs confirming.

## Open items

- **Required checks.** Whether `master`'s branch protection names the coverage job, so the rename can break it. The user's to check.
- **Zlib fetch pin.** The Windows and WebAssembly `FetchContent` pins zlib to the tag `v1.3.2`, not a commit SHA. The repo pins its actions by SHA. Pinning zlib to a SHA is recommended, and it is a change the user should approve.
- **External claims not verified here:**
  - Qt 6.12 sets `QT_SUPPORTED_MIN_MACOS_VERSION` to 14.4 (the `CMakeLists.txt` comment);
  - QTBUG-150081 is fixed in 6.11.3 and 6.12.0, and picked to 6.8;
  - the Fedora package `zlib-ng-compat-devel` provides `zlib.h`;
  - the glibc figures in the recipes.
- **aqtinstall pin.** CI installs Qt through a pinned commit of aqtinstall's master (QC.D4), not a release. This is documented as blocked until a release reads Qt 6.12's Windows x64 repository.
