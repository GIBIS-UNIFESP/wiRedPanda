# Exception inventory (EB.1)

The inventory of `PLAN_02c_exception_boundaries.md` (its §3), item EB.1 of `LEDGER_02c_exception_boundaries.md`.

Taken 2026-10-29 on `02c-exception-boundaries` at the Qt ceiling's tip, with comments and string literals stripped:
135 `throw` sites (123 `PANDACEPTION`s, 11 bare rethrows, one `std::runtime_error`) in 85 functions, 42 `catch` sites
(21 in `App/`, 21 in `MCP/`) and 82 `guardedSlot()` uses, with its definition 83 sites. Every `PANDACEPTION` is
thrown where it is built. The fixes since take their sites out of the tables and keep the lines of the rest current:
EB.5's first slice takes out the commands' ten throws in `Commands.cpp` and its second adds eight catches there; EB.6
adds a catch and its rethrow in `openICInTab()`, EB.7 and EB.8 a catch each; EB.9 takes out three throws and adds the
reader's refusal of a type it cannot build; EB.5 to EB.13 add eleven `guardedSlot()` uses. Recounted 2026-10-30 by
`Scripts/check_exception_inventory.py` (EB.2), which CI runs: 124 throw sites, 53 catches, and 93 `guardedSlot()` uses
with its definition, 94 sites; the base's counts above are the same script's, run on `141c90949`. Recounted 2026-12-20 at
the tip by the same script: 136 throw sites, 55 catches and 94 `guardedSlot()` sites.

Classes (that plan's §2): **B**, below a boundary, caught there; **E**, an expected condition, which needs a fallback, a
refusal before anything changes, or a report where the user acted; **I**, a broken invariant, to be an assertion; **Q**,
reaches a frame Qt owns, which breaks the rule whatever its class.

## Entry paths

Each throw site names the paths that reach it. A path is a boundary (it catches before control returns to Qt) or a frame
Qt owns. The paths come from clangd's incoming calls (`build-clangd`'s index), walked up from each throwing function,
each call judged where it stands: inside a `try` whose `catch` does not rethrow, or inside a `guardedSlot()`, it is
covered; at a connection (`&Class::slot`, or a lambda given to `connect()`) it enters through Qt's dispatch, covered
only when that slot is guarded; otherwise the walk goes on to its caller. A call through a virtual `load()` reaches
every override, so a reader's paths are what any element's `load()` can meet: more than some can reach (a BUILD round
trip reloads every element of a selection that holds a node, and its constructor runs outside the guard), which each fix narrows by reading.

