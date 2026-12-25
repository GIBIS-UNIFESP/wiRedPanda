# Plan 8: export fidelity

The SystemVerilog export is synthesizable (the tests run it through yosys); the Arduino export is a sketch that runs in
real time. This plan puts both exporters on plan 7's netlist builder, so they read the circuit the simulator reads;
makes the SystemVerilog export start and compute as the simulator does in functional mode; has each exporter say
where its output differs from what the application shows; checks the exports against the simulator on every run, in
CI, with a differential whose oracle cannot pass by checking nothing; and deletes the IC instances' internal
elements, whose last reader the exporters were. External corpora run through the same differential for development.
The temporal SystemVerilog export and the Arduino export's note on dropped delays are plan 9's, which adds the delays.

- **Depends on:** plans 1 to 7, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since the
  plans run one at a time, in their order (the plans' rules, §1): plan 7 (the netlist builder, with its order, its
  wireless resolution, its compiled definitions and the open-input query P8.7 builds on them (plan 7 keeps no list of
  undriven inputs: an open input reads its default, P6.D22); and the core, which the differential compares with, in
  lockstep with plan 6's reference); plan 6 (the spec's start, which the export follows); plan 5 (one shared definition
  per IC, decoded, from which the builder gives the exporters an instance's circuit, and the reference as a parameter,
  which leaves the internal elements nothing but the exporters to serve); plan 3 (each port's untranslated source name);
  plan 2's exporter fixes, which this plan keeps (truth tables that compile in SystemVerilog, identifiers from
  untranslated names, both exporters following the Tx into an Rx, an IC's channels among its own elements, every gate a
  declared variable so a module grows linearly with its circuit's depth); plan 1's text goldens, translation tests and
  memory probe.
- **Lands before:** plan 9, and any release that follows plan 7's switch: from the switch until this plan lands, the
  exports and the simulation follow different rules, so this plan follows plan 7 directly. The IC instances' internal
  elements go as its last step (§2.11).
- **Branch and ledger:** `08-export`, from `07-core` once plan 7 has landed, in slices (the plans' rules, §1 and §3).
  `LEDGER_08_export.md` has a row for every step, check and open question below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing". This
  file states plan 8's own: an export reads the circuit only through the builder; a divergence between an export and
  the simulator is either fixed or explained, and an explanation that no longer occurs fails; a check counts once it
  has failed, which for a testbench means it checked readings. Its decisions are numbered P8.D1 on.

## 1. Where `master` stands

### 1.1 The exporters

`ArduinoCodeGen` (1,443 lines) and `SystemVerilogCodeGen` (1,519) take the scene's elements in the priority walk's
order (`Scene::elements()` returns `Scene::sortByTopology`), find wireless drivers with `Scene::wirelessTxInputPorts`,
and walk each IC instance's internal elements, which the Arduino exporter sorts with the same walk. The Arduino
exporter writes the old engine's settle bound (`Simulation::kMaxSettleIterations`, 10) into its sketch's settle loop,
times clocks with `elapsedMillis`, has no notion of delays, and reads an input nothing drives, whose default is
Unknown, as LOW and says nothing; its only `// WARNING` comment is unreachable, and its one `qWarning` concerns an
element with other than one output. An export shows a status message for 4 seconds.

The SystemVerilog exporter is a structural translator: every IC exports from its gates, with no template picked by
port signature, and cross-coupled feedback gates become a `reg` with `always @(*)` and a seed, inside
`/* verilator lint_off UNOPTFLAT */`. A change to one component's emission therefore reaches every embedder: the
level-1 D flip-flop sits in 10 components, and changing its emission changed 15 goldens. Memory is
`always @(posedge clk ...)` with `if (~prst)`, so a clock going from 0 to x is a rising edge that stores D, and an x on
~Preset takes the `else` branch; `fourState` writes Unknown and Error alike as `1'bx`; yosys's `read_verilog` defines
`SYNTHESIS` unless given `-nosynthesis`. Truth tables do not compile (plan 2 fixes it).

Of the places where `master` reads a status as a level, the exporters hold two of the 74 `== Status::Active` reads
(each exporter's `highLow`) and 14 reads of `defaultValue()` (10 in the Arduino exporter, 4 in the SystemVerilog one).

### 1.2 Their tests and CI

A normal run compares the generated text and runs one hand-written iverilog testbench of fixed values,
`testTopLevelFeedbackLatchHoldsStateInExport` (plan 2's P2.28 adds a second); iverilog, yosys and verilator, the
stimulus and the generated testbenches run only with `GENERATE_EXPECTED_SYSTEMVERILOG` set, which overwrites a golden
only when every testbench passes. On a non-Linux machine without the tools they skip; on Linux a missing tool fails
generate mode. The hand-written test skips silently without iverilog on non-Linux; iverilog and vvp time out after 30 s. `TestArduino` compiles a
ripple counter's sketch with `g++` against stubs of the Arduino API and compares it with the engine, skipping without
`g++`; its differential is labelled integration and runs on every CI `ctest` run. Its truth-table sketch also runs
under simavr when arduino-cli and simavr are present (`testArduinoExportHelper`), as do `testSimavrFunctionalSimulation`
and `testArduinoSequentialMultiCycleCpu8Bit`. CI runs `ctest -LE gui` on Linux, but no workflow installs iverilog, yosys
or verilator (iverilog is a 2.2 MB download, 6.8 MB installed), so the SystemVerilog differential has never run in CI.

### 1.3 What the differential caught before

The text goldens cannot see a behavioural divergence; the differential can, and in the component library it caught
two, each now a rule for the generators (P8.D11):

- **Gated clocks.** A clock gated by a condition (`Clock AND phase`) becomes the trigger of `always @(posedge gated)`;
  when the condition changes while the clock is high, the wire glitches and iverilog takes the glitch as an edge, which
  the simulator does not, so a program counter ran one increment ahead while the cycle counter on the main clock
  matched. The divergence showed only once the data path changed: a multi-cycle CPU's hid until the CPU was made
  programmable.
- **A structural flip-flop behind a hold on its own bit.** The gate-built D flip-flop inside the 1-bit register, whose
  hold path feeds Q back through a Mux to D, made a combinational self-loop through the transparent master that
  glitches under iverilog's event-driven run while the simulator does not; the differential failed for the register and
  its six embedders while the simulator-only tests passed, so the register keeps the native flip-flop. A counter that
  embeds the same component exports cleanly, since its flip-flops' D comes from other flip-flops.

## 2. What plan 8 builds

### 2.1 Identifiers

Plan 2's fix is kept: element names from the factory's untranslated name; port names from source names, which plan
3's descriptors hold; the file header's pin names from source names, so the output does not depend on the interface language, are plan 5's
rule (P5.4), which derives an IC's pins through the boundary element they stand for. Plan 1's golden under a tagging
translator pins both generators, with the three displays (7, 14 and 16 segments, the 16-segment sketch taking the
Mega), whose port names are the case a translated name would reach first.

### 2.2 On the builder

- The builder's dependency order and its map of wireless transmitters replace `Scene::sortByTopology` and
  `Scene::wirelessTxInputPorts`, which go with their tests, and `Scene::elements()` takes the builder's order (on the
  branch 22 payload goldens then listed file-backed ICs in that order, named by this cause); the priority walk
  (`Priorities.h`), which plan 7's switch kept for the exporters, goes with them.
- A loop closed over a wireless channel, Tx to Rx, is a loop: `findFeedbackElements()` follows wires only, so such a
  loop is exported as a combinational one, x under iverilog, where the simulator settles it. The builder's Tx map closes
  it (found 2026-12-22 recreating plan 2).
- An IC instance's circuit is read from its definition, through the builder's compiled definitions, never from the
  instance's internal elements; no exporter includes the scene or the simulation.
- Both exporters refuse a net with more than one driver (P8.D8), which the simulator reads as Error; plan 2's
  exporters followed the Tx until then. Path-based inlining refuses a loop it cannot map, which never becomes a
  constant.
- The level reads of §1.1 take the builder's values: the SystemVerilog export writes a non-level as x, and the Arduino
  sketch, two-state, reads it as LOW and notes it (§2.6). An unconnected IC input reads the level of the input element
  it stands for, as the builder reads it, so no default copies a live status.

### 2.3 SystemVerilog that starts and computes as the simulator does

- Gates in loops are unseeded (P8.D1), since the simulator starts them Unknown: seeding the feedback registers, as an
  earlier finding asked when the old engine seeded them, made the export print 1 where the simulator reads Unknown.
- Muxes, demuxes and truth tables are `?:` trees, which merge x as the simulator merges Unknown; a padded Mux or a
  Demux's select past its outputs exports `1'bx` in its padding leaves, where the export wrote `1'b0` that the
  differential could not see.
- No block waits for a change that never comes: `always @(*)` runs only on a change, so a block whose inputs are
  constant, or hold their first value, keeps its seed (iverilog 12: a Mux with its select at 0 and data 0 at 1 reads 0,
  and a D latch open on a flip-flop's ~Q reads 0). The `?:` trees run at time 0. The D and SR latches and the loop gates
  need a form of their own: `always_latch` with constant inputs is refused by iverilog ("no event control") and yosys
  ("No latch inferred"), and a seeded register under it raises verilator's MULTIDRIVEN (probed 2026-12-22).
- Every event-control signal, a clock, ~Preset or ~Clear, is a variable or a constant, which a sensitivity list can
  name: plan 2 gave every gate a declared variable (P2.79), which removed the wrapping ~Preset and ~Clear had
  (`ensureSimpleSignal()`). The builder's signals keep that rule.
- The reset source is a register asserted at time 0 and released at time 1; its release at its width in temporal mode
  is plan 9's (its §2.10).
- `` `timescale 1ns/1ps `` heads every file; the commit that adds it regenerates every golden it changes (on the branch
  the line left six goldens stale).
- **Memory's Unknown in simulation-only code** (P8.D2): inside `` `ifndef SYNTHESIS ``, a memory input that is neither
  level is read both ways, as the kernels read it, so a simulation of the export reads x where the simulator stores
  Unknown, and the synthesized hardware does not change.

### 2.4 SystemVerilog in temporal mode

Plan 9's (its §2.10, P9.18): the export takes the exporting tab's mode once the application offers temporal mode, so it
lands with the delays it reads. This plan's functional output is what it keeps byte for byte.

### 2.5 The Arduino export, functional

Clocks stay on `elapsedMillis`, which honours a clock's phase (P6.D36): the first edge
falls at the phase's first change after 0, and a test covers a phase-shifted clock. Each loop runs rounds of sample, commit and settle, so
a ripple counter ripples one stage per round as the core does; flip-flops sample after the combinational settle
converges, within a bound derived from the circuit instead of the old engine's 10 (on `temporal-engine` the exporter
disagreed with the engine on sequential timing); the reset source is a flag held through the first settle.

### 2.6 Exporter notes

Each exporter returns, as data, the ways its output differs from what the application shows (P8.D5); the export writes
them into the generated file's header and shows them to the user when there are any. The Arduino export's notes: the
inputs nothing drives whose default is Unknown, which the sketch reads as LOW, found through the open-input query
P8.7 builds on the builder, so an IC's internal inputs count too (`temporal-engine`'s disclosure scanned the top level
only); a zero-delay loop that does not settle, Unknown in the application and the last of its passes in the sketch.
The note that a sketch exported from a temporal tab runs without propagation delays is plan 9's (its §2.11, P9.19),
which adds the delays it names.

### 2.7 The differential

- **One harness:** one runner for every SystemVerilog testbench, returning its output; one native `g++` harness for
  the sketch, its host shim and Arduino stubs in one copy (`master`'s ripple-counter test and the branch's sequential
  test each had their own). The simavr testbenches (`testArduinoExportHelper`'s truth-table sketch,
  `testSimavrFunctionalSimulation`, `testArduinoSequentialMultiCycleCpu8Bit`) stay where they are and keep running under
  simavr; CI installs arduino-cli and simavr with iverilog (P8.11), decided here by name, not left to the step.
- **Expected values** come from plan 7's core through the lockstep harness, the reference agreeing in-domain. Plan 6's
  warm-up (P6.42b: `kWarmupSteps` = 64 in `Tests/Common/TestUtils.cpp`, up to 64 unrecorded steps until every output is a
  level) and the `highLow` comment that cites it are removed with this plan: under x as x the six circuits must print x
  where the export does, and a check shows it (P8.9). P6.42d's package C, chosen by the user, moves the check's oracle
  (P8.9), the CI step (P8.11) and P8.D1's unseeding into plan 6, so the check and this removal land with plan 6 when
  that package does. Each holds 1, 0 or no level for each output:
  recording a reading of Unknown or Error as 0 made six sequential circuits fail (the PISO and SIPO shift registers,
  the loadable counter, the stack pointer, the stack memory interface and the flag register) where the export
  correctly printed x.
- **The oracle** (P8.D2): steps outside the simulator's exact domain are recorded per settle with their cause: a race
  (orders disagreeing, with two or more causes, at a loop or memory node), an approximation (a loop past its work
  limit) or a trip; the race needs a counter in the core and the reference, beside the loop's work-limit exits, which
  this plan adds with a test that a raced latch counts one and an unraced one none. P8.9 extends the lockstep harness to
  compare it (plans 6 and 7 compare no work counter), with its own ledger sub-row. In-domain steps compare 1, 0 or x per output, x as x (the combinational vectors expected 0 for a
  non-level); out-of-domain steps go to a per-circuit oracle file with their cause, checked both ways as plan 6's
  causes file is: every difference is explained, and an explanation that no longer occurs fails. An Error reading
  failing the test was considered and withdrawn: Error exports as x, as Unknown does.
- **A floor** of in-domain readings per output, recorded and compared exactly: a testbench that checked nothing passed
  (`PASS: 0 steps`).
- **Stimuli:** data changes are serialised on both sides, the generator changing one input per settle, the testbench
  one per delay, the clock a change of its own; the simultaneous-change vectors stay beside them. Stimuli move the
  data path, since a divergence can hide while outputs stay constant.
- **Text:** comments and test text that describe a seeded export or the deleted engine are written for the new
  exporters, and a test comment's "as the core does", which does not hold for Error, goes.

### 2.8 CI

iverilog joins every platform's jobs that run the suite (P8.D6; P6.42d's package C, the user's of 2026-12-13, widened
it from the Linux jobs and moves this step into plan 6, P8.20); the hand-written iverilog tests and the differential
fail instead of skipping where CI requires the tool, and the differential runs on every run, not only when goldens are
generated. Whether the runner image already carries iverilog was never checked, and does not matter once CI installs
it. Whether yosys and verilator join it too is settled here (P8.16), once the run time of all validation is measured
(P8.17).

### 2.9 The IC generators' rules

Every memory element is clocked from the main clock, with enables on the data side (write enable, load, increment)
instead of a gated clock; no gate-built flip-flop sits behind a hold on its own bit (P8.D11). Both are written in the
generators' notes, and the differential runs after any change to a generator, which CI makes automatic.

### 2.10 External corpora, for development

Kept outside the repository at pinned versions, never committed or redistributed, so their licences do not limit the
choice (P8.D7); run through the differential in functional mode, and in temporal mode once plan 9 adds it, with the simulator's race, approximation and trip counters
reported per corpus. In order: VerilogEval's netlist-shaped problems; the ITC'99 benchmarks b01, b02, b03 and b06,
from the I99T release itself (`cad-polito-it/I99T`, commit `8a2c3b50`, 2025-05-14; `b01.bench` 1,369 bytes,
`b02.bench` 923, `b03.bench` 4,714 and `b06.bench` 1,669), since a mirror's copies come from an older converter and
differ in body and gate count; Digital's single-bit test circuits (28, by the selection rule in gpu-canvas's `PENDING_DECISIONS_research.md`, 2026-10-19:
the Digital subset is 28 circuits by the stated rule, not 35); then Icarus's and
Verilator's tests, and ISCAS'85 and '89 from a mirror, their origin site not resolving. The corpora measure what the
suite cannot: the share of out-of-domain settles per circuit (P8.18), and whether the export's x matches the
simulator's Unknowns that no race causes, from zero-delay loops (P8.19).

