# Ledger: plan 14, GPU canvas

Tracks the items of `.claude/PLAN_14_gpu_canvas.md`. The plan says what and why; this file says where each item
stands.

**Rules** (the plans' rules, §3): one row per item, with the plan's ID; a task found along the way gets the next free
sub-ID of the item it belongs to (`P14.7a`, `P14.7b`, ...) and a line in the log. Status: `todo`, `doing`, `done`
(committed), `blocked` (on what, in the notes), `carried` (to the later step that closes it) or `dropped` (why, with the
user's decision). The Commits column lists the code commits of the item; a record commit is named in the log. Every
status change gets a dated line in the log.

**Branch:** `14-gpu-canvas`, from `13-model-cost` once the model-cost round has landed; not created yet.

**Open decisions:** none yet; P14.22 (what fast mode does on the GPU) is settled once P14.17 has measured the budgets,
and P14.25 needs the user before Automatic picks the GPU.

Each row's notes say how its check is shown to fail; "as in a spike" marks a break a spike ran and saw fail.

| ID | Item | Status | Commits | Notes |
|---|---|---|---|---|
| P14.1 | Build plumbing: the option, the shaders, CI's modules, the dev container, packaging, the documents' lines; the shells in the GPU target (§2.1, §2.11, §2.12) | todo | | Shown to fail: a build configured without `qtshadertools` fails instead of building CPU-only. Exercised on the branch: `gh workflow run` for deploy (a dry run), translate and fresh-deps, with the run ids in the log; CodeQL and coverage by a dispatch added for the branch's run, or a local configure with the same modules, recorded as an open row. Plan 2b's QC.8 and QC.16a close here, in the same workflows: every `aqtsource` line gone if an aqtinstall release reads Qt 6.11 and later's Windows x64 repository, and go-appimage's own build back if one takes Qt 6.12; what upstream has not shipped by then stays, its row named in this plan's log |
| P14.2 | The render pass, pipelines and bindings; the offscreen and Null test harness (§2.13) | todo | | Shown to fail: a job with `WIREDPANDA_REQUIRE_RHI` set and no backend fails instead of skipping |
| P14.3 | The host as the view's viewport, its real-input check and the two tab-switch questions (§2.1) | todo | | Shown to fail: a viewport whose paint and resize the view keeps never renders (as in a spike); P14.20 answered here |
| P14.4 | The per-tab lifecycle (§2.9) | todo | | Shown to fail: a hidden tab that keeps its GPU resources |
| P14.5 | The startup probe, the setting with its override (Automatic still the CPU), the fallback (§2.10) | todo | | Shown to fail: a CPU adapter, or pipelines that do not build, taken as the GPU |
| P14.6 | The mirror: slots, the free list, dirty ranges, the listener's changes, the dirty-marking and from-scratch tests (§2.2) | todo | | Shown to fail: a change kind left out of the dirty marking, against the mirror built from scratch |
| P14.7 | Wires: the curve in the shader, the status gather, the style table, selection, the halo, the wire being routed, the long-wire threshold (§2.3, §2.4) | todo | | Parity renders against the CPU backend on llvmpipe and Metal. Shown to fail: the GPU layer skipped; a status colour swapped in the style table; the halo omitted; the draw order reversed. The harness asserts the frame came from the GPU backend on the required API, so a silent fallback to the CPU fails |
| P14.8 | Ports (§2.5) | todo | | Parity renders. Shown to fail: the port's glyph drawn in the wrong colour; the GPU frame from the CPU backend (the source check) |
| P14.9 | Elements: quads, sprite atlases per zoom level, the budgeted re-render, eviction, every picture-key class, memory (§2.6) | todo | | Parity renders; shown to fail: a sprite kept after a change its key misses |
| P14.10 | Labels: shaping, the glyph atlas, right-to-left and CJK (§2.7) | todo | | Parity renders. Shown to fail: a label drawn with the atlas's first glyph; the right-to-left label mirrored; the GPU frame from the CPU backend |
| P14.11 | The background shader and the overlays in the shared draw order (§2.8) | todo | | Parity renders. Shown to fail: the overlays drawn before the wires; plan 11's drag ghost left out of the overlay order (plan 11's P11.1, §2.1) |
| P14.12 | Automatic picks the GPU, every layer passing its parity renders (§2.10) | todo | | After P14.25 |
| P14.13 | Device loss, pipeline and shader failure, the Sentry tags (§2.9, §2.10) | todo | | Shown to fail: after a fallback to the CPU backend, the minimap's view rectangle stops following a resized window |
| P14.14 | The GPU target's include rules enforced (§2.1) | todo | | Shown to fail: a `QRhi` header included outside the GPU target |
| P14.15 | The build documents and the developer guide (§2.15) | todo | | |
| P14.16 | The manual pass (§2.15) | todo | | |
| P14.17 | The budgets on real hardware, Linux and Windows (§6) | todo | | Pan, zoom and recolour under 3 ms of CPU; a drag frame under 6 ms; the 8,000-element circuit's first frame under 100 ms |
| P14.18 | The macOS speed (§6) | todo | | Unmeasured: no machine |
| P14.19 | Whether plan 10's listener is enough for the mirror (§6) | todo | | Settled by plan 10's P10.17 and, for an optimisation that changes the listener's events, the model-cost round's MC.11, both before this plan starts; P14.6's coverage test confirms it |
| P14.20 | The host across tab switches (§6) | todo | | Settled by P14.3 |
| P14.21 | The long-wire threshold (§6) | todo | | From the parity renders |
| P14.22 | What fast mode does on the GPU (§6) | todo | | After P14.17 |
| P14.23 | The atlases' memory and churn (§6) | todo | | The IC-heavy and 20,000-element circuits; zooming over many custom bodies |
| P14.24 | The GPU path on real drivers (§6) | todo | | A manual pass on Linux, Windows and a Mac where one is at hand |
| P14.25 | What the user sees new (§6) | todo | | Needs the user: multisampled wires, the setting and where it is offered |
| P14.26 | The rendering baseline and the memory probe at the plan's end (`PLAN_01_characterization.md` §4.7 and §4.8; the plans' rules, §3), a row in `.claude/RENDERING_BASELINE.md` | todo | | Added with the stack's split, 2026-12-21, which put the memory probe beside the baseline |

