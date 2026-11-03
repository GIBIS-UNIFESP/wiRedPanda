# Ledger: plan 5, simulation semantics and its oracles

Tracks the items of `.claude/PLAN_05_semantics.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P5.6a`, `P5.6b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes) or `dropped` (why, with the user's decision). The Commits column lists
every commit of the item. Every status change gets a dated line in the log.

**Branch:** `05-semantics`, from `04-ics-and-format` at `36433e9da`, created 2026-11-03 at the user's word to start before the prerequisite rows closed (see the log).

**Open decisions:** none (P5.25 decided on 2026-10-21: the spec takes the covering rule, P5.D21).

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P5.1 | The trace walks in the test library behind an engine; plan 1's goldens unchanged (§4.1) | done | `a0e88719a` | Shown to fail: an engine that drops a step's input change fails plan 1's goldens |
| P5.2 | The spec, a section of the developer guide, written before the reference (§4.2) | done | `b11a50884` | Each rule re-examined as the oracles land; a change goes into the spec first, then the oracles and the reference. The section says the reference does not exist yet and the application's engine does not follow it |
| P5.3 | The random circuits and their walks (§4.3) | doing | `e1c8ff4d9`, `5683d486b` | Core generated: sources, gates, memory, multiplexers, truth tables, LEDs, open and doubly driven inputs, delays, feedback; shown to fail by a generator that never doubly drives an input. The rest is P5.3a to P5.3e |
| P5.3a | The random circuits: wireless nodes on three labels, Tx and Rx by mode (§4.3) | done | `5683d486b` | Receivers take a wire only 10% of the time; the coverage check counts wired receivers |
| P5.3b | The random circuits: the eight building-block ICs, one a nested counter, one with an internal wireless channel (§4.3) | done | `5683d486b` | Written as .panda files by `buildingBlockFiles()`; each loads with inputs and outputs (`testBuildingBlocksLoad`) |
| P5.3c | The random circuits: a memory clock is its own output 15% of the time and an input 40% (§4.3) | done | `5683d486b` | The rest come from a clock. Shown to fail: no memory clock from its own output fails the coverage check |
| P5.3d | The random circuits: about 2% carry a ripple chain of budget + 1 to budget + 4 toggle flip-flops (§4.3) | done | `5683d486b` | The budget is the generator's constant of 1,000 (§2.9). Shown to fail: no ripple chain fails the coverage check |
| P5.3e | The walks: temporal windows, the 25 µs grid, settles with budgets 0 to 7, mode switches and edits, a failure report of the last ten operations (§4.3) | todo | | The walk here steps input changes only; the rest needs the reference (P5.4) and the mode switch |
| P5.4 | The reference: reading the circuit, flattening, aliases, wireless, two drivers, IC boundaries, kernels (§4.4) | doing | `ce943a36b` | The wiring is read (junctions, transmitters, receivers, defaults, nets with two drivers, alias loops), checked by `TestReferenceNetlist` (10 passed; a receiver that reads its own input fails three). Flattening ICs is P5.4a; kernels are P5.5 |
| P5.4a | The reference: flattening ICs from their definitions, pins in the order `PinOrder` gives, wireless per scope inside each IC (§4.4) | done | `40823c8ed` | Each IC instance is flattened into its own scope: the definition is loaded again from the instance's file, so no instance's internals are read. Its outputs read the inside driver of the output boundary; a wire into an inside input boundary reads the instance's pin outside. Wireless labels are per scope. Checked by `TestReferenceNetlist` (13 passed; the IC output route and per-scope transmitters each fail when broken). Gaps: the pins come from the loader's boundary (`internalInputs`/`internalOutputs`), not mapped by the reference itself as §4.4 asks; an embedded IC with no file reads its own internals; a file-backed IC is also loaded by the app's `IC::loadFile`, so the loader is shared on that path too. A shared-code oracle cannot catch a loader bug; both gaps stay open until the reference maps pins from the file's `inputOrder`/`outputOrder` metadata with its own reader |
| P5.5 | The kernels checked three ways: against `master` on levels, against the rule on non-levels, the flat-order sweep (§4.5) | todo | | Shown to fail: a gate ranking Error over Unknown, a kernel reading a non-level one way, the old combiner on stored state (as on the branch) |
| P5.6 | The reference: rounds by cause, memory over every order, loops, pulses and divergent Unknowns, trips, the budget (§4.4) | todo | | The hand-written cases, each shown to fail with its rule undone; the repeated state without its pulses runs a latch passing its own pulse to the budget (as on the branch) |
| P5.7 | The reference: clocks, ticks, delays and ties, settles, copies (§4.4) | todo | | Shown to fail: an edge at exactly a half period; a tie merge that wakes readers without undoing the pass (as on the branch); a settle that seeds a clock |
| P5.8 | The reference: rebuilds, an IC's state, the mode switch (§4.4) | todo | | Shown to fail: the shrunk gate's edge in temporal mode and an IC reload that powers its internals on (both as on the branch); a mode switch that seeds |
| P5.9 | The exact rounds, on 1,500 random feedback circuits with ICs, on every run (§4.6) | todo | | Shown to fail: the pulse model's correction undone (94 unsound outputs in 1,500 circuits, as on the branch); its skips counted |
| P5.10 | The every-order oracles, four draws, and the detector (§4.7) | todo | | Shown to fail: the correction undone, on the merged acyclic draw (the branch's 158 and 200 unsound outputs on its two acyclic draws are background only); the delayed draw's pass criterion is P5.10a |
| P5.10a | The delayed every-order draw's pass criterion: its 9 unsound outputs in three circuits (#1242, the barrier at a delayed node's pending publication) are excused, the detector extended to pending publications, or the draw dropped for P5.13's exact oracle (§4.7) | todo | | A decision for the user before P5.10 lands; P5.10's failure is then shown against the criterion chosen |
| P5.11 | Memory over every order: the six kinds, every pattern of inputs to every other in one instant (§4.8) | todo | | Shown to fail: a kind that stores one order's result |
| P5.12 | The levels an Unknown stands for, at the loop settles that start from or read one (§4.9) | todo | | New. Shown to fail: a settle that keeps a level where an assignment of the Unknowns gives the other |
| P5.13 | The exact oracle with delays, on the temporal and delayed draws (§4.10) | todo | | New. Shown to fail: the tie merge removed; the covering rule removed (7 unsound outputs in two circuits of the delayed draw, as on the branch's probe, `b28bb61ad`); agrees with the reference before plan 7 offers temporal mode; reports the outputs read Unknown where one level is certain (180 and 284 on the branch) |
| P5.14 | The spec's traces, pinned; the causes file and its two rules; the examples walked for trips and the budget (§4.11) | todo | | Shown to fail: a cause dropped, a unit removed, a malformed line, a unit named twice (each as on the branch); a display traced through its own copies of its inputs (as on the branch) |
| P5.15 | The list of differences from `master`'s engine, each with its cause (§4.15) | todo | | Each entry backed by the causes file, a scene golden or a test; plan 2's fixes, on the branch this plan starts from, are not in it; shown to fail: a causes entry removed fails the causes check |
| P5.16 | Every step of every shipped walk against every order, past seven changed inputs by a search over subsets; each loop settle against the exhaustive search; in CI (§4.12) | todo | | Shown to fail: the correction undone (6,522 contradicted values in 18 walks, as on the branch); the subset search checked against the enumeration up to seven |
| P5.17 | The five values at step 87 of the 8-bit stack pointer's walk, decoded (§4.13) | todo | | New. Shown to fail: a decoded cause flipped, which the test pins |
| P5.18 | Larger and more numerous loops at the work limit: which tier answers (§4.14) | todo | | New. Checked by the exact search where it runs; shown to fail: a case moved to the wrong tier fails the search; plan 6 times them (P5.24) |
| P5.19 | The developer guide's section on the oracles and how to run them; the tests' README | todo | | A document row: no executable check; each command it gives is run once, and a command that fails is the break |
| P5.20 | Algorithm B's termination with Error values: proven in the spec, asserted in the reference (§7) | todo | | Shown to fail: a non-monotone kernel put in trips the assertion |
| P5.21 | No subset mask wider than its type: a settle the work limit could never cover takes the next tier first (§7) | todo | | Asserted; shown to fail: the next-tier guard removed fails the assertion, on a test with more events than the limit |
| P5.22 | Each cap at its exact value: the budget, the work limit and its tier's, the inputs that move at will, the exact oracle's caps (§7) | todo | | One below, at and one above each; shown to fail: a cap moved by one fails its test |
| P5.23 | The search over subsets against every order past seven events (§7) | todo | | Checked at six and seven only on the branch; sampled orders past seven. The check: the subset search against all 8! orders on random loops of eight events; shown to fail with one subset dropped from the search |
| P5.24 | The work limit's value, 2^18 member evaluations, provisional (§7) | carried (to P6.14) | | Set by plan 6's timing of P5.18's loops; if it moves, the spec first |
| P5.25 | Whether the spec needs a covering rule for a delayed node's pending level under a divergent change (§7) | done | `b28bb61ad` | Decided on 2026-10-21 by the exact oracle with delays, run as a probe on `gpu-canvas`: needed; the user's "yes" (P5.D21, §2.10) |
| P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
| P5.26 | The every-order walks' run time on the reference, on a release build: on every push or in a workflow started by hand (§7) | todo | | Measured on CI's release build (the user, 2026-10-21); a faster reference only once it equals the current one slot by slot |
| P5.27 | The reset source in the reference, its draws and its tests, with plan 6's element type (§7) | carried (to P6.15) | | Closed by plan 6's P6.15 when that step lands |

## Log

- 2026-11-03: plan 5 started on `05-semantics` from `04-ics-and-format` (`36433e9da`) at the user's word ("start now"), before
  the rules' gate closed: P4.11 and P3.26 are todo, carried by plan 8's P8.15, and QC.2b (the Qt ceiling) is blocked on a
  branch-protection setting. Those rows stay as they are; plan 5 builds on the branches as they stand. P5.1 doing.
- 2026-11-03: P5.1 done (`a0e88719a`): the walks step a `TraceEngine`, master's tick engine its first implementation; plan 1's
  86 trace checks pass with the goldens unchanged, and a step that drops the update fails 83 of them.
- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: P5.25 done: the exact oracle with delays, run as a probe on `gpu-canvas` (`b28bb61ad`), found 7 unsound
  outputs in two circuits of the delayed draw; the spec takes the covering rule (P5.D21, the user's "yes"), built as
  the new row P5.25a. The every-order walks run in CI on a release build (P5.D20, P5.26; the user's word).
- 2026-11-03: P5.2 done (`b11a50884`): the spec is a section of the developer guide, its rules of §2 stated in both modes. Slice 1 (P5.1, P5.2) complete; checked by the build and `TestSimulationTraceSnapshot` (86 passed).
- 2026-11-03: P5.3 doing (`e1c8ff4d9`): the random circuit generator's core and its walks, checked by `TestRandomCircuit` (5 passed; the double-driver mutation fails the feature check). Its remaining parts are the rows P5.3a to P5.3e.
- 2026-11-03: P5.3a to P5.3d done (`5683d486b`): wireless nodes, the eight building-block ICs, the memory clocks' shares and the ripple chain. `TestRandomCircuit` passes 6/6. P5.3e (the temporal and edit walks, the failure report) is left, with the reference.
- 2026-11-03: P5.3e left open with the reference. P5.4 doing (`ce943a36b`): the wiring of the top-level scope is read by `ReferenceNetlist`, checked by `TestReferenceNetlist` (10 passed). P5.4a (ICs) is the next part of P5.4.
- 2026-11-03: P5.4a done (`40823c8ed`). Two gaps open against §4.4: the pin order comes from plan 4's loader, not the reference's own mapping; an embedded IC (no file) is read through its own internals. Both need a row before P5.4 can be done. Peer review of slice 1 (`4bd5ca7a1`): two low notes accepted (a lifetime comment on `makeMasterTraceEngine`; the one-byte wording in DEVELOPER_GUIDE 'Values and Time'), to fold into `a0e88719a` and `b11a50884` before the slice-2 push.
- 2026-11-03: Reviewer (wiredpanda-3d) on 4bd5ca7a1..2f9f60cff: both gaps real, no blocking issue in ReferenceNetlist.cpp. Gaps (a) pin order and (b) embedded IC stay open; file-backed loads also share the loader. Reviewer did not build or run.
- 2026-11-03: User chose a second .panda reader (Recommended) for the reference's IC pin mapping: it shares no code with Serialization or ICLoader. Scope: the current writer's format only (fixtures the tests write); the reader must parse each element record in full, since a pin's serial id is known only after the elements before it. Not started; the P5.4 gap stays open until it lands.
