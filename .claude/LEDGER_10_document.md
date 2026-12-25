# Ledger: plan 10, the document

Tracks the items of `.claude/PLAN_10_document.md`. The plan says what and why; this file says where each item stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P10.4a`, `P10.4b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `10-document`, from `09-temporal-mode` once plan 9 has landed; not created yet.

**Open decisions:** none yet; P10.16 needs the user once the ports and labels above overlapping elements can be shown.

Each row's notes say how its check is shown to fail; "as on the branch" marks a break `gpu-canvas` ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P10.1 | The layer targets, the include check with its test and break checks, per-layer precompiled headers (§2.1, §2.2) | todo | | Shown to fail: a later layer's header included from a lower layer fails the check's test tree, naming the file and its owner (as on the branch); a bare `<QGraphicsItem>` in the model fails as surely as the module-qualified form |
| P10.2 | The untangling of the layers' crossings (§2.3) | todo | | Each crossing's removal kept by its layer's include check; the translatable-strings golden shows no context moved |
| P10.3 | Orientation as one transform; the element re-routes on its own position and transform changes (§2.4) | todo | | Shown to fail: a plain move of an element whose ports are not child items leaves its wires behind; a move of k elements walks k times the element count (plan 2's walk test, P2.58) |
| P10.4 | The circuit's bounds from the registry, every reader moved (§2.4) | todo | | Shown to fail: an overlay or a routed wire's free end counted in the bounds; MCP's image export of an empty scene, whose error plan 2 makes reachable |
| P10.5 | Ports as plain objects in a port layer (§2.5) | todo | | Shown to fail: a port past 2^24 units from the origin not drawn (as on the branch, for ports, wires and labels); two ports within reach answering the lower one; setting a port's default cutting a connected input's wire |
| P10.6 | Wires as plain objects in a wire layer, the curve grid, the selection API (§2.5) | todo | | Shown to fail: a wire 7 × 10^7 units long sampled before overflow, 6.4 s and 323 MB (as on the branch); a hidden wire keeping the mouse (as on the branch); a double-click on crossing wires splitting the lower one (as on the branch); a wire that joins a grid missed by its next query |
| P10.7 | Labels as data drawn by a label layer (§2.5) | todo | | Shown to fail: turning a labelled Text element leaves stale index entries (as on the branch). The box by §2.5's metric, which plan 4 left to the layer (its P4.D5): advances summed per line by the rounded-up line height, a combining mark's text measured laid out, the drawn area padded |
| P10.8 | Neutral events (§2.6) | todo | | Shown to fail: a double-click that Qt delivers as a press on an input does not operate it (as on the branch) |
| P10.9 | Neutral queries (§2.6) | todo | | Shown to fail: a caller of a hidden Qt query does not compile until it picks a neutral query (as on the branch); `selectInArea()` emitting `selectionChanged()` when nothing changed |
| P10.10 | Plan 3's change funnel (P3.11) extended to wires, ports, labels and the theme; the document listener; the coverage test and every bulk scope's test (§2.7) | todo | | Shown to fail: a change kind taken out of the funnel fails the coverage test; paste, a blob load and the IC reload each one bulk change (five of the eight scopes were in no test on the branch) |
| P10.11 | Presentation state off ports and wires (§2.10) | todo | | Plan 1's goldens unchanged on the old view. The painters, the other half of this row before the split, are plan 12's P12.1 |
| P10.12 | The inventory of `Scene`'s callers by group (§2.9) | todo | | Taken when the step starts |
| P10.13 | The editing session; Qt's click selection and drag in the interaction code, then the item flags off (§2.8) | todo | | Plan 1's pointer goldens on both; shown to fail: a Ctrl press that selects without dragging a clone |
| P10.14 | The document; the commands on it; `Scene`'s callers migrated by group (§2.9) | todo | | Commands compile against the document only; the stacking goldens unchanged |
| P10.16 | What the user sees new (§6) | todo | | Needs the user: ports and labels above overlapping elements. Any redrawn glows are plan 12's (P12.3) |
| P10.15 | The document's spatial indices independent of a scene rect (§2.9) | todo | | From plan 2's P2.89, 2026-10-28: `Workspace` starts the scene rect at its view's 640x480 and only the interactive paths widen it, so a circuit MCP builds (or an undo restores) beyond it has Qt's BSP index put every item outside into its border cells; an undo of 8,000 added elements took 330-430 ms against 138 ms with the rect fitted. Fitting the rect after every command walks the circuit each time (4,000 one-element commands 30 s), so plan 2 left it. Test: a circuit built well beyond the view's rect, its bulk removal growing as its add |
| P10.17 | Whether the listener's events are enough for plan 14's mirror (§6) | todo | | Checked against plan 14's mirror before the listener is final |
| P10.18 | The developer guide and the build documents on the layers, the document and the session; the manual pass on the old view (§2.12) | todo | | New with the split |
| P10.19 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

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
- 2026-12-21: P10.19 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. §1.1 counts `addItem` and `addItems` apart (9 and 5); the old view's
  `CacheBackground`, which plan 12 drops by name, is named at both its sites. Documentation only.