| Path | Where control enters | Boundary? |
|---|---|---|
| CLI | `Main.cpp`'s command-line modes, inside its `try` (`Main.cpp:445`) | Yes |
| OPEN-G | Opening a file through a `guardedSlot()`: the Open dialog (`WorkspaceManager::loadPandaFile`'s callers in `WorkspaceManager.cpp:433`), Reload (`:539`, `:546`), the autosave restore (`loadAutosaveFiles()`, its own catch at `:652`) | Yes |
| OPEN-Q | Opening a file from a frame Qt owns: the Examples menu's lambda (`MainWindow.cpp:262`), `openRecentFile()` (connected at `:1002`), `SceneUiBinder::loadFileRequested` (`:113`; a `.panda` file dropped on the scene, relayed at `SceneUiBinder.cpp:166` and `:170`), `ElementEditor::openSubcircuitFileRequested` (`:392`) and WebAssembly's file-content callback (`WorkspaceManager.cpp:422`). Since EB.6 each calls `WorkspaceManager::openPandaFile()` (`WorkspaceManager.cpp:334`), which runs `loadPandaFile()` inside `guardedSlot()` | Yes (EB.6) |
| UNDO | A command's `undo()` or `redo()`: `QUndoStack::push()` runs the first `redo()`, and `QUndoStack::undo()` and `redo()` the others; QtGui is built without unwinding, so a throw ends the process on macOS (P2.16) even under a `guardedSlot()`. Since EB.5 the scene's Undo and Redo actions call `Scene::undo()` and `redo()` inside `guardedSlot()`, which throw what a dropped command kept once the stack has returned; since EB.13 a push through `Scene::receiveCommand()` reports it, and `pushCommand()` throws it; BeWavedDolphin's are connected straight to its stack (`BeWavedDolphin.cpp:112`, `:113`), which is sound: its one command, `SetCellsCommand`, sets cells and runs the sweep again (`BewavedDolphin::run()`, `WaveformSimulator::sweep()`), which saves, steps and restores the simulation's state and reaches no throw site (read 2026-10-30) | **No** |
| TIMER | The autosave's debounce timer's `timeout` (`Workspace.cpp:80`). Since EB.7 it calls `WorkSpace::autosaveOnTimer()` (`:770`), which runs `autosave()` in a `catch` and reports the first failure of a run inside `guardedSlot()` | Yes (EB.7) |
| WATCH | `ICRegistry::onFileChanged()`, a queued slot wrapped in `guardedSlot()` (`ICRegistry.cpp:104`), its rethrow at `:155` caught there | Yes |
| DROP | A drop's or a drag's event handler: `Scene::dropEvent()` (`Scene.cpp:1468`) to `SceneDropHandler::handleNewElementDrop()` (builds the element, a file-backed IC loading its file, `IC::loadFromDrop()`) and `handleCloneDrag()` (deserializes the drag), `TrashButton`'s and `ICDropZone`'s drag handlers. A drop's data can come from another program or another wiRedPanda. Since EB.8 every payload is read by `readDragDropPayload(const QMimeData *)` (`DragDropPayload.cpp`), which throws nothing, so a drag that does not read is refused while it hovers; the scene's drop runs its handlers inside `guardedSlot()` | Yes (EB.8) |
| PALETTE | The palette's `addElementRequested`, connected to a lambda (`MainWindow.cpp:408`) that calls `Scene::addItem()`, `SceneDropHandler::addFromMimeData()`: builds the element, a file-backed IC loading its file. Since EB.6 the call runs inside `guardedSlot()` | Yes (EB.6) |
| PASTE | Edit's Paste and Duplicate (and Copy, Cut, Delete, Clear Selection), each connected by `connectSceneAction()` (`MainWindow.cpp:455`) to a lambda, and the canvas menu's Paste (`Scene.cpp:1051`): `ClipboardManager::paste()` reads the clipboard, which another program or another wiRedPanda may have written, and deserializes it, reading everything before it changes anything. Since EB.6 both lambdas run the action inside `guardedSlot()` | Yes (EB.6) |
| BUILD | Building a command, in whatever frame builds it: the scene's key, mouse and double-click handlers (`Scene.cpp:1540`, `:1622`, `:1693`), the property shortcuts (`:937` to `:943`), a lambda at `Scene.cpp:158`, the inline label editor's lambdas (`InlineLabelEditor.cpp:73`, `:74`), the element editor's slots that apply an edit and its context menu, and the exercise's and tour's steps. `UpdateCommand`'s constructor runs in the caller's argument expression, before `Scene::receiveCommand()` enters its guard: when the selection holds a wireless-capable element (a node), it reloads every element of the command, old and new, so a throw from that round trip reaches the caller's frame (`InlineLabelEditor.cpp:117`, `ElementEditor.cpp:748`, `Scene.cpp:738` build commands this way). `SplitCommand`'s check of its wire is the same. Since EB.13 each push goes through `Scene::receiveCommand()`, which reports a dropped command inside `guardedSlot()` (`Scene.cpp:680`) | Yes (EB.13) |
| CHILD | A sub-circuit's tab: opened by `WorkspaceManager::openICInTab()` (`WorkspaceManager.cpp:339`) from the scene's `openICRequested` (a lambda, `MainWindow.cpp:110`) and the element editor's Edit Sub-circuit (a lambda, `:385`), and saved into its parent's IC (`WorkSpace::saveChildICBlob()`, `Workspace.cpp:852`, rethrowing at `:893`). Since EB.6 both lambdas open it inside `guardedSlot()`, a blob that does not read closing the tab again (`WorkspaceManager.cpp:364`); the save calls the parent directly from `WorkSpace::save()` (`Workspace.cpp:325`), whose callers are guarded, before the tab is marked saved, instead of through `icBlobSaved` and Qt's signal dispatch | Yes (EB.6) |
| UI | Other slots and handlers with no catch: the main window's `retranslateUi()`, `updateTheme()` and `onCurrentTabChanged()`, the exercise's and the tour's step lambdas (`MainWindow.cpp:1409`, `:1489`), the element editor's `contextMenu()` and `selectionChanged()`, and `ElementTabNavigator`'s event filter. Read for EB.6: they reach the factory's and the metadata's invariants (EB.9), and the context menu and the step lambdas push commands, whose failure `Scene::receiveCommand()` reports since EB.13 (BUILD); the context menu's sub-circuit actions emit signals whose slots are guarded (OPEN-Q, CHILD). `ICController::removeICFile()`, listed here first, is reached only through a guarded lambda | No: EB.9 |
| CREATE | An element's constructor setting its built-in sound (`AudioBox`, `startAudio()`) or reading its metadata (`Buzzer`, every element through `GraphicElement`'s constructor) | Its caller's |
| TEST-ONLY | `ArduinoCodeGen::generateTestbench()`, which only the tests call | n/a |
| MCP | A request, inside `BaseHandler::tryCommand()` (`BaseHandler.h:57`) or the processor's own catches. A command pushed there runs its first `redo()` inside `QUndoStack::push()`, so a throw from it crosses QtGui before the catch: UNDO's case. Since EB.13 its handlers push through `Scene::pushCommand()`, which throws a dropped command's failure once the stack has returned | Yes, except through a command |

## Throw sites

