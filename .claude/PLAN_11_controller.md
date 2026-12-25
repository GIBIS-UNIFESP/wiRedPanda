# Plan 11: the controller

Plan 10 split `Scene` into a document and an editing session and gave the model neutral events and queries, while the
interaction stayed in `Scene`'s collaborators. This plan moves it into one controller on those events, which owns no
widget: the state machines ported one to one, routing as an overlay, snapping as policy, the overlay state the
renderers read as data, and controller tests in place of the view-driven ones. It changes no behaviour, on the old view,
and plan 1's pointer goldens pin it.

This plan, plan 10 and plan 12 were one plan, the editor's (plan 9 before the stack's split by concern, the rules' §5);
this file is that plan's §2.10.

- **Depends on:** plans 1 to 10, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since the
  plans run one at a time, in their order (the plans' rules, §1): plan 10 (the neutral events and queries, the document,
  the editing session with its selection, hover, view toggles and the wire being routed, the listener); plan 7 (the
  runner, which the application layer takes, and the suspend count the clipboard and the routing hold); plan 2's
  snapping rule (P2.42, P2.D12), its label editor (a key typed into it is text, P2.115; a press inside it leaves it
  open, P2.137) and its deletion of a dropped payload that does not read (P2.134), plan 2b's drag preview
  (`DragPreview`) and plan 2c's guarantee that a failing command leaves the stack unchanged (its §11: EB.5 and EB.13);
  plan 1's pointer and wire-geometry goldens.
- **Lands before:** plan 12, whose new view sends the controller its events and carries out its requests.
- **Branch and ledger:** `11-controller`, from `10-document` once plan 10 has landed, in slices (the plans' rules, §1
  and §3). `LEDGER_11_controller.md` has a row for every step, check and open question below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing", and
  plan 10's own rules hold here too. This file states plan 11's own: the controller owns no widget and reaches the view
  only through requests. Its decisions are numbered P11.D1 on.

## 1. Where plan 10 leaves the interaction

What `master` does is plan 10's §1.2: click selection and the drag in three places, the Ctrl clone drag through the
scene's event filter, and routing that adds a half-connected wire the model, the simulation and autosave see. Plan 10
moves Qt's click selection and drag into the interaction code, turns the item flags off and puts the selection, hover,
the view toggles and the wire being routed in the editing session (its §2.8, P10.D3); `Scene` keeps the interaction's
collaborators (`SceneInteraction`, `ConnectionManager`, `ClipboardManager`, `PropertyShortcutHandler`,
`SceneDropHandler`, `InlineLabelEditor`, `PortHoverLabel`), now on neutral events. The clipboard's selection image is
taken through `QGraphicsScene::render` and the old view's transform.

## 2. What plan 11 builds

### 2.1 The controller

`CanvasController` takes over `SceneInteraction`, `ConnectionManager`, `ClipboardManager`, `PropertyShortcutHandler`,
`SceneDropHandler`, `InlineLabelEditor`, `PortHoverLabel` and the interaction half of `Scene`, on neutral events, and
owns no widget. Its state machines are ported one to one: press, drag and move with snapshots for the move command; the
Ctrl clone drag; the rubber band through `itemsIn(path)`; hover (ports, the IC preview's timing); the context menu;
double-click; input operations; nudge; auto-scroll (a request to the view); property shortcuts; align and distribute;
the clipboard, with the selection image through an interface the editor declares (P11.D2): the old view implements it
until plan 12, whose CPU backend installs it with its export mode; palette and file drops. Plan 2c's guarantee (§11:
EB.5 and EB.13) carries over to the controller and the session: their undo, redo and push abandon a failing command
through `CommandUtils::abandon()`, report the dropped command's exception at the boundary (`guardedSlot`, as
`Scene::undo()`, `redo()` and `receiveCommand()` do on the branch), and leave the stack unchanged; the moved sites' rows
in the exception inventory move with them, in the same commit. The wire being routed is an anchor port and a free end,
drawn as an overlay; completing it is one command that adds the wire, and detaching an end is a preview until release,
then one command; the model, the simulation and autosave never see a half-connected wire. Snapping is controller and
command policy (P11.D1), as plan 2 left it (P2.D12): the controller snaps drag, drop, nudge and paste targets to 8 px
through the one snapping helper; the rotate's redo, the flip, align and distribute, and MCP's creation, move and IC
placement snap explicitly; a load, an undo and a redo restore exact positions, and `setPos` stores what it is given.
The overlay state the renderers read is data: the selection rectangle, the wire being routed, the hovered port, hover
chips, the drag's ghost (plan 2b's `DragPreview`: its picture, its drop position from the drop's snapping code, its
opacity of 0.6), the IC preview request and the inline-edit request. `Scene` shrinks to an adapter, and controller
tests replace the view-driven ones.

