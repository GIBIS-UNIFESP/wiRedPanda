# Proposal: the stack rebuilt so each concern has one plan

Status: proposal only. No plan file is edited and nothing is committed. Sources: the plan files on `00-plans`
(`2609592136`), read in their headers, outlines and step tables; the ledgers of `03-element-types`,
`04-ics-and-format` and `05-semantics`; `App/Element/IC.h` on `master` and on `05-semantics`, and a search of `master`
for every reader of an IC instance's internal elements. The checks of §6 add `IC.cpp` and `ICLoader.cpp` on
`05-semantics`, plan 8 §1 and §2.2, plan 9 §2.5 to §2.14, and a trial rebase of plan 3's commits in a scratch worktree.

## 1. What is mixed today

| Concern | Where it is today | Evidence |
|---|---|---|
| The element model and its presentation | Plan 3 holds both: descriptors, schema, serialization, commands, MCP, operations, audio (§3.3 to §3.8, §3.12 to §3.15) and presenters, the picture library, the painter, the picture key, themes and labels (§3.9 to §3.11) | Plan 3's outline and steps P3.12 to P3.16 |
| An IC | Spread over five plans: the definition (plan 4), the subclass kept (P3.26, carried), the internals kept through the switch (P6.D9), their deletion, the IC's fold and the definitions' move (P8.15), the preview's renderer (plan 9) | P3.26 and P4.11 are both `carried (to P8.15)` in their ledgers |
| What reads an IC's internals | The old engine (`ICSimulation`, `Simulation.cpp`, `IC::updateLogic`, the sim-state hooks) and the two exporters (`ArduinoCodeGen`, `SystemVerilogCodeGen`); three test files | A search of `master` for `internalElements()`, `internalInputs()`, `internalOutputs()` and the members |
| The exporters on the netlist | Plan 8, after plan 7, though only its temporal parts need plan 7 | Plan 8's "Depends on": plan 7 for each element's delay (P8.12, and the Arduino note of P8.7) |
| A window with no owner | From plan 6's switch to plan 8's landing the exports and the simulator follow different rules, held by a rule against a release (P6.32) | Plan 6 §5, plan 8's "Lands before" |
| Temporal mode | Plan 7, plus the temporal SystemVerilog export (P8.12) and the Arduino note on dropped delays (P8.7) in plan 8 | Plan 7's header defers the note to plan 8 |
| The editor | Plan 9 holds the document, the editing session, the controller, the new view and the CPU backend, in ten slices | Plan 9's steps |
| Goldens | Body goldens are plan 3's (P3.2), not plan 1's | Plan 3's step table |
| Memory | No plan owns it; per-copy memory was first measured in this session | `PROPOSAL_shared_structure_stack.md` §0 |

## 2. Rules for the split

1. **One concern per plan.** A concern's structural changes are made in its plan only; later plans read it, and no
   plan keeps something alive for a later one.
2. **The order follows the architecture's direction:** platform, model, semantics, simulation, outputs, editor,
   rendering, cost. A plan depends only on plans before it.
