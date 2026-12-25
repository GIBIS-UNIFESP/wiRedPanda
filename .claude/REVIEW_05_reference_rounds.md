# Plan 5: the reference's rounds (P5.6), every question and what is most proper

Written 2026-11-11, reviewing the P5.6 subagent's report (P5.4b, P5.4c and P5.6, commits `07531d3f1` to
`ec8d9dda6` on `05-semantics`). Every item of that report is here, with the most proper option for each and its pros and
cons. Nothing in code or spec is changed by this file: each item is a proposal for a ruling. Plan §3.8 holds the
evidence; the ledger rows named are in `.claude/LEDGER_05_semantics.md`.

## The spec questions

### 1. A loop's event: inputs Unknown in algorithm A, or arriving together (P5.6b, plan §3.8, K25)

It is worse than two components. The shipped level-4 binary counter, the level-5 up/down, loadable and modulo
counters, the ring and Johnson counters, the stack pointer and the flag register all build on `level1_d_flip_flop` with
feedback. Under the literal reading, every one of them reads Unknown at its first edge.

- **A, literal (the changing inputs read Unknown):**
  - Pro: no spec change, and the most conservative.
  - Pro: it also catches races caused by skew between a clock and its inverted copy, which do happen in real
    hardware.
  - Con: it breaks every shipped sequential component built from gates. Once the engine follows the reference
    (P5.30b6), students see it in the app.
  - Con: it contradicts §4.4 and §2.15. An Or of a switch and its Not pulses inside a loop but not outside one.
- **B, together (one cause's changes arrive at once; A raises each gate in the loop to the merge of its value and
  what its inputs now give, `s := s ⊔ f(x', s)` from the old fixed point, then B):**
  - Pro: the loop's own gates keep arbitrary delays, so real races are still found. The probe kept both race cases at
    Unknown.
  - Pro: the result does not depend on evaluation order. A only ever raises values toward Unknown, and B then only
    lowers them.
  - Pro: it gives textbook behaviour, and it matches §2.15 and CLAUDE.md's stated omission of clock skew. The cost
    is the same as now.
  - Con: it misses races that exist only through skew on the loop's input wires.
  - Con: it changes §2.7, §2.15 and §4.4. §2.15's numbers must be measured again, three tests are rewritten, and the
    agent's L1 to L10 mutants are rerun.
- **Recommended: B.**

### 2. Memory takes its orders per input, not per cause

- **Per input (as built):**
  - Pro: a D and a clock changing together from one switch is a real setup race inside the flip-flop, and CLAUDE.md
    already says that reads Unknown.
  - Pro: it agrees with option B of item 1, since the race is inside the element.
  - Con: two inputs from one source that one might expect to change atomically still race.
- **Per cause:**
  - Con: a single step would have to choose whether the edge sees the old or the new D, an arbitrary order.
- **Recommended (2026-11-11): per input.** §2.6 should say so outright.

**Reopened by a probe (2026-12-10).** One switch, the cause, raises the clock (through an Or) and moves the data
(through an Or, or an And of its Not) of a D flip-flop element and of the shipped `level1_d_flip_flop` component in one
instant, after two other switches loaded a known Q. Scratch tree at `bc424d344`, reverted; reading B rebuilt behind an
environment variable and checked by failing exactly the three cases the first probe changed. Results, identical under
the literal reading of §2.7 and under reading B:

| Data | Prior Q | Element (per input, ruling 3) | Gate-built component |
|---|---|---|---|
| 0 to 1 | 0 | Unknown | 0 |
| 0 to 1 | 1 | Unknown | 0 |
| 1 to 0 | 0 | Unknown | 1 |
| 1 to 0 | 1 | Unknown | 1 |
| held 0 or 1 (control) | 0 | the data | the data |

The gate-built flip-flop samples the data from before the cause, cleanly, every time. Its master's input gates read the
data and the master's closing enable together, and one cause reaching a gate by two paths does not pulse (§2.15), so
the new data never passes the closing master. So:
- Item 1 is not involved: the disagreement is the same under both readings, and B can be ruled on its own.
- The per-input argument above fails as stated. "The race is inside the element" is not what the gates do: built from
  gates, the same flip-flop has no race.
- The per-cause con above, an arbitrary choice of old or new data, does not hold either. The shipped gates choose the old
  data, by their structure.

A first reading of this table proposed per cause, the edge sampling the data from before the cause, so that the element
would match its gates. That generalised from one construction. **A second probe (2026-12-10)** added the classic
six-Nand positive-edge D flip-flop (the 7474's: `n1 = ~(n4 n2)`, `n2 = ~(n1 clk)`, `n3 = ~(n2 clk n4)`,
`n4 = ~(n3 d)`, `q = ~(n2 qb)`, `qb = ~(q n3)`), built at the top level beside the other two, on the same cases, same
tree, reverted:

