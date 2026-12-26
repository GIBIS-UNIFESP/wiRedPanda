# Crash resilience ledger

How to make wiRedPanda resilient to crashes: the bugs found, what to change, and what was already checked.

- **Written:** 2026-12-25. On 2026-12-26 the line numbers were checked again on `after-stack`, where none of this is
  fixed yet.
- **Status:** `to do`, `tried` (works in a copy, not in the repository), `in progress`, `done` (committed), `pushed`.
- **Churn and effort are no concern:** each entry describes the most proper form, not the smallest one.

Most of these crashes are one kind of mistake: code uses an object that is already destroyed, or half destroyed. The
second kind is an error that nobody catches (B5, 4I).

## Overview

| Id | What | Status | Order | In the plans? |
| --- | --- | --- | --- | --- |
| B1 | F2 crashes after closing the tab of a selected text | tried | now | no |
| B2 | F2 edits a text of a hidden tab | tried | now | no |
| B3 | A connection is never removed and piles up | tried | now | 02 |
| B4 | Editing the label of a chip from a file: the simulation uses freed elements | tried | now, first | 02c, in part |
| B5 | Web version: no error is ever caught | to do | now | no |
| B6 | Fewer inputs by keyboard while a wire is being drawn | tried | now | no |
| B7 | Paste in the waveform window with an empty clipboard | tried | now | no |
| B8 | An input changes while the waveform window is open (only MCP) | to do | 2nd | one of two |
| B9 | Undo loses everything if a chip's file is gone | to do | with the stack | 02 |
| B10 | Undo brings back a wire with a loose end | to do | with B6 | no |
| B11 | A waveform window that fails to open stays in memory | to do | any time | not checked |
| 1 | Let the tests see it: asserts also in Release tests | to do | 1st | no |
| 2 | Test what goes to `master` | to do | 1st | not checked |
| 3 | A test that uses the app at random | to do | 2nd | no |
| 4A | One goodbye for a tab and for the window | to do | 1st | no |
| 4B | Ask instead of remembering | to do | 1st | no |
| 4C | Connections that end by themselves | to do | 1st | no |
| 4D | One way out of the circuit | to do | with the stack | plan 10 |
| 4E | Never hold anything while waiting | to do | 3rd | no |
| 4F | Ownership you can see | to do | 3rd, circuit part with the stack | plans 10 to 12, circuit part |
| 4G | Checks that keep it fixed | to do | 1st, together with 4A to 4C | no |
| 4H | A wire being drawn is not part of the circuit | to do | with the stack | not checked |
| 4I | Every error is caught where it happens | to do | with the stack, web part now | 02c |
| 5 | Lose nothing when it still crashes | to do | 2nd | not checked |

For B1, B2 and 1 to 5, "no" means that nothing was found in plans 02c, 10, 11 and 12. They don't mention tabs, the
properties panel or the minimap. For B3 to B10, the code of the branches `02-master-fixes` and
`02c-exception-boundaries` was read.

## Bugs found

### B1: F2 crashes after closing the tab of a selected text

- **Steps:** open two tabs, select a text in one, close that tab, press F2 in the other. The program ends with an
  access violation (`0xC0000005`).
- **Since:** `e8ede1e26` (texts edited on the canvas). Only on `after-stack`, not on `master` or
  `05-semantics`.
- **Cause:** the properties panel keeps its own list of the selected elements (`m_elements`). Neither leaving a tab
  nor binding the next one refreshes it (`ElementEditor::setScene`, `SceneUiBinder::bind`). `renameAction()`
  (`ElementEditor.cpp:182`) then gives a freed element to `Scene::startInlineEdit`.
- **Stack:** `QPointer::operator=`, `InlineLabelEditor::start`, `Scene::startInlineEdit`,
  `ElementEditor::renameAction`, `QAction::trigger`.
- **When it doesn't show:** if the new tab had a selection, `bind()` clears it, and that empties the list by luck.
- **`master`:** it keeps the same old list, but no command was found there that uses it unsafely. This was only read,
  not tested.

### B2: F2 edits a text of a hidden tab

Same cause as B1, but the first tab stays open: select a text, switch to another tab, press F2. The text of the
hidden tab goes into editing, controlled by the scene of the open tab.

### B3: A connection is never removed and piles up

