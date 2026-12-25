# Release notes

Drafts of what each plan changes that a user, a file or an MCP client can see, a section per plan,
for the release notes of the version that ships them. Each item names the ledger row it comes from.

## Plan 2, fixes to `master`

Draft of what plan 2 changes that a user, a file or an MCP client can see, for the release notes of the version that
ships it (P2.107). Each item names the ledger row it comes from. Changes that nothing outside can see (the fuzzers, the
tests, the build) are under "For contributors" at the end.

### Simulation

- **An open S, R or T input reads low** (P2.9). An SR flip-flop with S or R left open, or a T flip-flop with T open,
  ignored every input, its preset and clear included; each now reads the open input as low, as its documentation says
  and as the Arduino export already did.
- **An edit no longer clears flip-flops, latches and counters** (P2.25, P2.25a). Adding, removing or rewiring anything
  rebuilt the simulation, which gave every flip-flop a clock edge and set every output back to its default, inside ICs
  too. A rebuild now keeps each clock's level and each element's outputs; a restart still starts afresh.
- **Resuming after an edit made while paused no longer bursts clock edges** (P2.82): every clock caught up on the pause
  one half-period per tick.
- **A reloaded flip-flop reads its wired preset and clear** (P2.26), instead of their defaults until a wire changed.
- **Closing or deleting a sounding buzzer no longer crashes on Qt 6.8** (P2.6).
- **A buzzer stops its old tone at once** (P2.102) when its frequency changes or it is switched off, instead of playing
  the old tone out for about 220 ms.

### Editing and undo

- **Every input operation is undoable and marks the file modified** (P2.14): a rotary switch's click, and a switch's
  or rotary's trigger key, changed the circuit with no undo step. A push button's press stays transient.
- **One undo step per edit in the property editor** (P2.17, P2.83): typing a label or a frequency, or dragging a
  slider, made one step per keystroke or per slider position; a label edit on several elements also overwrote their
  other fields; and undoing a lock or a value restored nothing. A slider's key presses and wheel turns are now steps of
  their own.
- **Undoing a morph restores what was lost** (P2.16): a clock morphed into a switch and back kept no frequency, delay or
  lock, and inputs the morphed type lacked came back without their wires.
- **An undone deletion, cut or morph goes back to its place in the stacking order** (P2.43), not on top of every
  element.
- **Undo puts an element exactly where it was** (P2.42): an element off the grid (older files have them) came back
  snapped after a move, rotate or flip was undone. Every edit that places an element still snaps it.
- **Dragging the top one of two overlapping elements moves it, undoably** (P2.32): the press reached the top element
  while the scene answered the bottom one, so the move could not be undone.
- **A failed paste leaves undo working** (P2.57): a clipboard that did not read left an undo macro open, recording every
  later edit into it.
- **The audio box's file, chosen in the editor, is undoable** (P2.11); a lowercase trigger key is one step (P2.12).
- **The lock box leaves its mixed state once it shows a mixed selection** (P2.110).
- **Undoing a delete works when a sound or an IC's file is gone** (P2.146), a file the IC uses included.
- **A wireless label refused as another's leaves the old label** (P2.148), not the part typed before it.
- **Undoing a rotation gives back the exact angle** (P2.139), past a full turn too.
- **A truth table changed in another tab no longer opens the current tab's** (P2.138).
- **Undo and redo refill the editor's fields** (P2.111), so they show what the undo restored.
- **A morph's shortcut selects the morphed element by its id** (P2.122), not by its position.
- **A clone drag's hot spot is held inside the ghost image before it becomes a whole number** (P2.121).
- **Copy, paste, delete and distribute act in a fixed order** (P2.41): pasted copies took ids that varied from run to
  run.

### Pictures and display

- **A picture that no longer loads shows its slot's default** (P2.50) instead of stopping the operation that applied
  it (on macOS, ending the application); opening such a file still reports it, and the picker refuses such a file.
- **Memory elements keep their theme's pictures** (P2.15): after a theme switch, a refresh or an undo drew the other
  theme's picture, or turned it into a custom appearance.
- **The palette's search tab shows memory elements in the current theme** (P2.100), not the start-up theme until a
  restart.