## Log

- 2026-10-21: the plan file and this ledger written on `gpu-canvas`, every row `todo`.
- 2026-10-21: the Qt floor raised to 6.8 at the user's ruling ("go with 6.8"): P14.D8 says 6.8, CI's `QRhi` coverage
  is 6.8 and 6.9, and the pitfall of blur filters before 6.8 went, no supported Qt having it. No row changes.
- 2026-10-28: P14.D1's basis states the comparison with Qt Quick, which cost the same per frame and lost on its
  hosts, its software fallback and its runtime libraries; kept at the user's ruling ("lets keep it"). No row
  changes.
- 2026-12-21: the stack split by concern, at the user's approval: this plan, plan 10 before, is plan 14, from
  `13-model-cost`; its references to the editor plan name plans 10 (the model, the listener, the layers), 11 (the
  overlay state) or 12 (the view, the painters, the sprite key). Every ID in this file renumbered by the rules' §5.
  Documentation only.
- 2026-12-21: P14.26 added: the rendering baseline and the memory probe at the plan's end (the rules' §3).
- 2026-12-21: the stack's validation. §1.4 and §3 name the ceiling's Qt as 6.12.1 (plan 2b's QC.9), and §1.4 places
  the floor's plan outside the numbered plans, not "the ten". Documentation only.
- 2026-12-25: P14.1 takes plan 2b's QC.8 and QC.16a, two pins that wait on other projects. Documentation only.