- **Where:** `ElementEditor.cpp:304` connects `Scene::truthTableElementChanged` with a lambda, and line 294
  disconnects it by the name of a function. Qt doesn't match the two, so nothing is removed.
- **Effect:** after returning to a tab 10 times, 2 connections had become 12. Each one redraws the truth table once
  more, so today it only wastes time.
- **Since:** `2fd983786`. Also on `master` and `05-semantics`. Fixed on the plan branches by `f7dd9aef9`, which connects the
  signal to the function again.
- **The others:** all disconnects in `App/` that name a function were compared with their connects. This is the only
  one that doesn't match.

### The fix that was tried

Both changes are in `ElementEditor::setScene`:

```cpp
// B3: remove whatever is connected to the signal
disconnect(m_scene, &Scene::truthTableElementChanged, this, nullptr);

// B1 and B2: last line of the function
setCurrentElements(m_scene ? m_scene->selectedElements() : QList<GraphicElement *>());
```

- **Result, in a Debug copy:** no crash, no editing in the hidden tab, and 1 connection after 10 returns.
- **Tests:** `TestMainWindowGui`, `TestText`, `TestArrow`, `TestFrame` and `TestWorkspace` pass. The complete suite
  was not run with it.
- **One check to rewrite:** `TestElementEditor::testSetScene` fails. It takes "the panel is still visible" as proof
  that the scene is disconnected, but a panel without a scene should hide. It should select an element after
  `setScene(nullptr)` and check that the panel stays hidden.
- **Tests to add:** the steps of B1 and B2 in `TestMainWindowGui`, and the number of connections of B3.
- **Later:** 4B replaces this fix, because the panel won't have a list of its own.

### B4: Editing the label of a chip from a file

- **Steps:** a chip that comes from a file, with memory in it (such as a flip-flop), in a circuit whose signals
  change. Type one letter into its label field. The next step of the simulation uses freed elements.
- **Since:** `dd3d1c98d` (2026-07-01), so in 5.2.0, 5.2.1 and 5.2.2. That commit stopped the full rebuild after each
  small edit, and the rebuild had been hiding this.
- **Cause:** `UpdateCommand` saves the chip and loads it again. `IC::load` then deletes everything inside the chip and
  builds it anew (`IC::resetInternalState`), but `Simulation::m_sequentialElements` still points to the old elements.
- **How often:** 5 of about 25 runs of the random test (point 3), one of them after 8 steps.
- **When it doesn't show:** while no signal changes, because the step ends before it uses the list. Embedded chips are
  safe: they compare their content first and keep it if it is the same.
- **Also expected, not measured:** each letter resets the memory inside the chip.
- **Only a guess:** the heap corruption WIREDPANDA-FP, never explained, could be this.
- **Fix, both parts:**
  1. A label edit must not rebuild the chip. The chip keeps its content while its file has the same bytes.
     `02c-exception-boundaries` and `05-semantics` do this, `02-master-fixes` doesn't.
  2. Whenever a chip does rebuild itself, it tells the simulation (4D).
- **Tried:** only the second part, with `Simulation::invalidate()` in `resetInternalState()`. The random test then found
  no crash. Alone it isn't enough, because it brings back what `dd3d1c98d` fixed: each letter restarts the clocks.
- **Test to add:** the steps above, with an input that changes at each step.

### B5: In the web version no error is ever caught

- **Steps:** open the web version, then Simulation > Waveform with an empty circuit. No message appears, and the browser
  reports an uncaught exception. Tested with the build published on 2026-12-23 (`98f5cad05` on `site`).
- **Cause:** Emscripten ignores `catch` in code compiled without `-fexceptions`. Qt adds that flag only when linking,
  and `CMakeLists.txt:212` doesn't add it to the app's own code.
- **Effect:** each of the more than 100 places that report an error with `throw` fails in silence. Cleanup code is
  skipped too, so a `SimulationBlocker` may never let go, and a tab whose file fails to load may stay open. In this
  test the app could still be used afterwards.
- **Fix:** add `-fexceptions` to the compile options of the web build. Not proven: the test build was stopped before it
  finished. The file gets bigger, so measure its size and speed.
- **Done when:** the same steps show the message, and a browser test in CI checks it.

### B6: Fewer inputs while a wire is being drawn

- **Steps:** select a gate with three inputs, start a wire from the last one and, before it ends, press `[`. The program
  ends with an access violation.
