# Review of `02b-qt-ceiling`

A workflow review (run `wf_21cee220-1bf`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 48; confirmed 31, partly 17, needs a run 0, refuted 0, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: live 48.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| TESTS | 7 | 4 | 3 | 0 | 0 | 0 |
| LOADER | 3 | 1 | 2 | 0 | 0 | 0 |
| BUILD | 6 | 5 | 1 | 0 | 0 | 0 |
| DRAG | 4 | 3 | 1 | 0 | 0 | 0 |
| COMPLETE | 6 | 4 | 2 | 0 | 0 | 0 |
| VIEW | 6 | 5 | 1 | 0 | 0 | 0 |
| HIST | 7 | 5 | 2 | 0 | 0 | 0 |
| PLAN | 9 | 4 | 5 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### COMPLETE-2 (confirmed; medium; incomplete; at the tip: live)

- **Where:** `.github/workflows/wasm.yml:65`
- **Quote:** git clone --depth 1 --branch 5.0.5 https://github.com/emscripten-core/emsdk
- **Problem:** Three changes to the WebAssembly build were never built:
  - the move to Qt 6.12.0 wasm_multithread;
  - the move from Emscripten 3.1.70 to 5.0.5, two major versions;
  - the WebAssembly-only zlib-from-source branch (FetchContent zlib v1.3.2 under emcc) added by 102a27e60.

  wasm.yml runs only on a push to the `wasm` branch. The ledger's CI evidence for QC.2 lists Build, Sanitizers, Lint and API docs only. QC.2a says the from-source zlib was "checked on Linux, with its condition forced", which is not emcc.

  No row records the WebAssembly build as unverified. The next push to `wasm` is also a deploy to the site branch, so the first build of this configuration will be a publish.
- **Evidence:** 02b-qt-ceiling:.github/workflows/wasm.yml:6-9 `on:\n  push:\n    branches:\n      - wasm`. Lines 54-57: `version: 6.12.0`, `target: wasm`, `arch: wasm_multithread`. Lines 84-112: on success it commits to `site` and pushes. 02b-qt-ceiling:CMakeLists.txt:275 `if(WIN32 OR EMSCRIPTEN)` then FetchContent zlib `GIT_TAG v1.3.2`. Ledger QC.2 (LEDGER_02b_qt_ceiling.md:17): "CI green at `10ea721bb` ... Build 40878535524, Sanitizers 40878535500, Lint 40878535545, API docs 40878535569". QC.2a (line 18): "That build checked on Linux with its condition forced". `git grep -n -i -E 'wasm\.yml|webassembly build|emscripten' 05-semantics -- .claude/` finds no recorded WebAssembly run. Settling it needs this run: `git clone --branch 5.0.5 https://github.com/emscripten-core/emsdk && ./emsdk/emsdk install 5.0.5 && ./emsdk/emsdk activate 5.0.5 && source ./emsdk/emsdk_env.sh && <Qt6.12.0 wasm_multithread>/bin/qt-cmake -B build-wasm -DCMAKE_BUILD_TYPE=Release -G Ninja && cmake --build build-wasm --target wiredpanda`.
- **At the tip:** 05-semantics: wasm.yml still triggers only on the `wasm` branch, and no later ledger records a WebAssembly build.
- **Fix:** Build the WebAssembly target once with Qt 6.12.0 and emsdk 5.0.5, locally or with a workflow_dispatch trigger that skips the site deploy, and record the result. Until then, a ledger row marks the WebAssembly build as unverified.
- **Verifier:** 02b-qt-ceiling:.github/workflows/wasm.yml:6-9 triggers only on a push to `wasm`, and lines 84-112 commit the build to `site` and push it.

  `git diff 02a-qt-floor 02b-qt-ceiling -- .github/workflows/wasm.yml` shows three changes:
  - Qt 6.9.3 to 6.12.0 (host and wasm_multithread);
  - aqtinstall 3.3.0 to the pinned master commit;
  - emsdk 3.1.70 to 5.0.5.

  CMakeLists.txt:275 adds the `if(WIN32 OR EMSCRIPTEN)` FetchContent zlib v1.3.2 branch. Windows exercises it in CI; emcc does not.

  The wasm refs (heads and origin) are still at 1220dfc98 of 2026-08-30, before this plan. Ledger QC.2 lists only the Build, Sanitizers, Lint and API docs runs. QC.2a says the from-source zlib was "checked on Linux with its condition forced". Plan §6 checks only the Emscripten version against Qt's documentation.

  A `git grep` of .claude/ at 05-semantics finds no WebAssembly build recorded for this plan, and no row marks it open or blocked. The next push to `wasm` both builds and publishes.

### DRAG-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ClipboardManager.cpp:225`
- **Quote:** scene->render(&painter, QRectF(QPointF(), image.size()), sourceRect);
- **Problem:** d9a8257eb removed `painter.setOpacity(0.0)` from buildDragImage, so the copy-drag's picture is now visible, but the picture is still a full scene->render(). QGraphicsScene::render calls the virtual drawBackground. Scene::drawBackground fills the whole source rect with the scene's opaque theme background (QGraphicsScene::drawBackground -> fillRect(rect, backgroundBrush)) and draws the grid dots. The picture is therefore an opaque background-coloured tile, not "the selection alone" as ClipboardManager.h documents it. Scene::showDragGhost draws it at opacity 0.6 and z = max, so every unselected element and wire under the selection's padded bounding rect is veiled at 60% while the copy is dragged, starting at the moment the drag begins (the ghost sits on the originals). Separately, the tile's dots move with the selection's corner: the travel snaps in steps of gridSize/2 = 8 while dots are 16 apart, so an odd step puts a second dot lattice between the scene's own dots.
- **Evidence:** Static read only, not run. `git show d9a8257eb -- App/Scene/ClipboardManager.cpp` removes `painter.setOpacity(0.0);`. 02b-qt-ceiling:App/Scene/ClipboardManager.cpp:221-226: `image.fill(Qt::transparent); QPainter painter(&image); scene->render(...)`. ~/Qt/6.9.3/Src/qtbase/src/widgets/graphicsview/qgraphicsscene.cpp:1806-1808: `drawBackground(painter, sourceRect); drawItems(...); drawForeground(...)`, and lines 4147-4151 `if (d->backgroundBrush.style() != Qt::NoBrush) ... painter->fillRect(rect, backgroundBrush());`. 02b-qt-ceiling:App/Scene/Scene.cpp:260 `QGraphicsScene::drawBackground(painter, rect);` then the dots loop; Scene.cpp:916 `setBackgroundBrush(theme.m_sceneBgBrush);` and ThemeManager.cpp:155 `m_sceneBgBrush = QColor(255, 255, 230);` (opaque). Scene.cpp:1382-1384: `new QGraphicsPixmapItem(picture.pixmap); setOpacity(0.6); setZValue(max)`. ClipboardManager.h doc: "the selection alone". testCloneDragGhostIsWhereTheDropPutsTheCopies checks only position and size, never pixels.
- **At the tip:** 05-semantics:App/Scene/ClipboardManager.cpp:221-226 is unchanged, and 05-semantics:App/Scene/Scene.cpp:278 still calls QGraphicsScene::drawBackground.
- **Fix:** Render the drag picture without the background: a scoped flag on Scene that drawBackground checks to skip both the fill and the dots (or swap the background brush to Qt::NoBrush and restore it), set only around buildDragImage's render. Add a check to the clone test that a pixel of the picture outside the element (e.g. the corner within the 8-px padding) has alpha 0. Break it once by removing the flag.
- **Verifier:** The quote is exact. 02b:App/Scene/ClipboardManager.cpp:221-225 fills the image with transparent and then calls scene->render(). In ~/Qt/6.9.3/Src/qtbase/src/widgets/graphicsview/qgraphicsscene.cpp:1806, render() calls the virtual drawBackground(painter, sourceRect) before drawItems, and at :4147-4151 the base drawBackground does fillRect(rect, backgroundBrush()) whenever the brush is not NoBrush. Scene::drawBackground (02b Scene.cpp:242-300) calls QGraphicsScene::drawBackground at :260 and then draws the grid dots. The brush comes from Scene.cpp:916 setBackgroundBrush(theme.m_sceneBgBrush), which is opaque in both themes: App/Core/ThemeManager.cpp:155 QColor(255,255,230) and :198 QColor(64,69,82). The reviewer cited Scene/ThemeManager.cpp, which does not exist at 02b; the file is App/Core/ThemeManager.cpp. Before d9a8257eb, `painter.setOpacity(0.0)` made the picture invisible; the commit removed it (diff line 77), so the opaque tile is new with this commit. Scene.cpp:1382-1384 draws the ghost at opacity 0.6 and z = max, which veils everything under the padded rect at 60%. The dot-lattice point also holds. DragPreview::position = snapToGrid(scenePos - grab) + topLeft, and snapToGrid's default step is gridSize/2 = 8 (GraphicElement.h:380, Constants.h:12 gridSize = 16). The tile's dots therefore move by multiples of 8 against the scene's 16-spaced dots. One limit, which does not change the verdict: below zoom 0.3 drawBackground returns early (Scene.cpp:256), so at that zoom no tile is drawn. Nothing in the plan or ledger records this. Tip: 05-semantics ClipboardManager.cpp:221-226 is unchanged, and Scene.cpp:278 still calls QGraphicsScene::drawBackground.
- **Corrected fix:** Render the drag picture without the scene background. Either add a scoped flag on Scene that drawBackground checks before both the fill and the dots, or render only the selected items, for example a scene->render variant that skips drawBackground. Set it only around buildDragImage's render. In testCloneDragGhostIsWhereTheDropPutsTheCopies, check that a pixel inside the 8-px padding has alpha 0, and break the fix once to see the check fail.

### HIST-1 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26`
- **Quote:** | QC.5 | The rendering baseline at the plan's end (...) | done | | Measured 2026-10-31 at `59d41bbcd`, after plan 1's P1.40 put the baseline in:
- **Problem:** QC.5 cites `59d41bbcd` for the commit the baseline was measured at, in both its row and its 2026-10-31 log line (line 54). That commit is not on the branch. It is an earlier copy of b060c198a, which is on the branch, and RENDERING_BASELINE.md's 02b row (line 15) names b060c198a for the same measurement, so the two records disagree. The cited copy's committer date is also 2026-11-02, after the 2026-10-31 measurement it is said to date. Every restack record re-mapped this one hash to yet another off-branch copy and never to the on-branch one. The 2026-12-10 log line says every hash cited was re-mapped.
- **Evidence:** `git merge-base --is-ancestor 59d41bbcd 02b-qt-ceiling` -> off. `git log -1 --format='%h %s | %cd' 59d41bbcd` -> "59d41bbcd docs: record the Qt ceiling rebased onto plan 1's rendering baseline, the hashes re-mapped | Mon Nov 2 14:59:13 2026", the same subject as on-branch b060c198a. `git show 02b-qt-ceiling:.claude/RENDERING_BASELINE.md` line 15: "| 02b | `b060c198a` | 6.12.0 | ...". The QC.5 hash in each commit: 2ef494e2b `69ad716ea`, 37f492047 `97703ffb3`, 606abeeff `9b9dcdccf`, 9f9c8ad11 `6b501130d` (object missing), c0fd7ea75 `302195da9` (missing), 94ddcf7d8 and 9bcc3310f `59d41bbcd`. RENDERING_BASELINE names `b060c198a` in every one of these commits. In 2ef494e2b itself, the ledger says `69ad716ea` while the RENDERING_BASELINE row added by the same commit says `b060c198a`.
- **At the tip:** 05-semantics:.claude/LEDGER_02b_qt_ceiling.md still reads "Measured 2026-10-31 at `59d41bbcd`"; no commit in 02b-qt-ceiling..05-semantics touches the ledger.
- **Fix:** In the QC.5 row and its 2026-10-31 log line, replace `59d41bbcd` with `b060c198a`, the on-branch commit RENDERING_BASELINE.md names. Fold the change into 2ef494e2b and the later restack records, so that every commit's ledger names a hash that is an ancestor of it.
- **Verifier:** Checked directly. 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md:26 reads "Measured 2026-10-31 at `59d41bbcd`", and line 54 says the same. `git merge-base --is-ancestor 59d41bbcd 02b-qt-ceiling` reports it is not an ancestor. Its subject matches on-branch b060c198a, and both have author date Oct 31 20:40:19 and committer date Nov 2 14:59:13. The 02b row of RENDERING_BASELINE.md names `b060c198a`, at the branch tip, in 2ef494e2b and at 05-semantics. The hash QC.5 cites changes in every restack commit: 2ef494e2b `69ad716ea`, 37f492047 `97703ffb3`, 606abeeff `9b9dcdccf`, 9f9c8ad11 `6b501130d` (object missing), c0fd7ea75 `302195da9` (missing), then 94ddcf7d8 and 9bcc3310f `59d41bbcd`. So it was treated as a change hash that gets re-mapped, not as a fixed validation citation like the CI-run hashes (10ea721bb and others stay put), and it never landed on the branch. It is also the only off-branch hash in the tip ledger that is not a CI-run or probe citation. One caveat: the committer-date argument shows only that this object did not exist on 10-31. It does not show which object was measured, since rebases rewrite committer dates. That is enough to say the hash is wrong either way. 05-semantics: no commit in 02b-qt-ceiling..05-semantics touches the ledger, so the line is unchanged.
- **Corrected fix:** Cite `b060c198a` in the QC.5 row and in its 2026-10-31 log line, matching RENDERING_BASELINE.md. Apply the same correction in 2ef494e2b and each later restack record, so each commit cites an ancestor. If HIST-2's fix drops the empty b060c198a, cite its parent 259d452ae in both the ledger and RENDERING_BASELINE (same tree).

### VIEW-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/Commands.cpp:454`, commit `37a81f396 (master, pre-existing); relied on by f26ea788c`
- **Quote:** void MoveCommand::undo()
  {
      ...
          elements.at(i)->setPos(m_oldPositions.at(i));
      }

      m_scene->setAutosaveRequired();
  }
- **Problem:** A move never marks the cached circuit bounds dirty. This covers a drag's MoveCommand, its undo and redo, and a nudge. As a result, resizeScene() and zoomToFit() keep reading the bounds from before the move. f26ea788c relies on resizeScene() to keep elements in the scroll range: its message says the paths resize the scene "as a paste, a copy drop, a nudge and a move do, so the new element is in the scroll range". For moved elements this does not hold.

  Concrete case: load a file, so the cache is computed clean. Drag one element far off with auto-scroll; the drag's expand-only resize reads fresh bounds and is correct. Then scroll back and zoom in elsewhere. The tightening resizeScene() unites the stale, pre-move bounds with the visible area, so the moved element falls outside the scene rect and cannot be reached by scrolling. The minimap's src (sceneRect united with the same cache) leaves it out too. Likewise, deselecting and choosing Zoom to Fit fits the pre-move circuit. Undoing a move after a tightening puts the element back where the cache does not reach.
- **Evidence:** Scene.cpp:337-351: only setPropertyUpdateRequired() sets m_circuitBoundingRectDirty = true.
  Scene.cpp:707-721: cachedCircuitBoundingRect() returns the stored value unless dirty or dragging.
  Scene.h:83-84 documents the cache as "invalidated on structural/positional edits (see setPropertyUpdateRequired())".
  Commands.cpp:446-466: MoveCommand::undo/redo call only setAutosaveRequired(), and Scene.cpp:317-320 sets only m_autosaveRequired.
  GraphicElement.cpp:353-358: itemChange(ItemPositionHasChanged) only updates wires.
  The nudge (Scene.cpp:1489-1494) does setPos, then MoveCommand, then resizeScene(), on the stale cache.
  GraphicsView.cpp:251-252: zoomToFit's target is cachedCircuitBoundingRect().
  The gap is pre-existing: MoveCommand already called only setAutosaveRequired when the cache came in (git show 37a81f396:App/Scene/Commands.cpp:405-414), and 37a81f396 is on master.
  Run to confirm: in TestScene, load or add two elements, call scene->resizeScene(), setPos one to (5000,0) and push a MoveCommand, clearSelection(), centerOn(0,0), zoomIn(); then QVERIFY(scene->sceneRect().contains(moved->sceneBoundingRect())). Expected to fail.
