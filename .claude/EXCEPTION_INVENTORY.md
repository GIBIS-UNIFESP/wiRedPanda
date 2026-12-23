# Exception inventory

Every place in `App/` and `MCP/Server/` that throws, catches, or enters `Application::guardedSlot()`, and what each one
stands on. The rule it keeps (`PLAN_02c_exception_boundaries.md`, §2): nothing thrown reaches a frame Qt owns, since
such a throw ends the process on macOS and is only reported by `Application::notify()` elsewhere.

`Scripts/check_exception_inventory.py` compares the three tables with the sources, by file and line, and CI runs it. At
this commit: 138 throw sites, 55 catch sites and 94 `guardedSlot()` sites, its definition among them. A line number
appears only where that script checks it; the rest of the text names functions.

A throw site's class:

- **E**, an expected condition: a file that does not read, a full disk, another program's bytes. It needs a fallback, a
  refusal before anything changes, or a report where the user acted.
- **I**, a broken invariant: only a defect of the application can bring it about. A lone one is an assertion, with a
  fallback in a release build. The stream readers are I from BUILD and UNDO, whose bytes the application wrote itself,
  and stay throws, since the same code reads what other programs wrote.

## Entry paths

A throw site names the paths that reach it: where control enters from Qt, or from `main()`, and which boundary catches
before control goes back. *Boundaries* stands for callers that are all guarded slots, or MCP's.

| Path | Where control enters | Its boundary |
|---|---|---|
| CLI | `main()`'s command-line modes | `main()`'s own `catch` |
| OPEN | A file opened from the Open and Reload actions, the Examples and Recent Files menus, a file dropped on the scene, an IC's Edit Sub-circuit, the command line's file, the web build's file picker, and the recovery of autosaves | `WorkspaceManager::openPandaFile()` and the actions' slots enter `guardedSlot()`; `loadAutosaveFiles()` catches for each file. `loadPandaFile()` throws to them and to MCP |
| UNDO | A command's `undo()` and `redo()`, the first `redo()` inside `QUndoStack::push()`. QtGui is built without unwinding, so not even a `guardedSlot()` above the stack helps | The command itself: a snapshot that does not read changes nothing, and `CommandUtils::drop()` keeps the exception. `Scene::undo()`, `redo()` and `pushCommand()` throw it once the stack has returned, to the guarded Undo and Redo actions, to `Scene::receiveCommand()`, which reports it, or to MCP. BeWavedDolphin's own stack holds `SetCellsCommand` alone, which reaches no throw site |
| BUILD | A command's constructor, in the frame that builds it | `UpdateCommand`'s, the one that reads a snapshot, catches |
| TIMER | The autosave's debounce timer | `WorkSpace::autosaveOnTimer()` |
| WATCH | `ICRegistry::onFileChanged()`, from the file watcher | Its `guardedSlot()` |
| DROP | The scene's, the trash button's and the palette's drag and drop handlers, whose data another program can write | `readDragDropPayload(const QMimeData *)` throws nothing and refuses what does not read; `Scene::dropEvent()` enters `guardedSlot()`; `SceneDropHandler::previewPicture()` catches |
| PALETTE | An element added from the palette | The main window's lambda enters `guardedSlot()` |
| PASTE | Paste and Duplicate, from the Edit menu and the canvas menu, reading a clipboard that another program can write | Both lambdas enter `guardedSlot()` |
| CHILD | A sub-circuit's tab, opened from the scene or the element editor, and its save into the parent's IC | Both openings enter `guardedSlot()`; the save calls the parent, so its throw reaches the save's own caller |
| UI | The other slots and event handlers: the editor's menu, the theme's and the language's changes, the steps of the exercises and tours | They push through `Scene::receiveCommand()`, and otherwise reach broken invariants alone |
| MCP | A request to the MCP server | `BaseHandler::tryCommand()`, the handlers' own catches, and `MCPProcessor::processCommand()` |
| TEST-ONLY | `ArduinoCodeGen::generateTestbench()`, which only the tests call | None needed |

## Throw sites

A row that stays is caught by the boundary of each path it names.