| Site | In | Paths | Class | Disposition |
|---|---|---|---|---|
| `App/BeWavedDolphin/BeWavedDolphin.cpp:490` | `BewavedDolphin::saveToTxt()`: a waveform whose circuit changed | MCP | E | B: stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:615` | `BewavedDolphin::on_actionSetClockWave_triggered()`: no cells selected | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinExporter.cpp:70` | `exportToPdf()`: a PDF that cannot be written | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:26` | `save()`: a waveform file that cannot be written | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:46` | `save()`: a waveform file that cannot be written | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:58` | `load()`: a waveform file that does not read | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:66` | `load()`: a waveform file that does not read | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:84` | `load()`: a waveform file that does not read | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:102` | `parseTerminal()`: a waveform text file that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:111` | `parseTerminal()`: a waveform text file that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:123` | `parseTerminal()`: a waveform text file that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinFile.cpp:140` | `parseTerminal()`: a waveform text file that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:65` | `collect()`: a circuit with no inputs or outputs | MCP | E | B: stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:100` | `collect()`: a circuit with no inputs or outputs | MCP | E | B: stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:108` | `collect()`: a circuit with no inputs or outputs | MCP | E | B: stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:116` | `collect()`: a circuit with no inputs or outputs | MCP | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:36` | `loadBinary()`: a waveform file that does not read | boundaries only | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:46` | `loadBinary()`: a waveform file that does not read | boundaries only | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:94` | `loadCSV()`: a waveform CSV that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:103` | `loadCSV()`: a waveform CSV that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:113` | `loadCSV()`: a waveform CSV that does not parse | boundaries only | E | B: stays |
| `App/BeWavedDolphin/Serializer.cpp:123` | `loadCSV()`: a waveform CSV that does not parse | boundaries only | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:31` | `ArduinoCodeGen::ArduinoCodeGen()`: a file that cannot be opened | MCP | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:197` | `ArduinoCodeGen::generate()`: rethrow (catch at `:194`) | MCP | — | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:788` | `ArduinoCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP, TEST-ONLY | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1017` | `ArduinoCodeGen::emitTruthTable()`: a circuit the generator cannot express | MCP, TEST-ONLY | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1097` | `ArduinoCodeGen::throwPinOverflow()`: more pins than the board has | MCP | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1309` | `ArduinoCodeGen::generateTestbench()`: a testbench file that cannot be opened | TEST-ONLY | E | B: stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1444` | `ArduinoCodeGen::generateTestbench()`: rethrow (catch at `:1441`) | TEST-ONLY | — | B: stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:39` | `SystemVerilogCodeGen::SystemVerilogCodeGen()`: a file that cannot be opened | MCP | E | B: stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:1216` | `SystemVerilogCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP | E | B: stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:1274` | `SystemVerilogCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP | E | B: stays |
| `App/Element/ElementAppearance.cpp:338` | `ElementAppearance::reportFailedPicture()`: a picture that does not load, reported when a file opens (P2.50 made a restore fall back); a restore, and an IC's circuit read inside one, never reach it (EB.14) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6) |
| `App/Element/ElementFactory.cpp:123` | `ElementFactory::buildElement()`: a type with no creator, asserted (EB.9); a stream's type is checked before since EB.9, a drag's since EB.8, a request's by the MCP server | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | I | Q: an assertion, the release build still throwing to the boundary above its caller (EB.9) |
| `App/Element/GraphicElementSerializer.cpp:48` | `GraphicElementSerializer::readPortList()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:52` | `GraphicElementSerializer::readPortList()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:62` | `GraphicElementSerializer::readPortList()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:313` | `GraphicElementSerializer::readRecord()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:335` | `GraphicElementSerializer::readRecord()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:348` | `GraphicElementSerializer::readRecord()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:557` | `GraphicElementSerializer::validateFinitePos()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:575` | `GraphicElementSerializer::validateFiniteAngle()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:591` | `GraphicElementSerializer::validatePortCounts()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:598` | `GraphicElementSerializer::validatePortCounts()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:610` | `GraphicElementSerializer::validateTrailer()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:671` | `GraphicElementSerializer::loadInputPorts()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:706` | `GraphicElementSerializer::loadOutputPorts()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:772` | `GraphicElementSerializer::loadPixmapAppearanceNames()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElementSerializer.cpp:801` | `GraphicElementSerializer::loadPixmapAppearanceName()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/GraphicElements/AudioBox.cpp:167` | `AudioBox::reportFailedFiles()`: a sound that is gone or unreadable, reported when a file opens (EB.3 made `setAudio()` fall back, where this site was, at line 81); a restore, and an IC's circuit read inside one, never reach it (EB.14) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6) |
| `App/Element/GraphicElements/Demux.cpp:245` | `Demux::readTrailer()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/IC.cpp:158` | `IC::load()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:152` | `ICLoader::loadFile()`: an IC's file that is gone or does not read: a snapshot restore reaches it (EB.4) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:228` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read: a snapshot restore reaches it (EB.4) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:239` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read: a snapshot restore reaches it (EB.4) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:246` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read: a snapshot restore reaches it (EB.4) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:330` | `ICLoader::migrateFile()`: an IC's file that cannot be migrated or backed up | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:339` | `ICLoader::migrateFile()`: an IC's file that cannot be migrated or backed up | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Element/ICLoader.cpp:420` | `ICLoader::deserializeAndLoad()`: an IC's file that does not read | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/FileUtils.cpp:103` | `writeHeldFiles()`: a file an IC held, written into a save's folder, that cannot be written | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/IO/FileUtils.h:39` | `copyToDir()`: a file that cannot be copied | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/IO/Serialization.cpp:43` | `readVersionNumber()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:90` | `readBoundedString()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:109` | `readBoundedByteArray()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:129` | `readBoundedStringList()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:146` | `readBoundedKeySequence()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:161` | `readBoundedBitArray()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:232` | `readBoundedVariant()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:264` | `readBoundedVariant()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:291` | `Serialization::readBoundedMetadata()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:294` | `Serialization::readBoundedMetadata()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:311` | `Serialization::readBoundedBlobMap()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:314` | `Serialization::readBoundedBlobMap()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:353` | `Serialization::readPayload()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:365` | `Serialization::readPayload()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:382` | `Serialization::inflatePayload()`: an empty stream that does not read:
| `App/IO/Serialization.cpp:404` | `Serialization::inflatePayload()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:417` | `Serialization::readPandaHeader()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (RegisterBlobCommand parses before its push) |
| `App/IO/Serialization.cpp:464` | `Serialization::readPandaHeader()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (RegisterBlobCommand parses before its push) |
| `App/IO/Serialization.cpp:453` | `Serialization::readPandaHeader()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (RegisterBlobCommand parses before its push) |
| `App/IO/Serialization.cpp:471` | `Serialization::readPandaHeader()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (RegisterBlobCommand parses before its push) |
| `App/IO/Serialization.cpp:492` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | boundaries only | E | B: stays |
| `App/IO/Serialization.cpp:512` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | boundaries only | E | B: stays |
| `App/IO/Serialization.cpp:517` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | boundaries only | E | B: stays |
| `App/IO/Serialization.cpp:535` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | boundaries only | E | B: stays |
| `App/IO/Serialization.cpp:648` | `Serialization::deserialize()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:660` | `Serialization::deserialize()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:669` | `Serialization::deserialize()`: an element type this build cannot build: a newer version's or a retired one (EB.9) | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:682` | `Serialization::deserialize()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:714` | `Serialization::deserialize()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:731` | `Serialization::deserialize()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:784` | `Serialization::createVersionedBackup()`: a backup that cannot be written | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/IO/Serialization.cpp:813` | `Serialization::readPreamble()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (RegisterBlobCommand parses before its push) |
| `App/IO/Serialization.cpp:877` | `Serialization::copyPandaFile()`: a file that cannot be copied | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/IO/Serialization.cpp:896` | `Serialization::copyPandaFile()`: a file that cannot be copied | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/Scene/Commands.cpp:180` | `CommandUtils::abandon()`: a step whose record is gone after a drop: the failure is kept for `Scene::undo()` or `redo()` to throw (EB.21) | BUILD, UNDO, MCP | E | Stays: the scene's kept failure (EB.21) |
| `App/Scene/Commands.cpp:1927` | `RemoveICFileCommand::reportTrashFailure()`: a trash move the system refuses (the file stays on disk) | UI, UNDO | E | B: stays |
| `App/Scene/Commands.cpp:1933` | `RemoveICFileCommand::reportTrashFailure()`: a trash move that names no place (undo cannot bring the file back) | UI, UNDO | E | B: stays |
| `App/Scene/ICRegistry.cpp:155` | `ICRegistry::onFileChanged()`: rethrow (catch at `:152`) | boundaries only | — | B: stays |
| `App/Scene/ICRegistry.cpp:353` | `ICRegistry::embedICsByFile()`: rethrow (catch at `:345`) | boundaries only | — | B: stays |
| `App/Scene/ICRegistry.cpp:375` | `ICRegistry::extractToFile()`: a file that cannot be written | boundaries only | E | B: stays |
| `App/Scene/ICRegistry.cpp:382` | `ICRegistry::extractToFile()`: a file that cannot be written | boundaries only | E | B: stays |
| `App/Scene/ICRegistry.cpp:445` | `ICRegistry::reloadTargetsAtomically()`: rethrow (catch at `:432`) | boundaries only | — | B: stays |
| `App/Scene/ICRegistry.cpp:453` | `ICRegistry::makeBlobSelfContained()`: a sub-circuit that does not read | MCP, OPEN-Q, PASTE | E | Q: OPEN-Q (EB.6); PASTE (EB.6); UNDO: not reached, RegisterBlobCommand's redo stores bytes parsed before the push |
| `App/Scene/Scene.cpp:721` | `Scene::throwCommandFailure()`: the failure a dropped command kept, rethrown to the caller of `undo()`, `redo()` or `pushCommand()`: UNDO and BUILD via `receiveCommand()`, MCP via `pushCommand()`, CHILD via `saveChildICBlob()` | UNDO, BUILD, MCP, CHILD | — | B: stays |
| `App/Scene/SceneDropHandler.cpp:62` | `SceneDropHandler::handleNewElementDrop()`: a dropped sub-circuit this circuit does not hold | boundaries only | E | B: stays |
| `App/Scene/SceneDropHandler.cpp:182` | `SceneDropHandler::addFromMimeData()`: a palette or paste sub-circuit this circuit does not hold | boundaries only | E | B: stays |
| `App/Scene/Workspace.cpp:272` | `WorkSpace::save()`: a sub-circuit tab whose parent circuit was closed: the save fails, the tab stays unsaved | boundaries only | E | B: stays |
| `App/Scene/Workspace.cpp:294` | `WorkSpace::save()`: a sub-circuit that does not read to embed, in a sub-circuit tab's save (`m_isInlineIC`) | CHILD, MCP | E | B: stays |
| `App/Scene/Workspace.cpp:858` | `WorkSpace::saveChildICBlob()`: a sub-circuit whose IC is no longer in the parent circuit: the save fails, the blob has no IC to go to | boundaries only | E | B: stays |
| `App/Scene/Workspace.cpp:863` | `WorkSpace::saveChildICBlob()`: the IC is no longer embedded: the save fails | boundaries only | E | B: stays |
| `App/Scene/Workspace.cpp:383` | `WorkSpace::save()`: a file that cannot be written, or a sub-circuit that does not read to embed | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/Scene/Workspace.cpp:407` | `WorkSpace::save()`: a file that cannot be written, or a sub-circuit that does not read to embed | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/Scene/Workspace.cpp:490` | `WorkSpace::load()`: a file that is gone or does not open | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/Scene/Workspace.cpp:499` | `WorkSpace::load()`: a file that is gone or does not open | MCP, OPEN-Q | E | Q: OPEN-Q (EB.6) |
| `App/Scene/Workspace.cpp:739` | `WorkSpace::autosave()`: an autosave file that cannot be written | TIMER | E | Q: TIMER (EB.7) |
| `App/Scene/Workspace.cpp:750` | `WorkSpace::autosave()`: an autosave file that cannot be written | TIMER | E | Q: TIMER (EB.7) |
| `App/Scene/Workspace.cpp:781` | `WorkSpace::autosaveOnTimer()`: the first failure of a run, rethrown inside `guardedSlot()` (`std::rethrow_exception`) | TIMER | — | Q: TIMER (EB.7) |
| `App/Scene/Workspace.cpp:893` | `WorkSpace::saveChildICBlob()`: rethrow (catch at `:890`); called from `WorkSpace::save()`, whose callers are boundaries (EB.6) | boundaries only | — | B: stays |
| `App/Scene/Workspace.cpp:905` | `WorkSpace::saveChildICBlob()`: rethrow (catch at `:902`); called from `WorkSpace::save()`, whose callers are boundaries (EB.6) | boundaries only | — | B: stays |
| `App/UI/CircuitExporter.cpp:39` | `renderToPdf()`: an export that cannot be written | boundaries only | E | B: stays |
| `App/UI/CircuitExporter.cpp:77` | `renderScaledImage()`: an image too large to render | boundaries only | E | B: stays |
| `App/UI/CircuitExporter.cpp:94` | `renderToImage()`: an image that cannot be written | boundaries only | E | B: stays |
| `App/UI/ExportController.cpp:38` | `ExportController::exportToArduino()`: an export that cannot be written | MCP | E | B: stays |
| `App/UI/ExportController.cpp:44` | `ExportController::exportToArduino()`: an export that cannot be written | MCP | E | B: stays |
| `App/UI/ExportController.cpp:70` | `ExportController::exportToSystemVerilog()`: an export that cannot be written | MCP | E | B: stays |
| `App/UI/ExportController.cpp:76` | `ExportController::exportToSystemVerilog()`: an export that cannot be written | MCP | E | B: stays |
| `App/UI/ExportController.cpp:95` | `ExportController::exportToWaveFormFile()`: an export that cannot be written | boundaries only | E | B: stays |
| `App/UI/ICController.cpp:70` | `ICController::runAsOneStep()`: rethrow (catch at `:67`) | boundaries only | — | B: stays |
| `App/Scene/Commands.cpp:1722` | `RemoveICFileCommand::undo()`: an IC file that could not come back out of the trash (another file took its place): the report is kept for `Scene::undo()` to throw | UNDO | E | Stays: the scene's kept failure (EB.5) |
| `App/UI/ICController.cpp:169` | `ICController::removeICFile()`: a file the trash refuses; its one caller is the trash button's lambda inside `guardedSlot()` (`MainWindow.cpp:427`) | boundaries only | E | B: stays |
| `App/UI/ICController.cpp:177` | `ICController::removeICFile()`: a file the trash named no place for: the report is kept, and `pushCommand()` throws it once the removal is pushed | boundaries only | E | B: stays |
| `App/UI/ICController.cpp:285` | `ICController::embedSelectedIC()`: rethrow (catch at `:283`) | boundaries only | — | B: stays |
| `App/UI/ICController.cpp:344` | `ICController::extractSelectedIC()`: rethrow (catch at `:342`) | boundaries only | — | B: stays |
| `App/UI/ICController.cpp:493` | `ICController::makeSelfContained()`: rethrow (catch at `:491`) | boundaries only | — | B: stays |
| `App/UI/WorkspaceManager.cpp:317` | `WorkspaceManager::loadPandaFile()`: rethrow (catch at `:305`) | MCP, OPEN-Q | — | Q: OPEN-Q (EB.6) |
| `App/UI/WorkspaceManager.cpp:369` | `WorkspaceManager::openICInTab()`: rethrow (catch at `:361`), added by EB.6; its callers are guarded (CHILD) | boundaries only | — | B: stays |
| `App/Wiring/ConnectionSerializer.cpp:40` | `ConnectionSerializer::load()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `App/Wiring/ConnectionSerializer.cpp:50` | `ConnectionSerializer::load()`: a stream that does not read: a file, the clipboard, a drag, an IC's file; from UNDO and BUILD, the snapshot is the application's own | BUILD, CHILD, DROP, MCP, OPEN-Q, PALETTE, PASTE, UI, UNDO | E; I from UNDO and BUILD | Q: BUILD (EB.5); CHILD (EB.6); DROP (EB.8); OPEN-Q (EB.6); PALETTE (EB.6); PASTE (EB.6); UI (EB.6); UNDO (EB.5) |
| `MCP/Server/Core/MCPValidator.cpp:291` | `MCPValidator::qjsonToNlohmann()`: translated for its callers (catch at `:290`) | boundaries only | — | B: stays |

