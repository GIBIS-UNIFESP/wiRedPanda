# Ledger: the Qt 6.8 floor

Tracks the items of `.claude/PLAN_02a_qt_floor.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`QF.4a`, `QF.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `02a-qt-floor`, recreated on 2026-12-23 from `02-master-fixes` at `b8c783deed` (`LEDGER_migration.md`): four
commits, the tests, the code, the documents and CI. The old line, created 2026-10-28, is the tag
`archive/2026-12-21/02a-qt-floor`; the rows' hashes are the new branch's, the log's older ones the old line's.

**Landed** on 2026-12-23, at the user's word, with the macOS jobs not run (QF.15); they have run since (QF.11a, QF.15).
QF.16 and QF.16a, found since, wait on a fold.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| QF.1 | CMake: `find_package` asks for 6.8, WebAssembly keeps 6.9; the `lupdate` options and plan 1's translatable-strings target no longer wait for 6.7 (§2.1) | done | `d3f5d76ee3` | Shown to fail: configuring against Ubuntu 24.04's apt Qt (6.4.2) stops at `find_package`, naming the version Done: configuring the floor against Ubuntu 24.04's apt Qt, in a bare `ubuntu:24.04` container, stops at `find_package`, naming Qt 6.4.2 against the 6.8 asked for. `translatable_strings_lupdate` builds unconditionally. Recreated 2026-12-23, the container's stop at `find_package` seen again. |
| QF.2 | The dead guards: `Common.h`'s `qCDebug` override, `ThemeManager`'s palette-lightness guess and its comments, its three 6.8 blocks made unconditional, the colour-scheme tests' and the macOS palette tests' skips, `QVERIFY_THROWS` (37 uses to `QVERIFY_THROWS_EXCEPTION`), `LanguageManager.cpp`'s comment, the developer guide's two passages (§2.2) | done | `35de1c928d`, `d3f5d76ee3` | Shown to fail: with the `colorSchemeChanged` connection removed, the colour-scheme test that expects a reaction fails; a `QVERIFY_THROWS_EXCEPTION` whose expression throws nothing fails its test Done, on relwithdebinfo: with the connection taken out, `testSystemColorSchemeChangeReactsWhenThemeIsSystem` fails; `QVERIFY_THROWS_EXCEPTION(std::exception, (void) 0)` fails `testExportToArduinoThrowsOnEmptyFileName` ("Expected exception of type std::exception to be thrown but no exception caught"). Recreated 2026-12-23, both breaks failing again. Two more checks for an older Qt went: `TestSerialization`'s for 6.3, which plan 2's zlib fix brought (`ee87499c7d`), and `TestMinimapWidget`'s for 6.8, `master`'s. The wrapper had 41 uses in 13 files by then, `TestICRegistry` and `TestSceneDropHandler` the two new ones. |
| QF.3 | The documents: Qt 6.8 in the READMEs, the build documents, the developer guide and the dev container's README, in three languages; which releases have it and which use the aqt recipe (§2.3) | done | `460d4eda4c` | The recipe and the apt line are checked by the fresh distro workflow, started by hand on the pushed branch, since a push never runs it (QF.5, §4); the version statements by a search for "Qt 6.2" to "Qt 6.7" in the READMEs, `BUILD*.md`, `CONTRIBUTING.md`, the developer guide and the dev container's README, which finds none here and 16 lines on `master` (2026-12-25). Done: aqtinstall at Qt 6.9.3 first, a distribution's packages the fallback where they ship 6.8 or later (QF.D6, the user's ruling of 2026-10-28). The distributions' Qt read from their images: Debian 12 6.4.2, Debian 13 6.8.2, Ubuntu 22.04 6.2.4, 24.04 6.4.2, 25.04 6.8.3 and 25.10 6.9.2 (both end of life, not named), 26.04 6.10.2, Fedora 6.11.2, Arch 6.12.0. Recreated 2026-12-23. |
| QF.4 | The aqt recipe: a compiler, Qt Multimedia and Qt Image Formats, the plugins' run-time libraries, no `libxcb-xinerama0` (§2.4) | done | `460d4eda4c` | Shown to fail: the recipe as on `master`, in a bare Ubuntu 24.04 container, fails to configure, Qt Multimedia missing (as on the branch); the `ldd` check fails with one of the plugins' libraries left out of the recipe Done, in bare `ubuntu:24.04` containers: the recipe as on `master` fails to configure, Qt Multimedia missing (a compiler came with `python3-pip`); the new one, taken from `BUILD.md` as written, builds, its `ldd` check passes and `wiredpanda --version` runs offscreen; with `libxcb-cursor0` removed the `ldd` check fails, naming `libxcb-cursor.so.0`. The FFmpeg backend tries PipeWire at run time and works without it. The macOS recipe's architecture and modules read from `aqt list-qt`; it runs first in CI's `aqt-macos` job. Recreated 2026-12-23, with `zlib1g-dev`, which plan 2's loader needs. In clean `ubuntu:24.04` containers the recipe installs Qt 6.9.3 and CMake 4.5.1, the `ldd` check passes and fails without `libxcb-cursor0`, and wiRedPanda builds and runs offscreen. |
| QF.5 | CI: the matrix's comment naming the floor's 6.8 entries; the fresh distro jobs on Debian trixie and Ubuntu 26.04; the aqt job with its `ldd` check; the minimum CMake on Debian trixie (§2.5) | done | `a3e4ba7b84` | Shown to fail: the fresh distro workflow's old `ubuntu:24.04` apt job, run locally against the raised floor, stops at `find_package` Done: the old `ubuntu:24.04` apt job, run locally against the floor, stops at `find_package` (QF.1). The `aqt` and `aqt-macos` jobs take their recipes out of `BUILD.md`; a changed line in `BUILD_es.md`'s recipe fails the translations' check, run locally. 2026-12-18: the check compares each whole block, so a Spanish file without the Linux block's venv line fails it, which the first-line check it replaced passed; a changed macOS `PATH` line in `BUILD_pt_BR.md` fails the `aqt-macos` job's own check, run locally. The fresh distro workflow is started by hand on the pushed branch. Recreated 2026-12-23: the two aqtinstall jobs are one with a matrix, `aqt`, and the `ldd` check finds the recipe's Qt whatever its version. A changed line in either translation's recipe, or in its apt line, fails, run locally. macOS runs first in CI. |
| QF.6 | Which of the 11 test files include `TestUtils.h` only for `QVERIFY_THROWS`: four on the branch, checked on `master` by compiling each alone without the include (§6) | done | `35de1c928d` | Shown to fail: a file that uses another helper fails to compile without the include Done: three files drop the include (`TestDolphinExporter`, `TestDolphinModelBuilder`, `TestCircuitExporter`, the last using `TestUtils::ScenePointer` from `Goldens.h`); `TestFileUtils`, one of the branch's four, now uses `TestUtils::` and keeps it, as do the other seven. Recreated 2026-12-23: a fourth file drops it, `TestSceneDropHandler`; `TestDolphinFile` and `TestDolphinSerializer`, tried too, do not compile without it. |
| QF.7 | The rendering baseline at the plan's end (`PLAN_01_characterization.md` §4.7, `Scripts/profile_probe.sh baseline`), its row in `.claude/RENDERING_BASELINE.md` | done | | Taken 2026-12-23 at `e507d539b4`, Qt 6.9.3, all three circuits, P1.53 having let the probe run to its end: within 0.9% of plan 2's row, but `combinational_1000` zoomed to fit, 1.9% more, 6.9 of its 7.4 million instructions in glibc's allocator. The memory of a copy of an IC is plan 2's within 0.01%. |
| QF.8 | The local Qt 6.7.3 suite run, dropped (its ID was QF.6 until 2026-10-21; the include check took that ID) | dropped | | Dropped 2026-10-21 at the user's ruling ("go with 6.8"): no 6.7.3 build was left to run. Restored 2026-12-18 under a new ID, since QF.6 was reused. |
| QF.9 | The first Windows and macOS 6.7.3 runs, dropped (its ID was QF.7 until 2026-10-21; the rendering baseline took that ID) | dropped | | Dropped 2026-10-21 at the user's ruling ("go with 6.8"), with QF.8's row. Restored 2026-12-18 under a new ID, since QF.7 was reused. |
| QF.10 | The release notes: a section for this plan, "Plan 2a, the Qt 6.8 floor" | done | `460d4eda4c` | `.claude/RELEASE_NOTES.md`, between plan 2's section and plan 3's. One item, for contributors: the build needs Qt 6.8 and CMake 3.27. Nothing a user runs changes. |
| QF.11 | The Qt cutoff, `QT_DISABLE_DEPRECATED_BEFORE`, raised from 6.2 to 6.8 with the three test calls to `setActiveWindow()` replaced, as the `QT_WARNING` pragmas and comments in those tests suggest | done | `35de1c928d` `d3f5d76ee3` | Raised: `QT_DISABLE_DEPRECATED_BEFORE` is `0x060800`, the three test calls are `activateWindow()` with a wait, and `ElementLabel.cpp`'s two `pixmap(Qt::ReturnByValue)` calls are `pixmap()` (the plan's §1.1). The 2026-12-18 decision to keep the cutoff at 6.2 is withdrawn: the user ruled it wrong on 2026-12-19. The code commit's suite passed 227 of 227. The three test calls went first, in the tests' commit. |
| QF.11a | `TestElementEditor` finds no active window on native macOS | done | `35de1c928d` | A row for a fix that only the log had (2026-12-25). Build 51416290009 failed on macos-15 at `testDestroyingTheEditorWithAFocusedField`; the class runs offscreen in CTest since. Green on macos-26 in this branch's Build 51430635210 and on macos-15 (Qt 6.8.3) in `02b-qt-ceiling`'s, 51430634578. The cause is told apart in QF.16 |
| QF.12 | `FileUtils::commitWhenWritten()` and its test (P2.D9): kept on every Qt; its comments state the rule, not Qt 6.7 (§1.3) | done | `a1a29cfdb8` | Kept under P2.D9, plan 2's ruling. The comments gave Qt 6.7 as the reason, below the floor; they now state the rule. Qt 6.8.2, 6.8.3 and 6.9.3 refuse that commit themselves (P2.34), so the helper is defence in depth. |
| QF.13 | The masks of the blurred pictures in plan 1's body goldens (P1.50b) removed, every supported Qt rendering the blur filters alike (§8) | done | `35de1c928d` | Added 2026-12-21 with P1.50b. In the tests' commit, not the code's: it changes tests alone. No golden changes: the masks were off from Qt 6.8 on, where every blurred pixel was compared already. The check on a Qt 6.7.3 was not run, no such build being left |
| QF.14 | Each of the floor's commits that changes code built on its own and the suite run on it (the plans' rules, §3) | done | `35de1c928d`, `d3f5d76ee3` | 228 of 228 on each, relwithdebinfo, with the changed sources compiled alone, as written (`a0e588bb1c`, `3b18063a54`); not again since they were rewritten (MG.9). The documents' and CI's commits change no code and were not built, but for the container build of QF.4 |
| QF.15 | `BUILD.md`'s macOS recipe has not run on this branch: the fresh distro workflow's macOS job got no runner | done | | Job 158477318386 of run 51301459662, cancelled before its first step, as were Build's two macOS jobs. Closes on that job's green run on `02b-qt-ceiling`'s tip (QC.2h), where the recipe installs Qt 6.12.1 Closed 2026-12-23: job 158557339756 of run 51324944938, green, installs Qt 6.12.1 and builds a program that runs |
| QF.16 | The GUI test classes run on native windows in a plain `ctest` on macOS and Windows; only CI's GUI step puts them offscreen | todo | | Found 2026-12-25. Since `35de1c928d` they rely on `activateWindow()` and a wait of up to 5 s whose end is not checked, which holds only while the test's process is the active application: `TestElementEditor`'s first windows activated on macos-15, the later ones, with other native tests starting beside it, did not. Fix, in that commit: `QT_QPA_PLATFORM=offscreen` in the GUI tests' CMake environment on macOS and Windows alone (Linux defaults to it, and a property would override a platform the developer chose there), CI's own variable then dropped; the commit's message and comment, which say macOS does not activate a test's window, give that reason. Checked on CI's macOS and Windows jobs |
| QF.16a | Seven context-menu tests of `TestElementEditor` skip on macOS, their reason being that native windows make them unreliable "outside the offscreen QPA platform", where CTest now runs the class | todo | | Found 2026-12-25. Since `35de1c928d` they run on no Mac: macos-15 (job 158978285764) and macos-26 (158978273137) print the seven skips from the offscreen platform. Fix, in that commit: each skips only where `QGuiApplication::platformName()` is not `offscreen`, for a direct run on a Mac. Checked on a macOS job's log, the seven passing |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: the floor raised from 6.7 to 6.8 at the user's ruling ("go with 6.8"), after RS.12's pass over the
  floor's decisions found that no maintained distribution ships 6.7, Qt's support for 6.7 ended in March 2025 while
  6.8 is supported until 2029, and CI's oldest Qt is already 6.8. QF.D1 now says 6.8; QF.D5 (the 6.8 guards stay)
  became "no new CI build", the 6.8 guards joining the dead ones (QF.2). The rows for a local 6.7.3 suite run (QF.6)
  and the first Windows and macOS 6.7.3 runs (QF.7) went, with no 6.7.3 build left to run; the include check, QF.8,
  is now QF.6. QF.5's break is now the old apt job against the raised floor, since no 6.7.3 job exists to break.