| Data | Prior Q | Element | Master-slave component | Six-Nand |
|---|---|---|---|---|
| 0 to 1 | 0 | Unknown | 0 | Unknown |
| 0 to 1 | 1 | Unknown | 0 | Unknown |
| 1 to 0 | 0 | Unknown | 1 | Unknown |
| 1 to 0 | 1 | Unknown | 1 | Unknown |
| held, the clock rising alone (control) | the other level | the data | the data | the data |

Identical under the literal reading and under B. The six-Nand flip-flop takes its clock and its data straight into one
loop (the four Nands of its input stage), and that loop races; the master-slave's input gates sit outside its loops,
where §2.15 makes one cause's paths arrive together. So two gate constructions of the same flip-flop give two answers,
and "the data from before the cause" is the master-slave's answer, not the flip-flop's.

- **Per cause, the edge sampling the data from before the cause:** unsound against the six-Nand construction, which
  reads Unknown. It would also narrow ruling 3. Rejected.
- **Per input (as built), with the argument corrected:** the element stands for every construction of itself; where
  its constructions disagree, Unknown is the one answer sound for all of them. Each gate-built flip-flop reads what its
  own gates give, by the same rules (§2.5, §2.7, §2.15).
  - Pro: sound; ruling 3 unchanged; the master-slave's clean old data and the six-Nand's Unknown both follow from §2,
    with no special rule.
  - Pro: P5.29 compares primitives with their gate constructions one input changing at a time, so it needs no exemption.
  - Con: a student sees an element read Unknown where a master-slave built from gates reads a level. §2.6 says why.
- **Unknown for both:** needs path skew, which overturns §2.15 and item 1's B and brings back pulses wherever one
  change reaches a gate by two paths. Rejected.
- **Most proper: per input.** §2.6 states it with this argument, not "the race is inside the element", and §4.4 gets a
  test of the three flip-flops on one cause (ledger P5.6e). Ruling 3 stands as ruled.

### 3. A gate's unchanged divergent inputs

- **The agent's version (they vary only where the gate has an event or a pulse):**
  - Pro: it fixes the absurd case where every reader of a divergent Unknown pulses in every round.
  - Con: where they do vary, it still treats disagreement between branches as a pulse. For an And of a divergent
    input and a rising input, each order moves the And at most once, so §2.8's own definition of a pulse does not fit.
- **Most proper:** evaluate each branch, each choice of levels for the divergent inputs. The gate pulses only where
  some branch pulses, where some branch moves it while the merged value stays Unknown (a Xor of a divergent input and a
  rising one needs that), or where its mark turns.
  - Pro: precise; it matches §2.8, and the empty-set problem disappears.
  - Con: 2^k branches per gate, k being small; §2.5's second sentence is rewritten.
- **Recommended:** the per-branch rule.

### 4. The A-alone tier's limit

The agent is right that this tier and the fallback give the same values. Its pulses are not redundant, though. The
fallback merges every event into one A, so it must pulse everything A makes Unknown. The tier follows the orders, so
it pulses only where some way moves twice.

- **Keep the tier, at the same 2^18, both limits provisional (P5.24):**
  - Pro: fewer spurious pulses in big loops, and still sound.
  - Con: one more rule.
- **Drop it:**
  - Con: more Unknowns past the work limit.
- **Recommended:** keep it and state its limit. P5.18 then shows whether any fixture reaches it.

### 5. Publications still due when the round budget stops an instant

`master` has no round budget, so there is no precedent.

- **Dropping them:** leaves a slot disagreeing with its stored state indefinitely. Wrong.
- **Turning them into Unknown, like a trip:** loses information. The budget is for long chains, not oscillation;
  trips already handle oscillation.
- **Carrying them to the next instant as plain values (as built):**
  - Pro: the circuit ends up consistent, and this is how a delayed publication already lands.
  - Con: a chain longer than the budget shows its result one instant later.
- **Recommended:** carry them over. §2.9 should state it.

### 6. "Warned once"

`master` warns once per rebuild of the simulation: `m_convergenceWarned` resets in `Simulation::initialize()`.

- **Once per run:** the user is never told again after an edit that leaves the circuit oscillating.
- **Once per instant:** spam.
- **Once per build, as W2 already does:**
  - Pro: one cadence for every warning, and it matches `master`.
- **Recommended:** once per build, for the budget's warning too.

### 7. A trip's Unknown is plain, and "cycled" means "published something in the cycle's rounds"

- An oscillating node's final level depends on its phase, not on an order of events, and its readers already saw its
  moves during the cycle. A plain Unknown, read both ways, is sound.
- A divergent mark would be more precise, but it claims an order structure the node does not have.
- "Published, a change or a pulse" is right: a pulse that keeps circulating is an oscillation.
- **Recommended:** keep both, stated in §2.9.

### 8. Orders that disagree merge to a plain Unknown, never Error

