# Ledger: plan 5, simulation semantics and its oracles

Tracks the items of `.claude/PLAN_05_semantics.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P5.6a`, `P5.6b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes) or `dropped` (why, with the user's decision). The Commits column lists
every commit of the item. Every status change gets a dated line in the log. Long findings live in the plan (§3.2 to
§3.4); a row's notes point there.

**Branch:** `05-semantics`, from `04-ics-and-format` at `36433e9da` (plan 4's final record), 74 commits above it. The
earlier base `85c69ada8` is no longer an ancestor after plan 4's rewrite; the log records the switch by subject.

**Open decisions (for the user):**

1. P5.6b: a zero-delay loop's event (plan §3.8, K25). §2.7 as written reads the event's inputs Unknown in algorithm A,
   so the level-1 JK component and a gate-built counter read Unknown at their edges, against §4.4, and a switch and its
   Not into a loop pulse where §2.15 says they do not outside one. The other reading takes one cause's changes together
   and lets A raise each member to the merge of its value and its excitation: the probe gives both components their
   textbook values and keeps every race between members. Recommended: the second.

**Ruled 2026-11-11.** The two open decisions of the corner-case review's second pass (plan §3.5, K18 and K19), each the
most proper option, validated (plan §3.7, R8 and R9; §6, P5.D36 and P5.D37):

1. P5.7a: a clock's delay is a phase, reduced modulo the period, the clock powering on at the level its shifted
   waveform has at time 0; the stored value is kept and the editor shows its reduction (R8, P5.D36). The narrowed range
   was rejected: HEAD is wrong inside the editor's range too.
2. P5.43a: an output shows Unknown and Error apart from 0 and 1, by a mark over its picture, not a hue (R9, P5.D37).

**Ruled 2026-11-09.** The seven open decisions of 2026-11-04 to 2026-11-09, each the most proper option, validated (plan
§3.6, R1 to R7; §6, P5.D30 to P5.D35):

1. `9f168bd01` (the latch close) is kept (R1).
2. `1a3abfe97` is folded with the later docs commits into one (R2).
3. P5.30b: the reference's rounds and loops first, then the engine fix that matches them; the narrow fix is not built as
   designed (R3, P5.D30).
4. A clock that goes Unknown then Active may rise (R4, P5.D31).
5. P5.36a: the tag is decided by the inputs only, so an out-of-domain reading tags nothing of its own (R5, P5.D32).
6. P5.28a: a tag change is no event; its readers recompute their tags (R6, P5.D33).
7. P5.4b: an empty label is no channel, and a receiver with no transmitter warns, as W3 (R7, refined: W2 does not cover
   an optional input; P5.D34).

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P5.1 | The trace walks in the test library behind an engine; plan 1's goldens unchanged (§4.1) | done | `a0e88719a` | Shown to fail: an engine that drops a step's input change fails plan 1's goldens (83 of 86 checks, 2026-11-03) |
| P5.2 | The spec, a section of the developer guide, written before the reference (§4.2) | done | `b11a50884` | Each rule re-examined as the oracles land; a change goes into the spec first, then the oracles and the reference. The section says the reference does not exist yet and the application's engine does not follow it |
| P5.3 | The random circuits and their walks (§4.3) | doing | `e1c8ff4d9`, `5683d486b` | Core generated: sources, gates, memory, multiplexers, truth tables, LEDs, open and doubly driven inputs, delays, feedback; shown to fail by a generator that never doubly drives an input. The temporal and edit walks are P5.3e |
| P5.3a | The random circuits: wireless nodes on three labels, Tx and Rx by mode (§4.3) | done | `5683d486b` | Receivers take a wire only 10% of the time; the coverage check counts wired receivers |
| P5.3b | The random circuits: the eight building-block ICs, one a nested counter, one with an internal wireless channel (§4.3) | done | `5683d486b` | Written as .panda files by `buildingBlockFiles()`; each loads with inputs and outputs (`testBuildingBlocksLoad`) |
| P5.3c | The random circuits: a memory clock is its own output 15% of the time and an input 40% (§4.3) | done | `5683d486b` | The rest come from a clock. Shown to fail: no memory clock from its own output fails the coverage check |
| P5.3d | The random circuits: about 2% carry a ripple chain of budget + 1 to budget + 4 toggle flip-flops (§4.3) | done | `5683d486b` | The budget is the generator's constant of 1,000 (§2.9). Shown to fail: no ripple chain fails the coverage check |
| P5.3e | The walks: temporal windows, the 25 µs grid, settles with budgets 0 to 7, mode switches and edits, a failure report of the last ten operations (§4.3) | todo | | The walk here steps input changes only; the rest needs the reference (P5.4 to P5.8) and the mode switch. The 25 µs grid was added after a strict-clock mutant survived the walks |
| P5.4 | The reference: reading the circuit, flattening, aliases, wireless, two drivers, IC boundaries (§4.4) | done | `ce943a36b`, `40823c8ed`, `c8aafbd96` | The wiring is read; each IC definition is read by `PandaFile` (a second reader, no loader code) and built into its own scene; pins come from the reader's own order. Limits: an embedded IC is not flattened (reads Unknown, counted as an error); the reader covers the current format only. Kernels are P5.5 |
| P5.4a | The reference: flattening ICs from their definitions, pins in the order `PinOrder` gives, wireless per scope inside each IC (§4.4) | done | `40823c8ed`, `c8aafbd96` | Each IC instance is flattened into its own scope. Its definition is read from its file by `PandaFile` and built into a scene of its own; its pins come from the reader's own pin order (saved order, then position). Checked by `TestReferenceNetlist` (15 passed; breaking the IC output route, per-scope transmitters, or the positional comparator each fails a test). Limits: an embedded IC is not flattened; the reader covers the current format only; the saved order's path is exercised only by the writer's own files |
| P5.4b | The reference pairs a Tx and an Rx with an empty label; the app treats an empty label as no channel (`Simulation::buildTxMap`, `Scene.cpp:475`). The spec does not say (plan §3.5, K15) | done | `07531d3f1` | Found in the corner-case review (2026-11-09). Ruled 2026-11-09 (P5.D34): no channel, and a receiver with no transmitter in its scope warns (W3, in P5.37). `testEmptyLabelIsNoChannel`, one and two empty-label transmitters; shown to fail with the old pairing through `transmitters[""]` put back. The W3 warning is P5.37's |
| P5.4c | The reference reads an unconnected IC input as the instance port's default, which `ICLoader.cpp:677` copies at load, so it takes the loader's answer for §2.13 instead of reading the inner input element's level itself (plan §3.5, K16) | done | `c2dbcb08a` | Found in the corner-case review. The pin now reads the input element it stands for from the definition's own `PandaFile` record: a switch's `isOn`, a released button, a rotary's `currentPort` (out of range selecting its first output), Unknown for a clock. `testUnconnectedIcInputReadsItsInnerLevel` sets every instance port's default to differ from its pin's level; shown to fail with the old reading (pin 0 reads Inactive for the switch that is on) |
| P5.4d | The reference netlist builds a nested IC's elements with no ports, so a wired nested IC stops with qFatal "IC has no output port 0" | todo | | Found in P5.6 (2026-11-11) by the subagent; the gate-built counter is built at the top level to avoid it. Not re-run here. Shown to fail: a component that embeds a level-1 flip-flop component, wired, in `TestReferenceSimulator` |
| P5.5 | The kernels checked three ways: against `master` on levels, against the rule on non-levels, the flat-order sweep (§4.5) | doing | `0748aa513`, `ea5562972`, `5373b7286`, `2ef01bb17` | Done: the seven gates equal `master` on every level vector, with switches and with open inputs whose defaults are levels (`TestReferenceKernels`, 7 passed; a mutated XNOR fails it); the rule's disagreement reads Unknown only where an Unknown input decides it; the gates are monotone over every four-value vector; the D flip-flop (kept clock has no edge) and D latch are read by the rule and are monotone off the kept clock. Open: the T, JK and SR flip-flops and the SR latch in the reference and the sweep; `master` on memory kernels; the Mux, Demux and truth tables. The audit's sweeps (§3.4) are probes, not in the tree |
| P5.5a | The tag rule in the kernel checks: each kernel's tag against the rule written out (Error only where every deciding input carries it), computed apart from `readBothWays` (§4.5; plan §3.5, K20) | todo | | Found in the corner-case review's second pass (2026-11-09). §4.5's checks compare values only. Shown to fail: a kernel that keeps the tag where a plain Unknown also decides |
| P5.6 | The reference: rounds by cause, memory over every order, loops, pulses and divergent Unknowns, trips, the budget (§4.4) | done | `b6ccdde61`, `b88ac7259`, `b4f68fe88`, `ec8d9dda6` | `ReferenceSimulator` (functional mode) and `TestReferenceSimulator`, 43 cases; memory kernels for all six kinds in `ReferenceKernels`. Read as §2.5 to §2.9 are written; its questions for the plan are in plan §3.8. The subagent broke each rule once (M1 to M17, L1 to L10, P1 to P9, T1 to T7, R; P5 and T8 survive, see P5.6c). Re-run here: every node its own cause (2 cases fail), divergent marks kept past the instant (1 fails). The budget at 999 survived, since the cases read the constant, so the budget, the ordered-event count, the moving-input cap and the work limit are pinned to the spec's numbers, each shown to fail. The JK component and the gate-built counter read Unknown where §4.4 expects their textbooks: P5.6b. Suite 243 of 243 on the subagent's tree (debug); 43 of 43 here after the pins |
| P5.6a | Hand-written tests §4.4 lacks for §2's rules: a clock that goes Unknown then Active may rise (P5.D31); a tag change is no event (P5.D33); a trip never makes memory sample a cone that has not settled (§2.9); an unconnected IC input reads its inner element's level, a clock pin Unknown (§2.13, with P5.4c) (plan §3.5, K22) | doing | `b6ccdde61`, `ec8d9dda6`, `c2dbcb08a` | Found in the corner-case review's second pass. The four tests are in (`testClockUnknownThenActiveMayRise`, `testTagChangeIsNoEvent`, `testTripLetsTheLogicSettleBeforeMemorySamplesIt`, `testUnconnectedIcInputReadsItsInnerLevel`), each broken once by the subagent (M5, M6, T6, P5.4c's). Left: §4.4's list, amended with P5.6b's ruling |
| P5.6b | A zero-delay loop's event: its inputs read Unknown in A (§2.7 as written), or take their new values together, A raising each member to the merge of its value and its excitation (plan §3.8, K25) | todo | | Open decision 1. Probe at `4b884bf0e`, reverted: with the inputs together, the JK component sets (Q 1), the counter counts (01), and the Or of a switch and its Not in a loop no longer pulses; the two races between members still read Unknown; the other 38 cases pass. Then: §2.7, §2.15 and §4.4 amended, the reference changed, its JK, counter and loop-transient cases rewritten, and the L mutants rerun |
| P5.6c | What P5.6 left untested: pulses due at a trip dropped (T8; only a loop's pulse survives a trip, and its readers saw it in the cycle), the state including the pulses, the marks of what is due at a trip, P5.20's "no loop member moves twice" assertion (only the `unconvergedPasses` counter exists), and a loop branching on a divergent input. P5's rule (a pulse where a mark turns) survives, since readers already branch on divergent inputs | todo | | Found in P5.6 (2026-11-11). Each needs a case that tells the rule apart, or a reason none can, stated in the plan |
| P5.7 | The reference: clocks, ticks, delays and ties, settles, copies (§4.4) | todo | | Shown to fail: an edge at exactly a half period; a tie merge that wakes readers without undoing the pass (as on the branch); a settle that seeds a clock |
| P5.7a | A clock's delay as a phase: a file or the MCP may set it up to ±1 (the editor ±0.5); HEAD starts HIGH and shifts the reference unreduced, so only -0.5 < d ≤ 0 gives the shifted waveform: an advance of a half period or more falls at the first tick (-1, the same waveform as 0, rises again at the next), a delay d > 0 holds the start HIGH for (1 + 2d) half periods, and §2.11 puts the first edge of a large advance before time 0 (plan §3.5, K18) | todo | | Found in the corner-case review's second pass, by reading `ClockTiming::reset()`. Ruled 2026-11-11 (P5.D36): the delay is a phase, HIGH at t when `(t - d · P) mod P < P / 2`, powering on at that level, its edges the changes after time 0; the stored value kept, the editor showing its reduction. Probe H5 measured HEAD a phase shift only for -0.5 < d ≤ 0 (plan §3.7, R8). Left: the spec (P5.31a) and the reference's clock (P5.7), shown to fail with the phase unreduced (-1 falls at the first tick) and with the start held HIGH (0.5 in step for a half period). The engine's clock is plan 6's (§9), with `TestClock::testResetClock` (HIGH at 0.5) and the editor's display (`ElementEditor.cpp:401`) |
| P5.7b | Hand-written tests §4.4 lacks for §2.12: a source seeded back to its published level drops the publication it had pending (plan §3.5, K22) | todo | | Found in the second pass. Broken once |
| P5.8 | The reference: rebuilds, an IC's state, the mode switch (§4.4) | todo | | Shown to fail: the shrunk gate's edge in temporal mode and an IC reload that powers its internals on (both as on the branch); a mode switch that seeds |
| P5.8a | Hand-written tests §4.4 lacks for §2.14: a new combinational node at a rebuild starts at its result against the published values, not Unknown; a morphed node starts fresh (plan §3.5, K22) | todo | | Found in the second pass. Each broken once |
| P5.9 | The exact rounds, on 1,500 random feedback circuits with ICs, on every run (§4.6) | todo | | Shown to fail: the pulse model's correction undone (94 unsound outputs in 1,500 circuits, as on the branch); its skips counted |
| P5.10 | The every-order oracles, four draws, and the detector (§4.7) | todo | | Shown to fail: the correction undone, on the merged acyclic draw (the branch's 158 and 200 unsound outputs on its two acyclic draws are background only); the delayed draw's pass criterion is P5.10a |
| P5.10a | The delayed every-order draw's pass criterion: its 9 unsound outputs in three circuits (#1242, the barrier at a delayed node's pending publication) are excused, the detector extended to pending publications, or the draw dropped for P5.13's exact oracle (§4.7) | todo | | A decision for the user before P5.10 lands; P5.10's failure is then shown against the criterion chosen |
| P5.11 | Memory over every order: the six kinds, every pattern of inputs to every other in one instant (§4.8) | todo | | Shown to fail: a kind that stores one order's result |
| P5.11a | Memory over every order with non-levels among the patterns: a driven Unknown and an Error on each input, so the possible edge and the data going to Unknown (P5.30e, P5.30f) are checked too (§4.8; plan §3.5, K21) | todo | | Found in the second pass. §4.8 as written drives levels only. Shown to fail: P5.30e's or P5.30f's rule undone |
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
| P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Spec stated (§2.10). Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
| P5.26 | The every-order walks' run time on the reference, on a release build: on every push or in a workflow started by hand (§7) | todo | | Measured on CI's release build (the user, 2026-10-21); a faster reference only once it equals the current one slot by slot |
| P5.27 | The reset source in the reference, its draws and its tests, with plan 6's element type (§7) | carried (to P6.15) | | Closed by plan 6's P6.15 when that step lands |
| P5.28 | Ruling 1, decided: Error is a tag on Unknown (§2.0, §7) | done | | Decided 2026-11-03 (the user's choice B). Its two-cause rule is P5.36; its code is P5.32 (done) |
| P5.28a | Whether a change between Unknown and Error (a tag change) is an event: §2.8 calls an event a change of the four-state value, written before the tag ruling; `runMemory` reads both as a kept Unknown (no edge), while the change flag fires (plan §3.5, K11) | todo | | Found in the corner-case review. Ruled 2026-11-09 (P5.D33): no event; its readers recompute their tags. HEAD agrees (probe H4, plan §3.6 R6). Left: the spec's §2.0 and §2.8 (P5.31a) and the reference |
| P5.29 | Ruling 2, decided: a primitive's table declares its forbidden rows (Unknown); each primitive is checked against a gate construction on every valid row, one input changing at a time (§2.0, §7) | todo | | Decided 2026-11-03 (the user's "yes"). The construction check needs the valid-row builds, which are not written yet; it does not wait on P5.10 |
| P5.29a | A T flip-flop toggled from Q = ~Q = 1 gives `00`, then `11`, where a JK gives Unknown (§2.0 lists the JK only); probed at HEAD (plan §3.5, K8) | todo | | Found in the corner-case review. Proposed: `tFlipFlop` toggles from `11` to Unknown and §2.0 names the T case. Reachable from the editor only through K7 (P5.30d); after P5.30d lands, only a snapshot reaches it |
| P5.30 | Ruling 3, decided: Unknown where old and new data differ in an edge's round (§2.0, §2.6, §7) | doing | `f2cee1f5b`, `819c68eb1` | Decided 2026-11-03 (the user's choice A). Done for the flip-flops (D, T, JK, SR): `runMemory` makes the sampled history Unknown where the clock rises and the data's old and new levels differ. Unit test `testDataChangeAtEdgeReadsUnknown` (mutant fails it); 17 trace goldens regenerated. CLAUDE.md's setup and hold line changed in `9c335aa42`. The latch is P5.30a; the preset and clear is P5.30d |
| P5.30a | Ruling 3, the latch case: a latch closing as its data changes reads Unknown where old and new data differ (§2.6) | done | `9f168bd01` | Validated 2026-11-04 (plan §3.4, L1 to L6): a DLatch keeps {last enable, last data}; `runMemory` takes `Sampling::Close`. Exactly four of 32 rows change; the suite passes 242 of 242; `elements.txt` has 49 entries, all level to Unknown; two tests that pinned the old rule were updated. Committed without a ruling (open decision 1). Kept by the ruling of 2026-11-09 (P5.D35, plan §3.6 R1). Not established: L5's stimulus-level check, L7 (P5.30d), L8 (an Unknown enable). L8 in part (corner-case review, plan §3.5): an Unknown enable with unchanged data holds the level (probed); with changed data it is P5.30e |
| P5.30b | The stack memory's generate-mode failure: `level6_stack_memory_interface` fails in `testSystemVerilogExportStackMemoryInterface` (generate mode only, 226 "not a level") | todo | | Cause and probes: plan §3.3. Split into P5.30b1 (the fix) and P5.30b2 (its check) |
| P5.30b1 | The narrow fix for the stack's loop timing: a round barrier with the §2.7 ternary settle for loops, up to five events, with its known gaps (P5.D29, plan §3.3) | dropped | | Chosen 2026-11-04, not built. Dropped by the user's ruling of 2026-11-09 (P5.D30): N7 refutes the design as probed, and the engine fix is derived from the reference instead (P5.30b6). Until that lands, P5.30b's test fails and is recorded as failing |
| P5.30b2 | Validate the narrow fix against the stack's generate test (N7) | todo | | Probed 2026-11-04 (plan §3.3, N7): the probe does not pass the stack test (1,623 non-levels against 226 at HEAD) and changes 27 trace goldens, simple latches included. The step-9 Unknown of the D flip-flop is the spec's answer (2026-11-09, plan §3.6 R3: Clock rises as both overrides, asserted at step 8, are released together, §2.6). The other 26 goldens are classified against the reference (P5.30b6) |
| P5.30b3 | A zero-delay loop inside an IC that does not converge raises no warning, and the top level is marked at its fixed point, so its sweeps stop; at top level the same loop warns and keeps sweeping (probed, plan §3.5, K13) | todo | | Found in the corner-case review. `ICSimulation::update` drops `iterativeSettle`'s result. Under §2.7 the ring reads Unknown, so the narrow fix (P5.30b1) or plan 6 decides it; until then the engine is inconsistent between the two places |
| P5.30b4 | Memory evaluated in each pass of a feedback settle writes its history each pass, so a transient between passes can clock it; §2.5 samples once per round, after the logic settles (plan §3.5, K14; §3.3, X8) | todo | | Found in the corner-case review, by reading. Not probed |
| P5.30b5 | Memory fed by memory responds a tick late: the post-edge settle runs no memory node, and the fixed-point skip holds the stale value through idle ticks. A transparent D latch fed by a D flip-flop keeps the old value until an unrelated input changes, and closing it then reads Unknown against its stale history, where §2.5 gives the level (probed, plan §3.6 H3) | todo | | Found in the validation of the rulings (2026-11-09). The skip's premise (a converged sweep is a fixed point) fails for a memory node whose inputs changed after it ran; a ripple counter's stages are the same case. The round structure's, so it lands with P5.30b6, checked against the reference |
| P5.30b6 | The engine fix for the stack's loop timing, derived from and checked against the reference's rounds and loops (P5.D30); the 26 goldens N7 moved and P5.30c's six classified against the reference | blocked | | On P5.6 and P5.7. Replaces P5.30b1 (dropped). Takes P5.30b3 to P5.30b5 into account |
| P5.30c | The memory sample refresh: take the settled data at the instant's end as the data history, not the last evaluation's (plan §3.3, §2.5) | todo | | A second defect, not P5.30b's cause (Y4). Validated 2026-11-04 (Y1 to Y5): fixes the mechanism's rows, no other class fails. Not tested: the clock exclusion (Y6) and JK, SR and T (Y7) |
| P5.30d | Ruling 3, the other edge cases of §2.6: a preset or clear released at an edge, and both released together, store Unknown where the orders of the changes differ | todo | | Found in P5.30a's validation (L7): §2.6 names these with the latch case. The flip-flop override reads preset and clear with no change check. Corrected in the corner-case review (plan §3.5, K7): both released together store Unknown at an edge or not (HEAD holds `11` with neither asserted, probed for D and T); a single release at an edge is Unknown where the sampled data differs from the level the override held, not "where the old and new data differ" |
| P5.30e | Ruling 3 at a possible edge: a clock Unknown then Active, or 0 then Unknown, with data that changes in that update, and a latch whose enable may close (Unknown then 0) as its data changes; HEAD holds the level, the spec gives Unknown (probed, plan §3.5, K1 to K3) | todo | | Found in the corner-case review. Proposed: `runMemory`'s edge rule guards on "the clock may rise" and the close rule on "may close"; neither changes a reading where the clock does not rise, since no kernel reads its sampled history there. Tested per kind (D, T, JK, SR, D latch), each broken once |
| P5.30f | Ruling 3 with data that goes from a level to Unknown at an edge or a close: HEAD samples the old level (D `10`, T and latch hold), the spec gives Unknown (probed, plan §3.5, K4 to K6) | todo | | Found in the corner-case review. Proposed: the rule's data test becomes "changed in some completion" (all but the same level both times), in the same change as P5.30e |
| P5.30g | An SR latch with S = R = 1 released together in one update holds `00`, a state its gate network cannot hold with S = R = 0; every order of the release disagrees, so the spec gives Unknown (§2.6; probed, plan §3.5, K9) | todo | | Found in the corner-case review. Proposed: the SR latch keeps its last S and R. `runMemory`'s kept-clock reading (line 196) assumes the history's first entry is the clock or the enable, so it is limited to the kernels that have one |
| P5.30h | Per-kind tests of the edge rule for the T, JK and SR flip-flops: only the D flip-flop is tested (`testDataChangeAtEdgeReadsUnknown`), though the rule is in `runMemory` for every kind (plan §3.5, K17) | todo | | Found in the 2026-11-04 validation of P5.30, recorded as a row in the corner-case review. Each test broken once |
| P5.31 | The spec amended for P5.D22: §2.0 stated as the rules, §2.1 and §2.3 for the tag, §2.2's open-input clause changed (§2.0, §6) | done | `6945d3dcb`, `f753b0194` | Drafted 2026-11-03; P5.36 ruled the same day and §2.0 states it. `6945d3dcb` amended the plan only; the guide's section kept `b11a50884`'s text until `f753b0194` (2026-11-11, with P5.31a) |
| P5.31a | The spec (`DEVELOPER_GUIDE.md`'s section) amended for the rulings of 2026-11-09: the possible rise and data going to Unknown (§2.0, §2.6), the out-of-domain tag, the tag change and §2.8's event, the T toggle from Q = ~Q = 1, the SR latch release, both overrides released at an edge or not, the empty label and W3 (plan §2, §3.6, P5.D30 to P5.D34); and of 2026-11-11: the clock's phase (§2.4, §2.11) and what the outputs show (§2.16) (plan §3.7, P5.D36, P5.D37) | done | `f753b0194` | The guide's section now states plan §2 whole (§2.0 to §2.16, with new subsections One Algebra and What the Outputs Show), and its intro says what the reference has built. Read against §2 subsection by subsection (2026-11-11). Its eight conflicts within the plan were resolved toward the specific statement; three were errors in §2, now corrected there: §2.6's preset and clear release (as §3.5's K7), W1 and W2 missing from §2.0 and §2.2, and §2.16's unconnected required input (it reads its default, §2.2) |
| P5.31b | The guide's "Four-State Logic" section (`DEVELOPER_GUIDE.md`, ~line 793) and `CLAUDE.md`'s code evidence describe a strict and a permissive input path (`simUpdateInputs()` failing sequential elements on Unknown, `simUpdateInputsAllowUnknown()`), which P5.32 removed: every kernel calls `simUpdateInputs()` and no input fails a node | todo | | Found 2026-11-11 while amending the spec (P5.31a). They also speak of four states where §2.0 has three values and a tag |
| P5.32 | The code for P5.D22: the failed-input path of `shouldFail` and the memory freeze go; the kernels, the primitives and the audit's F1 to F10 follow the rulings; the tests that pin the old rules change with them (§4.16) | done | `22b799047` (F1), `506c9cda7` (F2 to F4, F6 to F10), `cf0938d5a` (F5) | The user ruled on 2026-11-03 that these stay on this branch. Full suite 242 of 242 at `bab15ac4c`. The primitives' forbidden rows follow P5.29 (todo). The mutation check of each finding's test is P5.32a |
| P5.32a | Mutation check of each audit finding's test (F1 to F10 of §3.4): broken once, shown to fail before the test is trusted | done | | Run 2026-11-11 in the scratch worktree at `6e4e71c48` (HEAD's code), 17 mutants, each undoing its finding in today's code, reverted; the tree left clean. 15 fail: F1 (the three folds, `TestStatusOps`), F2 (`TestElementLogicErrors::testNullPredecessor`), F3c (`TestTruthTable::testDisconnectedInputsReadTheirDefault`), F4 on the JK and SR (`TestStatusOps`), F5 (`TestElementLogicErrors`, 13 trace goldens), F6 and F7 (`TestStatusOps`, `TestSequential`), F8 (`TestSequentialLogic::testFirstEvaluationWithTheClockHighFabricatesNoEdge`). F3a, F3b (the mux's and demux's forcing on a non-level select) and F9 (the JK's swap from Q = ~Q = 1) fail only `elements.txt`'s trace golden, no unit test. Not caught by any of the 241 classes: F4 on the D and T flip-flops (an Unknown ~Preset or ~Clear read as released) and F10 (an Error select forcing Error); both re-run here and confirmed uncaught by the related classes. Isolation: F2 was put back in the seven gates only; F6 and F7 share one removed block, split by behaviour. The missing tests are P5.32c |
| P5.32c | Unit tests the mutation check (P5.32a) found missing: an Unknown ~Preset or ~Clear on the D and T flip-flops; an Error select on the mux and demux, in range with agreeing data (the select decides nothing) and out of range; a mux and a demux with an Unknown select and agreeing data (F3a, F3b, golden-only); the JK toggled from Q = ~Q = 1 (F9, golden-only) | todo | | Found 2026-11-11 by P5.32a. Each shown to fail with its finding's mutant (the patterns are in P5.32a's notes). Overlaps P5.36a's out-of-domain test for the mux, demux and JK, and P5.29a's T case |
| P5.32b | A restart fabricates an edge: `Simulation::restart()` resets the outputs but not the kernels' history or their fresh flag, so a Clock that was low rises when the restart starts it HIGH; a D or T flip-flop with data 1 goes to Q 1, where power-on gives Q 0 (§2.4, §2.6; probed, plan §3.5, K12) | done | `3de64b1b4` | Done 2026-11-11: `Element::initSimulationVectors()` gives an element that does not keep its outputs its type's power-on history and the fresh flag, IC internals included. `TestSimulationUnit::testRestartFabricatesNoEdge` (D and T, top level and inside an IC); shown to fail without the fix, all four rows Q Active (re-run here by hand). The 75 classes that call `restart()` pass. Found in the corner-case review. A gap in F8's fix (`506c9cda7`): `resetSimState()` sets the fresh flag, `initialize()` with a fresh start does not. Proposed: a node that does not keep its outputs at `initialize()` starts its kernel afresh too, IC internals included. The existing restart test (`TestSimulationUnit`, switch clock) keeps the clock low, so it cannot see it. The IC test classes that call `restart()` between cases are re-run with the fix |
| P5.33 | Check: how often ruling 3 fires in functional runs: a user change stamped at the same time as a due clock edge (§2.12, P5.D12); needs the stamp's resolution, which plan 6 sets (P6.33) | todo | | A count on functional traces, not a pass or fail. The branch's trips after power-on from a click and an edge in one tick are the precedent |
| P5.34 | Check: how often ruling 3 fires in temporal runs with delays: exact coincidences of arrival times, against master's zero-setup sample (random circuits with delays, §4.3) | todo | | A count. Needs the exact oracle with delays (P5.13) and plan 6's core |
| P5.35 | Ruling on a setup window for temporal mode: whether a near miss within a delay is an Unknown (§2.0): the user's, after P5.34's count | todo | | Not decided. If a window is added, the spec states it first (P5.D2) |
| P5.36 | Ruling, decided: the tag of a result with two causes is Unknown first; the result carries Error only if every deciding input carries it (§2.0, §2.3, §7) | done | | Decided 2026-11-03 (the user's choice 1). The warning for a hidden conflict is P5.37 |
| P5.36a | The tag of a result where some reading is out of domain: an SR flip-flop with S Error and R 1 at a rise gives `EE` (S decides; the other reading is the out-of-domain Unknown), and a mux whose Error select may address no input gives Error the same way. Is the out-of-domain Unknown a plain Unknown, which drops the tag (P5.36: "an Error with a plain Unknown gives a plain Unknown")? (probed, plan §3.5, K10) | todo | | Found in the corner-case review. Ruled 2026-11-09 (P5.D32): the tag is decided by the inputs only, so these give Error, as HEAD does (probes H2, H2b, plan §3.6 R5). The audit's F10 counted the mux case as Unknown under the rule, before P5.36 (noted in plan §3.4). Left: a test of the out-of-domain case for the mux, demux and SR and JK flip-flops, broken once; the spec (P5.31a) |
| P5.37 | Warnings W1 (a hidden conflict, dynamic, once per node per build, both modes), W2 (an unconnected required input, static, once per build) and W3 (a receiver with no transmitter in its scope, static, once per build), in the spec (§2.0) and the reference | todo | | Decided 2026-11-03 (the user: a dynamic warning; W2 yes); W3 ruled 2026-11-09 (P5.D34, plan §3.6 R7). Shown to fail: a mutant that drops W1, raises W2 for an optional input, or drops W3 |
| P5.38 | Golden movement from the kernels' rules: the trace and pixel goldens, classified (§4.16) | done | `506c9cda7` | `elements.txt` (the AND with an open input now dominated by 0); the circuit traces and the clocked pixel fixtures (a flip-flop with its clock High at power-on loaded its descriptor's power-on history, Active, on a fabricated edge; F8 removes it). `level8_memory_stage` tick 0 traced to one DFlipFlop (master Q=1 from `{Inactive, Active}`, slice Q=0). Pixel moves checked against a master build: master matches the HEAD goldens for all five clocked fixtures. The other trace goldens are attributed by the same mechanism, not traced one by one |
| P5.39 | Check: the ring counter (`level4_ring_counter_4bit`) reads all Unknown at tick 5 and the flag register (`level7_flag_register`) at ticks 0 to 2, after both were defined: an oscillating combinational loop (correct) or Unknown re-entering stored state (a defect)? | todo | `cf0938d5a` | Found in F5. Read the sweep order and the staged values of the loop nodes first; a defect is fixed in the core, not the golden |
| P5.40 | Ruling, decided: keep Unknown at power-on, §2.4 (the user, 2026-11-03). The settle-friendly start was the alternative, not taken | done | `cf0938d5a` | Consequences: the JK fixture resets by the async clear (`45bbe1b2a`); the ring oscillator tests drive the ring (`8329317e6`); the counters are P5.42. Plan §3.4 (F5), §6 P5.D5 and P5.D26 |
| P5.40a | Comments that state the start P5.40 removed: `SystemVerilogCodeGen.cpp:66` and 79 and `ElementSimState.h:59` say `reset()` coerces an Unknown power-on default to Inactive (plan §3.5, K24) | done | `d5a3721ba` | Done 2026-11-11: the comments state the power-on at the port's default, and `highLow()` names the export's 0 against the engine's Unknown as plan 8's. Found in the corner-case review's second pass. Comment-only. The export's own power-on (it seeds feedback gates with `1'b0`, K23) is plan 8's (§9) |
| P5.41 | The full suite after F5 (`cf0938d5a`): `TestLevel1JKFlipFlop` and `TestFeedback` fixed | done | `45bbe1b2a`, `8329317e6` | `TestLevel1JKFlipFlop`: the master-slave's ternary pessimism; the async clear, not a clock pulse, gives the known state. `TestFeedback`: the ring is Unknown from power-on, so the oscillation tests drive every inverter. The circuit's Unknown is ternary pessimism, not a sim defect: a 10-to-200 pass settle budget changed nothing (checked). The counters are P5.42 |
| P5.42 | The counters `level5_up_down_counter_4bit` and `level5_modulo_counter_4bit` have no reset input, so from power-on they read `UUUU` under the Unknown start (P5.40). The user chose (b): add a reset input to both counters (2026-11-03, §6 P5.D27) | done | `cf0938d5a`, `779db7659`, `71b44c626`, `917cdde1e` | The reset is gated into each D path (only the modulo generator's mode and the up-down generator change; no other IC embeds these counters); the SV harness clocks the reset preamble, since a synchronous reset needs an edge (`71b44c626`); both goldens regenerated and reviewed. Both counter classes (12 and 8) and `TestSystemVerilogExport` (92) pass |
| P5.42a | Mutation check for `testPowerOnUnknownUntilReset` in both counter classes: break the reset gating (or drop the reset edge in the fixture) and confirm each test fails | done | | The reset-edge mutant (dropped in `initializeToValue` and `resetCounter`): up-down 10 of 12 fail, modulo 6 of 8. The gating mutant (Reset not ANDed into D, `.panda` regenerated): up-down 10 of 12, modulo 6 of 8. Mutants reverted; generators and `.panda` restored from HEAD; both classes pass (12, 8) |
| P5.42b | Generate mode's six non-counter classes (`LoadableCounter4Bit`, `ShiftRegisterPiso`, `ShiftRegisterSipo`, `StackMemoryInterface`, `StackPointer8Bit`, `FlagRegister`) fail on "the engine's output LED is not a level" from `TestUtils.cpp`'s differential vectors | done | `cf0938d5a`, `e21fed04f` | Cause: the differential vectors checked from the first sample. The fix warms up unrecorded (up to 64 steps) until every output is a level; the six classes pass, and the whole `TestSystemVerilogExport` passes in generate mode (92) with no golden changed. Generate mode is not run in CI. (The stack class is P5.30b's, which stays open) |
| P5.43 | The invalid element's display: `Element::isValid` (`Element.cpp:839`) colours the downstream wires Error, and its caller at `Simulation.cpp:315` uses it for an element's playing state. §2 does not say what an invalid element outputs | todo | | Found in the audit (plan §3.4, "not covered"). Either the spec states the rule for the display or the display follows §2.0's "no node fails as a whole" |
| P5.43a | An output element at Unknown or Error looks like 0: an LED (`Led.cpp:64`) and a segment display (`PicturePresenters.cpp:272`, 296) light only on Active, while wires, ports and the wireless indicator colour all four values; after P5.40 most outputs power on Unknown (plan §3.5, K19) | done | `b78c7ee63` | Done 2026-11-11: a vector disc in the theme's wire colour, "?" for Unknown and "!" for Error, its glyph and rim black or white against it; an LED and a sound output keep the mark of their inputs (`OutputMark.h`, the transient `ParamId::Mark`), an LED with a non-level input shows its unlit picture (slot 18 for two to four inputs), and a segment display marks each segment; appearance keys carry the mark (`AppearanceKey::state` 64 bits). Tests in `TestLED`, `TestDisplays`, `TestBuzzer`, `TestAudioBox`, each checking the mark, a gray-level difference in both themes and distinct keys; shown to fail with no mark, the mark undrawn, the mark out of the key, and the Active-only slot (that one re-run here by hand: 8 of `TestLED`'s multi-input rows fail). Body snapshots gain the Unknown and Error states (rows appended to six atlases, `bodies.txt` +208 lines, no existing cell changed). Renders reviewed in both themes (`/var/tmp/wiredpanda-scratch/p543a-renders/`). Open: CI's i386 job may need its own atlases for the new antialiased rows; a custom picture on slot 18 also shows at Unknown (under the mark). Found in the corner-case review's second pass. Ruled 2026-11-11 (P5.D37): an output shows Unknown and Error apart from 0 and 1, by a mark over its picture, not a hue (the LED's light gray and red match the wires' Unknown and Error); a multi-input LED shows its code only when every input is a level, else Unknown or Error by the tag rule; a segment display each segment by its own value; a sound output plays on Active only and marks its picture (plan §2.16, §3.7, R9). Probe H6: HEAD's red LED shows its unlit picture at 0, Unknown and Error alike, and a four-input LED shows `1U00` as `1000`'s navy blue and `UUUU` as code 0's black light. Left: the spec (P5.31a), then the LED's `shownSlot()`, the segment presenter and the sound outputs' pictures, each with a test at Unknown and Error shown to fail with the Active-only reading put back. The traces read the port's status, so no trace golden moves; rendering goldens showing an LED at Unknown do |

