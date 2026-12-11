# Review of `05-semantics`

A workflow review (run `wf_c947840b-0ee`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 153; confirmed 109, partly 38, needs a run 0, refuted 6, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: live 147.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| REF-TIME | 3 | 3 | 0 | 0 | 0 | 0 |
| READERS | 7 | 6 | 1 | 0 | 0 | 0 |
| REF-ROUNDS | 6 | 3 | 3 | 0 | 0 | 0 |
| ENGINE | 8 | 7 | 1 | 0 | 0 | 0 |
| TESTS | 13 | 11 | 0 | 0 | 2 | 0 |
| KERNELS | 11 | 8 | 3 | 0 | 0 | 0 |
| TODO-A | 18 | 8 | 8 | 0 | 2 | 0 |
| TODO-B | 15 | 11 | 3 | 0 | 1 | 0 |
| OPEN | 18 | 13 | 5 | 0 | 0 | 0 |
| SPEC | 13 | 9 | 3 | 0 | 1 | 0 |
| LEDGER | 21 | 13 | 8 | 0 | 0 | 0 |
| HIST-BUILD | 20 | 17 | 3 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### ENGINE-1 (confirmed; high; engine; both work; at the tip: live)

- **Where:** `App/Simulation/KernelLogic.cpp:203`
- **Quote:** // A clock that rises in this round samples the data it last saw. Data that changed in the same round reads Unknown ... if ((sampling == Sampling::Rise) && (history.size() > 0) && (inputs.at(1) == Status::Active) && (kept[0] == Status::Inactive)) {
- **Problem:** The edge-round rule (f2cee1f5b) compares the data at a rise with the data at the flip-flop's last evaluation. In the engine, that evaluation runs before the commit of the memory that drives the data. The post-edge settle skips Memory (Simulation.cpp:211), and the idle-tick skip (Simulation.cpp:144) evaluates nothing again until the next source change. So a rising-edge flip-flop fed by a flip-flop clocked on the other edge (clock through a NOT) stores Unknown at every rise after the source changed. With a toggling source it never leaves Unknown. §2.5/§2.6 store the transferred level: the source published at the fall instant, so the data did not change in the rise's round. Before f2cee1f5b the same stale history gave a lagging level. Now it gives a permanent Unknown in a common textbook two-phase circuit. The ledger has the mechanism but misroutes this case. P5.30b5 names only the latch and the ripple counter and defers them to P5.30b6, which is blocked. P5.30c, the data-history refresh that fixes the flip-flop case on its own, describes only the async-clear stale sample (plan §3.3), and its Y2 run shows that no golden or test holds this circuit.
- **Evidence:** Python model of Simulation::update at 05-semantics (scratch /tmp/claude-1000/s/255042384893/scratchpad/p5-review/ENGINE/negedge.py). Circuit: CLK→NOT→FF_A.clock, FF_A.D=~Q_A, CLK→FF_B.clock, FF_B.D=Q_A. Output (tick, clk, Q_A, Q_B): (3,'0','1','0','sweep') (6,'1','1','U','sweep') (9,'0','0','U','sweep'), and Q_B stays U from then on. Code read: KernelLogic.cpp:231-234 writes kept at each evaluation; Element::outputValue (Element.h:497) reads m_outputs, not staged values, so FF_B sees the old Q_A during the fall sweep; Simulation.cpp:190 commits after the sweep; :211 skips Memory in the post-edge settle; :144/:229 skip idle ticks. Plan §3.3 Y2: the refresh changed only 16 rows in six goldens.
- **Fix:** Land P5.30c's refresh now, independent of P5.30b6: after the commit and the post-edge settle, each edge-triggered node takes its settled data (not its clock) as its data history. Add a test of the NOT-clocked transfer with idle ticks, asserting Q_B equals the pre-rise Q_A. Show it failing at HEAD (run `./build/test_wiredpanda TestSimulationUnit`). Amend P5.30b5 to send the flip-flop case to P5.30c, and P5.30c's notes to name it.
- **Verifier:** I re-read the code at 05-semantics. KernelLogic.cpp:231-234 rewrites `kept` from the inputs at every evaluation. ElementSimState.h:87-104: outputValue() reads m_outputs, while a deferred element writes only m_staged, so peers see the pre-tick Q during the sweep. Simulation.cpp:186-193 commits after the sweep. Simulation.cpp:211 skips ElementGroup::Memory in the post-edge settle. Simulation.cpp:144-150 skips ticks with no source change once m_atFixedPoint is set. Power-on Q=0 (DFlipFlop.cpp outputAttributes), so FF_A really toggles. My own model (/tmp/claude-1000/s/255042384893/scratchpad/p5-review/ENGINEV/m.py) reproduces the claim. Without a refresh: (3,'0',Q_A '1',Q_B '0'), (6,'1','1','U'), (9,'0','0','U'), and Q_B stays U at every later rise. With the data history refreshed after the commit, Q_B follows the pre-rise Q_A: 1, 0, 1, ... The ledger records the mechanism only generically. P5.30b5 is "memory fed by memory" with the latch and ripple examples, and it routes everything to the blocked P5.30b6. P5.30c is generic but is evidenced only by the async-clear case (plan §3.3). Neither names a flip-flop fed by a flip-flop on the other edge, or a permanent Unknown. Plan line 954 is a different case: a gate-built register on one clock. One nuance: master and pre-f2cee1f5b code gave a lagging, wrong level here (master DFlipFlop.cpp:96-98 latches m_simLastValue), so f2cee1f5b turned a silent wrong level into a permanent Unknown. It did not break a correct result.
- **Corrected fix:** As proposed, with these specifics. P5.30c is already todo and not blocked, so what needs amending is P5.30b5's note "lands with P5.30b6": send the flip-flop-fed-by-flip-flop case to P5.30c. Refresh only the data entries of the history (Y6: the clock entry must not be refreshed). Add the NOT-clocked transfer test with idle ticks between the edges. Show it failing at HEAD and again with the refresh removed, then record that in the ledger.

### HIST-BUILD-01 (confirmed; high; build-ci; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:1228`
- **Quote:** const std::optional<qint64> next = (m_mode == Mode::Temporal) ? nextDue(false) : std::nullopt;
- **Problem:** GCC at -O3 -Werror rejects ReferenceSimulator::settle(): -Wmaybe-uninitialized on the optional's payload, read at line 1239 (`runInstantAt(*next, ...)`). The Build workflow fails in every GCC job at the tip. Introduced by ebb2393f5. The ledger records nothing about it (P5.43a's log line says the -O3 compile is 'left to CI').
- **Evidence:** gh run view 48681155332, job logs for ubuntu-24.04 Qt6.12.0, Qt6.8.3, mega unity and no unity/PCH: "Tests/Common/ReferenceSimulator.cpp:1239:25: error: '*(const long long int*)((char*)&next + offsetof(const std::optional<long long int>, ...))' may be used uninitialized [-Werror=maybe-uninitialized]" with "note: ... was declared here" at 1228:37; "FAILED: CMakeFiles/test_utils.dir/Unity/unity_0_cxx.cxx.o". `git log -S 'const std::optional<qint64> next = (m_mode == Mode::Temporal) ? nextDue(false) : std::nullopt'` gives ebb2393f5. `git diff --stat 42dae3660 05-semantics -- . ':!.claude'` is empty, so the tip has the same code.
- **Fix:** Restructure so GCC can see initialisation. For example, compute `const bool temporal = m_mode == Mode::Temporal;` and call nextDue(false) only inside the branch that runs it, or use a qint64 with an explicit has-value flag. Fold the change into ebb2393f5, push, and record the CI result in the ledger.
- **Verifier:** The quote is exact at 05-semantics:Tests/Common/ReferenceSimulator.cpp:1228, and the dereference is at 1239. I downloaded the logs of run 48681155332 myself. They show `ReferenceSimulator.cpp:1239:25: error: ... may be used uninitialized` with a note at 1228:37 in ubuntu-24.04 Qt6.12.0, Qt6.8.3, mega unity and no unity/PCH. The no-unity job's line is `FAILED: CMakeFiles/test_utils.dir/Tests/Common/ReferenceSimulator.cpp.o`. The arm and i386 jobs stop on other errors first. `git log -S` gives ebb2393f5. The ledger has no row for it. However, tip commit 585e57705 (.claude/CI_FAILURES_restack_20261210.md, failure 4) already traces this error to ebb2393f5, so it is recorded in prose, though not in a ledger row.
- **Corrected fix:** Read seedsDue() once per pass and branch three ways (seeds; else `if (next)` run the instant at *next; else stop), with the budget check only when something is due. This is the form 585e57705 proposes. Fold it into ebb2393f5 and give the failure a ledger row (see HIST-BUILD-09).

### HIST-BUILD-02 (confirmed; high; build-ci; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:284`
- **Quote:** QVector<bool> visited(count, false);  ...  QVector<int> component(count, -1);
- **Problem:** This is CLAUDE.md's documented pitfall: a sized QVector built from an int that GCC thinks may be negative raises -Werror=stringop-overflow inside qarraydataops.h, and no pragma can target it. In zeroDelayLoops, `count` is `static_cast<int>(nodes.size())`. Every GCC job fails on line 284, and Qt 6.8.3 also on line 308. Introduced by b6ccdde61.
- **Evidence:** CI job logs: "inlined from 'QVector<QList<int> > ReferenceSimulatorDetail::zeroDelayLoops(...)' at Tests/Common/ReferenceSimulator.cpp:284:39: ... qarraydataops.h:73:22: error: 'void* __builtin_memset(...)' specified bound between 18446744071562067968 and 18446744073709551615 exceeds maximum object size [-Werror=stringop-overflow=]". On ubuntu Qt6.8.3 there is a second one "at ...:308:37". The same error appears on ubuntu-24.04-arm and debian-i386. CLAUDE.md, Building and testing: "-Werror=stringop-overflow on QVector<int>(count, -1) when count may be negative: use std::max(0, count)". `git log -S 'QVector<int> component(count, -1)'` gives b6ccdde61.
- **Fix:** Use `std::max(0, count)` at lines 284 and 308, folded into b6ccdde61. Check the other int-sized constructions in the file the same way (lines 340, 383, 391, 523, 1719, 1772, 2134): GCC reports only what it can prove, and more may appear once these two are fixed.
- **Verifier:** Lines 284 and 308 are exact, and `count = static_cast<int>(nodes.size())` is at 275. In my log downloads, stringop-overflow inlined from 284:39 appears in all six Linux jobs (6.12, 6.8.3, arm, mega unity, no unity/PCH, i386), and 308:37 only in ubuntu Qt6.8.3. `git log -S` gives b6ccdde61. It is already traced at the tip in 585e57705's CI_FAILURES file, but has no ledger row.
- **Corrected fix:** CLAUDE.md's std::max(0, count) is the documented remedy. 585e57705 prefers keeping sizes and indices as qsizetype in zeroDelayLoops so the narrowing cast goes, but whether that alone clears GCC 13's warning is unproven: qsizetype is signed too, and only CI's GCC 13 -O3 jobs can settle it. Either way, fold into b6ccdde61 and re-check the other int-sized constructions once these two clear.

### HIST-BUILD-03 (confirmed; high; build-ci; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:716`
- **Quote:** Status agreed(const QVector<Status> &values)
  {
      for (const Status value : values) {
          if (value != values.first()) {
              return Status::Unknown;
          }
      }
      return values.first();
  }
- **Problem:** CI's Debian i386 job (32-bit, -O3) rejects agreed() with -Werror=null-dereference: `values.first()` on a vector that may be empty. It is inlined into settleLoop (line 2192). It is also undefined behaviour if a caller ever passes an empty vector. Introduced by b6ccdde61.
- **Evidence:** Job 149632043831 (debian-i386): "/src/Tests/Common/ReferenceSimulator.cpp:716:25: error: potential null pointer dereference [-Werror=null-dereference]  716 |     return values.first();  In function 'Status ReferenceSimulatorDetail::agreed(QVector<Enums::Status>&)', inlined from 'void ReferenceSimulator::settleLoop(...)' at ...:2192:36". `git log -S 'Status agreed(const QVector<Status> &values)'` gives b6ccdde61.
- **Fix:** Handle the empty case explicitly, for example `if (values.isEmpty()) { return Status::Unknown; }`, or take the first value once through `constFirst()` behind an emptiness check. Fold into b6ccdde61.
- **Verifier:** agreed() is at 709-717 at the tip, and its `return values.first();` is line 716. The i386 job log has `ReferenceSimulator.cpp:716:25: error: potential null pointer dereference [-Werror=null-dereference]` twice, inlined through 1984:27 (sampleMemory) and 2192:36 (settleLoop). `git log -S` gives b6ccdde61. Both callers fill the vector from the ends or finals of every order, so it cannot be empty in practice: the 'undefined behaviour' is reachable only if that invariant breaks. It is recorded at the tip in 585e57705's file, failure 4.
- **Corrected fix:** Returning Unknown on an empty vector would silently choose a value for a broken invariant. The proper fix states the invariant: on an empty input, call qFatal (noreturn, so no path reaches first()), as 585e57705 proposes. Fold into b6ccdde61.

### HIST-BUILD-04 (confirmed; high; build-ci; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:973`
- **Quote:** QVector<QVector<LoopPoint>> reached(1 << count);
- **Problem:** All three MSVC jobs fail with warning C4334, treated as an error: a 32-bit shift whose result is widened to qsizetype. The loop bound `mask < (1 << count)` on the next lines uses the same shift. Introduced by b88ac7259.
- **Evidence:** Jobs windows-2025-vs2026 Qt6.8.3 and Qt6.12.0, and windows-11-arm: "Tests/Common/ReferenceSimulator.cpp(973): error C2220: the following warning is treated as an error" and "(973): warning C4334: '<<': result of 32-bit shift implicitly converted to 64 bits (was 64-bit shift intended?)"; "FAILED: CMakeFiles/test_utils.dir/Unity/unity_0_cxx.cxx.obj". `git log -S 'reached(1 << count)'` gives b88ac7259.
- **Fix:** Write the size as `qsizetype{1} << count`, or keep an `int size = 1 << count` and pass that. Fold into b88ac7259.
- **Verifier:** The line is exact at 973, and the loop at 975 uses the same `1 << count`. All three MSVC job logs (149632044380, 149632044423, 149632044577) show C4334 at (973) with C2220, then `FAILED: ... test_utils.dir/Unity/unity_0_cxx.cxx.obj`. `git log -S` gives b88ac7259. It is recorded at the tip in 585e57705's file, failure 4.
- **Corrected fix:** `const qsizetype subsets = qsizetype{1} << count;`, with `reached` sized by it and the mask loop indexed in the same type. Fold into b88ac7259.

### KERNELS-1 (confirmed; high; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:130`
- **Quote:** Proposed: the rule's data test becomes "changed in some completion" (all but the same level both times), in the same change as P5.30e
- **Problem:** P5.30f's proposed fix (also plan §3.5 lines 764-767: "its data test becomes 'changed in some completion' (every case but the same level both times)") would class Error held steady (E to E) and a tag-only change (U to E) as changed data at an edge, mark them plain Unknown, and so drop the tag. That contradicts the spec's own example (DEVELOPER_GUIDE.md:935 "An SR flip-flop with S Error and R Active at a rising edge stores Error"), P5.D33 (a tag change is no race), and the reference, which gives Error in both cases. The fix as written would also regress what the engine does correctly today.
- **Evidence:** model.py with the proposed test (a history entry marked Unknown unless it is the same level both times) against referenceMemoryStep and today's runMemory. D flip-flop with a definite rise, state 01: data E->E gives ref EE, app now EE, P5.30f fix UU; U->E gives ref EE, app now UU, fix UU. SR flip-flop with S E->E, R 1, a definite rise: ref ('E','E'), app now ('E','E'), P5.30f fix ('U','U'), from both states 01 and 10.
- **Fix:** Restate the data test as "the old and new values differ in some completion, the tag aside": a level against a different level, or a level against Unknown or Error. Leave E->E, U->U, U->E and E->U unmarked and sample the current value with its current tag (see KERNELS-2). Add the SR S=E example as P5.30f's negative control, broken once.
- **Verifier:** Ledger :130 and plan §3.5 :764-767 quoted exactly. The proposal's parenthetical ('every case but the same level both times') marks steady Error (E->E) and tag-only changes as changed data. runMemory's marking writes a plain Status::Unknown, so the tag is dropped. My model (scratch model/m.py, k1.py) is a port of runMemory and readBothWays plus the reference simulator's retag-then-orders sample. It gives D E->E at a definite rise from 01: ref EE, HEAD EE, proposal UU. SR with S E->E, R 1, from 01 and from 10: ref EE, HEAD EE, proposal UU. That contradicts DG:935 ('An SR flip-flop with S Error and R Active at a rising edge stores Error') and P5.D33, and it regresses HEAD. The ledger, plan §7, ANALYSIS_05 and REVIEW_05 do not record it (grep for 'P5.30f', 'some completion' and 'tag aside' finds only the proposal). The fix is right: test !sameValue(old,new), so level against a different level, or level against non-level. In the model that matches ref on 1->U, 1->E, 1->0, E->E and U->U; U->E still needs KERNELS-2.

### OPEN-1 (confirmed; high; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:14`
- **Quote:** **Open decisions (for the user):**

  1. P5.6b: a zero-delay loop's event (plan §3.8, K25). ... Recommended: the second.
- **Problem:** The ledger lists one open decision, but at least ten rows wait on a user ruling and none of them is in the list: P5.6e (the log calls it "an open decision", line 436); P5.4f ("Open decision for the user"); P5.42d ("The user's decision"); P5.13a ("The choice is the user's"); P5.35 (the setup window); P5.6c/T8, P5.6d (M1 or M2), P5.6f, P5.4h, P5.4i and P5.8c (each says "a ruling, package A/B/D"); P5.7d (a) to (j) ("Each needs a ruling"); P5.43 (the red port's removal "needs the user's word"). REVIEW's "The rulings proposed" table has about 30 items and packages A to D. None reaches the list, and P5.6d has no recommended option anywhere in the ledger or the REVIEW table ("M2 ... or M1"), though ANALYSIS line 1160 names M2 as most proper. The 2026-11-11 log entry says "No open decisions remain", and the 2026-12-10 entries added decisions without updating the list.
- **Evidence:** grep of LEDGER_05_semantics.md: line 14 holds one item; lines 64, 97, 143 and 157 and the log at 436 name decisions for the user; REVIEW_05_reference_rounds.md:535-566 (packages) and :590-627 (rulings table); REVIEW:611 "A model ruling, M2 (member delays decide outcomes only) or M1".
- **Fix:** Rewrite the open-decisions list so it has one entry per ruling asked: packages A to D, broken down to their rows, plus P5.6e, P5.4f, P5.42d, P5.13a and P5.35. Give each entry its row and its recommended (most proper) option with that option's evidence. For P5.6d, state M2 as the recommendation, with ANALYSIS's argument.
- **Verifier:** At 05-semantics the ledger's open-decisions list (line 14) has one entry, P5.6b. Grep shows other rows that wait on the user. P5.4f (line 64) says "Open decision for the user". P5.42d (line 157) says "The user's decision". P5.13a (line 97) says "The choice is the user's". P5.35 (line 143) is "the user's", and the validation table at line 219 says "stays with the user (open decisions)". P5.7d (line 84) says "Each needs a ruling". Rows that name packages: P5.4d (B and C), P5.4h (B), P5.4i (D), P5.6c (A), P5.6d (A), P5.6f (A), P5.8c (B) and P5.42d (C). The log at 436 says "New row P5.6e, an open decision". The log at 401 still says "No open decisions remain". P5.6d's row (line 76) gives only "M2 ... or M1". ANALYSIS:1155-1160 names M2 as most proper. One detail is wrong: the quote that P5.43's red port "needs the user's word" is not in the ledger, though REVIEW's rulings table does propose a P5.43 ruling. This does not change the finding.

### REF-TIME-3 (confirmed; high; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:1310`
- **Quote:** m_clocks[index] = oldClocks.at(was);
- **Problem:** A clock that survives a rebuild keeps its old reference, but its half period comes from the new node: nextDue at RS.cpp:1142 reads reference + node.half. When an edit raises the clock's frequency, old reference + new half can lie far before the current time. The next tick's loop at 1215-1217 then runs every new-grid edge between the old reference and the tick, each as an instant. runInstantAt (RS.cpp:1124, m_time = time) moves m_time backwards to each of those past times.

  The result breaks three things:
  - P5.D15 ('Replaying them was rejected'), since it replays a burst of edges the clock never had.
  - Monotone time: delayed publications scheduled in those instants land at m_time + d in the past, in temporal mode.
  - Every flip-flop the clock drives, which counts phantom rises.

  P5.7d and REVIEW (h) record only that the clock is 'off its new grid'. They miss that the as-built option rewinds time and replays edges, which makes it a correctness defect rather than a phase choice. P5.3e's walks 'change ... a clock' and rebuild, so they will hit it.
- **Evidence:** freq_edit.py replays RS.cpp:1190-1219, 1128-1152 and 1154-1188 for a 1 Hz clock ticked to 400 ms, then rebuilt at 10 Hz (the reference kept at 0, as at 1310). Output of tickTo(401 ms): "seeds instant at 400 ms", then "edge instant at 50 ms -> L", "edge instant at 100 ms -> H" and so on through "edge instant at 400 ms -> H". That is eight replayed edges, with time going from 400 ms back to 50 ms. RS.cpp:1305-1319 adjusts the reference only when the clock is unlocked by the rebuild (old locked && !node.locked).
- **At the tip:** P5.7d (h) names the cause ('keeps its old reference, off its new grid') but not this consequence. Its proposed fix, re-gridding, would remove it, subject to REF-TIME-2's hold offset.
- **Fix:** When a surviving clock's half period or phase changes, place it on its new grid at the current time (with the hold offset of REF-TIME-2). Make any level change a change in the rebuild's instant, as (h) and P5.8b propose. Assert in runInstantAt that time never decreases (Q_ASSERT(time >= m_time)), so that any other path that rewinds time fails loudly. Add a test that fails today: raise a clock's frequency 1 Hz to 10 Hz at 400 ms, with a toggle flip-flop on it. Expect the toggle unchanged and instants +2 at the next tick, not +9 with toggles.
- **Verifier:** The rebuild code is quoted exactly: a surviving clock takes `m_clocks[index] = oldClocks.at(was)`, and its reference is changed only on an unlock (`old->nodes.at(was).locked && !node.locked`). The half period, though, comes from the new node:
  - nextDue considers `m_clocks.at(index).reference + node.half`.
  - dueAt fires when `reference + node.half == time` and sets `reference = time`.
  - runInstantAt sets `m_time = time` with no check.
  - tickTo's loop runs `runInstantAt(*next, ...)` while `*next < time`.

  Take a 1 Hz clock at 400 ms, reference 0, rebuilt at 10 Hz. tickTo(401 ms) runs the rebuild's seeds at 400 ms, then edges at 50, 100, ..., 400 ms: eight instants, each moving m_time back into the past, and eight toggles. In temporal mode, anything scheduled at m_time + d inside those instants also lands in the past.

  This contradicts P5.D15 ("Replaying them was rejected", plan.md:1430). The ledger's P5.7d and REVIEW (h) say only that the clock is "off its new grid". Neither mentions time running backwards or the replayed edges. Grepping ledger, review, analysis and plan for backward, rewind, phantom and burst finds nothing about clocks.

  The fix's direction (re-grid, a level change counted in the rebuild's instant, a monotone-time assert) is right. One detail is off: its test's expected count. After a re-grid, the 10 Hz grid's latest time at or before 400 ms is 400 ms itself, so the next edge is at 450 ms. tickTo(401 ms) then adds one instant (the rebuild's), not +2. The level at 400 ms is HIGH both before and after the edit, so the toggle flip-flop does not change.
- **Corrected fix:** When a surviving clock's half period or phase changes, re-grid it at the rebuild, including the run-wide hold offset from REF-TIME-2. Its reference becomes the latest time of its new grid at or before m_time. If the new level differs, that change runs in the rebuild's instant. Add `Q_ASSERT(time >= m_time)` in runInstantAt. Add a test: a 1 Hz clock rebuilt at 10 Hz at 400 ms, driving a T flip-flop. At tickTo(401 ms), expect instants to rise by 1 (only the rebuild's instant; the next edge is at 450 ms), the clock HIGH, and the flip-flop unchanged. Today the count rises by 9, with four phantom rises.

### ENGINE-2 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:147`
- **Quote:** `elements.txt` (the AND with an open input now dominated by 0); the circuit traces and the clocked pixel fixtures
- **Problem:** 506c9cda7's message ("Goldens: the AND with an open input in elements.txt now dominates ... the regenerated goldens are these only") and the done row P5.38 name AND domination as elements.txt's only cause. The diff also changes the last-open variants of DLatch, Mux, Demux, SRLatch and TruthTable, where an open Unknown input is now read both ways instead of failing the node; DLatch last-open goes from 01 to UU from step 2 on. It also changes the SRFlipFlop connected variant, where S=R=1 at an edge went from 11 to UU (out of domain). These golden changes are not named by their cause. P5.32a's later notes (F3a/F3b/F9 fail only elements.txt) confirm the golden carries other causes.
- **Evidence:** `git show 506c9cda7 -- Tests/Integration/SimulationTraceSnapshot/elements.txt`, rows changed per variant (awk on the diff): And/Nand/Nor/Or in=2,8 last-open; Demux in=2,4 last-open; DLatch in=2 last-open (`-  0: 01 01 01 ...` / `+  0: 01 01 UU UU ...`); Mux in=3,11 last-open; SRFlipFlop in=5 connected (`... 10 11` → `... 10 UU`, `32: 11 11 11` → `32: UU UU 11`) and last-open; SRLatch last-open; TruthTable in=2, in=8 last-open.
- **Fix:** Amend P5.38's notes, or add a P5.38b row: elements.txt's movement by variant and cause (dominating level for the gates; both-ways reading of an open input for DLatch, Mux, Demux, SRLatch and TruthTable; out-of-domain S=R=1 for SRFlipFlop connected). Check each against its rule or the reference's kernels.
- **Verifier:** `git show 506c9cda7 -- .../elements.txt`, tallied per variant. Rows change in And/Nand/Nor/Or in=2,8 last-open, Demux in=2,4 last-open, DLatch in=2 last-open, Mux in=3,11 last-open, SRFlipFlop connected (6 rows) and last-open (4), SRLatch last-open, and TruthTable in=2,8 last-open. DLatch last-open: `-  0: 01 01 01 ...` becomes `+  0: 01 01 UU UU ...`. SRFlipFlop connected: `... 10 11` becomes `... 10 UU`, and `32: 11 11 11` becomes `32: UU UU 11`. The commit message's golden paragraph and ledger line 147 name only AND domination for elements.txt. Nand/Nor/Or share that cause, but the commit message names only "the AND". P5.38a covers only the circuit traces, not elements.txt, so this gap is not recorded anywhere.

### HIST-BUILD-05 (confirmed; medium; build-ci; done work; at the tip: live)

- **Where:** `App/Simulation/KernelLogic.cpp:166`
- **Quote:** * \brief Runs a memory kernel: \a step gives its two outputs for one reading of its statuses.
   * \param inputCount The number of inputs, which the readings list first.
   * \param history    The input each history entry samples: the last clock first (input 1 for a flip-flop).
   * \param sampling   The edge the data is sampled on (§2.6): the clock's rise, or a latch's closing.
- **Problem:** The API docs workflow fails on the tip. runMemory documents some of its parameters with \param but not `element` or `step`, and the docs check treats that as an error. The partial \param block came in with 506c9cda7 (inputCount and history only); 9f168bd01 added `sampling` and kept the gap. The 2026-11-03 API docs run, before 506c9cda7, passed.
- **Evidence:** gh run view 48681155306 --log-failed: "App/Simulation/KernelLogic.cpp:166: error: The following parameters of KernelLogicDetail::runMemory(Element &element, const int inputCount, const std::initializer_list< int > history, const Step &step, const Sampling sampling=Sampling::Rise) are not documented: parameter 'element' parameter 'step'", then "##[error]Process completed with exit code 1." `git show 506c9cda7:App/Simulation/KernelLogic.cpp` has only the two \param lines; 04-ics-and-format has no runMemory.
- **Fix:** Add `\param element` and `\param step` to the comment, folded into 506c9cda7. The `\param sampling` line stays in 9f168bd01.
- **Verifier:** `gh run view 48681155306 --log-failed` shows `KernelLogic.cpp:166: error: The following parameters of KernelLogicDetail::runMemory(...) are not documented` and exit code 1. At the tip, the comment has \param only for inputCount, history and sampling. 506c9cda7's version has only inputCount and history, and 04-ics-and-format has no runMemory. The API docs run of 2026-11-03 (41676800118) passed. It is recorded at the tip in 585e57705's file, failure 8.
- **Corrected fix:** Add `\param element` and `\param step`, folded into 506c9cda7. `\param sampling` stays in 9f168bd01.

### HIST-BUILD-06 (confirmed; medium; build-ci; done work; at the tip: live)

- **Where:** `Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235`
- **Quote:** and_id = await self.create_element("And", reset_and_x, 100.0 + (i * VERTICAL_STAGE_SPACING), f"reset_and{i}")
- **Problem:** The Lint workflow (Python lint, Scripts/Fixtures/Generators) fails on the tip: ruff E501, a line of 121 characters. It was added by 779db7659, the counters' reset input.
- **Evidence:** Job 149632043290 log (gh api .../actions/jobs/149632043290/logs): "E501 Line too long (121 > 120) --> Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235:121 ... Found 1 error. ##[error]Process completed with exit code 1." `git show 05-semantics:<file> | sed -n 235p | awk '{print length}'` gives 121. `git log -S 'reset_and{i}'` gives 779db7659.
- **Fix:** Wrap the call. Fold into 779db7659; the generated .panda does not change.
- **Verifier:** The Lint job 149632043290 log reads `E501 Line too long (121 > 120)` and `Found 1 error.` Line 235 of the generator at the tip is 121 characters long. `git log -S 'reset_and{i}'` gives 779db7659. It is recorded at the tip in 585e57705's file, failure 7.
- **Corrected fix:** Wrap the call, folded into 779db7659. The generated .panda does not change.

### HIST-BUILD-08 (confirmed; medium; build-ci; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceSimulator.cpp:342`
- **Quote:** } // namespace TestReferenceSimulatorDetail

  using namespace TestReferenceSimulatorDetail;

  void TestReferenceSimulator::testPowerOnFabricatesNoEdge()
  {
      ...
      Circuit circuit;
- **Problem:** CI's mega-unity job (-DUNITY_BUILD_BATCH_SIZE=1000) compiles all 243 test sources as one translation unit. There, TestPointerSnapshot.cpp's anonymous-namespace `struct Circuit` (line 265, source 100 of 243) and TestReferenceSimulatorDetail::Circuit, made visible by this file-scope using-directive (source 218), make every unqualified `Circuit` after line 342 ambiguous, so the build fails. Today the job fails earlier in test_utils (HIST-BUILD-01/02), which hides this; it will fail as soon as those are fixed. Introduced by b6ccdde61. Batch-8 builds put the two files in different batches, so local builds and the other jobs pass.
- **Evidence:** build.yml:63 `{ os: ubuntu-24.04, qt: '6.12.0', cmake_args: '-DUNITY_BUILD_BATCH_SIZE=1000' }`. Release presets keep unity on, and there is no SKIP_UNITY_BUILD_INCLUSION. TestPointerSnapshot.cpp has `namespace {` at line 37, `struct Circuit {` at 265 and `} // namespace` at 297. Uses after line 342 of TestReferenceSimulator.cpp include `Circuit circuit;` and `Circuit::open(...)`. Model at /tmp/claude-1000/s/255042384893/scratchpad/p5-review/HIST-BUILD/amb.cpp (anonymous struct Circuit, namespace D { class Circuit }, using namespace D, `Circuit circuit;` in a member function): `g++ -std=c++20 -fsyntax-only` gives "error: reference to 'Circuit' is ambiguous ... candidates are: 'class TestReferenceSimulatorDetail::Circuit' ... 'struct {anonymous}::Circuit'". b6ccdde61's version already has the using-directive (line 105) and class Circuit (line 25).
- **Fix:** Rename the helper class (for example ReferenceCircuit), or drop the file-scope using-directive and qualify the names. Fold into b6ccdde61.
- **Verifier:** TestPointerSnapshot.cpp has `namespace {` at 37, `struct Circuit {` at 265 and the namespace's close at 297. TestReferenceSimulator.cpp has `namespace TestReferenceSimulatorDetail` at 29, `class Circuit` at 32 and `using namespace TestReferenceSimulatorDetail;` at 342, then unqualified `Circuit circuit;` (348) and `Circuit::open` (404). Both files are in TEST_WIREDPANDA_SOURCES (CMakeSources.cmake 467 and 585; 243 .cpp in all). build.yml:63 builds them with `-DUNITY_BUILD_BATCH_SIZE=1000`, so they share one TU. My own g++ -std=c++20 model gives `error: reference to 'Circuit' is ambiguous`, naming both candidates. In run 48681155332 the mega-unity job failed in test_utils first and never compiled test_wiredpanda. 585e57705 does not name this error. Only CI's mega-unity job can show it outright.
- **Corrected fix:** Drop the file-scope using-directive and qualify the names, or rename the helper class (for example ReferenceCircuit). Fold into b6ccdde61.

### HIST-BUILD-10 (confirmed; medium; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:316`
- **Quote:** - 2026-11-03: F5 full ctest: four classes fail that the scoped runs did not cover (TestLevel1JKFlipFlop,
    TestLevel5UpDownCounter4Bit, TestLevel5ModuloCounter4Bit, TestFeedback); the GUI tests show Not Run behind them.
    `cf0938d5a` is not a green checkpoint.
- **Problem:** Several code commits leave the suite failing and are fixed by later commits that were never folded in, against PLAN_rules ('each of its commits leaving the application working'; 'a fix to a commit of the plan in progress is folded into that commit'). (1) cf0938d5a (F5) fails four classes. 45bbe1b2a and 8329317e6 fix the tests; 779db7659, 71b44c626 and 917cdde1e add the counter reset; bab15ac4c regenerates the goldens; e21fed04f fixes generate mode. The suite is red from cf0938d5a until bab15ac4c. (2) 779db7659 changes the counters' .panda files, but their SystemVerilog goldens follow only in 917cdde1e and their scene, IC preview, saved-payload and trace goldens in bab15ac4c. The ledger says 'The first full run after the counter commits failed the scene, IC preview, saved payload and trace goldens'. (3) f2cee1f5b changes the flip-flop rule, but the 16 trace goldens it moves come in 819c68eb1, so TestSimulationTraceSnapshot fails at f2cee1f5b. (4) d5a3721ba ('comments:') corrects comments in SystemVerilogCodeGen.cpp and ElementSimState.h that cf0938d5a made false ('reset() coerces an Unknown power-on default to Inactive').
- **Evidence:** Ledger log lines 316-318 and 324-326 ('Full ctest at bab15ac4c ... The first full run after the counter commits failed the scene, IC preview, saved payload and trace goldens of the two counters; they were regenerated in bab15ac4c'). 819c68eb1's body: 'Memory elements read Unknown at the edges where their data changed in the same round'. `git show d5a3721ba` removes "This mirrors ElementSimState::reset(), which coerces an Unknown power-on default to Inactive", which has been false since cf0938d5a (Element.cpp/ElementSimState.cpp power-on).
- **Fix:** Use an autosquash rebase of 05-semantics: fold 819c68eb1 into f2cee1f5b; fold 917cdde1e and bab15ac4c into 779db7659 (with 71b44c626 before it or inside it); fold 45bbe1b2a, 8329317e6, e21fed04f, d5a3721ba and the counter series into cf0938d5a, or reorder them ahead of it so it lands green. Compare the tip tree with a backup branch, then re-map the ledger hashes.
- **Verifier:** Ledger log lines 314-326 at the tip say: 'cf0938d5a is not a green checkpoint' (four classes fail), JK and feedback fixed in 45bbe1b2a and 8329317e6, and 'The first full run after the counter commits failed the scene, IC preview, saved payload and trace goldens ... regenerated in bab15ac4c'. f2cee1f5b changes only KernelLogic.cpp and unit tests, while 819c68eb1 is golden-only (16 trace files) and follows it, so the old goldens cannot match at f2cee1f5b. d5a3721ba fixes comments that cf0938d5a falsified ('reset(), which coerces an Unknown power-on default to Inactive'). PLAN_rules §2 says 'each of its commits leaving the application working' and §3 says 'A fix to a commit of the plan in progress is folded into that commit'.
- **Corrected fix:** As proposed: an autosquash rebase, with the counter reset (779db7659, 71b44c626, 917cdde1e, bab15ac4c) reordered ahead of cf0938d5a or folded into it, the test fixes and e21fed04f folded into it, 819c68eb1 into f2cee1f5b, and d5a3721ba into cf0938d5a. Then compare the tree against a backup and re-map the ledger hashes.

### KERNELS-2 (confirmed; medium; engine; done work; at the tip: live)

- **Where:** `App/Simulation/KernelLogic.cpp:244`
- **Quote:** const bool rise = !r[4] && r[1];
          Pair q{levelStatus(r[6]), levelStatus(r[7])};
          if (rise) {
              q = {levelStatus(r[5]), levelStatus(!r[5])};
- **Problem:** At a rise, the flip-flops sample the data history kept from the last evaluation (r[5]; JK/SR r[6], r[7]; T r[5]), and that history carries the old tag. The marking at lines 203-213 skips Unknown-like values. So data that changes only its tag in the edge's round is sampled with its stale tag: Error->Unknown stores Error, Unknown->Error stores Unknown. The spec says a tag change is no race and "its readers recompute their tags" (§2.0, P5.D33, DG:925-926). The reference applies the tag at once and stores the new tag. §3.6 R6 says "Holds", but its probe H4 changed only the clock's tag, and TestReferenceSimulator::testTagChangeIsNoEvent covers a clock and a transparent latch, not data at an edge. No row records this: P5.28a is about the clock event, and P5.30f is about level<->Unknown.
- **Evidence:** mem2_D.txt, class ('TAG','TAG-ONLY data change at an edge'): 344 D vectors (267 T), e.g. prev ('E','0','1','1') cur ('U','1','1','1') st ('0','1'): ref ('U','U'), app ('E','E'). The reverse case U->E gives ref ('E','E'), app ('U','U'). Read: KernelLogic.cpp:207-208 '!isUnknownLike(inputs.at(source)) && !isUnknownLike(kept[k])'.
- **Fix:** Sample the current data's tag, not the kept one. Where the kept and current data are both non-levels, read the current value at the rise. The data-change test then covers value changes only (KERNELS-1). Add a unit test, broken once: a D flip-flop whose data goes Error->Unknown and Unknown->Error at a definite rise stores Unknown and Error respectively. Give it a ledger row.
- **Verifier:** KernelLogic.cpp:244-247 quoted exactly. dFlipFlop samples r[5], the kept history, at a rise. The marking at :207-208 skips non-levels, so a tag-only change keeps the stale tag. Model: D data E->U at a definite rise from 01 gives ref UU and HEAD EE; U->E gives ref EE and HEAD UU. SR S U->E, R 1 gives ref EE and HEAD UU. The reference simulator applies the tag at once: start[input]=now for sameValue inputs, then retags the state (RefSim:1919-1947). This matches DG:925-926 ('its readers recompute their tags ... no sample, no race'). R6's probe H4 changes only the clock's tag. testTagChangeIsNoEvent (TestReferenceSimulator.cpp:488-517) drives the clock of a D flip-flop with constant data, plus a transparent latch, and never data at an edge. P5.28a covers the clock event only, and no row records this. The latch's close has the same defect: HEAD reads the stored outputs computed with the old tag, while the reference retags first.

### KERNELS-4 (confirmed; medium; spec; done work; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:930`
- **Quote:** A deciding input is an Unknown whose reading as Active or as Inactive changes the result.
- **Problem:** The spec's definition of a deciding input is ambiguous, and its literal reading gives wrong tags. Read literally (fix the input at each level, read the other Unknowns both ways, compare the results), no input of XOR(U,U) decides, so "every deciding input carries the tag" holds vacuously and the result would be Error from two plain Unknowns. XOR(U,E) would be Error too, since U does not change the merged result. Both implementations use a different definition: pointwise sensitivity, "some reading of the others gives two results for its two levels". That definition is stated only in code comments (ReferenceKernels.h:28-30, KernelLogic.cpp:43-44, StatusOps.h:69 "since flipping any one changes it"), against the rule that each rule lives in one place, the spec. Plan §7 line 1567 has the same wording.
- **Evidence:** model.py both_ways(deciding='merged') against 'pointwise' over every gate vector up to 4 inputs: 171 XOR and 171 XNOR vectors differ, e.g. Xor('U','U'): pointwise U, literal E; Xor('U','E'): pointwise U, literal E. AND/OR/NOT and their negations agree under both readings.
- **Fix:** State the definition in the spec (DG:930 and plan §7): an Unknown input decides where, for some reading of the other Unknown inputs, its two levels give different results. Cite the XOR(U,E) = Unknown case.
- **Verifier:** DG:930 and plan :1567 both say exactly 'A deciding input is an Unknown whose reading as Active or as Inactive changes the result.' The sentence does not say whether 'the result' is the result per reading of the others (pointwise) or the merged result. Under the merged reading, XOR(U,U) and XOR(U,E) have no deciding input. With merged-in-the-others: XOR(0,U)=XOR(1,U)=U. The rule 'only if every deciding input carries it' then holds vacuously and gives Error. Both implementations use the pointwise definition (KernelLogic.cpp:43-44 'An input decides when some reading of the others gives two different outputs for its two levels'; ReferenceKernels.h:28-29; StatusOps.h:69). That definition exists only in code comments, while the plan's rule is that each rule lives in one place, the spec. The fix is right.

### KERNELS-6 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.cpp:316`
- **Quote:** Status referenceDLatch(const QVector<Status> &inputs)
  {
      // Order: enable, data, stored output. Level-sensitive: transparent while enabled, holding otherwise
      return readBothWays(inputs, [](const QVector<bool> &bits) {
          return ReferenceKernelsDetail::levelStatus(bits[0] ? bits[1] : bits[2]);
- **Problem:** TestReferenceKernels' D latch checks (testMemoryIsMonotoneOffTheKeptClock's latch half, testMemoryHoldsLoadsAndKeepsItsClock lines 194-195) test referenceDLatch. That is a separate level function with its own port order (enable, data) that nothing else calls; the reference simulator's D latch is memoryLevels' DLatch case (port order D, enable) through referenceMemoryStep. testChangingDataIsUnknownWhereItDiffers tests referenceDFlipFlopChangingData, which merges two single-change steps (lines 308-314), not the path the simulator takes for a data change in the edge's round (its order loop, RefSim:1949-1957). So a mutant in memoryLevels' DLatch case, or in the simulator's order handling, passes every one of these checks. The ledger's P5.5 'Done: ... the D flip-flop ... and D latch are read by the rule and are monotone' rests on the unused helper for the latch.
- **Evidence:** git grep -n 'referenceDFlipFlopChangingData\|referenceDFlipFlop\b\|referenceDLatch\|referenceMemoryStep' 05-semantics -- Tests: outside ReferenceKernels.{h,cpp}, only ReferenceSimulator.cpp:664, 1942, 2221 call referenceMemoryStep; referenceDLatch and referenceDFlipFlopChangingData are called from TestReferenceKernels only. ReferenceKernels.cpp:130-132 is the latch the simulator uses: 'return r.at(1) ? Outputs{...r.at(0)...} : held;'.
- **Fix:** Point the latch checks at referenceMemoryStep(ElementType::DLatch, ...), and test the edge-round case through the code the simulator runs: a ReferenceSimulator case, or referenceMemoryStep in one-change-at-a-time orders. Remove referenceDLatch and referenceDFlipFlopChangingData, or keep them only as independent oracles compared against referenceMemoryStep. Break memoryLevels' DLatch once and show the test fails.
- **Verifier:** git grep: referenceDLatch and referenceDFlipFlopChangingData are called only from TestReferenceKernels.cpp (:176, :194-195, :274-288). The simulator calls only referenceMemoryStep (RefSim:664, 1942, 2221). referenceDLatch (ReferenceKernels.cpp:316-322) is a separate level function in its own port order (enable, data, stored). The simulator's latch is memoryLevels' DLatch case (:130-132), order D, enable. So a mutant there passes testMemoryIsMonotoneOffTheKeptClock's latch half and testMemoryHoldsLoadsAndKeepsItsClock:194-195. referenceDFlipFlopChangingData (:308-314) merges two clock-only steps rather than the simulator's order loop (RefSim:1949-1957). P5.5's 'D latch ... read by the rule and monotone' rests on the unused helper. P5.5b says the D latch's check is not mutated but does not say that it tests code the simulator never runs.

### LEDGER-2 (confirmed; medium; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:58`
- **Quote:** | P5.4 | The reference: reading the circuit, flattening, aliases, wireless, two drivers, IC boundaries (§4.4) | done | `ce943a36b`, `40823c8ed`, `c8aafbd96` |
- **Problem:** Eleven commits outside .claude/ appear in no row's Commits column, against the rule 'every code commit is listed in its row'. They are: e92bdf420 (reader bounded inflate), 30dec0101 (self-containing IC, appears only in the log), def287113 (huge length), all P5.4; 5209d3b26 (stable-data master check) and ac0550c26 (the reference D flip-flop's §2.6 Unknown), P5.5 and P5.30; bab15ac4c (the counters' snapshot goldens), P5.42; 9c335aa42 (CLAUDE.md, cited only in notes); and the four style commits 5980e47b4, 932c820e2, 25ffe5d09, 4f30c9d5b.
- **Evidence:** Comparing the Commits column (field 4 of each '| P5' row) with `git show --name-only` of every commit in 04-ics-and-format..05-semantics that touches files outside .claude/ lists those 11 hashes as absent. Seven of them appear nowhere in the ledger: e92bdf420, 5980e47b4, 5209d3b26, 932c820e2, 25ffe5d09, def287113, 4f30c9d5b.
- **Fix:** Add e92bdf420, 30dec0101 and def287113 to P5.4; 5209d3b26 to P5.5; ac0550c26 to P5.30 (or P5.5); bab15ac4c to P5.42; 9c335aa42 to P5.30's Commits. Fold the style commits (LEDGER-13).
- **Verifier:** I compared each commit in 04-ics-and-format..05-semantics that touches files outside .claude/ (51 commits) with field 4 of the '| P5' rows. Exactly the 11 hashes named are absent: e92bdf420, 5980e47b4, 5209d3b26, 932c820e2, 25ffe5d09, 30dec0101, def287113, 4f30c9d5b, ac0550c26, 9c335aa42 and bab15ac4c. Seven appear nowhere in the ledger (grep count 0), as claimed. PLAN_rules.md:107 requires 'every code commit is listed in its row'.

### LEDGER-3 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1263`
- **Quote:** 2026-11-11: ... The plan's §5 tables list every ledger row (`9c5ab6857`).
- **Problem:** 23 ledger rows have no step in §5, so no slice is named for them. They are P5.2a, P5.3f, P5.3g, P5.4f, P5.4g, P5.4h, P5.4i, P5.4j, P5.5b, P5.6e, P5.6f, P5.6g, P5.7e, P5.7f, P5.8c, P5.13a, P5.19a, P5.30i, P5.38a, P5.42c, P5.42d, P5.43b and P5.43c. The rules require the ledger to name each step's slice, and the log claims §5 lists every row.
- **Evidence:** comm of the '| P5.x' IDs in ledger lines 45-161 against plan lines 1261-1365: 115 ledger rows, 92 §5 rows, ledger-only = the 23 above; plan-only = none.
- **Fix:** Add each row to §5 with its slice (the 2026-12-10 rows by the review's order of work), or reword the rule if sub-rows need no slice.
- **Verifier:** The ledger has 115 distinct P5 IDs and plan §5 (lines 1261-1365) has 92. The 23 ledger-only IDs are exactly those listed, and no ID is in the plan only. PLAN_rules.md:110 requires steps grouped in slices, 'its ledger naming each step's'. One correction: the quoted claim is at LEDGER_05_semantics.md:405, not PLAN_05:1263.

### LEDGER-5 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:160`
- **Quote:** | P5.43b | P5.43a's "Left" list predates P5.31a, which now states §2.16, so the spec part is done. Left: the LED's `shownSlot()`, the segment presenter and the sound outputs' pictures, each with a test at Unknown and Error, shown to fail with the Active-only reading put back | todo |
- **Problem:** P5.43b repeats work that b78c7ee63 (P5.43a, done) already did. The 'Left' list it copies from P5.43a's notes was written before that commit. The commit changes Led.cpp's shownSlot ('While an input is not a level, the LED shows no code: its unlit picture'), PicturePresenters.cpp (+170, a segment display marks each segment), Buzzer.cpp and AudioBox.cpp. It adds testUnknownAndErrorShowApartFromLevels and testAMultiInputLedShowsACodeOnlyOfLevels to TestLed, and tests to TestDisplays, TestBuzzer and TestAudioBox. P5.43a's row records the Active-only slot mutant failing 8 TestLed rows.
- **Evidence:** git show --stat b78c7ee63 (32 files); git show b78c7ee63 -- App/Element/GraphicElements/Led.cpp and Tests/Unit/Elements/TestLed.h; ledger line 159.
- **Fix:** Close P5.43b as done by b78c7ee63, keeping only the truncated sentence's check if it is still needed. Strike the stale 'Left:' clause from P5.43a's notes.
- **Verifier:** P5.43b was added on 2026-12-10 (7e195c2b7), after b78c7ee63 (2026-11-11). Its 'Left' list copies the stale 'Left:' clause still in P5.43a's notes (ledger:159). b78c7ee63 did that work. Its diff changes Led.cpp's shownSlot ('While an input is not a level, the LED shows no code: its unlit picture'), PicturePresenters.cpp (+170), Buzzer.cpp and AudioBox.cpp. It adds TestLed's testUnknownAndErrorShowApartFromLevels and testAMultiInputLedShowsACodeOnlyOfLevels, plus tests in TestDisplays, TestBuzzer and TestAudioBox. P5.43a's row records the Active-only-slot mutant failing 8 TestLED rows.

### LEDGER-6 (confirmed; medium; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:11`
- **Quote:** **Branch:** `05-semantics`, from `04-ics-and-format` at `36433e9da` (plan 4's final record), 74 commits above it.
- **Problem:** Both the base and the count are wrong. The branch sits on 04-ics-and-format's tip 0dc09d998 ('record the restack of 2026-12-10, and P4.15'), not on 36433e9da. It is 116 commits above that tip (117 above 36433e9da), not 74. The plan header (plan:22) repeats the wrong base. The log (line 233) says '`36433e9da`, now not an ancestor', which is false: 36433e9da is an ancestor. The restack's re-map overwrote 85c69ada8 there, the base that really is no longer an ancestor.
- **Evidence:** git merge-base 04-ics-and-format 05-semantics = 0dc09d998; git rev-list --count 04-ics-and-format..05-semantics = 116; git rev-list --count 36433e9da..05-semantics = 117; git merge-base --is-ancestor 36433e9da 05-semantics → true; 85c69ada8 → not an ancestor.
- **Fix:** Base 0dc09d998 (04-ics-and-format's tip), 116 commits above it, in the ledger's branch line and the plan header. In log line 233, name 85c69ada8 as the first base that is no longer an ancestor.
- **Verifier:** git merge-base 04-ics-and-format 05-semantics gives 0dc09d998, the 04 tip ('record the restack of 2026-12-10, and P4.15'). 36433e9da is an ancestor (merge-base --is-ancestor succeeds), and 85c69ada8 is not. So log line 233's '`36433e9da`, now not an ancestor' is false. Ledger:11 and plan:22 give the wrong base. The counts have moved by one since the review: at tip 4c225761b, 05-semantics is 117 commits above 0dc09d998 and 118 above 36433e9da. Either way they are not 74.
- **Corrected fix:** Base 0dc09d998 in ledger:11 and plan:22, with the count stated at the time of writing (117 at 4c225761b). Log line 233 names 85c69ada8 as the base that is no longer an ancestor.

### LEDGER-8 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:14`
- **Quote:** **Open decisions (for the user):**

  1. P5.6b: a zero-delay loop's event (plan §3.8, K25).
- **Problem:** The open-decisions list names only P5.6b, though several rows and the review are waiting on rulings: P5.6e ('an open decision', log 2026-12-10), P5.4f ('Open decision for the user'), P5.42d ('The user's decision'), P5.13a ('The choice is the user's'), and packages A to D (P5.4h, P5.6f, P5.8c, P5.4i). REVIEW_05's proposed rulings also include items with no ledger row anywhere: item 3 (per-branch pulse rule, §2.5 rewritten), item 6 (warned once per build, the budget's warning too), item 7 (a trip's Unknown plain, 'cycled' stated in §2.9), item 8 (orders merge to a plain Unknown, stated), item 10 (the reference should read an Rx-without-Tx's port default; it still hardcodes Unknown, ReferenceNetlist.cpp:343-344) and item 11 (two trips at power-on, a note in §2.9). That breaks 'nothing in prose only'.
- **Evidence:** REVIEW_05_reference_rounds.md:535-567 (packages) and :590-629 (rulings proposed); grep of the ledger for 'per-branch', 'once per build', "port's default", 'two trips' finds no row; ReferenceNetlist.cpp:343 `if (transmitters.isEmpty()) { return {NetKind::Unknown};`.
- **Fix:** List every pending ruling (P5.6e, P5.4f, P5.42d, P5.13a, packages A-D) under Open decisions. Add rows for review items 3, 6, 7, 8, 10 and 11.
- **Verifier:** 'Open decisions (for the user)' (ledger:14-20) lists only P5.6b. The following are all todo and wait on the user: P5.6e ('an open decision', log:436), P5.4f ('Open decision for the user'), P5.42d ('The user's decision'), P5.13a ('The choice is the user's'), and packages A-D (P5.4h, P5.6f, P5.8c, P5.4i notes). REVIEW_05:590-629 proposes rulings for items 3, 7, 8, 10 and 11, and none has a row (grep finds no per-branch, cycled, two-trips or Rx-default row). ReferenceNetlist.cpp:343-344 still has `if (transmitters.isEmpty()) { return {NetKind::Unknown};`. Item 6 is only partly covered: P5.37 has W1-W3 'once per build', and P5.4i has the warnings registry, but the budget's warning has no row.

### LEDGER-9 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1284`
- **Quote:** | P5.6c | The rules P5.6 left untested: pulses due at a trip, the state's pulses, a loop branching on a divergent input (§2.8, §2.9) | 2 |
  | P5.6d | How an Unknown on a way counts toward a pulse (§2.8) | 2 |
- **Problem:** Slice 2 cannot finish before slices 3 to 5. Its rows depend on oracles placed later. P5.6d is 'checked against the exact oracle on small loops (P5.18)', and P5.18 is slice 5. P5.6c's T8 waits for 'an extended §4.6 oracle', which is P5.9, slice 3. P5.6f's ground truth is '§4.10 per world', which is P5.13, slice 4. P5.7c is kept 'until divergent marks carry their orders' values'. REVIEW_05's order of work puts 'The oracles P5.9 and P5.13' (step 8) before 'P5.6d, P5.7c's value sets ... and T8' (step 9). The slice rule (each slice checked as one before the next starts) is broken.
- **Evidence:** ledger lines 75, 76, 78, 83; plan §5 lines 1284, 1285, 1289, 1294, 1299, 1304; REVIEW_05:568-588.
- **Fix:** Move P5.6c, P5.6d, P5.6f, P5.6g and P5.7c to the slice after the oracles they need (or split each into the slice-2 statement and a later check), so slice 2 can close.
- **Verifier:** Plan §5 puts P5.6c, P5.6d and P5.7c in slice 2 (plan:1284, 1285, 1289). P5.9 is slice 3 (1294), P5.13 slice 4 (1299) and P5.18 slice 5 (1304). P5.6d's notes say 'checked against the exact oracle on small loops (P5.18)'. P5.6c's T8 waits for 'an extended §4.6 oracle'. P5.7c is 'kept until divergent marks carry their orders' values'. REVIEW_05:568-588 and ANALYSIS_05's order of work (steps 7-8) put the oracles before P5.6d, P5.7c and T8. So slice 2 cannot close first, against PLAN_rules:110-111. One detail is wrong: P5.6f and P5.6g are in no slice at all (they are among LEDGER-3's 23), not in slice 2.
- **Corrected fix:** Move P5.6c, P5.6d and P5.7c (or their checks) to the slice after P5.9/P5.13. Give P5.6f and P5.6g a slice there too, following ANALYSIS_05's order of work.

### LEDGER-10 (confirmed; medium; doc; done work; at the tip: live)

- **Where:** `.claude/DEVELOPER_GUIDE.md:903`
- **Quote:** Its rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet, ... and its outputs show Unknown and Error as they show 0.
- **Problem:** The spec's intro in DEVELOPER_GUIDE.md, lines 903-914 at tip, describes the state at f753b0194 and is now false in three places. P5.6, P5.7 and P5.8 (b6ccdde61 to e0a4fd636) built the rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds. ReferenceKernels now has memory kernels for all six kinds, not just 'the D flip-flop and the D latch' (P5.6 row). b78c7ee63 makes outputs mark Unknown and Error. No row tracks the update. P5.31a's row says the intro 'says what the reference has built'.
- **Evidence:** git show 05-semantics:DEVELOPER_GUIDE.md lines 903-914; f753b0194 precedes b6ccdde61 in `git log --reverse`; ledger lines 72, 80, 87, 159.
- **Fix:** Rewrite the intro paragraph to what is built now, and add a row so every later reference or engine commit keeps it current.
- **Verifier:** DEVELOPER_GUIDE.md:903-914 at tip says ReferenceKernels has 'the gates, the D flip-flop and the D latch'. It says the reference's 'rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet', and that the engine's 'outputs show Unknown and Error as they show 0'. The guide was last changed in f753b0194. P5.6 (b6ccdde61..ec8d9dda6), P5.7 and P5.8 (ebb2393f5..e0a4fd636) built those parts, and the P5.6 row notes 'memory kernels for all six kinds'. b78c7ee63 (P5.43a) made the outputs mark Unknown and Error. No row tracks the update.

### OPEN-2 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/REVIEW_05_reference_rounds.md:103`
- **Quote:** ### 3. A gate's unchanged divergent inputs ... **Recommended:** the per-branch rule.
- **Problem:** Several open items that the review and the analysis raise have no ledger row, against the rule that an open item gets a row. From the review: items 3 (the per-branch gate rule, which rewrites §2.5), 4 (the A-alone tier's limit is unstated in §2.7), 6 ("warned once": the reference reads it as once per run, ReferenceSimulator.cpp:1638, while §2.9 is silent and the review proposes once per build), 7, 8, 10 and 11. From the analysis, rows it says must be created: the Rx-with-no-Tx default (ANALYSIS:180, 210 and the critic at 1931: "One row"); the §2.10 inertial-text discrepancy, the exact tie trigger and the §4.6 cycle extension (ANALYSIS:1114); item 5's six as-built reference defects, which are to be "recorded whatever the ruling" (ANALYSIS:435-441); the stale nested-instance ruling and the descriptor refactor (ANALYSIS:180); malformed counts in files the app opens (critic). The 2026-12-10 log added only P5.4h, P5.4i, P5.4j, P5.6f, P5.6g and P5.8c.
- **Evidence:** The ledger has no row for any of these terms: grep -c gives 0 for 'per-branch', 'unchanged divergent', 'Warned once', 'once per run', 'Rx with no Tx', 'H_eff' and 'inertial'. The as-built Rx default is confirmed in ReferenceNetlist.cpp:343-345 (`if (transmitters.isEmpty()) { return {NetKind::Unknown}; }`), against plan §2.2 line 148-149 ("an Rx with no Tx in its scope reads its input's default"). The inertial discrepancy is confirmed in ReferenceSimulator.cpp:1622-1631, where an equal pending result is kept, against §2.10's "superseding any publication it has pending".
- **Fix:** Add a row for each review item (3, 4, 6, 7, 8, 10, 11) and for each row the analysis asked for. Each row gets its ruling package and a 'shown to fail' check. The Rx default and the inertial text are spec-versus-reference discrepancies: they can be fixed without a ruling.
- **Verifier:** In the ledger, grep finds 0 hits each for 'per-branch', 'unchanged divergent', 'arned once', 'once per run', 'Rx with no Tx' and 'H_eff'. The review items are written up in plan §3.8 (lines 932-946) as reference "questions" and in REVIEW's rulings table (590-627). The only ledger pointer is P5.6's note "its questions for the plan are in plan §3.8". No row exists, which breaks the rule that an open item gets a row. The code checks match the reviewer. ReferenceNetlist.cpp:343-345 returns `{NetKind::Unknown}` for an Rx with no transmitter, while §2.2 at plan lines 148-149 says it reads its input's default. ReferenceSimulator.cpp:1622-1631 keeps an equal pending result at its original time, while §2.10 says "superseding any publication it has pending". The code's behaviour is VHDL's inertial rule, so §2.10's text is what should change. ReferenceSimulator.cpp:1638 reads "warned once" as once per run. ANALYSIS:210, :1114, :435-441 and the critic at :1931 each ask for rows that were never added. The 2026-12-10 log entry (line 442) added only P5.4h-j, P5.6f, P5.6g and P5.8c.

### OPEN-5 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:813`
- **Quote:** was run as a probe at `6e4e71c48` in the scratch worktree (debug build), saved as
  `/var/tmp/wiredpanda-scratch/rulings-validation-probes.patch` and reverted.
- **Problem:** Some rulings are recorded as validated, but their validation no longer exists, and two of them have no check in the application. The probes behind R1 to R7 (rulings-validation-probes.patch), K1 to K17 (corner-case-probes.patch), §3.3's prototypes and validations (p530-*.patch, validate-*.patch) and the P5.30b investigation backup are gone from /var/tmp. Only P5.13a records a loss. P5.D31 ("tested (§3.6, R4)") and P5.D33 ("tested (§3.6, R6)") are pinned only in the reference. The one app test near P5.D31, TestStatusOps::testDFlipFlopUnknownClockNoEdge, states the overturned rule: its comment says "Q stays Unknown since no real edge was observed". It also cannot fail for P5.D31: Q is already Unknown when the clock goes from Unknown to Active (the clock first went 0 to Unknown with D 1), so a "no edge" mutant passes it. No app test changes a clock between Unknown and Error. P5.28a's "Left" list and P5.32c do not plan one.
- **Evidence:** ls /var/tmp/wiredpanda-scratch shows MISSING for corner-case-probes.patch, rulings-validation-probes.patch, p530-sample-refresh-prototype.patch, INVESTIGATION_P5.30b.md.bak and logs/p530c-base-full.log; only rulings-2026-11-11-probes.patch survives. git show 05-semantics:Tests/Unit/Logic/TestStatusOps.cpp:711-761. `git grep -n -i -E 'tag change|Unknown to Error|clk.setOutputValue\(S::Error\)' 05-semantics -- Tests/Unit` finds only TestReferenceSimulator.cpp:488. The app reads Unknown-then-Active both ways (KernelLogic.cpp:196-198 sets the last clock to Active only when both are Unknown-like).
- **Fix:** Record in the ledger which probe evidence is lost, and mark which rulings now rest on prose alone. Add app tests: P5.D31 (Q 0, data 1, clock Unknown from power-on, then Active gives UU; shown to fail with a no-edge reading for Unknown-to-Active) and P5.D33 (a clock Unknown to Error and back holds). Rewrite the stale comment in testDFlipFlopUnknownClockNoEdge.
- **Verifier:** Checked in /var/tmp/wiredpanda-scratch. corner-case-probes.patch (plan:732, ledger:371), rulings-validation-probes.patch (plan:813, ledger:380), p530-sample-refresh-prototype.patch, INVESTIGATION_P5.30b.md.bak (ledger:352), logs/p530c-base-full.log (ledger:215) and exact_oracle_delays.patch are all missing. rulings-2026-11-11-probes.patch and the k25b logs remain. Apart from P5.13a and ANALYSIS:1522, nothing records the loss. TestStatusOps.cpp:711-761 (testDFlipFlopUnknownClockNoEdge) says "Q stays Unknown since no real edge was observed". That contradicts P5.D31. The test also cannot fail for P5.D31: going 0 to Unknown with D = 1 already makes Q Unknown (line 741-744), so a no-edge reading of Unknown to Active still gives UU. A grep of Tests/ finds no app test that drives a clock between Unknown and Error. The only one is TestReferenceSimulator.cpp:490. KernelLogic.cpp:196-198 confirms that the engine reads Unknown then Active both ways.

### OPEN-6 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/ANALYSIS_05_corrections.md:549`
- **Quote:** - §2.12 / P5.D12: the wall-time deadline is checked between rounds as well as between instants; ... USER RULING NEEDED as part of the P5.D9 ruling.
- **Problem:** Item 5's recommendation (package D) moves the deadline between rounds and makes the 1,000-round budget a test stand-in. That overturns plan 6's P6.D11, a user ruling of 2026-10-21: a deadline checked only after each completed instant, "so the round budget alone bounds one instant". Neither the rulingsTouched list nor package D names P6.D11 or plan 6 §2.5's text, so the user would rule package D without seeing that it reverses a plan 6 ruling. The same section also mislabels plan 5's row as plan 6's ("Plan 6 core (P5.30b6)", ANALYSIS:587, 1123).
- **Evidence:** PLAN_06_core.md:186 ("both check one wall-time deadline after each completed instant (P6.D11)"), :240-242 ("The deadline is checked only between instants (P6.D11), so the round budget alone bounds one instant"), :533-539 (P6.D11, "the user's ruling of 2026-10-21"). `grep -n 'P6.D11' ANALYSIS_05_corrections.md REVIEW_05_reference_rounds.md` returns nothing.
- **Fix:** Add P6.D11 and plan 6 §2.5/§2.6's deadline text to item 5's rulingsTouched and to package D. Name the reversal in the open-decisions entry. Fix the label to "plan 5's engine fix (P5.30b6) and plan 6's core".
- **Verifier:** PLAN_06_core.md at 05-semantics has the deadline 'after each completed instant (P6.D11)' at :186. At :240-242 it says "checked only between instants (P6.D11), so the round budget alone bounds one instant". At :533-539 P6.D11 is "the user's ruling of 2026-10-21". ANALYSIS item 5's rulingsTouched (545-552) names P5.D9 and "§2.12 / P5.D12". P5.D12 (plan:1420-1423) says nothing about the deadline, so plan 6's ruling is not named. Grep for P6.D11 in ANALYSIS and REVIEW returns nothing, and package D (REVIEW:556-559) does not name it either. ANALYSIS:587 ("Plan 6 core (P5.30b6)") and :1123 ("Plan 6 engine (P5.30b6)") label plan 5's row as plan 6's.

### OPEN-7 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1615`
- **Quote:** The round barrier and the ternary loop settle are plan 6's core work too, and the narrow fix
    (P5.D29) takes part of it onto this branch; plan 6's P6.5 and P6.14 overlap it.
- **Problem:** §9's hand-off to plan 6 still describes P5.D29, which P5.D30 superseded on 2026-11-09 (P5.30b1 dropped). §8's risk row still reads "the narrow fix (P5.D29) is chosen and gated by N7" (line 1598). ANALYSIS's evidence critique notes the §8 row ("§8's risk row is stale ... corrected too") but nothing notes §9, and neither was corrected. The hand-off that does hold is not stated anywhere plan 6 can read: P5.30b6, an engine fix on this branch that overlaps P6.5. Plan 6 mentions neither P5.D30 nor P5.30b6.
- **Evidence:** PLAN_05_semantics.md:1494-1498 (P5.D29 "Superseded on 2026-11-09 by P5.D30"), :1598, :1615-1616. `git show 05-semantics:.claude/PLAN_06_core.md | grep -n -E 'P5\.D29|P5\.D30|P5\.30b'` returns nothing. ANALYSIS:1803.
- **Fix:** Rewrite §8's row and §9's plan 6 bullet for P5.D30: the reference first, then P5.30b6 on this branch, which overlaps P6.5. Give plan 6 a matching note.
- **Verifier:** Plan §8 at :1598 still reads "the narrow fix (P5.D29) is chosen and gated by N7". §9 at :1615-1616 still says "the narrow fix (P5.D29) takes part of it onto this branch". P5.D29 (plan:1494-1498) is marked superseded by P5.D30. A grep of PLAN_06_core.md and LEDGER_06_core.md for P5.D29, P5.D30, P5.30b or 'narrow fix' returns nothing. No later branch carries a newer plan 6. ANALYSIS:1803 notes only the §8 row.

### OPEN-8 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/REVIEW_05_reference_rounds.md:570`
- **Quote:** 1. Rulings A to D.
  2. Cheap probes that inform them, all in the scratch tree:
- **Problem:** The order of work puts the rulings before the probes that are meant to inform them. Several syntheses make a probe a precondition of the ruling itself. P5.4d correction 5: the stale nested instance is "ruled after probe P2". Item 5: P11 "Any differing level: the fallback is unsound, fix it before ruling". The critic: the nested.panda and BackwardCompatibility decodes "must be re-run before the P5.4g scope ruling is asked for". T8: the user rules the §4.6 extension, then T1 to T3 decide. Done in the stated order, the user is asked to rule packages A to D before the probes the analysis says the rulings depend on.
- **Evidence:** REVIEW_05_reference_rounds.md:568-588. ANALYSIS_05_corrections.md:49-50 ("ruled after probe P2"), :562 (P11), and the critic's gap list ("must be re-run before the P5.4g scope ruling is asked for"). For the record, the nested.panda decode, run here, confirms both blobs carry (5,1) headers (chain_c nested inside chain_b).
- **Fix:** Put the cheap probes first, then the rulings. Mark which ruling each probe gates (P2 gates the stale-instance rule, P11/P14/P15 gate H_eff, the decodes gate the P5.4g scope, G1/P1/MT gate P5.7c) and which can be ruled without a probe (P5.6b, P5.6e).
- **Verifier:** REVIEW:570-571 orders the work as "1. Rulings A to D. 2. Cheap probes that inform them". The analysis makes some probes preconditions of rulings. ANALYSIS:50 says the stale nested instance is "ruled after probe P2". ANALYSIS:562 says of P11: "Any differing level: the fallback is unsound, fix it before ruling". ANALYSIS:564 says of P14: "derive the bound ... before ruling". The critic (ANALYSIS:1931 block) says the decodes "must be re-run before the P5.4g scope ruling is asked for". The package list partly acknowledges this ("the stale nested instance (after its probe)" under Separately), but the order of work puts packages A to D, which hold P5.4g's scope and item 5's H_eff, ahead of the probes that gate them.

### OPEN-9 (confirmed; medium; spec; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:916`
- **Quote:** | Case | §2.7 as written | Inputs together |
  |---|---|---|
  | The level-1 JK component, J = 1 and K = 0 at a clean pulse | Unknown | Q 1, ~Q 0 (the textbook) |
- **Problem:** The evidence for open decision 1 (K25) leaves out a consequence that also ties §2.7 to ruling 2 (P5.29). Under §2.7 as written, the classic six-Nand (7474) edge-triggered flip-flop reads Unknown at a clean falling clock, with one input changing and D different from the stored Q. Its input-stage member n3 goes from 1 through Unknown back to 1 in A, a possible pulse into the output latch. Under reading B it holds. Ruling 2 checks each primitive against a gate construction on every valid row, one input changing at a time. A falling clock is a valid row, so §2.7 as written fails that check for the classic construction, while the element holds. REVIEW item 2 says the six-Nand results are "identical under the literal reading and under B", but that holds only for the rising cases it ran. The ledger also cites only the 43-case probe for P5.6b, though the 2026-12-10 run of reading B on the full 74-check suite (71 pass, exactly the 3 named tests fail) is in the scratch logs.
- **Evidence:** Model /tmp/claude-1000/s/255042384893/scratchpad/p5-review/OPEN/model/sixnand.py, monolithic: `clk 1->0 D 0 Q before 1 literal: q=U`, `together: q=1`; `clk 1->0 D 1 Q before 0 literal: q=U`, `together: q=0`. The rising cases reproduce REVIEW's table (U under both readings). sixnand_split.py, the input loop alone: `literal A: {'n1': 'U', 'n2': 'U', 'n3': 'U', 'n4': 1} B: {... 'n3': 1 ...}` against `together A: {... 'n3': 1 ...}`. /var/tmp/wiredpanda-scratch/k25b-probe-B.log: `Totals: 71 passed, 3 failed` (testLevel1JkComponentResetsAndHoldsAndRacesToSet, testGateBuiltCounterRacesAtItsFirstEdge, testLoopTransientReachesAFlipFlop). Whether the reference publishes n3's path as a pulse depends on its Path reading (P5.6d). Run to settle it: a TestReferenceSimulator case of the six-Nand at a falling clock with D different from Q, under both readings, in the k25b probe tree.
- **Fix:** Add the falling-clock six-Nand case to §3.8's table and to open decision 1's evidence, run it as above, and record the full-suite B result. State in P5.29's row that its construction check holds for a 7474 build only under reading B.
- **Verifier:** I wrote my own model (/tmp/claude-1000/s/255042384893/scratchpad/p5-review/OPENV/model/sixnand2.py) of the 7474 input loop under literal A (clock read as U) and under reading B (s := s ⊔ f(x', s)), then B. The output latch takes each input's path, with an A-Unknown between equal levels counted as a possible pulse (the reference's Path reading, P5.6d). The output latch settles by asynchronous binary moves. Results: clk 1->0, d=0, Q 1: literal A={n1:U,n2:U,n3:U,n4:1}, n3 pulses, Q finals {0,1}; together A={n1:U,n2:U,n3:1,n4:1}, no pulse, Q {1}. clk 1->0, d=1, Q 0: literal, n2 pulses, Q {0,1}; together, Q {0}. So §2.7 as written makes the classic flip-flop read Unknown at a falling clock, where the element holds. A valid one-input-changing row would then fail ruling 2's construction check (§2.0), so REVIEW item 2's Pro ("P5.29 ... needs no exemption") holds only under B. REVIEW's "identical under both readings" is accurate for the rising cases in its table; the falling case is missing. /var/tmp/wiredpanda-scratch/k25b-probe-B.log shows "Totals: 71 passed, 3 failed" with exactly the three named tests, and k25b-probe-A.log shows 74 of 74. P5.6b's row cites only the 43-case probe at 4b884bf0e. What the reference itself publishes for n2 and n3 still needs the run the reviewer names: a TestReferenceSimulator case of the six-Nand at a falling clock with D ≠ Q, under both readings.

### READERS-1 (confirmed; medium; reference; done work; at the tip: live)

- **Where:** `Tests/Common/PandaFile.cpp:61`, commit `c8aafbd96`
- **Quote:** bool precedes(const Pin &a, const Pin &b)
  {
      if (a.pos == b.pos) {
          return false;
      }
      return (a.pos.y() < b.pos.y()) || (qFuzzyCompare(a.pos.y(), b.pos.y()) && (a.pos.x() < b.pos.x()));
  }
- **Problem:** The reader's pin order is not the app's when one element has several pins. The comment says "as the app orders pins", but it is not. The app's PinOrder::comparePorts (App/Element/PinOrder.cpp:139-163) compares the elements' positions first. On a tie (the same element) it then compares the ports' own positions, x then y. The reader returns false on a tie, so one element's pins stay in port-index order.

  The two disagree for a rotary with 3 or more outputs used as input pins, and for a Display14 or Display16 used as output pins. The reference then wires the outside driver of instance pin k to a different inner port than the app does. For example, in a 4-output rotary file with no saved order, instance input 0 is rotary output 3 in the app and rotary output 0 in the reference.

  This fallback is not a corner case. Every current-format .panda file in the tree lacks inputOrder/outputOrder, so every shipped IC takes this path. Files the app migrates (ICLoader::migrateFile, ICLoader.cpp:303-312) are also written with no order.

  The spec does not state the tie-break either. §2 line 787 only says "a pin the order does not name takes its place by position".

  TestReferenceNetlist::testReaderAgreesWithTheLoader (TestReferenceNetlist.cpp:426-445) cannot catch this: it compares only the pin counts (`QCOMPARE(read->pinOrder(true).size(), ...)`), not which port each pin is. P5.4a's "pins in the order PinOrder gives" is therefore unverified.

  A side effect: in testUnconnectedIcInputReadsItsInnerLevel, the comment "input pin k and output pin k are one row" is false for the rotary. Its saved order comes from WorkSpace::pinsInOrder → PinOrder::ordered, which gives [r2, r0, r1]. So for two of the three rotary pins, the "default made to differ" guard sets a default equal to the pin's real level.
- **Evidence:** The comparator model (pinorder.py) gives, for one element's ports, the app's order against the reader's:
  - rotary3: app [2, 0, 1], ref [0, 1, 2], DIFFER
  - rotary4: app [3, 0, 2, 1], ref [0, 1, 2, 3], DIFFER
  - display14: app [0,1,2,3,8,9,10,4,5,6,7,11,12,13,14], ref [0..14], DIFFER
  - display7: SAME

  Port positions come from InputRotary.cpp:57-65 (e.g. 3 outputs: (32,0),(64,48),(0,48)) and Display14.cpp:68-83. ElementOrientation.cpp:43-46 shows that "flip and rotation use the transform and never move pos", so the app's tie-break depends only on type and port count.

  scan.py over the 410 .panda files in the tree: 104 at revision (101,) and 21 at (100,), all NOORDER; 0 files hold an inputOrder.

  Census with scan2.py: no current-format file in the tree has a rotary with 3 or more outputs, a Display14/16, or a multi-input LED. So no shipped check hits this today; it is latent.

  Run to show it: in testPinOrderFallsBackToPositions, build a block with one 3-output rotary whose outputs drive three LEDs. Remove inputOrder from the bytes. Compare read->pinOrder(true) with the keys ICLoader gives (PinOrder::loadedOrder on the loaded IC). Expect [k0,k1,k2] against [k2,k0,k1].
- **Fix:** State the tie-break in §2.13: same element, then by the port's own position, x then y, as the app does, or whatever is ruled. Then implement it in the reader from the type's port positions, which need the descriptor's port attributes as pure functions of (type, counts), ANALYSIS_05's C'. Make testReaderAgreesWithTheLoader compare each pin's (element id, port index) against the loaded IC, on a block with a 3-output rotary and a Display14 and with the saved order removed. Show that it fails with today's precedes().
- **Verifier:** The quote at PandaFile.cpp:61-67 is exact. The reader's precedes() returns false when two pins share an element, so std::stable_sort (PandaFile.cpp:368) keeps one element's pins in port-index order. The app's PinOrder::comparePorts (App/Element/PinOrder.cpp:139-163) breaks that tie by the ports' own pos(), x then y. Element::layoutPorts (Element.cpp:566-603) sets that pos from the descriptor's attributes. orientPort changes only the transform, not pos (ElementOrientation.cpp:43-46). So the tie-break depends only on the type and the port count.

  From InputRotary.cpp:57-65, the 3-output rotary's ports are (32,0), (64,48) and (0,48). Sorting by x then y gives [2,0,1]. The 4-output rotary gives [3,0,2,1]. From Display14.cpp:68-82, the Display14 gives [0,1,2,3,8,9,10,4,5,6,7,11,12,13,14]. All three match the reviewer.

  The app's own comment at PinOrder.cpp:62 is also wrong: it says "a stable sort keeps the pins of one element in port order". The ledger's P5.4a row says "breaking ... the positional comparator each fails a test", but only the element-position part of the comparator is tested.

  I re-ran the census on 410 files exported from 05-semantics: 104 files at revision (101,) and 21 at (100,). All 125 hold "inputCount" in UTF-16BE and none hold "inputOrder". An element-record scan found no InputRotary (21), Display14 (27) or Display16 (33) in any of them, so the defect is latent.

  testReaderAgreesWithTheLoader (TestReferenceNetlist.cpp:426-445) compares only the sizes of pinOrder(). In testUnconnectedIcInputReadsItsInnerLevel, the workspace saves the app's order (Workspace.cpp:480-490, PinOrder::ordered). So rotary input pins 3, 4 and 5 are rotary ports 2, 0 and 1, while LED rows 3, 4 and 5 are ports 0, 1 and 2. Pin 3 (Active) gets default Active, and pin 5 (Inactive) gets default Inactive. Two of the three guards are therefore void, as claimed.

  None of the ledger, plan §7, ANALYSIS_05 or REVIEW_05 records this.

### READERS-3 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `Tests/Common/RandomCircuit.cpp:386`, commit `e1c8ff4d9`
- **Quote:** TestUtils::applyPortCounts(element, inMin + choices.below(inMax - inMin + 1),
                                         outMin + choices.below(outMax - outMin + 1));
- **Problem:** Two random draws are made in one function call's argument list. Their evaluation order is unspecified: GCC on x86-64 commonly evaluates right to left, clang left to right. So one seed builds a different circuit under Apple clang (CI's macOS jobs) than under GCC. The draw runs for every logic element whose input or output range is wider than one, since below(1) still consumes a draw. Every later draw then shifts.

  This breaks the rule in CLAUDE.md ("two random draws in one expression need an explicit order"). It also contradicts §4.3: "two draws in one expression are sequenced explicitly".

  TestRandomCircuit cannot see it. testSameSeedBuildsSameCircuit and testWalksRunOnMasterEngine compare two builds in the same process and binary. But a failing seed reported by a macOS run will not reproduce on Linux, and plan 6's fuzzer replay depends on that.

  The same paragraph of §4.3 says "Seeds are FNV-1a of a name". The tests seed with raw integers (`SeededChoices first(seed)` for 1..300, and `seed + 1000`), and no row covers that.
- **Evidence:** Model of SeededChoices (the LCG at RandomCircuit.cpp:322-331) for a Mux (below(9), then below(1)):
  - seed 1: inputs 8 (left to right) against 9 (right to left)
  - seed 2: 6 against 5
  - seed 3: 8 against 4
  - seed 4: 5 against 9
  - seed 5: 8 against 8

  git grep shows describeRandomCircuit and randomCircuitWalk are used only in TestRandomCircuit.cpp, and only for comparisons within one process.
- **Fix:** Sequence the draws: `const int inputs = inMin + choices.below(...); const int outputs = outMin + choices.below(...); applyPortCounts(element, inputs, outputs);`. Then either seed the tests from FNV-1a of a name, as §4.3 says, or amend §4.3. Pin one seed's describeRandomCircuit as a golden, so a draw-order change fails on whichever compiler differs.
- **Verifier:** RandomCircuit.cpp:386-387 (blame: e1c8ff4d9) makes two calls to `choices.below(...)` in one argument list of TestUtils::applyPortCounts. Their order is unspecified. This is the only multi-draw expression in the file.

  PLAN_05 lines 990-991 require "Seeds are FNV-1a of a name, and two draws in one expression are sequenced explicitly". CLAUDE.md states the same draw rule.

  TestRandomCircuit seeds with raw integers: SeededChoices first(seed), and walk(seed + 1000). Its comparisons all run within one process, so a draw order that differs between compilers cannot be seen.

  The fix is right: sequence the draws into locals, then either seed from FNV-1a of a name or amend §4.3, and pin one seed's describeRandomCircuit as a golden.

### READERS-4 (confirmed; medium; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:1411`, commit `b6ccdde61`
- **Quote:** for (const Input &input : m_topology->shown.value(element)) {
          values.append((input.slot >= 0) ? m_values.at(input.slot) : input.constant);
      }
- **Problem:** The reference's observed() does not read what master's TraceEngine reads for an IC instance or a wireless receiver.

  computesNothing() (line 92) puts Node and IC among the non-nodes. readCircuit (line 498) then records the *input* drivers of every top-level non-node element with inputs as its shown values. So:
  - observed(ic) returns the IC's inputs, as many values as it has inputs.
  - observed(rx) returns its own unwired input's default, not the channel it drives. A wired receiver returns its wire's driver, not Error.
  - output(element, port) returns input `port` for both.

  Master's engine (TraceEngine.cpp:36-47) and the header's own doc ("What element drives: the values of its outputs") return the outputs.

  The random circuits observe exactly these elements: `circuit.observed << node` (RandomCircuit.cpp:426) and `circuit.observed << ic` (line 436). When the reference becomes the second TraceEngine (§4.1, §4.11; P5.3e, P5.14), the walks would report false differences or miss real ones for every IC and receiver.
- **Evidence:** Read at 05-semantics:
  - ReferenceSimulator.cpp:92-107: computesNothing lists Node and IC.
  - ReferenceSimulator.cpp:495-499: `if (netlist.isTopLevel(element) && !topology->nodeOf.contains(element) && (element->inputSize() > 0)) topology->shown.insert(element, inputsOf(element));`
  - ReferenceSimulator.cpp:1411-1426: observed().
  - ReferenceNetlist.cpp:282-283: an unwired Rx input resolves to NetKind::Default.
  - TraceEngine.cpp:36-47: master reads outputs when outputSize() > 0.
  - ReferenceSimulator.h:154-156: the doc.

  git grep finds no test calling output() or observed() on an IC or a receiver, so nothing catches it today.
- **At the tip:** Latent until a reference TraceEngine is written (P5.3e/P5.14); the random circuits already list ICs and nodes as observed.
- **Fix:** For an element with outputs, have observed() resolve each output as the netlist does. For an IC, the driver of its output pin. For an Rx, follow(), giving its channel or Error. For a junction or Tx, its input's driver. Keep the inputs' reading only for elements with no outputs. Add a case that reads an IC instance, a paired Rx and a wired Rx through observed() and compares with master's TraceEngine.
- **Verifier:** computesNothing (ReferenceSimulator.cpp:92-107) lists Node and IC. readCircuit (lines 495-499) records the input drivers of every top-level element that is not a node and has inputs as `shown`. observed() (lines 1411-1426) returns those for such an element, and output() indexes them by port.

  Master's TraceEngine::observed (TraceEngine.cpp:34-47) returns the output ports whenever outputSize() > 0. So for an IC the reference returns its inputs (as many as it has inputs) where master returns its outputs. For an Rx node the reference returns its own input's driver: the unwired default (ReferenceNetlist.cpp:282-283) or its wire's driver.

  RandomCircuit.cpp:426 and :436 add nodes and ICs to `observed`.

  It is also not already recorded, and ANALYSIS_05 is affected. ANALYSIS_05 line 1492 plans a differential, "master TraceEngine observed() equals ReferenceSimulator::observed() for ... an IC with an open clock pin". That differential would fail because of this mismatch, not because of the defect it targets. No current test calls observed() or output() on an IC or Rx, so the defect is latent until the reference becomes a TraceEngine.

### REF-ROUNDS-3 (confirmed; medium; reference; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:921`, commit `b88ac7259`
- **Quote:** for (int index = 0; index < last.positions.size(); ++index) {
                  point.outside[last.positions.at(index)] = last.values.at(index);
              }
              if (!iteration.settle(point)) {
- **Problem:** followOrders' finish sets each moving (pulsing) input straight to its final value on every point of the closure and settles. It does not run A then B. The closure holds points where the moving input stands at the opposite level, and for those this is a binary level-to-level change under Gauss-Seidel evaluation, not Eichelberger's B from A's fixed point, which §2.7 names. Such a settle can oscillate. It then hits the pass cap, increments unconvergedPasses and returns a state that is not a fixed point. This contradicts the counter's own documentation ('never needed by a monotone settle', ReferenceSimulator.h:87) and the cap's argument at line 830 ('moves each slot at most twice, down in A and up in B'). It also breaks the premise of the planned P5.20 assertion (§7: 'B raises them to their new values from A's fixed point ... the reference asserts that no member moves twice within A or within B'). Review item 'P5.20's assertion' and ledger P5.6c want a hit cap to be a hard failure. Built as planned, that assertion would abort on a valid circuit.
- **Evidence:** Circuit: a ring Nand(en, x) -> Not -> Not -> x, where en is a Xor of three switches toggled together. Its masks give parities 0, 1, 0, 1, so en publishes with pulse = true, before 0 and now 1. Model finish_flip.py reproduces LoopIteration (cap 2n+2), closeOverMoving (A then B for each value) and finish (direct set, then settle). It prints:
  closed points: [('U', all U), (0, n=1 m=0 x=1), (1, all U)]
  unconverged after closure: 0
  finals: [{'n': 'U', ...}, {'n': 1, 'm': 0, 'x': 1}, {'n': 'U', ...}]
  unconverged after finish: 1
  The point with en = 0 flipped straight to 1 oscillates. It stops at the cap on a state that is no fixed point (n = 1 although Nand(1, 1) = 0). The merge is still Unknown, because the point with en = Unknown is in the closure, but the cap is hit on a monotone loop. Confirm with a TestReferenceSimulator case of this ring that asserts counters().unconvergedPasses == 0. It should fail today.
- **Fix:** In finish, take each moving input to its final value through LoopIteration::change (A then B), the way closeOverMoving does. P5.20's assertion then becomes valid. Add the ring case with unconvergedPasses == 0, and note in P5.20's row that it depends on this change.
- **Verifier:** finish (ReferenceSimulator.cpp:908-929) sets each moving input straight to movingNow on every closure point, then calls iteration.settle. It does not use change (A then B). closeOverMoving (798-821) leaves closure points with the moving input at each of 0, 1 and U. My model of the ring n = Nand(en, x), m = Not(n), x = Not(m), with en pulsing 0 -> 1:
  - Closure: (0: n 1, m 0, x 1), (1: all U), (U: all U).
  - Direct finish: the en = 0 point flips to en = 1 and oscillates. The binary ring has odd inversion and no binary fixed point, so this holds in any member order. It stops at cap 2*3+2 on n 1, m 0, x 1, which is not a fixed point. Result: 'unconverged 1'.
  - A-then-B finish: all U on every point, converged.
  This contradicts the counter's documentation ('never needed by a monotone settle', ReferenceSimulator.h:87) and the cap comment (830-831). It also contradicts the premise of review's 'P5.20's assertion: a hit cap is a broken invariant, since a monotone loop always converges'. Built as a hard failure, that assertion would abort on this valid circuit. The direct jump is also order-dependent (Gauss-Seidel on levels). Its only effect on the merge is extra Unknowns and path moves, since the A-then-B point with en at its final value is already in the closure. Not recorded in P5.6c, P5.20, §7 or the review.
- **Corrected fix:** In finish, take the moving inputs to movingNow through LoopIteration::change(..., true), or keep only the closure points whose moving inputs already read movingNow; the closure already contains them. Add the ring case asserting counters().unconvergedPasses == 0, shown to fail today. Note in P5.20's row (and review's P5.20 item) that the hard-failure assertion depends on this change.

### REF-TIME-1 (confirmed; medium; spec; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:436`
- **Quote:** node.half = std::max<qint64>(1, std::llround(5.0e8 / element->param<double>(ParamId::Frequency)));
- **Problem:** §2.11 and the guide define a clock by the real period P (HIGH when (t - d·P) mod P < P/2, edges at d·P + k·half period), and the spec says time is whole nanoseconds. Nothing says how a half period that is not a whole number of nanoseconds is quantized. The reference rounds P/2 to the nearest nanosecond, once, and lets its grid accumulate from there. The engine truncates P/2 to whole microseconds (ClockTiming.h:28, duration_cast<microseconds>). Plan 6's core will have to pick one, and §9 hands it the reference as its oracle.

  The effect on the spec's own semantics: harmonically related clocks whose edges coincide exactly, under the formula and in the engine, fall in different instants in the reference. Take a D flip-flop with D = a 3 Hz clock and its clock = a 6 Hz clock. At t = 1/6 s the 6 Hz clock rises as the 3 Hz clock falls. Under §2.6, data changing in the edge's round, the spec stores Unknown. The reference runs the rise at 166,666,666 ns and the fall at 166,666,667 ns, so the flip-flop loads a definite 1.

  The two quantizations also drift apart, by 1 ms (a functional tick) after 1,500 half periods for any frequency in the 3·10^k family: 0.25 s at 3 kHz, 2.5 s at 300 Hz. No test can see this. RandomCircuit's kClockFrequencies {1, 2, 5, 10, 50, 100, 500, 1000} all have whole-microsecond half periods, and the hand tests use 10 Hz and 1 kHz.
- **Evidence:** clock_grid.py replicates RS.cpp:436-437 and 140-150, the exact formula with Fractions, and ClockTiming.h:28. Output:
  - "3 Hz & 6 Hz within 1 s: exact coincident edges 6, reference 0, engine(us-trunc) 6". The same holds for 7/14, 30/60 and 3000/6000 Hz. For 1/2 and 10/20 Hz all three agree.
  - "ref 3 Hz edges: [166666667, 333333334]  ref 6 Hz edges: [83333333, 166666666, 249999999, ...]". Exact: 166666666.67 for both.
  - "3000 Hz: ref half 166667 ns, engine half 166000 ns; edge k=1500 differs by >= 1 ms, at t = 0.250 s".
  RandomCircuit.cpp:74: constexpr std::array<double, 8> kClockFrequencies{1, 2, 5, 10, 50, 100, 500, 1000}.
  Neither plan nor ledger mentions rounding or microseconds for clocks (grep -i 'microsec|nearest|truncat|llround').
- **Fix:** Rule the time base in §2.1/§2.11 and the guide. One option: a clock's edge k at round(d·P + k·P/2) computed from the exact rational period, which keeps harmonics coincident and has no drift. The other: an explicit quantized half period that both core and reference use. The reference's clockGridAtOrBefore, clockLevelAt, nextDue and dueAt should follow the ruling. Add a hand test of 3 Hz data into a flip-flop clocked at 6 Hz reading Unknown at 1/6 s, and add a frequency without a whole-microsecond half period (e.g. 3 or 30 Hz) to kClockFrequencies so plan 6's lockstep exercises it. Hand plan 6 the rule in §9.
- **Verifier:** I re-read the code at 05-semantics. RS.cpp:436 is quoted exactly, and the line above it says "Whole nanoseconds: the half period, P / 2, and the delay as a time, d · P, each to the nearest". The engine's ClockTiming.h:28 is `duration_cast<std::chrono::microseconds>(1s / (2 * frequency))`, which truncates. Plan §2.1 (line 134) says only "Time is simulated nanoseconds". §2.11 (lines 272-289) and DEVELOPER_GUIDE.md:1106-1110 give the exact formula `d · P + k · half period` and never say how a half period that is not a whole nanosecond is placed. Grepping plan, ledger, REVIEW_05 and ANALYSIS_05 for microsec, nearest, truncat, llround, quantiz and rounding finds nothing on clocks; the ledger's P5.7 row says only "Time in whole nanoseconds".

  My model (t1.py: C llround, exact Fractions, and microsecond truncation) gives:
  - Coincident edges within 1 s for 3/6 Hz: exact 6, reference 0, engine 6. The same pattern holds for 7/14 and 30/60 Hz. For 1/2 and 10/20 Hz all three agree.
  - Reference 3 Hz edges: [166666667, 333333334]. Reference 6 Hz edges: [83333333, 166666666, 249999999].
  - At 3000 Hz: reference half 166667 ns, engine half 166000 ns, 1,000,500 ns apart after 1,500 half periods.

  §2.6 stores Unknown when a flip-flop's data changes in its edge's round. In the reference the 6 Hz rise (166666666) comes one ns before the 3 Hz fall (166666667), so D is still HIGH and a definite 1 is stored. Under the formula both edges fall in one instant and Unknown is stored.

  RandomCircuit.cpp:74 is `kClockFrequencies{1, 2, 5, 10, 50, 100, 500, 1000}`: every one has a whole-microsecond half period. The reference tests use only 10 and 1000 Hz. Nothing exercises the case.

### REF-TIME-2 (confirmed; medium; spec; both work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:282`
- **Quote:** - Temporal mode: a clock's edges are events at `d · P + k · half period` of simulated time, for each integer k that puts
    one after time 0; ... - A settle holds the temporal clocks for the simulated time it took, a locked one like the others: a lock changes what
    a clock shows, not where its edges fall.
- **Problem:** Two rulings in §2.11 contradict each other: P5.D36's absolute grid (bullet 3, and the formula in bullet 1) and P5.D14's settle hold (bullet 5). The reference implements the hold as a per-clock shift of the reference (RS.cpp:1246-1251, m_clocks[index].reference += m_time - start). After the first temporal settle that takes simulated time, every existing clock's edges sit at d·P + Δ + k·half, off the grid that bullet 3 states.

  Everything that places a clock on the absolute grid then disagrees with the clocks already running. Today that is a clock a rebuild adds (RS.cpp:1323-1324, clockGridAtOrBefore(node, m_time), which ignores Δ). Two clocks with the same frequency and delay then run Δ apart for ever.

  The review's proposals rest on the false premise:
  - REVIEW_05 (c), proposed 'as built', argues 'the waveform is a function of absolute time (§2.11), so two clocks with the same parameters are in step whenever each was added'.
  - REVIEW_05 (h), proposed 'Re-gridded', re-grids an edited clock onto 'the latest new-grid time at or before now' and justifies it 'as it does for an unlock'. The unlock does not re-grid: it advances the held reference by whole half periods (RS.cpp:1311-1314). Re-gridding would silently drop D14's hold for the edited clock alone.
- **Evidence:** settle_hold.py replicates RS.cpp:140-150, 1246-1251 and 1323-1324 for testSettleRunsWhileAnInstantIsDueAndHoldsTheClocks's 30 ns settle, followed by a rebuild at 120 ms that adds a second 10 Hz clock of delay 0. Output: "t = 150000001 ns: existing clock H (next edge 150000030), added clock L (next edge 200000000)" and "t = 200000001 ns: existing clock L (next edge 200000030), added clock H". The two identical clocks stay 30 ns apart from then on.
  REVIEW_05_reference_rounds.md:294-295 ('so two clocks with the same parameters are in step whenever each was added') and :366-367 ('Re-grid it: the latest new-grid time at or before now ... §2.11 holds at every time, as it does for an unlock'). The proposed-rulings table, lines 614 and 619.
- **Fix:** State the grid with the accumulated hold: one run-wide hold offset H, added to by every temporal settle (the settle holds all clocks equally), with edges at d·P + H + k·half. Use that grid in §2.11 bullets 1 to 3, in the unlock, in (c) and in (h). Replace the per-clock reference shift with H in the reference. Correct REVIEW (c) and (h) before they are ruled. Add a test: a clock added after a temporal settle is in step with an existing twin.
- **Verifier:** I re-read the code at 05-semantics:
  - settle() at RS.cpp ~1244-1251 adds `m_time - start` to every temporal clock's reference.
  - The rebuild's new-clock branch (`m_clocks[index].reference = clockGridAtOrBefore(node, m_time)`) uses the absolute grid, `time - floorMod(time - clock.phase, clock.half)`, and ignores any hold.
  - The unlock branch adds `missed * node.half` to the held reference, so it keeps the hold offset and does not re-grid.

  The two sides of the contradiction are both in the plan. §2.11 bullet 3 (plan.md:282) puts edges at `d · P + k · half period`; bullet 5 (plan.md:288) and P5.D14 (plan.md:1427) say the settle holds the clocks.

  The existing test testSettleRunsWhileAnInstantIsDueAndHoldsTheClocks (TestReferenceSimulator.cpp:2093-2112) pins the hold: a 10 Hz clock falls at 50 ms + 30 ns, off the absolute grid.

  My model (t2.py) takes that 30 ns hold, ticks to 120 ms and adds a 10 Hz twin. The existing clock's next edge is at 150000030 and the twin's at 150000000. They stay 30 ns apart for ever.

  The review's quotes are exact:
  - REVIEW_05 (c) (lines 293-295): "the waveform is a function of absolute time (§2.11), so two clocks with the same parameters are in step whenever each was added". This is false after a temporal settle that took time; so is (c)'s "reloading reproduces the phases".
  - REVIEW_05 (h) (lines 364-366): "as it does for an unlock". This is inaccurate, since the unlock keeps the held offset.

  The proposed-rulings table (lines 613 and 618) recommends both. Neither the ledger nor the plan's §7 records this conflict.

### SPEC-01 (confirmed; medium; spec; both work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:272`
- **Quote:** the clock is HIGH at time t when `(t - d · P) mod P < P / 2` ... Temporal mode: a clock's edges are events at `d · P + k · half period` of simulated time
- **Problem:** Two clocks' edges coincide only if they fall at exactly the same time, and the spec never states the time quantum (§2.1 says only 'nanoseconds' in temporal mode, and wall time in functional mode). Whether they coincide matters, because a race at an exact coincidence reads Unknown (§2.0, §2.6), so the quantisation decides it. Circuit: a D flip-flop clocked by clock A (3 Hz, d = 0) whose data is clock B (6 Hz, d = 0). B changes at every A edge if the edges coincide exactly: then the data changes in the edge's round and Q reads Unknown at every edge. If they do not coincide, Q samples a level. The reference rounds each half period to whole nanoseconds, so the 3 Hz and 6 Hz grids drift apart by 1 ns per period and Q reads levels. The app truncates to microseconds, so the grids coincide and Q would read Unknown once plan 6 builds the race. At 1 Hz and 2 Hz both coincide. Plan 6's lockstep would therefore split on harmonically related clocks, and no ledger row covers clock-against-clock coincidence: P5.33 counts only a user change against a clock edge.
- **Evidence:** ReferenceSimulator.cpp:436 `node.half = std::max<qint64>(1, std::llround(5.0e8 / element->param<double>(ParamId::Frequency)));`. App/Element/ClockTiming.h:25-28 `halfPeriod` = `duration_cast<std::chrono::microseconds>(1s / (2 * frequency))`. ReferenceSimulator.cpp:1162 runs every clock with `reference + node.half == time` in one instant. python3: `1 2 ns halves 500000000 250000000 coincide: True | us True`; `3 6 ns halves 166666667 83333333 coincide: False | us halves 166666 83333 True`; also 7/14 Hz and 0.3/0.6 Hz: ns False, us True.
- **Fix:** State in §2.1 and §2.11 the time quantum and the rounding of P/2 and d·P in both modes, so that coincidence is defined, and make plan 6's core and the reference use that one rule. Add a counting row like P5.33 for clock-against-clock coincidences: inverted clocks at d = ±0.5 and 2:1 dividers coincide on every edge by construction.
- **Verifier:** Re-read at 05-semantics. ReferenceSimulator.cpp:434-437 sets node.half = max(1, llround(5.0e8 / f)) and node.phase = llround(d * 2 * half). dueAt (1162-1164) fires an edge when reference + node.half == time and then sets reference = time, so the edge times are cumulative multiples of a rounded half period. ClockTiming.h:25-28 truncates to microseconds. I re-ran the model: 3/6 Hz gives ns halves 166666667 and 83333333 (2x is 166666666, no coincidence) against µs 166666/83333 (they coincide). 7/14 Hz and 0.3/0.6 Hz behave the same way; 1/2, 5/10 and 10/20 Hz coincide in both. Plan §2.11:272-281 gives the edges as the exact formula d·P + k·P/2. In exact arithmetic the 3 Hz and 6 Hz edges coincide at every 3 Hz edge, so the reference departs from the spec as written, and the spec states no rounding. §2.1 says only 'simulated nanoseconds', and the rounding appears only in the P5.7 ledger note and a code comment. Under §2.6 a coincidence reads Unknown, so the rounding decides the D flip-flop's value. P5.33 covers only user changes and leaves the stamp resolution to P6.33. P5.34 counts temporal 'exact coincidences of arrival times' but does not record the drift. Nothing in the ledger, §7, ANALYSIS_05 or REVIEW_05 records it.
- **Corrected fix:** Better than stating a quantum alone: in §2.11, define each edge's time as the exact d·P + k·P/2 rounded once to the quantum (whole ns), computed per k and not by adding a rounded half period. Then any two clocks whose edges coincide in exact arithmetic coincide in both modes, for 3/6 Hz and for every harmonic pair. Make the reference compute its edges that way (dueAt/nextDue and the unlock count), and have plan 6's core and P6.33 use the same rule. Add a test with 3 Hz and 6 Hz clocks at d = 0 whose shared edges must coincide, shown to fail under today's cumulative rounding. Extend P5.33/P5.34 to count clock-against-clock coincidences.

### SPEC-02 (confirmed; medium; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:266`
- **Quote:** The rule that a clock taken from a level to Unknown by one cause holds stays for an Unknown that is no level.
- **Problem:** §2.10 says a clock taken 'from a level' to Unknown by one cause holds. That contradicts §2.0 and §2.3: from Inactive to Unknown is a possible rise (P5.30e, K2), so the flip-flop stores Unknown where its data differs from Q; only from Active to Unknown does no reading rise. Circuit: a D flip-flop with D = 1 and Q = 0 whose clock goes 0 to Unknown. Read by §2.10 it holds 0; read by §2.3 and the reference it stores Unknown. The same wording appears in DEVELOPER_GUIDE.md:1094-1095 and in §4.4's test list (plan line 1030-1031: 'one cause taking a clock from a level to Unknown holds'). The test itself was written correctly as 'from Active'.
- **Evidence:** TestReferenceSimulator.cpp:395-425, testOneCauseTakingAClockFromActiveToUnknownHolds: `From Inactive to Unknown a reading rises, so where the data differs from Q it stores Unknown (§2.3)`, then `QCOMPARE(pair(simulator, rises), kUnknown)`. Plan §2.3 line 165: 'one cause taking a clock from Active to Unknown makes no edge'. dg.md:1094 'a clock taken from a level to Unknown by one cause holds'.
- **Fix:** Say 'from Active to Unknown' in §2.10 and in DEVELOPER_GUIDE.md's Delays and Ties, and in §4.4's Power-on and kernels list.
- **Verifier:** The quote is exact: plan.md:265-266 (§2.10), DEVELOPER_GUIDE.md:1094-1096 and plan.md:1030-1031 (§4.4: 'one cause taking a clock from a level to Unknown holds'). It contradicts §2.3:165 ('from Active to Unknown makes no edge, since no reading of it rises') and §2.0:109-110 (an edge that is only possible, P5.30e). In TestReferenceSimulator.cpp:395-425 the clock taken from Inactive to Unknown gives kUnknown, and REVIEW_05 (e):325-326 also says 'from Active'. Only the §2.10, guide and §4.4 wording is wrong, and no record notes it.

### SPEC-03 (confirmed; medium; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:317`
- **Quote:** A node whose element keeps its id and output count keeps its published outputs whatever its inputs did, so an edit that changes no output changes none (an And that loses an input keeps its value).
- **Problem:** Two readings of the spec give different values here. Under §2.5, only the nodes that read a change run, and §2.12 says a source seeded back to its published level drops its publication. So And(1,1,0) = 0 that loses its 0 input keeps 0 indefinitely, as §2.14 literally says. The reference instead evaluates every combinational node in every round (§4.4) and visits every unit in the instant after a rebuild, so the same And becomes 1 at the rebuild's instant. REVIEW_05 (j) relies on the second reading: the gate recomputes when its clock wire is rewired through an Or. The one test of this sentence cannot tell the two readings apart: its And of three 1s still gives 1 after losing an input.
- **Evidence:** ReferenceSimulator.cpp:1535-1537 (`for (const int index : topology.order) { evaluateCombinational(index, round); }` in every round) and 1104 (`after a rebuild, every input is seeded: the instant visits every unit`). TestReferenceSimulator.cpp:2345 `circuit.gate(ElementType::And, {circuit.input(true), circuit.input(true), circuit.input(true)})`, then `applyPortCounts(gate, 2, 1)` and `QCOMPARE(simulator.output(gate), Status::Active)`. The same text is in DEVELOPER_GUIDE.md:1146-1147.
- **Fix:** Say that a survivor keeps its published outputs as its starting value and recomputes in the rebuild's instant, its change caused by itself (§2.4), and drop 'whatever its inputs did'. Change the test so the lost input decides the gate (And(1,1,0) loses the 0) and check the value the ruling gives. Fold this into the §2.14 rewrite already planned with (j) and (f).
- **Verifier:** The reference evaluates every combinational node in every round (ReferenceSimulator.cpp:1535-1537), without checking for changed inputs. In evaluateCombinational (1704-1850), a node with no changing inputs and compute(now) != old takes the new value with itself as cause (the 'A change with no changing input' branch). runSeeds (1103-1111) visits every unit after a rebuild. So And(1,1,0) that loses its 0 input becomes 1 in the rebuild's instant, while §2.14's 'keeps its published outputs whatever its inputs did ... (an And that loses an input keeps its value)' says it keeps 0. testGateThatLosesAnInputKeepsItsOutput (TestReferenceSimulator.cpp:2338-2364) uses And(1,1,1), so it cannot tell the readings apart. ANALYSIS_05 (f)'s proposed §2.14 rewrite (line 917) keeps the same sentence, so that analysis is also wrong here.
- **Corrected fix:** As proposed. Also fix ANALYSIS_05 (f)'s proposed §2.14 text, and add the And(1,1,0)-loses-0 case, shown to fail with a reference that skips survivors in the rebuild's instant.

### SPEC-12 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:116`
- **Quote:** each primitive is checked against a gate construction on every valid row, one input changing at a time (§2.0, §7) | todo
- **Problem:** As written, P5.29's step cannot pass and states no way to do so. It compares the settled values after each instant, but a gate construction powers on Unknown (§2.4, P5.40) while its primitive powers on with Q low and ~Q high. A NOR-built SR latch with S = R = 0 reads (U, U) after power-on, and the SR latch primitive reads (0, 1). Power-on is not a forbidden row, so the §2.0 exemption does not cover it. The step does not say where the walk starts, how the two states are aligned, or whether the comparison is equality or the flat order. Equality fails at power-on. The flat order with the construction allowed Unknown also passes a construction that is always Unknown.
- **Evidence:** Plan §2.0 line 120-124: 'Each primitive is checked against a gate-level construction on every valid row, one input changing at a time, by the reference; a construction is not required to agree on a forbidden row ... The comparison is of settled values: after each instant'. Plan §2.4 line 169-170: memory at Q low, ~Q high, and combinational outputs Unknown until their inputs decide them.
- **Fix:** State the check's start (drive both into a defined state with a valid row, such as a set, a reset or a clocked load, before comparing) and its relation: equality once both are defined, with the construction never Unknown on a valid row after that. Then show it failing with a construction that holds Unknown.
- **Verifier:** Ledger:116 (P5.29) and plan §2.0:120-124 state neither a start state nor the comparison relation. A NOR SR latch with S = R = 0 is a ring of NORs. Under ternary iteration from the power-on Unknown (§2.4, P5.40), NOR(0, U) = U, so it stays (U, U), while the primitive powers on (0, 1). Power-on is not a forbidden row, so equality fails there. Under the flat order, a construction that is always Unknown passes. No record covers this: §7:1553-1554 says only that the valid-row builds are not written.

### TESTS-1 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `Tests/Integration/TestFeedback.cpp:56`, commit `8329317e6`
- **Quote:** commit message: "The oscillation tests now drive every inverter, since an odd ring has no defined state that holds, and the unseeded ring is checked to settle at Unknown."; test: "// With 4-state logic, ring oscillators converge at Unknown ... verifyConvergence(scene.get());"
- **Problem:** The commit message claims a check that does not exist. No test in TestFeedback asserts that the unseeded ring reads Unknown. verifyConvergence (line 804) only compares two consecutive updates' outputs for equality, which a ring settled at any value (or one oscillating with a period that divides the settle budget) also passes. The only change the commit made to the unseeded run was to delete the QTest::ignoreMessage on sim2.update(), and an unmatched qDebug never fails a test. So spec §2.7 and §4.15's "a ring oscillator settles at Unknown" is not pinned through Simulation::update for any multi-gate ring. P5.41 records TestFeedback as fixed on the strength of this commit.
- **Evidence:** `git show 05-semantics:Tests/Integration/TestFeedback.cpp | grep -n Unknown` matches only comments (lines 18, 19, 58, 59, 296, 352, 439, 465, 488), with no Status::Unknown comparison. verifyConvergence at lines 804-830 snapshots outputValue(0) and compares after a second update(). The 8329317e6 diff on testConvergenceSpeedVariation removes `QTest::ignoreMessage(QtDebugMsg, QRegularExpression(".*converge.*"));` and adds no assertion.
- **Fix:** In testRingOscillatorNonConvergence, assert that every Not's outputValue(0) is Status::Unknown after update(), and that a QSignalSpy on simulationWarning stays at 0. Break it once (seedRing before the update, or start the gates Inactive) and record the failure in P5.41.
- **Verifier:** The 8329317e6 message says "the unseeded ring is checked to settle at Unknown". The diff only adds seedRing to the three oscillation tests and deletes `QTest::ignoreMessage(QtDebugMsg, QRegularExpression(".*converge.*"))` before sim2.update(); it adds no assertion. At 05-semantics, `Status::Unknown` never appears as a comparison in TestFeedback.cpp: lines 18, 58, 296, 439, 465 and 488 are comments only. testRingOscillatorNonConvergence (56-64) calls only verifyConvergence (804-830), which compares outputValue(0) across two consecutive sim.update() calls. That catches an oscillation, unless its period happens to line up with the update window, but it never checks the value: a ring stuck at Error, or at any repeated state, would pass. No other test in Tests/ drives a multi-gate ring through Simulation::update and asserts Unknown; the only other hit, TestReferenceSimulator.cpp:521, is the reference, not the engine. P5.41 (ledger line 152) cites 8329317e6 for TestFeedback, and its validation row (225) says the ring test bodies were not re-read. The proposed fix is right: assert Status::Unknown on each Not after update(), keep a simulationWarning spy at 0, and break it once.

### TESTS-3 (confirmed; medium; history; done work; at the tip: live)

- **Where:** `Tests/Integration/SimulationTraceSnapshot/elements.txt:1`, commit `506c9cda7`
- **Quote:** "Goldens: the AND with an open input in elements.txt now dominates (AND(0, open) is 0). The circuit traces and the clocked pixel fixtures move where a flip-flop loaded its power-on history at tick 0; the regenerated goldens are these only." / ledger P5.38: "`elements.txt` (the AND with an open input now dominated by 0)"
- **Problem:** The golden change is attributed to one cause, but it has three. 506c9cda7 changed 18 sections of elements.txt, not only the AND. The last-open sections of And, Or, Nand and Nor (2 and 8 inputs), Mux (3 and 11), Demux (2 and 4), TruthTable (2 and 8), DLatch and SRLatch moved because an open input now reads its default instead of failing the node. In the DLatch last-open section, Q goes from "01" to "UU" from tick 2 because the Enable default is Unknown. The SRFlipFlop sections (connected and last-open) moved because S = R = 1 at an edge is now out of domain (11 to UU). The commit says "these only", and P5.38, the row that classifies the movement, repeats only the AND. P5.38a covers only the circuit traces.
- **Evidence:** A section-level diff count (the secs.py script over `git show 506c9cda7 -- .../elements.txt`) gives 12 And in=2 last-open, 20 And in=8, 12 DLatch last-open, 12 Demux in=2, 12 Demux in=4, 12 Mux in=3, 76 Mux in=11, 10 and 20 Nand, 12 and 20 Nor, 12 and 20 Or, 6 SRFlipFlop connected, 4 SRFlipFlop last-open, 12 SRLatch last-open, 12 and 20 TruthTable. Example: SRFlipFlop connected tick 31 goes from `11` to `UU`. A Python model of the kernels (open ~Clear = Active, S = R = 1 gives UU) reproduces every flip-flop section of the post-506c9cda7 golden (819c68eb1^) exactly, and the D latch reproduces only with an Unknown Enable default.
- **Fix:** Rewrite P5.38's elements.txt attribution per family: open input reads its default (gates, mux, demux, truth table, latches), and out of domain S = R = 1 (SR flip-flop). Add a line to the log noting that the commit message's "these only" is incomplete.
- **Verifier:** I ran my own section-level diff of elements.txt across 506c9cda7^..506c9cda7. It changes 18 sections: last-open And, Or, Nand and Nor at 2 and 8 inputs; Mux in=3 and in=11; Demux in=2 and in=4; TruthTable in=2 and in=8; DLatch and SRLatch last-open; and SRFlipFlop both connected and last-open. Two examples: SRFlipFlop connected tick 31 goes from `11` to `UU` (also ticks 32, 33, 96 and 110), and DLatch last-open goes from all `01` to `UU` from tick 2. The commit's Goldens paragraph names only "the AND with an open input" and says "the regenerated goldens are these only". P5.38 (ledger line 147) repeats only the AND. P5.38a (line 148) covers only the circuit traces. No plan, ANALYSIS or REVIEW line classifies these sections; the plan's only elements.txt lines, 508 and 1478, are about ruling 3 and the latch. One nuance: Or, Nand and Nor last-open are the same cause as the named AND (a dominating level against an open input's default), so the missing causes are: open input read by the mux, demux, truth table and latches, and S = R = 1 out of domain for the SR flip-flop (which the commit body states, but its Goldens paragraph omits). The fix, a per-family attribution in P5.38 plus a log line, is right.
- **Corrected fix:** Rewrite P5.38's elements.txt attribution by cause. (1) An open input against a dominating level: the And, Or, Nand and Nor last-open sections. (2) An open input reading its default through the kernels that read both ways: the Mux, Demux, TruthTable, DLatch and SRLatch last-open sections. (3) S = R = 1 at an edge is out of domain: the SRFlipFlop connected and last-open sections. Add a log line saying the commit's "these only" is incomplete.

### TESTS-4 (confirmed; medium; plan; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:509`
- **Quote:** | level3_register_1bit | 19 | 4 | Direct change: a switch changed in tick 77 (the flip-flop's D mux reads it directly and through a Not). |  and  | V2 | The register's firing (tick 77) is direct | Verified: the clock and the data switch both change in step 77; an earlier filter had hidden the clock. |
- **Problem:** F4 and V2 contradict the walk and §3.3's own stale-sample paragraph. Ruling 3 does not fire at tick 77. In the step-76-to-77 change only Clock (0 to 1) and Reset (1 to 0) change; Data stays 1 and WriteEnable stays 0. The Unknown at ticks 77-80 comes from the stale data history: the D the flip-flop kept was computed at step 76 from Q = U, before the async clear took effect. §3.3's "Stale sample" paragraph and Y1/Y2 ("register 4") say this, and §2.5 gives 0 there. With F4 calling the four rows a legitimate direct race, P5.30c's fix would look like it breaks a correct golden.
- **Evidence:** A Python model of plan 1's LCG walk (seedOf("level3_register_1bit"), two draws per input in id order Data, Clock, WriteEnable, Reset) and runMemory with the register's mux and Not reproduces both 819c68eb1^ and 819c68eb1 goldens with 0 mismatches over 121 rows. Model output: `step 76: Data=1 Clock=0 WriteEnable=0 Reset=1 D=U keptD=0 Q=0`; `step 77: Data=1 Clock=1 WriteEnable=0 Reset=0 D=0 keptD=U rise=True Q=U`. Ruling-3 firings (both levels and different) fall at steps 8, 17, 26, 34, 39, 48, 50, 68, 75, 113 and 119, not 77. A refreshed-history variant changes exactly rows 77-80, matching Y2.
- **Fix:** Correct F4's register row to "stale sample (P5.30c), 4 rows at 77-80" and V2 to "Reset and Clock change at 77; Data and WriteEnable do not". Make P5.30c's row name these four rows as the ones its fix moves.
- **Verifier:** I modelled plan 1's walk: an Lcg seeded with FNV-1a of "level3_register_1bit", and per input in id order (Data, Clock, WriteEnable, Reset, the generator's creation order) one nextBit() and one below(1). The model matches the golden: every one of the 56 steps with Reset=1 shows `0 1` in the 819c68eb1 golden. Model output: step 76 is Data=1, Clock=0, WriteEnable=0, Reset=1; step 77 is Data=1, Clock=1, WriteEnable=0, Reset=0. So at step 77 only Clock and Reset change. Data and WriteEnable, the two switches the mux reads (directly, and through the Not), do not. V2 ("the clock and the data switch both change in step 77") and F4's register row ("a switch changed in tick 77") are therefore wrong. The plan's own Stale-sample paragraph ("The same happens to the level3 register at step 77 (HEAD golden `77: U U`)") and Y2 ("register 4") already give the right cause, so §3.3 contradicts itself, and no ledger, ANALYSIS or REVIEW line records it. One nuance: rows 77-80 did move in 819c68eb1, from `1 0` to `U U`. Before the ruling, `1 0` at 77 was itself a stale sample (a 1 latched where §2.5 gives 0). At HEAD, the Unknown at 77 comes from a stale kept D that is already Unknown after the ruling-3 Unknown at 75, not from a data change at 77. F4's "4 rows left under V" is exactly these stale-sample rows.
- **Corrected fix:** Change F4's register row to "stale sample (P5.30c): the 4 rows at 77-80; Clock and Reset change at 77, Data and WriteEnable do not", and V2 to "Refuted on recheck: only Clock and Reset change at 77; the rows are the stale sample (Y1, Y2)". Make P5.30c's row name these four rows, whose expected value is `0 1` by §2.5, as rows its fix moves.

### TODO-A-1 (confirmed; medium; test; done work; at the tip: live)

- **Where:** `Tests/Common/RandomCircuit.cpp:386`
- **Quote:** TestUtils::applyPortCounts(element, inMin + choices.below(inMax - inMin + 1),
                                         outMin + choices.below(outMax - outMin + 1));
- **Problem:** There are two random draws in one function call's arguments, and C++ leaves their order unspecified. GCC, Clang and MSVC can draw them in different orders, so one seed builds a different TruthTable or Demux (the only types whose input and output ranges both vary) on Linux than on macOS or Windows. This breaks CLAUDE.md's rule ("two random draws in one expression need an explicit order"), plan §4.3 ("two draws in one expression are sequenced explicitly") and SeededChoices' own promise ("the same sequence on every platform and compiler"). A failing seed from CI's macOS (Apple clang) job would not reproduce on Linux. TestRandomCircuit cannot catch this, because it compares two runs inside one process.
- **Evidence:** git show 05-semantics:Tests/Common/RandomCircuit.cpp lines 381-387. TruthTable.cpp: min/max inputs 2..8 and outputs 1..8. Demux.cpp: inputs 2..4, outputs 2..8. RandomCircuit.h: "A seeded 31-bit linear congruential generator: the same sequence on every platform and compiler." TestRandomCircuit::testSameSeedBuildsSameCircuit and testWalksRunOnMasterEngine compare two builds in one process only.
- **Fix:** Draw into two named locals in a fixed order (const int inputs = ...; const int outputs = ...;), then call applyPortCounts. Pin a golden of describeRandomCircuit() for a few seeds, so a cross-compiler order difference fails on CI.
- **Verifier:** RandomCircuit.cpp:386-387 at 05-semantics reads exactly `TestUtils::applyPortCounts(element, inMin + choices.below(inMax - inMin + 1), outMin + choices.below(outMax - outMin + 1));`. That is two draws in one call's arguments, and C++ leaves their order unspecified. Three sources promise otherwise: CLAUDE.md:178 at 05-semantics ("two random draws in one expression need an explicit order"), plan line 991 ("two draws in one expression are sequenced explicitly") and RandomCircuit.h:32 ("the same sequence on every platform and compiler"). The ranges come from Demux (inputs 2-4) and TruthTable (inputs 2-8), so both arguments really vary. TestRandomCircuit compares two builds in one process (lines 21-24, 99-109), so it cannot see a cross-compiler order difference. Searching the ledger, plan, ANALYSIS_05 and REVIEW_05 for unspecified/evaluation order finds nothing beyond the plan's promise. I checked every other draw site in the file (lines 80-566): none has two draws in one expression.
- **Corrected fix:** Draw `const int inputs = inMin + choices.below(...);` and then `const int outputs = outMin + choices.below(...);` as two statements, then call applyPortCounts. Add a pinned golden of describeRandomCircuit() for a few seeds, so CI's Apple clang job fails if the order ever differs. Show it failing once by swapping the two statements.

### TODO-A-2 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:91`
- **Quote:** | P5.9 | The exact rounds, on 1,500 random feedback circuits with ICs, on every run (§4.6) | todo | | Shown to fail: the pulse model's correction undone (94 unsound outputs in 1,500 circuits, as on the branch); its skips counted |
- **Problem:** The slice-3 oracles that run the reference on random circuits with the building-block ICs (P5.9, and P5.10 and P5.12 "ICs among their parts") cannot run until P5.4d is fixed, and none of their rows says so. The counter block nests toggle.panda and wires to the nested ICs. The reference's loadDefinition builds every nested IC record with no ports, so CircuitBuilder::connect calls qFatal and aborts the whole test_wiredpanda process. Roughly 12% of generated circuits hold a counter instance (icCount 0-2, one of 8 blocks). P5.4d itself waits on the rulings of packages B and C, which include a plan-3 descriptor refactor. Plan 6's P6.3 ("compared with plan 5's reference on random circuits and the IC fixtures") has the same dependency.
- **Evidence:** RandomCircuit.cpp buildCounter: `first->loadFile(dir + "/toggle.panda")`, `builder.connect(vcc, 0, first, 0)`. ReferenceNetlist.cpp:210-218 builds each record with ElementFactory::buildElement and TestUtils::applyPortCounts; IC.cpp's constraints set no port range; Element.cpp:905 `if ((size < minSize) || (size > maxSize)) return;`. ReferenceNetlist.cpp:247 calls builder.connect; TestUtils.cpp:897-903 `qFatal(... "'to' element %s ... has no input port %d"`. No test runs the reference on makeRandomCircuit today: git grep makeRandomCircuit finds it only in TestRandomCircuit.
- **Fix:** Make P5.9, P5.10 and P5.12 (and P6.3 in plan 6's ledger) state that they are blocked on P5.4d, and order P5.4d before slice 3. Or, as a stopgap, have loadDefinition count a nested-IC wire as an error instead of qFatal, so the oracles skip and count those circuits.
- **Verifier:** buildCounter (RandomCircuit.cpp:257-274) loads toggle.panda twice as nested ICs and wires `builder.connect(vcc, 0, first, 0)`. ReferenceNetlist.cpp:210-219 builds every record with ElementFactory::buildElement plus applyPortCounts (Goldens.cpp:259-265, which calls setInputSize/setOutputSize). IC's constraints set no port range (IC.cpp), and Element.cpp:905 returns early when the size is out of range. The wire at ReferenceNetlist.cpp:247 therefore reaches CircuitBuilder::connect's qFatal (TestUtils.cpp:898-899, "'to' element ... has no input port"), which aborts the process. With icCount uniform over 0-2 and 1 of 8 blocks, P(at least one counter) = 1/3*1/8 + 1/3*(1-(7/8)^2), about 12%. The ledger rows P5.9, P5.10 and P5.12 (lines 91, 92, 95) name no dependency on P5.4d. P5.4d (line 62) lists the shipped counters only. ANALYSIS_05 mentions "the random counter block" only inside a rejected option (line 137), not as a gate on the oracles. Plan 6's P6.3 (LEDGER_06_core.md:21) compares with the reference "on random circuits and the IC fixtures" and also does not say it waits on P5.4d. No test runs the reference on makeRandomCircuit today (git grep finds it only in TestRandomCircuit).
- **Corrected fix:** State in P5.9, P5.10 and P5.12, and in P6.3, that each is blocked on P5.4d, and order P5.4d (with the package B/C ruling it waits on) before slice 3 in §5. The qFatal-to-error stopgap is not the proper fix: ANALYSIS_05 rejected option F ("count a wired nested IC as an error") because it leaves the counter block unchecked.

### TODO-A-12 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:14`
- **Quote:** **Open decisions (for the user):**

  1. P5.6b: a zero-delay loop's event (plan §3.8, K25).
- **Problem:** The ledger lists one open decision, but the review proposes about thirty rulings in packages A-D. Several of them have no ledger row at all:
  - item 3 (the per-branch gate rule, rewriting §2.5's second sentence);
  - item 4 (the A-alone tier's limit, stated);
  - item 6 (warnings once per build, where the reference warns once per run: ReferenceSimulator.cpp:1638 and Counters::oscillationWarnings);
  - item 7 (a trip's Unknown is plain; "cycled" defined);
  - item 8 (a disagreeing merge is plain Unknown);
  - item 10 (the reference reads an Rx with no Tx as hard Unknown instead of its port default, which contradicts §2.2's "reads its input's default and warns (W3)");
  - item 11 (two trips at power-on noted in §2.9).

  The rows that do exist (P5.4d/f/h, P5.6c/d/f, P5.7c/d, P5.42d, P5.43) each say "a ruling", yet none of their questions is in the open-decisions block. This breaks the rule that nothing lives in prose only.
- **Evidence:** REVIEW_05_reference_rounds.md "The rulings proposed" table: items 3, 4, 6, 7, 8, 10, 11. Searching the ledger for "per-branch", "warned once", "A-alone", "Rx with no Tx" or "two trips" finds only P5.6g's "A-alone tier with three causes". ReferenceNetlist.cpp:343-345 `if (transmitters.isEmpty()) { return {NetKind::Unknown}; }`.
- **Fix:** Give each of items 3, 4, 6, 7, 8, 10 and 11 a ledger row (P5.6h onward) with its check. List packages A-D and their questions under "Open decisions (for the user)".
- **Verifier:** The ledger's "Open decisions (for the user)" block (lines 14-20) lists only P5.6b. REVIEW_05_reference_rounds.md's "The rulings proposed" table (lines 590-627) proposes rulings for items 3, 4, 6, 7, 8, 10 and 11. Plan §3.8 lists them only as prose ("What the reference raised ... Question for the plan"). Searching the ledger finds no row for them: "per-branch", "cycled", "two trips" and "item 3" to "item 11" give no hits. P5.24 (2^18) is the work limit, not the A-alone tier's limit. P5.37 states W1-W3 "once per build" but not the reference's once-per-run reading. Item 10 is real: ReferenceNetlist.cpp:343-345 returns NetKind::Unknown for an Rx with no Tx, where DEVELOPER_GUIDE.md:981 says it "reads its input's default". (Plan §3.8 notes the two agree today because a Node's input default is Unknown.) Rows P5.4f, P5.4h, P5.6c/d/f, P5.7c/d, P5.42d and P5.43 each await a ruling, yet none appears in the open-decisions block. The log (line 442) only points to packages A-D in ANALYSIS_05. This breaks "nothing in prose only".
- **Corrected fix:** Give review items 3, 4, 6, 7, 8, 10 and 11 one row each (next free sub-IDs of the items they touch), each with its check. Move every pending ruling into the open-decisions block, grouped by package A-D with the rows each gates: P5.4d/e/f/h, P5.6c/d/e/f, P5.7c/d, P5.8c, P5.13a, P5.42d, P5.43 and the new rows.

### TODO-B-4 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1198`
- **Quote:** the walk copies the reference, runs every order of the step's input changes from the copy, one change per tick after the inputs it leaves as they were, and checks every slot of the one tick against their merge: a slot is contradicted where it holds a level, or Error, that not every order ends at.
- **Problem:** §4.12's oracle applies one change per tick, so each cause settles fully before the next. That is the model §2.15 and the spec reject in favour of the round barrier, and §4.7 says such orders 'are ground truth only where no cause reaches memory through other memory', adding a detector for that case. §4.12 and P5.16 have no detector, so the reference's correct barrier level would count as a contradiction. The spec's sentence 'a value it reads as a level is the value every order of the changes gives' is also ambiguous between orders within rounds and fully serialised orders.
- **Evidence:** Circuit: FF1 has D=VCC and clock=switch C; FF2 has D=switch D and clock=FF1.Q. Both start at 0, and C and D both rise in one step. By the spec (Rounds and Memory: memory publishes after the round; FF2's data changed in round 1, its clock in round 2), and by the reference (ReferenceSimulator.cpp:1522-1525 resets each Reading's before to the round's start values), Q2 = 1. My model barrier.py prints: 'barrier (reference by the spec): (1, 1)'; 'one change per tick, every order (§4.12): {('C','D'): (1, 0), ('D','C'): (1, 1)}'; 'merge Q2 = Unknown'. So §4.12 would mark the reference's 1 as contradicted. The b28bb61ad record confirms the effect: the 1 ns-apart orders gave '106 and 9 outputs where the core holds a level the orders disagree on', 'no defect'. The branch's 102 walks happened to have none, which is why it found 0.
- **Fix:** Give P5.16 §4.7's exposure detector: a contradicted slot counts only where neither it nor anything upstream was exposed. Make it a stated part of §4.12, with a hand-written barrier case like the one above that must not count. Reword the spec's promise to say which orders it means.
- **Verifier:** PLAN_05:1197-1201 is quoted exactly: every order, 'one change per tick', checked against the merge. §4.7 (:1120-1124) states that such orders 'check a stronger model and are ground truth only where no cause reaches memory through other memory', and it adds a detector that §4.12 and P5.16 (ledger:100) lack. The spec (DEVELOPER_GUIDE 'What the Model Promises', dg:1158-1173) explicitly rejects 'each cause settling fully before the next' in favour of the round barrier. Yet it promises 'a value it reads as a level is the value every order of the changes gives', which is ambiguous. I modelled the reviewer's circuit myself (barrier.py). FF1 has D=1 and clk=C; FF2 has D=Dsw and clk=Q1; C and Dsw rise in one step. By the rounds, FF2's data changes in round 1 and its edge comes in round 2, so the edge-round rule (dg:1032) does not apply and Q2=1. The serialised orders give C-then-D (1,0) and D-then-C (1,1), so the merge is Unknown. My script printed: 'barrier (1, 1)', 'serial {('C','D'): (1, 0), ('D','C'): (1, 1)}', 'merge Q2 U'. §4.12's check would therefore call the spec's correct answer contradicted. Not recorded in ANALYSIS_05 or REVIEW_05: the only §4.12 hits are about nested.panda and joint loop causes.

### TODO-B-5 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1178`
- **Quote:** One causes file lists every trace in which they differ from `master`'s goldens, with its causes and nothing else: `power-on` (storage starts at its power-on state, where `master` starts it at its port's default, and a combinational output starts Unknown; ...) and `race`
- **Problem:** §4.11's two-cause list (power-on, race) was written against gpu-canvas's master, so it no longer fits this branch. (a) This branch's engine already starts combinational outputs Unknown, reads both ways and applies the edge-round rule. Against the in-tree goldens, which plan 6 calls 'master's frozen ones', the combinational half of `power-on` is no longer a difference. Against master's own goldens, the 8 traces 506c9cda7 moved by both-ways reading have neither cause. (b) Known engine defects still open give level differences after step 1 that neither cause can name: P5.30c (its prototype moves six trace goldens), P5.30b5 (memory fed by memory a tick late, 'a ripple counter's stages are the same case') and possibly P5.39. P5.14 is not ordered after P5.30b6 or P5.30c, and P5.30b6 is still marked 'blocked | On P5.6 and P5.7', both of which are done.
- **Evidence:** Trace goldens moved per commit (git show --stat): 506c9cda7 'kernels read both ways' 8 files; cf0938d5a 'combinational outputs start Unknown' 13; 819c68eb1 edge-round 16; 9f168bd01 1. PLAN_06:395: 'plan 5's spec traces become the traces, `master`'s frozen ones and the causes file going with the old engine's trace test'. PLAN_05 §7: 'Its clean prototype changes six trace goldens (`level3_register_1bit`, `level4_ram_4x1`, ...)'. Ledger line 125 (P5.30b5) and line 126: '| P5.30b6 | ... | blocked | | On P5.6 and P5.7.' Ledger P5.6 and P5.7 are 'done'.
- **Fix:** Name the baseline P5.14 compares against (the in-tree goldens). Restate `power-on` for this branch. Either order P5.14 after P5.30b6 and P5.30c (and unblock P5.30b6), or add a checked cause for engine defects still open, which goes stale when they land.
- **Verifier:** PLAN_05:1178-1185 is quoted exactly, with two causes and one-sided rules ('an Unknown after the first step lists race'). The trace snapshot files changed per commit are: 506c9cda7 8, cf0938d5a 13, 819c68eb1 16, 9f168bd01 1 (`git show --name-only | grep -c SimulationTraceSnapshot`). So the in-tree goldens are no longer master's, and the baseline that 'master's goldens' names is ambiguous. PLAN_06:395 says 'master's frozen ones'. The 506c9cda7 moves are levels where master read Unknown, after step 1, and fit neither power-on nor race. Engine defects still open would also show as unlisted level differences: P5.30c's clean prototype moves six trace goldens (ledger:212), and P5.30b5 is at ledger:125. P5.30b6 (ledger:126) is 'blocked | On P5.6 and P5.7', and both are done (ledger:72, :80). Slice 4 (P5.14) is not ordered after slice A's P5.30b6 or P5.30c. Not recorded elsewhere: no 'causes file' or P5.14 hit in ANALYSIS or REVIEW.

### TODO-B-6 (confirmed; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1230`
- **Quote:** - the four-state rulings of §3.4: an Unknown carries the Error tag (§2.0), an open input reads its default, Unknown where data changes in an edge's round, and combinational outputs start Unknown.
- **Problem:** §4.15, the list plan 6's switch and release notes take, stops at the rulings of §3.4. It leaves out user-visible differences from master ruled since: the clock's delay as a phase (P5.D36; master starts HIGH and shifts unreduced); outputs marking Unknown and Error (P5.D37, built in b78c7ee63); warnings W1, W2 and W3 (P5.D28, P5.D34); out-of-domain Unknowns for a T flip-flop from Q=~Q=1 and an SR flip-flop with S=R=1 (P5.29a, P5.D24); and preset and clear released together reading Unknown (§2.6, P5.30d). Separately, 'the tick engine's contradiction on invalid inputs, gone with the switch' is wrong: 506c9cda7 already removed it on this branch.
- **Evidence:** PLAN_05:1225-1247 has no phase, mark, warning, out-of-domain or preset/clear entry (read in full). §1: 'Clocks start HIGH, shifted by their phase.' Ledger P5.7a: 'HEAD starts HIGH and shifts the reference unreduced'. b78c7ee63 'outputs show Unknown and Error by a mark (P5.43a)' changes Led.cpp and PicturePresenters.cpp. ElementSimState.cpp updateInputs at 05-semantics only sets m_inputs ('No input fails the node'). `grep -n '4\.15\|list of differences'` finds nothing about this in the ledger, ANALYSIS or REVIEW.
- **Fix:** Add the 2026-11-09/11 rulings to §4.15 and P5.15's notes, each backed by its test or golden. Reword the contradiction entry to say it was removed on this branch (506c9cda7).
- **Verifier:** I read PLAN_05:1225-1247 in full. It has no entry for the clock's phase (P5.D36), output marks (P5.D37, built in b78c7ee63), warnings W1-W3 (P5.D28, P5.D34), out-of-domain Unknowns (P5.D24 and the T case P5.29a), or preset and clear released together (P5.30d). Its last bullet stops at 'the four-state rulings of §3.4'. :1232 says 'the tick engine's contradiction on invalid inputs, gone with the switch', but the contradiction §1 describes (:58-63: updateInputs writing Unknown into memory outputs that the commit then restores) is gone on this branch. 506c9cda7 removed the write, and ElementSimState.cpp:69 now reads '// No input fails the node'. Some of these rows are not built yet (P5.29a, P5.30d and P5.37 are todo), so each one's entry should be backed by its test once it lands, not before.

### TODO-B-7 (confirmed; medium; build-ci; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1209`
- **Quote:** It runs when `WIREDPANDA_EVERY_ORDER_WALKS` is set, and in CI on a release build, never a debug one: on every push if it fits, else in a scheduled job (P5.26).
- **Problem:** The fallback cannot run as described. GitHub Actions runs scheduled workflows only on the default branch (master), and the plans never merge into master, so a scheduled job would never run on 05-semantics or any later plan branch. PLAN_rules says as much of the existing scheduled workflows. 'If it fits' also leaves out the limits that decide whether it fits: CI's release Test step is capped at 10 minutes for the whole suite, and non-GUI test functions run under QtTest's default 300 s watchdog. On gpu-canvas the walks took 518 s on the core in one process, and the reference is slower.
- **Evidence:** PLAN_rules §3: 'CodeQL, coverage and the fresh distro workflow run only on `master`, on pull requests to it or on a schedule, so a push never runs them; a plan that needs the fresh distro workflow starts it on its branch by hand'. fresh-deps.yml: 'on: schedule: - cron: ...'. build.yml: 'push: branches-ignore: - master' with the Test step at 'timeout-minutes: 10' and 'ctest --preset release -V -LE gui'. CMakeLists.txt sets QTEST_FUNCTION_TIMEOUT only for GUI_TESTS (60000), so the other tests get the 300 s default. CLAUDE.md: 'QtTest's watchdog aborts a slot after 300 s'.
- **Fix:** In P5.26 and P5.D20, replace 'a scheduled job' with a workflow_dispatch job run by hand on each plan branch (as PLAN_rules does for fresh-deps), or a push-triggered job of its own with its own timeout. Make P5.16 data-driven per walk, or set QTEST_FUNCTION_TIMEOUT for its CTest entry, and measure against the 10-minute step.
- **Verifier:** PLAN_05:1209-1210 is quoted exactly. PLAN_rules:113-115 says scheduled workflows run only on master, and a plan starts the fresh-distro workflow on its branch by hand. build.yml at 05-semantics triggers on 'push: branches-ignore: - master' and has its Test step at 'timeout-minutes: 10' running 'ctest --preset release -V -LE gui'. CMakeLists.txt:1271-1279 sets QTEST_FUNCTION_TIMEOUT=60000 only for GUI_TESTS, so a non-GUI slot gets QtTest's 300 s watchdog (CLAUDE.md). §4.12's own figures are 518 s in one process, or 135 s on 8 cores, on the core; it says the reference is slower. So a single test function running every walk would hit the watchdog, and the 10-minute step is shared with the whole suite. Not recorded (no 'schedul' hit in ANALYSIS or REVIEW; P5.26 at ledger:112 still says 'or in a scheduled job').

### TODO-B-8 (confirmed; medium; plan; both work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1539`
- **Quote:** - **The search over subsets against every order past seven events** (P5.23): checked at six and seven events only, on the branch, since the reference's permutations stop there; past seven, sampled orders.
- **Problem:** P5.23's numbers do not match this branch's reference. The loop settle enumerates only up to five events (kOrderedEvents = 5, the spec's 'Up to five events') and switches to the subset search at six, so its permutations 'stop' at five, not seven. P5.23 and P5.16 cover the walk-level search (seven). No row checks the loop-level subset search, built under P5.6 (b88ac7259), against enumerated orders, and no test does: the six-event test only checks one latch result.
- **Evidence:** ReferenceSimulator.h:70 'static constexpr int kOrderedEvents = 5;'. Spec, Zero-Delay Loops: 'Up to five events, that means enumerating the orders. Past five, a search over subsets of the events'. ReferenceSimulator.cpp:966-990 is the subset search ('gives every order's end without enumerating them'). Grepping TestReferenceSimulator.cpp for kOrderedEvents|enumerat|subset finds only the six-event latch-and-ring test (975-1015) and the constant pin at 1023, with no comparison against an enumeration.
- **Fix:** Split P5.23 into the walk search (past seven) and the loop search (past five). For the loop search, add a check against every order at six and seven events, with a mutant (e.g. a subset visited before its subsets) shown to fail.
- **Verifier:** ReferenceSimulator.h:69 has 'static constexpr int kOrderedEvents = 5;'. The spec (dg:1046) says 'Up to five events ... Past five, a search over subsets'. ReferenceSimulator.cpp:966-990 is the loop subset search, built in b88ac7259 (P5.6). P5.23 (ledger:108; PLAN_05:1539-1540) counts from seven and refers to the walk-level search of §4.12. No row or test checks the loop-level search against an enumeration at six or seven events. One correction to the finding: testLoopPastFiveEventsFollowsTheSubsetsOfItsEvents (TestReferenceSimulator.cpp:975-1015) checks two hand-derived results, the latch reading kUnknown and the Or ring reading Active, not one, and neither is compared with an enumeration. :1023 only pins the constant. The ledger's validation rows (:197, :199: 'No subset search in the tree') are stale too, which P5.19a covers in general.

### ENGINE-3 (confirmed; low; history; done work; at the tip: live)

- **Where:** `Tests/Integration/SimulationTraceSnapshot/Components/level3_register_1bit.txt:1`, commit `f2cee1f5b`
- **Quote:** 819c68eb1 regenerate the trace goldens for the edge-round rule
- **Problem:** f2cee1f5b changes the engine's behaviour but leaves the 16 trace goldens it moves to its child 819c68eb1, which holds only those goldens, so f2cee1f5b on its own fails TestSimulationTraceSnapshot. The two should be one self-contained commit. In the same way, d5a3721ba only corrects comments that cf0938d5a left stale (reset() coercing Unknown to Inactive), a fixup of an unpushed commit on the same branch.
- **Evidence:** `git log -1 --format='%h %p %s' 819c68eb1` → `819c68eb1 f2cee1f5b regenerate the trace goldens for the edge-round rule`. `git show --stat 819c68eb1` lists 16 golden .txt files and nothing else. d5a3721ba's message: "highLow(), fourState() and ElementSimState::reset() said reset() coerces an Unknown power-on default to Inactive, which it no longer does" (the coercion was removed by cf0938d5a).
- **Fix:** Fold 819c68eb1 into f2cee1f5b, and d5a3721ba into cf0938d5a, then rewrite the ledger's commit hashes (P5.30, P5.40a).
- **Verifier:** `git log -1 --format='%h %p %s' 819c68eb1` gives `819c68eb1 f2cee1f5b regenerate the trace goldens for the edge-round rule`, and its --stat shows 16 golden .txt files only. f2cee1f5b's stat holds the kernel and unit tests only, so at f2cee1f5b the trace class compares the old goldens. That breaks PLAN_rules.md:93 ("The application works after every commit") and :116-118 (a fix to an unlanded commit of the plan in progress is folded into it). d5a3721ba (parent b9b552162) corrects comments in SystemVerilogCodeGen.cpp and ElementSimState.h that went stale when cf0938d5a removed the reset/initVectors coercion (cf0938d5a's ElementSimState.cpp hunk). The finding is incomplete: 779db7659 (counter reset inputs) is followed by separate regenerations 917cdde1e and bab15ac4c in the same way, and the style wrap commits 5980e47b4, 932c820e2, 25ffe5d09 and 4f30c9d5b look like fixups of the test commits just before them. I did not verify those hunk by hunk.
- **Corrected fix:** Fold 819c68eb1 into f2cee1f5b and d5a3721ba into cf0938d5a. Check 917cdde1e and bab15ac4c against 779db7659, and the four style commits against the commits they wrap, then fold the same way. Run the tree check against a backup, then re-map the ledger hashes (P5.30 and every row or log line citing the folded commits).

### ENGINE-4 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:118`
- **Quote:** Unit test `testDataChangeAtEdgeReadsUnknown` (mutant fails it); 17 trace goldens regenerated.
- **Problem:** The P5.30 row still says 17 regenerated trace goldens. 819c68eb1 changes 16 files, as the validation table's own row says. The row was never corrected.
- **Evidence:** `git show --stat 819c68eb1`: 16 files changed. Ledger line 207 (validation): "commit `819c68eb1` changes 16 trace golden files, not 17".
- **Fix:** Correct P5.30's notes to 16.
- **Verifier:** Ledger line 118 reads "17 trace goldens regenerated". `git show --stat 819c68eb1` lists 16 files. The validation row (line 207) and the 2026-11-04 log (line 365: "P5.30 says 17 goldens but the commit changes 16") both record the miscount. The log says plan §6 was corrected, but the row itself still says 17.

### ENGINE-6 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1258`
- **Quote:** Still open under this step: a mutation check of each audit finding's test, broken once and shown to fail (P5.32a); the warnings of §7 (P5.37); the preset and clear release at an edge (P5.30d); the invalid element's display (P5.43).
- **Problem:** §4.16 lists P5.32a as still open, but the ledger has it done (run 2026-11-11, 17 mutants). The paragraph also omits the step's later work: P5.32b (restart, 3de64b1b4), P5.32c (the missing tests P5.32a found) and P5.43a (b78c7ee63).
- **Evidence:** Ledger line 138: `| P5.32a | Mutation check of each audit finding's test ... | done |`.
- **Fix:** Update §4.16: P5.32a and P5.32b done, P5.32c open, P5.43a done with P5.43b/c open.
- **Verifier:** Plan line 1258 reads exactly "Still open under this step: a mutation check of each audit finding's test ... (P5.32a); the warnings of §7 (P5.37); the preset and clear release at an edge (P5.30d); the invalid element's display (P5.43)." Ledger line 138 has P5.32a done (17 mutants, 2026-11-11). The paragraph omits P5.32b (3de64b1b4, ledger line 140), P5.32c (todo, line 139) and P5.43a (b78c7ee63, line 159), with P5.43b and P5.43c todo.

### ENGINE-7 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `App/CodeGen/SystemVerilogCodeGen.cpp:67`, commit `d5a3721ba`
- **Quote:** port default powers on Unknown (ElementSimState::reset() and initVectors() seed each output with its port's default), so a feedback gate's status is Unknown at power-on and the generated module starts it at 0 where the engine starts it Unknown.
- **Problem:** The comment (and K23 in plan §3.5) treat the seed as the power-on value. The seed is `highLow(port->status())` (line 768), the live port status at export time. After the circuit has run, a top-level feedback gate's reg starts at whatever level the gate shows then (1 or 0). An IC's internal gates, whose ports pushVisualStatuses never updates, start at 0. So the exported module's start depends on when the export runs, not only on power-on.
- **Evidence:** SystemVerilogCodeGen.cpp:768: `m_stream << "reg " << varName2 << " = " << highLow(port->status()) << ";"`. Simulation::pushVisualStatuses (Simulation.cpp:240-250) sets port statuses from each tick for the top-level `elements` only.
- **Fix:** State in the comment and in K23 that the seed is the live status at export (0 inside ICs). Plan 8's P8.D1 (unseeded loops) removes it; keep K23 pointing there.
- **Verifier:** SystemVerilogCodeGen.cpp:64-73 at 05-semantics says "the generated module starts it at 0 where the engine starts it Unknown". Line 768 seeds with `highLow(port->status())`, the port's live status. Simulation::updatePort (Simulation.cpp:288) is the only simulation writer of OutputPort status, and pushVisualStatuses walks m_sortedElements, the top-level elements. Grepping setStatus( under App/ finds no writer for an IC's internal ports apart from ICLoader at load time. The export emits IC modules from prototypeIC->internalElements() (line 317, 406-415), so their seeds are fixed at load, while a top-level feedback gate's seed is its live level at export. Plan K23 (line 796) also states the seed only as the power-on value. This is a doc inaccuracy; plan 8 owns the behaviour.

### ENGINE-8 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestSequentialLogic.h:38`
- **Quote:** // A flip-flop's kernel history (Element::kernelState()): an edge latches the data of the evaluation before, the
      // power-on history is its descriptor's, and a reset, a save and a restore carry it
      void testDFlipFlopLatchesTheDBeforeTheEdge();
- **Problem:** Both clauses are stale. Since 506c9cda7 a fresh node takes its history from its inputs, not the descriptor. Since f2cee1f5b an edge whose data changed stores Unknown, which is what the test named testDFlipFlopLatchesTheDBeforeTheEdge now asserts (QCOMPARE Unknown at line 683). The descriptors also still call their kernelState "history at power-on" (DFlipFlop.cpp:52-53 `// Its kernel's history at power-on: last clock, last D` with {Inactive, Active}). The fresh rule overwrites those values on the first evaluation, so they only size the history.
- **Evidence:** git show 05-semantics:Tests/Unit/Elements/TestSequentialLogic.cpp lines 661-692. KernelLogic.cpp:179-184 (`if (element.takeKernelFresh()) { ... kept[k++] = inputs.at(source); }`).
- **Fix:** Rename the test (e.g. testDFlipFlopDataChangingAtTheEdgeIsUnknown) and rewrite the header comment. Reword the descriptors' kernelState comments: the size and placeholder of the history, which a fresh node takes from its inputs.
- **Verifier:** Header lines 38-39 are quoted exactly. 506c9cda7 renamed the next two slots but kept the comment, and f2cee1f5b made the test assert Unknown at the changed edge (TestSequentialLogic.cpp:683-684) while keeping its name. runMemory (KernelLogic.cpp:179-184) overwrites every history entry on a fresh node, and DFlipFlop.cpp:52 still says "history at power-on". The finding misses two points. The comment at header lines 30-31 ("the latches keep none") has been stale since 9f168bd01: DLatch.cpp:24-25 has a two-entry history. And the descriptor values are not only a size: Element::restoreSimState (Element.cpp:993) clears the fresh flag unconditionally, and saveSimState does not save it, so a state saved before a node's first evaluation restores the descriptor's placeholder as real history.
- **Corrected fix:** Rename the test and rewrite both header comments (lines 30-31 and 38-39). Reword the descriptors' kernelState comments: a placeholder that a fresh node replaces from its inputs. Either save and restore the fresh flag with the history, or state that a restored never-evaluated node takes the placeholder. Give that its own ledger row with a test that fails.

### HIST-BUILD-11 (confirmed; low; history; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:200`
- **Quote:** 5980e47b4 style(sim): wrap the kernel test's comment to 120 columns
  932c820e2 style(sim): wrap the stable-data test's comment to 120 columns
  25ffe5d09 style(sim): the stable-data test says §2.6 gives the changed-data case, held for the user
  4f30c9d5b style(sim): wrap the huge-length test's comment to 120 columns
- **Problem:** Four style commits each rewrap or reword a comment that the commit just before wrote (ea5562972, 5209d3b26, 5209d3b26, def287113). The rules say such fixes are folded into the commit they fix. 25ffe5d09 is also not style: it changes the comment's meaning. None of the four is in a ledger row.
- **Evidence:** `git show` of each: 5980e47b4 and 932c820e2 only rewrap lines; 4f30c9d5b rewraps the huge-length test's comment from def287113; 25ffe5d09 replaces '(§2.6 leaves it open)' with '§2.6 gives Unknown ... held for the user's ruling'. The CI run list shows each was pushed and built on its own (e16cdf1d6, 36cb1cd88, 35b87b413 and 840e59475 were their pre-rewrite hashes).
- **Fix:** Fold each into the commit whose comment it fixes (ea5562972, 5209d3b26, def287113) by autosquash. If 25ffe5d09's content stays, fold it into 5209d3b26 too, or drop it in favour of the corrected comment in HIST-BUILD-12.
- **Verifier:** The four commits are as described. 5980e47b4 rewraps the comment that ea5562972 wrote. 932c820e2 rewraps, and 25ffe5d09 rewrites, 5209d3b26's comment, and 25ffe5d09's change of meaning is not style. 4f30c9d5b rewraps def287113's comment, in TestReferenceNetlist.cpp, not TestReferenceKernels.cpp. None of the four hashes appears in the ledger. `gh run list` shows Build and Sanitizers runs for e16cdf1d6, 36cb1cd88, 35b87b413 and 840e59475, carrying these subjects.
- **Corrected fix:** Fold each into the commit whose comment it fixes, and replace 25ffe5d09's text with the corrected comment of HIST-BUILD-12.

### HIST-BUILD-12 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:201`
- **Quote:** // Data is held at one level for a whole run, so no data change falls in an edge's round. There §2.6 gives Unknown
      // where the old and new data differ, and master samples the previous step instead: that case is held for the user's
      // ruling.
- **Problem:** The comment is stale and states history. Ruling 3 was decided on 2026-11-03 (P5.30). The reference implements it (ac0550c26), and so does the engine this test drives through makeMasterTraceEngine (f2cee1f5b). So 'master samples the previous step instead' and 'held for the user's ruling' are both false at the tip.
- **Evidence:** Ledger P5.30 (line 118): 'Decided 2026-11-03 (the user's choice A). Done for the flip-flops ... runMemory makes the sampled history Unknown'. f2cee1f5b's body: 'flip-flops store Unknown where data changes in the edge's round'. The test calls `makeMasterTraceEngine(workspace->scene())`, which steps the branch's engine.
- **Fix:** State the live constraint: stable data keeps every rise away from ruling 3's case, which testChangingDataIsUnknownWhereItDiffers covers. Fold into 5209d3b26 together with HIST-BUILD-11.
- **Verifier:** The tip's TestReferenceKernels.cpp:200-203 reads exactly: 'There §2.6 gives Unknown where the old and new data differ, and master samples the previous step instead: that case is held for the user's ruling.' Ledger P5.30 (line 118) records the ruling as decided 2026-11-03 and done for flip-flops in f2cee1f5b. The test drives the branch's engine (makeMasterTraceEngine at line 222), and testChangingDataIsUnknownWhereItDiffers exists at line 271. So both clauses are false at the tip, and the comment states history.
- **Corrected fix:** State the live constraint: stable data keeps every rise away from ruling 3's case, which testChangingDataIsUnknownWhereItDiffers covers. Fold into 5209d3b26 together with HIST-BUILD-11.

### HIST-BUILD-14 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:153`
- **Quote:** | P5.42 | ... | done | `cf0938d5a`, `779db7659`, `71b44c626`, `917cdde1e` | ...
- **Problem:** Six code commits are in no row's Commits column, against 'every code commit is listed in its row': e92bdf420 (the reader's bounded inflate, P5.4), 5209d3b26 (the stable-data master check, P5.5), 30dec0101 (the adversarial fixes), def287113 (the huge-length test), ac0550c26 (the reference's ruling-3 D flip-flop, P5.5/P5.30) and bab15ac4c (the counters' snapshot goldens, P5.42). The four style commits are missing too, unless they are folded.
- **Evidence:** For each code commit's hash, awk over column 4 of rows 45-162 of the ledger at 05-semantics finds no row for e92bdf420, 5209d3b26, 30dec0101, def287113, ac0550c26 and bab15ac4c (30dec0101 and bab15ac4c are named only in log lines).
- **Fix:** Add the hashes to P5.4 (e92bdf420, 30dec0101, def287113), P5.5 (5209d3b26, ac0550c26) and P5.42 (bab15ac4c). After the folds of HIST-BUILD-10/11, re-map them.
- **Verifier:** I checked every non-docs commit of 04-ics-and-format..05-semantics against the Commits column of the item rows (ledger lines 40-162). e92bdf420, 5209d3b26, 30dec0101, def287113, ac0550c26 and bab15ac4c are in no row's Commits column, and neither are the four style commits. 30dec0101 and bab15ac4c appear only in log lines and in P5.32's notes. ac0550c26 appears only in the validation table (line 172), and e92bdf420, 5209d3b26 and def287113 appear nowhere in the ledger.
- **Corrected fix:** Add e92bdf420, 30dec0101 and def287113 to P5.4; 5209d3b26 and ac0550c26 to P5.5 (ac0550c26 is also P5.30's reference side); and bab15ac4c to P5.42. Re-map them after the folds of HIST-BUILD-10 and HIST-BUILD-11.

### HIST-BUILD-15 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:11`
- **Quote:** **Branch:** `05-semantics`, from `04-ics-and-format` at `36433e9da` (plan 4's final record), 74 commits above it. The
  earlier base `85c69ada8` is no longer an ancestor
- **Problem:** The header's base and count are wrong after the 2026-12-10 restack. The branch sits on 0dc09d998 (04-ics-and-format's tip), and there are 116 commits above it. Log line 233 says '`36433e9da`, now not an ancestor', but 36433e9da is an ancestor: it is 0dc09d998's parent.
- **Evidence:** `git merge-base 04-ics-and-format 05-semantics` gives 0dc09d998. `git rev-list --count 04-ics-and-format..05-semantics` gives 116. `git merge-base --is-ancestor 36433e9da 05-semantics` succeeds. `git log --oneline 36433e9da..04-ics-and-format` lists only 0dc09d998.
- **Fix:** Change the header to 'from `04-ics-and-format` at `0dc09d998`, N commits above it', and log line 233 to name the base as it now stands.
- **Verifier:** `git merge-base 04-ics-and-format 05-semantics` gives 0dc09d998. `git rev-list --count` now gives 117, one more since 585e57705. `git merge-base --is-ancestor 36433e9da 05-semantics` succeeds, and `git log 36433e9da..04-ics-and-format` lists only 0dc09d998. The header (line 11) still says '36433e9da ... 74 commits above it', and log line 233 says '36433e9da, now not an ancestor', which is false.
- **Corrected fix:** Change the header to 'from 04-ics-and-format at 0dc09d998, N commits above it', and log line 233 to the base as it stands.

### HIST-BUILD-16 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:445`
- **Quote:** every hash cited re-mapped in every commit and message, this branch's own included.
- **Problem:** The restack record says every hash in every message was re-mapped. Four commit subjects still cite pre-rewrite hashes that are not on the branch. 220ba6c68 says 'at f15823fec' (now c8aafbd96), 91e656cdb 'at e3ceecc21' (now 0748aa513), 2462579cc 'at 0a3537f41' (now 2ef01bb17) and 790ad24b0 'at 0c03a948c' (now 30dec0101).
- **Evidence:** `git merge-base --is-ancestor <h> 05-semantics` fails for f15823fec, e3ceecc21, 0a3537f41 and 0c03a948c. `git log -1 --format=%s` on each shows the subject of its rewritten twin (for example e3ceecc21: 'test(sim): the reference's gate kernels equal master on levels, ...', which is 0748aa513 on the branch).
- **Fix:** Re-map the four subjects in the next history rewrite (for example with a msg-filter in filter-branch), or correct the restack record so it no longer claims the messages were re-mapped.
- **Verifier:** The subjects of 220ba6c68, 91e656cdb, 2462579cc and 790ad24b0 cite f15823fec, e3ceecc21, 0a3537f41 and 0c03a948c. None of those four is an ancestor of 05-semantics, and each object's subject is that of its rewritten twin (c8aafbd96, 0748aa513, 2ef01bb17, 30dec0101). Ledger line 446 claims 'every hash cited re-mapped in every commit and message'.
- **Corrected fix:** Re-map the four subjects in the next history rewrite (a msg-filter), or correct the restack record's claim.

### HIST-BUILD-17 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:160`
- **Quote:** | P5.43b | P5.43a's "Left" list predates P5.31a, which now states §2.16, so the spec part is done. Left: the LED's `shownSlot()`, the segment presenter and the sound outputs' pictures, each with a test at Unknown and Error, shown to fail with the Active-only reading put back | todo |
- **Problem:** This todo row repeats work b78c7ee63 has already done. That commit changed Led.cpp's shownSlot (slot 18 or the off slot for a non-level input), the segment presenter (PicturePresenters.cpp), and AudioBox and Buzzer, with tests in TestLED, TestDisplays, TestBuzzer and TestAudioBox. P5.43a, done at b78c7ee63, says the Active-only slot mutant was re-run and fails 8 of TestLED's rows. The row was added afterwards (7e195c2b7 comes after b78c7ee63). Its premise that P5.43a's row 'is cut off mid-sentence' is also wrong: the row ends '...no trace golden moves; rendering goldens showing an LED at Unknown do', and b78c7ee63 did move the BodySnapshot goldens.
- **Evidence:** `git show b78c7ee63 -- App/Element/GraphicElements/Led.cpp` shows `return (element.inputSize() == 1) ? 2 * ElementColour::indexOf(...) : 18;` for a non-level input. TestLed.h adds testUnknownAndErrorShowApartFromLevels and testAMultiInputLedShowsACodeOnlyOfLevels. Its stat shows Buzzer.cpp, AudioBox.cpp, PicturePresenters.cpp, TestDisplays, TestBuzzer and TestAudioBox. Order: b78c7ee63 is commit 83 and 7e195c2b7 commit 104 of the range.
- **Fix:** Mark P5.43b dropped, as a duplicate of the work done at b78c7ee63, with a log line. If a gap remains (for example custom pictures on slot 18, which is P5.43c), name it in its own row.
- **Verifier:** 7e195c2b7 (commit 104) added P5.43b after b78c7ee63 (commit 83). b78c7ee63 changes Led.cpp shownSlot (a non-level input gives the colour's off slot, or slot 18), PicturePresenters.cpp, AudioBox.cpp and Buzzer.cpp, with tests in TestLed, TestDisplays, TestBuzzer and TestAudioBox. P5.43a's row records mutants: no mark, mark undrawn, mark out of the key, and the Active-only slot (8 TestLED rows fail). The 'no mark' mutant is the Active-only reading for the segment and sound pictures. P5.43a's row ends 'rendering goldens showing an LED at Unknown do', which is complete, so it is not cut off. Its 'Left:' sentence is stale text kept from before the work, and that is what misled P5.43b.
- **Corrected fix:** Mark P5.43b dropped as a duplicate of b78c7ee63, with a log line, and delete the stale 'Left: ...' sentence from P5.43a's row. Remaining gaps (the slot-18 custom picture, i386 atlases) stay in P5.43c.

### HIST-BUILD-18 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:313`
- **Quote:** 0); the unit expectations follow the rule. Trace and pixel goldens for the 13 circuits regenerated.
- **Problem:** cf0938d5a regenerates 13 trace goldens and no pixel golden, so 'and pixel' is wrong. P5.32a's note ('F5 (... 13 trace goldens)') counts it correctly.
- **Evidence:** `git show --stat cf0938d5a` lists 13 files under Tests/Integration/SimulationTraceSnapshot/Components/ and no .png (the WirePixelSnapshot PNGs moved in 506c9cda7).
- **Fix:** Change the log line to 'Trace goldens for the 13 circuits regenerated'.
- **Verifier:** `git show --stat cf0938d5a` lists 13 files under SimulationTraceSnapshot/Components and no .png. The 5 clocked pixel PNGs moved in 506c9cda7. Ledger line 313 says 'Trace and pixel goldens for the 13 circuits regenerated'.
- **Corrected fix:** Change it to 'Trace goldens for the 13 circuits regenerated'.

### HIST-BUILD-19 (confirmed; low; doc; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:14`
- **Quote:** **Open decisions (for the user):**

  1. P5.6b: a zero-delay loop's event (plan §3.8, K25).
- **Problem:** The ledger's list of open decisions names only P5.6b. Its rows and log name other decisions open for the user: P5.6e ('an open decision', log of 2026-12-10), P5.4f ('Open decision for the user'), P5.42d ('The user's decision'), and the rulings packages A to D that P5.4d, P5.4h, P5.6c, P5.6d, P5.6f, P5.8c and P5.42d wait on. The 2026-11-11 log line 'No open decisions remain' is followed by entries that open new ones, and the header was not updated.
- **Evidence:** Ledger rows P5.4f (line 64), P5.6e (line 77), P5.42d (line 157) and P5.6f (line 78: 'One ruling (package A) before any of P5.6d, P5.7c, P5.13a, T8 or item 5 is built'). Log 2026-12-10: 'New row P5.6e, an open decision'.
- **Fix:** List every open decision in the header with its row: P5.6b, P5.6e, P5.4f, P5.42d and packages A to D, naming the rows each one blocks.
- **Verifier:** The header (lines 14-20) lists only P5.6b. The rows name further decisions for the user: P5.4f (line 64, 'Open decision for the user'), P5.6e (line 77; log line 436, 'New row P5.6e, an open decision') and P5.42d (line 157, 'The user's decision'). P5.6f (line 78) and P5.8c (line 90) wait on rulings packages A and B (ANALYSIS_05, log line 442). Log line 401 says 'No open decisions remain', but later entries open new ones.
- **Corrected fix:** List every open decision in the header with its row: P5.6b, P5.6e, P5.4f, P5.42d and packages A to D, each naming the rows it blocks.

### HIST-BUILD-20 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:137`
- **Quote:** 22b799047 status folds: ...
  506c9cda7 kernels read both ways: ...
  cf0938d5a combinational outputs start Unknown ...
  d5a3721ba comments: outputs power on ...
  3de64b1b4 a restart starts each kernel afresh ...
  b78c7ee63 outputs show Unknown and Error by a mark (P5.43a)
- **Problem:** Sixteen of plan 5's code commits break the repository's conventional-commit subject form ('type(scope): ...'), which the earlier branches follow almost without exception. They are 22b799047, 506c9cda7, cf0938d5a, 45bbe1b2a, 8329317e6, 779db7659, 71b44c626, 917cdde1e, bab15ac4c, e21fed04f, f2cee1f5b, 819c68eb1, 9f168bd01, d5a3721ba, 3de64b1b4 and b78c7ee63. Most have no type at all; 'status folds:', 'kernels read both ways:' and 'comments:' put a phrase where the type goes. Plan 5's own earlier commits use test(sim), fix(sim) and docs(sim).
- **Evidence:** `git log --format=%s master~300..04-ics-and-format`: 384 docs, 278 test, 129 fix, 53 refactor, 22 ci, 11 feat, 8 perf, 6 build. Only 7 subjects lack a type (3 'Update translation sources', 2 Revert, 2 throwaway). `git log --format='%h %s' --reverse 04-ics-and-format..05-semantics`, items 52 to 73 and 81 to 83.
- **Fix:** When the folds of HIST-BUILD-10 rewrite these commits, give each a conventional type and scope, for example fix(sim)/feat(sim) for the engine changes, test(...) for the fixture and harness changes, and test(goldens) for the regenerations, folded where HIST-BUILD-10 says.
- **Verifier:** The convention is documented, so this is not a style preference: DEVELOPER_GUIDE.md:1944 says 'The project uses **Conventional Commits**' (feat:, fix:, test:, docs:, ...), and CONTRIBUTING.md:198 says the same. The 16 listed commits (22b799047 through b78c7ee63) have subjects with no type, or a phrase in its place ('status folds:', 'kernels read both ways:', 'comments:'). Earlier history follows the form: 384 docs, 278 test and 129 fix subjects, against 3 translation-bot subjects.
- **Corrected fix:** Give each a conventional type and scope when the HIST-BUILD-10 folds rewrite them: fix(sim) or feat(sim) for engine changes, test(...) for fixtures and harnesses, test(goldens) for regenerations, and so on.

### KERNELS-8 (confirmed; low; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.h:13`
- **Quote:** \brief Whether \a a is at most \a b in the flat order of §2.1: Unknown is below every value, and the two levels and
   * Error are unordered among themselves.
- **Problem:** The reference's flat order makes Error a fourth top value, unordered with the levels (ReferenceKernels.cpp:180-183, 'a == b || a == Unknown'). §2.1 and DG:962-965 make Error an Unknown with a tag, which 'changes no order'. So Error is below the levels and equivalent in order to Unknown. As a result, testRuleIsMonotoneInTheFlatOrder and testMemoryIsMonotoneOffTheKeptClock never check a vector in which an Error is raised to a level, and every gate output on a vector of levels and Errors only (no plain Unknown) is unconstrained by the sweep. Example: a mutant giving NOR(E,E) = Inactive passes both the sweep and testNonLevelsReadBothWays, which checks NOR(0,E) only. Under the spec's order it fails against NOR(0,0) = Active.
- **Evidence:** model.py check_order: in the spec's order (E counted as U), And2 has 51 covering pairs that atMostInFlatOrder skips, as does Xor2, and Not1 has 3. The rule has 0 failures in the spec's order, so the correct order costs nothing.
- **Fix:** Define atMostInFlatOrder as the spec states it: compare values with the tag aside (Error as Unknown), and check the tag separately (P5.5a). Rerun the sweep and break it once with the NOR(E,E) mutant.
- **Verifier:** ReferenceKernels.cpp:180-183 'return (a == b) || (a == Status::Unknown);' and the header :13-14 quoted exactly. DG:962-965 puts Unknown below the levels and says 'A tag changes no order', so Error ranks as Unknown. The reference's order treats Error as an incomparable top value. Model: under the spec's order (any non-level below everything, E and U mutually below), the current order skips 51 covering pairs for And2, Xor2 and Nor2 and 3 for Not1. The rule has 0 failures under the spec's order. A NOR(E,E)=Inactive mutant is compared only with (E,E) itself under the current order. testNonLevelsReadBothWays checks only NOR(0,E) (:140), so the mutant passes. Under the spec's order it fails against NOR(0,0)=Active.

### KERNELS-9 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:200`
- **Quote:** There §2.6 gives Unknown
      // where the old and new data differ, and master samples the previous step instead: that case is held for the user's
      // ruling.
- **Problem:** This comment is stale. Ruling 3 was decided on 2026-11-03 (P5.30, P5.D25), and the engine has stored Unknown there since f2cee1f5b, so 'master samples the previous step' and 'held for the user's ruling' are both false. DEVELOPER_GUIDE.md:903-907 is stale in the same way: it says ReferenceKernels holds 'the gates, the D flip-flop and the D latch' and that the reference's 'rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet'. All six memory kinds landed in b6ccdde61 (P5.6 done), and P5.7/P5.8 are done.
- **Evidence:** git show 05-semantics:Tests/Unit/Simulation/TestReferenceKernels.cpp lines 200-202; git show 05-semantics:DEVELOPER_GUIDE.md lines 903-907; ledger rows P5.6 (done, 'memory kernels for all six kinds in ReferenceKernels'), P5.7 and P5.8 (log 2026-11-11), P5.30 (decided 2026-11-03).
- **Fix:** Reword the test comment as a live constraint: data is held steady so that no data change falls in an edge's round, which testDataChangeAtEdgeReadsUnknown covers. Bring the guide's status paragraph up to the reference as built, in the commit that touches the spec next (P5.31a).
- **Verifier:** TestReferenceKernels.cpp:200-202 says 'master samples the previous step instead: that case is held for the user's ruling'. Ruling 3 was decided 2026-11-03 (ledger P5.30), and f2cee1f5b (commit #70) made the engine store Unknown, so the comment is false. DG:903-907 says ReferenceKernels holds 'the gates, the D flip-flop and the D latch' and that the reference's 'rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet'. That paragraph was last written in f753b0194 (commit #77). b6ccdde61 (#87, all six memory kinds, P5.6), ebb2393f5/23b8ff48c (#94/#98, P5.7) and 9bb46b6fc (#99, P5.8) came later, so P5.31a's 'its intro says what the reference has built' has gone stale. No open row records it (P5.19a covers the validation table, not the guide).

### KERNELS-10 (confirmed; low; test; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.cpp:225`
- **Quote:** 5373b7286 test(sim): the reference reads a disagreement Unknown only where an Unknown input decides it, as §2.3 says
- **Problem:** 5373b7286 changed referenceGate's tag rule from 'Unknown if any input is Unknown' to 'Unknown only if an Unknown input decides'. On every gate vector the two rules give identical results: when a gate's readings disagree, every open input decides it. So no gate test can tell the old rule from the new, and the commit added no test. The ledger's P5.5 lists 'the rule's disagreement reads Unknown only where an Unknown input decides it' as Done, but that check has never failed. The distinction first matters for Mux, Demux, truth tables and memory (an Unknown on an unselected input), which have no tag test (P5.5a, todo).
- **Evidence:** oldnew.py over all 8,164 gate vectors (seven gates, 1 to 5 inputs, four values): 0 differences between the old rule (0748aa513) and the new one (5373b7286). git show 5373b7286 --stat touches ReferenceKernels.{h,cpp} only.
- **Fix:** Fold the claim into P5.5a: a case where an Unknown is present but does not decide, e.g. a Mux with select 0, In0 Error, In1 Unknown, gives Error. Break the rule once and show it fails, then record the result in P5.5's row.
- **Verifier:** git show 5373b7286 --stat touches only Tests/Common/ReferenceKernels.{h,cpp}, with no test. Its diff replaces 'anyUnknown ? Unknown : Error' with 'Unknown only if an Unknown input decides'. My model compares the old and new rules over every gate vector (AND/OR/NAND/NOR/XOR/XNOR, 1-5 inputs, plus NOT; 8,188 vectors) and finds 0 differences. Where a gate's readings disagree, every open input decides: for AND/OR every other input sits at the non-dominating level, and parity is always decided. The existing distinguishing-looking check And(U,E)=U (:138) is the same under both rules. So P5.5's 'Done: the rule's disagreement reads Unknown only where an Unknown input decides it' has never failed. The suggested Mux case (select 0, In0 Error, In1 Unknown -> Error; the old rule gives Unknown) does tell them apart.

### KERNELS-11 (confirmed; low; history; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:60`
- **Quote:** 5980e47b4 style(sim): wrap the kernel test's comment to 120 columns; 932c820e2 style(sim): wrap the stable-data test's comment to 120 columns; 25ffe5d09 style(sim): the stable-data test says §2.6 gives the changed-data case, held for the user
- **Problem:** These are three cleanup commits that only rewrap or reword comments in a test the preceding commits added (ea5562972, 5209d3b26). Under the project's commit hygiene (self-contained commits, no cleanup commits; fixups folded) they belong folded into their parents. 25ffe5d09 is also not a style change: it changes the comment's claim from '§2.6 leaves it open' to '§2.6 gives Unknown ... held for the user', and that claim is itself stale (KERNELS-9).
- **Evidence:** git show 5980e47b4 / 932c820e2 / 25ffe5d09: each changes 2-4 comment lines of Tests/Unit/Simulation/TestReferenceKernels.cpp only; git log --oneline 04-ics-and-format..05-semantics -- Tests/Unit/Simulation/TestReferenceKernels.cpp lists them directly after ea5562972 and 5209d3b26.
- **Fix:** Fold 5980e47b4 into ea5562972, and fold 932c820e2 and 25ffe5d09 into 5209d3b26, with the comment as KERNELS-9 rewords it. Re-map the ledger's hashes afterwards.
- **Verifier:** git show confirms all three. 5980e47b4 rewraps 2 comment lines of the test that ea5562972 added (its direct predecessor in the branch order: #22, #23). 932c820e2 rewraps 3 lines and 25ffe5d09 rewrites 4 lines of 5209d3b26's comment (#26, #28, #29), with only comment lines in Tests/Unit/Simulation/TestReferenceKernels.cpp changed. Under the project's commit hygiene (no cleanup commits; fold fixups unasked) they belong in their parents. 25ffe5d09 changes the claim ('§2.6 leaves it open' becomes '§2.6 gives Unknown ... held for the user's ruling'), so it is not a style commit, and its claim is now stale (KERNELS-9). After the fold, the ledger hashes that cite them must be re-mapped. The ledger's P5.5 cites ea5562972, and the fold rewrites every later hash on the branch.

### LEDGER-7 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:446`
- **Quote:** every hash cited re-mapped in every commit and message, this branch's own included.
- **Problem:** The re-map claim is false, and it left nonsense in the log. Four commit subjects on the branch still cite pre-rewrite hashes that are not on 05-semantics: 91e656cdb 'at e3ceecc21' (should be 0748aa513), 2462579cc 'at 0a3537f41' (2ef01bb17), 790ad24b0 'at 0c03a948c' (30dec0101), 220ba6c68 'at f15823fec' (c8aafbd96). Log line 237 reads 'P5.1 done (`a0e88719a`, cut from `a0e88719a` on the rebase)', a self-citation the re-map produced. The log's dated lines are also out of order: the two 2026-10-21 entries (lines 240-243) follow 2026-11-03 entries.
- **Evidence:** git log --format='%h %s' 04-ics-and-format..05-semantics | grep -oE '[0-9a-f]{9}' | ancestry check → e3ceecc21, 0a3537f41, 0c03a948c, f15823fec OFF, each with the same subject as its on-branch copy; a date-order scan of the log finds '2026-10-21 after 2026-11-03' at line 240.
- **Fix:** Reword those four subjects with the current hashes on the next rewrite. Restore log line 237's original hash (the earlier copy). Move the 2026-10-21 entries to the head of the log.
- **Verifier:** The subjects of 91e656cdb, 2462579cc, 790ad24b0 and 220ba6c68 cite e3ceecc21, 0a3537f41, 0c03a948c and f15823fec. All four exist but are not ancestors of 05-semantics, and their subjects match the on-branch copies. Ledger:237 reads 'P5.1 done (`a0e88719a`, cut from `a0e88719a` on the rebase)'. The two 2026-10-21 entries (lines 240-243) follow 2026-11-03 entries. So the claim at ledger:446, 'every hash cited re-mapped in every commit and message', is false for those subjects.

### LEDGER-11 (confirmed; low; plan; both work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1598`
- **Quote:** the narrow fix (P5.D29) is chosen and gated by N7
- **Problem:** The plan's later sections still say things the done rows have made false. §8 (1598) and §9 (1615-1616: 'the narrow fix (P5.D29) takes part of it onto this branch') say the narrow fix is chosen and coming, though P5.D29 was superseded by P5.D30 (plan:1498) and P5.30b1 was dropped. §4.16 (1258) lists P5.32a as 'Still open', though it is done. §7 (1587-1588) says the review's defects, P5.32b among them, 'have proposed fixes there, none built', though P5.32b is done (3de64b1b4). The hand-off to plan 6 in §9 therefore tells plan 6 that part of the loop timing lands on this branch, which it no longer does.
- **Evidence:** plan.md lines 1258, 1587-1588, 1598, 1615-1616 against plan:1494-1498 ('Superseded on 2026-11-09 by P5.D30') and ledger rows P5.30b1 (dropped), P5.32a (done), P5.32b (done, `3de64b1b4`).
- **Fix:** Update §4.16, §7, §8 and §9: the narrow fix is dropped, the engine fix is P5.30b6, derived from the reference; P5.32a and P5.32b are done.
- **Verifier:** Each quote is exact. plan:1258 lists P5.32a as 'Still open', but its row is done. plan:1587-1588 says the review's defects, P5.32b among them, have 'proposed fixes there, none built', but P5.32b is done (3de64b1b4). plan:1598 says 'the narrow fix (P5.D29) is chosen and gated by N7'. plan:1615-1616 says 'the narrow fix (P5.D29) takes part of it onto this branch'. Yet plan:1498 says P5.D29 was 'Superseded on 2026-11-09 by P5.D30', and P5.30b1 is dropped (ledger:121).

### LEDGER-12 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:126`
- **Quote:** | P5.30b6 | The engine fix for the stack's loop timing, derived from and checked against the reference's rounds and loops (P5.D30); the 26 goldens N7 moved and P5.30c's six classified against the reference | blocked | | On P5.6 and P5.7.
- **Problem:** Two rows no longer match the work. P5.30b6 is 'blocked on P5.6 and P5.7', but both are done (2026-11-11), so the stated block is stale; the real blockers are P5.6b and packages A to D (review order of work, step 11). P5.30b2, 'Validate the narrow fix against the stack's generate test', is still todo, but the fix it validates was dropped (P5.30b1, P5.D30). It cannot run as written, and its remaining clause ('the other 26 goldens are classified against the reference') repeats P5.30b6.
- **Evidence:** ledger lines 72 and 80 (P5.6, P5.7 done), 121 (P5.30b1 dropped), 122 (P5.30b2 todo), 126; REVIEW_05:568-588.
- **Fix:** Re-state P5.30b6's block as P5.6b plus rulings A-D. Close P5.30b2 (dropped with P5.30b1, by P5.D30), leaving the classification to P5.30b6.
- **Verifier:** P5.30b6 (ledger:126) is 'blocked ... On P5.6 and P5.7', but both are done (ledger:72, 80). P5.30b2 (ledger:122) is todo: 'Validate the narrow fix', a fix dropped with P5.30b1 by P5.D30. Its probe (N7) already ran and refuted it, and its last clause defers to P5.30b6. The fix's list of blockers is incomplete. REVIEW_05:568-588 and ANALYSIS_05's order of work (step 10, 'P5.30b6, plan 6: engine conformance') also put P5.30b6 after the probes, the reader work, the oracles P5.9/P5.13 and the semantic core, and raise whether it moves to plan 6.
- **Corrected fix:** Restate P5.30b6's block as rulings A-D (P5.6b, P5.6e and P5.6f included) and the order of work's steps 2-10 (the oracles and the semantic core), and record whether it stays in plan 5 or goes to plan 6. Close P5.30b2 as dropped with P5.30b1 (P5.D30), its N7 result kept as evidence and its golden classification left to P5.30b6.

### LEDGER-15 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:43`
- **Quote:** Each row's notes say how its check is shown to fail
- **Problem:** The ledger has no row for the rendering baseline or for the release-notes draft. PLAN_rules §3 requires the rendering baseline at every plan's end, recorded in RENDERING_BASELINE.md 'a row in the plan's ledger'. Plans 3 and 4 have that row (P3.27, P4.15); plan 5 has none, though b78c7ee63 changes rendering (AppearanceKey 64 bits, marks). RELEASE_NOTES.md keeps 'a section per plan, each item naming its ledger row' and has none for plan 5, though user-visible changes are done (P5.43a's marks, P5.40's Unknown power-on, ruling 3 for flip-flops and latches, P5.32b's restart). Plan §8 (1595-1596) names 'the release notes' as the mitigation.
- **Evidence:** grep -i 'baseline\|release note' in the ledger finds only the validation table's 'baseline run'; RELEASE_NOTES.md headings stop at '## Plan 4'; RENDERING_BASELINE.md rows stop at plan 3; LEDGER_04 line 36 (P4.15), LEDGER_03 line 97 (P3.27).
- **Fix:** Add a rendering-baseline row (todo, at the plan's end) and a release-notes row, with a plan 5 section drafting the user-visible changes already landed.
- **Verifier:** grep finds no rendering-baseline or release-notes row in LEDGER_05 (the only 'baseline' is the validation table's 'baseline run'). PLAN_rules:140-141 requires the rendering baseline at every plan's end, recorded in RENDERING_BASELINE.md, 'a row in the plan's ledger'. Plan 4 has P4.15. .claude/RELEASE_NOTES.md keeps 'a section per plan', with sections for plans 2 and 4 and none for plan 5, and no commit in 04..05 touches it. User-visible changes have landed (b78c7ee63's marks, cf0938d5a's Unknown power-on, f2cee1f5b's edge rule, 3de64b1b4's restart). Plan §8:1595-1596 names 'the release notes' as a mitigation.

### LEDGER-18 (confirmed; low; history; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:255`
- **Quote:** Peer review of slice 1 (`4bd5ca7a1`): two low notes accepted (a lifetime comment on
    `makeMasterTraceEngine`; the one-byte wording in DEVELOPER_GUIDE 'Values and Time'), to fold into `a0e88719a` and
    `b11a50884` before the slice-2 push.
- **Problem:** The accepted lifetime-comment fold was never made, and no row tracks it. TraceEngine.h at tip documents makeMasterTraceEngine with no word on the scene's lifetime against the returned engine. TraceEngine.{h,cpp} has had only one commit on the branch (a0e88719a), so nothing folded into it later.
- **Evidence:** git log 04-ics-and-format..05-semantics -- Tests/Common/TraceEngine.h Tests/Common/TraceEngine.cpp → a0e88719a only; git show 05-semantics:Tests/Common/TraceEngine.h lines 36-38 (no lifetime statement).
- **Fix:** Fold the lifetime comment into a0e88719a, or give the accepted note a row.
- **Verifier:** Ledger:255-257 records the accepted note to fold 'a lifetime comment on `makeMasterTraceEngine`' into a0e88719a. TraceEngine.{h,cpp} have one commit on the branch, a0e88719a. The header's doc for makeMasterTraceEngine (TraceEngine.h:36-38) and TraceEngine.cpp say nothing on the scene's lifetime against the engine (MasterTraceEngine keeps scene->simulation()). No row tracks the note.

### LEDGER-20 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `CLAUDE.md:255`
- **Quote:** - **Update Order**: Priority-based topological sorting prevents race conditions
- **Problem:** CLAUDE.md contradicts itself and the engine at tip. Line 253 (9c335aa42) says a data change inside an edge's round reads Unknown, and since f2cee1f5b and 9f168bd01 the engine reports such races as Unknown rather than preventing them by order. Yet lines 255 and 299 ('Race condition prevention via priority-based update ordering') still claim ordering prevents races. P5.31b covers only the strict/permissive input path and the 'four states' wording.
- **Evidence:** git show 05-semantics:CLAUDE.md lines 253, 255, 299; ledger P5.31b (line 136).
- **Fix:** Extend P5.31b (or add a row) to correct lines 255 and 299 to the edge-round rule.
- **Verifier:** At 05-semantics, CLAUDE.md:254 (not 253) says 'a data change inside an edge's round reads Unknown (a setup violation)'. CLAUDE.md:255 says 'Priority-based topological sorting prevents race conditions' and :299 'Race condition prevention via priority-based update ordering'. Those contradict :254 and the guide's own statement that a raced latch 'takes the value its sweep order picks' (DEVELOPER_GUIDE.md:912). P5.31b (ledger:136) covers only the strict/permissive input path and 'four states'.
- **Corrected fix:** Extend P5.31b: lines 255 and 299 say that ordering fixes evaluation order for acyclic logic, while races (a data change in an edge's round, a raced loop) read Unknown by the spec. Cite CLAUDE.md:254, not 253.

### OPEN-10 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:265`
- **Quote:** The rule that a clock taken from a level to Unknown by one cause holds stays for an Unknown that is no level.
- **Problem:** §2.10 says a clock taken from any level to Unknown by one cause holds. §2.0 and P5.30e say a clock going from 0 to Unknown is a possible rise: K2, with clock 0 then Unknown, is spec Unknown. Only Active to Unknown holds (§2.3: "one cause taking a clock from Active to Unknown makes no edge, since no reading of it rises"). REVIEW (e) also says the Active case is "the one place the rule changes anything". The guide's copy (DEVELOPER_GUIDE.md:1094-1095) carries the same overreach, so a reader of §2.10 alone gets 0 to Unknown wrong.
- **Evidence:** PLAN §2.0 line 107-110 ("an edge that is only possible"); §3.5 K2 (line 738); §2.3 lines 161-165; REVIEW_05_reference_rounds.md:326-327. DEVELOPER_GUIDE.md at 05-semantics:1093-1095. The engine reads 0 to Unknown both ways (KernelLogic.cpp runMemory and readBothWays), as does TestStatusOps:735-741 (clock 0 to Unknown makes Q Unknown).
- **Fix:** In §2.10 and the guide, write "a clock taken from Active to Unknown by one cause holds" (or cite §2.3), so the possible rise from 0 stays as §2.0 states it.
- **Verifier:** §2.10 (plan:265-267) says "The rule that a clock taken from a level to Unknown by one cause holds". DEVELOPER_GUIDE.md:1094-1095 at 05-semantics says the same. Other places in the spec make 0 to Unknown a possible rise. §2.0 (plan:107-110) says "a flip-flop samples in each reading in which its clock rises ... an edge that is only possible". K2 (plan:738) gives clock 0 then Unknown as spec Unknown. §2.3 (plan:165) restricts the hold to "from Active to Unknown". REVIEW (e) (326-327) says the same. Both the engine (KernelLogic runMemory) and TestStatusOps.cpp:741-744 read 0 to Unknown both ways.

### OPEN-12 (confirmed; low; history; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:431`
- **Quote:** P5.28a and P5.36a are stale: their spec parts are done by P5.31a, and their reference tests exist (P5.6a),
    so they close with P5.6a.
- **Problem:** This is wrong for P5.36a. Its remaining work is "a test of the out-of-domain case for the mux, demux and SR and JK flip-flops, broken once", a tag test: an Error select or an Error S decides between a level and the out-of-domain Unknown and gives Error. P5.6a's four tests do not cover it, and no such test exists in the reference or the app. testMemoryOutOfDomainRowsAreUnknown checks values only, with level inputs. Closing P5.36a with P5.6a, which itself waits on the P5.6b ruling, would drop the test R5 says is due.
- **Evidence:** `git grep -n -i -E 'out.of.domain|outOfDomain' 05-semantics -- Tests` finds only TestReferenceKernels::testMemoryOutOfDomainRowsAreUnknown (lines 242-268, all-level inputs, no Error) and comments. PLAN §3.6 R5 (line 821): "no test pins the out-of-domain case ... A test is due (P5.36a)".
- **Fix:** Leave P5.36a open on its own test, or merge it explicitly into P5.32c, which overlaps it. Close P5.28a on its own evidence, not through P5.6a.
- **Verifier:** The ledger log at 429-431 says P5.28a and P5.36a "close with P5.6a". P5.36a's row (line 145) has "Left: a test of the out-of-domain case for the mux, demux and SR and JK flip-flops, broken once". P5.6a's four tests (line 73) cover none of these. A grep of Tests for out-of-domain finds only TestReferenceKernels::testMemoryOutOfDomainRowsAreUnknown (lines 242-268). It uses level inputs only and checks no Error tag. TestElementLogic.cpp:591 also uses levels only. R5 (plan:821) says "A test is due (P5.36a)". P5.32c (line 139) overlaps it.

### OPEN-13 (confirmed; low; reference; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:63`
- **Quote:** The random circuits put truth tables in their building blocks (`RandomCircuit.cpp:389`).
- **Problem:** The claim is false, and it is repeated in REVIEW "Two new findings" (line 233). Line 389 is a top-level truth table; none of the eight building blocks holds one. The row's later note ("its reach today is truth tables inside ICs only") does not withdraw it. Two consequences have no row. The random walks can never exercise P5.4e. The random counter block nests two wired toggle ICs (buildCounter), so under P5.4d any random circuit that draws it cannot be read by the reference, yet P5.9, P5.10 and P5.16 ("random feedback circuits with ICs") do not name P5.4d as a dependency.
- **Evidence:** git show 05-semantics:Tests/Common/RandomCircuit.cpp:385-395 (the top-level logic loop); the awk listing of the build* functions shows only InputSwitch, InputVcc, TFlipFlop, Led, And, Xor, Not, Nand, Or, Mux, Node and IC; buildCounter does `first->loadFile(dir + "/toggle.panda") ... builder.connect(clock, 0, first, 1); builder.connect(first, 0, second, 1)`.
- **Fix:** Strike the claim from P5.4e and REVIEW. Add a truth table with a non-default table to a building block, so the walks reach P5.4e. Make P5.9, P5.10 and P5.16 depend on P5.4d.
- **Verifier:** RandomCircuit.cpp:385-395 is the top-level logic loop (`if (type == ElementType::TruthTable)` sets a random table). The building blocks (buildToggleFlipFlop, HalfAdder, Inverter, NandLatch, OrOfThree, Counter, Mux, WirelessChannel; lines 185-300) contain no TruthTable. buildCounter (257-274) loads toggle.panda into two ICs and wires them (`connect(first, 0, second, 1)`). That is a wired nested IC, the case P5.4d says stops the reference. REVIEW:231-233 repeats the false claim. P5.9 ("random feedback circuits with ICs"), P5.10 and P5.16 (shipped walks, which embed level1_d_flip_flop) name no dependency on P5.4d.

### OPEN-14 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:122`
- **Quote:** | P5.30b2 | Validate the narrow fix against the stack's generate test (N7) | todo |
- **Problem:** This todo row validates a fix that was dropped (P5.30b1, P5.D30) and will never be built, so its step cannot run as written. What is left of it (classifying the 26 goldens N7 moved, the step-9 answer) already belongs to P5.30b6, as its own note says. §5 also still lists P5.30b with "§6 P5.D29".
- **Evidence:** Ledger line 121 (P5.30b1 dropped, "N7 refutes the design as probed"), line 122's note ("The other 26 goldens are classified against the reference (P5.30b6)"), PLAN §5 line 1329.
- **Fix:** Drop P5.30b2 with the user's P5.D30 ruling as its reason, and fold its leftover into P5.30b6's row.
- **Verifier:** Ledger line 122: P5.30b2 "Validate the narrow fix against the stack's generate test (N7)" is still todo. Line 121 has P5.30b1 dropped by P5.D30. The row's own note gives its leftover to P5.30b6 ("The other 26 goldens are classified against the reference (P5.30b6)"). Plan §5 keeps it in slice A (plan:1331), and the P5.30b row (plan:1329) still cites "§6 P5.D29". P5.30b3's note (line 123) also still names "the narrow fix (P5.30b1)" as one of the two ways it gets decided.

### OPEN-16 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1366`
- **Quote:** ## 6. Decisions

  Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
  user's choice between workable options).
- **Problem:** §6 has no entry for the user's 2026-11-03 ruling that the reference gets a second .panda reader sharing no loader code, scoped to the current writer's format. P5.4f, P5.4g and package B ("whether filesRead bytes fall within the second-reader ruling") all propose to overturn or reinterpret this ruling. Without a P5.D entry, its scope and basis live only in the ledger log and in §4.4's prose.
- **Evidence:** Ledger log line 260-262 ("User chose a second .panda reader (Recommended) ... Scope: the current writer's format only"). `sed -n 1366,1525p PLAN_05_semantics.md | grep -i 'reader\|PandaFile\|format'` finds no decision. REVIEW:551, ANALYSIS:158.
- **Fix:** Add a P5.D entry for the second-reader ruling with its scope and basis, so package B's proposals can name what they overturn.
- **Verifier:** The P5.D entries in §6 (plan:1371-1525) run from D1 to D37, and none records the second-reader ruling. P5.D3 covers only the test-only reference and its oracles. The ruling (ledger log 260-262: "User chose a second .panda reader ... Scope: the current writer's format only") lives only in the log and in §4.4's prose (plan:1022-1024). Package B (REVIEW:550-551, "the reader scope widened to every format", "whether filesRead bytes fall within the second-reader ruling") would overturn or reinterpret it.

### OPEN-18 (confirmed; low; doc; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1263`
- **Quote:** | Row | Step | Slice |
- **Problem:** The §5 slice tables leave out 23 ledger rows, including every row that waits on a ruling: P5.2a, P5.3f, P5.3g, P5.4f to P5.4j, P5.5b, P5.6e to P5.6g, P5.7e, P5.7f, P5.8c, P5.13a, P5.19a, P5.30i, P5.38a, P5.42c, P5.42d, P5.43b and P5.43c. The 2026-11-11 log says "The plan's §5 tables list every ledger row (9c5ab6857)", and rows added since were never placed in a slice. So it is unstated which slice each ruling lands in, or whether that slice leaves the application working.
- **Evidence:** comm of `grep -o '^| P5\.[0-9a-z]*'` over the ledger and over PLAN lines 1261-1365 prints exactly those 23 IDs.
- **Fix:** Add each missing row to a slice in §5, with the slice placement following the order of work once the rulings are taken.
- **Verifier:** I compared the row IDs in ledger rows 46-170 with those in plan §5's tables (1261-1365) using comm. Exactly 23 ledger rows are missing from §5: P5.13a, P5.19a, P5.2a, P5.30i, P5.38a, P5.3f, P5.3g, P5.42c, P5.42d, P5.43b, P5.43c, P5.4f, P5.4g, P5.4h, P5.4i, P5.4j, P5.5b, P5.6e, P5.6f, P5.6g, P5.7e, P5.7f and P5.8c. §5 has no row the ledger lacks. 16 of the 23 were added by the 2026-11-11 entry that came after the "§5 tables list every ledger row (9c5ab6857)" claim (log 427-429). The other 7 were added on 2026-12-10.

### READERS-5 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:63`
- **Quote:** The random circuits put truth tables in their building blocks (`RandomCircuit.cpp:389`).
- **Problem:** P5.4e's note is false. RandomCircuit.cpp:389 is the top-level generator's truth table. None of the eight building blocks (RandomCircuit.cpp:185-304: toggle, half adder, inverter, NAND latch, OR of three, counter, mux, wireless channel) holds one. ANALYSIS_05 says so, but the row was not updated.

  ANALYSIS_05 also asks for a census (its P3: "listing non-default truth tables ... inside IC definitions"). It is now answered: no current-format file in the tree holds a TruthTable at all. So P5.4e has no reach in any shipped check or random walk today. Its only check is the hand-written "IC whose truth table differs from the default". The generator cannot produce that case, since no block has a truth table, so the random oracles cannot cover P5.4e's fix.
- **Evidence:** scan2.py over every revision-100 and 101 file in the tree counted the element types by tag:
  {17: 2493, 22: 2273, 3: 1215, 2: 1152, 5: 982, 24: 903, 6: 427, 23: 354, 10: 327, 4: 177, 9: 49, 7: 42, 18: 28, 12: 25, 1: 18, 26: 16, 11: 16, 14: 14, 8: 13, 13: 12, 20: 6, 25: 2}
  Type 30 (TruthTable) is absent.

  The building-block builders were read at RandomCircuit.cpp:185-304.
- **Fix:** Rewrite P5.4e's note to say that no building block holds a truth table and that no current-format shipped file holds one, and record the census result. If the random oracles are meant to cover the fix, add a building block with a non-default truth table, as its own P5.3 sub-row.
- **Verifier:** LEDGER line 63 (P5.4e) still says "The random circuits put truth tables in their building blocks (`RandomCircuit.cpp:389`)". Line 389 is the top-level generator's TruthTable branch, and none of the eight builders (RandomCircuit.cpp:185-304) makes a TruthTable.

  ANALYSIS_05 already states the correction (line 58: "The random building blocks hold none"; line 151), so the defect is that the row was not updated.

  I re-ran the census: an element-record scan over all 125 current-format files found no type 30 (TruthTable).

  One caveat to add when rewriting the row: the census covers only the current format. 121 files are pre-revision-100, plus 164 more that my decoder could not inflate (old headers). P5.4f's analysis widens PandaFile to every format, so ANALYSIS_05's P3 census should also cover those formats before P5.4e's reach is declared nil.

  The fix is otherwise right: restate the row, record the census, and add a block with a non-default truth table if the random oracles are meant to cover P5.4e.

### READERS-6 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `Tests/Common/RandomCircuit.cpp:257`
- **Quote:** void buildCounter(CircuitBuilder &builder, const QString &dir)
  {
      auto *clock = make(ElementType::InputSwitch);
      auto *vcc = make(ElementType::InputVcc);
      auto *first = new IC();
      first->loadFile(dir + QStringLiteral("/toggle.panda"), dir);
- **Problem:** P5.4d's row lists what a wired nested IC blocks, the shipped counters and registers. It omits the generator's own `counter` block. That block nests and wires two instances of toggle.panda (builder.connect(vcc, 0, first, 0) and the lines after), so the reference's loadDefinition hits CircuitBuilder's qFatal for any random circuit that instances it.

  This qFatal aborts the whole test_wiredpanda process; it is not a failed check. So P5.9 ("random feedback circuits with ICs"), P5.10 ("ICs among their parts") and the reference side of P5.3e cannot run any seed set that passes buildingBlockFiles() until P5.4d lands. About 12% of circuits with blocks instance the counter: icCount is below(3), each pick 1 in 8, so 1/3·1/8 + 1/3·(1 − (7/8)²) ≈ 0.12.

  The slices order P5.4d before P5.9, but neither row says that the oracles' own generator depends on it.
- **Evidence:** Read at 05-semantics:
  - RandomCircuit.cpp:257-274: the counter wires its nested ICs.
  - RandomCircuit.cpp:429-437: icCount is below(3) and the file is drawn uniformly from 8.
  - LEDGER.md:62: P5.4d's cause and reach.
  - TestUtils.cpp:888: qFatal "has no output port".
  - PLAN.md:1103: §4.6 runs "the building-block ICs of §4.3".
- **Fix:** Add the random generator's counter block to P5.4d's reach and name P5.4d as a prerequisite in P5.3e, P5.9 and P5.10. As P5.4d's shown-to-fail case, run ReferenceNetlist over the random circuits of seeds 1-300 with blocks.
- **Verifier:** buildCounter (RandomCircuit.cpp:256-273) wires two nested toggle.panda ICs: connect(vcc,0,first,0), connect(first,0,second,1), and so on. ReferenceNetlist::loadDefinition builds each record with ElementFactory::buildElement and applyPortCounts, then joins the file's wires with builder.connect (ReferenceNetlist.cpp, about lines 210-248). P5.4d records that a nested IC built this way has no ports, and CircuitBuilder::connect calls qFatal on a missing port (TestUtils.cpp:880-892). So any random circuit that instances the counter aborts the whole process under the reference.

  The frequency checks out: icCount = below(3), with each file drawn from 8, gives 1/3·1/8 + 1/3·(1-(7/8)^2) ≈ 0.12.

  The ledger rows for P5.3e, P5.9, P5.10 and P5.14 do not name P5.4d. P5.4d's reach lists only shipped counters and registers, not the generator's own counter block.

  The fix is right.

### READERS-7 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:58`, commit `30dec0101`
- **Quote:** | P5.4 | The reference: reading the circuit, flattening, aliases, wireless, two drivers, IC boundaries (§4.4) | done | `ce943a36b`, `40823c8ed`, `c8aafbd96` |
- **Problem:** The ledger does not list three of P5.4's commits:
  - e92bdf420 (the bounded inflate and the unknown-type refusal) is named nowhere in the ledger.
  - def287113 (testHugeNestedLengthIsRefused) is named nowhere.
  - 30dec0101 appears only in the log, in no row's Commits column.
  The ledger's rule is "The Commits column lists every commit of the item".

  30dec0101 also mixes work and leaves it unnamed. Its subject is the reader and the self-containing IC, but it adds four 4-input gate cases (And, Or, Xor, Nor) to TestReferenceKernels.cpp's gateCases, which is P5.5's kernel check, and its message says nothing of it.

  def287113 is a test-only follow-up to 30dec0101's length bounds. It belongs folded into that commit.
- **Evidence:** `grep -c <hash> LEDGER.md` gives: e92bdf420 0, def287113 0, 30dec0101 1 (line 277, the log). `git show 30dec0101 -- Tests/Unit/Simulation/TestReferenceKernels.cpp` shows `+        {ElementType::And, 4},  {ElementType::Or, 4},   {ElementType::Xor, 4},  {ElementType::Nor, 4},`. 30dec0101's message has a subject line only.
- **Fix:** Add e92bdf420, 30dec0101 and def287113 to P5.4's Commits column. Either move the gateCases widening into a P5.5 commit or name it in 30dec0101's message, and fold def287113 into 30dec0101 on the next restack.
- **Verifier:** grep on the ledger at 05-semantics finds 0 mentions of e92bdf4 or def2871. 30dec0101 appears once, only in the log (line 277). The P5.4 row's Commits column lists only ce943a36b, 40823c8ed and c8aafbd96, while LEDGER line 7 says "The Commits column lists every commit of the item".

  `git show 30dec0101` touches Tests/Unit/Simulation/TestReferenceKernels.cpp with the one-line gateCases widening (And, Or, Xor and Nor at 4 inputs). Its message is a subject line only and does not mention it.

  def287113 is a single test (19 lines) following 30dec0101's length bounds. In branch order, e92bdf420 is also a follow-up to c8aafbd96's reader. Both are fold candidates under the project's commit-hygiene rule.

  The fix is right: list all three commits in P5.4's row, name or move the gateCases change, and fold def287113 into 30dec0101 (and optionally e92bdf420 into c8aafbd96) at the next restack.

### REF-ROUNDS-4 (confirmed; low; plan; both work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:106`, commit `b88ac7259`
- **Quote:** | P5.21 | No subset mask wider than its type: a settle the work limit could never cover takes the next tier first (§7) | todo | | Asserted; a test with more events than the limit covers |
- **Problem:** The guard P5.21 asks for is already built, in b88ac7259 (ReferenceSimulator.cpp:970: if ((count > 30) || ((qint64{count} << (count - 1)) > iteration.limit())) return std::nullopt;), and testLoopPastBothLimitsTakesTheFallback cites P5.21. The row still reads todo with no commit, and the validation table (ledger line 197) says 'No subset-mask code exists in the tree'. The test also cannot fail for the guard's purpose. With 16 events and the guard removed, the subset search allocates 2^16 masks and passes the 2^18 work limit anyway, so the counters come out the same (pastWorkLimit 1, fallbackSettles 1). Nothing exercises count > 30, the undefined shift the guard exists to prevent.
- **Evidence:** TestReferenceSimulator.cpp:1044-1063: 16 switches into orRing (3 members). Without the guard, the subset search does at least 2 settles of 3 evaluations per (mask, missing event) pair: 16 * 2^15 pairs * 6 >= 3.1M evaluations, more than 2^18 = 262,144. In the A-alone tier it is at least 1.5M. Both tiers return nullopt, so pastWorkLimit == 1 and fallbackSettles == 1 either way. `git log -S'(qint64{count} << (count - 1))'` gives b88ac7259.
- **Fix:** Mark P5.21's guard as built in b88ac7259. Add a case with 31 or more events (or a direct call to followOrders) that fails, by overflow, allocation or a timeout, once the guard is removed, and record that failure in the row.
- **Verifier:** followOrders already carries the guard, built in b88ac7259 (2026-11-11). It is at ReferenceSimulator.cpp:966-972 and cites P5.21: 'if ((count > 30) || ((qint64{count} << (count - 1)) > iteration.limit())) return std::nullopt;'. `git log -S` on that expression gives b88ac7259. Ledger line 106 still has P5.21 as todo with no commit. testLoopPastBothLimitsTakesTheFallback (TestReferenceSimulator.cpp:1044-1063) also cites P5.21. That test cannot fail for the guard:
  - With 16 events and the guard removed, the subset search still passes kLoopWorkLimit = 2^18, because LoopIteration::iterate returns false at ++m_work > m_limit. At least 16 * 2^15 (mask, event) pairs, each two settles of three members, is well over 262,144, in both tiers.
  - So pastWorkLimit == 1 and fallbackSettles == 1 come out the same either way.
  One qualification: ledger line 197 belongs to the dated 'Adversarial validation (2026-11-04)' table, which predates b88ac7259. It was true when written and is stale now, not wrong. Separately, with 31 events, removing only the 'count > 30' clause is still caught by the second clause. The first clause matters only where the qint64 shift itself overflows, at about 58 events and up.
- **Corrected fix:** Set P5.21 to done with b88ac7259, and word it as a tier fallback rather than 'asserted'. Add a case of 31 or more events (or a direct followOrders call) that fails once the guard, or its second clause, is removed: `1 << count` is undefined and QVector(1 << 31) fails. Record that failure in the row. Note that the 'count > 30' clause alone is reached only by UBSan or about 58+ events. Mark the 2026-11-04 validation row as superseded.

### REF-ROUNDS-6 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:905`, commit `f753b0194`
- **Quote:** reads (`PandaFile`), and evaluates kernels by the rule of What Each Node Computes (`ReferenceKernels`: the gates, the D
  flip-flop and the D latch). Its rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet,
- **Problem:** The spec's statement of what the reference has built became false within the same day. f753b0194 wrote it, and the next commits on the branch built the rounds, loops, pulses, trips and budget (b6ccdde61 to ec8d9dda6, P5.6, done), then clocks, ticks, delays, settles and rebuilds (ebb2393f5 to e0a4fd636, P5.7 and P5.8, done), and gave ReferenceKernels all six memory kinds. No ledger row records that the guide is stale. P5.2's note concerned the earlier sentence 'The reference does not exist yet', which f753b0194 replaced.
- **Evidence:** `git log --oneline --reverse 04-ics-and-format..05-semantics` puts f753b0194 at position 77 and b6ccdde61, ec8d9dda6, 23b8ff48c and e0a4fd636 at positions 87, 90, 98 and 100. isReferenceMemory (ReferenceKernels.cpp) lists DFlipFlop, TFlipFlop, JKFlipFlop, SRFlipFlop, DLatch and SRLatch. The ledger has P5.6, P5.7 and P5.8 as done.
- **Fix:** Update the guide's paragraph to what is built (the rounds, loops, pulses, trips, budget, clocks, ticks, delays, settles, rebuilds and the six memory kinds) and what is not (the primitive-against-construction check, the oracles, the causes file), or add a ledger row that tracks it.
- **Verifier:** At 05-semantics, DEVELOPER_GUIDE.md:904-907 reads: '(`ReferenceKernels`: the gates, the D flip-flop and the D latch). Its rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet'. The sentence spans lines 905-906. f753b0194 wrote it (2026-11-11 11:27, branch position 77). The same day, b6ccdde61, b88ac7259, ec8d9dda6, ebb2393f5, 23b8ff48c and e0a4fd636 (positions 87-100, up to 15:04) built the rounds, loops, pulses, trips, budget, clocks, ticks, delays, settles and rebuilds. b6ccdde61 also gave memoryLevels all six memory kinds. The ledger has P5.6, P5.7 and P5.8 done, and P5.31a's note claims the intro 'says what the reference has built', which is now false. The validation row for P5.2 (ledger line 172) deferred updating the earlier sentence until the reference rows close. That deferral is prose only: no row tracks it, and P5.19 is the oracles' section.
- **Corrected fix:** Update the paragraph to what is built: rounds, memory over every order, loops, pulses, trips, budget, clocks, ticks, delays and ties, settles, rebuilds, and the six memory kinds. List what is not: the primitive-against-construction check, the oracles and the causes file. Alternatively, add a ledger row that keeps the paragraph in step as each reference row closes. Correct P5.31a's note.

### SPEC-05 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:145`
- **Quote:** A net with more than one driver reads Error and warns once: two wires into an input, a label on more than one Tx in a scope, or an Rx that a wire also reaches. ... an Rx with no Tx in its scope reads its input's default and warns (W3
- **Problem:** An Rx that has a wire but no Tx in its scope (or an empty label) has one driver, the wire. §2.2 then gives it its input's default: it is not a two-driver net, since 'also' presupposes a channel. The reference returns Error for any Rx with a wire, before it looks at the channel. That is a third answer, and the reference also records it as a driver conflict. The editor refuses such a wire, but a file can hold one (§1).
- **Evidence:** ReferenceNetlist.cpp:330-334: `// A receiver's input takes no wire: one that has one is a net with a wire and the channel as drivers. if (!element->inputPort(0)->connections().isEmpty()) { recordError(...); return {NetKind::Error}; }`, which runs before the transmitter lookup at 336-345. Same wording in DEVELOPER_GUIDE.md:977-982.
- **Fix:** Rule the wired Rx with no channel explicitly in §2.2: Error, as a structural fault, or the wire as its one driver. Then make the reference follow the ruling and add a test with an empty label and with an unmatched label.
- **Verifier:** ReferenceNetlist.cpp:330-334 returns Error for any Rx with a wire, before the channel lookup (336-345). §2.2 ('an Rx that a wire also reaches' presupposes a channel; 'an Rx with no Tx in its scope reads its input's default') and P5.D8 (plan 1401-1402) leave a wired Rx with no Tx, or with an empty label, unruled. The engine gives a third answer: Simulation::connectWirelessElements (05-semantics Simulation.cpp:594-604) skips an Rx with an empty label or with no Tx in txMap, so it keeps the physical predecessor and reads the wire. So the three readings are Error (reference), the wire (engine) and the default (a literal reading of §2.2). The random circuits draw wired receivers 10% of the time (P5.3a) on three labels, so lockstep can reach this case.
- **Corrected fix:** As proposed. Also name the engine's answer (it reads the wire) in the row, so that P5.30b6/plan 6 match the ruling.

### SPEC-06 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1394`
- **Quote:** P5.D6. Every kernel reads a non-level both ways: Unknown where a reading is Unknown or an Unknown input decides the disagreement, else Error.
- **Problem:** P5.D6 still states the tag rule from before the 2026-11-09 ruling: any out-of-domain reading makes the result a plain Unknown. P5.D32 (P5.36a) and the spec say the opposite: a tagged input that alone decides between an out-of-domain reading and a level tags the result. Case: an SR flip-flop with S = Error and R = 1 at a rising edge. One reading is out of domain (Unknown), so P5.D6 gives Unknown, while DEVELOPER_GUIDE.md and P5.D32 give Error. So the rule is stated in two places in the plan and the two disagree, and P5.D6 only points to P5.D23, which does not correct it.
- **Evidence:** DEVELOPER_GUIDE.md (One Algebra, the tag rule): 'An SR flip-flop with S Error and R Active at a rising edge stores Error.' Plan line 1507: 'P5.D32. ... an out-of-domain reading is an untagged Unknown, so a tagged input that alone decides between it and a level tags the result.' ReferenceKernels.cpp:225-238 returns Error when every deciding input is tagged, an out-of-domain reading counting only as a differing result.
- **Fix:** Amend P5.D6's tag clause to point to P5.D23 and P5.D32, or restate it as 'Unknown where an untagged Unknown input decides, else Error', with P5.D32's out-of-domain case.
- **Verifier:** Plan 1394-1397: P5.D6 says 'Unknown where a reading is Unknown or an Unknown input decides the disagreement, else Error' and points to P5.D23 for 'its tag form'. P5.D23 (1466-1469) says only that 'Error stays only where every deciding input carries it'. It does not address out-of-domain readings, which P5.D32 (1507-1509) does. For an SR flip-flop with S = E and R = 1 at a rise, P5.D6's 'a reading is Unknown' clause gives Unknown, while P5.D32, guide:935 and readBothWays (ReferenceKernels.cpp:224-238) give Error. The pointer to P5.D23 does not cover the conflict.

### SPEC-07 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:173`
- **Quote:** The power-on settle cannot oscillate: a monotone gate changes at most once from Unknown.
- **Problem:** This is false as stated. The reason given covers only the combinational settle. At power-on, fresh memory samples once a round publishes nothing (§2.6) and can publish a change, which moves gates from one level to the other and can cycle. Circuit: a D latch enabled by Vcc with D = NOT Q. The Not resolves to 1, the fresh latch samples D = 1, Q becomes 1, the Not becomes 0, Q becomes 0, and so on: the power-on instant trips (§2.9). The plan's own evidence has power-on trips: §3.8 'trips twice at power-on' (REVIEW_05 item 11), and §4.4 expects 'a latch feeding itself trips through its samples'.
- **Evidence:** plan.md:944-945: 'A D flip-flop with ~Preset from Q and ~Clear from ~Q trips twice at power-on'. ReferenceSimulator.cpp:1043 `runRounds({}, true);` at power-on, and 1477-1482: fresh memory samples when a round publishes nothing, which starts more rounds. DEVELOPER_GUIDE.md:1006 has the same sentence.
- **Fix:** Scope the claim: 'the power-on settle of the combinational nodes cannot oscillate; memory that clocks itself at power-on trips (§2.9)'.
- **Verifier:** The sentence is in plan.md:173 and guide:1006. The reason it gives ('a monotone gate changes at most once from Unknown') covers only gates. The reference powers on with runRounds({}, true) (1043), and fresh memory samples once a round publishes nothing (1477-1482), which can start more rounds. The plan itself records a power-on trip (944-945: the D flip-flop with ~Preset from Q and ~Clear from ~Q 'trips twice at power-on'; REVIEW_05 item 11), and a trip raises the 'oscillation' warning (§2.9). So the power-on instant can oscillate in the spec's own sense.

### SPEC-08 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:1172`
- **Quote:** The model promises that a value it reads as a level is the value every order of the changes gives; it does not promise a level wherever the orders agree.
- **Problem:** This promise is in the guide only, not in plan §2.15, and the plan's own scoping contradicts it. Because of the round barrier, the rounds exclude orders in which one toggle's response through memory or a loop comes before another toggle, and §2.15 lets a two-path hazard outside a loop not pulse. So the rounds read levels that some order of the changes contradicts. §4.7 measured this: the outputs it lists as exposed ('179 and 106 exposed: the barrier') are levels the orders' merge contradicts. The promise holds only against the exact rounds' orders (§4.6), not against 'every order of the changes'.
- **Evidence:** plan.md:1121-1123: 'The orders let one toggle's response through memory or a loop come before another toggle, which the rounds do not (the round barrier), so they check a stronger model and are ground truth only where no cause reaches memory through other memory.' plan.md:1127-1128: '...the feedback and temporal draws had none unexposed (179 and 106 exposed: the barrier)'.
- **Fix:** Word the promise against the rounds' orders: 'every order of the causes that the rounds allow, the round barrier holding' (the §4.6 model). Add it to plan §2.15 too, so the rule lives in one wording.
- **Verifier:** guide:1172-1173 makes the promise against 'every order of the changes'. Plan §2.15 (329-347) has no such sentence. §4.7 (1121-1131) says the unrestricted orders check a stronger model, and it counts 179 and 106 exposed outputs and 9 unsound outputs in the delayed draw. §4.10 (1159-1170) found 7 unsound outputs under the exact oracle, which led to the covering rule. So unscoped, the promise contradicts the plan's own measurements, and it lives in the guide only.
- **Corrected fix:** Word the promise against the exact rounds' orders (the §4.6/§4.10 model, round barrier included, which P5.13 requires to have no unsound output), not against every order of the changes. Put the sentence in plan §2.15 with the same wording.

### SPEC-13 (confirmed; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:98`
- **Quote:** Every kernel and memory sample outputs the value that every completion of its Unknown inputs (tagged or not) agrees on ... The tag is decided by the inputs only
- **Problem:** Both implementations read a memory node's own stored Q and ~Q both ways, as inputs to its sample, and let their tags decide the result's tag. The spec speaks only of 'inputs' and says the tag is 'decided by the inputs only', so whether a stored Error carries through a sample is unstated. Case: a T flip-flop left at (E, E) by an Error ~Preset, then toggled at a definite rise with T = 1. The reference gives Q = Error, because the stored bits are the deciding inputs and are tagged. Read with 'inputs only', the toggle of an unknown state has no tagged input and gives a plain Unknown. W1 depends on the same point: a stored Error beside a plain Unknown on the data at a possible edge.
- **Evidence:** ReferenceKernels.cpp:160-163 `reads.append(state.q); reads.append(state.notQ); next.q = readBothWays(reads, ...)`. KernelLogic.cpp runMemory: `for (const Status s : element.simOutputs()) { reads.append(s); }`, then `readBothWays(reads, first)`.
- **Fix:** State in §2.3 that a memory sample reads its stored outputs as inputs, both ways and with their tags, and that W1 counts them. Or rule otherwise and change both implementations.
- **Verifier:** Both implementations append the stored Q and ~Q to the read vector and read them both ways with their tags: ReferenceKernels.cpp:160-163 (singleStep), and KernelLogic.cpp:193 (simOutputs appended) then 228-229 (readBothWays). Model of a T flip-flop stored at (E, E) and toggled (T = 1, definite rise, overrides off): the readings of (Q, ~Q) give 0, 1, 0 and U for Q. Q and ~Q both decide and both are tagged, so readBothWays returns Error. If 'the tag is decided by the inputs only' (§2.0:100-101, P5.D32) excludes the stored state, no tagged input decides and the result is a plain Unknown. A stored (E, E) can be reached through an Error ~Preset. Plan 1076 treats the stored outputs as sweep dimensions, but no text rules their tag.

### TESTS-6 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1598`
- **Quote:** §8: "| The stack's generate-mode test fails until the loop timing lands | Recorded as failing (§3.3, §7), not hidden; the narrow fix (P5.D29) is chosen and gated by N7 |"; §9 (line 1616): "The round barrier and the ternary loop settle are plan 6's core work too, and the narrow fix (P5.D29) takes part of it onto this branch; plan 6's P6.5 and P6.14 overlap it."
- **Problem:** §8 and §9 contradict a ruled decision. P5.D29 was superseded on 2026-11-09 by P5.D30 (plan.md:1498, "Superseded on 2026-11-09 by P5.D30"), and P5.30b1, the narrow fix, is dropped in the ledger. The risk table still says the narrow fix "is chosen", and the plan 6 hand-off still says it brings part of plan 6's core onto this branch. In fact P5.30b6, the engine fix derived from the reference, replaces it.
- **Evidence:** `grep -n D29 plan.md` gives lines 1494-1498 (superseded), 1330 ("P5.30b1 | Dropped (P5.D30)"), 1598 and 1616 (still "chosen" or "takes part of it"). Ledger line 121: P5.30b1 is `dropped`. No ledger row, analysis or review records the stale §8 and §9 text.
- **Fix:** Rewrite §8's mitigation and §9's plan 6 bullet in terms of P5.D30 and P5.30b6, which is derived from the reference, blocked on P5.6 and P5.7, and overlaps P6.5 and P6.14.
- **Verifier:** Plan line 1598 (§8) reads "the narrow fix (P5.D29) is chosen and gated by N7", and line 1616 (§9, plan 6) reads "the narrow fix (P5.D29) takes part of it onto this branch". Both contradict line 1498 ("Superseded on 2026-11-09 by P5.D30: N7 refutes the design as probed"), line 224, R3 at line 819 ("the narrow fix (P5.D29) is not built as designed"), line 1330 ("P5.30b1 | Dropped (P5.D30)") and ledger line 121 (P5.30b1 `dropped`). The replacement is P5.30b6 (plan 1335; ledger 126, `blocked` on P5.6 and P5.7). No ANALYSIS_05 or REVIEW_05 line mentions D29. Separately, the ledger's validation row 210 still says P5.30b1's "status stays todo", which is also stale.

### TESTS-7 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:160`
- **Quote:** | P5.43b | P5.43a's "Left" list predates P5.31a, which now states §2.16, so the spec part is done. Left: the LED's `shownSlot()`, the segment presenter and the sound outputs' pictures, each with a test at Unknown and Error, shown to fail with the Active-only reading put back | todo | | ... P5.43a's row is cut off mid-sentence ("rendering goldens showing an LED at Unknown do") ...
- **Problem:** P5.43b, added 2026-12-10, reopens work b78c7ee63 finished on 2026-11-11. Led.cpp's shownSlot, the segment presenter, and the buzzer and audio box pictures all changed in b78c7ee63, which added testUnknownAndErrorShowApartFromLevels, testAMultiInputLedShowsACodeOnlyOfLevels, testASegmentShowsItsOwnValue and testPlaysOnActiveOnlyAndMarksUnknownAndError. P5.43a's own notes record them as shown to fail (no mark, the mark undrawn, the mark out of the key, the Active-only slot). The "Left:" sentence in P5.43a is leftover text from before the done note. The row is not cut off: "rendering goldens showing an LED at Unknown do" ends with an elided verb ("do [move]"), and the body goldens did move.
- **Evidence:** `git log -S'P5.43b'` gives 7e195c2b7 (2026-12-10). `git show --stat b78c7ee63` lists Led.cpp, PicturePresenters.cpp, AudioBox.cpp, Buzzer.cpp, TestLed.cpp (+141), TestDisplays.cpp (+52) and TestAudioElementHelpers.h (+49). Ledger line 159 contains "shown to fail with no mark, the mark undrawn, the mark out of the key, and the Active-only slot".
- **Fix:** Close P5.43b as a duplicate of b78c7ee63, or narrow it to any mutant not yet run, and delete the stale "Left:" sentence from P5.43a.
- **Verifier:** `git log -S'P5.43b'` gives 7e195c2b7 (2026-12-10), but the row's notes say "Found reading P5.43a (2026-11-11)". b78c7ee63 (2026-11-11) already changed everything P5.43b lists as left. It changed Led.cpp's shownSlot (the comment now reads "While an input is not a level, the LED shows no code: its unlit picture") and PicturePresenters.cpp (+170). It changed AudioBox.cpp and Buzzer.cpp, and added the tests (TestLed.cpp +141, TestDisplays.cpp +52 including testASegmentShowsItsOwnValue, TestAudioElementHelpers.h +49). P5.43a's notes record the mutants ("shown to fail with no mark, the mark undrawn, the mark out of the key, and the Active-only slot"). So P5.43b duplicates done work, and P5.43a's "Left:" sentence is left over from before its done note. The row is not cut off: "rendering goldens showing an LED at Unknown do" means "do [move]", and the body atlases did move. ANALYSIS_05:1506 lists P5.43b only as a dependency and does not catch the duplication. One caveat on the fix: ANALYSIS_05 ties the audio test's change to P5.43a/P5.43b, so if P5.43b is closed, that follow-up (TESTS-2) should move to P5.43 rather than be lost.
- **Corrected fix:** Close P5.43b as already done by b78c7ee63, citing the tests and mutants above, and delete the stale "Left: ..." sentence from P5.43a. Move the audio test's expectation change, which ANALYSIS_05:1488 attaches to P5.43a/b, onto P5.43's row so it is not lost.

### TESTS-8 (confirmed; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:153`, commit `bab15ac4c`
- **Quote:** | P5.42 | ... | done | `cf0938d5a`, `779db7659`, `71b44c626`, `917cdde1e` | ...
- **Problem:** bab15ac4c, which regenerated the two counters' scene, IC preview, saved payload and trace goldens for P5.42, is in no row's Commits column. The ledger's rule says "The Commits column lists every commit of the item". The commit is named only in the log and in plan §4.16.
- **Evidence:** Parsing every `| P5.` row's Commits cell: bab15ac4c maps to [] while 779db7659, 71b44c626 and 917cdde1e map to ['P5.42']. `git show --stat bab15ac4c` lists the eight counter goldens.
- **Fix:** Add `bab15ac4c` to P5.42's Commits column.
- **Verifier:** The ledger's rule (lines 7-8) says "The Commits column lists every commit of the item." P5.42's Commits cell (line 153) is `cf0938d5a`, `779db7659`, `71b44c626`, `917cdde1e`. bab15ac4c ("regenerate the up-down and modulo counter snapshot goldens for the reset input", 8 counter goldens: IcPreview, SavedPayload, SceneSnapshot and trace) appears in the ledger only in log lines 324 and 326, not in any row. The validation row 226 repeats the same four hashes.

### TESTS-9 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:118`, commit `819c68eb1`
- **Quote:** P5.30 notes: "Unit test `testDataChangeAtEdgeReadsUnknown` (mutant fails it); 17 trace goldens regenerated."; log line 334: "`819c68eb1` (17 trace goldens, memory elements only)"
- **Problem:** 819c68eb1 regenerated 16 trace goldens (15 component traces plus elements.txt), not 17. P5.D25 in the plan says 16. The ledger row and the log disagree with the commit and the plan.
- **Evidence:** `git show --stat 819c68eb1` gives 16 files changed. plan.md P5.D25: "the flip-flop change moved 16 trace goldens, memory elements only (`819c68eb1`)".
- **Fix:** Change 17 to 16 in P5.30's notes and in the 2026-11-03 log line.
- **Verifier:** `git show --stat 819c68eb1` gives 16 files changed: 15 Components traces plus elements.txt. Plan line 1477 (P5.D25) and §3.3 F4 ("the 16 goldens the ruling-3 commits changed") say 16. Ledger P5.30 (line 118) and log line 334 say "17 trace goldens".

### TESTS-10 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1258`
- **Quote:** Still open under this step: a mutation check of each audit finding's test, broken once and shown to fail (P5.32a); the warnings of §7 (P5.37); ...
- **Problem:** §4.16 lists P5.32a as still open, but the ledger has it done (run 2026-11-11, 17 mutants). The mutation check also found missing tests (P5.32c), which §4.16 does not name. This is a stale claim in the plan's own description of done work.
- **Evidence:** Ledger line 138: `| P5.32a | Mutation check of each audit finding's test ... | done | | Run 2026-11-11 ...`. Ledger P5.32c is todo.
- **Fix:** In §4.16, mark P5.32a done and name P5.32c (the missing tests for F4 on D and T, F3a/F3b, F9 and F10) as what remains.
- **Verifier:** Plan §4.16, line 1258, says "Still open under this step: a mutation check of each audit finding's test, broken once and shown to fail (P5.32a)". Ledger line 138 has P5.32a `done` (run 2026-11-11, 17 mutants), and line 139 has P5.32c, the missing tests it found, as todo. §4.16 does not name P5.32c, though §5 (line 1347) lists it. The ledger's validation row 216 ("P5.32a | open (not run)") only reports that pass's own scope, so it does not rescue §4.16. This is a low-severity stale claim.

### TESTS-11 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `Tests/Integration/IC/Generators/create_level5_modulo_counter_4bit.py:8`, commit `779db7659`
- **Quote:** Inputs: CLK (Clock), Modulo[0-3] (4-bit modulo value)
  ...
  - D[i] = inc[i] AND NOT(equal)
- **Problem:** The modulo generator's docstring does not mention the Reset input or its gating. 779db7659 updated the up/down generator's docstring ("Inputs: ..., Enable, Reset" and "... AND NOT(Reset)") but not this one, although the shared CounterBuilder now builds Reset and reset_and gates in modulo mode. In the test class, the new testPowerOnUnknownUntilReset was inserted between testOverflow's comment block ("The Overflow output ... robust to the counter's warm-up offset ...") and testOverflow, so that comment now sits over the wrong function (TestLevel5ModuloCounter4bit.cpp:135-140).
- **Evidence:** `git show 05-semantics:Tests/Integration/IC/Generators/create_level5_modulo_counter_4bit.py | sed -n 1,20p` has no Reset. ic_builder_helpers.py:857-860 creates "Reset" in mode == "modulo". `git show 05-semantics:Tests/Integration/IC/Tests/TestLevel5ModuloCounter4bit.cpp | grep -n` shows the Overflow comment at 135-139 directly above `void TestLevel5ModuloCounter4Bit::testPowerOnUnknownUntilReset()` at 140.
- **Fix:** Add Reset and D[i] = inc[i] AND NOT(equal) AND NOT(Reset) to the docstring. Move the Overflow comment back above testOverflow.
- **Verifier:** At 05-semantics, create_level5_modulo_counter_4bit.py:8 reads "Inputs: CLK (Clock), Modulo[0-3] (4-bit modulo value)" and line 16 reads "D[i] = inc[i] AND NOT(equal)". But ic_builder_helpers.py:857-860 creates the "Reset" InputSwitch in modulo mode, and lines 950-963 add not_reset and reset_and{i}. 779db7659 updated the up/down generator's docstring ("Enable, Reset" and "Reset (synchronous ...)") but did not touch the modulo generator, which is not in its stat. In TestLevel5ModuloCounter4bit.cpp, the 779db7659 diff inserts testPowerOnUnknownUntilReset directly below the Overflow comment block. At the tip, that comment ("The Overflow output ... robust to the counter's warm-up offset ...") sits over testPowerOnUnknownUntilReset at line 140, not over testOverflow.

### TESTS-12 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestSequentialLogic.h:38`, commit `506c9cda7`
- **Quote:** // A flip-flop's kernel history (Element::kernelState()): an edge latches the data of the evaluation before, the
      // power-on history is its descriptor's, and a reset, a save and a restore carry it
      void testDFlipFlopLatchesTheDBeforeTheEdge();
- **Problem:** The header comment and one test name still describe behaviour that 506c9cda7 and f2cee1f5b removed. Since 506c9cda7 a fresh node takes its history from its inputs, not its descriptor's (runMemory's takeKernelFresh). Since f2cee1f5b, testDFlipFlopLatchesTheDBeforeTheEdge asserts Unknown at the edge where D changed (TestSequentialLogic.cpp:661-686), so it no longer tests latching the D from before the edge. The project rule is that comments state live constraints.
- **Evidence:** KernelLogic.cpp runMemory: `if (element.takeKernelFresh()) { ... kept[k++] = inputs.at(source); }`. TestSequentialLogic.cpp:681-682: `QCOMPARE(dff.outputValue(0), Status::Unknown);`.
- **Fix:** Reword the comment (a fresh node takes its history from its inputs; a reset makes it fresh) and rename the test, for example testDataChangedAtTheEdgeReadsUnknownThenLatches.
- **Verifier:** TestSequentialLogic.h:38-39 still reads "the power-on history is its descriptor's". Since 506c9cda7, runMemory (KernelLogic.cpp:179-184) overwrites the kept history from the inputs on a fresh node (`kept[k++] = inputs.at(source)`), so the descriptor's power-on history (Element.h:463, 534) never reaches an evaluation. 506c9cda7 renamed the slots right below this comment but left it unchanged. The test at TestSequentialLogic.cpp:661 now asserts Unknown where D changes at the edge (P5.30). Its last edge holds D at Active throughout, so the pre-edge D equals the D at the edge, and the test cannot tell latching the D from before the edge apart from latching it at the edge. So the name no longer describes what the test pins. Severity is low (a comment and a name).
- **Corrected fix:** Reword the comment: a fresh node takes its history from its inputs, a reset makes it fresh, and a save and a restore carry the history. Rename the test, for example testDataChangedAtTheEdgeReadsUnknownThenLatches. If pre-edge sampling should stay pinned, add an edge where D changes between the evaluation before the edge and the edge without falling under ruling 3, or leave that to the reference.

### TESTS-13 (confirmed; low; test; done work; at the tip: live)

- **Where:** `Tests/Unit/Logic/TestStatusOps.cpp:996`, commit `506c9cda7`
- **Quote:** void TestStatusOps::testOpenInputReadsItsDefault()
  { ... in0.setOutputValue(S::Active);
      gate.updateLogic();
      QCOMPARE(gate.outputValue(), S::Unknown);  // Null predecessor → Unknown
- **Problem:** 506c9cda7 renamed testUpdateInputsAllowUnknownBlocksNullPredecessor to testOpenInputReadsItsDefault without changing its body. AND(1, open) = Unknown is also what the removed failed-node path gave, so the test cannot fail for the property its new name claims. P5.32a's F2 mutant was caught by TestElementLogicErrors::testNullPredecessor (AND(0, open) = 0), not by this test. The comment still describes the old mechanism.
- **Evidence:** In the 506c9cda7 diff the slot rename has no body change; at 04-ics-and-format the same QCOMPARE gave S::Unknown under the failure path. Ledger P5.32a: "F2 (`TestElementLogicErrors::testNullPredecessor`)".
- **Fix:** Make the test distinguish the two readings: add AND(0, open) == Inactive and an open input whose default is a level (for example a flip-flop's ~Preset, default Active), or rename it to what it checks.
- **Verifier:** The 506c9cda7 diff renames testUpdateInputsAllowUnknownBlocksNullPredecessor to testOpenInputReadsItsDefault (TestStatusOps.cpp and .h) with no body change. The body checks only AND(1, open) == Unknown, with the comment "// Null predecessor → Unknown", which is also what the removed failed-node path gave, so it cannot tell the new rule from the old one. The property the new name claims is pinned elsewhere: TestElementLogicErrors::testNullPredecessor asserts AND(0, open) = Inactive and OR(1, open) = Active, and P5.32a credits F2 to that test. So this is a misleading name and a redundant test rather than a coverage gap. The low severity is right. The fix of renaming, or adding a dominating-level case and a level default, is fine.

### TODO-A-6 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:69`
- **Quote:** Open: the T, JK and SR flip-flops and the SR latch in the reference and the sweep; `master` on memory kernels; the Mux, Demux and truth tables.
- **Problem:** P5.5's status (doing) and its open list are out of date and overlap P5.5b. The six memory kinds were already added to the reference by P5.6 (memoryLevels covers all six), so "in the reference" is done. P5.5b repeats the rest of the list, so two rows track one piece of work. §4.5's first bullet also checks "the IC flattening ... equals master's engine" on levels, and neither row lists that: no test runs makeMasterTraceEngine against the reference on an IC circuit.
- **Evidence:** ReferenceKernels.cpp memoryLevels has cases for DFlipFlop, TFlipFlop, JKFlipFlop, SRFlipFlop, DLatch and SRLatch. Ledger P5.6 (line 72): "memory kernels for all six kinds in ReferenceKernels". Plan line 1067: "Every combinational kernel, and the IC flattening, on every mix of levels ...". git grep makeMasterTraceEngine appears only in TestReferenceKernels.cpp (single gates and a D flip-flop) and TestRandomCircuit.cpp (no reference).
- **Fix:** Close P5.5's reference part. Merge its open list into P5.5b and add the IC-flattening-against-master check (levels, file-backed ICs, after P5.4d for nested ones), shown failing by a pin-order mutant.
- **Verifier:** P5.5's row (ledger line 69) still says "Open: the T, JK and SR flip-flops and the SR latch in the reference and the sweep". P5.6 (line 72) records "memory kernels for all six kinds in ReferenceKernels", and ReferenceKernels.cpp's switch covers all six (lines 94-133, 250-255). So "in the reference" is done. Only the sweep remains open: testMemoryIsMonotoneOffTheKeptClock covers the D flip-flop and D latch only. P5.5b (line 71) repeats the rest of the open list. Neither row names §4.5's first-bullet check of the IC flattening against master on levels. makeMasterTraceEngine is used only in TestReferenceKernels (single gates, a D flip-flop), TestRandomCircuit (no reference) and TestSimulationTraceSnapshot. No reference test runs master on an IC.
- **Corrected fix:** Close P5.5's reference part. Keep only P5.5b as the open list:
  - the T, JK and SR flip-flops and the SR latch in the sweep;
  - master on memory kernels and on Mux, Demux and truth tables;
  - the mutation of the monotonicity checks;
  - the IC flattening against master on levels: file-backed ICs now, nested ones after P5.4d. Shown failing by a pin-order mutant.

### TODO-A-10 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:49`
- **Quote:** The spec's input limits (`DEVELOPER_GUIDE.md`, "at most 11 inputs" and "at most 5") are the generator's cap (`RandomCircuit.cpp:30`), not checked against the wiring or the editor; an 8-data Mux's editor limit is not checked
- **Problem:** The premise is false at 05-semantics, and already was on 04-ics-and-format. The limits come from the element descriptors (Mux maxInputSize 11; JK and SR 5; gates and truth table 8), and every path enforces them:
  - the loader refuses a count above the maximum;
  - setPortSize ignores one;
  - the editor and the shortcuts bound by maxInputSize.

  The generator's kMaxNodeInputs (11) never binds, because no type's maximum exceeds it. The row's check ("a wiring one input over the stated limit is refused") can be closed by citing these sites; no new mechanism is needed.
- **Evidence:** Mux.cpp:18 `.maxInputSize = 11`; JKFlipFlop.cpp:14 and SRFlipFlop.cpp:14 `.maxInputSize = 5`. ElementSerializer.cpp:653 `if (element.inputSize() > element.maxInputSize()) throw PANDACEPTION(...)` (validatePortCounts, an ancestor of 04-ics-and-format by git log -S). Element.cpp:905. SelectionCapabilities.cpp:72. PropertyShortcutHandler.cpp:82. RandomCircuit.cpp:382 `std::min(element->maxInputSize(), kMaxNodeInputs)`.
- **Fix:** Rewrite P5.2a: the spec's limits are the descriptors' maxima, enforced at load (validatePortCounts) and edit. Its check is a test that a file one input over the maximum is refused. Have the spec cite the descriptor, not the generator.
- **Verifier:** The descriptors are Mux.cpp:18 .maxInputSize = 11 (8 data + 3 select, since muxSelectLines(11) = 3), JK and SR flip-flops 5, D and T flip-flops 4, and gates and truth tables 8. Every path enforces them:
  - the loader: ElementSerializer::load calls validatePortCounts (ElementSerializer.cpp:247), which throws PANDACEPTION above the maximum (653-657), ICs exempt;
  - setPortSize ignores out-of-range sizes (Element.cpp:905);
  - the editor clamps to maxInputSize (App/UI/SelectionCapabilities.cpp:72);
  - the shortcut handler bounds it too (PropertyShortcutHandler.cpp:82).

  kMaxNodeInputs = 11 (RandomCircuit.cpp:30) never binds, because no type with outputs exceeds 11 (Display14 and Display16 have 15 and 17 inputs but no outputs, matching the guide's "a node with outputs"). P5.2a's premise ("the generator's cap ... not checked against the wiring or the editor") is false. So is the validation row (ledger line 172, "no engine check was found").
- **Corrected fix:** Rewrite P5.2a and correct line 172. The guide cites the descriptors' maxima, enforced at load (validatePortCounts) and edit (setPortSize, SelectionCapabilities). The check becomes a test that a file one input over a type's maximum is refused at load, broken once by removing the throw. The editor's Mux limit is named as 11 inputs (8 data).

### TODO-A-13 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:55`
- **Quote:** | P5.3e | The walks: temporal windows, the 25 µs grid, settles with budgets 0 to 7, mode switches and edits, a failure report of the last ten operations (§4.3) | todo | |
- **Problem:** P5.3e has no "shown to fail", and within plan 5 nothing can fail on its walks.
  - TraceEngine offers only step(): no tick to a time, settle, mode switch or rebuild.
  - The only TraceEngine is master's, which has no temporal mode.
  - The reference is not a TraceEngine.

  The walk's "what differed" therefore compares nothing until plan 6's lockstep (P6.9). The grid's stated purpose, catching a strict-clock mutant, likewise needs a second engine.
- **Evidence:** TraceEngine.h: `virtual void step() = 0;`, `timerRuns()` and `observed()` only, and a single factory makeMasterTraceEngine. Plan 6 ledger P6.9: "The lockstep, IC internals by place, and plan 5's hand-written cases on it". RandomCircuit.h:115 randomCircuitWalk takes a TraceEngine and only steps inputs.
- **Fix:** Either move the walk's comparison to plan 6 (P6.9) and keep P5.3e as generator work checked by coverage counts, or name a plan-5 check that can fail on a walk, such as a copy resuming mid-walk matching the uninterrupted run, or the exact rounds per step. In either case, state the TraceEngine extension it needs.
- **Verifier:** P5.3e's row (ledger line 55) has an empty Commits cell and no "Shown to fail". Its premise ("the rest needs the reference (P5.4 to P5.8) and the mode switch") is now stale: those rows are done, and ReferenceSimulator has tickTo, rebuild and setMode (h:122, 143, 147). TraceEngine.h has only step(), timerRuns() and observed(), and one factory, makeMasterTraceEngine. Master has no temporal mode, and the reference is not a TraceEngine (that is P5.14, slice 4). randomCircuitWalk takes a TraceEngine and only steps inputs (RandomCircuit.h:110-115). So within plan 5 the walk's "what differed" has nothing to compare against. The grid's purpose, catching a strict-clock mutant, needs a second engine or an oracle. P5.3g already records that the grid sentence lacks evidence.
- **Corrected fix:** Restate P5.3e as generator work with coverage counts. Name a plan-5 check that can fail on a walk: the reference's copy resuming mid-walk equals the uninterrupted run (its value-type promise, ReferenceSimulator.h:46-48), or the walk's settles checked by §4.6 and §4.9. Name the TraceEngine extension it needs (tickTo, settle(budget), setMode, rebuild) and its dependency on P5.14. Leave the cross-engine comparison to P6.9.

### TODO-A-14 (confirmed; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:73`
- **Quote:** The four tests are in (`testClockUnknownThenActiveMayRise`, `testTagChangeIsNoEvent`, `testTripLetsTheLogicSettleBeforeMemorySamplesIt`, `testUnconnectedIcInputReadsItsInnerLevel`), each broken once by the subagent (M5, M6, T6, P5.4c's). Left: §4.4's list, amended with P5.6b's ruling
- **Problem:** P5.6a's "doing" status is not true. Its own scope, the four K22 tests, is complete. What it calls "left" is P5.6b's work, which P5.6b's row already lists ("§4.4 amended, the reference changed, its JK, counter and loop-transient cases rewritten"), and that waits on an open decision. Every other §4.4 case has a test (checked by slot name against TestReferenceSimulator.h, including "a pulsing clock rises while its data falls" inside testPulsingClockMayRiseAtAnyStep).
- **Evidence:** Ledger line 74, P5.6b: "Then: §2.7, §2.15 and §4.4 amended, the reference changed, its JK, counter and loop-transient cases rewritten, and the L mutants rerun". TestReferenceSimulator.h:19-107 lists 71 slots covering §4.4's bullets.
- **Fix:** Mark P5.6a done with its three commits, and leave the §4.4 amendment to P5.6b alone.
- **Verifier:** P5.6a's scope is its four K22 tests. All four exist (testClockUnknownThenActiveMayRise, testTagChangeIsNoEvent, testTripLetsTheLogicSettleBeforeMemorySamplesIt, testUnconnectedIcInputReadsItsInnerLevel, all in TestReferenceSimulator.h's 71 slots), each broken once per the row. Its "Left: §4.4's list, amended with P5.6b's ruling" is exactly P5.6b's own "Then: §2.7, §2.15 and §4.4 amended, the reference changed, its JK, counter and loop-transient cases rewritten". I spot-checked §4.4's bullets against the slot names: every bullet has a slot or a TestReferenceNetlist case. "A pulsing clock rises while its data falls" is inside testPulsingClockMayRiseAtAnyStep (TestReferenceSimulator.cpp:735-759, its falling-data flip-flop). The ledger log line 430 also says P5.28a and P5.36a "close with P5.6a", so closing P5.6a closes those too.
- **Corrected fix:** Mark P5.6a done (b6ccdde61, ec8d9dda6, c2dbcb08a), and close P5.28a and P5.36a with it as the log says. Leave the §4.4 amendment to P5.6b alone.

### TODO-A-18 (confirmed; low; doc; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1261`
- **Quote:** ## 5. Steps and slices
- **Problem:** §5's slice tables omit 23 ledger rows, so those rows have no slice. Fourteen belong to slices 1-3: P5.2a, P5.3f, P5.3g, P5.4f, P5.4g, P5.4h, P5.4i, P5.4j, P5.5b, P5.6e, P5.6f, P5.6g, P5.7e, P5.7f and P5.8c. The other nine are P5.13a, P5.19a, P5.30i, P5.38a, P5.42c, P5.42d, P5.43b and P5.43c. Several of the missing rows (P5.4h, P5.4i, P5.6f, P5.8c) are cross-item rulings that gate slice 3, which the slice order cannot show while they are unplaced.
- **Evidence:** comm of the IDs in the ledger table against the IDs in plan lines 1261-1366: "P5.13a P5.19a P5.2a P5.30i P5.38a P5.3f P5.3g P5.42c P5.42d P5.43b P5.43c P5.4f P5.4g P5.4h P5.4i P5.4j P5.5b P5.6e P5.6f P5.6g P5.7e P5.7f P5.8c" are absent from §5.
- **Fix:** Add each missing row to §5 with its slice. Place the package rulings (P5.4h, P5.4i, P5.6f, P5.8c) before slice 3.
- **Verifier:** I compared the ledger's row IDs with §5's tables (plan "## 5. Steps and slices" to "## 6"). 23 rows are absent: P5.13a, P5.19a, P5.2a, P5.30i, P5.38a, P5.3f, P5.3g, P5.42c, P5.42d, P5.43b, P5.43c, P5.4f, P5.4g, P5.4h, P5.4i, P5.4j, P5.5b, P5.6e, P5.6f, P5.6g, P5.7e, P5.7f and P5.8c. Slice A's table lists its sub-rows individually (P5.30a-h, P5.42a/b, P5.43a and others), so the omitted P5.30i, P5.38a, P5.42c/d and P5.43b/c are real gaps, not covered by a range. The finding miscounts its split: the first group has 15 rows, not 14, and the second has 8, not 9. The total of 23 is right.
- **Corrected fix:** Add the 23 rows to §5 with their slices. Place the package rulings (P5.4h, P5.4i, P5.6f, P5.8c, and P5.6e, P5.4d's B/C ruling) before slice 3, and list the slice A follow-ups (P5.30i, P5.38a, P5.42c/d, P5.43b/c) in slice A's table.

### TODO-B-9 (confirmed; low; history; both work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:106`
- **Quote:** | P5.21 | No subset mask wider than its type: a settle the work limit could never cover takes the next tier first (§7) | todo | | Asserted; a test with more events than the limit covers |
- **Problem:** P5.21's guard and its test were committed under P5.6 and carry the P5.21 tag, but the row is still todo with no commit. P5.22 is likewise partly done: the constants are pinned and the moving-input cap is tested at and one above its value. P5.19a only flags the stale validation table, not these rows.
- **Evidence:** ReferenceSimulator.cpp:966-971: '... so a count of events the work limit could never cover goes to the next tier before any mask is formed (P5.21)' / 'if ((count > 30) || ((qint64{count} << (count - 1)) > iteration.limit()))'. `git log -S'before any mask is formed'` gives b88ac7259 '(P5.6)'. TestReferenceSimulator.cpp:1044-1047 testLoopPastBothLimitsTakesTheFallback: 'sixteen events, which no search within the work limit covers ... (§2.7, P5.21)'. Lines 1070-1071 test kMovingInputs and kMovingInputs + 1. Ledger P5.6 notes: 'the budget, the ordered-event count, the moving-input cap and the work limit are pinned to the spec's numbers'.
- **Fix:** Record b88ac7259 in P5.21. Close it once a mutant (the guard removed) is shown to fail, or mark it doing. In P5.22, say which caps are already pinned and which still need the below/at/above tests.
- **Verifier:** `git log -S'before any mask is formed'` gives b88ac7259 '(P5.6)'. ReferenceSimulator.cpp:966-971 carries '(P5.21)' and the guard 'if ((count > 30) || ((qint64{count} << (count - 1)) > iteration.limit()))'. testLoopPastBothLimitsTakesTheFallback (TestReferenceSimulator.cpp:1044-1063) cites P5.21. Yet ledger:106 has P5.21 as todo with no commit. For P5.22, kMovingInputs is tested at its value and one above (:1070-1071), and the budget, ordered-event count and work limit are pinned (P5.6's notes, ledger:72), but no below/at/above case exists for each. One refinement to the fix: the 16-event test reaches the guard's work-limit half (16 << 15 = 524,288 > 2^18), not its width half (count > 30). With the guard removed, 2^16 masks still fit, and the search's own iteration limit would probably still send it to the fallback. So the existing test may not fail when the guard is removed. Only a mutant run can settle that: remove the guard, then `./build/test_wiredpanda TestReferenceSimulator testLoopPastBothLimitsTakesTheFallback`.
- **Corrected fix:** List b88ac7259 in P5.21 and mark it doing. Run the guard-removed mutant. If the 16-event case still passes, add a case that only the guard covers, for example a unit check that more than 30 events return the next tier before any 1 << count is formed. Close P5.21 only then. In P5.22, say which caps are pinned and which still lack the below/at/above cases.

### TODO-B-11 (confirmed; low; reference; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.cpp:180`
- **Quote:** bool atMostInFlatOrder(const Status a, const Status b)
  {
      return (a == b) || (a == Status::Unknown);
  }
- **Problem:** The monotonicity sweep that P5.20's proof relies on ('Its premise, monotone kernels in the flat order, is what the sweep of §4.5 checks') does not use the spec's flat order. The spec puts Unknown below both levels and says 'A tag changes no order', so Error ranks with Unknown. The reference's order makes Error incomparable with the levels, so the sweep never checks a pair where an input moves between Error and a level, which is exactly what P5.20's 'with Error values' needs.
- **Evidence:** Spec, Values and Time: 'In their order Unknown is below the two levels ... A tag changes no order.' My model order.py over the reference's readBothWays tag rule prints: 'and2 pairs ref-order 49 spec-order 100 spec-only (never swept) 51 spec-order violations 0', 'mux pairs ref-order 343 spec-order 1000 spec-only (never swept) 657 spec-order violations 0'. The gates are monotone in the spec's order today; the sweep just never asks about those pairs. TestReferenceKernels::testRuleIsMonotoneInTheFlatOrder uses atMostInFlatOrder.
- **Fix:** Sweep in the spec's order (Error with Unknown, below the levels), or sweep both orders. In P5.20, name that sweep as the premise check, and extend it to the Mux, Demux and truth table (P5.5's open list).
- **Verifier:** ReferenceKernels.cpp:180-183 is quoted exactly: '(a == b) || (a == Status::Unknown)'. The spec (DEVELOPER_GUIDE 'Values and Time', dg:962-965; PLAN_05:132-133) says 'Unknown is below the two levels ... A tag changes no order', which puts Error, as a tagged Unknown, below the levels too. The sweep in TestReferenceKernels.cpp:105-123 includes Error in its vectors (everyVector, :40) but never pairs Error below a level. My model order.py, an AND2 by the both-ways tag rule, printed 'and2 ref 49 spec 100 spec-only 51 violations 0'. So half the pairs are never swept, and the gate is monotone on them today. Low severity, but P5.20's premise (PLAN_05:1531, 'monotone kernels in the flat order') relies on this sweep. The Mux, Demux and truth-table gap is already P5.5b (ledger:71), so only the Error-order part is new. No flat-order or atMostInFlatOrder hit in ANALYSIS or REVIEW.

### TODO-B-12 (confirmed; low; doc; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1615`
- **Quote:** The round barrier and the ternary loop settle are plan 6's core work too, and the narrow fix (P5.D29) takes part of it onto this branch; plan 6's P6.5 and P6.14 overlap it.
- **Problem:** §9 still hands plan 6 the narrow fix. P5.D29 was superseded by P5.D30 on 2026-11-09 and P5.30b1 dropped, and the engine change is now P5.30b6, derived from the reference. ANALYSIS_05's spec-change list corrects §3.3, §7 and §8's risk row, but not this §9 sentence, so the analysis is incomplete here.
- **Evidence:** PLAN_05 P5.D29: 'Superseded on 2026-11-09 by P5.D30: N7 refutes the design as probed.' Ledger line 121: '| P5.30b1 | ... | dropped |'. ANALYSIS_05_corrections.md:1839: 'PLAN_05 §3.3 status, §7, and §8's risk row: ... remove the stale 'narrow fix chosen and gated by N7''. §9 is not listed.
- **Fix:** Rewrite the §9 sentence for P5.D30 (the engine fix P5.30b6 checked against the reference; plan 6's switch replaces it) and add §9 to ANALYSIS's spec-change list.
- **Verifier:** PLAN_05:1615-1617 reads 'The round barrier and the ternary loop settle are plan 6's core work too, and the narrow fix (P5.D29) takes part of it onto this branch; plan 6's P6.5 and P6.14 overlap it.' P5.D29 was superseded by P5.D30 (PLAN_05:224, 819 R3), and P5.30b1 is dropped (ledger:121). ANALYSIS_05's specChanges list (:1839-1842) names §3.3, §7, §8's risk row and §9's plan-8 bullet, but not this plan-6 sentence of §9. So the analysis is incomplete here.

### TODO-B-13 (confirmed; low; doc; both work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1258`
- **Quote:** Still open under this step: a mutation check of each audit finding's test, broken once and shown to fail (P5.32a); the warnings of §7 (P5.37); the preset and clear release at an edge (P5.30d); the invalid element's display (P5.43).
- **Problem:** §4.16's open list is stale. P5.32a is done (run 2026-11-11). The unit tests that run found missing (P5.32c, todo) are not listed, and neither are the other open four-state rows the review found under this step (P5.29a, P5.30e to P5.30h).
- **Evidence:** Ledger line 138: '| P5.32a | Mutation check of each audit finding's test ... | done |'. Line 139: '| P5.32c | Unit tests the mutation check (P5.32a) found missing ... | todo'.
- **Fix:** Replace P5.32a with P5.32c in §4.16's open list and add the other open four-state rows.
- **Verifier:** PLAN_05:1258-1259 still lists 'a mutation check of each audit finding's test ... (P5.32a)' as open, but ledger:138 has P5.32a 'done' (run 2026-11-11), and the follow-up P5.32c (ledger:139) is todo and not listed. The other four-state rows open under this step are not listed either: P5.29a (:117) and P5.30e to P5.30h (:129-132). No §4.16 hit in ANALYSIS or REVIEW.

### TODO-B-14 (confirmed; low; doc; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:13`
- **Quote:** **Open decisions (for the user):**

  1. P5.6b: a zero-delay loop's event (plan §3.8, K25).
- **Problem:** The open-decisions list has only P5.6b. Rows in this half that wait on the user are missing: P5.13a ('The choice is the user's ... rule §4.10's ground truth'), and the landing of P5.24, P5.27 and P5.33 (TODO-B-1). The header also says the branch is '74 commits above' its base; it is 116.
- **Evidence:** Ledger line 97 (P5.13a): 'The choice is the user's, or it is made as the more proper one. Analysed 2026-12-10: ... rule §4.10's ground truth'. `git log --oneline 04-ics-and-format..05-semantics | wc -l` gives 116, against the header's 'from `04-ics-and-format` at `36433e9da` ..., 74 commits above it'.
- **Fix:** List P5.13a's ruling and the carried rows' disposition under the open decisions, and update the commit count.
- **Verifier:** The list is even less complete than the finding says. Ledger:14-20 lists only P5.6b. Rows waiting on the user that it omits: P5.13a (:97, 'The choice is the user's ... rule §4.10's ground truth'); P5.4f (:64, 'Open decision for the user: must the reference read embedded ICs'); P5.35 (:143, 'the user's, after P5.34's count'; its validation row :219 says 'stays with the user (open decisions)'); P5.6e (log :436, 'New row P5.6e, an open decision'); and P5.6f's package-A ruling (:78). The carried rows of TODO-B-1 belong there too. The header (:11) says '74 commits above it'. `git rev-list --count 04-ics-and-format..05-semantics` now gives 117 (tip fa3e238fb), 116 when the reviewer counted.
- **Corrected fix:** List every row awaiting the user under the open decisions: P5.4f, P5.6e, P5.6f (package A, and B to D from ANALYSIS_05), P5.13a, P5.35, and the disposition of P5.24, P5.27 and P5.33. Update the commit count, or drop it from the header so it cannot go stale.

### TODO-B-15 (confirmed; low; doc; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1489`
- **Quote:** Cascades: the counters' embedding circuits are
    regenerated (the CPU levels), and no other IC embeds them.
- **Problem:** P5.D27 contradicts itself, and the generators contradict it: no circuit embeds either counter, so no CPU-level circuit was regenerated. Plan 6 §2.14 still relies on regenerating embedders.
- **Evidence:** `git grep -l -E 'up_down_counter_4bit|modulo_counter_4bit' 05-semantics -- 'Tests/Integration/IC/Generators/*.py'` finds only create_level5_modulo_counter_4bit.py, create_level5_up_down_counter_4bit.py and ic_builder_helpers.py. 779db7659 touches only the two components, their generator and helpers, and their tests. The ledger's P5.42 note: 'no other IC embeds these counters'.
- **Fix:** Drop '(the CPU levels)' and 'embedding circuits are regenerated' from P5.D27.
- **Verifier:** PLAN_05:1487-1489 says 'Cascades: the counters' embedding circuits are regenerated (the CPU levels), and no other IC embeds them'. That contradicts itself. `git grep -E 'up_down_counter_4bit|modulo_counter_4bit' 05-semantics` over the generators, the components' .panda files and Examples finds only the two counters' own generators and ic_builder_helpers.py:816, the modulo generator's output name. No level-6 to level-9 generator mentions counter_4bit. 779db7659 touches only the two components, their generator and helpers, and their tests. Ledger P5.42 (:153) says 'no other IC embeds these counters'. On the plan 6 side the finding overstates slightly: PLAN_06:408-409 already adds '(on the branch nothing else embedded them ...)'. Its P6.25 and goldens text is TODO-B-2's matter.

### HIST-BUILD-07 (partly; high; test; done work; at the tip: live)

- **Where:** `MCP/Client/tests/test_advanced_sequential_logic.py:77`
- **Quote:** "description": "Initial state - Enable low (no change)",
                  "inputs": [False, False],
                  "outputs": [False, True],  # Assume initial state Q=0, ~Q=1
- **Problem:** The MCP integration test still pins the power-on that cf0938d5a removed (P5.40: combinational outputs power on Unknown). Its fixture is a cross-coupled NOR latch built from gates (mcp_test_fixtures.py SR_LATCH_CIRCUIT), with S = R = EN = 0 from power-on. Under the spec that latch reads Unknown, so ~Q is not True and the test fails. Only macos-26 reached the MCP step, because its build succeeds; every other job stopped at the build, so this failure is hidden there. P5.40's consequences and P5.41 list the JK fixture, the ring oscillators and the counters, but not this test. No row covers it.
- **Evidence:** Job 149632044449 (macos-26 Qt6.12.0), step MCP Integration Test: "Transition 0: Initial state - Enable low (no change)" then "❌ Transition 0: output1 expected True, got False", "🔴 test_sequential_sr_latch_validation FAILED", "Total Tests: 108 Passed: 107 Failed: 1", "##[error]Process completed with exit code 1." The same job's ctest passed 236 of 236. `git grep -iE 'mcp integration|test_advanced_sequential|sr_latch_validation' 05-semantics -- .claude/PLAN_05_semantics.md .claude/LEDGER_05_semantics.md` finds nothing.
- **Fix:** Change the test to follow §2.4: transition 0 resets the latch (S=0, R=1, EN=1) before checking the hold, or it expects Unknown at power-on. Fold the change with the other F5 consequences (cf0938d5a/P5.41), add the MCP test to P5.40's consequences, and run MCP/Client's ruff, pyright and mypy as CLAUDE.md asks.
- **Verifier:** The failure is real, and the quote is exact at test_advanced_sequential_logic.py:75-80. But 'Only macos-26 reached the MCP step' is wrong: macos-15 (job 149632044627) also logs `Transition 0: output1 expected True, got False` and `test_sequential_sr_latch_validation FAILED`. 585e57705's CI_FAILURES file, failure 5, already records it at the tip, with a wider cause. Every client output check reads the boolean `value` (mcp_circuit_builder.py:192, mcp_validation.py:140, test_circuit_topology.py:457), and the server sets it to `status()==Active` (ElementHandler.cpp:704-711). So Unknown reads as False: that is why output0 (Q, Unknown) 'passed' its False. The proposed 'expect Unknown' cannot be expressed through that reader. There is still no ledger row.
- **Corrected fix:** Make the client's readers compare `status` (four states), each shown failing once. Then change this test's first row to expect unknown on both outputs, in cf0938d5a. Add the MCP test to P5.40's consequences, and give the reader defect a ledger row, as 585e57705 proposes (the reader change on plan 2's line). Run ruff, pyright and mypy on MCP/Client.

### LEDGER-1 (partly; high; build-ci; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:414`
- **Quote:** Built on the debug preset only; the `-O3 -Werror` compile is left to CI.
- **Problem:** CI on the pushed tip fails in four workflows, every failure caused by a plan 5 commit. The ledger records no CI run for any row or slice and does not mention the failures. (1) GCC -Werror: Tests/Common/ReferenceSimulator.cpp:284 and :308 `QVector<bool> visited(count, false)` and `QVector<int> component(count, -1)` raise stringop-overflow, the CLAUDE.md pitfall whose fix is std::max(0, count) (b6ccdde61). :1239 `*next` raises maybe-uninitialized on a std::optional (ebb2393f5). (2) MSVC C4334 at :973, `(1 << count)` (b88ac7259). (3) ruff E501 at Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235 (779db7659). (4) doxygen: runMemory's `element` and `step` params are undocumented, KernelLogic.cpp:166 (506c9cda7/9f168bd01). (5) The macOS MCP integration test test_sequential_sr_latch_validation fails: it expects master's power-on Q=0, ~Q=1 for a gate-built SR latch, which P5.40 (cf0938d5a) made Unknown. That is an MCP path the power-on change missed.
- **Evidence:** gh run list --branch 05-semantics: 42dae3660 Build failure, Lint failure, API docs failure (runs 48681155332, 48681155168, 48681155306). Failed jobs: all ubuntu/windows/arm/i386 Build steps, plus MCP Integration Test on macos-26 and macos-15. Logs: 'ReferenceSimulator.cpp:1239:25: error: ... may be used uninitialized [-Werror=maybe-uninitialized]'; 'qarraydataops.h:73:22: error: ... [-Werror=stringop-overflow=]' inlined from zeroDelayLoops at ReferenceSimulator.cpp:284:39 and :308:37; 'ReferenceSimulator.cpp(973): warning C4334'; 'E501 Line too long (121 > 120) --> create_level5_up_down_counter_4bit.py:235'; 'KernelLogic.cpp:166: error: The following parameters of ...runMemory... are not documented'; '❌ Transition 0: output1 expected True, got False ... test_sequential_sr_latch_validation FAILED' (MCP/Client/tests/test_advanced_sequential_logic.py:77-80, 'Assume initial state Q=0, ~Q=1'). The same workflows on 04-ics-and-format's tip 0dc09d998 pass, apart from one Windows Test step. git blame maps each failing line to the commits named.
- **Fix:** Fix each cause in the commit that introduced it (std::max(0, count) at :284/:308; initialise or restructure the optional at :1239; 1LL << / qsizetype at :973; wrap line 235; document element and step; update the MCP SR latch test for the Unknown power-on, or give it a reset). Then record the green CI run in the rows and the log, and add a row for each failure until it is fixed.
- **Verifier:** The failures are real. At 05-semantics, RS.cpp:284 `QVector<bool> visited(count, false);`, :308 `QVector<int> component(count, -1);`, :973 `QVector<QVector<LoopPoint>> reached(1 << count);` and :1239 `runInstantAt(*next, ...)` are as quoted. Line 235 of create_level5_up_down_counter_4bit.py is 121 characters. runMemory's doc comment at KernelLogic.cpp:162ff has \param for inputCount, history and sampling but none for element or step. MCP/Client/tests/test_advanced_sequential_logic.py:78 still expects `[False, True]  # Assume initial state Q=0, ~Q=1`, and no commit in 04..05 touches MCP/. The finding overstates in three ways. (a) The tip has moved to 4c225761b, which adds .claude/CI_FAILURES_restack_20261210.md. That file traces every one of these failures to its commit and proposes a fix for each, so 'does not mention the failures' no longer holds for the branch. The ledger itself still has no row or log line for them, and that part remains a defect ('nothing in prose only'). (b) It misses one failure: the Debian i386 -Werror=null-dereference at RS.cpp:712/716 (`values.first()` in agreed()). (c) 'An MCP path the power-on change missed' is wrong. The engine's MCP path is correct. Only the test's expectation was not updated: get_output_value returns the status beside a value that reads False for Unknown.
- **Corrected fix:** Give each CI failure a ledger row (or one row pointing at CI_FAILURES_restack_20261210.md), closed when the fold is pushed and a green run is recorded. Fold each fix into its commit, as the CI doc proposes. At 284/308, keep sizes and indices as qsizetype in zeroDelayLoops, or use CLAUDE.md's std::max(0, count), checked with a g++-13 -O3 compile. At 973, use `qsizetype{1} << count`. At 1239, read seedsDue() once and dereference next only under `if (next)`. At 712/716, state agreed()'s non-empty precondition as an invariant. At line 235, wrap the call (779db7659). Add \param element and \param step. In cf0938d5a, the MCP SR-latch table expects Unknown on both outputs and compares `status`, not `value`.

### OPEN-3 (partly; high; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:126`
- **Quote:** | P5.30b6 | The engine fix for the stack's loop timing, derived from and checked against the reference's rounds and loops (P5.D30) ... | blocked | | On P5.6 and P5.7.
- **Problem:** P5.30b6 says it is blocked on P5.6 and P5.7, but both are done. What actually blocks it is the reference's inability to read the stack, and the stack's answer depending on P5.6b. The stack interface instantiates level6_stack_pointer_8bit, which nests eight wired level1_d_flip_flop components. Under P5.4d the reference builds those nested ICs with no ports and stops with qFatal. The ring through Q, the adder, the hold mux and D is one zero-delay loop with the master-slave latches, the same shape as K25's counter, so under §2.7 as written it reads Unknown at every edge. That makes §3.6 R3 ("The stack's ten top-level ICs are file-backed (probe), so the reference flattens them (P5.4a)") and P5.D30's basis false. ANALYSIS:1806 notes "R3's basis is stale on this, and that gets a new row", but no row was added, and P5.30b6, R3 and P5.D30 are unchanged.
- **Evidence:** git show 05-semantics:Tests/Integration/IC/Generators/create_level6_stack_memory_interface.py:121 (`instantiate_ic("level6_stack_pointer_8bit"`); create_level6_stack_pointer_8bit.py:95-96 (`instantiate_ic("level1_d_flip_flop"`) and :215-221 (ff -> adder A[i], adder Sum -> hold mux, ff -> mux In0). Ledger P5.4d (line 62) names the stack pointer as blocked. PLAN_05_semantics.md:819 (R3) and :1499-1503 (P5.D30 basis). P5.6 and P5.7 are marked done (ledger lines 73 and 80).
- **Fix:** Mark P5.30b6 blocked on P5.4d and on the P5.6b ruling (package A). Correct R3 and P5.D30's basis: the ICs are file-backed, but the reference cannot read them until P5.4d lands. Add the row ANALYSIS:1806 asks for.
- **Verifier:** The core claims hold. P5.30b6 (line 126) is 'blocked' "On P5.6 and P5.7", and both of those rows are done (lines 72 and 80). The stack nests a nested IC: create_level6_stack_memory_interface.py:121 instantiates level6_stack_pointer_8bit, and that file's lines 95-96 instantiate eight wired level1_d_flip_flop ICs. P5.4d (line 62) lists the stack pointer among the circuits its qFatal blocks. R3 (plan:819) and P5.D30's basis (plan:1499-1503) still say the reference flattens the stack. ANALYSIS:1806 asked for a new row, and none was added. One sub-claim is overstated: "reads Unknown at every edge" is not shown and does not hold for every edge. When Push = Pop = 0, the hold mux (generator :219, :223) feeds D from Q, and K25 (plan:904-905) says a register that holds through a Mux follows its textbook. Only push and pop edges, where D = Q±1 comes back through the adder, are counter-shaped. That makes the dependence on P5.6b likely, but nothing has run it.
- **Corrected fix:** Mark P5.30b6 blocked on P5.4d and on package A's P5.6b ruling. Correct R3 and P5.D30's basis: the top-level ICs are file-backed, but their nested level-1 flip-flops cannot be read until P5.4d lands. Add the row ANALYSIS:1806 asks for. Leave the stack's push and pop edges as an expectation to measure once P5.4d is done, not a stated result.

### TODO-B-1 (partly; high; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:113`
- **Quote:** | P5.27 | The reset source in the reference, its draws and its tests, with plan 6's element type (§7) | todo | | Carried by plan 6; closed here when that step lands |
- **Problem:** Three plan-5 rows can only close during plan 6. Under PLAN_rules, plan 6 cannot start until plan 5 has landed, and plan 5 cannot land while those rows are open, so the plans deadlock. The rows: P5.27 (closed when plan 6's step lands), P5.24 (the work limit, 'Set by plan 6's timing of P5.18's loops') and P5.33 ('needs the stamp's resolution, which plan 6 sets (P6.33)'). §5's slice table even gives P5.27 the slice '6 (carried)', and plan 5 has no slice 6. The ledger's open decisions list none of this.
- **Evidence:** PLAN_rules.md §1: 'A plan **lands** when its branch is finished: every row done or dropped' and 'each starting once the one before it has landed'. Ledger line 109 (P5.24): 'Set by plan 6's timing of P5.18's loops'. Line 141 (P5.33): 'needs the stamp's resolution, which plan 6 sets (P6.33)'. PLAN_05:1314: '| P5.27 | ... | 6 (carried) |'. PLAN_06 already owns the work: P6.14 ('the work limit set, in the spec first'), P6.15/§2.10 ('plan 5's reference reading it, with its draws in the random circuits (P5.27)') and P6.33 (the stamp, 'P5.33').
- **Fix:** Ask the user to rule on each row (dropping needs the user's decision). Either drop P5.24, P5.27 and P5.33 from plan 5 as carried by P6.14, P6.15 and P6.33, each named in plan 6's row, or redefine their plan-5 part so it can close without plan 6. List the choice under the ledger's open decisions.
- **Verifier:** The rows are as quoted. Ledger:109 (P5.24) says 'Set by plan 6's timing of P5.18's loops', :113 (P5.27) says 'Carried by plan 6; closed here when that step lands', and :141 (P5.33) says 'needs the stamp's resolution, which plan 6 sets (P6.33)'. PLAN_05:1314 gives P5.27 the slice '6 (carried)'. PLAN_rules:40 says 'A plan lands when its branch is finished: every row done or dropped'. So the rows do conflict with the rules, and the open-decisions list (ledger:14-20) names none of them. 'Deadlock' overstates it, though. The ledger's own log (:233-236) shows how the stack has handled this before: plan 5 started 'at the user's word ("start now"), before the rules' gate closed: P4.11 and P3.26 are todo, carried by plan 8's P8.15'. Carried rows are settled by the user's word, not by a freeze. Not recorded in ANALYSIS_05 or REVIEW_05 (no P5.27 hit; P5.24 appears there only as a dependency).
- **Corrected fix:** Put the three carried rows under the ledger's open decisions, citing the P4.11/P3.26 precedent. For each row the user picks one of two options: (a) dropped from plan 5 as carried, naming P6.14, P6.15 and P6.33, each of which names its P5 row back; or (b) split, so the plan-5 part closes on this branch. For example, P5.18's loops built and checked by the exact search, with the value timed in P6.14.

### TODO-B-2 (partly; high; plan; both work; at the tip: live)

- **Where:** `.claude/PLAN_06_core.md:478`
- **Quote:** | P6.25 | The counters' reset input, their embedders regenerated; the JK's reset helper (§2.14) | 7 |
- **Problem:** Plan 6 is out of step with the engine work plan 5 has already done. §9 says only that the counters' reset input is done and plan 6 does not take it, yet PLAN_06 still plans that work: P6.25, §2.14 'The counters ... gain a reset input through their generators', §2.13's goldens line and the risk row. Plan 6 also schedules other changes that plan 5 has already made, as master behaviours to drop or delete at the switch: 'Memory samples the previous evaluation's inputs (zero setup time)', 'the open-Unknown flag' and 'A non-level input writes Unknown into a memory element's published outputs' (§2.13 table), and 'the status operations that rank Error first' (Deleted). P6.31 still proposes how an LED or display draws a non-level, which P5.D37 ruled and P5.43a built. §9 names none of these.
- **Evidence:** Plan 5 made these changes. The counters: 779db7659 (generators and components). The edge-round rule: 819c68eb1 and 9f168bd01. Both-ways reading with no failing node: 506c9cda7, after which App/Element/ElementSimState.cpp's updateInputs says '// No input fails the node: every kernel reads an Unknown or Error input both ways' and no longer writes outputs. Tag-rule folds: 22b799047 (StatusOps.h, 'an Error is a tag on an Unknown, kept only when every deciding input carries it'). Output marks: b78c7ee63 (Led.cpp, PicturePresenters.cpp, OutputMark.h). The stale text is at PLAN_06:358, 391-393, 397, 406-410, 478, 550-551 and 573. PLAN_05:1614-1615: 'The two counters' reset input is done on this branch (P5.42), so plan 6 does not take it.'
- **Fix:** Amend PLAN_06 on this branch: cut P6.25 to the JK's reset helper; drop the counters from §2.14, the goldens line and the risk row; mark the three §2.13 table rows and the Error-first folds as already changed by plan 5 (what remains is deleting the code); point P6.31 at P5.D37. Extend §9 to list every master behaviour plan 5 has already changed, as it does for the counters.
- **Verifier:** PLAN_06 was last edited on this branch by 29877941f and 5fc7cbe93 (both 2026-11-03), before or alongside the engine commits, and was not updated afterwards. Most of the stale text is confirmed. PLAN_06:406-410 and :478 (P6.25) still plan the counters' reset input, which 779db7659 built. :392-393 describe the open-Unknown flag and the Unknown written into memory outputs as master behaviours dropped at the switch, but 506c9cda7 removed both: ElementSimState::updateInputs at 05-semantics only assigns m_inputs, '// No input fails the node...', and the old allowUnknown/shouldFail path at 04-ics-and-format is gone. :358 calls the folds 'the status operations that rank Error first', but App/Core/StatusOps.h:25 now applies the tag rule ('Error if every Unknown input carries the tag'). :550-551 (P6.31) still proposes a draw for a non-level, which P5.D37 and b78c7ee63 decided. One part is overstated: the §2.13 row 'Memory samples the previous evaluation's inputs (zero setup time)' (:391) still describes the engine at 05-semantics. P5.30c, 'take the settled data at the instant's end as the data history, not the last evaluation's', is todo (ledger:127), and KernelLogic.cpp:147-148 still samples from the kept history. Only the edge-round half of that row has changed (819c68eb1, 9f168bd01).
- **Corrected fix:** Amend PLAN_06 as proposed, but do not mark the memory-sampling row as changed. Mark it partly changed (the edge-round rule is on this branch; the sample refresh is P5.30c, still open) until P5.30c lands. Extend PLAN_05 §9 (:1609-1617) to list each master behaviour plan 5 has already removed (the open-Unknown flag, the memory-output write, the Error-first folds, the output marks), as it already does for the counters.

### HIST-BUILD-09 (partly; medium; build-ci; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:445`
- **Quote:** - 2026-12-10: Every branch rewritten (plan 1's ledger, 2026-12-10): the files of `.claude/` this plan cites renamed or
    merged where they were made; every hash cited re-mapped in every commit and message, this branch's own included. No
    application or test code changed.
- **Problem:** The only CI run that includes plan 5's code (push of 42dae3660) is red in Build (11 of 11 jobs), Lint and API docs, and the ledger has no line or row for it. Because test_utils fails first, the Linux GCC jobs (6.8.3, 6.12.0, arm, i386, mega unity, no-unity/PCH) never compiled wiredpanda_lib. So no GCC -O3 -Werror, GCC 13, i386 or compile-alone build has ever checked plan 5's App changes (22b799047, 506c9cda7, cf0938d5a, f2cee1f5b, 9f168bd01, d5a3721ba, 3de64b1b4, b78c7ee63, including the new OutputMark.h and the PicturePresenters changes). The only earlier green Build run on the branch (5c4da9abb, 2026-11-03) predates them. PLAN_rules §3 says a plan lands only on a green run; P5.43a's log line says the -O3 compile is 'left to CI'.
- **Evidence:** gh run list --branch 05-semantics: 2026-12-11 Build, Lint and API docs failure at 42dae3660; Exception inventory and Sanitizers success. Ubuntu job logs end at '[63/126]', '[65/126]', '[76/487]' and '[62/76]', with no 'wiredpanda_lib.dir' object in any of them (`grep -c 'wiredpanda_lib.dir/.*\.o'` gives 0 for every Linux job). `git grep -iE 'stringop|maybe-uninit|C4334|null-dereference|E501|48681155332'` over the plan, ledger, review and analysis files finds nothing.
- **Fix:** Add a ledger row and a log line for run 48681155332 that names each failure (HIST-BUILD-01 to 07). Fold the fixes into their commits, push, and treat the plan as not checked until a full green Build run has compiled wiredpanda_lib on GCC, including the no-unity/PCH job and the i386 -O3 job.
- **Verifier:** The missing ledger row and log line for run 48681155332 are real. The tip's 585e57705 records the run and every failure in .claude/CI_FAILURES_restack_20261210.md, but only in prose. The claim that no GCC compile-alone build has checked plan 5's App changes is false. The Sanitizers run 48681155282 at the same push succeeded: its asan and ubsan jobs use GNU 13.3.0 with ENABLE_UNITY=OFF and ENABLE_PCH=OFF (CMakePresets), compiled wiredpanda_lib (155 matching log lines) and TestReferenceSimulator.cpp, and passed 236 of 236 tests in both. So missing includes and the suite on Linux are covered. Only the -O3 -Werror release builds (GCC 13 x64 and arm), i386, MSVC and the mega unity build have never checked the App changes. The same error is in 585e57705's 'plan 5's C++ suite has run in CI only on macOS'.
- **Corrected fix:** Add a ledger row and a dated log line for run 48681155332 that point at the CI_FAILURES file's items, including HIST-BUILD-08's mega-unity ambiguity, which that file lacks. Correct the claim, in both the ledger and the CI_FAILURES file, that the suite ran only on macOS: the GCC 13 sanitizer jobs built without unity or PCH and passed. Then, after the folds, require a green Build run covering the release -O3, i386, MSVC and mega-unity jobs.

### KERNELS-5 (partly; medium; reference; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:219`
- **Quote:** const int selected = selectValue(bits, data, node.selectLines);
              return (selected < data) ? levelStatus(bits.at(selected)) : Status::Unknown;
- **Problem:** The reference's Mux, Demux and TruthTable kernels are line-for-line copies of KernelLogic's. Copied are muxSelectLines/demuxSelectLines (RefSim 180-197 = KernelLogic 444-460), selectValue (LSB first), the out-of-range Unknown, a demux's all-outputs Unknown, the MSB-first truth-table row, and rows taken from the app's own descriptor (RefSim:451 'qsizetype{1} << element->descriptor().maxInputSize'). Its readBothWays is also the same algorithm as KernelLogic::readBothWays. So §4.5's first two legs for these kinds (P5.5b: 'Mux, Demux and truth tables against master'; 'equals the merge of its readings') compare a copy with its original, and cannot fail on a shared mistake in select order, select-line count or row order. §4.6's exact rounds share these kernels too, which plan §4.6 justifies with 'the kernels, which §4.5 checks'. K20/P5.5a record the shared readBothWays for tags only.
- **Evidence:** git show 05-semantics:Tests/Common/ReferenceSimulator.cpp lines 179-249 against App/Simulation/KernelLogic.cpp lines 136-145, 342-387, 444-460: identical formulas and bit orders. Only the gates have an independent closed form (StatusOps), and they match the rule over 0 mismatches (model.py gates).
- **Fix:** Write the reference's routing kernels from an independent ground truth. Derive the select order from the port names (Mux S0..S2, Demux S0..), derive the truth-table row from the editor's layout (ElementEditor.cpp:931, 256*column+row) or from a hand-written table, and write the select-line count from the element's port attributes, not KernelLogic's formula. Add hand-written cases per kind (a 5-input Mux, a 3-output Demux, a 3-input table), each broken once. Amend P5.5b to require them.
- **Verifier:** The copying is real. RefSim:179-208 (muxSelectLines, demuxSelectLines, selectValue LSB-first) is identical to KernelLogic.cpp:136-145 and :444-460. The mux/demux/truth-table lambdas at RefSim:219-246 match KernelLogic.cpp:342-387, including out-of-range Unknown, demux Unknown on every output, the MSB-first row and rows from descriptor().maxInputSize (RefSim:451). So P5.5b's planned 'against master' leg is tautological for these kinds, and §4.6's shared kernels inherit any shared mistake. The proposed fix is not independent, though. The Mux's port names are built from KernelLogic::muxSelectLines (Mux.cpp:44-55: dataInputs = inputSize - KernelLogic::muxSelectLines; names 'S%1'), and Demux.cpp:55,70,74 likewise. So deriving the select count from port attributes reuses the app's formula. readBothWays is a reimplementation of the spec's rule, not shared code; the sharing that matters is the routing formulas.
- **Corrected fix:** Give the reference's Mux, Demux and TruthTable an independent ground truth: hand-written tables in the test for each port count the editor allows (the inputs->select-lines and outputs->select-lines maps written out, S0 the LSB, the truth-table row input 0 MSB as ElementEditor's layout shows). Check both the reference's compute() and the engine against them, with one mutant per kind (select order reversed, select count off by one, row order reversed). Amend P5.5b to require it, since 'against master' alone cannot fail on a shared mistake.

### LEDGER-4 (partly; medium; plan; both work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:111`
- **Quote:** | P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Spec stated (§2.10). Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
- **Problem:** P5.25a's work is already done, by P5.7's commit 797405dc6, yet the row is todo, has no commit and sits in slice 4. §7 (plan:1545) still says 'The covering rule's implementation is P5.25a, not built'. The reference carries covering marks (ReferenceSimulator.h:175-265, 'Whether each slot's Unknown descends from a divergent one (§2.10)'). TestReferenceSimulator::testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge is exactly the row's traced circuit: a raced Nor latch, Nots of 16 ns and 30 ns, an Xnor clocking a T flip-flop, 'where without the covering rule it holds 0 (§2.10, P5.25)'. P5.7's row records the mutant: 'Re-run here: no covering rule fails its test.'
- **Evidence:** git show 05-semantics:Tests/Unit/Simulation/TestReferenceSimulator.cpp lines 2007-2035; git log -S'The traced circuit of the exact oracle with delays' gives 797405dc6 'clocks, ticks, inertial delays, ties and covering unknowns (P5.7)'; ledger line 80 (P5.7 notes).
- **Fix:** Mark P5.25a done with 797405dc6 and the mutant P5.7 recorded. Correct §7 line 1545 and the §5 slice. Leave the sufficiency question (P5.13a's analysis) as its own row.
- **Verifier:** Real at tip. P5.25a (ledger:111) is todo with no commits, and plan:1545 says 'P5.25a, not built'. The covering rule was built in ebb2393f5, whose diff to ReferenceSimulator.{h,cpp} has 45 'covering' lines. Its test, testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge (TestReferenceSimulator.cpp:2007), came in 797405dc6, which touches tests only. But ANALYSIS_05_corrections.md already records this: line 1640 'P5.25a is updated to built (ebb2393f5)', and §7 P5.25 'drop not built'. The finding also errs in two places. Its fix names only 797405dc6, which holds the test, not the rule. It calls the test 'exactly the row's traced circuit', which ANALYSIS_05:1532/1607 corrects as false provenance (the test is a Not/Xnor analog, not the probe's traced circuit). ANALYSIS_05 itself is incomplete: it names only ebb2393f5, not the test commit.
- **Corrected fix:** Apply ANALYSIS_05:1640. Mark P5.25a done with ebb2393f5 (the rule) and 797405dc6 (its test), with the 'no covering rule' mutant from P5.7. Correct the row's and the test comment's 'the probe's traced circuit' provenance. Drop 'not built' at plan:1545 and move P5.25a's §5 slice. Keep the sufficiency question as its own row.

### OPEN-4 (partly; medium; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:111`
- **Quote:** | P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Spec stated (§2.10). Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
- **Problem:** The covering rule is already built in the reference, and its test uses exactly the probe circuit this row names. The row is still todo with no commits, and plan §7 (line 1544-1545) still says "The covering rule's implementation is P5.25a, not built." P5.7's row lists the covering mark among its done work, so two rows claim the same work in opposite states. ANALYSIS:1640 proposes the update; the 2026-12-10 notes did not apply it.
- **Evidence:** `git log -S'covering' 04-ics-and-format..05-semantics -- Tests/Common/ReferenceSimulator.cpp` gives 797405dc6 and ebb2393f5. TestReferenceSimulator.cpp:2007 has `testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge` ("a Nor latch released from both sides at once races ... clocks a toggle flip-flop ... where without the covering rule it holds 0"). ReferenceSimulator.cpp:1869-1879 implements the mark.
- **Fix:** Record P5.25a's reference part as done at ebb2393f5/797405dc6, citing the test and its mutant (P5.7e still owes the named mutant). Make its engine part plan 6's, and correct §7's sentence.
- **Verifier:** The row is stale. ebb2393f5 adds the covering code (ReferenceSimulator.cpp:1869-1879). 797405dc6 adds testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge (TestReferenceSimulator.cpp:2007). P5.7's row (line 80) claims "the covering rule as a mark that crosses delays" as done, while P5.25a (line 111) is still todo, and plan §7 (1544-1545) still says "P5.25a, not built". Two parts of the finding are wrong or overstated. (1) ANALYSIS:1640 already records the fix ("P5.25a is updated to built (ebb2393f5)"), so only the failure to apply it is new. (2) The claim that the test "uses exactly the probe circuit this row names" is false. ANALYSIS:1532 calls that provenance false, and plan §4.10 (1163-1168) describes the traced circuit as delayed buffers driving a mux that sets the T flip-flop's clock. The test uses two Nots (16 and 30 ns) into an Xnor, an analog of that circuit. P5.25a's own text, "the probe's traced circuit", carries the same false provenance.
- **Corrected fix:** Apply ANALYSIS:1640 and :1527-1533. Mark P5.25a's reference part done at ebb2393f5 (code) and 797405dc6 (test). Correct the provenance in the row and in the comment at TestReferenceSimulator.cpp:2009-2013: it is an analog of §4.10's circuit, not the traced one. Open the covering rule's sufficiency as its own row, as ANALYSIS asks. Name the named mutants under P5.7e. Correct §7's sentence at 1544-1545.

### OPEN-11 (partly; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:141`
- **Quote:** | P5.33 | Check: how often ruling 3 fires in functional runs: a user change stamped at the same time as a due clock edge (§2.12, P5.D12); needs the stamp's resolution, which plan 6 sets (P6.33) | todo |
- **Problem:** Three plan-5 rows cannot be completed inside plan 5, and none is marked as carried, as P5.27 is ("6 (carried)"). P5.33 waits for P6.33's resolution, while P6.33 is "measured against P5.33", which is circular. P5.34 "Needs ... plan 6's core". P5.35, an open user decision, waits on P5.34's count. All three sit in slice A as plan 5 work. So plan 5 cannot close, or it closes with an open decision that has no owner.
- **Evidence:** LEDGER_06_core.md:51: `| P6.33 | The stamp of a user change: its resolution, set by the runner, measured against P5.33 (§6) | todo |`. Ledger P5.34 (line 142): "Needs the exact oracle with delays (P5.13) and plan 6's core". P5.35 (line 143): "the user's, after P5.34's count". PLAN_05 §5 lines 1349-1351 put them in slice A.
- **Fix:** Break the cycle: P6.33 sets the resolution, then P5.33 counts. Move P5.33 to P5.35 to plan 6/7 as carried rows, as P5.27 is, and give P5.35's decision an owner plan in §9 and in that plan's ledger.
- **Verifier:** Real: P5.33 needs the stamp resolution that plan 6 sets (P6.33), and P5.34 needs "plan 6's core" (ledger 141-142). P5.35 waits on P5.34 (line 143). All three are in slice A (plan:1349-1351) and none is marked carried, unlike P5.27 ("6 (carried)", plan:1314). The "circular" claim is overstated. Plan 6 §7 (PLAN_06_core.md:555-558) gives a one-way order: the stamp resolution is "Decided by this plan's runner, then measured", and P5.33 counts. Only LEDGER_06:51's wording "measured against P5.33" is ambiguous.
- **Corrected fix:** Mark P5.33, P5.34 and P5.35 as carried by plan 6, or by plan 7 for the temporal count and the setup-window decision, as P5.27 is. Reword P6.33 so it states the order plan 6 §7 already gives: the runner sets the resolution, then P5.33 counts. Give P5.35's decision an owning plan in §9 and in that plan's ledger.

### READERS-2 (partly; medium; reference; done work; at the tip: live)

- **Where:** `Tests/Common/PandaFile.cpp:458`, commit `30dec0101`
- **Quote:** header >> magic >> version;
      if ((header.status() != QDataStream::Ok) || (magic != kCircuitMagic) || (version != FormatRev::current)) {
- **Problem:** The reader still sizes allocations from file bytes, outside its bad_alloc guard and without the app's bounds. This is the class of crash 30dec0101 says it removed.

  (1) The QVersionNumber is read with Qt's operator>>. It reserves a QList<int> of the file's segment count, and it runs before the magic is checked, so any 8 bytes trigger it.

  (2) inflatePayload allocates the header's claimed size, up to 1 GiB (`QByteArray decompressed(static_cast<qsizetype>(expected), Qt::Uninitialized)`, lines 74-84). It does not apply the app's expansion-ratio check.

  Both run before the `try { return parsePayload(*payload); } catch (const std::bad_alloc &)` at lines 468-472, which guards only the record parser.

  The app bounds both:
  - Serialization.cpp:34-54 readVersionNumber caps the count at 8, with the comment "Qt's built-in operator>> ... OOMs on a crafted n".
  - Serialization.cpp:363-370 refuses expectedSize / compressedBytes > 1032.

  So e92bdf420's message ("inflates its payload bounded, as the app does") is false. The ledger log for 30dec0101 is also false: it says "every nested length is now bounded by the bytes left before anything allocates", after recording that a bad_alloc "ASan aborts on instead of throwing".
- **Evidence:** Read at 05-semantics: PandaFile.cpp:451-472 (the header read, then inflatePayload, then the try around parsePayload only) and PandaFile.cpp:72-99 (no ratio check). Serialization.cpp:34-54 and 341-371 (the app's bounds). LEDGER.md:277-280 (the log line).

  Run to show it (not run, no builds): `readPandaFile(QByteArray::fromHex("0000000040000000"))`. The magic is wrong, but the version is still read, with a segment count of 0x40000000 (a 4 GiB reserve) outside the try. Under the asan preset this is expected to abort; on the i386 job it is expected to throw past readPandaFile. Also run a 16-byte file with the right magic and version 101 whose payload header claims 0x3FFFFFFF, to see a 1 GiB allocation for a 4-byte zlib tail.
- **Fix:** Peek the magic before reading anything. Read the version with the same bounded loop the app uses (at most 8 segments, each read checked). Refuse a payload whose claimed size exceeds 1032 × its compressed bytes, or move the whole of readPandaFile inside the try. Add both crafted files to testReaderSurvivesCorruptFiles, and correct the P5.4 log line.
- **Verifier:** The core defect is real. PandaFile.cpp:458 reads `header >> magic >> version` before the magic is checked. Qt 6.12's readArrayBasedContainer (/home/torres/Qt/6.12.0/gcc_64/include/QtCore/qdatastream.h) calls c.reserve(n) with the file's count. The app's own readVersionNumber comment (Serialization.cpp:34-37) names that exact OOM. inflatePayload (PandaFile.cpp:72-99) caps the payload at 1 GiB but has no 1032× expansion-ratio check, which the app has (Serialization.cpp:362-368). Both run outside the try at lines 468-472.

  The predicted outcomes are overstated:
  - On 64-bit, a 4 GiB reserve or a 1 GiB Uninitialized QByteArray is far below ASan's allocation cap. It would most likely succeed lazily, so the claimed "abort under the asan preset" needs a run.
  - The real failure is a std::bad_alloc escaping readPandaFile on the i386 job, or a libFuzzer malloc-limit OOM.

  The history claims are only half wrong:
  - e92bdf420 does bound the payload at the app's 1 GiB, but omits the app's ratio check.
  - The ledger log line (LEDGER:277-280) speaks of "nested" lengths, and the version's segment count is not a nested length. It is incomplete rather than false.

  The fix is right: peek or check the magic first, read the version with a bounded loop (at most 8 segments), add the ratio check (or move the whole of readPandaFile inside the try), add both crafted inputs to testReaderSurvivesCorruptFiles, and correct the log line. To settle the runtime effect, run `readPandaFile(QByteArray::fromHex("0000000040000000"))` under the asan preset and on the i386 recipe.
- **Corrected fix:** In readPandaFile: read and check the magic before the version. Read the version with a bounded loop (count ≤ 8, each read checked). Refuse a payload when expectedSize / compressedBytes > 1032, as Serialization::readPayload does. Wrap the whole function body in the bad_alloc try. Add both crafted inputs to testReaderSurvivesCorruptFiles and show they fail on the current code (i386 or a malloc limit). Reword e92bdf420's claim and the P5.4 log line at the next restack.

### REF-ROUNDS-1 (partly; medium; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:2081`, commit `b88ac7259`
- **Quote:** result.start.inside.append(round.at(slot).now);  ...  LoopPoint settled = from.start;
              if (!iteration.settle(settled)) {
- **Problem:** Every round settles every zero-delay loop (settleLoop is called for all loops at line 1582), and it starts from the loop's own published values. After a round with events, those values are the merge (agreed()) of every order's final state, and that merge need not be a fixed point of the loop. So in the next round, which has no event for the loop at all, the start settle lowers a level that every order agreed on to Unknown and publishes it as a level-to-Unknown change. This breaks §2.5 ('where every order keeps it, it does not change'): with no event, every order keeps it. It also breaks §2.8 ('Memory and loops take each of its values for a whole branch'): the loop never branches on its own divergent slots, only on divergent inputs from outside (branchOf, line ~2070). §3.8's claim that the rounds 'follow §2.5 to §2.9 as written' does not hold here.
- **Evidence:** Circuit: a Nor latch Q = Nor(R, Qb, z), Qb = Nor(S, Q), with a = Xor(Q, Qb) and z = And(a, Gnd) inside the same SCC (z is always 0, so the latch behaves normally). Hold S = R = 1, then release S and R from two switches in one instant. Model loop_merge.py (Gauss-Seidel A then B per event, both orders, agreed() merge, then the next round's settle from the merge) prints:
  S=R=1 settled: {'Q': 0, 'Qb': 0, 'a': 0, 'z': 0}
  order ('S', 'R') -> {'Q': 0, 'Qb': 1, 'a': 1, 'z': 0}
  order ('R', 'S') -> {'Q': 1, 'Qb': 0, 'a': 1, 'z': 0}
  round 1 merge published: {'Q': 'U', 'Qb': 'U', 'a': 1, 'z': 0}
  round 2 settle from the merge: {'Q': 'U', 'Qb': 'U', 'a': 'U', 'z': 0}
  So a reads Unknown at the instant's end, where every order gives 1. It is also published 1 -> U as a new divergent, covering Unknown, which a flip-flop it clocks would then read through the covering rule (see REF-ROUNDS-2). Nothing in the ledger, the review or ANALYSIS_05 records a loop re-settling its own merge; the 'unit reads another unit's merge' price of §2.15 concerns other units. Confirm with a TestReferenceSimulator case of this circuit that checks output(a) == Active after the instant.
- **Fix:** State in §2.5/§2.7 that a loop with no event, no moving input and no divergent branch input keeps its published values, and implement that: skip the settle, or carry each order's final state rather than the merge into the next round. Add the case above, shown to fail against the current code.
- **Verifier:** The mechanism is real and my own model reproduces it. runRound calls settleLoop for every loop in every round (ReferenceSimulator.cpp:1582-1584). branchOf starts each settle from the loop's published slots (round.at(slot).now, line 2081). followBranches settles that start first (2115-2116). The loop branches only on divergent inputs from outside (2045-2051), never on its own divergent slots. models/m.py (Nor latch with a = Xor(Q,Qb) and z = And(a,0) in the same SCC) gives:
  - S=R=1 settled: Q 0, Qb 0, a 0, z 0.
  - Orders (S,R) and (R,S): Q 0/1, Qb 1/0, a 1 in both.
  - Merge published: Q U, Qb U, a 1, z 0.
  - Round 2 settle from the merge: a U.
  With own.now = 1, markNow is true, so a publishes 1 -> U, divergent and covering. Nothing records this: REVIEW item (d) covers only a rebuild's non-fixed start, and §2.15 lists only 'loop members reading another unit's merge'.
  The reviewer overstates it in three ways:
  - §2.5 says the loops settle in every round, unconditionally, so the reference implements the text as written.
  - The 'every order keeps it' clause governs a node whose changing inputs follow several causes, not a loop's own iteration.
  - An Unknown where every order agrees is the price that §2.15 and the guide accept ('does not promise a level wherever the orders agree').
  The real defects are two: a spurious within-instant event (a published 1, then withdrawn to U with no cause), and an unrecorded form of the price.
  The proposed fix is also not the proper one. Skipping the settle leaves a published state that is not a fixed point. The loop's next event, or the instant's end (where Q and Qb become plain values and Xor(U,U) is U), drops a anyway, mixed into an unrelated change.
- **Corrected fix:** Put the choice to the user in a ledger row (or with P5.6f's Unknown-kinds ruling, package A):
  - (a) Settle the merged point before publishing. This is sound, because iterating monotone kernels from a point at or below every order's fixed point stays at or below each one. The loop then publishes one change per instant (a: 0 -> U), with no spurious 1 -> U.
  - (b) Keep the precision, so that a stays 1: the loop branches on its own divergent slots, or carries each order's end, through the instant. This needs a rule for the instant's end.
  Whichever is chosen, state it in §2.7 and name 'a loop reading its own merge' in §2.15's price. Add the reviewer's circuit as a TestReferenceSimulator case, shown to fail on the current code.

### REF-ROUNDS-2 (partly; medium; spec; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:1876`, commit `ebb2393f5`
- **Quote:** if (isFlipFlop(node) && !clock.pulse && !isLevel(clock.now) && (clock.divergent || clock.covering)
          && isLevel(state.last.at(1))) {
          clock.pulse = true;
- **Problem:** Two rules give different answers for one circuit. Take a flip-flop whose clock goes, within one instant in functional mode, from Active to a divergent Unknown. In every order the clock either stays 1 or falls once, so it never rises. §2.8 says memory 'take[s] each of its values for a whole branch', which gives hold. §2.10's covering rule says it 'may have seen an edge, so it stores Unknown rather than holding'. The reference implements §2.10 for the divergent mark as well as for the covering mark: the clock becomes a pulse, moves at will (1 -> 0 -> 1) and so rises. Because the clock is now a pulse, line 1885 also drops it from the divergent branching. Review item (e) gives Active -> Unknown as 'the one place the rule changes anything' and calls the rule as built 'exactly what the rule needs'. That holds only for a covering mark whose divergent mark has ended across a delay (the §4.10 case). Within the instant, branching is exact, and the pulse reading turns a certain level into Unknown.
- **Evidence:** Model covering_from_high.py (D flip-flop, stored Q = 0, D = 1, clock last sampled at 1, clock now a divergent Unknown) prints:
  branching (2.8): [0, 0] -> 0
  pulse reading (reference): ['0', '1', 'U'] -> U
  The circuit: racedLatch's Q goes 0 -> divergent U (TestReferenceSimulator.cpp:309). Its Not goes 1 -> divergent U, which evaluateCombinational marks divergent and covering (lines ~1765-1797). That Not clocks a D flip-flop holding 0 with data 1. The reference stores Unknown; §2.8 gives 0. The only test of the covering rule, testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge (line 2007), is temporal. There the clock's Xnor reads a delayed, covering but not divergent, Unknown, so restricting the pulse reading to the covering-only case keeps that test. Confirm by adding the functional case above and checking pair(flipFlop) == kLow.
- **Fix:** Rule it in §2.10: the covering rule applies to an Unknown that carries the covering mark without the divergent one, that is, across a delay or an instant. A divergent clock within its instant is branched as §2.8 says. Then change line 1876 to (clock.covering && !clock.divergent), add the functional case, and correct review item (e) and §3.8.
- **Verifier:** Confirmed at line 1876: a flip-flop clock that is divergent or covering, not a level now and a level at the last sample becomes a pulse. Being a pulse, it is then excluded from branching (line 1885: !inputs.at(input).pulse). The case is functional and within the instant: the Not of racedLatch's Q goes 1 -> divergent U. In every order that clock stays 1 or falls once, never rises. A move twice would already have made it a pulse through Path. So §2.8's branching gives hold, and my model gives 0 in both branches. The pulse reading gives {0, 1, U} -> U. The two rules give different answers, and §2.10's own reason ('may have seen an edge') is false here. ANALYSIS_05 covers the rule's sufficiency and an over-broad mutant on a non-divergent Unknown (testOneCauseTakingAClockFromActiveToUnknownHolds); neither the analysis nor the review records this within-instant conflict.
  The proposed fix is not sound as stated. Every producer sets covering whenever it sets divergent: a gate's coveringInputs include its divergent ones, and decidedByLevels (514-536) is implied by the divergent check under monotone kernels; loops and memory compute 'covering = markNow || ...'. So 'covering && !divergent' turns the rule off for any clock that is divergent this instant. That includes a clock that also reads a covering Unknown carried across a delay, e.g. Or(d, c) with d divergent now and c a delayed race's covering U. In such a world the clock can still rise, and branching on the clock's own two levels would hold.
- **Corrected fix:** Rule in §2.10, as part of P5.6f's Unknown-kinds ruling (package A), that an Unknown whose covering descends only from this instant's divergence is branched as §2.8 says. Make the pulse reading apply where the clock reads a covering Unknown carried from an earlier instant or across a delay. The reference then needs that kind told apart (a cross-instant covering mark separate from the in-instant one), not 'covering && !divergent'. Add the functional case (pair(flipFlop) == kLow) and a mixed divergent-plus-carried-covering case. Each must be shown to fail before it counts. Correct review item (e) and §3.8 to match. Whether other TestReferenceSimulator cases depend on the current reading needs a run: ./build/test_wiredpanda TestReferenceSimulator with the change.

### SPEC-04 (partly; medium; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:141`
- **Quote:** An input nothing drives reads its port's default, and a combinational node reads that default as §2.3 reads any input, so a dominating level decides the gate (P5.D22). A loop of aliases with no node in it reads Unknown.
- **Problem:** The rule does not say whose port's default applies when an input is wired to a chain of aliases with nothing at its end. Example: a junction (Node) whose input is unconnected, wired into a flip-flop's ~Preset, or into an And beside a 0. Read as the reader's own port's default, ~Preset reads Active and the flip-flop runs normally. The reference instead returns the default of the last alias's input: the Node's, which is Unknown. ~Preset then reads Unknown and Q reads Unknown wherever the preset would set it. The same question arises for an IC output pin left unwired inside the IC: the reference reads the inner pin's default. REVIEW_05 item 10 (an Rx reads 'the port's default') leans on the alias's port without the spec saying so.
- **Evidence:** ReferenceNetlist.cpp:282-283 `if (wires.isEmpty()) { return {NetKind::Default, nullptr, -1, input->defaultValue()}; }`, reached for a junction through 349-350 `// A junction or a transmitter passes on the driver of its input. return resolveInput(element, 0, scope, path);`, and for an IC output pin through line 306. Plan line 758: 'an Rx with no Tx reads Unknown in both the engine (the Node's input default)'. DEVELOPER_GUIDE.md:973-975 has the same wording as plan §2.2.
- **Fix:** State in §2.2 that an input whose alias chain ends at an unconnected alias input reads that alias input's default (the reference's and the engine's reading), or else the reader's own default. Add a hand-written test with a dangling junction into an input whose default is a level (~Preset).
- **Verifier:** The gap is real for a plain junction, a Tx and an IC output pin left unwired inside the IC. §2.2 says aliases 'alias the slot that drives them' and does not say what an alias with nothing driving it passes on. ReferenceNetlist.cpp:282-283 returns the alias's own input default, reached through 349-350 and, for an IC output pin, through 306. The finding overstates in two ways. (1) The Rx case is ruled: §2.2:147-148 and the guide (979-980) say an Rx with no Tx 'reads its input's default', meaning the alias's own input. So REVIEW_05 item 10 does not lean on an unstated rule; it is the generalisation that is missing. (2) The engine and the reference already agree, because the engine runs a Node as a node that reads its own input default. Also, a junction's input is required (Node.cpp inputAttributes), so W2 warns on a dangling junction.
- **Corrected fix:** Generalise §2.2's Rx sentence to every alias: an alias whose own input nothing drives passes on that input's default (as the engine and the reference do). Add a hand-written test: a dangling junction into a flip-flop's ~Preset gives Unknown where the preset would set Q.

### TODO-A-3 (partly; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1110`
- **Quote:** draws, 1,500 circuits each, ICs among their parts:
- **Problem:** P5.10's four draws (§4.7) and P5.9's feedback circuits (§4.6) need generators that do not exist, and no row owns them:
  - acyclic: 3-5 switches, a driven Unknown in a third of them, memories whose outputs feed nothing;
  - feedback: NOR and NAND latches, a Mux holding its own output, inputs wired last, a driven Unknown and an Error;
  - temporal and delayed: delays of 0 or 16-80 ns, every loop output read through an Or of itself.

  makeRandomCircuit has a single shape: delays of 1-30 ns, no Unknown-driving source (kSourceTypes are switch, button, rotary, VCC, GND and clock) and no "wired last" phase. P5.3 covers the core generator and P5.3e the walks, so the draws fall between the rows.
- **Evidence:** git grep -n -i "acyclic\|draw\|wired last\|16 to 80" 05-semantics -- Tests/Common Tests/Unit/Simulation finds no generator. RandomCircuit.cpp:44-46 `kZeroDelayPercent = 50; kMaxDelayNs = 30`. kSourceTypes holds InputSwitch, InputButton, InputRotary, InputVcc, InputGnd and Clock. Plan lines 1112-1119 define the draws. Ledger P5.3e (line 55) names temporal windows, grid, settles, mode switches and edits only.
- **Fix:** Add a row (e.g. P5.3h) for the oracle draws: the four §4.7 shapes and §4.6's feedback shape, with the driven-Unknown source named and a coverage check per draw shown failing. Make P5.9 and P5.10 depend on it.
- **Verifier:** The generator gap is real. makeRandomCircuit has a single shape:
  - delays 0 or 1-30 ns (RandomCircuit.cpp:44-46);
  - sources InputSwitch, Button, Rotary, Vcc, Gnd and Clock only (lines 64-66), with no driven-Unknown source;
  - no 'inputs wired last' phase, and no 16-80 ns delays.

  The acyclic, feedback, temporal and delayed shapes of §4.7 (plan 1110-1119) and §4.6 (plan 1099-1101) are therefore not built. But "no row owns them" is overstated. P5.10's own row title is "The every-order oracles, four draws, and the detector", and P5.9's is "1,500 random feedback circuits with ICs", so the draws are inside those rows' scope by their wording. What is actually missing is narrower: neither row names the generator work (the driven-Unknown source, the late-wiring phase, the per-draw delay ranges) or a coverage check that shows each draw's shape is generated.
- **Corrected fix:** No new row is needed. Amend P5.9 and P5.10 to name the draw generators they include: a driven-Unknown source and an Error source, wiring inputs last, delays 0 or 16-80 ns, memory outputs that feed nothing for the acyclic draw, and the Or-of-itself reader for the delayed draw. Each draw needs a coverage count, shown failing (as testEveryFeatureIsGenerated does for the core generator). Alternatively, split those parts out as a P5.3 sub-row that P5.9 and P5.10 depend on.

### TODO-A-5 (partly; medium; test; both work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:105`
- **Quote:** QVERIFY(atMostInFlatOrder(referenceGate(gateCase.type, lower), referenceGate(gateCase.type, higher)));
- **Problem:** §4.5's sweep and its "against the rule on non-levels" check are meant to check the production kernels ("so the gates' closed forms are checked against §2.3's rule"; P5.D6 cites the sweep finding non-monotone shapes in the branch's core). Both checks are only applied to the reference's own functions. Those functions are readBothWays enumerations, monotone by construction, so the checks cannot fail for their purpose. No test compares the application's kernels with referenceGate or referenceMemoryStep on four-value vectors (KernelLogic gates via StatusOps closed forms, mux, demux, truthTable, runMemory). Neither P5.5's open list nor P5.5b names that work. At HEAD the app's D flip-flop is non-monotone, as the model below shows: these are the recorded P5.30e and P5.30f defects, which a sweep of the app's kernels would catch and the current sweep cannot.
- **Evidence:** git grep referenceGate|readBothWays|referenceMemoryStep outside Tests/Common/Reference*: only TestReferenceKernels.cpp, which calls the reference functions and makeMasterTraceEngine on levels only (line 98). Model /tmp/claude-1000/s/255042384893/scratchpad/p5-review/TODO-A/app_dff_monotone.py transcribes KernelLogic.cpp:173-251 (runMemory plus dFlipFlop, preset and clear released) and enumerates covering pairs in the value order, kept-clock lowers excluded. Output: 64 violations, e.g. (d,clk,lastclk,lastd,Q)=('0','U','0','1','1') -> 1 while ('0','1','0','1','1') -> U.
- **Fix:** Add to P5.5 (or P5.5b) the sweep and the non-level equality for the app's KernelLogic kernels against ReferenceKernels on every four-value vector, memory history included, with the P5.30e/f rows as its expected failures. Keep the reference self-sweep only as a guard on readBothWays.
- **Verifier:** Real:
  - testRuleIsMonotoneInTheFlatOrder (TestReferenceKernels.cpp:105-127) and testMemoryIsMonotoneOffTheKeptClock apply the sweep only to referenceGate, referenceDFlipFlop and referenceDLatch.
  - No test compares the app's KernelLogic kernels (gates via StatusOps, mux, demux, truthTable, runMemory) with the reference on four-value vectors. makeMasterTraceEngine is used only on levels (lines 85-98, 222-234).
  - TestStatusOps checks the binary StatusOps functions against hand 4x4 tables, not against the reference, and covers no mux/demux/table/memory sweep.
  - §4.5's "so the gates' closed forms are checked against §2.3's rule" can only mean the app's StatusOps closed forms, since referenceGate enumerates.
  - The non-monotone D flip-flop example holds at HEAD by reading runMemory (KernelLogic.cpp:173-251). With d=0, clk U, lastclk 0, lastd 1, Q 1, both readings give Q 1. With clk 1, the edge guard marks the data Unknown and the output is U. That is the recorded P5.30e.

  Overstated:
  - The reference sweeps are not purposeless. §4.5's first bullet frames the kernels as the reference's, checked against master, and the sweep is a guard on readBothWays and the reference's memory steps, which a broken tag or enumeration would fail.
  - The gap is partly recorded already. §4.5's last line says "The audit's sweeps (§3.4) ... are not in the tree. Turning them into tests is P5.5." P5.5's row ends "The audit's sweeps (§3.4) are probes, not in the tree".
  - What is truly missing is that P5.5b's list (ledger line 71) omits that work.
- **Corrected fix:** Add to P5.5b (not a new mechanism): the audit's sweeps as tests. The app's kernels (KernelLogic via makeMasterTraceEngine, or called directly) are compared with ReferenceKernels on every four-value vector, memory history and stored outputs included, and their monotonicity is swept. The P5.30e/f/g cases are expected failures (QEXPECT_FAIL) until those rows land. Keep the reference self-sweep as the guard on readBothWays.

### TODO-A-9 (partly; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1145`
- **Quote:** exceeded the search's caps; the check runs on the walks (§4.12) and on the random circuits.
- **Problem:** P5.12 (slice 3) has two unstated dependencies.
  - Its walk half runs on §4.12's walks. These are P5.16 (slice 5) and need the reference behind the TraceEngine interface (§4.11, P5.14, slice 4), which it is not yet (TraceEngine has only makeMasterTraceEngine). That is a later row.
  - Its ground truth completes each standing Unknown to levels at every assignment. That is the reading P5.6f must rule ("P5.6d completes a standing Unknown to a level, P5.13a and §2.3 and §2.8 keep it a value"), yet P5.6f's list does not name §4.9 or P5.12, and P5.12's row does not wait for package A.
- **Evidence:** Ledger P5.12 (line 95): "New. Shown to fail: a settle that keeps a level where an assignment of the Unknowns gives the other", with no dependency. Ledger P5.6f (line 78) names P5.6d, P5.7c, P5.13a, T8, item 5, §4.6 and §4.10 only. TraceEngine.h declares only makeMasterTraceEngine; git grep TraceEngine finds no reference implementation. §5: P5.12 slice 3, P5.14 slice 4, P5.16 slice 5.
- **Fix:** Split P5.12 into its random-circuit half (slice 3, after P5.6f's ruling) and its walk half (with P5.16). Add §4.9 and P5.12 to P5.6f's list of readings to rule.
- **Verifier:** The walk half is not an unstated dependency. §4.12 (plan, "Each loop settle the walks make is checked against the exhaustive loop search of §4.6, and, where it starts from or reads an Unknown, by §4.9") puts the walk use of §4.9 inside P5.16 (slice 5). P5.12's own row names no walks. So slice 3 builds the check and P5.16 runs it on the walks, and no split is needed. TraceEngine's lack of a reference implementation is irrelevant: the reference has its own API (tickTo, rebuild, setMode). The second half holds. §4.9's ground truth runs "at every assignment of levels to those Unknowns", which completes a standing Unknown to levels. P5.6f (ledger line 78) asks exactly how each kind of Unknown is read and what judges it, and lists P5.6d, P5.7c, P5.13a, T8, item 5, §4.6 and §4.10, but not §4.9 or P5.12. ANALYSIS_05 mentions §4.9 only in passing (line 1213).
- **Corrected fix:** Add §4.9 and P5.12 to P5.6f's list of judges to rule (package A), and make P5.12 wait on that ruling. Optionally state in P5.12's row that its walk use is P5.16's, per §4.12.

### ENGINE-5 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:126`
- **Quote:** | P5.30b6 | The engine fix for the stack's loop timing, derived from and checked against the reference's rounds and loops (P5.D30); the 26 goldens N7 moved and P5.30c's six classified against the reference | blocked | | On P5.6 and P5.7.
- **Problem:** P5.30b6 is blocked on P5.6 and P5.7, but both rows are done (P5.6: b6ccdde61, b88ac7259, b4f68fe88, ec8d9dda6; P5.7: ebb2393f5, 797405dc6, 23b8ff48c). What actually holds it is open decision 1 (P5.6b, the loop event's reading), since the engine fix must match the reference's loops. The row names no live blocker.
- **Evidence:** Ledger rows P5.6 and P5.7 have status `done`. The ledger's open decisions, item 1: P5.6b.
- **Fix:** Re-state P5.30b6's blocker as P5.6b (open decision 1), or move the row to todo with that dependency.
- **Verifier:** The stale blocker is real. Ledger line 126 says "blocked ... On P5.6 and P5.7", and both rows are done (lines 72 and 80). But the proposed replacement blocker is incomplete. P5.30b6 is the stack's loop-timing fix, checked against the reference on `level6_stack_memory_interface`. Its generator instantiates `level6_stack_pointer_8bit` (create_level6_stack_memory_interface.py:121), which in turn instantiates `level1_d_flip_flop` (create_level6_stack_pointer_8bit.py:95-96): a wired nested IC. P5.4d (todo) says the reference qFatals on a wired nested IC and "blocks ... the stack pointer". So the reference cannot run the stack circuit until P5.4d lands. P5.4d itself waits on the package B/C rulings (P5.4e, P5.4h). Plan R3's premise that the reference flattens the stack's ICs (P5.4a) is false for the nested ones.
- **Corrected fix:** Keep the row blocked, re-stated on P5.6b (open decision 1: the loop event's reading, which the engine fix must match) and P5.4d (the reference cannot read the stack's nested ICs; this in turn waits on the rulings of packages B and C). Correct plan §3.6 R3's "the reference flattens them (P5.4a)" to name P5.4d.

### HIST-BUILD-13 (partly; low; history; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:32`
- **Quote:** +        {ElementType::And, 4},  {ElementType::Or, 4},   {ElementType::Xor, 4},  {ElementType::Nor, 4},
- **Problem:** 30dec0101's message, 'the reference refuses a self-containing IC instead of recursing, and the .panda reader bounds container counts; adversarial tests', does not mention this hunk. The hunk widens the gate-kernel check to four-input And, Or, Xor and Nor. It belongs with 0748aa513 (the gate kernels and their master check), and neither the commit body nor the ledger's adversarial-pass entry records it.
- **Evidence:** `git show 30dec0101 -- Tests/Unit/Simulation/TestReferenceKernels.cpp` shows the one added line in gateCases(). Ledger log line 277 ff. describes only the self-containing IC, the bounded lengths and the wireless loop.
- **Fix:** Fold the line into 0748aa513 (its commit message then covers it), or move it into a commit of its own whose message names it.
- **Verifier:** The hunk is as quoted, and 30dec0101's body is empty. But the hunk is not misfiled: 30dec0101 is the adversarial pass over 'the reader, the netlist and the kernels' (ledger line 277), and widening the gate check to four inputs is that pass's kernel test. When 790ad24b0 recorded the pass, its ledger line said 'Checked and held: ... the gate kernels and their master checks at four inputs.' A later rewrite dropped that clause, so the tip's line 277 lacks it. So 'neither the commit body nor the ledger records it' is true only at the tip, and 'belongs with 0748aa513' is wrong.
- **Corrected fix:** Keep the line in 30dec0101, and name it in that commit's body ('adversarial tests: ... the gate kernels at four inputs'). Restore the dropped clause to ledger line 277.

### KERNELS-3 (partly; low; engine; done work; at the tip: live)

- **Where:** `App/Simulation/KernelLogic.cpp:209`
- **Quote:** reads[inputs.size() + k] = Status::Unknown;
- **Problem:** The edge-round rule (P5.30, f2cee1f5b) puts a plain Unknown in place of data that changed between levels. That Unknown then becomes a deciding plain input under the tag rule and strips a tag that every order agrees on. §2.6 stores what every order agrees on, so where each order gives Error the result is Error; the reference gives Error and the engine gives plain Unknown. Once W1 is built (P5.37), the same substitution would raise a spurious hidden-conflict warning, because the substituted Unknown is no input.
- **Evidence:** mem2_D.txt class ('TAG','UNCLASSIFIED'), 30 D vectors: prev ('1','0','E','E') cur ('0','1','E','E') st ('0','1'): ref ('E','E'), app ('U','U'). Here data 1->0 at a definite rise, both overrides Error, and both orders give EE. T flip-flop: 229 such vectors, e.g. prev ('1','0','1','1') cur ('0','1','1','1') st ('1','E'): ref ('U','E'), app ('U','U').
- **Fix:** Compute the edge-round result as the merge of the two samples (old data, new data), each read both ways with its own tag, rather than substituting an Unknown input. That is referenceDFlipFlopChangingData's form and §2.6's. Test: both overrides Error, data 1->0 at a rise, stores Error; broken once.
- **Verifier:** The defect is real. Model k3.py: D data 1->0 at a definite rise with both overrides Error gives ref EE and HEAD UU from both 01 and 10. T toggle 1->0 at a rise from (1,E) gives ref (U,E) and HEAD (U,U). The plain Unknown that :209 substitutes is a deciding input and strips the tag. This is consistent with §2.6 (each order gives E) and with the out-of-domain analogy at DG:933-935. The proposed fix is wrong for kinds with two data inputs. A merge of only two samples (all old data, all new data) misses the mixed combinations that the orders of §2.6 reach. Model: JK with J 0->1 and K 0->1 at a rise from (E,E) gives two-sample merge EE, but ref (every order) UU, because the mixed (1,0) set reaches (1,0). The W1 part can only be inferred, since P5.37 is not built.
- **Corrected fix:** Store the merge over every combination of old/new value for each data input that changed in the edge's round (what §2.6's orders reach). Read each combination both ways with its own inputs' tags, and give Unknown where the combinations disagree. Do not substitute a plain Unknown read as an input. Tests, each broken once: D with both overrides Error and data 1->0 at a rise stores Error; JK with J and K 0->1 at a rise from (E,E) stores Unknown.

### KERNELS-7 (partly; low; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.cpp:279`
- **Quote:** // Every order of the changes, one at a time, each order's state carried on (§2.6)
- **Problem:** referenceMemoryStep's every-order branch (lines 279-295, changed.size() > 1) is dead code: every caller changes at most one input's value per call. It is a second implementation of §2.6 beside the simulator's own order loop (RefSim:1917-1957), and the two differ. The simulator first recomputes the stored state for tag-only changes ('retagged', RefSim:1942); this branch starts each order from the old state. So for a transparent D latch whose data goes Error->Unknown as it closes, this branch keeps Error while the simulator gives Unknown. Its header (ReferenceKernels.h: 'A change of the tag alone ... takes effect with no order of its own') describes the simulator, not this branch.
- **Evidence:** Callers read: RefSim:664 stepped() is called from withInputAt/withMovingInputs, each setting one input (RefSim:696-705, 684-685); RefSim:1942 passes last->start, where start differs only by tag changes (RefSim:1919-1929); RefSim:2221 passes inputs, inputs. TestReferenceKernels' rise() changes the clock only, and referenceDFlipFlop keeps the data. model.py: ref_step('DL', ['E','1'], ['U','0'], ('E','E')) = ('E','E'), against the simulator's retag-then-close (U,U).
- **Fix:** Delete the branch and keep §2.6's orders in one place, the simulator. Otherwise make referenceMemoryStep the one implementation the simulator calls, with the retag first, and test it with two changes.
- **Verifier:** The dead-branch claim holds. Every caller passes previous/current that differ in at most one value. withInputAt and withMovingInputs set one input (RefSim:675-686, 696-705). :1942 passes last against start, which differ only by sameValue tag changes (:1919-1929). :2221 passes inputs, inputs. Tests use clock-only changes (TestReferenceKernels.cpp:249-257, referenceDFlipFlop :303-304). So :279-295 never runs, and it is an untested second statement of §2.6 next to RefSim:1917-1957. The reviewer's example is attributed to the wrong path. A D latch with data E->U and enable 1->0 has one value change (changed.size()==1), so it takes the singleStep path at :275-276, not the every-order branch. Model: refMemStep('DL',[E,1],[U,0],(E,E)) = EE through singleStep, refSim = UU. The divergence is real but sits in the single-change path's lack of a retag, which the simulator avoids by retagging first. The header (:62-64) overstates what referenceMemoryStep does in both paths.
- **Corrected fix:** Delete the every-order branch so §2.6's orders live only in the simulator. Narrow referenceMemoryStep's contract and header to one value change with no pending tag change (assert it), or move the simulator's retag into it. If it is kept as an independent oracle, test it with two changes and with a tag change alongside a value change against the simulator.

### LEDGER-13 (partly; low; history; done work; at the tip: live)

- **Where:** `Tests/Unit/Simulation/TestReferenceKernels.cpp:200`
- **Quote:** // where the old and new data differ, and master samples the previous step instead: that case is held for the user's
      // ruling.
- **Problem:** Four style commits fix the line wrapping or wording of the commit just before them and should have been folded (rules: 'A fix to a commit of the plan in progress is folded into that commit'): 5980e47b4 (ea5562972's comment), 932c820e2 and 25ffe5d09 (5209d3b26's comment), 4f30c9d5b (def287113's comment). The comment 25ffe5d09 left is also stale at tip. Ruling 3 was decided on 2026-11-03 (P5.30), and the application engine this test drives as 'master' has stored Unknown in that case since f2cee1f5b, so 'master samples the previous step' and 'held for the user's ruling' are both false.
- **Evidence:** git show 5980e47b4 932c820e2 25ffe5d09 4f30c9d5b: each a 2-4 line comment rewrap in the file the preceding commit added; git show 05-semantics:Tests/Unit/Simulation/TestReferenceKernels.cpp lines 198-203; ledger P5.30 (decided, f2cee1f5b).
- **Fix:** Fold each style commit into its parent on the next rewrite. Reword the comment to the ruled rule (the stable-data check avoids the edge-round case, which ruling 3 makes Unknown in both).
- **Verifier:** The fold part is right. 5980e47b4 lands 8 seconds after ea5562972 and rewraps its comment. 932c820e2 and 25ffe5d09 rewrap and reword 5209d3b26's comment (a docs commit, 7e559da47, sits between them). 4f30c9d5b rewraps def287113's comment 21 seconds later. All four are fixes to plan-5 commits that PLAN_rules:116-117 says to fold. The comment at TestReferenceKernels.cpp:200-203 is only half stale. 'That case is held for the user's ruling' is stale: ruling 3 was decided 2026-11-03 and built in f2cee1f5b. But 'master samples the previous step instead' is still true of master, the code the stack starts from. It misleads only because the test's makeMasterTraceEngine drives this branch's engine, which since f2cee1f5b stores Unknown in that case.
- **Corrected fix:** Fold the four style commits into ea5562972, 5209d3b26 and def287113. Reword the comment: stable data keeps every case away from the edge-round rule (ruling 3, which makes a changed-data edge Unknown, in the reference and in this branch's engine alike).

### LEDGER-14 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:431`
- **Quote:** P5.28a and P5.36a are stale: their spec parts are done by P5.31a, and their reference tests exist (P5.6a), so they close with P5.6a.
- **Problem:** The log's plan to close P5.36a with P5.6a would close it with no test of its rule. P5.36a's remaining item is 'a test of the out-of-domain case for the mux, demux and SR and JK flip-flops, broken once': the tag, for example an SR with S Error and R 1 at a rise giving EE. P5.6a's four tests (possible rise, tag change, trip, unconnected IC input) include none. The reference's only out-of-domain test, testMemoryOutOfDomainRowsAreUnknown, uses levels only. No test anywhere pins the Error tag of an out-of-domain reading. Plan R5 (plan:821) also says 'no test pins the out-of-domain case'.
- **Evidence:** git grep 'P5.36a\|P5.D32' 05-semantics -- Tests App finds only the ReferenceKernels.h comment; TestReferenceKernels.cpp:242-268 compares Active/Inactive inputs only; P5.6a's test list at ledger line 73.
- **Fix:** Keep P5.36a open until a reference and engine test of the out-of-domain tag (mux, demux, SR, JK) is written and shown to fail with the tag dropped. Correct the log line.
- **Verifier:** The log line (ledger:430-431) is wrong. P5.6a's four tests (testClockUnknownThenActiveMayRise, testTagChangeIsNoEvent, testTripLets..., testUnconnectedIcInput...) include no out-of-domain tag case. testMemoryOutOfDomainRowsAreUnknown (TestReferenceKernels.cpp:242-268) uses Active/Inactive only. TestStatusOps' mux Error-select case (line 482) is a 2-input, in-domain mux. The finding overstates the gap: P5.32c (ledger:139) already tracks 'an Error select on the mux and demux ... out of range' and says it 'Overlaps P5.36a's out-of-domain test for the mux, demux and JK'. What no row but P5.36a covers is the SR (S Error, R 1 at a rise, EE) and JK out-of-domain tag.
- **Corrected fix:** Correct the log line. Keep P5.36a open for the SR and JK out-of-domain tag (reference and engine), shown to fail with the tag dropped. Point to P5.32c for the mux and demux out-of-range cases, so one row owns each case.

### LEDGER-16 (partly; low; doc; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:118`
- **Quote:** Unit test `testDataChangeAtEdgeReadsUnknown` (mutant fails it); 17 trace goldens regenerated.
- **Problem:** The 2026-11-04 validation recorded that 819c68eb1 changes 16 goldens and said the record was corrected (log line 366-368), but P5.30's row and log line 334 still say 17. Separately, the validation's own 'count corrected' for P5.4a (15 → 19) is wrong. P5.4a's '15 passed' was right at c8aafbd96: 13 test functions plus init and cleanup. The 19 is a later commit's count.
- **Evidence:** git show --stat 819c68eb1 → 16 files (15 Components/*.txt plus elements.txt); grep -c 'void test' TestReferenceNetlist.h: 40823c8ed 11, c8aafbd96 13, tip 21.
- **Fix:** Change P5.30's row and log line 334 to 16. Mark the validation row P5.4a's count note as wrong.
- **Verifier:** The 17-vs-16 half is already recorded as found in the ledger itself. Validation row 207 says 'commit 819c68eb1 changes 16 trace golden files, not 17', and log:366 lists it. Only the uncorrected row (ledger:118) and log:334 remain, which is a known open fix, not a new finding. The second half is new and right. At c8aafbd96, TestReferenceNetlist.h declares 13 `void test` slots, which with QtTest's implicit initTestCase/cleanupTestCase is 15 passes. The validation's '19' is the count at its own HEAD (6e4e71c48 has 19, after e92bdf420, 30dec0101 and def287113), so its 'count corrected' for P5.4a is wrong.
- **Corrected fix:** Apply the correction the validation already found (P5.30's row and log:334 say 16). Mark the validation table's P5.4a 'count corrected' as wrong: 15 was right at c8aafbd96, and 19 is a later commit's count.

### LEDGER-17 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:85`
- **Quote:** | P5.7e | P5.7's row says "Re-run here: no covering rule fails its test", which reads as a surviving covering-rule mutant, and the row does not name it | todo |
- **Problem:** P5.7e misreads its source. In this ledger 'Re-run here: <mutant> fails <test>' names a mutant that was killed: P5.6 'every node its own cause (2 cases fail)', P5.8 'no survivors fails two tests'. So 'no covering rule fails its test' says the covering-rule-removed mutant failed testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge. The test exists, and its comment says 'without the covering rule it holds 0'. The row's premise is false.
- **Evidence:** ledger lines 72, 80, 87 (same phrasing); TestReferenceSimulator.cpp:2007-2014.
- **Fix:** Close P5.7e and reword P5.7's sentence to 'the mutant without the covering rule fails testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge'.
- **Verifier:** The premise is false. The ledger writes 'Re-run here: <mutant> fails <test(s)>' for killed mutants: P5.6 ('every node its own cause (2 cases fail)'), P5.8 ('no survivors fails two tests'). So 'no covering rule fails its test' says the covering-off mutant was killed, consistent with the comment at TestReferenceSimulator.cpp:2013. But closing P5.7e loses its check: 'the list of mutants the agent reported against the covering rule's code, and that each one fails a test'. The rule's code has more than one site (the clock rule, gate covering and schedule covering), and ANALYSIS_05:1629 names separate needed mutants for them, so one killed mutant does not settle each site.
- **Corrected fix:** Reword P5.7's sentence to name the killed mutant and its test. Re-scope P5.7e, rather than close it, to ANALYSIS_05's per-site covering mutants (the clock rule at ~1876-1879, gate covering at ~1808, schedule covering at ~1632), or merge it into the row that carries them.

### LEDGER-19 (partly; low; test; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:155`
- **Quote:** | P5.42b | ... The fix warms up unrecorded (up to 64 steps) until every output is a level; the six classes pass ... | done |
- **Problem:** Two done rows change checks without a recorded break-on-purpose, which 'a check counts once it has failed' requires. P5.42b's warm-up (e21fed04f) changes what the SystemVerilog differential compares, and it could hide a real non-level, yet no mutant is recorded. P5.41's rewrites of TestLevel1JKFlipFlop (45bbe1b2a) and TestFeedback (8329317e6) are new checks with no shown failure. P5.42a got its follow-up row, P5.42c; these two have none.
- **Evidence:** ledger rows P5.41 (line 152) and P5.42b (line 155): no 'shown to fail' or mutant; the log's 2026-11-03 entries for both name only passes.
- **Fix:** Add rows: break the warm-up (for example, record from step 0, or warm up past a never-level output) and the JK/feedback test changes once each, recording the failures.
- **Verifier:** The P5.41 part is right. Rows ledger:152 (45bbe1b2a, 8329317e6) record no shown failure for the rewritten TestLevel1JKFlipFlop and TestFeedback checks, and validation row 225 says their bodies were not re-read. The P5.42b part is mis-aimed. e21fed04f's warm-up is a harness relaxation, not a new check: it skips up to 64 steps as setup until every LED is a level. Breaking it on purpose proves little. The real risk is masking, and ANALYSIS_05's analysed P5.42d package (order of work step 3: 'warm-up removed') already proposes removing it.
- **Corrected fix:** Add a row for P5.41: re-run both rewritten classes once with the old behaviour or a mutant in (e.g. JK without the async clear's effect, the ring with one inverter undriven), recording the failures. Leave the warm-up to P5.42d's package C ruling (its removal). If it is kept, record a mutant warming past a never-level output and show it fails.

### LEDGER-21 (partly; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:447`
- **Quote:** No application or test code changed.
- **Problem:** The branch's last eight commits record reviews of other plans' branches on plan 5's branch: a45e35d8b (02a), 0d50da812 (02b), 7cf001e49 (01), 00664db67 (02), b3dc7b0c8 (02c), e38010d28 (04), 0c6a5c439 (00-plans), 657d85b7b (03). Each adds only its own .claude/REVIEW_0*.md. The rules put work that belongs to a plan on that plan's branch, and plan 5's log names none of them. They also inflate the branch's commit count (LEDGER-6).
- **Evidence:** git show --stat of each: one file, .claude/REVIEW_0x_*.md, 778 to 2534 lines; git rev-list --count origin/05-semantics..05-semantics = 8 (unpushed).
- **Fix:** Move each review commit to the branch it reviews, restacking the later ones, or record in the log why they live here.
- **Verifier:** The facts hold. a45e35d8b, 0d50da812, 7cf001e49, 00664db67, b3dc7b0c8, e38010d28, 0c6a5c439 and 657d85b7b each add only their own .claude/REVIEW_0*.md for another branch (778 to 2534 lines). Plan 5's log names none, and a ninth commit of the kind, 4c225761b (CI failures across all nine branches), now follows. origin/05-semantics..05-semantics = 9. But PLAN_rules:121-124 governs fixes to a landed plan's code and 'work the user places in it'. Review records produced by a cross-branch workflow, unpushed and staged at the tip the same day, are a placement choice the rule does not clearly forbid. So the defect is mainly that the log does not record them. The commit-count inflation is cosmetic.
- **Corrected fix:** Record in plan 5's log why the cross-branch review records (and the CI-failures record) sit on 05-semantics. Or, at the next restack (already planned for the CI fixes), move each REVIEW_0x file to its branch as a commit of its own and the CI record to the lowest branch it concerns, re-mapping the later branches.

### OPEN-15 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:929`
- **Quote:** §2.15's numbers (306 of 4,540; 228 of 490) were measured with the first reading, so they would be measured again
  (P5.17).
- **Problem:** P5.6b's follow-up list is incomplete, and it points one item at the wrong row. P5.17 is "the five values at step 87 of the 8-bit stack pointer's walk, decoded". No row re-measures §2.15's 306 of 4,540 and 228 of 490 under reading B. P5.6b's "Then:" list (§2.7, §2.15 and §4.4; the reference; three cases; the L mutants) also leaves out §7's P5.20 termination proof. That proof is written for literal A ("lowers the changing inputs to Unknown"); under B, A is `s := s ⊔ f(x', s)`. The bound still holds (A is inflationary, then B descends from a point above f(x', s_A)), but the text and P5.20's assertion must change.
- **Evidence:** Ledger line 101 (P5.17 = step 87 decode); line 74 (P5.6b's 'Then:' list); PLAN §7 lines 1528-1532. Model loopread.py: B gives the same fixed point over 200 random member orders (`rise: [('literal', 'U', 'U'), ('together', 1, 0)]`).
- **Fix:** Add the re-measurement of §2.15's numbers as a row (with P5.10's draws), and add §7/P5.20's proof text to P5.6b's 'Then:' list.
- **Verifier:** P5.17 (ledger:101, plan:1303) is "The five values at step 87 ... decoded". It is not a re-measurement, and no row re-measures §2.15's figures. P5.6b's "Then:" list (ledger:74) leaves out §7's P5.20 proof (plan:1528-1532). That proof says A "lowers the changing inputs to Unknown", so it must be rewritten under B. The bound itself still holds: A is inflationary, each member moving at most once, and B descends from s_A ⊒ f(x', s_A). One part is overstated, in the finding and in §3.8's own sentence (plan:929). "306 of 4,540" comes from a random acyclic draw (plan:343, :423-425), which has no zero-delay loop, so §2.7's reading cannot change it. Only the loop figures depend on P5.6b: 228 of 490 (plan:348) and the 267 values at 26 steps of the shipped walks.
- **Corrected fix:** Correct §3.8's pointer (P5.17 is the step-87 decode). Add a row, or a note on P5.16 and P5.10, that re-measures the loop-dependent figures (228 of 490 and the shipped walks' 267 values) under the ruled reading, and say that the acyclic 306 of 4,540 is unaffected by §2.7. Add §7's P5.20 proof text and its assertion to P5.6b's "Then:" list.

### OPEN-17 (partly; low; history; done work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:11`
- **Quote:** **Branch:** `05-semantics`, from `04-ics-and-format` at `36433e9da` (plan 4's final record), 74 commits above it.
- **Problem:** The ledger's branch facts are stale or contradict each other, and two cited probe bases can be garbage-collected. 05-semantics is 117 commits above 36433e9da, not 74. The log (line 233) says 36433e9da is "now not an ancestor", while the header and git say it is one. The probe bases 4b884bf0e (P5.6b's "Probe at 4b884bf0e", the pre-rewrite twin of ec8d9dda6) and 6e4e71c48 (every 2026-11-04 to 2026-11-11 validation) are on no ref, so gc will prune them, although the 2026-12-10 entry says every cited hash was re-mapped.
- **Evidence:** `git rev-list --count 36433e9da..05-semantics` gives 117. `git merge-base --is-ancestor 36433e9da 05-semantics` reports ancestor. `git branch -a --contains 4b884bf0e` and `--contains 6e4e71c48` print nothing. `git diff 4b884bf0e ec8d9dda6 -- Tests App` shows only TestReferenceSimulator.cpp with 11 lines.
- **Fix:** Correct the header count and the log's ancestry note. Either map 4b884bf0e to ec8d9dda6 (noting the fold of the budget pins), or tag or record both probe bases so they cannot be pruned.
- **Verifier:** The header is stale, but the reviewer's numbers are off. `git rev-list --count 36433e9da..05-semantics` gives 118, not 117. 117 is the count above 0dc09d998, which is 04-ics-and-format's current tip and the merge-base with 05-semantics. So the header's base hash 36433e9da is itself stale. It is an ancestor, so the log's "now not an ancestor" (line 233) contradicts git. 4b884bf0e and 6e4e71c48 are on no branch or tag, and are not reachable from the n7-tree worktree's HEAD (277773e4a). They are not prunable yet, though: reflog entries still hold them (05-semantics@{39} and @{65}, and the n7-tree HEAD reflog). They become prunable once the unreachable-reflog expiry (30 days by default) passes and gc runs, and 6e4e71c48's entries are already about that old.
- **Corrected fix:** Set the header's base to 0dc09d998 (04-ics-and-format's tip), 117 commits above it, and correct the log's ancestry note for 36433e9da. Map 4b884bf0e to ec8d9dda6, noting the folded budget pins. Record 6e4e71c48's tree as 9f168bd01's (R2 says so), or tag both probe bases, so the citations survive reflog expiry.

### REF-ROUNDS-5 (partly; low; test; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.cpp:316`, commit `2ef01bb17`
- **Quote:** Status referenceDLatch(const QVector<Status> &inputs)
  {
      // Order: enable, data, stored output. Level-sensitive: transparent while enabled, holding otherwise
      return readBothWays(inputs, [](const QVector<bool> &bits) {
          return ReferenceKernelsDetail::levelStatus(bits[0] ? bits[1] : bits[2]);
- **Problem:** The D latch rule is written twice. The simulator runs memoryLevels' DLatch case (ReferenceKernels.cpp:130-132) through referenceMemoryStep. TestReferenceKernels' latch checks (the monotonicity sweep at lines 168-178 and the hold/load checks at 194-195) call referenceDLatch instead, a separate formulation with its own input order that nothing outside the tests calls. referenceDFlipFlopChangingData (ac0550c26) is likewise test-only: it restates the edge-round rule as a merge of two readings, while the simulator applies §2.6 through referenceMemoryStep's orders and sampleMemory. So these kernel checks cannot fail for a defect in the code the reference actually runs. Ledger P5.5's 'D latch [is] read by the rule and [is] monotone' is a claim about the copy. This breaks the rule that each rule lives in one place.
- **Evidence:** `git grep -n 'referenceDFlipFlopChangingData\|referenceDLatch(' 05-semantics -- Tests/ App/` finds only their definitions in ReferenceKernels.{h,cpp} and their calls in TestReferenceKernels.cpp. ReferenceSimulator.cpp never calls them. A mutant of line 132 (memoryLevels DLatch) would leave TestReferenceKernels' latch checks passing.
- **Fix:** Make referenceDLatch and referenceDFlipFlopChangingData thin wrappers over referenceMemoryStep(ElementType::DLatch / DFlipFlop, ...), or delete them and point the kernel tests at referenceMemoryStep. Then break memoryLevels' DLatch case once to show the latch checks fail, and correct P5.5's note.
- **Verifier:** The latch half is confirmed:
  - referenceDLatch (ReferenceKernels.cpp:316-321) is its own readBothWays formulation, input order (enable, data, stored). It was written in 2ef01bb17, before memoryLevels gained its DLatch case (order D, enable) in b6ccdde61, and was never retargeted.
  - TestReferenceKernels' latch monotonicity sweep (lines 167-178) and its hold/load checks (194-195) call only this copy. `git grep` finds no caller in ReferenceSimulator.cpp.
  - So a mutant of memoryLevels' DLatch case (130-132) leaves those kernel checks passing, and P5.5's 'D latch read by the rule and monotone' describes the copy.
  The flip-flop half is overstated:
  - referenceDFlipFlopChangingData calls referenceDFlipFlop, which calls referenceMemoryStep (lines 298-314), so it runs the same memoryLevels and singleStep the simulator uses.
  - A mutant of the DFlipFlop case would fail testChangingDataIsUnknownWhereItDiffers and testMemoryHoldsLoadsAndKeepsItsClock.
  - Only its two-readings merge is a test-local restatement of §2.6's edge-round rule beside sampleMemory's order enumeration, and sampleMemory is checked in TestReferenceSimulator.
- **Corrected fix:** Make referenceDLatch a wrapper over referenceMemoryStep(ElementType::DLatch, ...) in memoryLevels' port order, or delete it. Run the monotonicity sweep and the hold/load checks on referenceMemoryStep, which also covers P5.5's open T, JK and SR flip-flops and SR latch. Break memoryLevels' DLatch case once to show the kernel checks fail. Correct P5.5's note. referenceDFlipFlopChangingData can stay as a test oracle over the shared kernel, or be stated as one order enumeration through referenceMemoryStep; it is not a second copy of the kernel.

### SPEC-09 (partly; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:116`
- **Quote:** a JK or a T flip-flop toggled from Q = ~Q = 1 (P5.29a), a flip-flop with S = R = 1, a select that addresses no input.
- **Problem:** The out-of-domain example for the SR flip-flop has no qualifier, while the JK and T examples are qualified 'toggled from'. Read literally, an SR flip-flop with S = R = 1 outputs Unknown at once, even with no rising edge. Both the engine and the reference make S = R = 1 out of domain only at a rising edge, and otherwise hold. DEVELOPER_GUIDE.md:948 and 951 ('an SR flip-flop with S = R = 1') carry the same gap. Within §2.0 itself, the Primitives bullet (plan line 119) lists 'a JK from Q = ~Q = 1' only, while the Out of domain bullet three lines above includes the T flip-flop.
- **Evidence:** ReferenceKernels.cpp:118-123 `const bool rise = ...; if (rise && r.at(0) && r.at(2)) { next = {Status::Unknown, Status::Unknown}; }`. KernelLogic.cpp srFlipFlop: `if (rise) { if (r[6] && r[7]) { q = {Status::Unknown, Status::Unknown}; ...`.
- **Fix:** Write 'an SR flip-flop with S = R = 1 at a rising edge' in §2.0 and in the guide, and add the T flip-flop to §2.0's Primitives bullet as the guide has it.
- **Verifier:** The T-flip-flop gap is real. Plan §2.0's Primitives bullet (119) lists only 'a JK from Q = ~Q = 1', while the Out of domain bullet (116), guide:951 and P5.29a include the T flip-flop. The SR qualifier is a nit, not a wrong rule: §2.0's Events bullet and §2.3 ('A flip-flop stores on a rising edge') already make a flip-flop sample only at an edge, so in context 'an SR flip-flop with S = R = 1' cannot mean Unknown without an edge. The quoted code is accurate (ReferenceKernels.cpp:117-123).
- **Corrected fix:** Add the T flip-flop to §2.0's Primitives bullet. Optionally write 'at a rising edge' after S = R = 1 in §2.0 and the guide for clarity.

### SPEC-10 (partly; low; spec; done work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:110`
- **Quote:** including data that goes from a level to Unknown and an edge that is only possible (P5.30e, P5.30f). Decided (P5.30, 2026-11-03): the round case is Unknown where the old and new data differ.
- **Problem:** §2.0 and the guide state the sampling rule differently. The guide adds that a latch reads its enable both ways ('closing in each reading in which the enable falls') and includes 'a close that is only possible'. It also says Unknown where old and new data 'differ in some reading', which is what makes data going from 1 to Unknown an Unknown (P5.30f). §2.0 has neither the latch sentence nor 'in some reading'; 'where the old and new data differ' leaves 1 to Unknown open, and so does P5.D25 ('give different levels', plan line 1476). P5.31a records the guide as read against §2 subsection by subsection, but §2.0 was not brought into line here.
- **Evidence:** dg.md:940-944: 'A latch reads its enable the same way, closing in each reading in which the enable falls. ... an edge or a close that is only possible included: the result is Unknown where the old and the new data differ in some reading.' plan.md:110-111 as quoted.
- **Fix:** Bring §2.0's Events and sampling bullet (and P5.D25) to the guide's wording, or name the guide as the one place where the rule lives and reduce §2.0 to a pointer.
- **Verifier:** Part of the claim is wrong. §2.0 (plan 109-110) explicitly includes 'data that goes from a level to Unknown and an edge that is only possible (P5.30e, P5.30f)' in the same sentence, so 1 to Unknown is not left open there. The 'Decided ... where the old and new data differ' clause records the original ruling. What is real: plan §2 never states that a latch reads its enable both ways or that a close that is only possible counts. §2.0 covers flip-flops only, and §2.6:200 says only 'a latch closing as its data changes'. The guide (940-944) states both, so the two texts differ. P5.D25 (1476) says 'give different levels', which is weaker than the guide's 'differ in some reading'.
- **Corrected fix:** Add the latch's enable read both ways and the possible close to §2.0/§2.6, and word P5.D25 as 'differ in some reading' (or point it to §2.0). The data-to-Unknown text needs no change.

### TODO-A-7 (partly; low; reference; both work; at the tip: live)

- **Where:** `Tests/Common/ReferenceSimulator.cpp:179`
- **Quote:** int muxSelectLines(const int inputs)
  {
      int lines = 1;
      while ((1 << lines) < inputs - lines) {
- **Problem:** The reference's Mux, Demux and truth-table semantics are line-for-line copies of the application's: muxSelectLines, demuxSelectLines, selectValue, the out-of-range-to-Unknown lambda, the MSB-first row and the `rows * output + row` layout with rows = 1 << maxInputSize. The reference is meant to be written apart from the implementation. As it stands, P5.5b's "Mux, Demux and truth tables against master" compares two copies of one function, which can only fail on engine plumbing and never on a misread select split or table layout.
- **Evidence:** ReferenceSimulator.cpp:179-209 against KernelLogic.cpp:136-150 and 444-459 (identical bodies). ReferenceSimulator.cpp:218-249 compute() against KernelLogic.cpp:342-389 mux/demux/truthTable (same lambdas). ReferenceSimulator.cpp:450 `node.rows = qsizetype{1} << element->descriptor().maxInputSize;` against KernelLogic.cpp:375.
- **Fix:** Derive the split from an independent source, such as the ports' names (In%n and S%n in Mux.cpp's inputAttributes) or the truth table editor's displayed row order. Record in P5.5b that the master comparison for these kinds is not independent until then.
- **Verifier:** The copying is real. ReferenceSimulator.cpp:179-209 (muxSelectLines, demuxSelectLines, selectValue) and compute()'s Mux, Demux and TruthTable lambdas (218-249) are line-for-line KernelLogic.cpp:136-145, 444-459 and 342-389, including the MSB-first row, `rows * output + row` and `qsizetype{1} << maxInputSize`. git log -S shows the reference's copy arrived in b6ccdde61, after the app's. The spec (DEVELOPER_GUIDE.md) states neither the Mux/Demux select split, nor the select bit order, nor the table's row order, so the reference had no spec text to implement. The proposed fix is wrong, though. Mux's port names are not an independent source: Mux.cpp:45 computes `dataInputs = element.inputSize() - KernelLogic::muxSelectLines(element.inputSize())` before naming In%n and S%n. Deriving the split from port names would compare the app with itself again.
- **Corrected fix:** State in the spec (§2 and the guide):
  - a Mux of n inputs has d data inputs and s select lines, the largest d with d + ceil(log2 d) = n, select line 0 the least significant;
  - a Demux's select count;
  - a truth table's row is its inputs with input 0 the most significant bit, and its key is laid out output-major over 2^maxInputs rows.

  Then rewrite the reference's split from that sentence with its own derivation, not KernelLogic's loop. Add a check that the app's port names (S%n count) agree with the reference's split. Until then, record in P5.5b that the master comparison for these kinds checks only plumbing.

### TODO-A-8 (partly; low; reference; done work; at the tip: live)

- **Where:** `Tests/Common/ReferenceKernels.h:13`
- **Quote:** Unknown is below every value, and the two levels and
   * Error are unordered among themselves.
- **Problem:** The reference's flat order differs from §2.1. The spec says Error is a tag on Unknown and "A tag changes no order", so Error sits with Unknown, below both levels. atMostInFlatOrder instead makes Error a fourth point above Unknown and unordered with the levels. The monotonicity sweeps therefore check Unknown<=Error pairs, which the spec treats as one value, and skip Error<=level pairs, which the spec orders. Those pairs are exactly the ones P5.20's termination argument with Error values needs.
- **Evidence:** ReferenceKernels.cpp: `bool atMostInFlatOrder(const Status a, const Status b) { return (a == b) || (a == Status::Unknown); }`. Plan §2.1: "In their order Unknown is below the two levels ... A tag changes no order."
- **Fix:** Define the order on values, the tag aside: a<=b iff sameValue(a,b) or a is not a level. Check the tag separately, under P5.5a's rule.
- **Verifier:** The mismatch is real. ReferenceKernels.h:13-14 says "the two levels and Error are unordered among themselves", and ReferenceKernels.cpp:180-183 implements `(a == b) || (a == Status::Unknown)`. Plan §2.1 instead says "Unknown is below the two levels ... A tag changes no order", and the header's own sameValue treats Unknown and Error as one value. So the defined order contradicts the spec. The consequence is overstated. readBothWays reads every non-level, Unknown or Error, both ways (its header doc), so for the reference's kernels an Error input gives the same value as an Unknown one. The skipped Error<=level pairs therefore add no value coverage beyond the Unknown<=level pairs the sweep already checks. The extra Unknown<=Error pairs act as an implicit tag check. The loss matters only for a kernel whose value tells Error from Unknown, such as an app kernel the sweep does not cover (TODO-A-5), and that is where P5.20's argument needs it.
- **Corrected fix:** Redefine atMostInFlatOrder on values as §2.1 states: a <= b iff sameValue(a, b) or !isLevel(a). Check the tag separately under P5.5a's rule (Error only where every deciding input carries it). Correct the header comment to match §2.1.

### TODO-A-11 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:85`
- **Quote:** P5.7's row says "Re-run here: no covering rule fails its test", which reads as a surviving covering-rule mutant, and the row does not name it
- **Problem:** P5.7e rests on a misreading. In P5.7's row, "no covering rule" is the name of a mutant, and "fails its test" means that mutant was caught. The same construction appears in P5.8's row ("Re-run here: no survivors fails two tests", mutant M26 caught) and in P5.6's ("every node its own cause (2 cases fail)"). P5.7's row names the two mutants that did survive in its next sentence. There is no surviving covering-rule mutant to find.
- **Evidence:** Ledger line 80, P5.7: "Re-run here: no covering rule fails its test. The unlock that counts an edge due at exactly its time, and a tie merge that never pulses, survived". Ledger line 87, P5.8: "Re-run here: no survivors fails two tests." The test exists: TestReferenceSimulator.h:89 testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge. The rule is at ReferenceSimulator.cpp:1872-1878.
- **Fix:** Close P5.7e as a misreading. Optionally reword P5.7's sentence to "the mutant that removes the covering rule fails testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge".
- **Verifier:** The reading is right: in this ledger "<mutant> fails <test>" names a caught mutant. Compare P5.8's "no survivors fails two tests" (M26) and P5.6's "every node its own cause (2 cases fail)". So P5.7's "no covering rule fails its test" reports the rule-removed mutant caught. The test exists (TestReferenceSimulator.h:89), and so does the rule (ReferenceSimulator.cpp:1872-1878). But closing P5.7e outright is wrong. The covering rule lives at several sites, not one:
  - the clock pulse (1872-1878);
  - the gate covering (~1808);
  - the schedule covering (~1632);
  - the loop and memory paths (~1994, 2197);
  - the tie merge (1543-1572).

  Only the removed-rule mutant was re-run. ANALYSIS_05's needed-mutants list (line 1629) runs each site's mutant and says "A survivor gets its own row, which also closes P5.7e", so P5.7e's check ("each one fails a test") still has work behind it.
- **Corrected fix:** Reword P5.7e: its premise sentence is a misreading (the removed-rule mutant was caught). Keep the row open as the per-site mutant run from ANALYSIS_05 line 1629. Close it when each covering site's mutant fails its pinning test.

### TODO-A-15 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:63`
- **Quote:** The random circuits put truth tables in their building blocks (`RandomCircuit.cpp:389`).
- **Problem:** This claim is false. RandomCircuit.cpp:389 is a top-level truth table, and none of the eight building blocks (toggle, half-adder, inverter, nand-latch, or-of-three, counter, mux, wireless-channel) holds one. ANALYSIS_05 (P5.4d+P5.4e, amendment d) says so, but the row was not corrected. The consequence nobody records: no generated circuit can reach P5.4e's defect, so the random oracles (P5.9, P5.10) cannot check P5.4e's fix.
- **Evidence:** RandomCircuit.cpp:389 `if (type == ElementType::TruthTable) {` inside makeRandomCircuit's top-level logic loop. buildingBlockFiles() lists the eight writeBlock calls (RandomCircuit.cpp:330-338); buildToggleFlipFlop through buildWirelessChannel make no TruthTable. ANALYSIS_05_corrections.md: "(d) P5.4e's reach today is stated correctly: only truth tables inside ICs. The random building blocks hold none."
- **Fix:** Correct P5.4e's sentence. Add a building block with a non-default truth table (and a coverage count for it), so the random oracles exercise P5.4e once it lands.
- **Verifier:** The sentence is false. RandomCircuit.cpp:389 is in makeRandomCircuit's top-level logic loop, and none of the eight building blocks (lines 330-345 and the build* functions) makes a TruthTable. But ANALYSIS_05 already records this: (d) at line 58 ("The random building blocks hold none") and line 151. The ledger's P5.4e note "Analysed with P5.4d (2026-12-10): its reach today is truth tables inside ICs only" was added, but the old false sentence was left beside it. What is new: the random oracles cannot exercise P5.4e's fix, and no block with a non-default table exists. ANALYSIS_05 plans only a hand-written test (testSameCircuitAtEveryDepth, line 195).
- **Corrected fix:** Delete P5.4e's false sentence and cite ANALYSIS_05 (d). Optionally add a building block holding a non-default truth table, with a coverage count, so the random oracles exercise P5.4e once it lands (after P5.4d for nesting).

### TODO-A-16 (partly; low; reference; done work; at the tip: live)

- **Where:** `Tests/Common/RandomCircuit.cpp:364`
- **Quote:** source->setParam(ParamId::Delay, choices.below(100) / 100.0);
- **Problem:** The generator draws a clock's delay only in [0, 0.99] and labels its wireless nodes only "L0" to "L2".
  - It never produces a negative delay or ±1, the stored values P5.D36 keeps and the editor reduces, where a C++ fmod-sign reduction bug would show. Plan 6's lockstep and the engine's phase rule (P5.7f) are checked on these circuits, so the case that separates floorMod from fmod is never drawn.
  - It never produces an empty label, so P5.D34 (an empty label is no channel; W3) is outside the random oracles.
- **Evidence:** RandomCircuit.cpp:364 (delay draw) and :420 `node->setLabel(QStringLiteral("L%1").arg(choices.below(kWirelessLabels)));`. Plan §2.11: "A clock's delay d, a fraction of its period P from -1 to 1, is a phase". ReferenceSimulator.cpp:142 and :149 use floorMod, so the reference is right, but the lockstep against plan 6's clock never sees d < 0.
- **Fix:** Draw d over [-1, 1] including the endpoints, and give a share of Tx and Rx an empty label. Add both to testEveryFeatureIsGenerated and show it failing.
- **Verifier:** The coverage gap is real:
  - RandomCircuit.cpp:364 draws a clock delay in [0, 0.99];
  - line 422 labels only L0 to L2, so no negative delay, no ±1 and no empty label is ever drawn;
  - plan line 870 (R8's "Who meets it") even claims "The random circuits draw delays from 0 to 0.99 ... so the reference's walks meet every case", though R8's own cases include -1, -0.75, -0.5 and 1.

  The stated rationale is wrong. The reference's phase is unreduced (`node.phase = llround(d * 2 * half)`, cpp:437), and clockLevelAt computes `floorMod(floorDiv(time - clock.phase, half), 2)`. A positive d already makes `time - phase` negative before d·P, so the drawn delays do separate floorMod from fmod. A negative d is the case where that argument stays non-negative. Negative and ±1 delays matter instead for an implementation that reduces the stored d first (fmod(-0.25, 1) = -0.25), and for R8's waveform cases. Empty labels (P5.D34) are covered only by the hand-written testEmptyLabelIsNoChannel.
- **Corrected fix:** Draw d over [-1, 1] with the endpoints and ±0.5 included, and give a share of Tx and Rx nodes an empty label. Count both in testEveryFeatureIsGenerated, shown failing. Correct plan line 870's "meet every case".

### TODO-B-10 (partly; low; plan; todo work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:101`
- **Quote:** | P5.17 | The five values at step 87 of the 8-bit stack pointer's walk, decoded (§4.13) | todo | | New. A test pins each value with its cause |
- **Problem:** P5.17 rests on gpu-canvas's rules ('the five values the corrected rules add'). The rules that decide them here are still open (P5.6b's open decision on A) or changed (the edge-round rule). The reference also cannot yet read the stack pointer, which nests level1_d_flip_flop (P5.4d). Separately, §3.8 assigns P5.17 the re-measurement of §2.15's numbers under P5.6b's second reading, which P5.17's row does not include. The row also names no way to show its check failing, and neither does P5.18 ('Checked by the exact search where it runs').
- **Evidence:** PLAN_05:929-930: '§2.15's numbers (306 of 4,540; 228 of 490) were measured with the first reading, so they would be measured again (P5.17).' The stimulus is unchanged: steps 83-90 of level6_stack_pointer_8bit.txt match on gpu-canvas and 05-semantics. Ledger P5.6b (line 74): todo, open decision 1.
- **Fix:** Make P5.17 depend on P5.4d and the P5.6b ruling, and first re-establish which values step 87 adds under this branch's rules. Give the §2.15 re-measurement its own row. Add a 'shown to fail' to P5.17 and P5.18.
- **Verifier:** Real: PLAN_05:929-930 assigns P5.17 the re-measurement of §2.15's numbers ('so they would be measured again (P5.17)'), and P5.17's row (ledger:101) does not include it. Neither P5.17 nor P5.18 (ledger:102: 'Checked by the exact search where it runs') says how it is shown to fail. P5.6b's ruling (open decision 1) decides what step 87's values are. Partly recorded already: P5.4d's own row (ledger:62) says the nested-IC defect 'blocks every shipped counter and register with feedback: ... the stack pointer ... all embed level1_d_flip_flop', and the stack generator does instantiate it (create_level6_stack_pointer_8bit.py:96). So the dependency on P5.4d is recorded, just on P5.4d's side and not P5.17's.
- **Corrected fix:** Name P5.4d and P5.6b as P5.17's prerequisites in its row. Give the §2.15 re-measurement under P5.6b's ruling its own row. Add a 'shown to fail' to P5.17 (a mutant that undoes one decoded value's cause) and to P5.18 (a tier-selection mutant caught by the exact search).

### TESTS-2 (refuted; medium; test; both work; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestAudioElementHelpers.h:63`, commit `b78c7ee63`
- **Quote:** /// ... Its input, which is required, reads Error unconnected.
      QCOMPARE(audio.inputPort()->status(), Status::Error);
      QCOMPARE(static_cast<Status>(audio.param<int>(ParamId::Mark)), Status::Error);
- **Problem:** P5.43a's new test pins the behaviour the spec rules wrong. §2.16, in both the plan and the guide, says: "An input with two drivers reads Error (§2.2), so its output shows Error. An unconnected input reads its port's default, as every input does (§2.2)." The test instead asserts that an unconnected required input reads Error and that the buzzer or audio box shows the Error mark. The commit message repeats this ("An invalid input reads Error, so its output shows Error"). P5.43's analysed fix (split a missing wire from a conflict in `Port.cpp:124`, `:391`) will make the test fail, and neither P5.43 nor P5.43a names this test as one that must change. The spec text (f753b0194) predates the commit.
- **Evidence:** Plan §2.16 (plan.md:360-361) and DEVELOPER_GUIDE.md:1184-1185 say "An unconnected input reads its port's default". `Port.cpp:120-125` (revalidateStatus) and `:391` (`m_status = InputPort::isValid() ? status : Status::Error;`) are the Error path P5.43 calls the defect. Ledger P5.43 (line 158) does not mention TestAudioElementHelpers, TestBuzzer or TestAudioBox.
- **Fix:** Add this assertion to P5.43's row as a test that changes with the Port split, from Error to the port's default with no mark. Alternatively, drive the Error case through two drivers, which §2.16 does rule as Error, and leave the unconnected case to P5.43 with the spec's expectation.
- **Verifier:** The defect is real but already recorded, so it is not a new finding. ANALYSIS_05_corrections.md:1353 says "P5.43a's done test (TestAudioElementHelpers.h:56-64) contradicts §2.16 and changes". Line 1375 lists the audio mark as "pinned at Error by TestAudioElementHelpers.h:62-63". Line 1452 says "P5.43a's row should note it". Line 1488 gives the replacement expectation (port Unknown, mark Unknown) and its mutant ("the missing-wire branch back to Error; must fail for both types"). Line 1506 ties P5.43a/P5.43b to "the audio test changes". The quote is exact: the test at TestAudioElementHelpers.h:56-64 asserts Status::Error unconnected, against plan §2.16 (lines 360-361). But the reviewer's claim that nothing names the test is wrong, since ANALYSIS_05 does. What remains is applying ANALYSIS_05's correction to the ledger rows, which that file already asks for.

### TESTS-5 (refuted; medium; plan; todo work; at the tip: n/a)

- **Where:** `.claude/PLAN_05_semantics.md:1178`
- **Quote:** One causes file lists every trace in which they differ from `master`'s goldens, with its causes and nothing else: `power-on` ... and `race` ... A difference not listed, a listed trace that no longer differs, a malformed line and a unit named twice each fail.
- **Problem:** P5.14's two-cause design cannot hold for the two counters this branch changed. 779db7659 added a Reset input to level5_up_down_counter_4bit and level5_modulo_counter_4bit. Their traces went from `inputs=3` to `inputs=4`, and because drive() draws twice per input per step, every step after power-on gets different stimulus. A spec trace of today's counter therefore differs from `master`'s golden of the 3-input counter in level-to-level rows that neither `power-on` nor `race` describes. The one-sided rule would also label the Unknown before the first reset "race". The premise "differ from master's goldens" is also stale: P5.32, P5.30 and F5 already moved the app's trace goldens on this branch. §4.11 mentions the counters' reset (P5.42) but not its effect on the causes file.
- **Evidence:** `git show bab15ac4c^:.../level5_up_down_counter_4bit.txt | head -1` gives `inputs=3 observed=8`; the tip gives `inputs=4 observed=8`, with rows 0-15 all U and levels after (bab15ac4c changed 212 lines of the up/down trace and 238 of the modulo trace). TestSimulationTraceSnapshot.cpp drive() calls `walk.nextBit()` and then `walk.below(...)` for every input in id order.
- **Fix:** Before P5.14 is built, restate its baseline as the branch's own goldens at the start of P5.14, or add a third cause for a changed fixture with its own one-sided rule. Record which, and add a row for the two counters' traces.
- **Verifier:** The claim rests on reading "`master`'s goldens" as the trace goldens from before this branch. That reading is impossible: the trace goldens do not exist on the master branch at all (`git show master:Tests/Integration/SimulationTraceSnapshot/Components/level5_up_down_counter_4bit.txt` gives "exists on disk, but not in 'master'"). In this plan, "master" means the application's engine (`makeMasterTraceEngine`, TraceEngine.h:38) and its goldens in the tree. §4.11 itself says plan 2's fixes are already in those goldens, and that a later master change updates the causes file. On that reading, the spec traces and the app's goldens run the same 4-input counter fixtures (up/down `inputs=4`, modulo `inputs=6` at the tip) with the same walk, so adding Reset gives no stimulus difference that power-on or race would fail to describe. Both traces would also read Unknown before the first reset, so there is no difference to label race. The reviewer's "inputs=3 to 4" baseline is the 04-ics-and-format golden, which P5.14 would never compare against. The one real point: the app's goldens have already moved on this branch (F5, ruling 3, P5.42), so the list of differing traces will be smaller than §4.11's earlier counts (11 element runs, 37 circuits). That staleness in the counts is not the defect claimed, and §4.11's own rule ("a listed trace that no longer differs ... fails") handles it.

### TODO-A-4 (refuted; medium; plan; todo work; at the tip: live)

- **Where:** `.claude/PLAN_05_semantics.md:1118`
- **Quote:** - delayed: every memory element at 16 to 80 ns and every loop output read only through an Or of itself at 16 to 80
    ns, so no memory node or loop reads another's change in the instant it is made.
- **Problem:** The temporal and delayed draws put ICs among their parts. The building blocks hold memory (toggle, counter) and a loop (nand-latch). The reference gives every element inside an IC no delay, so a memory node or loop inside a block still reads another's change in the instant it is made. The delayed draw's stated invariant therefore fails for every circuit with such a block, and the temporal draw cannot put inner gates at 16-80 ns. This depends on the unruled P5.7d (g) (delays inside ICs, package B), and P5.10's row does not say so.
- **Evidence:** ReferenceSimulator.h:57-58: "Each element's delay in temporal mode ...; an element it does not name, and every element inside an IC, has none." ReferenceSimulator.cpp:348-350: `node.delay = (node.kind == Kind::Source) ? 0 : std::max<qint64>(0, delays.value(node.element, 0));` ("Question for the plan: ... a node inside an IC has none"). Ledger P5.7d (g) is open, re-analysed 2026-12-10 as a ruling.
- **Fix:** In P5.10's row, either exclude ICs with inner memory or loops from the temporal and delayed draws until P5.7d (g) lands, or record the dependency on (g) and order it before P5.10.
- **Verifier:** The defect is real, but ANALYSIS_05_corrections.md already records it under (g), delays inside ICs:
  - probesNeeded: "§4.7 delayed draw: count the blocks whose inner loops feed memory other than through a delayed Or. None: the premise holds. Some: §4.7 excludes them or names their exposures";
  - specChanges: "Plan §4.7: the temporal and delayed draws assign delays per definition element; a definition element is at 0 if it is a loop member in any instance; state how the delayed draw treats blocks whose inner loops feed memory directly (probe 3)";
  - codeChanges: RandomCircuit draws delays per building block's definition elements.

  The ledger's P5.7d row points to that re-analysis ("(g) a delay belongs to the definition element"). The task says not to re-report what ANALYSIS_05 records. The quote (ReferenceSimulator.h:57-58, cpp:348-350) is exact.
- **Corrected fix:** Nothing new beyond ANALYSIS_05's (g) amendments. When package B is ruled, add P5.7d (g) as an explicit dependency in P5.10's and P5.13's rows.

### TODO-B-3 (refuted; medium; plan; both work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:111`
- **Quote:** | P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Spec stated (§2.10). Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
- **Problem:** P5.25a's premise is false, so the row duplicates done work. The covering rule is already in the reference, and the traced circuit is already a test, both landed under P5.7. §7 still says 'The covering rule's implementation is P5.25a, not built', and the validation table says 'the covering rule, is todo (P5.25a)'. Of P5.25a, only showing that the traced circuit's test fails with the rule removed is left, and that overlaps P5.7e.
- **Evidence:** ReferenceSimulator.cpp:1868-1879: '// The covering rule (§2.10, P5.25): a flip-flop whose clock reaches Unknown from a level through a divergent Unknown ... clock.pulse = true;'. TestReferenceSimulator.cpp:2007 testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge: '// The traced circuit of the exact oracle with delays (§4.10): a Nor latch released from both sides at once races ... where without the covering rule it holds 0 (§2.10, P5.25)'. `git log -S` finds it added in 797405dc6 'test(sim): clocks, ticks, inertial delays, ties and covering unknowns (P5.7)'. Ledger P5.7 (line 80): 'the covering rule as a mark that crosses delays (§2.10)'. PLAN_05:1544-1545: 'The covering rule's implementation is P5.25a, not built.'
- **Fix:** Close P5.25a with ebb2393f5 and 797405dc6 once a mutant that removes the clock.pulse covering branch is shown to fail the traced-circuit test (fold this into P5.7e). Correct §7's sentence and the validation row.
- **Verifier:** Already recorded. ANALYSIS_05_corrections.md:1551 says: 'Close P5.13a with the copies and these rewrites ... §7's stale "P5.25a, not built" and P5.25a's "todo" are updated: the mark is built, in ebb2393f5'. :1640 says: 'P5.25a is updated to built (ebb2393f5), with its false "probe's traced circuit" corrected'. ANALYSIS also goes further than the finding. At :1532 it calls the test's provenance false ('Correct the false provenance at TestReferenceSimulator.cpp:2009 ... it is a Not/Xnor analog'). At :1530-1531 it asks for mutants at the clock rule (1876-1879), gate covering (1808), schedule covering (1632) and the tie merge, each against what it pins. So the finding's proposed closure, 'a mutant ... shown to fail the traced-circuit test', rests on the provenance ANALYSIS has already shown false. The finding's commit attribution is also off: `git log -S'The covering rule (§2.10, P5.25)'` gives ebb2393f5. 797405dc6 is only where the test was added.
- **Corrected fix:** Nothing new. Apply ANALYSIS_05 item (2) as written (:1527-1533, :1640).

### SPEC-11 (refuted; low; doc; done work; at the tip: live)

- **Where:** `DEVELOPER_GUIDE.md:903`
- **Quote:** evaluates kernels by the rule of What Each Node Computes (`ReferenceKernels`: the gates, the D flip-flop and the D latch). Its rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built yet
- **Problem:** The spec's status paragraph has been stale since the commits after f753b0194. The commit order is f753b0194 at position 77 of the branch, then b6ccdde61 (87), ec8d9dda6 (90) and ebb2393f5 (94). Those commits built rounds, loops, pulses and trips, and then time, settles, locks and rebuilds, and they added the T, JK, SR and SR-latch kernels to ReferenceKernels. P5.31a's note says the intro 'says what the reference has built', and no row records that it no longer does.
- **Evidence:** `git log --reverse 04-ics-and-format..05-semantics` positions: 77 f753b0194 (the last commit that touches DEVELOPER_GUIDE.md), 87 b6ccdde61, 90 ec8d9dda6, 94 ebb2393f5. `git log -S'case ElementType::JKFlipFlop' -- Tests/Common/ReferenceKernels.cpp` gives b6ccdde61.
- **Fix:** Rewrite the intro to what the reference has at the tip (every memory kind, rounds, loops, pulses, trips, clocks, delays, ticks, settles, rebuilds), or drop the status from the spec and keep it in the ledger. Add a row, or a note on P5.2 and P5.31a.
- **Verifier:** The staleness is real (guide:902-906 says the rounds, loops, pulses, clocks, delays, ticks, settles and rebuilds are not built, and lists only the D kernels, while b6ccdde61, ec8d9dda6 and ebb2393f5 come after f753b0194, the last commit that touches the guide). But it is already recorded: ANALYSIS_05_corrections.md:248 ('The stale guide intro (DEVELOPER_GUIDE.md:903-906) is fixed in the same pass') and :364 ('fix the stale intro that says delays, rounds and rebuilds are not built yet'). One shortfall in that record: it is bundled with item (g), which awaits a ruling, and has no ledger row of its own, although a pure doc fix needs no ruling. Its line range does cover the stale kernel list.

### TODO-A-17 (refuted; low; plan; both work; at the tip: live)

- **Where:** `.claude/LEDGER_05_semantics.md:111`
- **Quote:** | P5.25a | The covering rule in the spec and the reference: a clock reaching a divergent Unknown makes its memory node store Unknown (§2.10) | todo | | Spec stated (§2.10). Shown to fail: the probe's traced circuit (a racing NOR latch read through delays into a T flip-flop's clock) holds Q at 0 without it |
- **Problem:** P5.7 already built and mutation-checked the reference half of this todo row. The covering rule is in ReferenceSimulator, with its test, and P5.7's row reports the rule-removed mutant caught. Only the probe's specific traced circuit remains. P5.25a still reads as if the rule were unbuilt, and §5 places it in slice 4.
- **Evidence:** ReferenceSimulator.cpp:1872-1878 (covering mark: a flip-flop's clock going from a level to a divergent or covering Unknown is treated as a pulse). TestReferenceSimulator.h:89 testClockReachingADivergentUnknownThroughDelaysMayHaveSeenAnEdge. Ledger P5.7 (line 80): "the covering rule as a mark that crosses delays (§2.10) ... Re-run here: no covering rule fails its test".
- **Fix:** Narrow P5.25a to the traced probe circuit as a test (or mark the reference part done, citing ebb2393f5), and leave the covering rule's sufficiency to P5.13a's probe.
- **Verifier:** Already recorded. ANALYSIS_05_corrections.md (the P5.13a/P5.25 synthesis, about line 1551) says: "§7's stale 'P5.25a, not built' and P5.25a's 'todo' are updated: the mark is built, in ebb2393f5." It goes further than this finding. It records that P5.25a's "the probe's traced circuit" provenance is false: the in-tree test at TestReferenceSimulator.cpp:2009 is a Not/Xnor analog, not the traced circuit. It also plans per-site mutants and a sufficiency row. git log -S confirms the covering code arrived in ebb2393f5 and 797405dc6.
- **Corrected fix:** Apply ANALYSIS_05's correction once its package is ruled: mark P5.25a's reference part done (ebb2393f5), drop the false traced-circuit provenance, and open the sufficiency row it proposes.

## Coverage

What each reviewer read and checked, in its own words.

### REF-TIME

Read at 05-semantics: Tests/Common/ReferenceSimulator.h (whole) and ReferenceSimulator.cpp. In the .cpp I read the time, clock, delay, tie, settle, rebuild, mode-switch and copy paths line by line (1-510, 990-1854, plus the delayed-memory parts of sampleMemory and sampleFresh). I also read the unit's tests in TestReferenceSimulator.cpp (1590-2486, and the withTimeout and tick/settle helpers at 175-225), the diffs and messages of ebb2393f5, 5775b34bf, 797405dc6, 3944a572b, 23b8ff48c, 9bb46b6fc and e0a4fd636, plan §2.10-§2.14, §4.3, §4.4, §4.10, §9 and P5.D12-D16, the DEVELOPER_GUIDE sections Delays and Ties, Clocks, and Ticks and Settles, the ledger rows P5.3e, P5.7 to P5.8b and P5.13, REVIEW_05_reference_rounds.md (Time, settles and rebuilds; The rulings proposed) and ANALYSIS_05's tie items. I also read RandomCircuit.cpp (its clock and delay draws), the engine's ClockTiming.{h,cpp} and Clock.cpp, and the parts of ReferenceNetlist that ebb2393f5 changed. I checked that every ledger hash for P5.7, P5.7a, P5.7b, P5.8 and P5.8a is an ancestor of 05-semantics.

  Three Python models, all in /tmp/claude-1000/s/255042384893/scratchpad/p5-review/REF-TIME/:
  - clock_grid.py: the reference's clock grid against the exact §2.11 formula and the engine's microsecond half period.
  - settle_hold.py: a temporal settle, then a rebuild that adds a clock.
  - freq_edit.py: a replay of tickTo's functional loop after a rebuild that raises a clock's frequency.

  Checked and found sound, so not reported:
  - Phase reduction for d in [-1, 1], and the ruling's nine waveforms.
  - The unlock missed-edge count (the strict "<" convention).
  - Delayed memory nodes: they do schedule, at RS.cpp:1997 and 2225.
  - Inertial supersede and cancel in schedule().
  - Every tick, settle and instant helper in the tests runs inside withTimeout.
  - The copy's value semantics.
  - The key-by-type mutant in testMorphedNodeStartsFresh.

  Not re-reported because the ledger, the review or the analysis already holds them:
  - P5.7d (a) to (j), P5.8b, P5.7c, P5.7e and P5.7f.
  - The coarse tie trigger (ANALYSIS T8+P5.7c (c)).

  Not verifiable without a run: each finding's outcome is shown by code reading plus a Python replay of the code's own arithmetic. Each finding names the test that would show it.

### READERS

I read these files in full at 05-semantics: Tests/Common/PandaFile.{h,cpp}, ReferenceNetlist.{h,cpp}, RandomCircuit.{h,cpp}, TraceEngine.{h,cpp}, Tests/Unit/Simulation/TestRandomCircuit.cpp and TestReferenceNetlist.cpp. I also read a0e88719a's diff of TestSimulationTraceSnapshot, the messages of all 11 commits in the unit, and the hunks of 30dec0101.

  On the application side I compared the reader against:
  - the writer and loader: App/IO/Serialization.cpp (header, payload, readVersionNumber, deserialize, blob registry and file copies), ElementSerializer.cpp (save/load/saveParameters), IC::save, ConnectionSerializer::save and WorkSpace::save/pinsInOrder;
  - the pin order and port rules: App/Element/PinOrder.cpp, ICLoader.cpp (migrateFile, processLoadedItems) and Port::makeSerialId;
  - the element types: the Enums.cpp stream operators, the descriptors of InputRotary, Display7/14, Led, InputSwitch/Button, Clock, Node, TFlipFlop and Mux/Demux, and ParamValue's kinds;
  - ExternalFilePath, Scene::unsortedElements, Element::setPortSize and the readCircuit/observed paths of ReferenceSimulator.

  I checked the plan's §2.1-2.14 and §4.1-4.4, the §5 slices, the ledger's P5.1-P5.19 rows and its log, and grepped REVIEW_05 and ANALYSIS_05 so as not to re-report what they hold. Already known and not reported again: P5.4d-j, P5.3f/g, and the Rx-with-no-Tx default (ANALYSIS_05).

  Test registration (four places) is complete, and a scan of Tests/Common for unity-build name collisions found none.

  Python models in /tmp/claude-1000/s/255042384893/scratchpad/p5-review/READERS/:
  - scan.py and scan2.py parse all 410 .panda files in the tree: their revisions, whether the metadata holds a saved pin order, and a census of element types in current-format files.
  - pinorder.py models the app's and the reader's pin comparators.
  - A third model shows how argument evaluation order changes the generator's draws.

  Not checked: no build or test run, so these need a run to confirm:
  - the pin-order divergence end to end (READERS-1);
  - the allocation behaviour under ASan or i386 (READERS-2);
  - the macOS/clang draw order (READERS-3).
  Qt's own source was not available locally, so the QVersionNumber reserve behaviour rests on the app's own comment at Serialization.cpp:34-37.

### REF-ROUNDS

Read in full at 05-semantics: Tests/Common/ReferenceSimulator.{h,cpp} (rounds, combinational evaluation over causes, memory sampling over orders and branches, loop settles with their tiers and fallback, pulses and Path counting, divergent and covering marks, trips, budget, fresh sampling). Also read the memory part of Tests/Common/ReferenceKernels.{h,cpp}, the round, loop, pulse, trip and budget tests in TestReferenceSimulator.cpp (lines 340-1590 and 2007-2040), and TestReferenceKernels' memory tests. Compared these with plan §2.5-§2.10, §3.8, §4.5-§4.9 and §7, the spec in DEVELOPER_GUIDE.md (lines 896-1100), the ledger (P5.5, P5.6*, P5.20, P5.21, P5.25*) and REVIEW_05_reference_rounds.md (items 1-11, (e)), and did not re-report anything those already record. Checked: next_permutation and the subset search really reach every order; Kosaraju and the topological order; the trip's cycled set, its state equality and the budget's off-by-one (the 999/1000 test is exact); test registration in all four places; that the includes and calls touch only App/Core/Enums.h and Element's model accessors, with nothing from App/Simulation. Wrote Python models in /tmp/claude-1000/s/255042384893/scratchpad/p5-review/REF-ROUNDS/: loop_merge.py, covering_from_high.py, finish_flip.py, lumped.py and lumped_search.py. A suspicion that the loop tests cannot tell per-order enumeration from one lumped event found no separating circuit (lumped_search.py: 0 cases), so it is not reported. Not checked: anything that needs a build or test run. In particular, the C++ results for F1-F3 are not confirmed by running them; each finding names the run that would. Not checked: ReferenceNetlist, PandaFile, RandomCircuit, or the temporal, rebuild and tick code beyond where it meets the rounds.

### ENGINE

Read in full: 22b799047, 506c9cda7 (App and unit-test diffs, elements.txt golden diff), cf0938d5a, f2cee1f5b (with its golden companion 819c68eb1), 9f168bd01, d5a3721ba, 3de64b1b4 and b78c7ee63 (App, tests, inventory, CMakeSources). Also read the code around them at 05-semantics: StatusOps.h, KernelLogic.cpp, ElementSimState.{h,cpp}, the Element.cpp sim-state and refresh paths, ICSimulation.cpp, Simulation.cpp (update, initialize, restart, updatePort, updatePlaying), Port.cpp's input status, OutputMark.h, PicturePresenters.cpp (the mark, the segment key and overlay), the memory and constant descriptors, the ICLoader boundary setup, WaveformSimulator.cpp and the SV/Arduino status reads. I read plan §2, §3.3 (the P5.30c passes) and §4.15/§4.16, the whole ledger, and ANALYSIS_05's P5.43 section, to avoid re-reporting.

  Checks run:
  - Python model of the six gate closed forms against readBothWays's tag rule over every 4-valued vector up to 4 inputs: 0 mismatches.
  - Python model of the engine's tick (deferred memory commit, post-edge settle that skips Memory, idle-tick skip, edge-round rule) for a flip-flop clocked through a NOT feeding a rising-edge flip-flop (ENGINE-1).
  - check_exception_inventory.py on archives of all 8 commits and the tip: every site held.
  - Golden-diff counts: 9f168bd01's 49 entries confirmed; 506c9cda7's changed variants listed (ENGINE-2); b78c7ee63's bodies.txt only appends lines.
  - No new tr() strings in these commits; OutputMark.h is in CMakeSources in sorted order.

  Not checked (need a build or run):
  - ENGINE-1 in the real engine. The run that settles it: add the two-flip-flop test to TestSimulationUnit and run `./build/test_wiredpanda TestSimulationUnit`.
  - Pixel and atlas contents of the body snapshots, and the i386 atlases (already P5.43c).
  - The full suite at each commit; ENGINE-3's failure at f2cee1f5b is inferred from 819c68eb1 being goldens-only.

  Already recorded, so not re-reported: P5.29a, P5.30b4/b5/c/d/e/f/g/h/i, P5.32c, P5.36a, P5.43 with its audio-test contradiction, and P5.31b.

### TESTS

Read in full (git show): 45bbe1b2a, 8329317e6, 779db7659 (both generators, the CounterBuilder modes, both counter test classes), 71b44c626, 917cdde1e (the up/down SV diff), bab15ac4c (stat and the counter traces), e21fed04f, 819c68eb1, plus the test and golden parts of 22b799047, 506c9cda7, cf0938d5a, f2cee1f5b, 9f168bd01, 3de64b1b4, b78c7ee63 and a0e88719a. Also read the registration diffs (CMakeLists, CMakeSources, the runner) and, at 05-semantics, TestFeedback, the JK and both counter fixtures, generateDifferentialVectors with the SV harness around it, TestSequentialLogic's history tests, TestRandomCircuit, runMemory and the flip-flop kernels. Read the ledger, plan §3.3, §3.4, §4.11 to §4.16, §8 and §9, and grepped ANALYSIS_05 and REVIEW_05 for the warm-up and preamble.

  Checked empirically:
  - Every elements.txt section each of 506c9cda7, 819c68eb1 and 9f168bd01 changed was listed, and each value transition classified. All of 819c68eb1's and cf0938d5a's changes go from a level to Unknown; 506c9cda7's component traces go from a level to a level.
  - A Python model of plan 1's LCG walks and runMemory reproduces exactly: the D, T, JK and SR flip-flop sections (connected and last-open) before and after 819c68eb1; the D-latch sections before and after 9f168bd01 (this settles the open part of L5); and level3_register_1bit's trace before and after 819c68eb1.
  - The six body atlases from b78c7ee63 are pixel-identical over the old area.
  - The wire-pixel goldens are byte-identical between 506c9cda7 and the tip.
  - No IC embeds the two counters.
  - Every code commit was matched to the ledger's Commits columns.

  Warm-up question: a circuit that never settles still fails, because captureOutputs calls qFail in the checked run. A transient Unknown of up to 64 steps (for example, a broken reset on a circuit that also has a load) is masked. The analysis already records this (P5.42d, "P2 warm-up mask"), so it is not re-reported.

  Not checked (needs a build or run):
  - The wire-pixel "master matches" claim.
  - The hash-only CPU and fetch traces (P5.38a's scope).
  - The counters' gate-level traces.
  - Whether the mark's antialiased rows pass on i386 (P5.43c).
  - Any mutant re-run (P5.42c).

  Reference-only tests (TestReference*) were left to their own unit.

### KERNELS

Read at 05-semantics: Tests/Common/ReferenceKernels.{h,cpp} (all), Tests/Unit/Simulation/TestReferenceKernels.{h,cpp} (all), App/Simulation/KernelLogic.cpp (all), App/Core/StatusOps.h (all), ReferenceSimulator.cpp's compute() for Mux, Demux and TruthTable (lines 179-262), node building (410-470) and memory sampling (640-705, 1880-1960, 2210-2225); plan §2.0-2.6, §3.2 (445-448), §3.4, §3.5, §3.6, §3.8, §4.4-4.8, §5, §6 P5.D22-D37, §7, §9; DEVELOPER_GUIDE spec sections (896-1010, 1170-1185); ledger rows P5.5/5a/5b, P5.6/6a, P5.28a, P5.29a, P5.30-30h, P5.32a-c, P5.36a, P5.37 and the log; REVIEW_05 §7-8. Commits read in full: 0748aa513, 5373b7286, ea5562972, plus the style commits 5980e47b4, 932c820e2, 25ffe5d09 and the registration (four places, all present). Python models in /tmp/claude-1000/s/255042384893/scratchpad/p5-review/KERNELS/ (model.py transliterates the spec's rule, the reference's gates and memoryLevels/singleStep/referenceMemoryStep, and the app's StatusOps folds and runMemory per kind): gates over every four-value vector up to 4 inputs: app closed forms equal the rule, 0 mismatches; app vs reference memory for D, T, D latch, SR latch over every input/previous/state of the four values (mem2_*.txt), each mismatch classed against the known rows (P5.29a, P5.30d/e/f/g, L8); the SR latch agrees everywhere; JK and SR flip-flops were not run exhaustively (too slow), read only. Monotonicity of referenceMemoryStep in the current inputs, from states the previous inputs hold: D, D latch, SR latch 0 failures (T, JK, SR not finished). The old-vs-new rule of 5373b7286 over 8,164 gate vectors (oldnew.py). Not checked: anything needing a build or test run (each such claim names its run); displays beyond reading §2.16 (the LED rule matches the pointwise tag rule); the JK/SR memory sweep.

### TODO-A

Read at 05-semantics: the ledger (every row and the 2026-11-04 validation table), plan §2 (all of it), §3.8, §4.1-§4.9, §5, §6, §7, §8, §9; REVIEW_05_reference_rounds.md (all); ANALYSIS_05_corrections.md (P5.4d/P5.4e synthesis and the section index). Code read in an exported tree: Tests/Common/RandomCircuit.{h,cpp} (all), ReferenceNetlist.cpp (all), ReferenceKernels.{h,cpp} (all), ReferenceSimulator.h (all) and ReferenceSimulator.cpp (node building, compute(), the round loop and cycle search, the loop tiers, every "Question for the plan" site), TraceEngine.h, PandaFile::pinOrder, TestReferenceKernels.cpp (all), TestRandomCircuit.cpp (all), TestReferenceSimulator.h and selected bodies, App/Simulation/KernelLogic.cpp (all kernels), Element::setPortSize, IC constraints, Mux/Demux/TruthTable descriptors, ElementSerializer::validatePortCounts, CircuitBuilder::connect, plan 6's ledger rows P6.3/P6.6/P6.9/P6.10. Rows reviewed: every todo/doing/blocked row of slices 1-3 (P5.2a, P5.3/3e/3f/3g, P5.4d-j, P5.5/5a/5b, P5.6a-g, P5.7c-f, P5.8b/8c, P5.9-P5.12), plus P5.25a where P5.7's done work bears on it. One Python model (scratch app_dff_monotone.py) of the app's dFlipFlop kernel. Not checked: no build or test run (claims that need one are named with their run); slice A rows (P5.28-P5.43) and slices 4-5 beyond the dependencies named here; the PandaFile reader's format coverage (P5.4f/g) and the analysis's app-defect probes (P5.4j); the ledger header's base/commit count (stale: 36433e9da and 74 commits, versus 117 commits above it), which I left to the history unit.

### TODO-B

Read at 05-semantics: PLAN_05 §1, §2.0, §2.15-2.16, §3.2, §3.8, §4.7-§4.16, §5, §6 (P5.D20-D37), §7, §8, §9, §10; the ledger's rows P5.13 to P5.27, the slice-A rows §4.16 names, the validation table and the open-decisions header; PLAN_rules; PLAN_06 (§2.10, §2.13, §2.14, §4 steps, §6, §7, §8), PLAN_07 (§2.1, §2.7, P7.4), PLAN_08 (expected values, P8.D1/D8), PLAN_09/PLAN_10 (no plan-5 hand-offs found). I skimmed ANALYSIS_05 and REVIEW_05 by grep to avoid re-reporting what they already hold.
  Code read: Tests/Common/ReferenceSimulator.{h,cpp} (caps, LoopIteration, followOrders/followBranches, round readings, covering rule, sampleMemory), ReferenceKernels.cpp (readBothWays, atMostInFlatOrder, memory steps), TestReferenceSimulator (test list; the covering, subset and limit tests), TestReferenceKernels (the sweep), DEVELOPER_GUIDE spec section, App/Element/ElementSimState.cpp, StatusOps.h, Element::isValid, CI build.yml and fresh-deps.yml triggers, CMakeLists test timeouts, and the trace goldens on 05-semantics, master and gpu-canvas (stack pointer steps 83-90). I also read b28bb61ad's probe record and the commits 506c9cda7, cf0938d5a, 819c68eb1, 9f168bd01, 779db7659, b78c7ee63 and 22b799047.
  Python models (in scratch): loopmoves.py runs 200k random loops through the tag-rule kernel with A then B and found no member moving twice, so P5.20's premise holds with Error and there is no finding. order.py compares the reference's flat order with the spec's. barrier.py checks the round barrier against one-change-per-tick orders.
  Not checked: anything that needs a build or a run. That includes whether a mutant of the loop subset search survives, the run times of P5.16 and P5.26 on CI, and whether any of the 102 walks hits the barrier pattern on this branch's rules (the run would be P5.16's oracle with no exposure detector, over the 102 walks).

### OPEN

Read in full at 05-semantics: the ledger (open decisions, rulings lists, every row, the 2026-11-04 validation table, the log), plan §2 (2.0 to 2.16), §3.5 to §3.8, §5, §6 (P5.D1 to P5.D37), §7, §8, §9, REVIEW_05_reference_rounds.md (all), and ANALYSIS_05_corrections.md in large parts: P5.4d+e, (g) head, item 5, (f), T8+P5.7c, the P5.6d head, the P5.25/P5.13a and P5.42d specChanges, and the cross-item critic's gap list. Checked against code: ReferenceSimulator.cpp (runRounds, trip, schedule, the covering rule, keyOf, keepsState, subset guards), ReferenceNetlist.cpp (Rx with no Tx, the embedded-IC branch), PandaFile.cpp:459, RandomCircuit.cpp (building blocks, line 389), KernelLogic.cpp runMemory, ClockTiming.cpp, Port.cpp:119-126 and 386-393, Element::isValid and its callers, Node.cpp port attributes, memory element constraints, validate() in ElementInfo.h, the stack and D flip-flop generators, TestStatusOps:711-761, TestReferenceSimulator's covering test, plan 6's P6.D11, P6.33 and P6.5/P6.14, plan 8's P8.9/P8.11/P8.D1, git ancestry of every probe hash cited, and which /var/tmp/wiredpanda-scratch artifacts the plan cites still exist. Python models (scratch .../OPEN/model/), all re-run: (1) the level-1 D flip-flop component with D = Not(Q) under §2.7 literal and reading B over 200 evaluation orders; this confirms §3.8/K25 (literal gives Unknown, B gives Q 1, independent of order). (2) The six-Nand flip-flop, which confirms REVIEW item 2's table under both readings and finds a falling-clock case the plan does not record. (3) HEAD's ClockTiming against the phase ruling, which reproduces R8's table exactly. (4) A decode of Examples/nested.panda, which confirms revision 101 outside and 5.1 headers on both blobs, chain_c nested inside chain_b. Not checked: the ANALYSIS's P5.4f blob-registry defects (P5.4j), the (g) section beyond its head, P5.6d's M1/M2 traces, P5.43's port-split details, and P5.42d's CI timings. Nothing was built or run against the application; the claims that need a run name the run.

### SPEC

I read the plan's §2 (2.0 to 2.16) whole at 05-semantics, together with §3.4 to §3.8, §4.4 to §4.10, §6 (P5.D1 to P5.D37) and §7. I diffed §2 against DEVELOPER_GUIDE.md's spec section (`git diff 04-ics-and-format..05-semantics -- DEVELOPER_GUIDE.md`) rule by rule. To avoid re-reporting, I read the ledger's rows and log, all of REVIEW_05_reference_rounds.md, and the headings plus item 5 of ANALYSIS_05_corrections.md. I checked spec statements against the code that implements them: Tests/Common/ReferenceKernels.cpp (readBothWays, the memory step), ReferenceSimulator.cpp (rebuild, runRounds, runRound, the loop iteration, the clock grid), ReferenceNetlist.cpp (resolveInput, follow), TestReferenceSimulator.cpp (the clock-to-Unknown tests, testGateThatLosesAnInputKeepsItsOutput), App/Core/StatusOps.h, App/Simulation/KernelLogic.cpp (runMemory and the six memory kernels) and ClockTiming.h.

  Python models, in /tmp/claude-1000/s/255042384893/scratchpad/p5-review/SPEC/py/:
  - tagloop.py, tagloop2.py and tagloop3.py port the reference's readBothWays tag rule and its pass-limited loop iteration. They run random loops of 2 to 4 gates through algorithm A then B, for one event and for chains of four events, starting from power-on. No settle failed to converge, tags included, so I found no termination defect from Error tags.
  - memmono.py and memmono_run2.py port referenceMemoryStep, both its per-input orders and the kept clock. On consistent states, the D and SR latches have no flat-order violation. The flip-flops' violations are the kept-clock exception the spec already states. The D-flip-flop run was cut off at its 280 s limit, and JK and SR were not enumerated: too slow in Python.
  - The clock-grid quantisation check was an inline python3 -c run.

  Not done: no build and no test run. JK and SR flip-flop monotonicity was not enumerated. The interaction cases from the brief were traced by reading only: a phase-shifted clock into a closing latch led to SPEC-01; a divergent Unknown into memory and a pulse at a trip are already covered by REVIEW_05 (e) and T8 and P5.6c.

### LEDGER

Read in full at 05-semantics: .claude/LEDGER_05_semantics.md (rows, the 2026-11-04 validation table, the log); the plan's §5 (1261-1365), §4.16, §6 headings, §7, §8, §9 and §10; the plan's header; REVIEW_05_reference_rounds.md, its rulings, packages and order of work; RENDERING_BASELINE.md; RELEASE_NOTES.md headings; the CLAUDE.md and DEVELOPER_GUIDE.md diffs on the branch, and the guide's spec intro. Mechanical checks: set difference between the ledger rows and the §5 rows; status counts (33/4/76/1/1, which match); every 9-hex hash in the ledger, in the commit subjects and in the bodies checked for existence, ancestry (git merge-base --is-ancestor) and subject; every commit in 04-ics-and-format..05-semantics touching files outside .claude/ (51 of them) matched against the rows' Commits columns; the branch base and count (rev-list); the log's date order; plan counts (73 IC components, 16 goldens in 819c68eb1). Read-only CI evidence through gh: the runs on the pushed tip 42dae3660 (origin/05-semantics) and on 04-ics-and-format's tip, compared. I did not build or run tests. I did not review ANALYSIS_05's per-item conclusions in depth, which belong to other units, and I checked the spec's rules only where a ledger row depends on them.

### HIST-BUILD

Read all 116 commits of 04-ics-and-format..05-semantics (subjects, bodies, and the stat of every one of the 51 that touch files outside .claude/). Read in full the diffs of the 4 style commits, d5a3721ba, 22b799047's StatusOps hunk, 506c9cda7's test-expectation hunks, 30dec0101's stray hunk, 5775b34bf/23b8ff48c's deletions, and the CMakeLists changes of every commit that adds a test class.

  Checks run:
  - Exception inventory: exported each tree with git archive and ran `python3 -I Scripts/check_exception_inventory.py` at the base 0dc09d998 and at all 8 commits touching App/ (22b799047, 506c9cda7, cf0938d5a, f2cee1f5b, 9f168bd01, d5a3721ba, 3de64b1b4, b78c7ee63). Every one exits 0.
  - Translatable strings: none of the 8 App commits adds or removes tr(), PANDACEPTION or QT_TRANSLATE_NOOP.
  - Test registration: all four new classes (TestRandomCircuit, TestReferenceNetlist, TestReferenceKernels, TestReferenceSimulator) are registered in all four places, each in the commit that adds it.
  - Style: ran Scripts/fix_style.py over an exported copy of App/ and Tests/ at the tip. No changes.
  - Unity collisions: parsed the anonymous-namespace and Detail-namespace names, and the file-scope using-directives, across test_utils' 8 sources and all 243 test_wiredpanda sources. One collision is real (HIST-BUILD-08), confirmed with a 14-line g++ -fsyntax-only model. The `using namespace ReferenceSimulatorDetail` in test_utils' single unity unit leaks into TestUtils.cpp and TraceEngine.cpp, but they use none of its names today.
  - Ledger: checked every code commit against the Commits columns, and every hash cited in the ledger, plan, review, analysis and commit subjects for ancestry.
  - CI (read-only gh queries): pulled the logs of Build run 48681155332 (all 11 jobs), Lint run 48681155168 and API docs run 48681155306, all on the pushed 42dae3660. Its tree matches 05-semantics outside .claude/ (`git diff --stat 42dae3660 05-semantics -- . ':!.claude'` is empty).

  Not checked:
  - No build or test run. Whether plan 5's App changes pass GCC -O3 -Werror, GCC 13, i386 and the no-unity/PCH compile is unknown (HIST-BUILD-09).
  - The macos-15 TestUpdateController failure and the 2026-11-03 TestICRegistry/TestUpdateController failures were not traced. They are in code plan 5 does not touch.
  - Other stringop-overflow candidates may surface once lines 284 and 308 are fixed (ReferenceSimulator.cpp:340, 383, 391, 523, 1719, 1772, 2134).
