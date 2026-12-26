# Plan: a nested IC does only what is necessary

Status: proposal, 2026-12-24. Nothing of it is built, and the user has not decided on it. §5 and §6 were brought up to
date on 2026-12-26, with `00-plans` at `beb54c433` and `04-element-presentation` at `1fa1d3a4f`. The rest was read and
measured on 2026-12-24, on `after-stack` as it was then. The measured circuit is `level9_multi_cycle_cpu_8bit`, unless a
line says otherwise.

`IC_STACK_PLAN_REPORT.md` checks the same part of the plans in detail. Its first decision, to move P8.15 to right after
P8.3, is a smaller way to shorten the gap of §6.

## 1. The cause

There is one class for two jobs. A `GraphicElement` is a part of a drawing and a part of a calculation, and an IC holds
its circuit as a complete second drawing that nobody can see. So every nested IC loads, draws, sorts and simulates as
the canvas does, once per copy.

| Inside the CPU | Count |
|---|---|
| ICs | 766 |
| Different circuits among them | 32 |
| Drawable parts built, every copy | 44,428 |
| The same, each circuit once | 3,210 |
| Parts that calculate (gates, multiplexers, flip-flops, constants) | 4,754 |

The other 39,674 parts are 25,871 nodes (corners and junctions of wires), 7,722 input and output elements, 5,316 notes
(texts, frames, arrows) and 765 nested IC bodies. The 16-bit CPU has 2,955 ICs of 29 different circuits.

## 2. What a nested IC does, and what is necessary

| When | What each copy does now | What is necessary |
|---|---|---|
| Load | Opens and reads its file | Read each different circuit once |
| | Builds every part as a drawing: ports, label, tooltip, translated names, picture, colours | Nothing |
| | Builds the notes and lays each text out about 10 times | Nothing |
| | Builds its input and output elements, then replaces them by nodes and deletes them | The pins' names, order and default values, once per circuit |
| | Allocates a picture for a body that is never displayed | Nothing |
| Every update | Evaluates 85,000 wire nodes, against 14,000 evaluations of gates | The gates, reading their real source |
| | Calculates again though nothing changed | Only the ICs whose inputs or flip-flops changed |
| | Draws a wireless node's icon again on every change of its value | Nothing |
| Restart, or any edit of the canvas | Connects and sorts all 766 circuits again | Set the values back; the order can't have changed |
| Delete, reload | Destroys 44,428 parts and their wires | Free one block of values |
| Waveform | Saves and restores the values part by part | Copy one block of values |
| Export | Both exporters walk every copy's parts | The circuit, only while exporting |
| Hover preview | Reads the file again already | Unchanged |

Who reads the inside of an IC today: the simulation, the two exporters, the waveform's save and restore, the preview
(default values of nested pins) and seven test files. **Nothing in the application shows a value from inside an IC, and
the tests outside the simulation read only its structure.** Theme and language changes don't reach the inside at all.

The parts that stay inside an IC have no run-time state besides their input and output values. A truth table's key and
a node's wireless channel come from the file, so they are the same in every copy.

## 3. The design

Three things instead of one:

1. **Definition**: one per different circuit, shared, never changed. It holds the pins (name, order, required, default
   value), each calculating part (kind, port counts, truth table), the real source of each input, the nested definitions,
   the calculation order, and whether there is a loop. It has no notes, no positions, no drawing.
2. **State**: one block of values per IC on the canvas, with a range for each nested IC.
3. **The IC on the canvas**: the body, its pins and its label, as now, with a definition and a state.

A nested IC is then a range in a block of values, not an object. It can't draw, load or sort anything.

- In the stack, the definition is the decoded one that plan 5 already plans (P5.20). On the current code it would be made
  by building the circuit's elements **once** with today's loader, reading them, and deleting them, so that every older
  file format keeps its one reader.
- The logic of each gate becomes a function of values, used by the parts on the canvas and by nested ones, so there are
  not two versions of a flip-flop.
- The exporters ask for the elements of an IC when they run, and these are deleted afterwards. The exported code stays
  the same byte for byte.

## 4. Attacks on the design

| Attack | Answer |
|---|---|
| Nodes left out everywhere | **Broke**: 4 of 800 random circuits gave other values, all with loops. The definition keeps the nodes in circuits with loops; without loops 800 of 800 were equal |
| Skipping an IC because its inputs are the same | **Broke** when done naively (580 of 800 differ), because clocked parts remember the last tick. With the state and the last commit checked too, all 1,100 random circuits, 69 components and 106 examples were equal |
| Keeping the order over a restart or an edit elsewhere | Equal in 800 of 800 random circuits, 69 components and 106 examples |
| Leaving out the notes changes the exported code | **Broke**: 11 of the 22 circuits compared. Both exporters number their variables by the position of each part, notes included. That is why the exporters get the real elements, on request |
| A nested file changes, the outer file doesn't | The definition is found by the bytes of its file **and** of every file nested in it |
| Two folders with the same circuit but other files beside it | The folder is part of the key |
| Circular nesting, or more than 16 levels | A definition knows its own depth; both checks and their messages stay |
| An older file is written back when it is opened (migration) | Happens once, as the definition is made; the notes must be read then, or they would be lost from the file |
| Flip-flops of different ICs on one clock | All blocks start and commit the tick together, as all flip-flops do now |
| An edit of the canvas keeps the values | The block stays while the definition is the same |
| An IC is reloaded in the middle of an update | The update holds the definition it started with |

