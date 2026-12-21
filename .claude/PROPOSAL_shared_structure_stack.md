# Proposal: changes to the plan stack for the shared IC structure

Status: proposal only. No plan file on `00-plans` has been edited, and nothing is committed. Plan references are to
`00-plans` (`.claude/PLAN_*.md`). Measurements are from `05-semantics`, `build-relwithdebinfo`, rendering on, heap in use
(`mallinfo2` `uordblks` + `hblkhd`), probe diff at `scratchpad/memory-probe.diff`.

## 0. Where the memory goes today

| Fixture | Loaded per copy | Simulated per copy | State per copy | Undo snapshot per copy |
|---|---|---|---|---|
| `level9_cpu_16bit_risc` | 82.6 MB | 84.3 MB | 39,964 B | 78 KB |
| `level9_single_cycle_cpu_8bit` | 37.9 MB | 38.8 MB | 17,880 B | 46 KB |
| `level9_multi_cycle_cpu_8bit` | 38.0 MB | 38.8 MB | 17,924 B | 46 KB |

16-bit CPU at N = 100: 8.27 GB loaded, 8.44 GB simulated. First copy's fixed cost, about 4.8 MB (inferred from the
N = 1 intercept, not measured alone). The per-copy cost is object graph, not simulation state (state is about 0.05% of
it). Plan 6 keeps the object graph by design (P6.D9); plan 8 deletes it last (P8.15, P8.D10). That ordering is the root
of the problem: nothing in the stack owns a memory figure that falls before plan 8.

## 1. Proposals

### P1. Give memory an owner: stage gates with numbers

Add measured memory rows to the stack, not only P6.28 (which has no threshold, §2.16):

| Gate | After | Check (16-bit CPU, N = 1, 10, 100, rendering on) |
|---|---|---|
| G0 | today | 82.6 MB loaded per copy (measured) |
| G1 | `02-master-fixes` (P1 below) | per copy about 20 MB lower. Estimate from the attribution; measure |
| G2 | plan 6 (P2 or P3 below) | per copy marginal at most 1 MB, measured |
| G3 | plan 8a (P4 below) | N = 100 at most 100 MB simulated. Marginal per copy at most 100 KB |

G3's target differs from the design doc's "about 90 MB". That figure assumed the shared template costs one full
expansion (83 MB). Nothing measured that. The template is flat arrays and should be far smaller. Report its size at
N = 1 and do not assume it.

### P2. Lazy instance internals (alternative to P4; evaluate first)

Today plan 6 keeps every instance's internal elements, built at load, for the exporters (P6.D9). Proposal: keep the
elements but build them on first access instead (exporters, the sweep's reads, tests). The simulation reads only the
netlist, so load and simulation stop paying for them, and memory falls at plan 6, without moving the exporters.

- Keeps P6.D9's rule: the elements still exist for the exporters, and nothing is deleted early.
- Risk: an edit inside an instance (a label, a blob reload, a moved internal element) must build the elements first.
  Those are the paths tests cover (testLabelUpdateSkipsRedundantSubcircuitReload, and the tests plan 8 §2.11 rewrites).
- Gate: measure before deciding, with the probe's N = 1, 10, 100 rows once plan 6's netlist is in.

This may remove the need for the plan-8 split and for the user ruling it would need (P4).

### P3. Interim frames: drop them

The design doc §3.5 starts with "frames without sharing" on `05-semantics`. Plan 6's netlist already has per-slot flat
state, which is the frame. Frames built on the object engine would be thrown away when plan 6's switch deletes it.
Recommend dropping step 1 of §3.5 and starting the prototype from plan 6's netlist shape, unless P2 is rejected.

### P4. Split plan 8: an 8a that lands after plan 6

Proposed 8a: P8.1, P8.2, P8.3 (exporters on the builder's order and definitions, and the Tx map) and P8.15 (delete the
internal elements, fold the IC into one class, move definitions into the document registry).

- Why it is possible: P8.2's text does not mention plan 7. Plan 7 is needed only for the temporal SystemVerilog export
  (P8.12) and the delay parameter.
- Why it helps: P6.32 forbids a release between plan 6's switch and plan 8's landing, and the exporters disagree with
  the simulator in that window. 8a closes the window early. P8.2 and P8.3 are the fix for that disagreement.
- Cost and conflict: P8.D9 and the user's 2026-10-21 ruling say plan 8 starts after plan 7, in the plans' order, one at
  a time. 8a needs that ruling revised. Only you can change it.
- Dependency to check before 8a's registry move: plan 7 stores the delay parameter in the definition file (ANALYSIS
  line 1906, plan 7 §2.2). If 8a moves definitions into the document registry before plan 7's file change, the two
  collide. 8a's P8.15 must come after plan 7's file format, or the file change moves into 8a.

Recommendation: decide P2 first. If P2 measures well, 8a is not needed for memory and the ruling stays. If P2 is
rejected, take P4.

### P5. Tier 1 fixes go to `02-master-fixes` now

- `Port::m_connectionSet` removal (about 11 MB per copy, owner commit `52a5aaed6c`) and `QBrush`/`QPen` theme members
  (about 9 MB per copy). Neither depends on the engine.