3. **Refactors are checked against plan 1's goldens; semantic changes against plan 5's spec.** Plans 03 to 05 below
   change no simulation behaviour (plan 05's format and undo changes are named golden changes, as today), and plan 1's
   goldens pin `master`'s behaviour exactly, which is stricter than the spec. So the
   spec sits directly before the first code that changes the semantics, the core, and is written once, on the model
   the reference reads. Plan 2's fixes are checked by their own failing tests, as today.
4. **Every golden and every baseline is plan 1's.** Body goldens move there, and so does a memory probe.
5. **The model holds no simulation structure.** What only old code reads is deleted with its last reader.
6. **A plan that opens a disagreement is followed directly by the plan that closes it.**

## 3. The stack

| # | Branch | Concern | Holds | Today's rows |
|---|---|---|---|---|
| 0 | `00-plans` | The plans | Plan files, the rules | none |
| 1 | `01-characterization` | Ground truth of `master` | Every golden, the probe harness, the rendering baseline; **the body goldens**; **a memory probe** (per copy at N = 1, 10, 50, 100) | P1.*, P3.2, new |
| 2 | `02-master-fixes` | Defects on `master` | Each with its failing test; the port wire index and the theme brushes | P2.* |
| 3 | `02a-qt-floor` | Platform: oldest Qt | Unchanged | QF.* |
| 4 | `02b-qt-ceiling` | Platform: Qt used | Unchanged | QC.* |
| 5 | `02c-exception-boundaries` | Platform: exceptions | Unchanged | EB.* |
| 6 | `03-element-model` | What an element is | Rename, ports as data, untranslated names, names on demand, the model's include check, descriptor, schema, serialization by schema, change funnel, appearance slots by key, commands and MCP on the schema, operations (the descriptor's, a click acting anywhere on the body), kernels, audio service, signals and casts | P3.1, P3.3 to P3.11, P3.17 to P3.22, P3.24 |
| 7 | `04-element-presentation` | How an element looks | Presenters, the picture library, the painter, themes and labels out of the element, the picture key, pictures that change or fail, the IC's body, the place on a body where a click acts; then the 31 subclasses deleted | P3.12 to P3.16, P3.23, part of P3.20 |
| 8 | `05-ics-and-format` | What an IC is and what a file holds | The shared definition and its cache, the preview per definition, pin names and pin order, the reload's undo, the document's copies; **the reference as a schema parameter, the IC's own `save()` and `loadState()` replaced, the definitions in the document's registry, undo snapshots naming definitions instead of carrying their files**, which needs the definition decoded (check 3 of §6); the internals left for the old engine and the exporters only | P4.*, the IC parts of P8.15, the undo dedupe, P7 of `PROPOSAL_shared_structure_stack.md` |
| 9 | `06-semantics` | What the simulation means | The spec, the oracles, the reference, the spec's traces | P5.* |
| 10 | `07-core` | How the simulation runs | Status in one byte, each type's delay, the builder (its first landing, checked against the reference), kernels, the core, the runner, the reset source, the suspend count, the switch; the old engine deleted | P6.* |
| 11 | `08-export` | Exports match the simulator | Both exporters on the builder (its order, its Tx map, its compiled definitions), two drivers refused, `Scene::elements()` off the priority walk, which goes with its last user; SystemVerilog and Arduino computing as the simulator, notes as data, the testbench and the differential in CI, the generators' rules, the corpora; **then the IC instances' internals deleted with their last reader, and the IC subclass with them** | P8.1 to P8.11, P8.13 to P8.15 (P8.15's IC-model parts moved to 05) |
| 12 | `09-temporal-mode` | Temporal mode | Everything temporal: the delay parameter, selectors, sweeps, MCP, examples; **the temporal SystemVerilog export and the Arduino note on dropped delays** | P7.*, P8.12, part of P8.7 |
| 13 | `10-document` | The model leaves the scene graph | Layer targets, orientation, bounds, ports, wires and labels as plain objects, neutral events and queries, the listener; `Scene` split into the document and the editing session, which takes the presentation state off ports and wires | P9.1 to P9.10, P9.14 to P9.16, P9.31, half of P9.11 |
| 14 | `11-controller` | Interaction | The controller's state machines, routing and snapping as policy, overlay state as data, the clipboard image behind an interface the old view implements until plan 12; controller tests; the fuzz harnesses moved | P9.17, P9.18, P9.32 |
| 15 | `12-view` | The view and the CPU backend | Painters out of the layer items, the sprite cache and its probe, the new view beside the old, the old view deleted; `Element` a plain class with ids | the other half of P9.11, P9.12, P9.13, P9.19 to P9.26, P9.30 |
| 16 | `13-model-cost` | Cost of the model | Unchanged | MC.* |
| 17 | `14-gpu-canvas` | The GPU backend | Unchanged | P10.* |

## 4. Where each mixed concern lands

- **An IC:** its model is plan 05 alone. Plan 04 draws its body like any type's; plan 07 compiles its definition and
  stops the simulation reading the internals; plan 08 moves their last reader, the exporters, onto the builder and
  deletes them, with the subclass that held them. Nothing is carried past the plan after the core.
- **The exporters:** they move onto the builder in plan 08, together with the rule changes that move brings (check 1
  of §6), directly after the switch, with no plan in between; their temporal parts are plan 09's.
- **Temporal mode:** one plan, plan 09, after the exports it extends.
- **Presentation:** element presentation is plan 04; drawing (CPU, then GPU) is plans 12 and 14, which read presenters
  and do not change them.
- **The editor:** model, controller and view in three plans (10, 11, 12). Plan 9's own order puts the editing session
  before the document (slice 6 before 7), so the split of `Scene` into both stays in one plan (10).
- **Memory:** plan 1 measures it, and every plan's end records it beside the rendering baseline. Gates: plan 2 (the
  port index and theme brushes: 84.3 to 64.6 MB simulated per copy of the 16-bit CPU, measured), plan 08 (internals
  gone; each definition compiled once since plan 07; the state per copy is 39,964 B, measured), plan 10 (ports, wires
  and labels as plain objects).