- **Mux, Demux and the truth table no longer offer a custom appearance** they never drew (P2.13); a file holding one
  still opens.
- **A display's smaller custom picture draws its segments inside its bounds** (P2.21).
- **A flipped IC reopened from a file keeps its place** (P2.22).
- **Labels use a font the platform has** (P2.92), and the bundled pictures draw their text as outlines, so no picture
  depends on an installed font.
- **The wheel zoom keeps the point under the cursor** (P2.31).
- **A zoom keeps the point it pivots on still** (P2.129).
- **Resizing the scene keeps the view where it is** (P2.130), and **enlarging the window keeps the view's centre** and
  lets it pan over all it shows (P2.48b).
- **The minimap and the scroll range follow a move, a rotation or a flip**, and its undo (P2.48a).
- **A dial picture smaller than the dial keeps its marks and arrow inside its bounds** (P2.117).
- **Zoom to fit, the minimap and image export frame the circuit alone** (P2.48): a rubber-band selection dragged far
  away grew them (an exported image of 199×193 became 3329×3329).

### Wireless nodes

- **Two transmitters can no longer share a label by an edit** (P2.18): the inline label editor accepted it, and so did
  editing two nodes together. Shared channels that come from a file or a paste are reported where they arrive, in the
  status bar and in MCP's `load_circuit` answer (P2.88).
- **A key typed into the inline label editor is text, not a trigger, and a space typed into a focused scene widget is
  text, not a pan** (P2.115).
- **Typing a Tx label no longer warns midway** (P2.18a): a label that passes through another channel's name, such as
  `a` on the way to `ab`, no longer raises a dialog before it is finished.

### ICs

- **Embed and Extract act on every selected IC**, each as one undo step (P2.44), instead of on whichever element came
  first.
- **An IC's tooltip stays clear after a language change** (P2.24), leaving its preview to name it.
- **An IC file touched or saved again with the same bytes no longer reloads its instances** or adds an undo step, and a
  file deleted and made again reaches its instances (P2.104).
- **A circuit of many ICs opens faster and in less memory** (P2.72, P2.73, P2.77): a hover preview is rendered when it
  is first shown, not for every IC as it loads (a 2,000-IC file opened in 1.6 s and 206 MB instead of 4.1 s and
  1.17 GB). A preview shows a picture that has gone since the load as its default, as the scene does (P2.77).
- **Extracting a blob reloads its instances from the bytes just written** (P2.112).
- **A file an extraction writes is watched**, so an edit to it reaches the instances (P2.113).
- **Renaming an embedded IC no longer breaks the project** (P2.144) when another embedded IC holds one of the same name.
  A project it broke opens again once that IC's circuit is put beside it under the exact name the error message gives,
  which may have no `.panda` ending.
- **An IC on a file stays on it** (P2.141) when the project also embeds an IC of the same name; reopening, undoing or
  saving a tab put the embedded one in its place.
- **Embedding an IC takes the right circuits** (P2.143, P2.145) when it uses two files of one name, and works for files
  of format 4.6.
- **Opening an IC file of an older format keeps the files it uses and its waveform** (P2.142).
- **The pictures and sounds inside an IC go where the IC goes** (P2.150): a project saved to another folder, or an IC
  file added to a project, left them behind, and the copy opened with each reported missing.

### Files

- **Error messages from files and the waveform editor can be translated** (P2.101); they never reached the translation
  catalogs before.
- **An error about a file or a paste that ends early names what went wrong** (P2.133), where three messages showed a
  bare "%2".
- **A damaged file is refused when its data does not fill exactly the size it declares**, or has bytes after it
  (P2.157); a truncated one could crash the application, by the Qt it was built with. No release wrote such files.
- **A file with more ports than its element allows is refused** (P2.10), where it could crash or load unnamed inputs.
  No release wrote such files.
- **A trigger key loads as it was saved** (P2.69), even one whose text does not read back.
- **A wire whose ports a file does not hold is dropped** (P2.95) instead of staying in the scene, invisible, and saved
  again.

- **A save on Windows no longer fails with "Access is denied"** while Qt's file watcher reads the file it replaces
  (P2.109).
- **The Linux AppImage's file dialog no longer closes the application** (QC.18) under GNOME where `XDG_DATA_DIRS` is not
  set.