Error survives the merge only where every order gives Error, which is the tag rule (§2.0) applied to the merge.
Orders that disagree on levels involve no Error at all. **Recommended:** keep it, stated.

### 9. The §2.16 and §2.13 conflict

Already fixed. `f753b0194`, after the agent's base commit, amended §2.16: an unconnected input reads its port's default.
A clock pin reading Unknown is right because the pin is required, and W2 warns about it. **Nothing left to do.**

### 10. An Rx with no Tx

The Rx's input is optional and hidden, and its default is Unknown today (`Node.cpp:58`, no `defaultStatus`).

- **Having the reference read the port's default:** one rule for every undriven input (§2.2), and correct if that
  default ever changes. The cost is one line, through the same path `resolveInput` takes for an open input.
- **Hardcoding Unknown (as built, `ReferenceNetlist.cpp:329`):** a special case that agrees only by coincidence.
- **Recommended:** read the port's default.

### 11. Two trips at power-on

The D flip-flop with ~Preset from Q and ~Clear from ~Q: the trip's Unknown reaches the preset and the clear together.
In one order the preset still forces Q to 1, so Q moves while staying Unknown. That is a pulse, which comes back and
trips again. This follows §2.8 correctly, and the node really is oscillating.

- **Leaving it:** costs a second trip; the user is still warned once.
- **Barring a node from tripping twice in one instant:** an extra rule for no visible difference.
- **Recommended:** leave it. §2.9 can note it.

## Where `master` differs

On each of these, the spec is more proper than `master`. P5.30b6 should fix the engine's side.

- **Memory chains:** the spec ripples within one tick, which is correct in zero delay. `master` lags a stage per
  millisecond.
- **Several inputs changing at a memory node, and loop races:** `master` picks a level by sweep order, a hidden order
  dependence. Unknown is right.
- **No pulses in `master`:** the spec is right.
- **Oscillation:** `master` shows the self-feeding latch toggling at a rate set by the 1 ms tick. That frequency is an
  artifact, so Unknown plus a warning is right. It costs the visible "it oscillates".
- **Power-on:** `master` samples the loop before it settles. That is an engine defect; §2.4 is right.
- **A register feeding an element on one clock:** the reference samples the old output, which is how synchronous design
  works. `master`'s Unknown at every edge is wrong.
- **The JK component and the counter:** `master` is right, which is item 1 again.

## What P5.6 left undone

- **T8, pulses due at a trip (P5.6c):** the agent's argument holds. Every memory node that published those pulses is
  cycled and replaced, and anything a loop's pulse reaches already saw it during the cycle. **Most proper:** write that
  argument into §2.9 and keep the rule as the definition, untested. Dropping the rule would gain nothing.
- **The state including pulses, and the marks handled at a trip (P5.6c):** a round's state is by definition
  everything the next round reads, and the pulse flags and marks change what it does. **Most proper:** keep them in the
  state on that argument, and look once for a separating case. If none exists, record that.
- **P5.20's assertion:** today a pass cap that is hit only increments `unconvergedPasses`, silently. A hit cap is a
  broken invariant, since a monotone loop always converges, so **most proper** is a hard failure.
  - Error tags also move inside loops. I expect them to converge, since more Error inputs can only make more Error
    outputs, but a probe should confirm it: a ring with a two-driver net in it.
- **A loop branching on a divergent input (P5.6c):** this is just missing; write the test.
- **P5.4d, nested ICs:** confirmed. `loadDefinition` builds each record with `ElementFactory::buildElement` and
  `applyPortCounts`, but an IC's constraints leave its port range at 0 (`IC.cpp:29`), so `setPortSize` ignores the
  counts (`Element.cpp:905`). It blocks every shipped component listed under item 1.
  - **Minimal fix:** give nested ICs their ports through the loader, check them against the file's port counts, and
    read nothing else from it.
    - Pro: small.
    - Con: it leans on the loader for port counts, against the reference's "shares no loader code" principle.
  - **Purest fix:** flatten insides straight from the `PandaFile` records, with no Element scenes for definitions.
    - Pro: fully independent of the loader.
    - Con: a large rewrite, because the simulator's nodes hold Elements.
  - **Recommended:** the minimal fix with the count check.

## Two new findings

- **P5.4e:** the reference's IC definitions keep only each element's type, ports, label and wireless mode. A truth
  table inside an IC therefore reads the default table, not the file's (`key`), and the random circuits' building
  blocks contain truth tables (`RandomCircuit.cpp:389`). **Fix:** apply each element's file parameters through its
  descriptor's keys, and add a test with a non-default table inside an IC.