| Site | In | Paths | Class | Disposition |
|---|---|---|---|---|
| `App/BeWavedDolphin/BeWavedDolphin.cpp:491` | `BewavedDolphin::saveToTxt()`: a waveform whose circuit changed | MCP | E | Stays |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:616` | `BewavedDolphin::on_actionSetClockWave_triggered()`: no cells selected | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinExporter.cpp:70` | `exportToPdf()`: a PDF that cannot be written | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:26` | `save()`: a waveform file that cannot be written | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:46` | `save()`: a waveform file that cannot be written | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:58` | `load()`: a waveform file that does not read | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:66` | `load()`: a waveform file that does not read | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:84` | `load()`: a waveform file that does not read | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:102` | `parseTerminal()`: a waveform text file that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:111` | `parseTerminal()`: a waveform text file that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:123` | `parseTerminal()`: a waveform text file that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinFile.cpp:140` | `parseTerminal()`: a waveform text file that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:65` | `collect()`: a circuit with no inputs or outputs | MCP | E | Stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:100` | `collect()`: a circuit with no inputs or outputs | MCP | E | Stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:108` | `collect()`: a circuit with no inputs or outputs | MCP | E | Stays |
| `App/BeWavedDolphin/DolphinModelBuilder.cpp:116` | `collect()`: a circuit with no inputs or outputs | MCP | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:36` | `loadBinary()`: a waveform file that does not read | Boundaries | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:46` | `loadBinary()`: a waveform file that does not read | Boundaries | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:96` | `loadCSV()`: a waveform CSV that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:105` | `loadCSV()`: a waveform CSV that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:115` | `loadCSV()`: a waveform CSV that does not parse | Boundaries | E | Stays |
| `App/BeWavedDolphin/Serializer.cpp:127` | `loadCSV()`: a waveform CSV that does not parse | Boundaries | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:31` | `ArduinoCodeGen::ArduinoCodeGen()`: a file that cannot be opened | MCP | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:197` | `ArduinoCodeGen::generate()`: rethrow | MCP | — | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:788` | `ArduinoCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP, TEST-ONLY | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1017` | `ArduinoCodeGen::emitTruthTable()`: a circuit the generator cannot express | MCP, TEST-ONLY | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1097` | `ArduinoCodeGen::throwPinOverflow()`: more pins than the board has | MCP | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1309` | `ArduinoCodeGen::generateTestbench()`: a testbench file that cannot be opened | TEST-ONLY | E | Stays |
| `App/CodeGen/ArduinoCodeGen.cpp:1444` | `ArduinoCodeGen::generateTestbench()`: rethrow | TEST-ONLY | — | Stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:39` | `SystemVerilogCodeGen::SystemVerilogCodeGen()`: a file that cannot be opened | MCP | E | Stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:1216` | `SystemVerilogCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP | E | Stays |
| `App/CodeGen/SystemVerilogCodeGen.cpp:1274` | `SystemVerilogCodeGen::assignVariablesRec()`: a circuit the generator cannot express | MCP | E | Stays |
| `App/Element/ElementAppearance.cpp:339` | `ElementAppearance::reportFailedPicture()`: a picture that does not load, when a file opens; a restore shows the default | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI | E | Stays |
| `App/Element/ElementFactory.cpp:123` | `ElementFactory::buildElement()`: a type with no creator; the reader, a drag and the MCP server ask before | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | I | An assertion; a release build throws to the boundary above the caller |
| `App/Element/GraphicElementSerializer.cpp:48` | `GraphicElementSerializer::readPortList()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:52` | `GraphicElementSerializer::readPortList()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:62` | `GraphicElementSerializer::readPortList()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:307` | `GraphicElementSerializer::readRecord()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:329` | `GraphicElementSerializer::readRecord()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:340` | `GraphicElementSerializer::readRecord()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:546` | `GraphicElementSerializer::validateFinitePos()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:564` | `GraphicElementSerializer::validateFiniteAngle()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:580` | `GraphicElementSerializer::validatePortCounts()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:587` | `GraphicElementSerializer::validatePortCounts()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:599` | `GraphicElementSerializer::validateTrailer()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:660` | `GraphicElementSerializer::loadInputPorts()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:695` | `GraphicElementSerializer::loadOutputPorts()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:761` | `GraphicElementSerializer::loadPixmapAppearanceNames()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElementSerializer.cpp:790` | `GraphicElementSerializer::loadPixmapAppearanceName()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/GraphicElements/AudioBox.cpp:165` | `AudioBox::reportFailedFiles()`: a sound that does not load, when a file opens; a restore plays the default | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI | E | Stays |
| `App/Element/GraphicElements/Demux.cpp:245` | `Demux::readTrailer()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/IC.cpp:188` | `IC::load()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Element/ICLoader.cpp:144` | `ICLoader::loadFile()`: an IC's file that is gone or does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:245` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:256` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:263` | `ICLoader::loadFileDirectly()`: an IC's file that is gone or does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:357` | `ICLoader::migrateFile()`: an IC's file that cannot be migrated or backed up | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:366` | `ICLoader::migrateFile()`: an IC's file that cannot be migrated or backed up | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/Element/ICLoader.cpp:452` | `ICLoader::deserializeAndLoad()`: an IC's file that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/IO/FileUtils.cpp:103` | `copyOrWriteFiles()`: an IC file that is gone, not written into a save's folder | Boundaries | E | Stays |
| `App/IO/FileUtils.h:39` | `copyToDir()`: a file that cannot be copied | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:43` | `readVersionNumber()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:90` | `readBoundedString()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:109` | `readBoundedByteArray()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:129` | `readBoundedStringList()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:146` | `readBoundedKeySequence()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:161` | `readBoundedBitArray()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:232` | `readBoundedVariant()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:264` | `readBoundedVariant()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:291` | `Serialization::readBoundedMetadata()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:294` | `Serialization::readBoundedMetadata()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:311` | `Serialization::readBoundedBlobMap()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:314` | `Serialization::readBoundedBlobMap()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:353` | `Serialization::readPayload()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:365` | `Serialization::readPayload()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:382` | `Serialization::inflatePayload()`: an empty payload that declares a size | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:404` | `Serialization::inflatePayload()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:417` | `Serialization::readPandaHeader()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:453` | `Serialization::readPandaHeader()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:464` | `Serialization::readPandaHeader()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:471` | `Serialization::readPandaHeader()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:492` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:512` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:517` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:535` | `Serialization::readDolphinHeader()`: a waveform file or clipboard that does not read | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:648` | `Serialization::deserialize()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:660` | `Serialization::deserialize()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:667` | `Serialization::deserialize()`: an element type this build cannot build: a newer version's or a retired one | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:679` | `Serialization::deserialize()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:710` | `Serialization::deserialize()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:726` | `Serialization::deserialize()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:779` | `Serialization::createVersionedBackup()`: a backup that cannot be written | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E | Stays |
| `App/IO/Serialization.cpp:811` | `Serialization::readPreamble()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/IO/Serialization.cpp:902` | `Serialization::copyPandaFile()`: a file that cannot be copied | Boundaries | E | Stays |
| `App/IO/Serialization.cpp:921` | `Serialization::copyPandaFile()`: a file that cannot be copied | Boundaries | E | Stays |
| `App/Scene/Commands.cpp:180` | `CommandUtils::abandon()`: a step whose elements are gone, after a drop left the history out of step | BUILD, UNDO, MCP | E | Kept, not thrown: `Scene` throws it once the stack has returned |
| `App/Scene/Commands.cpp:1699` | `RemoveICFileCommand::moveToTrash()`: a redo whose file the trash refuses, or takes without naming a place | UNDO | E | Kept, not thrown: `Scene` throws it once the stack has returned |
| `App/Scene/Commands.cpp:1705` | `RemoveICFileCommand::moveToTrash()`: a redo whose file the trash refuses, or takes without naming a place | UNDO | E | Kept, not thrown: `Scene` throws it once the stack has returned |
| `App/Scene/Commands.cpp:1715` | `RemoveICFileCommand::takeOutOfTrash()`: an IC file that does not come back out of the trash | UNDO | E | Kept, not thrown: `Scene` throws it once the stack has returned |
| `App/Scene/ICRegistry.cpp:151` | `ICRegistry::onFileChanged()`: rethrow | Boundaries | — | Stays |
| `App/Scene/ICRegistry.cpp:351` | `ICRegistry::extractToFile()`: a file that cannot be written | Boundaries | E | Stays |
| `App/Scene/ICRegistry.cpp:358` | `ICRegistry::extractToFile()`: a file that cannot be written | Boundaries | E | Stays |
| `App/Scene/ICRegistry.cpp:426` | `ICRegistry::reloadTargetsAtomically()`: rethrow | Boundaries | — | Stays |
| `App/Scene/ICRegistry.cpp:433` | `ICRegistry::makeBlobSelfContained()`: a sub-circuit that does not read | MCP, OPEN, PASTE | E | Stays |
| `App/Scene/Scene.cpp:718` | `Scene::throwCommandFailure()`: the failure a command kept, once the stack has returned | UNDO, BUILD, MCP, CHILD | — | Stays |
| `App/Scene/SceneDropHandler.cpp:50` | `SceneDropHandler::buildElement()`: a sub-circuit this circuit does not hold, dropped or added from the palette | Boundaries | E | Stays |
| `App/Scene/SceneDropHandler.cpp:159` | `SceneDropHandler::addFromMimeData()`: data that names no element to add | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:272` | `WorkSpace::save()`: a sub-circuit tab whose parent circuit was closed: the save fails, the tab stays unsaved | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:296` | `WorkSpace::save()`: a sub-circuit that does not read to embed, in a sub-circuit tab's save (`m_isInlineIC`) | CHILD, MCP | E | Stays |
| `App/Scene/Workspace.cpp:394` | `WorkSpace::save()`: a file that cannot be written, or a sub-circuit that does not read to embed | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:418` | `WorkSpace::save()`: a file that cannot be written, or a sub-circuit that does not read to embed | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:492` | `WorkSpace::load()`: a file that is gone or does not open | MCP, OPEN | E | Stays |
| `App/Scene/Workspace.cpp:501` | `WorkSpace::load()`: a file that is gone or does not open | MCP, OPEN | E | Stays |
| `App/Scene/Workspace.cpp:733` | `WorkSpace::autosave()`: an autosave file that cannot be written | TIMER | E | Stays |
| `App/Scene/Workspace.cpp:744` | `WorkSpace::autosave()`: an autosave file that cannot be written | TIMER | E | Stays |
| `App/Scene/Workspace.cpp:781` | `WorkSpace::autosaveOnTimer()`: the first failure of a run, rethrown inside `guardedSlot()` | Boundaries | — | Stays |
| `App/Scene/Workspace.cpp:858` | `WorkSpace::saveChildICBlob()`: a sub-circuit whose IC is no longer in the parent circuit: the save fails, the blob has no IC to go to | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:863` | `WorkSpace::saveChildICBlob()`: the IC is no longer embedded: the save fails | Boundaries | E | Stays |
| `App/Scene/Workspace.cpp:893` | `WorkSpace::saveChildICBlob()`: rethrow; called from `WorkSpace::save()`, whose callers are boundaries | Boundaries | — | Stays |
| `App/UI/CircuitExporter.cpp:39` | `renderToPdf()`: an export that cannot be written | Boundaries | E | Stays |
| `App/UI/CircuitExporter.cpp:78` | `renderScaledImage()`: an image too large to render | Boundaries | E | Stays |
| `App/UI/CircuitExporter.cpp:95` | `renderToImage()`: an image that cannot be written | Boundaries | E | Stays |
| `App/UI/ExportController.cpp:38` | `ExportController::exportToArduino()`: an export that cannot be written | MCP | E | Stays |
| `App/UI/ExportController.cpp:44` | `ExportController::exportToArduino()`: an export that cannot be written | MCP | E | Stays |
| `App/UI/ExportController.cpp:70` | `ExportController::exportToSystemVerilog()`: an export that cannot be written | MCP | E | Stays |
| `App/UI/ExportController.cpp:76` | `ExportController::exportToSystemVerilog()`: an export that cannot be written | MCP | E | Stays |
| `App/UI/ExportController.cpp:95` | `ExportController::exportToWaveFormFile()`: an export that cannot be written | Boundaries | E | Stays |
| `App/UI/ICController.cpp:95` | `ICController::runAsOneStep()`: rethrow | Boundaries | — | Stays |
| `App/UI/ICController.cpp:195` | `ICController::removeICFile()`: a file the trash refuses; its one caller is the trash button's lambda inside `guardedSlot()` | Boundaries | E | Stays |
| `App/UI/ICController.cpp:200` | `ICController::removeICFile()`: a file the trash takes without naming a place, so Undo cannot take it back | Boundaries | E | Kept, not thrown: the push reports it |
| `App/UI/ICController.cpp:309` | `ICController::embedSelectedIC()`: rethrow | Boundaries | — | Stays |
| `App/UI/ICController.cpp:368` | `ICController::extractSelectedIC()`: rethrow | Boundaries | — | Stays |
| `App/UI/ICController.cpp:515` | `ICController::makeSelfContained()`: rethrow | Boundaries | — | Stays |
| `App/UI/WorkspaceManager.cpp:327` | `WorkspaceManager::loadPandaFile()`: rethrow | MCP, OPEN | — | Stays |
| `App/UI/WorkspaceManager.cpp:369` | `WorkspaceManager::openICInTab()`: rethrow; its callers are guarded (CHILD) | Boundaries | — | Stays |
| `App/Wiring/ConnectionSerializer.cpp:40` | `ConnectionSerializer::load()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `App/Wiring/ConnectionSerializer.cpp:50` | `ConnectionSerializer::load()`: a stream that does not read | BUILD, CHILD, DROP, MCP, OPEN, PALETTE, PASTE, UI, UNDO | E; I from BUILD and UNDO | Stays |
| `MCP/Server/Core/MCPValidator.cpp:291` | `MCPValidator::qjsonToNlohmann()`: translated for its callers | Boundaries | — | Stays |

