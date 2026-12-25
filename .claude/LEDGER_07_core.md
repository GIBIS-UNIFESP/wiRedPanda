# Ledger: plan 7, the simulation core

Tracks the items of `.claude/PLAN_07_core.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P7.6a`, `P7.6b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `07-core`, from `06-semantics` once plan 6 has landed; not created yet.

**Open decisions:** P7.38, whether the internal elements are built lazily until plan 8 (the user's "evaluate: yes",
2026-12-21); P7.31 needs the user once its pictures are drawn, and P7.30 if a single instant needs a lower round
budget. P7.40, the user's Restart, is ruled (2026-12-21: kept as a power-on of the core, P7.D12).

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P7.1 | Status in one byte (§2.1) | todo | | A test checks the size; plan 1's payload goldens show no byte of a file moves |
| P7.2 | Each logic type's delay in its descriptor (§2.2) | todo | | A test reads all 16 types' delays and that the others have none; shown to fail by a changed value |
| P7.3 | The netlist builder and its tests, the first landing (§2.3) | todo | | W3 and the empty label: shown to fail by a builder that aliases an empty label or stays silent on W3. Its nodes compared with plan 6's reference on random circuits and the IC fixtures; shown to fail by a positional order, a duplicated label read from one Tx, a nested change not recompiled, a failed build that changes the netlist, an open input not wired to its default's constant slot |
| P7.4 | The kernels, checked as plan 6 checks the reference's and against them (§2.4) | todo | | Shown to fail: a gate ranking Error over Unknown, a kernel reading a non-level one way, a memory kind storing one order's result; the memory test moves one switch a tick |
| P7.5 | The core: rounds, memory, loops, pulses and divergence, trips and the budget (§2.5) | todo | | Plan 6's hand-written cases in lockstep, each shown to fail with its rule undone; the repeated state without its pulses runs a latch passing its own pulse to the budget (as on the branch) |
| P7.6 | The core: delays and ties, clocks, ticks and the deadline (§2.5) | todo | | P6.D36's phase rule (P6.7f's nine waveforms in both modes; a delay of 0.25 powers on LOW, shown to fail with a clock HIGH at power-on). Shown to fail: an edge at exactly a half period; a tie merge that wakes readers without undoing the pass (as on the branch); a temporal start with no change due that runs an instant (as on the branch); a clock owed two edges in one tick that runs one |
| P7.7 | Snapshots, the sweep guard and settle (§2.6) | todo | | Shown to fail: a snapshot restored onto another build, fatal in every build (as on the branch); a seed back to the published level left live under a zero budget (as on the branch); a settle that seeds a clock |
| P7.8 | Rebuilds and the mode switch (§2.7) | todo | | Shown to fail: the shrunk gate's edge in temporal mode (as on the branch) and its functional twin, new; an IC reload that powers its internals on (as on the branch); a mode switch that seeds |
| P7.9 | The lockstep, IC internals by place, and plan 6's hand-written cases on it (§2.9) | todo | | Shown to fail: two nodes inside one IC swapping values, which the branch's multiset missed; a dropped trip or warning |
| P7.10 | Plan 6's oracles and walks on the core (§2.9) | todo | | Shown to fail: the pulse model's correction undone in the core alone |
| P7.11 | The fuzzer (§2.9) | todo | | Registered in both fuzzer presets, the unattended-run script and the coverage report, with its corpus directory; its seed checked at start-up; shown to fail by a planted difference |
| P7.12 | Every fixture, example and IC component at power-on and clocked, nothing tripping unless meant to (§2.9) | todo | | Shown to fail: a free-running ring without its enable trips; each circuit meant to trip is named in the test |
| P7.13 | The review of `temporal-engine`, its core-level cases as regression tests (§2.9) | todo | | Each shown to fail with its defect put back: clocks on wall time in temporal mode, publications applied one at a time, sampling before a trip's cone settled; sampling timed at 8,000 flip-flops on one clock |
| P7.14 | Plan 6's larger loops timed on the core; the work limit set, in the spec first (§2.8) | todo | | Closes plan 6's P6.24 |
| P7.15 | The reset source, whole (§2.10) | todo | | Shown to fail: a settle that skips a release falling due (as on the branch); an element golden without its row (as on the branch); the MCP client's type-coverage test without the type |
| P7.16 | The suspend count in the model (§2.12) | todo | | Shown to fail: a model file that includes the runner's header fails the include check; blockers nest |
| P7.17 | The runner (§2.11) | todo | | Its headless tests with a manual clock, each shown to fail by its break: a pause that loses phase, a publication of unchanged slots, a timer that wakes on an idle circuit or misses a due edge, a user change stamped late |
| P7.18 | The switch: callers, blockers, the sweep, ports and outputs from the runner, the audio (§2.13) | todo | | The callers counted again on `master` when the switch starts; every caller compiled against the runner |
| P7.19 | The old engine deleted, its tests rewritten or deleted by name; the tests moved onto the core (§2.13) | todo | | Each deleted test named in its commit; each changed expectation named by its cause |
| P7.20 | Every place a status is read as a level, decided (§2.13) | todo | | Decided: MCP's boolean `value` is `set_input_value`'s input write, an input's on or off state, which is a level by definition, so it stays; the output reads already return the four-state `status` (`ElementHandler.cpp:706-721`), and no response sets a boolean output. Known gap: the reads that stay until the switch (MCP's `value`, BeWavedDolphin, the exporters until plan 8). The search run again; each place's test reads a non-level through plan 1's readers and fails on a level for Unknown |
| P7.21 | `master`'s behaviours kept or dropped by name (§2.13) | todo | | Each kept behaviour has a test; the idle test fails on a timer that keeps waking |
| P7.22 | The goldens: the spec's traces, every changed golden named (§2.13) | todo | | Each changed golden named by plan 6's list |
| P7.23 | What the exporters read, kept until plan 8 (§2.13) | todo | | The exporters' goldens unchanged by the switch |
| P7.24 | The lock tooltip's sentence on unlocking (§2.13) | todo | | A test reads the tooltip |
| P7.25 | The counters' and the JK's suites run on the core; their reset inputs are plan 6's, P6.41 and P6.42 (§2.14) | todo | | Every embedder found in the generators; the counters' suites run on the core |
| P7.26 | The 4-bit display counter example (§2.14) | todo | | Its walk reaches a defined count |
| P7.27 | `CLAUDE.md` and the developer guide on the core and the runner, with temporal mode reachable only from tests until plan 9 (§2.14) | todo | | |
| P7.28 | The measurement after the plan (§2.16) | todo | | Tick, rebuild, status gather and memory on the named fixtures, both modes, against `master`'s engine; sampling linear in the flip-flops on one clock |
| P7.29 | Whether an IC's first reload in a scene always brings another definition (§6) | todo | | With plan 5's P5.9: what the core's node ranges do across it |
| P7.30 | A tick's bound: one deadline for both modes (P7.D11); the worst single instants timed (§6) | todo | | Shown to fail: a functional tick on the ring of latches with pulsing inputs that runs past its deadline; a running time that runs ahead of a core behind it (the backlog grows); a lower round budget, if one instant stalls, goes into the spec first, and to the user |
| P7.31 | What the user sees new: the reset source's picture and icon, a display's and an LED's non-level (§6) | todo | | Shown to the user before their slices are finished |
| P7.32 | No release between this plan's switch and plan 8's landing, which follows it directly (§6) | carried (to plan 8's landing) | | Closed when plan 8 lands |
| P7.33 | The stamp of a user change: its resolution, set by the runner, measured against P6.33 (§6) | todo | | Set before the runner's functional tick is timed; a rule goes into plan 6's spec first |
| P7.34 | The Error tag's encoding in the status byte, with the size test and plan 1's payload goldens unchanged (§6, P6.28) | todo | | Chosen with §2.1's layout; checked by the size test and the goldens |
| P7.35 | The open-input flag removed from the netlist (§2.3) and the kernels (§2.4): an open input reads its default's constant, checked against the reference's kernels on open Unknown defaults | todo | | Changed with plan 6's P6.32; the scene goldens with an open input beside a dominating level change and are named |
| P7.36 | The cost of the tag rule and warning W1: a per-instant pass over the uncertain inputs, on the worst cases with delays on and off, against the timings before it (§6) | todo | | Measured on a release build, interleaved pairs (CLAUDE.md, profiling); a static fallback only with a spec change first |
| P7.37 | Warning W2 in the builder: a gate's required input with no wire, once per build, optional inputs silent (§2.3) | todo | | Shown to fail: a mutant that warns for an optional input; the warning sorted with the others |
| P7.38 | Lazy internal elements: whether an IC instance builds them only when an exporter asks, between the switch and plan 8's landing (§2.15, §6) | todo | | The user's "evaluate: yes" of 2026-12-21. Measured with plan 1's memory probe (P1.51) at the switch, then the user's to decide; plan 8 deletes the path either way |
| P7.39 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |
| P7.40 | The user's Restart kept as a power-on of the core (P7.D12, §2.13's table of `master`'s behaviours): time 0, every slot at its power-on value, every kernel afresh, the user's inputs kept, no document change or undo step; the toolbar's, the menu's and MCP's `restart` its only callers, the structural edits and the IC registry rebuilding instead | todo | | Found by the stack's validation, 2026-12-21: the plan named it an open decision with no row. Ruled by the user on 2026-12-21 ("go with your rec"): kept. Slice 6. Shown to fail: a runner test clocks a D flip-flop to 1 from a switch at 1, restarts, and reads the flip-flop Unknown, the switch still 1, the undo stack unchanged and the document unmodified; it fails with Restart wired to a rebuild (the flip-flop keeps 1) and with the switch reset; plan 6's K12 case (a D flip-flop with data 1 after a locked clock went low reads Q 0) runs on the core's restart |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: P7.30's bound decided by the user ("go ahead"): one deadline for both modes, P7.D11; the row keeps the
  timing of the worst single instants.
- 2026-11-03: Plan 7 amended for the single algebra: the open-input flag is dropped from the netlist and kernels (P7.35); the stamp of a user change (P7.33) and the Error tag's encoding (P7.34) are open rows. Plan 7 difference table gains the flag's row. Documentation only.
- 2026-11-03: Plan 7 amended for the rulings: the builder warns W2 (P7.37); the core computes the tag rule and raises W1 once per node per build (§2.5), its cost measured (P7.36). Documentation only.
- 2026-12-21: the stack split by concern, at the user's approval: this plan, plan 6 before, becomes plan 7, from
  `06-semantics`, with plan 8 (exports) directly after it, so no plan lands between the switch and the exporters' move
  (P7.32); the builder compiles plan 5's decoded definitions; the IC's serialization and registry move are plan 5's
  (§2.15, P7.D9); P7.38 added (lazy internal elements, for the user). Every ID in this file renumbered by the rules'
  §5. Documentation only.
- 2026-12-21: P7.39 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. P7.40 added: the user's Restart, an open decision the plan named with no row.
  The plan's step table takes P7.35, P7.37 and P7.39. Documentation only.
- 2026-12-21: P7.40 ruled by the user ("go with your rec"): Restart stays as a power-on of the core, P7.D12 in the
  plan's decisions, §2.13's table and slice 6; its open question leaves §6. Documentation only.