- **P5.6d:** the reference counts an Unknown on a way as one level that can change once (`Path`). Ternary iteration
  cannot tell that from a 0 to 1 to 0 to 1 glitch, which a T flip-flop would count as two edges, and §2.8 does not say
  which reading holds.
  - **Reading every Unknown that A makes as a possible pulse:** sound, but every gate-built ripple stage's Q would
    pulse, and gate-built ripple counters would break again.
  - **The reference's reading:** right for well-designed latches, but not proven.
  - **Most proper:** state the reference's reading in §2.8, then check it against the exact oracle on small loops
    (P5.18).

## Time, settles and rebuilds (P5.7, P5.8)

Reviewing P5.7 and P5.8 (commits `ebb2393f5` to `e0a4fd636`) raised the questions below. They are P5.7c, P5.7d and
P5.8b in the ledger. Two probes in the scratch tree, both reverted, settled facts the answers depend on:
- No memory element can change its input count: all six have fixed ports (`minInputSize == maxInputSize`).
- A rebuild that moves a flip-flop's clock wire from a low switch to a high one makes the reference load the flip-flop,
  whether the clock is wired directly or comes through an Or.

### (a) An untimed change at a tick's start shares an instant with an edge due then

A functional tick runs what is due before its time, so an edge at exactly the last tick's time is left to the next
tick. An untimed change is seeded "at the start of the tick", the same time, so the two share an instant. A data change
and that edge then read Unknown, a setup race.

User changes are timed (the runner stamps each with the time it was made, §2.12), so untimed changes are the
scripted ones (tests and MCP) and a rebuild's seeding.

- **Share the instant (as built):**
  - Pro: literal "each distinct time an instant of its own".
  - Con: a change with no time of its own creates a coincidence with an edge. That depends on where the last tick
    happened to stop, which is wall-time noise.
  - Con: it is the cause of P5.8b.
  - Con: temporal mode does the opposite.
- **The untimed changes, and a rebuild's seeding, as an instant of their own at the tick's start, before anything due
  then, in both modes:**
  - Pro: one rule for both modes, already temporal mode's.
  - Pro: an untimed change cannot race an edge by accident.
  - Pro: it fixes P5.8b once the unlock's flip is a change in that instant, as (h) says.
  - Con: two instants at one time. Timed changes that fall exactly on an edge still share its instant, which is a
    genuine coincidence.
- **Recommended:** the second. §2.12 says "the untimed changes run first, as an instant of their own, in both modes".

### (b) A mode switch keeps the pending publications, landing at their times, in functional mode too

- **Keep their times (as built):**
  - Con: in functional mode no delay exists, yet a node publishes later.
- **Drop them:**
  - Con: the node's slot disagrees with its inputs. The next instant's visit then corrects it as a change with no
    changing input: an event at an unrelated instant.
- **Land them at once, in the next instant, from their publishers, as the in-flight publications the budget leaves
  do:**
  - Pro: functional mode's zero delay.
  - Pro: the state is consistent at the next instant.
  - Con: an instant runs after a switch that "seeds nothing". These publications are not seeds, though.
- **Recommended:** land them at once on a switch to functional mode. A switch to temporal mode has nothing pending but
  the budget's in-flight publications, which already land at the next instant. A rebuild that sets a node's delay to 0
  has the same case and takes the same rule (added 2026-12-25: kept at its time, the old value lands over a newer one).

### (c) A clock a rebuild adds starts at its waveform's level at the current time

- **Its waveform at the current time, its reference the latest grid time at or before it (as built):**
  - Pro: the waveform is a function of absolute time (§2.11), so two clocks with the same parameters are in step
    whenever each was added.
  - Pro: saving and reloading the circuit reproduces the phases.
  - Con: `master` starts a new clock HIGH (CLAUDE.md), so the engine changes in plan 6.
- **HIGH, its phase counted from when it was added:**
  - Pro: a predictable start for the student.
  - Con: the delay parameter then means "relative to when it was added", and a live-built circuit differs from the
    same circuit loaded.
- **Recommended:** as built.

### (d) A new node in a zero-delay loop starts where the start passes leave it

The new combinational nodes take their results against the published values, in passes from Unknown. That is monotone,
so it reaches the least fixed point with the old nodes held. The loop then settles at the rebuild's instant with no
event, by iteration from a point that need not be a fixed point of the whole loop. From such a point the result can
depend on the order the members are evaluated in, which §2.5 forbids.

- **As built:**
  - Con: possibly order-dependent, untested.
- **The new members' arrival is an event of the loop:** A raises each member to the merge of its value and what its
  inputs give, then B, the same step K25's second reading uses.
  - Pro: order-independent.
  - Pro: a race the edit creates reads Unknown.
  - Con: one more case of the loop rule. It reads naturally only under the second reading of item 1 (K25), since there
    are no changing inputs to make Unknown.
- **Recommended:** the event, stated in §2.14, with a test of a member added to a latch.

### (e) The covering rule as a mark of its own, for flip-flop clocks only