- 2026-10-28: branch created from `02-master-fixes` at `f73422ab7`, plan 2 done. QF.1 to QF.6 doing (`74b20a4f9`):
  the floor, its dead guards, the documents, the recipes and CI in one commit; tip checked, suite 227/227 on
  relwithdebinfo, every changed source compiled alone and at `-O3`, `fix_style.py` clean.
- 2026-10-28: QF.D6 and QF.D7 added at the user's rulings: aqtinstall first with a distribution's packages the
  fallback; the floor and the ceiling separate plans, the ceiling's (Qt 6.12.0, the drag picture for issue #367) right
  after this one. The macOS recipe and its CI job added with them.
- 2026-10-28: QF.1 to QF.6 done: CI green on `48244a14e`, Build 40798106953, Sanitizers 40798106948, Lint
  40798107241, API docs 40798107236, and the fresh distro workflow, started by hand, 40798106406 (Debian trixie,
  Ubuntu 26.04, the minimum CMake, aqtinstall on Ubuntu 24.04 and on macOS 15). The floor has landed.
- 2026-10-29: rebased onto `02-master-fixes` at `473c374d4`, plan 2's folds from the Qt ceiling's CI (QC.2d,
  QC.2e); the hashes above re-mapped.
- 2026-10-31: QF.7 added and done: the rendering baseline measured at the plan's end, `fc75908cc` (the branch's copy of `3a8bfebb3`, which is off the stack), after plan 1 took it
  (P1.40).