## Catch sites

| Site | In | Catches | Disposition |
|---|---|---|---|
| `App/BeWavedDolphin/BeWavedDolphin.cpp:537` | `BewavedDolphin::exportToPng()` | Anything from `DolphinExporter::exportToPng()`, which throws nothing today: `false` | Stays: a refusal its callers report |
| `App/CodeGen/ArduinoCodeGen.cpp:194` | `ArduinoCodeGen::generate()` | Anything: the partial file removed, rethrown | Stays: cleans up for the export's boundary |
| `App/CodeGen/ArduinoCodeGen.cpp:1441` | `ArduinoCodeGen::generateTestbench()` | Anything: the stream restored, the file closed, rethrown | Stays, as the row above |
| `App/Core/Application.cpp:134` | `Application::notify()` | Any `std::exception` from an event's dispatch: reported | Stays: the last-resort reporter ; nothing relies on it |
| `App/Core/Application.h:146` | `Application::guardedSlot()` | Any `std::exception` from the slot's body: reported | Stays: the boundary of every guarded slot |
| `App/Core/DragDropPayload.cpp:41` | `readDragDropPayload(const QMimeData *)` | A payload that does not read: no payload, the drag refused | Stays |
| `App/Element/ICLoader.cpp:571` | `ICLoader::renderPreview()` | A definition that no longer loads: no preview | Stays: a fallback |
| `App/IO/Serialization.cpp:967` | `Serialization::copyPandaFile()` | A copied file whose preamble does not read: its sub-circuits not followed | Stays: a fallback |
| `App/Main.cpp:444` | `main()` | Any `std::exception` from the command-line modes: a message box or stderr | Stays: CLI's boundary |
| `App/Scene/ClipboardManager.cpp:142` | `ClipboardManager::paste()` | A blob registry that does not read: pasted without it | Stays: a fallback; the items' own read refuses the paste when they need a missing blob |
| `App/Scene/ClipboardManager.cpp:146` | `ClipboardManager::paste()` | The legacy registry, as the row above | Stays, as the row above |
| `App/Scene/Commands.cpp:466` | `AddItemsCommand::redo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:490` | `DeleteItemsCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:654` | `UpdateCommand::UpdateCommand()` | An old state that does not read into copies: counted as a change of the wireless routing, which is then rebuilt | Stays: a fallback |
| `App/Scene/Commands.cpp:675` | `UpdateCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:695` | `UpdateCommand::redo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:1159` | `MorphCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:1491` | `ChangePortSizeCommand::undo()` | A snapshot that does not read: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:1798` | `UpdateBlobCommand::redo()` | A snapshot that does not read, the registry's blob put back: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/Commands.cpp:1821` | `UpdateBlobCommand::undo()` | A snapshot that does not read, the registry's blob put back: the command drops itself, the scene unchanged, and the scene keeps the exception (`CommandUtils::drop()`) | Stays: the command's own boundary (UNDO) |
| `App/Scene/ICRegistry.cpp:148` | `ICRegistry::onFileChanged()` | A reload that fails: the scene marked for update, `definitionChanged` emitted, rethrown | Stays: rethrows to its `guardedSlot()` (WATCH) |
| `App/Scene/ICRegistry.cpp:424` | `ICRegistry::reloadTargetsAtomically()` | A target that does not reload: the updated ones rolled back, rethrown | Stays: rolls back for its callers, `onFileChanged()`, the embedding and the extraction |
| `App/Scene/SceneDropHandler.cpp:109` | `SceneDropHandler::previewPicture()` | An IC that does not load for the drag's ghost: no ghost, refused for the drag (the drop reports it where it lands) | Stays: a refusal; the drop reports the failure |
| `App/Scene/Workspace.cpp:775` | `WorkSpace::autosaveOnTimer()` | An autosave that fails: reported the first time of a run, inside `guardedSlot()`, logged after | Stays |
| `App/Scene/Workspace.cpp:891` | `WorkSpace::saveChildICBlob()` | A target that does not reload: rolled back, the blob put back, rethrown | Stays: the child tab's `WorkSpace::save()` calls it directly, its callers guarded |
| `App/UI/ICController.cpp:46` | `copyFilesInside()` | A circuit that does not load, read for the files inside it: logged, its own file copied | Stays: the circuit's error is reported where it is placed |
| `App/UI/ICController.cpp:92` | `ICController::runAsOneStep()` | A throw part way through the edits: those applied pushed as one step, rethrown | Stays: rethrows to the IC controller's guarded slots |
| `App/UI/ICController.cpp:307` | `ICController::embedSelectedIC()` | Anything: the palette refreshed, rethrown | Stays: inside its `guardedSlot()` |
| `App/UI/ICController.cpp:366` | `ICController::extractSelectedIC()` | Anything: the palette refreshed, rethrown | Stays: inside its `guardedSlot()` |
| `App/UI/ICController.cpp:513` | `ICController::makeSelfContained()` | Anything: the embedded list refreshed, rethrown | Stays: inside its `guardedSlot()` |
| `App/UI/WorkspaceManager.cpp:325` | `WorkspaceManager::loadPandaFile()` | A load that fails: the half-loaded tab closed, rethrown | Stays: cleans up for its callers, OPEN's guarded |
| `App/UI/WorkspaceManager.cpp:367` | `WorkspaceManager::openICInTab()` | A blob that does not read: the tab closed, the parent shown again, rethrown | Stays: cleans up for its callers, which are guarded (CHILD) |
| `App/UI/WorkspaceManager.cpp:653` | `WorkspaceManager::loadAutosaveFiles()` | An autosave that does not load: reported, dropped from the list | Stays: OPEN's boundary for autosaves |
| `App/UI/WorkspaceManager.cpp:766` | `WorkspaceManager::closeTab()` | A save on close that fails: reported, then asked whether to close anyway | Stays: a boundary where the user acted |
| `MCP/Server/Core/MCPProcessor.cpp:398` | `MCPProcessor::processCommand()` | Any `std::exception` from a request's handler: an error response | Stays: MCP's boundary |
| `MCP/Server/Core/MCPProcessor.cpp:401` | `MCPProcessor::processCommand()` | Anything else: an error response | Stays: MCP's boundary |
| `MCP/Server/Core/MCPValidator.cpp:58` | `MCPValidator::loadSchema()` | The schema's JSON parse error: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:60` | `MCPValidator::loadSchema()` | nlohmann's other errors: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:69` | `MCPValidator::loadSchema()` | The schema validator's errors: `false` | Stays: a fallback |
| `MCP/Server/Core/MCPValidator.cpp:88` | `MCPValidator::validateCommand()` | A malformed command: an invalid result | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:123` | `MCPValidator::validateResponse()` | A malformed response: an invalid result | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:208` | `MCPValidator::validateAgainstSchema()` | The validator's error: an invalid result with its message | Stays: a refusal |
| `MCP/Server/Core/MCPValidator.cpp:290` | `MCPValidator::qjsonToNlohmann()` | nlohmann's parse error, rethrown as `std::runtime_error` | Stays: translates for `validateCommand()` and `validateResponse()` |
| `MCP/Server/Handlers/BaseHandler.h:59` | `BaseHandler::tryCommand()` | Any `std::exception` from a handler's body: an error response | Stays: MCP's boundary |
| `MCP/Server/Handlers/BaseHandler.h:62` | `BaseHandler::tryCommand()` | Anything else: an error response | Stays, as the row above |
| `MCP/Server/Handlers/ConnectionHandler.cpp:109` | `ConnectionHandler::handleConnectElements()` | A throw from pushing the wire's `AddItemsCommand`: an error response | Stays: MCP's boundary |
| `MCP/Server/Handlers/ConnectionHandler.cpp:112` | `ConnectionHandler::handleConnectElements()` | Anything else, as the row above | Stays, as the row above |
| `MCP/Server/Handlers/ElementHandler.cpp:260` | `ElementHandler::handleCreateElement()` | `ElementFactory::buildElement()`'s throw: an error response | Stays: a refusal before anything changes |
| `MCP/Server/Handlers/ElementHandler.cpp:263` | `ElementHandler::handleCreateElement()` | Anything else, as the row above | Stays |
| `MCP/Server/Handlers/ElementHandler.cpp:293` | `ElementHandler::handleCreateElement()` | A throw from pushing the element's `AddItemsCommand`: the element deleted, an error response | Stays: MCP's boundary |
| `MCP/Server/Handlers/ElementHandler.cpp:297` | `ElementHandler::handleCreateElement()` | Anything else, as the row above | Stays, as the row above |
| `MCP/Server/Handlers/ElementHandler.cpp:431` | `ElementHandler::handleMoveElement()` | A throw from pushing the `MoveCommand`: the position put back, an error response | Stays: MCP's boundary |
| `MCP/Server/Handlers/ElementHandler.cpp:435` | `ElementHandler::handleMoveElement()` | Anything else, as the row above | Stays, as the row above |
| `MCP/Server/Handlers/ICHandler.cpp:277` | `ICHandler::handleListICs()` | A listed IC file that does not load (`IC::loadFile()`): listed as without a valid definition | Stays: a fallback |
| `MCP/Server/Handlers/ICHandler.cpp:288` | `ICHandler::handleListICs()` | A listed file whose header does not read: skipped | Stays: a fallback |

## `guardedSlot()` uses

Each is the boundary of the slot whose body it wraps. It does not cover a command's first `redo()`, which runs inside
`QUndoStack::push()` (UNDO).

| Site | Slot |
|---|---|
| `App/BeWavedDolphin/BeWavedDolphin.cpp:343` | `BewavedDolphin::on_actionExit_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:583` | `BewavedDolphin::on_actionSetTo0_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:592` | `BewavedDolphin::on_actionSetTo1_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:601` | `BewavedDolphin::on_actionInvert_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:610` | `BewavedDolphin::on_actionSetClockWave_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:648` | `BewavedDolphin::on_actionCombinational_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:684` | `BewavedDolphin::on_actionSetLength_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:727` | `BewavedDolphin::on_actionZoomOut_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:736` | `BewavedDolphin::on_actionZoomIn_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:745` | `BewavedDolphin::on_actionResetZoom_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:760` | `BewavedDolphin::on_actionFitScreen_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:769` | `BewavedDolphin::on_actionClear_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:785` | `BewavedDolphin::on_actionAutoCrop_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:794` | `BewavedDolphin::on_actionCopy_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:809` | `BewavedDolphin::on_actionCut_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:827` | `BewavedDolphin::on_actionPaste_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:844` | `BewavedDolphin::on_actionSave_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:859` | `BewavedDolphin::on_actionSaveAs_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:923` | `BewavedDolphin::on_actionLoad_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:986` | `BewavedDolphin::on_actionShowNumbers_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:997` | `BewavedDolphin::on_actionShowWaveforms_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1006` | `BewavedDolphin::on_actionExportToPng_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1024` | `BewavedDolphin::on_actionExportToPdf_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1042` | `BewavedDolphin::on_actionAbout_triggered()` |
| `App/BeWavedDolphin/BeWavedDolphin.cpp:1061` | `BewavedDolphin::on_actionAboutQt_triggered()` |
| `App/Core/Application.h:142` | Its definition |
| `App/Scene/ICRegistry.cpp:102` | `ICRegistry::onFileChanged()` |
| `App/Scene/Scene.cpp:95` | `Scene::Scene()`: the Undo action's lambda |
| `App/Scene/Scene.cpp:105` | `Scene::Scene()`: the Redo action's lambda |
| `App/Scene/Scene.cpp:677` | `Scene::receiveCommand()`: every push of the interface |
| `App/Scene/Scene.cpp:1078` | `Scene::contextMenu()`: the canvas menu's Paste |
| `App/Scene/Scene.cpp:1516` | `Scene::dropEvent()`: the drop's handlers |
| `App/Scene/Workspace.cpp:781` | `WorkSpace::autosaveOnTimer()`: the first failure of a run |
| `App/Simulation/Simulation.cpp:54` | `Simulation::Simulation()` |
| `App/UI/ExportController.cpp:114` | `ExportController::exportArduinoDialog()` |
| `App/UI/ExportController.cpp:136` | `ExportController::exportSystemVerilogDialog()` |
| `App/UI/ExportController.cpp:158` | `ExportController::exportPdfDialog()` |
| `App/UI/ExportController.cpp:187` | `ExportController::exportImageDialog()` |
| `App/UI/ICController.cpp:102` | `ICController::addICFromFile()` |
| `App/UI/ICController.cpp:162` | `ICController::showRemoveICHint()` |
| `App/UI/ICController.cpp:259` | `ICController::embedSelectedIC()` |
| `App/UI/ICController.cpp:321` | `ICController::extractSelectedIC()` |
| `App/UI/ICController.cpp:380` | `ICController::embedICByFile()` |
| `App/UI/ICController.cpp:419` | `ICController::extractICByBlobName()` |
| `App/UI/ICController.cpp:457` | `ICController::makeSelfContained()` |
| `App/UI/ICController.cpp:550` | `ICController::addEmbeddedICFromFile()` |
| `App/UI/ICController.cpp:582` | `ICController::removeEmbeddedIC()` |
| `App/UI/MainWindow.cpp:114` | `MainWindow::MainWindow()`: the scene's request to open a sub-circuit |
| `App/UI/MainWindow.cpp:389` | `MainWindow::setupConnections()`: the element editor's Edit Sub-circuit |
| `App/UI/MainWindow.cpp:422` | `MainWindow::setupConnections()`: the palette's add |
| `App/UI/MainWindow.cpp:432` | `MainWindow::setupConnections()` |
| `App/UI/MainWindow.cpp:462` | `MainWindow::connectSceneAction()`: the Edit menu's scene actions |
| `App/UI/MainWindow.cpp:497` | `MainWindow::on_actionExit_triggered()` |
| `App/UI/MainWindow.cpp:549` | `MainWindow::on_actionWires_triggered()` |
| `App/UI/MainWindow.cpp:559` | `MainWindow::on_actionRotateRight_triggered()` |
| `App/UI/MainWindow.cpp:568` | `MainWindow::on_actionRotateLeft_triggered()` |
| `App/UI/MainWindow.cpp:592` | `MainWindow::on_actionAbout_triggered()` |
| `App/UI/MainWindow.cpp:666` | `MainWindow::on_actionShortcuts_and_Tips_triggered()` |
| `App/UI/MainWindow.cpp:673` | `MainWindow::on_actionAboutQt_triggered()` |
| `App/UI/MainWindow.cpp:680` | `MainWindow::on_actionReportTranslationError_triggered()` |
| `App/UI/MainWindow.cpp:798` | `MainWindow::on_actionSelectAll_triggered()` |
| `App/UI/MainWindow.cpp:888` | `MainWindow::on_actionGates_triggered()` |
| `App/UI/MainWindow.cpp:925` | `MainWindow::on_actionZoomIn_triggered()` |
| `App/UI/MainWindow.cpp:936` | `MainWindow::on_actionZoomOut_triggered()` |
| `App/UI/MainWindow.cpp:947` | `MainWindow::on_actionResetZoom_triggered()` |
| `App/UI/MainWindow.cpp:958` | `MainWindow::on_actionZoomToFit_triggered()` |
| `App/UI/MainWindow.cpp:1109` | `MainWindow::on_actionRestart_triggered()` |
| `App/UI/MainWindow.cpp:1121` | `MainWindow::on_actionFastMode_triggered()` |
| `App/UI/MainWindow.cpp:1130` | `MainWindow::on_actionWaveform_triggered()` |
| `App/UI/MainWindow.cpp:1157` | `MainWindow::on_actionLightTheme_triggered()` |
| `App/UI/MainWindow.cpp:1165` | `MainWindow::on_actionDarkTheme_triggered()` |
| `App/UI/MainWindow.cpp:1173` | `MainWindow::on_actionSystemTheme_triggered()` |
| `App/UI/MainWindow.cpp:1193` | `MainWindow::on_actionFlipHorizontally_triggered()` |
| `App/UI/MainWindow.cpp:1204` | `MainWindow::on_actionFlipVertically_triggered()` |
| `App/UI/MainWindow.cpp:1215` | `MainWindow::on_actionAlignLeft_triggered()` |
| `App/UI/MainWindow.cpp:1226` | `MainWindow::on_actionAlignRight_triggered()` |
| `App/UI/MainWindow.cpp:1237` | `MainWindow::on_actionAlignTop_triggered()` |
| `App/UI/MainWindow.cpp:1248` | `MainWindow::on_actionAlignBottom_triggered()` |
| `App/UI/MainWindow.cpp:1259` | `MainWindow::on_actionAlignHorizontalCenter_triggered()` |
| `App/UI/MainWindow.cpp:1270` | `MainWindow::on_actionAlignVerticalCenter_triggered()` |
| `App/UI/MainWindow.cpp:1281` | `MainWindow::on_actionDistributeHorizontally_triggered()` |
| `App/UI/MainWindow.cpp:1292` | `MainWindow::on_actionDistributeVertically_triggered()` |
| `App/UI/MainWindow.cpp:1313` | `MainWindow::on_actionFullscreen_triggered()` |
| `App/UI/MainWindow.cpp:1321` | `MainWindow::on_actionMute_triggered()` |
| `App/UI/MainWindow.cpp:1334` | `MainWindow::on_actionLabelsUnderIcons_triggered()` |
| `App/UI/MainWindow.cpp:1343` | `MainWindow::on_actionICPreview_triggered()` |
| `App/UI/MainWindow.cpp:1351` | `MainWindow::on_actionCheckForUpdates_triggered()` |
| `App/UI/MainWindow.cpp:1359` | `MainWindow::on_actionShowMinimap_triggered()` |
| `App/UI/WorkspaceManager.cpp:285` | `WorkspaceManager::newTab()` |
| `App/UI/WorkspaceManager.cpp:304` | `WorkspaceManager::openPandaFile()` |
| `App/UI/WorkspaceManager.cpp:407` | `WorkspaceManager::openFile()` |
| `App/UI/WorkspaceManager.cpp:441` | `WorkspaceManager::saveFile()` |
| `App/UI/WorkspaceManager.cpp:484` | `WorkspaceManager::saveFileAs()` |
| `App/UI/WorkspaceManager.cpp:530` | `WorkspaceManager::reloadFile()` |

## Undo macros

A throw between `beginMacro()` and `endMacro()` would leave the macro open and every later edit a step of it. Each push
inside one goes through `Scene::receiveCommand()`, which reports a failure and returns, except as noted, and what else
can throw runs before the macro opens.

| Opened in | Macro | Pushes |
|---|---|---|
| `ClipboardManager::paste()` | Paste | `RegisterBlobCommand` for each blob, `AddItemsCommand` |
| `ICRegistry::createEmbeddedIC()` | Add embedded IC | `RegisterBlobCommand`, `AddItemsCommand` |
| `PropertyShortcutHandler::adjustMainProperty()` and `PropertyShortcutHandler::adjustSecondaryProperty()` | Cycle element properties | `ChangePortSizeCommand`, `UpdateCommand` |
| `PropertyShortcutHandler::nextElement()` and `PropertyShortcutHandler::prevElement()` | Morph elements | `MorphCommand` |
| `WorkSpace::removeEmbeddedIC()` | Remove embedded IC | `DeleteItemsCommand`, `RemoveBlobCommand` |
| `ElementEditor::wirelessModeChanged()` | Change wireless mode | `SetPropertyCommand`, `DeleteItemsCommand` |
| `ElementHandler::handleSetElementProperties()` | Change wireless mode | `UpdateCommand`, `DeleteItemsCommand`, through `Scene::pushCommand()`, the macro closed by a scope guard |