The rule exists for clocks reached through delays (the exact oracle with delays, §4.10). A divergent mark ends with its
instant and a delayed publication lands as a plain value, so the covering rule needs a mark that crosses delays.
Only an edge reader needs it. A latch's enable, a preset or a clear going from a level to Unknown is already read both
ways. A flip-flop's clock taken from Active to an Unknown by one cause holds, as in Verilog, where 1 to x is no
posedge, so that is the one place the rule changes anything.

- **As built:**
  - Pro: exactly what the rule needs.
  - Con: one more mark in the state. It lasts while the slot stays Unknown, and acts only on a level-to-Unknown
    transition of a clock.
- **Within the instant only (the divergent mark):**
  - Con: misses §4.10's case, which is why the rule exists.
- **Every clock from a level to Unknown may rise:**
  - Pro: no mark.
  - Con: it drops the one-cause exception. A clock gated by an Unknown enable makes every flip-flop it drives Unknown.
- **Recommended:** as built, stated in §2.10: "an Unknown that descends from a divergent one carries a covering mark,
  which crosses delays and gates while the slot stays Unknown; a flip-flop whose clock goes from a level to such an
  Unknown may have seen an edge".

### (f) A memory node whose input count changes keeps its published outputs and starts fresh

It cannot happen: every memory element's ports are fixed. **Recommended:** state that in §2.14 and drop the branch's
question, or keep the branch as defensive code with no test.

### (g) Nodes inside an IC have no delay

- **No delay inside ICs (as built):**
  - Con: temporal mode treats an IC's inside as zero-delay, unlike the same circuit flattened by hand.
  - Con: the temporal walks (P5.3e) cannot vary delays inside ICs.
- **Delays by element type, applied everywhere, ICs included:**
  - Pro: plan 6's model, where each logic type has its delay.
  - Pro: covers ICs at once.
  - Con: no per-element delays yet.
- **Delays by place (the top-level element and the index path the reference already keys nodes by):**
  - Pro: plan 7's per-element delays, for ICs too.
  - Con: callers must name inner places.
- **Recommended:** by type now, with an override by place when plan 7 lands per-element delays.

### (h) A surviving clock whose frequency or delay a rebuild changes keeps its old reference

- **Keep the reference (as built):**
  - Con: the edges fall off the new grid, so the clock no longer follows §2.11's formula, and reloading the file
    gives another phase.
- **Re-grid it:** the latest new-grid time at or before now as its reference, and the new waveform's level at once.
  - Pro: §2.11 holds at every time, as it does for an unlock.
  - Con: the level may change at the edit.
- **Recommended:** re-grid it. A change of the level is a change of the clock in the rebuild's instant, as the
  unlock's flip should be (P5.8b, below).

### (i) A functional settle does not run a timed change already due

§2.12: "a settle runs instants while one is due". A timed change stamped at or before the current time is due.

- **As built:**
  - Con: the change waits for the next tick, so a settle after a stamped change does not show it.
- **Running timed changes due at or before the current time; later ones wait for wall time:**
  - Pro: what §2.12 says.
  - Con: none.
- **Recommended:** the second, with a test.

### (j) A rebuild that rewires a flip-flop's clock from low to high clocks it (the probe above)

§2.14 says a rebuild "fabricates no edge", but not whether an edit that changes what a surviving node reads is an edge.

- **An edge (as built):**
  - Pro: the edit really changes the flip-flop's clock, as replugging a wire on a real chip does.
  - Pro: the survivor keeps its last control levels precisely so that it can tell such a change from none.
  - Pro: the circuit reads the same, directly wired or through gates.
- **No edge from any edit:**
  - Pro: matches power-on and fresh nodes, which take their control levels from their inputs.
  - Con: a survivor would have to drop its last levels at every rebuild, and a rewired clock would then load nothing
    until its next real change, which surprises a student who wires a clock high to load.
- **Recommended:** an edge. §2.14 says "fabricates no edge: an edge at a rebuild comes only from a change of what a
  surviving node read before it".

### P5.8b: an unlock's flip hides an edge due at its time

Today the flip is written into the clock's slot with no instant. A reader wired directly to the clock never sees it,
while one wired through a gate does, because the gate recomputes in the rebuild's instant. Where that instant shares
its time with the clock's next edge, the direct reader reads high before and after the edge and misses it.

- **The flip as a change of the clock in the rebuild's instant, that instant first, as (a) proposes:**
  - Pro: direct and indirect readers agree, and nothing is missed.
  - Pro: one rule with (h) and (j).
  - Con: an unlock whose schedule is high makes one rising edge. The missed edges are still dropped, not replayed one
    by one, but the level change itself is seen.
- **The flip invisible to every reader:**
  - Con: it is not possible for readers wired through gates, whose gates recompute, without making the rebuild's
    instant skip every edge (the second option of (j)).
