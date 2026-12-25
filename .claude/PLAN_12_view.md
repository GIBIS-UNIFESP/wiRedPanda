# Plan 12: the view

A new view whose viewport is the rendering backend's widget; a CPU backend with painters, a sprite cache and an export
mode; and then the cut, which deletes the old view and scene, after which the element is a plain class. It draws what
`master` draws, and plan 1's goldens pin it on both views.

This plan, plan 10 and plan 11 were one plan, the editor's (plan 9 before the stack's split by concern, the rules' §5);
this file is that plan's §1.4 and §2.11 to §2.14, with its painters' row and its measurement.

- **Depends on:** plans 1 to 11, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since
  the plans run one at a time, in their order (the plans' rules, §1): plan 11 (the controller, its requests to the
  view, the overlay state as data and the selection-image interface); plan 10 (the layers, the document with its
  bounds and indices, the session's visibility predicate, the listener, the layer items whose painters move here);
  plan 7 (the runner's changed slots, which give dirty rectangles, and the core's arrays a port's status reads); plan 4
  (the presenters, the element painter, the picture key and `BodyMeasure`); plan 1 (the pointer, wire-geometry,
  stacking, view and wire-pixel goldens, run on the old and the new view; the probe that times a load and its first
  frames); plan 2's fixes this plan keeps (the wheel zoom that keeps the point under the cursor, snapping and rendering
  past `int`'s range computed in floating point, a zoom that keeps its pivot still, a resize of the scene or the window
  that keeps the view, and a drift and a pan bounded at `int`'s range: its §7.10, §7.11, §7.14 and §7.16).
- **Lands before:** the model-cost round, which works on the new model and measures the CPU backend's painting; then
  plan 14, whose GPU renderer is a second backend behind this plan's render interface, set as the view's viewport, on
  the model as the round leaves it.
- **Branch and ledger:** `12-view`, from `11-controller` once plan 11 has landed, in slices (the plans' rules, §1 and
  §3). `LEDGER_12_view.md` has a row for every step, check and open question below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing", and
  plan 10's own rules hold here too: a replacement runs beside what it replaces until plan 1's goldens pass on both.
  Its decisions are numbered P12.D1 on.

## 1. Where `master` stands: the view and its painting

`GraphicsView` zooms on a ladder of 1.25^n for n from −9 to +7, with the wheel and the keyboard; plan 2 makes the wheel
keep the point under the cursor. It pans with the middle button and with Space, fits the selection when there is one and
otherwise the circuit, snapped down to a step (it reads the selection through `scene()->selectedItems()`, which plan
10's P10.13 empties, so zoom-to-selection reads the session's selection from then), and keeps the old view's
`CacheBackground` (set in `App/Scene/GraphicsView.cpp`, and again on the workspace's view in `Workspace.cpp`), which
this plan drops by name with the reason (§2.1); and sizes its scroll ranges as `resizeScene` computes them, a resized
view keeping its centre and a range over all it shows (plan 2's P2.48b). Wire antialiasing is adaptive: it turns off
while a paint pass is over its 50 ms budget and comes back when the canvas has been idle (300 ms after a pass, 3 s after
a flip); each wire reports activity to the scene and asks it whether to antialias. Elements use Qt's device-coordinate
cache: a per-element pixmap of its bounds, used by `scene->render()` too (exports, the minimap, goldens), rendered at
the sub-pixel phase of the paint that fills it and reused at a later phase after a pure translation (up to half a pixel
off); any transform that is not a scale or a quarter turn re-renders it on every paint.

After plan 10, ports, wires and labels are plain objects drawn by one layer item each, and what they carry for drawing
alone is the session's and the layers' (plan 10's §2.5 and §2.10); after plan 11, the controller takes the interaction
and the old view draws the clipboard's selection image through its interface.

## 2. What plan 12 builds

### 2.1 The new view

`CanvasView`, a `QAbstractScrollArea` (P12.D1), keeps `GraphicsView`'s public surface: zoom in and out, reset, zoom to
fit, the can-zoom queries, `zoomChanged`, `setFastMode`, the viewport transform, `mapToScene`, `mapFromScene`,
`centerOn`, `fitInView`, `ensureVisible`, the scroll bars and `transform().m11()`; the zoom ladder with the anchor under
the mouse, zoom to fit snapped down to a step, middle-button and Space panning, wheel zoom, and scroll ranges as
`resizeScene` computes them. The backend's host widget is the viewport. A scroll area's viewport filter takes the
viewport's paint and resize events for the scroll area's own handlers, while a `QRhiWidget` renders from its own
`paintEvent` and resizes its target from its `resizeEvent`, so `viewportEvent` hands both to a GPU viewport, or it never
renders (a spike showed no frame and no `QRhi` created). A backend switch replaces the viewport, and `setViewport`
deletes the old one, so the view emits `viewportReplaced`: the minimap watches the viewport's resizes and reinstalls
its event filter, or its view rectangle stops following the window. The view keeps `GraphicsView`'s accessible name
and What's This text with their translation context. The interaction reaches the view only through the controller's
requests.

The old view's `CacheBackground` is dropped by name. A scroll area has no cache mode, and the CPU backend's scrolling
by blit (§2.4) reuses the painted background as the cache did on a pan; a zoom repainted the cached background on
`master` too. If P12.10's pan and zoom measurement shows the background's paint in the CPU profile above `master`'s,
the backend caches the grid per zoom instead, and P12.4's row says so.

### 2.2 The CPU backend

The painters leave the layer items for the render target (P12.1), drawing what the layers drew. `WirePainter` draws the
wires in order (the highlight halo, then the selection or status pen, from the theme it is handed) with `master`'s
adaptive antialiasing (P12.D6); the click target is stroked at a hit width of 3 (5 for Error) with the stroker's default
caps and joins. `PortPainter` draws an input circle or an output triangle, the status pen, a brush or the hover
highlight, glyphs within the hit square. `LabelPainter` draws in the label font and the theme's label colour at the
label's scene transform, with the label index. `ElementPainter` draws the selection while selected, then the body or
its sprite (P12.D5), in the theme handed; the background and the grid; dirty rectangles from the listener and from the
runner's changed slots (plan 7), which name the ports and wires whose status changed, scrolling by blit, culling by the
view rectangle. Two modes: interactive, with sprites, and export, vectors only, for PDF through `QPrinter`, images, the
clipboard image (which it implements through plan 11's interface), MCP screenshots, the IC preview and the minimap.
Qt's device-coordinate cache goes. The CPU backend is the fallback and the parity reference for plan 1's goldens, and
it draws what `master` draws.

**The sprite cache.** A sprite's key is the picture key (plan 4), the theme, the area of element coordinates covered,
the device transform's linear part (zoom, turn and flips drawn into the sprite, so drawing is a copy), the place of
its origin in device pixels (§2.3), the pixel ratio and the render hints, compared exactly. A sprite is rendered one
pixel clear of its area on each side, is null past 2,048 device pixels (the caller draws vectors), and is drawn by
copying at whole pixels. Eviction is least recently used by bytes, 64 MiB, the newest kept alone past the budget. The
transform used is the world transform by the window-to-viewport mapping without the pixel ratio
(`combinedTransform()` includes it: a ratio-2 sprite was drawn at double size). Its test covers every case at zoom
steps 0.8^9 to 1.25^7, quarter phases, selection, ratios 1, 1.25, 1.5 and 2 and both themes, within 4 per channel
(translucent layers are rounded twice); the wireless indicator, an unsmoothed scaled pixmap sampled by the whole pixel
it lands on, is compared with vectors moved by whole pixels.

### 2.3 Sprites at fractional pixel ratios

At pixel ratios above 1 a picture's raster was seen to depend on where its origin falls on the logical pixel grid (by
19 to 31 per colour channel at ratio 2). The branch placed sprites in device pixels and keyed them by their
origin's place within a period of the ratio (its numerator in device pixels: 2 at 2, 3 at 1.5, 5 at 1.25); a ratio
whose reduced denominator exceeds 8 (1.1, 1.3, 1.7, ...) had no usable period and drew bodies as vectors. In
instructions per pan the period keys cost +5.2% and +2.7% (fresh and warm) at 1.25, within 1% at 1.5 and 2, and about
three times (+206%, +215%) at 1.1. The decision (P12.D4) is to place a sprite by its device phase alone and redraw the
glows without blur filters, on a premise never checked: that only pictures with a blur filter change with their place
on the logical grid. Its evidence: with sprites placed the old way, one blurred picture (the constant 1) failed the
body snapshots at 1.25, and a synthetic blurred glow failed at 1.25, 1.5 and 2; nothing was rendered at 1.1. Six
element types' pictures use blur filters (clock, LED, switch, constant 1, buzzer, audio box), and the same filters
render differently before Qt 6.8.

So a probe comes first (P12.3): every picture at positions that share a device-pixel phase but sit differently on the
logical grid, at 1.1, 1.25, 1.5 and 2, with and without the filters, and once with the ratio applied as a plain scale.
The glows are redrawn only if the probe shows the filters are the cause and no rendering route keeps the pictures as
they are; the user sees the redrawn pictures before they land. Otherwise the sprites stay keyed by period, the probe's
answer recorded with the rule it supports. Until it is settled, the cache keys by period, which is correct and costs at
most what the branch measured.

### 2.4 The cut

In buildable steps (P12.D3): the new view and the CPU backend beside the old view behind a developer switch, the tests
and plan 1's goldens run on both; the callers switched (`WorkSpace`, `MainWindow`, the minimap, the scene-to-interface
binder, the selection image, BeWavedDolphin, the IC preview, MCP, the exporter); the view-bound tests migrated; the old
view, the layer items, the proxy editor, the `Scene` adapter and its `QGraphicsScene` deleted; and last, `Element` drops
`QGraphicsObject` and `QObject` (P12.D2): its only base holds its id, and the pointers to elements that callers held
through `QObject` become ids. The element's geometry API keeps the names callers use (`pos`, `setPos`, `moveBy`, `x`,
`y`, `rotation`, `setRotation`, `boundingRect`, `sceneBoundingRect`, `sceneTransform` composed as `QTransform` did,
`mapToScene`, `mapFromScene`; `scene()` becomes `document()`); its body shape is plan 4's value (`BodyShape { QRectF
body; QPointF centre; QRectF decoration; }`, since a custom appearance's image size sets the body and the turning
centre), measured through plan 4's `BodyMeasure`, which presentation implements by reading image and SVG sizes without
rasterizing; plan 4 installs it in every program that has elements (`installPresenters()`, `App/Main.cpp`), headless
documents included, so this plan only checks that the document path still installs it. A `Port` holds its kind,
index, name (derived when asked), default status, required and visible flags, connections, owner, local placement and
its slot in the core's state; a `Connection` its two ports, its curve, visibility and id, and exists only when both
ends are attached. `status()` keeps its name on both and reads plan 7's core through the port's slot, the arrays the
renderers read (P7.D1); the statuses plan 7's runner publishes into the old ports and wires go with them. A port's
`pos()`, `scenePos()` and `transform()` and a wire's `path()` keep their meanings, which plan 1's dumps read (P12.12).

### 2.5 Documentation, measurement and the manual pass

The developer guide describes the view and the backends. The CPU backend is measured after the plan against `master`
on plan 1's fixtures (a pan, a zoom, a status change, a load's first frames), since it may be slower than today
(P12.10), and plan 1's memory probe at this plan's end shows the old scene's items gone. A pass by hand covers what
this plan changes: palette drag, wire drag, the rubber band, the property editor, themes, high DPI at 1.25 and 1.5,
many tabs, the large fixtures, tours and exercises, right-to-left layouts.

## 3. Pitfalls

- **A double-click that Qt delivers as a press** (plan 11's pitfall): plan 3's `TestInputElements` slots run on both
  views until the old one goes.
- **Qt's BSP index rebuild after a load** was `master`'s (P12.13, answered by plan 1's P1.23 and plan 2's P2.38: 20.4 s
  on the 8,000-element circuit, quadratic in the spanning wires); P12.10 measures against those figures, once the
  scene is deleted.
- **`QHash::erase` moves what is left,** so the sprite cache evicts the oldest before the newest comes in, and a test
  checks that each sprite returned is the one asked for through 1,000 evictions.
- **A sprite at a fractional ratio** is placed and phased in device pixels; tests run at 1.25 and 1.5, not only at 1
  and 2.
- **Translation contexts:** the view's strings keep `GraphicsView`'s context; the translatable-strings golden shows a
  context that moved.

## 4. Steps and slices

| Row | Was | Step | Slice |
|---|---|---|---|
| P12.1 | half of P9.11 | The painters out of the layer items (§2.2) | 1 |
| P12.2 | P9.12 | The sprite cache; bodies as sprites in a view and vectors in exports; Qt's device cache gone (§2.2) | 1 |
| P12.3 | P9.13 | The sprite probe at 1.1, 1.25, 1.5 and 2, and what it decides (§2.3) | 1 |
| P12.4 | P9.19 | The new view and the CPU backend beside the old view, the goldens on both (§2.1, §2.4) | 2 |
| P12.5 | P9.20 | The callers switched to the new view (§2.4) | 2 |
| P12.6 | P9.21 | The view-bound tests migrated (§2.4) | 2 |
| P12.7 | P9.22 | The old view, the layer items, the proxy editor and the scene deleted (§2.4) | 3 |
| P12.8 | P9.23 | `Element` a plain class; pointers to elements become ids (§2.4) | 3 |
| P12.12 | P9.30 | Keep a port's `pos()` and `scenePos()` and a wire's `path()`, with the meanings plan 10 kept (its §2.5), when the cut makes ports and wires plain classes (§2.4) | 3 |
| P12.9 | P9.24 | The developer guide and the build documents (§2.5) | 3 |
| P12.10 | P9.25 | The CPU backend measured against `master` (§2.5) | after |
| P12.11 | P9.26 | The manual pass (§2.5) | after |

The check of §6 is a row too (P12.13), and so are the rendering baseline and the memory probe at the plan's end
(P12.14). P12.1 is the painters half of one row of the editor plan before the split,
whose presentation-state half is plan 10's P10.11 (the rules' §5).

## 5. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P12.D1. A new view on `QAbstractScrollArea`,** with the old view's surface, its viewport the rendering backend's
  widget. Basis: measured in the spikes: with the scroll bars still, a `QRhiWidget` as a scroll area's viewport beside
  both bars and a label cost 1.6 to 2.8 ms per frame of panning; panning through the scroll bar, which repaints as it
  moves, cost 15.1 to 15.9 ms, and a scroll-bar update alone about 10 ms. The texture widget adds 0 to 3 ms over a
  raster viewport (7.5 to 10.4 ms per scroll-bar repaint in a raster window, same VM), so the scroll bar's repaint, not
  the `QRhiWidget`, is the cost; the viewport filter must hand paint and resize to a GPU viewport; the user's ruling of
  2026-10-03/04.
- **P12.D2. The element is a plain class** once the old view goes, its only base holding its id. Basis: read on
  `master` (click selection, multi-element drag, the selection list and change notifications come from Qt's item
  handlers and flags, so each is implemented in the editor before the flags go off, pinned by plan 1's pointer and
  wire-geometry goldens; plan 10 does that); the user's ruling of 2026-10-03/04.
- **P12.D3. The old and the new view side by side, then the old deleted.** Basis: the plans' rules (§2: a replacement
  runs beside what it replaces until proven); the user's ruling of 2026-10-03/04.
- **P12.D4. Sprites at every pixel ratio, the glows redrawn without blur filters,** **unverified:** a probe first
  (§2.3), the glows redrawn only if it shows the filters are the cause, and the user sees them before they land.
  Basis: the user's ruling of 2026-10-20, on an unmeasured premise; the user's "ok, i'll wait" of 2026-10-21 for the
  pictures.
- **P12.D5. The renderers draw the selection;** a picture's key leaves it out, so one drawing serves a selected and an
  unselected element. Basis: tested on the branch (every body state by orientation by theme: one key per drawing and
  one drawing per key); the user's ruling of 2026-10-03/04.
- **P12.D6. The CPU backend keeps `master`'s adaptive wire antialiasing;** the GPU's 4× multisampling is plan 14's.
  Basis: read on `master` (§1); the user's acceptance of 2026-10-03/04.

## 6. Claims to check and open questions

- **Whether today's `master` still pays Qt's BSP index rebuild after a load** (P12.13), as the July 2026 profile found:
  answered by plan 1's probe and plan 2's P2.38; the plain-object layers and the deleted scene are measured against it
  (P12.10).
- **The redrawn glows,** if the probe leads to them (P12.3), shown to the user before their slice is finished.

## 7. Risks

| Risk | Mitigation |
|---|---|
| Behaviour drift in the reimplemented view, hit testing or stacking | Plan 1's goldens run on the old and the new view |
| The CPU backend is slower than today | Measured after the plan (P12.10) |
| The sprite rule rests on an unchecked premise | The probe first; period keys until it settles (§2.3) |
| A GPU viewport never renders behind the scroll area's filter | The view hands paint and resize to it; a test with a viewport that records them |
| Callers hold elements through `QObject` | Pointers become ids at the cut, every caller compiler-checked |

## 8. What other plans take from plan 12

- **The model-cost round,** which follows this plan: the CPU backend's painting, measured on the new model, and the
  model the cut leaves.
- **Plan 14:** the render target and the `RenderBackend` interface; the view whose viewport is the backend's widget,
  and its `viewportReplaced`; the sprite key and cache; the ports holding their slots in the core; the CPU backend as
  the fallback and the parity reference.

## 9. The branch's work, as evidence

Each step was built on `gpu-canvas`, where its commits show the change and its tests; plan 12 writes its own on
`master`. A hash is the branch's, kept read-only.

| Step | Commits on the branch |
|---|---|
| The painters | `05f8915c8`, `dac6ba743`, `7fb8a7d90`, `25029647d`, `360445c7f` |
| The sprite cache and sprites in a view | `e0cc6791e`, `8e7c5e1a6` |
| The pan probe at fractional ratios | `daf94c677`, `25ddb499d` |

The branch never built the new view or the cut.