- 2026-12-10: Every branch rewritten (plan 1's ledger, 2026-12-10): this plan and its ledger named after the branch,
  `02a`, from the commit that made them; every hash cited re-mapped to its rewritten copy where one exists, and a
  citation with no copy kept as it was. No application or test code changed.
- 2026-12-13: restacked onto plan 2's branch at `d2e46bf9c`, with its two commits that edit other plans (`7818119d9`, `0d7f5486c`) moved to `00-plans`; no code changed.
- 2026-12-18: the review of `REVIEW_02a_qt_floor.md`. Branch base: `02-master-fixes` at `f73422ab7` when created, `2fc2d7859` now (rebased at each restack; the 2026-11-02 restacks were onto plan 1's P1.41 and P1.42 and plan 2's P2.103 to P2.106). The floor's changes are in one commit, `c0d07f60d`, with the dev container's `libxcb-xinerama0` removed and the release notes' section (QF.10). The Qt cutoff stays at 6.2 (QF.11): raised, the code needs `setActiveWindow()` and `pixmap(Qt::ReturnByValue)` changed, and the tests that need an active window fail offscreen. The 6.7.3 rows are restored as QF.8 and QF.9, dropped, since their old IDs were reused. Rendering baseline (QF.7): blocked, the probe's own clock check fails on `combinational_1000` (`8494747a6`); the user's ruling needed.
- 2026-12-19: restructured per `.claude/RESTRUCTURE_02a_qt_floor.md`: the floor commit split into tests (`2f19ea2e32`), code (`66e2d735f5`), docs and recipes (`e3d8b524da`) and CI (`e74a8fa5e8`), in that order; the twelve docs commits squashed into this branch's closing docs commit, with the restack notes folded into its log. The tests and code commits each built and passed the suite (227 of 227). The code raises the cutoff to 6.8 and replaces the `setActiveWindow()` calls, as the plan's decision 1 says; QF.11's 2026-12-18 decision says the cutoff stays at 6.2. The code and this ledger disagree on QF.11 until the user rules.
- 2026-12-21: the stack's validation. QF.11 lists its commit (`66e2d735f5`, the code commit); QF.13 added with plan 1's
  P1.50b; the header names QF.7's block (plan 1's P1.53). The plan's text says one slice of four commits, as the
  restructure of 2026-12-19 left it, and cites the buzzer's comment where `master` has it (`Buzzer.h:39`).
  Documentation only.