The comparisons ran the changed and the unchanged program side by side, with every value compared after every update.
The trials changed today's engine; the design itself has not been built. Two comparisons were stopped before the end:
random circuits with combinational loops (300 of 800 done, only for skipping), and the exports and pictures (22
circuits finished). The components with "cpu" in their name were not compared.

## 5. Steps

Each step works on its own and is checked before the next. The last column says what the stack already plans for it.

| Step | What | In the stack |
|---|---|---|
| 1 | The side-by-side comparison becomes a permanent test: components, examples, random circuits | New |
| 2 | The logic of each gate as a function of values; nothing else changes | In part: plan 4 moved it out of the element classes (`KernelLogic`, P4.7b to P4.7f, done), but its functions take an element |
| 3 | The definition, with its cache, compared with the elements it was made from | Plan 5: P5.2 (one parse per file) and P5.20 (decoded) |
| 4 | The tests stop reading the elements inside an IC | Plan 5: P5.22 |
| 5 | The exporters get those elements on request, deleted afterwards; the exports equal byte for byte | Plan 7's open question P7.38 |
| 6 | The IC runs on its definition and state, compared with the old way; then the old way is deleted: the kept elements, `ICSimulation`, the nodes that replace pins, the recursive save and restore | Plans 7 and 8 (P8.15) |
| 7 | Load, update, restart and memory measured, and only then a decision about the canvas itself: texts laid out about 10 times, repeated picture work, the wireless icon | Partly plans 4 and 13 |

What to expect: 7 % of today's parts built at load, no sorting inside ICs at a restart, and far fewer evaluations per
update. The times are not measured. For memory, the stack's own measurement of this CPU (on the old `05-semantics`) is
38.0 MB per copy, of which 17,924 bytes are state.

## 6. Where it belongs

### Where the stack is

The branches are being remade by hand for the new plan order (`LEDGER_migration.md`). On GitHub on 2026-12-26:

| Old branch | New branch | State |
|---|---|---|
| `01-characterization` to `02c-exception-boundaries` | The same names | Remade in place, each on the one before it |
| `03-element-types` | `03-element-model` and `04-element-presentation` | Done (MG.3) |
| `04-ics-and-format` | `05-ics-and-format` | Next (MG.4), not there yet |
| `05-semantics` | `06-semantics` | Not there yet |

So the old branches are only the model that the new ones are written from. The shared parse of an IC file
(`ICDefinition`) exists **only there**. On the newest remade branch, `04-element-presentation`, the gate logic is outside
the elements (`KernelLogic`), but a nested IC still works as §2 describes: each copy builds all its elements.

### The gap

In the plans, each copy keeps building all its elements until the last step of plan 8. That is eleventh in the order,
and the next one to be made is the eighth, plan 5. Until then plan 5 keeps them for the old engine and the exporters (P5.11, P5.D7), and
plan 7 for the exporters (P7.D9).

### A. In the stack, at the end of plan 5 (recommended)

The migration already puts plan 5's new steps (P5.20, P5.21, P5.22, P5.11) right after `05-ics-and-format` is remade
(MG.4). The decoupling is one more step there, after P5.22 and before `06-semantics`. Of what is written so far, only the
gate logic has to change, because neither of these two branches exists yet.

| Row | Change |
|---|---|
| P4.7b to P4.7f | The gate logic takes values instead of an element. These rows are done, so this is now a new step in plan 5, which changes `KernelLogic.cpp` |
| New row in plan 5 | Steps 1, 5 and 6 of §5 |
| P5.11, P5.D7 | Setting an IC's reference no longer builds its elements |
| P5.20 | Also keeps each part's position in the file, and leaves the notes out |
| Plan 6 | Five of its old commits that change the engine touch the gate logic, `ElementSimState` or `ICSimulation`. Those on the gate logic then count for nested ICs too; the one on `ICSimulation` (`f6380c8ad`) is written on the new code |
| P7.D9, P7.38, plan 7's §2.15 | Answered: the elements are built only for an export |
| Plan 7's core | Replaces step 6's calculation of nested ICs. The definition, the gate logic and the comparison stay |
| P8.15 | Only the building on request is left to delete |

It keeps the plans' rule that plans 3 to 5 change no simulation behaviour: every value has to equal today's.

What it costs: step 6's calculation of nested ICs is thrown away at plan 7, two plans later. What it buys: from plan 5
on, nested ICs are light, and plan 6's tests, which run the IC components, run on them.

### B. On the current code

Only as a trial. The branch this was read on is a playground for testing things while the stack is being made, so nothing
is released from it, and the stack rewrites the same files (`ICLoader`, `ICSimulation`, `Simulation`).

`00-plans` is the only branch that changes the plans, so the rows above belong there once approved, without
naming the playground branch.
