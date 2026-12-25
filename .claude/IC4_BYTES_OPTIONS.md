# IC-4: where IC file bytes are kept, and the two options

Analysis for `.claude/REVIEW_02c_exception_boundaries.md`, IC-4. Measured on the 05 tip with the debug build, heap
in use from `mallinfo2` (in-use plus mapped chunks), by a temporary probe that was reverted. The two options, as they
were named for IC-4:

- **(a) Minimal:** a file's bytes are shared, not copied per instance (read through the file cache, or taken from the
  definition's bytes); the record of bytes is kept only where a scene-level IC reads it, not in every nested IC.
- **(b) Full:** also carry each distinct file once in the undo snapshot and the clipboard payload, not once per IC.

## What the code does today

Every IC load records the bytes it read in `m_filesRead` (`IC.cpp`), a map of path to bytes. Its readers:

| Reader | What it needs | Scene-level only? |
|---|---|---|
| `IC::save` for an `InMemorySnapshot` (`IC.cpp:92`) | every file the IC's tree read, so an undo restores an IC whose file is gone | yes: it writes the outer IC's map, which holds its nested files, and never visits the internal elements |
| `IC::nestedFiles()` (`IC.cpp:113`), used by the scene and the registry to watch nested files (P4.2a) | the outer IC's nested files | yes (scene-level ICs) |
| `IC::definitionFileBytes()` (`IC.cpp:108`), used by the document's copies (`Workspace.cpp:72`) | the IC's own file | yes |
| The document's copies of the nested files (`Workspace.cpp:81`) | the outer IC's nested files | yes |
| `IC::load()`'s check that the files are unchanged (`IC.cpp:263`), which keeps the circuit standing | the files the instance read | yes |
| The registry's `takeFilesRead()` (`Scene.cpp:170`) | the files as an added IC read them | yes |
| A save (`Workspace.cpp:402`, `writeHeldFiles()`) | the bytes of a file gone from the disk, written back | yes |
| `IC::preview()` (`IC.cpp:384`), the hover preview's guard and cache key | the files the instance drew from | yes: only the hovered scene-level IC is previewed |

The review's reader list (IC.cpp:98, 102, 208, 271, 279, 286) is out of date: it predates the preview reader added by
`42cdfddba9`. That reader does not reach nested ICs, which are internal elements and are never hovered.

Where the bytes come from:

- **Direct load** (`ICLoader.cpp:240`): `loadFileDirectly` calls `file.readAll()` for every IC instance. Each instance gets
  its own buffer, and the record keeps it for the element's lifetime. This is the per-instance cost.
- **Cached load** (`ICLoader.cpp:155-160`): the scene's file cache (`ICFileCache`) already gives one shared buffer. The
  record only takes another handle to it, so this path costs nothing extra.
- **Definition** (`ICDefinition.cpp:101-103`): the cache key is `path + '\0' + bytes`, a new concatenated buffer. It holds
  its own copy of the bytes, so it cannot share the read buffer without a change.
- **Merging** (`ICLoader.cpp:460-472`): `recordFilesRead` merges each nested map into the outer map. The outer keeps one
  handle per path, the last read. Repeated reads of the same file in nested ICs each keep their own buffer until their
  map is freed.

## Measurements (heap in use, deltas)

| Case | Recording on | Recording off | Recording's share |
|---|---|---|---|
| Load: CPU circuit, `level9_cpu_16bit_risc.panda` (114 elements) | +87,290,480 B | +86,836,096 B | **454 KB** (0.5%) |
| Load: `ic_heavy.panda` (2,002 elements, 2,000 of one 321-byte IC) | +160,207,376 B | +158,840,352 B | **1.37 MB** (0.85%) |
| Select-all delete: CPU circuit | −83,571,136 B | −83,421,072 B | **304 KB** left by recording: 454 KB at the load, less the 150 KB more that the delete freed |
| Select-all delete: `ic_heavy.panda` | −153,533,520 B | −154,264,816 B | **2.10 MB** left by recording: 1.37 MB at the load, plus 731 KB |

Read these as ceilings. Removing all recording would save at most these amounts, so neither option can save more than:

- on load: 454 KB (CPU) and 1.37 MB (`ic_heavy`);
- per undoable delete: 304 KB (CPU) and 2.10 MB (`ic_heavy`), the snapshot buffer's spare capacity included
  (corrected 2026-12-25; the delete also frees the buffers counted at the load).

## Option (a): share the bytes, record at scene level

**What changes**

1. `loadFileDirectly` takes the bytes from the file cache when the IC has one, as the cached path already does, so the
   record shares one buffer per distinct file. Without a cache it can take the bytes the definition already holds.
2. A nested IC does not keep its own map. Its bytes still reach the outer IC's map through the merge, so the watcher
   (P4.2a) and the outer snapshot are unchanged.

**What it saves**

Most of the load ceilings: with one buffer per distinct file, what remains is about one copy of each file the circuit
reads (tens of KB for the CPU circuit). The saving is the per-instance and repeated-read buffers, which is most of the
454 KB and the 1.37 MB. The snapshot side does not change, since it still carries every IC's map.

**Risk and churn**

- Files: `ICLoader.cpp` (the read in `loadFileDirectly`, possibly `recordFilesRead`), `IC.cpp` (clearing a nested IC's map),
  maybe `ICDefinition` if the definition is the source. No file format, clipboard format or command change.
- Tests: `TestICRegistry` (the nested reload and undo tests of P4.2a and P4.6a), `TestICDefinition` (the budget and
  charge tests, if the definition's bytes change), `TestICUnit`, `TestICPreviewCache`. No golden moves, because saved
  files do not change.
- Unknown to check first: how a nested IC is constructed, and whether it ever goes through `IC::loadFile`. If it does not,
  the depth-0 clearing is simpler than described above. If it does, the clearing must happen after the outer merge.
- Inventory: `ICLoader.cpp` and `IC.cpp` rows move with their lines; re-line with the checker.

## Option (b): carry each distinct file once in snapshots and the clipboard

**What changes**

The `files` entry (`IC.cpp:92-98`, read at `IC.cpp:212-219`) stops holding one map per IC. It holds one table per undo
step, and each IC refers to its files by name. The clipboard payload gets the same table, next to the blob registry it
already dedupes (`ClipboardManager.cpp:50-74`).

**What it saves**

Only where many instances of one file sit in one undo step or one paste. `ic_heavy`'s 2.10 MB per delete becomes about
one copy of 321 bytes. The CPU circuit has 7 ICs at scene level, of 6 kinds, whose maps hold 68,557 bytes, 60,384 of
them distinct, so (b) saves little there.

**Risk and churn**

- Files: `IC.cpp` (serialize and read), `SerializationContext.h` (a new table), `ClipboardManager.cpp`, and every command
  that stores snapshot data (`Commands.cpp`: `AddItemsCommand`, `DeleteItemsCommand`, `UpdateCommand`, `MorphCommand`,
  `UpdateBlobCommand`, and the others that restore ICs).
- **Clipboard compatibility:** another wiRedPanda instance, or a released build, reads the same clipboard, so the items'
  records and the two blob registries keep their form. The files do not: no released build writes or reads `files`,
  which came with plan 2c (`c2e52d8fc2`), so they can move to a MIME entry of their own, which a released build ignores,
  loading the IC from its path as it does today. No fallback (corrected 2026-12-25).
- Tests: `TestCommands`, `TestClipboard`, `TestICRegistry` and each restore path.
- The payload gains a shared table, so the EB.22 decision (paste keeps the carried files) must still hold after it.

## Comparison

| | (a) share the bytes | (b) carry once per step |
|---|---|---|
| Ceiling on load | 454 KB (CPU), 1.37 MB (`ic_heavy`) | none (load is not touched) |
| Ceiling per undo step | none | 304 KB (CPU), 2.10 MB (`ic_heavy`), mostly for many instances |
| File format change | no | no |
| Clipboard format change | no | yes, in a part no released build reads |
| Files touched | about 2 to 3 | about 6 to 10, including every snapshot command |
| Tests to move | the IC registry and definition tests | the command, clipboard and registry tests |

## Recommendation

Settled by plan 5 (2026-12-21, widened 2026-12-25): (b), each file once in every payload of several ICs, undo snapshots
and the clipboard's alike (P5.21, PLAN_05 §2.7), since the clipboard measured below is mostly carried files. (a)'s gain,
under 1% of the heap for these fixtures, is left to the instances' own record: with the reference a parameter and the
definition in the document's registry (P5.11), an instance has no read of its own to keep.

## Open questions

1. How a nested IC is constructed, and whether it goes through `IC::loadFile`. Check before implementing (a).
2. Whether the definition's cache key can hold the read buffer without changing its charge, or whether (a) should read
   through the file cache only.

## Worst case: many copies of one IC (measured)

Measured with a temporary probe (reverted) that places copies of `level9_cpu_16bit_risc.panda` into the scene the way the
palette does: loaded from the file first, then added. The base circuit is `perf_ic_4gate.panda`.

| Copies | Load, heap in use | Clipboard payload |
|---|---|---|
| 10 | 827,695,104 B (about 83 MB each) | 786,979 B (about 79 KB each) |
| 100 | 8,262,314,512 B (about 83 MB each) | 7,810,759 B |
| 1,000 | not run: stopped, the run would need about 80 GB | not run |

With the recording off (10 copies): load 823,322,096 B, clipboard 86,189 B.

What this says:

- **The per-instance internal circuit dominates.** Each copy holds about 83 MB, most of it the instance's own internal
  elements (the CPU circuit's 114 elements and their nested ICs), not the recorded bytes. The recording is about
  4.4 MB of the 828 MB for 10 copies (0.5%), so (a) cannot change the worst case much.
- **The clipboard is mostly carried files.** For 10 copies, 701 KB of the 787 KB payload is the files: about 70 KB per copy.
  Without them the payload is 86 KB. This is the cost of the EB.22 decision (paste keeps the carried files): a 1,000-copy
  copy would carry about 70 MB, where (b) would carry about one file set plus references.
- **The undo snapshot was not isolated.** The heap falls on delete, because the deleted instances are freed, so the
  retained cost of the undo entry is not measured here. The snapshot carries the same per-IC files as the clipboard,
  so it is likely of the same order, about 70 KB per copy. This needs a separate measurement.

Open questions for the worst case:

1. Whether the per-instance internal circuit (about 83 MB for the CPU IC) is intended. It is outside IC-4: the shared
   definition shares the parsed bytes, not the instances' internal elements.
2. Settled: the clipboard carries the files (EB.22), each once per payload (P5.21).

## Per-instance memory: where the 83 MB goes (investigated)

One instance of `level9_cpu_16bit_risc.panda`, loaded with `IC::loadFile()` in a debug build: heap in use +85,375,200 B.

The instance is not 114 elements. The 114 top-level elements expand to **6,842 elements**, of which **338 are nested ICs**,
nested six levels deep. Every element in the expansion is a full `QGraphicsObject` with its ports, label and connections.
The per-element cost is about 12.5 KB.

Massif (`valgrind --tool=massif`, peak snapshot), largest sites, inclusive, from the peak tree:

| Site | MB | Note |
|---|---|---|
| `QGraphicsPathItem` under `Port` (input and output ports) | 10.4 | the port's own graphics item |
| `QGraphicsPathItem` under `Connection` | 5.2 | one per wire, expanded |
| `QHashPrivate` bucket storage, `Connection*` | 7.1 | `Port::m_connectionSet`, one hash per port |
| `QBrush`/`QPen` built from `QColor` in `Port::updateTheme()` | 5.4 | converted on every theme update, per port |
| `QBrush::detach` (via `QPen::operator=(QColor)`) | 3.2 | same path |
| `QGraphicsSimpleTextItem` in `Element`'s constructor | 3.4 | the label item, built for every element |
| Remaining `QArrayData` allocations, many small sites | 10+ | vectors and lists per element |

Code facts that explain the table:

- `Port::m_connectionSet` (`App/Wiring/Port.h:257`) duplicates `m_connections` (`Port.h:255`) as a hash. It is used only for
  `contains`/`insert`/`remove` (`Port.cpp:75-87`, `:319`). Each port pays for a hash table even with zero or one wire.
- `ThemeManager` stores `QColor`s (`ThemeManager.h:63-70`), and `Port::updateTheme()` (`Port.cpp:277`) converts them into
  `QBrush` and `QPen` values on every call, allocating each time. `QBrush` and `QPen` are implicitly shared, so the
  converted values could be cached once per theme.
- `Element`'s constructor always creates the label item (`Element.cpp:61-64`) and hides it when the type has no label.

## Proposal

The 85 MB is spread over many small sites, so no single fix removes it. It splits into two tiers.

**Tier 1: local waste, low churn.** Estimated from the table, to be verified by re-measuring:

1. Replace `Port::m_connectionSet` with the list it mirrors (linear search over a port's wires). Estimate: about 7 MB (8%).
2. Cache the `QBrush`/`QPen` values in the theme on theme change, so `updateTheme()` copies shared values instead of
   allocating. Estimate: about 8.6 MB (10%).
3. Create the label item only for types with a label. Estimate: about 3.4 MB (4%) per element that has no label.

Together about 19 MB (about 22%). These do not change any behavior; each is a change to one file.

**Tier 2: the expansion itself.** This is the fix that bounds the worst case. Every instance of a nested IC builds the
whole sub-circuit as graphics objects, so memory grows with (instances × expanded tree), and the expanded tree of a real
CPU is 6,842 elements. Two designs:

- **2a. A shared, graphics-free netlist per definition.** The definition (already shared through `ICDefinition`) holds a
  flat simulation netlist, and instances keep only their per-instance simulation state. Graphics are built only for an IC
  that is shown or opened. Memory per instance then scales with its state, not with the tree.
- **2b. Lazy internal graphics.** Keep the element objects for simulation, but build their `QGraphicsItem`s only when the
  IC is displayed, previewed or opened. This saves the graphics share (roughly the port, label, path and brush rows above)
  but keeps the element objects, so it is a smaller gain than 2a.

2a is the design that bounds the worst case, but it changes the simulator's data model and needs its own plan and audit
(the simulation, the IC editor and the preview read the internal elements today). 2b is a smaller step toward it.

## Open questions

1. Whether the Tier 1 items should land on this branch (02c or 05). They are independent of IC-4.
2. Whether Tier 2 (2a or 2b) gets a plan of its own, and which design you prefer.
3. These numbers are from a debug build, heap in use via `mallinfo2`, and one instance. Re-measure on relwithdebinfo before
   deciding.

## Verification of the per-instance claims

Measured on the relwithdebinfo preset (the heap matches the debug build: 85.4 MB either way). Probes and experiments
were reverted afterwards; the tree is clean.

| Claim (previous section) | Result |
|---|---|
| One CPU instance expands to 6,842 elements, 338 nested ICs, depth 6 | Verified: 114 top-level, 6,842 elements, 338 nested, depth 6, 24,120 ports, 12,086 wires, 3,648 labelled |
| Undo stack has no limit | Verified: 300 pushes leave 300 entries |
| A select-all delete's undo entry keeps about the file bytes per copy | Measured: 1.05 MB for 10 copies, 4.2 MB for 50 (about 84 to 105 KB per copy). It holds serialized data, not live elements: the 83 MB per copy is freed by the delete |
| The editor and preview read internal elements | Corrected: no editor or preview path reads them. The preview uses a count (`m_previewElementCount`). Readers are the simulator, the two code generators, and tests |
| Internal elements are drawn | Corrected: they are never added to a scene and never parented to their IC (no `addItem` or `setParentItem` for them in `IC.cpp` or `ICLoader.cpp`). They are held only for simulation and code generation |
| Per-unit costs behind the massif rows | Measured per item: label item 755 B, connection set 611 B, `QBrush` 119 B, `QPen` 216 B |

### Tier 1, measured (each experiment applied alone, then together)

| Change | Tree heap | Saving |
|---|---|---|
| Baseline | 85,378,176 B | |
| A: drop `Port::m_connectionSet`, use the wire list (linear search, same result) | 74,141,664 B | 11.2 MB (13%) |
| B: theme port members as `QBrush`/`QPen` (converted once per theme, not per port) on top of A | 65,443,792 B | 8.7 MB more (A+B: 19.9 MB, 23%) |
| C: lazy label item for label-less types | not applied | at most 3,194 × 755 B = 2.4 MB (the earlier 3.4 MB was too high) |

Tests with A and B applied: `TestThemeManager` 23 passed, `TestCommands` 113 passed. B changes the port members' types, so
`TestThemeManager` checks `.color().isValid()` for them. Neither experiment is committed.

Corrected estimates: A was estimated at 7 MB and measured 11.2 MB; B at 8.6 MB and measured 8.7 MB; C at 3.4 MB and
at most 2.4 MB.

### What this changes for Tier 2

Internal elements are never drawn, so the `QGraphicsObject` base and the port graphics items exist only so the
simulator and code generators can use the element objects. Option 2b (lazy graphics) therefore saves little: the
objects that remain are still graphics objects. The saving that matters is 2a, a graphics-free element type for
internal use, which is a change to the element hierarchy and needs its own plan.

## Many copies: 8.26 GB for 100 CPU instances

Measured on relwithdebinfo, heap in use after loading `N` copies of `level9_cpu_16bit_risc.panda`:

| Copies | Heap |
|---|---|
| 10 | 829 MB |
| 50 | 4.13 GB |
| 100 | 8.26 GB |

The cost is linear: 83 MB per copy, each copy building its own 6,842-element expansion.

What is and is not in the 83 MB per copy:

- **File bytes are not the cost.** One copy holds 339 `filesRead()` maps and 545 entries: 432 KB logical, 346 KB of
  distinct buffers. That is 0.4%, as the earlier IC-4 measurement said. The massif attribution that put about 38 MB under
  `IC::loadFile` and `loadState` came from a nearest-frame heuristic and is not reliable.
- **The object graph is about 13 MB, measured by `sizeof`:** 6,504 `Element` × 928 B, 338 `IC` × 1,208 B, 24,120 ports ×
  168 B, 12,086 connections × 208 B. Keeping these objects leaves at least 13 MB per copy, 16% of today's, or 1.3 GB for
  100 copies.
- **The graphics layer is most of the rest.** The top-level massif sites, which are direct children and reliable: port
  graphics items 10.4 MB, connection graphics items 5.2 MB, label items 3.4 MB, and brushes and pens 8.6 MB. That is about
  28 MB, a third of the copy, and it is graphics that internal elements never draw.
- **About 40 MB per copy is not yet attributed.** It is heap behind the element classes and their containers. Resolving
  it needs an allocation count by type, not the nearest-frame heuristic.

Options, with 100 copies as the target:

| Option | Per copy | 100 copies | Status |
|---|---|---|---|
| Tier 1 (connection set, theme brushes) | 63 MB | about 6.3 GB | measured on 10 copies: 629.6 MB |
| Drop the graphics layer from internal elements, on top of Tier 1 | about 44 MB (estimate: 63 MB less the port, connection and label sites, 19 MB; the brushes are already in Tier 1) | about 4.4 GB | estimate, not built |
| Share the expanded structure per definition; each copy keeps only its state | under 1 MB (estimate; the per-element state layout is not designed) | under 100 MB | estimate, not built |

The third option is the only one that bounds the case: once the element objects are shared, the per-copy cost is the
simulation state, not the 6,842 objects. It changes how the simulator, the code generators, IC save and the undo
snapshots read internal elements. The second option is a partial step toward it and needs most of the same refactor.

Recommendation: land Tier 1 now (it is measured and small), then plan the shared structure as its own change. Before
planning it, resolve the 40 MB remainder with an allocation count by type.

## Attribution by type, one CPU copy (measured, sums to the measured 85.4 MB)

Method: count one loaded copy's elements by type, measure the heap of one standalone element of each type (20 samples
each, kept alive), then add the terms that the loaded copy has and standalone elements do not. Probe reverted.

| Term | Count | Unit cost | Per copy | Share |
|---|---|---|---|---|
| Proxy `Node` elements (one per nested-IC pin, `ICLoader::loadBoundaryElement`) | 3,310 | 5,688 B | 18.8 MB | 22% |
| `Mux` | 1,109 | 8,138 B | 9.0 MB | 11% |
| `DFlipFlop` | 792 | 10,458 B | 8.3 MB | 10% |
| `And` | 874 | 6,751 B | 5.9 MB | 7% |
| Other gates and I/O types (`Not`, `Or`, `Nor`, `Xor`, `InputVcc`, `InputGnd`) | 419 | 4,400 to 6,762 B | 2.5 MB | 3% |
| Element ports beyond the type's default count | 1,516 | 1,094 B | 1.7 MB | 2% |
| Connection sets (`Port::m_connectionSet`) | 18,472 connected ports | 611 B | 11.3 MB | 13% |
| Wires: connection objects, then their geometry once attached | 12,086 | 890 B + 87 B | 11.8 MB | 14% |
| Nested-IC objects and their ports | 338 ICs, 3,310 ports | 2,690 B; 1,094 B | 4.5 MB | 5% |
| Label text | 3,310 labelled | 47 B | 0.15 MB | 0% |
| Simulation vectors | 0 | | 0 | 0 |
| Not attributed | | | 11.4 MB | 13% |

Checks: the sum of the terms is 74.0 MB, plus the 11.4 MB not attributed, equals the measured 85.4 MB. The connection-set
term (11.3 MB) matches the 11.2 MB that Tier 1 A saved when the sets were removed. Simulation vectors are not allocated on
load, so they are not a cost.

What this adds to the options:

- **Proxy nodes are the largest single item, 22%.** A proxy Node is a pass-through: it carries a pin's signal from the
  outer wire to the inner one. Removing them means the loader connects the outer and inner wires directly, which changes
  the simulator's element graph, so it needs its own verification (the topological order, the wireless Tx/Rx path, and the
  pin names the Node carries).
- **Wires and their sets are 27%.** The wires (14%) stay while the internal elements do, though their graphics can go;
  the sets (13%) can go, and since P2.66 a port keeps one only past 16 wires.
- **Estimate after Tier 1 and the proxy removal:** about 85 - 20 - 19 = 46 MB per copy, so about 4.6 GB for 100 copies,
  against 8.26 GB today. Not built or measured.
- **The 11.4 MB not attributed** needs a different probe. The candidates are the per-element and per-wire parent-child
  lists and the nested ICs' internal containers.

## Sharing the internals across copies

Question: can N copies of one IC share one expanded structure, so that N copies cost about one copy (83 MB) plus a small
per-copy part?

Measured facts that decide it:

- **Internals are not changed by anything outside the simulator.** Within `App/`, the internal elements are read by the
  simulator, the code generators, `IC.cpp` (destruction, save and restore of simulation state) and `ICLoader` (load only).
  No editor, preview or MCP path writes to them. The only per-instance change is simulation state.
- **The simulation state of one simulated copy is 9,991 statuses, 40 KB** (`saveSimState()` of a CPU copy after three
  simulated updates).
- **The simulation adds 1.81 MB per simulated copy** (heap after start minus heap after load). Most of it is the per-element
  simulation vectors (about 180 B each, 6,504 elements), not the values.
- **Simulation vectors are not allocated on load.** An unsimulated copy costs what the load costs.
- `ICDefinition` already shares the parsed bytes by path and content, so the natural key for a shared expansion exists.

Design:

1. **One expanded structure per definition, shared by every copy** of that file (and by nested uses of it). This is the
   83 MB, paid once. An unsimulated copy then costs its `IC` object, about 1.2 KB.
2. **Per-copy simulation state, kept outside the shared elements.** Two ways to get there:
   - *Swap:* before an IC's internal update, restore that copy's state into the shared elements; after it, save it back.
     The seam exists: `saveSimState()` and `restoreSimState()` already serialize the whole subtree, which BeWavedDolphin
     relies on to leave a circuit as it found it. Cost: one save and one restore per element per tick, about the same as
     the element updates themselves. Lowest churn.
   - *Frame:* the kernels read and write a per-copy state array indexed by element, not the element's own vectors. Best
     CPU. Touches every element type's kernel, so it is the larger change.
3. **Per-copy state with flat arrays** gains CPU time over the swap, not memory: either way a copy keeps the 40 KB of
   values, and the 1.8 MB of per-element vectors exists once, in the shared elements (corrected 2026-12-25).

Estimates, not built:

| Copies | Today, simulated | Shared structure, swap (40 KB per copy) | Shared, flat state (40 KB per copy) |
|---|---|---|---|
| 1 | 85 MB | 85 MB | 83 MB |
| 100 | 8.26 GB | about 89 MB | about 87 MB |

Checks before building: confirm that everything the simulation changes per copy is inside `saveSimState()` (the clock's
timing, the audio box's playback, and the port status used for validity), and that no code path writes to an instance's
internal elements outside the simulator.
