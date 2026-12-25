# Ledger: plan 9, temporal mode in the application

Tracks the items of `.claude/PLAN_09_temporal_mode.md`. The plan says what and why; this file says where each item
stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P9.5a`, `P9.5b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `09-temporal-mode`, from `08-export` once plan 8 has landed; not created yet.

**Open decisions:** none yet; P9.15 needs the user once the selectors and BeWavedDolphin's controls are drawn.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break an earlier branch ran and saw
fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P9.1 | The delay parameter: schema, file key, snapshots, morphs, one setter; the netlist reads it (§2.2) | todo | | Shown to fail: a delay-free type that keeps a delay through save and load (as on the branch); a snapshot restored from before the first edit that keeps the edit (as on the branch); a file at the default that gains the key; a morph's undo that loses it |
| P9.2 | The delay in the property editor (§2.3) | todo | | Shown to fail: the field missing on a gate (as on the branch); an edited delay that never reaches the core (as on the branch); one undo entry per keystroke |
| P9.3 | MCP's delay property and the Python client's models (§2.6) | todo | | Shown to fail: a delay accepted on a delay-free type; a write applied before another value fails validation |
| P9.4 | The gate: plan 6's exact oracle with delays agrees (P6.13), its covering rule is in the spec and the reference (P6.25a), and P9.17 has closed (§2.1) | todo | | Closes when plan 6's P6.13 and P6.25a have, and P9.17; the selectors wait on it |
| P9.17 | The corner-case review of the temporal rules (plan 6's §2.10 to §2.12, their temporal parts), as plan 6's §3.5 did the functional ones (§2.1, §6) | todo | | Each case a test or a spec amendment; the review's list in the log |
| P9.18 | SystemVerilog in temporal mode (§2.10) | todo | | Functional goldens byte for byte; shown to fail: `<= #d` on a memory node glitches for 4 units under a double sample; a temporal reset source of non-default width released at 1 ns, against the core's width |
| P9.19 | The Arduino export's note on dropped delays, among plan 8's exporter notes (§2.11) | todo | | Was part of plan 8's P8.7. Shown to fail: a delay note in functional mode; a delay note naming an element at its type's default |
| P9.5 | The mode and speed selectors and the readout (§2.4) | todo | | Shown to fail: a mode switch that seeds or resets (as on the branch); a tab switch that keeps the other tab's mode; the readout's timer running in functional mode (as on the branch); a speed that changes what a circuit does |
| P9.6 | MCP's mode, speed and simulated time (§2.6) | todo | | Declared in the schema and the client; shown to fail by a mode set on another tab than the current one |
| P9.7 | `set_input_value` through the settle, its response declared (§2.6) | todo | | Shown to fail: a ring oscillator in temporal mode reaching the instant budget, answered as not settled; one tick in temporal mode reads the value before it settles (as on the branch); a running clock answers instead of looping |
| P9.8 | BeWavedDolphin's temporal sweeps through the runner's sweep (§2.5) | todo | | Shown to fail: a sweep during a live temporal run that drops a capture in flight or rewinds time (both as on the branch); a value off the presets shown as a preset (as on the branch) |
| P9.9 | MCP's waveform commands: `temporal` and `ns_per_column` (§2.6) | todo | | Shown to fail: `ns_per_column` without `temporal` accepted and ignored (as on the branch) |
| P9.10 | The three temporal examples, their generators and the script that runs them (§2.7) | todo | | Each generator run; each example's description checked against what it shows in both modes |
| P9.11 | Every example run in temporal mode, nothing tripping or oscillating unless meant to (§2.7) | todo | | Shown to fail: the ring with no enable stays Unknown; a ring meant to oscillate is named in the test |
| P9.12 | The developer guide, `CLAUDE.md` (the sentence P7.27 leaves, and the zero-delay statements of §2.8), the READMEs and the MCP text (§2.6, §2.8) | todo | | |
| P9.13 | The manual pass (§2.9) | todo | | Its findings in the log |
| P9.14 | The Python client reads the bounds from the schema file (§6) | todo | | Or keeps a copy that a test compares with the schema |
| P9.15 | What the user sees new: the selectors, the readout, BeWavedDolphin's controls and its sweep mode (§6) | todo | | Shown to the user before their slices are finished |
| P9.16 | The slowest speeds show a delay on the canvas at the display rate: two presets slower than `temporal-engine`'s (P9.D5, §6) | todo | | Decided 2026-10-21 by arithmetic (P9.D5); watched by hand on the gate delay chain and the ring at each preset: the slower two step visibly; a test reads the presets, the slowest 1 ns per 100 ms |
| P9.20 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: P9.16's question decided by the user ("go ahead"): two speed presets slower than `temporal-engine`'s,
  1 ns per 10 ms and per 100 ms (P9.D5); the row keeps the watch by hand.
- 2026-12-21: the stack split by concern, at the user's approval: this plan, plan 7 before, becomes plan 9, from
  `08-export`, after the exports. It takes the temporal SystemVerilog export (P9.18, plan 8's P8.12) and the Arduino
  export's note on dropped delays (P9.19, from plan 8's P8.7), with their decisions (P9.D6, P9.D7), as §2.10 and
  §2.11; plan 5's decoded definition reads the delay key. Every ID in this file renumbered by the rules' §5.
  Documentation only.
- 2026-12-21: P9.20 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. §2.6 states the settle's rule once: an oscillating loop never settles, a running
  clock does (the plan had kept the withdrawn rule beside its correction). Documentation only.