- **Recommended:** the first. §2.11 says "the output takes its schedule's level at the rebuild's instant, as a change".
  `testUnlockAtAnEdgeTimeRunsThatEdge` then drops its `QEXPECT_FAIL`.

### P5.7c: the tie merge's pulse

The tie merge from an old Unknown is both a pulse and divergent. Every reader takes a divergent slot as moved anyway:
- A gate's output mark turns, which publishes it as a pulse.
- Memory and loops branch on each level, so an Unknown-to-level change is ordered against their other changes.
- A delayed reader swallows a pulse, and the covering mark carries the rest.

A pulse would add only "moves again after the last event", and a slot from an old Unknown reaches a level once in each
branch. The mutant showed nothing in the 73 cases changes.

- **Drop the pulse from §2.10:**
  - Pro: one fewer rule.
  - Pro: nothing observable changes, by the argument above.
  - Con: rests on the argument, not on an exhaustive check.
- **Keep it:**
  - Pro: harmless.
  - Con: a rule no case can test.
- **Recommended:** drop it, with the argument written in §2.10. If the exact oracle with delays (§4.10) ever finds a
  case that needs it, it comes back with that case as its test.

## The corrections analysed (2026-12-10)

The user asked whether the corrected recommendations were the most proper, churn not a concern, and had a workflow
analyse the ten still open (run `wf_8ddea42f-792`, 51 agents, read-only). Each question had an analyst, three
adversarial critics (churn and cost avoidance; the spec and the rulings; evidence) and a synthesiser, then one critic
read the ten together. The syntheses and that critic are kept verbatim in `ANALYSIS_05_corrections.md`. Every
synthesis changed the corrected proposal; none overturned its direction except P5.13a's (the re-run cannot be done)
and P5.42d's (neither framed choice).

### What each now recommends