- **Cause:** `ChangePortSizeCommand::redo` (`Commands.cpp:998`) uses the element at the other end of each wire, and this
  wire has none yet.
- **How it was tested:** by calling the function behind the `[` key, not with a real key and mouse.
- **Tried:** each command first cancels the wire that is being drawn (`Scene::receiveCommand`). Undo and redo should do
  the same. 4H removes the cause.

### B7: Paste in the waveform window with an empty clipboard

- **Cause:** `DolphinClipboard.cpp:116` doesn't check whether there is any data. The other places that read the
  clipboard do.
- **Where:** proven only without a screen (the `offscreen` platform). According to Qt's code, the web version is
  affected too, before the first copy and after each Cut, which empties the clipboard. Windows always gives an object.
- **Fix, tried:** return when there is no data.

### B8: An input changes while the waveform window is open

Users can't do this, because the window blocks the main one. An MCP client can.

- **The input is deleted, then its row is selected:** crash in `BewavedDolphin::on_tableView_selectionChanged`
  (`BeWavedDolphin.cpp:256`). Fixed on the plan branches by `2e940558b`.
- **The input gets more ports, then a sweep runs:** reads past the end of a list (`WaveformSimulator.cpp:51`). Not fixed
  anywhere. The window should build its table again, or close, when the circuit changes.

### B9: Undo loses everything if a chip's file is gone

- **Steps:** delete a chip and a gate together, move or break the chip's file, undo. An error appears and nothing comes
  back, not even the gate. Each new try fails in the same way.
- **On macOS** the error probably ends the program, because it passes through Qt (4I).
- **Fix:** on the plan branches (`ff97f15a8`, `64b4fd657`, `c2e52d8fc`): the scene keeps the content of the files.

### B10: Undo brings back a wire with a loose end

Delete a gate while a wire is being drawn from it, then undo: the unfinished wire comes back and stays. It didn't crash
in steps, saving or loading. The fix of B6 should prevent it.

### B11: A waveform window that fails to open stays in memory

`MainWindow.cpp:1148` creates the window, and if the circuit has no inputs or outputs the error skips the rest. The
hidden window stays until the program ends, one more for each try. Nothing was found that still uses it. A
`std::unique_ptr` until `show()` fixes it.

## 1. Let the tests see it

Qt already checks for this mistake ("class destructor may have already run", `qobjectdefs_impl.h`), but only with
asserts on. The Build workflow tests only Release, where they are off. The existing tests showed all three tour
crashes (fixed before the tour was committed again, in `83adc8295`) as failed asserts, but only in a Debug build.

- **Change:** set `QT_FORCE_ASSERTS` for the test build, so that Release tests have asserts too. This also turns on
  the 18 `Q_ASSERT`s in `App/`.
- **Tried once on Windows:** it builds, and the test classes that finished pass (see "Checked and fine"). The Release
  that users get must stay without asserts, so the tests need their own build of the app code.
- **Done when:** the Release tests fail if `~MainWindow` no longer disconnects from the tour's overlay and circuit.

## 2. Test what goes to `master`

A direct push to `master` runs neither the Build nor the Sanitizers workflow (`branches-ignore`).

- **Change:** run both on `master` too.
- **Sanitizers:** the step with the window tests can't fail the workflow (`continue-on-error`,
  `sanitizers.yml:135`), and each test step stops after 15 minutes. With the new examples they probably need longer.
  The window tests should be able to fail the workflow.
- **Done when:** a push to `master` with a failing window test turns red.

## 3. A test that uses the app at random

- **What it does:** open, switch and close tabs, select, undo, start tours, open the waveform window, change the
  language and the theme, and trigger menu actions, all in random order. It runs with asserts on, and in CI also with
  the address sanitizer. Sanitizers run only in CI, not on the developer's computer.
- **Repeatable:** each failure prints its seed.
- **Why the fuzzers don't cover it:** those in `Tests/Fuzz` test files and scene commands, not windows, and CI doesn't
  run them. They should run there too, for a fixed time.
- **A first version was tried**, outside the repository. In a normal build with asserts, it fills freed memory with a
  pattern, so that using it crashes instead of passing by luck.
  - Without fixes it found B4 and B7 within a few steps.
  - With trial fixes for B1 to B4, B6 and B7: 60 runs of 150 steps without a crash.
  - It didn't find B1 or B6 by itself. It has to press keys while the mouse button is down, and use shortcuts right
    after closing a tab.
