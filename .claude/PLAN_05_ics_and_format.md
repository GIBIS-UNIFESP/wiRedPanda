# Plan 5: ICs and the document format

One definition per IC file or embedded blob, parsed once and shared by its instances through an interface the model
declares; the IC preview rendered once per definition, on first hover; pin names derived from the circuit, in the
pins and the file header alike, never saved in the interface language; and the undo of a reload brought by a changed
IC file restoring the old definition, which the document keeps as a copy, so a save and a reopen keep it. Then what an
IC instance is becomes its model's alone: the definition decoded once at parse, so an instance's ports come from it;
the reference a parameter of the schema, so the IC's own serialization goes; the definitions in the document's
registry; undo snapshots naming a definition instead of carrying its files. The internal elements stay only for the
old engine, until plan 7, and the exporters, until plan 8, which deletes them. The additions to what a document holds
extend the current format; nothing replaces it.

- **Depends on:** plans 1 to 4, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since the
  plans run one at a time, in their order (the plans' rules, §1): plan 1's goldens, the payload goldens above all, where
  a format change shows first, and the memory probe (P1.51); plan 3's descriptors, the schema whose parameter the
  reference becomes and the untranslated source names an IC's pins read; plan 4's IC footprint presenter; plan 2's fixes
  in the loader, registry, preview and IC controller, which this plan keeps, each test green (its §4.1 and §4.2: a
  loaded IC keeps no tooltip after a language change, embed and extract act on every selected IC as one step; its §2.20
  to §2.24: a preview scaled before it is rounded and rendered only when shown, an IC's load taking its ports' keys from
  the load's record, an embedded IC that fails to load leaving no undo macro open; its §4.6 and §4.7: an IC keeps the
  circuit it names, and names the pictures and sounds used inside it).
- **Lands before:** plan 6, whose reference simulator reads its format with a reader of its own, then plan 7, whose
  netlist builder compiles each decoded definition once, then plan 8, which deletes the internal elements with their
  last reader.
- **Branch and ledger:** `05-ics-and-format`, from `04-element-presentation` once plan 4 has landed, in slices (the
  plans' rules, §1 and §3); its first slices were done as plan 4 on `04-ics-and-format`.
  `LEDGER_05_ics_and_format.md` has a row for every step, check and open question below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing"; the
  format rule is the plans' rules' §2: older files read as before, a file the application writes reads back and saves
  again byte for byte, and each extension is tested by reading files written before it. This file states plan 5's own
  rules. Its decisions are numbered P5.D1 on.

## 1. Where `master` stands

### 1.1 ICs

Each IC instance loads its definition itself (`ICLoader`) and builds its own internal elements, wires and boundary
ports, with their sorted order, boundary inputs and a feedback flag for its own simulation (`ICSimulation`), and renders
its hover preview when the popup first shows it, from its definition read again (plan 2's P2.77). It saves its reference
only: a file name (a bare path before 4.1, reduced to its file name) or an embedded blob's name. Loading resolves an
exact blob name in the document's blob registry first, then a file against the context directory; the file's base name
is tried as a blob between them only in a self-contained circuit, never for a file its circuit lists or in a snapshot
(plan 2's §4.6). Embedded definitions live in the file-level blob registry (from format 4.5; from 5.1 its stream has an
explicit version, since an unversioned stream's string encoding followed the Qt the program was built with, which
changed in Qt 6.6). `ICRegistry` keeps the bytes of a scene's IC files, watches them, and on a change reloads every
instance at once and pushes an `UpdateBlobCommand`.

The layering is crossed: the loader casts `ic.scene()` to `Scene` to reach the registry's bytes and reads
`Application::migrationEnabled`; the registry reaches the scene, the commands, the simulation (a blocker while it
reloads), and `Application::guardedSlot`; both code generators walk each instance's internal elements.

### 1.2 Three defects whose fixes change the format

Each exists on `master`, and plan 2 leaves it here because its fix changes what a document holds:

- **Undoing an IC's reload after its file changed restores nothing, in the one-input case.** `ICRegistry`'s file watcher reloads every
  instance and pushes an `UpdateBlobCommand`; its `undo()` restores the blob and loads each instance's in-memory
  snapshot, which names the file by its full path, so `IC::load` calls `loadFile()` again and reads the registry's cached
  bytes, the file's new ones: the file's new definition stays, and a wire the reload cut stays cut. Probed on the branch on 2026-10-16: one input after the reload, still one
  after its undo, the cut wire still cut; read again on 2026-10-19, not rerun, and `master`'s undo takes the same path.
  The edge cases (a growing reload, two reloads undone in turn, two instances of one file, undo then redo) fail on
  plan 1's code too. Plan 2 restores the port count and the wire in the shrinking and two-instance cases, but the
  definition stays the one saved until §2.5 (P5.8).
  Undo alone would leave a state the format cannot save: a file-backed IC saves only its file name, so a save or an
  autosave writes the name, and reopening brings the file's new definition back with no undo step. A paste is not
  covered by this plan: it reads the file's current bytes, as on `master` (P5.19).
- **IC pin names are saved in the interface language.** The serializer writes each port's displayed name, and on load
  `setName()` makes it an explicit name; an embedded IC whose blob is unchanged skips the reload (a label edit through
  an `UpdateCommand`), so its pins keep the saved text and stop following the language.
- **An IC's pin names and its file header's pin names are built by two rules.** Both sort by position, Y then X. They
  differ in tie order (the header follows the topological order, the pins the file order) and in text: the header puts
  a leading space for an empty label and the element's generic property in brackets (the clock frequency and the LED's
  colour), and gives an unlabelled single-port input an empty name; the pins use the boundary node's label or the type's
  name, and the port's name only for multi-port elements, and a node has no generic properties, so the frequency the
  pin's comment promises never reaches it. Nothing in the repository reads the header's names.

### 1.3 The IC component library

`Tests/Integration/IC/Components` holds 73 components: levels 1 to 9 (4, 13, 5, 13, 11, 8, 8, 4 and 6 of them; latches
and flip-flops, then decoders and multiplexers, up to a CPU's stages) and a wireless pass-through. Each of the 72
levelled ones is written by a Python generator in `Tests/Integration/IC/Generators` (`create_level*.py`, with shared helpers and
`run_all_generators.py`, which runs them in dependency order) that drives a built `wiredpanda --mcp` through the MCP
client, headless; regenerating an unchanged generator gives byte-identical files. 180 files in
`Tests/Integration/IC/Tests` test them; the CPU tests build their circuits through a helper header (`CpuHelpers.h`),
not under `TestLevel*` names, and a test class's name may differ from its file's. Every component's SystemVerilog
export has a golden (`Tests/Integration/SystemVerilog/<component>.sv`, regenerated with
`GENERATE_EXPECTED_SYSTEMVERILOG=1`), and the export recurses into the components a component embeds. What the library
teaches a change to a component's ports or its reading:

- **Components embed each other by reference**, loaded at load time, so a change to a level-1 component reaches every
  level above. To find who embeds a component, read the generators, which name sub-components in plain text; a search
  of the `.panda` files finds nothing, since their payload is zlib-compressed (and its strings UTF-16).
- **An input added to a component breaks every embedder.** The embedder never drives the new pin, which reads 0 and,
  through an AND, zeroes the component's outputs; an added output is harmless. The fix is a cascade: drive the pin in
  every generator and C++ helper that embeds the component, regenerate the parents in dependency order (the bus
  multiplexer before the shift register, the stack pointer before the stack memory), bump the port counts the CPU
  helper asserts, and regenerate every golden (about 40 SystemVerilog files change, up to level 9).
- **An optional input whose default is its no-op state avoids the cascade:** an unconnected IC input reads that default
  in the simulation and in both exporters, so only the generator and the component's own test change; the embedders'
  files still gain the unconnected port, so their goldens regenerate. Plan 6's rule that an unconnected IC input reads
  the level of the input element it stands for keeps this working: the generator sets that element's level.
- **The level-1 JK component is a master-slave 7476 on purpose:** its master is transparent while the clock is high and
  the slave takes the value on the falling edge, so Q changes at the end of the pulse. The D component is a 7474
  (rising edge), and the native JK element is rising-edge too. `TestLevel1JKFlipFlop::testHoldDuringClockHigh` pins Q
  holding while the clock is high; the component exports structurally, from its gates.
- **The level-1 flip-flops' ~Preset and ~Clear are active low,** which the SystemVerilog flip-flop template hard-codes
  (`always @(posedge clk or negedge prst or negedge clr)`); an active-high variant was tried on an earlier branch and
  abandoned.

## 2. What plan 5 builds

### 2.1 The reload's undo, failing first

The first step reruns the branch's probe on `master` as a failing test: an IC from a file, wired; the file changed so
an input goes; the reload cuts the wire; the undo. On `master` the IC still has one input after the undo and the wire
stays cut. The test lands marked QEXPECT_FAIL, and its failure on `master` is shown in a throwaway worktree at plan 1's
tip, the code before plans 2 and 3. §2.5 and §2.6 make it pass; P5.5 and P5.6 remove the marks.

### 2.2 A shared definition

`ICDefinition` is a file's or blob's container, opened: the format revision, the metadata, the blob registry and the
inflated element records, shared as `std::shared_ptr<const ICDefinition>`. Each instance builds its own elements from
the records through one parse path for files and bytes. A process-wide cache, on the main thread only (asserted;
nothing loads an IC off it), is bounded by use and by memory, never by a count of definitions, which says nothing of
their size: every definition an instance holds is found through a weak reference, so nothing in use is parsed twice
or evicted; the parse is shared, while each instance's own internal elements are not, and cost what they cost until
plan 8 deletes them (82.6 MB per loaded copy of the 16-bit CPU, measured on plan 5's first tip); definitions no
instance holds any longer stay under a
budget in bytes, each charged its size, the least recently released going first and one larger than the budget not
kept. The budget is measured, the largest bundled ICs' parse against their memory (P5.10); should re-parsing on a
reopen prove cheap, released definitions are not kept at all. A file is keyed by its absolute
path and its bytes, a blob by its bytes, so a definition is reused only for the bytes it was parsed from (P5.D1). The
loader reads a scene's kept bytes through `ICFileCache`, an interface declared beside it and implemented by
`ICRegistry`; the scene gives it to each IC as the IC is added, and the IC drops it on any scene change, so the loader
no longer casts its scene, no element file includes the registry, and the loader no longer includes `Scene.h`. The
registry's own comments described a definition cache it never held, and are corrected. The definitions move into the
document's registry once the reference is a parameter (§2.7); until then, the process-wide cache.

- **Translations.** The file is read through a callback the loader passes, so "Error opening file: %1" stays in
  `ICLoader`'s translation context; throwing it from the definition would orphan its translations and change the
  translatable-strings golden.
- **Staleness.** None to state: a file that changes has other bytes, so a migrated file, a file the watcher reports
  changed, and a rewrite within the same millisecond at the same size each get their own definition, and a file made
  unreadable fails its read. Nothing forgets a definition; one no longer used ages out of the cache. The branch keyed
  a file by its path, modification time in milliseconds and size, which missed that rewrite and kept loading that
  file, and forgot a definition after a migration and on the watcher's report to make up for it.
- **Cost.** The loader reads the bytes either way, from the scene's kept copy inside a scene, so the key adds a compare
  of the bytes, and outside a scene (a circuit being opened) a read of the file per instance. It is measured on the
  IC-heavy fixture (2,000 instances of one file) before it lands (P5.10); should the load's profile show it, the key
  goes back to the file's path, modification time and size, with the two blind spots stated in the code.
- **What it saves.** Measured on plan 3's tip (2026-10-31, P3.9j), callgrind of the undo fuzzer linked natively on
  the IC-heavy input, 2.89 G instructions in all: the header, metadata and blob registry each instance reads again
  (`Serialization::readPreamble()`) are 115 M, about 4%, which a definition holding the inflated records saves;
  decoding the records into elements is about 350 M more, which it saves only if it holds them decoded, splitting
  `ElementSerializer`'s reads from its applying; building each instance's own internal elements is about 1.2 G, and
  deleting them 390 M, which only §2.7 removes. The boundary Inputs and Outputs, each built, loaded and deleted for
  the Nodes that replace them, are skipped only by building the Nodes from the records.
- **Tests:** the shared definition across instances and files; parses counted; a definition in use never evicted
  whatever the budget; released definitions charged their size, recency of release, not insertion order, deciding
  which goes, one larger than the budget not kept; a failed read keeps nothing; a migrated file, a file
  rewritten at the same size within the same millisecond, and a file made unreadable each read as they now are; a
  scene gives its ICs its registry and removal drops it; an IC loads through its file cache (with a file on disk it
  could not load). Elements in these tests are heap objects the scene owns: a stack element died inside its scope
  before the save.

### 2.3 The preview per definition

Plan 2 already renders a preview only when the popup first shows it, each instance its own, reading the IC's definition
again, and the IC fuzz harnesses ask for it (P2.77, P2.80); this plan makes it one per definition. The IC keeps the
definition it was built from and the directory that definition's references resolved against. A preview cache beside the
popup builds the designed circuit on the first hover (one nesting level deeper, as a load), renders it with a pure
function, and keeps the picture for every instance of the definition while the definition lives, at most 16, recycling
the least recently used, on the main thread only. The key is the shared definition plus the directory, since one blob's
IC references can resolve to two circuits in two directories, and the nested files the instance read, since a nested
file can change while the definition lives: the preview draws those nested bytes as the instance read them, so a
changed file renders again. A reload replaces the definition, so the old preview goes with it. A circuit that is empty, too
large, of unusable geometry or that no longer builds (an IC file it holds since gone or broken) keeps a null preview and
is not built again. A theme change drops every preview, since wires, ports and labels are drawn in the theme's colours
(the background is fixed). The preview's guard against non-finite bounds checks the origin too: once each element gives
one rect, a one-element circuit at a NaN position keeps a finite size and passed a guard that checked only the size. The
preview's renderer moves to the application in plan 10.

Tests: loading renders none (plan 2's `TestICUnit::testAPreviewRendersOnlyWhenShown`, kept); the first ask renders and
keeps; file and blob instances share; a reload asks for its own; one blob in two directories has two; no circuit, an
empty one and one that no longer builds have a null preview, the last two kept; the least recently used goes; a theme
change drops all; the nested files an instance read are drawn as it read them. Plan 1's IC preview goldens stay unchanged.

### 2.4 Pin names from the circuit, in one rule

- A pin's name derives from the boundary element it stands for: its label, or its type's name when it has none, then
  the port's name only when the element stands for more than one pin; evaluated when asked, so the pin shows the
  current language, and with plan 3's source names the code generators get the untranslated text. This plan alone
  makes the pins' names derived: plan 2 gives a pin standing for a display's port its source name, so generated code
  is right before this plan, and plan 3 gives ports their source and derived names, not the pins. The clock frequency and the
  LED's colour in the header go, and `genericProperties()`, which fed nothing else, goes with its tests (TestClock's and
  TestLed's); the payload goldens with LED outputs change for that cause.
- The file header's pin names keep the Y then X sort and break ties in file order, as the pins do, not the topological
  order and not the stacking order: on the branch a header built in stacking order flipped two pins after an undo
  reordered co-located inputs. Its test makes such a scene by an undo. Pins of a multi-port element keep port order.
- The loader gives a saved name only to a port it adds; portable streams hold no port names for any element, since the
  load names every port again; in-memory undo snapshots keep every field. Files of every earlier revision (1.2 to Rev101),
  all of which hold IC pin names, still load: the names reach only ports the sub-circuit load then names. The rule is
  tested with backward-compatibility files of several revisions, not only Rev101. A serializer test from `master` that expected
  an IC's existing pins renamed by an old-format entry pins the new rule instead: each pin keeps its port object and
  its name, with its saved id mapped to it.
- The traps, each a fix on the branch: a pin named after a segment display's port took the translated name as an
  explicit name, so the generated code and the tooltip followed the language the IC was loaded in (a derived name must
  stay derived through the boundary node to the pin); a property edit on an embedded IC must keep the derived names;
  and a saved file must hold no pin name in the interface language.
- Tests: an IC holding a display, loaded under a tagging translator: a pin's name, source name and tooltip, then the
  header, then the pin after the translator is removed; an embedded IC reloaded through the skipped path under the
  translator keeps its derived names, and a portable save holds no pin name; the header names the loaded pins, in
  order. Goldens: every saved payload holding an IC header or IC pin names changes, each named by this cause.

### 2.5 The reload's undo restores the old definition

Undoing a reload brought by a change to an IC's file restores, in memory, the definition captured before the reload,
never reading the file (P5.D2). The document can differ from the file until the file changes again.

### 2.6 The document keeps a copy

The document keeps a copy of each file-backed IC's definition, and of each file those definitions nest, with a hash of the file as last read, in its own metadata
entry (`fileCopies`, keyed by the file's saved name), outside the blob registry that embedded ICs use, and the IC keeps
its link to its file (P5.D2). The registry is the wrong place: `IC::load` resolves an exact name as a blob, and
releases before plan 2's P2.141 a base name too, so a copy there would make the IC embedded on reopen, and older
releases would list the copies as embedded ICs. A test: a pre-plan release opens a document with copies, and no embedded
IC appears. On open:

- a file that matches its hash leaves the copy in use, so a restored definition survives a save and a reopen;
- a file changed since the save comes in as the same undoable reload as during a session;
- a document with no copies reads its files, as now;
- a missing file leaves the copy in use.

It extends the current format: documents written before it read as before, and a document written with copies reads
back and saves again byte for byte. Tests: each of the four cases on open; the undo of a reload, saved and reopened,
keeps the restored definition and its wire; the backward-compatibility files and plan 1's payload goldens read as
before, with the payload goldens of documents holding file-backed ICs changed by this cause.

### 2.7 An instance is its reference: the definition decoded, the reference a parameter

On the branch's tip (`05-semantics`), `IC::load()` resolves the reference (a blob, the document's copy, or the file)
and calls `ICLoader::loadFromBlob()` or `loadFile()`, which acquire the shared definition and then build the
instance's internal elements (`deserializeAndLoad()`, then `processLoadedItems()`), and the IC's own ports come out of
that build: the pin order from the deserialised elements (`PinOrder::loadedOrder`), the pin names from the proxy nodes
(`pinNamesOf()` over the internal inputs), the preview's element count from the same list, and the files a snapshot
carries from what the build read (`ICLoader::recordFilesRead`). The definition holds the records as bytes, the
metadata and the blob registry, nothing decoded. So the instance's model depends on building what only the old engine
and the exporters read. This section makes it independent of them, in four steps.

- **The definition decoded once, at parse (P5.D6).** Beside the raw records, which stay for the bytes and serialization,
  the definition holds what an instance and the netlist builder read: the pins in their order (§2.9), each with its name
  (§2.4), required flag and level (§2.8); each element's kind, ports, parameters and levels; the element count the
  preview reads; the nested files the definition read; and the pictures and sounds its elements name, the pins' own and
  the nested ICs' included, which a save copies (plan 2's §4.7). Plan 7's builder compiles from this form and never
  walks an instance. Decoding the records into elements costs about 350 M instructions on the IC-heavy load (§2.2) when
  each instance does it; done once per definition it is paid once per file. Its cost on the IC-heavy fixture's load,
  once per definition, is measured before it lands (P5.20).
- **The reference a parameter (P5.11).** The IC's definition reference becomes a parameter of plan 3's schema, read
  through the registry, so the IC's own `save()` and `load()` go and the serializer writes it as every keyed parameter
  is written. The bytes do not change: the parameter writes the same `name` key, older files' `fileName` and
  `blobName` stay reading branches, and snapshots keep `files`, pinned by plan 1's payload and backward-compatibility
  goldens; a parameter that wrote another key fails the payload golden. The instance's ports come from the decoded
  definition, not from the build; the port-map keys a load re-registers, because a load recreates the ports, follow
  the parameter's change. Building the internal elements becomes the IC's reaction to the reference's change
  (`parameterChanged()`), kept for their two readers, with the skip that leaves them standing when an undo restores
  the same blob or file.
- **The definitions in the document's registry (P5.11).** The process-wide cache of §2.2 serves the parse; a document
  holds the definitions its instances use, beside its copies (§2.6), so a definition's life is its document's and a
  reload, an undo and a save each read the one the document holds.
- **Undo snapshots name definitions (P5.21).** A snapshot of an IC carries every file its circuit read
  (`IC::save()`'s `files`), and `UpdateBlobCommand` serializes every copy of a blob, so a blob edit over N copies
  stores the definition's files N times: 78 KB per copy of the 16-bit CPU, measured. A snapshot holds each file once,
  keyed by name, as the document's copies already are (`Workspace::fileCopiesOf`), and the reader takes one entry per
  file; the payload keeps its `files` key. A move or a wire stores no IC bytes and a deleted IC stores one copy, so
  the measure first is the undo stack's growth over 100 blob edits of 100 copies, before and after. The clipboard,
  duplicate and the clone drag write `files` the same way, once per IC (701 of the 787 KB that 10 copies of the CPU put
  on the clipboard), so they take the same form: the files in one table of the payload, a MIME entry of their own. No
  released build writes or reads `files`, so there is no fallback; a paste whose file is gone still pastes the IC
  (EB.22), and the payload's size over N copies is checked.

Tests that edit an instance's internals (a label or blob reload inside an inline IC, moving an internal element), and
the ten test files that read them on this plan's first tip (`TestICInline`, `TestIc`, `TestSimulation`, `TestCommands`,
`TestComponents`, the unit `TestIC`, `TestICRegistry`, `TestElementHandler`, and the fuzz helpers `CircuitSize.h`,
`FuzzICRegistry.cpp` and `FuzzICBlob.cpp`, which reach a definition through an instance), read the designed circuit from
the decoded definition instead, so plan 8 deletes the internal elements with no test left reading them. Their last
readers are then the old engine, until plan 7's switch, and the exporters, until plan 8 moves them onto the builder;
most of an IC-heavy circuit's load is these elements (building each instance's own about 1.2 G of 2.89 G instructions
and deleting them 390 M, §2.2's measure), which only plan 8 removes.

That paste, the IC reload, `UpdateBlobCommand`'s undo and redo and a load from a blob are each one bulk change is
plan 10's test (its P10.10): `master`'s scene has no bulk notifications, and the document listener that reports them
is plan 10's, which lands after this plan.

### 2.8 How an IC's boundary reads

Plan 6 decides it: an unconnected IC input reads the level of the input element it stands for, and a clock pin, which
is required, reads Unknown. On the branch that removed the loader's copies of the live status and changed ten scene
goldens (a connected clock pin's default from Error to Unknown). Plan 5's definitions keep the input elements' levels
that rule reads.

### 2.9 An IC's pin order saved, and every element snapped on load

On `master` an IC's pins are ordered by the positions of the input and output elements inside its circuit
(`ICLoader.cpp:27`, `comparePorts`: by y, then x, stably), and a load keeps every position exact, on the grid or not.
Releases before 4.0 saved arbitrary positions, and 4,271 of the 4,504 elements of the 73 IC components are off the
grid. Plan 2 makes setting a position exact and every edit snap (its P2.42), and leaves snapping on load here, since
snapping two close rows of pins to one row can swap them: measured, snapping on load reorders the pins of 0 of the 85
off-grid files among the 410 loaded, while a control that collapses every row reorders 82 of 82, so the order is
safe today only by the files' luck.

Every file saves the order of its pins, inputs and outputs, as a list of the pins' port serial ids, an extension of
the current format (P5.D4); a file without it gets the order from its positions as loaded, before any snap, exactly as
`master` computes it. Then every element is snapped on load, in every file. The two land together, so no load ever
snaps an element whose position still decides an order. Adding a pin puts it in the order by its position among the
others, as `master` would; the order is otherwise changed only by an edit that moves a pin, which reorders it by
position as today. Snapping only files of the current version was rejected: a file from an older release is saved in
the current version on its first save and would snap on the next load, so it postpones the same change by one save.

Tests: a file of an older release whose two pins differ by less than half the grid in y keeps its pin order, and its
elements land on the grid; a file saved by this plan keeps a pin order its positions contradict; the 73 components'
pin orders (plan 1's P1.14 golden) are unchanged. Shown to fail with the saved order ignored (the close pins swap) and
with the migration taken after the snap.

## 3. Steps and slices

| Row | Step | Slice |
|---|---|---|
| P5.1 | The reload's undo as a test on `master`, marked QEXPECT_FAIL until P5.5 and P5.6 remove the marks (§2.1) | 1 |
| P5.2 | The shared definition, its cache and the loader's file-cache interface (§2.2) | 1 |
| P5.3 | The preview per definition, and its guard (§2.3) | 2 |
| P5.4 | Pin names from the circuit; the header in file order; no pin name saved in the interface language (§2.4) | 3 |
| P5.5 | The reload's undo restores the definition in memory (§2.5) | 4 |
| P5.6 | The document's copies of file-backed definitions, with their hash, and the four cases on open (§2.6) | 4 |
| P5.12 | The pin order saved in every file, migrated from positions; every element snapped on load (§2.9) | 3 |
| P5.20 | The definition decoded once at parse; instances' ports from it (§2.7) | 5 |
| P5.11 | The reference a parameter of the schema, the IC's own `save()` and `load()` gone, the internal elements built as the reference's reaction; the definitions in the document's registry (§2.7) | 5 |
| P5.21 | Undo snapshots and the clipboard holding each definition's files once, the growth measured first (§2.7) | 5 |
| P5.22 | The ten test files that read the internal elements moved onto the decoded definition (§2.7) | 5 |
| P5.7 | The developer guide's IC and format sections; the release notes' list of format changes | last |

The checks of §5 are rows too (P5.8 to P5.10), and so are the rendering baseline and the memory probe at the plan's
end (P5.15) and the restack onto plan 4's branch (P5.23, the rules' §6). P5.11 was first the hand-over of this work to
plan 8; the stack's split by concern (the rules' §5) made it this plan's, with P5.20 to P5.22.

## 4. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P5.D1. One definition per IC file or blob, from the prototype's intent:** parsed once, shared by its instances,
  read through an interface the model declares, a file's keyed by its path and bytes as a blob's by its bytes.
  Basis: tested on the branch (the shared definition, its reads counted, its eviction by recency, a failed read
  keeping nothing); read on `master` (each instance loads its own; the loader casts its scene); the user's rulings of
  2026-10-04 (the shared definition) and 2026-10-21 (the key by bytes, over the branch's path, time and size, whose
  blind spots it removes; its cost measured first, P5.10) and of 2026-10-31 (the cache bounded by use and memory: "why
  have the process-wide cache be sized at 64? ... shouldnt we use some other metric to determine its size?") and
  of 2026-10-31 again (it stays in plan 5, not plan 3's P3.9j, once measured to save about 4% as designed: "given the
  work is much larger should we leave all of that to plan 5?").
- **P5.D2. The undo of a file change's reload restores the old definition, and the document keeps a copy,** with the
  file's hash, in its own metadata entry outside the blob registry, with the files its definitions nest, the IC keeping its link; the four cases on open of §2.6. It extends the
  current format. Basis: probed once on the branch and read on `master`, not run there, so P5.1 reproduces it on
  `master` first; the user's rulings of 2026-10-19 (the undo) and 2026-10-20 (the copy).
- **P5.D3. Pin names in one rule, the pins' form**, for the pins and the file header, in file order; no pin name saved
  in the interface language. Basis: tested on the branch; the user chose the pins' form there, and accepted the fix as
  this plan's with the restart's write-up, 2026-10-21.
- **P5.D4. ICs and the document format are a plan of their own, landing before plan 7**, every addition an extension
  of the current format, never a new one (the earlier prototype's new format is not adopted). Basis: the user's
  rulings of 2026-10-20 (each addition to a document an extension) and 2026-10-21 (this plan, and the format rule
  stated once for every plan).
- **P5.D5. An IC's pin order is saved, and every element is snapped on load, landing together** (§2.9). Basis:
  measured on `01-characterization` (the off-grid elements; the pin orders under a snap and its control); the user's
  rulings of 2026-10-22 (every operation on the grid; the recommendation over snapping only files of the current
  version).
- **P5.D6. The shared definition holds, decoded once at parse, what an instance and the netlist builder read,** with
  the raw records kept for the bytes and serialization (§2.7). Basis: measured (decoding records into elements is
  about 350 M instructions per IC-heavy load when each instance does it, §2.2); read on `05-semantics` (an instance's
  ports came out of building its internal elements); the user's decision of 2026-12-21 ("decide now").
- **P5.D7. What an IC instance is, its model's alone, is this plan's:** the reference a parameter, the definitions in
  the document's registry and the undo snapshots naming them land here, while the internal elements stay for their
  two readers and go with the last, in plan 8. Basis: the user's approval of the stack split by concern, 2026-12-21,
  which moved this work from plan 8's last step (its former P8.15 and P8.D10) to here.

## 5. Claims to check and open questions

- **The reload's undo on `master`** (P5.8): probed once on the branch, read on `master`; P5.1 runs it there, and the
  plan's design rests on what it shows.
- **Whether an IC's first reload in a scene always brings another definition** (P5.9), as a test comment on the
  branch assumed; that test's assertions did not rest on it. Checked where plans 5 and 7 meet: here by counting
  definitions across a first reload, and in plan 7 for its node ranges.
- **The cost of keying a file's definition by its bytes** (P5.10): a compare per instance inside a scene, and a read
  per instance outside one, measured on the IC-heavy fixture's load before the key lands (§2.2).

## 6. Risks

| Risk | Mitigation |
|---|---|
| A format extension breaks reading an older file, or a written file does not read back byte for byte | The backward-compatibility files and plan 1's payload goldens; each extension tested by reading files written before it |
| A pin-name change flips or renames an embedder's pins, so every embedder breaks | Header and pins from one rule in file order; the 72 generated components' tests and SystemVerilog goldens run on every change; the wireless pass-through is checked by hand |
| A cached definition goes stale | A file's definition keyed by its bytes, so a changed file gets its own (§2.2) |
| Keying by bytes slows a load of many instances | Measured on the IC-heavy fixture first (P5.10); the metadata key, with its blind spots stated, if the profile shows it |
| A restored definition is lost by a save | The document's copy (§2.6), tested through a save and a reopen |
| The reference as a parameter changes an IC's bytes in a file or a snapshot | The same `name` key and `files` map; plan 1's payload and backward-compatibility goldens; a parameter writing another key fails them |
| The decoded definition and the built internal elements disagree on a pin | The instance's ports from the decoded definition, the old engine and the exporters reading the built elements until plans 7 and 8; plan 1's IC preview and port-layout goldens, and plan 7's lockstep, compare them |

## 7. What other plans take from plan 5

- **Plan 6:** the format its reference simulator's own reader reads (the saved pin order, §2.9, and the format fixes
  of §1.2), never this plan's decoder, which plan 7's core shares; the boundary rule of §2.8 is its own.
- **Plan 7:** the decoded definitions, which its netlist builder compiles once each into node ranges, so no IC reaches
  the scene's simulation; and the check of P5.9.
- **Plan 8:** the decoded definitions its exporters read through the netlist builder; the internal elements, which
  only the exporters still read after plan 7, and their build on the reference's change, which its last step deletes.
- **Plan 9:** the decoded definition, which reads the delay parameter it adds to each element.
- **Plan 10:** the preview's renderer, which moves to the application; the registry's reach into the scene and the
  simulation, untangled there; and the bulk-change test of paste, the IC reload and the blob loads (§2.7).

## 8. The branch's work, as evidence

| Step | Commits on the branch |
|---|---|
| The shared definition | `5c4b23cea` |
| The preview per definition | `9cd65594f`; the guard in `fc780d437` |
| Pin names and the header | `22c522bcc`, `76e62b064`, `736d79a2e`, `11f91225e` |
| The reload's undo and the document's copy | never built; the probe was a scratch test of 2026-10-16 |

The earlier `perf/load-hotspots` prototype holds the shared definition's first form (`ICNetlist` on its tick engine is
plan 7's intent, not this plan's).
