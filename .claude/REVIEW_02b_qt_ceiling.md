# Review of `02b-qt-ceiling`: open findings

Each finding was re-checked against the source, the ledgers and the plans on two tips: `02b-qt-ceiling` (head `b3fdfc4311`,
which carries one unbuilt, untested fixup for LOADER-1 and LOADER-2) and `05-semantics` (head `de807ca2c5`). Line numbers
are for `02b-qt-ceiling` unless marked `05`. The Qt sources cited are Qt 6.9.3 (the only Qt sources installed here); Qt 6.12
sources are not available.

Status is given per tip. "Live" means the defect is present on that tip. "Resolved" means it is not.

## Summary

- 48 findings.
- 6 resolved on both tips: BUILD-2, COMPLETE-4, HIST-3, HIST-6, PLAN-4, PLAN-7.
- 1 partly resolved: TESTS-7 (the README is fixed on both tips; the plan 2 ledger rows are live on `02b-qt-ceiling`).
- 1 not a defect: HIST-7.
- 2 fixed on `02b-qt-ceiling` by `b3fdfc4311` (unbuilt, untested) but live on `05-semantics`: LOADER-1, LOADER-2.
- 38 live on at least one tip.
- Items needing a ruling or a run that this checkout cannot produce are listed at the end.

## Dispositions