### 2.11 The IC instances' internal elements

Plan 5 made an instance its reference (the decoded definition gives its ports, the reference is a parameter, the
definitions are the document's, and the tests read the definition: its §2.7), and plan 7's switch left the internal
elements for the exporters alone. Once the exporters read the builder, nothing reads them, and this plan's last step
deletes them and their build on the reference's change (P8.D10), and folds the IC into the one element class (plan
3's P3.26): the IC subclass, which held only the build, goes. The IC's file and snapshot bytes are unchanged, pinned by
plan 1's saved-payload and BackwardCompatibility goldens. Shown to fail by a search of `App/` and `Tests/` for the
internal elements' accessors, which must find none. Plan 1's memory probe records the per-copy figure before and after
the step, and holds it to a figure once the user has set one (P1.52); the instance's port and label items stay until
plan 10.

## 3. Pitfalls

- A change to one component's emission reaches every embedder; find the embedders in the generators, which name their
  sub-components in plain text.
- A line added to every exported file changes every golden; the commit that adds it regenerates them all.
- A truth table driven through `setOutputValue()` tests only power-on on the new core, which reads an input element's
  on state; drive inputs with `setOn(bool)`.
- A gated-clock divergence shows only once the data path changes; a stimulus that holds the data still hides it.
- The ITC'99 files differ between the I99T release and a mirror; measurements made on one do not carry over.
- Lint the Python generators as the repository's linters do, and keep them in `Tests/Integration/IC/Generators/`.

## 4. Steps and slices

| Row | Step | Slice |
|---|---|---|
| P8.1 | §2.1 kept: plan 2's P2.29 and plan 1's P1.16 hold the names and the three displays; P1.16's golden stays unchanged through P8.2 (§2.1) | 1 |
| P8.2 | Both exporters on the builder's order, Tx map and definitions; the scene's helpers go (§2.2) | 1 |
| P8.3 | Two drivers and an unmappable loop are export errors; the level reads on the builder's values: the two `highLow` reads and the 14 `defaultValue()` reads (§2.2) | 1 |
| P8.4 | SystemVerilog starts and computes as the simulator: unseeded loops, `?:` trees, every event-control signal named, the reset source, the timescale (§2.3) | 2 |
| P8.5 | Memory's Unknown in simulation-only code (§2.3) | 2 |
| P8.6 | The Arduino sketch: rounds, a derived settle bound, the reset flag (§2.5) | 3 |
| P8.7 | Exporter notes as data, in the header and shown to the user (§2.6) | 3 |
| P8.8 | One testbench runner, one `g++` harness with one copy of its stubs (§2.7) | 4 |
| P8.9 | The oracle: values with no level, x as x, a floor per output, steps out of domain by cause with the race counter, explanations both ways, serialised stimuli (§2.7) | 4 |
| P8.10 | Comments and test text written for the new exporters (§2.7) | 4 |
| P8.11 | iverilog in CI; the tests fail instead of skipping; the differential on every run (§2.8) | 5 |
| P8.13a | The six generators behind P8.D11's second rule, each decided: narrowed out, or moved to the native flip-flop or a data-side enable, embedders regenerated (§2.9) | 6 |
| P8.13 | The IC generators' two rules in their notes (§2.9) | 6 |
| P8.14 | The external corpora through the differential, for development (§2.10) | 6 |
| P8.15 | The IC instances' internal elements and their build deleted, the IC folded into the one element class (§2.11) | 7 |

The checks and open questions of §6 are rows too (P8.16 to P8.19), and so are P6.42d's package C (P8.20) and the
rendering baseline and the memory probe at the plan's end (P8.21). P8.12 went to plan 9 as P9.18 (the rules' §5).

