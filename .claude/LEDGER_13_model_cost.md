# Ledger: plan 13, the model-cost round

Tracks the items of `.claude/PLAN_13_model_cost.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`MC.4a`, `MC.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `13-model-cost`, from `12-view` once plan 12 has landed; not created yet.

**Open decisions:** none yet; MC.11 is settled with plan 14's P14.19 if an optimisation changes the listener's events.

Each row's notes say how its check is shown to fail; "as on the prototype" marks a break `perf/load-hotspots` ran and
saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| MC.1 | Callgrind modes scoped to the load and to start-up, every profiling run with an isolated configuration and no update check (§2.1) | todo | | Shown to fail: a run without the isolated configuration shows the update check in the load's profile (4.8% on the prototype) |
| MC.2 | The probe's phases: rubber bands, select all, a click selection, one and many elements moved, the clock dragged, a wire drag, on the named fixtures (§2.1) | todo | | Shown to fail: a phase whose rubber band covers nothing, or whose move the snap swallows, fails its own state assertion |
| MC.3 | The baseline: every phase counted on `master` as plan 12 leaves it, every one of the 37 looked for in the profiles (§2.2) | todo | | The counts in the log; each of the 37 marked found, gone, or moved to the code that replaced it |
| MC.4 | Selection's costs (§2.3) | todo | | Each change with its measured drop; the selection tests and plan 1's pointer goldens unchanged. Shown to fail: each cache's key with each field dropped in turn (one at a time), and the old per-item path put back |
| MC.5 | Move's costs: one element, many, the clock, a wire drag (§2.3) | todo | | Each change with its measured drop; the listener's coverage test and plan 1's geometry goldens unchanged. Shown to fail: each cache's key with each field dropped in turn; the old per-item path put back |
| MC.6 | Load's costs (§2.4) | todo | | Each change with its measured drop; plan 1's payload goldens and the backward-compatibility files unchanged. Shown to fail: each cache's key with each field dropped in turn; the old per-item path put back |
| MC.7 | Painting's costs on the CPU backend (§2.5) | todo | | Each change with its measured drop; plan 1's wire-pixel goldens and the parity renders unchanged, or the change shown to the user. Shown to fail: each cache's key with each field dropped in turn; the old per-item path put back |
| MC.8 | Start-up's costs: the Language menu, the palette's icons, the colour combo built when first shown (§2.6) | todo | | Measured with the start-up mode. Shown to fail: each control's first showing tested, and the control built eagerly again (its first-show hook removed) fails that test |
| MC.9 | The measurement after: every phase against the baseline, each of the 37 accounted for (§2.7) | todo | | Re-derived with its drop, not needed, or dropped as too small. Cites MC.12's rendering baseline beside the phase counts |
| MC.12 | The rendering baseline and the memory probe at the round's end (`Scripts/profile_probe.sh baseline`: run and runfit on clocked_2000, combinational_1000, ic_heavy; the copies of `PLAN_01_characterization.md` §4.8), recorded in `.claude/RENDERING_BASELINE.md` (PLAN_rules §3) | todo | | Its own check: the three runs recorded against the round's start; a run whose settle is not measured is shown to be rejected |
| MC.10 | Whether the new model still pays the spikes' costs: the rubber band's 158 ms, the clock's 70 ms (§6) | todo | | Answered by MC.3 before anything is optimised |
| MC.11 | Whether an optimisation changes what the listener reports (§6) | todo | | Settled with plan 14's P14.19 before plan 14 starts; the coverage test stays green |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-12-21: the stack split by concern, at the user's approval: the round, plan 9a before, is plan 13, from
  `12-view`, after plans 10 to 12, which split the editor plan; its references to that plan name the one of the three
  each means. Documentation only.
- 2026-12-21: MC.12 now names the memory probe beside the baseline (the rules' §3 runs both).