## 5. What it does to the branches that exist

| Branch today | Done | What changes |
|---|---|---|
| `01` to `02c` | Landed | `01` gains the body goldens and the memory probe; the rest stand |
| `03-element-types` | 79 rows done, P3.26 carried | Split in two. Its slices interleave (presentation in 4 and 5, model in 6 and 7), so the model's commits move before the presentation's, and P3.2 moves to `01` |
| `04-ics-and-format` | 18 done, 1 carried, 2 todo, 2 blocked | Becomes `05-ics-and-format`, gaining the IC parts of P8.15 and the undo dedupe; P4.11 closes in it |
| `05-semantics` | In progress | Becomes `06-semantics`, its content unchanged |
| none beyond | | Plans 07 to 14 are written from today's plans 6 to 10 by the mapping of §3 |

## 6. The checks (2026-12-21)

- **Check 1, the exporters on the builder before the core: failed, so the design changed.** The first draft put P8.1
  and P8.2 in a netlist plan before the core, claiming the exports' output unchanged. Plan 1's export golden (P1.16,
  §3.12) pins only an And gate and the three displays, so it cannot show a change; but plan 8 §2.2 records what the
  move did on the branch. The builder's order replaced `Scene::sortByTopology`, `Scene::elements()` took that order,
  and 22 payload goldens changed; the priority walk went with them. On `05-semantics` `Scene::elements()` has 18
  callers in `App` and `MCP` (BeWavedDolphin's model, exercises, the IC registry, the workspace's saves and pin
  order, the export controller, the IC controller, two MCP handlers), so its order is not the exporters' alone. And
  the builder reads a net with two drivers as Error (plan 6 §2.3), while plan 2's P2.30 test pins both exporters
  following the Tx into an Rx that a wire also reaches; plan 8 pairs the move with P8.3, which refuses such a net. So
  the move is a change to what the exports say, not a refactor, and goes in the export plan. The internals then go
  with their last reader in that plan, directly after the core: the netlist plan is dropped, the builder returns to
  the core as its first landing (as plan 6 has it), and the export plan follows the core with no plan between.
