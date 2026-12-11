# Review of `02a-qt-floor`

A workflow review (run `wf_f19c33d2-9a9`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 53; confirmed 28, partly 23, needs a run 1, refuted 1, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: fixed-later 2, live 49, n/a 1.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| CODE | 4 | 2 | 2 | 0 | 0 | 0 |
| CI | 7 | 3 | 2 | 1 | 1 | 0 |
| XPLAN | 9 | 3 | 6 | 0 | 0 | 0 |
| USERDOCS | 9 | 5 | 4 | 0 | 0 | 0 |
| PLAN | 9 | 6 | 3 | 0 | 0 | 0 |
| COMPLETE | 8 | 5 | 3 | 0 | 0 | 0 |
| HIST | 7 | 4 | 3 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.
### USERDOCS-6 (confirmed; low; doc; at the tip: fixed-later)

- **Where:** `DEVELOPER_GUIDE.md:423`
- **Quote:** with a workaround for Qt 6.9, which leaves a pending theme-change event unflushed where Qt 6.10 flushes it.
- **Problem:** The flush in ThemeManager::setTheme runs on every Qt version, with no guard. The code says the flush was added to requestColorScheme() in Qt 6.10.0, so the 6.8 floor this commit declares lacks it as well. 'A workaround for Qt 6.9' understates what it is needed for: every supported Qt below 6.10, including 6.8.
- **Evidence:** 02a-qt-floor:App/Core/ThemeManager.cpp:95-108: "Qt 6.10.0 fixed this inside requestColorScheme() itself (commit 2fe9eed3fdd5 ...)", followed by an unconditional `QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);`. CMakeLists.txt:39 is `find_package(Qt6 6.8 REQUIRED ...)`.
- **At the tip:** 1295a5fe6 (build: use Qt 6.12.0) rewrote the line to "with a workaround for Qt before 6.10" (05-semantics:DEVELOPER_GUIDE.md:450).
- **Fix:** Say 'a workaround for Qt before 6.10', as 1295a5fe6 later did, and fold that wording into 74b20a4f9.
- **Verifier:** The quote is exact at 02a-qt-floor:DEVELOPER_GUIDE.md:423, and 74b20a4f9 wrote it (the diff replaces the old 'several version-gated workarounds for Qt 6.8/6.9/6.10' sentence). 02a-qt-floor:App/Core/ThemeManager.cpp:108 runs `QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);` with no guard, and its own comment at lines 104-106 says the fix entered requestColorScheme() in Qt 6.10.0. So once the floor made the old 6.8 block unconditional, the workaround serves 6.8 as well as 6.9. The same understatement is in the code comments 74b20a4f9 left in place: ThemeManager.cpp:95 ('Qt 6.9.3's requestColorScheme() posts...') and :107 ('On Qt 6.9.x the flush is absent'). Whether 2fe9eed3fdd5 was picked back to 6.8.x is unverified here; the claim rests on the code's own comment. 1295a5fe6 fixes both places later: DEVELOPER_GUIDE.md now says 'a workaround for Qt before 6.10' (05-semantics:450), and ThemeManager.cpp:90/102 say 'Before Qt 6.10' / 'Before 6.10'. Its message: 'Comments that named Qt 6.9's behaviour say which Qt they hold for: the theme's colour-scheme flush, before 6.10'.
- **Corrected fix:** Move 1295a5fe6's rewording into 74b20a4f9, the commit that made the block run on 6.8: both the DEVELOPER_GUIDE.md sentence and the two ThemeManager.cpp comments (lines 95 and 107 at 02a-qt-floor).

### XPLAN-5 (confirmed; low; plan; at the tip: fixed-later)

- **Where:** `.claude/LEDGER_03_element_types.md:11`
- **Quote:** **Branch:** `03-element-types`, from `02a-qt-floor` once the Qt floor's plan has landed; not created yet.
- **Problem:** The branch renamed plan 3's base in PLAN_03 ('from `02c-exception-boundaries`') and moved the exception boundaries to 2c behind the new ceiling. Plan 3's ledger still says the branch starts from 02a-qt-floor. That was already stale before this branch, but this renumbering is where it should have been caught, by grepping every ledger's Branch line. Every other ledger's Branch line agrees with its plan.
- **Evidence:** 02a-qt-floor:.claude/PLAN_03_element_types.md (diff line: '**Branch and ledger:** `03-element-types`, from `02c-exception-boundaries` once the exception boundaries' plan has landed'). The LEDGER_03 Branch line is identical at 02-master-fixes and at 02a-qt-floor. At 05-semantics it reads 'from `02c-exception-boundaries` at `11f7685b4`, created 2026-10-30'. `git log -S'from `02c-exception-boundaries`' 02a-qt-floor..05-semantics -- .claude/LEDGER_03_element_types.md` gives bab0c5ad3.
- **At the tip:** bab0c5ad3 'docs: plan 3's branch created'
- **Fix:** In the commit that renumbers the exception boundaries, set LEDGER_03's Branch line to 'from `02c-exception-boundaries` once the exception boundaries' plan has landed'.
- **Verifier:** 02a-qt-floor:.claude/LEDGER_03_element_types.md:11 reads '**Branch:** `03-element-types`, from `02a-qt-floor` once the Qt floor's plan has landed; not created yet.', identical to 02-master-fixes. 02a-qt-floor:PLAN_03:18 says 'from `02c-exception-boundaries`'. At 02-master-fixes, PLAN_03 already said '02b-exception-boundaries', so the line was stale before the branch, as the finding says. Comparing every ledger's Branch line with its plan at 02a-qt-floor shows LEDGER_03 as the only mismatch. At 05-semantics it reads 'from `02c-exception-boundaries` at `11f7685b4`, created 2026-10-30', fixed by bab0c5ad3 'docs: plan 3's branch created' (in 02a-qt-floor..05-semantics).


### XPLAN-1 (partly; medium; plan; at the tip: live)

- **Where:** `.claude/PLAN_02b_qt_ceiling.md:43`
- **Quote:** Both drop into the scene, which accepts their formats in `dragEnterEvent` and `dragMoveEvent` ... | Users lose the picture over the palette and outside the window, where `QDrag` showed it | Both drags end in the scene; the scene's picture shows the drop's result, which `QDrag`'s did not |
- **Problem:** The plan says both drags end in the scene. They do not: the palette's drag (ElementLabel, MimeType::DragDrop) is also accepted by the IC trash buttons and the IC drop zones in the palette. Dragging an IC onto the trash removes it, and dragging between the file-based and embedded drop zones embeds or extracts it. QC.1 takes the picture away from QDrag and only the scene draws one, so these drags show no picture from start to drop. §2.1 (line 67, 'Outside the scene there is no picture (the palette, briefly, and outside the window)') and the §7 risk row (line 122) leave this case out, so the decision was made without it.
- **Evidence:** 02a-qt-floor:App/UI/TrashButton.cpp:22-29: dragEnterEvent accepts MimeType::DragDrop or DragDropLegacy. 02a-qt-floor:App/UI/ICDropZone.cpp:21-27 and 82-95: extractDragPayload reads MimeType::DragDrop, and the zone accepts the opposite-type IC drop. 02a-qt-floor:App/UI/MainWindowUI.cpp:395, 407, 442, 450: pushButtonRemoveIC, dropZoneFileBased, pushButtonRemoveEmbeddedIC and dropZoneEmbedded are TrashButton/ICDropZone. 02a-qt-floor:App/Element/ElementLabel.cpp:150: mimeData sets MimeType::DragDrop. At the tip, 05-semantics:App/Element/ElementLabel.cpp:141-142 ('QDrag is given no picture'; DragPreview::Scope), and `git grep DragPreview 05-semantics -- App` matches only ElementLabel, ClipboardManager, DragPreview and Scene, not TrashButton or ICDropZone.
- **At the tip:** The plan text is unchanged at the tip (lines 43, 67, 130), and the landed code gives the palette's QDrag no picture, so IC drags to the trash or drop zones show nothing.
- **Fix:** Add the trash and drop-zone drags to §1.2 and the §7 risks. Then either keep a QDrag picture for drags that start over the palette (for example, set one and clear it when the scene takes over), or have TrashButton and ICDropZone draw the picture too. Otherwise record the loss as accepted, with the user's ruling and a ledger row.
- **Verifier:** The quotes are exact (02a-qt-floor:.claude/PLAN_02b_qt_ceiling.md:43-44, :67, :122), and the code claims check out. TrashButton.cpp:22-29 accepts MimeType::DragDrop. ICDropZone.cpp:21-36 and 82-95 read DragDrop and accept the opposite-type IC drop. MainWindowUI.cpp:395, 407, 442 and 450 put both trash buttons and both drop zones in the IC palette tab ('ic'). ElementLabel.cpp:156 sets DragDrop. At 05-semantics, ElementLabel.cpp:141-142 gives QDrag no picture, and `git grep DragPreview 05-semantics -- App` matches only ElementLabel, ClipboardManager, DragPreview and Scene. So '§1.2 Both drop into the scene' is false for IC drags, and the §7 mitigation ('Both drags end in the scene') does not hold for drags that end on a trash button or a drop zone. The finding overstates one thing: it says the decision was made without this case. The plan does record the loss: §2.1 says 'Outside the scene there is no picture (the palette, ...)', and §7's risk is 'Users lose the picture over the palette'. Those widgets are in the palette. What is wrong is the stated reach of the drags and the mitigation, not a loss nobody noticed. Note also that the ICDropZone shows its own hint overlay while an IC is dragged over it (ICDropZone.cpp:88-94), so there is some feedback there, though not on the trash buttons. The plan text is unchanged at the tip (`git diff 02a-qt-floor 05-semantics -- PLAN_02b` touches only §5 and §6), and LEDGER_02b's QC.1 row does not mention these drags.
- **Corrected fix:** Correct §1.2 to say the palette's drag also ends on the IC trash buttons (removal) and on the opposite IC drop zone (embed or extract). In §7, change the mitigation to say these drags lose their picture for their whole length; the drop zone's hint overlay partly makes up for it, and the trash buttons show nothing. Then either take the user's ruling to accept that, with a LEDGER_02b row, or add a QC row that gives the palette drags a picture outside the scene (for example, have TrashButton and ICDropZone draw DragPreview::current() while a drag is over them).

### USERDOCS-7 (partly; low; doc; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:136`
- **Quote:** 1. Install [Qt 6.9.3](https://www.qt.io/download) with Multimedia and SVG modules.
- **Problem:** The Windows step names Multimedia and SVG. Every other install path in the repo selects Multimedia and Image Formats: BUILD.md's aqt recipes, CI, the Windows release in deploy.yml, and BUILD.md's Windows component list after f28065cf2. Image Formats is missing here, so a Windows contributor gets a different module set from the one CI tests and the release ships. Status at the tip: the Windows step (`DEVELOPER_GUIDE.md:155`) now names Multimedia, Image Formats and SVG, so the missing Image Formats is fixed. The Qt 6.9 module table on the Qt wiki lists Qt SVG as an add-on, which contradicts the earlier unverified claim that it is in the base install; the Windows installer's own labels are not checked.
- **Evidence:** 02a-qt-floor:BUILD.md:27 and :41 use `-m qtmultimedia qtimageformats`, and deploy.yml:137 uses `modules: qtmultimedia qtimageformats debug_info`. f28065cf2's message: "The three build documents now name what to select ...: the MSVC 2022 64-bit build, Qt Multimedia and Qt Image Formats, the modules the Linux and macOS recipes install."
- **At the tip:** 05-semantics:DEVELOPER_GUIDE.md:154 reads "Install [Qt 6.12.0](...) with Multimedia and SVG modules.", which disagrees with BUILD.md's Windows text at the tip.
- **Fix:** Name the same components as BUILD.md: the MSVC 2022 64-bit build, Qt Multimedia and Qt Image Formats.
- **Verifier:** The quote is exact at 02a-qt-floor:DEVELOPER_GUIDE.md:136, and 74b20a4f9 edited that line (6.2+ to 6.9.3) without changing the module list. At 02a-qt-floor, BUILD.md's Windows section is still the installer screenshot (lines 5-6), so the disagreement the finding cites, with BUILD.md's named Windows components, does not exist yet. It begins with f28065cf2 (on 02b), which named 'the MSVC 2022 64-bit build, Qt Multimedia and Qt Image Formats' in the three BUILD files only (its --stat touches only those three files). 1295a5fe6 then edited this exact DEVELOPER_GUIDE line to 6.12.0 and kept 'Multimedia and SVG'. At 02a-qt-floor the line differs only from the aqt recipes and deploy.yml on Image Formats, which is not a build requirement. The real contradiction is introduced by f28065cf2, so that is where the fix belongs. The claim that Qt SVG is not a separately selectable installer component is unverified (no installer or network here). It still stands at tip: 05-semantics:DEVELOPER_GUIDE.md:154 'Install [Qt 6.12.0](https://www.qt.io/download) with Multimedia and SVG modules.' against 05-semantics:BUILD.md:5-6.
- **Corrected fix:** Fold into f28065cf2 (02b, QC.2c): make DEVELOPER_GUIDE.md's Windows step 1 name what BUILD.md names, 'the MSVC 2022 64-bit build and, under Additional Libraries, Qt Multimedia and Qt Image Formats'.
- **Stack status (2026-12-19):** the commit "docs: BUILD.md names the Windows installer's components instead of a screenshot" (02b) made DEVELOPER_GUIDE.md name the components BUILD.md names, so the contradiction is gone on 05. Still open: the guide does not name the MSVC 2022 64-bit build, and whether Qt SVG is a separate installer component is unverified (no installer or network here).



### CI-4 (refuted; medium; doc; at the tip: n/a)

- **Where:** `BUILD.md:53`
- **Quote:** sudo apt install build-essential qt6-base-dev qt6-multimedia-dev qt6-svg-dev
- **Problem:** The commit presents the distribution-packages fallback as working ("its packages work too") on Debian 13 and Ubuntu 26.04. But the line does not install `qt6-svg-plugins`, which holds Qt's SVG image-format and icon-engine plugins. The app loads its toolbar and dialog icons through `QIcon(":/....svg")`, which needs those plugins. The repository's own i386 job says the package is not pulled in by qt6-svg-dev and that the suite aborts without it. The distro job that is supposed to prove the fallback only runs `wiredpanda --version` offscreen, which loads no SVG icon, so it cannot catch this. The same gap applies to `qt6-image-formats-plugins`, which the i386 job also installs.
- **Evidence:** build.yml:279-281 at 02a-qt-floor: "qt6-svg-plugins provides the SVG image-format plugin (loaded at runtime by QPixmap); it is NOT pulled in by qt6-svg-dev and the suite aborts without it." The i386 job's apt line (build.yml:326-327) installs `qt6-svg-plugins qt6-image-formats-plugins`. Local Ubuntu 26.04 apt metadata (`apt-cache show qt6-svg-dev libqt6svg6`): qt6-svg-dev depends only on libqt6svg6 and libqt6svgwidgets6, and libqt6svg6 has no Recommends. `apt-cache rdepends qt6-svg-plugins` lists only applications (plasma-workspace, texstudio, ...), none of the qt6 -dev packages. App/BeWavedDolphin/BeWavedDolphinUI.cpp:16-74 uses `QIcon(":/...svg")`. fresh-deps.yml:86-90 only smoke-runs `--version`. Debian trixie's packaging was not checked locally.
- **At the tip:** At 05-semantics, BUILD.md:53 is `sudo apt install build-essential zlib1g-dev qt6-base-dev qt6-multimedia-dev qt6-svg-dev`, still without the plugins.
- **Fix:** Add `qt6-svg-plugins` (and `qt6-image-formats-plugins`, for parity with the qtimageformats module) to the fallback apt line in all three BUILD files and in the workflow. Make the distro job's smoke run check that the SVG plugins are present, e.g. `test -e "$(qtpaths6 --query QT_INSTALL_PLUGINS)/iconengines/libqsvgicon.so"` or an icon-loading run.
- **Verifier:** The reviewer checked the wrong package's Recommends. On this host's Ubuntu 26.04 metadata, `apt-cache show libqt6gui6` gives `Recommends: qt6-gtk-platformtheme, qt6-qpa-plugins, qt6-svg-plugins, qt6-wayland`, and the reviewer's own `apt-cache rdepends qt6-svg-plugins` output lists libqt6gui6. qt6-base-dev Depends on `libqt6gui6 (= 6.10.2+dfsg-7)`, and apt installs Recommends by default (`apt-config dump`: `APT::Install-Recommends "1"`). So BUILD.md:53 as written (`sudo apt install ...`, no --no-install-recommends) pulls in qt6-svg-plugins on Ubuntu 26.04, and the distro job's `apt-get install -y` does too. The i386 job needs `qt6-svg-plugins` listed explicitly only because it passes `--no-install-recommends` (build.yml:325), so its comment does not apply to the documented line. qt6-image-formats-plugins is not required: BUILD.md asks only for Multimedia and Svg, and without it ElementEditor.cpp:227 just offers the formats Qt Gui has built in. Debian trixie's libqt6gui6 Recommends was not checked locally. Its packaging comes from the same Debian source, and `docker run --rm debian:trixie sh -c 'apt-get update -qq && apt-cache show libqt6gui6 | grep Recommends'` would confirm it.

## Coverage

What each reviewer read and checked, in its own words.

### CODE

I read all of `git show 74b20a4f9 -- App Tests CMakeLists.txt` (711 lines, saved to /tmp/claude-1000/s/255042384893/scratchpad/floor-review/CODE/diff.txt) and checked each part against the parent (02-master-fixes) and against the local Qt 6.9.3 and 6.12.0 headers and sources under /home/torres/Qt.

  **Common.h.** The kept qCDebug is the >= 6.3 one. `QT_MESSAGE_LOGGER_COMMON` exists in the 6.9.3 and 6.12.0 qloggingcategory.h.

  **ThemeManager.cpp and .h.** Each removed `#if`/`#else` kept the >= 6.5 or >= 6.8 branch, and the code is otherwise unchanged. I read the whole file at 02a-qt-floor.

  **TestThemeManager.** The macOS skips were gated on Qt < 6.8. CI's macOS jobs run 6.8.3 (macos-15) and 6.9.3 (macos-26) per build.yml:54-65, so those skips never fired in CI and removing them changes no CI run. The 6.5 skips' `#else` bodies are unchanged.

  **LanguageManager.** Only a comment changed. It is correct: `MERGE_QT_TRANSLATIONS` is "Since Qt 6.9" in 6.9.3's qttools cmake-macros.qdoc.

  **CMake translations.** `LUPDATE_OPTIONS`, the new `qt_add_lupdate` signature and `qt_collect_translation_source_targets` all date from 6.7 (same qdoc, `\cmakecommandsince 6.7`). Every Qt CI uses already passed the old 6.7 gate (6.8.3, 6.9.3, Debian i386 6.8.2, WASM >= 6.9), so ungating changes nothing on a supported build. The golden is still extracted only on the Linux x64 6.9.3 job (build.yml:149).

  **QVERIFY_THROWS.** There are exactly 37 replaced sites: 39 removed lines, two of them the old `#define`, against 37 added. Replaying the old lines with `s/QVERIFY_THROWS(/QVERIFY_THROWS_EXCEPTION(/` gives the new lines byte for byte. All 37 keep `std::exception` and their statement. Under Qt >= 6.7 the old macro was a direct alias of `QVERIFY_THROWS_EXCEPTION` (TestUtils.h at the parent), so behaviour is identical. I read the macro in the 6.9.3 qtestcase.h:130. No `QVERIFY_THROWS(` or `QVERIFY_EXCEPTION_THROWN` remains in code.

  **The three files that dropped TestUtils.h.**
  - TestDolphinExporter and TestCircuitExporter get `<QTest>` from their own headers.
  - TestCircuitExporter gets `TestUtils::ScenePointer` from Goldens.h (`namespace TestUtils`, line 37).
  - TestDolphinModelBuilder's `std::make_unique` reaches `<memory>` through Workspace.h -> `<QPointer>` -> qsharedpointer.h:15.
  - None of them uses anything else from TestUtils.h.

  **Repo-wide scans at 02a-qt-floor** (App, Tests, MCP, Scripts, CMake, .github):
  - `QT_VERSION` / `Qt6_VERSION` guards: only the legitimate 6.9 MERGE gate and the 6.12 drag-event guard remain.
  - `find_package` minimums are correct.
  - No runtime `qVersion()` checks.
  - Comments naming Qt before 6.8: the findings below cover them.

  **Not checked.** No build or test run (read-only task). These runs would settle the open points:
  - Whether raising `QT_DISABLE_DEPRECATED_BEFORE` compiles: a build at 0x060800 on 6.8.3.
  - Whether `commitWhenWritten` is still needed: run `test_wiredpanda TestFileUtils TestICRegistry TestWorkspaceUnit` on 6.8.3 with the helper reduced to `commit()`. LEDGER_02 P2.34 records this as already passing on 6.8.3.

### CI

Read: `git show 74b20a4f9 -- .github .devcontainer` (the whole CI diff), the full fresh-deps.yml and build.yml at 02a-qt-floor, the i386 job's apt line and comments, the Qt versions in every workflow (codeql, coverage, deploy, sanitizers, translate, wasm all at 6.9.3, aqtinstall pinned ==3.3.0), the AUR PKGBUILD, the dev container's Dockerfile and README, BUILD.md, BUILD_es.md and BUILD_pt_BR.md, the install lines in CONTRIBUTING.md and DEVELOPER_GUIDE.md, CMakePresets.json's binaryDirs, CMakeLists' cmake_minimum_required and find_package, PLAN_02a_qt_floor.md §1.6/§2.5/§4/§7, LEDGER_02a QF.1-QF.7 and its log, and PLAN_rules.md's trigger rule (lines 113-115). I ran the workflow's awk extraction and its translation check locally on the three BUILD files at 02a-qt-floor, plus two mutations of BUILD_es.md. I compared each finding with 05-semantics (`git log 02a-qt-floor..05-semantics` on the workflows, the BUILD files and .devcontainer: 1295a5fe6, f28065cf2, 102a27e60, f780a8620).

  Checked with no defect found:
  - The matrix comment is accurate: ubuntu and windows at 6.8.3, macos-15 at 6.8.3, and i386/debian:trixie.
  - Every action is pinned to the same checkout SHA as build.yml, and every job has `contents: read`.
  - The triggers (schedule, workflow_dispatch, PRs to master on the listed paths) match PLAN_rules.md:113-115 and the plan's §1.6.
  - The awk extraction fails loudly when the item or block is missing, through the `grep -q 'aqt install-qt …'` sanity check.
  - The ldd loop fails loudly when a plugin path is missing.
  - ubuntu:26.04 exists (the host is 26.04.1; cmake 4.2.3, qt6-base 6.10.2).
  - Nothing in .github, .devcontainer, Scripts or Packaging names a Qt older than 6.8.

  Not verified (no network, no runs):
  - Debian trixie's Qt being 6.8.2: taken from the ledger.
  - Debian 12's and Ubuntu 22.04's apt CMake versions.
  - zsh's NOMATCH behaviour: zsh is not installed here.
  - The Debian trixie (as opposed to Ubuntu 26.04) packaging of qt6-svg-plugins.
  - Whether macos-15 runners ship Ninja: the ledger records a green run 40798106406.

### XPLAN

Read in full the diff 02-master-fixes..02a-qt-floor for every file in the unit (/tmp/claude-1000/s/255042384893/scratchpad/floor-review/XPLAN/diff.txt): the new PLAN_02b_qt_ceiling.md and LEDGER_02b_qt_ceiling.md, the 2b->2c renumbering in PLAN_02c and LEDGER_02c, the dependency lines of plans 02, 03-10 and 09a, the order table and branch-naming text of PLAN_rules §1, and P10.D1's Qt Quick comparison (883576040) along with its LEDGER_10 log line.

  Order and renumbering: grepped every plan and ledger at 02a-qt-floor for 02b-exception, plan 2b/2c, "floor's and the exception", "right after the floor", the plan count, and QC.* ID collisions. PLAN_rules' order (2a, 2b, 2c) matches the Depends-on and Lands-before lines of PLAN_02, 02a, 02b, 02c and 03-10.

  Stale Qt references: grepped 6.7, 6.9, QT_VERSION and QVERIFY_THROWS in the later plans. None still assumes 6.7 or plans a 6.7 workaround. The places that still say CI runs 6.8 and 6.9 are reported below.

  Ceiling plan claims, checked against the code at 02a-qt-floor:
  - §1.2's two QDrag users (only ElementLabel and ClipboardManager create a QDrag) and Scene's drag handlers, plus the other drop targets (TrashButton, ICDropZone, MainWindowUI) that §1.2 leaves out.
  - §1.3's list of 6.9.3 places, compared with a repository-wide grep.
  - The 6.8.3/6.8.2 entries in build.yml.
  - Prototype b459df797: it exists, `git branch -a --contains` gives only probe/drag-ghost, and its message matches the plan.
  - Local Mutter version via dpkg-query: now 50.1-0ubuntu2.6.

  P10.D1's figures were traced to gpu-canvas:.claude/DESIGN_frames.md and to PLAN_10 §1.2 and §9. Every finding was checked at 05-semantics, and the later commits to these files were read.

  Not checkable offline (no network): GNOME/Qt bug facts (mutter#4564, !5035, !5087, QTBUG-142809/145754, Gerrit 728105/729290), distribution Mutter versions other than this machine's, Qt 6.12 being the LTS after 6.8, and whether 6.12's QTRY macros still raise -Wconversion (that needs a CI -O3 build of TestSimulation.cpp with QTRY_VERIFY_WITH_TIMEOUT restored). PLAN_02a and LEDGER_02a were left to other units, except to confirm the order statement.

### USERDOCS

Read `git diff 02-master-fixes..02a-qt-floor` for BUILD.md, BUILD_es.md, BUILD_pt_BR.md, README*.md, CONTRIBUTING.md, DEVELOPER_GUIDE.md and .devcontainer. Read these at 02a-qt-floor: all three BUILD files (line by line, and compared across the languages), the build sections of all three READMEs, CONTRIBUTING's setup section, DEVELOPER_GUIDE's tech stack, setup, ThemeManager, testing, CI and troubleshooting passages, and the .devcontainer Dockerfile and README. I also read the 74b20a4f9 message, PLAN_02a §2.3–2.5 and LEDGER_02a, and the parts of build.yml (matrix, i386 job), fresh-deps.yml (in full) and CMakePresets.json (binaryDir) that bear on the docs. I grepped the repo at 02a (excluding .claude/ and .ts) for stale Qt versions, libxcb-xinerama0, qt6-*-dev, install-qt and Qt Creator mentions, and checked the tip (05-semantics) for every finding.

  What I verified locally: the host is Ubuntu 26.04. A read-only `apt-get -s -o Dir::State::status=/dev/null install` showed that every package in the aqt recipe and in the fallback apt line resolves there. The fallback line pulls in qt6-svg-plugins through Recommends but installs neither cmake nor ninja-build. qt6-svg-dev 6.10.2 Depends only on libqt6svg6 and libqt6svgwidgets6.

  What I could not check (no network):
  - the aqt module and arch names for 6.9.3 (the plan says it read them from `aqt list-qt`);
  - whether Qt 6.9.3's Linux binaries run on Debian 12 or Ubuntu 22.04 glibc;
  - the apt CMake versions on Debian 12 and Ubuntu 22.04 (3.25 and 3.22 from memory, unverified);
  - Homebrew's `qt6` alias, and Arch's qt6-multimedia backend split;
  - whether Qt 6's online installer offers "Qt SVG" as a separate component;
  - the content of the Windows screenshot;
  - the external wiki page that README links.

  I found no disagreement in content between the three languages: same commands, versions and steps. The 6.8 floor and 6.9.3 shipped Qt are stated the same way in every user doc and match build.yml and deploy.yml.

### PLAN

Read in full at 02a-qt-floor: .claude/PLAN_02a_qt_floor.md, .claude/LEDGER_02a_qt_floor.md, .claude/RENDERING_BASELINE.md and .claude/PLAN_rules.md. Read all of 74b20a4f9 (message and diff) and the ledger and baseline hunks of every docs commit on the branch (9120c6b7d, 15b58a821 for PLAN_02a, 8e77846c5, 41efc638a, 3a8bfebb3, 40c678a11, ec3c5f2e9, 31f5679c7, 83e3b9899, 4ecce316d, c807dc28a, 5146ad3f7).

  Hash checks, each with cat-file, subject and merge-base --is-ancestor: 74b20a4f9, 473c374d4 and 9f9472faf are ancestors. f73422ab7 is not; it sits only on probe/* branches. adc9c7258 is on no branch at all. 48244a14e is a CI-run citation and sits on a probe branch. c4b545131 is on gpu-canvas. The real fork point of 02a-qt-floor is 0e5188c8b.

  Recounted on master, on 74b20a4f9^ and on 02a-qt-floor:
  - QVERIFY_THROWS: 37 uses in 11 files, matching the plan.
  - Every QT_VERSION / Qt6_VERSION check, with its line numbers, matches §1.1 and §1.2. None is left at the floor except the 6.12 drag guard and the 6.9 merge check.
  - The include drops: three files drop TestUtils.h (TestCircuitExporter takes ScenePointer from Goldens.h). TestFileUtils and the other seven use TestUtils symbols.
  - The build.yml matrix and the i386 trixie job match §1.6. Every other workflow is on 6.9.3. Master's and the floor's fresh-deps.yml jobs match §1.6 and §2.5.
  - The doc mentions of 6.2 on master match §1.4 line for line.
  - The dev container is on 6.9.3.
  - The ledger's test names exist.
  - RENDERING_BASELINE numbers agree with the ledger's rounding, and "within 0.4%" holds (the largest gap is 0.06%).

  QF.D1 to QF.D7 are defined once each and used consistently. The plan and later-plan order matches PLAN_rules §1. Qt facts were read from the local /home/torres/Qt/6.9.3 qtestcase.h; QVERIFY_THROWS_EXCEPTION is unchanged in behaviour on Qt 6.8 and later. I also read PLAN_02/LEDGER_02 (P2.5, P2.6, P2.34, P2.D9, P2.107) and RELEASE_NOTES.md for cross-plan consistency.

  Status at the tip: plan and ledger are unchanged between 02a-qt-floor and 05-semantics. RENDERING_BASELINE changed only in later rows.

  Not checked:
  - CI run IDs, and the image-read distribution versions other than Ubuntu 26.04 (6.10.2 via local apt-cache).
  - Qt support dates.
  - Whether the aqt recipes work. Settling that needs `gh workflow run fresh-deps.yml --ref 02a-qt-floor`.

  I did not review the edits to plans 03 to 10 beyond plan 10's private-headers item.

### COMPLETE

Read in full: 74b20a4f9 (its message and every hunk of the theme, Common.h, TestUtils and developer-guide changes), PLAN_02a_qt_floor.md, LEDGER_02a_qt_floor.md, PLAN_02b_qt_ceiling.md §1-§4, fresh-deps.yml, BUILD.md, and build.yml's matrix and i386 job. I also read the relevant sections of PLAN_02 (§2.5, §2.6, P2.D9, §12) and LEDGER_02 P2.34.

  Grepped the whole tree at 02a-qt-floor for: QT_VERSION / QT_VERSION_CHECK / Qt6_VERSION / QT_VERSION_STR; version strings 6.2 to 6.7 in every file type (.ts translation files and .claude excluded on the first pass; .claude grepped separately for plans 02b, 02c and 03 to 10); "Qt 6.x" in all markdown, in three languages; find_package and cmake_minimum_required; QT_DISABLE_DEPRECATED*; Qt install paths in docs, scripts and presets; CI Qt versions in every workflow; the dev container; the AUR PKGBUILD; Info.plist.in and the macOS deployment target; CPack; the MCP client; Python and shell scripts; QSKIPs tied to Qt versions; and Qt-bug or QTBUG workaround comments.

  What I found clean: no QT_VERSION guard is left below 6.8 (only the 6.12 drag-event guard and the 6.9 MERGE_QT_TRANSLATIONS check, both above the floor and owned by 02b). No document in any language names a minimum below 6.8. No QVERIFY_THROWS or QVERIFY_EXCEPTION_THROWN use remains. The theme and Common.h removals cut exactly the pre-6.8 branches. No packaging file (AUR, deploy, wasm, Info.plist) names a Qt below 6.8.

  Checked and dropped: I suspected the fallback apt line misses qt6-svg-plugins. `apt-get -s install` with the documented line on this Ubuntu 26.04 machine pulls it in through Recommends, so no finding.

  Not checked (needs a run or the network): whether raising QT_DISABLE_DEPRECATED_BEFORE to 0x060800 compiles; the apt CMake versions on Debian 12 and Ubuntu 22.04; and whether the 6.7.3 QSaveFile defect is absent on 6.8 (I took that from LEDGER_02's P2.34, not my own run). Qt 6.9.3's own qsavefile.cpp/qfiledevice.cpp was read locally: there commit() refuses after a failed flush. Status at the tip was checked against 05-semantics for every finding.

### HIST

I read all 14 commits in 02-master-fixes..02a-qt-floor in full. For the code commit 74b20a4f9 that covers every hunk in App/, CMakeLists.txt, Tests/, .github/, .devcontainer/, BUILD.md, DEVELOPER_GUIDE.md, CONTRIBUTING and README*, checked against its message. I counted the 37 QVERIFY_THROWS_EXCEPTION replacements, confirmed no QVERIFY_THROWS or QVERIFY_EXCEPTION_THROWN use is left in the tree, and confirmed that the three test files that dropped TestUtils.h still get <QTest> through their own headers (and ScenePointer through Goldens.h). I grepped the remaining QT_VERSION and Qt6_VERSION checks: only 6.9 and 6.12 are left.

  I also compared 74b20a4f9 with its copy from before the 2026-12-10 rewrite (9bb28a2d8). The diff and the message are identical, so the "No application or test code changed" claim holds for this branch. I compared the old docs tip 8ab04c489 with c807dc28a as well.

  For every docs commit I word-diffed LEDGER_02a, PLAN_02a and RENDERING_BASELINE. I ran a script that pulls every backticked hash out of those files at every commit and checks it with git cat-file and git merge-base --is-ancestor against that commit (results in /tmp/claude-1000/s/255042384893/scratchpad/floor-review/HIST/hashes.txt). I sorted the hits into CI runs, bases and named copies (c4b545131 on gpu-canvas, 48244a14e, f73422ab7, b459df797 on probe/drag-ghost, the Mutter hash a4ad34d5) versus change and measurement hashes. I compared commit and author dates of each cited copy, read plan 1's 2026-12-10 rewrite rule (LEDGER_01:214-222) and PLAN_rules §3/§4, and read 15b58a821's edits to plans 02, 02c, 03 to 10 and the rules, then grepped the whole tree for references left behind by the 2b/2c renumbering. Every finding was checked at 05-semantics.

  Not checked, since it needs network or runs: the CI run IDs, whether aqt's macOS install directory is "macos", and whether Qt 6.8+ QSaveFile::commit() refuses after a write error. For that last point I rely on plan 2's own recorded P2.34 run (6.8.3 and 6.8.2 refuse), not on any Qt source.

  Content checks of BUILD*.md, fresh-deps and the ThemeManager behaviour belong to other units. I only checked them here against the commit message.