### Waveforms (BeWavedDolphin)

- **The text export splits inputs and outputs at the right row** (P2.3) when an input element has several ports.
- **Undoing a combinational fill removes the columns it added** (P2.105).
- **Set Length and Auto Crop can be undone** (P2.135), the values in the columns they drop included.

- **A waveform's selected row highlights the element that owns it**, not the element at the row's index (P2.114).

### Exports

- **SystemVerilog: a truth table compiles** (P2.28), and **a deep circuit exports in linear size** (P2.79): a
  1,000-gate circuit made 309 MB of code, now 65 KB.
- **Both exports name signals in English whatever the interface language** (P2.29).
- **Both exports follow the transmitter when a wire also reaches a receiver** (P2.30), as the simulation does.

- **Both exports pick a channel's transmitter as the simulation does**, by its position (P2.124), and **a receiver
  inside an IC follows the transmitter inside that IC** (P2.30a), where it was a constant or followed one outside.
- **An SVG export of a circuit spread past int's range keeps its nominal size bounded** (P2.120).

### MCP

- **`get_output_value` answers the port's four-state status alone** (P2.108): `low`, `high`, `unknown` or `error`.
  The boolean `value` beside it, which read Unknown and Error as low, is gone; a client that read `value` reads
  `status`. The Python client's checks now tell an Unknown or unread output from a low one.
- **Reading an input's output value works** (P2.46): it answered an error for every switch, button, rotary and clock,
  and read port 0 whatever port was asked.
- **`set_element_properties` changes nothing unless every value passes** (P2.19), and is one undo step when it does. A
  colour is one of the five the property editor offers (White, Red, Green, Blue, Purple), in the schema too, where any
  text was taken.
- **The Python client accepts what the server accepts** (P2.4, P2.45): negative clock delays, the seven commands it
  had no model for, and every field and bound of the schema.
- **`save_circuit` reports a save that wrote nothing** (P2.149): a circuit from a newer version of the program is never
  saved, but it answered with success.
- **An image export of an empty circuit reports it** (P2.33) instead of writing a file.
- **A client that closes the connection closes the application** (P2.7) instead of leaving it on an "Are you sure?"
  question no one can answer.
- **A script that sends many requests at once no longer slows down**: each request runs in its own pass of the event
  loop (P2.90), and undoing a large batch no longer takes quadratic time (P2.59).
- **`instantiate_ic` with a blob that fails to load changes nothing** and leaves no undo step open (P2.76), and **a file
  embedded from another folder brings the ICs beside it**, without which the saved project did not open again.
- **Starting a simulation that already runs leaves its clocks alone** (P2.25); every clock went high again.
- **The Python client reads a response of any size** (P2.39); one over 64 KiB used to fail and lose its place in the
  stream.

- **`instantiate_ic` refuses an x or y that is not a number** (P2.119), instead of placing the instance at 0.
- **`set_input_value` is one undo step**, as a click on the switch is (P2.123).
- **The MCP stderr drain reads a line past the stream limit** (P2.116), instead of ending there.

### Performance

- **Moving, pasting, deleting and wiring scale linearly** (P2.58, P2.60, P2.66, P2.38): each grew with the square of the
  circuit or of a wire's fan-out (pasting 4,000 wired gates took 1.6 s and four times longer per doubling).
- **Typing a label no longer walks the whole circuit** (P2.87).
- **An IC takes about a quarter of the memory** (P2.77, P2.131): a copy of the 16-bit CPU 107 MB instead of 375 MB.

- **Each source's successor list builds in time linear in its wires** (P2.128).

### Text

- **The lock's tooltip says what a lock does** (P2.20): neither a click nor the trigger key operates a locked element,
  and a locked clock stops.
- **An empty Text's hint follows the language** (P2.23), and the trigger field shows its "many triggers" placeholder as
  written (P2.49).

- **The multi-selection placeholders and the truth table's title follow a language change** (P2.118).

### For contributors

- The fuzzers start from their seeds and see the code they test (P2.1, P2.2), the four that build a circuit
  of their own check it at start, and every fuzz regression is shown to reach its defect (P2.96).