## 5. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P8.D1. The SystemVerilog export starts and computes as the simulator does:** gates in loops unseeded; muxes,
  demuxes and truth tables as `?:` trees, which merge x as the simulator merges Unknown; the reset source asserted at
  time 0 and released at time 1. Basis: measured on the branch (seeding the feedback registers made the export print
  1 where the simulator reads Unknown; with the expected values recorded as 1, 0 or no level, the export printed x
  where the simulator read Unknown in six sequential circuits that had failed when an Unknown was recorded as 0); the
  user's ruling of 2026-10-16.
- **P8.D2. Memory's Unknown in simulation-only code, and the differential's oracle:** x compared as well as levels,
  except where a race causes the Unknown, recorded by cause; every difference explained, and an explanation that no
  longer occurs fails; a floor of checked readings per output; one data input changed per settle, the
  simultaneous-change vectors kept. Basis: read on `master` (a clock from 0 to x is a rising edge that stores D, and
  an x on ~Preset takes the `else` branch, where the simulator stores Unknown unless both readings agree) and on the
  branch (a testbench that checks no reading passes; the combinational vectors expect 0 for a non-level); the user's
  ruling of 2026-10-20.
- **P8.D5. Exporter notes as data,** in the file's header and shown to the user when there are any; plan 9 adds the
  note on dropped delays. Basis: read on `master` (an export shows a status message for 4 seconds; the Arduino
  exporter's only WARNING is unreachable; the disclosure of dropped inputs exists on `temporal-engine` and gpu-canvas
  (981667f35), not on `master`); the user's ruling of 2026-10-20.