- **At the tip:** 05-semantics Commands.cpp:559-586 still calls only setAutosaveRequired(). Scene.cpp:368 (setPropertyUpdateRequired) is still the only place the flag is set. The new Element::changed(ElementChange::Placement) funnel ends in Scene::reportElementChange, which only emits elementChanged; nothing connects to that signal.
- **Fix:** Mark the bounds dirty on every placement change: MoveCommand undo/redo, and the nudge and drag release (or Element's Placement change via the scene listener). Add a test that a tightening resize after a move, and zoomToFit after a move, include the moved element. Break it once by removing the invalidation.
- **Verifier:** I re-read the code at 02b-qt-ceiling. Scene.cpp:337-351: setPropertyUpdateRequired() is the only place that sets m_circuitBoundingRectDirty (git grep across App finds only Scene.cpp:350). Commands.cpp:446-466: MoveCommand::undo() and redo() call only setAutosaveRequired(), and Scene.cpp:317-320 sets only m_autosaveRequired. Scene.cpp:707-721: cachedCircuitBoundingRect() goes around the cache during a drag but never refreshes it, so after the drag's MoveCommand (SceneInteraction.cpp:212) the cache still holds the bounds from before the move. The nudge (Scene.cpp:1489-1494) and receiveCommand() (Scene.cpp:656-661, push plus update()) do not mark it dirty either.

  The tightening resizeScene() (Scene.cpp:849-872) and zoomToFit (GraphicsView.cpp:250-251) both read this cache. One more trigger the reviewer did not name: WorkSpace::save(fileName), Workspace.cpp:383, tightens on every Ctrl+S.

  The gap is wider than moves. RotateCommand undo/redo (Commands.cpp:396, 430) and FlipCommand undo/redo (1185, 1211) also reposition elements and call only setAutosaveRequired().

  One overstatement: undoing a move puts the element back inside the cached pre-move bounds. It falls outside the cache only if something recomputed the cache after the move.

  The ledger records none of this, and the defect is pre-existing: 37a81f396 is an ancestor of master. At 05-semantics it is live: Commands.cpp:559-586 still calls only setAutosaveRequired(), and Scene.cpp:368 is still the only place the flag is set.
- **Corrected fix:** Mark the circuit bounds dirty whenever an element's placement changes. That covers MoveCommand::undo() and redo(), which the drag release and the nudge also go through, because QUndoStack::push() runs redo(). It also covers RotateCommand and FlipCommand undo/redo, which move elements too. For example, add a Scene method that sets m_circuitBoundingRectDirty and call it next to setAutosaveRequired() in those three commands. Add tests that a tightening resizeScene() after a move, a rotate and a flip, and zoomToFit() with nothing selected, all include the moved element. Break the invalidation once to see them fail.

### VIEW-2 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/Scene.cpp:838`, commit `f26ea788c`
- **Quote:** void setSceneRectKeepingView(QGraphicsScene *scene, QGraphicsView *view, const QRectF &rect)
  {
      const QPointF corner = view->mapToScene(QPoint(0, 0));
      scene->setSceneRect(rect);
      const QPointF drift = view->viewportTransform().map(corner);
- **Problem:** The corner is kept only until the next turn of the event loop. A new tab's scene rect is smaller than the viewport (640x480 from Workspace.cpp:58), so the scroll bars are hidden. The first growth (a palette drop, an add, or the first zoom) gives the bars a range, and Qt shows them through a queued connection. The viewport then shrinks by the bar's extent, and QGraphicsView::resizeEvent re-anchors with AnchorUnderMouse:
  - If the view is not under the mouse, it keeps lastCenterPoint. That moves the corner by half a scroll-bar extent (about 8 px) right after the drop: the jump QC.4 fixed, in smaller form.
  - If the view is under the mouse, it keeps lastMouseMoveScenePoint. A DnD does not refresh that point, so the view can shift by up to the 100-unit margin.

  The new tests compare mapToScene(QPoint(0,0)) synchronously, before the queued layout runs, so they cannot see this. This covers testPaletteDropGrowsTheSceneOverTheElement, testCloneDropKeepsTheViewStill and testDraggingElementInACentredSceneKeepsTheViewStill. (Platforms whose style has transient overlay bars, which take no space, are unaffected.)
- **Evidence:** Qt 6.9.3 qabstractscrollarea.cpp:261,269: rangeChanged is connected to _q_showOrHideScrollBars with Qt::QueuedConnection, and that slot runs layoutChildren() (1381-1384).
  qabstractscrollarea.cpp:1036-1039: the viewport's Resize goes to the scroll area's resizeEvent.
  qgraphicsview.cpp:3588-3605: resizeEvent calls centerView(d->resizeAnchor).
  qgraphicsview.cpp:478-497: centerView keeps lastCenterPoint when not under the mouse, else lastMouseMoveScenePoint.
  qgraphicsview.cpp:3648: scrollContentsBy (run by the drift correction's setValue) sets lastCenterPoint to the old viewport's centre.
  lastMouseMoveScenePoint is set only by mouse moves and presses (qgraphicsview.cpp:656, 2949, 3157, 3207), never by drag events.
  GraphicsView.cpp:41 sets resizeAnchor to AnchorUnderMouse. No ScrollBarPolicy is set anywhere in App (git grep ScrollBarPolicy, outside Dolphin: none).
  TestSceneDropHandler.cpp (f26ea788c) compares the corner right after sendDragEvent, with no processEvents.
  Run to confirm: add QCoreApplication::processEvents() before the final QCOMPARE in testPaletteDropGrowsTheSceneOverTheElement. Expected to fail by about half the Fusion scroll-bar extent.
- **At the tip:** setSceneRectKeepingView and the three tests are unchanged at 05-semantics (TestSceneDropHandler.cpp:413-415 still compares synchronously).
- **Fix:** Keep the corner across the bars' appearance. One option: in GraphicsView::resizeEvent, when a resize comes from the scroll bars toggling, restore the corner's scene point rather than Qt's anchor. Another: set resizeAnchor to NoAnchor and restore the corner after QGraphicsView::resizeEvent. Make the tests process events (QTest::qWait(0) or processEvents) before comparing the corner, and break them once.
- **Verifier:** I traced this through the local Qt 6.9.3 sources; no 6.12.0 sources exist on this machine.

  The chain:
  - qabstractscrollarea.cpp:261 and 269: rangeChanged is connected to _q_showOrHideScrollBars with Qt::QueuedConnection, and that slot calls layoutChildren() (1381-1384).
  - qgraphicsview.cpp:343-380: recalculateContentSize sizes the range for the viewport after the bars are shown, but the viewport only shrinks later, when the queued layout runs.
  - The viewport's Resize then reaches QGraphicsView::resizeEvent (qabstractscrollarea.cpp:1036-1064), which calls centerView(resizeAnchor) (qgraphicsview.cpp:3588-3605).
  - With AnchorUnderMouse (GraphicsView.cpp:41), centerView recentres on lastCenterPoint or on lastMouseMoveScenePoint (qgraphicsview.cpp:478-497).
  - scrollContentsBy (3648) sets lastCenterPoint from the old, larger viewport.
  - With Fusion's PM_ScrollBarExtent of 14 (qfusionstyle.cpp:2766-2767), the corner then shifts by about 7 px.

  The bars do toggle on the first growth. The new tab's rect is 640x480 (Workspace.cpp:58, from a parentless view; the ledger's corner (-68,-48) fits a 776x576 viewport), and after resizeScene() the rect is the visible area plus 200, which is larger than the viewport.

  The tests from f26ea788c (TestSceneDropHandler.cpp, TestScene.cpp) compare the corner right after sendDragEvent or the mouse events, without running the event loop, so the queued layout never runs before the QCOMPARE.

  Only the exact size of the shift needs a run (add processEvents() before the final QCOMPARE). Unchanged at 05-semantics (Scene.cpp:908-916, TestSceneDropHandler.cpp:413-415).
- **Corrected fix:** Keep the bars from toggling after the first layout. Keep the scene rect larger than the viewport from the first show by growing it whenever the view resizes, as the VIEW-4 fix does, so the bars come on during the initial show and never appear later in response to an edit. An alternative is to restore the corner after Qt's resize anchoring when the resize comes from a bar toggle. Make the three tests run the event loop (QCoreApplication::processEvents() or QTest::qWait(0)) before comparing the corner, and break the fix once to see them fail.

### BUILD-2 (confirmed; low; doc; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:136`
- **Quote:** 1. Install [Qt 6.12.0](https://www.qt.io/download) with Multimedia and SVG modules.
- **Problem:** After f28065cf2, the three BUILD documents name the Windows installer components as the MSVC 2022 64-bit build plus Qt Multimedia and Qt Image Formats under Additional Libraries. The developer guide's Windows step, which 1295a5fe6 bumped to 6.12.0, still asks for 'Multimedia and SVG modules'.
  - It leaves out Qt Image Formats, which CI and the releases install everywhere: `modules: qtmultimedia qtimageformats` in every workflow, and `qt6-image-formats-plugins` on i386.
  - It names SVG as if it were an installer choice, which BUILD.md does not.
  The two guides now give different Windows instructions.
- **Evidence:** `git show 02b-qt-ceiling:DEVELOPER_GUIDE.md | sed -n 136p` gives the quote. `git show 02b-qt-ceiling:BUILD.md | sed -n 5,6p` gives 'selecting under Qt 6.12.0 the MSVC 2022 64-bit build and, under its Additional Libraries, Qt Multimedia and Qt Image Formats.'
- **At the tip:** At 05-semantics the line is DEVELOPER_GUIDE.md:154 with the same text.
- **Fix:** Replace the step with BUILD.md's wording: 'Install Qt 6.12.0, selecting under Qt 6.12.0 the MSVC 2022 64-bit build and, under its Additional Libraries, Qt Multimedia and Qt Image Formats.' Or link to BUILD.md's Windows section.
- **Verifier:** `git show 02b-qt-ceiling:DEVELOPER_GUIDE.md` line 136 reads exactly '1. Install [Qt 6.12.0](https://www.qt.io/download) with Multimedia and SVG modules.' 1295a5fe6 only changed 6.9.3 to 6.12.0 there. BUILD.md:5-6 (after f28065cf2) names the MSVC 2022 64-bit build plus Qt Multimedia and Qt Image Formats under Additional Libraries. The guide omits Image Formats and the MSVC build, and names SVG, which comes with the base install: the local ~/Qt/6.12.0/gcc_64, installed with only `-m qtmultimedia qtimageformats`, has config_qtsvg.summary. The two guides disagree. At 05-semantics the same text is at DEVELOPER_GUIDE.md:154, and line 127 'Qt 6.12.0 with Multimedia and SVG modules' sits in the prerequisites. Ledger QC.2c covers only the BUILD documents.
- **Corrected fix:** Replace step 1 with BUILD.md's wording: 'Install Qt 6.12.0 with the Qt online installer, selecting under Qt 6.12.0 the MSVC 2022 64-bit build and, under its Additional Libraries, Qt Multimedia and Qt Image Formats', or link to BUILD.md's Windows section. Fold it into f28065cf2.

### BUILD-3 (confirmed; low; doc; at the tip: live)

- **Where:** `BUILD.md:14`
- **Quote:** installed with [aqtinstall](https://github.com/miurahr/aqtinstall), which gives the same
  Qt whatever your OS release.
- **Problem:** Qt 6.12.0's prebuilt Linux binaries, which the recipe installs, need glibc 2.34 (GCC 11.5). The 6.9.3 binaries the recipe used before needed only glibc 2.28 (GCC 10.3).
  After the bump, the aqtinstall recipe fails on distributions with glibc below 2.34 that it used to serve: Debian 11 (2.31), Ubuntu 20.04 (2.31), and RHEL/Rocky/Alma 8 (2.28, supported until 2029). moc and the Qt libraries fail with 'GLIBC_2.34 not found'.
  All three languages still promise the same Qt 'whatever your OS release'. The AppImage is not affected, since go-appimage bundles glibc.
- **Evidence:** Measured with `objdump -T ~/Qt/<v>/gcc_64/lib/libQt6Core.so.6 | grep -o 'GLIBC_[0-9.]*' | sort -V -u | tail -1`. Qt 6.9.3 gives GLIBC_2.28 and its config_qtbase.summary says 'Compiler: gcc 10.3.1'. Qt 6.12.0 gives GLIBC_2.34, also for libQt6Gui and libqxcb, and 'Compiler: gcc 11.5.0'. BUILD_es.md:14-16 and BUILD_pt_BR.md:14-16 make the same claim.
- **At the tip:** The text is unchanged at 05-semantics BUILD.md:14-16.
- **Fix:** In all three languages, say the recipe's Qt needs glibc 2.34 or later (Debian 12, Ubuntu 22.04 or newer) and point older systems to the AppImage. Or drop 'whatever your OS release'.
- **Verifier:** Measured locally with `objdump -T <lib> | grep -o 'GLIBC_[0-9.]*' | sort -V -u | tail -1`:
  - Qt 6.9.3: libQt6Core GLIBC_2.28, libQt6Gui GLIBC_2.27, libexec/moc GLIBC_2.28, config_qtbase.summary 'Compiler: gcc 10.3.1'.
  - Qt 6.12.0: libQt6Core GLIBC_2.34, libQt6Gui GLIBC_2.34, libexec/moc GLIBC_2.34, 'Compiler: gcc 11.5.0'.
  So the aqtinstall recipe that 1295a5fe6 bumped (BUILD.md:30-31) no longer runs on glibc < 2.34 (Debian 11, Ubuntu 20.04, RHEL 8), which 6.9.3 served. Yet BUILD.md:14-16, BUILD_es.md:14-16 and BUILD_pt_BR.md:14-16 still say it 'gives the same Qt whatever your OS release'.
  One evidence detail is wrong: libqxcb.so itself needs only GLIBC_2.2.5 on both versions, and libQt6XcbQpa needs GLIBC_2.14. This does not change the conclusion, since Core, Gui and moc need 2.34. The text is unchanged at 05-semantics BUILD.md:14-16.
- **Corrected fix:** In all three languages, replace 'whatever your OS release' with a statement that the recipe's Qt 6.12.0 needs glibc 2.34 or later (Debian 12, Ubuntu 22.04, RHEL 9 or newer), and point older systems to the AppImage. Fold it into 1295a5fe6.

### BUILD-4 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_02b_qt_ceiling.md:110`
- **Quote:** When
    a release carries the fix, CI goes back to a release.
- **Problem:** Two follow-ups the plan commits to are written only in prose, with no ledger row:
  - QC.D4 says CI goes back to an aqtinstall release once one carries the Windows x64 fix. Until then all 12 install-qt-action steps take an unreleased commit of aqtinstall's master.
  - §7's risk table says '6.12.1 is taken when it ships'.
  The ledger says 'Open decisions: none', and no row at the branch or at the tip tracks either item. So the pinned unreleased aqtinstall and the .0 Qt can stay in place with nothing to prompt the change.
- **Evidence:** PLAN_02b_qt_ceiling.md:107-112 (QC.D4) and :131 ('Its suite runs on every CI platform before the plan lands; 6.12.1 is taken when it ships'). `git grep -n -E '6\.12\.1|goes back to a release' 05-semantics -- .claude` finds only these two plan lines, no ledger row. LEDGER_02b_qt_ceiling.md:12 reads 'Open decisions: none.' PLAN_rules.md:69: 'Nothing in prose only. An open item ... gets a ledger row in the same change.'
- **At the tip:** Same text at 05-semantics PLAN_02b_qt_ceiling.md:110-111 and :131, still with no rows.
- **Fix:** Add two rows, QC.2f and QC.2g say, both `blocked`: one for 'CI returns from aqtinstall commit 076e1659807d to the first release that installs Qt 6.11+ on Windows x64', blocked on that release; one for 'move CI, releases, documents and dev container to Qt 6.12.1', blocked on its release.
- **Verifier:** PLAN_02b_qt_ceiling.md:110-111 (QC.D4) reads 'When a release carries the fix, CI goes back to a release.' PLAN:131 reads '6.12.1 is taken when it ships'. `git grep -n -E '6\.12\.1|goes back to a release' 05-semantics -- .claude` finds only those plan lines. LEDGER:12 says 'Open decisions: none.', and no row (QC.1-QC.5, QC.2a-e) tracks either follow-up. PLAN_rules.md:69: 'An open item, a user choice or an unchecked claim written anywhere gets a ledger row in the same change.'
  One overstatement: there are 11 install-qt-action steps on the pinned commit, not 12. `git grep -c install-qt-action` gives build 2 (one a comment line? no: build.yml has 1 step plus a comment at :254), codeql 2, coverage 1, deploy 1 step (:132) plus a comment (:23), sanitizers 1, translate 3, wasm 2. The pinned aqtsource line appears 11 times.
- **Corrected fix:** Add two `blocked` rows: one for CI returning from aqtinstall 076e1659807d to the first aqtinstall release that installs Qt 6.11+ on Windows x64 (the 11 aqtsource lines and the comment at build.yml:104-105), blocked on that release; one for moving CI, the releases, the documents and the dev container to Qt 6.12.1, blocked on its release.

### BUILD-5 (confirmed; low; build-ci; at the tip: live)

- **Where:** `Packaging/AUR/PKGBUILD:9`
- **Quote:** depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')
- **Problem:** On this branch the binary links zlib directly (102a27e60: `find_package(ZLIB REQUIRED)` and `ZLIB::ZLIB` on Linux). The AUR package that aur-publish.yml publishes for each release still does not declare `zlib`. Every other place that installs build dependencies was updated: the recipes, the guides, the dev container and the CI apt lines all add zlib1g-dev.
  On Arch the build works because zlib comes in through base and qt6-base. But Arch's packaging rules require direct dependencies to be listed, and namcap reports zlib as only implicitly satisfied.
- **Evidence:** `git grep -n -i -E 'depends|zlib' 02b-qt-ceiling -- Packaging` returns only `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')` and `makedepends=('cmake' 'ninja' 'git')`. CMakeLists.txt at 02b-qt-ceiling has `find_package(ZLIB REQUIRED)` / `set(WIREDPANDA_ZLIB ZLIB::ZLIB)` and `target_link_libraries(wiredpanda_lib PRIVATE $<LINK_ONLY:${WIREDPANDA_ZLIB}>)`. 102a27e60's message says 'the documents' recipes, the developer guides, the dev container and the CI jobs that install their own packages name it', and Packaging is not among them.
- **At the tip:** 05-semantics Packaging/AUR/PKGBUILD:9 is unchanged.
- **Fix:** Add 'zlib' to the PKGBUILD's depends, in the same commit as the loader's switch to zlib (102a27e60).
- **Verifier:** `git show 02b-qt-ceiling:Packaging/AUR/PKGBUILD` line 9 reads `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')`. CMakeLists.txt:302-303 has `find_package(ZLIB REQUIRED)` / `set(WIREDPANDA_ZLIB ZLIB::ZLIB)` on Linux, and :448 has `target_link_libraries(wiredpanda_lib PRIVATE $<LINK_ONLY:${WIREDPANDA_ZLIB}>)`. So the installed binary now needs libz.so.1 directly, which it did not before 102a27e60. That commit's stat touches the Dockerfile, the workflows, the BUILD docs, CONTRIBUTING, DEVELOPER_GUIDE and the Fuzz README, but not Packaging/, and aur-publish.yml:43-57 publishes this PKGBUILD.
  The build is not broken, since zlib arrives through base and qt6-base. The harm is a packaging-guideline gap (namcap 'implicitly satisfied'), so the severity is low. It is unchanged at 05-semantics.
- **Corrected fix:** Add 'zlib' to the PKGBUILD's depends in 102a27e60, the commit that makes the binary link zlib directly.

### BUILD-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e
- **Problem:** QC.2's notes run two status texts together. A leftover 'Waiting on CI' from the `doing` state sits in front of the later 'CI green at ...' sentence, so a row marked `done` still says it is waiting on CI.
- **Evidence:** `git show 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md | grep -o 'Waiting on CI CI green at \`10ea721bb\`'` matches once, in row QC.2 (line 17), whose status column is `done`.
- **At the tip:** The text is still in 05-semantics:.claude/LEDGER_02b_qt_ceiling.md:17.
- **Fix:** Delete the stray 'Waiting on CI' so the note reads 'CI green at `10ea721bb`, after QC.2d and QC.2e: ...'.
- **Verifier:** `git show 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md` line 17 (row QC.2, status `done`) contains '... and passed on the next two: QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e: Build 40878535524, ...'. A leftover from the `doing` state. `git grep 'Waiting on CI CI' 05-semantics -- .claude` still matches LEDGER_02b_qt_ceiling.md:17.
- **Corrected fix:** Delete 'Waiting on CI ' so the note reads 'CI green at `10ea721bb`, after QC.2d and QC.2e: ...'.

### COMPLETE-4 (confirmed; low; doc; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:136`
- **Quote:** 1. Install [Qt 6.12.0](https://www.qt.io/download) with Multimedia and SVG modules.
- **Problem:** QC.2c (f28065cf2) replaced the 6.9.3 installer screenshot so the build documents name the components to select: the MSVC 2022 64-bit build, Qt Multimedia and Qt Image Formats. The developer guide's Windows step, changed in the same plan (1295a5fe6 bumped its version), still says "Multimedia and SVG modules".

  It names no compiler build and leaves out Image Formats, which CI and the releases install. The two Windows recipes disagree on what to select in the installer.
- **Evidence:** 02b-qt-ceiling:BUILD.md:5-6 "selecting under Qt 6.12.0 the MSVC 2022 64-bit build and, under its Additional Libraries, Qt Multimedia and Qt Image Formats". 02b-qt-ceiling:DEVELOPER_GUIDE.md:136 as quoted. f28065cf2 changed only BUILD.md, BUILD_es.md and BUILD_pt_BR.md (`git show --stat f28065cf2`). Ledger QC.2c: "The three build documents name the components instead".
- **At the tip:** 05-semantics:DEVELOPER_GUIDE.md:154 has the same text.
- **Fix:** Make the developer guide's Windows step name the same components as BUILD.md (the MSVC 2022 64-bit build, Qt Multimedia, Qt Image Formats), or point to BUILD.md's Windows section.
- **Verifier:** 02b-qt-ceiling:DEVELOPER_GUIDE.md:136 reads exactly "1. Install [Qt 6.12.0](https://www.qt.io/download) with Multimedia and SVG modules." BUILD.md:5-6 names the MSVC 2022 64-bit build, Qt Multimedia and Qt Image Formats. `git show --stat f28065cf2` touches only BUILD.md, BUILD_es.md and BUILD_pt_BR.md. No developer guide or README mentions Image Formats.

  The two Windows recipes disagree. The developer guide's names no compiler kit to select in the installer, and it calls Qt SVG a module to select, although in Qt 6's installer SVG is not an Additional Library (unverified locally).

  The ledger's QC.2c claims only "the three build documents", so the ledger itself does not contradict the guide. The defect is the guide being inconsistent. 05-semantics:DEVELOPER_GUIDE.md:154 has the same text.

### COMPLETE-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** passed on the next two: QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e
- **Problem:** Two rows marked done still carry superseded status text merged into their final notes.

  QC.2 reads "Waiting on CI CI green at": the old "Waiting on CI" status was left before the new text.

  QC.2d (line 20) still says "Being probed on `probe/qc2d-yardstick` ... the paste 1.54 and 11.5 Probed four times on CI". The in-progress sentence was kept, and the next sentence was appended without a full stop.
- **Evidence:** `git grep -n -E 'Waiting on CI CI|Being probed on' 02b-qt-ceiling -- .claude/LEDGER_02b_qt_ceiling.md` hits lines 17 and 20. Line 20 contains "Here the redo as the yardstick reads 1.82 and the control 13.6, the paste 1.54 and 11.5 Probed four times on CI (Builds 40867904558, ...)". Both rows have Status `done`.
- **At the tip:** 05-semantics:.claude/LEDGER_02b_qt_ceiling.md lines 17 and 20 still contain "Waiting on CI CI green", "Being probed on" and "11.5 Probed".
- **Fix:** Rewrite the two notes in their final state: drop "Waiting on CI" from QC.2, and in QC.2d say "Probed on `probe/qc2d-yardstick`" and end the sentence before "Probed four times on CI".
- **Verifier:** I re-ran the check: `git grep -n -o -E '.{40}(Waiting on CI CI|Being probed on|11\.5 Probed).{40}'`. At 02b-qt-ceiling it hits LEDGER_02b_qt_ceiling.md:17 ("QC.2d. Waiting on CI CI green at `10ea721bb`") and line 20 ("Being probed on `probe/qc2d-yardstick` (`c4fa6100b`)" and "the paste 1.54 and 11.5 Probed four times on CI"). Both rows have Status `done`.

  The same strings are at 05-semantics lines 17 and 20, so it is live. The proposed fix is right.

### COMPLETE-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26`
- **Quote:** | QC.5 | The rendering baseline at the plan's end (`PLAN_01_characterization.md` §4.7, `Scripts/profile_probe.sh baseline`), its row in `.claude/RENDERING_BASELINE.md` | done | | Measured 2026-10-31 at `59d41bbcd`,
- **Problem:** QC.5 is done but its Commits column is empty. The ledger's rule is that "The Commits column lists every commit of the item", and the item's commit is 2ef494e2b ("docs: record the Qt ceiling's rendering baseline"), which adds this row and the baseline table's 02b row.

  The row also says the baseline was measured at `59d41bbcd`, a pre-restack copy not on the branch, while RENDERING_BASELINE.md's 02b row cites `b060c198a`. The two documents name different commits for the same measurement. The 2026-12-10 log says every cited hash was re-mapped.
- **Evidence:** `git show --stat 2ef494e2b`: subject "docs: record the Qt ceiling's rendering baseline", touching .claude/LEDGER_02b_qt_ceiling.md and .claude/RENDERING_BASELINE.md. 02b-qt-ceiling:.claude/RENDERING_BASELINE.md:15 `| 02b | \`b060c198a\` | 6.12.0 | GCC 15.2.0 | 21,966,726,818 | ...`. `git merge-base --is-ancestor 59d41bbcd 02b-qt-ceiling` fails. 59d41bbcd and b060c198a share the subject "docs: record the Qt ceiling rebased onto plan 1's rendering baseline, the hashes re-mapped". Their App/Tests trees differ only in Tests/Unit/Elements/TestICRegistry.cpp.
- **At the tip:** 05-semantics: the ledger still says "Measured 2026-10-31 at `59d41bbcd`" with an empty Commits cell, and RENDERING_BASELINE.md:15 still cites `b060c198a`.
- **Fix:** Put `2ef494e2b` in QC.5's Commits column. Make the ledger and RENDERING_BASELINE.md cite the same measured commit, either both the measured copy 59d41bbcd as a validation hash or both its on-branch equivalent b060c198a, and say which.
- **Verifier:** Both parts check out.

  The Commits column: 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md:26 (QC.5) is `done` with an empty Commits cell. 2ef494e2b ("docs: record the Qt ceiling's rendering baseline") is an ancestor of the branch and touches the ledger and RENDERING_BASELINE.md. The ledger's rule says "The Commits column lists every commit of the item".

  The hashes: `git merge-base --is-ancestor 59d41bbcd 02b-qt-ceiling` fails, while b060c198a is an ancestor and is what RENDERING_BASELINE.md:15 cites. The two share a subject, and their code trees differ only in Tests/Unit/Elements/TestICRegistry.cpp. The 2026-12-10 log line says "every hash cited re-mapped".

  The same pattern appears elsewhere, so the fix should cover those rows too:
  - Plan 2's P2.99 (LEDGER_02_master_fixes.md:126) cites `1994a642c`, the same hash as its baseline-table row, so it was re-mapped.
  - 02a's QF.7 (LEDGER_02a_qt_floor.md:24) cites `adc9c7258`, which is off the branch, against the table's 3a8bfebb3: the same defect as QC.5.
  - P2.99 and QF.7 also leave Commits empty.

  Both parts are unchanged at 05-semantics (ledger line 26 and RENDERING_BASELINE.md:15).
- **Corrected fix:** Put `2ef494e2b` in QC.5's Commits cell. Make the measured commit agree with RENDERING_BASELINE.md: cite b060c198a as P2.99 does, or keep 59d41bbcd and say it is the pre-restack copy that was measured. Apply the same fix to QF.7 (adc9c7258 against 3a8bfebb3), and fill the empty Commits cells of QF.7 and P2.99 with their baseline-recording commits.

### DRAG-2 (confirmed; low; bug; at the tip: live)

- **Where:** `App/UI/ElementPalette.cpp:95`
- **Quote:** const QPixmap pixmap(":/Components/Logic/ic-panda.svg");
- **Problem:** The plan (§2.1), the QC.1 ledger row and the commit message all say the ghost shows "the element at its size in the scene" where the drop will put it. For IC files and embedded ICs the palette label's pixmap, which ElementLabel::dragPicture hands to DragPreview, is a fixed 64x64 generic icon. The IC the drop builds is sized by its ports: IC::boundingRect() = renderBodyBounds() = portsBoundingRect() united with (0,0,64,64). Ports are centred on y=32 and spaced 16 apart, so an IC with five or more ports on a side is taller than 64 and extends above its origin. Example: 8 inputs put ports at y = -24..88, so the body is about 125 tall and starts about 30 units above the ghost's top edge, while the ghost shows a 64x64 box at the origin. The palette test cannot catch this: it compares the ghost to the label's own pixmap (`QCOMPARE(ghost->boundingRect().size(), label.pixmap().deviceIndependentSize())`), not to the dropped element.
- **Evidence:** 02b-qt-ceiling:App/UI/ElementPalette.cpp:95 and :141 (`ic-panda-embedded.svg`). `git show 02b-qt-ceiling:App/Resources/Components/Logic/ic-panda.svg` shows `width="64px" height="64px"`. App/Element/ElementLabel.cpp:151 `return {pixmap(), QPointF(dragOffset()), QPointF()};`. App/Element/IC.cpp:329-331 `return renderBodyBounds();`. App/Element/GraphicElement.cpp:192-195 `return portsBoundingRect().united(QRectF(0, 0, 64, 64));` and :296-313 `int y = 32 - (inputs.size() * step) + step; ... port->setPos(0, y); ... y += step * 2;` (step = 8). Tests/Unit/Scene/TestSceneDropHandler.cpp (02b) testPaletteDragGhostIsWhereTheDropPutsTheElement uses only ElementType::And.
- **At the tip:** 05-semantics:App/UI/ElementPalette.cpp:95/141 still use the generic SVGs, ElementLabel::dragPicture is unchanged, and the test still compares against label.pixmap() (TestSceneDropHandler.cpp:312).
- **Fix:** For IC labels, build the picture from the IC as the drop will load it: build it off-scene through ElementFactory + loadFromDrop/initEmbeddedIC, render it, and set Picture::topLeft to its boundingRect().topLeft(). Alternatively, narrow the plan, ledger and commit-message claim to non-IC elements. Make the palette test compare the ghost's rect with the dropped element's sceneBoundingRect body, not with the label's pixmap, and add an IC case with more than four ports on a side.
- **Verifier:** Both quotes are exact: 02b:App/UI/ElementPalette.cpp:95 `const QPixmap pixmap(":/Components/Logic/ic-panda.svg");` and :141 ic-panda-embedded.svg. ElementLabel::dragPicture (ElementLabel.cpp:148-152) returns {pixmap(), dragOffset, QPointF()}, so the ghost is the label's fixed icon with its top-left at the snapped point. The drop instead does raw->setPos(snapToGrid(scenePos - offset)) (SceneDropHandler.cpp:58,85). IC::boundingRect() is renderBodyBounds() (IC.cpp:329-331), which is portsBoundingRect().united(QRectF(0,0,64,64)) (GraphicElement.cpp:192-195). Ports sit at y = 32 - n*8 + 8, spaced 16 apart (GraphicElement.cpp:296-313), and ICRenderer::drawBody translates to boundingRect().topLeft(). An IC with 5 or more ports on a side therefore extends above y=0 and past 64, while the ghost shows a 64x64 box at the origin. The ghost is also the generic logo, not the IC's body. Commit d9a8257eb, PLAN §2.1 (line 66) and LEDGER QC.1 all claim 'the element at its size in the scene', which holds only for non-IC types. The ghost test (TestSceneDropHandler.cpp:262-277) uses only And and compares the ghost with label.pixmap(), so it cannot catch this. Nothing in the ledger records it. Tip: 05-semantics ElementPalette.cpp:95/141 and ElementLabel::dragPicture are unchanged. Element::boundingRect there is portsBoundingRect united with the body (Element.cpp:272-285), so the mismatch is still live and may also affect other port-bearing types.
- **Corrected fix:** For IC labels, build the picture from the IC the drop will create: build it off-scene through ElementFactory and loadFromDrop/initEmbeddedIC, render it, and set Picture::topLeft to its boundingRect().topLeft(). The other option is to narrow the claim in the plan, the ledger and the commit message to non-IC elements. The palette test should compare the ghost's scene rect with the dropped element's sceneBoundingRect, not with the label's pixmap, and add an IC case with more than four ports on a side.

### DRAG-3 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Element/ElementLabel.cpp:145`
- **Quote:** drag->exec(Qt::CopyAction, Qt::CopyAction);
- **Problem:** Both drags now run QDrag with no pixmap (ElementLabel::startDrag, and ClipboardManager::cloneDrag at line 301). On macOS, Qt's Cocoa backend substitutes QPlatformDrag::defaultPixmap(), a 13x9 dotted-rectangle XPM, when the QDrag pixmap is null and the MIME data has no image, text or URLs, which is true of both drags. Its hot spot is (0,0). So on macOS, where the native drag image worked, a stray dotted marker now sits at the cursor for the whole drag, including over the scene next to the scene's ghost: a double picture. Before this commit the palette drag showed the element's icon, and the copy-drag had a non-null (transparent) pixmap, so no default marker appeared. Windows (cursor only when the pixmap is null) and X11/QBasicDrag (empty icon window) are not affected.
- **Evidence:** ~/Qt/6.9.3/Src/qtbase/src/plugins/platforms/cocoa/qcocoadrag.mm:236-290: QCocoaDrag::dragPixmap starts from `QPixmap pm = drag->pixmap();` and builds a text picture only for `data->hasText() || data->hasUrls()`, then `if (pm.isNull()) pm = defaultPixmap();`. ~/Qt/6.9.3/Src/qtbase/src/gui/kernel/qplatformdrag.cpp:153-173: the `default_pm` XPM is "13 9 3 1". d9a8257eb removed `drag->setPixmap(pixmap()); drag->setHotSpot(offset);` from ElementLabel and `drag->setPixmap(QPixmap::fromImage(image));` from ClipboardManager. The MIME data carries only the custom formats MimeType::DragDrop / MimeType::CloneDrag. Read on the 6.9.3 source only: no 6.12 Cocoa source is installed locally. Settle it with a palette drag on macOS with Qt 6.12.0.
- **At the tip:** 05-semantics:App/Element/ElementLabel.cpp:142-145 and ClipboardManager.cpp:299-301 still set no pixmap.
- **Fix:** Give each QDrag an explicit 1x1 fully transparent pixmap (QPixmap(1,1) filled with Qt::transparent) so no platform substitutes its default. The affected Wayland compositors show no icon anyway, so this changes nothing there. Note it next to the existing 'QDrag is given no picture' comments.
- **Verifier:** In ~/Qt/6.9.3/Src/qtbase/src/plugins/platforms/cocoa/qcocoadrag.mm:236-290, QCocoaDrag::dragPixmap starts from drag->pixmap(). It falls back to an image only for hasImage(), and to a text picture only for hasText()/hasUrls(), then does `if (pm.isNull()) pm = defaultPixmap();`. It is called at :115 and :176 with hotSpot = m_drag->hotSpot(), which defaults to (0,0). qplatformdrag.cpp:153-173 defines default_pm as the 13x9 dotted XPM. d9a8257eb removed `drag->setPixmap(pixmap()); drag->setHotSpot(offset);` from ElementLabel and `drag->setPixmap(QPixmap::fromImage(image));` from cloneDrag (diff lines 46-47, 145-148). The old clone pixmap was non-null even though it was transparent. Both drags now carry only the custom MIME formats, so on macOS the default marker is used. This is verified on Qt 6.9.3, which is inside the supported range (floor 6.8). No 6.12 Cocoa source is installed (~/Qt/6.12.0 holds only gcc_64), so whether 6.12 still does this is unverified; a palette drag on macOS with 6.12.0 would settle it. Tip: 05-semantics ElementLabel.cpp:142-145 and ClipboardManager.cpp:299-301 still set no pixmap.
- **Corrected fix:** Give each QDrag an explicit 1x1 pixmap filled with Qt::transparent, so no platform substitutes its default, and say so in the existing 'QDrag is given no picture' comments. On the affected Wayland compositors the icon is ignored anyway.

### HIST-2 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:56`
- **Quote:** - 2026-12-10: Every branch rewritten (plan 1's ledger, 2026-12-10): this plan and its ledger named after the branch,
    `02b`, from the commit that made them; the rendering baseline's repeated rows gone; every hash cited re-mapped in
    every commit and message.
- **Problem:** The restack records were not re-mapped consistently by the rewrite, so the log line's claim is false. Three problems remain in the history:
  (a) b060c198a, "record the Qt ceiling rebased onto plan 1's rendering baseline, the hashes re-mapped", is an empty commit. It re-maps nothing and has no log line, while its earlier copies (69ad716ea, 59d41bbcd) each changed 36 ledger lines.
  (b) 9f9c8ad11 ("rebased onto the Qt floor's new hashes, the hashes re-mapped") and c0fd7ea75 re-map every code commit's hash to objects that do not exist in the repository, although the real commits are ancestors of both records. 94ddcf7d8 then maps them back.
  (c) Three commits cite an older copy of a commit that is their own ancestor: 3a8d9bc62 and a69fc610b cite `77637a868`, a copy of eb128ee8d (the parent of 3a8d9bc62), until 2f6eb8df0; 2ef494e2b cites `69ad716ea`, a copy of its parent b060c198a.
- **Evidence:** `git show --stat b060c198a` prints no files. `git show --stat 59d41bbcd` -> ".claude/LEDGER_qt_ceiling.md | 36 ++++----".
  `git show 9f9c8ad11` changes QC.1 `d9a8257eb`->`d1f64a608`, QC.2 `1295a5fe6`->`d749c2dc0`, QC.2a `102a27e60`->`9b9ddcda3`, QC.4 `f26ea788c`->`ddf2ce25f`, QC.4a `3d66e2c28`->`0b1a7ffbc`, QC.2c `f28065cf2`->`0af62cce7`, QC.2d `eb128ee8d`->`592741f7d`. `git cat-file -e` fails for each new hash ("Not a valid object name"). c0fd7ea75 maps them on to other missing objects (030facb30, 33080d672, 495f03be4, 87b75a129, c86b063d9, e2bf182be, f9511f84c).
  `git show 3a8d9bc62` adds "| doing | `77637a868` |"; `git log -1 --format=%s 77637a868` -> "test: the undo-of-a-paste growth test reports its times on every run", which is off the branch.
- **At the tip:** At 02b-qt-ceiling the code-commit hashes are correct again (fixed in-branch by 2f6eb8df0 and 94ddcf7d8). The intermediate commits stay in 05-semantics' history, and the false log line is unchanged at the tip.
- **Fix:** Re-run the rewrite's hash map over every commit's ledger, so that each restack record either re-maps to the current, on-branch hashes or is dropped. Drop the empty commit b060c198a, or give it the change its subject claims, and move the RENDERING_BASELINE row's citation to its replacement. Otherwise, correct the 2026-12-10 log line.
- **Verifier:** (a) `git show --stat b060c198a` lists no files, while its earlier copies 59d41bbcd and 69ad716ea each change LEDGER_qt_ceiling.md by 18 insertions and 18 deletions. The emptiness follows from the rewrite already re-mapping the parent 259d452ae's ledger. The earlier copies had no log line for that rebase either, so the missing log line is not new. Even so, the commit is empty, its subject claims a re-mapping, and RENDERING_BASELINE.md cites it. (b) `git show 9f9c8ad11` changes QC.1 d9a8257eb->d1f64a608, QC.2 1295a5fe6->d749c2dc0, QC.2a 102a27e60->9b9ddcda3, QC.2d eb128ee8d->592741f7d, QC.2c f28065cf2->0af62cce7, QC.4 f26ea788c->ddf2ce25f and QC.4a 3d66e2c28->0b1a7ffbc. `git cat-file -e <h>^{commit}` fails for all seven, and for c0fd7ea75's 030facb30, 33080d672, 495f03be4, 87b75a129, c86b063d9, e2bf182be and f9511f84c. The real commits are ancestors of 9f9c8ad11. (c) 3a8d9bc62's parent is eb128ee8d, but it adds "| doing | `77637a868` |". 77637a868 is off-branch, has the older one-test subject, and is still cited in a69fc610b until 2f6eb8df0 changes it to `eb128ee8d`. 2ef494e2b's parent is b060c198a, but its ledger cites `69ad716ea`. So the 2026-12-10 log line ("every hash cited re-mapped in every commit and message") is false for these commits. At the tip, every cited change hash except QC.5's (HIST-1) is an ancestor, and the remaining off-branch hashes are CI-run or probe citations.

### HIST-4 (confirmed; low; doc; at the tip: live)

- **Where:** `CMakeLists.txt:86`
- **Quote:** add_compile_options(/W4 /WX /external:W0 /wd4702 /permissive-)
- **Problem:** Two fixes folded in after CI failures are missing from the messages of the commits that now hold them. 1295a5fe6 ("build: use Qt 6.12.0") adds MSVC's `/wd4702` and the CLAUDE.md C4702 bullet (CLAUDE.md:121-123), but its message describes only version bumps, aqtinstall, Emscripten, libqwayland, the qUncompress warning and comments; it says nothing of turning off an MSVC warning project-wide. 3d66e2c28 ("fix: a zoom keeps the point it pivots on still") adds the CLAUDE.md bullet on GCC 13.3's `-Wrange-loop-construct` (CLAUDE.md:118-120), which its message does not mention. A reader of either message would not know that a project-wide warning was disabled or that a build rule was documented.
- **Evidence:** `git show -s --format=%B 1295a5fe6`: there is no mention of C4702, /wd4702 or MSVC. `git show 1295a5fe6 -- CMakeLists.txt CLAUDE.md` adds `/wd4702` and "- MSVC's C4702 (unreachable code) comes from its code generator...". `git show -s --format=%B 3d66e2c28`: there is no mention of CLAUDE.md or range-loop. `git show 3d66e2c28 -- CLAUDE.md` adds "- CI's Ubuntu 24.04 GCC 13.3 raises `-Wrange-loop-construct`...". Ledger log 2026-10-29: "MSVC's C4702 ... (QC.2) and GCC 13.3's range-loop copy (QC.4a) folded into their commits".
- **At the tip:** Both commits are ancestors of 05-semantics with unchanged messages.
- **Fix:** Add a sentence to each message. In 1295a5fe6: MSVC raises C4702 from Qt 6.12's qnumeric.h through its code generator, which /external:W0 does not reach, so the build disables it, as CLAUDE.md notes. In 3d66e2c28: the test's loop binds its pairs by reference for GCC 13.3, which CLAUDE.md records.
- **Verifier:** `git show -s --format=%B 1295a5fe6` covers the version bump, aqtinstall, Emscripten, libqwayland, the qUncompress warning and the comments. It never mentions C4702, /wd4702 or MSVC. Yet the commit's diff adds `add_compile_options(/W4 /WX /external:W0 /wd4702 /permissive-)` (02b-qt-ceiling:CMakeLists.txt:86) with its comment, plus the CLAUDE.md C4702 bullet (CLAUDE.md:121). `git show 3d66e2c28 --stat` includes CLAUDE.md with 3 lines added: the GCC 13.3 `-Wrange-loop-construct` bullet (CLAUDE.md:118). Its message does not mention it. The ledger's 2026-10-29 log records both as folded into these commits. Both commits are ancestors of 05-semantics with unchanged messages. Severity is low: the ledger and CLAUDE.md record both changes, only the commit messages do not.

### HIST-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** passed on the next two: QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e: Build 40878535524,
- **Problem:** 71cda4843 meant to replace QC.2's "Waiting on CI" with the CI result, but appended the result instead, which leaves the garbled "Waiting on CI CI green" in a row marked done. QC.2d's notes (line 20) are also missing a sentence break where a69fc610b and 2f6eb8df0 joined two notes: "the paste 1.54 and 11.5 Probed four times on CI".
- **Evidence:** `git show 71cda4843`: the QC.2 row goes from "...QC.2d. Waiting on CI |" to "...QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e: ...". `git show 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md | grep -n '11.5 Probed'` -> line 20.
- **At the tip:** Both strings are present in 05-semantics:.claude/LEDGER_02b_qt_ceiling.md.
- **Fix:** Line 17: "... QC.2d. CI green at `10ea721bb`, after QC.2d and QC.2e: ...". Line 20: "... the paste 1.54 and 11.5. Probed four times on CI ...". Fold into 71cda4843 and 2f6eb8df0.
- **Verifier:** `git show 71cda4843` changes the end of the QC.2 row from "...QC.2d. Waiting on CI |" to "...QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e: Build 40878535524, ...", in a row marked done. For QC.2d, a69fc610b's row ends at "the paste 1.54 and 11.5 |", and 2f6eb8df0 appends " Probed four times on CI (..." without a period. That leaves "11.5 Probed" at 02b-qt-ceiling ledger line 20. So 2f6eb8df0 alone made the join, not a69fc610b. Both strings are present at 05-semantics.
- **Corrected fix:** Line 17: "... and passed on the next two: QC.2d. CI green at `10ea721bb`, ..." (fold into 71cda4843). Line 20: "... the paste 1.54 and 11.5. Probed four times on CI ..." (fold into 2f6eb8df0, the commit that made the join).

### HIST-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_02b_qt_ceiling.md:94`
- **Quote:** | QC.3 | Issue #367's resolution: what the issue is told, the user's to post (§5) | after 2 |
- **Problem:** The plan's step QC.3 points to §5, which is "Decisions" (QC.D1-QC.D4). The open question on issue #367 and the posts to QTBUG-142809 and Launchpad is in §6 ("Claims to check and open questions"). The ledger's QC.3 row cites §6, so the plan and the ledger disagree.
- **Evidence:** PLAN_02b_qt_ceiling.md at 02b-qt-ceiling: line 96 "## 5. Decisions", line 114 "## 6. Claims to check and open questions", line 123 "- **Issue #367:** whether to close it once the ghost has landed, and what to post on it and on QTBUG-142809 and Launchpad". Ledger: "| QC.3 | Issue #367's resolution, and whether to post on QTBUG-142809 and Launchpad (§6) | dropped |".
- **At the tip:** 05-semantics:.claude/PLAN_02b_qt_ceiling.md:94 still reads (§5).
- **Fix:** Change the plan's QC.3 row to cite §6, in the commit that wrote the plan.
- **Verifier:** 02b-qt-ceiling:.claude/PLAN_02b_qt_ceiling.md:94 reads "| QC.3 | Issue #367's resolution: what the issue is told, the user's to post (§5) | after 2 |". §5 (line 96) is "Decisions": QC.D1 to QC.D4 cover the plan split, the scene's drag picture, Qt 6.12.0 and aqtinstall, and none is about issue #367. The open question is in §6, line 123. The ledger's QC.3 row cites §6. The plan was written with this reference in 15b58a821 (§6 was then at line 108), so it was wrong from the start. 05-semantics line 94 is unchanged. QC.3 itself is dropped, but this finding is about the plan's cross-reference, not the dropped step, so it stands as a small doc fix.
- **Corrected fix:** Change (§5) to (§6) in the plan's QC.3 row, in 15b58a821, the commit that wrote the plan, and in its successors.

### LOADER-3 (confirmed; low; build-ci; at the tip: live)

- **Where:** `Packaging/AUR/PKGBUILD:9`
- **Quote:** depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')
- **Problem:** From 102a27e60 on, wiredpanda links the system zlib directly on Linux (find_package(ZLIB REQUIRED), ZLIB::ZLIB linked into wiredpanda_lib), so the binary needs libz.so.1 itself. The AUR package, which aur-publish.yml publishes on every release, still lists only Qt in depends. zlib is satisfied only through qt6-base, and namcap reports a directly linked library missing from depends. Arch's packaging guidelines ask for every direct dependency to be listed.
- **Evidence:** 02b-qt-ceiling:CMakeLists.txt:302-303: `find_package(ZLIB REQUIRED)` and `set(WIREDPANDA_ZLIB ZLIB::ZLIB)`; :448: `target_link_libraries(wiredpanda_lib PRIVATE $<LINK_ONLY:${WIREDPANDA_ZLIB}>)`.
  02b-qt-ceiling:Packaging/AUR/PKGBUILD:9 lists no zlib; .github/workflows/aur-publish.yml renders and publishes that PKGBUILD on `release: published`.
  `git log --oneline 02b-qt-ceiling..05-semantics -- Packaging/AUR/PKGBUILD` is empty.
- **At the tip:** The PKGBUILD has no change after 02b-qt-ceiling.
- **Fix:** Add 'zlib' to depends in Packaging/AUR/PKGBUILD: `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg' 'zlib')`.
- **Verifier:** Re-read at 02b-qt-ceiling:
  - CMakeLists.txt:302-303 take `find_package(ZLIB REQUIRED)` and `set(WIREDPANDA_ZLIB ZLIB::ZLIB)` on every platform but Windows and WASM, so this applies on Arch.
  - :441 makes wiredpanda_lib STATIC, and :448 links `$<LINK_ONLY:${WIREDPANDA_ZLIB}>`. That LINK_ONLY dependency carries through to the executables, and inflateInit/inflate are actually called, so libz.so.1 becomes a direct NEEDED entry even under --as-needed.
  - Packaging/AUR/PKGBUILD:9 is `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')`, and its build() builds from source with `cmake --preset release`. zlib is therefore satisfied only through qt6-base.
  - The ledger has no AUR or PKGBUILD row (grep of LEDGER/PLAN_02b_qt_ceiling.md finds none). The QC.2a row names zlib1g-dev for the Debian/Ubuntu recipes only.

  The Arch-guideline and namcap claims (a direct dependency must be listed; namcap warns 'implicitly satisfied') come from Arch's documentation and could not be checked offline here. The code facts stand on their own.

  Tip: `git log 02b-qt-ceiling..05-semantics -- Packaging/AUR/PKGBUILD` lists no commit, and 05-semantics:Packaging/AUR/PKGBUILD still has the same depends line.
- **Corrected fix:** `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg' 'zlib')`. Arch's zlib package ships the headers too, so no makedepends change is needed.

### PLAN-3 (confirmed; low; incomplete; at the tip: live)

- **Where:** `.claude/PLAN_02b_qt_ceiling.md:131`
- **Quote:** | Qt 6.12.0, a `.0` release, carries regressions | Its suite runs on every CI platform before the plan lands; 6.12.1 is taken when it ships |
- **Problem:** Two commitments the plan leaves open have no ledger row, which the rules require: §7's 'take 6.12.1 when it ships' and QC.D4's 'When a release carries the fix, CI goes back to a release' (plan line 110-111). Nothing tracks either, so CI stays pinned to an unreleased aqtinstall commit and to 6.12.0 with no reminder.
- **Evidence:** PLAN_rules.md §2 'Nothing in prose only. An open item, a user choice or an unchecked claim written anywhere gets a ledger row in the same change'. The ledger's rows are QC.1-QC.5, none about 6.12.1 or aqtinstall's release. git grep -n '6\.12\.1' 05-semantics -- .claude .github matches only PLAN_02b_qt_ceiling.md:131. The aqtinstall pin appears only in QC.D4 and the workflows (076e1659807d0b362a3ed684d54c2e9c775eb9c7 in every install-qt-action step).
- **Fix:** Add ledger rows, e.g. 'QC.2f: CI back on an aqtinstall release once one reads Qt 6.11+ Windows x64' and 'QC.2g: Qt 6.12.1 when it ships'. Mark each blocked on its upstream release, with a log line.
- **Verifier:** Both commitments are in prose only. PLAN_02b_qt_ceiling.md:131 says '6.12.1 is taken when it ships', and :110-111 says 'When a release carries the fix, CI goes back to a release'. `git grep -n -E '6\.12\.1|aqtinstall' 05-semantics -- .claude` finds no ledger row for either. The only ledger hits are QC.2's notes and log line 34, which mention the pinned master and no follow-up. The aqtinstall commit 076e1659807d is pinned in 11 places under .github at the tip. PLAN_rules.md §2 ('Nothing in prose only... an open item... gets a ledger row in the same change') and §3 lines 102-104 require a row. The ledger already keeps a blocked row (QC.2b) on a landed plan, so blocked rows on the upstream releases fit its current practice. Whatever PLAN-1's ruling decides about landing applies to these rows too.

### PLAN-4 (confirmed; low; incomplete; at the tip: live)

- **Where:** `.claude/PLAN_rules.md:132`
- **Quote:** The push runs CI, which covers Qt 6.8 and 6.9, the
- **Problem:** The ceiling's rule is that every place naming the Qt the project uses changes in one commit. Yet the shared rules still say CI covers Qt 6.9. Since 1295a5fe6, the build matrix is 6.8.3 and 6.12.0 and nothing builds 6.9. Plan §1.3's inventory left this file out.
- **Evidence:** git show 02b-qt-ceiling:.github/workflows/build.yml:57 `qt: [6.8.3, 6.12.0]`; git grep -n 'Qt 6.8 and 6\.' 05-semantics -- .claude/PLAN_rules.md -> line 132 unchanged. Plan line 16-17: "the Qt the project uses is one number, so every place that names it changes in one commit".
- **Fix:** Change to 'which covers Qt 6.8 and 6.12'. Since 6.12 is the ceiling's, the fix belongs in 1295a5fe6 or in the ceiling's own docs commit.
- **Verifier:** At both 02b-qt-ceiling and 05-semantics, PLAN_rules.md:132 reads 'The push runs CI, which covers Qt 6.8 and 6.9, the'. build.yml:57 at 02b is `qt: [6.8.3, 6.12.0]`, and every 6.9.3 entry moved to 6.12.0 (lines 60-65, 151). `git log -S` puts the sentence in ee4b01fd1 (2026-11-01), an ancestor of 02a-qt-floor. At that point in the stack '6.9' was true, so the ceiling, which changes CI's Qt, should update it. Plan line 16-17 says every place that names the Qt the project uses changes in one commit. `git diff 02b-qt-ceiling 05-semantics -- .claude/PLAN_rules.md` leaves line 132 unchanged.
- **Corrected fix:** Fold into 1295a5fe6 (QC.2): change line 132 to 'which covers Qt 6.8 and 6.12'. Then restack the later branches.

### PLAN-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:26`
- **Quote:** Measured 2026-10-31 at `59d41bbcd`, after plan 1's P1.40 put the baseline in
- **Problem:** The ledger and RENDERING_BASELINE.md disagree on the commit the baseline was measured at. The ledger (QC.5 notes and the 2026-10-31 log line) cites 59d41bbcd, which is on no branch. It is the pre-rewrite copy of b060c198a: same subject, same author and commit dates. RENDERING_BASELINE.md's 02b row cites b060c198a. Every restack up to 94ddcf7d8 re-mapped this hash as a change hash (69ad716ea -> 97703ffb3 -> 9b9dcdccf -> 6b501130d -> 302195da9 -> 59d41bbcd). The 2026-12-10 rewrite, whose log line says 'every hash cited re-mapped in every commit and message', missed it.
- **Evidence:** git branch -a --contains 59d41bbcd -> (nothing); git log -1 --format='%ad %cd %s' 59d41bbcd and b060c198a both give 'Sat Oct 31 20:40:19 2026 / Mon Nov 2 14:59:13 2026 docs: record the Qt ceiling rebased onto plan 1's rendering baseline, the hashes re-mapped'. git show 02b-qt-ceiling:.claude/RENDERING_BASELINE.md:15 `| 02b | `b060c198a` | 6.12.0 |`. git show 37f492047/606abeeff/9f9c8ad11/c0fd7ea75/94ddcf7d8 -- .claude/LEDGER_02b_qt_ceiling.md each rewrite the QC.5 hash. Ledger log line 54 also cites `59d41bbcd`.
- **Fix:** Replace 59d41bbcd with b060c198a in QC.5's notes and the 2026-10-31 log line. App/, Scripts/ and CMakeLists.txt do not differ between b060c198a and the tip (git diff --stat b060c198a 02b-qt-ceiling -- App Scripts CMakeLists.txt is empty).
- **Verifier:** `git branch -a --contains 59d41bbcd` prints nothing. 59d41bbcd and b060c198a share author date 2026-10-31 20:40:19, commit date 2026-11-02 14:59:13, and subject ('docs: record the Qt ceiling rebased onto plan 1's rendering baseline, the hashes re-mapped'). b060c198a is an ancestor of both 02b-qt-ceiling and 05-semantics. RENDERING_BASELINE.md:15 at 02b cites `b060c198a`, while ledger line 26 (QC.5) and log line 54 cite `59d41bbcd`. The hash was handled as a change hash: each 2026-11-02 restack rewrote it (37f492047: 69ad716ea->97703ffb3; 606abeeff ->9b9dcdccf; 9f9c8ad11 ->6b501130d; c0fd7ea75 ->302195da9; 94ddcf7d8 ->59d41bbcd). It is not a CI-run or backup citation, since its commit date (11-02) is after the measurement (10-31). The 2026-12-10 rewrite (log line 56-58, 'every hash cited re-mapped') missed it. Ledger and baseline files are identical at the tip.
- **Corrected fix:** In LEDGER_02b_qt_ceiling.md, replace `59d41bbcd` with `b060c198a` in QC.5's notes (line 26) and in the 2026-10-31 log line (54).

### PLAN-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** macOS's `TestScene::testUndoOfAPasteGrowsLinearly` failed once on this commit's push, growth 6.2 against its 5.0 bound, and passed on the next two: QC.2d. Waiting on CI CI green at `10ea721bb`
- **Problem:** Two notes still carry leftover text from appended updates. QC.2 has a stale 'Waiting on CI' fused onto its resolution ('Waiting on CI CI green at'), so the done row still reads as waiting. QC.2d (line 20) runs a superseded sentence into the next one with no stop: 'the paste 1.54 and 11.5 Probed four times on CI'.
- **Evidence:** git show 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md line 17 (quoted) and line 20: "Here the redo as the yardstick reads 1.82 and the control 13.6, the paste 1.54 and 11.5 Probed four times on CI (Builds 40867904558, ...)".
- **Fix:** Delete 'Waiting on CI' in QC.2, and in QC.2d end the earlier sentence with a full stop or remove it.
- **Verifier:** Both quotes are exact in 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md. Line 17 reads '...passed on the next two: QC.2d. Waiting on CI CI green at `10ea721bb`, after QC.2d and QC.2e: ...'. Line 20 reads '...Here the redo as the yardstick reads 1.82 and the control 13.6, the paste 1.54 and 11.5 Probed four times on CI (Builds 40867904558, ...'. The first is a leftover status phrase fused onto the resolution, the second a run-on sentence left over from an append. The ledger is unchanged at 05-semantics.

### TESTS-2 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/Commands.cpp:90`
- **Quote:** QList<QGraphicsItem *> connections;
- **Problem:** QC.2d's fold of P2.60 says every set and list in loadList() is now sized up front, and the comment above it says "Each is sized for the items up front". The `connections` list is never reserved: it grows by reallocation and is then appended into `elements` (line 125). When `items` holds only selected element bodies, as a delete of the selection does, that append also grows `elements` past its reserved items.size(). This is the reallocate-and-fault-in cost the comment says sizing avoids on macOS.
- **Evidence:** 02b-qt-ceiling:App/Scene/Commands.cpp:68-70: "Each list keeps its items' first-seen order; its set answers membership ... Each is sized for the items up front: a large block reallocated as it grows is a fresh one to fault in on every call, which on macOS costs more than the list's walk". Only lines 72 (`listed.reserve`) and 76 (`elements.reserve`) reserve; line 90 declares `connections` with no reserve, and line 125 is `elements.append(connections);`. The P2.60 row and the QC.2d row both say "Its set and lists now sized for the items, folded into the fix (`8fee08df8`)". The test passes scene->items(), which includes the ports, so its reserve covers this case and the test does not show the gap.
- **At the tip:** At 05-semantics the comment is at Commands.cpp:71 and `QList<QGraphicsItem *> connections;` at :92, still unreserved.
- **Fix:** Reserve `connections` (for example to items.size()) and reserve `elements` for elements plus connections before the append. Or make the comment and the two rows say that only the set and the element list are sized.
- **Verifier:** 02b-qt-ceiling:App/Scene/Commands.cpp:68-70 says 'Each list keeps its items' first-seen order ... Each is sized for the items up front'. Only `listed.reserve(items.size())` (:72) and `elements.reserve(items.size())` (:76) exist. `QList<QGraphicsItem *> connections;` (:90) is never reserved, and `elements.append(connections);` (:125) then grows `elements` past its reserve. The same gap exists in 8fee08df8's message ('Each set and list is sized for the items up front'), in QC.2d's row ('Its set and lists now sized for the items'), and in the 2026-10-29 log line ('`loadList()` sizes its set and lists'). The reviewer is also right that the test hides this: TestCommands passes scene->items(), which includes the ports, so items.size() is about 4n and covers elements plus wires. The gap is wider than reported, though. When `items` holds only element bodies, as a delete of the selection does, the `listed` set also outgrows its reserve: it holds the elements plus their wires, so it rehashes. At 05-semantics the code is unchanged (comment at :71, `connections` at :92). No later commit fixes it.
- **Corrected fix:** Size all three for what they will hold. Reserve `connections` (items.size() is a reasonable estimate). Reserve `listed` for elements plus their wires, either after the element pass or as a generous estimate. Reserve `elements` for elements.size() + connections.size() before the append. Or reword the comment, 8fee08df8's message and the QC.2d/P2.60 rows to say only the set and the element list are pre-sized. Whichever is chosen, the test should then also run loadList() over element bodies only, not scene->items(), so that it exercises the sizing it claims.

### TESTS-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:20`
- **Quote:** macOS failed P2.59's test once on Qt 6.12.0, growth 6.2 against its bound of 5.0, between a linear undo's 0.9 to 1.7 and the defect's 10, and passed on the next two pushes; on a later push P2.60's test failed there, 5.1 against its 4.0.
- **Problem:** eb128ee8d's message, and its code logging both tests, cite P2.60's macOS failure (5.1 against 4.0). The ledger records that failure only four commits later, at 2f6eb8df0, and the commit's own record (3a8d9bc62) says only one test logs. Under the project's AU.34 standard (records in commits that predate what they describe), this commit was rewritten to include a finding it predates.
- **Evidence:** `for c in eb128ee8d 3a8d9bc62 a69fc610b 2f6eb8df0; do git show $c:.claude/LEDGER_02b_qt_ceiling.md | grep -c "5.1 against its 4.0"; done` gives 0 0 0 1. The ledger log at 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md:44: "QC.2d doing (`eb128ee8d`): Linux alike on 6.12.0 and 6.9.3; the test logs its times, macOS's spread next." ("the test", singular), while line 48 says "both tests log their times (`eb128ee8d`)". QC.2d's row says P2.60's failure was found by "The second probe", not on "a later push".
- **At the tip:** The commits are ancestors of 05-semantics, unchanged.
- **Fix:** Either split eb128ee8d (P2.59's log line with QC.2d doing, then P2.60's log line in the commit that records the probe's finding), or reword its message to log both tests without citing the later failure. Make the log line at :44 agree with the commit.
- **Verifier:** I re-ran the check: `git show <c>:.claude/LEDGER_02b_qt_ceiling.md | grep -c '5.1 against its 4.0'` gives 0 for eb128ee8d, 3a8d9bc62 and a69fc610b, and 1 for 2f6eb8df0. eb128ee8d's message cites 'on a later push P2.60's test failed there, 5.1 against its 4.0', and its diff adds the log lines to both TestCommands.cpp and TestScene.cpp. Its record, 3a8d9bc62, adds the log line 'QC.2d doing (`eb128ee8d`): ... the test logs its times' (singular; still at 02b's ledger :44). The P2.60 macOS failure appears first in 2f6eb8df0 ('The second probe found P2.60's test failing macOS 26, 5.1 against its 4.0'), which also says 'both tests log their times (`eb128ee8d`)'. The commit also uses TestUtils::ThreadCpuTimer::unit() from P2.97 (2026-10-30), showing it was rewritten by later folds. This is the AU.34 pattern: a commit that predates the finding it describes, and a record that no longer matches the commit. Both commits are ancestors of 05-semantics and are unchanged.
- **Corrected fix:** Restore the order. eb128ee8d logs P2.59's test only, and its message cites only the 6.2 macOS failure. P2.60's log line, and the 5.1 against 4.0 citation, fold into the commit that QC.2d's done record (2f6eb8df0) names, or into 8fee08df8 with the sizing. Alternatively, keep both log lines in eb128ee8d with the message reworded so it does not cite the later failure, and change 3a8d9bc62's log line to 'both tests log their times'.

### TESTS-6 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Commands/TestCommands.cpp:1958`
- **Quote:** that ratio grows 7 to 15 times on the old code and 0.5 to 0.75 on the new, against a bound of 4. At 8,000 elements CI's runners measured the new code at up to 2.1, past the old code's 2.4 measured here.
- **Problem:** The quote is from the messages of the commits QC.2d folded into (8fee08df8 for P2.60, 0b08731c7 for P2.59). Each message gives two different ranges for the same quantity and does not say which clock the first one used: wall-clock figures from before P2.97 stand next to the CPU-time figures that the tests' comments state. 8fee08df8 says the new code read "7 to 15"/"0.5 to 0.75", then "0.8 to 1.05 on the new code, 11 to 25 on the old". 0b08731c7 says "0.9 to 1.7"/"8 to 11 times here", then "0.9 to 1.45 ... 10 to 15". 8fee08df8's "up to 2.1, past the old code's 2.4" is wrong on its face, since 2.1 is below 2.4.
- **Evidence:** `git show -s 8fee08df8` and `git show -s 0b08731c7`, read in full. The tests' comments at 02b-qt-ceiling:Tests/Unit/Commands/TestCommands.cpp:1958-1959 ("0.8 to 1.05 for a linear loadList() and 11 to 25 for a quadratic one") and Tests/Unit/Scene/TestScene.cpp:2055-2056 ("0.9 to 1.45 for a linear undo ... and 10 to 15") match only the second figure in each message. P2.60's row puts CI's readings at 1.90, 1.66 and 2.09 against master's 2.22-2.48.
- **At the tip:** Both commits are in 05-semantics's history, unchanged.
- **Fix:** When plan 2's history is next rewritten, label the first figures as wall-clock (before P2.97) or drop them, keep the CPU-time ranges the comments give, and fix "past the old code's 2.4" (for example "near").
- **Verifier:** I read both messages in full (`git show -s 8fee08df8`, `git show -s 0b08731c7`; both are ancestors of 02b-qt-ceiling and 05-semantics). 8fee08df8 gives the eight-copies ratio twice for the same setup: '7 to 15 times on the old code and 0.5 to 0.75 on the new', then 'In CPU time with eight copies at once: 0.8 to 1.05 on the new code, 11 to 25 on the old'. It also says 'At 8,000 elements CI's runners measured the new code at up to 2.1, past the old code's 2.4 measured here'. P2.60's row (LEDGER_02_master_fixes.md:87) gives CI's 1.90/1.66/2.09 against master's 2.22-2.48, so 2.1 is below 2.4 and 'past' is wrong. 0b08731c7 likewise gives '0.9 to 1.7 ... 8 to 11 times here' and later 'In CPU time ...: 0.9 to 1.45 ... 10 to 15'. The comments in the tests (TestCommands.cpp:1958-1959, TestScene.cpp:2055-2056) match only the CPU-time figures. These are plan 2's commits, folded by QC.2d and P2.97, so the fix belongs on 02-master-fixes, with the later branches rebased.
- **Corrected fix:** On 02-master-fixes, label the first figures in each message as wall-clock (before P2.97) or drop them, keep the CPU-time ranges the comments give, and change 'past the old code's 2.4' to 'near the old code's 2.2 to 2.5 measured here'. Then rebase the stack and re-map the hashes.

### TESTS-7 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/README.md:290`
- **Quote:** - The leak of a command whose first `redo()` throws (plan 2b's EB.4):
- **Problem:** After the 2026-12-10 renaming, plan 2b is the Qt ceiling (PLAN_rules.md:21: "The Qt ceiling: Qt 6.12 | `PLAN_02b_qt_ceiling.md` | `02b-qt-ceiling`"). EB.4 is a row of the exception boundaries' ledger, LEDGER_02c_exception_boundaries.md:20. The README, and plan 2's ledger in the same words, name the wrong plan.
- **Evidence:** `git grep -n "plan 2b" 02b-qt-ceiling -- Tests/Fuzz/README.md` gives README.md:290. The same phrase is at .claude/LEDGER_02_master_fixes.md:105 (P2.78), :167 (AU.8), :220 and :439. EB.4 is defined at .claude/LEDGER_02c_exception_boundaries.md:20.
- **At the tip:** 05-semantics:Tests/Fuzz/README.md:290 and LEDGER_02_master_fixes.md :105/:167/:220/:439 still say "plan 2b's EB.4".
- **Fix:** Change "plan 2b's EB.4" to "plan 2c's EB.4" in the README and in plan 2's ledger, through the commit that wrote each.
- **Verifier:** 02b-qt-ceiling:Tests/Fuzz/README.md:290 reads '(plan 2b's EB.4)'. PLAN_rules.md maps plan 2b to `PLAN_02b_qt_ceiling.md` / `02b-qt-ceiling` and exception boundaries to `02c-exception-boundaries`. EB.4 is LEDGER_02c_exception_boundaries.md:20. The mapping was already the same before the 2026-12-10 rename (probe/qc2d-yardstick:.claude/PLAN_rules.md:21-22), so the citation was stale even then. Elsewhere plan 2's ledger already says 'plan 2c' for the EB rows (e.g. ':522 moved here from plan 2c (its EB.14)'). The reviewer missed one more instance: AU.34's row (LEDGER_02_master_fixes.md:193) twice says 'plan 2b's citation of §3.17' / 'plan 2b's commit cites §3.17'. §3.17 is plan 2's P2.50, which PLAN_02c_exception_boundaries.md:10,37 cites, so that is plan 2c too. All six instances are unchanged at 05-semantics: README:290 and the ledger's :105, :167, :193, :220 and :439. No commit between 02b and 05-semantics touches them in a way that fixes this.
- **Corrected fix:** Change 'plan 2b' to 'plan 2c' in Tests/Fuzz/README.md:290 and in LEDGER_02_master_fixes.md :105, :167, :193 (both occurrences), :220 and :439. Make each change in the commit that wrote it, as the 2026-12-10 rewrite did for the other renames.

### VIEW-3 (confirmed; low; incomplete; at the tip: live)

- **Where:** `App/Scene/GraphicsView.cpp:276`, commit `3d66e2c28`
- **Quote:** resetTransform();
      const double scaleFactor = std::pow(1.25, level);
      scale(scaleFactor, scaleFactor);
      m_zoomLevel = level;
      centerOn(target.center());

      sentryBreadcrumb("ui", QStringLiteral("Zoom to fit: level %1").arg(m_zoomLevel));
      emit zoomChanged();
- **Problem:** Zoom to fit still has the defect QC.4a fixed for the other zooms: it scales and calls centerOn() against the old scene rect, and only then does zoomChanged let resizeScene() grow it. Where the fitted scale shows more than the rect in one dimension, Qt centres the rect instead of the target. resizeScene() then keeps that corner, so the fitted circuit or selection lands off-centre. It stays visible, but not centred as the code intends.

  Worked case: a 800x600 viewport, an InputSwitch at (0,0) and an Led at (2000,0), after one resizeScene(). The rect becomes (-256,-256)-(2304,768), and fit picks level -5 (s=0.32768). The rect is then 335 px tall against 600, so Qt centres it at y=256 instead of the target's y=32: the circuit sits about 73 px above the viewport's centre.

  3d66e2c28's message lists every zoom except fit ("a wheel notch, the buttons and keys, the reset"). The golden's fit row cannot catch this, because the zoom-out sweep before it leaves a huge rect.
- **Evidence:** GraphicsView.cpp:268-279 at 02b-qt-ceiling: fitInView, resetTransform, scale, centerOn, then emit zoomChanged.
  Workspace.cpp:72: zoomChanged is connected to Scene::resizeScene.
  Qt 6.9.3 qgraphicsview.cpp:420-436: recalculateContentSize centres the rect (topIndent) and sets vbar->setRange(0,0) when it is shorter than the viewport.
  qgraphicsview.cpp:1897-1898: centerOn skips the vertical bar when topIndent != 0.
  Scene.cpp:869-871: resizeScene keeps the corner.
  Arithmetic: visible (-80,-60)-(720,540) ±100 united with the circuit (0,0)-(2064,64), quantized to 256, gives (-256,-256)-(2304,768). fitInView ratio 796/2096 = 0.380 gives floor(log_1.25 0.380) = -5. 1024 × 0.32768 = 335.5 < 600.
  Run to confirm: that setup in TestGraphicsView with layOutView, then zoomToFit(), then QVERIFY(QLineF(view->mapFromScene(target.center()), viewport centre).length() < 2). Expected to fail by about 73 px.
- **At the tip:** At 05-semantics, zoomToFit only changed how a selection's target is computed (4ec68fc80); the scale-then-centerOn order is unchanged.
- **Fix:** Grow the scene over the area the fitted view will show (Scene::growSceneOver with the target's centre ± viewport/scale/2) before setting the transform. Better: route the fit through zoomToLevel-style code (set the level's transform, then scroll the target's centre to the viewport's centre). Add a test that a fitted target is centred and break it once.
- **Verifier:** At 02b-qt-ceiling, GraphicsView.cpp:268-279 calls fitInView, then resetTransform() and scale(), then centerOn(target.center()) against the current scene rect, and only then emits zoomChanged, which runs resizeScene() (Workspace.cpp:72).

  In Qt 6.9.3, centerOn skips any axis that has an indent (qgraphicsview.cpp:1886-1898), and recalculateContentSize centres a rect that fits in the viewport (420-436). resizeScene() then keeps the corner (Scene.cpp:838-846), so the off-centre view stays.

  I redid the arithmetic: the rect is (-256,-256)-(2304,768); the fit ratio 796/2096 = 0.380 gives level -5 (s = 0.32768); the rect's scaled height is 335.5 against 600; the rect's centre y is 256 against the target's 32, an offset of (256-32) × 0.328 ≈ 73 px. The same thing happens without an indent when centerOn's value is clamped to the old range.

  3d66e2c28's message lists only the wheel, the buttons and keys, and the reset. The ledger does not record the fit as open. Unchanged at 05-semantics (GraphicsView.cpp:271-282).
- **Corrected fix:** Before setting the fitted transform, grow the scene over the area the fit will show: call Scene::growSceneOver() with target.center() ± viewport size / scale / 2. Then set the level's transform (setTransform(QTransform::fromScale(s, s))) and scroll so that target.center() lands at the viewport's centre, using the same drift correction and right-to-left sign as zoomToLevel(). Add a test that the fitted target is centred, both when the rect is shorter than the viewport and when the target sits at the rect's edge, and break the fix once.

### VIEW-5 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/SceneInteraction.cpp:217`, commit `f26ea788c`
- **Quote:** // Resize while m_draggingElement is still true, so this still takes
                  // resizeScene()'s expand-only branch like every other call during this
                  // gesture. Tightening here instead — after the flag is cleared below —
                  // would shrink the scene rect at the exact instant of mouse-up and jump
                  // the viewport to a different scroll position.
- **Problem:** Since f26ea788c, both branches of resizeScene() go through the corner-keeping code, and the tightened rect always holds the visible area plus 100. So tightening at mouse-up no longer jumps the viewport. The comment's stated constraint is no longer live, and it is the reason a reader would keep this ordering. The real reason to keep the expand-only branch here is different (see VIEW-1: the tightening branch reads a stale cache after a move).
- **Evidence:** Scene.cpp:849-872 at 02b-qt-ceiling: both the dragging and the non-dragging paths end in setSceneRectKeepingView(this, view, quantizeOutward(rect.united(visibleScene))). Scene.cpp:838-846 restores the corner's scene point. The comment is unchanged by f26ea788c (git show f26ea788c --stat does not list SceneInteraction.cpp).
- **At the tip:** 05-semantics SceneInteraction.cpp:215-219 is unchanged.
- **Fix:** Restate the comment as the constraint that is live now, or drop the jump rationale.
- **Verifier:** The comment's rationale is no longer true. SceneInteraction.cpp:215-219 at 02b-qt-ceiling says tightening at mouse-up "would shrink the scene rect at the exact instant of mouse-up and jump the viewport to a different scroll position." Since f26ea788c, both branches of resizeScene() end in setSceneRectKeepingView() (Scene.cpp:849-872, 838-846), which restores the corner's scene point. The tightened rect always holds the visible area ±100, so the needed scroll value is in range, and the rect stays larger than the viewport, so the bars do not toggle. f26ea788c did not touch SceneInteraction.cpp (its --stat confirms). The project's rule is that comments state live constraints. Unchanged at 05-semantics (SceneInteraction.cpp:215-219).
- **Corrected fix:** Restate the comment so it gives the reason that still holds. As things stand, the expand-only branch reads fresh item bounds, whereas the tightening branch would read the bounds cache that the move left stale (see VIEW-1). Alternatively, drop the jump rationale. Once VIEW-1 is fixed, either branch works at mouse-up.

### VIEW-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:25`, commit `93a8f1d36`
- **Quote:** the buttons and keys pivot on the viewport's centre, not Qt's stale last centre (their first steps had moved the centre to the scene's origin)
- **Problem:** The code makes buttons and keys pivot on the cursor while it is over the view, and on the viewport's centre only otherwise. The commit message says so ("the cursor while it is over the view, else the viewport's centre"), but the ledger row does not.
- **Evidence:** GraphicsView.cpp:207-214 at 02b-qt-ceiling: zoomPivot() returns viewport()->mapFromGlobal(QCursor::pos()) if underMouse(), else viewport()->rect().center(). zoomIn(), zoomOut() and resetZoom() (189-205) pass zoomPivot(). TestGraphicsView.cpp:404-407 drives the button path with WA_UnderMouse and the cursor at a corner.
- **At the tip:** Same text at 05-semantics:.claude/LEDGER_02b_qt_ceiling.md:25.
- **Fix:** Say "the buttons and keys pivot on the cursor while it is over the view, else the viewport's centre, not Qt's stale last centre".
- **Verifier:** The ledger contradicts the code and the commit message. LEDGER_02b_qt_ceiling.md:25 at 02b-qt-ceiling says "the buttons and keys pivot on the viewport's centre, not Qt's stale last centre". GraphicsView.cpp:207-214 (zoomPivot()) returns the cursor's viewport position while underMouse(), and the viewport's centre only otherwise; zoomIn(), zoomOut() and resetZoom() (189-205) all pass zoomPivot(). 3d66e2c28's message says "the cursor while it is over the view, else the viewport's centre", and the test drives the button path with WA_UnderMouse and the cursor at a corner (TestGraphicsView.cpp:404-407). The text was introduced in 93a8f1d36 (the count of matches is 1) and is identical at 05-semantics:.claude/LEDGER_02b_qt_ceiling.md:25.
- **Corrected fix:** Reword the row: "the buttons and keys pivot on the cursor while it is over the view, else on the viewport's centre, not on Qt's stale last centre".

### BUILD-1 (partly; medium; incomplete; at the tip: live)

- **Where:** `.github/workflows/wasm.yml:65`
- **Quote:** git clone --depth 1 --branch 5.0.5 https://github.com/emscripten-core/emsdk
- **Problem:** Two workflows that 1295a5fe6 changed for 6.12.0 have never run, and QC.2 is marked done with no row for that.
  - WebAssembly: the build jumped Emscripten 3.1.70 -> 5.0.5 (two major versions), moved to Qt 6.12.0 wasm_multithread through aqtinstall's master, and with 102a27e60 builds zlib 1.3.2 from source under Emscripten.
  - Release: Deploy installs `qtmultimedia qtimageformats debug_info` for win64_msvc2022_64 through aqtinstall's master, in the per-compiler Windows repository that QC.D4 says 3.3.0 cannot read. Build installs only the two modules, never `debug_info`.
  The ledger's runs for QC.2 are Build, Sanitizers, Lint and API docs only.
- **Evidence:** wasm.yml:6-9 triggers only on `push: branches: [wasm]`. deploy.yml:6-13 triggers on `release: published` or workflow_dispatch, and its line 138 is `modules: qtmultimedia qtimageformats debug_info`. LEDGER_02b_qt_ceiling.md:17 lists 'CI green at `10ea721bb`, after QC.2d and QC.2e: Build 40878535524, Sanitizers 40878535500, Lint 40878535545, API docs 40878535569', with no WASM or Deploy run. QC.D4 (PLAN:112) measured only that the commit 'installs `win64_msvc2022_64` with Qt Multimedia'. QC.2a's note says the from-source zlib was 'checked on Linux with its condition forced', not under Emscripten. PLAN_rules.md:69: 'An open item, a user choice or an unchecked claim written anywhere gets a ledger row in the same change'. Precedent: plan 1's P1.37 row records 'The release workflow runs only on a release, so no CI run exercises it'.
- **At the tip:** wasm.yml and deploy.yml are unchanged at 05-semantics apart from f780a8620, which does not touch them. No ledger row covers either run.
- **Fix:** Run both workflows once and record the runs in QC.2, or give each a ledger row that stays open until it runs:
  - WASM: push the tip to the `wasm` branch, or locally `source emsdk/emsdk_env.sh` (5.0.5), then `~/Qt/6.12.0/wasm_multithread/bin/qt-cmake -B build-wasm -G Ninja -DCMAKE_BUILD_TYPE=Release` and `cmake --build build-wasm --target wiredpanda`.
  - Deploy: `gh workflow run deploy.yml --ref 02b-qt-ceiling -f version=<x>` as a dry run.
- **Verifier:** The gap is real. At 02b-qt-ceiling, wasm.yml:6-9 runs only on `push: branches: [wasm]`, and deploy.yml:6-13 only on `release: published` / workflow_dispatch. `git diff 02a-qt-floor 02b-qt-ceiling` shows 1295a5fe6 moving emsdk 3.1.70 -> 5.0.5 (wasm.yml:65-68), wasm_multithread to 6.12.0, and every Qt install to aqtsource 076e1659807d. deploy.yml:138 keeps `modules: qtmultimedia qtimageformats debug_info`, while build.yml:107 has only `qtmultimedia qtimageformats`. QC.2's row (LEDGER:17) lists only Build/Sanitizers/Lint/API-docs runs. The plan's §6 (PLAN:118-120) checked Emscripten 5.0.5 only by reading Qt's page. QC.2a and the 102a27e60 message say the from-source zlib was 'checked on Linux, with the condition forced'. QC.D4 measured only that the commit 'installs `win64_msvc2022_64` with Qt Multimedia'.

  Plan 1's own precedent (P1.37: 'The release workflow runs only on a release, so no CI run exercises it'; P1.38: 'the WASM workflow runs only on the `wasm` branch') at least records the fact. QC.2 records nothing, against PLAN_rules.md:69 ('an unchecked claim written anywhere gets a ledger row'). Whether either workflow actually fails can only be settled by a run.

  The proposed fix is wrong in one part. Pushing the tip to the `wasm` branch is not a harmless check: wasm.yml:88-120 commits the build to the `site` branch, pushes it, and dispatches site.yml, so it would publish an unmerged branch's WebAssembly build. The Deploy dry run is fine: `gh workflow run deploy.yml -f version=...`, where every upload/Sentry step is gated on `github.event_name == 'release'` (deploy.yml:478,491,677,688,984).
- **Corrected fix:** Add a QC.2 sub-row (e.g. QC.2f, todo or blocked) for 'the WebAssembly and release workflows have not run on 6.12.0 / emsdk 5.0.5 / aqtinstall 076e1659807d / from-source zlib under Emscripten'. Close it with:
  (a) a local WebAssembly build: `git clone --depth 1 --branch 5.0.5 emsdk`, `./emsdk install 5.0.5 && ./emsdk activate 5.0.5`, install Qt 6.12.0 all_os wasm_multithread plus linux_gcc_64 host with aqtinstall 076e1659807d, then `source emsdk/emsdk_env.sh; ~/Qt/6.12.0/wasm_multithread/bin/qt-cmake -B build-wasm -G Ninja -DCMAKE_BUILD_TYPE=Release -DQT_HOST_PATH=~/Qt/6.12.0/gcc_64 && cmake --build build-wasm --target wiredpanda`. Do not push to `wasm`, which publishes to `site`.
  (b) `gh workflow run deploy.yml --ref 02b-qt-ceiling -f version=<x>` as a dry run.
  Record both runs in the row.

### COMPLETE-1 (partly; medium; incomplete; at the tip: live)

- **Where:** `.github/workflows/deploy.yml:33`
- **Quote:** - { os: macos-26,             qt: 6.12.0, arch: universal, qt_host: mac,        qt_arch: clang_64             }
- **Problem:** Moving the macOS release from Qt 6.9.3 to 6.12.0 raises the macOS it runs on from 12 to 14.4, and neither the plan nor the ledger says so.

  The project sets no CMAKE_OSX_DEPLOYMENT_TARGET and its Info.plist has no LSMinimumSystemVersion, so the build takes Qt's default. That default is 12 in 6.9.3 and 14.4 in 6.12.0, and the bundled Qt 6.12 frameworks need it anyway. The DMG published from this branch will not launch on macOS 12, 13 or 14.0-14.3.

  The in-app update checker picks the asset by platform alone (releaseAssetKey returns "macosUniversal" for any macOS). So users on those systems will be offered an update that does not run. The plan's §7 risks and §2.2 cover deprecations, goldens and architectures but not the platform floor Qt 6.12 drops.
- **Evidence:** ~/Qt/6.12.0/gcc_64/lib/cmake/Qt6/Qt6ConfigExtras.cmake:61 `set(QT_SUPPORTED_MIN_MACOS_VERSION "14.4")`; ~/Qt/6.9.3/gcc_64/lib/cmake/Qt6/Qt6ConfigExtras.cmake:61 `set(QT_SUPPORTED_MIN_MACOS_VERSION "12")`; ~/Qt/6.12.0/.../QtAutoDetectHelpers.cmake:420-430: `if(NOT CMAKE_OSX_DEPLOYMENT_TARGET) ... set(version "${QT_SUPPORTED_MIN_MACOS_VERSION}") ... set(CMAKE_OSX_DEPLOYMENT_TARGET "${version}" CACHE ...)`. `git grep -n -i -E 'OSX_DEPLOYMENT_TARGET|LSMinimumSystemVersion' 02b-qt-ceiling -- CMakeLists.txt CMakePresets.json App/Resources/macOS .github` gives no hits (CMakeLists.txt:216 sets only CMAKE_OSX_ARCHITECTURES). 02b-qt-ceiling:App/Core/UpdateChecker.cpp:56-58 `if (platform == "macOS") { ... return QStringLiteral("macosUniversal"); }`, with no OS-version check (no QOperatingSystemVersion use in App/). `git grep -n -i -E '14\.4|deployment target|minimum macOS' 02b-qt-ceiling -- .claude/PLAN_02b_qt_ceiling.md .claude/LEDGER_02b_qt_ceiling.md` gives no hits. Caveat: I read the value from the Linux package's Qt6ConfigExtras.cmake, which is generated from the same qtbase settings; the clang_64 package's own copy is not on disk. Confirming it takes `aqt install-qt mac desktop 6.12.0 clang_64`, reading Qt6ConfigExtras.cmake, then `vtool -show-build` on the built wiredpanda binary.
- **At the tip:** 05-semantics: deploy.yml:33 unchanged, still no deployment target or LSMinimumSystemVersion, and no ledger row.
- **Fix:** Record the platform change as a decision or risk row in PLAN/LEDGER_02b. Either set CMAKE_OSX_DEPLOYMENT_TARGET and LSMinimumSystemVersion to 14.4 explicitly so the bundle declares it, or keep an older-Qt macOS asset. Have the update checker skip the offer when QOperatingSystemVersion::current() is older than the release's minimum, and state the new minimum in the release notes and README.
- **Verifier:** The quote at 02b-qt-ceiling:.github/workflows/deploy.yml:33 is exact, and nothing sets a deployment target. `git grep -i 'DEPLOYMENT_TARGET|version-min|minos'` over .github, CMakeLists.txt, CMakePresets.json, cmake and Scripts finds nothing, and App/Resources/macOS/Info.plist.in has no LSMinimumSystemVersion. The Qt6ConfigExtras.cmake values are also right: 14.4 in 6.12.0 and 12 in 6.9.3.

  The mechanism the reviewer gives is wrong, though. QtAutoDetectHelpers.cmake:420-430 runs only in Qt's own build and in the generated qt.toolchain.cmake (QtToolchainHelpers.cmake:211-213). A plain find_package(Qt6) does not load it: Qt6Config.cmake includes Qt6ConfigExtras and the Public helpers, not AutoDetect. The macOS release job builds with a plain `cmake --preset sentry-breakpad` (deploy.yml:705-708), and CMakePresets.json has no toolchainFile. So the build never takes Qt's 14.4 default.

  CMake's Darwin-Initialize.cmake:294-327 then sets CMAKE_OSX_DEPLOYMENT_TARGET to $ENV{MACOSX_DEPLOYMENT_TARGET}, which is empty. It computes a value only for the Xcode generator, and this build uses Ninja. With the target empty, Apple clang falls back to its own default, which comes from the SDK or host of the macos-26 runner. That was already the case at 02a, whose job was also macos-26 with 6.9.3.

  So the DMG did not run on macOS 12 before this branch, and the branch does not raise the floor from 12 to 14.4. The real floor is set by the runner and was most likely above 14.4 before and after the branch. Only a run can settle the actual LC_BUILD_VERSION minos: build at 02a and 02b on macos-26 and run `vtool -show-build wiredpanda.app/Contents/MacOS/wiredpanda`.

  What is real is an undeclared and undocumented macOS floor, with an update checker that offers the DMG to any macOS. That is pre-existing; this branch did not cause it.
- **Corrected fix:** Declare the floor instead of inheriting the runner's.
  - On APPLE, before project(), set CMAKE_OSX_DEPLOYMENT_TARGET to 14.4 (Qt 6.12's QT_SUPPORTED_MIN_MACOS_VERSION) as a cache default.
  - Add LSMinimumSystemVersion to App/Resources/macOS/Info.plist.in from the same value.
  - Record it as a QC decision.
  - State the minimum macOS in the release notes and README.
  - Optionally, have the update checker skip the offer below that version.

  Check the result with `vtool -show-build` on the built binary.

### LOADER-1 (partly; medium; bug; at the tip: live)

- **Where:** `App/IO/Serialization.cpp:364`
- **Quote:** const quint32 compressedBytes = static_cast<quint32>(raw.size() - 4);
      if (expectedSize > kMaxUncompressedPayload ||
          (compressedBytes > 0 && expectedSize / compressedBytes > kMaxExpansionRatio)) {
  ...
      return inflatePayload(QByteArrayView(raw).sliced(4), expectedSize);
  ...
      if (compressed.isEmpty() && (expectedSize == 0)) {
          return {};
      }
  ...
      QByteArray decompressed(static_cast<qsizetype>(expectedSize), Qt::Uninitialized);
- **Problem:** A payload holding only its 4-byte header with a nonzero size gets past the decompression-bomb guard. The ratio check is skipped when compressedBytes == 0, and inflatePayload's early return covers only expectedSize == 0. So a 4-byte payload whose header claims up to 1 GiB (exactly 1u<<30 passes the `>` cap) makes the loader allocate a 1 GiB QByteArray before inflate fails with Z_BUF_ERROR (avail_in 0) and the load throws. qUncompress, which 102a27e60 replaced, refused this input before allocating anything. Neither the readPayload comment's stated aim ("Peek and bound it first" so a crafted size cannot OOM the process) nor the header doc ("Bounds-checks ... before allocating that many bytes") holds for this input. On 64-bit Linux the uninitialized allocation is mostly lazy. On the i386 build a contiguous 1 GiB allocation can fail with std::bad_alloc instead of the Pandaception the callers expect. On WebAssembly, growing linear memory by 1 GiB is never given back (not run here).
- **Evidence:** Traced at 02b-qt-ceiling:App/IO/Serialization.cpp:
  - 352: only raw.size() < 4 is refused.
  - 362-364: with raw.size() == 4, compressedBytes == 0, so the ratio clause is false and an expectedSize <= 1<<30 passes.
  - 371: sliced(4) gives an empty view.
  - 377: the early return needs expectedSize == 0.
  - 384: allocates expectedSize bytes.
  - 392: inflate(&zs, Z_FINISH) with avail_in 0 returns Z_BUF_ERROR.
  - 396: then it throws.
  The old behaviour, from ~/Qt/6.9.3/Src/qtbase/src/corelib/text/qbytearray.cpp:797-801: `if (nbytes == HeaderSize) { if (expectedSize != 0) return invalidCompressedData(); return QByteArray(); }`, which returns before `QArrayDataPointer<char> d(capacity)` at line 816.
  The existing test testImplausibleCompressedSizeRejected (TestSerialization.cpp ~line 497) uses header 0xFFFFFFFF, which the 1 GiB cap catches, so this case is untested.
  `git show 05-semantics:App/IO/Serialization.cpp | grep -n 'compressedBytes > 0'` gives 364, unchanged.
- **At the tip:** 05-semantics:App/IO/Serialization.cpp:364 and :384 are identical. The test-side copy at 05-semantics:Tests/Common/PandaFile.cpp:72-98 also allocates before any check that the stream is non-empty.
- **Fix:** Refuse an empty stream with a nonzero size before allocating. In readPayload, change the guard to `(compressedBytes == 0 ? expectedSize != 0 : expectedSize / compressedBytes > kMaxExpansionRatio)`, or have inflatePayload throw when `compressed.isEmpty()` before the QByteArray is built. Add a row that feeds header (1u << 30) with no body and expects Pandaception, broken once by removing the check.
- **Verifier:** The code path is as the reviewer describes. At 02b-qt-ceiling:App/IO/Serialization.cpp:352 only raw.size() < 4 is refused. At :363-364, with raw.size() == 4 compressedBytes is 0, so the clause `(compressedBytes > 0 && ...)` is false and any expectedSize <= 1u<<30 gets through. Line 371 passes an empty view. The early return at :377 needs expectedSize == 0, and :384 then allocates expectedSize bytes before inflate fails and :396 throws. The 'before' behaviour also checks out: ~/Qt/6.9.3/Src/qtbase/src/corelib/text/qbytearray.cpp:797-801 returns invalidCompressedData() for nbytes == HeaderSize with a nonzero size, before `QArrayDataPointer<char> d(capacity)` at :816. So for this one input the commit really is a regression from qUncompress, and the 'Bounds-checks ... before allocating' doc does not hold for it.

  Two things are overstated.
  (1) Impact. The same guard already lets a file of about 1 MiB make the same 1 GiB allocation: 1 MiB of garbage after a header of 1u<<30 has ratio 1024 <= kMaxExpansionRatio 1032. qUncompress also allocated max(expectedSize, nbytes) up front for any nonempty body (qbytearray.cpp:813-816). So the i386 bad_alloc and WASM memory-growth exposure exists without the empty case. The gap only shrinks the crafted file from about 1 MiB to 4 bytes. Severity is low, not medium.
  (2) The proposed test is vacuous. Without the fix, a header of 1u<<30 with no body already throws Pandaception: inflate returns Z_BUF_ERROR and :396 throws. On 64-bit Linux the uninitialized 1 GiB allocation is lazy and succeeds, so the row passes with or without the check and cannot fail when the check is removed.

  Ledger: QC.2a (LEDGER_02b_qt_ceiling.md:18) does not record this case. Tip: 05-semantics:App/IO/Serialization.cpp:364/377/384 are unchanged. The later commits touching the file do not alter readPayload or inflatePayload.
- **Corrected fix:** Mirror qUncompress in inflatePayload, before the QByteArray is built: `if (compressed.isEmpty()) { if (expectedSize == 0) return {}; throw PANDACEPTION_WITH_CONTEXT(..."Failed to decompress circuit payload -- stream may be corrupt"); }`. This also keeps the guard in the function that does the allocating. readPayload's ratio clause can stay as it is.

  To make the test able to fail, it has to observe the allocation and not just the throw. Under a lowered RLIMIT_AS, in the style of the project's ScopedTinyFsizeLimit, a header of 1u<<30 with no body must throw Pandaception and must not throw std::bad_alloc. Break it once by removing the check, and confirm it then fails with bad_alloc. A plain 'expects Pandaception' row passes without the fix.

### PLAN-1 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:19`
- **Quote:** Blocked on the merge of the plans' branches into `master`, when the user changes it (the user's ruling)
- **Problem:** QC.2b is blocked on an event the plans' own rules rule out. PLAN_rules.md §1 says nothing is ever merged into master. The ledger still declares the plan landed while a row is neither done nor dropped. Under the rules' definition of landing ('every row done or dropped'), the ceiling has not landed, yet 02c and later started on it. So the row either waits forever, or the 'landed' claim is wrong.
- **Evidence:** git show 02b-qt-ceiling:.claude/PLAN_rules.md line 37: "The branches stack, and nothing is merged into `master` (the user, 2026-10-21: \"we arent going to merge anything to master...\")"; line 40-41: "A plan **lands** when its branch is finished: every row done or dropped". Ledger line 12: "QC.2b waits on the merge of the plans' branches into `master`." Ledger log line 50-51: "The ceiling has landed; QC.2b waits on the merge into `master`." QC.2b status column: `blocked`.
- **At the tip:** git show 05-semantics:.claude/LEDGER_02b_qt_ceiling.md is identical to 02b's; PLAN_rules.md:37 unchanged at the tip.
- **Fix:** Restate QC.2b's blocker as an event that can happen. One option is the user changing the required checks whenever the stack reaches master, recorded as a user action outside the plans' order. Another is to drop the row with the user's ruling. Then either reconcile 'The ceiling has landed' with §1's definition of landing, or amend PLAN_rules to allow a plan to land with a row blocked on a repository setting.
- **Verifier:** The quote is exact (LEDGER_02b_qt_ceiling.md:19), and the landing contradiction is real. PLAN_rules.md:40-41 says a plan lands when 'every row done or dropped'. Yet ledger lines 12 and 50-51 say 'The ceiling has landed; QC.2b waits on the merge into `master`' while QC.2b's status is `blocked`. No other ledger does this. LEDGER_01 (line 207) and LEDGER_02a (line 43) declare landing with no blocked row. The other half of the finding is overstated: that QC.2b waits on an event the rules rule out. PLAN_rules.md:37-39 quotes the user ('we arent going to merge anything to master. we are going to do plan 1 on a branch then ... plan 2 and so on'). That describes how the plans run, not a ban on the stack ever reaching master. QC.2b's blocker is the user's own ruling (log line 39-40, 2026-10-29), so the row does not necessarily wait forever. The task also says not to report items the ledger records as blocked. The defect is the 'landed' claim against §1's definition, not the blocked row itself.
- **Corrected fix:** Keep QC.2b's blocker: it is the user's ruling. Fix the inconsistency with the rules. Either (a) amend PLAN_rules.md §1, with the user's word, so a row blocked on a repository setting the user changes outside the plans' order does not hold up landing, and cite that in the ledger's 'has landed' line. Or (b) reword ledger lines 12 and 50-51 to say the ceiling's own work landed with QC.2b carried as the user's action at the merge, naming the rule that allows it. Which one is the user's choice, so it needs their ruling.

### PLAN-2 (partly; medium; build-ci; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** CI green at `10ea721bb`, after QC.2d and QC.2e: Build 40878535524, Sanitizers 40878535500, Lint 40878535545, API docs 40878535569
- **Problem:** Three of the workflows the plan moved to 6.12.0 never ran on this branch, and no ledger row says so: wasm.yml (Qt 6.12 wasm_multithread through aqtinstall's master, Emscripten 3.1.70 to 5.0.5, and QC.2a's FetchContent zlib under EMSCRIPTEN), deploy.yml (every release platform on 6.12.0, its debug_info module through aqtinstall's master, the AppImage, DMG and ZIP packaging) and translate.yml. The fresh distro workflow last ran before QC.2a made zlib a required dependency. Plan §7 says 'Its suite runs on every CI platform before the plan lands', and QC.2a states as fact that WebAssembly builds zlib from source, checked only 'on Linux with its condition forced'. Unchecked claims like these need a row ('Nothing in prose only'). As things stand, the first release or WASM push is the first build of these paths.
- **Evidence:** git show 02b-qt-ceiling:.github/workflows/wasm.yml lines 6-9: `on: push: branches: - wasm`; deploy.yml lines 6-13: `on: release: types: [published]  workflow_dispatch:`; translate.yml triggers only on master/translations/PRs. The ledger's CI green list names only Build, Sanitizers, Lint and API docs. QC.2 cites the fresh distro run on 894efd0bd (the 'QC.2 doing' record), which predates 102a27e60 (QC.2a). git grep -n -i 'wasm.yml\|deploy.yml\|gh workflow run' 05-semantics -- .claude finds no record of either workflow run. QC.2a notes: "That build checked on Linux with its condition forced".
- **At the tip:** No ledger at 05-semantics records a WASM or deploy run.
- **Fix:** Run deploy.yml by workflow_dispatch (dry-run version) and the WASM workflow (push the tip to a `wasm` branch, or add workflow_dispatch), and rerun fresh-deps.yml on the branch. Record the run IDs in QC.2/QC.2a. Until then, give each a ledger row (QC.2f...) as an unchecked claim.
- **Verifier:** The core fact holds. At 02b-qt-ceiling, wasm.yml triggers only on a push to branch `wasm`, and deploy.yml only on a published release or workflow_dispatch. `git grep` over 05-semantics:.claude finds no run of either. So Qt 6.12.0 for wasm_multithread, Emscripten 5.0.5 (`git clone --branch 5.0.5 .../emsdk`), QC.2a's FetchContent zlib under EMSCRIPTEN, and the release packaging on 6.12.0 have never been built. QC.2a's notes and 102a27e60's message say that zlib build was 'checked on Linux, with the condition forced'. The strongest point is fresh-deps. 102a27e60 (2026-10-29 01:22) itself edited fresh-deps.yml, adding zlib1g-dev to the distro and cmake-floor jobs' apt lines. The only fresh-deps run cited is on 894efd0bd (2026-10-28 23:03), which is before that edit. PLAN_rules.md:113-115 says a plan that needs that workflow starts it by hand. Overstated parts: plan §7's 'suite runs on every CI platform' means the Build workflow's platforms, since WASM and deploy run no suite. PLAN_rules.md:110-112 names only build, Sanitizers, docs and lint as the per-push checks. translate.yml runs only lupdate, on master/translations, so it is a weak item. The proposed fix is also unsafe. Pushing the tip to `wasm` runs wasm.yml's 'Commit to site branch' step (contents: write, actions: write), which publishes the live site.
- **Corrected fix:** Run `gh workflow run fresh-deps.yml --ref 02b-qt-ceiling` (or on the tip) and record its run ID in QC.2a. Dispatch deploy.yml with a dry-run version on the branch and record it in QC.2. Do not push to `wasm`: that publishes the site. Either add a workflow_dispatch trigger to wasm.yml that skips the site commit unless the ref is `wasm`, or record the WASM build as unchecked. Until each has run, give it a ledger row (next free QC.2 sub-ID) as an unchecked claim: Emscripten 5.0.5, zlib from source under EMSCRIPTEN, the 6.12.0 release packages.

### TESTS-1 (partly; medium; test; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestScene.cpp:2129`
- **Quote:** QVERIFY2(growth < 5.0, qPrintable(QString("against the paste of the same items, its undo took %1 times as long "
- **Problem:** The test's only control that has been shown to fail is Qt's own: the undo run before Qt polishes and indexes the paste (10-15). A quadratic regression in our own removal path is weaker, and the ledger records that it passes the bound of 5. The comment (TestScene.cpp:2051) says the undo "must stay linear in them", but a P2.60-class regression in CommandUtils::deleteItems()/Scene::removeItem() (a search of the scene's items for each removed item) would go through unseen.
- **Evidence:** In 02b-qt-ceiling:.claude/LEDGER_02_master_fixes.md:86 (P2.59's row): "Shown to fail with the repaint removed ...: 9.93 and 8.09. Sized against that control: a removal walking a list of the scene's items once per removed item grew it only 2.6 to 2.9 at 500 against 16,000". That is under the bound of 5, and CI's linear readings already reach 2.2 (QC.2d), so the bound cannot be tightened to catch it. P2.97's row lists only the Qt-index control under CPU time ("undo of a paste 0.90 to 1.45 and 10.4 to 15.2 (bound 5)"). No row records the walking mutation failing the current configuration (CPU time, 250 vs 16,000, large size first). To settle it: put a `scene->items().indexOf(item)` per removed item back into CommandUtils::deleteItems() on a relwithdebinfo build, then run `./build/test_wiredpanda TestScene testUndoOfAPasteGrowsLinearly` eight copies at once.
- **At the tip:** Unchanged at 05-semantics (TestScene.cpp:2161).
- **Fix:** Size the test so that a cheap per-item walk fails too: a larger top size, or timing the undo against a yardstick without Qt's removal cost. Alternatively, add a second check that counts operations rather than time (for example, the calls of a scene-walk counter during the undo). Then break it on purpose with the walking removal and record the result in P2.59's row.
- **Verifier:** The gap is real, but the author already knows about it: it is not 'unseen'. I re-read 02b-qt-ceiling:.claude/LEDGER_02_master_fixes.md:86 (P2.59). The user ruled that the test be 'shown to fail with a quadratic removal put in'. The row meets that with Qt's own quadratic removal: the undo runs before the paint, so each removal does `unindexedItems.removeOne()` / `unpolishedItems.indexOf()`, giving 9.93/8.09, 11.2 after the event-loop fix, and 10.4 to 15.2 in CPU time (P2.97, line 124). The same row then says 'Sized against that control: a removal walking a list of the scene's items once per removed item grew it only 2.6 to 2.9 at 500 against 16,000'. So the author knowingly accepted that a cheap per-item pointer walk passes the bound of 5. That measurement used the old setup (wall clock, 500 vs 16,000). A rough model gives about 2.8 at 250 vs 16,000 too: the quadratic term's share scales with n and is small beside a paste. Still, only the reviewer's proposed run can settle the current setup. The undo path I traced is AddItemsCommand::undo() -> findItems() -> saveItems() -> deleteItems() -> Scene::removeItem() (Commands.cpp:328-335, 262-269). It does not use loadList(), so TestCommands::testLoadListGrowsLinearly does not cover a walk added there. The actionable part is overstatement: the comment at TestScene.cpp:2051 says the undo 'must stay linear in them', but the test only bounds a quadratic term the size of Qt's. The noise floor rules out tightening the bound: CI's linear readings go up to 2.2 after QC.2d, and 4.35 on macOS 26 before it. A larger top size would make the 16,000-element step even longer, which is the ghosting hazard of QC.2e.
- **Corrected fix:** Make the comment (and P2.59's row) say what the ratio catches: a removal whose per-item cost grows like Qt's unindexed-list search. Also say what it misses: a cheap per-item walk of the scene's items, which measured 2.6 to 2.9. If the walk must be pinned, add a deterministic check, not a timing one: for example, count the items deleteItems()/Scene::removeItem() visit per removed item through a test hook, or assert that the undo makes no scene->items() query. Then break that check on purpose with the walking removal. The exact growth of the walking mutation at the current setup is needs-run: put `scene->items().indexOf(*it)` into CommandUtils::deleteItems() on relwithdebinfo, then run eight concurrent `./build/test_wiredpanda TestScene testUndoOfAPasteGrowsLinearly`.

### COMPLETE-3 (partly; low; doc; at the tip: live)

- **Where:** `README.md:26`
- **Quote:** - Qt 6.8+ (with Multimedia, Svg modules)
- **Problem:** 102a27e60 makes zlib a hard build dependency on Linux and macOS (find_package(ZLIB REQUIRED)). Its message says the documents name it, but several still omit it:
  - the README's Requirements list, in all three languages;
  - the developer guide's tech-stack Dependencies row (DEVELOPER_GUIDE.md:84 still reads "nlohmann/json, json-schema-validator");
  - the AUR PKGBUILD's depends (Packaging/AUR/PKGBUILD:9), even though the binary now links libz directly.

  On a Debian or Ubuntu system without zlib1g-dev, following the README fails at configure with CMake's "Could NOT find ZLIB".
- **Evidence:** 02b-qt-ceiling:CMakeLists.txt:302 `find_package(ZLIB REQUIRED)` (the non-WIN32/EMSCRIPTEN branch). 02b-qt-ceiling:README.md:22-30 lists CMake, Qt 6.8+, a C++20 compiler and Ninja only; README_es.md:26 and README_pt_BR.md:26 are the same. DEVELOPER_GUIDE.md:84 `| Dependencies    | nlohmann/json, json-schema-validator |`. Packaging/AUR/PKGBUILD:9 `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')`. 102a27e60's message: "a Linux build needs zlib1g-dev: the documents' recipes, the developer guides, the dev container and the CI jobs that install their own packages name it".
- **At the tip:** 05-semantics: README.md:22-28 unchanged, DEVELOPER_GUIDE.md:102 Dependencies row unchanged, PKGBUILD depends unchanged.
- **Fix:** Add zlib (zlib1g-dev on Debian/Ubuntu; built from source on Windows and WebAssembly) to the README requirements in all three languages and to the developer guide's Dependencies row, and add 'zlib' to the PKGBUILD's depends.
- **Verifier:** Real, but overstated in two places.

  The main point holds. 02b-qt-ceiling:CMakeLists.txt:302 has `find_package(ZLIB REQUIRED)` outside WIN32/EMSCRIPTEN. The Requirements lists in README.md, README_es.md and README_pt_BR.md ("Qt 6.8+ (with Multimedia, Svg modules)" at line 26) still omit zlib, at 02b and at 05-semantics. 102a27e60's message says the documents' recipes and guides name it.

  Two parts are overstated:
  - The developer guide does name it where it matters: DEVELOPER_GUIDE.md:127 has `sudo apt install build-essential zlib1g-dev ...`. Only the tech-stack table row (line 84) lacks it, which is a minor inconsistency.
  - The PKGBUILD will not fail to build or run for lack of 'zlib' in depends. On Arch it comes in through qt6-base (unverified here). Listing it is namcap hygiene, not a broken package.

  The README lacking zlib is a real gap on a bare Debian/Ubuntu system with aqt-installed Qt.
- **Corrected fix:** Add zlib to the Requirements list in all three READMEs: the system's on Linux and macOS (zlib1g-dev on Debian/Ubuntu), built from source on Windows and WebAssembly. Optionally add zlib to DEVELOPER_GUIDE.md's Dependencies row and 'zlib' to the PKGBUILD's depends, for hygiene.

### DRAG-4 (partly; low; bug; at the tip: live)

- **Where:** `App/Scene/ClipboardManager.cpp:265`
- **Quote:** item->show();
- **Problem:** selectionDragPicture hides every unselected element and connection and then calls show() on all of them, without remembering which were already hidden. VisibilityManager hides items through setVisible(false): wires and Nodes when 'show wires' is off, logic gates when 'show gates' is off. After any Ctrl+drag (and, since this commit, any call to the new public selectionDragPicture), every unselected hidden wire, Node and gate reappears while the toggles still say hidden. Nothing marks visibility dirty, so they stay visible until the toggle is used again. The loop predates the branch; d9a8257eb moved it unchanged into the new function.
- **Evidence:** 02b-qt-ceiling:App/Scene/ClipboardManager.cpp:242-246 `if (((item->type() == GraphicElement::Type) || (item->type() == Connection::Type)) && !item->isSelected()) { item->hide(); }` and :263-267 the same condition with `item->show();`. 02b-qt-ceiling:App/Scene/VisibilityManager.cpp showWires: `if (item->type() == Connection::Type) { item->setVisible(visible); ...}` and `if (element->elementType() == ElementType::Node) { element->setVisible(visible); }`; showGates: `item->setVisible(visible);` for non-Input/Output/Other groups. The context lines of `git show d9a8257eb -- App/Scene/ClipboardManager.cpp` show the loop already in cloneDrag before the commit.
- **At the tip:** 05-semantics:App/Scene/ClipboardManager.cpp:242-267 has the same hide/show loops (Element::Type).
- **Fix:** Hide only the items that are visible and keep that list, then show exactly those afterwards (e.g. collect `item->isVisible()` items into a QList before hiding). Add a test: with showWires(false), call selectionDragPicture and check that an unselected wire is still hidden.
- **Verifier:** The loops are real and the quote is exact. 02b:ClipboardManager.cpp:242-246 hides, and :263-267 calls show() on, every unselected GraphicElement or Connection without remembering whether it was hidden before. VisibilityManager hides wires and Nodes (showWires, :44 and :54) and gates (showGates, :31) through setVisible(false). The code predates the branch: it is in d9a8257eb^ cloneDrag at :249-271. The claim 'Nothing marks visibility dirty, so they stay visible until the toggle is used again' is overstated. Any structural edit calls setCircuitUpdateRequired, which calls setPropertyUpdateRequired (Scene.cpp:322-345, m_visibilityDirty = true), and the next drawBackground then runs VisibilityManager::reapply() (Scene.cpp:249-252), which re-applies m_showWires and m_showGates. A completed clone drop runs AddItemsCommand::redo (Commands.cpp:340-344), so it re-hides them on the next paint. The defect therefore holds only for a cancelled or refused copy-drag (Esc, or a drop outside the scene), or a direct call to the now-public selectionDragPicture. In those cases the items stay visible against the toggles until the next structural edit, property edit or toggle. The items are also visible for the whole drag, since show() runs before exec(). Tip: 05-semantics ClipboardManager.cpp:242-267 has the same loops (Element::Type).
- **Corrected fix:** Hide only the items that are visible, keep that list, and show exactly those afterwards. Test it by calling selectionDragPicture with showWires(false) and no structural edit afterwards, then checking that an unselected wire and Node are still hidden. Break the fix once to see the test fail.

### HIST-3 (partly; low; doc; at the tip: live)

- **Where:** `BUILD.md:5`
- **Quote:** -Install Qt 6.9.3 with the [Qt online installer](https://www.qt.io/download), selecting these components:
  +Install Qt 6.12.0 with the [Qt online installer](https://www.qt.io/download), selecting these components:
   ![qt6](https://github.com/user-attachments/assets/aedc8749-8b5c-4f4d-9c65-651b703dccea)
- **Problem:** 1295a5fe6 is the commit that, by the plan's own rule, moves "every place that names it" to 6.12.0 "in one commit". In all three build documents it left the Qt installer's 6.9.3 component screenshot under the new "Install Qt 6.12.0" line. A later commit of the same plan, f28065cf2 (QC.2c, "The screenshot showed the installer's component list for Qt 6.9.3"), fixes it. That fix belongs to 1295a5fe6, so 1295a5fe6 is not correct as of its own commit, and both the commit and the plan's one-commit rule are contradicted.
- **Evidence:** `git show 1295a5fe6 -- BUILD.md BUILD_es.md BUILD_pt_BR.md` keeps the `![qt6](...aedc8749...)` image under the 6.12.0 line in each file. `git show f28065cf2` removes it. PLAN_02b_qt_ceiling.md line 16-17: "the Qt the project uses is one number, so every place that names it changes in one commit". Ledger QC.2c: "`BUILD.md`'s Windows section shows the Qt installer's component list for 6.9.3 as a screenshot ... done | `f28065cf2`".
- **At the tip:** The text is right at 02b-qt-ceiling and 05-semantics (the screenshot is gone). The defect is the history: 1295a5fe6 still names 6.9.3 through the screenshot.
- **Fix:** Fold f28065cf2 into 1295a5fe6, mention the component names in 1295a5fe6's message, and point QC.2c's Commits column (and QC.2's) at the folded commit.
- **Verifier:** The facts are right. `git show 1295a5fe6:BUILD.md` (and BUILD_es.md, BUILD_pt_BR.md) has line 5 "Install Qt 6.12.0 ..." followed by line 6 `![qt6](...aedc8749...)`. f28065cf2's message says the screenshot showed 6.9.3's component list, and its diff removes the image in all three files. The finding overstates the case, though. The ledger records this as its own done row, QC.2c: "Found in QC.2; removed at the user's ruling". So it was tracked deliberately and settled by a user ruling (names in place of a screenshot), not silently left behind. The image also shows the version only as a picture, not as text the plan's §1.3 list would catch. At 02b-qt-ceiling and 05-semantics the documents are correct. What remains is history shape: folding f28065cf2 into 1295a5fe6 would make 1295a5fe6 correct on its own and honour the one-commit rule. That is a low-value nit consistent with the author's fold-freely practice, not a defect in the tree.
- **Corrected fix:** Optional: fold f28065cf2 into 1295a5fe6 and add the component names to its message. Point QC.2 and QC.2c's Commits at the folded hash, and note in QC.2c that it was found in QC.2 and folded.

### HIST-7 (partly; low; doc; at the tip: live)

- **Where:** `App/Scene/DragPreview.h:15`
- **Quote:** * that ignores a drag icon committed before the drag starts (Mutter before 50.2, Weston) shows none from Qt 6.10 on
   * (issue #367), and a picture under the cursor cannot show where the drop snaps.
- **Problem:** The branch adds code comments that carry defect IDs. The plans' rules say "Comments state live constraints, with no history" (PLAN_rules.md:97), and the task's rule is no comment with history or defect IDs. DragPreview.h:15 (d9a8257eb) cites "(issue #367)". Serialization.cpp:381 (102a27e60) cites "(QTBUG-150081, picked to 6.8)" and the history "until Qt 6.11.3 and 6.12.0 ... it reaches Q_UNREACHABLE". In both, the constraint is already stated without the ID: the compositor behaviour, and the Qt versions affected.
- **Evidence:** `git diff 02a-qt-floor 02b-qt-ceiling -- App | grep -n 'QTBUG\|#367'` shows the two added lines. `git grep -n 'QTBUG-150081\|issue #367' 02b-qt-ceiling -- App` -> App/IO/Serialization.cpp:381 and App/Scene/DragPreview.h:15. PLAN_rules.md:97 at 02b-qt-ceiling: "Comments state live constraints, with no history."
- **At the tip:** `git grep` at 05-semantics finds both comments unchanged (Serialization.cpp:381, DragPreview.h:15). Tests/Common/PandaFile.cpp:71 at the tip also cites QTBUG-150081, but a later plan added it.
- **Fix:** Drop the IDs and keep the constraints. DragPreview.h: "...shows none from Qt 6.10 on, and a picture under the cursor cannot show where the drop snaps." Serialization.cpp: "Not qUncompress(): Qt before 6.11.3 and 6.12.0 (the floor's 6.8 included, unless patched) reaches Q_UNREACHABLE on a stream that ends before its end...". Make the edits in d9a8257eb and 102a27e60.
- **Verifier:** The quotes are exact: DragPreview.h:15 "(issue #367)" and Serialization.cpp:381 "(QTBUG-150081, picked to 6.8)", both added on the branch and both still at 05-semantics. The "history" charge does not hold. "until Qt 6.11.3 and 6.12.0 ... picked to 6.8" states which Qt versions the project still accepts (floor 6.8) that are affected, a live constraint, and the reviewer's own fix keeps that wording. On IDs, the plans' rule against "defect IDs in comments" (PLAN_rules.md:146) is under "Rules for every new test". The general rule (line 97) bans only history. App/ already has a standing convention of citing upstream and GitHub tickets in comments, unchanged by this branch: Application.cpp:105 and Application.h:118 (QTBUG-15197), Main.cpp:48 (QTBUG-145847), ICRegistry.cpp:98-100 (QTBUG-15197, issue #525), MainWindow.cpp:420 (issue #525), Serialization.cpp:515 and ToneGenerator.h:70 (issue #453). Judged by the project's own rules and practice, these two comments follow the house style. They count only under the task's broader "no defect IDs" wording, which makes them a nit at most. If that rule is applied, it would have to be applied to the existing comments too.
- **Corrected fix:** No change needed under PLAN_rules.md and App's existing convention. If the broader rule is adopted, remove the IDs in d9a8257eb and 102a27e60 as proposed. Keep the version range, which is a live constraint, and apply the same edit to the existing QTBUG and issue comments.

### LOADER-2 (partly; low; bug; at the tip: live)

- **Where:** `App/IO/Serialization.cpp:396`
- **Quote:** if ((result != Z_STREAM_END) || (zs.avail_out != 0)) {
- **Problem:** inflatePayload accepts bytes that follow the end of the zlib stream: after Z_STREAM_END, zs.avail_in is not checked. A .panda payload with junk appended after its stream (a concatenated or partly overwritten file) loads silently. The commit's own rule is that the payload must be exactly what qCompress() wrote ("throws unless the stream ends exactly filling it"; the header doc says "unless the stream is whole and fills exactly expectedSize bytes"). It also treats a header claiming more than the stream held as a laxity to remove, and trailing input is the same kind of laxity. The check is safe to add: writePayload's output is the last thing written to every compressed file, and readPayload takes readAll() of the rest.
- **Evidence:** 02b-qt-ceiling:App/IO/Serialization.cpp:
  - 389: zs.avail_in = compressed.size().
  - 392: inflate(&zs, Z_FINISH).
  - 396: only result and avail_out are checked.
  zlib's inflate returns Z_STREAM_END once the adler32 trailer is read and leaves any further input in avail_in.
  The writers (`git grep -n -A8 'writePayload(' 02b-qt-ceiling -- App`): ICLoader.cpp:252-254 writes the header, then the payload, then commits; Workspace and ICRegistry likewise end with the payload, which readPayload reads via `stream.device()->readAll()` (line 341).
- **At the tip:** 05-semantics:App/IO/Serialization.cpp:396 is unchanged.
- **Fix:** Throw when `zs.avail_in != 0` after Z_STREAM_END: `if ((result != Z_STREAM_END) || (zs.avail_out != 0) || (zs.avail_in != 0))`. Add a row to testCompressedPayloadMustFillItsDeclaredSize that appends a byte to qCompress()'s output.
- **Verifier:** The behaviour is real. At 02b-qt-ceiling:App/IO/Serialization.cpp:396 only `result` and `zs.avail_out` are checked, so bytes after the zlib stream's adler32 trailer are left in avail_in and ignored. The fix is safe: every writer ends the device with writePayload's output (ICLoader.cpp:253, then commit; Workspace.cpp:320 and :470; ICRegistry.cpp:520 and :564; and the test and fuzz helpers), and readPayload takes readAll() (:341).

  But it is not a regression, and it does not contradict the commit's stated rule.
  - qUncompress in Qt 6.9.3 behaves the same way: xxflate (qbytearray.cpp:608ff) loops while res == Z_OK and, on Z_STREAM_END, returns the output without looking at the remaining input.
  - 102a27e60's message and ledger row QC.2a define the rule by the decompressed size: 'truncated, corrupt, or longer or shorter than its header says'. Trailing input is outside that rule. Only the header doc's 'longer ... stream' (Serialization.h:158-159) can be read to cover it, and it is ambiguous.
  - The 'partly overwritten file' scenario is wrong. Overwriting bytes inside the stream breaks inflate or the adler32 check and already throws. Only appended or concatenated data loads silently.

  This is a low-priority hardening, not a defect the commit introduced. Tip: 05-semantics:App/IO/Serialization.cpp:396 is unchanged.
- **Corrected fix:** Optional hardening as proposed: `if ((result != Z_STREAM_END) || (zs.avail_out != 0) || (zs.avail_in != 0))`. Add a row to testCompressedPayloadMustFillItsDeclaredSize that appends one byte to qCompress()'s output, and break it once by dropping the avail_in clause. If the change is made, Serialization.h:158-159 should say 'or followed by trailing bytes' explicitly.

### PLAN-7 (partly; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_02b_qt_ceiling.md:94`
- **Quote:** | QC.3 | Issue #367's resolution: what the issue is told, the user's to post (§5) | after 2 |
- **Problem:** The step points to the wrong section. §5 is Decisions, and none of QC.D1-QC.D4 covers the issue's resolution. The question lives in §6 ('Issue #367: whether to close it once the ghost has landed...'), which the ledger's QC.3 row cites correctly as (§6). Also, QC.3's ledger row gives the ruling only as 'nothing is posted', with no quote and no reason. The rules ask that a dropped row carry 'why, with the user's decision', and the other rulings in this ledger are quoted.
- **Evidence:** Plan line 96 '## 5. Decisions'; line 114 '## 6. Claims to check and open questions'; line 123 '- **Issue #367:** whether to close it once the ghost has landed, and what to post on it and on QTBUG-142809 and Launchpad'. Ledger line 23: '| QC.3 | Issue #367's resolution, and whether to post on QTBUG-142809 and Launchpad (§6) | dropped | | The user's ruling: nothing is posted |'.
- **Fix:** Change '(§5)' to '(§6)' in the plan's step table. Quote the user's words and give the date (2026-10-29) in QC.3's notes.
- **Verifier:** The section reference is wrong. PLAN_02b_qt_ceiling.md:94 says 'QC.3 | Issue #367's resolution: what the issue is told, the user's to post (§5)'. §5 (line 96) is Decisions, QC.D1-D4, none about the issue. The question is at §6 line 123, and the ledger's QC.3 row correctly cites (§6). The second half is refuted. PLAN_rules.md:105-106 requires a dropped row to give 'why, with the user's decision', and QC.3's note ('The user's ruling: nothing is posted') does that. The log line of 2026-10-29 (lines 39-40) dates it ('the user's rulings on the open decisions... QC.3 `dropped`: nothing is posted'). Quoting the user's exact words is not required.
- **Corrected fix:** Change '(§5)' to '(§6)' in the plan's step table, line 94. Nothing more is required for QC.3's note.

### PLAN-8 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:56`
- **Quote:** - 2026-12-10: Every branch rewritten (plan 1's ledger, 2026-12-10)
- **Problem:** The log is inconsistent about restacks. It logs the 2026-10-30 rebase (onto P2.97 and P2.98) and the 2026-12-10 rewrite. It has no line for the five restacks of 2026-11-02 (onto P1.41, P1.42, the floor's new hashes, P2.104 and P2.106), although each re-mapped every hash in this ledger and has its own record commit. Read alone, the log goes from 2026-10-31 to 2026-12-10 as if the hashes had not changed.
- **Evidence:** git log 02a-qt-floor..02b-qt-ceiling: 37f492047 'record the Qt ceiling rebased onto P1.41', 606abeeff '...onto P1.42', 9f9c8ad11 '...onto the Qt floor's new hashes', c0fd7ea75 '...restack onto P2.104', 94ddcf7d8 '...restack onto plan 2's P2.106', all dated 2026-11-02. `git show <c> -- .claude/LEDGER_02b_qt_ceiling.md | grep '^+- 20'` shows only re-mapped existing lines, never a new log line. Ledger log line 52-53 does log the 2026-10-30 rebase.
- **Fix:** Add one dated 2026-11-02 log line naming the five restacks and saying the hashes were re-mapped, as the 2026-10-30 line does.
- **Verifier:** The fact holds. The five 2026-11-02 restack records (37f492047, 606abeeff, 9f9c8ad11, c0fd7ea75, 94ddcf7d8) each only re-map hashes in existing log lines and add none. The log logs the 2026-10-30 rebase (lines 52-53) but not these. The finding overstates the rule, though. The ledger's rule (lines 5-8) and PLAN_rules.md:106-107 at 02b require a dated log line for every status change. A restack changes no status, so its absence breaks no rule at 02b; it is an inconsistency. At the tip a later rule exists: ae9d94050 changed PLAN_rules to say 'a record commit is named in the log'. By that rule none of the ceiling's record commits are named in its log, not only the restacks: 7060c8448, d2050cf2d, a38bd2ad6, 93a8f1d36, 7e603aea1, fb590be00, 3a8d9bc62, a69fc610b, 2f6eb8df0, 71cda4843, 259d452ae, b060c198a, 2ef494e2b, the five restacks and 9bcc3310f. Severity is a nit.
- **Corrected fix:** Add one dated 2026-11-02 log line: the restacks onto P1.41, P1.42, the floor's new hashes, P2.104 and P2.106, the hashes re-mapped. If the tip's rule (ae9d94050) is meant to apply to landed ledgers, name each record commit in its log line in the same pass.

### PLAN-9 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02b_qt_ceiling.md:17`
- **Quote:** MSVC's C4702 (unreachable code) raised from Qt 6.12's `qnumeric.h`, a back-end warning `/external:W0` does not reach (Microsoft's `/external` page); `/wd4702` folded in, noted in `CLAUDE.md`.
- **Problem:** Changes folded into commits are missing from those commits' messages. 1295a5fe6 now turns off MSVC warning C4702 for the whole project and adds a CLAUDE.md pitfall about it, but its message ('build: use Qt 6.12.0') says nothing of either. Likewise 3d66e2c28 carries the CLAUDE.md note on GCC 13.3's -Wrange-loop-construct (QC.4a's fold), which its message does not mention. Anyone reading the history cannot learn from the message that a warning was disabled for the whole build.
- **Evidence:** git show 1295a5fe6 -- CMakeLists.txt: `-    add_compile_options(/W4 /WX /external:W0 /permissive-)` / `+    add_compile_options(/W4 /WX /external:W0 /wd4702 /permissive-)`; git show -s 1295a5fe6 has no 'C4702' or 'wd4702'. git show 3d66e2c28 --stat lists CLAUDE.md | 3 +++ (the GCC 13.3 range-loop note); its message only describes zoomToLevel() and the golden.
- **At the tip:** History: 1295a5fe6 and 3d66e2c28 are unchanged ancestors of 05-semantics.
- **Fix:** Reword the commit messages during the next restack. Add a sentence to 1295a5fe6 on /wd4702 (Qt 6.12's qnumeric.h through QVarLengthArray, which /external:W0 does not reach) and its CLAUDE.md note, and one to 3d66e2c28 on the CLAUDE.md GCC 13.3 note.
- **Verifier:** The facts hold. `git show 1295a5fe6 -- CMakeLists.txt` adds `/wd4702` to `add_compile_options(/W4 /WX /external:W0 /wd4702 /permissive-)`, with a comment, plus a CLAUDE.md pitfall. The commit message (read in full) never mentions C4702 or /wd4702. 3d66e2c28's --stat includes `CLAUDE.md | 3 +++`, the GCC 13.3 -Wrange-loop-construct note, and its message covers only zoomToLevel(), the golden and the new test. The finding overstates the harm, though. This is an omission, not a message the code contradicts. The disabled warning is documented where it lives (the CMakeLists.txt comment, CLAUDE.md) and in QC.2's and QC.4a's ledger notes, so the history is recoverable. It is worth fixing only as a nit during the next restack. Both commits are unchanged ancestors of 05-semantics.
- **Corrected fix:** At the next restack, reword 1295a5fe6's message: one sentence saying MSVC's C4702 is disabled project-wide, because Qt 6.12's overflow helpers in qnumeric.h raise it from the code generator, which /external:W0 does not reach, and that CLAUDE.md notes it. Add one sentence to 3d66e2c28's message on the CLAUDE.md note about Ubuntu 24.04's GCC 13.3 -Wrange-loop-construct.

### TESTS-3 (partly; low; test; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestScene.cpp:2089`
- **Quote:** if (!QTest::qWaitForWindowExposed(&workspace)) {
              return Times{};
- **Problem:** If the shown workspace is never exposed (a native platform with no usable display, or a runner whose session is locked), bestTimes() returns zero times. The test then fails with "the paste or its undo lost or kept items" (line 2121), which points the reader at the paste and undo instead of the window.
- **Evidence:** 02b-qt-ceiling:Tests/Unit/Scene/TestScene.cpp:2089-2091 return Times{} when the window is not exposed. Lines 2120-2121: `QVERIFY2((small.paste > 0) && ... , "the paste or its undo lost or kept items");` is the only check of that result. TestScene runs on the native platform on Windows and macOS; CMakeLists.txt sets offscreen only for TestPointerSnapshot and TestGraphicsView.
- **At the tip:** 05-semantics TestScene.cpp:2121 has the same code.
- **Fix:** Check the exposure with its own message, for example `QVERIFY2(QTest::qWaitForWindowExposed(&workspace), "the workspace was never exposed")`. Or return a distinct sentinel and report which step failed.
- **Verifier:** The misleading message is real. At 02b-qt-ceiling:Tests/Unit/Scene/TestScene.cpp:2089-2091, `if (!QTest::qWaitForWindowExposed(&workspace)) { return Times{}; }`. The only check of the result is the QVERIFY2 at :2120-2121, whose message is 'the paste or its undo lost or kept items'. CMakeLists.txt:1133/1136 sets offscreen only for TestPointerSnapshot and TestGraphicsView, so TestScene runs natively on Windows and macOS. The proposed fix does not compile, though. The check is inside the `bestTimes` lambda, whose return type is deduced as Times. In the local Qt 6.12.0 (/home/torres/Qt/6.12.0/gcc_64/include/QtTest/qtestcase.h:55,77-81), QVERIFY2 expands to QTEST_FAIL_ACTION, which is a bare `return`. The project does not define QTEST_THROW_ON_FAIL (git grep finds nothing), so a `return;` in a lambda that also returns `Times{}` is ill-formed. Unchanged at 05-semantics (:2121 and :2153).
- **Corrected fix:** Report which step failed from outside the lambda. For example, have bestTimes return std::optional<Times> plus a reason (or a Times with a `const char *failure` field set to 'the workspace was never exposed' or 'the paste or its undo lost or kept items'), and QVERIFY2 on that reason in the test body. Or pass the exposed WorkSpace into the lambda, with the exposure checked by QVERIFY2 in the test function itself.

### TESTS-4 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestScene.cpp:2058`
- **Quote:** The window runs its event loop between
      // steps, as it would between a user's actions: a window that reads no message for five seconds is hung to Windows,
      // whose ghost of it then takes the desktop's foreground and refuses every other process a move of the cursor.
- **Problem:** The comment says that running the event loop between steps keeps the window from being ghosted. QC.2e, the next recurrence, found the opposite: a single 16,000-element paste step can itself go five seconds without reading a message on a loaded runner. The ghost hazard is still there, and the branch fixed it by moving the victim (TestGraphicsView) offscreen rather than this test's window. TestScene itself still shows a native top-level window on Windows beside the rest of the non-gui suite.
- **Evidence:** 02b-qt-ceiling:.claude/LEDGER_02b_qt_ceiling.md:21 (QC.2e): "P2.91's fix ran the event loop between the test's steps, but one step, a 16,000-element paste, takes 0.5 to 2 s at its best on CI and longer on a loaded runner, so its window can still read no message for five seconds and be ghosted. ... `TestGraphicsView` runs offscreen under CTest". 0dfa5a6a6's message says the same. CMakeLists.txt:1133-1136 at 02b sets QT_QPA_PLATFORM=offscreen only for TestPointerSnapshot and TestGraphicsView, not TestScene.
- **At the tip:** 05-semantics TestScene.cpp:2091 has the same comment, and CMakeLists.txt still runs TestScene natively.
- **Fix:** Say in the comment that a single large step can still hang the window on a loaded runner. Better, remove the cause: run TestScene (or this function) offscreen under CTest, as Linux already does, since the test needs a paint, not a native window.
- **Verifier:** The quote is exact (02b-qt-ceiling:TestScene.cpp:2058-2060; tip :2091-2092). QC.2e (LEDGER_02b_qt_ceiling.md:21) and 0dfa5a6a6's message say a single 16,000-element paste step can still read no message for five seconds on a loaded runner, so the window can still be ghosted. The comment implies that running the event loop between steps avoids this, and the implication is incomplete. But the remaining hazard is not an unhandled defect. QC.2e records the author's deliberate remedy: 'Any process on the runner's desktop can move the cursor, so the test stops borrowing the system's'. TestGraphicsView runs offscreen (CMakeLists.txt:1134-1136), and git grep shows it is the only test that reads or sets QCursor. So what remains to fix is the comment, not the platform TestScene runs on. Moving all of TestScene offscreen is a larger choice than the evidence requires. Aside: 0dfa5a6a6's message repeats its second paragraph verbatim ('The pointer row borrows the desktop's cursor ... where the cursor is the process's own.' appears twice; see `git show -s 0dfa5a6a6`).
- **Corrected fix:** Reword the comment: the event loop runs between steps so the window does not hang across the whole test, but one 16,000-element paste can still go five seconds without a message on a loaded runner, so no test relies on the desktop's cursor or foreground (TestGraphicsView runs offscreen). Running TestScene offscreen under CTest is optional. While P2.91's commit is being rewritten, remove the duplicated paragraph in 0dfa5a6a6's message.

### VIEW-4 (partly; low; bug; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:128`, commit `f26ea788c (premise); pre-existing`
- **Quote:** void WorkSpace::resizeEvent(QResizeEvent *event)
  {
      QWidget::resizeEvent(event);
- **Problem:** f26ea788c's own premise is that a rect no larger than the viewport makes Qt centre it, and that the scroll bars (range 0 to 0) then do not say where the view is. A view resize puts the view back into that state, because nothing resizes the scene when the view grows. Examples: maximizing the window, or closing a dock, so the viewport grows past the rect's 100-unit margins in scene units.

  What happens: Qt centres the rect, which jumps the view, and middle-drag or space-drag panning does nothing, because the bars clamp to 0. This lasts until the next zoom or edit calls resizeScene(). A new tab starts the same way: its rect is the parentless view's default 640x480, smaller than any normal canvas, so an empty canvas cannot be panned.
- **Evidence:** Workspace.cpp:128-145 and 147-159: neither resizeEvent nor showEvent calls resizeScene().
  Workspace.cpp:58: m_scene.setSceneRect(m_view.rect()), taken before the view is laid out. The ledger's QC.4 repro corner (-68,-48) matches (776-640)/2 and (576-480)/2.
  Qt 6.9.3 qgraphicsview.cpp:391-405: if left >= right, leftIndent is set and hbar->setRange(0, 0).
  GraphicsView.cpp:96-97: panning only setValue()s the bars, which clamp.
  Scene.cpp:869-871: the rect is the visible area + 100 at the last resizeScene().
  This is a static trace; a run settles it. In TestGraphicsView: layOutView 800x600, resizeScene(), view->resize(1600,1000) with a QResizeEvent, then check horizontalScrollBar()->maximum() > minimum(). Expected to be equal.
- **At the tip:** Workspace.cpp at 05-semantics still has no resizeScene() in resizeEvent or showEvent.
- **Fix:** Call m_scene.resizeScene() after the view's resize, for example from GraphicsView::resizeEvent after QGraphicsView::resizeEvent, or from WorkSpace::resizeEvent and showEvent. resizeScene() then keeps the corner and restores the margins. Add a test that panning works after the view grows.
- **Verifier:** The defect is real but pre-existing, and the proposed fix runs in the wrong order.

  Neither WorkSpace::resizeEvent nor showEvent (Workspace.cpp:128-159) calls resizeScene(), and GraphicsView has no resizeEvent override (git grep finds none). When the viewport grows past the rect, which is the visible area plus 100 quantized to 256, recalculateContentSize indents and centres it (qgraphicsview.cpp:391-440, setRange(0,0)). centerView's centerOn then skips that axis (1886-1898), so the view jumps, and panning stops because it only calls setValue() on the bars (GraphicsView.cpp:91-92). A new tab's 640x480 rect is centred the same way.

  The proposed fix calls resizeScene() after QGraphicsView::resizeEvent, or from WorkSpace::resizeEvent. By that point the jump has already happened: the QLayout resizes the child view before WorkSpace::resizeEvent runs, and the base class's resizeEvent centres the rect. resizeScene() would then keep the corner of the already-centred view and lock the jump in. It would restore panning but not the position. The ledger does not record this. Unchanged at 05-semantics.
- **Corrected fix:** Add a GraphicsView::resizeEvent override that grows the scene before calling QGraphicsView::resizeEvent: call Scene::resizeScene() or growSceneOver() with the new viewport size while the scroll offsets still describe the old view. The rect is then never smaller than the viewport when Qt recalculates and applies its resize anchor. Add tests that after the view grows past the rect, the view's centre (the resize anchor) is unchanged and horizontalScrollBar()->maximum() > minimum(). Break the fix once to see them fail.

## Coverage

What each reviewer read and checked, in its own words.

### TESTS

Read all of eb128ee8d (both hunks and its message). Read Tests/Unit/Commands/TestCommands.cpp's testLoadListGrowsLinearly and Tests/Unit/Scene/TestScene.cpp's testUndoOfAPasteGrowsLinearly at 02b-qt-ceiling, plus TestUtils::ThreadCpuTimer (TestUtils.h:361-385, TestUtils.cpp:311-334) and CommandUtils::loadList() (App/Scene/Commands.cpp:36-127). Read ledger rows QC.2, QC.2d and QC.2e, the QC log, and plan 2's rows P2.59, P2.60, P2.91 and P2.97. Found the folded commits with `git log -S` on 01-characterization..02-master-fixes: 0b08731c7 (P2.59's test) and 8fee08df8 (P2.60's fix and test), and read their full diffs and messages; checked 0dfa5a6a6 and 3d66e2c28 for the QC.2e folds. Every cited change hash (eb128ee8d, 0b08731c7, 8fee08df8, 0dfa5a6a6, 3d66e2c28) is an ancestor of 02b-qt-ceiling and its subject fits; the CI and probe hashes (5efc2f0a0, e18b3cd9c, 10ea721bb, c4fa6100b) are off the branch, which the rules allow. Checked the rest of the brief:
  - Both tests use ratios of ratios of thread CPU time, best of nine, with no absolute wall-time bound.
  - Each bound has a recorded broken-on-purpose control in CPU time (P2.97: undo 0.90-1.45 vs 10.4-15.2, bound 5; loadList 0.80-1.05 vs 11.5-25.3, bound 4), and CI's linear readings (1.4-2.2 and 0.5-1.7) leave room under those bounds.
  - Each test makes one qInfo line, so neither comes near QTest's 2,000-message limit. CI runs ctest with -V, so a passing test's line does appear in the logs. Nothing filters the default logging category (Comment::setVerbosity filters only categories 0-5, and no QT_NO_INFO_OUTPUT is defined). The chained QString::arg calls with %5 used twice are correct, and qint64 picks the qlonglong overload on i386.
  - No new test class, so registration is unchanged. TestScene holds the clipboard RESOURCE_LOCK. The Sanitizers workflow (asan, ubsan) was green at 10ea721bb per the ledger.
  - At 05-semantics both tests are unchanged apart from the GraphicElement-to-Element rename.

  Not checked (static review only):
  - The current growth of a cheap quadratic removal in our own undo path. The exact run is given in TESTS-1.
  - Whether TestScene's 16,000-element step still goes past 5 s without reading a message on a loaded Windows runner.
  - macOS's CLOCK_THREAD_CPUTIME_ID resolution at 250 elements.

### LOADER

Read 102a27e60 in full (saved at /tmp/claude-1000/s/255042384893/scratchpad/ceiling-review/LOADER/commit.diff). Also read at 02b-qt-ceiling: Serialization.cpp's writePayload, readPayload and inflatePayload (lines 333-399), the Serialization.h docs, the zlib block and wiredpanda_lib's linking in CMakeLists.txt (lines 270-305 and 440-450), and the payload tests in TestSerialization.cpp (helper at line 40, tests near lines 497-548 and 2325). Read the ClipboardManager paste path too: it reads its header and then deserializes an uncompressed InMemorySnapshot without calling readPayload, which is deliberate and unchanged. Checked the QC.2a row and the log in LEDGER_02b_qt_ceiling.md; every cited hash is an ancestor of the branch with the subject the ledger gives.

  Checked Qt 6.9.3's own source (~/Qt/6.9.3/Src/qtbase/src/corelib/text/qbytearray.cpp):
  - qUncompress turns a header-only input with a nonzero size into invalidCompressedData before allocating anything (lines 797-801).
  - It sends Z_BUF_ERROR to Q_UNREACHABLE (line 676), which matches the commit's reason for replacing it.
  - qCompress of an empty payload writes the 4-byte header alone (line 697).
  - QByteArray(0, Uninitialized).data() points at the static _empty with avail_out 0, so inflate never writes there.

  Also confirmed that Qt's bundled zlib defines Z_PREFIX (3rdparty/zlib/src/zconf.h:12) and that Qt 6.12.0's Linux libQt6Core needs the system libz.so.1.

  Traced inflate's paths:
  - inflateEnd runs on every path after a successful inflateInit.
  - A stream longer than the header says fails with Z_BUF_ERROR; a shorter one ends with Z_STREAM_END but avail_out > 0; a truncated or empty stream fails with Z_BUF_ERROR; a corrupt one fails with Z_DATA_ERROR or Z_NEED_DICT. All of these throw.
  - The sizes fit on i386 (cap 1 GiB < INT_MAX; uInt checked).

  Grepped the whole tree at the branch for qUncompress: none is left, and every reader (Workspace, ICRegistry/ICLoader blobs, the fuzz harnesses FuzzSeed.h and PandaMutator.h, TestFiles) goes through readPayload. At 05-semantics, Tests/Unit/Simulation/TestReferenceNetlist.cpp:504 and :579 still call qUncompress, and Tests/Common/PandaFile.cpp:72 copies inflatePayload. Both come from later branches and are outside this unit.

  Checked zlib availability per platform:
  - Linux: the Ubuntu, i386 container, fresh-deps and dev-container jobs; CI green per the ledger.
  - macOS: the SDK's zlib.
  - Windows MSVC x64 and ARM64: FetchContent of zlib 1.3.2 with /W4 and /WX filtered out and /external:W0 kept; CI green per the ledger.
  - Fuzzer presets: system zlib.
  - AppImage: libz comes from the system.

  Checked for clashes with the names zlib's headers define (Byte, uInt, FAR, OF and others) at the branch and at the tip: none. fix_style puts <zlib.h> in the stdlib group, so the include order is correct.

  Not verifiable statically:
  - The WebAssembly path (FetchContent zlib under emscripten). wasm.yml runs only on pushes to the `wasm` branch, and the commit says that build was checked only on Linux with the condition forced. Settling it takes a run of wasm.yml's "Build WASM" step (`qt-cmake -B build -DCMAKE_BUILD_TYPE=Release -G Ninja && cmake --build build --target wiredpanda`).
  - Qt 6.12's own qUncompress source (only gcc_64 binaries are installed locally).

### BUILD

Read in full: 1295a5fe6 (every file: the 11 workflows, .devcontainer Dockerfile/README/devcontainer.json, CMakeLists.txt, ThemeManager.cpp, Serialization.cpp and TestSerialization.cpp hunks, BUILD*.md, CLAUDE.md, CONTRIBUTING.md, DEVELOPER_GUIDE.md, TestUtils.h) and f28065cf2 (the three BUILD documents). Also read the build and doc hunks of 102a27e60 (zlib), which touch the same files: the Dockerfile, build.yml's i386 job, fresh-deps.yml, BUILD*.md, CMakeLists.txt's FetchContent/find_package(ZLIB), CONTRIBUTING, DEVELOPER_GUIDE and Tests/Fuzz/README.md. Read PLAN/LEDGER_02b at the branch and at 05-semantics, and PLAN_rules' 'nothing in prose only' rule.

  What I checked:
  - `git grep` at 02b-qt-ceiling for 6.9.x, 6.10, 6.11, 3.1.70, aqtversion, 3.3.0, Qt6_9, /opt/Qt and ~/Qt paths. No place still installs or names 6.9.3 where 6.12.0 is meant. The only leftovers are test data (TestUpdateChecker's asset URLs) and comments that describe older Qt on purpose.
  - All 12 install-qt-action steps carry the same full-SHA `aqtsource` (076e1659807d0b362a3ed684d54c2e9c775eb9c7). That pins aqtinstall's own code but not its Python dependencies, which were not pinned under ==3.3.0 either.
  - The 6.8.3 floor entries are still in build.yml (ubuntu-24.04, windows-2025-vs2026, macos-15), as is the i386 Debian job.
  - Arch and module names are the same in build/deploy/codeql/coverage/sanitizers/translate/wasm. `/wd4702` is the only MSVC warning flag, it is global, and zlib's `^(-W|/W)` filter keeps it.
  - Emscripten 5.0.5 matches the local Qt 6.12.0's `QT_EMCC_RECOMMENDED_VERSION "5.0.5"` (~/Qt/6.12.0/gcc_64/lib/cmake/Qt6/QtPublicWasmToolchainHelpers.cmake:56).
  - Qt 6.12 does merge the Wayland plugins: ~/Qt/6.12.0/gcc_64/plugins/platforms has libqwayland.so, while 6.9.3 had libqwayland-egl/-generic. No other file names the old plugins, and the AppImage plugin directory list still exists in 6.12.
  - The qnumeric.h diff between 6.9.3 and 6.12.0 supports the C4702 explanation.
  - The Linux and macOS recipe lines are identical across the three languages.
  - The site's release-asset parser is version-agnostic, so the 'Qt6.12.0' asset names are safe.
  - The ledger's change hashes are ancestors of the branch with their subjects; the CI-run hashes are off the branch, which is allowed.

  Not checkable offline: aqtinstall's commit, the Qt 6.12 Windows installer's component labels, `debug_info` and `wasm_multithread` availability for 6.12 in aqt's split Windows repository, the GitHub runner images' zlib1g-dev, and install-qt-action's cache key. Build's green Windows/Linux/macOS jobs settle what they exercise; the WASM and Deploy workflows were not run (BUILD-1).

### DRAG

I read all of d9a8257eb (saved to /tmp/claude-1000/s/255042384893/scratchpad/ceiling-review/DRAG/commit.diff), and at 02b-qt-ceiling I read the code these files call: Scene.cpp's drawBackground, resizeScene/circuitBoundingRect (f26ea788c), the drag and drop handlers and showDragGhost/hideDragGhost; SceneDropHandler.cpp (handleNewElementDrop, handleCloneDrag, addFromMimeData); ClipboardManager.cpp (buildDragImage, selectionDragPicture, cloneDrag); ElementLabel.cpp; DragPreview.{h,cpp}; GraphicsView.cpp (it has no drag overrides and never calls setInteractive); ElementPalette.cpp (which pixmap each palette label gets); GraphicElement.cpp (snapToGrid, renderBodyBounds, updatePortsProperties); IC.cpp/ICRenderer.cpp (IC body size); VisibilityManager.cpp; Serialization::serialize, Workspace save, Simulation::initialize's item walk, MinimapWidget (what makes it redraw); ThemeManager's scene background; the four new tests. I also read the plan's §2.1/§3 and the QC.1 ledger row.

  Qt facts come from the local Qt 6.9.3 sources (~/Qt/6.9.3/Src). Only headers are installed for 6.12.0: QGraphicsScene::render calls drawBackground; QGraphicsScene::drawBackground fills with backgroundBrush; QGraphicsView::dragLeaveEvent; qcocoadrag.mm's fallback to defaultPixmap(); QWindowsOleDropSource with no pixmap shows the cursor only; QBasicDrag.

  Checked and found sound:
  - The palette ghost's position matches the drop: the same snapToGrid step and the same offset as payload.offset.
  - The clone ghost matches the drop for elements on the grid; the code comment admits off-grid elements.
  - The ghost is removed on drop (before the handlers, so also when a drop fails) and on leave. On cancel Qt sends a DragLeave through QGraphicsView::dragLeaveEvent; no code makes the view non-interactive.
  - The scene owns the ghost, so it goes when the scene is destroyed, and nothing in App calls QGraphicsScene::clear.
  - The ghost stays out of:
    - undo: added with addItem, not through a command;
    - saves and serialization: they filter by type;
    - the selection: no ItemIsSelectable flag;
    - the scene rect: circuitBoundingRect walks elements and connections only;
    - the minimap: it redraws on circuitHasChanged;
    - plan 1's goldens: the ghost exists only during a drag.
  - A drag from another process gets no ghost.
  - Test registration is not needed: the slots are new in an existing class.
  - No unity name clashes: sendDragEvent and dragGhost appear in no other test.
  - Scene.cpp already includes <limits>.
  - The clone test's size comparison works out exactly for the And gate's integer bounds.

  Not settled statically (each needs a run):
  - How the ghost looks on screen (DRAG-1): Ctrl+drag a selection over other elements in the light and dark themes.
  - macOS on Qt 6.12 (DRAG-3): drag from the palette on macOS. Only the 6.9.3 Cocoa source was read.
  - Whether QtWayland's asynchronous leave or drop can arrive after the Scope is cleared. Static reading of QtWayland was not possible, and if it can, the ghost is still deleted on leave.

### COMPLETE

Read at 02b-qt-ceiling: PLAN_02b_qt_ceiling.md and LEDGER_02b_qt_ceiling.md in full; the whole of 1295a5fe6 (the Qt 6.12.0 move), the build, docs and serialization parts of 102a27e60 (zlib), f28065cf2, and the drag parts of d9a8257eb. Grepped the whole tree at 02b-qt-ceiling for 6.9.3 / 6.9 / 6_9 / 6.10 / 6.11 / QT_VERSION_CHECK / Qt6_VERSION / aqtversion / aqtsource / emscripten / wayland plugin names / versioned doc URLs (174 hits, scratch file grep69.txt). I sorted the hits into three groups. The 6.8 floor and its i386 6.8.2 job are intentional. MERGE_QT_TRANSLATIONS at 6.9+ and the EMSCRIPTEN 6.9 find_package are intentional gates. The rest are historical evidence in comments or in earlier plans' records, plus numbers in SVG and golden files. None is a stale "the project uses 6.9.3".

  Workflows read: every workflow (build, codeql, coverage, deploy, fresh-deps, sanitizers, translate, wasm, aur-publish, docs, update-release-data). All Qt installs are 6.12.0 or 6.8.3, and all use the same aqtinstall commit. Also read: the dev container Dockerfile, devcontainer.json and README; BUILD.md in three languages (they agree line for line); CONTRIBUTING; the DEVELOPER_GUIDE setup and CI sections; README in three languages; Packaging/AUR/PKGBUILD; the macOS Info.plist.in.

  Deprecations: grepped the local Qt 6.12.0 headers (~/Qt/6.12.0) for QT_DEPRECATED_VERSION(_X)_6_10/11/12 and QT_DEPRECATED_SINCE(6,10..12), 98 hits. The App/Tests/MCP code uses none of the deprecated identifiers (Qt::Desktop, Key_mu, NavigationMode, compressEvent, State_Editing, readBytes(uint), ThumbnailImage, Q_ENUMS/Q_FLAGS, QWaveDecoder, UnderrunError, QColormap, QDir::Modified, ...). Qt warns on every deprecation by default (QT_WARN_DEPRECATED_UP_TO 0x070000), and CI builds with -Werror and passed.

  Other checks:
  - QDragMoveEvent's QPoint constructor is marked QT_DEPRECATED_VERSION_X_6_16 in 6.12, and TestUtils.h gates on 6.12. Whether 6.11 has the QPointF overload is unverifiable, because no 6.10 or 6.11 headers exist locally. fresh-deps on ubuntu:26.04 (Qt 6.10.2) builds the tests and passed, so I did not report it.
  - Emscripten 5.0.5 is confirmed by ~/Qt/6.12.0/gcc_64/mkspecs/features/wasm/emcc_ver.prf.
  - Qt 6.12 merged the Wayland plugins into libqwayland.so. deploy.yml copies whole plugin directories, so its AppImage is unaffected, and nothing names wayland-egl.
  - The plan's §1.3 list was checked against 1295a5fe6. Every place it names changed. QC.2b is blocked and QC.3 dropped by ruling, so neither is reported.
  - Every change hash in the ledger is an ancestor of the branch with the expected subject. The CI, probe and pre-restack citations are off the branch, which is allowed.

  Not checkable statically:
  - The WebAssembly build (see COMPLETE-2).
  - The macOS package's own Qt6ConfigExtras.cmake. I read the Linux package's copy, which is generated from the same qtbase settings.
  - The site branch's update-release-data.mjs.
  - The repository's branch protection.

### VIEW

I read f26ea788c and 3d66e2c28 in full: their messages, every hunk, and the golden diff (steps 13-16 from f26; every zoom, reset and wheel row from 3d66). I checked each changed golden line against the new arithmetic: in 1 gives 399.2 from qRound(99.75)=100; out 8 gives -80,-60; reset goes from -387,127 to 12,426. Each change is explained by its fix.

  Files read at 02b-qt-ceiling: GraphicsView.cpp/.h, Scene.cpp (cache, resizeScene, growSceneOver, setSceneRectKeepingView, the nudge), Scene.h, SceneDropHandler.cpp, SceneInteraction.cpp (drag and release), Workspace.cpp (constructor, resizeEvent/showEvent, save, both load paths), WorkspaceManager's load paths, MainWindow's zoom slots, Commands.cpp MoveCommand, and GraphicElement::itemChange. Tests read: TestGraphicsView.cpp/.h (the golden test, the wheel and pivot tests, the zoomToFit tests), the new TestScene and TestSceneDropHandler tests, and their CMake registration (the class is offscreen at CMakeLists.txt:1136).

  The ledger and plan for QC.4, QC.4a and QC.2e are read, and every hash they cite is checked to be an ancestor with the right subject.

  Zoom paths traced:
  - wheel, buttons, keys and reset: all go through zoomToLevel.
  - zoom-to-fit: separate code, not fixed (VIEW-3).
  - pinch: the view has no gesture or NativeGesture handling, so a pinch is not a zoom path.
  - menu: whether a menu-triggered zoom pivots on the cursor depends on whether WA_UnderMouse is set when the popup closes. This could not be settled statically and is not reported.

  Resize paths traced: palette drop, copy drop, double-click/search add, paste, nudge, drag and release, zoom, save, both loads, undo/redo (MoveCommand only marks autosave), and view resize (Workspace::resizeEvent never resizes the scene).

  Qt behaviour comes from local Qt 6.9.3 sources (~/Qt/6.9.3/Src): recalculateContentSize, updateScroll, centerView, centerOn, setTransform, resizeEvent, scrollContentsBy, and the queued _q_showOrHideScrollBars in QAbstractScrollArea. Only 6.12.0 headers are installed, so anything that depends on 6.12's implementation of these functions is unverified. The QString::arg(bool/enum) template in the new test was checked against the 6.12 headers and compiles.

  I found no build-ci problem in the new code: no float promotion, sign issues, or windows.h names, and the range loop binds by reference. I found no test that is vacuous or DPR-dependent.

  Not done (static-only review): no builds or test runs. Each finding that needs a run names it.

  At the tip (05-semantics), GraphicsView.cpp changed only zoomToFit's selection outline (4ec68fc80). MoveCommand still only marks autosave, and the SceneInteraction comment and the ledger row are unchanged.

### HIST

Covered all 26 commits in 02a-qt-floor..02b-qt-ceiling. I read the full diffs and messages of the seven code commits: d9a8257eb, 1295a5fe6, f26ea788c, 3d66e2c28, f28065cf2, 102a27e60 and eb128ee8d. For each one I checked that the message matches the diff and that the commit stands on its own. I grepped its own tree for the identifiers it adds or uses, and found none that only a later commit adds: ThreadCpuTimer::unit, ScopedRendering, layOutView, isDraggingElement, and the CMakeSources entries for DragPreview.cpp/.h. I also checked whether any later commit in this plan fixes an earlier one, and whether any comment added by the branch carries history or a defect ID.

  For every docs, restack and ledger commit, I pulled each backticked hash out of the ledger, plan and RENDERING_BASELINE.md at that commit, then ran `git cat-file -e` and `git merge-base --is-ancestor <h> <commit>` on it. Output is in /tmp/claude-1000/s/255042384893/scratchpad/ceiling-review/HIST/anc.txt. No commit message on the branch contains a hash. I traced QC.5's measured-at hash through every commit from 2ef494e2b to the tip, and checked the hashes of the earlier copies (69ad716ea, 97703ffb3, 9b9dcdccf, 59d41bbcd).

  I read the plan and ledger at 02b-qt-ceiling, the rules in PLAN_rules.md, and the four folded plan-2 commits the ledger cites. I checked every finding against 05-semantics.

  I did not build or run anything. The test-coverage claims ("each break fails"), CI's zlib availability on the hosted runners, Emscripten 5.0.5 support, and aqtinstall's master commit could only be settled by a run or by network access. Those questions belong to the other units.

### PLAN

Read in full at 02b-qt-ceiling: .claude/PLAN_02b_qt_ceiling.md, .claude/LEDGER_02b_qt_ceiling.md, .claude/PLAN_rules.md and .claude/RENDERING_BASELINE.md. Read plan 2's ledger at 02-master-fixes (rows P2.59, P2.60 and P2.91, plus the 2026-10-29 log line). QC.2d and QC.2e are recorded there as folds into 0b08731c7, 8fee08df8 and 0dfa5a6a6.

  Checked every hash the ledger cites for existence, subject and ancestry (git merge-base --is-ancestor). All ten change hashes are ancestors of 02b-qt-ceiling with matching subjects: d9a8257eb, 1295a5fe6, 102a27e60, f28065cf2, eb128ee8d, 0b08731c7, 8fee08df8, 0dfa5a6a6, 3d66e2c28, f26ea788c. The CI-run hashes (894efd0bd, 9a586a24d, 10ea721bb) are off the branch, as allowed. e18b3cd9c and 5efc2f0a0 are on probe/qc2d-yardstick. The probes b459df797 and c4fa6100b are on probe/drag-ghost and probe/qc2d-yardstick. 59d41bbcd is not (see PLAN-5). Checked the log's dated lines against each record commit's diff (git show <c> -- .claude/LEDGER_02b_qt_ceiling.md) and against commit dates. Checked that statuses, decisions QC.D1 to QC.D4 and the "Open decisions" line are consistent.

  Checked these claims against the branch's code and CI:
  - §1.3's list of places, using git grep for 6.9 at 02b. Only test data and history comments in TestScene.cpp and TestUpdateChecker.cpp remain outside .claude.
  - QC.D4's pinned aqtinstall commit, present in every install-qt-action step.
  - The 6.12.0 matrix, job names and cache keys.
  - Emscripten 5.0.5 in wasm.yml.
  - The fresh-deps ldd path: libqwayland.so, confirmed against the local ~/Qt/6.12.0 and ~/Qt/6.9.3 plugin directories.
  - The zlib CMake block, the places zlib1g-dev is named, and inflatePayload and its size bounds.
  - The Q_UNREACHABLE in Qt 6.9.3's qUncompress (local ~/Qt/6.9.3/Src qbytearray.cpp:682).
  - TestGraphicsView running offscreen (CMakeLists.txt:1136).
  - DragPreview, the Scene ghost and both QDrag sources, which now set no pixmap.
  - The commits, test counts and golden of QC.1, QC.4 and QC.4a.
  - That RENDERING_BASELINE's numbers match QC.5, that the 02b row is within 0.4% of 02a, and that App/Scripts/CMake do not differ between b060c198a and the tip.

  All findings are unchanged at 05-semantics: the plan and ledger are byte-identical at the tip.

  Not checkable offline: the GitHub run IDs and jobs, branch protection's required-check names (QC.2b's "six"), the Qt bug and Gerrit history, distribution Mutter versions, Qt 6.12's release date, and the Emscripten version Qt 6.12 supports. Running wasm.yml (push to a branch named wasm) and deploy.yml (workflow_dispatch) would settle PLAN-2.