- A Linux build needs zlib's headers (`zlib1g-dev`); Windows and WebAssembly builds fetch zlib and build it (P2.157).
- The MCP client suite fails a test whose checks failed (P2.47), and the tests expect the warnings they provoke (P2.93).
- A save that fails part-way leaves the old file (P2.5). Only Qt 6.7 reports such a failed save as a success; the 6.8
  floor does not, so the fix is for 6.7 builds.
- The fuzz regressions name their fixtures and inputs in their banner and header, and a test refuses an unknown element
  type by name (P2.125 to P2.127).

## Plan 2a, the Qt 6.8 floor

Draft of what the floor changes that a user, a file or an MCP client can see, for the release notes of the version that
ships it (QF.10). Nothing a user runs changes: the binaries are built as before. The build changes are under "For
contributors".

### For contributors

- **The build needs Qt 6.8 or later and CMake 3.27 or later**, where it needed Qt 6.2 (QF.1, QF.3). The build documents
  install both from one recipe, or name the distribution packages that ship Qt 6.8 or later; a build on Qt 6.2 to 6.7
  no longer configures.

## Plan 2b, the Qt 6.12 ceiling

Draft of what the ceiling changes that a user, a file or an MCP client can see, for the release notes of the version that
ships it (QC.2). Each item names the ledger row it comes from.

### For users

- **Dragging an element into the scene shows its picture on every platform**, drawn by the app at the element's size and
  at the drop position (QC.1). Before, the system drew it, and from Qt 6.10 on GNOME's Wayland session with Mutter before
  50.2 no picture followed the cursor.
- **The releases are built with Qt 6.12** (QC.2).
- **macOS 14.4 or later is the minimum** (QC.10): an older macOS does not open the application, and says which version it
  needs. Earlier releases still offer the new one there.

### For contributors

- **The project builds, tests and ships with Qt 6.12**: CI, the releases, the documents' recipes and the dev container,
  whose Qt 6.12.1 takes Image Formats as CI does (QC.2). The floor stays at Qt 6.8, from plan 2a.

## Plan 2c, exception boundaries

Draft of what the boundaries change that a user, a file or an MCP client can see, for the release notes of the version
that ships it (EB.D2, EB.3). Each item names the ledger row it comes from.

### For users

- **An error that used to escape into Qt's own code is caught and reported where it happens.** On macOS such an error
  ended the application; it no longer does (§2 of the plan).
- **An AudioBox restored with its sound gone plays its default sound**, keeping the sound's path (EB.3, EB.D3).
- **An edit that cannot be applied is reported where the user acted**, not thrown into Qt's event loop: a paste or drop
  whose data does not read, an element or sub-circuit that is gone, or an undo step that cannot be applied (EB.5,
  EB.6, EB.8, EB.13). The step changes nothing, and the scene stays as it was.
- **Undo and Redo stay in step with the history** after a step that cannot be applied, so their menu items show the
  step that is really there (EB.21, COMMANDS-4).
- **Removing an IC file from the palette moves it to the trash**, and undo takes it back out (EB.10).
- **An IC restored by undo or pasted, whose file has since been deleted, has the circuit it had when the step or the
  copy was made** (EB.D4, EB.22). Reopening the circuit still reports the file as missing.
- **Saving to another folder brings every IC file the circuit needs**, those inside other ICs included, and one deleted
  since is written again (EB.4).
- **A file or a sub-circuit that does not open leaves the tab the user was on**, and Reload keeps the circuit on screen
  when its file no longer reads (EB.6).
- **A sub-circuit tab whose circuit its parent cannot take says so when saved**, and stays unsaved, where the save was
  reported as done (EB.6).
- **Undo of an edit to an embedded IC keeps its pins' names in the source language**, which exported code uses (EB.5).
- **A failed trash move is reported and the IC file stays on disk.** If undo cannot take an IC file back out of the
  trash, it says so, and the restored sub-circuits load whatever is at the file's path now (EB.10).
- **An autosave that fails is reported once**, keeps the previous one, and is tried again at the next change (EB.7).

### For contributors

- **Every throw, catch and guarded slot has a row in the exception inventory**, and CI checks the rows against the
  sources with `Scripts/check_exception_inventory.py`. A new site is classified there before it lands (EB.D2).