- **P8.D6. iverilog in CI, and the differential on every run;** the iverilog tests fail, not skip, where CI requires
  the tool, on every platform. Basis: read (no workflow installs iverilog, yosys or verilator, so the SystemVerilog
  differential has never run in CI); the user's ruling of 2026-10-19, widened to every platform by P6.42d's package C,
  2026-12-13 (P8.20).
- **P8.D7. External corpora, for development only,** outside the repository at pinned versions and never committed.
  Basis: read on 2026-10-19 and 2026-10-21 (the ITC'99 files from the I99T release, a mirror's differing); the user's
  rulings of 2026-10-19, and of 2026-10-21 for development only, which makes the licences moot.
- **P8.D8. A net with two drivers is an export error.** Basis: the user's ruling of 2026-10-16; the simulator reads
  it as Error (plan 6), where plan 2's exporters follow the Tx.
- **P8.D9. This plan follows plan 7 directly,** compares with plan 7's core, and lands before any release that follows
  plan 7's switch; the temporal export lands with temporal mode, in plan 9. Basis: the user's rulings of 2026-10-21 (no
  release in between, and the plans' order, one at a time); until it lands the exports and the simulation follow
  different rules; the user's approval of the stack split by concern, 2026-12-21, which put this plan before temporal
  mode, so that no other plan lands in that window, and moved the temporal export to plan 9.
- **P8.D10. The IC instances' internal elements and their build go as this plan's last step,** with the IC's fold
  into the one element class; the IC's model (the reference a parameter, the definitions in the document's registry,
  the tests on the definition) is plan 5's. Basis: the user's rulings of 2026-10-21 (their removal once neither the
  core nor the exporters read them, and the plans' order); plan 7's switch removes the simulation's use of them, and
  the exporters walk them until this plan; the user's approval of the stack split, 2026-12-21.
- **P8.D11. Two rules for the IC generators:** every memory element clocked from the main clock, with enables on the
  data side; no gate-built flip-flop behind a hold on its own bit. The second is not yet true of master: a search found
  six generators whose gate-built `level1_d_flip_flop` sits behind a hold that feeds its own Q back to D
  (`binary_counter_4bit`, `johnson_counter_4bit`, `ring_counter_4bit`, `up_down_counter_4bit`, `stack_pointer_8bit`,
  `flag_register`). P8.13 confirms that list, then decides each: the rule is narrowed to the failing shape, or the
  component moves to the native flip-flop or a data-side enable and its embedders regenerate. Each is a ledger sub-row
  with a differential run. Basis: measured by the differential (§1.3); the
  user's acceptance of the restart's write-up, 2026-10-21.

## 6. Claims to check and open questions

- **Whether CI installs yosys and verilator too** (P8.16): iverilog is decided; the other two follow the run time.
- **The run time of all validation on every run** (P8.17): the differential, yosys and verilator, measured on CI.
- **The share of out-of-domain settles per circuit** (P8.18), on the suite and the corpora, which decides whether an
  exact-domain oracle covers enough.
- **Whether the export's x matches the simulator's Unknowns that no race causes, from zero-delay loops** (P8.19).

## 7. Risks

| Risk | Mitigation |
|---|---|
| An export diverges from the simulator only once a data path moves, so constant outputs hide it | The differential on every run; a floor of in-domain readings per output; stimuli that move the data path |
| Unknown, now common at power-on, reaches the exporters' level reads | Those reads take the builder's values: x in SystemVerilog, LOW with a note in the sketch (§2.2) |
| A release ships exports and a simulation that follow different rules | No release between plan 7's switch and this plan's landing (P8.D9) |
| A change to one component's emission breaks its embedders | The differential on every run, after any generator change; embedders found in the generators |
| A testbench passes having checked nothing | The floor per output |
| Validation's run time grows past what CI affords | Measured (P8.17); the corpora stay out of CI unless cheap |

## 8. What other plans take from plan 8

- **Plan 9:** exporters on the builder, to which it adds the temporal SystemVerilog export and the Arduino export's
  note on dropped delays; the differential, which it runs on temporal cases.
- **Plan 10:** exporters that no longer include the scene, so its layers place them in the model; the IC as one
  element class, with no internal elements, so its document's elements are the circuit's own; the priority walk,
  `Scene::sortByTopology`, `Scene::wirelessTxInputPorts` and the old engine's settle bound gone, which plan 7's switch
  kept for the exporters.

## 9. The branch's work, as evidence

Each step was built on `gpu-canvas`, where its commits show the change and its tests; plan 8 writes its own on
`master`. A hash is the branch's, kept read-only.

| Step | Commits on the branch |
|---|---|
| Identifiers from untranslated names; the displays under a tagging translator | `bea9b2e95`, `e187dad16`, `d533ea57c`, `e2425e062` |
| The exporters on the builder; refusing what the core does not define; payload goldens in the builder's order | `1b37acc62`, `eed93afca` |
| The reset source in both exports | `5489e75e8` |
| The Arduino disclosure of open Unknown inputs | `981667f35` |
| One testbench runner; the sequential sketch run natively; the truth table driven through `setOn` | `5b816b796`, `03ef85147`, `eb85df837` |
| The Arduino sketch ripples a stage per round | `f520738f1` |
| SystemVerilog starts and computes as the core; a padded select exports x | `3a61967ec`, `3a462d8ba` |
| The differential's vectors from the lockstep harness; an output with no level not checked | `21e8ed583`, `737b6ed4a` |

The branch never built the SystemVerilog export in temporal mode (plan 9's now), memory's Unknown in simulation-only
code, the exporter notes, the floor, x checked as x, the race counter, iverilog in CI or the corpora runs.
