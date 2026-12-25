# Ledger: plan 8, export fidelity

Tracks the items of `.claude/PLAN_08_export.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P8.4a`, `P8.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `08-export`, from `07-core` once plan 7 has landed; not created yet.

**Open decisions:** none yet; P8.16 (yosys and verilator in CI) is settled here once P8.17 has measured the run time.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P8.1 | Identifiers from untranslated names and source names; the three displays under a translator (§2.1) | todo | | Shown to fail: a display port whose source text goes through `tr()` fails both translation tests (as on the branch) |
| P8.2 | Both exporters on the builder's order, Tx map and definitions; the scene's helpers go (§2.2) | todo | | Every changed golden named by cause; no exporter includes the scene or the simulation, which the include check shows. Also a loop closed over a wireless channel, exported as a combinational one today (found 2026-12-22). `testIcInternalWirelessIgnoresATxOutsideIt`, in both exporters' tests, stays green when `Scene::wirelessTxInputPorts` goes (plan 2's P2.30a) |
| P8.3 | Two drivers and an unmappable loop are export errors; the level reads on the builder's values: the two `highLow` reads and the 14 `defaultValue()` reads (§2.2) | todo | | Shown to fail: an export that follows the Tx into a net with a wire too |
| P8.4 | SystemVerilog starts and computes as the simulator: unseeded loops, `?:` trees, every event-control signal named, the reset source, the timescale (§2.3) | todo | | Shown to fail: a seeded loop prints 1 where the simulator reads Unknown (as on the branch); a padded select exporting `1'b0`. Also a Mux, Demux, truth table and latch whose inputs never change, read against the simulator: today each keeps its seed (found 2026-12-22) |
| P8.5 | Memory's Unknown in simulation-only code (§2.3) | todo | | Shown to fail: a clock from 0 to x that stores D; yosys's synthesized netlist unchanged |
| P8.6 | The Arduino sketch: rounds, a derived settle bound, the reset flag (§2.5) | todo | | Shown to fail: a ripple counter that ripples through in one round (as on the branch) |
| P8.7 | Exporter notes as data, in the header and shown to the user (§2.6) | todo | | Shown to fail: an IC's internal undriven input left out of the notes (as on `temporal-engine`). The note on dropped delays and its two checks are plan 9's P9.19 |
| P8.8 | One testbench runner, one `g++` harness with one copy of its stubs (§2.7) | todo | | |
| P8.9 | The oracle: values with no level, x as x, a floor per output, steps out of domain by cause with the race counter, explanations both ways, serialised stimuli (§2.7) | todo | | Shown to fail: a testbench with no readings, which passed as `PASS: 0 steps` (read on the branch); a non-level recorded as 0 (six circuits, as on the branch); an explanation that no longer occurs |
| P8.10 | Comments and test text written for the new exporters (§2.7) | todo | | |
| P8.11 | iverilog, arduino-cli and simavr in CI; the tests fail instead of skipping; the differential on every run (§2.8) | todo | | Shown to fail: CI without iverilog fails the job instead of skipping. Note: plan 6's P6.42d takes this forward, its package C (P8.20) |
| P8.13a | The six generators behind P8.D11's second rule, each decided: narrowed out, or moved to the native flip-flop or a data-side enable, embedders regenerated (§2.9) | todo | | Shown to fail: a counter that keeps the gate-built flip-flop behind its own hold passes rule 2 after the narrowing. Each change: its own sub-row and a differential run |
| P8.20 | Whether P6.42d takes P8.9 and P8.11 forward (P8.11 is P8.D6, ruled 2026-10-19), and whether P8.D1's unseeding moves forward | done | | Decided by the user on 2026-12-13 as P6.42d's package C: P8.11, the oracle part of P8.9 and P8.D1's unseeding move into plan 6, and P8.D6 widens to every platform (§2.7). The moves are P6.42d's, todo until they land |
| P8.13 | The IC generators' two rules in their notes (§2.9) | todo | | |
| P8.14 | The external corpora through the differential, for development (§2.10) | todo | | Outside the repository, at pinned versions; the counters per corpus in the log |
| P8.15 | The IC instances' internal elements and their build deleted, the IC folded into the one element class (§2.11) | todo | | This plan's last step; closes plan 3's P3.26. The reference as a parameter and the registry move are plan 5's P5.11. Shown to fail: a search of `App/` and `Tests/` for the internal elements' accessors finds none; a loaded IC that re-saves other bytes fails the BackwardCompatibility golden; plan 1's memory probe's per-copy figure falls to the state and the instance's ports |
| P8.16 | Whether CI installs yosys and verilator too (§6) | todo | | After P8.17 |
| P8.17 | The run time of all validation on every run (§6) | todo | | Measured on CI |
| P8.18 | The share of out-of-domain settles per circuit (§6) | todo | | On the suite and the corpora |
| P8.19 | Whether the export's x matches the simulator's Unknowns that no race causes, from zero-delay loops (§6) | todo | | |
| P8.21 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-12-21: the stack split by concern, at the user's approval: this plan follows plan 7 directly, from `07-core`,
  and lands before temporal mode. The temporal SystemVerilog export (P8.12, now P9.18) and the Arduino export's note
  on dropped delays (part of P8.7, now P9.19), with their decisions (now P9.D6, P9.D7), moved to plan 9; P8.15 keeps
  the deletion of the internal elements and their build and the IC's fold, the IC's model being plan 5's (P5.11).
  Every ID in this file renumbered by the rules' §5. Documentation only.
- 2026-12-21: P8.21 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. P8.20 done: P6.42d's package C, the user's of 2026-12-13, answered it; P8.11's
  note and the plan's §2.8 and P8.D6 follow it (every platform). §2.6 names the open-input query P8.7 builds, as the
  header does. Documentation only.
- 2026-12-22: P8.2 and P8.4 take two defects of the SystemVerilog export found recreating plan 2 (§2.2, §2.3): a loop
  over a wireless channel, and blocks whose inputs never change. Documentation only.