## Catch sites

| Site | In | Catches | Disposition |
|---|---|---|---|
| `MCP/Server/Core/MCPProcessor.cpp:398` | `MCPProcessor::processCommand()` | Any `std::exception` from a request's handler: an error response | Stays: MCP's boundary |
| `MCP/Server/Core/MCPProcessor.cpp:401` | `MCPProcessor::processCommand()` | Anything else: an error response | Stays: MCP's boundary |
| `MCP/Server/Core/MCPValidator.cpp:58` | `MCPValidator::loadSchema()` | The schema's JSON parse error: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:60` | `MCPValidator::loadSchema()` | nlohmann's other errors: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:69` | `MCPValidator::loadSchema()` | The schema validator's errors: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:88` | `MCPValidator::validateCommand()` | A malformed command: an invalid result | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:123` | `MCPValidator::validateResponse()` | A malformed response: an invalid result | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:208` | `MCPValidator::validateAgainstSchema()` | The validator's error: an invalid result with its message | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:290` | `MCPValidator::qjsonToNlohmann()` | nlohmann's parse error, rethrown as `std::runtime_error` (`:291`) | Stays: translates for its callers, `:88` and `:123` |
| `MCP/Server/Handlers/BaseHandler.h:59` | `BaseHandler::tryCommand()` | Any `std::exception` from a handler's body: an error response | Stays: MCP's boundary; it cannot catch a command's first `redo()` on macOS (the MCP path) |
| `MCP/Server/Handlers/BaseHandler.h:62` | `BaseHandler::tryCommand()` | Anything else: an error response | Stays, as `:59` |
| `MCP/Server/Handlers/ConnectionHandler.cpp:109` | `ConnectionHandler::handleConnectElements()` | A throw from pushing the wire's `AddItemsCommand`: an error response | Stays, as `BaseHandler.h:59`: its body is a command's first `redo()`, which must not throw (EB.5) |
| `MCP/Server/Handlers/ConnectionHandler.cpp:112` | `ConnectionHandler::handleConnectElements()` | Anything else, as `:109` | Stays, as `:109` |
| `MCP/Server/Handlers/ElementHandler.cpp:258` | `ElementHandler::handleCreateElement()` | `ElementFactory::buildElement()`'s throw: an error response | Stays: a refusal before anything changes |
| `MCP/Server/Handlers/ElementHandler.cpp:261` | `ElementHandler::handleCreateElement()` | Anything else, as `:258` | Stays |
| `MCP/Server/Handlers/ElementHandler.cpp:291` | `ElementHandler::handleCreateElement()` | A throw from pushing the element's `AddItemsCommand`: the element deleted, an error response | Stays, as `ConnectionHandler.cpp:109` |
| `MCP/Server/Handlers/ElementHandler.cpp:295` | `ElementHandler::handleCreateElement()` | Anything else, as `:291` | Stays, as `:291` |
| `MCP/Server/Handlers/ElementHandler.cpp:431` | `ElementHandler::handleMoveElement()` | A throw from pushing the `MoveCommand`: the position put back, an error response | Stays, as `ConnectionHandler.cpp:109` |
| `MCP/Server/Handlers/ElementHandler.cpp:435` | `ElementHandler::handleMoveElement()` | Anything else, as `:431` | Stays, as `:431` |
| `MCP/Server/Handlers/ICHandler.cpp:277` | `ICHandler::handleListICs()` | A listed IC file that does not load (`IC::loadFile()`): listed as without a valid definition | Stays: a fallback |
| `MCP/Server/Handlers/ICHandler.cpp:288` | `ICHandler::handleListICs()` | A listed file whose header does not read: skipped | Stays: a fallback |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:536` | `BewavedDolphin::exportToPng()` | Anything from `DolphinExporter::exportToPng()`, which throws nothing today: `false` | Stays: a refusal its callers report |
| `App/CodeGen/ArduinoCodeGen.cpp:194` | `ArduinoCodeGen::generate()` | Anything: the partial file removed, rethrown (`:197`) | Stays: cleans up for the export's boundary (EXPORT) |
| `App/CodeGen/ArduinoCodeGen.cpp:1441` | `ArduinoCodeGen::generateTestbench()` | Anything: the stream restored, the file closed, rethrown (`:1444`) | Stays, as `:194` |
| `App/Core/Application.cpp:110` | `Application::notify()` | Any `std::exception` from an event's dispatch: reported | Stays: the last-resort reporter (§2); nothing relies on it |
| `App/Core/Application.h:141` | `Application::guardedSlot()` | Any `std::exception` from the slot's body: reported | Stays: the boundary of every guarded slot |
| `App/Core/DragDropPayload.cpp:43` | `readDragDropPayload(const QMimeData *)` | A payload that does not read: no payload, the drag refused (EB.8) | Stays |
| `App/Element/ICLoader.cpp:546` | `ICLoader::renderPreview()` | A definition that no longer loads: no preview | Stays: a fallback |
| `App/IO/Serialization.cpp:942` | `Serialization::copyPandaFile()` | A copied file whose preamble does not read: its sub-circuits not followed | Stays: a fallback |
| `App/Main.cpp:445` | `main()` | Any `std::exception` from the command-line modes: a message box or stderr | Stays: CLI's boundary |
| `App/Scene/ClipboardManager.cpp:140` | `ClipboardManager::paste()` | A blob registry that does not read: pasted without it | Stays: a fallback; the items' own read refuses the paste when they need a missing blob |
| `App/Scene/ClipboardManager.cpp:144` | `ClipboardManager::paste()` | The legacy registry, as `:140` | Stays, as `:140` |
| `App/Scene/Commands.cpp:478` | `AddItemsCommand::redo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:502` | `DeleteItemsCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:682` | `UpdateCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:704` | `UpdateCommand::redo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:1169` | `MorphCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:1511` | `ChangePortSizeCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:1811` | `UpdateBlobCommand::redo()` | A snapshot that does not read, the registry's blob put back: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/Commands.cpp:1834` | `UpdateBlobCommand::undo()` | A snapshot that does not read, the registry's blob put back: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: EB.5 |
| `App/Scene/ICRegistry.cpp:152` | `ICRegistry::onFileChanged()` | A reload that fails: the scene marked for update, `definitionChanged` emitted, rethrown (`:155`) | Stays: rethrows to its `guardedSlot()` (WATCH) |
| `App/Scene/ICRegistry.cpp:249` | `ICRegistry::renameBlob()` | A blob that does not read, in the rewrite of the references: left as it is, with a warning, and the rename completes | Stays: an expected condition, the rename is made into a copy and committed after it |
| `App/Scene/ICRegistry.cpp:351` | `ICRegistry::embedICsByFile()` | A reload that fails: the new blob removed, rethrown (`:347`) | Stays: rethrows to the IC controller's guarded slots |
| `App/Scene/ICRegistry.cpp:443` | `ICRegistry::reloadTargetsAtomically()` | A target that does not reload: the updated ones rolled back, rethrown (`:434`) | Stays: rolls back for its callers, `:152`, `:345` and the extraction |
| `App/Scene/SceneDropHandler.cpp:106` | `SceneDropHandler::previewPicture()` | An IC that does not load for the drag's ghost: no ghost, refused for the drag (the drop reports it where it lands) | Stays: a refusal; the drop reports the failure |
| `App/Scene/Workspace.cpp:775` | `WorkSpace::autosaveOnTimer()` | An autosave that fails: reported the first time of a run, inside `guardedSlot()` (`:781`), logged after (EB.7) | Stays |
| `App/Scene/Workspace.cpp:890` | `WorkSpace::saveChildICBlob()` | A target that does not reload: rolled back, the blob put back, rethrown (`:893`) | Stays: since EB.6 the child tab's `WorkSpace::save()` calls it directly (`:325`), its callers guarded, instead of through `icBlobSaved` |
| `App/Scene/Workspace.cpp:902` | `WorkSpace::saveChildICBlob()` | A command that drops fails the save: rolled back, the blob put back, rethrown (`:905`) | Stays: as the row above, its callers are guarded |
| `App/UI/ICController.cpp:67` | `ICController::runAsOneStep()` | A throw part way through the edits: those applied pushed as one step, rethrown (`:70`) | Stays: rethrows to the IC controller's guarded slots |
| `App/UI/ICController.cpp:283` | `ICController::embedSelectedIC()` | Anything: the palette refreshed, rethrown (`:285`) | Stays: inside its `guardedSlot()` |
| `App/UI/ICController.cpp:342` | `ICController::extractSelectedIC()` | Anything: the palette refreshed, rethrown (`:344`) | Stays: inside its `guardedSlot()` |
| `App/UI/ICController.cpp:491` | `ICController::makeSelfContained()` | Anything: the embedded list refreshed, rethrown (`:493`) | Stays: inside its `guardedSlot()` |
| `App/UI/WorkspaceManager.cpp:305` | `WorkspaceManager::loadPandaFile()` | A load that fails: the half-loaded tab closed, rethrown (`:317`) | Stays: cleans up for its callers, OPEN-Q's guarded since EB.6 |
| `App/UI/WorkspaceManager.cpp:361` | `WorkspaceManager::openICInTab()` | A blob that does not read: the tab closed, the parent shown again, rethrown (`:369`), added by EB.6 | Stays: cleans up for its callers, which are guarded (CHILD) |
| `App/UI/WorkspaceManager.cpp:652` | `WorkspaceManager::loadAutosaveFiles()` | An autosave that does not load: reported, dropped from the list | Stays: OPEN-G's boundary for autosaves |
| `App/UI/WorkspaceManager.cpp:750` | `WorkspaceManager::closeTab()` | A save on close that fails: reported, then asked whether to close anyway | Stays: a boundary where the user acted |