The fuzz harnesses that drive the scene move to the document, session and controller entry points, and their
regression inputs are replayed through them (P11.3).

### 2.2 Documentation and the manual pass

The developer guide describes the controller and its requests to the view. A pass by hand covers what this plan
changes, on the old view: palette and file drops, wire drag and detaching an end, the rubber band, the clone drag,
nudge, align and distribute, copy, cut and paste with the selection image, the context menu, the inline label editor,
the port hover chips and the IC preview's timing.

## 3. Pitfalls

- **A double-click that Qt delivers as a press** is plan 3's dispatch rule (§3.13), which the controller keeps (P11.1)
  and plan 3's `TestInputElements` slots check on the old view and, in plan 12, on both: the scene records which item
  last held the mouse after each press, and a double-click on another element is a press that operates it.
- **The selection image** is drawn by the old view until plan 12, so its test compares the image through the
  interface with the one `master` takes, and plan 12's export mode is held to the same test.
- **Translation contexts:** the collaborators' strings keep their contexts when the controller takes their code; the
  translatable-strings golden shows a context that moved.

## 4. Steps and slices

| Row | Was | Step | Slice |
|---|---|---|---|
| P11.1 | P9.17 | The controller: the state machines, routing as an overlay, snapping as policy, overlay state as data, the selection image behind an interface the old view implements (§2.1) | 1 |
| P11.2 | P9.18 | Controller tests in place of view-driven ones (§2.1) | 1 |
| P11.3 | P9.32 | The fuzz harnesses moved to the document, session and controller entry points; their regression inputs replayed through them; each harness's run before its slice finishes (§2.1; plan 10's §2.9) | 2 |
| P11.4 | new | The developer guide on the controller; the manual pass (§2.2) | 2 |

P11.4 is new with the split (the rules' §5). The rendering baseline and the memory probe at the plan's end are a row
too (P11.5).

## 5. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P11.D1. Snapping is editor and command policy; a position stores exactly.** Plan 2 made it so on `master`'s scene
  (P2.42, P2.D12: the position-change hook no longer snaps, every edit that decides a place snaps, an undo restores
  exactly); the controller keeps that rule. Basis: read on `master`; the user's rulings of 2026-10-03/04 and 2026-10-22.
- **P11.D2. The clipboard's selection image through an interface the editor declares,** which the old view implements
  until plan 12's CPU backend implements it with its export mode, so the controller lands before the new view without
  reaching a widget. Basis: read (the image is the clipboard's only need of the view; the editor plan's §2.10 had the
  canvas install it); the user's approval of the stack split by concern, 2026-12-21.

## 6. Claims to check and open questions

None of its own: what the controller must keep is pinned by plan 1's pointer goldens and the controller tests.

## 7. Risks

| Risk | Mitigation |
|---|---|
| Behaviour drift in editing as the state machines move | Ported one to one; plan 1's pointer and wire-geometry goldens on the old view; controller tests, each shown to fail with a transition removed |
| A half-connected wire reaches the model, the simulation or autosave | Routing as an overlay, completed by one command; a test that autosave never sees one |
| A failing command leaves the stack changed | Plan 2c's guarantee carried over, its inventory rows moved with the sites |
| Tests drive gestures through the old view | Controller tests replace them (P11.2) |

## 8. What other plans take from plan 11

- **Plan 12:** the controller, which its view sends neutral events to and whose requests (auto-scroll, the IC preview,
  the inline edit) it carries out; the overlay state its painters draw; the selection-image interface its CPU backend
  implements.
- **Plan 14:** the overlay state as data, which its renderer draws.

## 9. The branch's work, as evidence

The branch (`gpu-canvas`) never built the controller. Plan 2b's `DragPreview` is the drag ghost's source.