Status values: **resolved** (not present on either tip); **live** (present on the tip(s) given, fix planned); **fixed on 02b, unbuilt** (`b3fdfc4311` changes it on `02b-qt-ceiling`, not built or tested, still live on `05-semantics`); **needs-run** (depends on a run this checkout cannot make); **needs-ruling** (the user's decision); **not a defect**.

| ID | Status | Fix / disposition |
|---|---|---|
| COMPLETE-2 | live (both); needs-run | Ledger row for the WebAssembly build; run it without publishing (do not push `wasm`). |
| DRAG-1 | fixed | Scoped flag on `Scene` that skips background and dots only around the drag render; clone test checks an alpha-0 pixel in the padding. |
| HIST-1 | live (both) | `02b`: cite an on-branch commit; state that the measured commit is off-branch until QC.6 re-measures. |
| VIEW-1 | fixed | Invalidate circuit bounds in `MoveCommand`, `RotateCommand`, `FlipCommand` undo/redo; tests for tightening resize, zoom-to-fit. Into the plan 2 commit. |
| VIEW-2 | fixed | Keep the corner across the first bar appearance; tests run the event loop before comparing. Into the plan 2 commit. |
| BUILD-2 | resolved | none |
| BUILD-3 | fixed | State the glibc 2.34 floor in all three BUILD guides; drop the unverified AppImage claim. |
| BUILD-4 | live (both) | Two `blocked` ledger rows (aqtinstall `076e1659807d`; move to 6.12.1); correct QC.D4's "6.12.0". |
| BUILD-5 | fixed | `depends` adds `zlib` in `Packaging/AUR/PKGBUILD`. |
| BUILD-6 | live (both) | Delete "Waiting on CI " from QC.2's note (`02b` ledger line 17). |
| COMPLETE-4 | resolved | none |
| COMPLETE-5 | live (both) | Rewrite QC.2 and QC.2d notes in final state. |
| COMPLETE-6 | live (both) | Put `ac092822dc` in QC.5's Commits cell. |
| DRAG-2 | live (both) | IC palette ghost built from the IC the drop creates, or narrow the claim to non-IC elements; test with >4 ports. |
| DRAG-3 | live (both); needs-run (macOS, Qt 6.12) | 1x1 transparent `QDrag` pixmap; the macOS marker check needs a run. |
| HIST-2 | live (both) | Restack pass: map change-naming citations to on-branch hashes; correct the 2026-12-10 log claim. |
| HIST-4 | fixed | Reword messages of `c82c5540ba` (C4702) and `c423df2755` (range-loop note) at the restack. |
| HIST-5 | live (both) | Fix the two garbled ledger strings (lines 17, 20). |
| HIST-6 | resolved | none |
| LOADER-3 | fixed | As BUILD-5. |
| PLAN-3 | live (both) | As BUILD-4 (the §7 risk row needs its ledger rows). |
| PLAN-4 | resolved | none |
| PLAN-5 | live (both) | As HIST-1. |
| PLAN-6 | live (both) | As COMPLETE-5. |
| TESTS-2 | not a defect | The comment above `loadList()` already says the set and element list are sized and the wires are not; the code matches it. No change. |
| TESTS-5 | live (both) | Log line 44: "the tests log their times". |
| TESTS-6 | fixed | Reword the 991215cd11 message: label wall-clock figures; "past the old code's 2.4" is wrong. |
| TESTS-7 | partly resolved | README resolved on both tips. Plan 2 ledger rows (`:105`, `:190`, `:216`) still say "plan 2b" on `02b`; resolved on `05`. Fix in the plan 2 commits. |
| VIEW-3 | fixed | Fit: grow the scene first, then scroll the target to the centre; centring test. |
| VIEW-5 | fixed | Restate the comment at `SceneInteraction.cpp:215-219`. |
| VIEW-6 | live (both) | Reword QC.4a's pivot text (cursor while over the view, else centre). |
| BUILD-1 | live (both); needs-run | Ledger rows for the WebAssembly and release runs; release dry run via `workflow_dispatch`. |
| COMPLETE-1 | live (both); needs-ruling | User's decision on the macOS floor; `vtool -show-build` on a macOS build to confirm the binary's minimum. |
| LOADER-1 | fixed, built and tested | Build and test `b3fdfc4311`; the test must observe allocation (`RLIMIT_AS`), not only the throw. Severity low. |
| PLAN-1 | live (both); needs-ruling | Choose (a) amend `PLAN_rules.md` §1, or (b) reword ledger lines 12 and 51. |
| PLAN-2 | live (both); needs-run | `fresh-deps.yml` run on `02b` recorded in QC.2a; blocked rows for WebAssembly and release. |
| TESTS-1 | live (both); needs-run | Comment and P2.59 row say what the ratio misses; a deterministic walk check, broken once. |
| COMPLETE-3 | fixed | zlib in the three READMEs' Requirements; developer guide's Dependencies row. |
| DRAG-4 | fixed | Hide only visible items and show exactly those; test with `showWires(false)`. |
| HIST-3 | resolved | none |
| HIST-7 | not a defect | none |
| LOADER-2 | fixed, built and tested | Build and test `b3fdfc4311`; trailing-bytes test broken once. Low severity. |
| PLAN-7 | resolved | none |
| PLAN-8 | live (both) | Add one dated 2026-11-02 log line (five restacks). |
| PLAN-9 | live (both) | As HIST-4. |
| TESTS-3 | fixed | Exposure check with its own message in the test body. |
| TESTS-4 | fixed | Reword the comment at `TestScene.cpp:2159-2162`; offscreen is optional. |
| VIEW-4 | fixed | `GraphicsView::resizeEvent()` override that grows the scene before the base call; tests. Into the plan 2 commit. |

### Order of work

1. Build and test `b3fdfc4311` (LOADER-1, LOADER-2): the release build with `-Werror`, the Serialization tests, and the new trailing-bytes and `RLIMIT_AS` checks, each broken once. Then fold it into `77dbad827b`, the loader commit.
2. Code fixes in their owning commits: DRAG-1 to DRAG-4 (the drag commits, including `72351faf58` and its follow-ups); VIEW-1, VIEW-2, VIEW-3, VIEW-4, TESTS-1 to TESTS-4, VIEW-5 (plan 2's commits on `02-master-fixes`, then restack). Each new check is broken once before it is trusted.
3. Packaging and documentation: BUILD-3, BUILD-5 (and LOADER-3), COMPLETE-3, HIST-4 (the messages), TESTS-6 (the message).
4. Ledger text: BUILD-6, COMPLETE-5, HIST-5, PLAN-6, VIEW-6, COMPLETE-6, TESTS-5, PLAN-8, PLAN-3 and BUILD-4 rows, TESTS-7 rows on the plan 2 branch.
5. Restack `02a-qt-floor` through `05-semantics` onto the changed branches.
6. One final hash re-mapping pass (HIST-1, HIST-2, PLAN-5), after the restack, so that it is not redone.
7. Run-only items (COMPLETE-2, BUILD-1, PLAN-2, DRAG-3, TESTS-1, VIEW-2, VIEW-3, HIST-1/QC.6) and the two rulings (COMPLETE-1, PLAN-1) are recorded as ledger rows that stay open until closed.

Nothing is pushed or committed.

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

### DRAG-1

- **Status:** live on both tips.
- **Where:** `App/Scene/ClipboardManager.cpp:225` (`buildDragImage()`, `:221-226`)
- **Quote:** `scene->render(&painter, QRectF(QPointF(), image.size()), sourceRect);`
- **Problem:** The copy-drag picture is rendered with `QGraphicsScene::render()`, which calls the virtual `drawBackground()` before
  it draws the items. The base `drawBackground()` fills the source rect with the background brush unless the brush is `Qt::NoBrush`
  (Qt 6.9.3 `qgraphicsscene.cpp:1806-1808` and `:4147-4151`). `Scene::drawBackground()` (`Scene.cpp:243-261` on `02b`; `:279` on `05`)
  calls the base and then draws the grid dots. The brush is `theme.m_sceneBgBrush`, which is opaque in both themes
  (`App/Core/ThemeManager.cpp:155` `QColor(255, 255, 230)`, `:198` `QColor(64, 69, 82)`). So the picture is an opaque tile, not
  "the selection alone" as `ClipboardManager.h:70` documents.
  The ghost is drawn at opacity 0.6 and at the highest z (`Scene.cpp:1382-1384`). Every unselected element and wire under the
  selection's padded rect is therefore veiled at 60% for the whole copy-drag. The ghost moves in steps of 8
  (`DragPreview.cpp:25` uses `snapToGrid()`'s default step, `GraphicElement.h:380`), and the dots are 16 apart, so at an odd step the
  tile's dots fall between the scene's dots.
- **Evidence:** `TestSceneDropHandler.cpp:285-322` checks the clone ghost's size and position only, never its pixels.
  `drawBackground()` returns early below a zoom of 0.3 (`Scene.cpp:255-258`), so the tile is absent there.
- **Fix:** Render the picture without the scene background. Add a scoped flag on `Scene` that `drawBackground()` checks before both
  the fill and the dots, and set it only around `buildDragImage()`'s render. Add a check to the clone test that a pixel inside the
  8-px padding has alpha 0. Break the fix once by removing the flag and confirm the test fails.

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

### VIEW-1

- **Status:** live on both tips.
- **Where:** `App/Scene/Commands.cpp:447` (`MoveCommand::undo()`; redo at `:458`), `:385` and `:400` (`RotateCommand`), `:1173` and `:1189` (`FlipCommand`); all end with `setAutosaveRequired()` only.
- **Problem:** A move never marks the cached circuit bounds dirty. `Scene::setPropertyUpdateRequired()` is the only setter of
  `m_circuitBoundingRectDirty` (`Scene.cpp:351` on `02b`; `:369` on `05`). `cachedCircuitBoundingRect()` (`Scene.cpp:706-720`) returns
  the stored value unless it is dirty or a drag is in progress. The nudge (`Scene.cpp:1484-1494`) does `setPos`, a `MoveCommand`, then
  `resizeScene()`, all on the stale cache. The tightening `resizeScene()` and `zoomToFit()` (`GraphicsView.cpp:254`) read the cache, and
  `WorkSpace::save()` calls `resizeScene()` (`Workspace.cpp:383` and `:428`).
  Concrete case: load a file, drag one element far away with auto-scroll, scroll back, then zoom in elsewhere. The tightening
  `resizeScene()` unites the pre-move bounds with the visible area, so the moved element can fall outside the scene rect and cannot be
  scrolled to. `zoomToFit()` with nothing selected fits the pre-move circuit. Undoing a move after a tightening leaves the element
  outside the cached bounds only if the cache was recomputed after the move, which is the case above.
  The gap is pre-existing: `37a81f396` on `master` has the cache and the same undo path.
- **Evidence:** `GraphicElement::itemChange()` updates only wires. `05`: the MoveCommand undo at `Commands.cpp:596`.
- **Fix:** Add a `Scene` method that sets `m_circuitBoundingRectDirty`, and call it in `MoveCommand`, `RotateCommand` and `FlipCommand`
  undo and redo. The drag release and the nudge go through `MoveCommand`'s redo, so they are covered. Add tests that a tightening
  `resizeScene()` after a move, a rotate and a flip, and `zoomToFit()` with nothing selected, all include the moved element. Run to
  confirm: in `TestScene`, add two elements, call `resizeScene()`, `setPos` one to `(5000, 0)` and push a `MoveCommand`, `clearSelection()`,
  `centerOn(0, 0)`, `zoomIn()`, then `QVERIFY(scene->sceneRect().contains(moved->sceneBoundingRect()))`. Break the invalidation once and confirm the test fails.

### VIEW-2

- **Status:** live on both tips.
- **Where:** `App/Scene/Scene.cpp:837-846` (`setSceneRectKeepingView()`); `:904` on `05`.
- **Quote:** `const QPointF corner = view->mapToScene(QPoint(0, 0));` / `scene->setSceneRect(rect);` / `const QPointF drift = view->viewportTransform().map(corner);`
- **Problem:** The corner is kept only until the next layout. A new tab's scene rect (640x480, `Workspace.cpp:58`) is smaller than the
  viewport, so the scroll bars are hidden. The first growth gives the bars a range; Qt shows them through a queued connection
  (`qabstractscrollarea.cpp:261, 269`, which runs `layoutChildren()` at `:1381-1384`), and the viewport then shrinks by the bar's extent.
  `QGraphicsView::resizeEvent()` re-anchors with `centerView(resizeAnchor)` (`qgraphicsview.cpp:3588-3605`). The view's anchor is
  `AnchorUnderMouse` (`GraphicsView.cpp:41`), so:
  - when the view is not under the mouse, `centerView()` keeps `lastCenterPoint`, which `scrollContentsBy()` sets from the old, larger viewport (`qgraphicsview.cpp:3648`). The corner moves by half a scroll-bar extent (`PM_ScrollBarExtent` is 14 in Fusion, `qfusionstyle.cpp:2766-2767`, so about 7 px);
  - when it is under the mouse, `centerView()` keeps `lastMouseMoveScenePoint`, which is set only by mouse events (`qgraphicsview.cpp:656, 2949, 3157, 3207`), not by drag events. The view can then shift by up to the 100-unit margin.
  The tests compare the corner right after `sendDragEvent()`, which calls `QCoreApplication::sendEvent()`, so the queued layout never runs before the comparison: `TestSceneDropHandler.cpp:360` and `:383`, and `testDraggingElementInACentredSceneKeepsTheViewStill` (`TestScene.cpp:3220`).
- **Evidence:** No `ScrollBarPolicy` is set in `App/` outside Dolphin. `05`: the same tests (`TestSceneDropHandler.cpp:413-415`).
- **Fix:** Keep the bars from appearing after the first layout: grow the scene rect beyond the viewport from the first show, as VIEW-4's fix does, so the bars come on during the initial show. Alternatively, restore the corner after Qt's resize anchoring when the resize comes from a bar toggle. Make the three tests run the event loop (`QTest::qWait(0)`) before comparing the corner, and break the fix once to confirm they fail.
- **Run to confirm the size:** add `QCoreApplication::processEvents()` before the final `QCOMPARE` in `testPaletteDropGrowsTheSceneOverTheElement`. The expected shift is about half the Fusion bar's extent.

### BUILD-2

- **Status:** resolved on both tips. `DEVELOPER_GUIDE.md:136` on `02b` (`:154` on `05`) now names Qt 6.12.1 and the components as `BUILD.md` does.

### BUILD-3

- **Status:** live on both tips.
- **Where:** `BUILD.md:15-16`, `BUILD_es.md:14-16`, `BUILD_pt_BR.md:14-16`
- **Quote:** `installed with [aqtinstall](https://github.com/miurahr/aqtinstall), which gives the same Qt whatever your OS release.`
- **Problem:** The recipe installs Qt 6.12.1, whose Linux libraries need glibc 2.34. Measured with
  `objdump -T <lib> | grep -o 'GLIBC_[0-9.]*' | sort -V -u | tail -1`:
  - Qt 6.9.3: `libQt6Core.so.6` GLIBC_2.28, `libQt6Gui.so.6` GLIBC_2.27, `libexec/moc` GLIBC_2.28.
  - Qt 6.12.1: `libQt6Core.so.6`, `libQt6Gui.so.6` and `libexec/moc` all GLIBC_2.34.
  The recipe therefore fails on glibc older than 2.34, such as Debian 11 and Ubuntu 20.04 (2.31) and RHEL 8 (2.28). All three guides still say the recipe gives the same Qt on any OS release.
- **Fix:** In all three languages, state that the recipe's Qt needs glibc 2.34 or later, and say what systems older than that should do. Do not claim that the AppImage avoids the problem unless it is checked.

### BUILD-4

- **Status:** live on both tips.
- **Where:** `.claude/PLAN_02b_qt_ceiling.md:119-120` (QC.D4) and `:140` (§7 risk row); `.claude/LEDGER_02b_qt_ceiling.md:12` ("Open decisions: none.")
- **Quote:** "When a release carries the fix, CI goes back to a release." / "6.12.1 is taken when it ships"
- **Problem:** Two follow-ups the plan commits to have no ledger row. `PLAN_rules.md` requires one ("Nothing in prose only"). Until they close, CI's 11 `install-qt-action` steps pin the unreleased aqtinstall commit `076e1659807d` for Qt 6.12 on Windows x64 (`wasm.yml:48` shows the comment), and the plan's QC.D4 text says the recipes install 6.12.0, where `BUILD.md:28` installs 6.12.1.
- **Fix:** Add two `blocked` ledger rows: one for CI returning from `076e1659807d` to the first aqtinstall release that installs Qt 6.12 on Windows x64, and one for moving CI, the releases, the documents and the dev container to Qt 6.12.1 once it ships. Correct QC.D4's version.

### BUILD-5

- **Status:** live on both tips (`Packaging/AUR/PKGBUILD` is unchanged).
- **Where:** `Packaging/AUR/PKGBUILD:9`
- **Quote:** `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')`
- **Problem:** On Linux the binary links zlib directly: `CMakeLists.txt:300-304` sets `WIREDPANDA_ZLIB` to `ZLIB::ZLIB` after `find_package(ZLIB REQUIRED)`, and `:449` links it into `wiredpanda_lib`. `aur-publish.yml` publishes this PKGBUILD on each release. `depends` does not list `zlib`, and every other build-dependency list does. The build works on Arch because zlib comes in through `qt6-base`, but the direct dependency is unlisted.
- **Fix:** `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg' 'zlib')`.

### BUILD-6

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17` (QC.2 row, status `done`)
- **Quote:** `... passed on the next two: QC.2d. Waiting on CI CI green at \`10ea721bb\`, after QC.2d and QC.2e: ...`
- **Problem:** A leftover `doing` phrase ("Waiting on CI") sits in front of the result in a row marked `done`.
- **Fix:** Delete "Waiting on CI " so the note reads "CI green at `10ea721bb`, after QC.2d and QC.2e: ...". Covered with COMPLETE-5 and HIST-5, which concern the same two ledger rows.

### COMPLETE-4

- **Status:** resolved on both tips (see BUILD-2).

### COMPLETE-5

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17` and `:20` (QC.2 and QC.2d, both `done`)
- **Problem:** Both rows carry in-progress text in their final notes. Row QC.2 has the "Waiting on CI" phrase (BUILD-6). Row QC.2d still says "Being probed on `probe/qc2d-yardstick` (`c4fa6100b`)", and the sentence after it runs on into "the paste 1.54 and 11.5 Probed four times on CI" with no sentence break (HIST-5).
- **Fix:** Rewrite both notes in their final state: QC.2 without "Waiting on CI"; QC.2d as "Probed on `probe/qc2d-yardstick`", with a full stop before "Probed four times on CI".

### COMPLETE-6

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26` (QC.5)
- **Problem:** QC.5 is `done` but its Commits cell is empty. The ledger's rule is that the Commits column lists every commit of the item. The commit that adds the QC.5 row on this branch is `ac092822dc` ("docs: record the Qt ceiling's rendering baseline"), which is an ancestor of `02b`.
- **Fix:** Put `ac092822dc` in QC.5's Commits cell. The cited measurement hash is HIST-1.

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

### HIST-2

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:56-61` (the 2026-12-10 log line and the restack lines that follow it)
- **Quote:** "2026-12-10: Every branch rewritten ... every hash cited re-mapped to its rewritten copy where one exists, and a citation with no copy kept as it was."
- **Problem:** The log's claim is not true on the branch. Of the 97 hash citations in the commits of `02a..02b` (table at `/tmp/claude-1000/s/398213735754/scratchpad/adv/cited-hashes-02b.tsv`, pure-digit CI run IDs excluded), 79 name commits that are not ancestors of the commit that cites them, and 17 name objects the repository does not contain. `076e1659807d` is external (aqtinstall). `b060c198a` is an empty commit (its diff changes no files), while its subject says the hashes were re-mapped; it is cited by `RENDERING_BASELINE.md`. Validation citations (CI run IDs, probe commits, and named earlier copies that are explained as such) are legitimate off-branch references. Citations of changed commits are not.
- **Fix:** After the restack, map each change-naming citation to its on-branch replacement and keep the validation citations. Correct the log line so it describes what the map did. The map is produced in one pass over the stack, not per commit.

### HIST-4

- **Status:** live on both tips (the commit messages are unchanged).
- **Where:** `CMakeLists.txt:87` (`add_compile_options(/W4 /WX /external:W0 /wd4702 /permissive-)`, `02b`); `CLAUDE.md:119` (the GCC 13.3 `-Wrange-loop-construct` note)
- **Problem:** Two rules that the branch adds are not stated in the messages of the commits that add them. `c82c5540ba` ("build: use Qt 6.12.1") disables MSVC warning C4702 project-wide, and its message does not mention C4702, `/wd4702` or MSVC. The `CLAUDE.md` note on GCC 13.3's `-Wrange-loop-construct` was added by `c423df2755` ("fix(view): a zoom keeps the point it pivots on still"), whose message does not mention it either.
- **Fix:** Reword `c82c5540ba`'s message to say that C4702 is disabled project-wide, because Qt 6.12's overflow helpers in `qnumeric.h` raise it from the code generator, which `/external:W0` does not reach, and that `CLAUDE.md` notes it. Reword `c423df2755`'s message to say the test's loop binds its pairs by reference for GCC 13.3, which `CLAUDE.md` records. Do this in the restack.

### HIST-5

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17` and `:20`
- **Problem:** The text is garbled: "Waiting on CI CI green" (line 17) and "the paste 1.54 and 11.5 Probed four times on CI" with no break before "Probed" (line 20). Both rows are `done`.
- **Fix:** Line 17: "... and passed on the next two: QC.2d. CI green at `10ea721bb`, after QC.2d and QC.2e: ...". Line 20: "... the paste 1.54 and 11.5. Probed four times on CI ...".

### HIST-6

- **Status:** resolved on both tips. `PLAN_02b_qt_ceiling.md:103` (QC.3) cites §6, where the open question on issue #367 is.

### LOADER-3

- **Status:** live on both tips. Same defect as BUILD-5, stated for the loader: the binary needs `libz.so.1` directly, and `Packaging/AUR/PKGBUILD` lists no zlib.
- **Fix:** As BUILD-5.

### PLAN-3

- **Status:** live on both tips.
- **Where:** `.claude/PLAN_02b_qt_ceiling.md:140` (§7 risk row: "Qt 6.12.0, a `.0` release, carries regressions | ... 6.12.1 is taken when it ships")
- **Problem:** The plan's commitment to move to 6.12.1 when it ships, and the QC.D4 commitment to return CI to an aqtinstall release, have no ledger row (BUILD-4). Nothing tracks either.
- **Fix:** The two rows in BUILD-4.

### PLAN-4

- **Status:** resolved on both tips. `PLAN_rules.md:133` reads "covers Qt 6.8 and 6.12".

### PLAN-5

- **Status:** live on `02b-qt-ceiling`; on `05-semantics` the same as HIST-1.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26` and `:54`
- **Fix:** As HIST-1.

### PLAN-6

- **Status:** live on both tips. Same ledger rows as COMPLETE-5 (`:17` and `:20`).
- **Fix:** As COMPLETE-5.

### TESTS-2

- **Status:** live on both tips.
- **Where:** `App/Scene/Commands.cpp:91` (`QList<QGraphicsItem *> connections;`, not reserved); `:126` (`elements.append(connections);`); `listed` receives wires at `:98` and `:107`.
- **Problem:** The comment above `loadList()` (`:66-71`) says the set and the element list are sized for the items up front, and that the wires are not. The code does not follow through: `connections` is never reserved, and `elements` is not reserved for the wires appended at `:126`. When `items` holds only element bodies, as a delete of the selection does, `listed` and `elements` also outgrow their reserves. The timing test passes `scene->items()`, which includes the ports, so it does not exercise this input.
- **Fix:** Reserve `connections` (for example to `items.size()`), reserve `elements` for elements plus connections before the append, and reserve `listed` for elements plus their wires. Run `loadList()` over element bodies only in the test. Break the reserve once and confirm the test's allocation or timing check fails. Or reword the comment so it says only the set and the element list are sized.

### TESTS-5

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:44` (the 2026-10-29 log line)
- **Quote:** "QC.2d doing (`eb128ee8d`): Linux alike on 6.12.0 and 6.9.3; the test logs its times, macOS's spread next."
- **Problem:** The log line says "the test" (singular). Both growth tests now log their times (`TestCommands.cpp:2090` and `TestScene.cpp:2229`). The QC.2d row also cites P2.60's macOS failure ("5.1 against its 4.0") before the log that records the logging. The commit that first carried that citation (`eb128ee8d`) is off the branch.
- **Fix:** Change the log line to "the tests log their times". Keep the order of the record right at the next restack: the log entry that adds the logging comes before the row that cites the failure it found.

### TESTS-6

- **Status:** live on both tips. The message is on-branch in `991215cd11`.
- **Where:** the message of `991215cd11` ("fix(commands): a command over n items deduplicates them in linear time")
- **Quote:** "that ratio grows 7 to 15 times on the old code and 0.5 to 0.75 on the new, against a bound of 4. At 8,000 elements CI's runners measured the new code at up to 2.1, past the old code's 2.4 measured here."
- **Problem:** The message gives two ranges for one quantity and does not say which clock the first pair uses. Its CPU-time paragraph then gives "0.8 to 1.05 on the new code, 11 to 25 on the old", which the test's comment states. The 7-to-15 pair precedes that paragraph and reads as wall-clock. "past the old code's 2.4": 2.1 is below 2.4. The P2.59 test's commit (`4e599f3923`) has the same pattern ("8 to 11 times here", then "12 to 15 on").
- **Fix:** Label the wall-clock figures as wall-clock or drop them, keep the CPU-time ranges the comments give, and change "past the old code's 2.4" to "near the old code's 2.2 to 2.5 measured here".

### TESTS-7

- **Status:** partly resolved. The README is fixed on both tips (`Tests/Fuzz/README.md:292`, "plan 2c's EB.4"). The plan 2 ledger rows are live on `02b-qt-ceiling` and resolved on `05-semantics`.
- **Where:** `.claude/LEDGER_02_master_fixes.md:105` (P2.78), `:190` (AU.8), `:216` (AU.34). `EB.4` is defined in `.claude/LEDGER_02c_exception_boundaries.md:20`.
- **Problem:** The three rows still say "plan 2b's" where plan 2c is meant. Plan 2b is the Qt ceiling (`PLAN_rules.md`), and the exception-boundary rows belong to plan 2c.
- **Fix:** Change each to "plan 2c" in the commit that wrote the row, on the plan 2 branch, and restack.

### VIEW-3

- **Status:** live on both tips.
- **Where:** `App/Scene/GraphicsView.cpp:274-281` (`zoomToFit()`'s fit: `resetTransform()`, `scale()`, `m_zoomLevel = level`, `centerOn(target.center())`, then `emit zoomChanged()`)
- **Problem:** Zoom to fit scales and calls `centerOn()` against the current scene rect, and only then emits `zoomChanged`, which runs `resizeScene()` (`Workspace.cpp:72` on `02b`, `:114` on `05`). In Qt 6.9.3, `recalculateContentSize()` centres a rect that fits within the viewport (`qgraphicsview.cpp:418-438`), and `centerOn()` skips an axis that has an indent (`:1897-1898`). `resizeScene()` then keeps that corner, so the fitted target lands off-centre. Static arithmetic (not run) for an 800x600 viewport with the target at (2000, 0) gives about 73 px of offset. The golden's fit row cannot catch this, because the zoom-out sweep before it leaves a very large rect. The zoom commit's message lists every zoom except fit.
- **Fix:** Grow the scene over the area the fitted view will show (`growSceneOver()` with the target's centre and the viewport size divided by the scale and by two). Set the level's transform, then scroll so the target's centre lands at the viewport's centre, with the same drift correction and right-to-left sign as `zoomToLevel()`. Add a test that the fitted target is centred, both when the rect is shorter than the viewport and when the target sits at its edge. Break the fix once to confirm.

### VIEW-5

- **Status:** live on both tips.
- **Where:** `App/Scene/SceneInteraction.cpp:215-219`
- **Quote:** "Tightening here instead — after the flag is cleared below — would shrink the scene rect at the exact instant of mouse-up and jump the viewport to a different scroll position."
- **Problem:** The stated reason no longer holds. Both branches of `resizeScene()` end in `setSceneRectKeepingView()` (`Scene.cpp:837-846`), which restores the corner's scene point, so tightening at mouse-up does not jump the view. The real reason to keep the expand-only branch during a drag is different: while `isDraggingElement()` is true, `cachedCircuitBoundingRect()` returns fresh bounds, while the tightening branch reads the cache that VIEW-1 leaves stale.
- **Fix:** Restate the comment with the reason that still holds. Once VIEW-1 is fixed, either branch works at mouse-up, and the comment should say so.

### VIEW-6

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:25` (QC.4a)
- **Quote:** "the buttons and keys pivot on the viewport's centre, not Qt's stale last centre"
- **Problem:** The code pivots buttons and keys on the cursor while it is over the view, and on the viewport's centre otherwise. `GraphicsView::zoomPivot()` (`GraphicsView.cpp:207-214`) returns the cursor's viewport position when `underMouse()`, and the centre otherwise; `zoomIn()`, `zoomOut()` and `resetZoom()` (`:189-205`) use it. The row says only "the viewport's centre".
- **Fix:** "the buttons and keys pivot on the cursor while it is over the view, else on the viewport's centre, not on Qt's stale last centre".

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

### LOADER-1

- **Status:** fixed on `02b-qt-ceiling` by `b3fdfc4311` (unbuilt, untested). Live on `05-semantics`. Severity low.
- **Where:** `App/IO/Serialization.cpp:364` (the ratio guard in `readPayload()`), `:377` (`inflatePayload()`'s early return), `:384` (the allocation) on `05`.
- **Quote:** `if (compressed.isEmpty() && (expectedSize == 0)) {`
- **Problem:** A payload that is only its 4-byte header with a nonzero size gets past the decompression-bomb guard. The ratio clause is skipped when `compressedBytes == 0`, and the early return covers only `expectedSize == 0`. A header of up to `1u << 30` (exactly `1u << 30` passes the `>` cap) then makes the loader allocate a 1 GiB `QByteArray` before `inflate` fails with `Z_BUF_ERROR` and the load throws. Qt 6.9.3's `qUncompress()` refuses this input before allocating (`corelib/text/qbytearray.cpp:797-802`: for `nbytes == HeaderSize`, a nonzero size returns `invalidCompressedData()`).
  The ratio guard already lets a file of about 1 MiB request the same 1 GiB allocation (`kMaxExpansionRatio` is 1032, `Serialization.cpp:361`), so the empty case extends an existing exposure rather than opening a new one. On 32-bit builds it can surface as `std::bad_alloc`. The existing test `testImplausibleCompressedSizeRejected` (`TestSerialization.cpp:497`) uses header `0xFFFFFFFF`, which the 1 GiB cap catches, so the 4-byte case is untested.
- **Fix:** Mirror `qUncompress()` in `inflatePayload()`, before the buffer is built: `if (compressed.isEmpty()) { if (expectedSize == 0) { return {}; } throw PANDACEPTION_WITH_CONTEXT(...); }`. Keep the ratio clause in `readPayload()`.
- **Test:** A plain "expects Pandaception" row passes without the fix, because `inflate` already throws on an empty body. The test must observe the allocation: under a lowered `RLIMIT_AS`, a header of `1u << 30` with no body must throw the load's error and must not throw `std::bad_alloc`. Break the check once and confirm the test then fails with `bad_alloc`.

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

### COMPLETE-3

- **Status:** live on both tips.
- **Where:** `README.md:26`, `README_es.md:26`, `README_pt_BR.md:26` (Requirements); `DEVELOPER_GUIDE.md:84` on `02b` (`:102` on `05`), the tech-stack Dependencies row
- **Problem:** On Linux and macOS, `CMakeLists.txt:300-304` calls `find_package(ZLIB REQUIRED)`. The three READMEs' Requirements list names Qt, CMake, a C++20 compiler and Ninja, and no zlib. On a Debian or Ubuntu system without `zlib1g-dev`, following the README fails at configure with "Could NOT find ZLIB". The developer guide's install step names `zlib1g-dev` (`DEVELOPER_GUIDE.md:127`), but its Dependencies row does not.
- **Fix:** Add zlib to the Requirements list in all three READMEs: the system's on Linux and macOS (`zlib1g-dev` on Debian and Ubuntu), built from source on Windows and WebAssembly. Add it to the developer guide's Dependencies row.

### DRAG-4

- **Status:** live on both tips.
- **Where:** `App/Scene/ClipboardManager.cpp:243-246` (hide, `item->hide()` at `:244`) and `:264-267` (show, `item->show()` at `:265`) on `02b`; the same loops on `05`.
- **Problem:** `selectionDragPicture()` hides every unselected element and connection, then calls `show()` on all of them, without recording which were already hidden. `VisibilityManager` hides wires and Nodes through `setVisible(false)` when "show wires" is off, and gates when "show gates" is off (`VisibilityManager.cpp:31, 44, 54, 59`). After a Ctrl+drag, or a direct call to the public `selectionDragPicture()`, the hidden wires, Nodes and gates are shown while the toggles still say hidden. They stay visible until the next structural or property edit, which reapplies visibility on the next paint (`Scene.cpp:338-346` sets `m_visibilityDirty`; the reapply is in `drawBackground()`, `Scene.cpp:252`). A completed clone drop re-hides them through `AddItemsCommand::redo()` (`Commands.cpp:336-344`, which call `setCircuitUpdateRequired()`). The defect therefore holds for a cancelled or refused copy-drag, and for a direct call. The items are also visible during the whole drag, because `show()` runs before `exec()`.
- **Fix:** Hide only the items that are visible, keep that list, and show exactly those afterwards. Test: with `showWires(false)`, call `selectionDragPicture()` with no edit afterwards, then check that an unselected wire and Node are still hidden. Break the fix once and confirm the test fails.

### HIST-3

- **Status:** resolved on both tips. `BUILD.md`, `BUILD_es.md` and `BUILD_pt_BR.md` no longer contain the installer screenshot.

### HIST-7

- **Status:** not a defect. No change.
- **Where:** `App/Scene/DragPreview.h:15` ("(issue #367)") and `App/IO/Serialization.cpp:387` on `02b` ("QTBUG-150081", with the version range)
- **Assessment:** The rule is "Comments state live constraints, with no history" (`PLAN_rules.md:98`). The version range in the Serialization comment is a live constraint, since the floor is 6.8. The issue and QTBUG references follow the convention already used in `App/`: `Application.cpp:105`, `Application.h:118`, `Main.cpp:48` (QTBUG-145847), `ICRegistry.cpp:98-100`, `MainWindow.cpp:420`, and `Serialization.cpp:522` and `ToneGenerator.h:70` (issue #453).

### LOADER-2

- **Status:** fixed on `02b-qt-ceiling` by `b3fdfc4311` (unbuilt, untested). Live on `05-semantics`. Low severity: a hardening, not a regression.
- **Where:** `App/IO/Serialization.cpp:396` on `05`; the same check on `02b` after the fixup
- **Quote:** `if ((result != Z_STREAM_END) || (zs.avail_out != 0)) {`
- **Problem:** After `Z_STREAM_END`, `zs.avail_in` is not checked. Bytes appended after a whole zlib stream are ignored, so a `.panda` payload with trailing bytes loads silently. Bytes inside the stream already fail (inflate or the adler32 check). Qt 6.9.3's `qUncompress()` behaves the same way: its loop returns on `Z_STREAM_END` without checking the remaining input (`corelib/text/qbytearray.cpp:668-674`). Every writer ends the device with the payload, so the check is safe to add.
- **Fix:** `if ((result != Z_STREAM_END) || (zs.avail_out != 0) || (zs.avail_in != 0)) {`. Add a row to `testCompressedPayloadMustFillItsDeclaredSize` that appends one byte to `qCompress()`'s output, and break the check once by removing the `avail_in` clause. Say "or followed by trailing bytes" in the header doc of `Serialization.h` (`:158-159`).

### PLAN-7

- **Status:** resolved on both tips. `PLAN_02b_qt_ceiling.md:103` (QC.3) cites §6.

### PLAN-8

- **Status:** live on both tips.
- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:50-61` (the log)
- **Problem:** The log has no 2026-11 entry (`grep -c 2026-11` gives 0), although five record commits dated 2026-11-02 each rebased the stack and re-mapped hashes in the ledger: `48a8ee4848` (onto P1.41), `d3ff054452` (onto P1.42), `75205714d0` (onto the Qt floor's new hashes), and `6cdcaf59fb` and `afc6ae1230` (ledger re-maps). The log has the 2026-10-30 rebase but none of these. The rule at `PLAN_rules.md` on `05` (`ae9d94050`) requires a record commit to be named in the log.
- **Fix:** Add one dated 2026-11-02 log line naming the restacks and saying the hashes were re-mapped. Name each record commit in the log in the same pass if the rule applies to this ledger.

### PLAN-9

- **Status:** live on both tips.
- **Fix:** Same as HIST-4 (the commit messages of `c82c5540ba` and `c423df2755`).

### TESTS-3

- **Status:** live on both tips.
- **Where:** `Tests/Unit/Scene/TestScene.cpp:2190-2191` (`if (!QTest::qWaitForWindowExposed(&workspace)) { return Times{}; }` in the `bestTimes` lambda) and `:2222` on `02b` (`:2224` and `:2255` on `05`)
- **Problem:** If the workspace is never exposed, the lambda returns zero times, and the test then fails with "the paste or its undo lost or kept items". That message points at the paste and undo, not at the window. A `QVERIFY2` inside the lambda does not compile: `QVERIFY2` expands to a bare `return`, and the lambda's return type is `Times`.
- **Fix:** Check exposure with its own message in the test body, for example `QVERIFY2(QTest::qWaitForWindowExposed(&workspace), "the workspace was never exposed")`, or have the lambda return a failure reason with the times and check it in the test body.

### TESTS-4

- **Status:** live on both tips.
- **Where:** `Tests/Unit/Scene/TestScene.cpp:2159-2162` on `02b` (`:2194` on `05`)
- **Quote:** "The window runs its event loop between steps, as it would between a user's actions: a window that reads no message for five seconds is hung to Windows, whose ghost of it then takes the desktop's foreground and refuses every other process a move of the cursor."
- **Problem:** The comment implies that running the event loop between steps keeps the window from being ghosted. A single 16,000-element paste step can take 0.5 to 2 s on CI and longer on a loaded runner (QC.2e's row), so the window can go five seconds without reading a message. The branch addressed the cursor and foreground hazard by moving `TestGraphicsView` offscreen (`CMakeLists.txt:1137`), not this test's window; `TestScene` still runs natively.
- **Fix:** Reword the comment: the event loop runs between steps, but one large paste can still go five seconds without a message on a loaded runner, so no test depends on the desktop's cursor or foreground. Running `TestScene` offscreen under CTest is optional.

### VIEW-4

- **Status:** live on both tips.
- **Where:** `App/Scene/Workspace.cpp:128-145` (`WorkSpace::resizeEvent()`) and `:147-159` (`showEvent()`) on `02b`; `:170-188` and `:189-200` on `05`. Neither handler calls `resizeScene()`. `GraphicsView` has no `resizeEvent` override.
- **Problem:** Nothing resizes the scene when the view grows. The scene rect is the visible area plus a 100-unit margin, set at the last `resizeScene()`. When the viewport grows past the rect, Qt centres the rect and sets the scroll ranges to zero (`qgraphicsview.cpp:410` and `:440`), so the view jumps and panning does nothing: `GraphicsView`'s pan only calls `setValue()` on the bars, which clamp (`GraphicsView.cpp:96-97`). This lasts until the next zoom or edit. A new tab starts the same way: its rect is `m_view.rect()` taken before layout (`Workspace.cpp:58`), so an empty canvas cannot be panned.
- **Fix:** Add a `GraphicsView::resizeEvent()` override that grows the scene before calling `QGraphicsView::resizeEvent()`: call `Scene::resizeScene()` or `growSceneOver()` with the new viewport size while the scroll offsets still describe the old view. Calling it after the base class is wrong, because by then Qt has already centred the rect and the anchor restores the jump. Add tests that after the view grows past the rect, the view's centre (the resize anchor) is unchanged and `horizontalScrollBar()->maximum() > minimum()`. Break the override once to confirm the tests fail.

## Resolved

- **BUILD-2** and **COMPLETE-4**: `DEVELOPER_GUIDE.md` names Qt 6.12.1 and the components as `BUILD.md` does (`:136` on `02b`, `:154` on `05`).
- **HIST-3**: no installer screenshot in the three build documents.
- **HIST-6** and **PLAN-7**: `PLAN_02b_qt_ceiling.md:103` cites §6.
- **PLAN-4**: `PLAN_rules.md:133` reads "covers Qt 6.8 and 6.12".
- **TESTS-7** (README): `Tests/Fuzz/README.md:292` reads "plan 2c's EB.4".

## Needs a run or a ruling

These cannot be closed in this checkout. Each needs a ledger row, left open until its run or decision.

- **COMPLETE-2, BUILD-1, PLAN-2:** the WebAssembly, release and fresh-distro workflows have not run on this configuration.
- **DRAG-3:** the macOS marker. The mechanism is confirmed on Qt 6.9.3's source only; it needs a macOS run on Qt 6.12.
- **TESTS-1:** the current growth of a cheap per-item walk, on a relwithdebinfo build.
- **VIEW-2:** the size of the scroll shift, with `processEvents()` added before the comparison.
- **VIEW-3:** the size of the fit offset (static arithmetic only).
- **HIST-1 / QC.6:** the baseline re-measurement at the tip.
- **COMPLETE-1:** the macOS floor. Needs the user's decision and `vtool -show-build` on a macOS build.
- **PLAN-1:** the landing rule. Needs the user's ruling.