## `guardedSlot()` uses

Each is the boundary of the slot whose body it wraps, below Qt's frames, so it covers the body whatever calls the slot.
It does not cover a command the body pushes, directly or through the scene: that command's first `redo()` runs inside
`QUndoStack::push()` (UNDO), so the commands themselves must not throw (EB.5). `Application.h:137` is its definition.

| Site | Slot | Disposition |
|---|---|---|
| `App/BeWavedDolphin/BeWavedDolphin.cpp:342` | `BewavedDolphin::on_actionExit_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:582` | `BewavedDolphin::on_actionSetTo0_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:591` | `BewavedDolphin::on_actionSetTo1_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:600` | `BewavedDolphin::on_actionInvert_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:609` | `BewavedDolphin::on_actionSetClockWave_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:647` | `BewavedDolphin::on_actionCombinational_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:694` | `BewavedDolphin::on_actionSetLength_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:742` | `BewavedDolphin::on_actionZoomOut_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:751` | `BewavedDolphin::on_actionZoomIn_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:760` | `BewavedDolphin::on_actionResetZoom_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:800` | `BewavedDolphin::on_actionFitScreen_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:809` | `BewavedDolphin::on_actionClear_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:775` | `BewavedDolphin::on_actionAutoCrop_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:784` | `BewavedDolphin::on_actionCopy_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:824` | `BewavedDolphin::on_actionCut_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:842` | `BewavedDolphin::on_actionPaste_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:859` | `BewavedDolphin::on_actionSave_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:874` | `BewavedDolphin::on_actionSaveAs_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:938` | `BewavedDolphin::on_actionLoad_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1001` | `BewavedDolphin::on_actionShowNumbers_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1012` | `BewavedDolphin::on_actionShowWaveforms_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1021` | `BewavedDolphin::on_actionExportToPng_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1039` | `BewavedDolphin::on_actionExportToPdf_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1057` | `BewavedDolphin::on_actionAbout_triggered()` | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1076` | `BewavedDolphin::on_actionAboutQt_triggered()` | Stays |
| `App/Core/Application.h:137` | Its definition | Stays |
| `App/Scene/ICRegistry.cpp:104` | `ICRegistry::onFileChanged()` | Stays |
| `App/Scene/Scene.cpp:97` | `Scene::Scene()`: the Undo action's lambda (EB.5) | Stays |
| `App/Scene/Scene.cpp:107` | `Scene::Scene()`: the Redo action's lambda (EB.5) | Stays |
| `App/Scene/Scene.cpp:680` | `Scene::receiveCommand()`: every push of the interface (EB.13) | Stays |
| `App/Scene/Scene.cpp:1080` | `Scene::contextMenu()`: the canvas menu's Paste (EB.6) | Stays |
| `App/Scene/Scene.cpp:1523` | `Scene::dropEvent()`: the drop's handlers (EB.8) | Stays |
| `App/Scene/Workspace.cpp:781` | `WorkSpace::autosaveOnTimer()`: the first failure of a run (EB.7) | Stays |
| `App/Simulation/Simulation.cpp:54` | `Simulation::Simulation()` | Stays |
| `App/UI/ExportController.cpp:114` | `ExportController::exportArduinoDialog()` | Stays |
| `App/UI/ExportController.cpp:136` | `ExportController::exportSystemVerilogDialog()` | Stays |
| `App/UI/ExportController.cpp:158` | `ExportController::exportPdfDialog()` | Stays |
| `App/UI/ExportController.cpp:187` | `ExportController::exportImageDialog()` | Stays |
| `App/UI/ICController.cpp:77` | `ICController::addICFromFile()` | Stays |
| `App/UI/ICController.cpp:136` | `ICController::showRemoveICHint()` | Stays |
| `App/UI/ICController.cpp:235` | `ICController::embedSelectedIC()` | Stays |
| `App/UI/ICController.cpp:297` | `ICController::extractSelectedIC()` | Stays |
| `App/UI/ICController.cpp:356` | `ICController::embedICByFile()` | Stays |
| `App/UI/ICController.cpp:397` | `ICController::extractICByBlobName()` | Stays |
| `App/UI/ICController.cpp:435` | `ICController::makeSelfContained()` | Stays |
| `App/UI/ICController.cpp:510` | `ICController::addEmbeddedICFromFile()` | Stays |
| `App/UI/ICController.cpp:543` | `ICController::removeEmbeddedIC()` | Stays |
| `App/UI/MainWindow.cpp:111` | `MainWindow::MainWindow()`: the scene's request to open a sub-circuit (EB.6) | Stays |
| `App/UI/MainWindow.cpp:386` | `MainWindow::setupConnections()`: the element editor's Edit Sub-circuit (EB.6) | Stays |
| `App/UI/MainWindow.cpp:419` | `MainWindow::setupConnections()`: the palette's add (EB.6) | Stays |
| `App/UI/MainWindow.cpp:429` | `MainWindow::setupConnections()` | Stays |
| `App/UI/MainWindow.cpp:459` | `MainWindow::connectSceneAction()`: the Edit menu's scene actions (EB.6) | Stays |
| `App/UI/MainWindow.cpp:494` | `MainWindow::on_actionExit_triggered()` | Stays |
| `App/UI/MainWindow.cpp:548` | `MainWindow::on_actionWires_triggered()` | Stays |
| `App/UI/MainWindow.cpp:558` | `MainWindow::on_actionRotateRight_triggered()` | Stays |
| `App/UI/MainWindow.cpp:567` | `MainWindow::on_actionRotateLeft_triggered()` | Stays |
| `App/UI/MainWindow.cpp:586` | `MainWindow::on_actionAbout_triggered()` | Stays |
| `App/UI/MainWindow.cpp:660` | `MainWindow::on_actionShortcuts_and_Tips_triggered()` | Stays |
| `App/UI/MainWindow.cpp:667` | `MainWindow::on_actionAboutQt_triggered()` | Stays |
| `App/UI/MainWindow.cpp:674` | `MainWindow::on_actionReportTranslationError_triggered()` | Stays |
| `App/UI/MainWindow.cpp:792` | `MainWindow::on_actionSelectAll_triggered()` | Stays |
| `App/UI/MainWindow.cpp:882` | `MainWindow::on_actionGates_triggered()` | Stays |
| `App/UI/MainWindow.cpp:919` | `MainWindow::on_actionZoomIn_triggered()` | Stays |
| `App/UI/MainWindow.cpp:930` | `MainWindow::on_actionZoomOut_triggered()` | Stays |
| `App/UI/MainWindow.cpp:941` | `MainWindow::on_actionResetZoom_triggered()` | Stays |
| `App/UI/MainWindow.cpp:952` | `MainWindow::on_actionZoomToFit_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1103` | `MainWindow::on_actionRestart_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1115` | `MainWindow::on_actionFastMode_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1124` | `MainWindow::on_actionWaveform_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1151` | `MainWindow::on_actionLightTheme_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1159` | `MainWindow::on_actionDarkTheme_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1167` | `MainWindow::on_actionSystemTheme_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1187` | `MainWindow::on_actionFlipHorizontally_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1198` | `MainWindow::on_actionFlipVertically_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1209` | `MainWindow::on_actionAlignLeft_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1220` | `MainWindow::on_actionAlignRight_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1231` | `MainWindow::on_actionAlignTop_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1242` | `MainWindow::on_actionAlignBottom_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1253` | `MainWindow::on_actionAlignHorizontalCenter_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1264` | `MainWindow::on_actionAlignVerticalCenter_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1275` | `MainWindow::on_actionDistributeHorizontally_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1286` | `MainWindow::on_actionDistributeVertically_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1307` | `MainWindow::on_actionFullscreen_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1315` | `MainWindow::on_actionMute_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1328` | `MainWindow::on_actionLabelsUnderIcons_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1337` | `MainWindow::on_actionICPreview_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1345` | `MainWindow::on_actionCheckForUpdates_triggered()` | Stays |
| `App/UI/MainWindow.cpp:1353` | `MainWindow::on_actionShowMinimap_triggered()` | Stays |
| `App/UI/WorkspaceManager.cpp:281` | `WorkspaceManager::newTab()` | Stays |
| `App/UI/WorkspaceManager.cpp:336` | `WorkspaceManager::openPandaFile()` (EB.6) | Stays |
| `App/UI/WorkspaceManager.cpp:406` | `WorkspaceManager::openFile()` | Stays |
| `App/UI/WorkspaceManager.cpp:440` | `WorkspaceManager::saveFile()` | Stays |
| `App/UI/WorkspaceManager.cpp:483` | `WorkspaceManager::saveFileAs()` | Stays |
| `App/UI/WorkspaceManager.cpp:527` | `WorkspaceManager::reloadFile()` | Stays |

## Undo macros

Every `beginMacro()` on the undo stack, its end and what it pushes. A throw from a push that reaches
`Scene::pushCommand()` through `Scene::receiveCommand()` is caught there by `guardedSlot()`, so the macro's end still runs;
`MCP/Server/Handlers/ElementHandler.cpp` pushes with `pushCommand()` directly and closes its macro in a scope guard. The
calls that are not pushes were checked directly: none of them has a throw site in this inventory. Lines at the tip.

| Site | Macro | Pushes inside (through `receiveCommand()` unless noted) | Open after a throw? |
|---|---|---|---|
| `App/Scene/ClipboardManager.cpp:182` to `:194` | `Paste` | `RegisterBlobCommand` per blob; `AddItemsCommand` from `addItems()` | No |
| `App/Scene/ICRegistry.cpp:320` to `:324` | `Add embedded IC` | `RegisterBlobCommand`, `AddItemsCommand` | No |
| `App/Scene/PropertyShortcutHandler.cpp:44` to `:125` | `Cycle element properties` (port sizes, clock, buzzer, colour) | `ChangePortSizeCommand`; `UpdateCommand` from `applyWithUndo()` | No |
| `App/Scene/PropertyShortcutHandler.cpp:145` to `:202` | `Cycle element properties` (port sizes, colour) | `ChangePortSizeCommand`; `UpdateCommand` from `applyWithUndo()` | No |
| `App/Scene/PropertyShortcutHandler.cpp:221` to `:242` | `Morph elements` | `MorphCommand` | No |
| `App/Scene/PropertyShortcutHandler.cpp:251` to `:269` | `Morph elements` | `MorphCommand` | No |
| `App/Scene/Workspace.cpp:946` to `:953` | `Remove embedded IC` | `DeleteItemsCommand`, `RemoveBlobCommand` | No |
| `App/UI/ElementEditor.cpp:745` to `:752` | `Change wireless mode` | `SetPropertyCommand` from `setProperty()`; `DeleteItemsCommand` | No |
| `MCP/Server/Handlers/ElementHandler.cpp:620` to `:625` | `Change wireless mode` | `UpdateCommand`, `DeleteItemsCommand` through `pushCommand()` | No: a scope guard ends the macro |