- **Done when:** it finds B1 and B6 by itself in a build without the fixes.

## 4. Remove the cause

### 4A. One goodbye for a tab and for the window

Today a closing tab is taken apart in several places, and some of them react after it is already destroyed.

- **Handlers of `QObject::destroyed` (4):** `MainWindow.cpp:1152` (waveform window), `:1508` (the tour's circuit),
  `:1516` (the tour's overlay) and `TourOverlay.cpp:237` (dragged data). The last one can stay: it waits for the end
  of a drag and uses nothing of the destroyed object.
- **Change:** `WorkspaceManager` announces "this tab is closing" just before `deleteLater()`
  (`WorkspaceManager.cpp:755`), while the tab is whole. The panel, the tour, the exercise, the waveform window, the
  minimap, the inline editor and the IC preview let go there. Destructors then only free memory.
- **The window:** nothing was found that deletes the main window in normal use (`Main.cpp` creates it with `new`). Its
  destructor runs only in tests and in the command-line modes, so users and tests take different ways out. It needs
  one closing function that both use.
- **Done when:** the first three handlers and the three `disconnect`s in `~MainWindow` are gone.

### 4B. Ask instead of remembering

- **The panel:** it asks the scene for its selection each time, instead of keeping `m_elements`.
- **Elements, ports and wires:** refer to them by id and look them up when needed, as most undo commands already do.
- **`QPointer` only for windows and widgets.** It can't hold ports or wires, which aren't `QObject`s. It also becomes
  empty only at the very end of destruction, so a half-destroyed object still looks alive (see `a76f625cd`).
- **Who keeps a pointer to something it doesn't own:** `ElementEditor` (`m_scene`, `m_elements`), `SceneUiBinder`
  (`m_bound`), `MinimapWidget` (`m_scene`, `m_view`), `WorkspaceManager` (`m_currentTab`), `BewavedDolphin` and
  `WaveformSimulator` (`m_externalScene`, `m_simulation`), `ExerciseOverlay` (`m_engine`), `Scene` (`m_view`).
- **Fine as they are:** the helpers that a scene owns and that point back to it, such as `ClipboardManager` and
  `ConnectionManager`.
- **Done when:** every pointer in that list is an id, a question to the owner, or cleared by 4A.

### 4C. Connections that end by themselves

`App/` has 41 disconnects written by hand, 19 of them in `SceneUiBinder::unbind`. Each must repeat its connect exactly,
and B3 shows what happens when one doesn't.

- **Change:** the connections of a bound tab all belong to one small object. Deleting it removes them all, so there is
  no list to keep in step.
- **Where:** `SceneUiBinder` (19), `MainWindow` (8), `ElementEditor` (5), `ExerciseEngine` (3), then the rest.
- **Done when:** `SceneUiBinder::unbind` and `ElementEditor::setScene` have no `disconnect`.

### 4D. One way out of the circuit

25 places must remember to pause the simulation (`SimulationBlocker`, 16 of them in `Commands.cpp`), and 18 calls tell
it that the circuit changed (`setCircuitUpdateRequired`). Forget one and the simulation can read freed elements, which
caused the WIREDPANDA-H2 crashes.

- **Change:** the item registry already notices every destroyed element (`ItemWithId::~ItemWithId`), so it tells the
  simulation, which drops its lists. The commands no longer have to remember.
- **Inside chips:** an IC keeps its own lists of inner elements, which are not in the registry of the scene. They need
  the same rule. B4 is what happens without it.
- **Plan 10** (§2.7) already reports every added and removed element, also when one is destroyed while registered. Do
  this with the stack, not before.
- **Done when:** a test deletes an element without any command and the simulation still runs safely.

### 4E. Never hold anything while waiting

43 places wait inside a function for a dialog, a menu or a drag. The simulation's timer and the watcher of the IC files
keep running meanwhile, so what the function looked up before may have changed.

| File | Places | File | Places |
| --- | --- | --- | --- |
| `ICController.cpp` | 8 | `FileDialogProvider.cpp` | 2 |
| `BeWavedDolphin.cpp` | 6 | `ElementLabel.cpp` | 1 |
| `MainWindow.cpp` | 6 | `ClipboardManager.cpp` | 1 |
| `UpdateController.cpp` | 5 | `Scene.cpp` | 1 |
| `WorkspaceManager.cpp` | 5 | `ElementContextMenu.cpp` | 1 |
| `Workspace.cpp` | 3 | `TrashButton.cpp` | 1 |
| `ElementEditor.cpp` | 2 | `Main.cpp` | 1 |

- **Change:** the dialog opens without waiting and calls back. The callback looks everything up again, by id.
- **Until then:** after each wait, look things up again instead of using what was found before.
- **First:** `ElementContextMenu.cpp:196` (keeps a list of elements while the menu is open), `WorkspaceManager::closeTab`
  (three questions in a row) and `TrashButton.cpp:62` (asks inside a drop).
- **Seen before:** `e5854ac9e` was such a bug, from the update dialog.
- **No crash was found** in these places today.

### 4F. Ownership you can see

- **Deletes by hand:** 39 in 14 files, most in `Commands.cpp` (8) and `ICLoader.cpp` (7). Each object should have one
  owner, visible in its type: `std::unique_ptr` or a Qt parent.
- **The order in `WorkSpace`:** the view is declared before the scene (`Workspace.h:209`), so the scene is destroyed
  first, while the view still shows it. That caused one of the tour crashes. `~WorkSpace` also has two workarounds for
  the order of destruction: it deletes the minimap by hand and blocks all signals.
  The scene should probably be declared first. Not tried: `Scene::m_view` then has to be cleared before.
- **Casts:** 21 `static_cast`s to an element type. Most come right after a check of the type, but a helper should do
  the check and the cast together.
- **Circuit items** (ports, wires, elements): with the stack, because plans 10 to 12 replace them.
- **Done when:** `delete` appears only in the few files that a check in 4G allows.

### 4G. Checks that keep it fixed

**In CI**, over all of `App/`:

- no new handler of `QObject::destroyed`;
- no `delete` outside the allowed files;
- no new plain member pointer to a `Scene` or a `WorkSpace`, except in the classes that a scene owns;
- every `disconnect` that names a function has a `connect` with the same function. A small script that did this found
  B3. It has to be written again as a script of the project;
- `clang-tidy`, which today covers only `Tests/` and doesn't run in CI. Its checks for null pointers, freed memory and
  moved objects were run once over the 140 files of `App/` and `MCP/`: nothing that crashes. It couldn't read
  `Main.cpp`. So it is cheap to keep, but it doesn't see mistakes like B1 to B7.

**In the tests:** for each kind of element, select it, close or switch the tab, then trigger every menu action. This
would have found B1 and B2.

### 4H. A wire being drawn is not part of the circuit

While the user draws a wire, it is already a real `Connection`, attached to one port and in the scene. So every command,
save, undo and simulation rebuild must expect a wire with a missing end. WIREDPANDA-JD, B6 and B10 come from that.

- **Change:** draw only a preview, which knows its port by id. The real wire is created when both ends are known.
- **Done when:** a `Connection` can't exist in a scene without both ports, and the checks for a missing end are gone.

### 4I. Every error is caught where it happens

An exception that passes through Qt's own code ends the program on macOS. In the web version it is never caught (B5).

- **Found by the random test:** choosing a file that isn't a picture as an element's appearance, and an example that
  fails to load.
- **Found by reading:** the Examples menu, the Exercises menu and opening a sub-circuit are connected without
  `Application::guardedSlot`.
- **Plan 02c** handles this, and its branch already has most of the fixes (see below).
- **Done when:** no slot in `App/` can let an exception out, and a check in CI keeps it so.

### Fixes that wait on the plan branches

They are not on `after-stack`. Don't write them again, they come with the stack.

| Commits | What | Branch |
| --- | --- | --- |
| `ff97f15a8`, `64b4fd657` | Undo when a file is gone (B9) | 02 |
| `2e940558b` | Waveform row of a deleted input (B8) | 02 |
| `f7dd9aef9` | The connection that is never removed (B3) | 02 |
| `83b9a5905` | The buzzer's sound output outlives its generator. Crashed with Qt 6.7.3 | 02 |
| `ee87499c7` | Cut-off files, which older Qt versions can't handle | 02 |
| `267ec194d` | A file with a wire that can't be attached | 02 |
| `e3e724f99`, `21bd369b4` | A paste or an embedded chip that fails leaves an undo step open | 02 |
| `da66aa871`, `ad563ac3f`, `30a99c969`, `a6e0fbbfd`, `1d2423554` | Positions too large for an `int` | 02 |
| `b6f6c4344`, `bb4fb63eb` | Loading and previews of large chips | 02 |
| `4de90b6be`, `428121b61`, `8471dfe24`, `c2e52d8fc` | Undo and redo that fail | 02c |
| `c994248ae`, `ee359b8a0`, `da0ee1486` | Errors when opening and dropping | 02c |
| `7b45f4c01`, `42a31e346`, `b05054fdf` | Errors with embedded chips and chip files | 02c |
| `4f133136e` | A failed autosave loses the one before | 02c |

## 5. Lose nothing when it still crashes

Autosave and Sentry are already there. Missing is a test that kills the app in the middle of an edit, starts it again
and checks that the circuit comes back.

Two more gaps, found by reading and not tested:

- **A crash at every start:** `WorkspaceManager::loadAutosaveFiles` opens the recovered files at start and handles only
  exceptions. If one of them crashes the app, it stays in the list and is opened again at the next start, so the app
  can't be used any more.
  **Change:** note which file is being recovered before opening it, and clear the note after some seconds of running.
  A note that is still there at the next start means that this file crashed the app: skip it, keep it on disk and tell
  the user where it is.
- **Two open copies of the program** share one list of autosaves and no lock. The second one opens the unsaved work of
  the first as "recovered", and closing it there can delete it.
  **Change:** each running copy marks its own autosaves, and only those without a living owner are recovered.

## Older crashes of the same kind

| Commit | What |
| --- | --- |
| `83adc8295` | Three crashes of the tour, when its circuit or its window is closed (fixed inside this commit) |
| `a76f625cd` | The waveform window reads a half-destroyed main window |
| `37f083ec6` | Now and then a crash while the main window is destroyed |
| `8ac93b508` | WIREDPANDA-H2: the simulation runs on freed elements |
| `8c5a7931e` | WIREDPANDA-JD: a wire that was still being drawn |
| `cb02467e1` | Pointers left over in a drag and in the simulation |
| `3da36716f` | Pointers left over in the undo stack |
| `753391ffb` | The waveform window keeps pointers to elements of the scene |
| `11922c42e` | The item registry keeps freed items. Since then they remove themselves |

## Checked and fine

- **Lambdas in connects:** each of the 67 found has a receiver, so none is called after its receiver is gone.
- **Threads:** `App/` has none of its own, so this is not about threads.
- **The waveform window** keeps plain pointers to the scene, but it blocks the main window while it is open, so the
  user can't close the tab under it. Only MCP can (B8).
- **Dragging an IC to the trash** deletes the palette's entry while its own drag is still running. Nothing uses the
  entry after that.
- **Typing in a new text or frame** (`SceneDropHandler.cpp:46`) is called later with a plain pointer to the scene. The
  call belongs to the element, which never outlives its scene, so it is dropped with it.
- **Deleting an element, or the whole window, while its label is being edited** on the canvas (tested), and deleting the
  window while the waveform window is open (tested).
- **Chips inside chips:** 15 levels load and run (tested). Files with more than 16 are refused.
- **Long chains of gates:** the sorting doesn't call itself, so it can't run out of stack.
- **Waveform files, pasted rich text and the update download** check sizes and limits before they use them.
- **Undo of a port change, a split, a morph or a deletion** pauses the simulation while it works.
- **The test suite on Windows with the address sanitizer and asserts:** 190 of 215 classes passed, without a memory
  error. 13 ran out of time and 12 MCP classes ran without their schema file. `TestLevel9*`, `TestICFixtureLayout` and
  `TestSystemVerilogExport` were left out.

## Not looked at yet

- The fuzzers in `Tests/Fuzz` were not run.
- A sound device that disappears while the app runs.
- The current reports in Sentry. The last look at them was in May 2026.

## Open questions

- [ ] Fix B4 now? Recommended: users of the released versions have it. The small fixes of B1 to B3, B6 and B7 could go
  along.
- [ ] Fix B5 now, with a web build to prove it and to measure the size?
- [ ] For B1 to B3: the small fix now, or straight to 4A to 4C?
- [ ] Do 1 to 4C on `after-stack`, or on `master`? B3 and most of the causes are on `master` too. B4 to B7 also belong
  there.
