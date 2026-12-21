# Ledger: plan 9, editor architecture

Tracks the items of `.claude/PLAN_09_editor.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P10.4a`, `P10.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes) or `dropped` (why, with the user's decision). The Commits column lists
every commit of the item. Every status change gets a dated line in the log.

**Branch:** `09-editor`, from `08-export` once plan 8 has landed; not created yet.

**Open decisions:** none yet; P12.3's probe settles the sprite rule (P12.D4), and P10.16 needs the user once the ports
and labels above overlapping elements, and any redrawn glows, can be shown.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P10.1 | The layer targets, the include check with its test and break checks, per-layer precompiled headers (§2.1, §2.2) | todo | | Shown to fail: a later layer's header included from a lower layer fails the check's test tree, naming the file and its owner (as on the branch); a bare `<QGraphicsItem>` in the model fails as surely as the module-qualified form |
| P10.2 | The untangling of the layers' crossings (§2.3) | todo | | Each crossing's removal kept by its layer's include check; the translatable-strings golden shows no context moved |
| P10.3 | Orientation as one transform; the element re-routes on its own position and transform changes (§2.4) | todo | | Shown to fail: a plain move of an element whose ports are not child items leaves its wires behind; a move of k elements walks k times the element count (plan 2's walk test, P2.58) |
| P10.4 | The circuit's bounds from the registry, every reader moved (§2.4) | todo | | Shown to fail: an overlay or a routed wire's free end counted in the bounds; MCP's image export of an empty scene, whose error plan 2 makes reachable |
| P10.5 | Ports as plain objects in a port layer (§2.5) | todo | | Shown to fail: a port past 2^24 units from the origin not drawn (as on the branch, for ports, wires and labels); two ports within reach answering the lower one; setting a port's default cutting a connected input's wire |
| P10.6 | Wires as plain objects in a wire layer, the curve grid, the selection API (§2.5) | todo | | Shown to fail: a wire 7 × 10^7 units long sampled before overflow, 6.4 s and 323 MB (as on the branch); a hidden wire keeping the mouse (as on the branch); a double-click on crossing wires splitting the lower one (as on the branch); a wire that joins a grid missed by its next query |
| P10.7 | Labels as data drawn by a label layer (§2.5) | todo | | Shown to fail: turning a labelled Text element leaves stale index entries (as on the branch). The box by §2.5's metric, which plan 3 left to the layer (its P4.D5): advances summed per line by the rounded-up line height, a combining mark's text measured laid out, the drawn area padded |
| P10.8 | Neutral events (§2.6) | todo | | Shown to fail: a double-click that Qt delivers as a press on an input does not operate it (as on the branch) |
| P10.9 | Neutral queries (§2.6) | todo | | Shown to fail: a caller of a hidden Qt query does not compile until it picks a neutral query (as on the branch); `selectInArea()` emitting `selectionChanged()` when nothing changed |
| P10.10 | Plan 3's change funnel (P3.11) extended to wires, ports, labels and the theme; the document listener; the coverage test and every bulk scope's test (§2.7) | todo | | Shown to fail: a change kind taken out of the funnel fails the coverage test; paste, a blob load and the IC reload each one bulk change (five of the eight scopes were in no test on the branch) |
| P10.11 | The painters out of the layer items; presentation state off ports and wires (§2.12) | todo | | Plan 1's goldens unchanged on the old view |
| P12.2 | The sprite cache; bodies as sprites in a view and vectors in exports; Qt's device cache gone (§2.12) | todo | | Shown to fail: a sprite off whole device pixels at 1.25 and 1.5 (as on the branch); each cache test fails when the part it covers is broken (as on the branch); a sprite drawn through `combinedTransform()` at double size at ratio 2; a wrong sprite returned through 1,000 evictions |
| P12.3 | The sprite probe at 1.1, 1.25, 1.5 and 2, and what it decides (§2.13) | todo | | Its answer recorded with the rule it supports; the glows redrawn only if it shows the filters are the cause, and shown to the user first (P10.16) |
| P10.12 | The inventory of `Scene`'s callers by group (§2.9) | todo | | Taken when the step starts |
| P10.13 | The editing session; Qt's click selection and drag in the interaction code, then the item flags off (§2.8) | todo | | Plan 1's pointer goldens on both; shown to fail: a Ctrl press that selects without dragging a clone |
| P10.14 | The document; the commands on it; `Scene`'s callers migrated by group (§2.9) | todo | | Commands compile against the document only; the stacking goldens unchanged |
| P11.1 | The controller: the state machines, routing as an overlay, snapping as policy, overlay state as data (§2.10) | todo | | Shown to fail: a half-connected wire that autosave sees; a loaded off-grid position snapped, or one an undo restores |
| P11.2 | Controller tests in place of view-driven ones (§2.10) | todo | | Shown to fail: a controller state machine with one transition removed (the clone drag, the rubber band's deselect-first) fails its controller test; the drag ghost and the drop agree in a controller test (P11.1, §2.10) |
| P12.4 | The new view and the CPU backend beside the old view, the goldens on both (§2.11, §2.14) | todo | | Shown to fail: a GPU viewport whose paint and resize the view keeps never renders (as in a spike) |
| P12.5 | The callers switched to the new view (§2.14) | todo | | Shown to fail: a backend switch without `viewportReplaced` leaves the minimap's view rectangle behind |
| P12.6 | The view-bound tests migrated (§2.14) | todo | | Shown to fail: each migrated test fails on the old view with the gesture it drives disabled, and fails wherever its view-driven original failed |
| P12.7 | The old view, the layer items, the proxy editor and the scene deleted (§2.14) | todo | | Every caller compiler-checked |
| P12.8 | `Element` a plain class; pointers to elements become ids (§2.14) | todo | | The document path still installs plan 3's `BodyMeasure` (checked, not installed here) |
| P12.9 | The developer guide and the build documents (§2.15) | todo | | |
| P12.10 | The CPU backend measured against `master` (§2.15) | todo | | On plan 1's fixtures: a pan, a zoom, a status change, a load's first frames |
| P12.11 | The manual pass (§2.15) | todo | | |
| P12.13 | Whether today's `master` still pays Qt's BSP index rebuild after a load (§6) | done | | Answered by P1.23 (2026-10-23: about 40 s in `insertItem`) and P2.38 (2026-10-25: yes). The first command after `load_circuit` of `clocked_8000.panda` waits 20.4 s, 72% of it `QGraphicsSceneBspTree::insertItem()` in `_q_updateIndex()`; `clocked_2000.panda` 0.57 s, `combinational_10000.panda` 0.08 s. Quadratic in the wires spanning the circuit (the clock's), each inserted into a leaf list per leaf its bounding rectangle covers. Unchanged by P2.38's fix |
| P11.3 | The fuzz harnesses moved to the document, session and controller entry points; regression inputs replayed through them (§2.9, §2.10) | todo | | Each harness's run before its slice finishes (memory `feedback_fuzz_coverage_rounds`); the regression replay green |
| P10.16 | What the user sees new (§6) | todo | | Needs the user: ports and labels above overlapping elements; any redrawn glows |
| P12.12 | Keep a port's `pos()`, `scenePos()` and `transform()`, and a wire's `path()`, with their meanings, when ports and wires leave the item tree | todo | | Plan 1's scene-snapshot, wire-geometry and port-layout goldens read them (plan 1, §3.1 and §9); found 2026-10-22 on `01-characterization` |
| P10.15 | The document's spatial indices independent of a scene rect (§2.9) | todo | | From plan 2's P2.89, 2026-10-28: `Workspace` starts the scene rect at its view's 640x480 and only the interactive paths widen it, so a circuit MCP builds (or an undo restores) beyond it has Qt's BSP index put every item outside into its border cells; an undo of 8,000 added elements took 330-430 ms against 138 ms with the rect fitted. Fitting the rect after every command walks the circuit each time (4,000 one-element commands 30 s), so plan 2 left it. Test: a circuit built well beyond the view's rect, its bulk removal growing as its add |
| P10.17 | Whether the listener's events are enough for plan 10's mirror (§6) | todo | | Checked against plan 10's mirror before the listener is final |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-22: P12.12 added from plan 1's slice 2: plan 1's dumps read a port's `pos()` and `scenePos()` and a wire's
  `path()`, which this plan keeps when ports and wires leave the item tree.
- 2026-10-25: P12.13 measured by plan 2's P2.38: `master` still pays the BSP index rebuild after a load, 20 s on the
  8,000-element circuit, quadratic in the wires spanning it.
- 2026-10-28: P10.15 added from plan 2's P2.89: the document's spatial indices must not depend on a scene rect, as Qt's
  BSP index does.
