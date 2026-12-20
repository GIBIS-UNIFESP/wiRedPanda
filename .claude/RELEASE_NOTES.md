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
- **Resizing the scene keeps the view where it is** (P2.130).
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

### Files

- **Error messages from files and the waveform editor can be translated** (P2.101); they never reached the translation
  catalogs before.
- **A file with more ports than its element allows is refused** (P2.10), where it could crash or load unnamed inputs.
  No release wrote such files.
- **A trigger key loads as it was saved** (P2.69), even one whose text does not read back.
- **A wire whose ports a file does not hold is dropped** (P2.95) instead of staying in the scene, invisible, and saved
  again.

- **A save on Windows no longer fails with "Access is denied"** while Qt's file watcher reads the file it replaces
  (P2.109).

### Waveforms (BeWavedDolphin)

- **The text export splits inputs and outputs at the right row** (P2.3) when an input element has several ports.
- **Undoing a combinational fill removes the columns it added** (P2.105).

- **A waveform's selected row highlights the element that owns it**, not the element at the row's index (P2.114).

### Exports

- **SystemVerilog: a truth table compiles** (P2.28), and **a deep circuit exports in linear size** (P2.79): a
  1,000-gate circuit made 309 MB of code, now 65 KB.
- **Both exports name signals in English whatever the interface language** (P2.29).
- **Both exports follow the transmitter when a wire also reaches a receiver** (P2.30), as the simulation does.

- **Both exports pick a channel's transmitter as the simulation does**, by its position (P2.124).
- **An SVG export of a circuit spread past int's range keeps its nominal size bounded** (P2.120).

### MCP

- **`get_output_value` answers the port's four-state status alone** (P2.108): `low`, `high`, `unknown` or `error`.
  The boolean `value` beside it, which read Unknown and Error as low, is gone; a client that read `value` reads
  `status`. The Python client's checks now tell an Unknown or unread output from a low one.
- **Reading an input's output value works** (P2.46): it answered an error for every switch, button, rotary and clock,
  and read port 0 whatever port was asked.
- **`set_element_properties` changes nothing unless every value passes** (P2.19), and is one undo step when it does.
- **The Python client accepts what the server accepts** (P2.4, P2.45): negative clock delays, the seven commands it
  had no model for, and every field and bound of the schema.
- **An image export of an empty circuit reports it** (P2.33) instead of writing a file.
- **A client that closes the connection closes the application** (P2.7) instead of leaving it on an "Are you sure?"
  question no one can answer.
- **A script that sends many requests at once no longer slows down**: each request runs in its own pass of the event
  loop (P2.90), and undoing a large batch no longer takes quadratic time (P2.59).
- **`instantiate_ic` with a blob that fails to load changes nothing** and leaves no undo step open (P2.76).
- **The Python client reads a response of any size** (P2.39); one over 64 KiB used to fail and lose its place in the
  stream.

- **`instantiate_ic` refuses an x or y that is not a number** (P2.119), instead of placing the instance at 0.
- **`set_input_value` is one undo step**, as a click on the switch is (P2.123).
- **The MCP stderr drain reads a line past the stream limit** (P2.116), instead of ending there.

### Performance

- **Moving, pasting, deleting and wiring scale linearly** (P2.58, P2.60, P2.66, P2.38): each grew with the square of the
  circuit or of a wire's fan-out (pasting 4,000 wired gates took 1.6 s and four times longer per doubling).
- **Typing a label no longer walks the whole circuit** (P2.87).

- **Each source's successor list builds in time linear in its wires** (P2.128).

### Text

- **The lock's tooltip says what a lock does** (P2.20): neither a click nor the trigger key operates a locked element,
  and a locked clock stops.
- **An empty Text's hint follows the language** (P2.23), and the trigger field shows its "many triggers" placeholder as
  written (P2.49).

- **The multi-selection placeholders and the truth table's title follow a language change** (P2.118).

### For contributors

- The fuzzers start from their seeds and see the code they test (P2.1, P2.2), each checks its seed at start, and every
  fuzz regression is shown to reach its defect (P2.96).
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
- **macOS 14.4 or later is the minimum** (QC.10): the macOS release declares it, and the update checker offers no release
  to an older macOS.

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

### For contributors

- **Every throw, catch and guarded slot has a row in the exception inventory**, and CI checks the rows against the
  sources with `Scripts/check_exception_inventory.py`. A new site is classified there before it lands (EB.D2).