## Adversarial validation (2026-11-04)

One row per ledger item, in ledger order. Verdicts: **confirmed** (the claim reproduces and the fix is the proper one),
**confirmed, narrower** (the claim holds but the stated scope is wider or narrower than what was checked), **open**
(needs a decision or a probe), **refuted** (the claim does not hold). A verdict says what was re-run, not what was read.

| ID | Verdict | What was checked |
|---|---|---|
| P5.1 | confirmed | Scratch mutant at `6e4e71c48` (`/var/tmp/wiredpanda-scratch/n7-tree`): `MasterTraceEngine::step()` made empty, so no step runs the update. Debug build of `test_wiredpanda` relinked; `TestSimulationTraceSnapshot` gives 83 failed, 3 passed of 86. The failures are golden mismatches (the walk reads `U` where the golden has levels). The 3 passes are `initTestCase`, `cleanupTestCase` and `testEveryGoldenHasACircuit`, which compare no trace. `a0e88719a` changes no file under `Tests/Integration/SimulationTraceSnapshot/` (checked against its `--stat`), so plan 1's goldens are unchanged by it. Mutant reverted; worktree clean |
| P5.2 | confirmed, stale in one sentence | `DEVELOPER_GUIDE.md` §"Simulation Semantics (the spec)" (line 894) is in HEAD and states both modes and the rule sections the row lists. Its line 898 says "The reference does not exist yet"; that was true at `b11a50884` and is false now: `Tests/Common/ReferenceNetlist.{h,cpp}` and `ReferenceKernels.{h,cpp}` landed on this branch in `ce943a36b`–`ac0550c26` (2026-11-03). The guide sentence should be updated when the reference rows (P5.4–P5.24) close, not now. The "at most 11 inputs" and "at most 5" limits (line 920) match `RandomCircuit.cpp:30` (`kMaxNodeInputs = 11`, the generator's cap); no engine check was found, so the rule is the generator's, not yet the wiring's. Not checked: whether an 8-data Mux is the editor's limit |
| P5.3 | confirmed (core only; the rest is P5.3e) | Scratch mutant at `6e4e71c48`: `kDoubleDrivenPercent = 0` in `Tests/Common/RandomCircuit.cpp`, relinked. `TestRandomCircuit::testEveryFeatureIsGenerated` fails on `total.doubleDriven > 0` ("no input had two drivers"). The same binary at HEAD passes all six `TestRandomCircuit` checks. Mutant reverted; worktree clean. The feature test covers the generated core listed in the row (open inputs, feedback, locked clocks, memory, gates, muxes, truth tables, delays, wireless, IC instances, ripple chains) |
| P5.3a | confirmed (constant; not mutated) | `kWiredReceiverPercent = 10` (`Tests/Common/RandomCircuit.cpp:56`), and `testEveryFeatureIsGenerated` requires `wiredReceivers > 0`. The coverage check is what the row names; no mutant run here |
| P5.3b | confirmed (test exists; not re-run) | `buildingBlockFiles()` and `testBuildingBlocksLoad` are in `TestRandomCircuit`; the test passes at HEAD (6 of 6 in the baseline run) |
| P5.3c | open (mutant not run) | `memoryClockOwn`, `memoryClockInput` and `memoryClockClock` are checked by `testEveryFeatureIsGenerated`; the "no memory clock from its own output fails" mutant is not re-run here |
| P5.3d | confirmed (constant) | `kRoundBudget = 1000` (`RandomCircuit.cpp:33`) and `kRippleChainPercent = 2` (line 59); `testEveryFeatureIsGenerated` requires `rippleChains > 0`. The "no ripple chain fails" mutant is not re-run here |
| P5.3e | open (design) | Todo, so nothing to re-run. The row's history sentence, "the 25 µs grid was added after a strict-clock mutant survived the walks", has no evidence: no 25 µs grid exists in `Tests/` or `App/` at HEAD (`git grep`), and `git log HEAD --grep=grid` and `--grep=strict` find no such commit. Either cite where that probe lives (a scratch file, as §3.3 does) or drop the sentence. The design itself is not contradicted by the tree |
| P5.4 | confirmed | Scratch mutant at `6e4e71c48`: the two-wire check in `ReferenceNetlist::resolveInput` (`Tests/Common/ReferenceNetlist.cpp`) made dead, so an input with two wires reads its first driver instead of Error. `TestReferenceNetlist`: `testTwoWiresIntoAnInputReadError` fails; the other 20 pass. Mutant reverted; worktree clean. Not re-run here: the second reader's independence (`testReaderAgreesWithTheLoader` passes in the mutant run), the IC and wireless cases beyond their named tests |
| P5.4a | confirmed, count corrected | `TestReferenceNetlist` has 19 test functions (`grep -c`), not 15; the mutant run of P5.4 shows 20 of 21 checks pass with one rule broken. The IC-boundary mutants the row names (IC output route, per-scope transmitters, positional comparator) are not re-run here. The "saved order's path exercised only by the writer's files" limit is the row's own statement, not re-checked |
| P5.5 | confirmed, open list corrected (still doing) | Scratch mutant at `6e4e71c48`: XNOR's `return !parity` changed to `return parity` in `Tests/Common/ReferenceKernels.cpp`. `TestReferenceKernels::testLevelsMatchMaster` fails; the other 8 checks pass. Mutant reverted; worktree clean. The gate monotonicity check (`testRuleIsMonotoneInTheFlatOrder`) and the D latch are named by the row and exist, not mutated here. `testMemoryMatchesMasterOnStableData` already checks the D flip-flop against `master` on stable data over every 4-step clock sequence, so "master on memory kernels" is open for the D latch, the T, JK and SR flip-flops, the SR latch, the Mux, Demux and truth tables |
| P5.6 | open (design; reference not built) | Todo. `Tests/Common/Reference*` has no round, settle, loop, pulse, budget or trip code (`grep -i` finds the word "round" only in `ReferenceKernels.h`'s D flip-flop comment), so the row's checks cannot run yet. The row's "as on the branch" claims (the repeated-state latch run to the budget; the rule-undone failures) name probes in `/var/tmp/wiredpanda-scratch/` that were not re-run here |
| P5.7 | open (design; reference not built) | Todo. No clock, tick, delay, tie or settle code in `Tests/Common/Reference*`. The three "shown to fail" cases (an edge at exactly a half period; a tie merge that wakes readers without undoing the pass; a settle that seeds a clock) are probe claims, not re-run |
| P5.8 | open (design; reference not built) | Todo. No rebuild, IC-state or mode-switch code in `Tests/Common/Reference*`. The "as on the branch" failures are probe claims, not re-run |
| P5.9 | open (design; reference not built) | Todo. No exact-round code exists; the 94-unsound-outputs figure is a probe claim, not re-run. The row's 1,500 draws differ from the 300-seed feature test of P5.3, which is a separate generator check |
| P5.10 | open (design; reference not built) | Todo. No every-order oracle exists; the 158 and 200 figures are probe claims |
| P5.11 | open (design; reference not built) | Todo. Memory over every order is not implemented; `testMemoryMatchesMasterOnStableData` (P5.5) covers one order on stable data only |
| P5.12 | open (design; reference not built) | Todo. Marked "New" in the row; no Unknown-assignment settle code exists |
| P5.13 | open (cited commit not on this branch) | Todo. Its probe citation, `b28bb61ad` ("docs: record the exact oracle with delays and what it found"), exists in the repository but is not an ancestor of `HEAD` (checked with `git merge-base --is-ancestor`), so this branch cannot show the 7, 180 and 284 figures. Either cite the probe from a file in `/var/tmp/wiredpanda-scratch/`, or re-run it |
| P5.14 | open (design; reference not built) | Todo. The causes file, its two rules and the trace examples are not in the tree. The named failures are branch claims, not re-run |
| P5.15 | open (design) | Todo. Its entries are not written yet; "plan 2's fixes, on `master`" is a scope rule, not checked here |
| P5.16 | open (design; reference not built) | Todo. The subset search and the 6,522-value figure are not in the tree (no search code under `Tests/Common/Reference*`) |
| P5.17 | open (design) | Todo. No stack-pointer walk decoding exists in the reference; the step-87 values are the engine's, and the stack test runs the engine (plan §3.3) |
| P5.18 | open (design) | Todo. The tier that answers (the exact search, then the reference) is not implemented; no larger-loop tests in the reference |
| P5.19 | open (design) | Todo. The developer guide has no oracle section (the spec section of P5.2 is the only one added); the tests' README is not written |
| P5.20 | open (design) | Todo. No Algorithm B termination code or assertion in `Tests/Common/Reference*`; the "proven in the spec" part is not checked here |
| P5.21 | open (design) | Todo. No subset-mask code exists in the tree (`git grep` finds no mask or work-limit identifier) |
| P5.22 | open (design) | Todo. No caps are implemented in the reference; the exact values are the spec's, not checked |
| P5.23 | open (design) | Todo. No subset search in the tree; the "six and seven on the branch" check is a branch claim, not re-run |
| P5.24 | open (provisional) | Todo. `git grep` for `1 << 18`, `262144`, `2^18`, `kWorkLimit`, `kMaxWork` in `App/`, `Tests/` finds nothing at HEAD. The value is the spec's provisional number, not in code |
| P5.25 | open (commit off this branch) | Decision record. Its commit `b28bb61ad` is not an ancestor of HEAD (see P5.13), so the probe's "needed" result is not reachable from this branch. The consequence, the covering rule, is todo (P5.25a) |
| P5.25a | open (design) | Todo. The probe's traced circuit is not in the tree; the "holds Q at 0 without it" claim is not re-run |
| P5.26 | open (design) | Todo. The CI release timing is not in the tree; no comparison exists |
| P5.27 | open (carried by plan 6) | Todo, carried by plan 6 as the row says. Nothing to check in plan 5 |
| P5.28 | confirmed (decision) | Done: decision recorded (user's choice B). Its code, P5.32, is on HEAD (`22b799047`, `506c9cda7`, `cf0938d5a`, checked by ancestry). Not re-run here |
| P5.29 | open (design) | Todo. Its construction check needs the valid-row builds, which the row says are not written; nothing in the tree to check |
| P5.30 | confirmed for the D flip-flop; T, JK and SR open | Mutant at `6e4e71c48`: the edge rule in `runMemory` (`App/Simulation/KernelLogic.cpp:203`) disabled with `if (false && ...)`. `TestElementLogic::testDataChangeAtEdgeReadsUnknown` fails for "0 to 1" and "1 to 0"; "0 stays 0" and "1 stays 1" pass, as the rule requires. Mutant reverted; worktree clean. Two corrections to the row: the test covers the D flip-flop only, so "done for D, T, JK, SR" is the rule's reach (it is in `runMemory` for every flip-flop) and not a per-class check; and commit `819c68eb1` changes 16 trace golden files, not 17 |
| P5.30a | confirmed (L1 to L6 not re-run; the suite not re-run) | Mutant at `6e4e71c48`: the close rule in `runMemory` (`App/Simulation/KernelLogic.cpp:217`) disabled with `if (false && ...)`. `TestElementLogic` (372 checks): exactly `testDataChangeAtLatchCloseReadsUnknown` "closes, data 0 to 1" and "closes, data 1 to 0" fail; 370 pass. Mutant reverted; worktree clean. Still open per the row: L5's stimulus-level check, L7 (P5.30d) and L8 (an Unknown enable). The "242 of 242" full-suite figure is not re-run here |
| P5.30b | open (refuted as probed) | Probe `N7` (plan §3.3, 2026-11-04; not re-run in this pass): the narrow fix does not pass the stack test (1,623 non-levels against 226 at HEAD) and changes 27 trace goldens. The "the spec's answer or a probe defect" question for the step-9 Unknown is open |
| P5.30b1 | open (refuted as designed) | The narrow fix as probed fails P5.30b's test and 27 goldens (N7). Not built. Its status stays todo until the user answers open decision 3 and the race question |
| P5.30b2 | open (refuted as probed) | The check of the narrow fix: N7 shows it fails (see P5.30b). Not a verdict on the spec, which the race question decides |
| P5.30c | refuted in part (full suite) | Full suite at `6e4e71c48`: 0 failures. With the clean prototype `p530-sample-refresh-prototype.patch` applied (D flip-flop data history refreshed at the instant's end, no clock refresh): 6 failures, all `TestSimulationTraceSnapshot::testCircuitTracesMatchGolden` for `level3_register_1bit`, `level4_ram_4x1`, `level4_ram_8x1`, `level5_program_counter_4bit`, `level6_program_counter_8bit_arithmetic`, `level7_cpu_program_counter_8bit`. So "no other class fails" is contradicted for the clean prototype; the row's Y1 to Y5 unit results are not re-run here. The validation patch (with a clock-refresh negative control) is not run. Whether these six traces are the spec's answer is open |
| P5.30d | open (defect not decided) | Code check: `dFlipFlop` (`KernelLogic.cpp:249`) and the other flip-flop kernels pass `!r[2], !r[3]` straight to `withOverrides`, with no change check on preset or clear in the edge's round, as the row says. Whether that is a defect is the §2.6 question the row names, not decided |
| P5.31 | confirmed (ancestry; spec text not re-read) | `6945d3dcb` is on HEAD. The spec's §2.0 text was not re-read in this pass |
| P5.32 | confirmed (ancestry; full suite) | `22b799047`, `506c9cda7`, `cf0938d5a` are on HEAD. The full suite at `6e4e71c48` reports 0 failures (run in this pass, log `/var/tmp/wiredpanda-scratch/logs/p530c-base-full.log`). Each finding's own mutation check is P5.32a |
| P5.32a | open (not run) | Todo. No per-finding mutation check has been run in this pass |
| P5.33 | open (design) | Todo. A count on functional traces; no count code in the tree |
| P5.34 | open (design) | Todo. Needs P5.13's exact oracle, which is not built |
| P5.35 | open (decision) | Not decided. The window question stays with the user (open decisions) |
| P5.36 | confirmed (code) | `StatusOps::unknownFold` exists at HEAD (`App/Core/StatusOps.h:26`) and is used by AND and OR. The decision is recorded as the user's choice 1 |
| P5.37 | open (design) | Todo. No W1 or W2 warnings in the tree yet; the decision is the user's |
| P5.38 | confirmed (ancestry; full suite) | `506c9cda7` is on HEAD; the full suite at HEAD reports 0 failures. The golden changes are not re-read here |
| P5.39 | open (design) | Todo. The sweep-order read is not done; no code change |
| P5.40 | confirmed (ancestry) | `cf0938d5a` is on HEAD; `45bbe1b2a` and `8329317e6` are cited by P5.41 and checked there. Plan §3.4 (F5) was not re-read |
| P5.41 | confirmed (ancestry) | `45bbe1b2a` and `8329317e6` are on HEAD (see the ancestry check); the ring and JK test bodies are not re-read here |
| P5.42 | confirmed (ancestry) | `cf0938d5a`, `779db7659`, `71b44c626`, `917cdde1e` are on HEAD; the goldens are not re-read here |
| P5.42a | open (not re-run) | The mutants are recorded as done, but no mutant was rebuilt in this pass |
| P5.42b | confirmed (ancestry) | `cf0938d5a` and `e21fed04f` are on HEAD; the generate-mode run (92 checks) is not re-run here |
| P5.43 | open (design) | Todo. `Element::isValid` exists at `App/Element/Element.cpp:839`, and no rule for its display is in the spec yet |

## Log

- 2026-11-03: plan 5 started on `05-semantics` from `04-ics-and-format` (`36433e9da`, now not an ancestor) at the user's
  word ("start now"), before the rules' gate closed: P4.11 and P3.26 are todo, carried by plan 8's P8.15, and QC.2b (the
  Qt ceiling) is blocked on a branch-protection setting. Those rows stay as they are; plan 5 builds on the branches as
  they stand.
- 2026-11-03: P5.1 done (`a0e88719a`, cut from `a0e88719a` on the rebase): the walks step a `TraceEngine`, master's tick
  engine its first implementation; plan 1's 86 trace checks pass with the goldens unchanged, and a step that drops the
  update fails 83 of them.
- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: P5.25 done: the exact oracle with delays, run as a probe on `gpu-canvas` (`b28bb61ad`), found 7 unsound
  outputs in two circuits of the delayed draw; the spec takes the covering rule (P5.D21, the user's "yes"), built as the
  new row P5.25a. The every-order walks run in CI on a release build (P5.D20, P5.26; the user's word).
- 2026-11-03: P5.2 done (`b11a50884`): the spec is a section of the developer guide, its rules of §2 stated in both
  modes. Slice 1 (P5.1, P5.2) complete; checked by the build and `TestSimulationTraceSnapshot` (86 passed).
- 2026-11-03: P5.3 doing (`e1c8ff4d9`): the random circuit generator's core and its walks, checked by `TestRandomCircuit`
  (5 passed; the double-driver mutation fails the feature check).
- 2026-11-03: P5.3a to P5.3d done (`5683d486b`): wireless nodes, the eight building-block ICs, the memory clocks' shares
  and the ripple chain. `TestRandomCircuit` passes 6/6. P5.3e (the temporal and edit walks, the failure report) is left,
  with the reference.
- 2026-11-03: P5.4 doing (`ce943a36b`): the wiring of the top-level scope is read by `ReferenceNetlist`, checked by
  `TestReferenceNetlist` (10 passed). P5.4a (ICs) is the next part of P5.4.
- 2026-11-03: P5.4a done (`40823c8ed`). Two gaps open against §4.4: the pin order came from plan 4's loader, not the
  reference's own mapping; an embedded IC (no file) was read through its own internals. Both gaps need a row before P5.4
  can be done. Peer review of slice 1 (`4bd5ca7a1`): two low notes accepted (a lifetime comment on
  `makeMasterTraceEngine`; the one-byte wording in DEVELOPER_GUIDE 'Values and Time'), to fold into `a0e88719a` and
  `b11a50884` before the slice-2 push.
- 2026-11-03: Reviewer on `4bd5ca7a1`..`2f9f60cff`: both gaps real, no blocking issue in ReferenceNetlist.cpp. Gaps (a)
  pin order and (b) embedded IC stay open; file-backed loads also share the loader. Reviewer did not build or run.
- 2026-11-03: User chose a second .panda reader (Recommended) for the reference's IC pin mapping: it shares no code with
  Serialization or ICLoader. Scope: the current writer's format only (fixtures the tests write); the reader must parse
  each element record in full, since a pin's serial id is known only after the elements before it.
- 2026-11-03: Second .panda reader (`PandaFile`) built and used for IC definitions. The reader matches the app's loader on
  the eight building blocks' pin counts. Pin mapping no longer goes through the loader: this closes gap (a) from the
  reviewer. Gap (b) changed: an embedded IC is no longer read through its instance's internals; it is not flattened and
  is counted as an error.
- 2026-11-03: P5.4 done. P5.5 doing (`0748aa513`): gate kernels and the rule checked on levels against master and
  monotone over the four values. Master on memory kernels and the sweep's remaining kinds are open.
- 2026-11-03: P5.5 corrected: the master check covers open inputs with level defaults (§4.5), not non-level inputs; the
  non-level check is the rule, done. Memory added for the D flip-flop and D latch, with the kept-clock rule.
- 2026-11-03: Master vs reference on memory: stable-data D flip-flop checked on every clock sequence
  (`TestReferenceKernels::testMemoryMatchesMasterOnStableData`; a broken edge rule fails it). Held pending the user's
  ruling, not checked against master: (1) a data input changing in the clock's round, where master samples the previous
  step (KernelLogic.cpp, 'zero setup time') and §2.6 says changed data stores Unknown where old and new differ (now P5.30,
  decided); (2) a clock last sampled Unknown then Active, where master makes no edge and the reference reads a possible
  rise (now §2.0, PENDING confirmation, open decision 4).
- 2026-11-03: Adversarial validation of the reader, the netlist and the kernels, `30dec0101` (formerly `16e0b0243`).
  Found and fixed: (1) a self-containing IC file recursed the reference until the stack overflowed (SIGSEGV, ~29k frames);
  now a circular file is recorded as an error, as the app's loader does, `TestReferenceNetlist::testSelfContainingIcTerminates`.
  (2) A corrupted length made the reader throw std::bad_alloc, which ASan aborts on instead of throwing; every nested
  length is now bounded by the bytes left before anything allocates, and a QVariant kind the app's loader refuses is
  refused (`testReaderSurvivesCorruptFiles`, `testHugeNestedLengthIsRefused`). Checked and held: a receiver feeding its own
  transmitter is an alias loop, Unknown with no error (`testWirelessLoopReadsUnknown`).
- 2026-11-03: Sampling readings, PENDING user confirmation: (1) a data input changing in the clock's round follows §2.6
  (`referenceDFlipFlopChangingData`, `TestReferenceKernels::testChangingDataIsUnknownWhereItDiffers`); now ruled, P5.30.
  (2) A clock last sampled Unknown then Active keeps the reference's Unknown reading. The user's words "go ahead" did not
  clearly answer case (2). Open decision 4.
- 2026-11-03: Four-state audit: plan §3.4 (formerly `.claude/AUDIT_FOUR_STATE.md`, removed 2026-11-04). Findings F1 to
  F10 with their dispositions; no code changed by the audit itself.
- 2026-11-03: Audit round 2, memory and routing sweeps (plan §3.4): throwaway probes over every combination of inputs, with
  the reference as control. Defined inputs agree apart from F9. F3, F7 and F10 are the four-valued mismatches. The
  probes were not committed.
- 2026-11-03: One algebra proposed (P5.D22, §2.0): every node reads its inputs both ways (§2.3), an open input reads its
  default, out-of-domain combinations are Unknown, no node fails as a whole. The user agreed to the single algebra.
- 2026-11-03: Ruling 2 decided (P5.29): the primitive's table declares its forbidden rows as Unknown; gate constructions
  are checked on the valid rows only, one input changing at a time. Basis: textbook and datasheet practice.
- 2026-11-03: Rulings 1 and 3 decided by the user: Error is a tag on Unknown (P5.28, choice B); Unknown where old and new
  data differ in an edge's round (P5.30, choice A). CLAUDE.md's setup and hold line changed in `9c335aa42`.
- 2026-11-03: Checks for the core's two modes written as rows (P5.33 functional coincidence, P5.34 temporal coincidence,
  P5.35 a setup-window ruling). §2.0 scopes ruling 3 to exact coincidence in temporal mode.
- 2026-11-03: P5.31 drafted (`6945d3dcb`): §2.0 and §2.1 state three values and a tag, §2.2 reads an open input's default,
  §2.3 names the tagged result.
- 2026-11-03: Ruling P5.36 decided: the tag of a result with two causes is Unknown first (choice 1). Warnings in §2.0: W1 a
  hidden conflict (dynamic, once per node per build) and W2 an unconnected required input (static, once per build).
- 2026-11-03: P5.32 slice 1 (F1, the combiners): `22b799047`; the folds take the tag rule (P5.36); `TestStatusOps` 84
  passed; `TestElementLogic` 362 and `TestElementLogicErrors` 16 passed.
- 2026-11-03: P5.32 slice 2 committed as `506c9cda7` (the kernels read both ways, F2 to F4, F6 to F10). The three expectations
  that encoded the old rules were fixed (`testTFlipFlopUnknownInput`, `testUnknownDataHoldsWithoutEdge`,
  `testNullPredecessor`). Goldens: 8 trace files and 5 clocked pixel PNGs regenerated (P5.38). Full `ctest --preset debug`
  242 of 242 pass.
- 2026-11-03: P5.32 F5 committed as `cf0938d5a`: combinational outputs start Unknown and sources start at their levels.
  The trace probe showed the tick-0 Unknowns are gate-level feedback loops and IC internals (no DFF starts Unknown at tick
  0); the unit expectations follow the rule. Trace and pixel goldens for the 13 circuits regenerated.
- 2026-11-03: F5 full ctest: four classes fail that the scoped runs did not cover (TestLevel1JKFlipFlop,
  TestLevel5UpDownCounter4Bit, TestLevel5ModuloCounter4Bit, TestFeedback); the GUI tests show Not Run behind them.
  `cf0938d5a` is not a green checkpoint. P5.41 records them.
- 2026-11-03: The user ruled P5.40: keep Unknown. The JK and feedback classes now pass (`45bbe1b2a`, `8329317e6`); the
  settle budget was checked and is not the cause.
- 2026-11-03: P5.42 done (the user chose (b): a reset input on both counters). Generators and .panda in `779db7659`. The SV
  differential check clocks the reset preamble in `71b44c626`: the first regeneration left both counters Unknown, because
  a synchronous reset asserted without a clock edge does nothing. Both SV goldens regenerated in `917cdde1e`.
- 2026-11-03: Generate mode (`GENERATE_EXPECTED_SYSTEMVERILOG=1`) fails six non-counter classes with "the engine's output
  LED is not a level" (P5.42b). The normal run is unaffected and no golden changed.
- 2026-11-03: Full `ctest --preset debug` at `bab15ac4c`: 242 of 242 pass, GUI tests included. The first full run after the
  counter commits failed the scene, IC preview, saved payload and trace goldens of the two counters; they were regenerated
  in `bab15ac4c`.
- 2026-11-03: P5.42b done (`e21fed04f`): the differential vectors checked from the first sample. Whole
  `TestSystemVerilogExport` passes in generate mode (92), no golden changed.
- 2026-11-03: The user ruled that `506c9cda7` (the kernels that read both ways) stays on `05-semantics`. Plan 5's scope
  line is amended to say so; the rest of the engine change stays plan 6.
- 2026-11-03: P5.42a done: the reset-edge mutants and the gating mutant fail the counter tests; mutants reverted, classes
  pass again (12, 8).
- 2026-11-03: P5.30 flip-flops done in `f2cee1f5b` (the kernel rule, its unit test and the sequential expectation) and
  `819c68eb1` (17 trace goldens, memory elements only). The first attempt substituted the current input, which the D kernel
  never reads; the test caught it, and the fix makes the sampled history Unknown. The full suite is 242 of 242. Generate
  mode: 91 of 92, `StackMemoryInterface` fails (P5.30b).
- 2026-11-03: P5.30b investigated end to end (plan §3.3): the cause is loop timing, not ruling 3. Pass 2 (V1 to V8), pass 3
  (X1 to X8) and the phased-round, Jacobi and regout prototypes: the phased variant removes the stack's firings and changes
  20 goldens; the Jacobi variant oscillates; the regout sort leaves the failure. The user chose the narrow engine change
  (option 1) on 2026-11-04 and then asked for the documents first.
- 2026-11-03: P5.30b, the stale-sample defect (plan §3.3, P5.30c) validated on 2026-11-04 (Y1 to Y7). Not a fix for the
  stack's test (Y4).
- 2026-11-04: P5.30a validated (plan §3.4, L1 to L8). The candidate is committed as `9f168bd01` (open decision 1); the
  L7 and L8 cases are open (P5.30d and §3.4's L8).
- 2026-11-04: P5.30b narrow fix validated by probes only (plan §3.3, N1 to N7): the barrier alone gives a sweep-order value
  on a raced latch (N2 to N4); the ternary settle gives Unknown there (N5). The earlier ternary prototype's 22-golden result
  is refuted as evidence (N6). N7, its effect on the stack's test, is not established.
- 2026-11-04: Product code briefly edited for the P5.30b build (accessors in `ElementSimState.h` and `Element.h`), then
  reverted with `git checkout --` at the user's word. The tree has no code change from this session.
- 2026-11-04: The plan (`PLAN_05_semantics.md`) and this ledger rewritten to reflect the rulings, the audit and the P5.30b
  investigation. The audit (`.claude/AUDIT_FOUR_STATE.md`, tracked) and the investigation (`.claude/INVESTIGATION_P5.30b.md`,
  untracked; a copy kept at `/var/tmp/wiredpanda-scratch/INVESTIGATION_P5.30b.md.bak`) are removed from `.claude/`.
  Nothing is committed.
- 2026-11-04: P5.30b2 probed (N7) in a detached worktree at `/var/tmp/wiredpanda-scratch/n7-tree` (debug build; the main tree
  untouched). The probe: a round barrier with simultaneous A-then-B for each round's events, where an event is a driver whose
  committed outputs moved since the loops last settled (this fixes the N6 defect), at top level, post-edge and IC internals.
  Result: the stack's generate test still fails (1,623 non-levels against 226 at HEAD); 27 trace goldens change, the simple
  latches among them; `TestLevel1JKFlipFlop` 6 of 11 fail; `TestFeedback` passes. Not yet separated: the spec's answer from a
  probe defect. Nothing committed.
- 2026-11-04: adversarial validation of the ledger, in order (the table "Adversarial validation" above). Each verdict says
  what was re-run. Mutants were made in the scratch worktree `/var/tmp/wiredpanda-scratch/n7-tree` (detached at
  `6e4e71c48`), reverted after each, and the worktree was left clean. Results: P5.1 (drop the update: 83 of 86), P5.3
  (no doubly driven input), P5.4 (two-wire rule), P5.5 (XNOR), P5.30 (edge rule: the two change rows fail), P5.30a
  (close rule: the two closes rows fail), each reproduced. Full suite at HEAD: 0 failures. Findings that change the
  record: P5.30c's "no other class fails" is refuted (the clean prototype changes six trace goldens); P5.30 says 17
  goldens but the commit changes 16; P5.4a says 15 netlist tests, the file has 19; P5.13 and P5.25 cite `b28bb61ad`, which
  is not on this branch; P5.3e's 25 µs grid has no evidence in the tree or history; `DEVELOPER_GUIDE.md` line 898 says the
  reference does not exist, which is stale. Plan §4.3 (the grid's history), §6 (P5.D25's basis: 16 goldens) and §7 (the P5.30b and P5.30c status) are corrected to match. Plan §3.4 is not re-checked against this pass.
  Still open: the rows marked open in the table, and the open decisions above.
- 2026-11-09: corner-case review of the four-state code and the reference's wiring against §2 (plan §3.5, K1 to K17).
  Probes at `6e4e71c48` in the scratch worktree, saved as `/var/tmp/wiredpanda-scratch/corner-case-probes.patch` and
  reverted (worktree clean). New rows: P5.4b, P5.4c, P5.28a, P5.29a, P5.30b3, P5.30b4, P5.30e to P5.30h, P5.32b, P5.36a.
  Defects confirmed by probe: ruling 3 at a possible edge or close (P5.30e) and with data going to Unknown (P5.30f); an SR
  latch released from S = R = 1 holds `00` (P5.30g); both overrides released together hold `11` (P5.30d, its wording
  corrected), after which a T flip-flop toggles `11` to `00` (P5.29a); a restart fabricates an edge from the restarted
  Clock (P5.32b); a non-converging loop inside an IC raises no warning and stops the top level's sweeps (P5.30b3).
  Rulings needed: P5.36a, P5.28a, P5.4b (open decisions 5 to 7). No product code changed.
- 2026-11-09: the user ruled every open decision by its most proper option and asked for adversarial validation (plan
  §3.6, R1 to R7; §6, P5.D30 to P5.D35). Probes at `6e4e71c48`, saved as
  `/var/tmp/wiredpanda-scratch/rulings-validation-probes.patch` and reverted (worktree clean). Each ruling holds; R7 is
  refined (a receiver's input is optional, so its warning is W3, not W2). Found: N7's step-9 Unknown is the spec's answer
  (both overrides released at an edge, from the walk's seed); the stack's ICs are file-backed, so the reference reads it;
  a memory node fed by another responds a tick late and the fixed-point skip holds it (P5.30b5, new). P5.30b1 dropped for
  P5.30b6 (blocked on P5.6, P5.7); P5.31a new. The docs commits `1a3abfe97`, `ff23bd95e` and `6e4e71c48` (all
  `.claude/` only, none pushed) are folded into one docs commit with these documents; the validation rows that name
  `6e4e71c48` keep it as the tree they ran on, whose code is `9f168bd01`'s.
- 2026-11-09: the corner-case review's second pass (plan §3.5, K18 to K22), over what the first pass left out: the
  clocks, the sources, the output elements, the truth table's indexing, parameter edits against the fixed-point skip,
  snapshots and BeWavedDolphin, and every rule of §2 against §4.4's and §4.5's tests. Read, not probed. New rows: P5.5a,
  P5.6a, P5.7a, P5.7b, P5.8a, P5.11a, P5.40a, P5.43a; open decisions 1 and 2 (P5.7a, P5.43a). The exporters and the MCP
  were read too (K23, K24). Not reviewable on this branch: the temporal rules of §2.10 to §2.12, which have no code here
  (the reference rows, P5.7, and plan 7).
- 2026-11-11: open decisions 1 and 2 ruled by the user, the most proper option for each, and validated adversarially
  (plan §3.7, R8 and R9; P5.D36, P5.D37), probes H5 and H6 at `6e4e71c48` saved as
  `/var/tmp/wiredpanda-scratch/rulings-2026-11-11-probes.patch` and reverted. P5.7a: the delay is a phase; H5 measured
  HEAD a phase shift only for -0.5 < d ≤ 0, so the editor's own range is wrong at both ends and the narrowed range was
  rejected. K18's HEAD column had the sign wrong (the fall and rise 1 ms apart are -1's, not 1's) and missed the
  positive delays' held start; corrected in the second pass's commit. P5.43a: an output shows Unknown and Error by a
  mark; H6 showed HEAD's multi-input LED giving codes its inputs do not give. The spec's §2.4, §2.11 and a new §2.16
  state them; P5.31a takes them. The duplicated §4 heading the 2026-11-09 fold left in the plan is removed in that
  commit. No open decisions remain.
- 2026-11-11: P5.31a done (`f753b0194`), with P5.31's guide text, which `6945d3dcb` had left in the plan: the guide's
  section states plan §2 whole. Written by a subagent at the user's request and reviewed here against §2; its eight
  conflicts within the plan were read, and three corrected in §2 by folds (§2.6's preset and clear release, W1 and W2
  in §2.0 and §2.2, §2.16's unconnected input). The plan's §5 tables list every ledger row (`9c5ab6857`). P5.31b new.
- 2026-11-11: P5.32a done, run by a subagent in the scratch worktree (17 mutants, all reverted); the two it found
  uncaught, F4 on the D and T flip-flops and F10, re-run here by hand and confirmed against the related classes
  (`TestStatusOps`, `TestSequentialLogic`, `TestSequential`, `TestElementLogic`, the mux and demux classes,
  `TestReferenceKernels`, `TestRandomCircuit`, `TestSimulationTraceSnapshot`, all passing with the mutant in). P5.32c
  new for the missing tests.
- 2026-11-11: P5.40a, P5.32b and P5.43a done (`d5a3721ba`, `3de64b1b4`, `b78c7ee63`), written by a subagent in its own
  worktree at the user's request and reviewed here: every diff read, the renders looked at in both themes, and the
  P5.32b and LED mutants re-run by hand. The suite passed 242 of 242 on the subagent's tree, whose code the picked
  commits match exactly. Built on the debug preset only; the `-O3 -Werror` compile is left to CI.
- 2026-11-11: P5.4b, P5.4c and P5.6 done (`07531d3f1`, `c2dbcb08a`, `b6ccdde61` to `ec8d9dda6`), written by a subagent
  in its own worktree at the user's request and reviewed here: every hunk read, the commits placed on `d9fb8f5ef` with
  the diff unchanged, and four mutants run in the scratch tree, all reverted. The budget at 999 survived, so four of the
  spec's numbers are pinned in the tests (folded into the loops and budget commits; tree checked). The probe of the
  other reading of a loop's event (plan §3.8, K25) gives the JK component and the counter their textbook values: open
  decision 1, P5.6b. New rows: P5.4d, P5.6b, P5.6c; P5.6a doing.
