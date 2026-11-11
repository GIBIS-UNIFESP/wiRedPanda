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
- **Recommended: per input.** §2.6 should say so outright.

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

## The rulings proposed

| Item | Proposed |
|---|---|
| 1, a loop's event (P5.6b) | B: one cause's changes arrive together |
| 2, memory's orders | Per input, stated in §2.6 |
| 3, divergent inputs at a gate | The per-branch rule, §2.5 rewritten |
| 4, the A-alone tier | Kept, its limit 2^18 stated, provisional |
| 5, publications due at the budget | Carried to the next instant as plain values, stated in §2.9 |
| 6, the warnings | Once per build, the budget's warning too |
| 7, a trip's Unknown | Plain; "cycled" as published in the cycle's rounds, stated |
| 8, a merge of disagreeing orders | Plain Unknown, Error only where every order gives Error, stated |
| 9, §2.16 and §2.13 | Already resolved by `f753b0194` |
| 10, an Rx with no Tx | The reference reads the port's default |
| 11, two trips at power-on | Left as is, noted in §2.9 |
| `master`'s differences | The spec's answers stand; the engine follows in P5.30b6 |
| T8, the state's pulses and marks | The arguments written into §2.9; one search for a separating case |
| P5.20 | A hit pass cap fails hard; a probe of Error tags inside a loop |
| A loop on a divergent input | A test |
| P5.4d | Nested ICs take their ports from the loader, checked against the file's counts |
| P5.4e | File parameters applied through the descriptor's keys, with a test |
| P5.6d | The reference's reading stated in §2.8, checked against the exact oracle |

Once ruled, §2 is amended first, then the reference.
