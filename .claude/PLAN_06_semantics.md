# Plan 6: simulation semantics and its oracles

One spec of the simulation's rules, for both modes; oracles that check those rules exactly without sharing them, the
temporal one new; a test-only reference simulator that implements the spec by definition and agrees with the oracles
on random circuits, ICs included, and on every step of every shipped walk; and the spec's traces of plan 1's walks,
each difference from `master`'s engine named by its cause, for plan 7's switch to match. The branch changes the engine
where a ruling or an audit finding needs it (the user's ruling, 2026-11-03: the kernels that read both ways, commit
`506c9cda7`, stay on this branch); the rest of the engine change, and the switch to the spec as the shipped engine, is
plan 7. Where the four-state rulings and the audit's findings land is in §3.4 and §4.16; the one open engine question
the branch has not closed, the loop timing behind the stack memory's generate-mode failure, is in §3.3.

- **Depends on:** plans 1 to 5, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since the
  plans run one at a time, in their order (the plans' rules, §1): plan 1's simulation traces (every logic type, the six
  fixtures, the 73 IC components and the two perf circuits) and its test readers, which return a port's `Status`, so a
  test tells a non-level from 0; plan 2's fixes, which `master`'s traces hold before this plan starts; plan 3's
  descriptors, ports and typed parameters, which the reference reads in one place, on plan 4's one element class; and
  plan 5's format (the saved pin order, the format fixes of its §1.2), which the reference's own reader (`PandaFile`)
  reads to flatten each IC from its definition, so it never reads an instance's internal elements, which plan 8's last
  step deletes, nor shares plan 5's decoder with plan 7's core. Plans 3 to 5 change no simulation behaviour, so the
  spec is written on the model the reference reads, directly before the core that changes the semantics (the plans'
  rules, §2).
- **Lands before:** plan 7, whose core implements the spec and is checked against the reference and the oracles; then
  plan 8, whose differential compares the exports with plan 7's core, which runs in lockstep with the reference; and
  plan 9, which offers temporal mode once the exact oracle with delays agrees with the reference.
- **Branch and ledger:** `05-semantics`, from `04-ics-and-format` at `36433e9da` (plan 5's final record; the branch was
  first cut from `85c69ada8` and rebased when plan 5 was rewritten), in slices (the plans' rules, §1 and §3);
  `06-semantics`, from `05-ics-and-format`, once the stack is restructured (the rules' §5).
  `LEDGER_06_semantics.md` has a row for every step, check and open question below. Status lives there; this file says
  what and why.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing"; their
  first principle, ground truth first, is this plan's subject. This file states plan 6's own: the spec comes before the
  code that implements it; a rule changes in the spec first, then in the oracles and the reference (and, from plan 7,
  the core); and every trace a change moves is named by its cause. Its decisions are numbered P6.D1 on.

## 1. Where `master` stands

`master` simulates in `App/Simulation/Simulation.cpp`; each element computes itself (`updateLogic()`) from the state it
keeps (`ElementSimState`). A 1 ms timer ticks, and each tick:

- toggles each clock at most once, when more than its half period has passed since its reference, which then advances
  by exactly a half period; after a lag of more than five seconds a clock forces itself HIGH and restarts its phase
  (`Clock::updateClock()`, `resetClock()`), so a clock above 500 Hz falls behind and, at 1 kHz, resynchronises about
  every 10 s; a locked clock keeps its reference frozen and, once unlocked, pays its owed edges one per tick, or
  resynchronises if it was locked for more than five seconds;
- lets the input elements publish, and skips the rest when the circuit is at a fixed point and no source changed;
- has the latches and flip-flops, across the IC hierarchy, stage their outputs, so the logic between them reads the
  state before the tick, and commit them together after the pass;
- runs the elements once in the order of the priority walk (`App/Core/Priorities.h`), or, when the circuit has
  feedback, up to `kMaxSettleIterations` (10) passes, warning "feedback circuit did not converge" when the last still
  changes;
- after a commit that changed memory, settles the elements other than memory again, in one pass or up to 10.

What that engine does, which the spec changes:

- **Power-on.** Every output starts at its port's default, Unknown read as Inactive, so a gate-built latch starts from
  levels its inputs do not give it. Clocks start HIGH, shifted by their phase. The first update after a structural
  edit rebuilds and starts every clock HIGH again, so a flip-flop whose last clock was low sees an edge (plan 2 fixes
  the rebuild). The branch changed the combinational start to Unknown (P6.40, §3.4).
- **Non-levels.** An unconnected input reads its port's default, and an input that more than one wire reaches reads
  Error. Gates fold Unknown and Error with closed forms that rank Error above Unknown (`StatusOps`: the AND of Unknown
  and Error is Error), and an unconnected input whose default is Unknown makes every output Unknown. Memory and the LED
  make every output Unknown when an input is not a level, by writing the published outputs directly (`ElementSimState::updateInputs()`): inside a flip-flop's staging window, elements later in the tick read
  that Unknown, and the commit then restores the staged value. A Mux, a Demux, a truth table and a Node (and the IC boundary) fold
non-levels themselves instead: a Mux passes an Unknown or Error select through as its output, a Demux writes the
select's value to every output, and a truth table writes its first non-level input's value to every output, so an Error
stays Error. So the engine contradicts itself: an SR flip-flop with S
  and R open gives Q Unknown when `updateLogic()` is called directly, and holds 0 in the running simulation. Plan 2
  makes an open S, R or T read Inactive, which removes that example; read on `master`, the same path runs for any input
  that is not a level.
- **Races.** Independent changes in one tick are applied in the engine's evaluation order, so that order decides a
  race between them, a gate-built latch released from both sides at once included, and a ring oscillator's passes
  never agree.
- **Rounds.** Gate-built loops publish during the pass, not after the round (§2.5, §2.15). On this branch the engine
  still does this: the round barrier and §2.7's ternary loop settle are not built, and the stack memory's generate-mode
  failure is the visible result (§3.3, P6.30b).
- **Wireless.** `connectWirelessElements()` points an Rx at its Tx's driver even when a wire also reaches the Rx, and
  `TestSimulation::testWirelessOverridesPhysicalWire` pins it. The editor refuses a new wire into an Rx node ("This
  element receives wirelessly — no input wire needed."), so such a net comes from elsewhere, a file for one.
- **IC boundaries.** Each instance builds its internal elements, and the loader gives each boundary pin, as default
  and as status, a copy of the status the inner input element's port had at load (`ICLoader`), a clock's pin required:
  an unconnected pin reads whatever that status was, and plan 1's scene goldens hold a connected clock pin's default as
  Error.
- **Time.** One mode: clocks on wall time and no propagation delays.

## 2. The rules, as they stand

The rules the branch arrived at after two corrections and the four-state rulings of 2026-11-03, stated here as plan 6
states them; it re-examines each against its oracles (§4) before the spec states it. They hold in both modes: functional
mode is the same rules with every delay zero and the clocks on wall time.

### 2.0 One algebra (P6.D22, decided 2026-11-03; the tag rule and the warnings ruled, §7)

Every node computes one function of its four-valued inputs, read both ways (§2.3). The gate tables, IEEE 1164's
(AND, OR, NOT, XOR) and Kleene's strong three-valued logic are this function; Eichelberger's ternary simulation, which
§2.7 uses, is its loop form. The standards that decide clock edges disagree (VHDL's `rising_edge` needs the previous
level to be 0, so an X-to-1 clock is no edge; Verilog's `posedge` includes 0-to-X and X-to-1), so the spec states no
one of them: it applies the same reading to edges and to sampling. Its parts:

- **Values.** The three values of §2.1 and a tag. An Unknown carries the tag Error when its cause is a driver conflict
  (P6.28, decided 2026-11-03: Error is a tag, not a fourth value of the algebra). Wherever the spec says Error, it means
  an Unknown carrying the tag. The exporters and the colours read the tag. A result carries the tag only as §7 rules
  (P6.36, decided). A change between Unknown and Error changes the tag only: its readers recompute, and it is no edge,
  no sample, no race and no pulse (P6.28a, decided 2026-11-09).
- **Functions.** Every kernel and memory sample outputs the value that every completion of its Unknown inputs (tagged
  or not) agrees on; where they disagree, the result is Unknown, tagged as §7 sets (§2.3). No input is special: an
  unconnected input reads its port's default. The gates' closed forms (a dominating level, parity) are the same
  function. This replaces the clause of §2.2 that an unconnected Unknown default outputs Unknown. The tag is decided by
  the inputs only: a reading that is out of domain is Unknown with no tag of its own, so where a tagged input alone
  decides between it and a level, the result carries the tag (P6.36a, decided 2026-11-09).
- **A hidden conflict warns (W1, P6.D28).** Where a tagged input decides a node and a plain Unknown decides it too, so
  the result drops the tag, a warning names the node: raised as the simulation runs, in both modes, once per node per
  build.
- **Events and sampling.** A clock edge is read like an input: a flip-flop samples in each reading in which its clock
  rises, and where the samples disagree on the stored value, it stores Unknown. A clock that goes Unknown then Active
  is one such case (confirmed 2026-11-09, P6.D31), as is data that changes in the edge's round (§2.6, the same rule),
  including data that goes from a level to Unknown and an edge that is only possible (P6.30e, P6.30f). Decided (P6.30, 2026-11-03): the
  round case is Unknown where the old and new data differ. Master samples the old data there; that is the change the
  spec makes, and CLAUDE.md's "no setup/hold constraints" line changes with it. In temporal mode "the edge's round" is
  the instant of an exact coincidence of arrival times, so the rule detects exact coincidence only; a near miss within a
  delay is accepted, as a zero-setup model accepts it (no setup window is modelled, P6.35).
- **Out of domain.** An input combination that the element's definition leaves undefined outputs Unknown: a JK or a T
  flip-flop toggled from Q = ~Q = 1 (P6.29a), a flip-flop with S = R = 1, a select that addresses no input. A latch's S = R = 1 is defined by its gate
  network (both outputs 0), so it is not out of domain.
- **Primitives and gate constructions.** A primitive's table is its specification, as in the textbooks and datasheets:
  its forbidden rows (an SR flip-flop with S = R = 1, a JK from Q = ~Q = 1 reached by a preset and a clear) output
  Unknown by declaration, not by any construction. Each primitive is checked against a gate-level construction on every
  valid row, one input changing at a time, by the reference; a construction is not required to agree on a forbidden
  row, and a student's build may differ there. Ruling 2 (P6.29) settled this way on 2026-11-03. The comparison is of
  settled values: after each instant, not the timing of a publication (a construction's delay differs from its
  primitive's, plan 7 §2.2) and not a transient a construction shows during a valid change.
- **No blanket overrides.** No node fails as a whole because an input is Unknown or Error. The failed-input path of
  `shouldFail` and the memory freeze on Unknown have gone (P6.32, `506c9cda7`): a memory node reads its inputs as every
  other node does.

### 2.1 Values and time

- Three values and a tag, one byte each in storage: Inactive, Active and Unknown, where an Unknown may carry the tag
  Error (§2.0). In their order Unknown is below the two levels (the flat order): an input lowered to Unknown may lower
  an output to Unknown, never move it to another value. A tag changes no order.
- Time is simulated nanoseconds in temporal mode. In functional mode every delay is zero, and the clocks and the user's
  changes run on wall time. An instant is one time, settled in rounds.

### 2.2 Wiring

- One node per element that computes: logic, memory, sources and clocks. A junction, an IC pin and a wireless Tx or Rx
  alias the slot that drives them, inside loops too, and cost no time; ICs are flattened into their nodes.
- An input nothing drives reads its port's default, and a combinational node reads that default as §2.3 reads any
  input, so a dominating level decides the gate (P6.D22). A loop of aliases with no node in it reads Unknown.
- A required input left unconnected warns once per build, when the circuit is built (W2, P6.D28); an optional input
  does not.
- A net with more than one driver reads Error and warns once: two wires into an input, a label on more than one Tx in
  a scope, or an Rx that a wire also reaches.
- Wireless labels resolve once per scope (the top level and each IC instance), after the IC boundaries are mapped: an
  Rx reads its scope's Tx's driver. A Tx or an Rx with an empty label is on no channel; an Rx with no Tx in its scope
  reads Unknown and warns (W3, P6.4b, decided 2026-11-09).
- A node with outputs has at most 11 inputs (a Mux's 8 data and 3 select lines) and a memory node at most 5, which
  bounds a node's readings at 2^11; plan 7's builder asserts both.

### 2.3 What each node computes

- Every kernel and every memory sample reads an Unknown or Error input both as Inactive and as Active, and outputs what
  every reading agrees on; where the readings disagree, the result is Unknown, tagged as §2.0 and §7 set (IEEE 1164
  ranks Unknown first). Mux, Demux, truth tables and memory samples read both ways explicitly;
  the gates keep closed forms (a dominating value, parity) that give the same result.
- So every kernel is monotone in the flat order, with one exception the edge rule makes: a flip-flop's clock kept at
  Unknown has no edge.
- A flip-flop stores on a rising edge, its clock having gone from Inactive to Active since it last sampled; a clock
  that kept its value since then, Unknown both times included, does not rise. ~Preset and ~Clear are active low and
  override; latches are level-sensitive. So a falling clock with Unknown data holds; an asserted ~Preset sets Q
  whatever the data; a JK flip-flop with J Unknown, K low and Q high stays high; and one cause taking a clock from
  Active to Unknown makes no edge, since no reading of it rises.

### 2.4 Power-on

- Sources at their levels, clocks at the level their phase gives at time 0 (§2.11), memory at its power-on state (Q
  low, ~Q high), and combinational outputs Unknown until their inputs decide them (P6.40: kept as the rule, against the
  settle-friendly start the code used; §3.4). A reset source is Active through the power-on instant (§2.13).
- A node whose outputs change with no changing input, as at power-on, is the cause of that change.
- The power-on settle cannot oscillate: a monotone gate changes at most once from Unknown.

### 2.5 Rounds read by cause

- A change's cause is the node that made it, and changes with different causes happen in any order. An instant runs
  rounds: the publications due apply, each changed slot with its publisher as its cause; the combinational nodes that
  read a change run in topological order; the memory nodes whose inputs changed sample, once their round's logic has
  settled; the zero-delay loops settle; memory nodes and loops publish after the round, which starts the next; and the
  instant ends when a round publishes nothing.
- A node whose changing inputs follow several causes is read over every order of them. Where every order takes its
  output once from the old value to the new one, that is an event of its own; where every order keeps it, it does not
  change; otherwise (a third value, or the old value after the new) it may pulse. A node also may pulse if, in some set
  of the events, the levels of its pulsing inputs, or of a divergent input that did not change (§2.8), change its
  output.
- All memory nodes read before any publishes, so a shift register shifts by one per edge, and a ripple counter ripples
  within one instant, a stage per round.
- Nothing is canonicalised. The topological order only orders evaluation within a round, and nothing observable
  depends on it or on where an element sits on the canvas; a ring oscillator or a raced latch reads Unknown because its
  phase or its outcome is.

### 2.6 Memory

- A memory node stores what every order of its input changes in the round agrees on, Unknown where they disagree, an
  input that may pulse taking every value at every step, after the last event too; a clock that may pulse has not kept
  its value.
- So a flip-flop whose data changes in its edge's round stores Unknown where the old and the new data differ, and so
  does a latch closing as its data changes. A preset or clear released at an edge stores Unknown where the data sampled
  differs from the level the override held, and both released together store Unknown, at an edge or not (§3.5, K7); an
  SR latch released from S = R = 1 on both sides at once is the same case (P6.30g). The flip-flops and the
  latch's closing case are built (P6.30, P6.30a); the preset and clear case is not (P6.30d), nor are the possible edge
  and the data going to Unknown (P6.30e, P6.30f).
- A fresh memory node, new at power-on or at a rebuild, samples once a round publishes nothing, its last control levels
  taken from its inputs: preset, clear and an enabled latch apply, and nothing fabricates an edge.

### 2.7 Zero-delay loops

- A zero-delay loop, a set of combinational nodes that read each other, settles by ternary iteration: Eichelberger's
  algorithm A (the changing inputs read Unknown, iterated to a fixed point) then B (their new values) after each event,
  an input that may pulse taking every value at every step, and B with the pulses' actual values once every event has
  happened.
- Every order of the events is followed: up to five events by enumerating the orders, past five by a search over
  subsets of the events that keeps the distinct states each reaches, within a work limit of 2^18 member evaluations,
  named apart from the round budget (its value is provisional, P6.24). Past that limit, the orders again with A alone
  between events, within a limit of its own; past that, or past four inputs that move at will (3^4 combinations), a
  fallback in which every changed input reads Unknown in A, and what A makes Unknown pulses. Each settle past the work
  limit is counted.
- A zero-delay ternary loop cannot oscillate: a ring that cannot settle settles at Unknown. A loop through delayed nodes
  is not zero-delay: it runs in time, and it can oscillate there. An Unknown ring stays Unknown in either mode, since
  NOT of Unknown is Unknown.
- The engine does not follow this yet. Its loops settle by sweeps, so a raced latch takes one of two values, the one its
  sweep order picks (§3.3, N2 to N4). The engine fix is derived from the reference's rounds and loops once they exist
  (P6.D30, §3.6 R3); the narrow fix of P6.D29 is not built as designed.

### 2.8 Pulses and divergent Unknowns

- A loop, and a memory node without delay, follow each order's path of every output. An output that some order moves
  twice, or moves while the merge keeps its published Unknown, publishes as a pulse after the round; a delay swallows
  a pulse, as it does a gate's.
- A pulse moves at will at every step, after the last event too, and memory and loops take every value of a pulsing
  input.
- An Unknown merged within an instant from orders, branches or runs that disagree is divergent: it stands for one value
  per order until the instant ends. Loops set it (every new Unknown, since ternary iteration does not tell a race from
  an Unknown input), and so do memory nodes, gates (an Unknown output that some level of their divergent inputs makes a
  level) and the temporal tie merge (§2.10). Memory and loops take each of its values for a whole branch, and gates
  read a divergent input that did not change at each of its levels. An output that stays Unknown while its divergent
  mark turns on or off moved in some order, so it publishes as a pulse. A delayed publication lands in a later instant
  as a plain value.
- An event is a change between the values (a level to the other, or a level to or from Unknown), as in Verilog, where a
  net that stays `x` has no edge: a slot that stays Unknown while its inputs change wakes nothing for its levels, and
  from one instant to the next an Unknown is a value. A change of the tag alone wakes its readers for their tags, and is
  no event (§2.0, P6.28a).

### 2.9 Trips and the budget

- When an instant's rounds repeat a state (memory clocking itself), the memory nodes that cycled store Unknown, and the
  user is warned once ("oscillation"). The state includes the pulses the round's publications made, and a memory node
  that published a pulse counts as cycled. A round that repeats an earlier state does not read its pulses again, and a
  pulse that changed its slot's value becomes that change, an event of its publisher.
- A budget of 1,000 rounds stops an instant, with a warning of its own.
- A trip never makes memory sample a cone that has not settled.
- No fixture, example or IC component reaches the budget or trips unless it is meant to, so a budget set too small
  shows in the suite.

### 2.10 Delays and ties

- A node with a delay evaluates at its inputs' new values and schedules its result at `t + d`, superseding any
  publication it has pending (inertial delay). A loop with a delay in it runs in simulated time and may oscillate,
  which is behaviour, not a trip.
- A delayed node whose publication falls due in an instant's first round, at the time one of its inputs changes from
  another cause, publishes the merge of its old value and the due one (Unknown, or a pulse where the old value was
  Unknown), and its readers run again; a tie that the first round's pass finds undoes the pass, which runs again from
  the round's start with the merge.
- A covering rule (P6.25): a memory node whose clock reaches Unknown through a divergent Unknown, one level in each
  order, may have seen an edge, so it stores Unknown rather than holding. The rule that a clock taken from a level to
  Unknown by one cause holds stays for an Unknown that is no level. The exact oracle with delays showed the rule is
  needed (§4.10).

### 2.11 Clocks

- A clock's delay d, a fraction of its period P from -1 to 1, is a phase (P6.D36): the clock is HIGH at time t when
  `(t - d · P) mod P < P / 2`, the undelayed waveform (HIGH for the first half of each period from time 0) shifted later
  by d periods. So d and d ± 1 are one waveform, and ±0.5 is the inverted clock. It powers on at that waveform's level
  at time 0, and its edges are the waveform's changes after time 0; a change at exactly time 0 is the power-on instant,
  no edge (§2.4, §2.6). A file and the MCP keep the value they set; the editor, whose range is ±0.5, shows a value
  beyond it reduced into that range.
- Functional mode, on wall time: an edge once more than a half period has passed since the clock's reference, the start
  of its current half period (at power-on, the latest of the times `d · P + k · half period` at or before time 0),
  which then advances by exactly a half period, so drift does not skew the frequency; a tick runs every edge due since
  the last one, each at its time (§2.12).
- Temporal mode: a clock's edges are events at `d · P + k · half period` of simulated time, for each integer k that puts
  one after time 0; the speed only maps simulated time to wall time, so it changes nothing a clock does.
- A locked clock stops. Unlocked, it shows the level its schedule gives, the missed edges dropped, not replayed: at the
  rebuild that unlocks it, the grid edges since its stored reference are counted, the reference advances by that many
  half periods, and the output flips if the count is odd. It then matches a never-locked clock at every later tick,
  with no state of its own while locked.
- A settle holds the temporal clocks for the simulated time it took, a locked one like the others: a lock changes what
  a clock shows, not where its edges fall.

### 2.12 Ticks and settles

- A functional tick runs everything due since the last tick in time order, each distinct time an instant of its own:
  each clock edge at its due time and each user change at the time it was made. A temporal tick runs the user's changes
  first, as an instant of their own, then drains a window of simulated time; a temporal start with no change due runs
  no instant of its own. Both check one wall-time deadline between instants: a tick cut by it stops time at the next
  instant due and the next tick goes on from there, so what remains runs later, in the same order, and nothing a tick
  shows is invented.
- A timed change waits for its time; an untimed one is seeded at the start of the tick that sees it, so the runner
  stamps each user change with the time it was made. A parameter or structural edit takes effect at the next tick's
  first instant. Only the changed sources are seeded (every input after a rebuild), a source seeded back to its
  published level drops the publication it had pending, and a tick with nothing due does nothing.
- A settle runs instants while one is due, each at the earliest time something is due, within a budget of instants;
  it seeds no clock and holds the temporal clocks (§2.11).

### 2.13 ICs and the reset source

- An unconnected IC input reads the level that the input element it stands for has inside the IC (a switch's, a
  button's or a rotary's); a clock pin, which is required, reads Unknown.
- A reset source is Active through the power-on instant in functional mode, released at time 1 (the second tick, or a
  settle that runs the power-on instant), and for its width in temporal mode (1,000 ns by default), its release an
  instant of its own. A reset that survives a rebuild keeps its state; one a rebuild adds reads Inactive at once. Plan
  7 lands its element type, and with it the reference's reading of it (P6.27).

### 2.14 Rebuilds, mode switches and snapshots

- A rebuild keeps the outputs and memory state of the nodes that survive it, and fabricates no edge. A node whose
  element keeps its id and output count keeps its published outputs whatever its inputs did, so an edit that changes no
  output changes none (an And that loses an input keeps its value). A memory node also keeps its stored state, last
  control levels and clock phase when its kind and port counts are unchanged, and otherwise starts fresh (Q low, its
  control levels from the published inputs). A new combinational node starts at its result against the published
  values, not at its power-on Unknown. A new element, or one morphed to another type, is a new node; loading a file is
  power-on.
- An IC's nodes survive a rebuild when the IC keeps the definitions it was built from, each node placed by its
  top-level element and its index path through the ICs nested in it.
- A switch between functional and temporal mode keeps every value, Unknown included, and seeds nothing.
- A snapshot holds the run's state with its publications in flight, so a sweep resumes a live run exactly.

### 2.15 What the model promises, and what it does not

The direct changes of one tick's causes happen together in the first round, in any order among themselves, and memory
nodes and loops respond after the round. So a cause that reaches a memory node or a loop through another memory node or
loop comes after the direct ones: the round barrier. The alternative, each cause settling fully before the next in some
order, would read Unknown wherever a change through memory could arrive first; it needs a different engine, assumes any
skew between inputs, and makes a ripple stage that reads a switch changing in the clock's tick read Unknown in every
BeWavedDolphin waveform. Several causes in one tick come from a waveform column, a clock edge with a switch, or a
script, all meaning "these change together"; two hand toggles never share a 1 ms tick.

So the hazard rule is scoped: independent changes that meet in one round read Unknown where they reach memory or a
loop; outside a zero-delay loop, a hazard that only some delays produce (one change reaching a gate by two paths) does
not pulse; inside one, ternary iteration reads it Unknown where it can latch.

The price is Unknown where every order agrees: on the branch, 306 of 4,540 memory outputs (6.7%) of a random acyclic
draw, against 136 (3.0%) under the rules before the pulse model's correction, and 267 values at 26 steps of the
shipped walks. 262 of those trace to one unit reading another's merge, which is the rounds' rule as written (87 gates
reading two or more disagreeing slots whose levels move together in every order, the slots they feed, and loop members
reading another unit's merge); five, at one step of the 8-bit stack pointer's walk, were classed with them without
being decoded (P6.17). Following A then B after each loop event had already removed 228 of 490 such values (102 of
them, in the NOR latches of the stack pointer and the stack memory interface). At the stack pointer's step 12 (70 of
them) all 362,880 orders agree; the other 32, at the stack memory's step 67, were checked against sampled orders only.

### 2.16 What the outputs show (P6.D37)

- An output element shows each value its inputs read: Unknown and Error each apart from 0 and from 1, for every
  colour and every custom picture, by a mark drawn over the picture, not by a hue alone (the LED's colours include the
  light gray and the red of the wires' Unknown and Error).
- An LED of two to four inputs, whose inputs pick one colour by their code, shows the code only when every input is a
  level; otherwise it shows Unknown, or Error when every input that is not a level is Error (the tag rule, §2.0). A
  segment display shows each segment by its own input's value. A sound output plays on Active only, and its picture
  shows Unknown and Error as an LED's does.
- An input with two drivers reads Error (§2.2), so its output shows Error. An unconnected input reads its port's
  default, as every input does (§2.2).

## 3. Why the rules are these

### 3.1 The first rules, measured

The first rules (delta cycles, every node starting from its ports' defaults) were measured on the traces of 104
circuits, on 2026-10-16:

- 21 of the 104 tripped, oscillated or stayed Unknown: every power-on trip, every temporal settle that failed, and two
  counters Unknown for good after an all-off power-on.
- A gate-built flip-flop raced at power-on: its closed latch's NORs both computed 1 from the ports' defaults, then both
  0. HDL simulators start signals at Unknown (VHDL and Verilog both), where NOR(0, X) stays X, and their oscillation is
  the answer to a simultaneous release from a defined state; a free-running ring never starts at Unknown either.
  Logisim and Digital break a latch's symmetry at random or by their settle order, and Digital adds a reset gate for a
  defined start, which `master` lacks (hence the reset source).
- Starting the combinational nodes at Unknown removed every power-on trip and oscillation without changing a
  component; six circuits then power on Unknown, and a free-running ring needs an enable.
- The trips after power-on were setup violations inside gate-built latches (a click and a clock edge in one tick), not
  races of one input; a tick that runs the user's changes before the clock edges has none (hence time-ordered ticks).
  The examples' temporal oscillation was the first JK's inner flip-flop: the functional glitch of a Not's start value
  became a loop under a 5 ns delay.
- A junction or an IC pin that cost a delta step let the drawing decide a race (hence aliases). A delta step also
  turned a static hazard into a pulse that a gate-built latch caught, where with the default delays in temporal mode
  the And never pulses, and zero-delay logic took the clock-to-output delay out of a gate-built flip-flop; rounds
  restore it.
- Inside a loop, ternary iteration gives the every-order answer and delta steps one order's, and a ternary loop cannot
  oscillate (102 circuits). Reading logic without feedback the ternary way too made counters race through, one change
  read as two; read by cause, the race-through went and every race between inputs stayed, and an event form equalled it
  in every slot of all 102 circuits. The rounds changed one shipped circuit (a gate-built register driving memory
  elements); memory storing what every order agrees on changed 17 under the walk, and none when one input changes at a
  time.
- Three kernels locked at Unknown under the new start, and Unknown met Error the wrong way round. Data changing at a
  flip-flop's edge got three answers from the core's parts; reading it both ways is the answer no implementation
  contradicts. A duplicate Tx label and an input reached by two wires were one fault under two rules; both read Error.
  A functional tick toggled each due clock at most once, so a clock above 500 Hz ran slow.
- Rules more pessimistic than these (ternary reading per instant; every element starting at Unknown) made counters and
  shift registers Unknown after their first edge.
- An earlier event-driven engine, on another branch, measured two more: at one time, evaluating and then publishing
  was not enough, since a flip-flop sampled a cone still rippling (an 8-bit program counter preset to 0xFF and clocked
  once latched 0x1C), so memory samples only after the combinational nodes have settled; and staging every node's
  result, not only memory's, was load-bearing: letting zero-delay gates publish in place, as `master` does, took its
  failures from 16 to 21.
- The review of `temporal-engine` measured the clocks: on wall time in temporal mode, a 1 kHz clock into a T
  flip-flop made 100 transitions at normal speed and none at 1 ns per tick, so the speed changed behaviour; and a mode
  switch reset the circuit, as did visiting another tab afterwards. It also found an oscillation trip that made
  flip-flops sample cones that had not settled, and publications at one instant applied one at a time, so canvas
  placement decided latch races in both modes.

Rejected: defining every power-on state instead (seven new asynchronous resets, every embedding circuit regenerated,
shipped circuits held in reset, and a user's gate-built latch still oscillating), and checking for trips only after
power-on, which fixes nothing. Every rule that yields more definite values breaks a symmetric latch's tie by order, by
ids or by chance; every rule that yields fewer reports Unknown where circuits work.

### 3.2 The pulse model, corrected

The rules of §2 are the second correction of the branch's pulse model. Before it, the core and the reference shared
three defects that the lockstep between them could not see: a pulse could rise only before any event, so a pulsing
clock missed edges that some order of the events gives; memory and loops read a pulsing input as Unknown at one step
instead of every value at every step; and an Unknown merged from orders that disagree was then read as one value, as
if every order had made it. Checks written apart from both found them:

- On 1,500 random acyclic circuits (3 or 4 switches, 3 to 6 gates, 1 or 2 memories), the every-order oracle found 158
  unsound outputs of 4,500; on a larger draw (4 or 5 switches, up to 10 gates with Xnor and two-output Demux, SR
  flip-flops), 200 of 4,540, and none after the correction. Each part of the fix was needed: without moving pulses
  after the last event, 68 unsound outputs came back; without reading pulses in every set of events, 80.
- The exact-rounds oracle found 94 unsound outputs in 1,500 random feedback circuits before the fix and none after
  (216 imprecise).
- Over the 102 shipped walks (12,144 steps, 2,419,104 slot values: the 73 IC components, 21 examples, 6 fixtures and 2
  perf circuits), the old rules contradicted every order of the step's changes at 6,522 values in 18 walks (17
  components and the `serialize` example). The corrected rules contradict none, proven at the 9,775 steps where every
  order runs; none was found at the 2,369 where 400 orders are sampled.
- The typical unsound case was a register's hold Mux (data, Q, and a select from the write enable through a Not): when
  data, clock and write enable change in one tick, the Mux's output pulses while the clock rises, and the old rules
  read that pulse at rest at the clock's event, storing a level where some order stores the other.
- The parts of the fix depend on each other: publishing a change as a pulse drops the cause an event keeps, so that
  part alone was worse than the old rules at three of four components (on the 8-bit CPU's program counter, where every
  order reads 24 values Unknown, it gave a level for each); it is sound only together with reading pulses in every set
  of events.
- A trace observes only outputs and embedded ICs, so two rule sets can differ in memory for steps before a trace shows
  it: in five components a storage flip-flop held a level that the outputs show only when a later read selects its
  register, up to eight steps later. Over 17 walks, up to each one's first changed trace step, 2,147 slot values
  differed, each a level under the old rules and Unknown under the corrected ones, never the other level. So rule
  changes are compared slot by slot, with every order checked over every slot, not by trace.
- Error values need the values' order. A sweep of the kernels found the old combiner non-monotone in stored state (a D
  latch with D 0 and its enable Error stored 0 from (0, U) and Error from (U, U)), and, in a chain order with Error
  below the levels, Mux and Demux shapes whose select passes their inputs non-monotone with an Error select; under
  §2.3's rule both are gone, and only the kept clock's pairs remain in the flat order.
- Turning the corrected rules from flags into code, in the core and the reference, found five more defects, each a test
  since: a loop settle with branched inputs followed its sets with no work limit up to five events, so a loop with
  several pulses could stall the instant (each branch settle is now bounded by states reached × value combinations ×
  members against the 2^18 limit, counted the same way in core and reference); a tie merge found in the first round's
  pass woke readers that had already run, which re-ran with the slot's old value set to their first result and could
  not take the change back (the pass is now undone and run again from the round's start); a tie merge's pulse was
  missing from the repeated-state key; a rebuild dropped the staged pulse marks of surviving nodes; and a re-staged node
  could keep a stale pulse mark.

What these checks did not reach is plan 6's to build (P6.D20): loop settles that start from or read an Unknown (no
exhaustive check over the levels an Unknown stands for: 38,338 one-event settles in the walks start from or read one,
against 42,993 checked exact, and 254 more were too big to check); temporal mode (no exact oracle with delays existed,
and the delayed every-order oracle's last three unsound circuits were explained on paper only); steps where more than
seven inputs change (only sampled); random circuits with ICs; the five Unknowns the corrected rules add at one step of
the 8-bit stack pointer's walk, classed with a known group rather than each traced to its cause; and loops larger or
more numerous than the shipped ones, timed at the work limit. The every-step sweep and the per-event loop check ran on
a build with each rule behind a flag, which equals the committed code on the shipped walks only; plan 6's oracles run
on the reference itself.

### 3.3 Ruling 3 and the stack memory's generate-mode failure (P6.30b)

**Question.** Ruling 3 (P6.30) makes `level6_stack_memory_interface` read Unknown at checked steps in SystemVerilog
generate mode (`testSystemVerilogExportStackMemoryInterface`: 226 "not a level" from `TestUtils.cpp`'s differential
vectors, then a sequential mismatch in `TestSystemVerilogExport.cpp`). Is the ruling wrong for this circuit, the
expectation wrong, or the engine's round structure wrong?

**Answer.** The engine's round structure, for loops. Ruling 3 is correct for direct changes. The stack's Unknowns come
from gate-built flip-flops (zero-delay loops, group Gate) whose outputs change during the pass, so the RAM's write
select changes "in the edge's round". §2.5 and §2.15 publish loops after the round, so no Unknown is due there. The SV
expectation agrees with the rule-off engine and with iverilog, but it is the engine's own output, so it cannot decide
the question (C2).

**Status: open.** Generate mode (`GENERATE_EXPECTED_SYSTEMVERILOG=1`) fails `StackMemoryInterface`: 91 of 92 classes
pass. The normal run and the compare mode pass (3 of 3). The stack's test fails until a fix lands; the interim is
recorded as failing, not hidden (§7).

**Findings (2026-11-03).**

- *F1. The SV expectation is not an independent oracle.* `TestUtils::generateDifferentialVectors` takes its expected
  outputs from the engine (`sim->update()`, then `inputStatus(led)`), so a non-level engine output fails before any SV
  comparison. iverilog is order-sensitive on these races: a clock through a double inverter gives the pre-edge value
  and the same clock through a ternary the post-edge one. The stack's flip-flops are zero-delay `always @(*)` NOR loops,
  so the iverilog result is one legal scheduling, not a defined value.
- *F2. The failing firings are all loop-driven.* Of 44 ruling-3 firings in the stack's SV run, each is a RAM bit's D
  flip-flop whose D input is a 3-input mux (hold from the cell's own Q, write data from a boundary Node, select from an
  AND). The AND takes an IC output (type 22: `AddrDecoder`, `level2_decoder_3to8` inside `level4_ram_8x1`, whose
  address ports take the stack pointer) and a boundary Node. The SV test changes data only while the clock is low
  (`TestUtils.cpp`, `randomStep`), so the changing select, not the data, makes D differ in the edge's round. The engine
  publishes the IC's outputs during the pass; under the spec the RAM sees the old select and D does not change in the
  round.
- *F3. The stack's trace golden changes are mostly the same artifact.* `level6_stack_memory_interface.txt` has 64
  Unknowns before ruling 3, 1,008 at HEAD, 89 rows changed. Under the phased variant (F5) it equals the pre-ruling
  golden exactly, so no ruling-3 Unknown reaches the stack's outputs.
- *F4. Classification of the 16 goldens the ruling-3 commits changed.* Against pre-ruling (P), HEAD (H) and the
  phased variant (V):

  | Golden | Rows changed by ruling 3 | Rows left under V | Reading |
  |---|---|---|---|
  | level4_ram_4x1, level4_ram_8x1, level5_register_file_4x4, level5_register_file_8x8, level6_ram_8x8, level6_register_8bit, level6_register_file_8x8, level6_stack_memory_interface, level7_instruction_memory_interface, level7_instruction_register_8bit, level9_register_file_32x16 (11 files) | 4 to 109 | 0 | Loop-timing artifact: V equals P. |
  | elements.txt | 39 | 0 (V = H) | Direct change: each walk pattern changes clock and data in one step (legitimate under §2.6). |
  | level3_register_1bit | 19 | 4 | Direct change: a switch changed in tick 77 (the flip-flop's D mux reads it directly and through a Not). |
  | level5_program_counter_4bit | 1 | 1 | Direct under V (tick 73). The firing is inside `level4_bus_mux_4bit`, whose internal ids are -1. |
  | level6_program_counter_8bit_arithmetic | 25 | 7 | Direct under V (ticks 31 and 63): top-level switches changed in both ticks. |
  | level7_cpu_program_counter_8bit | 21 | 1 | Direct under V (ticks 22, 77, 107). |

  Three more goldens (level4 RAM 4x1 and 8x1, level7 instruction register) have seven firings with no visible change
  under V. Six are on a rising edge with ~Clear asserted, which overrides the sample, so no Unknown is stored. One (RAM
  8x1, step 84) stores Unknown in word 1 at step 84, overwritten at step 88, with no traced output showing it (the
  still-open pass below explains it as a stale sample).
- *F5. The phased variant is not a fix.* Each round there evaluates the direct elements with the loops frozen, then
  settles the loops in sequence, repeated. The stack passes generate mode, but 20 trace goldens change, among them the
  D flip-flop and the SR latch, which settle to the complementary state, and uninitialised RAM and register outputs,
  which read 0 where the golden has Unknown. The settle order picks the latch state and the power-up value. The first
  variant (Jacobi, all loops committed at once) oscillates on the SR latch and the D flip-flop ("did not converge").
- *Correction.* An earlier claim that loop timing (P6.6, P6.7) would fix the stack's test was wrong on one point: those
  rows are reference-simulator rows, and the stack test runs the application's engine. The fix has to be in the engine,
  or the test's expectation changes, which C1 rejects.

**Challenges (2026-11-03).**

| # | Claim | Challenge | Outcome |
|---|---|---|---|
| C1 | The expectation is wrong; change it | It may encode a correct answer | Refuted: the expectation is spec-consistent. Changing it would encode the artifact. |
| C2 | The SV golden is an independent oracle | It is generated from the engine | Refuted: it is the engine's output, and iverilog's result depends on expression form. |
| C3 | Ruling 3 is wrong | It may be wrong for loops and direct changes alike | Partly refuted: correct for direct changes; wrong for loop-driven changes under the current engine. |
| C4 | Loop timing is the only cause | Other causes may exist | Supported for the stack: rule-off passes; the phased variant removes every stack firing. |
| C5 | Ordering alone (a registered-output-aware sort) fixes it | A sort change may remove the feedback | Refuted: 25 feedback nodes before and after; the failure is unchanged (`p530-regout-prototype.patch`, gone). |
| C6 | The phased variant is a candidate fix | It may leave other goldens alone | Refuted: 20 goldens change; it needs §2.7 first. |
| C7 | A flip-flop-only deferral suffices | The select comes from an IC output, not a flip-flop | Inferred, not tested: a narrowing to flip-flop slave outputs would miss an IC output. |

**Stale sample (P6.30c), found in the still-open pass.** At step 84 the RAM's word 1 holds Unknown: its flip-flop's last
evaluation of step 83 happened before the memory commit and the post-edge settle, while its hold input still read
Unknown, because an async clear at 83 changed the hold path after that evaluation. The rising clock then samples the
stale value. The same happens to the level3 register at step 77 (HEAD golden `77: U U`). The spec (§2.5: pre-edge data)
gives 0. A refresh of the sample after the settle fixes these rows and nothing else in the stack (§3.3 validation,
P6.30c), so it is a second defect, not the stack's cause (Y4).

**Validation passes.** Each claim was re-checked by measurement, with probes reverted after each pass.

Pass 2 (V1 to V8, 2026-11-03), the answer's claims:

| # | Claim | Result |
|---|---|---|
| V1 | The stack's Unknowns are loop timing | Verified: under the phased variant the stack trace has 120 steps, 0 ruling-3 firings, and equals the pre-ruling golden. |
| V2 | The register's firing (tick 77) is direct | Verified: the clock and the data switch both change in step 77; an earlier filter had hidden the clock. |
| V3 | The program-counter, CPU and instruction-register firings are direct | Verified: each firing's clock Node is an IC boundary whose outward port reaches a top-level switch that changed in the firing step. |
| V4 | The three RAM and register firings with no visible change are explained | Verified for six (clear asserted); the seventh is corrected in the still-open pass. |
| V5 | The SV expectation is spec-consistent | Carried forward: rule-off and iverilog agree on pre-edge sampling; not re-run. |
| V6 | The spec wording quoted | Verified against §2.5 and §2.15. |
| V7 | The golden counts | Verified by re-count: artifact range 4 to 109; elements 39; four unclassified (4, 1, 7, 1). |
| V8 | `AddrDecoder` is the select's IC | Verified at runtime: each of the 61 HEAD firings reaches `level2_decoder_3to8.panda` (IC type 22). |

Pass 3 (X1 to X8, 2026-11-03), the proposed fix (the phased rounds with A-then-B for direct changes):

| # | Claim | Result |
|---|---|---|
| X1 | HEAD's generate failure is 226 non-levels | Verified: 226 "not a level" (`TestUtils.cpp:560`), then the sequential mismatch; compare mode passes. |
| X2 | The origin is a rising clock edge | Verified: the first non-level is at a rise; falls and data carry the stored Unknown. |
| X3 | Phase counts localise the cause to the data settle | Refuted as a localiser: the counts include stored values. |
| X4 | Several data switches changing in one settle cause the data-phase Unknowns | Refuted: serialising the switch changes leaves the counts unchanged (88, 69, 69). |
| X5 | A-then-B on the direct changes, within the phased rounds, fixes it | Refuted as a fix: 133 non-levels against 226. Halved, not removed. |
| X6 | The A-then-B prototype leaves the other goldens alone | Refuted: 22 goldens fail. |
| X7 | A-then-B makes gate-built flip-flops read Unknown on clean edges | Refuted for those steps: clean rises, a clean fall and the others give levels; the only Unknown is a three-switch tick. |
| X8 | The remaining rising-edge Unknowns come from a memory re-evaluated in each round | Not established: not probed. |

What pass 3 establishes: the root is in the rising-edge tick (X2). The loop-timing family moves the stack's Unknown,
but the family as prototyped does not remove it (X5). The partial prototype is not a fix: A-then-B is not applied to
memory-driven changes in the post-edge settle, the loops' per-order enumeration of §2.7 is absent, the memory sample is
not once per round (§2.5), and the cause of the rise's remaining Unknowns is not identified. The spec's round structure
is still the most proper target, but its values on multi-event ticks cannot be decided without the reference (P6.6),
so the fix is not validated in plan 6.

P6.30c, the sample refresh (2026-11-04), proposed as every edge-triggered memory kind taking its settled data as its
data history at the instant's end, its clock history left to its own evaluations:

| # | Claim | Result |
|---|---|---|
| Y1 | The stale sample exists at HEAD | Verified (the register at step 77, RAM 8x1 word 1 at step 84). |
| Y2 | The refresh changes only the stale-sample rows, each from Unknown to a level | Verified: 16 rows in six goldens (register 4, RAM 4x1 2, RAM 8x1 1, PC 4-bit 1, PC arithmetic 7, CPU PC 1), each Unknown to a level. Each value against the spec is inferred from the mechanism, not checked by an oracle (P6.6 would). |
| Y3 | No other test class changes | Verified: only `TestSimulationTraceSnapshot` fails; the GUI classes pass when run directly. |
| Y4 | The refresh fixes P6.30b | Refuted: 226 non-levels remain. |
| Y5 | The refresh must run per round, not per instant | Equivalent on this suite; the per-round form is the rule as written. |
| Y6 | Only the data history is refreshed; the clock history must not be | Inconclusive: the suite has no ripple counter. By reasoning, refreshing the clock loses a ripple stage's edge; the §4.4 ripple test decides it. |
| Y7 | Including JK, SR and T changes nothing | Inconclusive: the same six goldens either way; hand-written per-kind tests are needed. |

The refresh is a real fix for a real defect, with the effect the mechanism predicts and no collateral in the suite. It
is not the P6.30b fix. Its form is the most proper one; its clock exclusion (Y6) and other kinds (Y7) need the §4.4
tests, each shown to fail with the rule undone, before it lands (P6.30c).

P6.30a, the latch close (2026-11-04), a DLatch keeping {last enable, last data} and `runMemory` taking `Sampling::Close`:

| # | Claim | Result |
|---|---|---|
| L1 | The defect exists at HEAD | Verified: the closing rows with changed data hold the old level; §2.6 says Unknown. |
| L2 | The fix changes only the closing rows with changed data | Verified: exactly four of 32 rows change (enable 1 to 0 with data changed, both held Q values). |
| L3 | The new unit test fails when the rule is undone | Verified: the mutant (`false &&` on the `Close` branch) fails the new test and `TestSequentialLogic::testDLatchBehavior`. |
| L4 | Two existing tests pin the old rule | Verified: both fail on the candidate and were updated (the sequential test now expects Unknown at that step). |
| L5 | The trace golden changes only where the rule applies | Verified in the golden: 49 entries, all level to Unknown (31 `10` to `UU`, 18 `01` to `UU`). Not verified: that each changed step is an enable fall with changed data in the walk. |
| L6 | No other class changes | Verified: 242 of 242 pass, including the seven GUI classes that were Not Run before. |
| L7 | A preset or clear released at an edge is covered too | Not established: the flip-flop path reads the preset and clear with no change check (P6.30d). |
| L8 | An Unknown enable is handled | Not established: covered by the readings enumeration in `readBothWays`, by inspection only. |

**The narrow fix (chosen 2026-11-04, not built).** The user chose, of the two options the validation below left open,
the narrow fix with the §2.7 ternary settle included, accepting that it overlaps P7.5 and P7.14. The other option was the
barrier alone. Its design, as analysed (not implemented):

- Each round sweeps the direct elements in order (memory included, staged), then settles the loops. A post-edge settle
  runs the same rounds with resettle, and memory does not re-run there.
- A loop settle takes as events the loop inputs whose driver outside the loops moved since the loops last settled. Each
  event is ordered with algorithm A (the driver reads Unknown, iterated to a fixed point) then B (its new value); every
  order of up to five events is followed, and the results merge: a member keeps a value every order gives, else Unknown.
- Past five events, a single fallback: every changed input reads Unknown in A, then its new value, counted where the
  settle is counted.
- A loop that does not settle within the sweep budget reads Unknown. Each loop keeps its inputs as the last settle left
  them, which the next settle's events are measured from.
- IC internals run the same settle inside the IC's own update and resettle.

Validation of this design (2026-11-04, probes only, no code changed):

| # | Claim | Result |
|---|---|---|
| N1 | The phased prototype is a round barrier with sequential loop settle | Verified: its loop settle is the sweep, not ternary. |
| N2 | The barrier alone gives spec-wrong values on a raced latch | Verified: `level1_sr_latch` step 3, HEAD 0 1, phased 1 0. The step releases a both-low NOR latch to 0 and 0 in one tick, which §2.5 reads Unknown. |
| N3 | The raced latch's value depends only on the sweep order | Verified: the first NOR in order gives (Q, ~Q) = (1, 0); the second first gives (0, 1). |
| N4 | HEAD's golden is itself a tie-break | Verified: HEAD's 0 1 is the second-first order. The spec value there is Unknown, so the golden encodes an order too. |
| N5 | Ternary A-then-B gives the spec's value on the same gates | Verified: Unknown on both outputs. |
| N6 | The earlier ternary prototype implements §2.7 | Refuted as evidence: its 22-golden result did not produce N5's Unknown on this row, and the cause was missing source and clock events (its flags were cleared before phase 2). The 22 goldens do not measure §2.7. |
| N7 | The narrow fix fixes the stack's generate test | Refuted for the probe (2026-11-04): `level6_stack_memory_interface` in generate mode reads 1,623 "not a level" (HEAD 226) and still fails the sequential testbench. The probe also changes 27 `TestSimulationTraceSnapshot` goldens, among them the level-1 D flip-flop (step 9: `U U` for `0 1`), the SR latch and the JK flip-flop, and `TestLevel1JKFlipFlop` fails 6 of 11. The probe is one order of events with simultaneous A-then-B, so it is weaker than §2.7; whether the step-9 Unknown is the spec's answer (a race) or a probe defect is not yet established. Probe in `/var/tmp/wiredpanda-scratch/n7-tree` (detached worktree, uncommitted; gone). |

What the pass establishes: the barrier alone publishes a race as one of two sweep orders, so it trades the stack's
failure for arbitrary goldens. The spec's value for a raced latch is Unknown, which needs the ternary settle, so the
narrow fix is larger than "loops publish after the round" and overlaps P7.5 and P7.14. HEAD's SR latch golden is itself
an order-dependent value (N4), so some of the 11 artifact goldens may change to Unknown under §2.7, which needs a
classification, not a regeneration.

**Known gaps of the narrow fix, to state before it is built.** No subset search past five events (§2.7 requires one, up
to 2^18 member evaluations), so five-plus-event settles take the fallback in §2.7 (the orders' A-alone tier is not
built either); pulses are not modelled (§2.8); a loop nested inside an IC is settled by that IC's own settle, not by the
top-level one; the fallback is counted in no counter yet.

**Decision state (2026-11-09, P6.D30).** The reference's rounds and loops come first (P6.6, P6.7), and the engine fix is
the one that matches them; the narrow fix as designed is not built (N7 refutes it as probed). N7's step-9 Unknown is the
spec's answer (§3.6, R3). Keeping HEAD and recording the failing test remains the interim until the fix lands.

Scratch patches and logs for these probes were in `/var/tmp/wiredpanda-scratch/`, and are all gone (checked
2026-12-21): `p530-sample-refresh-prototype.patch` (P6.30c), `p530-phased-round-prototype.patch`,
`p530-loop-deferral-prototype.patch`, `p530-regout-prototype.patch` (the variants of F5 and C5), and
`validate-p5300a-latch-close-candidate.patch`, `validate-p5308c-refresh-prototype-with-probes.patch` and
`validate-p5307b-ternary-ab-with-probes.patch` (the validations of P6.30a, P6.30c and N5 to N7).

### 3.4 The four-state audit (2026-11-03)

The audit checked the four-state value (`Status`: Unknown, Inactive, Active, Error; `App/Core/Enums.h`) and every place
the app computes with it against §2 (mainly §2.2, §2.3, §2.4 and §2.6). It read the operators and kernels, probed the
application's own engine (`master`, through `makeMasterTraceEngine`) on every four-value vector for the gates and on
hand-built circuits for the rest, and compared each with the reference (`Tests/Common/ReferenceKernels`). The probes were
throwaway and not committed; nothing in the app changed. Each finding's disposition is its ruling and its row.

| # | Finding | Code | Rule | Evidence | Disposition |
|---|---|---|---|---|---|
| F1 | Error outranks Unknown in the combiners (`StatusOps` folds) | `App/Core/StatusOps.h` | §2.3: Unknown first | An AND of an Unknown and an Error gives Error on `master`; the tests `TestStatusOps` pinned it | Ruling P6.36 (the tag rule); code `22b799047` (P6.32) |
| F2 | A default-Unknown input decides nothing; a wired Unknown and a default Unknown are treated differently | `ElementSimState.cpp` (`shouldFail`) | §2.2 vs §2.3 (the spec contradicted itself) | AND 2/3/4 inputs: 2, 18, 110 mismatches; OR the same; NAND 2: 2; NOR 3/4: 18, 110; XOR and XNOR 0; every mismatch has an Unknown input | Ruling P6.D22 (dominance); code `506c9cda7` (P6.32). `shouldFail` gone |
| F3 | Mux, demux and truth tables force their output to a select's or an input's status | `KernelLogic.cpp` (mux, demux, truth tables) | §2.3: read both ways | Swept with wired Unknown and wired Error: mux 3 to 6 inputs, 11 to 1,141 steps differ; demux 2 to 8 outputs, 3 to 210; truth tables 5 to 29 | Code `506c9cda7`; the kernels read both ways (checked in `KernelLogic.cpp`) |
| F4 | An Unknown preset or clear is ignored in the flip-flops | `KernelLogic.cpp` (`applyOverrides`) | §2.3: ~Preset and ~Clear override | Every step with an Unknown or Error preset or clear mismatched, in each flip-flop kind (D: 1,053 of 1,053 steps) | Code `506c9cda7`; the change check at an edge is P6.30d |
| F5 | Combinational outputs start Inactive, not Unknown | `ElementSimState.cpp` | §2.4 | The comment says the choice is deliberate, so gate loops can settle | Ruling P6.40 (keep Unknown); code `cf0938d5a` |
| F6 | A failed input sets every output to Unknown, whatever the cause | `ElementSimState.cpp` (`shouldFail`) | §2.0 no blanket overrides | An Error input outputs Unknown, not Error, on the combinational path; memory returned early (F7) | Code `506c9cda7` (per its message) |
| F7 | Memory keeps its outputs whenever an input is Unknown or Error | `KernelLogic.cpp` (the flip-flops and latches return early on `simUpdateInputs()`) | §2.3: read both ways | D flip-flop 15,605 of 21,216 four-valued steps differ; JK 81,363 of 112,398; SR latch 515 of 624; D latch 393 of 624. The outputs hold because a sequential element publishes its pre-tick staged values | Code `506c9cda7` (per its message) |
| F8 | A flip-flop whose clock is High at power-on loads a value no input gave | `DFlipFlop.cpp:53`, `TFlipFlop.cpp:53`, `JKFlipFlop.cpp:56`, `SRFlipFlop.cpp:55` (the power-on history) | §2.6: a fresh node fabricates no edge | D and T 8 of 625 configurations; JK 30 of 3,125; all 46 give `master` Q 1 and the rule Q 0 | Code `506c9cda7` (per its message); the check is P6.32a |
| F9 | A JK toggled from Q = ~Q = 1 swaps its outputs on `master` | `KernelLogic.cpp` (`jkFlipFlop`) | §2.0 out of domain: Unknown | Sample: J and K Active, clock rising, stored (1, 1): `master` `11`; complement `00`; 1 of 9,477 defined JK steps | Ruling P6.D22; code `506c9cda7`, checked in `jkFlipFlop` (out of domain gives Unknown) |
| F10 | An out-of-range select under an Error select | `KernelLogic.cpp` (mux, demux) | §2.0 out of domain, and the tag rule | Mux 4 inputs: 87 of 91 mismatches are `master` Error against the rule's Unknown | Ruling P6.D22 (out of domain: Unknown); the tag rule P6.36; code `506c9cda7`. The "rule" counts came before P6.36: an Error select that alone decides between an addressed input and none gives Error (P6.D32, §3.6 R5) |

Also settled by the same rulings, with no finding of their own: the SR flip-flop with S and R both Active (`master` gives
Q 1 and ~Q 1) is out of domain and gives Unknown (`srFlipFlop` in `KernelLogic.cpp` does so); the SR latch with both
Active is defined by its gate network (both outputs 0), which `master` also gives. The sampling readings the audit left
pending (a changed data input in the clock's round; a clock last sampled Unknown then Active) are decided by P6.30 and
§2.0 (P6.D22). The user's agreement to the single algebra, 2026-11-03, covers the second reading.

**Sweeps.** Each kind was swept over every combination of its inputs' kinds (a switch that changes, an unconnected default
Inactive, Active or Unknown, or two switches driving it, an Error) with the reference as control. Memory: 40 steps per
combination, the first being power-on, fixed-seed random levels, and no data change at an edge, which keeps the
changed-data case out of the sweep (that case is P6.30).

| Kind | Steps after power-on (defined) | Defined-input mismatches | Power-on mismatches | Four-valued mismatches |
|---|---|---|---|---|
| D flip-flop | 24,375 (3,159) | 0 | 8 of 625 | 15,605 of 21,216 |
| T flip-flop | 24,375 (3,159) | 0 | 8 of 625 | 15,605 of 21,216 |
| JK flip-flop | 121,875 (9,477) | 1 (F9) | 30 of 3,125 | 81,363 of 112,398 |
| SR flip-flop | 121,875 (9,477) | 0 | 0 of 3,125 | 81,363 of 112,398 |
| D latch | 975 (351) | 0 | 0 of 25 | 393 of 624 |
| SR latch | 975 (351) | 0 | 0 of 25 | 515 of 624 |

Routing (the same method, with a wired Unknown and a wired Error; the truth tables take random tables fixed by a seed):

| Kind | Steps (defined) | Defined-input mismatches | Four-valued mismatches |
|---|---|---|---|
| mux, 3 / 4 / 5 / 6 inputs | 64 / 256 / 1,024 / 4,096 (8 / 16 / 32 / 64) | 0 | 11 of 56 / 91 of 240 / 344 of 992 / 1,141 of 4,032 |
| demux, 2 / 3 / 4 / 8 outputs | 16 / 64 / 64 / 256 (4 / 8 / 8 / 16) | 0 | 3 of 12 / 32 of 56 / 40 of 56 / 210 of 240 |
| truth table, 2 in, 1 / 2 out | 16 (4) | 0 | 5 of 12 / 7 of 12 |
| truth table, 3 in, 1 / 2 out | 64 (8) | 0 | 19 of 56 / 29 of 56 |

The defined-input column is the control: where no input is Unknown or Error, `master` and the reference agree, apart from
F9. The four-valued column is F3, F7 and F10. An earlier run used an unconnected Unknown default, which makes every output
Unknown through F2, and inflated the mux 6 count to 908 of 4,032.

**Checked and agreeing.** Dominance and levels in every fold and `statusNot`, for Inactive and Active inputs and for
Inactive or Active dominating Unknown and Error in AND and OR. Two drivers on one input read Error on `master`, as §2.2
says (`ElementSimState.cpp:69`). Error-only vectors through the gates: 0 mismatches. The flip-flop edge rule and the kept
clock match the reference's stable-data cases. With defined inputs, D, T and SR flip-flops and both latches agree with
the reference on every step after power-on; JK agrees except F9; mux, demux and truth tables agree everywhere. Exporters:
`DolphinExporter.cpp:88-89` writes Unknown as `x` and Error as `E`; `WaveformSimulator.cpp:52-53` restores four-state
values. Presentation: `PicturePresenters.cpp:337-340` and `Connection.cpp:232-235` colour all four values.

**Not covered by the audit.** `Element::isValid` (`Element.cpp:839`) colours the downstream wires Error when an element's
input is invalid, and its caller at `Simulation.cpp:315` uses it for an element's playing state. §2 does not say what an
invalid element outputs, so this is a gap in the spec (P6.43). Node, Tx and Rx, ICs, clocks and probes were not swept
for four-state behaviour (P6.5 and §4.5). ASan and UBSan were not run, per the project's rules. Whole-circuit sweeps
were not run: the reference has no kernels for T, JK, SR, mux, demux or truth tables yet (P6.5).

### 3.5 The corner-case review (2026-11-09)

The review read the four-state code on this branch (`KernelLogic.cpp`, `StatusOps.h`, `ElementSimState`, the restart
and rebuild paths of `Simulation.cpp`, `ICSimulation.cpp`) and the reference's wiring (`ReferenceNetlist.cpp`) against
§2, rule by rule, and listed each corner case a rule names or implies. Each case the code could get wrong was run as a
throwaway probe at `6e4e71c48`, in the scratch worktree (`/var/tmp/wiredpanda-scratch/n7-tree`, debug build; gone),
and reverted; the probes were saved as `/var/tmp/wiredpanda-scratch/corner-case-probes.patch` (gone). Q and ~Q are
written as a pair (`01` is Q low); a stored state before a step comes first.

| # | Corner case | Spec | HEAD (probe) | Row |
|---|---|---|---|---|
| K1 | D flip-flop, clock Unknown then Active, data 0 to 1 in that update | Unknown (§2.0: the reading in which the clock rises samples changed data) | `01`, the hold | P6.30e |
| K2 | D flip-flop, clock 0 then Unknown, data 0 to 1 | Unknown, as K1 | `01` | P6.30e |
| K3 | D latch, enable 1, then Unknown, then 0 with data 1 to 0 | Unknown (the reading that was open closes as its data changes) | `10` | P6.30e |
| K4 | D flip-flop, a definite rise, data 1 to Unknown | Unknown (one completion of the new data differs from the old) | `10`, the old data | P6.30f |
| K5 | T flip-flop, a definite rise, toggle 0 to Unknown, from Q 0 | Unknown | `01` | P6.30f |
| K6 | D latch closes, data 1 to Unknown | Unknown | `10` | P6.30f |
| K7 | ~Preset and ~Clear asserted, then released together, no edge (D and T) | Unknown: released preset first gives `01`, clear first `10` (§2.6) | `11` held, with neither asserted | P6.30d |
| K8 | T flip-flop toggled from `11` (K7's state) | Unknown, as a JK from Q = ~Q = 1 (§2.0) | `00`, then `11` at the next rise; it never recovers | P6.29a |
| K9 | SR latch, S = R = 1, then both released in one update | Unknown: S first gives `01`, R first `10` (§2.6, every order) | `00` held, a state its gate network cannot hold with S = R = 0 | P6.30g |
| K10 | SR flip-flop, S Error, R 1, at a rise: one reading is out of domain | Not stated: the tag rule counts S as the deciding input, but the out-of-domain reading is a plain Unknown | `EE` | P6.36a |
| K11 | A clock or data input going from Unknown to Error, or back | Not stated: §2.8 calls an event a change of the four-state value; §2.0 makes Error a tag on one value | Kept (`runMemory` reads both as Unknown); the change flag fires | P6.28a |
| K12 | Restart after a locked Clock went low, into a D or a T flip-flop with data 1 | Q 0: a restart is power-on, and power-on fabricates no edge (§2.4, §2.6) | Q 1: `restart()` resets the outputs but not the kernels' history or their fresh flag, so the restarted HIGH clock rises against the old LOW | P6.32b |
| K13 | A non-converging zero-delay loop inside an IC (an enabled three-stage ring) | Unknown (§2.7); for the engine, the same as at top level | Top level: warns once, keeps sweeping (`m_atFixedPoint` false). Inside the IC: no warning, and the top level is marked at a fixed point, so its sweeps stop | P6.30b3 |
| K14 | Memory evaluated once per pass of a feedback settle | Samples once per round, after the logic settles (§2.5) | Each pass writes the history, so a transient between passes can make an edge; not probed (X8) | P6.30b4 |
| K15 | A Tx and an Rx with an empty label | Not stated; the app treats an empty label as no channel (`Simulation::buildTxMap`, `Scene.cpp:475`) | The reference pairs them (`transmitters[""]`) | P6.4b |
| K16 | An unconnected IC input, in the reference | The inner input element's level (§2.13, P6.D17) | The reference reads the instance port's default, which `ICLoader.cpp:677` copies at load: the loader's answer, not its own | P6.4c |
| K17 | The edge rule for T, JK and SR flip-flops | Unknown where the data changes (§2.6) | In `runMemory` for every kind; only the D flip-flop is tested | P6.30h |

Checked and agreeing, with no row: a D flip-flop clocked through a NOR latch set at power-on fabricates no edge in any
of four placements (it reads Q 0); an Unknown enable with unchanged data holds the level (K3's first two steps, `10`,
part of L8); a second wire into an input turns the port to Error at once (`Port::attachConnection` revalidates), so the
display agrees with the two-driver rule; an Rx with no Tx reads Unknown in both the engine (the Node's input default)
and the reference; NOT keeps the tag; the routing kernels ignore an Unknown on an unselected input; a select that
addresses no output makes every demux output Unknown, as §2.0 says.

**Proposed fixes, each to be broken once before it is trusted.**

- *K1 to K6 (P6.30e, P6.30f), one change to `runMemory`.* The edge rule's guard becomes "the clock may rise" (the last
  clock not Active and the clock not Inactive), and its data test becomes "changed in some completion" (every case but
  the same level both times). Neither changes a reading where the clock does not rise, since no kernel reads its sampled
  history there (D, T, JK and SR each read it only under `rise`). The close rule takes the same two changes: "may close"
  (the last enable not Inactive, the enable not Active).
- *K7 (P6.30d).* Both overrides released together store Unknown, at an edge or not. The row's wording "where the old and
  new data differ" is wrong for this case and for a single release at an edge, where the orders differ when the sampled
  data differs from the level the override held.
- *K8 (P6.29a).* `tFlipFlop` toggles from Q = ~Q = 1 to Unknown, as `jkFlipFlop` does; §2.0's out-of-domain list names
  it. Once K7 lands, only a snapshot reaches that state.
- *K9 (P6.30g).* The SR latch keeps a history of its last S and R, and S = R = 1 released together stores Unknown. The
  kept-clock reading in `runMemory` (line 196) assumes the history's first entry is input 1, the clock or the enable; an
  SR latch history of {S, R} would break that, so the reading is limited to the kernels that have a clock or an enable.
- *K12 (P6.32b).* A node that does not keep its outputs at `initialize()` starts its kernel afresh too: the descriptor's
  history and the fresh flag, as `Element::resetSimState()` sets them, IC internals included. The IC test classes that
  call `restart()` between cases are re-run with it.
- *K10, K11, K15:* ruled on 2026-11-09 (§3.6); K13, K14: the engine's loop timing (P6.30b), which the spec's ternary
  settle makes moot; K16: the reference reads the inner element's level itself.

**Second pass (2026-11-09).** The first pass left out the clocks, the sources, the output elements, the truth table's
indexing, parameter edits against the fixed-point skip, snapshots and BeWavedDolphin, and a check of every rule of §2
against the tests §4.4 and §4.5 list, then the exporters and the MCP. This pass read them (no probe needed beyond the
first pass's). The temporal rules (§2.10 to §2.12's temporal parts) have no code on this branch: their corner cases are
the reference's (P6.7) and plan 9's, listed in §4.4 and §4.10.

| # | Corner case | Spec | HEAD | Row |
|---|---|---|---|---|
| K18 | A clock's delay, a phase offset as a fraction of the period (the editor's tooltip): the editor offers ±0.5 (`sliderDelay`, ±4 eighths), a file or the MCP ±1 (`Clock.cpp`, range [-1, 1]) | Not stated: §2.4's "HIGH shifted by their phase" and §2.11's `phase + k · half period` (k ≥ 1) hold the start HIGH through a delay, and put the first edge before time 0 for an advance of more than a half period | `ClockTiming::reset()` starts HIGH and shifts the reference by the delay unreduced, so only an advance of less than a half period (-0.5 < d ≤ 0) gives the shifted waveform. An advance of a half period or more falls at the first tick, from a HIGH the shifted waveform does not have (at -1, a whole period and the same waveform as 0, it rises again at the next tick); a delay d > 0 holds the start HIGH for (1 + 2d) half periods, where the shifted waveform is LOW for the first d periods, so 0.5 runs in step with an undelayed clock for a half period and 1 holds HIGH for three. Both ends of the editor's range are among them | P6.7a |
| K19 | An output element at Unknown or Error | Not stated (§2 says what a node computes, not how an output shows it) | An LED (`Led.cpp:64`) and a segment display (`PicturePresenters.cpp:272`, 296) light only on Active, so Unknown and Error look like 0, while wires, ports and the wireless indicator colour all four values; after P6.40 most outputs power on Unknown and look off | P6.43a |
| K20 | The tag rule (P6.36, P6.D32) in the kernel checks | Every kernel's tag equals the rule written out: Error only where every deciding input carries it | §4.5's checks compare values, not tags; no check computes the deciding inputs apart from `readBothWays` | P6.5a |
| K21 | The memory kinds over every order with a non-level among the patterns | §2.6 applies to an Unknown or Error input as to a level (§2.0) | §4.8 takes the kinds through patterns of switches, levels only, so P6.30e and P6.30f's cases are outside it | P6.11a |
| K22 | Rules of §2 with no hand-written test in §4.4 | Each rule has a test (§4.4), each broken once | Missing: a clock that goes Unknown then Active may rise (P6.D31); a tag change is no event (P6.D33); a trip never makes memory sample a cone that has not settled (§2.9); a source seeded back to its published level drops its pending publication (§2.12); a new combinational node at a rebuild starts at its result against the published values, and a morphed node starts fresh (§2.14); an unconnected IC input reads its inner element's level, a clock pin Unknown (§2.13, with P6.4c) | P6.6a, P6.7b, P6.8a |
| K23 | The SystemVerilog export's power-on | The spec's start: gates in loops unseeded (§2.4, §9's plan 8) | Stale at the tip: `SystemVerilogCodeGen::highLow()` and the feedback gates' seed are gone (`93a5b96029`), so a feedback node starts unseeded. The live case is Mux and Demux, which `SystemVerilogCodeGen.cpp` 726–728 still seed to `1'b0` where the comment there says unseeded (RESTRUCTURE_05 item 45, a decision) | Plan 8 (§9) |
| K24 | Comments that state the old start | Comments state live constraints | `SystemVerilogCodeGen.cpp:66` and 79 and `ElementSimState.h:59` say `reset()` coerces an Unknown power-on default to Inactive, which P6.40 (`cf0938d5a`) removed. Checked at the tip: no comment in `SystemVerilogCodeGen.cpp` or `ElementSimState.h` says that now | P6.40a |

Checked and agreeing in the second pass: the MCP reports a port's four values by name (`ElementHandler.cpp:486`), its
boolean `value` reading Unknown and Error as false, as its comment says; the Arduino export is two-state by its target; the truth table's editor and kernel agree on its rows (input 0 the most
significant bit, `ElementEditor.cpp:869` and `KernelLogic.cpp:381`); a truth table's toggle invalidates the simulation on
redo and undo (`Commands.cpp:1560`); the other parameters a kernel reads (a clock's frequency, delay and lock; a switch's,
button's and rotary's level) are read live or flag a source change, so the fixed-point skip sees them; BeWavedDolphin's
sweep starts every kernel fresh (`resetSimState()`) and puts the live outputs and histories back afterwards; a wire with
no driver at its start reads the input's default, in the kernel and on the port; an output with two wires shows Error
on the port and unlit on its picture.

### 3.6 The rulings of 2026-11-09 and their validation

The user took the most proper option for each of the ledger's seven open decisions on 2026-11-09, churn and cost not
counting, and asked for each to be validated adversarially. Each ruling was challenged, and the case that would refute
it was run as a probe at `6e4e71c48` in the scratch worktree (debug build), saved as
`/var/tmp/wiredpanda-scratch/rulings-validation-probes.patch` (gone) and reverted.

| # | Ruling | Challenge | Evidence | Outcome |
|---|---|---|---|---|
| R1 | Keep `9f168bd01`, the latch close (P6.30a) | It was committed without being asked for, may lie outside the ruling, and may make values wrong | The spec stated the case before the commit: "a latch closing as its data changes" is in `DEVELOPER_GUIDE.md` at `b11a50884` (line 969), and P6.D25 names latches. The close mutant fails its test (P6.30a's validation). H3 found a latch that reads Unknown on closing where the spec holds 0, but its cause is the latch's stale value (P6.30b5): without the rule it holds the stale level, also wrong, and Unknown is sound | Holds. Kept |
| R2 | Fold `1a3abfe97` into the later docs commits | Content is lost, pushed history is rewritten, or a hash someone cites goes dead | All three commits (`1a3abfe97`, `ff23bd95e`, `6e4e71c48`) touch `.claude/` only; none is on the remote (the branch is 34 commits ahead of `origin/05-semantics`); the only citations are open decision 2, which this ruling closes, and the validation rows' base `6e4e71c48`, whose code tree is `9f168bd01`'s | Holds. Folded with the documents of 2026-11-04 to 2026-11-09 into the one docs commit that carries this section |
| R3 | The reference's rounds and loops first (P6.6, P6.7), then the engine fix that matches them; the narrow fix (P6.D29) is not built as designed | The reference may be unable to read the stack circuit, and N7's Unknowns may be probe defects rather than the spec's answers | The stack's ten top-level ICs are file-backed (probe), so the reference flattens them (P6.4a). N7's step-9 Unknown in `level1_d_flip_flop`: the walk recomputed from its seed changes Clock, ~Preset and ~Clear together at step 9 (`0000` to `0111`), after step 8 asserted both overrides (golden `0 0`, both NOR latches at S = R = 1). That is both overrides released together at an edge, which §2.6 reads Unknown; HEAD's `0 1` is a sweep order, as N4's | Holds. N7's step 9 is the spec's answer, not a probe defect; the other 26 goldens N7 moved are not classified, which is the reference's work |
| R4 | A clock that goes Unknown then Active may rise: read both ways (§2.0) | "No edge" (VHDL's `rising_edge`, `master`) is simpler and moves fewer values | H1: Q 0, data 1, clock Unknown then Active gives `UU` at HEAD. Under "no edge" it gives `01`, while a last clock of 0 gives `10`: lowering one input from 0 to Unknown would move the output from one level to the other, which the flat order forbids (§2.1). HEAD already reads it so, so no golden moves | Holds |
| R5 | The tag is decided by the inputs only; a reading that is out of domain is Unknown with no tag of its own (P6.36a) | An out-of-domain Unknown is a cause of its own and should drop the tag | H2: a 4-input mux with data `11`, S0 0 and S1 Error gives Error (S1 at 1 addresses no input); with S1 Unknown, Unknown. H2b: an SR flip-flop with S Error and R a plain Unknown at a rise gives `UU`, since a plain Unknown that decides drops the tag (P6.36). With the other reading, the conflict is the only uncertainty and still goes unreported: no plain Unknown input is there for W1 to name. HEAD gives the ruling's values; no test pins the out-of-domain case (`TestStatusOps` checks an in-range Error select only). F10's "rule" counts came before P6.36 | Holds. A test is due (P6.36a) |
| R6 | A change between Unknown and Error changes the tag only: its readers recompute, and it is no edge, no sample, no race and no pulse (P6.28a) | Readers' tags go stale, or memory sees an edge | H4: a D flip-flop's clock going Unknown to Error and back holds `01`; the engine's change flag fires on any change of status, so readers recompute. §2.8's "a change of the four-state value" is reworded | Holds. The spec and the reference state it |
| R7 | An empty label is no channel; a receiver with no channel warns (P6.4b) | W2 covers the receiver | Refined: W2 is an unconnected *required* input, and a receiver's input is optional (`Node.cpp:63`, `required = !receives && Wired`), so W2 as defined never names one. The warning is a case of its own, W3: a receiver with no transmitter in its scope (an empty label, or none matching), raised statically, once per build. The app reads an empty label as no channel throughout (`Simulation::buildTxMap`, `Scene.cpp:475`, 492, 508) | Holds, with the warning restated as W3 |

**Found in the validation (P6.30b5).** The post-edge settle runs no memory node, so a memory node fed by another responds
a tick late, and the fixed-point skip can hold it there indefinitely. H3: a D flip-flop takes 1 at a rise; the transparent
D latch it feeds stays at 0 that tick and through two idle ticks (skipped as a fixed point), and follows only when an
unrelated switch makes a tick sweep. After the flip-flop takes 0, the latch still shows 1, and when its enable falls on
the next tick it reads Unknown (P6.30a's rule against its stale history), where §2.5 has it follow the flip-flop in the
instant of the change and hold 0 on closing. The skip's premise, that a converged sweep is a fixed point, fails for a
memory node whose inputs changed after it ran. This is the round structure's (R3), and a ripple counter's stages are the
same case (one stage per tick, against §2.5's one stage per round).

### 3.7 The rulings of 2026-11-11 and their validation

The user took the most proper option for both open decisions of the corner-case review's second pass on 2026-11-11 and
asked for each to be validated adversarially. Each ruling was challenged, and the cases that would refute it were run
as probes at `6e4e71c48` (the code tree of `9f168bd01`, which HEAD's code is) in the scratch worktree (debug build),
saved as `/var/tmp/wiredpanda-scratch/rulings-2026-11-11-probes.patch` and reverted. The probes only printed, so the
patch is let go to the scratch folder's ageing (the user's ruling of 2026-12-21, P6.66): this section records what they
ran, and the clock probe's comparison becomes P6.7f's asserted test over the same 13 delays.

**R8, P6.7a (P6.D36): a clock's delay is a phase.** The clock is HIGH at time t when `(t - d · P) mod P < P / 2`, it
powers on at that level at time 0, and its edges are the waveform's changes after time 0 (§2.11).

The probe (H5) ran `ClockTiming::reset()` and then `update()` once a millisecond for 300 ms, at 10 Hz (P = 100 ms), for
13 delays. The table gives each level change as level@ms. HEAD's edges come at the first tick after they are due, by
§2.11's "more than a half period", so every HEAD edge sits one tick after the ruling's.

| d | HEAD | The ruling |
|---|---|---|
| -1 | 1@0 0@1 1@2 0@51 1@101 | 1@0 0@50 1@100 |
| -0.75 | 1@0 0@1 1@26 0@76 | 0@0 1@25 0@75 |
| -0.5 | 1@0 0@1 1@51 0@101 | 0@0 1@50 0@100 |
| -0.25 | 1@0 0@26 1@76 | 1@0 0@25 1@75 |
| 0 | 1@0 0@51 1@101 | 1@0 0@50 1@100 |
| 0.25 | 1@0 0@76 1@126 | 0@0 1@25 0@75 1@125 |
| 0.5 | 1@0 0@101 1@151 | 0@0 1@50 0@100 1@150 |
| 0.75 | 1@0 0@126 1@176 | 1@0 0@25 1@75 0@125 1@175 |
| 1 | 1@0 0@151 1@201 | 1@0 0@50 1@100 0@150 1@200 |

-0.9 and -0.6 read as -0.75 does, and 0.6 and 0.9 as 0.75 does.

| Challenge | Evidence | Outcome |
|---|---|---|
| The ruling changes the editor's own range, not only the values beyond it: every positive delay would power on LOW | HEAD is wrong in that range too. 0.5 runs in step with an undelayed clock for its first half period, where `TestClocksAdvanced.cpp:227` calls it "exactly one half-period out of phase". 0.25's first HIGH lasts 75 ms, a pulse 1.5 times as wide as the others. -0.5 starts HIGH and falls at the first tick. +0.25 and -0.75 are one phase and give two waveforms. The editor's tooltip calls the delay a "phase offset from the driving clock, as a fraction of its period". Only -0.5 < d ≤ 0 is a phase shift at HEAD | Holds |
| A delayed clock powering on LOW rises at d · P, which an undelayed clock does not do at 0 (it powers on HIGH, with no edge), so a counter on it counts one more | That rise comes after power-on, so it is an edge (§2.6). The undelayed clock's rise at 0 is the power-on instant. The counts differ by the power-on, as a real delayed clock's would | Holds |
| The alternative, the range narrowed to ±0.5, is simpler | It fixes neither -0.5's first-tick fall nor the positive delays' held start, both in the editor's range. It also turns a file's 0.75 into an error, or into a clamp that changes its waveform | Rejected |
| Reduce the stored value instead, so each waveform has one value | A file and the MCP would read back a value they did not write (0.75 as -0.25), and ±0.5, one waveform, would still be two slider ends. Keeping the value and reducing it where it is used changes nothing anyone stores. The editor now shows a stored 0.75 as 0.5 (`ElementEditor.cpp:401`, `static_cast<int>(d * 8)` clamped by the slider), which is false, so it shows the reduction (-0.25) | Holds as ruled |
| A change at exactly time 0 (d = ±0.5) | The clock starts at the level after the change, LOW, with no edge. This agrees with d and d ± 1 being one waveform (0.5 and -0.5 both start LOW) and with power-on fabricating no edge | Holds |
| The lock rule, the pause and the grid (§2.11) | A phase's grid `d · P + k · half period` is the same set of times for d and d ± 1, so counting the grid edges at an unlock and shifting the reference by a pause are unchanged | Holds |
| Who meets it | The random circuits draw delays from 0 to 0.99 (`RandomCircuit.cpp:364`), so the reference's walks meet every case, and the reference takes the rule from the start (P6.7). `TestClock::testResetClock` pins HEAD's HIGH start at 0.5 and changes with plan 7's clock. `testADelayShiftsTheFirstToggle`'s four points agree with the ruling | Noted (P6.7a) |

**R9, P6.43a (P6.D37): an output shows Unknown and Error apart from 0 and 1** (§2.16).

The probe (H6) set an LED's input ports to each value and read the slot a refresh shows (`ParamId::Lit`, which the
presenter draws):
- A red LED reads slot 2, its unlit picture, at 0, Unknown and Error alike.
- A four-input LED at `1U00` and at `1E00` (port 1 first) reads slot 11, navy blue, which is the code of `1000`.
- At `UUUU` it reads slot 10, `BlackLed.png`, which is code 0's colour, not unlit.
- At `0001` it reads slot 18, `LedOff.svg`, which is code 8's colour and the unlit picture alike.
- An LED's input is optional (`isRequired()` false), so an unconnected LED reads 0.

A segment display lights a segment only on Active (`PicturePresenters.cpp:272`, 296), and a sound output plays only on
Active (`Simulation.cpp:315`).

| Challenge | Evidence | Outcome |
|---|---|---|
| Showing anything but 1 as unlit is the usual convention, and a mark is clutter at power-on | P6.40 kept Unknown at power-on so that a student sees what the circuit does not decide. An output that draws Unknown as 0 undoes that at the one place a student reads values. The marks fall only where the circuit is undecided (memory before a reset, an undriven loop) or broken (two drivers), and the wires and ports there already show it. BeWavedDolphin draws Unknown and Error apart from both levels (`SignalDelegate.cpp:17`), so the canvas's outputs are the one view that does not | Holds |
| Colour is enough, as on the wires | It is not. The LED's colours include `LightGrayLed.png` and `DarkRedLed.png` (codes 7 and 4) and the red LED, against the wires' gray Unknown and red Error (`ThemeManager.cpp:159`, `ThemeManager.h:58`). A hue alone also fails a reader who cannot tell red from green. Hence a mark, drawn over the picture | Holds, as a mark |
| A multi-input LED could show the colour of the levels it has | The probe shows HEAD already does that, and it states a code its inputs do not give (`1U00` shown as `1000`, `UUUU` as a black light). No single colour stands for the codes an Unknown leaves open | Holds: Unknown, or Error by the tag rule |
| Custom pictures cover Off and On only (`appearanceStates`) | A mark drawn over whatever picture shows needs no new slots and cannot be hidden by a custom set | Holds, as a mark |
| An invalid input (two drivers) | `InputPort::setStatus()` stores Error for an invalid port (`Port.cpp:391`), so its output shows Error. HEAD's `shownSlot()` returns slot 0, the white LED's unlit picture, for any invalid input whatever the colour | Holds. P6.43 (an invalid element with outputs) stays open |
| The traces, goldens and saved state | The traces read the port's status, not the picture. `Lit` has no file key (`Led.cpp:180`) and no reader but the presenter (`PicturePresenters.cpp:199`), and the exercises check no LED. Rendering goldens that show an LED at Unknown change, as the ruling means them to | Holds |

### 3.8 The reference's rounds (P6.6), and what they found (2026-11-11)

The reference's rounds, memory, loops, pulses, trips and budget follow §2.5 to §2.9 as written. Read so, two of §4.4's
expectations fail, and §2.7 and §2.15 disagree about one event that reaches a loop by two paths.

**K25. A loop's event: its inputs read Unknown in algorithm A (§2.7), or take their new values together.** §2.7 says
"the changing inputs read Unknown" in A. The level-1 JK component is a master-slave latch pair, the master enabled by
the clock and the slave by a Not of it, both latches and the J and K gates fed back from the slave one loop. A clock
edge is one event that changes both enables. A reads both Unknown, so for A both latches may be open together, the
slave's Unknown reaches the master through the feedback, and the loop latches it. The set reads Unknown, and so does a
2-bit counter of two level-1 D flip-flop components whose low bit's data is the Not of its Q (master, slave and Not one
loop). Where the data does not come back into the loop (a register loading from a switch, or holding through a Mux)
they follow their textbooks. §4.4 expects the JK component to follow its textbook and the counter to count. §2.15 says
outside a loop one change reaching a gate by two paths does not pulse, since the paths' delays are not modelled. Through
a Not into a loop, though, the same change reads Unknown, because A gives the loop's input wires the delays §2.15 leaves
out.

The other reading of §2.7: one cause's changes into a loop take their new values together, and A raises each member to
the merge of its value and what its inputs now give (`s := s ⊔ f(x', s)`, from the old fixed point), then B. A
member's own delays are still arbitrary, so races inside the loop are still found. Probe at `4b884bf0e` (the scratch
tree, reverted), on `TestReferenceSimulator`'s 43 cases:

| Case | §2.7 as written | Inputs together |
|---|---|---|
| The level-1 JK component, J = 1 and K = 0 at a clean pulse | Unknown | Q 1, ~Q 0 (the textbook) |
| The gate-built 2-bit counter's first pulse | Unknown, both bits | 01 (it counts) |
| An Or of a switch and its Not, in a loop with an And held low, clocking a flip-flop | It pulses, and the flip-flop reads Unknown | No pulse, and the flip-flop holds, as the same Or does outside a loop (§2.15) |
| One switch into a loop directly and through a Not, the loop's two members each excited to change | Unknown | Unknown (a race between the members) |
| A latch released from S = R = 1 by one switch | Unknown | Unknown |
| The other 38 cases | Pass | Pass |

So the second reading keeps every race inside a loop and gives the shipped components their textbook behaviour. It
also makes §2.7 agree with §2.15's rule outside loops. Recommended: the second reading. §2.7 then says "the event's
inputs take their new values together; A raises each member to the merge of its value and its excitation". The JK, the
counter and the Or would read their textbook values, and the agent's ten L mutants would be rerun against the new A.
§2.15's numbers (306 of 4,540; 228 of 490) were measured with the first reading, so they would be measured again
(P6.17). Open (P6.6b).

**What the reference raised, read as written, each marked "Question for the plan" in its code:**
- For memory, orders are taken per input, as §2.6 reads, not per cause.
- A gate's unchanged divergent inputs take their levels only where the gate has an event or a pulse. Under §2.5's "in
  some set of the events", the empty set alone would make every reader of a divergent Unknown pulse in every round.
- The A-alone tier's limit is not stated; the reference uses the work limit, 2^18. Read so, A alone reaches one end in
  every order, the fallback's, so the two tiers differ only in their pulses.
- The publications due when the budget stops an instant stay in flight and land at the next instant as plain values.
- "Warned once" (§2.9) is read as once per run.
- A trip's Unknown is plain, not divergent. "Cycled" is read as "published a change or a pulse in the cycle's rounds".
- A merge of orders that disagree is a plain Unknown, never Error.
- An Rx with no Tx reads Unknown in the reference and in the engine (§2.2).
- A D flip-flop with ~Preset from Q and ~Clear from ~Q trips twice at power-on: its trip's Unknown comes back through
  the preset as a pulse, and the state repeats a second time.

**Against `master`** (each test circuit run on `makeMasterTraceEngine`, one update per instant, by the subagent, not
committed). They differ where the spec says they will, and nowhere else:
- `master` moves a memory chain one stage per update, where the spec ripples within an instant.
- It picks a level where several of a memory node's inputs change together, and where a zero-delay loop races.
- It has no pulses.
- It toggles a self-feeding latch each update instead of tripping.
- Its flip-flop clocked by a loop gate reads Unknown from power-on, sampling the loop before it settles.
- Its element fed by a gate-built register on one clock reads Unknown at every edge; the reference takes the old
  output.
- The JK component and the counter follow their textbooks on `master`.
- The hold-Mux register agrees.

## 4. What plan 6 builds

### 4.1 The traces behind an engine

Plan 1's trace walks move into the test library behind an engine: start a wired circuit, have an input's new levels
take effect, run one step, stop, and read what an element drives, or what it receives when it drives nothing.
`master`'s tick engine is the first engine, its goldens unchanged by the move; the reference is the second (§4.11), and
plan 7 adds the core. The branch made this move in one commit that changed no golden.

### 4.2 The spec

The rules of §2, each with its reason, in a section of the developer guide of their own, written before the reference
(P6.D2). The section says that the reference simulator in `Tests/Common` implements them, that the application's
engine, which the guide's section on the simulation engine describes, does not yet, and that the causes file lists
every trace in which they differ. A rule changes there first, then in the oracles and the reference, and every trace
it moves is named by its cause. Each rule is re-examined against the oracles as they land; a rule an oracle refutes
changes, with the user's ruling where the change alters what a circuit shows.

### 4.3 The random circuits

One generator, driven by a source of choices (a seeded generator, or a fuzzer's bytes in plan 7), builds the circuits
the oracles and plan 7's lockstep run: switches, buttons, rotaries, VCC, GND, clocks (random frequency, phase and
lock), every logic and memory type at random port counts, truth tables with random bits, wireless nodes on three
labels, eight building-block ICs (one a nested counter, one with an internal wireless channel), LEDs, feedback, 8% of
inputs open and 4% doubly driven, and in temporal mode delays of 0 or 1 to 30 ns. A memory clock is its own output 15%
of the time and an input 40%, and about 2% of circuits carry a ripple chain of budget + 1 to budget + 4 toggle
flip-flops, so the round budget is reached.

A walk changes inputs and ticks (functional: long wall-time jumps, or short steps onto a 25 µs grid, so a slow clock
lands exactly on a toggle; temporal: windows of 1 to 5, 1 to 100 or 1 to 1,000 ns), settles with a budget of 0 to 7,
switches mode, or edits (adds or removes an element or a wire, changes a delay, a clock, a gate's input count or a
wireless label) and rebuilds. A failure names the step, the last ten operations and what differed. Seeds are FNV-1a of
a name, and two draws in one expression are sequenced explicitly (`CLAUDE.md`, "Building and testing"). The reset
source joins the draws with plan 7 (P6.27), and the sweeps inside a guard, which need the core's snapshots, are plan
7's.

A strict-clock mutant (an edge at exactly a half period) is the case the grid is meant to catch. The probe that reported
it survived the walks is not in the branch's history and the grid is not in the tree yet (P6.3e), so this is the design's
reason, not a measured result.

### 4.4 The reference simulator

Test code in `Tests/Common` that implements the spec by definition, written to be read, not to be fast:

- It reads the elements (plan 4's one element class, plan 3's descriptors and typed parameters), ports and wires
  directly, in one place, flattening ICs from their definitions read by its own reader (below), not plan 5's decoded
  ones, and mapping their pins itself, so an error of plan 5's decoder or plan 7's netlist builder cannot be shared.
  It finds the zero-delay loops with Kosaraju's algorithm (plan 7's core uses Tarjan's) and has its own cycle finder
  for the rounds' repeated states.
- In every round it visits every unit, not only those whose inputs changed; a node has at most one pending
  publication, which a newer result supersedes (the inertial delay), so it needs no event queue, and no priorities
  order anything.
- It is a value type: a copy is a snapshot that resumes exactly, its publications in flight included.
- It keeps an IC instance's internal state keyed by the top-level element and the index path through the ICs nested in
  it, and keeps that state across a rebuild only when the IC keeps the definitions it had: a reload of a file-backed IC
  that brings the same definition keeps it, as plan 7's core will.
- Wireless per scope: an Rx reads its scope's Tx's driver; a label on several Txs, or an Rx a wire also reaches, reads
  Error, warned once per net.
- In temporal mode it takes each element's delay from its caller, since `master`'s elements carry none; plan 7 gives
  each logic type its delay, and plan 9 each element its own, which the reference then reads.
- `master`'s five-second resynchronisation of a lagging clock is not in the spec, and not in the reference.
- Its rounds' cycle search is quadratic in rounds, which the random circuits' ripple chains past the budget make
  costly.

The reference's own `.panda` reader (`PandaFile`, P6.4a) reads IC definitions and shares no code with the application's
loader or serialization. It covers the current writer's format only, and an embedded IC (one with no file) is not
flattened: it reads Unknown and is counted as an error.

Its hand-written tests, each derived from the spec by hand and each run on plan 7's core too:

- **Wiring:** an IC flattened behind its pins; an alias loop reads Unknown; two wires into an input read Error; an Rx
  reads its Tx's driver; a duplicated channel reads Error; the result does not depend on the order of the elements.
- **Power-on and kernels:** power-on fabricates no edge; an invalid input is read both ways; one cause taking a clock
  from a level to Unknown holds; two causes that each take a clock to Unknown keep it.
- **Latches and loops:** a latch released from both sides at once settles to Unknown; a cross-coupled latch sets and
  holds; a free-running ring settles to Unknown; a latch feeding itself trips through its samples; a flip-flop driven
  by its own outputs trips (through ~Preset from Q and ~Clear from ~Q: a clock alone cannot trip in zero delay, since
  a flip-flop's Q falls only at an edge its own change ends); a loop that every order settles to a level keeps it; one
  event reaching a loop member by two paths reads Unknown; a loop over the work limit, and one with too many branched
  inputs, takes its fallback, counted.
- **Memory and rounds:** a flip-flop samples the value settled at its edge; a shift register shifts by one per edge; a
  ripple counter ripples within one instant; a node evaluates once per order of its events; two switches released at
  once race into a NOR latch; one switch reaching an And by two paths makes no pulse; a gate-built register clocking
  an element samples its old output; the level-1 JK component follows its textbook over clock pulses; a gate-built
  counter counts on clean pulses; a gate-built register with a hold Mux holds on clean edges.
- **Pulses and divergence:** a pulsing clock may rise at any step; a data pulse meets an edge in its tick; an And
  passes a pulse once its other input rises; a pulsing clock rises while its data falls; a pulse that moves a gate makes
  it pulse; a loop's transient reaches a flip-flop; a latch passes a pulse on to a flip-flop; a latched pulse that
  comes back trips; a divergent Unknown is one level per order in later rounds.
- **Time:** a ring with delays oscillates in simulated time; a pulse shorter than the delay is swallowed; a newer
  result supersedes a pending one; a delayed data path misses the edge; a functional clock toggles after more than its
  half period; a temporal clock's edges fall on its phase grid; the speed does not change what a clock does; a
  functional change takes its time between edges; a temporal tick runs the user's changes before the edges due at its
  start; a temporal start with no change due runs no instant; only the changed sources are seeded; a delayed
  publication tied with an input change shows their merge; a tie the first pass makes runs the pass again.
- **Settles, locks and rebuilds:** a settle runs while an instant is due and holds the clocks, stops at its budget and
  samples a fresh memory node; a settle's hold moves a locked clock's grid like an unlocked one's; an unlock discards
  an odd and an even number of missed edges; a rebuild keeps the state of surviving nodes and fabricates no edge; a
  gate that loses an input keeps its output, in both modes (in temporal mode the `temporal-engine` review's shrunk gate
  fabricated an edge); an IC instance keeps its state across a rebuild, and across a reload that keeps its definition;
  a copy resumes with its publications in flight; a mode switch keeps every value.

Checked by mutation: on the branch an immediate-publication mutant made rings hang, so every test of a loop or an
oscillator has a timeout (`CLAUDE.md`, "Building and testing").

### 4.5 The kernels, checked three ways

What each node computes is checked apart from the rounds:

- **Against `master` on levels.** Every combinational kernel, and the IC flattening, on every mix of levels and of
  open inputs whose defaults are levels, exhaustively up to three inputs and sampled beyond, equals `master`'s engine,
  where the two rule sets agree. On the branch the same check ran under the first rules, which read non-levels as
  `master` does. (The gates are checked this way on the branch, `0748aa513` and `ea5562972`; the memory kernels, T, JK,
  SR, mux, demux and truth tables are not yet, P6.5.)
- **Against the rule on non-levels.** Every kernel on every input vector of the four values equals the merge of its
  readings at levels, computed by enumerating them, so the gates' closed forms are checked against §2.3's rule written
  out.
- **The sweep.** Every combinational and memory kernel over every input vector of the four values, with the clock's
  last level and the stored outputs as dimensions for memory, every covering pair checked in the flat order: monotone,
  but for the kept clock's pairs.

The audit's sweeps (§3.4) are throwaway probes of this kind; they are not in the tree. Turning them into tests is P6.5.

### 4.6 The exact rounds

An interpreter of the rounds written apart from the reference, the ground truth for the model of §2.15. From the
state before a tick, each toggled input is a cause of its own:

- in a round the causes' steps come in every order, and a step's changes reach the gates outside zero-delay loops at
  once, in topological order;
- a memory node samples at every step that changes one of its inputs, levels and values as they are, Unknown a value;
- a loop settles at every such step under every run of its members' delays, the general multiple-winner model: from
  each state, any nonempty set of the members whose outputs are not what their inputs give takes those outputs at
  once; each sink component of the runs' graph is an outcome (its one state, or the merge of its states where the runs
  cycle), and each outcome is a branch;
- after the round, each memory node and loop member that moved publishes every output it moved to, one step each, as
  a cause of its own;
- branches are kept once per state; a branch past 64 rounds (memory clocking itself) or past 2^17 states skips the
  circuit, and the skips are counted.

Each output's set of final values is compared with the reference: a single value must be matched or read Unknown;
several must read Unknown. With the reference it shares only the kernels, which §4.5 checks, and the flattening, which
plan 7's builder is checked against; it takes the circuit and the state as plain data, which plan 7's core gives too,
so it checks both. It runs on 1,500 random feedback circuits on every run: NOR and NAND latches, a Mux holding its own
output, memory feeding logic and, through inputs wired last, itself, a driven Unknown and an Error at times, and, new,
the building-block ICs of §4.3. On the branch, written against the core, it ran in 5.5 s for 1,500 circuits.

### 4.7 The every-order oracles and the detector

Random circuits run one tick with two or more of their switches toggled, then every order of those toggles, one per
tick; one toggle per tick is one cause, so nothing pulses and the rules are exact there. The orders' merge (the value
they all give, else Unknown) is the answer, and a one-tick result is sound where it equals it or is Unknown. Four
draws, 1,500 circuits each, ICs among their parts:

- acyclic: 3 to 5 switches, a driven Unknown in a third of them, 3 to 10 gates (Xnor and a two-output Demux among
  them), and 1 or 2 memories (D, T, JK and SR flip-flops, D latches) whose outputs feed nothing;
- feedback: NOR and NAND latches, a Mux holding its own output, memory feeding logic and, through inputs wired last,
  itself, a driven Unknown and an Error at times;
- temporal: the same parts without the late wiring, every gate and memory element at a delay of 0 or 16 to 80 ns,
  loop members at 0, the one tick making the toggles at one time and each order 1 ns apart;
- delayed: every memory element at 16 to 80 ns and every loop output read only through an Or of itself at 16 to 80
  ns, so no memory node or loop reads another's change in the instant it is made.

The orders let one toggle's response through memory or a loop come before another toggle, which the rounds do not
(the round barrier), so they check a stronger model and are ground truth only where no cause reaches memory through
other memory. A detector in the reference marks each slot change with the causes it descends from; a memory node or
loop that reads, within one instant, changes in more than one round with two or more causes among them is exposed, and
an unsound output counts only where neither it nor anything upstream of it was exposed. On the branch these oracles and
the detector were probes on the flagged build, never committed; plan 6 builds them as tests. After the correction
there, the acyclic draw had no unsound output; the feedback and temporal draws had none unexposed (179 and 106 exposed:
the barrier); and the delayed draw kept 9 unsound outputs in three circuits, explained on paper only as the barrier at
a delayed node's pending publication and as an Unknown that is a value from one instant to the next (§2.8). That count
was against every order of the toggles 1 ns apart; the exact oracle with delays, run on the branch afterwards, checks
simultaneous toggles directly and found 7 unsound outputs in two circuits (§4.10).

### 4.8 Memory over every order

Each of the six memory kinds (the D and SR latches; the D, T, JK and SR flip-flops, with their presets and clears),
wired to switches, is taken from every pattern of its inputs to every other in one instant, so several inputs change
together, the clock and the presets among them; it must store the merge of every order of those changes, each order's
state carried on.

### 4.9 The levels an Unknown stands for

A loop settle that starts from, or reads from outside the loop, an Unknown is checked by running the exhaustive loop
search of §4.6 at every assignment of levels to those Unknowns and merging the outcomes; the reference's settle must
cover that merge. On the branch, 38,338 one-event settles in the walks were of this kind and unchecked, and 254 more
exceeded the search's caps; the check runs on the walks (§4.12) and on the random circuits.

### 4.10 The exact oracle with delays

The exact rounds of §4.6 extended to temporal mode: each delayed node's publication falls due at its time, a newer
result superseding it in every order of the round's causes, and the ties at a time (a publication falling due as an
input changes from another cause) run in every order; each instant starts from four-state values, as §2.8 says. It
runs on the temporal and delayed draws of §4.7 and agrees with the reference before plan 9 offers temporal mode.

On the branch it ran as a probe (2026-10-21, on `gpu-canvas` at `58636e047`, its findings in `b28bb61ad`), sharing only
the kernels with the core and the reference: from the quiescent state after power-on, 2 to 5 switches toggle at one time;
an output is sound when the simulator reads Unknown or the one value every final state holds. On a release build both
draws (1,500 circuits each) ran with no cap reached, 41 instants at most:

| Draw | Outputs | Unsound (core and reference alike) | Circuits | Unknown where every final holds one level |
|---|---|---|---|---|
| temporal | 22,772 | 0 | 0 | 180 |
| delayed | 27,639 | 7 | 2 | 284 |

The core and the reference agreed on every unsound output, so lockstep could not see them. One circuit, traced by
hand: a NOR latch released from both sides at once settles at (1, 0) in one order and (0, 1) in the other; read only
through delayed buffers, it decides whether a mux takes a T flip-flop's clock from 1 to 0 and back to 1 (it toggles)
or leaves it at 0 (it holds). Both simulators read the latch as Unknown, the clock as going from a level to Unknown,
and hold, so Q is 0 where the flip-flop may be 0 or 1. The other circuit pairs a level with Unknown in its finals, the
same shape, not traced. This decided P6.25: the spec takes the covering rule of §2.10, and the test of P6.13 requires
no unsound output on both draws. The 180 and 284 outputs read Unknown where one level is certain: sound, and the
measure of the semantics' precision that P6.13 reports.

### 4.11 The spec's traces and their causes

- The reference runs plan 1's walks: every element run, and the 81 circuits from power-on through plan 1's steps (120, and 24 for the IC-heavy circuit), one tick
  per step at wall time 0, so a clock keeps the level its schedule gives at power-on. Its traces are pinned in goldens
  of their own, the spec's traces, which plan 7's core must match exactly.
- One causes file lists every trace in which they differ from `master`'s goldens, with its causes and nothing else:
  `power-on` (storage starts at its power-on state, where `master` starts it at its port's default, and a
  combinational output starts Unknown; plan 7 adds a reset source asserted at power-on) and `race` (a latch, flip-flop
  or gate-built storage whose inputs change in one round reads Unknown where the orders of those changes disagree,
  where `master` settles that instant in one evaluation order). Two rules are checked, one-sided: a difference at the
  first step lists power-on, and an Unknown after the first step lists race. A difference not listed, a listed trace
  that no longer differs, a malformed line and a unit named twice each fail. Deriving the causes automatically was
  rejected, since a labelling heuristic would become the test's answer.
- On the branch, against the core, 11 element runs and 37 circuits differed, each by power-on, race or both. The setup
  cause it first had (with zero setup time `master`'s elements sample the previous tick's data) folded into race once
  rounds read by cause. The modulo and up/down counters stay Unknown for good after an all-off power-on, having no
  reset input under any power-on rule; plan 7 gives them one (done on this branch for the two counters, P6.42).
- The 21 examples are walked too, without goldens: no fixture, example or component trips or reaches the round budget
  unless it is meant to, and no example takes a loop's work-limit fallback.
- The causes file lists differences from the trace goldens of the branch plan 6 starts from, which plan 2's fixes
  regenerated, so it names none of them. A later fix on an earlier plan's branch, or on the plan in progress, that
  changes a trace golden updates the causes file in the same commit, since the check fails otherwise.

### 4.12 Every step of every shipped walk

- Before each step of the 102 walks (the 81 traced circuits and the 21 examples), the walk copies the reference, runs
  every order of the step's input changes from the copy, one change per tick after the inputs it leaves as they were,
  and checks every slot of the one tick against their merge: a slot is contradicted where it holds a level, or Error,
  that not every order ends at.
- Up to seven changed inputs, every order is enumerated. Past seven (2,369 of the branch's 12,144 steps, where 400
  orders were sampled), a search over subsets of the changed inputs that keeps the distinct states each reaches gives
  every order's end state in 2^n subsets instead of n! orders; it is checked against the enumeration up to seven, and a
  step it cannot finish within a bound is listed by name rather than sampled silently.
- Each loop settle the walks make is checked against the exhaustive loop search of §4.6, and, where it starts from or
  reads an Unknown, by §4.9. On the branch all 42,993 checkable settles were exact.
- It runs when `WIREDPANDA_EVERY_ORDER_WALKS` is set, and in CI on a release build, never a debug one: on every push
  if it fits, else in a workflow started by hand on the slice's pushed branch (P6.26): a schedule runs only on the default
  branch, and nothing is merged into `master` (PLAN_rules §1). On the branch, on the core, it took 518 s in one process, or 135 s on
  8 cores (533 s of CPU), in relwithdebinfo; the reference visits every unit in every round, so it is slower.

### 4.13 A decoded case

The five values the corrected rules add at step 87 of the 8-bit stack pointer's walk, each traced to its cause and
pinned as a test: on the branch they were classed with the units that read another's merge, not decoded.

### 4.14 Larger loops at the work limit

Circuits with zero-delay loops larger or more numerous than the shipped ones (whose settles have two to five events, but
the Johnson, ring and modulo counters, whose settles run past five events and exceed the limit under A then B per event;
the second tier answers them, and P6.18's cases and P6.22's cap tests include those settles):
which tier answers each settle, checked by the exact search where it can run, with the fallbacks counted. Plan 7 times
them on its core and sets the work limit's value from that (P6.24). The branch's worst cases, on its core, 50
functional ticks each: a Mux with all 11 inputs on switches (2^11 sets of events) 0.57 to 0.76 ms per tick; a ring of
six NOR latches, one 18-member loop with 8 events, 4.0 to 4.3 ms; the ring with four pulsing set inputs 4.2 to 4.4 ms.

### 4.15 The differences from `master`'s engine

A list kept beside the causes file, each difference with its cause, for plan 7's switch to match and its release notes
to state:

- combinational outputs Unknown at power-on until their inputs decide them, and memory at its power-on state;
- non-levels read both ways instead of every output going Unknown, and Unknown ranked over Error;
- the tick engine's contradiction on invalid inputs, gone with the switch;
- races read Unknown: a simultaneous latch release, data changing at its clock's edge, a waveform column or an MCP
  batch changing a clock and its data together, a function hazard into a latch;
- a ring oscillator settles at Unknown where `master`'s passes never agree;
- no wire time: junctions, IC pins and wireless links are aliases;
- two drivers read Error, an Rx that a wire also reaches included, where `master` follows the Tx;
- an unconnected IC input reads its input element's level, and a connected clock pin's default is Unknown (ten scene
  goldens changed on the branch, each a clock pin's default from Error to Unknown);
- time-ordered ticks: a clock above 500 Hz keeps its rate, and there is no five-second resynchronisation;
- an unlocked clock shows the level its schedule gives, where `master` pays its owed edges one per tick, or after a
  lock of more than five seconds starts HIGH again;
- the four-state rulings of §3.4: an Unknown carries the Error tag (§2.0), an open input reads its default, Unknown
  where data changes in an edge's round, and combinational outputs start Unknown.

Plan 2's fixes to the engine (rebuilds keep state and fabricate no edge; an open S, R or T reads Inactive; the priority
walk) are on the branch this plan starts from, before it starts, so they are not in the list.

### 4.16 The four-state code (P6.32, on this branch)

The rulings of §3.4 and §6 change the code on this branch, not plan 7: the status folds take the tag rule (`22b799047`);
the kernels read both ways and the blanket failure path goes (`506c9cda7`); combinational outputs start Unknown
(`cf0938d5a`). The tests that pinned the old rules were changed with them (`testTFlipFlopUnknownInput`,
`testUnknownDataHoldsWithoutEdge`, `testNullPredecessor`; `TestStatusOps` checks 84 passed; `TestElementLogic` 362 and
`TestElementLogicErrors` 16 passed at the fold commit). The trace goldens that moved were regenerated and classified as
P6.38. The full suite was green at 242 of 242 at `bab15ac4c` and after the sampling commits.

Still open under this step: the warnings of §7 (P6.37); the preset and clear release at an edge (P6.30d); the invalid
element's display (P6.43). The mutation check of each audit finding's test, broken once and shown to fail, was run on
2026-11-11 (P6.32a).

## 5. Steps and slices

| Row | Step | Slice |
|---|---|---|
| P6.1 | The trace walks in the test library behind an engine; plan 1's goldens unchanged (§4.1) | 1 |
| P6.2 | The spec, in the developer guide (§4.2) | 1 |
| P6.2a | The spec's input limits ("at most 11 inputs", "at most 5") checked against the generator's cap, the wiring and the editor; an 8-data Mux's editor limit (§4.2) | 1 |
| P6.3 | The random circuits and their walks (§4.3) | 2 |
| P6.3a | The random circuits: wireless nodes on three labels, Tx and Rx by mode (§4.3) | 2 |
| P6.3b | The random circuits: the eight building-block ICs (§4.3) | 2 |
| P6.3c | The random circuits: memory clocks from their own outputs and from inputs (§4.3) | 2 |
| P6.3d | The random circuits: ripple chains past the round budget (§4.3) | 2 |
| P6.3e | The temporal and edit walks, the failure report (§4.3) | 2 |
| P6.3f | The random circuits' three checks whose mutants were never re-run: wireless receivers, memory clocks' own outputs, ripple chains (§4.3) | 2 |
| P6.3g | P6.3e's history sentence about the 25 µs grid, which has no evidence (§4.3) | 2 |
| P6.63 | The oracle's random-circuit walk on the reference: `makeRandomCircuit` and `randomCircuitWalk` drive master only, so the walk runs on the reference too (§4.3) | 2 |
| P6.4 | The reference: reading the circuit, flattening, aliases, wireless, two drivers, IC boundaries (§4.4) | 2 |
| P6.4a | The reference: flattening ICs from their definitions, pins from its own reader (§4.4) | 2 |
| P6.4b | The reference: an empty wireless label is no channel (§2.2; §3.5, K15; P6.D34) | 2 |
| P6.4c | The reference: an unconnected IC input read from its inner input element, without the loader (§2.13; §3.5, K16) | 2 |
| P6.4d | The reference netlist: a nested IC built with its ports (§4.4) | 2 |
| P6.4e | The reference's IC definitions keep their elements' keyed parameters, a truth table's included (§4.4) | 2 |
| P6.4f | An embedded IC, its definition stored in the `.panda` file, flattened by the reference rather than read as an error (§4.4) | 2 |
| P6.4g | The second `.panda` reader: the format it covers, its independence from the loader, the IC and wireless cases (§4.4) | 2 |
| P6.62 | `PandaFile.cpp` repeats the app's pin order (`serialId`, `precedes`), each commented "as the app orders pins": the reader's order is checked against the app's (§4.4) | 2 |
| P6.4h | Which bytes define an IC: the bytes each instance was built from, or the bytes the document holds now (§4.4) | 2 |
| P6.4i | The reference's error set: reader limits and driver conflicts through one `recordError`, and the warning numbers (§4.4) | 2 |
| P6.4j | App defects found by reading P6.4f's analysis, none run: blob renames, shared base names, copies beneath a blob (§4.4) | 2 |
| P6.5 | The kernels checked three ways (§4.5) | 2 |
| P6.5a | The tag rule in the kernel checks, computed apart from `readBothWays` (§4.5; §3.5, K20) | 2 |
| P6.5b | The kernels not yet checked against `master` or the sweep: the sequential kernels on memory, the mux, demux and truth tables (§4.5) | 2 |
| P6.6 | The reference: rounds by cause, memory, loops, pulses and divergent Unknowns, trips, the budget (§4.4) | 2 |
| P6.6a | Hand-written tests §4.4 lacks: the possible rise, a tag change, a trip and an unsettled cone, an unconnected IC input (§3.5, K22) | 2 |
| P6.6b | A zero-delay loop's event: its inputs Unknown in A, or together (§2.7; §3.8, K25) | 2 |
| P6.6c | The rules P6.6 left untested: pulses due at a trip, the state's pulses, a loop branching on a divergent input (§2.8, §2.9) | 2 |
| P6.6d | How an Unknown on a way counts toward a pulse (§2.8) | 2 |
| P6.6e | A D flip-flop element and the gate-built one disagree when one cause moves their data and raises their clock (§2.6, §4.4) | 2 |
| P6.6f | How each kind of Unknown is read, and what judges it: standing, value, or mark (§2.3, §2.8, §4.6, §4.10) | 2 |
| P6.6g | Holes where an Unknown that stands for a level gives a different level downstream than its completion (§2.3, §4.4) | 2 |
| P6.48 | Reading: a node inside an IC has no delay, since the caller names only the top level's delays (§4.4) | A |
| P6.49 | Reading: with A alone, a loop's end is one in every order, and it is the fallback's end (§2.7, §2.8) | A |
| P6.50 | Reading: an untimed change is seeded at the time the last tick reached (§2.12) | A |
| P6.51 | Reading: a publication pending at a mode switch is kept and lands at its time, in both modes (§2.14) | A |
| P6.52 | Reading: a clock a rebuild adds starts at its waveform's level at the current time (§2.11) | A |
| P6.53 | Reading: a memory node whose input count changes keeps its id and output count (§2.14) | A |
| P6.54 | Reading: a new node in a zero-delay loop starts at what the passes give it (§2.14) | A |
| P6.55 | Reading: the round budget stops the instant; its due publications land at the next instant's start (§2.9) | A |
| P6.56 | Reading: "warned once" is once per run, at its first trip | A |
| P6.57 | Reading: a trip's Unknown is read as plain, not divergent | A |
| P6.58 | Reading: a divergent input that did not change takes its levels only where the node has an event or a pulse (§2.5) | A |
| P6.59 | Reading: a covering mark crosses delays and gates and stays while the slot keeps its Unknown (§2.8) | A |
| P6.60 | `testLevel1JkComponentResetsAndHoldsAndRacesToSet`: the set reads Unknown under the literal §2.7 (§4.4) | A |
| P6.61 | `testGateBuiltCounterRacesAtItsFirstEdge`: the gate-built counter reads Unknown on clean pulses (§4.4) | A |
| P6.7 | The reference: clocks, ticks, delays and ties, settles, copies (§4.4) | 2 |
| P6.7a | A clock's delay as a phase, in the reference's clock (§2.11; §3.5, K18; §3.7, R8; P6.D36) | 2 |
| P6.7b | A hand-written test for §2.12: a source seeded back to its published level drops its pending publication (§3.5, K22) | 2 |
| P6.7c | Whether a tie merge from an old Unknown needs its pulse (§2.10) | 2 |
| P6.7d | The questions P6.7 and P6.8 raised, ruled and stated in §2 (§2.10 to §2.14) | 2 |
| P6.7e | P6.7's "no covering rule fails its test", which reads as a surviving covering-rule mutant that the row does not name (§2.10) | 2 |
| P6.7f | The clock's phase rule (P6.7a) in the engine and the editor: `ClockTiming::reset`, the display, `TestClock::testResetClock`; its test asserts §3.7's 13 delays (§2.11) | 2 |
| P6.8 | The reference: rebuilds, an IC's state, the mode switch (§4.4) | 2 |
| P6.46 | A clock's next edge is `reference + node.half`, so a rebuild that changes the frequency keeps the old reference (`Tests/Common/ReferenceSimulator.cpp`) | 2 |
| P6.47 | `atMostInFlatOrder` makes Error incomparable with Unknown, which the spec's rule that a tag changes no order rules out (`Tests/Common/ReferenceKernels.cpp`) | 2 |
| P6.8a | Hand-written tests for §2.14: a new combinational node at a rebuild, a morphed node (§3.5, K22) | 2 |
| P6.8b | The reference: an unlock's flip reaches its readers before an edge due at its time (§2.11) | 2 |
| P6.8c | The five items that change `keyOf` and §2.14's survival rule, each separately (§2.14) | 2 |
| P6.9 | The exact rounds, on random feedback circuits with ICs, on every run (§4.6) | 3 |
| P6.10 | The every-order oracles, four draws, and the detector (§4.7) | 3 |
| P6.10a | The delayed every-order draw's pass criterion for its nine unsound outputs in three circuits (§4.7) | 3 |
| P6.11 | Memory over every order (§4.8) | 3 |
| P6.11a | Memory over every order with non-levels among the patterns (§4.8; §3.5, K21) | 3 |
| P6.12 | The levels an Unknown stands for, at the loop settles that start from or read one (§4.9) | 3 |
| P6.13 | The exact oracle with delays (§4.10) | 4 |
| P6.13a | P6.13's probe citation, `b28bb61ad`, is not on this branch, and the probe is gone (§4.10) | 4 |
| P6.14 | The spec's traces, pinned; the causes file; the examples walked (§4.11) | 4 |
| P6.15 | The list of differences from `master`'s engine (§4.15) | 4 |
| P6.16 | Every step of every shipped walk against every order, each loop settle checked, in CI (§4.12) | 5 |
| P6.17 | The five values at step 87 of the 8-bit stack pointer's walk, decoded (§4.13) | 5 |
| P6.18 | Larger and more numerous loops at the work limit (§4.14) | 5 |
| P6.19 | The developer guide's section on the oracles and how to run them; the tests' README | 5 |
| P6.19a | The 2026-11-04 validation table's verdicts for P6.6 to P6.24, which say "reference not built" and are stale (§7) | 5 |
| P6.20 | Algorithm B's termination with Error values: proven in the spec, asserted in the reference (§7) | 5 |
| P6.21 | No subset mask wider than its type (§7) | 5 |
| P6.22 | Each cap at its exact value (§7) | 5 |
| P6.23 | The search over subsets against every order past seven events (§7) | 5 |
| P6.24 | The work limit's value, 2^18 member evaluations, provisional (§7) | 5 |
| P6.25 | Whether the spec needs the covering rule (§7): decided, needed | done |
| P6.25a | The covering rule in the spec and the reference (§2.10) | 4 |
| P6.26 | The every-order walks' run time on a release build (§7) | 5 |
| P6.27 | The reset source in the reference, its draws and its tests, with plan 7's element type (§7) | 6 (carried) |
| P6.64 | The rendering baseline and the memory probe at the plan's end (plan 1's §4.7 and §4.8) | last |
| P6.65 | The restack: `05-semantics` renamed `06-semantics` and replayed over plan 5's new steps (the rules' §5) | last |
| P6.66 | The probes behind the rulings of 2026-11-11 let go, their record §3.7 and their comparison P6.7f's test (§3.7) | last |
| A | The four-state rulings and their code, on this branch (§3.4, §4.16, §6): P6.28 to P6.32, P6.36 to P6.43 | A |

Slice A is the rulings' rows. They ran on this branch between the rows of slices 2 and 3, in the order the ledger's log
records, and each has its own check. The slice rule (the plans' rules, §3) applies to the slices numbered above; the
rulings are not a stretch of their own, since each landed with its own commit and check.

| Row | Step | Slice |
|---|---|---|
| P6.28 | Ruling 1, decided: Error is a tag on Unknown; the tag rule for two causes (P6.36) (§2.0, §7) | A |
| P6.28a | Whether a change between Unknown and Error is an event (§3.5, K11) | A |
| P6.29 | Ruling 2, decided: primitives declare their forbidden rows; constructions are checked on valid rows (§2.0, §7); the check itself | A |
| P6.29a | A T flip-flop toggled from Q = ~Q = 1 reads Unknown, as a JK does (§3.5, K8) | A |
| P6.30 | Ruling 3, decided: Unknown where data changes in an edge's round, for flip-flops (§2.0, §2.6, §7) | A |
| P6.30a | The latch case of ruling 3 (§2.6) | A |
| P6.30b | The stack memory's generate-mode failure: the loop timing (§3.3, §6 P6.D29) | A |
| P6.30b1 | Dropped (P6.D30): the narrow fix for the loop timing, with the §2.7 ternary settle (P6.D29, §3.3) | A |
| P6.30b2 | Validate the narrow fix against the stack's generate test (N7, §3.3) | A |
| P6.30b3 | A non-converging loop inside an IC: no warning, and the top level's sweeps stop (§3.5, K13) | A |
| P6.30b4 | Memory writes its history in each pass of a feedback settle (§3.5, K14; §3.3, X8) | A |
| P6.30b5 | Memory fed by memory responds a tick late, held by the fixed-point skip (§3.6) | A |
| P6.30b6 | The engine fix for the loop timing, derived from and checked against the reference's rounds and loops; replaces P6.30b1 (§3.6, R3; P6.D30) | A |
| P6.30c | The memory sample refresh, a second defect found in P6.30b (§3.3) | A |
| P6.30d | The preset and clear release at an edge, and both released together (§2.6, §3.5, K7) | A |
| P6.30e | Ruling 3 at a possible edge or close (§3.5, K1 to K3) | A |
| P6.30f | Ruling 3 with data going from a level to Unknown (§3.5, K4 to K6) | A |
| P6.30g | An SR latch released from S = R = 1 in one update reads Unknown (§3.5, K9) | A |
| P6.30h | Per-kind tests of the edge rule: T, JK, SR (§3.5, K17) | A |
| P6.30i | Ruling 3's stimulus-level check for the latch, L5, which P6.30a's test list lacks (§2.6) | A |
| P6.31 | The spec amended for the algebra: §2.0 as the rules, §2.1 and §2.3 for the tag, §2.2's open-input clause (§2.0, §6) | A |
| P6.31a | The spec amended for the rulings of 2026-11-09 (§3.6, P6.D30 to P6.D34) and of 2026-11-11: the clock's phase and what the outputs show (§3.7, P6.D36, P6.D37) | A |
| P6.31b | The guide's "Four-State Logic" section and `CLAUDE.md`'s code evidence describe the strict input path P6.32 removed | A |
| P6.32 | The code for the algebra: the folds, the kernels, the blanket failure path and the start (§4.16) | A |
| P6.32a | A mutation check of each audit finding's test (§3.4) | A |
| P6.32c | The unit tests the mutation check found missing: F4 on the D and T, F10, F3a, F3b and F9 (§3.4) | A |
| P6.32b | A restart starts each kernel afresh, so it fabricates no edge (§3.5, K12) | A |
| P6.33 | Check: how often ruling 3 fires in functional runs (§2.12, P6.D12) | A |
| P6.34 | Check: how often ruling 3 fires in temporal runs with delays (§4.3) | A |
| P6.35 | Ruling on a setup window for temporal mode (§2.0): the user's, after P6.34's count | A |
| P6.36 | Ruling, decided: the tag of a result with two causes is Unknown first (§2.0, §2.3, §7) | A |
| P6.36a | The tag of a result where some reading is out of domain (§3.5, K10) | A |
| P6.37 | Warnings W1 (a hidden conflict), W2 (an unconnected required input) and W3 (a receiver with no transmitter in its scope), in the spec and the reference (§7, P6.D28, P6.D34) | A |
| P6.38 | Golden movement from the kernels' rules: the trace and pixel goldens, classified (§4.16) | A |
| P6.38a | P6.38's other trace goldens, traced one by one rather than attributed to one mechanism (§4.16) | A |
| P6.39 | Check: is the ring counter's tick-5 Unknown an oscillating loop or a defect (§7) | A |
| P6.40 | Ruling, decided: keep Unknown at power-on, §2.4 (§6 P6.D5, §3.4) | A |
| P6.40a | Comments that still state the start P6.40 removed (§3.5, K24) | A |
| P6.41 | The full suite after the power-on ruling: the JK and feedback classes fixed (§4.16) | A |
| P6.42 | The counters get a reset input (§6 P6.D27) | A |
| P6.42a | Mutation check for the counters' power-on tests (§4.16) | A |
| P6.42b | Generate mode's six non-counter classes: differential vectors warm up (§4.16) | A |
| P6.42c | P6.42a's mutants, rebuilt and shown to fail (§4.16) | A |
| P6.42d | Generate mode for the SV tests and P6.42b's warm-up fix, checked in a workflow and not only a developer's run (§4.16) | A |
| P6.44 | The SystemVerilog export starts a feedback gate at 0, where the engine starts it Unknown (K23) | A |
| P6.45 | The SystemVerilog export seeds Mux and Demux outputs to 0, against its own comment | A |
| P6.43 | The invalid element's display: `Element::isValid` colours its downstream wires Error; the spec does not say what it outputs (§3.4) | A |
| P6.43a | An output shows Unknown and Error apart from 0 and 1, by a mark over its picture (§2.16; §3.5, K19; §3.7, R9; P6.D37) | A |
| P6.43b | The marks P6.43a left: the LED, the segment display and the sound outputs at Unknown and Error (§2.16) | A |
| P6.43c | The Debian i386 job's atlases for the antialiased mark rows, and a custom picture on slot 18 at Unknown, under the mark (§2.16) | A |

## 6. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P6.D1. One spec for both modes, and the simulation split by layer:** the semantics and their oracles (this plan),
  the core (plan 7), temporal mode in the application (plan 9). Functional mode is the spec with every delay zero and
  the clocks on wall time. The spec starts from the rules of `temporal-engine` with its review's corrections and the
  amendments since, each re-examined here, and the core is written once, data-oriented, with no object engine first.
  Basis: the user's rulings of 2026-10-04 (the corrected rules, written once) and 2026-10-21 (the split by layer, with
  the restart's write-up).
- **P6.D2. The spec is a section of the developer guide, written before the reference;** a rule changes there first,
  then in the oracles, the reference and the core. Basis: read (the developer guide is where `master` documents its
  engine and its four-state logic); the plans' rule that the semantics come before the code (`PLAN_rules.md`, §2).
- **P6.D3. A test-only reference simulator, itself checked against exact oracles written apart from it,** not a
  second engine in the product. Basis: measured on the branch (the reference shared three of the core's pulse-model
  defects, which the lockstep could not see; an exact-rounds oracle written apart found 94 unsound outputs in 1,500
  random feedback circuits, and checking every order of every step of the 102 shipped walks found 6,522 contradicted
  values in 18 of them); the user's ruling of 2026-10-04.
- **P6.D4. Rounds read by cause, as §2.5 to §2.8 state them:** where the orders of independent changes disagree the
  result is Unknown, a simultaneous latch release included; nothing depends on evaluation order or canvas placement;
  pulses move at will; memory and loops take every value of a pulsing input; a merged Unknown stays divergent until the
  instant ends; a temporal tie publishes its merge. Basis: measured on the branch (§3.1 on 104 circuits; §3.2 for the
  pulse model, with the price of §2.15); the user's rulings of 2026-10-16 and 2026-10-20.
- **P6.D5. Combinational nodes power on Unknown;** sources, clocks and memory as before. Basis: measured on the
  branch (21 of 104 circuits tripped, oscillated or stayed Unknown under the old start; Unknown removed every power-on
  trip and oscillation without changing a component); VHDL and Verilog start at Unknown; the user's ruling of
  2026-10-16, and the user's ruling of 2026-11-03 that keeps it (P6.D26).
- **P6.D6. Every kernel reads a non-level both ways:** Unknown where a reading is Unknown or an Unknown input decides
  the disagreement, else Error. Basis: tested on the branch (the sweep of §4.5 found the old combiner and two Mux and
  Demux shapes non-monotone; under this rule only the kept clock's pairs remain); the user's rulings of 2026-10-16 and
  2026-10-20. Its tag form is P6.D23, and its blanket-failure part is P6.D22.
- **P6.D7. Junctions, IC pins and wireless links alias the slot that drives them,** inside loops too. Basis: measured
  on the branch (a junction or an IC pin that cost a delta step let the drawing decide a race); the user's ruling of
  2026-10-16.
- **P6.D8. A net with more than one driver reads Error and warns:** a Tx label duplicated by a file or a paste, an Rx
  that a wire also reaches, two wires into an input. Basis: read (a duplicated label and an input reached by two wires
  were one fault under two rules; the review of `temporal-engine` found four places that resolved wireless channels and
  disagreed); the user's ruling of 2026-10-16. Plan 8 makes the exporters refuse such a net.
- **P6.D9. An instant trips only when its rounds repeat a state,** the memory that cycled storing Unknown, the state
  including the round's pulses; a budget of 1,000 rounds with its own warning. Basis: measured on the branch (without
  the pulses in the state, a transparent latch passing its own pulse back ran all 1,000 rounds and ended at 0 where
  every order latches 1; with them it tripped at round 3; under the old cap, flip-flops sampled a cone that had not
  settled); the user's ruling of 2026-10-16.
- **P6.D10. Memory stores what every order of its input changes agrees on,** Unknown where they disagree, an input
  that may pulse taking every value at every step. Basis: measured on the branch (data changing at a flip-flop's edge
  got three answers from the core's parts; every order changed 17 shipped circuits under the walk and none when one
  input changes at a time); the user's rulings of 2026-10-16 and 2026-10-20.
- **P6.D11. A zero-delay loop follows every order of its events, within a work limit** named apart from the round
  budget, with counted fallbacks past it. Basis: measured on the branch with temporary checks (the search over subsets
  equalled the permutations at six and seven events on every tick of 20 random loops, and agreed with the old subset
  merge on about 106,000 values; the shipped examples' loop settles having two to five events, except the three counters' (§4.14), which the second tier answers);
  the user's ruling of 2026-10-19. The limit's value is provisional (P6.24), and eight events and more are
  unchecked against permutations (P6.23). The engine does not yet follow it (§2.7, §3.3).
- **P6.D12. Time-ordered ticks:** a functional tick runs user changes and clock edges in time order, each distinct
  time an instant; a temporal tick runs the user's changes first. Basis: measured on the branch (the trips after
  power-on were setup violations from a click and a clock edge in one tick; `master` toggles each due clock at most
  once per tick, so a clock above 500 Hz runs slow); the user's ruling of 2026-10-16.
- **P6.D13. In temporal mode clocks are event sources in simulated time;** the speed only maps simulated time to wall
  time. Basis: measured on `temporal-engine` (a 1 kHz clock into a T flip-flop: 100 transitions at normal speed, none
  at 1 ns per tick); the user's ruling of 2026-10-03/04.
- **P6.D14. A settle's hold moves a locked temporal clock's phase,** as it does every clock's. Basis: tested on the
  branch (a clock locked across a settle and unlocked after a rebuild matches a never-locked twin); the user's ruling
  of 2026-10-17.
- **P6.D15. An unlock drops the missed edges:** the clock shows the level its schedule gives. Replaying them was
  rejected (a 1 kHz clock locked for an hour owes 7.2 million), and so was a pause, which would shift only the locked
  clock and change temporal mode. Basis: tested on the branch against a never-locked twin, after an odd and an even
  count of missed edges; the user's ruling of 2026-10-17.
- **P6.D16. A mode switch keeps every value,** Unknown included, and seeds nothing. Basis: measured on
  `temporal-engine` (a mode switch reset the circuit, and so did visiting another tab afterwards); the user's ruling of
  2026-10-16.
- **P6.D17. An unconnected IC input reads the level of the input element it stands for;** a clock pin, required,
  reads Unknown. Basis: tested on the branch (the switch, button and rotary boundaries; ten scene goldens changed, a
  connected clock pin's default from Error to Unknown); read (copying the declared default instead would leave an
  unconnected switch pin Unknown, since switches declare none); the user's ruling of 2026-10-19.
- **P6.D18. A power-on reset source,** Active through the power-on instant in functional mode and for its width in
  temporal mode, not asserted again by a rebuild. Basis: measured on the branch (two shipped counters stayed Unknown
  for good after an all-off power-on) and read (Logisim and Digital break a latch's symmetry at random or by their
  settle order; Digital adds a reset gate); defining every power-on state instead was rejected (§3.1); the user's
  ruling of 2026-10-16. Plan 7 lands the element whole.
- **P6.D19. Rebuilds and power-on fabricate no edge:** survivors keep their outputs and state, a new combinational
  node takes its result, a fresh memory node samples without an edge. Basis: tested on the branch (the review's shrunk
  gate fabricated an edge in temporal mode; its test, turned round, passes on the branch's core and reference); among
  the amended rules the user approved on 2026-10-16.
- **P6.D20. Tests for what the evidence did not reach,** each built here: the exact oracle with delays, before
  temporal mode is offered; the search over the levels an Unknown stands for; every order of the walk steps where more
  than seven inputs change; random circuits with ICs; the decoded case; larger loops at the work limit; and the
  every-order walks in CI on a release build, in a workflow started by hand on the pushed branch if they are too slow for every push. Basis: the pulse
  analysis's own list of what its evidence did not reach (§3.2); the user's ruling of 2026-10-20; the release build at
  the user's word of 2026-10-21 ("as long as it built on release mode it should be fine to run them in CI").
- **P6.D21. A clock reaching a divergent Unknown may have seen an edge,** so its memory node stores Unknown (§2.10).
  Basis: the exact oracle with delays, run as a probe on the branch (its findings in `b28bb61ad` on `gpu-canvas`),
  found the core and the reference holding where the flip-flop may be 0 or 1 (§4.10); the user's "yes" of 2026-10-21.
- **P6.D22. One algebra, read both ways (§2.0).** Every node computes the function of its inputs that every
  completion of its Unknown inputs agrees on; an open input reads its default; the out-of-domain combinations output
  Unknown; no node fails as a whole. It extends P6.D6 to the open inputs of §2.2 and makes the two readings of an
  uncertain edge the same rule as data. Basis: read (the gate tables of IEEE 1164 and Kleene's logic, and the
  standards' disagreement on edges) and the user's agreement to the single algebra on 2026-11-03, which also covers the
  clock reading that §2.0 states (a clock that goes Unknown then Active). Decided 2026-11-03: the spec amendment (P6.31)
  and the code (P6.32) follow it.
- **P6.D23. Error is a tag on Unknown; the tag of a result with two causes is Unknown first** (P6.28, P6.36). An
  Error stays on a result only where every deciding input carries it. Basis: a ruling of 2026-11-03 (the user's
  choice B for the tag, and choice 1 for the two-cause rule); the single algebra (P6.D22). Consequence: an AND of an
  Error and an Active is Unknown with the tag, where `master` and §2.3's earlier text gave Error.
- **P6.D24. A primitive's table declares its forbidden rows as Unknown; constructions are checked on the valid rows
  only** (P6.29). Basis: read (textbook and datasheet practice: S = R = 1 is forbidden; a JK's preset-and-clear state
  is indeterminate; a physical race depends on delays a zero-delay netlist does not have); the user's "yes" of
  2026-11-03. The alternative, that every row of a construction defines the primitive, was rejected because a forbidden
  row would then depend on which build was written.
- **P6.D25. Unknown where data changes in an edge's round, for flip-flops and latches** (P6.30, P6.30a). The stored
  value is Unknown where the old and new data give different levels, as a real flip-flop gives on a setup violation.
  Basis: the user's choice A of 2026-11-03. Measured: the flip-flop change moved 16 trace goldens, memory elements only
  (`819c68eb1`); the latch change moved 49 entries of `elements.txt`, all level to Unknown. CLAUDE.md's setup and hold
  line says so (`9c335aa42`). The preset and clear release at an edge (§2.6) is part of the same ruling and is not
  built (P6.30d).
- **P6.D26. Combinational outputs power on Unknown (§2.4),** the rule P6.D5 states. Basis: the user's ruling of
  2026-11-03 (P6.40: keep Unknown; the settle-friendly start was the alternative, not taken). Consequences the branch
  handled: the JK fixture resets by its asynchronous clear (`45bbe1b2a`); the ring oscillator tests drive the ring
  (`8329317e6`); the counters got a reset input (P6.D27). The settle budget was checked and is not the cause of the
  JK and feedback failures (P6.41).
- **P6.D27. The two counters get a synchronous reset input** (`level5_up_down_counter_4bit`,
  `level5_modulo_counter_4bit`). Basis: the user's choice (b) of 2026-11-03 among three: test power-on Unknown and seed
  the state, add a reset input, or seed the state in the fixtures. Cascades: the counters' embedding circuits are
  regenerated (the CPU levels), and no other IC embeds them. The reset is gated into each D path; the SV harness
  clocks the reset preamble, since a synchronous reset needs an edge (`71b44c626`).
- **P6.D28. Warnings** (P6.37): W1, a hidden conflict (a tagged Unknown decides a node and a plain Unknown decides it
  too), raised dynamically, once per node per build; W2, an unconnected required input, raised statically at the build,
  not for an optional input. Basis: the user's ruling of 2026-11-03 (a dynamic warning; W2 yes).
- **P6.D29. The narrow fix for the stack's loop timing (P6.30b): a round barrier with the §2.7 ternary settle for loops
  whose inputs changed, up to five events, with its known gaps (§3.3).** Chosen by the user on 2026-11-04 (option 1 of
  two; the barrier alone was rejected, N2 to N5). Status: chosen, not built, not validated for the stack's test (N7).
  It overlaps P7.5 and P7.14, which the user accepted. Basis: measured by probes (N1 to N5); the spec's §2.5, §2.7 and
  §2.15. Superseded on 2026-11-09 by P6.D30: N7 refutes the design as probed.
- **P6.D30. The reference first, then the engine fix that matches it (P6.30b).** The reference's rounds by cause and
  ternary loops (P6.6, P6.7) decide the disputed values (N7's goldens, P6.30c's six, the step-9 Unknown), and the engine
  change for the stack's loop timing is derived from and checked against them. Basis: the user's ruling of 2026-11-09
  (the most proper of the open options); measured by probe (§3.6, R3: the stack's ICs are file-backed, and N7's step 9
  is both overrides released together at an edge, which §2.6 reads Unknown).
- **P6.D31. A clock that goes Unknown then Active may rise (§2.0).** Basis: the user's ruling of 2026-11-09, confirming
  the single algebra's reading (open decision 4); tested (§3.6, R4: the "no edge" reading breaks the flat order, and
  HEAD already reads both ways).
- **P6.D32. The tag is decided by the inputs only (P6.36a):** an out-of-domain reading is an untagged Unknown, so a tagged
  input that alone decides between it and a level tags the result. Basis: the user's ruling of 2026-11-09; tested
  (§3.6, R5; HEAD gives these values).
- **P6.D33. A tag change is no event (P6.28a):** its readers recompute their tags; no edge, sample, race or pulse.
  Basis: the user's ruling of 2026-11-09; tested (§3.6, R6).
- **P6.D34. An empty wireless label is no channel; a receiver with no transmitter in its scope warns (W3, P6.4b).**
  Basis: the user's ruling of 2026-11-09; read (the app's every wireless path skips an empty label; a receiver's input
  is optional, so W2 does not cover it, §3.6, R7).
- **P6.D35. `9f168bd01` (the latch close) is kept, and the docs commits of 2026-11-04 are folded into one.** Basis: the
  user's ruling of 2026-11-09 (open decisions 1 and 2); read and checked (§3.6, R1 and R2).
- **P6.D36. A clock's delay is a phase (P6.7a):** HIGH at t when `(t - d · P) mod P < P / 2`, powering on at that
  level, its edges the changes after time 0. The stored value is kept, and the editor shows its reduction. Basis: the
  user's ruling of 2026-11-11 (open decision 1); tested (§3.7, R8: HEAD is a phase shift only for -0.5 < d ≤ 0, and
  the narrowed range fixes neither end of the editor's own range).
- **P6.D37. An output shows Unknown and Error apart from 0 and 1, by a mark (P6.43a):** a multi-input LED shows its code
  only when every input is a level, a segment display each segment by its own value, and a sound output plays on
  Active only (§2.16). Basis: the user's ruling of 2026-11-11 (open decision 2); tested (§3.7, R9: the LED's colours
  include the wires' Unknown and Error hues, and HEAD's multi-input LED shows codes its inputs do not give).

## 7. Claims to check and open questions

- **Algorithm B's termination with Error values** (P6.20) was argued on the branch, not proven. The proof the spec
  states: A starts from a state that the old inputs hold fixed and lowers the changing inputs to Unknown, so with
  monotone kernels each member moves at most once, down to Unknown; B raises them to their new values from A's fixed
  point, so each member moves at most once, up from Unknown. Its premise, monotone kernels in the flat order, is what
  the sweep of §4.5 checks; the reference asserts that no member moves twice within A or within B.
- **No subset mask wider than its type** (P6.21): `1 << count` above 31 is undefined, and on the branch nothing bounded
  the count but the cost. A settle whose events the work limit could never cover goes to the next tier before any mask
  is formed, asserted.
- **Each cap at its exact value** (P6.22): the round budget, the loop's work limit and its tier's own limit, the four
  inputs that move at will, and the exact oracle's 64 rounds and 2^17 states, each tested one below, at and one above.
  Random transients rarely meet a cap exactly, and plan 7's lockstep does not compare work counters.
- **The search over subsets against every order past seven events** (P6.23): checked at six and seven events only, on
  the branch, since the reference's permutations stop there; past seven, sampled orders.
- **The work limit's value** (P6.24): 2^18 member evaluations is provisional; the Johnson, ring and modulo counters' settles exceed it under A then B per event, and the second tier answers them. Plan 7 times
  the loops of §4.14 on its core; if the limit moves, it moves in the spec first.
- **A covering rule for a delayed node's pending level under a divergent change** (P6.25): decided, the rules need
  it; the exact oracle with delays found it missing on the branch (§4.10), and the spec takes the rule of §2.10. The
  covering rule's implementation is P6.25a, not built.
- **The every-order walks' run time on the reference** (P6.26), measured on a release build, which decides whether
  they run on every push or in a workflow started by hand; if the reference is too slow even for that, a reference that visits
  only the units that read a change is measured against the current one, slot by slot, before it replaces it.
- **The reset source in the reference** (P6.27): its reading, its draws in the random circuits and its tests land with
  plan 7's element type; the spec states its rule now.
- **Ruling 1 (P6.28): decided, Error is a tag on Unknown** (§2.0): the user's choice B on 2026-11-03. Its two-cause
  rule is P6.36. The code is P6.32.
- **Ruling 2 (P6.29): decided, the table declares its forbidden rows** (§2.0): the user's "yes" on 2026-11-03. Open:
  the construction check on the valid rows, which needs the valid-row builds and is not written.
- **Ruling 3 (P6.30): decided, Unknown where data changes in an edge's round** (§2.0, §2.6): the user's choice A on
  2026-11-03. Open: the latch's stimulus-level check (P6.30a, L5), the preset and clear case (P6.30d), and the Unknown
  enable (P6.30a, L8).
- **The stack memory's generate-mode failure (P6.30b): open.** The reference comes first (P6.D30); until the engine fix
  lands, `StackMemoryInterface` fails in generate mode (91 of 92 classes pass) and the failure is recorded here, not
  removed. The narrow fix as probed (N7, 2026-11-04) does not pass the stack's test and changes 27 goldens, so it is
  refuted as designed; its step-9 Unknown is the spec's answer (§3.6, R3), and the other 26 goldens wait for the
  reference. A memory node fed by another responds a tick late, held by the fixed-point skip (P6.30b5, §3.6). The
  stale sample (P6.30c) is a second defect. Its clean prototype changes six trace goldens (`level3_register_1bit`, `level4_ram_4x1`, `level4_ram_8x1`, `level5_program_counter_4bit`,
  `level6_program_counter_8bit_arithmetic`, `level7_cpu_program_counter_8bit`) in the full suite, so "no other class
  fails" does not hold for it; the validation patch with a clock-refresh control is not run.
- **Ruled: the tag of a result with two causes (P6.36, decided 2026-11-03: Unknown first).** The value is Unknown in
  every such case. A deciding input is an Unknown whose reading as Active or as Inactive changes the result. A result
  carries the tag Error only if every deciding input carries it: an Error with an Active gives Error, an Error with a
  plain Unknown gives a plain Unknown, and an Error that does not decide (AND of an Error and an Inactive) gives
  Inactive, untagged. The ranking is the one of decision 1 (Unknown first). Where the tag is dropped while a tagged input
  decides the result, the warning W1 of §2.0 names the node, so a conflict hidden behind another unknown is still
  reported.
- **Setup window for temporal mode (P6.35):** whether a near miss within a delay is an Unknown (§2.0). Not decided. It
  waits for P6.34's count, and if a window is added, the spec states it first (P6.D2).
- **Ring counter (P6.39):** `level4_ring_counter_4bit` reads all Unknown at tick 5 and the flag register
  (`level7_flag_register`) at ticks 0 to 2, after both were defined. Whether that is an oscillating combinational loop
  (Kleene's Unknown, correct) or Unknown re-entering stored state (a defect) is not checked. A defect is fixed in the
  core, not the golden.
- **The invalid element's display (P6.43):** `Element::isValid` colours downstream wires Error and the spec says nothing
  about an invalid element's outputs. Either the spec states the rule for the display or the display follows §2.0's
  "no node fails as a whole".
- **The JK and SR out-of-domain outputs and the counters' reset:** decided (§2.0, P6.D27); their mutation checks are
  P6.32a and P6.42a.
- **Warnings (§2.0, P6.D28, P6.D34):** W1, W2 and W3 (a receiver with no transmitter) are decided; their checks and
  code are P6.37.
- **The corner-case review's rulings (§3.5): decided 2026-11-09 (§3.6):** the out-of-domain tag (P6.D32), the tag change
  (P6.D33), the empty label and W3 (P6.D34). The review's defects (P6.30d to P6.30g, P6.29a, P6.32b, P6.30b3) have
  proposed fixes there, none built. The spec section of the developer guide takes the rulings of 2026-11-09 (P6.31a).

## 8. Risks

| Risk | Mitigation |
|---|---|
| The reference and plan 7's core share a misreading of the spec | The oracles, written apart from both and exhaustive where they can be; the traces with every difference named; the `temporal-engine` review's measured cases as tests |
| Gate-built latches change for users: a simultaneous release reads Unknown, gates power on Unknown | Certain; the two counters got a reset input (P6.42); the examples get a reset source or an enable (plan 7); the release notes |
| Unknown where independent changes race: a waveform column changing a clock and its data, an MCP batch, a function hazard into a latch | Certain; the release notes and the developer guide (plans 7 and 9) |
| Reading by cause costs more where independent changes meet | Bounded per node (2^11 readings) and per loop (the work limit); timed on plan 7's core |
| The stack's generate-mode test fails until the loop timing lands | Recorded as failing (§3.3, §7), not hidden; the narrow fix (P6.D29) was refuted by N7, and P6.D30 (the reference first) replaces it |
| Algorithm B does not terminate with Error values, or a subset mask overflows | The proof and its assertion (P6.20); the tier before any mask (P6.21) |
| A cap is off by one | Each cap tested at its exact value (P6.22) |
| A zero-delay ring of more than about 500 memory nodes spends the round budget every instant | The budget bounds each instant; a deadline between instants bounds a tick in both modes (plan 7), which times the worst single instants |
| The reference is too slow for the every-order walks | The workflow started by hand; a faster reference only once it equals the current one slot by slot (P6.26) |
| A test of a loop or an oscillator hangs on a mutant | Every such test has a timeout |
| A later fix on an earlier plan's branch, or on the plan in progress, moves a trace golden | The causes check fails until the fix's commit updates the file (§4.11) |
| A ruling's test passes without pinning its rule | Each audit finding's test broken once (P6.32a); the preset and clear case (P6.30d) before the change is claimed |

## 9. What other plans take from plan 6

- **Plan 7:** the spec its core implements; the reference and the oracles its core is checked against (the lockstep
  on the random circuits, the exact rounds from the core's state, the kernel checks on its own kernels, the every-order
  walks); the spec's trace goldens, which the core must match, and the causes file and the list of differences, which
  its switch matches and its release notes take; the random circuits, for its lockstep and its fuzzer; the hand-written
  cases, run in lockstep; the reset source in the reference (P6.27); each logic type's delay for the reference to
  read; the timing that sets the work limit (P6.24). The two counters' reset input is done on this branch (P6.42), so
  plan 7 does not take it. The round barrier and the ternary loop settle are plan 7's core work too. The narrow fix
  (P6.D29) was chosen on 2026-11-04 and refuted by N7 before it was built; P6.D30 replaces it, and this branch builds
  the reference's rounds first. Plan 7's P7.5 and P7.14 overlap the loop timing. The clock's phase (P6.D36), which
  its clock follows, with `TestClock::testResetClock` and the editor's display of a delay beyond ±0.5.
- **Plan 8:** the spec's start, which the SystemVerilog export follows (gates in loops unseeded), and the two drivers
  that read Error, which the exporters refuse; its differential compares with plan 7's core, which runs in lockstep
  with the reference. The generate-mode differential vectors come from the engine's own outputs (§3.3, F1), so plan 8
  needs an independent expectation before it can judge a loop-driven circuit.
- **Plan 9:** the exact oracle with delays, which agrees with the reference before temporal mode is offered; the
  examples' lessons: a free-running ring needs an enable (its ring oscillator is saved with the enable off), and the
  first JK's inner flip-flop oscillated under a 5 ns delay from a Not's start value.

## 10. The branch's work, as evidence

Each step was built on `gpu-canvas`, where its commits show the change and its tests; plan 6 writes its own on
`master`, as test code, with no core beside it. A hash is the branch's, kept read-only.

| Step | Commits on the branch |
|---|---|
| The reference simulator, first form | `0f02feb1e` |
| Invalid inputs read both ways | `3df5cd3d6` |
| The random circuits and the lockstep | `bd525357a`, `e1403720c`, `7bce09d33`, `0150f6a2e` |
| The traces behind an engine, a display's trace, the causes | `49da1eb9a`, `c0681583a`, `075d1fab3`, `10d345a9b`, `e497e80e5`, `81e6b174a` |
| Power-on Unknown and both-way reading | `4df8fb80a` |
| Aliases and two drivers | `b1995103f` |
| Rounds by cause | `47b421d94` (the reference), `a047d38e1`, `24972f49e`, `4c9811bc2` |
| Time-ordered ticks; a temporal start with no change due | `2985a993a`, `805b8b7d8`, `3dd7a4d15`, `0cdec44a0` |
| The reset source | `b663552d1` |
| Rebuilds keep outputs; an IC's state in the reference | `b5351b44a`, `799cdb274` |
| Locked clocks | `487fd6c60`, `1fbc8fbe6` |
| The IC boundary | `f3537ad80`, `712dcf1bf` |
| Loops in every order; memory in every order; no example at the fallback | `3f2d4cf3f`, `c484f14d6`, `c7a4a52bc` |
| The input limits | `cd9054327` |
| The pulse model's correction, with the exact rounds | `1b1f81e76` |
| The kernel sweep | `574d2db44` |
| Every step of every walk against every order | `0d4e6b9c3` |
| No walk trips or reaches the budget | `fbaabc14b`, `7da9e861b` |
| The exact oracle with delays, as a probe | `b28bb61ad` (on `gpu-canvas`) |

The every-order oracles of §4.7, the detector, the per-event loop check and the decoded circuits were scratch probes
of the pulse analysis, never committed. The branch never built the exact oracle with delays, the search over the
levels an Unknown stands for, the subset search over a step's changed inputs, random circuits with ICs in the oracles,
or the larger loops.
