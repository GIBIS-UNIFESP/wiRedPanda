# Ledger: plan 11, the controller

Tracks the items of `.claude/PLAN_11_controller.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P11.4a`, `P11.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `11-controller`, from `10-document` once plan 10 has landed; not created yet.

**Open decisions:** none yet.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P11.1 | The controller: the state machines, routing as an overlay, snapping as policy, overlay state as data, the selection image behind an interface the old view implements (§2.1, P11.D2) | todo | | Shown to fail: a half-connected wire that autosave sees; a loaded off-grid position snapped, or one an undo restores; a selection image through the interface that differs from the one `master` takes |
| P11.2 | Controller tests in place of view-driven ones (§2.1) | todo | | Shown to fail: a controller state machine with one transition removed (the clone drag, the rubber band's deselect-first) fails its controller test; the drag ghost and the drop agree in a controller test (P11.1, §2.1) |
| P11.3 | The fuzz harnesses moved to the document, session and controller entry points; regression inputs replayed through them (§2.1; plan 10's §2.9) | todo | | Each harness's run before its slice finishes (memory `feedback_fuzz_coverage_rounds`); the regression replay green |
| P11.4 | The developer guide on the controller; the manual pass on the old view (§2.2) | todo | | New with the split |
| P11.5 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-22: P12.12 added from plan 1's slice 2: plan 1's dumps read a port's `pos()` and `scenePos()` and a wire's
  `path()`, which this plan keeps when ports and wires leave the item tree.
- 2026-10-25: P12.13 measured by plan 2's P2.38: `master` still pays the BSP index rebuild after a load, 20 s on the
  8,000-element circuit, quadratic in the wires spanning it.
- 2026-10-28: P10.15 added from plan 2's P2.89: the document's spatial indices must not depend on a scene rect, as Qt's
  BSP index does.
- 2026-12-21: the stack split by concern, at the user's approval: the editor plan (plan 9 before) became plans 10 (the
  document), 11 (the controller) and 12 (the view), each ledger taking its rows with the log above, kept whole in each.
  Every ID renumbered by the rules' §5; the old row with two halves split into P10.11 and P12.1. Documentation only.
- 2026-12-21: P11.5 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
