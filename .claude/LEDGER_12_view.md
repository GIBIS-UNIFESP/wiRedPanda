# Ledger: plan 12, the view

Tracks the items of `.claude/PLAN_12_view.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P12.4a`, `P12.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `12-view`, from `11-controller` once plan 11 has landed; not created yet.

**Open decisions:** none yet; P12.3's probe settles the sprite rule (P12.D4), and any redrawn glows need the user.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P12.1 | The painters out of the layer items (§2.2) | todo | | Plan 1's goldens unchanged on the old view. The presentation state off ports and wires, the other half of this row before the split, is plan 10's P10.11 |
| P12.2 | The sprite cache; bodies as sprites in a view and vectors in exports; Qt's device cache gone (§2.2) | todo | | Shown to fail: a sprite off whole device pixels at 1.25 and 1.5 (as on the branch); each cache test fails when the part it covers is broken (as on the branch); a sprite drawn through `combinedTransform()` at double size at ratio 2; a wrong sprite returned through 1,000 evictions |
| P12.3 | The sprite probe at 1.1, 1.25, 1.5 and 2, and what it decides (§2.3) | todo | | Its answer recorded with the rule it supports; the glows redrawn only if it shows the filters are the cause, and shown to the user first (§6) |
| P12.4 | The new view and the CPU backend beside the old view, the goldens on both (§2.1, §2.4) | todo | | Shown to fail: a GPU viewport whose paint and resize the view keeps never renders (as in a spike). The old view's `CacheBackground` is dropped by name (§2.1); if P12.10 shows the background's paint above `master`'s, the grid is cached per zoom and this note says so |
| P12.5 | The callers switched to the new view (§2.4) | todo | | Shown to fail: a backend switch without `viewportReplaced` leaves the minimap's view rectangle behind |
| P12.6 | The view-bound tests migrated (§2.4) | todo | | `TestGraphicsView`'s among them: plan 2's pivot, resize, drift and pan (P2.48b, P2.129, P2.130, P2.140, P2.148). Shown to fail: each migrated test fails on the old view with the gesture it drives disabled, and fails wherever its view-driven original failed |
| P12.7 | The old view, the layer items, the proxy editor and the scene deleted (§2.4) | todo | | Every caller compiler-checked |
| P12.8 | `Element` a plain class; pointers to elements become ids (§2.4) | todo | | The document path still installs plan 4's `BodyMeasure` (checked, not installed here) |
| P12.9 | The developer guide and the build documents (§2.5) | todo | | |
| P12.10 | The CPU backend measured against `master` (§2.5) | todo | | On plan 1's fixtures: a pan, a zoom, a status change, a load's first frames |
| P12.11 | The manual pass (§2.5) | todo | | |
| P12.13 | Whether today's `master` still pays Qt's BSP index rebuild after a load (§6) | done | | Answered by P1.23 (2026-10-23: about 40 s in `insertItem`) and P2.38 (2026-10-25: yes). The first command after `load_circuit` of `clocked_8000.panda` waits 20.4 s, 72% of it `QGraphicsSceneBspTree::insertItem()` in `_q_updateIndex()`; `clocked_2000.panda` 0.57 s, `combinational_10000.panda` 0.08 s. Quadratic in the wires spanning the circuit (the clock's), each inserted into a leaf list per leaf its bounding rectangle covers. Unchanged by P2.38's fix |
| P12.12 | Keep a port's `pos()`, `scenePos()` and `transform()`, and a wire's `path()`, with the meanings plan 10 kept (its §2.5), when the cut makes ports and wires plain classes (§2.4) | todo | | Plan 1's scene-snapshot, wire-geometry and port-layout goldens read them (plan 1, §3.1 and §9); found 2026-10-22 on `01-characterization` |
| P12.14 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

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
- 2026-12-21: P12.14 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. §2.1 states the decision §1 pointed to: the old view's `CacheBackground` dropped
  by name, scrolling by blit doing its work on a pan (Qt 6.9.3's `QGraphicsView` drops the cache on a zoom), unless
  P12.10 shows the background's paint; P12.4's note carries it. Documentation only.
- 2026-12-25: P12.6 names plan 2's view tests. Documentation only.