- **Check 2, plan 3's model commits before its presentation commits: one commit splits; textual conflicts expected;
  not built.** `03-element-types` has 72 commits above `02c`: the model in 1 to 20, presentation in 21 to 40 and 42
  to 44, model again in 41 and 45 to 59, the subclasses' deletion in 60 to 71. A trial rebase in a scratch worktree,
  moving 41 and 45 to 59 before 21, stopped at the first moved commit (41, each type's kernel in its descriptor) with
  25 files in conflict, all of the same kind: a presentation commit had rewritten the descriptor's `pixmapPath` line
  that the kernel line sits beside, so the resolution keeps both lines. The trial was aborted. Then each of the 16
  moved commits was checked statically against the 30 files the presentation commits created and the symbols they
  declare (`ElementPresenter`, `PicturePresenter`, `FootprintPresenter`, `ElementPainter`, `ElementPictures`,
  `PictureLibrary`, `BodyMeasure`, `BodyPainter`, `LabelMeasure`, `LabelMetrics`, `App/Presentation/`): 15 touch none
  and name none (46's matches are `ElementTypeDescriptor::appearanceKeyAt`, which it defines itself). One depends on
  presentation: 54, operations from the descriptor, adds `ElementPresenter::activationAt()`, the place on a body where
  a click triggers an operation, and the scene asks it. That part is presentation, so 54 splits: the descriptor's
  operations and the scene's dispatch (a click anywhere on the body, the presenter's default) in plan 03, the click's
  place on the body in plan 04. Not done: the reordered model block built and its tests run, which needs the
  conflicts of the 16 commits resolved; that is the restructure's own work.
- **Check 3, the IC's `save()` and `loadState()` replaced while the internals stay: possible only with the decoded
  definition.** On `05-semantics`, `IC::loadState()` resolves the reference (a blob, the document's copy, or the file)
  and calls `ICLoader::loadFromBlob()` or `loadFile()`, which parse the shared `ICDefinition` and then build the
  internals (`deserializeAndLoad()`, then `processLoadedItems()`). The IC's own ports come out of that build: the pin
  order from the deserialised elements (`PinOrder::loadedOrder`), the pin names from the proxy nodes
  (`pinNamesOf(ic.m_internalInputs)`), the preview's element count from the same list, and the files a snapshot
  carries from what the build read (`ICLoader::recordFilesRead`). `ICDefinition` holds the records as bytes, the
  metadata and the blob registry, nothing decoded. So plan 05 can make the reference a schema parameter only if the
  definition decodes at parse what the ports need: the pins in order with their names, required flags and levels, the
  element count, and the nested files. That is decision P7 of `PROPOSAL_shared_structure_stack.md`, which plan 05 then
  owns. The internals' build becomes a reaction to the reference's change (`parameterChanged()`), kept for the old
  engine until plan 07 and for the exporters until plan 08, which deletes it. Two details go with it: the port-map
  keys that `loadState()` re-registers because a load recreates the ports, and the skip that avoids rebuilding the
  internals when an undo restores the same blob or file, which stays as long as the internals are built.
- **Check 4, the tests that read internals: ten files, not three.** On `master` three files read them: `TestICInline`, `TestIc` (integration)
  and `TestSimulation`. On `05-semantics` the stack has added seven: `TestCommands`, `TestComponents`, `TestIC` (unit),
  `TestICRegistry`, `TestElementHandler`, and the fuzz helpers `FuzzCircuitDir.h` and `FuzzICRegistry.cpp`, which
  count a definition's size through an instance's internals. In `App` and `MCP` the readers are unchanged from `master`:
  the two exporters, the loader that builds them, `ICSimulation` and `Simulation.cpp`. So the design's premise holds
  on the tip, and plan 05 moves ten test files (not three) onto the definition, the fuzz helpers among them.
- **Check 5, plan 9's split into the document, the controller and the view: holds, with one step split and one seam.**
  Read in plan 9 §2.5 to §2.14. Plan 9 puts P9.11 to P9.13 (slice 5) before the session, the document and the
  controller (slices 6 to 8); the split moves them after. P9.11 is two things: the painters out of the layer items,
  which §2.12 defines as the CPU backend's (`WirePainter`, `PortPainter`, `LabelPainter`, `ElementPainter`) and which
  can wait for the view plan; and presentation state off ports and wires, which §2.8 gives to the editing session
  (the highlight, hover, the visibility predicate the renderers read), so that half goes into plan 10 with the
  session. The sprite cache and its probe (P9.12, P9.13) are the CPU backend's and nothing in §2.8 to §2.10 reads
  them. The seam: the controller's clipboard image goes "through an interface the editor declares and the canvas
  installs with the CPU backend's export mode" (§2.10), so plan 11 declares the interface and the old view's
  rendering implements it until plan 12 installs the export mode. The document (§2.9) needs the core and its runner,
  which plan 07 lands before it. The controller's other dependencies are the session's and the document's, both in
  plan 10.

## 7. Corrections to earlier answers

- Plan 9's P9.4 reads the document's item registry and spatial indices (plan 9 §2.4), not the IC definitions'
  registry, so plan 9 does not depend on the definitions' move.

## 8. The redraft (2026-12-21, drafted, for review)

The user chose "redraft", with every row and decision ID renumbered to its new plan. Branch `plans-redraft`, from
`05-semantics` (`b4f7297b64`), in the worktree `/var/tmp/wp-plans`: the plan files of plans 1 to 5 were amended on
their own branches (about 3,900 lines against `00-plans`), so the tip holds every plan file's current text, while
`00-plans` holds plans 1 to 5 as first written.

ID scheme:

- A plan that moves whole keeps each row's number and takes the new prefix: P4 to P5, P5 to P6, P6 to P7, P7 to P9,
  P10 to P14; `MC` unchanged; P8 kept.
- Plans 03 and 08 keep their rows' numbers; a row that leaves leaves a gap, named in the step table.
- A row moved into an existing plan takes that plan's next free number (P3.2 to P1.50; P8.12 to P9.18).
- A plan made of moved rows (04, 10, 11, 12) numbers them from 1, with a "Was" column.
- A sub-ID keeps its letter (P3.12b to P4.1b).
- The full map is the rules' §5, so the old IDs in commit messages, records and code comments still resolve.

Steps, each a commit on `plans-redraft`:

1. The rules: the plan table, the principles, §5's map.
2. File renames and the splits (03 into 03 and 04; 09 into 10, 11 and 12).
3. The ID map applied by a script, gated: it refuses an ID outside the map, and the inverse map restores the input
   byte for byte. Ranges ("P9.27 to P9.29") listed and checked by hand.
4. Each plan's content by hand: its header, its sections, the rows that moved, prose plan numbers.

Not in the redraft, for the restructure itself: code comments and live documents that cite old IDs (11 source files,
`DEVELOPER_GUIDE.md`, `.claude/RELEASE_NOTES.md`); `Scripts/check_stack.py`'s branch list; the records (reviews,
analyses), which keep the IDs of their time.

Done: 18 commits on `plans-redraft` (`2f25c93804` to `63467eace8`), documentation only, not pushed, `00-plans`
untouched. Steps 1 to 3 as above; step 4 one commit per plan (3, 4, 1, 5, 6, 7, 8, 9, 10 to 12 together, 13, 14),
then plans 2 to 2c, the memory probe beside the baseline at every plan's end (the rules' §3, a row in each ledger
that lacked one), and a cross-check over every file:

- every "plan N's PM.x" and "plan N (PM.x)" whose numbers disagree, fixed;
- every "plan 3" and "plan 9" read by content: plan 3 for the model (descriptors, schema, funnel, audio service,
  include check), plan 4 for presentation; plan 9 for temporal mode, plans 10, 11 or 12 for the old editor's parts;
- every list of plans ("plans 3 to 10" to "plans 3 to 14"); branch and file names; lines over 120 characters added.

Kept as records: log lines and audit rows describing a plan's text at their date, which say where they name the old
number ("the editor plan (plan 9 then)"); branch names of measurements taken on the existing branches
(`03-element-types`, `04-ics-and-format`, `05-semantics`).

Edits: the ID and whole-plan renumbering by the two gated scripts; everything else by hand, except two small asserted
python3 replacements (the LEDGER_03 header, four plan 9 references in PLAN_07), and the baseline rows appended to
eight ledgers by one loop.