- 2026-12-21: the user's ruling, "we should bring back the compile/test all commits when doing this new stack": the
  rules' §3 builds every commit that changes code on its own and runs the suite on it, at writing and at every
  rewrite. QF.14 added for the slice's commits, and the plan's §4 no longer checks only the slice's tip.
  Documentation only.
- 2026-12-21: QF.7 waits on P1.53's fix, which the user ruled ("go with (b)"): each baseline circuit checked by the
  kind it is declared. Documentation only.
- 2026-12-23: recreated by hand on `02-master-fixes` at `b8c783deed` (MG.2b): `a0e588bb1c`, `3b18063a54`, `f3ccfd8342`
  and `e507d539b4`. QF.7, QF.13 and QF.14 done. Not pushed.
- 2026-12-23: pushed at the user's word. CI on `e507d539b4`: Build 51301455319, 9 of 11 jobs green, macos-26 and
  macos-15 cancelled with no step run, for want of a runner; Sanitizers 51301455150, Lint 51301455344 and API docs
  51301455416 green; the fresh distro workflow, started by hand, 51301459662, 4 of 5 green, its macOS job cancelled
  alike. The user accepts it ("except for the macos runners that are unavailable all CI passed"): the floor has
  landed. QF.15 added.
- 2026-12-23: QF.15 closed. The branch rebased on `master` at `2144602c2b` (`LEDGER_migration.md`), the rows' hashes
  the new ones.
- 2026-12-23: Build 51416290009 failed on macos-15, the branch's first run there:
  `testDestroyingTheEditorWithAFocusedField` found no active window, since native macOS does not activate a test's
  window by `activateWindow()`, which `35de1c928d` brought for `setActiveWindow()`; each other wait of the class ran out
  after 5 s. `TestElementEditor` now runs offscreen, folded into that commit, and the branches above restacked. Every
  other job but the cancelled macos-26 passed. Pushed at the user's word.
- 2026-12-25: QF.16 added from the validation of `00-plans` (todo). Documentation only.
- 2026-12-25: CI on the tip pushed on 2026-12-23, `a3e4ba7b84`: Build 51430635210, ten of eleven jobs green, macos-26
  among them, macos-15 cancelled with no step run, for want of a runner. QF.11a added for what that push fixed; QF.14
  says which commits its runs were on. Documentation only.
- 2026-12-25: QF.16a added (todo). QF.2, QF.3 and QF.11 corrected, and the plan's §1.1 and §1.2 say what `master` has;
  the comment on the buzzer's order, which the line of 2026-12-21 puts on `master`, is plan 2's (P2.6). Documentation
  only.