## Plan 3, element types as data

Draft of what plan 3 changes that a user, a file or an MCP client can see, for the release notes of the version that
ships it (P3.25). Each item names the ledger row it comes from. Changes inside the code that nothing outside can see
(the element subclasses gone, the parameter store, the presenters) are under "For contributors" at the end.

### Files

- **Appearances are saved by slot name** (P3.17). A custom picture is saved under its slot's key (`body`, `on`,
  `off`...) instead of only its position in a list. Each entry still sits at its slot's old position, so a released
  version opening a newer file reads every slot it knew as before. A file saves only the slots showing a picture of
  the user's. Older files read as before.
- **A slot added by a later version is refused by older ones.** A released version refuses an entry past its type's
  slots, so a file customising a slot that a later version adds will not open in an older version. The version adding
  such a slot says so in its own notes.
- **Slots no element showed are gone**: the rotary switch's arrow slot and the text element's second default picture
  (P3.17, P3.D8a). An older file naming either still opens; the entry is skipped.
- **Volumes are saved as the decimal they mean** (P3.29). A volume set by the slider was saved as the nearest float
  (0.3499999940395355 for 0.35); it is now saved as 0.35, and an older file's volume is read as that decimal. A volume
  in a file that is not a finite number (infinity, NaN) loads as the element's default instead of being kept.
- No format revision: files saved by this version open in the previous release, and the backward-compatibility files
  read as before.

### Property editor

- **The Tone box is gone** (P3.9a). It offered eight note names but applied to no element type; the buzzer's
  frequency is its tone.
- **A refused wireless label undoes the whole edit** (P3.18b). Giving a second transmitter the label another
  transmitter has is refused as before, and now every change of that edit (label, mode) is undone with it.
- **Relabelling an IC no longer reads its file** (P3.18b): the inline label editor sets the label alone, so a
  file-backed IC whose file is broken can still be relabelled.

### Pictures

- **A picture file changed on disk reaches every element showing it** (P3.16b): each element using that file takes the
  new version, and if the file stops loading, each shows its slot's default and the failure is reported.

### Audio

- **Playback moved from the elements to one audio service** (P3.21). Buzzers and audio boxes play and stop as before
  (an input Active plays), mute is per tab, and a pause works as before.

### MCP

- **The MCP frequency arguments have no bound in the schema** (P3.19c), since the element's own rule decides, as
  before (a clock's must give a half-period of at least a microsecond, a buzzer's must be finite and positive).
- **What an element holds is reported as it is**: `list_elements` reports a file's colour or volume outside what MCP
  may set without changing it, and reports a node's `wireless_mode`.
- **The buzzer's default volume reads 0.35** (P3.29), not 0.3499999940395355.
- **`set_input_value` refuses a rotary switch** (P4.7g1 of `LEDGER_04_element_presentation.md`), which has a position
  and no level: it selected the first output, whatever the value.

### For contributors

- `GraphicElement` is `Element` (P3.3), and every element type but the IC is an `Element` of its type, described by
  its `ElementTypeDescriptor`: its kernel (logic in `KernelLogic`), its parameters (`ParamSpec`), its ports, its
  operations and its appearance (P3.23). There are no per-type classes to subclass or include.
- A type's settings are parameters: `offersParam()`, `param<T>()` and `setParam()` replace the per-setting accessors
  (`setFrequency()`, `color()`, `hasColors()` and the rest), with `ElementColour` for the colour cycle and
  `WirelessNode` for a node's mode (P3.23h). Setting a parameter the type lacks, or a value of another kind, asserts in
  a debug build.
- Drawing is the presentation layer's (`App/Presentation/`): a presenter per type draws its body, picture and label
  (P3.12 to P3.14).
- The developer guide describes the model as it is now (P3.25).

## Plan 4, ICs and the file format

Draft of what plan 4 changes that a user or a file can see, for the release notes of the version that ships it. Each
item names the ledger row it comes from. Changes that nothing outside can see are under "For contributors" at the end.

### Files

- **An IC's pins keep their order** (P4.12). A file saves each IC pin's place in the order the pins had, as the
  `inputOrder` and `outputOrder` metadata, so the pins of an IC keep their order when the file is opened again. A file
  that holds no order gives its pins the order their positions give, as before.