- Stack cost: a change on `02` restacks every branch above it. That cost is the same now or later, and later is more
  branches. Recommend now. Fold into the introducing commit if it is still the owner (the "fix in the introducing
  commit" rule), not a new tail commit.
- Measure G1 with the probe after the change. The 20 MB is an estimate from attribution.

### P6. Undo snapshots store each definition once

Each undo step's snapshot holds every copy's definition bytes (`IC::save`, `IC.cpp:91-98`; `UpdateBlobCommand`,
`Commands.cpp:1804-1823`). Measured: 78 KB per copy for the 16-bit CPU. An undo step over 100 copies holds 7.8 MB, and a
history of 100 such steps holds about 780 MB. The cost is conditional on each command snapshotting all copies, which
needs checking.

- Fix: one entry per file per snapshot, keyed by name, the way `Workspace::fileCopiesOf` already dedupes document
  copies. The payload keeps its `files` key (plan 1's goldens pin it), so this is not a format change if the reader
  accepts one entry per file.
- Ownership: plan 4 has landed, and this does not wait on plan 6. Put it on a small branch after `04-ics-and-format`
  (`04b`), or on plan 8a if P4 is accepted. Decide with the user; it is not blocking G2.
- Measure first: undo-stack growth for 100 copies over 100 commands, before and after.

### P7. Plan 4 text fixes and one decision

No waiting on other plans; text on `00-plans`, and one design decision for plan 6's builder:

- §2.2 says "memory is what the open documents use, once". Reads as if sharing solves per-copy cost. It shares the
  parse only. Reword to say per-copy expansion is not shared in plan 4.
- Serialization owner conflict: plan 3 §3.15 says the IC's serialization goes with plans 4, 6 and 8. Plan 4 §2.7 says
  plan 4 leaves it as it is. Plan 8's P8.15 is the owner (it deletes `save()`/`loadState()`). Fix plan 3's wording.
- Undecided form (plan 4 §2.2, "saves only if it holds them decoded"). Plan 6's builder needs kinds, levels, parameters
  and delays from the definition. Decide now: a decoded form for those fields, raw records kept for everything else.
  Plan 4 §2.2 measures decoding the records into elements at about 350 M instructions more per load, and says it pays
  only if the definition holds them decoded. Measure before committing.

### P8. Plan 9a: mark the superseded items

Items at `9a` lines 79-81 (`000d183aa` instance nodes in one allocation, `ee3f7a33e` IC file resolved once per load,
`b50563b89` ports at the definition's counts) are per-copy costs that a shared template removes. Mark them
"superseded if G2 is met" and keep them as interim wins only if plan 6 is far off. Decide after G2 is measured.

### P9. Keep the probe as a permanent perf check

The probe is temporary and was reverted. Replace it with a `TestPerfProbe` slot labelled `perf`, behind
`WIREDPANDA_PERF_PROBE`, that prints the N = 1, 10, 100 rows. Assert ratios and per-copy marginals, not absolute bytes,
as CLAUDE.md asks for timing. Add N = 50, which was not measured.

### P10. Base branch for the prototype

`proto/shared-structure` exists already. The base decision is still open: `03-element-types` (first branch with the
typed state) or `05-semantics` (where every measurement was taken). Recommend `05-semantics`, for the measurements, and
only if P3 is accepted (no object-engine frames).

## 2. Decisions taken (2026-12-21)

- **P2 (lazy instance internals):** evaluate. Yes.
- **P4 (plan 8 split, 8a after plan 6):** yes.
- **P5 (Tier 1 on `02` now):** yes, with one change. Plain removal of `Port::m_connectionSet` (measured 11.2 MB with a
  linear search) would bring back the quadratic wire-list search that `52a5aaed6c` fixed, and
  `testFanOutGrowsLinearly` guards that. The port keeps the index only past 16 wires. The theme brushes and pens
  (`59e005ad80`, on master) become a new commit on `02`, not a fold.
- **P6 (undo dedupe):** check first. Findings below.
- **P7 (definition form):** decided, see P7 below.

### P6 finding (read, not measured yet)

`UpdateBlobCommand` (`Commands.cpp:1806`) serializes every copy of a blob into `m_newData`, and each copy's snapshot
carries its own `files` map (`IC.cpp:91-98`). So a blob edit over N copies stores N copies of the definition's files,
conditionally on the blob having N instances. A deleted top-level IC stores one copy, not N. Undo of ordinary moves
and wires stores no IC bytes. The "780 MB" in P6 is the worst case for a history made of blob edits only.

### P7 decision: the definition holds the decoded form

Decided: the shared definition (plan 4 §2.2) holds, decoded once at parse, the fields the builder reads: kind,
ports (name, level, required flag), parameters, delays and levels. Raw records stay for the bytes and serialization.

Why: plan 4 §2.2 measures decoding into elements at about 350 M instructions. Done per instance, that is the cost
the design removes. Done once per definition, through the shared parse, it is paid once per file, not per copy. The
builder (plan 6 §2.3) compiles from that decoded form and never walks instances. Still to measure: the decode's added
cost on the IC-heavy fixture's load, once per definition, before the change lands.

## 3. Decisions needed

1. **P2:** evaluate lazy instance internals before anything else. Yes or no?
2. **P4:** if P2 fails, revise the 2026-10-21 ruling (plan 8 after plan 7) to allow 8a. Yes or no?
3. **P5:** Tier 1 fixes on `02` now? Yes or no?
4. **P6:** undo dedupe on `04b` now, or with 8a?
5. **P1:** accept the gates G0 to G3, with G3 at 100 MB for N = 100 instead of 90 MB?
6. **P7:** the definition-form decision (decoded fields plus raw records)?

## 3. Not checked in this proposal

- Whether a lazy build (P2) breaks the sweep or a test that reads internals directly. Needs a grep of the sweep and
  `Tests/` before deciding.
- Whether every undo command snapshots all copies (P6). Needs a read of the command constructors.
- The Tier 1 savings (P5) are estimates from attribution, not measured.
- The template's size (P1, G3) is not measured.