- **P5.4d and P5.4e:** one record form at every level, kept, with five corrections:
  - Definition bytes come from `IC::filesRead()` (`IC.h:82`), the bytes the engine built the instance from, not from
    disk. This makes §2.14's "the definitions it was built from" literal.
  - Port attributes, parameter acceptance and source levels become pure descriptor functions of (type, counts,
    parameters), shared with plan 6's definition compiler. That is a plan 3 product refactor. The fallback, a transient
    Element, needs every refusal counted.
  - One `sourceLevel` at both levels; the reference-only `openPinLevel` goes.
  - Records carry each input's required flag.
  - A stale nested instance (saved port count differs from the definition's pins) is spec behaviour with a warning, ruled
    after a probe.
- **(g):** an inner propagation delay belongs to the definition element and is shared by every instance and nesting.
  It is not keyed by place, since no plan can build per-place inner delays. Its default is zero until P6.2. `setMode`
  loses its delays argument, and survival folds each definition's effective inner delays. The critic also names
  bringing P7.1's delay parameter forward as an option to put to the user, not reject.
- **Item 5:** resuming the cut instant first, with all its state, is kept and made precise:
  - It is the same instant, and nothing joins it.
  - The trigger is §2.12's wall-time deadline checked between rounds; 1,000 becomes a test stand-in.
  - Edits wait until the instant ends.
  - A bound H scaled with the memory nodes and the zero-delay loops, both of which publish after a round, with a
    fallback Unknown that "moves at will until the instant ends", is meant to end every instant; probes P14 and P15
    check it. (The analysis counted memory nodes only: corrected 2026-12-25.)
  - The divergent-mark concern is restored as an unsound path (probe P4b).
  - This narrows P5.D9.
- **P5.4f:** support embedded ICs unconditionally, through a resolver matching the app's rule at every depth, with
  PandaFile widened to every format the loader reads. This overturns the 2026-11-03 "current format only" scope.
  Checked here: `Examples/nested.panda` is revision 101, but the two blobs inside it carry revision 5.1 headers, so the
  current-only gate (`PandaFile.cpp:459`) refuses the shipped case. The synthesis also found app defects by reading
  (blob rename, a `baseName` collision, file copies beneath blobs), each with a probe, and proposes a format revision
  with explicit IC references.
- **(f):** no rebuild-time assertion. Fixed memory port counts become a spec property and a compile-time rule in
  `validate()`. Survival is one predicate (place, type, output count). The `keepsState` branch
  (`ReferenceSimulator.cpp:1335`) is deleted, as P5.D19 says, and §2.14 is rewritten together with (j).
- **T8 and P5.7c:** "simpler wins" is replaced by an order of criteria: soundness against an exact oracle, then
  precision, termination, uniformity, running cost, and wording last.
  - P5.7c: two circuits traced by reading need the tie pulse for soundness, so it stays until divergent marks carry
    their orders' values ({old, due}, which §2.8 already requires). It is then removed with the mark-turn pulse
    re-examined.
  - T8: the drop stays, worded "marks kept", until an extended §4.6 oracle can judge a trip. That oracle is a new
    definition and needs a ruling.
- **P5.6d:** no probe can settle it; it is a model ruling.
  - M2: member delays decide only a loop's outcomes, and loop slots publish with their moving event as cause.
  - M1: member delays are physical, and every transient may pulse.
  - Either way, one reading of an Unknown on a way for every unit (completions counted). This also closes U→U holes
    the review missed, in memory, gates and the A-alone tier.
- **P5.43:** the defect is `InputPort` conflating a driver conflict with a missing wire: `setStatus` stores Error for
  any invalid port (`Port.cpp:391`), and `revalidateStatus` does too (`Port.cpp:124`). Proposed:
  - The two cases split: a conflict reads Error, a missing wire its default.
  - The ICLoader stops copying that Error into IC pin defaults, a value defect for open clock pins.
  - `Element::isValid` is deleted. Checked: its one caller, `updatePlaying` (`Simulation.cpp:315`), reaches only Buzzer
    and AudioBox, which have no outputs, so its downstream colouring never shows.
  - The red "required but unconnected" port goes, which needs the user's word.
- **P5.13a:** the corrected "re-run the figures here" cannot be done. The probe code is gone, and the generator has
  changed since (`RandomCircuit.cpp`: 478 insertions and 464 deletions between `b28bb61ad` and here). Instead:
  - Copy the records, including the surviving `ADVERSARIAL` ones, as provenance.
  - Probe the covering rule's sufficiency now, using the #880 shape and a single-cause later edge.
  - Raise §4.10's ground truth against P5.D21's per-branch basis as a ruling.
- **P5.42d:** neither framed choice. Bring P8.11 and the P8.9 oracle forward:
  - The differential runs on every run.
  - x is compared as x, and the warm-up goes.
  - An explanations file is checked both ways.
  - The reference becomes a third column after P5.4d.
  - The stack's interim becomes checked entries that must go stale at P5.30b6, which narrows P5.D30.

### What the cross-item critic found

- **The Unknown readings (the largest conflict).** P5.6d completes a standing Unknown to a level, while P5.13a and
  §2.3 and §2.8 keep it a value. P5.7c's value sets carry it as U. Item 5 adds a fifth mark. One ruling has to classify
  every kind of Unknown before any of the four is built:
  - plain at a tick's start;
  - fresh at power-on or a rebuild;
  - divergent within an instant;
  - covering across a tick;
  - moving at will.

  The same ruling fixes the ground truth that judges them.
- **The oracles are rewritten piecemeal while they judge.** The changes to §4.6 and §4.10 are ruled once, and item 5's
  fallback is judged by the cycle-extended exact rounds, not by the uncapped reference.
- **The bytes that define an IC.** P5.4d says the bytes the instance was built from; P5.4f says the bytes stored now.
  Resolution: "stored now" as the semantics, the reference flattening the built-from bytes, and a staleness check
  between them after events are pumped. Checked: `ICRegistry` watches the files (`ICRegistry.cpp:38-40`).
- **Five items edit `keyOf` and §2.14 separately:** P5.4d, P5.4f, (g), (f) with (j), and item 5. Resolution: one
  `DefinitionId` (kind, path or blob key, bytes hash), one §2.14 rewrite and one `keyOf` change. P5.4d's per-place delay
  key is struck in favour of (g)'s.
- **One error taxonomy.** `errorNets()` takes driver conflicts only; `unreadable()` takes every reader limit; and one
  warnings registry runs W1 to W5 plus the run-time warnings, with one presentation ruling for all of them.
- **Export values.** P5.43's "every view shows its net's value" is false for the SystemVerilog export's seeded
  registers, which makes P8.D1's unseeding required, not optional.
- **One placement ruling** covers every app change asked inside plan 5: the descriptor refactor, the `validate()` rule,
  the Port and ICLoader split, CI, a blob-bytes accessor, and the format revision.

### The rulings asked, in packages

- **A, the standard (first):**
  - P5.6b;
  - M2 or M1;
  - the kinds of Unknown and how each is read;
  - the ground truth (§4.10 per world within a tick);
  - the §4.6 changes (joint loop publication, a cycle extension for trips);
  - P5.6c's mark-turn pulse.
- **B, definitions and §2.14:**
  - built from or stored now, with the staleness check;
  - survival by element-id path at every scope;
  - the survival predicate together with (j);
  - inner delays as part of the definition;
  - one `DefinitionId`;
  - the reader scope widened to every format (P5.4g, P5.4f);
  - whether `filesRead` bytes fall within the second-reader ruling.
- **C, placement:**
  - the app changes above;
  - P8.11, the P8.9 oracle and the race mark's reference half brought forward;
  - P8.D1 unseeding;
  - P8.D6 widened to every platform;
  - P5.D30's interim for the stack.
- **D, run-time limits:**
  - P5.D9 and §2.12 as a deadline-triggered suspension with H;
  - review items 6 and 7, and (b);
  - the warnings registry and its presentation.
- **Separately:**
  - (g)'s stand-in or P7.1 brought forward;
  - the stale nested instance (after its probe);
  - P5.D21's basis moving to on-branch tests;
  - T8's extended oracle.

### The order of work

1. Rulings A to D.
2. Cheap probes that inform them, all in the scratch tree:
   - P5.4d's qFatal on a wired nested flip-flop;
   - the staleness window;
   - `filesRead` completeness on cache hits;
   - P5.43's open IC clock pin on HEAD;
   - (f)'s qFatal on a changed count, expected never hit;
   - the hand-traced circuits of P5.6d, P5.7c, P5.13a and item 5;
   - P5.42d's CI timing.
3. (f)'s deletion.
4. P5.42d's harness hygiene.
5. The reader and its records (format widening, records with the descriptor functions, the resolver, keyed
   parameters, the error taxonomy, the staleness check).
6. The single §2.14 and `keyOf` change, with (g)'s delays.
7. P5.43's app changes.
8. The oracles P5.9 and P5.13 under the ruled ground truth.
9. The semantic core in one change set: P5.6d, P5.7c's value sets, the covering rule's sufficiency, and T8.
10. Item 5's suspension, then P5.42d's reference column.
11. P5.30b6.

## The rulings proposed

| Item | Proposed |
|---|---|
| 1, a loop's event (P5.6b) | B: one cause's changes arrive together |
| 2, memory's orders | Per input, stated in §2.6 with the corrected argument: the element's Unknown is the one answer sound for every construction (probes 2026-12-10, P5.6e) |
| 3, divergent inputs at a gate | The per-branch rule, §2.5 rewritten |
| 4, the A-alone tier | Kept, its limit 2^18 stated, provisional |
| 5, publications due at the budget | The cut instant resumes first with all its state, triggered by §2.12's deadline; a bound scaled with the memory nodes and the zero-delay loops ends what cannot end (package D; see "The corrections analysed") |
| 6, the warnings | Once per build, the budget's warning too |
| 7, a trip's Unknown | Plain; "cycled" as published in the cycle's rounds, stated |
| 8, a merge of disagreeing orders | Plain Unknown, Error only where every order gives Error, stated |
| 9, §2.16 and §2.13 | Already resolved by `f753b0194` |
| 10, an Rx with no Tx | The reference reads the port's default |
| 11, two trips at power-on | Left as is, noted in §2.9 |
| `master`'s differences | The spec's answers stand; the engine follows in P5.30b6 |
| T8, the state's pulses and marks | The drop kept, worded "marks kept", until an extended §4.6 oracle that can judge a trip decides it |
| P5.20 | A hit pass cap fails hard; a probe of Error tags inside a loop |
| A loop on a divergent input | A test |
| P5.4d | One record form at every level, definitions from the bytes each instance was built from, type semantics from pure descriptor functions (packages B and C) |
| P5.4e | Parameters from the records through the descriptor's accept, each refusal counted |
| P5.6d | A model ruling, M2 (member delays decide outcomes only) or M1, with one reading of an Unknown on a way for every unit (package A) |
| (a), untimed changes at a tick's start | An instant of their own, before anything due then, in both modes |
| (b), pending publications at a switch to functional, or at a rebuild that sets the node's delay to 0 | Land at once, in the next instant |
| (c), a clock a rebuild adds | Its waveform's level at the current time, as built |
| (d), a new node in a zero-delay loop | Its arrival an event of the loop, with a test |
| (e), the covering rule | A mark of its own for flip-flop clocks, as built, stated in §2.10 |
| (f), a memory node's input count | Fixed by the spec and a compile-time rule; the `keepsState` branch deleted; one survival predicate (package B) |
| (g), delays inside ICs | A delay belongs to the definition element, shared by every instance; or P7.1's parameter brought forward |
| (h), a clock edited at a rebuild | Re-gridded, a change of its level a change in the rebuild's instant |
| (i), timed changes at a functional settle | Run when already due, with a test |
| (j), a rewired clock at a rebuild | An edge, §2.14 stating where an edge at a rebuild comes from |
| P5.8b | The unlock's flip a change in the rebuild's instant, which runs first |
| P5.7c | The tie pulse kept until divergent marks carry their orders' values, then removed with the mark-turn pulse |
| P5.4f, embedded ICs | Read unconditionally, PandaFile widened to every format, a resolver matching the app's rule at every depth |
| P5.43, an invalid element | A conflict reads Error and a missing wire its default; the ICLoader's Error pin defaults fixed; `Element::isValid` deleted |
| P5.13a, the delayed oracle's evidence | Records copied as provenance; sufficiency probed now; §4.10's ground truth ruled |
| P5.42d, generate mode in CI | P8.11 and the P8.9 oracle brought forward, the differential on every run |

Once ruled, §2 is amended first, then the reference.