- **Elements snap to the grid when a file opens** (P4.12). An element a file saved off the half grid (8 px) opens on the
  nearest grid line, so the circuit's elements line up as a placement leaves them. Saving the file again writes the
  snapped positions.
- **A document keeps the IC files it uses** (P4.6, P4.6a). A document keeps a copy of each file-backed IC's definition,
  and of the files those ICs nest. Opened with a file gone, it keeps the circuit it had; opened with a file changed since
  the save, the new definition comes in as one undo step per changed file, which undo reverts.
- **No format revision.** The pin-order keys are added metadata. Files saved by this version open in the previous
  release, and the backward-compatibility files read as before.

### IC pins

- **A pin takes its name in the current language** (P4.4). A pin of an IC shows its name in the interface language
  it is shown in, and changes when the language does. A portable file holds no pin name at all: the pin's name is
  derived from its circuit when the file is opened.
- **Clock and LED pins no longer carry a suffix** (P4.4). A pin named after a clock's frequency or an LED's colour now
  carries the plain name, as the element does.

### Reloading an IC's file

- **Undo of a reload restores the definition in memory** (P4.5, P4.8). Undoing the reload of an IC whose file changed
  brings back the definition the IC had before the reload.
- **A change to a file an IC nests reloads the ICs that use it** (P4.2a). Saving a change to a file that an IC nests
  reloads each IC that uses it, as one step that undo reverts.

### For contributors

- **A definition is parsed once and shared** (P4.2): every IC that loads the same `.panda` bytes holds one parsed
  `ICDefinition`, kept under a byte budget once no IC holds it.
- **A hover preview is rendered once per definition and directory** (P4.3): `ICPreviewCache`, LRU over 16 entries,
  dropped on a theme change. The preview guard also checks the origin, since a line or a text at a NaN position keeps a
  finite size, so the size check alone does not refuse it.
- **Pin names are derived when asked** (P4.4): `Port::nameFunction()` returns the name as a function, and a proxy node
  keeps it, so a derived name stays derived across the IC boundary. `genericProperties()` is removed.
- **Undo and redo are probed item by item** (P4.13), and a failed IC save rolls back its earlier targets (P4.14), with
  the seam `WorkSpace::saveChildICBlob` for a test to fail a later one.

## Plan 5, simulation semantics

Draft of what plan 5 changes that a user or a file can see, for the release notes of the version that ships it. Each
item names the ledger row it comes from. Changes that nothing outside can see are under "For contributors" at the end.

### Power-on and memory

- **Combinational outputs power on Unknown** (P5.40). A gate's output is Unknown until its inputs settle it, so a
  circuit that relied on a 0 at power-on shows Unknown first. The two counters gain a reset input (P5.42).
- **Flip-flops store Unknown where data changes in a clock's edge round** (P5.30). A flip-flop's data that changes in the
  same instant as its clock's edge reads Unknown, as a setup violation would.

### Outputs

- **An output shows Unknown and Error apart from 0 and 1** (P5.43a, P5.43b). An LED, a segment display, a buzzer and an
  audio box show a mark over their picture at Unknown and at Error, so they no longer look like 0.

### Clocks

- **A clock's delay is a phase** (P5.7a, P5.D36). A delay is reduced modulo the period, and the clock powers on at the
  level its shifted waveform has at time 0. The editor shows the reduced value.
- **A clock frequency below 1 µHz is refused** (no ledger row yet). A frequency below the minimum, or one whose half
  period is not positive, is not accepted.

### Export

- **The SystemVerilog export starts a feedback node at `x`** (P5.44). The export no longer seeds its `reg` declarations,
  so a feedback node that started at 0 in the simulator starts `x` in the exported design. This waits on a decision; if
  the change is not kept, drop this item.

### For contributors

- **The four-state algebra is written down** (P5.31, P5.31a). The spec in the developer guide states the rules, the tag,
  and the rulings of 2026-11-09 and 2026-11-11.
- **The reference oracle** (`Tests/Common`) runs the rules on its own, and the tests compare it with the engine. It has
  its own random-circuit walk, to be extended (P5.63).
