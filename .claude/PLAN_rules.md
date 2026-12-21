# The plans' shared rules

The rules every plan file shares: the plans and their order (§1), the principles each inherits (§2), how each works
(§3), what is kept as evidence (§4), and how the plans were renumbered when the stack was split by concern (§5). A plan
file states only the rules that are its own. What applies to any work on this code base, the build's and the tests'
pitfalls among it, is in `CLAUDE.md`, under "Building and testing".

The plans restart the work of the `gpu-canvas` branch from `master`. That branch set out to reach three outcomes in one
plan: a canvas drawn on the GPU, whose cost does not grow with the circuit; a model that does not know how it is drawn
or edited, in layers that are each a build target; and one simulation with a functional and a temporal mode, written as
a data-oriented core whose state the renderers read. It finished five of its eleven phases and part of the sixth, then
held 574 commits since `master`, 259 of them code, none landed. On 2026-10-20 the user split the work into the plans
below, each recreated from `master` by intent, and kept the branch as evidence.

## 1. The plans and their order

| Order | Plan | File | Branch |
|---|---|---|---|
| 1 | Characterization on `master` | `PLAN_01_characterization.md` | `01-characterization` |
| 2 | Fixes to `master` | `PLAN_02_master_fixes.md` | `02-master-fixes` |
| 3 | The Qt 6.8 floor | `PLAN_02a_qt_floor.md` | `02a-qt-floor` |
| 4 | The Qt ceiling: Qt 6.12 | `PLAN_02b_qt_ceiling.md` | `02b-qt-ceiling` |
| 5 | Exception boundaries | `PLAN_02c_exception_boundaries.md` | `02c-exception-boundaries` |
| 6 | The element model | `PLAN_03_element_model.md` | `03-element-model` |
| 7 | Element presentation | `PLAN_04_element_presentation.md` | `04-element-presentation` |
| 8 | ICs and the document format | `PLAN_05_ics_and_format.md` | `05-ics-and-format` |
| 9 | Simulation semantics and its oracles | `PLAN_06_semantics.md` | `06-semantics` |
| 10 | The simulation core | `PLAN_07_core.md` | `07-core` |
| 11 | Export fidelity | `PLAN_08_export.md` | `08-export` |
| 12 | Temporal mode in the application | `PLAN_09_temporal_mode.md` | `09-temporal-mode` |
| 13 | The document | `PLAN_10_document.md` | `10-document` |
| 14 | The controller | `PLAN_11_controller.md` | `11-controller` |
| 15 | The view and the CPU backend | `PLAN_12_view.md` | `12-view` |
| 16 | The model-cost round | `PLAN_13_model_cost.md` | `13-model-cost` |
| 17 | GPU canvas | `PLAN_14_gpu_canvas.md` | `14-gpu-canvas` |

Each has a ledger beside it (`LEDGER_<same suffix>.md`). The plans run one at a time, in this order, each starting once
the one before it has landed; no plan runs beside another, so no plan carries a rule for whichever of two lands first
(the user, 2026-10-21: "we arent going to run plans in parallel. we are going to follow the order").

