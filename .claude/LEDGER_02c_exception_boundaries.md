# Ledger: exception boundaries

Tracks the items of `.claude/PLAN_02c_exception_boundaries.md`. The plan says what and why; this file says where each
item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a fix the inventory finds gets the next free
row (`EB.4`, `EB.5`, ...) and a line in the log. Status: `todo`, `doing`, `done` (committed), `blocked` (on what, in
the notes) or `dropped` (why, with the user's decision). The Commits column lists every commit of the item. Every
status change gets a dated line in the log.

**Branch:** `02c-exception-boundaries`, from `02b-qt-ceiling` at `5b783f1f2`, created 2026-10-29.

**Open decisions:** none.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| EB.1 | The inventory of §3: every throw, catch and `guardedSlot()` site, its frames and its class | done | `4e8efa2df`, `1157e6bd5`, `7085bb43d`, `22d243091`, `1677e9b69` | Counts of §1 recounted here. A site whose callers cannot be traced by reading is reached by a probe. `EXCEPTION_INVENTORY.md` holds it: 135 throw sites, 42 catches, 82 `guardedSlot()` uses; the throw sites' paths walked with clangd. Found: EB.5 to EB.9 |
| EB.2 | The checks that keep the rule (§5): the inventory against the sources, a test per fixed site | todo | | Shown to fail: a `PANDACEPTION` added to a command and a `catch` removed each fail the inventory check |
| EB.3 | An AudioBox restored with its sound gone (§4) | done | `fd0f37f44` | Read 2026-10-24, not run: `AudioBox::setAudio()` throws on a missing file and a snapshot restore calls it. It plays its default sound, the path kept (EB.D3). Fixed 2026-10-29: `setAudio()` keeps the path of a sound that is gone or unreadable and plays the built-in sound in its place, and plays the sound again once its file is back (`startAudio()`); opening a file still reports it, through `GraphicElement::reportFailedFiles()`, P2.50's `reportFailedPicture()` made virtual so an AudioBox adds its sound; the editor's picker refuses a file it cannot read before anything changes, which the throw did before. Four tests: the box keeps the path, plays the default, reports it, and plays the sound once it is back (`TestAudioBox`, replacing the test that expected a throw); an undo through the stack with the sound gone restores the path and steps (`TestCommands`); the picker's refusal (`TestElementEditor`); opening a file with the sound gone reports it (`TestWorkspace`). The first three failed on the floor's branch, two with an unhandled Pandaception; the last passes there, holding the report. Shown to fail with the fix put back part by part: no report fails the box's and the file's, no refusal the picker's, no return of the sound the box's. Found while fixing: a sound passed back from `m_failedAudioPath` to `setAudio()` was the member it clears, so the path is copied first. The strings golden gains the picker's two strings; the report keeps `Couldn't load audio: %1 (%2)` in its context. Tip checked 2026-10-29: suite 227/227, eight sources compiled alone, three at `-O3`, `fix_style.py` clean |
| EB.4 | A command whose first `redo()` throws leaks, its change half applied | todo | | Found 2026-10-26 by `fuzz_undo`'s fourth coverage round (plan 2's P2.78), as a leak: an `UpdateCommand` whose snapshot names an IC that no longer resolves throws from `redo()` inside `QUndoStack::push()`, which takes ownership only after `redo()` returns, so the command leaks and what `redo()` did before the throw stays. The harness reached it by removing a blob still in use, which the application never does (it removes one with its ICs, `WorkSpace::removeEmbeddedIC()`); in the application the same throw needs an IC whose file is gone when a command reloads it. Read, not run, in the application. Each command's first `redo()` goes in the inventory (EB.1). Inside an undo macro the same throw also leaves the macro open, every later edit recorded into it, as plan 2's P2.57 (paste) and P2.76 (`createEmbeddedIC()`) did; both now load before the macro opens. The other macros, read 2026-10-27 (plan 2's audit, AU.8): `Workspace.cpp:914`, `PropertyShortcutHandler.cpp:44`, `:145`, `:221`, `:252`, `ElementEditor.cpp:725`, and `:250`, unreachable; none of their commands can throw today (built from live items, loading no file; the shortcuts' `UpdateCommand` reloads only clocks, buzzers, displays and LEDs, never an IC or an AudioBox; a missing picture shows the default since P2.50). Every macro site goes in the inventory with the commands it pushes, so a command that comes to throw closes its macro |
| EB.5 | A command's `undo()`, `redo()` or constructor throws: its broken invariants (an id not on the scene, a snapshot short of what it recorded, a split's or a toggle's target gone) become assertions with a fallback that leaves the scene whole, and its snapshots' reads of the application's own bytes the same | todo | | Found by EB.1 (UNDO, BUILD; the commands' rows and every reader's). The external files a restore names are EB.3 and EB.4 |
| EB.6 | Slots and lambdas connected with no catch reach throws: the open path's (the Examples menu, Recent Files, a file dropped on the scene, a subcircuit link, WebAssembly's open), Edit's clipboard actions, the palette's add, a sub-circuit tab's save to its parent, `ICController::removeICFile()`, and the UI slots of the UI path | todo | | Found by EB.1 (OPEN-Q, PASTE, PALETTE, CHILD, UI). Each catches where the user acted and reports there, or refuses before changing anything |
| EB.7 | The autosave timer's `WorkSpace::autosave()` throws when its file cannot be written, or a sub-circuit does not read to embed | todo | | Found by EB.1 (TIMER). An autosave that fails is an expected condition: it reports once without throwing, and the next tick tries again |
| EB.8 | A drop's handlers read the drag's data, build the element and load a file-backed IC's file with no catch: a drop from another program or another wiRedPanda, or an IC whose file is gone, throws in an event handler | todo | | Found by EB.1 (DROP): `Scene::dropEvent()`, `TrashButton::dropEvent()`, `ICDropZone`'s drag handlers, `IC::loadFromDrop()`. The drop is refused before anything changes, and reported |
| EB.9 | Broken invariants reached from the interface throw: `ElementMetadataRegistry::metadata()` for a type with no metadata, `ElementFactory::buildElement()` for an unknown type, `ElementContextMenu::exec()` for an option it does not know | todo | | Found by EB.1 (UI, CREATE, every path to the factory). Each becomes an assertion with the release build's fallback (§2). An element's built-in sound failing to set was a fourth, gone with EB.3: `AudioBox::setAudio()` throws no more |
| EB.D2 | How the rule is kept (§5) | done | | Decided 2026-10-28 by the user: the inventory checked in CI against the sources, and a test through Qt's frame per fixed site; no `noexcept`, since `notify()` stays the last-resort reporter |
| EB.D3 | What an AudioBox restored with its sound gone plays (§4) | done | | Decided 2026-10-28 by the user: its default sound, the path kept, as P2.50's pictures and plan 3's P3.D5 |

## Log

- 2026-10-24: the plan file and this ledger written on `02-master-fixes`, at the user's ruling (EB.D1); EB.1 `todo`,
  EB.2 and EB.3 `blocked` on EB.D2 and EB.D3.
- 2026-10-26: EB.4 added, `todo`: a command whose first `redo()` throws leaks from `QUndoStack::push()`, found by
  `fuzz_undo`'s fourth coverage round on `02-master-fixes`.
- 2026-10-27: EB.4's notes add the undo macros: a throw inside one leaves it open (plan 2's P2.57, P2.76); the nine
  sites read for plan 2's audit (AU.8), none of whose commands can throw today, go in the inventory.
- 2026-10-28: EB.D2 and EB.D3 decided by the user: the rule kept by the inventory checked against the sources and a
  test per fixed site, no `noexcept`; an AudioBox restored with its sound gone plays its default. EB.2 and EB.3 `todo`.
- 2026-10-29: the branch created from `02b-qt-ceiling` at `10ea721bb`. EB.1 `doing`: the sites recounted (the
  inventory), the entry paths begun; clangd set up for navigation to trace callers.
- 2026-10-29: EB.1's inventory written: every throw, catch and `guardedSlot()` site, the throw
  sites' paths from clangd's call graph. EB.5 to EB.9 found, `todo`.
- 2026-10-29: EB.1 done (`1677e9b69`).
- 2026-10-29: rebased onto `02b-qt-ceiling` at `5b783f1f2`, the ceiling landed (QC.2 done); the hashes above
  re-mapped.
- 2026-10-29: EB.3 done (`fd0f37f44`): the box plays its built-in sound; the inventory's AudioBox site moved to
  `reportFailedFiles()`, and EB.9 loses the built-in sound.