The branches stack, and nothing is merged into `master` (the user, 2026-10-21: "we arent going to merge anything to
master. we are going to do plan 1 on a branch then after it completes we will create a new branch from it and do plan
2 and so on"). `00-plans`, from `master`, holds every document of `.claude/`, and is the only branch that changes them
(the user, 2026-12-21: "move all mds to 00-plans"): a plan's rows, records and release notes are committed there, and
the copy a later branch carries is the one it started from, not read. The one document kept with the code is
`EXCEPTION_INVENTORY.md`, from plan 2c on, since CI compares its rows with the sources' lines commit by commit. Each
plan's branch starts from the branch before it in the table once that plan is finished, `01-characterization` from
`00-plans`, which then moves on ahead of it. A plan **lands** when its branch is
finished: every row done, dropped, or carried (its status names the later step that closes it, e.g. `carried (to P8.15)`;
a carried row closes when that step lands, and the later plan's ledger holds it), every slice checked (§3). "`master`" in the plans names the code the stack starts
from, `master` as `00-plans` branched from it, whose behaviour plan 1 pins; a later plan builds on the branches before
it. The branch names carry their plan's number, the floor, the ceiling and the exception boundaries a letter after
plan 2, which they follow, so the branches sort in their order.

On `gpu-canvas`, rendering, the editor, the element model, the simulation, temporal mode, both exporters and the file
format shared one branch and one order of phases, so an open question in one area held up the rest, and no part of it
was ever finished.

## 2. Principles

- **Ground truth first.** An oracle written apart from the implementation, exhaustive where it can be, comes before the
  code it checks. On the branch the core was compared with a reference simulator on every slot after every tick, and
  both implemented the same faulty rules for pulses and for Unknowns merged from orders that disagree, so the comparison
  found nothing; an exact oracle written apart from both found 94 unsound outputs in 1,500 random feedback circuits and
  6,522 contradicted slots in the walks of 102 shipped circuits.
- **The semantics before the code.** Plan 6 writes the simulation's spec, its oracles and the reference before plan 7
  writes the core. On the branch the rules were amended three times after the core was written (2026-10-16, -19 and
  -20), and each amendment had to be carried into code already written. A refactor is checked against plan 1's
  goldens, which pin `master`'s behaviour exactly; a change to the semantics is checked against plan 6's spec. So plans
  3 to 5, which change no simulation behaviour, come before the spec, and the spec is written once, on the model its
  reference reads, directly before the first code that changes the semantics.
- **Measure, then decide.** A claim is checked before a decision rests on it, and a decision says what evidence it has;
  one that rests on an observation stays unverified, with a ledger row, until a measurement backs it. A count is taken
  where a plan acts on it: on the branch the plan starts from (`master` for plan 1). On the branch the decision to redraw the glows without blur filters rested on
  one element type's picture, and a review of 395 commits found 8 claims in the plan or in commit messages that the
  code did not bear out; the restart's first draft repeated four claims that were wrong when checked (a commit count,
  six defects said to be on `master` that were the branch's own, a count of affected types, and a count taken on the
  branch instead of `master`).
- **One concern at a time, finished.** Each plan holds one concern and is finished before the next starts, each of its
  commits leaving the application working. A concern is held by one plan: its structural changes are made there, later
  plans read it, and no plan keeps something alive for a later one. What only old code reads goes with its last
  reader. A plan that opens a disagreement (a switch after which two parts follow different rules) is followed directly
  by the plan that closes it. On the first order of these plans an IC's structure was spread over five plans, two rows
  carried to a third, and a rule against a release held a disagreement open across a plan in between (§5).
- **Nothing in prose only.** An open item, a user choice or an unchecked claim written anywhere gets a ledger row in the
  same change, and every code commit is listed in its row (a record commit is named in the log). On 2026-10-20 an audit of the branch's ledger gave 19 items the
  row they lacked and found 41 code commits that no row listed.
- **A check counts once it has failed.** A golden, a test or a probe is broken on purpose once (an order reversed, a
  render skipped, a type removed from a list, a fixed defect put back) and must fail before it is trusted, and a probe
  is shown to reach the state it asks about before its answer counts. On the branch these passed while pinning nothing:
  clock tests that never called `update()` after their command, where the rebuild resets the clock; an ink check on an
  opaque picture; a port-count edit on an element whose count cannot change; wire geometry read with rendering off,
  where a wire builds no path; a translatable-strings golden compared with a stale extraction; display goldens pinned
  unlit, since orienting an element reset its unwired inputs; and an analysis whose probe circuits left a Mux data
  input unwired, so the clock never left Unknown and the probes asked nothing.
- **Name what goes.** A rewrite lists what the code it replaces does and keeps or drops each behaviour by name. An
  earlier engine rewrite dropped `master`'s idle-tick skip as an undocumented side effect, and made the test that
  visuals flush on a later idle tick vacuous; it was found only by asking what `master` had that the rewrite removed.
- **Enumerate a pattern, not its instances.** Where one defect shows a pattern (a status read as a level, a cast that
  hides a non-level), the repository is searched for every instance at once. On an earlier branch six such boundaries
  each picked a different wrong answer for the same Unknown (`false`, a raw −1, a clean high, a −1 that broke a column
  count, `1'b0`, and `true` written back into live state); they were found by enumerating `== Status::Active`,
  `static_cast<bool>` and `defaultValue()` across the repository.
- **The document format is extended, never broken.** A plan that changes what a document holds extends the current
  format: older files read as before, a file the application writes reads back and saves again byte for byte, and each
  extension is tested by reading files written before it. Plan 1's saved-payload golden pins the format first.
- **A refactor preserves behaviour, and every golden change is named by its cause.** Plan 1's goldens of `master`'s
  behaviour land first, so a structural change that silently alters a picture, a hit result, a trace or a file's bytes
  fails one. The application works after every commit, a replacement running beside what it replaces until it is
  proven. Layering is enforced by build targets, not described. A string keeps its translation context when its code
  moves, so the catalogs keep matching. Each rule lives in one place (a parameter's type, default, range, file key and
  editor in its schema; the simulation's semantics in one spec that the core and the reference implement). No
  compatibility code for unreleased work. Comments state live constraints, with no history.

## 3. How every plan works

- **Recreated by intent.** Nothing is cherry-picked, and no file is copied or merged from `gpu-canvas` or the other
  branches of §4: they show what to build and how to test it, not the bytes. The migration (§6) holds the first stack's
  branches to the same rule.
- **A plan file, a ledger and a branch per plan.** Each plan has a plan file, a ledger and decision numbers of its own
  (`P1.D1`, `QF.D1`, `MC.D1`, ...). The ledger has a row for every item, and for every open item, user choice and
  unchecked claim, written in the change that finds it; a task found along the way gets the next free sub-ID of its item
  (`P1.4a`) and a log line. A row's status is `todo`, `doing`, `done` (committed), `blocked` (on what, in its notes),
  `carried` (to the later step that closes it, §1) or `dropped` (why, with the user's decision); every code commit is
  listed in its row; every status change gets a dated line in the ledger's log. The plan is implemented on its own
  branch (§1), started from the branch before it once that plan has landed.
- **Slices.** A plan's steps are grouped in slices: the plan's step table names each step's slice, and the ledger rows carry the same step ids: a slice is a stretch of commits that
  leaves the application building and working, checked as one before the next slice starts. The plan's branch is
  pushed after each slice, which runs the build, Sanitizers, docs and lint workflows (each runs on a push to any branch
  but `master`, for the paths it watches). CodeQL, coverage and the fresh distro workflow run only on `master`, on pull
  requests to it or on a schedule, so a push never runs them; a plan that needs the fresh distro workflow starts it
  on its branch by hand (`gh workflow run fresh-deps.yml --ref <branch>`).
- **Each commit correct from its first line; a landed plan is rewritten only with every later branch rebased onto it.** A fix to a commit of the plan in progress
  is folded into that commit, whenever needed and without asking (the user's word of 2026-10-23), by an autosquash
  rebase of that plan's branch; every commit it rewrites is built and tested again, as the next rule says. On
  `gpu-canvas` hand-resolved conflicts left a brace as `>}` and a blank line that a fix had removed, which no conflict
  marker showed. So after the fold the tip's tree is compared with a backup branch's, and the backup is then deleted
  without asking (the user's word of 2026-10-23). A plan that has landed is rewritten too when work belongs to it: a
  fix to its code, or work the user places in it, goes on that plan's branch, folded into the commit it belongs to or
  a commit of its own, and every later branch is rebased onto it, its tree checked and its ledgers' hashes re-mapped
  (the user's words of 2026-10-30, "whats wrong with making that fix in plan 2? just rebase the branches that come
  after", and 2026-10-31).
- **Checked before it lands.** Every commit of the stack that changes code is built locally on its own and the suite
  run on it, not only the tip: when it is written, and again whenever a fold or a restack rewrites it (the user's
  ruling of 2026-12-21, "we should bring back the compile/test all commits when doing this new stack", which reverses
  the tip-only checks of 2026-10-23 and 2026-11-01). It holds from the migration to the new stack on, not for work on
  the old branches before it, such as the reviews' fixes, which keep the tip-only checks (the user, 2026-12-21: "we
  arent doing per-commit rule before the migration"). A commit that changes only documents is not built. The build is
  the relwithdebinfo preset, with GCC (`CLAUDE.md`, "Building and testing"); a failure is fixed in the commit that has
  it, by a fold, and the commits after it are built and tested again. Each new check is broken once, by its mutation
  run. What a local GCC build does not cover is CI's: compiling each source alone, outside a unity batch and without
  the precompiled header, which CI's Build workflow does on every C++ change in its no-unity/PCH job, as do the
  sanitizer builds when they run (`CLAUDE.md`, "Building and testing"; the user's words of 2026-11-01, "doesnt ci
  already handles that too?"). The push runs CI, which covers Qt 6.8 and 6.12, the sanitizers and Apple clang, and a
  plan lands only on a green run. On `gpu-canvas` each phase was written without
  building it and built at its gate, which then found what the writing had missed: a debug gate passed a null
  dereference that GCC reports only at `-O2`, Qt 6.7.3's defects showed only once a gate ran it, and includes that a
  unity batch or the precompiled header supplied stayed hidden until a change shifted the batches.
- **The user's standing rulings.** No clang checking at all: ASan, UBSan and clang are left to CI (its Sanitizers
  workflow and its macOS jobs' Apple clang build). Validation runs on the relwithdebinfo preset. Callgrind and
  performance baselines stay out of the checks before a slice is finished; performance is measured on the named
  fixtures after a plan lands: at every plan's end, the rendering baseline and the memory probe (plan 1's §4.7 and
  §4.8, `Scripts/profile_probe.sh baseline`) are run and their figures recorded in `.claude/RENDERING_BASELINE.md`, a
  row in the plan's ledger. The fuzz
  harnesses run on the user's machine in coverage-guided rounds (a short run, then the corpus's coverage read and the
  harness changed to reach what it misses), not in CI, and a slice that adds or changes a harness is finished after its
  rounds.
- **Rules for every new test.** No absolute wall-time bounds (ratios or counts instead); CTest labels that match what
  the test does; no history or defect IDs in comments; the tests of the model, presentation, controller, mirror,
  simulation core and CPU backend run under ASan and UBSan in CI.
- **Not carried from `gpu-canvas`:** squashing a long branch's fixes into earlier commits at phase gates, checked only
  at the tip; one order for all the work; and everything about landing `gpu-canvas` itself.

## 4. Kept as evidence

Read-only, none merged. A hash a plan cites is on the branch it names.

- `gpu-canvas`, with the backup branches of its squashes (`gpu-canvas-pre-squash`, `gpu-canvas-pre-squash-5v`,
  `gpu-canvas-pre-r14`, `gpu-canvas-pre-squash-goldens`, `gpu-canvas-pre-squash-includes`, `gpu-canvas-pre-fold-review`,
  `gpu-canvas-pre-fold-rs9`). Its `.claude/` holds the restart's write-up (`RESTART_gpu_canvas.md`), the lessons note,
  the decisions note with the old plan's decision numbers, the inventory mapping every old item to a plan, the old plan
  and its ledger, the squash record and the analysis notes.
- `temporal-engine`: 20 code commits on the `master` of 2026-08-29, then five commits of its review: an event-driven
  engine with a zero-delay and a temporal mode, a timed-run bracket for sweeps, BeWavedDolphin's temporal waveforms, a
  per-element delay editor, MCP delays and sweeps, temporal example circuits, a mode selector, and the fixes found on
  the way. The older `unified-event-engine` (55 commits on the same base) mixes the engine, temporal mode, a live
  analyzer in BeWavedDolphin, a step debugger and unrelated fixes.
- `perf/load-hotspots`: 93 commits on the `master` of 2026-08-30, load and paint optimisations of `master`'s view,
  measured on the 8,000-element circuit, and the characterization tests and tools plan 1 recreates.
- `spike/gpu-scene`: five spike commits on `perf/load-hotspots`, behind the CMake option `WIREDPANDA_GPU_SPIKE`:
  renderer experiments (Qt Quick's scene graph, a `QRhiWidget` wire renderer and viewport, raster and OpenGL
  comparisons) and a spike that flattens the simulation into arrays. Both reach private state through friend structs
  and build with `-Wno-error`.
- `qtquick-rewrite` and `qtquick-rewrite-v2`: the interface rewritten in Qt Quick, out of scope, but for one lesson its
  canvas taught: drawn on the GPU, yet rebuilding every element's cache key, bounds and port positions on the CPU each
  frame, it first cost 54% more CPU than the widgets view on a 2,000-element circuit.

## 5. The renumbering of 2026-12-21

The plans were first numbered 1 to 10, with three plans after plan 2 and a round after plan 9. Their order put an IC's
structure in five plans, a plan between the core's switch and the exporters' move, element presentation in the element
model's plan, and the document, the controller and the view in one plan. On 2026-12-21 the user approved the stack
split by concern (`.claude/PROPOSAL_stack_from_scratch.md`) and its renumbering, every ID with it. Commit messages,
records, reviews and code comments written before it keep the old IDs; this map resolves them.

| Old plan | New plan | Rows | Decisions |
|---|---|---|---|
| 1, 2, 2a, 2b, 2c | unchanged | unchanged | unchanged |
| 3, element types | 03, the element model | P3.n stays P3.n, except the rows below | P3.Dn stays, except the decisions below |
| 3 | 1 | P3.2 to P1.50 | |
| 3 | 04, element presentation | P3.12 to P4.1, P3.13 to P4.2, P3.14 to P4.3, P3.15 to P4.4, P3.16 to P4.5, P3.23 to P4.7, P3.27 to P4.8, P3.28 to P4.9; in part, P3.20 to P4.6 and P3.25 to P4.10 | P3.D4 to P4.D1, P3.D6 to P4.D2, P3.D9 to P4.D3, P3.D10 to P4.D4, P3.D11 to P4.D5 |
| 4, ICs and the format | 05 | P4.n to P5.n | P4.Dn to P5.Dn |
| 5, semantics | 06 | P5.n to P6.n | P5.Dn to P6.Dn |
| 6, the core | 07 | P6.n to P7.n | P6.Dn to P7.Dn |
| 7, temporal mode | 09 | P7.n to P9.n | P7.Dn to P9.Dn |
| 8, export | 08 | P8.n stays, except P8.12 to P9.18 | P8.Dn stays, except P8.D3 to P9.D6 and P8.D4 to P9.D7 |
| 9, the editor | 10, the document | P9.1 to P9.11 to P10.1 to P10.11, P9.14 to P10.12, P9.15 to P10.13, P9.16 to P10.14, P9.31 to P10.15, P9.28 to P10.16, P9.29 to P10.17 | P9.D1 to P10.D1, P9.D3 to P10.D2, P9.D5 to P10.D3, P9.D8 to P10.D4, P9.D9 to P10.D5, P9.D10 to P10.D6 |
| 9 | 11, the controller | P9.17 to P11.1, P9.18 to P11.2, P9.32 to P11.3 | P9.D6 to P11.D1 |
| 9 | 12, the view | P9.12 to P12.2, P9.13 to P12.3, P9.19 to P9.26 to P12.4 to P12.11, P9.30 to P12.12, P9.27 to P12.13 | P9.D2 to P12.D1, P9.D4 to P12.D2, P9.D7 to P12.D3, P9.D11 to P12.D4, P9.D12 to P12.D5, P9.D13 to P12.D6 |
| 9a, the model-cost round | 13 | `MC` unchanged | `MC` unchanged |
| 10, the GPU canvas | 14 | P10.n to P14.n | P10.Dn to P14.Dn |

A sub-ID keeps its suffix (P3.12b to P4.1b). P9.11 was two things: presentation state off ports and wires, which is
P10.11, and the painters out of the layer items, which is P12.1.

## 6. The migration to the new stack

The branches built before the renumbering (§5) are remade as the new stack's, in the order below (the user's approval
of 2026-12-21). `LEDGER_migration.md` tracks it. The old tips are tagged `archive/2026-12-21/<branch>`, `plans-redraft`
with them, and stay as evidence.

- **Every commit is recreated by intent, by hand** (the user, 2026-12-21: "i dont want you actually
  rebasing/cherrying-pick commits. i want you to recreate each commit by intent, manually editing files"). The old
  commit is read for what it does and why; its change is then edited into the new branch's files, with what later
  commits corrected in it already in place, so no commit is written with a fault a later one fixes. No rebase,
  cherry-pick, `git apply`, merge or checkout of a file from an old branch. Generated files (goldens, `.panda`
  fixtures, atlases) are generated again by the code of the commit that owns them.
- **Built and tested as it is written** (§3), in the main checkout, not a worktree (the user, 2026-12-21), before the
  next commit is started. So a fault is fixed while its commit is the branch's last.
- **A branch is checked against the old one** when its last commit is in: the difference between the two tips' trees,
  outside `.claude/`, is read whole, and each part of it is named by its cause (a row done here, a commit moved to
  another branch, a correction) in the migration's ledger. What has no cause is a mistake.
- **The open reviews wait** (the user, 2026-12-21: "we can repoint each finding after we finish the migration"): the
  `REVIEW_`, `RESTRUCTURE_` and `ANALYSIS_` files and the cross-check are not worked through first. Their findings
  are pointed at the new branches and commits afterwards (MG.7), and fixed or closed then.

1. The documents on `00-plans`.
2. Plans 1 to 2c, each with the rows the redraft placed on it: P1.50b, P1.51 and P1.53 on plan 1, P2.92a on plan 2,
   QF.13 on 2a, QC.14 on 2b.
3. `03-element-types` divided into `03-element-model` and `04-element-presentation` (P3.31, P4.12).
4. `05-ics-and-format`, from `04-ics-and-format`, then plan 5's new steps P5.20, P5.21, P5.22 and P5.11 (P5.23).
5. `06-semantics`, from `05-semantics`, on plan 5's new code (P6.65).
6. Each branch pushed when it is finished and CI run on its tip.
