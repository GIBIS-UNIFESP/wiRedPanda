# Review of `01-characterization`

A workflow review (run `wf_194ddba6-40e`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 65; confirmed 45, partly 19, needs a run 0, refuted 1, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: live 64.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| CI | 5 | 5 | 0 | 0 | 0 | 0 |
| SCENE | 7 | 5 | 1 | 0 | 1 | 0 |
| SIM | 5 | 4 | 1 | 0 | 0 | 0 |
| APP | 3 | 3 | 0 | 0 | 0 | 0 |
| INFRA | 4 | 4 | 0 | 0 | 0 | 0 |
| POINTER | 4 | 1 | 3 | 0 | 0 | 0 |
| PROPS | 4 | 1 | 3 | 0 | 0 | 0 |
| DOCS | 13 | 9 | 4 | 0 | 0 | 0 |
| PERF | 9 | 5 | 4 | 0 | 0 | 0 |
| HIST | 11 | 8 | 3 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### CI-1 (confirmed; medium; build-ci; at the tip: live)

- **Where:** `.github/workflows/deploy.yml:199`
- **Quote:** APPIMAGETOOL_BUILD=951
  ...
  wget -q "https://github.com/probonopd/go-appimage/releases/download/continuous/appimagetool-${APPIMAGETOOL_BUILD}-${ARCH_TRIPLE}.AppImage" \
    -O appimagetool
- **Problem:** The pinned appimagetool build no longer exists. go-appimage's rolling 'continuous' release replaced build 951 with 954 on 2026-11-12, before this branch's tip (2026-12-10). So the release workflow's Linux AppImage packaging, on both ubuntu-24.04 and ubuntu-24.04-arm, fails at this wget on the next published release. Nothing warns about it beforehand: deploy.yml runs only on a release or a manual dispatch, so no CI run exercises the pin, and the design ('when that build is replaced, the download fails here') means the breakage is found only when a release is cut.
- **Evidence:** `curl -s -o /dev/null -w '%{http_code}' -L https://github.com/probonopd/go-appimage/releases/download/continuous/appimagetool-951-x86_64.AppImage` -> 404; same for aarch64 -> 404. `gh api repos/probonopd/go-appimage/releases/tags/continuous` lists only appimagetool-954-{aarch64,x86_64}.AppImage (sha256 f06bd2d3... / eca98d94...), updated_at 2026-11-12T19:49Z. `git grep -n APPIMAGETOOL 05-semantics -- .github` still shows BUILD=951 at deploy.yml:200.
- **At the tip:** 05-semantics:.github/workflows/deploy.yml:200 still pins 951 with the same digests.
- **Fix:** Move the pin to build 954 with its published digests (x86_64 eca98d94d8e0ba2b1b6109610caa578a8d7fe2b010c102af85560dc29a0e492f, aarch64 f06bd2d3fa599268992d27dc47e068b8e44ad2e16c080bc39b816199302e2e0c). Better, make the pin durable: mirror the checked AppImage as an asset of a release in this repository and fetch it from there by digest, or add a scheduled job that probes the pinned URL so a dead pin shows before a release.
- **Verifier:** The quote is exact at 01-characterization:.github/workflows/deploy.yml lines 196-207: APPIMAGETOOL_BUILD=951, with x86_64/aarch64 SHA-256 pins and wget from the go-appimage 'continuous' release. I re-ran the evidence. `curl -L` on appimagetool-951-x86_64.AppImage and appimagetool-951-aarch64.AppImage both returned 404. `gh api repos/probonopd/go-appimage/releases/tags/continuous` shows updated_at 2026-11-12T19:49:34Z, and the only appimagetool assets are build 954 (x86_64 sha256:eca98d94…492f, aarch64 sha256:f06bd2d3…2e0c), which match the reviewer's digests. The script runs under the default `bash -e` shell, so the wget fails and the AppImage packaging step stops on the next release. The comment above the pin and ledger row P1.37 do expect this ('the download fails when 951 goes and the pin moves'), but P1.37 is marked 'done' and has no open row for moving the pin. Build 951 is now gone, so the move that design calls for is overdue, and it is not a recorded open item. 05-semantics:.github/workflows/deploy.yml:200 still pins 951.
- **Corrected fix:** Move APPIMAGETOOL_BUILD to 954 with x86_64 eca98d94d8e0ba2b1b6109610caa578a8d7fe2b010c102af85560dc29a0e492f and aarch64 f06bd2d3fa599268992d27dc47e068b8e44ad2e16c080bc39b816199302e2e0c, and record the move in P1.37. Optional: make the pin durable by mirroring the checked binary as a release asset of this repository, or by adding a scheduled job that probes the URL.

### DOCS-1 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_rules.md:114`, commit `c1098e073`
- **Quote:** - **Checked before it lands.** ... / - **Each commit correct from its first line; nothing landed is rewritten.** A fix to a commit of the plan in progress
- **Problem:** The rule's bold title still says nothing landed is rewritten. The same bullet's body, as c1098e073 changed it, now says the opposite: "A plan that has landed is rewritten too when work belongs to it ... and every later branch is rebased onto it". Plan 1 itself was rewritten after landing for P1.40 to P1.42 and the 2026-12-10 restack.
- **Evidence:** `git show 01-characterization:.claude/PLAN_rules.md` line 114 has the title. Lines 119-123 say "A plan that has landed is rewritten too when work belongs to it". `git show c1098e073 -- .claude/PLAN_rules.md` replaced "A plan that has landed is never rewritten" in the body but left the title. `git grep -n 'nothing landed is rewritten' 05-semantics -- .claude/PLAN_rules.md` finds line 116.
- **At the tip:** 05-semantics:.claude/PLAN_rules.md:116 still has the old title.
- **Fix:** Retitle the bullet to match its body, for example "Each commit correct from its first line; a landed plan rewritten only with every later branch rebased".
- **Verifier:** At 01-characterization, .claude/PLAN_rules.md:114 reads exactly "- **Each commit correct from its first line; nothing landed is rewritten.**". Lines 119-123 of the same bullet say "A plan that has landed is rewritten too when work belongs to it ... and every later branch is rebased onto it". Line 38 defines "lands" as the plan's branch being finished, so "landed" means the same thing in the title and in the body, and the two contradict each other. `git show c1098e073 -- .claude/PLAN_rules.md` removes "A plan that has landed is never rewritten" from the body but leaves the title alone. `git grep` at 05-semantics finds the same title at .claude/PLAN_rules.md:116.

### DOCS-6 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:419`, commit `974dadd04`
- **Quote:** - **P1.D4. The registry keeps the element count.** The one production change of plan 1 (§4.1), since without it the
- **Problem:** P1.D4 and the plan's intro (lines 5-7: "Plan 1 changes the application in one place, which the fixture generator needs") say plan 1's only production change is the element count. The branch also adds a production API to App/: Simulation::setTimeSource and a TimeSource member through which every clock read now goes (974dadd04, P1.40). That is a feature, not one of the §4.6 fixes the intro excuses. A later plan that trusts "one production change" would miss that Simulation's clock reads were rerouted.
- **Evidence:** `git show --stat 974dadd04` lists App/Simulation/Simulation.cpp (16 +/-) and App/Simulation/Simulation.h (+9). The Simulation.h diff adds `using TimeSource = std::function<...>; void setTimeSource(TimeSource source);` and `TimeSource m_now = [] { return std::chrono::steady_clock::now(); };`. At 01-characterization, Simulation.cpp lines 96, 341, 365, 376 and 456 read `m_now()`.
- **At the tip:** PLAN_01 is unchanged at 05-semantics.
- **Fix:** Name both production changes in the intro and in P1.D4: the element count (§4.1) and the simulation's time source (§4.7, P1.D8).
- **Verifier:** PLAN_01 lines 5-7 say "Plan 1 changes the application in one place, which the fixture generator needs", and line 419 (P1.D4) says "The one production change of plan 1 (§4.1)". At 01-characterization, App/Simulation/Simulation.h:115 adds `setTimeSource` and :173 adds the `TimeSource m_now` member. Simulation.cpp:96, 341, 365, 376 and 456 read `m_now()`. Both come from 974dadd04 (feat(simulation)). This is a production feature described in §4.7, not one of the §4.6 fixes that the intro excuses. PLAN_01 is unchanged at the tip (lines 6 and 419).

### HIST-1 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:49`
- **Quote:** A commit cannot name its own hash, so each is listed here by the next one that records work; the last (`docs: record CI's pins, made on plan 1's branch`) closes this row as the plan lands and is named by its subject
- **Problem:** Five commits of the branch are in no Commits column of plan 1's ledger, against PLAN_rules ('every commit is listed in its row'): c1098e073 (docs: record the rendering baseline), ee4b01fd1 (docs: leave the checks beyond a change's own to CI, which edits PLAN_rules and CLAUDE.md), 1a51b1c07 (record P1.41), 0b8290989 (record P1.42) and d4ccbd067 (record the restack). P1.25 was closed at 919300571 as listing every commit, and the plan was then reopened for P1.40 to P1.42 without reopening P1.25.
- **Evidence:** comm of `git log --format=%h 00-plans..01-characterization` against the hashes in `git show 01-characterization:.claude/LEDGER_01_characterization.md` lists those five commits as branch commits absent from the ledger. `git grep -l <hash> 01-characterization -- .claude` finds none of them in any doc. At 919300571 the same comparison leaves only 919300571 itself, which the row names by subject, so the gap opened after landing. On 05-semantics ee4b01fd1 appears only in LEDGER_03's log prose and 0b8290989 only in LEDGER_04's prose.
- **At the tip:** LEDGER_01 is unchanged between 01-characterization and 05-semantics.
- **Fix:** List c1098e073 in P1.40, 1a51b1c07 in P1.41 and 0b8290989 in P1.42, each named by the next record. Give ee4b01fd1 and the restack record d4ccbd067 a row, or add them to P1.25, and reopen and re-close P1.25 with a dated log line.
- **Verifier:** I compared every commit in `git log --format=%h 00-plans..01-characterization` with the hashes in 01-characterization:.claude/LEDGER_01_characterization.md. Exactly five are missing: d4ccbd067, 0b8290989, 1a51b1c07, ee4b01fd1 and c1098e073. P1.25 (line 49) is 'done' and ends at f8a0015bc, then names 919300571 by its subject. PLAN_rules.md:68 and :105 say 'every commit is listed in its row'. c1098e073 also edits PLAN_01, PLAN_rules and RENDERING_BASELINE, and ee4b01fd1 edits PLAN_rules and CLAUDE.md, so no row records either rules change. At 05-semantics `git grep` finds d4ccbd067, c1098e073 and 1a51b1c07 nowhere under .claude. ee4b01fd1 appears only in LEDGER_03 log prose and the REVIEW files, and 0b8290989 only in LEDGER_04's P4.1 notes, where it is cited as plan 1's tip. LEDGER_01 does not change between 01-characterization and 05-semantics.
- **Corrected fix:** List c1098e073, 1a51b1c07 and 0b8290989 in P1.25, or in P1.40, P1.41 and P1.42 as each record's change, each named by the next docs commit. Give ee4b01fd1, a rules change, a row of its own or add it to P1.25. The last record (d4ccbd067) names itself by subject, as 919300571 did. Add a dated log line that reopens and closes P1.25.

### HIST-3 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:53`, commit `974dadd04`
- **Quote:** At `919300571`, whose code the branch's tip keeps, Build (run 40094865188), Sanitizers (40094865151), Lint (40094865160) and API docs (40094865141) are green
- **Problem:** Two code commits carry ledger edits that their messages do not mention, left behind by the restack's hash remapping. 2e15b068c ('test: pin what master's simulation computes') swaps `a02cf3b4d` for `8f9f71c22` in P1.25. 974dadd04 ('feat(simulation): read the time through a source') rewrites P1.29's CI commit from `26e08f319` to `919300571`. The second edit is also wrong: the cited runs ran on 26e08f319, which the restack record says keeps its hash ('a CI run ... keep their hash'), and the ledger's own log still says 'slice 5 is green on CI at `26e08f319`'. The row and the log now contradict each other, and the row credits a CI run to a commit CI never ran on.
- **Evidence:** `git show --name-status 2e15b068c` and `git show --name-status 974dadd04` both list `M .claude/LEDGER_01_characterization.md`. `git show 974dadd04 -- .claude/` shows `-... At \`26e08f319\`, whose code ...` and `+... At \`919300571\`, whose code ...`. Ledger line 206: '2026-10-24: P1.29 done: slice 5 is green on CI at `26e08f319`'. `git log -1 26e08f319` = 'docs: record CI's pins, made on plan 1's branch' (2026-10-24), the earlier copy of 919300571.
- **At the tip:** LEDGER_01 is unchanged on 05-semantics, and both commits are in its history.
- **Fix:** Restore `26e08f319` in P1.29 as the CI run's commit. Move both remap hunks out of the code commits and into the docs commits that record them, so 2e15b068c and 974dadd04 touch no ledger.
- **Verifier:** `git show 2e15b068c -- .claude/` changes P1.25 from `a02cf3b4d` to `8f9f71c22`. `git show 974dadd04 -- .claude/` changes P1.29 from 'At `26e08f319`, whose code...' to 'At `919300571`, whose code...'. Neither commit message mentions the ledger. The second edit is wrong. `gh run view 40094865188 --json headSha` returns headSha 26e08f319d02c196cb5be9a1636fe193dc13c5a4, so the cited Build run ran on 26e08f319, not 919300571. The 2026-12-10 rule in the log says 'a CI run ... keep their hash'. P1.28 keeps `1819e7bb5` for the same kind of citation. Log line 206 still says 'slice 5 is green on CI at `26e08f319`'. The code is the same (`git diff --stat 26e08f319 919300571` touches only .claude files), but the row now credits a run to a commit CI never built, and it contradicts the log. The 2e15b068c remap is correct by the rule, since a02cf3b4d is an earlier copy of 8f9f71c22 and names a change; its only problem is that it sits in a code commit. LEDGER_01 is unchanged at 05-semantics, and both commits are ancestors of it.
- **Corrected fix:** In P1.29, put back `26e08f319` as the commit the CI runs ran on. Optionally add that 919300571 keeps its code. Move the a02cf3b4d-to-8f9f71c22 remap out of 2e15b068c into the next docs commit, ba6450ab3, so the code commits do not touch the ledger.

### HIST-6 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:64`
- **Quote:** - 2026-10-31: P1.40 added at the user's word ("i want it done in one of the first plans so that we can then run it in
    the end of each plan to track IR"): plan 1 takes the rendering baseline, and every later branch is rebased onto it.
- **Problem:** P1.40, P1.41 and P1.42 are marked done, but no CI run is recorded for their commits and no slice row covers them. Slice 5's row, P1.29, records a CI run on 26e08f319, from before P1.40 existed. The §5 table assigns P1.40 to slice 5, which had already been checked. b9af5e0df removes the QT_FORCE_STDERR_LOGGING settings from build.yml and sanitizers.yml, so a CI run is the only check of that change, yet PLAN_rules says a plan lands only on a green run. P1.40 also has no dated 'done' log line: the log records only 'P1.40 added', while PLAN_rules requires a dated line for every status change.
- **Evidence:** The ledger rows P1.40 (line 64), P1.41 (65) and P1.42 (66) cite local runs only ('Suite 227/227, changed sources alone ...'; 'Shown to fail: without it, the run printed nothing'; 'run on Windows before the fix'). `grep -n 'P1.40' ledger` gives lines 64, 208-209 only, and line 208 is the 'added' entry. The P1.29 row lists `790c6ec72`, `5a1bbe6c2`, `0341f5bde`, and log line 206 says 'P1.29 done: slice 5 is green on CI at `26e08f319`'. `git show b9af5e0df --stat` lists .github/workflows/build.yml and .github/workflows/sanitizers.yml.
- **Fix:** Add a slice row, for example 'P1.40 to P1.42 green on CI', citing the Build, Sanitizers and Lint runs at the commit carrying b9af5e0df and 8651e562a, and add a dated 'P1.40 done' log line.
- **Verifier:** Rows P1.40-42 (lines 64-66) and log lines 208-213 record no CI run, and no slice row covers them. Line 208 is 'P1.40 added' with no dated 'done' line, against PLAN_rules:105 ('every status change gets a dated line'). PLAN_rules:131 says 'a plan lands only on a green run', and b9af5e0df changes build.yml and sanitizers.yml. It is worse than the finding says. `gh run list --branch 01-characterization` shows Build failed on every push after P1.40: e69abf813 (run 41258918330, copy of c1098e073), 6457e502f (41381762144, copy of 1a51b1c07) and 96aa07751 (41676795363, copy of 0b8290989). Each failed on job 'macos-15 Qt6.8.3', step 'Test'. None of this is in the ledger. The last green Build is 40094865188 on 26e08f319. A Build on the tip d4ccbd067 (48681142273) had no conclusion when checked.
- **Corrected fix:** Find the root cause of the macos-15 Qt6.8.3 test failures in runs 41258918330, 41381762144 and 41676795363, and fix them on plan 1's branch. Then add a slice row ('P1.40 to P1.42 green on CI') naming the failed runs, the fix, and the green Build, Sanitizers and Lint runs. Add a dated 'P1.40 done' log line.

### HIST-9 (confirmed; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.cpp:380`, commit `d3491cfde`
- **Quote:** QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep);
- **Problem:** The only check that run() and runFitted() add compares the probe's own loop arithmetic (now += kTickStep, kRunTicks times), so it cannot fail for anything the phase depends on. The commit, the plan and RENDERING_BASELINE.md all claim that every tick flips every 1 Hz clock, so every frame paints a changed circuit. Nothing checks that. If start() left the timer inactive, if the time source were not used, or if a prior pause shifted the phase, the clocks would not flip, the phase would count frames of a static circuit, and the test would still pass. This breaks PLAN_rules' 'a probe is shown to reach the state it asks about before its answer counts'. The ledger records only that two native runs print the same line.
- **Evidence:** The d3491cfde diff: phaseRun() is `for (tick...) { probe.now += kTickStep; probe.simulation->update(); paintFrame(...); }`, and reportRun() only qInfo()s statuses. The comment on kTickStep reads 'so every tick flips every clock and every frame paints a changed circuit'. Ledger P1.40: 'Two native runs of each phase print the same frames and outputs by status.'
- **At the tip:** Lines 380 and 394 are unchanged on 05-semantics.
- **Fix:** Record each Clock's level before and after every tick in run() and runFitted(), outside the collected function, and require a flip on every tick when the circuit has a clock. Break it once, for example by not calling startRun(), and show it fails.
- **Verifier:** At 01-characterization, phaseRun() (TestPerfProbe.cpp:238-246) only does `probe.now += kTickStep; probe.simulation->update(); paintFrame(...)`. The check at :380 and :394, `QCOMPARE(probe.now - start, kRunTicks * kTickStep)`, re-derives the loop's own arithmetic. In Simulation::update() (Simulation.cpp:95-102), clocks step only `if (m_timer.isActive())`, so a startRun() without start(), or without setTimeSource(), would leave clocks static and the test would still pass. reportRun() only qInfo()s the statuses. With 8 ticks of one flip each, every 1 Hz clock ends at its starting level, so even the printed line cannot show whether clocks flipped. Ledger P1.40 records only that two native runs print the same line, and the TestSimulation time-source test covers Simulation, not the probe. That falls short of PLAN_rules:70-71 ('a probe is shown to reach the state it asks about'). Lines 380 and 394 are unchanged at 05-semantics.
- **Corrected fix:** In run() and runFitted(), read each Clock's output level before and after every tick, outside the collected phase function (for example, step the loop from the test with a per-tick hook kept out of the toggle-collect function, or check a recorded per-tick vector afterwards). Require a flip on every tick when the circuit has a clock. Break it once (drop start() from startRun()) and show it fails.

### INFRA-1 (confirmed; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Unit/Logic/TestElementLogic.cpp:687`
- **Quote:** QCOMPARE(notGate.outputValue() == Status::Active, expected);
- **Problem:** A port read that turns a status into a bool is still in the suite after the port-reader conversion. For the row 'NOT gate input=1 (HIGH) -> output=0 (LOW)' (expected=false), an Unknown or Error output gives `false == false`, so the row passes. Tests/README.md, added by the same commit, says the opposite: 'A test that reads a port directly treats a non-level as a failure, never as 0' (README.md:340). The ledger's P1.19 row says a search found every such read. The risk grows at the tip, where plan 5 makes combinational outputs start Unknown (cf0938d5a).
- **Evidence:** `git grep -nE "== Status::Active" 01-characterization -- Tests` gives 28 hits. All are either strict, guarded by a level check, or drive an input, except `Tests/Unit/Logic/TestElementLogic.cpp:687`. The same file's other gate tests compare strictly, e.g. :64 `QCOMPARE(elm.outputValue(), expected ? Status::Active : Status::Inactive);`. Present unchanged at 00-plans:687. At the tip: `git show 05-semantics:Tests/Unit/Logic/TestElementLogic.cpp` line 756 is the same line, and README.md:345 still has the sentence.
- **At the tip:** 05-semantics:Tests/Unit/Logic/TestElementLogic.cpp:756; the README sentence is at 05-semantics:Tests/README.md:345
- **Fix:** `QCOMPARE(notGate.outputValue(), TestUtils::level(expected));` (or `expected ? Status::Active : Status::Inactive`, as lines 64/94/124 do).
- **Verifier:** The quote is exact at 01-characterization:Tests/Unit/Logic/TestElementLogic.cpp:687, in testNotGateViaBuilder. The 'input=1 -> output=0' row has expected=false, so an Unknown or Error output makes `outputValue() == Status::Active` false and the row passes. Tests/README.md:340 at 01 says 'A test that reads a port directly treats a non-level as a failure, never as 0'. The ledger's P1.19 row and its 2026-10-24 log entry say every `== Status::Active` read was enumerated and the missed ones fixed, so this read was missed and no open row covers it. I re-ran `git grep -nE "== Status::Active" 01-characterization -- Tests` and got 28 hits. The rest are guarded, strict, or drive an input (TestCPUBranch setOn). The line is unchanged at 05-semantics:Tests/Unit/Logic/TestElementLogic.cpp:756. The file does not include TestUtils.h, so the ternary form is the simpler fix.
- **Corrected fix:** `QCOMPARE(notGate.outputValue(), expected ? Status::Active : Status::Inactive);`, matching the file's other gate tests (e.g. :662). `TestUtils::level(expected)` also works if Tests/Common/TestUtils.h is included. Break it once by feeding an Unknown, and record that failure under P1.19.

### POINTER-1 (confirmed; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Integration/TestPointerSnapshot.cpp:392`, commit `e0cf4669f`
- **Quote:** void TestPointerSnapshot::testCtrlClickOnElementAddsAndStartsCloneDrag()
  ...
      f.c.led->setSelected(true);
      f.pointer.click(bodyOf(f.c.gate), Qt::ControlModifier);
      QCOMPARE(selection(f.scene), joinSorted({token(f.c.gate), token(f.c.led)}));
      QCOMPARE(f.scene->undoStack()->count(), 0);
- **Problem:** The test's name and plan §3.4 say a Ctrl press on an element starts a clone-drag, but nothing the test asserts depends on that drag. If the call `m_clipboardManager.cloneDrag(mouseEvent->scenePos());` is removed from Scene::eventFilter, the eventFilter still selects the element and swallows the press. The selection stays {gate, led} and the undo stack stays empty, so the test still passes.
- **Evidence:** 01-characterization:App/Scene/Scene.cpp:1326-1329: `item->setSelected(true); m_clipboardManager.cloneDrag(mouseEvent->scenePos()); return true;`. In ClipboardManager.cpp:216-273 (01-characterization), cloneDrag() only hides and re-shows unselected items, renders a ghost image, serializes the selection into a QMimeData, holds a SimulationBlocker and calls drag->exec(). None of that touches the selection or the undo stack. Under offscreen, which CTest forces for this class (CMakeLists.txt:1111), exec() returns at once: Qt 6.9.3 qoffscreencommon.h:57 has `Qt::DropAction drag(QDrag *) override { return Qt::IgnoreAction; }`. Commit e0cf4669f lists this gesture's break as 'the Ctrl press not selecting'; it records no break of the drag itself.
- **At the tip:** 05-semantics:Tests/Integration/TestPointerSnapshot.cpp:399-412 is unchanged. Scene.cpp:1663 still calls cloneDrag(), and cloneDrag() (ClipboardManager.cpp:276-300) was rewritten around DragPreview, with no test of whether the drag starts.
- **Fix:** Observe the drag. After the click, check `f.scene->findChildren<QDrag *>(Qt::FindDirectChildrenOnly)`: cloneDrag() creates `new QDrag(m_scene)`, and QDragManager::drag() only deleteLater()s it (qdnd.cpp:82-83), so it survives until the event loop runs. Expect one QDrag per Ctrl event (two for a click under offscreen) and that its mimeData() has MimeType::CloneDrag. Then break the cloneDrag() call once to see the test fail.
- **Verifier:** The quote is exact at 01-characterization:Tests/Integration/TestPointerSnapshot.cpp:392-405. Scene::eventFilter (Scene.cpp:1324-1329) calls item->setSelected(true), then m_clipboardManager.cloneDrag(...), and returns true. The selection change does not depend on cloneDrag. cloneDrag() (ClipboardManager.cpp:216-273) only hides and re-shows unselected items, builds an image, serializes the selection into a QMimeData, creates `new QDrag(m_scene)` and calls exec(). None of that touches the selection or the undo stack. Under offscreen, which CTest forces for this class (CMakeLists.txt:1111), QOffscreenDrag::drag returns IgnoreAction (Qt 6.9.3 qoffscreencommon.h:57), so removing the cloneDrag call leaves both QCOMPAREs true. Commit e0cf4669f's 'Shown to fail' list covers only 'the Ctrl press not selecting'. The ledger's P1.9 entry (line 100) says it knows a Ctrl click starts two clone-drags under offscreen, but no row records the missing check. At 05-semantics the test (lines 399-417) is unchanged, Scene.cpp:1663 still calls cloneDrag(), and no file under Tests/ looks for a QDrag (git grep finds only the ScenePointer cancel timer).
- **Corrected fix:** The proposed fix works. QDragManager::drag() only deleteLater()s the QDrag (qdnd.cpp:66-67/82-83), and ScenePointer::send runs no event loop that would process the DeferredDelete, so `f.scene->findChildren<QDrag *>(Qt::FindDirectChildrenOnly)` after the click finds the drags. Expect two (the release also matches the filter's LeftButton+Ctrl test) and a mimeData() with MimeType::CloneDrag. Then break the cloneDrag() call once to see the test fail, and record that break in the commit and the ledger row.

### SCENE-1 (confirmed; medium; doc; at the tip: live)

- **Where:** `Tests/Integration/TestPortLayoutSnapshot.cpp:112`
- **Quote:** TestUtils::snapshotTransform(port->transform()), QString::number(port->isRequired()),
- **Problem:** The port-layout golden reads another QGraphicsItem API of a port, QGraphicsItem::transform(), written as xf= on every port line. Plan 1 §3.1 and §9 and plan 9's P9.30 say plan 1's dumps read only a port's pos() and scenePos() (and a wire's path()). P9.30 is the row that makes plan 9 keep those accessors when ports leave the item tree, and it names the port-layout golden as one of the readers. So plan 9 is not told to keep transform(): taking ports out of the item tree would break the port-layout golden with no plan naming the cause, which is the very thing P9.30 exists to prevent.
- **Evidence:** git show 01-characterization:Tests/Integration/TestPortLayoutSnapshot.cpp, line 112 (xf=%5 from port->transform()). App/Wiring/Port.h:38 'class Port : public QGraphicsPathItem': transform() is QGraphicsItem's, and ElementOrientation.cpp:53 sets it with port->setTransform(t). PLAN_01_characterization.md:60-63: 'Of a port's and a wire's `QGraphicsItem` API the dumps read only a port's `pos()` and `scenePos()` and, for §3.2, a wire's `path()`; when plan 9 takes ports and wires out of the item tree it keeps accessors with those meanings, so the goldens hold (§9).' PLAN_01:476 says the same. LEDGER_09_editor.md:48: 'P9.30 | Keep a port's `pos()` and `scenePos()` and a wire's `path()` ... | Plan 1's scene-snapshot, wire-geometry and port-layout goldens read them'. LEDGER_01:92 item (5) makes the same claim. At 05-semantics, TestPortLayoutSnapshot.cpp:113 still reads port->transform(), and P9.30 and PLAN_01:476 are unchanged.
- **At the tip:** 05-semantics: TestPortLayoutSnapshot.cpp:113 reads port->transform(); LEDGER_09 P9.30 and PLAN_01 §3.1/§9 still list only pos(), scenePos() and path().
- **Fix:** Add a port's transform() (how a port's arrow is turned on an element whose graphic stays upright) to §3.1, §9, ledger line 92 and P9.30, so plan 9 keeps an accessor with that meaning.
- **Verifier:** Re-read: 01-characterization:Tests/Integration/TestPortLayoutSnapshot.cpp:112 writes `xf=` from `TestUtils::snapshotTransform(port->transform())` on every port line, and the golden depends on it. Extracting layouts.txt gives 18684 identity `xf=` values plus non-identity ones such as `xf=-1.0000,0.0000,0.0000,1.0000,64.0000,0.0000` (58) and `xf=0.0000,1.0000,1.0000,0.0000,40.0000,-40.0000` (14). P1.6's own commit message (69e9cdf65) lists the port's "transform" among what it pins. Even so, PLAN_01 §3.1 (lines 60-63) says the dumps read "only a port's `pos()` and `scenePos()` and ... a wire's `path()`", and §9 says the same for plan 9. LEDGER_01:92 item (5) repeats it, and LEDGER_09:48's P9.30 keeps only pos()/scenePos()/path() while naming the port-layout golden as a reader. No row covers transform(). At 05-semantics the read has moved to line 113, and P9.30 and the ledger text are unchanged.

### SCENE-3 (confirmed; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Integration/TestSceneSnapshot.cpp:533`
- **Quote:** const QString golden = QString(QUOTE(CURRENTDIR)) + "/Integration/WireGeometry/" + QTest::currentDataTag();
- **Problem:** The 84 WireGeometry goldens have no stale-golden check. testEveryGoldenHasACircuit walks only SceneSnapshot/. So when a top-level fixture is removed or renamed, or an edit is dropped from the seven-edit list, its <fixture>/<edit>.txt and .ports.txt stay in the tree, compared with nothing. The same class has testEverySnapPathGoldenHasAPath for SnapPaths/, and plan §3.1 makes the stale-golden test part of the scene snapshot; the wire-geometry goldens it also writes were left out.
- **Evidence:** git show 01-characterization:Tests/Integration/TestSceneSnapshot.cpp:454-476: testEveryGoldenHasACircuit uses sceneGoldensDir() = .../Integration/SceneSnapshot/ only. Lines 583-592: the snap-path stale check. No function lists Integration/WireGeometry. git grep -n WireGeometry 05-semantics -- Tests/Integration/TestSceneSnapshot.cpp finds only the dump and lines 477/495/532/533. git ls-tree -r 01-characterization Tests/Integration/WireGeometry gives 84 files in 6 fixture directories.
- **At the tip:** 05-semantics TestSceneSnapshot.cpp has no WireGeometry stale check.
- **Fix:** Add testEveryWireGeometryGoldenHasARow. Expect exactly <fixture>/<edit>.txt and <fixture>/<edit>.ports.txt for each Tests/Fixtures/*.panda and each of the seven edits (one shared edit list), and compare that with the directory's contents. Break it once with a stray file.
- **Verifier:** At 01-characterization, testEveryGoldenHasACircuit (TestSceneSnapshot.cpp:453-476) walks only sceneGoldensDir() = .../Integration/SceneSnapshot/. testEverySnapPathGoldenHasAPath (lines 583-592) covers only SnapPaths/. Nothing lists Integration/WireGeometry/, which is written by testWireGeometryAfterEdit (lines 478-538) from Tests/Fixtures/*.panda (six files) times seven edits. git ls-tree finds 84 files, 14 in each of the six fixture directories. When a fixture is renamed, or an edit is dropped from the inline list at line 490, its .txt and .ports.txt goldens stay in the tree unread. The LEDGER_01 grep for stale/"compared with nothing" finds no row for it. The 05-semantics file has no WireGeometry stale check either. The proposed fix is sound: share the seven-edit list between the _data function and the check, and compare the expected file set with QDir's entries, as testEverySnapPathGoldenHasAPath does.

### SIM-1 (confirmed; medium; design; at the tip: live)

- **Where:** `Tests/Integration/TestSimulationTraceSnapshot.cpp:147`
- **Quote:** const bool level = walk.nextBit();
- **Problem:** The circuit walk drives every input with an unbiased coin on every step, Reset and Clear pins included. A synchronous Reset that is Active on half the steps keeps the memory and counter components cleared for almost the whole run, so their traces pin almost no stored state. Retention across steps, counting and RAM read-back are hardly exercised, and these are the behaviours plan 5 and plan 6 are supposed to see change in these traces.
- **Evidence:** A script over the 01-characterization goldens counted how often the most common step occurs in each Components/*.txt (121 steps per circuit): level6_ram_8x8 119 (all-zero apart from steps 32 and 51), level6_register_8bit 110, level3_register_1bit 108, level5_program_counter_4bit 106, level7_cpu_program_counter_8bit 99, level7_instruction_register_8bit 97. Their IcPreview goldens show a "Reset" InputSwitch pin on each (for example level6_ram_8x8.txt `in 13: E14 InputSwitch port 0 "Reset"`). circuitTrace (lines 338-341) calls drive(input, walk) for every non-Clock input on every step, and drive sets setOn(walk.nextBit(), ...). At 05-semantics, level6_ram_8x8.txt still has 114 all-zero steps out of 121.
- **At the tip:** 05-semantics trace (a0e88719a) keeps the same drive() and the same walk; level6_ram_8x8 is all-zero on 114 of 121 steps.
- **Fix:** Bias the walk for reset- and clear-style pins, picked by their label (Reset, Clear, ~Clear, -Preset), towards their inactive level, for example Active once in 16 steps. Alternatively, drive each input to hold its level with high probability, so state can build up between resets. Regenerate the component goldens, and break a RAM or register write path on purpose to show that the new traces fail.
- **Verifier:** Re-read 01:Tests/Integration/TestSimulationTraceSnapshot.cpp:144-150: drive() does `const bool level = walk.nextBit(); ... input->setOn(level, position);`, and circuitTrace (lines 338-341) calls it for every non-Clock input on every step, with no bias. Reset is an ordinary InputSwitch pin on all six components (01:Tests/Integration/IcPreview/*.txt, e.g. level6_ram_8x8 `in 13: E14 InputSwitch port 0 "Reset"`). 01:Tests/Integration/IC/Generators/create_level6_ram_8x8.py:87-88 wires it as an "async clear of all cells", so it is Active on half the steps and wipes stored state. I re-ran the count myself over the goldens (121 steps each). At 01: ram_8x8 has the same step 119 times, register_8bit 110, register_1bit 108, program_counter_4bit 106, cpu_program_counter_8bit 99, instruction_register_8bit 97. At 05-semantics: 114, 98, 99, 106, 99, 84. Plan 1 §3.5 ends "Plan 5 names every difference from these traces by its cause", so traces that hold almost no stored state weaken that purpose. No ledger row at 01 or at the tip records this.
- **Corrected fix:** Prefer the generic fix to biasing by label: have the walk keep each input's level with high probability (for example, change it once in 8 steps), so state can build up between resets. Label matching (Reset/Clear/~Clear/-Preset) is fragile. Regenerate the component goldens, then break a RAM or register write path on purpose and record that the new traces fail.

### APP-1 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:6`
- **Quote:** Plan 1 changes the
  application in one place, which the fixture generator needs: the status bar's element count comes from a count the
  item registry keeps, instead of a sort of the circuit.
- **Problem:** The plan says it changes the application in only one place: here, and again at line 419 ("P1.D4. ... The one production change of plan 1 (§4.1)"). The branch makes a second production change that is not one of the CI-blocking defect fixes line 7 lists. That change is 974dadd04, a public Simulation::setTimeSource(): every clock read in the simulation (update, stop, start, initialize) now goes through a std::function member instead of steady_clock. The plan itself describes it in §4.7 (line 352, "The simulation reads the time through a source it can be given (`Simulation::setTimeSource()`)"), so the plan contradicts itself.
- **Evidence:** `git diff 00-plans 01-characterization -- App/Simulation` adds `using TimeSource = std::function<std::chrono::steady_clock::time_point()>;`, `void setTimeSource(TimeSource source);` and `TimeSource m_now = [] { return std::chrono::steady_clock::now(); };` (Simulation.h:111-115,173). It also replaces the five `std::chrono::steady_clock::now()` calls in Simulation.cpp:96,341,365,376,456 with `m_now()`. PLAN_01_characterization.md:6 and :419 still say "one place" and "The one production change". `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n 'in one place\|one production change'` returns lines 6, 253 and 419 unchanged.
- **At the tip:** The plan file is unchanged at 05-semantics on these lines.
- **Fix:** Name the time source (§4.7, P1.40) next to the element count at line 6 and in P1.D4, e.g. "two production changes the tools need: the element count kept by the item registry (§4.1) and the simulation's time source (§4.7)".
- **Verifier:** Line 6 of 01-characterization:.claude/PLAN_01_characterization.md says the plan 'changes the application in one place' (the element count), and line 419 (P1.D4) says 'The one production change of plan 1 (§4.1)'. Running `git log --oneline 00-plans..01-characterization -- App/` lists 974dadd04 'feat(simulation): read the time through a source a caller can give'. `git diff 00-plans 01-characterization -- App/Simulation` shows that commit adds a public `Simulation::setTimeSource(TimeSource)`, a `TimeSource m_now` member, and five `std::chrono::steady_clock::now()` reads replaced by `m_now()` (update, stop, start twice, initialize). It is a production behaviour seam, not one of the CI-defect fixes that line 7 covers (that one is fbbd9ede4, the volume qRound). The other App changes are friend declarations, which line 42 covers. The plan's own §4.7 (line 351-352) and ledger row P1.40 (`974dadd04`) describe the time source, so the plan contradicts itself. The ledger has no row recording this as open. Line 253 ('The generator needs one production change first') is scoped to the generator, so it is fine. `git log 01-characterization..05-semantics -- .claude/PLAN_01_characterization.md` is empty, so the defect is live.
- **Corrected fix:** At line 6 and in P1.D4 (line 419), name both production changes: the element count kept by the item registry (§4.1), which the generator needs, and the simulation's time source (§4.7), which the rendering baseline needs. For example: 'Plan 1 changes the application in two places, which its tools need: ... and the simulation reads the time through a source a caller can give (§4.7).'

### APP-2 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/README.md:304`
- **Quote:** - **TestPerfProbe** (label `perf`): one test function per phase (load, load then frames, an idle tick, add a wire, undo
    it, move an element, delete one, frames, a pan, and the wires' lengths), ... `Scripts/profile_probe.sh <phase|all|extents> [file.panda]` runs each phase under callgrind
- **Problem:** d3491cfde added the `run` and `runFitted` phases and the script's `baseline` mode and `[tree]` argument, but did not update the README. The README's phase list and usage line still describe the probe as it was at 790c6ec72. A reader following the README cannot find `baseline`, the command PLAN_rules says every plan runs at its end.
- **Evidence:** `git show 01-characterization:Scripts/profile_probe.sh` line 6: `# Usage: Scripts/profile_probe.sh <phase|all|baseline|extents> [file.panda] [tree]`, with `run` and `runfit` in PHASES. `git show 01-characterization:Tests/Perf/TestPerfProbe.h` declares slots `run()` and `runFitted()`. `git show 01-characterization:Tests/README.md | sed -n 304,309p` lists neither and gives usage `<phase|all|extents> [file.panda]`. At the tip, `git show 05-semantics:Tests/README.md | grep -n 'profile_probe.sh <'` returns line 313 with the same text.
- **At the tip:** Same text at 05-semantics:Tests/README.md:308-314.
- **Fix:** Add "a run of 8 ticks painted at 1:1 and the same zoomed to fit" to the phase list. Change the usage to `Scripts/profile_probe.sh <phase|all|baseline|extents> [file.panda] [tree]`, with one sentence on `baseline` and `.claude/RENDERING_BASELINE.md`.
- **Verifier:** At 01-characterization, Scripts/profile_probe.sh:6 reads '# Usage: Scripts/profile_probe.sh <phase|all|baseline|extents> [file.panda] [tree]'. Its header documents `run`, `runfit`, `baseline` and `tree`. Tests/README.md:304-309 at 01-characterization still lists only the earlier phases and gives '`Scripts/profile_probe.sh <phase|all|extents> [file.panda]`'. Neither `run`/`runfit` nor `baseline` (the command PLAN_rules has each plan run at its end) appears. Two later commits touch Tests/README.md (66cf05d8a, 67b700ce5), but the text is unchanged at 05-semantics:Tests/README.md:309-313, so the defect is live.
- **Corrected fix:** Add 'a run of 8 ticks painted at 1:1 (`run`) and the same zoomed to fit (`runfit`)' to the phase list. Change the usage line to `Scripts/profile_probe.sh <phase|all|baseline|extents> [file.panda] [tree]` and add one sentence: `baseline` counts run and runfit on the three baseline fixtures for `.claude/RENDERING_BASELINE.md`, and `tree` measures another checkout's build.

### APP-3 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.h:13`
- **Quote:** * unless WIREDPANDA_PERF_PROBE is set, since its run takes about 20 seconds; with it set, it is a smoke test on
- **Problem:** The class comment says the probe takes about 20 seconds. That was the GPU branch's time. The ledger row for this commit says the run takes 80 to 112 s on the code plan 1 runs. Since then d3491cfde added `run` and `runFitted`, which by RENDERING_BASELINE.md take 10.3 s and 5.5 s natively on clocked_2000 alone. The comment understates the cost that justifies skipping the class by default.
- **Evidence:** LEDGER_01_characterization.md P1.18 (line 42): "Skipped without the variable; with it, all 12 pass on `clocked_2000` in 80 to 112 s, against about 20 s on the branch". `git show 01-characterization:.claude/RENDERING_BASELINE.md`: "Whole native run (load included, 8 frames): clocked_2000 10.3 s / 5.5 s". `git show 05-semantics:Tests/Perf/TestPerfProbe.h | grep -n seconds` returns line 13 unchanged.
- **At the tip:** Unchanged at 05-semantics:Tests/Perf/TestPerfProbe.h:13.
- **Fix:** State the measured cost, e.g. "since its run takes one to two minutes on clocked_2000", or drop the figure and keep the reason (it is slow).
- **Verifier:** At 01-characterization, Tests/Perf/TestPerfProbe.h:13 reads 'unless WIREDPANDA_PERF_PROBE is set, since its run takes about 20 seconds'. Ledger row P1.18 (line 42) says all 12 functions 'pass on `clocked_2000` in 80 to 112 s, against about 20 s on the branch', so the 20 s figure comes from the GPU branch. RENDERING_BASELINE.md:20 adds 10.3 s / 5.5 s for the run/runfit phases on clocked_2000, which d3491cfde added afterwards. The comment understates the cost on the code it describes. The file is unchanged in 01-characterization..05-semantics, so the defect is live.
- **Corrected fix:** Give the measured figure ('since its run takes about two minutes on clocked_2000') or drop the number and keep the reason ('since its run is slow').

### CI-2 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:49`
- **Quote:** | P1.25 | This ledger's and plan 2's ledger's records of plan 1's work, and the plan's corrections | done | `0dc4a50fa`, ... `f8a0015bc` | The docs commits of this branch, so every commit is in a Commits column.
- **Problem:** Five docs commits of 01-characterization are in no Commits column of plan 1's ledger: c1098e073 (record the rendering baseline), ee4b01fd1 (leave the checks beyond a change's own to CI), 1a51b1c07 (record P1.41), 0b8290989 (record P1.42) and d4ccbd067 (record the restack of 2026-12-10). This contradicts P1.25's 'every commit is in a Commits column' and PLAN_rules' 'every commit is listed in its row'. 1a51b1c07 and 0b8290989 record this unit's P1.41 and P1.42 fixes. The rule P1.25 itself describes (a docs commit is listed by the next one, and the last by its subject) was not applied after 919300571.
- **Evidence:** `git log --format='%h %s' 00-plans..01-characterization`, then for each commit, grep for its hash or subject in `git show 01-characterization:.claude/LEDGER_01_characterization.md`: MISSING for exactly those five. At the tip, `git grep -l <hash> 05-semantics -- .claude` finds c1098e073, 1a51b1c07 and d4ccbd067 in no ledger. ee4b01fd1 appears only in LEDGER_03's log and 0b8290989 only as a probe base in LEDGER_04 P4.1, never in a plan-1 row.
- **At the tip:** 05-semantics:.claude/LEDGER_01_characterization.md:49 has the same P1.25 commit list.
- **Fix:** Add the five hashes to P1.25's Commits column (or to the rows they record: 1a51b1c07 to P1.41, 0b8290989 to P1.42, c1098e073 to P1.40), naming the last one by its subject as the row already does.
- **Verifier:** I re-ran the check: for every commit in `git log 00-plans..01-characterization`, I grepped plan 1's ledger at 01-characterization for its hash or its exact subject. Exactly five are in neither: d4ccbd067, 0b8290989, 1a51b1c07, ee4b01fd1 and c1098e073. P1.25 (ledger line 49) lists the docs commits only up to f8a0015bc, plus 919300571 named by its subject, and claims 'every commit is in a Commits column'. PLAN_rules line 105 also says 'every commit is listed in its row'. At 05-semantics, `git grep` on the 7-character prefixes under .claude finds no plan-1 row for any of them. 0b8290989 appears only as a probe base in LEDGER_04 P4.1, and ee4b01fd1 only in LEDGER_03's log. Neither file nor P1.25 changed between 01-characterization and 05-semantics.
- **Corrected fix:** Put the five docs commits in a Commits column. Either extend P1.25's list, or attach c1098e073 to P1.40, 1a51b1c07 to P1.41 and 0b8290989 to P1.42. ee4b01fd1 goes in P1.25, and d4ccbd067 (the last one) is named by its subject, keeping P1.25's rule that the last docs commit is named that way.

### CI-3 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:429`
- **Quote:** - **P1.D7. A fix made on this branch is plan 1's.** A `master` defect that fails this branch's CI, or that the user asks
    to fix at once, is fixed here, before the goldens, by a commit of its own
- **Problem:** P1.D7 and §4.6 ('each was fixed here by a commit of its own placed before the goldens, which therefore show none of them') say every fix to master on this branch comes before the goldens. The branch's last two fixes contradict this. b9af5e0df (P1.41: the test harness sets QT_FORCE_STDERR_LOGGING and the workflows' six settings go) and 8651e562a (P1.42: scripts write LF) sit at the branch's tip, after every golden commit. Neither has a §4.6 entry or a row in §5's step table, which ends at P1.40, so the plan's own account of the fixes made on this branch leaves them out.
- **Evidence:** `git log --oneline 00-plans..01-characterization` puts b9af5e0df and 8651e562a 4th and 3rd from the tip, after 0b36699eb..5cb743366 (the goldens). `git show 01-characterization:.claude/PLAN_01_characterization.md | grep -n 'P1.4[12]'` returns nothing. The step table ends at line 397 with P1.40. The ledger has both rows (LEDGER lines 65-66). Unchanged at 05-semantics (plan lines 320-321 identical, still no P1.41/P1.42).
- **Fix:** Add P1.41 and P1.42 to §4.6 and to §5's step table. Reword §4.6 and P1.D7 so a fix made after the goldens (one that changes no golden, as these two do not) is allowed, or say these two were placed at the tip by the user's choice.
- **Verifier:** The text is in the plan at 01-characterization. Line 321 (§4.6) says 'was fixed here by a commit of its own placed before the goldens, which therefore show none of them (P1.D7)'. Lines 429-430 (P1.D7) say 'is fixed here, before the goldens, by a commit of its own'. b9af5e0df (harness sets QT_FORCE_STDERR_LOGGING; the six workflow settings removed) and 8651e562a (scripts write with newline="\n") are 4th and 3rd from the tip, after every golden commit (0b36699eb..5cb743366). Neither is a goldens-free CI pin. `grep 'P1.4[12]'` on the plan finds nothing: §4.6 lists only P1.30-P1.39, and §5's table ends at P1.40. The ledger has rows P1.41 and P1.42, and its P1.42 note says it was 'Placed here at the user's word'. So the placement was chosen, and the defect is that the plan text was never updated, which leaves P1.D7 and §4.6 contradicting the branch. Unchanged at 05-semantics (lines 321 and 429 are the same, still no P1.41/P1.42).
- **Corrected fix:** Add P1.41 and P1.42 to §4.6 and to §5's step table. Amend P1.D7/§4.6 to say a later fix that changes no golden may sit after them at the user's word (P1.41 and P1.42, both 2026-11-02).

### CI-4 (confirmed; low; build-ci; at the tip: live)

- **Where:** `.github/dependabot.yml:42`
- **Quote:** reviewers:
        - "darktorres"
- **Problem:** The new uv entry copies the github-actions entry's `reviewers` key. GitHub has removed `reviewers` from Dependabot's options; review requests now come from CODEOWNERS, and the repository has none. So the lock-update PRs this entry exists to raise will request no reviewer, contrary to what the config says. Depending on how strictly GitHub validates, the key is ignored or flagged as unknown.
- **Evidence:** `curl -s 'https://docs.github.com/api/article/body?pathname=/en/code-security/reference/supply-chain-security/dependabot-options-reference'`, then `grep -i reviewers`: no match, while `assignees` and `uv` are documented. `git ls-tree -r --name-only 01-characterization | grep -i codeowners`: empty. 05-semantics has no change to .github/dependabot.yml (`git diff --stat 01-characterization 05-semantics -- .github` does not list it).
- **Fix:** Replace `reviewers` with `assignees: ["darktorres"]` in both entries, or add a .github/CODEOWNERS that covers MCP/Client/requirements.* and .github/workflows/.
- **Verifier:** 01-characterization:.github/dependabot.yml lines 42-43 have `reviewers:` / `- "darktorres"` in the new uv entry, which `git diff master 01-characterization` shows this branch added (lines 15-16 in the github-actions entry came from master). GitHub's changelog of 2025-04-29, 'Dependabot reviewers configuration option being replaced by code owners', says the option was removed on 2025-05-20 in favour of CODEOWNERS. I fetched the current dependabot-options-reference: it documents `assignees` and `uv`, and has no match for 'reviewers' or 'code owners'. No CODEOWNERS file exists at 01-characterization or 05-semantics, so the PRs this entry raises request no reviewer. No change to dependabot.yml between 01-characterization and 05-semantics. The severity is low, as the reviewer says.
- **Corrected fix:** Drop the dead `reviewers` key from both entries. To get review requests, add a .github/CODEOWNERS that covers MCP/Client/requirements.* and .github/workflows/ (the replacement GitHub names). If a notification is enough, use `assignees: ["darktorres"]` instead.

### CI-5 (confirmed; low; design; at the tip: live)

- **Where:** `.github/workflows/build.yml:102`
- **Quote:** aqtversion: ==3.3.0
- **Problem:** ce5346c99 (P1.36) pins only the aqtinstall distribution, to stop 'a new aqtinstall could change how Qt is fetched with no change here'. What it runs on still floats: (1) the dependencies install-qt-action installs with it unpinned (setuptools>=70.1.0, and aqtinstall's requests, bs4, defusedxml, humanize, patch-ng, semantic-version, texttable); (2) in 10 of the 11 installs (every one except build.yml, which sets setup-python: false), the interpreter itself, which the action sets up as python-version '>=3.14.0' and so moves to each new Python minor release. The MCP lock (756fd46b8) pins transitive dependencies for exactly this reason ('or of one it pulls in such as astroid'). The Qt installer's pin leaves the same gap, so P1.36's 'pinned' is partial.
- **Evidence:** install-qt-action@a9c63c7 action.yml line 150-152: `uses: actions/setup-python@ece7cb06... # v6.3.0` with `python-version: '>=3.14.0'` when `inputs.setup-python == 'true'`. action/src/main.ts lines 258-264: `pip install setuptools>=70.1.0 "py7zr${py7zrVersion}"` then `pip install "aqtinstall${aqtVersion}"` (py7zr is pinned by the action's default ==1.1.0). PyPI aqtinstall 3.3.0 requires_dist: bs4, defusedxml, humanize, patch-ng, py7zr>=0.22.0, requests>=2.31.0, semantic-version, texttable, with no upper bounds. `git grep -n 'setup-python: false' 01-characterization -- .github` finds only build.yml.
- **At the tip:** At 05-semantics, 1295a5fe6 replaced `aqtversion: ==3.3.0` with `aqtsource: git+https://github.com/miurahr/aqtinstall.git@076e1659...` in every install. The source is pinned, but its dependencies and the action's '>=3.14.0' Python still float.
- **Fix:** Either record the residual float in P1.36 as accepted, or pin the action's Python (pass `setup-python: false` after an explicit `actions/setup-python` with `python-version: '3.14'` in each workflow, as build.yml does) and install aqtinstall's dependencies from a small hashed lock before the action runs.
- **Verifier:** The quote is at 01-characterization:.github/workflows/build.yml:102. Eleven install-qt-action uses take `aqtversion: ==3.3.0`, and only build.yml sets `setup-python: false` (git grep). I fetched install-qt-action at a9c63c7. action.yml:148-152 runs actions/setup-python@ece7cb06 with `python-version: '>=3.14.0'` when setup-python is true, so the other ten installs float to each new Python release. main.ts:254-266 always runs `pip install setuptools>=70.1.0 "py7zr==1.1.0"` and then `pip install "aqtinstall==3.3.0"`, unconditionally and not skipped on a Qt cache hit. aqtinstall's own dependencies (requests, bs4, defusedxml, humanize, patch-ng, semantic-version, texttable) therefore resolve unpinned on every run, as does setuptools. This is the transitive float that P1.34 locked for the MCP tooling, so P1.36's pin covers only the top-level distribution. At 05-semantics the installs take `aqtsource: git+…aqtinstall.git@076e1659…` instead. That pins aqtinstall's source, but the dependencies and the action's '>=3.14.0' Python still float.
- **Corrected fix:** Either record the residual float in P1.36 as accepted, or close it. To close it: in each workflow, run an explicit actions/setup-python at '3.14' (as build.yml does) and pass `setup-python: false`. Then pre-install aqtinstall's dependency closure, with setuptools, from a small hashed lock before the action, so the action's own unpinned `pip install` finds it already satisfied.

### DOCS-2 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:49`, commit `c1098e073`
- **Quote:** | P1.25 | This ledger's and plan 2's ledger's records of plan 1's work, and the plan's corrections | done | `0dc4a50fa`, ... `f8a0015bc` | The docs commits of this branch, so every commit is in a Commits column.
- **Problem:** P1.25 and the ledger header (lines 8-9: "The Commits column lists every commit of the item") say every commit is listed. Six docs commits on the branch are in no Commits column and are not named by hash in the log:
  - 919300571, named only by subject
  - c1098e073, which adds .claude/RENDERING_BASELINE.md, a deliverable P1.40's own item names, yet P1.40 lists only 974dadd04 and d3491cfde
  - ee4b01fd1, the 2026-11-01 rule change, which also has no log line at all
  - 1a51b1c07
  - 0b8290989
  - d4ccbd067
  The later rule (ae9d94050) wants a record commit named in the log; none of these is.
- **Evidence:** `git log --oneline 00-plans..01-characterization` lists 18 docs commits. P1.25 lists 12 of them. A grep of the ledger for c1098e073, ee4b01fd1, 1a51b1c07, 0b8290989 and d4ccbd067 finds nothing. There is no log entry dated 2026-11-01. `git show --stat c1098e073` shows `.claude/RENDERING_BASELINE.md | 21 +++`.
- **At the tip:** LEDGER_01 is unchanged at 05-semantics. ae9d94050 later exempted record commits from the Commits column, but the ledger's own claim stays false and these commits are not named in its log either.
- **Fix:** Add c1098e073 to P1.40's Commits column. Name 919300571, ee4b01fd1, 1a51b1c07, 0b8290989 and d4ccbd067 in the log, or in P1.25 now that later commits can name them. Add a dated log line for the 2026-11-01 rule change. Reword P1.25's claim to match the rule in force.
- **Verifier:** The ledger header (lines 8-9) says "The Commits column lists every commit of the item". P1.25 (line 49) says "so every commit is in a Commits column", and the rule at 01-characterization (PLAN_rules.md:68, :105) says "every commit is listed in its row". I grepped the ledger for c1098e073, ee4b01fd1, 1a51b1c07, 0b8290989 and d4ccbd067 and found none of them. 919300571 is named only by subject, which P1.25 allows. c1098e073 adds .claude/RENDERING_BASELINE.md (21 lines), plan §4.7 and the ledger's P1.40 row, yet P1.40 lists only 974dadd04 and d3491cfde. ee4b01fd1 changes PLAN_rules.md and CLAUDE.md, and the log has no 2026-11-01 entry for it. At the tip, ae9d94050 changed the rule so that a record commit is named in the log instead. LEDGER_01 is unchanged at the tip, though, and its log still names none of these commits, while P1.25 still says every commit is listed.

### DOCS-3 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:97`, commit `d4ccbd067`
- **Quote:** One rebase, backup `01-characterization-pre-fold7`: the plan's corrections are `a889067e6`, before the slice's code;
- **Problem:** The log names the commit that holds the plan's corrections by a hash that is not on 01-characterization. The commit with that subject on the branch is c294bc9fa. The 2026-12-10 restack entry says "Every hash cited is re-mapped ... where it names a change", and this citation names a change, so it should have been re-mapped.
- **Evidence:** `git merge-base --is-ancestor a889067e6 01-characterization` returns not an ancestor. `git for-each-ref --contains a889067e6` lists only probe/drag-ghost, probe/qc2d-yardstick and origin/probe/qc2d-yardstick. `git log -1 --format=%s a889067e6` and `c294bc9fa` both give "docs: correct plan 1's label count and what its dumps read". P1.25 (line 49) already lists c294bc9fa.
- **At the tip:** The ledger is unchanged at 05-semantics.
- **Fix:** Replace `a889067e6` with `c294bc9fa` in the log line.
- **Verifier:** Ledger line 97 says "the plan's corrections are `a889067e6`, before the slice's code". `git merge-base --is-ancestor a889067e6 01-characterization` returns 1, so it is not an ancestor. `git for-each-ref --contains a889067e6` lists only refs/heads/probe/drag-ghost, refs/heads/probe/qc2d-yardstick and origin/probe/qc2d-yardstick. a889067e6 and c294bc9fa have the same subject ("docs: correct plan 1's label count and what its dumps read"), and c294bc9fa is on the branch and listed in P1.25. The citation names a change, and the restack log (d4ccbd067) says such citations are re-mapped, so this one was missed. The ledger is unchanged at 05-semantics.

### DOCS-7 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:430`, commit `b9af5e0df`
- **Quote:** to fix at once, is fixed here, before the goldens, by a commit of its own, and is plan 1's row; every other defect is
- **Problem:** Two problems with the fixes the user asked for on this branch:
  - **Placement.** P1.D7 and §4.6 (line 321, "placed before the goldens") say such fixes go before the goldens. P1.41 (b9af5e0df, the tests' log on Windows) and P1.42 (8651e562a, the scripts' CRLF) are fixes the user placed in plan 1, but they sit after every golden, at the branch's end.
  - **Missing from the plan.** Neither is in §4.6's list or in §5's step table, which stops at P1.40, so the plan file says nothing of two of its rows.
- **Evidence:** `git log --oneline 00-plans..01-characterization` puts 8651e562a and b9af5e0df as the newest commits, after every `test: pin ...` commit. `grep -n 'P1.41\|P1.42' PLAN_01` finds nothing. Ledger rows P1.41 and P1.42 (lines 65-66) say "Added at the user's word" and "Placed here at the user's word".
- **At the tip:** PLAN_01 is unchanged at 05-semantics.
- **Fix:** Add P1.41 and P1.42 to §4.6 and to the §5 table, with their slice. Reword P1.D7 so that a fix added after plan 1 landed goes at the branch's end.
- **Verifier:** P1.D7 (PLAN_01:430) and §4.6 (line 321) say such fixes are placed "before the goldens". `git log --oneline 00-plans..01-characterization` places b9af5e0df (P1.41) and 8651e562a (P1.42) as the newest code commits, after every golden. In PLAN_01, `grep P1.4[0-2]` finds only P1.40 (line 397). The §5 table says each step is a ledger row, but P1.41 and P1.42 have no plan rows and no §4.6 entries. Ledger rows 65-66 say "Added at the user's word" and "Placed here at the user's word". PLAN_01 is unchanged at 05-semantics.

### DOCS-9 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:121`, commit `f419a8547`
- **Quote:** - 2026-10-23: P1.13 done (`2e15b068c`): `TestSimulationTraceSnapshot`, 82 goldens (`SimulationTraceSnapshot/`, 564 KB):
- **Problem:** Four golden sizes in the log do not match the committed files; they look like `du` block sizes, not content.

  | Log line | Golden | Log says | Content size |
  |---|---|---|---|
  | 121 | traces | 564 KB | 369,883 bytes (361 KiB) |
  | 127 | IcPreview | 336 KB | 100,383 bytes (98 KiB) |
  | 89 | payload | 6.1 MB | 5.32 MB |
  | 102 | wire PNGs | 308 KB | 276 KiB |

  Plan §10's table gives the branch's sizes in content bytes: traces 361 KB, the same files the log says are byte for byte equal. So the ledger appears to report plan 1's traces as 56% larger than identical files.
- **Evidence:** `git ls-tree -r -l <commit> Tests/Integration/<dir> | awk '{s+=$4}'` gives SimulationTraceSnapshot 82 files 369,883 B at 2e15b068c and at the tip; IcPreview 74 files 100,383 B; SavedPayload 411 files 5.32 MB; WirePixelSnapshot 16 files 0.28 MB. Plan line 492: "Simulation traces ... 82 ... 361 KB".
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Restate the sizes as content bytes (`git ls-tree -l`), or say they are disk usage.
- **Verifier:** I summed `git ls-tree -r -l` sizes at each commit. These are the same at 01-characterization:

  | Directory | Commit | Files | Bytes | Log says |
  |---|---|---|---|---|
  | SimulationTraceSnapshot | 2e15b068c | 82 | 369,883 (361.2 KiB) | 564 KB (line 121) |
  | IcPreview | 217437047 | 74 | 100,383 (98.0 KiB) | 336 KB (line 128) |
  | SavedPayload | d3981002a | 411 | 5,322,657 (5.2 MB) | 6.1 MB (line 89) |
  | WirePixelSnapshot | 130ea7e50 | 16 | 282,833 (276 KiB) | 308 KB (line 102) |

  The logged figures are consistent with disk-block usage. Plan §10 (line 492) gives the trace goldens as 361 KB, which matches the content bytes exactly, so the two documents use different units without saying so. The ledger is unchanged at 05-semantics. Severity is low.

### DOCS-11 (confirmed; low; vacuous-check; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.cpp:380`, commit `d3491cfde`
- **Quote:** QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep);
- **Problem:** The only assertion in run() and runFitted() (lines 380 and 394) compares the probe's own counter with the constant it was built from. phaseRun adds kTickStep to probe.now exactly kRunTicks times, so the check cannot fail. Plan §4.7 and the baseline rely on things it never checks:
  - the simulation reads the given time source;
  - the clock flips at every tick, "8 frames, each of a changed circuit".
  reportRun only prints statuses with qInfo. The ledger's P1.40 records breaking the time source through TestSimulation, not breaking this probe check. d3491cfde's message records no break.
- **Evidence:** `git show d3491cfde -- Tests/Perf/TestPerfProbe.cpp`: phaseRun does `probe.now += kTickStep; probe.simulation->update(); paintFrame(...)` kRunTicks times. run() then does `QCOMPARE(probe.now - start, kRunTicks * kTickStep)`. reportRun only calls qInfo().
- **At the tip:** Lines 380 and 394 are unchanged at 05-semantics.
- **Fix:** Assert what the baseline relies on, for example the clock's output level alternating after each tick, or a count of clock toggles equal to kRunTicks. Break it once by dropping setTimeSource in startRun.
- **Verifier:** At 01-characterization, TestPerfProbe.cpp:380 and :394 do `QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep)` after `phaseRun`. That loop does `probe.now += kTickStep` exactly kRunTicks times, so the comparison is a tautology: it cannot fail whether or not the simulation reads the given time source or the clock flips. reportRun only prints with qInfo. The other assertions in those slots (prepare, view size) do not cover the run. P1.40 records breaking the time source only through TestSimulation's testAGivenTimeSourceStepsTheClocks, and d3491cfde's message records no break of the probe check. Lines 380 and 394 are unchanged at 05-semantics; the only later diff to the file is the Element rename and cachedCircuitBoundingRect.

### DOCS-12 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/README.md:304`, commit `d3491cfde`
- **Quote:** `Scripts/profile_probe.sh <phase|all|extents> [file.panda]` runs each phase under callgrind on the relwithdebinfo
- **Problem:** The tests' README lists the probe's phases without run and runfit, and the script's usage without `baseline`. Both were added by d3491cfde (P1.40), which did not touch the README. Plan §4.3 says the variable's name is kept the same in the test, the script and this README, so the README is the probe's user-facing doc, and the per-plan baseline command (PLAN_rules §3) is missing from it.
- **Evidence:** `git show 01-characterization:Tests/README.md` lines 304-309 list "load, load then frames, an idle tick, add a wire, undo it, move an element, delete one, frames, a pan, and the wires' lengths". `git show --stat d3491cfde` shows only Scripts/profile_probe.sh and Tests/Perf/TestPerfProbe.{cpp,h}. The script's USAGE includes `run|runfit|...|baseline`.
- **At the tip:** 05-semantics:Tests/README.md:309-314 is still the same text.
- **Fix:** Add the run and runfit phases and the `baseline` mode, which writes .claude/RENDERING_BASELINE.md's row, to the README entry.
- **Verifier:** At 01-characterization, Tests/README.md:303-309 lists the phases "load, load then frames, an idle tick, add a wire, undo it, move an element, delete one, frames, a pan, and the wires' lengths" and the usage "`Scripts/profile_probe.sh <phase|all|extents> [file.panda]`". The script at the same ref has usage `<phase|all|baseline|extents>` (line 6) and the phases `run` and `runfit` (lines 42, 91, 93). `git show --stat d3491cfde` does not touch the README. The 05-semantics README (lines 309-314) has the same text; its later 7-line change is elsewhere.

### DOCS-13 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:65`, commit `b9af5e0df`
- **Quote:** `TestUtils::setupTestEnvironment()` sets it unless it is set, before the application starts, and the workflows' six settings go
- **Problem:** No CI run is recorded for any commit after the CI-pins record. That covers P1.40 (974dadd04, d3491cfde), P1.41 (b9af5e0df) and P1.42 (8651e562a).

  P1.41 removes QT_FORCE_STDERR_LOGGING from six CI steps (build.yml and sanitizers.yml, Windows and i386 included). Only a CI run shows the harness's setting replaces them; the ledger's "shown to fail" is a local native-Windows run.

  The rules say a plan lands only on a green run, and P1.29's newest CI evidence predates all four commits. The ledger has no row and no log line for CI on them.
- **Evidence:** Ledger rows P1.40-P1.42 (lines 64-66) cite no run id. Log entries 2026-10-31 and 2026-11-02 (lines 208-213) cite none either. `git show b9af5e0df -- .github` removes 3 env blocks in build.yml, 1 export in the i386 job and 2 in sanitizers.yml.
- **At the tip:** LEDGER_01 is unchanged at 05-semantics. A later branch's CI may have run these commits, but plan 1's ledger does not say so.
- **Fix:** Record the CI run, Build and Sanitizers, that first ran a tip containing b9af5e0df and 8651e562a, as a row or in P1.40-P1.42's notes. If none ran, give it a row.
- **Verifier:** P1.29's newest CI evidence is the runs at 919300571 (formerly 26e08f319). Rows P1.40-P1.42 (lines 64-66) and log lines 208-213 cite no CI run. P1.40 cites only local checks (suite 227/227, GCC 15 and 13). P1.41's "shown to fail" is a local native-Windows run. `git show b9af5e0df -- .github` removes six QT_FORCE_STDERR_LOGGING settings:
  - build.yml: the Test env, the GUI headless env, the trial env, and the i386 `export`;
  - sanitizers.yml: two.

  These are replaced by `qputenv` in TestUtils::setupTestEnvironment, which only a CI run proves equivalent. PLAN_rules.md:131 says "a plan lands only on a green run". `git grep` of later ledgers at 05-semantics finds no CI run recorded against b9af5e0df, 8651e562a, 974dadd04 or d3491cfde.

### HIST-2 (confirmed; low; doc; at the tip: live)

- **Where:** `CMakeLists.txt:0`, commit `5cb743366`
- **Quote:** A translatable_strings_lupdate target runs qt_add_lupdate over wiredpanda and wiredpanda_lib with update_translations'
  options
- **Problem:** 5cb743366's message describes the extraction before the P1.17a fixup was folded in. The committed code no longer reads wiredpanda and wiredpanda_lib alone: it collects every translation source target with qt_collect_translation_source_targets(), deferred to the end of the top-level directory. The message therefore describes the exact defect P1.17a fixed, which is a string in another target passing the golden.
- **Evidence:** `git show 5cb743366 -- CMakeLists.txt` adds `function(add_translatable_strings_lupdate) qt_collect_translation_source_targets(source_targets) qt_add_lupdate(SOURCE_TARGETS ${source_targets} ...)` and `cmake_language(DEFER DIRECTORY "${PROJECT_SOURCE_DIR}" CALL add_translatable_strings_lupdate)`. Ledger P1.17a: 'The extraction read `wiredpanda` and `wiredpanda_lib` alone ... A fixup of P1.17's commit collects the source targets as `qt_add_translations` does'.
- **At the tip:** The commit is in 05-semantics' history unchanged.
- **Fix:** Reword 5cb743366's message: the target collects every source target that update_translations collects, deferred to the end of the top-level directory.
- **Verifier:** The message of 5cb743366 says 'A translatable_strings_lupdate target runs qt_add_lupdate over wiredpanda and wiredpanda_lib with update_translations' options'. The diff it commits to CMakeLists.txt is different. It defines add_translatable_strings_lupdate(), which calls qt_collect_translation_source_targets(source_targets) and qt_add_lupdate(SOURCE_TARGETS ${source_targets} ...). It runs that through `cmake_language(DEFER DIRECTORY "${PROJECT_SOURCE_DIR}" CALL ...)`, and its own comment says it 'collects its source targets at the end of the top-level directory'. Ledger P1.17a says the fixup that made this change was folded into P1.17's commit, and the message was not updated. 5cb743366 is an ancestor of 05-semantics.
- **Corrected fix:** Reword the message of 5cb743366: the target collects every translation source target, as qt_add_translations does for update_translations, at the end of the top-level directory.

### HIST-4 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:97`
- **Quote:** the plan's corrections are `a889067e6`, before the slice's code
- **Problem:** Citations of replaced commit copies were not remapped. At the tip, log line 97 names `a889067e6`, an earlier copy of c294bc9fa with the same message and patch. It names a change, so by the 2026-12-10 restack rule it should have been remapped. The intermediate docs commits also cite commits that are on no branch. f8a0015bc's P1.25 lists `0672a0937`, an earlier copy of its own successor 919300571, and its log already records P1.33 to P1.39 being placed, rows that only 919300571 adds; those entries belong in 919300571, since no commit can cite a later one. 8f9f71c22, 2e15b068c, 217437047 and ba6450ab3 list `0978aa5dc`, `a02cf3b4d` and `11dd70739` in P1.25, none of which is on any branch.
- **Evidence:** `diff <(git show a889067e6 ...) <(git show c294bc9fa ...)` shows an identical message and patch. `git merge-base --is-ancestor 0672a0937 01-characterization` fails; `git log -1 0672a0937` = 'docs: record CI's pins, made on plan 1's branch'. `git show f8a0015bc:.claude/LEDGER_01_characterization.md | grep -c '^| P1.3[3-9] '` = 0, while its log contains '- 2026-10-24: at the user's "pin it now", P1.33 placed ...' and '... is `0672a0937` in P1.25'. `git show 8f9f71c22:.claude/LEDGER_01_characterization.md | grep '^| P1.25'` lists `0978aa5dc`, `a02cf3b4d`, `11dd70739`.
- **At the tip:** The tip ledger's P1.25 is correct, but log line 97 still cites a889067e6, and the intermediate commits are unchanged in 05-semantics' history.
- **Fix:** Remap `a889067e6` to `c294bc9fa` in log line 97. Move f8a0015bc's two P1.33/P1.34–39 log entries and its `0672a0937` P1.25 entry into 919300571. Rewrite P1.25 in 8f9f71c22..ba6450ab3 to the on-branch hashes.
- **Verifier:** Ledger line 97 at 01-characterization reads '...backup `01-characterization-pre-fold7`: the plan's corrections are `a889067e6`, before the slice's code; ... The hashes above are rewritten to the new commits.' a889067e6 is not an ancestor of the branch; it is only on probe branches. Its patch is the same as that of c294bc9fa, whose subject is the same (diff of the +/- lines is empty). It names a change, so the 2026-12-10 rule required a remap. In the intermediate commits: f8a0015bc's P1.25 is 'done' and lists `0672a0937`, a copy on backup-restructure only. Its log has the 2026-10-24 entries 'P1.33 placed...' and 'P1.34 to P1.39 placed...', yet it has 0 rows matching '^| P1.3[3-9] ', and it is dated 00:14 that day, before the pins. Those entries belong to 919300571. P1.25 in 8f9f71c22 lists 0978aa5dc, a02cf3b4d and 11dd70739. P1.25 in 2e15b068c, 217437047, ba6450ab3 and 2a94f2d00 lists 0978aa5dc and 11dd70739. `git branch -a --contains` shows none of those three on any branch.
- **Corrected fix:** At the tip, change `a889067e6` in log line 97 to `c294bc9fa`. In history: move f8a0015bc's P1.33 and P1.34-39 log entries and its `0672a0937` citation into 919300571. In the intermediate commits, rewrite P1.25 to the hashes on the branch.

### HIST-7 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestIc.cpp:361`, commit `0341f5bde`
- **Quote:** // (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.
- **Problem:** 0341f5bde puts a plan reference and a decision ID into a test comment. Plan 1 §2 forbids this ('Comments say what a golden pins and how ... with no ledger rows, defect IDs or history'), as does PLAN_rules §3 ('no history or defect IDs in comments'). The same commit series adds two more plan references: TestPointerSnapshot.cpp:512 ('Pins a master defect for plan 2', e0cf4669f) and TestGraphicsView.cpp:104 ('The rows pin it, for plan 2's fix', 9bb21c92c).
- **Evidence:** `git log -S'P5.D17' 00-plans..01-characterization -- Tests/Integration/TestIc.cpp` gives 0341f5bde. `git grep -n 'P5.D17' 05-semantics -- Tests/Integration/TestIc.cpp` gives line 456, still present on plan 5's own branch. `git grep -n 'plan 2' 01-characterization -- Tests/Integration/TestPointerSnapshot.cpp Tests/Unit/Scene/TestGraphicsView.cpp` gives lines 512 and 104.
- **At the tip:** The TestIc.cpp comment is live at 05-semantics line 456. The two 'plan 2' comments were removed by 0b8dce8fa (hit test topmost) and 058b227cb (wheel zoom) on plan 2's branch.
- **Fix:** State the constraint without the plan reference, for example: 'an unconnected required clock pin holds Error, which reaches Q once -Preset is released.'
- **Verifier:** 01-characterization:Tests/Integration/TestIc.cpp:361 reads exactly '// (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.' `git log -S'P5.D17'` traces it to 0341f5bde. Plan §2 (PLAN_01 line 47) asks for comments 'with no ledger rows, defect IDs or history', and PLAN_rules:143 says 'no history or defect IDs in comments'. TestPointerSnapshot.cpp:512 ('Pins a master defect for plan 2', from e0cf4669f) and TestGraphicsView.cpp:104 ('The rows pin it, for plan 2's fix', from 9bb21c92c) are also present. At 05-semantics the TestIc comment is unchanged at line 456. `git log -S` shows the two plan-2 comments removed by 0b8dce8fa and 058b227cb.
- **Corrected fix:** Change it to: '...an unconnected one holds Error, which reaches Q once -Preset is released. Measured: off->Active, on->Error, off->Active.'

### HIST-10 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestSceneSnapshot.h:18`, commit `9bb21c92c`
- **Quote:** * Each snapping path (the aligns, distributes, rotations, flips, a move, two nudges, a drag, a drop from the palette and
   * a paste) acts on four elements off the grid
- **Problem:** The class comment lists 18 snapping paths, but 9bb21c92c tests 25. The P1.12a fixup folded into that commit added seven sites (duplicate, the clone drop, the add without a drag, the split's node, and MCP's create_element, move_element and instantiate_ic) and did not update the comment, so a reader is told the MCP and clone-drop placement are not pinned.
- **Evidence:** 9bb21c92c's message: 'applies each of 25 snapping paths ... a duplicate, a clone drop ..., an add without a drag, a wire's split, and the MCP's create_element, move_element and instantiate_ic'. `git show --name-only 9bb21c92c` adds 25 SnapPaths goldens. Ledger P1.12a: 'A fixup of P1.12's commit ... Folded'.
- **At the tip:** The comment is unchanged at 05-semantics:Tests/Integration/TestSceneSnapshot.h:18.
- **Fix:** List every snapping path in the comment (or say 'every site that decides a position'), in 9bb21c92c.
- **Verifier:** 01-characterization:Tests/Integration/TestSceneSnapshot.h:18-19 reads 'Each snapping path (the aligns, distributes, rotations, flips, a move, two nudges, a drag, a drop from the palette and a paste)'. That covers 6+2+2+2+1+2+1+1+1 = 18 goldens. `git ls-tree` shows 25 files in Tests/Integration/SnapPaths. The extra seven are duplicate, clone-drop, add-without-drag, split, mcp-create, mcp-move and mcp-instantiate-ic, which the message of 9bb21c92c lists. The header is unchanged at 05-semantics, and SnapPaths still has 25 files there.
- **Corrected fix:** In 9bb21c92c, list all 25 paths in the comment: add a duplicate, a clone drop, an add without a drag, a wire's split, and MCP's create_element, move_element and instantiate_ic.

### INFRA-2 (confirmed; low; design; at the tip: live)

- **Where:** `Tests/Common/Goldens.cpp:116`
- **Quote:** if (!dir.exists()) {
          QTest::newRow(qPrintable("missing directory " + directory)) << directory;
          return;
      }
- **Problem:** addFileRows() catches only a whole directory that is missing. Goldens.h:63-64 says this stops 'the directory's files silently going untested'. But an input file deleted from a directory that still exists just drops its row, and nothing fails. The scene, stacking, pointer, IC-preview and wire-pixel suites each add an 'every golden has a circuit/fixture' slot to close that gap. TestFiles::testSavedPayload, which feeds five addFileRows groups into 410 .payload goldens, has no such slot. BackwardCompatibility is read recursively and appears in no other suite's groups. So deleting or moving a file there leaves its .payload golden orphaned and never compared, and the suite passes.
- **Evidence:** Goldens.cpp:113-131 (01-characterization): no row is added when the directory exists but some or all files are gone. TestFiles.h at 01 has only testFiles, testBackwardCompatibility and testSavedPayload(_data); there is no orphan check (`grep -n "void test" Tests/Integration/TestFiles.h`). TestSceneSnapshot.cpp:50-58 groups are Examples, ICComponents, Fixtures and Perf, so BackwardCompatibility payloads are covered nowhere else. `git ls-tree 01-characterization Tests/Integration/SavedPayload/` lists BackwardCompatibility, Examples, Fixtures, ICComponents and Perf. A run would confirm it: `git rm Tests/BackwardCompatibility/v1.8-beta/input.panda` on a scratch tree, then `./build/test_wiredpanda TestFiles testSavedPayload`. It passes, while SavedPayload/BackwardCompatibility/v1.8-beta/input.payload stays.
- **At the tip:** 05-semantics:Tests/Common/Goldens.cpp addFileRows is unchanged, and 05-semantics:Tests/Integration/TestFiles.h still has no every-golden-has-an-input slot
- **Fix:** Add TestFiles::testEveryPayloadGoldenHasAnInput, following the other suites' orphan checks: walk Integration/SavedPayload/**.payload and require the matching input under its group's directory. Or give addFileRows an option to fail when a directory yields no rows, and keep a separate orphan check per suite.
- **Verifier:** Goldens.cpp:113-131 at 01 adds a failing row only when the whole directory is missing. A file deleted from a directory that still exists just loses its row. TestFiles.h at 01 declares only testFiles, testBackwardCompatibility and testSavedPayload(_data). `git grep -nE "void testEvery" 01-characterization -- Tests` shows orphan checks in TestSceneSnapshot, TestStackingSnapshot, TestPointerSnapshot, TestSimulationTraceSnapshot, TestIcPreviewSnapshot and TestWirePixelSnapshot, but none in TestFiles. `git grep SavedPayload` finds the directory used only in TestFiles.cpp:225, so no other check walks the 410 .payload goldens. TestSceneSnapshot's orphan check covers only the scene goldens directory. Ledger P1.8 records breaking it by moving a payload golden aside and renaming the BackwardCompatibility directory, but not by removing an input whose golden stays. addFileRows is byte-identical at 05-semantics:Tests/Common/Goldens.cpp:123-141, and TestFiles.h at the tip still has no such slot. A run would show it: remove one input .panda on a scratch tree, run `./build/test_wiredpanda TestFiles testSavedPayload`, and it passes. The static reading is enough here.
- **Corrected fix:** Add TestFiles::testEveryPayloadGoldenHasAnInput, modelled on TestSceneSnapshot::testEveryGoldenHasACircuit. Walk Integration/SavedPayload/<group>/** (recursively for BackwardCompatibility), skip header.bin, and require <group dir>/<relative path minus .payload>.panda for each golden. Check the group-name set against the five addFileRows groups. Break it once by deleting an input.

### INFRA-3 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestIc.cpp:361`, commit `0341f5bde`
- **Quote:** // (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.
- **Problem:** A test comment added by 0341f5bde names a later plan and a ledger decision ID. PLAN_rules.md:143 says 'no history or defect IDs in comments', and plan 1 §2 says comments carry 'no ledger rows, defect IDs or history'. The comment will also go stale once plan 5 changes that reading, which is why the rules forbid it.
- **Evidence:** `git show 01-characterization:Tests/Integration/TestIc.cpp | sed -n 357,362p`; `git show 01-characterization:.claude/PLAN_rules.md | sed -n 142,144p`. `git grep -nE "P[0-9]+\.[A-Z]?[0-9]+" 01-characterization -- Tests App` finds only this line. Introduced in 0341f5bde (diff line 5334: `+    // (plan 5 reads that pin as Unknown, P5.D17)...`).
- **At the tip:** 05-semantics:Tests/Integration/TestIc.cpp:456 still carries the same text
- **Fix:** State only the live constraint: '...an unconnected one holds Error, which reaches Q once -Preset is released.' Drop the plan/ID parenthetical and keep the decision in the ledger.
- **Verifier:** The quote is exact at 01-characterization:Tests/Integration/TestIc.cpp:361: `// (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.` `git log -S"P5.D17" 00-plans..01-characterization -- Tests/Integration/TestIc.cpp` gives 0341f5bde. PLAN_rules.md:143 at 01 says 'no history or defect IDs in comments', and PLAN_01:47 says 'no ledger rows, defect IDs or history'. A grep for P<n>.<id> patterns in Tests/App/MCP/Scripts at 01 finds only this line. It is unchanged at 05-semantics:Tests/Integration/TestIc.cpp:456.
- **Corrected fix:** Drop the '(plan 5 reads that pin as Unknown, P5.D17)' parenthetical and keep that link in the ledger's P1.19 note, which already names P5.D17. The 'Measured: ...' clause can also go, since the assertions below state the same values.

### INFRA-4 (confirmed; low; doc; at the tip: live)

- **Where:** `CLAUDE.md:196`
- **Quote:** - Test executable: single unified `test_wiredpanda` binary with 192 test classes (run via `ctest --preset debug`)
- **Problem:** The branch registers 11 new test classes, going from 216 to 227 runner entries, and edits CLAUDE.md twice (4f0ea3074, ee4b01fd1), but leaves this count at 192. The count was already stale on master (216).
- **Evidence:** `git show <ref>:Tests/Runners/TestWiredpanda.cpp | grep -c '[]() -> QObject \*'` gives 216 at 00-plans, 227 at 01-characterization and 242 at 05-semantics. The CLAUDE.md line says 192 at all three refs (00-plans:189, 01-characterization:196, 05-semantics:224).
- **At the tip:** 05-semantics:CLAUDE.md:224 still says 192, against 242 registered classes
- **Fix:** Drop the number (e.g. 'a single unified test_wiredpanda binary holding every test class') so it cannot drift, or update it with each class added.
- **Verifier:** Counting `[]() -> QObject *` registry entries in Tests/Runners/TestWiredpanda.cpp gives 216 at 00-plans, 227 at 01-characterization and 242 at 05-semantics; the diff 00-plans..01 adds 11 entries. The CLAUDE.md line still says '192 test classes' at 00-plans:189, 01-characterization:196 and 05-semantics:224. The branch edits CLAUDE.md in 4f0ea3074 and ee4b01fd1 without fixing it. The count was already wrong on master (216 against 192), and the branch makes it more wrong. It is a low-severity doc drift, but real.
- **Corrected fix:** Drop the number ('a single unified test_wiredpanda binary holding every test class') so it cannot drift again.

### PERF-2 (confirmed; low; bug; at the tip: live)

- **Where:** `Scripts/profile_probe.sh:45`
- **Quote:** TREE="${3:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
- **Problem:** The [tree] argument is used as given. BINARY and OUT_DIR are built from it, and run_phase and extents then `cd "$TREE"` and run "$BINARY" and write --callgrind-out-file relative to the new directory. A relative tree such as `wt/before` or `../worktrees/before` passes the up-front `[[ -x "$BINARY" ]]` check, which is relative to the caller's directory, and then every phase fails with 'No such file'. The usage text offers exactly this use: 'such as a worktree of an earlier commit'.
- **Evidence:** Reproduced on a copy of the script with a fake valgrind and a fake test_wiredpanda in /tmp/claude-1000/s/255042384893/scratchpad/char-review/PERF/fake. Running from the scratch dir, `bash probe.sh idle "" fake/tree` printed 'phase idle on clocked_2000 failed: cwd=.../fake/tree exec=fake/tree/build-relwithdebinfo/test_wiredpanda ... Arquivo ou diretório inexistente', rc=1. The same call with the absolute path printed the row, rc=0. A tree like ../wiredpanda-x only works by coincidence: after the cd, the relative path resolves back to the same directory. 01-characterization:Scripts/profile_probe.sh:46,66,110-112,148.
- **At the tip:** Script unchanged at 05-semantics.
- **Fix:** Resolve the tree once: TREE="$(cd "${3:-$(dirname "${BASH_SOURCE[0]}")/..}" && pwd)", which also covers OUT_DIR and BINARY.
- **Verifier:** 01-characterization:Scripts/profile_probe.sh:45-46 uses the [tree] argument as given. :110-112 then runs `cd "$TREE" && ... "$BINARY"` with --callgrind-out-file="$OUT_DIR/..." (:66, :104), and :148 does the same for extents. A relative tree passes the -x check at :48, which is relative to the caller's directory, and then fails after the cd. I reproduced it with a fake valgrind and a fake binary in /tmp/claude-1000/s/255042384893/scratchpad/char-review/PERFV: `bash probe.sh idle "" fake/tree` printed 'phase idle on clocked_2000 failed: ... exec: fake/tree/build-relwithdebinfo/test_wiredpanda: not found', rc=1. `git diff --stat 01-characterization 05-semantics -- Scripts/profile_probe.sh` is empty, so the script is unchanged at the tip.
- **Corrected fix:** TREE="$(cd "${3:-$(dirname "${BASH_SOURCE[0]}")/..}" && pwd)", which also makes BINARY and OUT_DIR absolute.

### PERF-4 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/README.md:304`
- **Quote:** `Scripts/profile_probe.sh <phase|all|extents> [file.panda]` runs each phase under callgrind on the relwithdebinfo
- **Problem:** The tests' README still describes the probe as 790c6ec72 left it. It lists the phases without `run`/`runFitted`, gives the script's usage without the `baseline` mode (the rendering baseline every plan runs) and without the `[tree]` argument, and says each phase works on clocked_2000 or PROBE_FILE, while `baseline` runs three fixtures. d3491cfde added those phases and modes but left the README alone.
- **Evidence:** `git show 01-characterization:Tests/README.md | sed -n 302,310p` against 01-characterization:Scripts/profile_probe.sh:6,17-23 (usage with run, runfit, baseline, [tree]). `git show --stat d3491cfde` touches only profile_probe.sh and TestPerfProbe.{h,cpp}.
- **At the tip:** 05-semantics:Tests/README.md:307-314 has the same text.
- **Fix:** Add run and runFitted to the phase list, and give the usage as `<phase|all|baseline|extents> [file.panda] [tree]` with one line on baseline pointing to .claude/RENDERING_BASELINE.md.
- **Verifier:** The text is at line 308, not 304 (`git show 01-characterization:Tests/README.md | grep -n 'profile_probe.sh <phase'` gives 308). It reads '`Scripts/profile_probe.sh <phase|all|extents> [file.panda]`', and the phase list on the lines before it omits run and runFitted. The script's own usage, 01-characterization:Scripts/profile_probe.sh:6 and :42, is `<phase|all|baseline|extents> [file.panda] [tree]`, with run and runfit at :17-19. `git show --stat d3491cfde` touches only profile_probe.sh and TestPerfProbe.{h,cpp}. `git diff 01-characterization 05-semantics -- Tests/README.md` changes only the tree listing and a HalfAdder example, not this section.

### PERF-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:64`
- **Quote:** | P1.40 | The rendering baseline: the simulation's time source, the probe's run phases (`run`, `runfit`), `.claude/RENDERING_BASELINE.md` and plan 1's row (§4.7) | done | `974dadd04`, `d3491cfde` |
- **Problem:** c1098e073 is the commit that creates .claude/RENDERING_BASELINE.md and plan 1's row, and that writes the §4.7 text and the PLAN_rules changes. It appears in no Commits column, although P1.40 names that file as its own work and P1.25 asserts that every commit of the branch is in a Commits column. The docs commits after it (ee4b01fd1, 1a51b1c07, 0b8290989, d4ccbd067) are also unlisted.
- **Evidence:** A loop over `git log --format=%h 00-plans..01-characterization`, grepping each hash in the ledger's '| P1' rows' Commits column, gives: c1098e073 0 rows, and also ee4b01fd1, 1a51b1c07, 0b8290989 and d4ccbd067 0 rows. P1.25 (line 49): 'The docs commits of this branch, so every commit is in a Commits column'. At 05-semantics, `git grep -n c1098e073 05-semantics -- .claude` returns nothing.
- **At the tip:** Not listed at 05-semantics either.
- **Fix:** Add c1098e073 to P1.40's Commits. Add the later docs commits to P1.25, or to the row each records, as the next commit that records work would under the ledger's convention.
- **Verifier:** I looped over `git log --format=%h 00-plans..01-characterization` and matched each hash against the Commits column of the ledger's '| P1' rows. Unlisted: c1098e073 (creates RENDERING_BASELINE.md and the §4.7 and PLAN_rules text; `git show --stat c1098e073`), ee4b01fd1, 1a51b1c07, 0b8290989 and d4ccbd067. 919300571 is also unlisted, but it is the commit P1.25 names by its subject. P1.25 (line 49) says 'so every commit is in a Commits column', each listed 'by the next one that records work'. Yet 1a51b1c07 (P1.41) and 0b8290989 (P1.42) record work and list none of the earlier docs commits. One nuance: d4ccbd067 is the branch tip and cannot name itself, so it needs naming by subject as 919300571 was. LEDGER_01 is unchanged at 05-semantics. ee4b01fd1 is cited only in LEDGER_03's log, and c1098e073 nowhere under .claude.
- **Corrected fix:** Add c1098e073 to P1.40's Commits. Add ee4b01fd1, 1a51b1c07 and 0b8290989 to P1.25, or to the rows they record (ee4b01fd1 is the rules change). Name the tip docs commit (d4ccbd067) by its subject in P1.25's notes, as 919300571 is.

### PERF-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/RENDERING_BASELINE.md:17`
- **Quote:** antialiased wires of each circuit's fan-out of 2,000, crossing the view at full scale.
- **Problem:** clocked_2000's clock fans out to 1,800 flip-flops, not 2,000. The generator builds size // 20 = 100 rows of 18 DFlipFlops, each clocked by the one Clock. Only ic_heavy has a fan-out of 2,000 (the Clock on input A of 2,000 IC instances).
- **Evidence:** 01-characterization:Tests/Fixtures/Perf/generate_perf_fixtures.py:137-143 (`for row in range(size // ROW_SIZE)` with ROW_SIZE = 20, then 18 `wire(clock, flip_flop, 1)` per row) and :174-178. In the decompressed committed clocked_2000.panda, `strings -e b` counts 1,800 labels matching ^ff and 3,700 wires (37 × 100).
- **At the tip:** 05-semantics:.claude/RENDERING_BASELINE.md:22 has the same text.
- **Fix:** Write 'fan-outs of 1,800 (clocked_2000) and 2,000 (ic_heavy)'.
- **Verifier:** In 01-characterization:Tests/Fixtures/Perf/generate_perf_fixtures.py, ROW_LENGTH = 18 and ROW_SIZE = 20 (:49-50). build_clocked loops `for row in range(size // ROW_SIZE)` and wires the one clock to the 18 flip-flops of each row, so clocked_2000 has a fan-out of 100 × 18 = 1,800. I decompressed the committed clocked_2000.panda (zlib after the WPCF header): `strings -e b` counts 1,800 labels starting with 'ff'. build_ic_heavy wires the clock to all `size` (2,000) IC instances. RENDERING_BASELINE.md:17 at 01-characterization and the Plan 1 section at 05-semantics both still say 'each circuit's fan-out of 2,000'.

### PERF-9 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:53`, commit `974dadd04`
- **Quote:** At `919300571`, whose code the branch's tip keeps, Build (run 40094865188), Sanitizers (40094865151), Lint (40094865160) and API docs (40094865141) are green
- **Problem:** 974dadd04, a feat(simulation) commit, also rewrites P1.29's CI commit from 26e08f319 to 919300571. That edit is unrelated to the commit's subject. The CI runs 40094865188 and the others ran on 26e08f319, the original. 919300571 is a later restacked copy with a different tree (7 files differ), and the ledger's own log line 206 still says 'slice 5 is green on CI at `26e08f319`'. The 2026-12-10 restack rule keeps a CI run's hash, so the row now cites a commit that CI never ran, and it disagrees with the log.
- **Evidence:** `git show 974dadd04 -- .claude/` shows the P1.29 row going from `26e08f319` to `919300571`. `git show -s 26e08f319 919300571` shows the same subject and date. `git diff --stat 26e08f319 919300571` reports 7 files changed. LEDGER line 206: '- 2026-10-24: P1.29 done: slice 5 is green on CI at `26e08f319`'. Log 2026-12-10: 'a check run on code that has changed since, a CI run, a branch's base and a named earlier copy keep their hash'.
- **At the tip:** 05-semantics ledger line 53 still cites `919300571` and line 206 still cites `26e08f319`.
- **Fix:** Restore `26e08f319` in P1.29's notes as the commit CI ran (optionally adding that 919300571 is its current copy), and move the ledger edit out of 974dadd04 into the docs commit it belongs to.
- **Verifier:** `git show 974dadd04 -- .claude/` shows this feat(simulation) commit changing only P1.29's 'At `26e08f319`' to 'At `919300571`'. `git diff --stat 26e08f319 919300571` differs only in .claude files: both are copies of 'docs: record CI's pins', with the same author date. `gh api repos/GIBIS-UNIFESP/wiRedPanda/actions/runs/40094865188` returns head_sha 26e08f319d02c196cb5be9a1636fe193dc13c5a4 (Build, 2026-10-24T12:39:58Z), so CI ran on 26e08f319, not on 919300571. The ledger's log line 206 still says 'green on CI at `26e08f319`', and the 2026-12-10 restack rule says a CI run keeps its hash. So the row now cites a commit no CI run ran on and disagrees with its own log. LEDGER_01 is unchanged at 05-semantics.
- **Corrected fix:** Restore `26e08f319` in P1.29's notes as the commit the cited runs ran on (optionally adding that 919300571 is its current copy with the same code). Make that ledger edit in a docs commit rather than in 974dadd04.

### PROPS-4 (confirmed; low; doc; at the tip: live)

- **Where:** `CMakeLists.txt:472`
- **Quote:** A translatable_strings_lupdate target runs qt_add_lupdate over wiredpanda and wiredpanda_lib with update_translations' options
- **Problem:** 5cb743366's message says the target extracts from wiredpanda and wiredpanda_lib. The P1.17a fixup folded into that same commit changed the code to collect every source target with qt_collect_translation_source_targets, deferred to the end of the top-level directory. The plan's §3.13 says naming wiredpanda and wiredpanda_lib alone would be wrong. The commit message still describes the code the fixup replaced.
- **Evidence:** `git show 5cb743366` message, first paragraph. The same commit's CMakeLists.txt:472-482 has `qt_collect_translation_source_targets(source_targets)` / `qt_add_lupdate(SOURCE_TARGETS ${source_targets} ...)` / `cmake_language(DEFER DIRECTORY "${PROJECT_SOURCE_DIR}" CALL add_translatable_strings_lupdate)`. LEDGER_01_characterization.md:41 (P1.17a): 'A fixup of P1.17's commit collects the source targets as qt_add_translations does'. `git merge-base --is-ancestor 5cb743366 05-semantics` succeeds, so the message is unchanged at the tip.
- **Fix:** On the next restack, reword 5cb743366 to say the target collects every translation source target at the end of the top-level directory, as qt_add_translations does for update_translations.
- **Verifier:** `git show 5cb743366 --format=%B` opens with 'A translatable_strings_lupdate target runs qt_add_lupdate over wiredpanda and wiredpanda_lib with update_translations' options'. The same commit's CMakeLists.txt diff defines add_translatable_strings_lupdate() with `qt_collect_translation_source_targets(source_targets)` / `qt_add_lupdate(SOURCE_TARGETS ${source_targets} ...)`, deferred with `cmake_language(DEFER DIRECTORY "${PROJECT_SOURCE_DIR}" CALL ...)`. So the message describes the version that the P1.17a fixup replaced. LEDGER_01:41 records that the fixup was folded into this commit, and PLAN_01 §3.13 says naming wiredpanda and wiredpanda_lib alone would miss strings. The same paragraph also says the target writes 'build/translatable_strings.ts', when it writes ${CMAKE_BINARY_DIR}/translatable_strings.ts. Its second paragraph repeats the stale 'as does every check before a slice is finished' claim from PROPS-3. `git merge-base --is-ancestor 5cb743366 05-semantics` succeeds, so the message is unchanged at the tip.
- **Corrected fix:** On the next restack, reword 5cb743366's message. The target collects every translation source target at the end of the top-level directory, as qt_add_translations does for update_translations, and writes translatable_strings.ts into the build directory. One CI job builds it before the suite; a local change to strings builds it in the same commit.

### SCENE-5 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestSceneSnapshot.h:18`
- **Quote:** Each snapping path (the aligns, distributes, rotations, flips, a move, two nudges, a drag, a drop from the palette and
   * a paste) acts on four elements off the grid and is undone and redone
- **Problem:** The class comment lists the snapping paths, and the list stops at P1.12's set. It omits the seven rows P1.12a added (duplicate, clone-drop, add-without-drag, split, mcp-create, mcp-move, mcp-instantiate-ic). The last three run on a MainWindow, not on four elements in a bare workspace. The comment also does not mention testPropertyKindsMatchGolden, which the class runs. A reader of the header would conclude that MCP placement and the split's node are not pinned here.
- **Evidence:** git show 01-characterization:Tests/Integration/TestSceneSnapshot.h:18-20 against TestSceneSnapshot.cpp:401-407 (snapPathOperations() lists 25 paths, including duplicate, clone-drop, add-without-drag, split, mcp-create, mcp-instantiate-ic and mcp-move) and lines 556-558 (mcp- paths build a MainWindow). TestSceneSnapshot.h:37 declares testPropertyKindsMatchGolden. The header is identical at 05-semantics.
- **At the tip:** 05-semantics Tests/Integration/TestSceneSnapshot.h has the same paragraph.
- **Fix:** State the full set: the aligns, distributes, rotations, flips, move, nudges, drag, drop, paste, duplicate, clone drop, add without a drag, split's node, and the MCP's create_element, move_element and instantiate_ic through its handlers on a main window. Add a sentence for the property kinds golden.
- **Verifier:** 01-characterization:Tests/Integration/TestSceneSnapshot.h:18-20 lists the snapping paths as "the aligns, distributes, rotations, flips, a move, two nudges, a drag, a drop from the palette and a paste". snapPathOperations() (TestSceneSnapshot.cpp:401-407) also runs add-without-drag, clone-drop, duplicate, split, mcp-create, mcp-instantiate-ic and mcp-move. These are P1.12a's rows (LEDGER_01:33, commit 9bb21c92c), and the mcp- paths run on a MainWindow (lines 556-558). The header also says nothing of testPropertyKindsMatchGolden, which it declares at line 37. The comment is out of date and misleads a reader about what is pinned. `git diff 01-characterization 05-semantics -- Tests/Integration/TestSceneSnapshot.h` is empty. It is a low-severity doc defect, and the fix as proposed is right.

### SCENE-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:97`
- **Quote:** the plan's corrections are `a889067e6`, before the slice's code
- **Problem:** The log entry names the plan-correction commit by a hash that is not on the branch: a889067e6 is a pre-rebase copy. The branch's commit is c294bc9fa ('docs: correct plan 1's label count and what its dumps read'), which P1.25 lists. The same entry ends 'The hashes above are rewritten to the new commits', so this change hash was missed in a rewrite. The project's rule keeps validation hashes but rewrites change hashes after a squash.
- **Evidence:** A loop over every backticked 9-hex hash in the ledger at 01-characterization, against `git log --format=%h --abbrev=9 00-plans..01-characterization` plus `git merge-base --is-ancestor`, gives 'NOT ON BRANCH: a889067e6 notancestor'. `git show --stat a889067e6` gives 'docs: correct plan 1's label count and what its dumps read', the same subject as c294bc9fa, which is on the branch and is listed in P1.25. The line is unchanged at 05-semantics (grep finds a889067e6 at line 97).
- **At the tip:** 05-semantics LEDGER_01 line 97 still cites a889067e6.
- **Fix:** Replace `a889067e6` with `c294bc9fa` in that log entry.
- **Verifier:** `git merge-base --is-ancestor a889067e6 01-characterization` reports that it is not an ancestor. `git show -s a889067e6 c294bc9fa` gives the same subject for both ("docs: correct plan 1's label count and what its dumps read"). c294bc9fa is on the branch and is listed in P1.25 (LEDGER_01:49). Line 97's log entry cites `a889067e6` and ends "The hashes above are rewritten to the new commits", so this change hash was missed when the hashes were rewritten. Under the project's rule, change hashes are rewritten after a squash and only validation hashes are kept. The 05-semantics ledger still has a889067e6 at line 97. (Of the other hashes not on the branch, 8c22fb5bf is described as being on another branch, and the remaining ones were not part of this finding.)

### SCENE-7 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:87`
- **Quote:** P1.6 done (`69e9cdf65`): one golden of 2.8 MB, 152 configurations and the full-adder IC in sixteen orientations.
- **Problem:** The golden holds 151 element configurations and the full-adder IC, 152 headers in all. '152 configurations and the full-adder IC' counts the IC twice.
- **Evidence:** git show 01-characterization:Tests/Integration/PortLayoutSnapshot/layouts.txt | grep -c '^T' gives 152, one of them 'T IC file=level2_full_adder_1bit.panda'. Per type: And, Nand, Nor, Or, Xor and Xnor 7 each (42), Mux 7, Demux 7, InputRotary 15, Led 4, TruthTable 56 and 20 single-count types, 151 in all. The tip's golden also has 152 'T' lines, and the ledger line is unchanged at 05-semantics.
- **At the tip:** 05-semantics LEDGER_01 line 87 unchanged.
- **Fix:** Say '151 configurations and the full-adder IC' (or '152 configurations, the full-adder IC among them').
- **Verifier:** 01-characterization:Tests/Integration/PortLayoutSnapshot/layouts.txt has 152 '^T' lines, one of them 'T IC' and 151 element configurations: And/Nand/Nor/Or/Xor/Xnor 7 each, Mux 7, Demux 7, InputRotary 15, Led 4, TruthTable 56 and 20 single-count types. LEDGER_01:87 says "152 configurations and the full-adder IC", which counts the IC twice. The ledger's other figures check out: 13 'oriented first:' differences against 139 'same'. The line is unchanged at 05-semantics. It is a minor doc defect, and the fix as proposed is right.

### SIM-2 (confirmed; low; design; at the tip: live)

- **Where:** `Tests/Integration/TestSimulationTraceSnapshot.cpp:320`
- **Quote:** if (input && (element->elementType() != ElementType::Clock)) {
- **Problem:** Seven of the 73 traced components take their clock from a Clock element rather than a switch: the three level-9 CPUs, the two fetch stages and the two memory stages. The walk skips Clock elements, and update() only advances clocks while the timer runs, so after the first update's resetClock() these clocks stay HIGH for all 120 steps. No clock edge reaches those components' registers. Their traces therefore pin only the combinational paths around registers that never load, although the plan lists all 73 components as traced.
- **Evidence:** git grep "Clock port" in Tests/Integration/IcPreview/ at 01 finds Clock pins in level8_fetch_stage, level8_memory_stage, level9_cpu_16bit_risc, level9_fetch_stage_16bit, level9_memory_stage_16bit, level9_multi_cycle_cpu_8bit and level9_single_cycle_cpu_8bit. 01:App/Simulation/Simulation.cpp:95-103 runs `clock->updateClock(globalTime)` only `if (m_timer.isActive())`. Each run asserts the timer is stopped (TestSimulationTraceSnapshot.cpp:328-332). Since 974dadd04, Simulation::setTimeSource() exists, so the clock could be stepped deterministically.
- **At the tip:** 05-semantics line 276 still excludes ElementType::Clock from the walked inputs.
- **Fix:** Step the clocks deterministically. Either toggle each Clock with setOn() every N steps as part of the walk, or start the simulation under a given time source and advance it by a half-period on chosen steps, as the probe does. Then regenerate the seven goldens and show that removing a register's load path fails one of them.
- **Verifier:** 01:TestSimulationTraceSnapshot.cpp:320 has `if (input && (element->elementType() != ElementType::Clock)) {`. 01:App/Simulation/Simulation.cpp:94-102 runs `clock->updateClock(globalTime)` only inside `if (m_timer.isActive())`, and the Stepper fails the test if the timer runs. `git grep "Clock port" 01-characterization -- Tests/Integration/IcPreview/` returns exactly the 7 components named. Their generators wire the Clock element straight to the registers' and RAMs' Clock pins (for example create_level8_fetch_stage.py:223/267/279), and create_level9_multi_cycle_cpu_8bit.py:270-277 says there are no gated clocks. So the clock stays HIGH after the first update and no edge ever reaches those registers. Plan 1 §3.5 makes "Clocks are frozen" a deliberate design choice, but neither the plan nor the ledger records that this leaves the registers of 7 of the 73 traced components never loading (ledger P1.13b only notes that 8 clocked circuits finish within the half-period). At 05:TestSimulationTraceSnapshot.cpp:276 Clock is still excluded. The fix is feasible: at 01, Clock is a GraphicElementInput with `using GraphicElementInput::setOn;` (Clock.h:67-68), so the walk can toggle it with no timer.
- **Corrected fix:** Keep the timer stopped, which is the plan's invariant, and toggle each Clock element deterministically with setOn(level) as part of the walk (for example every 2nd to 4th step, or from a seeded draw). updateClock never runs with the timer stopped, so the walk alone controls the level. Regenerate the seven goldens, then break a register load path on purpose and show it fails. If freezing is kept instead, the plan and ledger must say that these seven trace only combinational paths.

### SIM-4 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestIc.cpp:361`, commit `0341f5bde`
- **Quote:** // (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.
- **Problem:** A test comment cites another plan's decision ID and a measurement history. Both PLAN_rules ("no history or defect IDs in comments") and plan 1 §2 ("with no ledger rows, defect IDs or history") forbid this. The comment also states a future behaviour that this code does not have.
- **Evidence:** git grep -n "P5.D17" 01-characterization -- Tests/ finds Tests/Integration/TestIc.cpp:361. 01:.claude/PLAN_rules.md:143: "no history or defect IDs in comments".
- **At the tip:** Still present at 05-semantics, Tests/Integration/TestIc.cpp:456.
- **Fix:** State only the live constraint, for example: "an unconnected required clock pin holds Error, which reaches Q once -Preset is released". Drop the plan/decision reference and the "Measured:" history.
- **Verifier:** 01:Tests/Integration/TestIc.cpp:361 reads exactly `// (plan 5 reads that pin as Unknown, P5.D17). Measured: off->Active, on->Error, off->Active.` `git log -S"P5.D17" 00-plans..05-semantics -- Tests/Integration/TestIc.cpp` names 0341f5bde as the commit that added it. 01:.claude/PLAN_rules.md:95 says "Comments state live constraints, with no history" and :143 "no history or defect IDs in comments", and plan 1 line 47 says "with no ledger rows, defect IDs or history". `git grep -n "P5.D17\|Measured:" 05-semantics -- Tests/Integration/TestIc.cpp` still finds it at line 456.
- **Corrected fix:** Drop "(plan 5 reads that pin as Unknown, P5.D17). Measured: ..." and keep the live constraint: the clock pin is required and an unconnected one holds Error, which reaches Q once -Preset is released.

### SIM-5 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestSimulationTraceSnapshot.cpp:0`, commit `2e15b068c`
- **Quote:** A third test fails on a golden whose circuit is gone.
- **Problem:** The P1.13b fixup was folded into 2e15b068c and added testClocksHoldWhileStepped, the only check in the class that can fail when clocks follow the wall clock. The commit message neither describes that test nor lists its break (clock gate removed, Led no longer held). The message lists the other breaks and counts the stale-golden test as the "third" test, but the class has four test functions. Plan 1 §1 requires the commit message to say what was broken and that the test failed.
- **Evidence:** git show 2e15b068c:Tests/Integration/TestSimulationTraceSnapshot.h declares testClocksHoldWhileStepped. In `git show -s --format=%B 2e15b068c`, the 'Shown to fail' paragraph lists only JKLatch off the list, displays traced through simulation inputs, the timer started, and a stray golden. Ledger P1.13b: "A fixup of P1.13's commit adds `testClocksHoldWhileStepped` ... Shown to fail: with the gate removed, the Led goes from Inactive to Active ... Folded".
- **At the tip:** 2e15b068c is an ancestor of 05-semantics with the same message.
- **Fix:** At the next rewrite of plan 1's branch, reword 2e15b068c's message to describe testClocksHoldWhileStepped (a 1 kHz clock held through stepped updates) and its break (the clock gate removed fails it).
- **Verifier:** `git show 2e15b068c:Tests/Integration/TestSimulationTraceSnapshot.h` declares testElementTracesMatchGolden, testCircuitTracesMatchGolden(_data), testClocksHoldWhileStepped and testEveryGoldenHasACircuit. The message (`git show -s --format=%B 2e15b068c`) says "A third test fails on a golden whose circuit is gone" and never mentions testClocksHoldWhileStepped. Its 'Shown to fail' paragraph lists only the JKLatch, displays, timer-started and stray-golden breaks, not the clock-gate break that ledger P1.13b records for the folded fixup. Plan 1 line 28 says "the commit message says what was broken and that the test failed". 2e15b068c is an ancestor of 05-semantics (`git merge-base --is-ancestor` succeeds), so the message is unchanged at the tip.
- **Corrected fix:** At the next rewrite of plan 1's branch, reword 2e15b068c's message. Describe testClocksHoldWhileStepped: a 1 kHz clock wired to an Led, 1 ms between steps, the Led required Active after the first update and holding. Add its break to the 'Shown to fail' list: with the clock gate removed, the Led goes Inactive and the test fails. Make the count of tests right (four test functions).

### DOCS-5 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:155`, commit `130ea7e50`
- **Quote:** portable fixed-point but solid blending has per-SIMD variants, so each channel may differ by 2 and no pixel by more;
- **Problem:** Plan §3.7 still gives the wire-pixel bound as 2 per channel. The code's tolerance is 3, widened on CI evidence (P1.21). The §8 entry also still reads as an open claim. A reader of the plan gets the wrong bound for the pixel goldens that plans 9 and 10 compare against.
- **Evidence:** `git grep -n 'kPixelChannelTolerance =' 01-characterization -- Tests` gives `Tests/Common/Goldens.h:243:inline constexpr int kPixelChannelTolerance = 3;`. Its comment says CI's renderers differ by up to 3. Ledger P1.21 says "so the bound is 3, and green on every job at 3 (run 39831317682)".
- **At the tip:** `git show 05-semantics:.claude/PLAN_01_characterization.md | grep 'differ by 2'` still matches line 155. The constant is still 3 at the tip.
- **Fix:** State the bound as 3, widened on CI's evidence (P1.21). Mark §8's first item closed by P1.21.
- **Verifier:** The quote at PLAN_01:155 is exact. Tests/Common/Goldens.h:243 has `kPixelChannelTolerance = 3`, and the comment above it says CI differs by up to 3. P1.21 records that the bound was widened to 3 (run 39831317682). However, the plan sentence itself goes on: "that bound was never checked off the development machine, and it widens only on CI evidence (§8)". §8 points to P1.21, and the ledger header splits the two files: "The plan says what and why; this file says where each item stands". So a reader following the plan's own pointer reaches 3, and plans 9 and 10 compare through the code constant, not through the plan text. The text is stale but not misleading enough to rate medium; it is low. `git show 05-semantics:.claude/PLAN_01_characterization.md | grep 'differ by 2'` still matches line 155 at the tip.
- **Corrected fix:** In §3.7, add "(widened to 3 on CI's evidence, P1.21)" after the bound of 2, and mark §8's first item as settled by P1.21.

### HIST-5 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:5`
- **Quote:** Plan 1 changes the
  application in one place, which the fixture generator needs
- **Problem:** The plan file was not updated for the work done on the branch after landing, and the code contradicts it in four places. (1) The intro and P1.D4 ('The one production change of plan 1 (§4.1)') say plan 1 changes the application in one place, but 974dadd04 changes App/Simulation/Simulation.{h,cpp} (setTimeSource) and fbbd9ede4 changes App/UI/ElementEditor.cpp. (2) P1.D7 and §4.6 say a fix to master made here is placed 'before the goldens, by a commit of its own', yet b9af5e0df (the harness sets QT_FORCE_STDERR_LOGGING and drops six workflow settings) and 8651e562a (scripts write LF) are master fixes placed after every golden. (3) §4.6 opens with 'Three defects of `master` ...' and lists neither of them. (4) The §5 step table stops at P1.40 with no P1.41 or P1.42 row.
- **Evidence:** PLAN_01 at 01-characterization: line 5-6 'Plan 1 changes the application in one place'; line 419 '**P1.D4. ...** The one production change of plan 1 (§4.1)'; line 429-430 '**P1.D7. ...** is fixed here, before the goldens, by a commit of its own'; lines 320-321 'Three defects of `master` failed this branch's CI ... placed before the goldens'; the §5 table's last row is '| P1.40 | ...'. `git show --stat 974dadd04` lists App/Simulation/Simulation.cpp and .h. The commit order puts b9af5e0df 48th and 8651e562a 50th of 52, after the goldens (290969d59 is 12th). `git diff 01-characterization 05-semantics --stat -- .claude/PLAN_01_characterization.md` is empty.
- **Fix:** Update the intro and P1.D4 to name the time source (and the editor's rounding). Extend P1.D7 and §4.6 to cover the post-landing fixes P1.41 and P1.42 and where they sit. Add P1.41 and P1.42 rows to the §5 table.
- **Verifier:** Three of the four points hold. (1) 974dadd04 adds Simulation::setTimeSource to App/Simulation/Simulation.{h,cpp}. That contradicts the intro's 'Plan 1 changes the application in one place' (lines 5-6) and P1.D4's 'The one production change of plan 1' (line 419). The ElementEditor half is overstated: the intro continues 'Before its goldens, it also fixes the `master` defects that failed its CI', and §4.6 and P1.D7 cover fbbd9ede4 (P1.32). (2) P1.D7 (line 429) says a fix is made 'before the goldens, by a commit of its own', and §4.6 (line 320) opens 'Three defects of `master` ... placed before the goldens'. b9af5e0df is 48th and 8651e562a is 50th of 52 commits, after every golden (290969d59 is 12th, 0b36699eb 17th), and §4.6 names neither P1.41 nor P1.42. (3) The §5 table's last row is P1.40. PLAN_01 does not change between 01-characterization and 05-semantics.
- **Corrected fix:** Rewrite the intro and P1.D4 to say plan 1 changes the application in two places beyond its fixes: the registry's element count (§4.1) and the simulation's time source (§4.7). Leave the editor's rounding under §4.6 as it is. Add P1.41 and P1.42 to §4.6. Amend P1.D7 to say a fix placed after landing, at the user's word, sits after the goldens. Add P1.41 and P1.42 to the §5 table with their slice.

### PERF-1 (partly; medium; design; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.cpp:119`
- **Quote:** phaseLoad(probe);
      for (int i = 0; i < 5; ++i) {
          probe.simulation->update();
      }
- **Problem:** The probe never runs the event loop between the load and a measured phase, and no frame is painted before the counted region. So the first grab() inside each counted frame phase (frames, pan, run, runfit: the rendering baseline's two phases) does work the application does once after a load, not per frame. QGraphicsScene::drawItems calls _q_polishItems over every item added by the load (two itemChange calls per item). The BSP index's estimateItems calls _q_updateIndex, which inserts every still-unindexed item into the tree. This contradicts RENDERING_BASELINE.md line 6, 'Only the phase is counted (`--toggle-collect`), not the load', and makes every baseline row carry a circuit-size-proportional indexing cost that a later canvas change would show as a change in frame cost. The edit phases (addwire, undo, move, delete) also run with every item still in unpolishedItems and unindexedItems, so removals take Qt's linear-search paths (unpolishedItems.indexOf, unindexedItems.removeOne), which the application never takes after its event loop has run. The user's own probe rule (memory feedback_probe_pump_event_loop) is to call processEvents() after a load before the measured section.
- **Evidence:** 01-characterization:Tests/Perf/TestPerfProbe.cpp:114-124 (prepare: load and five updates, no processEvents) and :130-138 (showView: show() with WA_DontShowOnScreen and resize, no paint). `git grep -n processEvents 01-characterization -- Tests/Perf/` and the same at 05-semantics return nothing, and nothing on WorkSpace::load's path pumps events (`git grep -n processEvents 01-characterization -- App/` hits only ThemeManager.cpp). Qt 6.9.3 qwidget.cpp:8130-8141: show_sys with WA_DontShowOnScreen only invalidates the backing store, with no synchronous paint. qgraphicsscene.cpp:2421-2426: addItem appends to unpolishedItems and queues _q_polishItems. :4612-4614: drawItems polishes first. :645-649: removal does unpolishedItems.indexOf. qgraphicsscenebsptreeindex.cpp:281-284: addItem puts items in unindexedItems with a 0 ms timer. :346: estimateItems calls _q_updateSortCache, which runs _q_updateIndex (:231). :320-321: removal of an unindexed item does unindexedItems.removeOne. Scene uses the default BSP index (`git grep -n ItemIndexMethod 01-characterization -- App/` finds no setter). Ledger P1.18 measured the effect without treating it as a defect: "`master`'s first frame rebuilds Qt's BSP index, about 28% of the `frames` run (perf)". Settling the size of the share in the baseline needs a run: `Scripts/profile_probe.sh baseline`, then `callgrind_annotate --inclusive=yes Scripts/profiling-out/probe_run_combinational_1000_*.out | grep -E '_q_updateIndex|_q_polishItems'`.
- **At the tip:** 05-semantics:Tests/Perf/TestPerfProbe.cpp is unchanged apart from renames and cachedCircuitBoundingRect; still no processEvents and no uncounted frame.
- **Fix:** In prepare(), call QCoreApplication::processEvents() after the settling ticks. In frames, pan, run and runFitted, after showView() and the zoom setup, paint one uncounted frame (paintFrame) and call processEvents() before the counted phase. Retake the baseline rows and add a note that the method changed.
- **Verifier:** The mechanism is real. 01-characterization:Tests/Perf/TestPerfProbe.cpp:113-124 (prepare) and :130-138 (showView) never pump events or paint. `git grep -n processEvents 01-characterization -- Tests/Perf/` finds nothing, and the same grep over App/ finds only ThemeManager.cpp and a comment in UpdateController.cpp. Qt 6.9.3 qwidget.cpp:8130-8141: with WA_DontShowOnScreen, show() only invalidates the backing store. qgraphicsscene.cpp:2421-2426 queues _q_polishItems, and :4612-4613 has drawItems polish first. qgraphicsscenebsptreeindex.cpp:281-284 leaves items unindexed behind a 0 ms timer, and :346-347 has estimateItems build the index. Nothing in the uncounted setup builds it: QGraphicsSceneBspTreeIndex::items(order) (:512-526), which itemsBoundingRect/cachedItemsBoundingRect/zoomToFit reach, does not call _q_updateSortCache, and Scene::elements(rect) is reached only from visibleElements (ElementTabNavigator). Ledger P1.18 confirms that the first frame rebuilds the BSP index. Three points are overstated. (1) P1.23 shows the application also pays the rebuild inside its first paint after a load, so the probe's first counted frame is faithful to the first frame after opening a file. The defect is that the `run`/`runfit` rows are presented as frames of a running circuit and as excluding the load (RENDERING_BASELINE.md:6). A later canvas change would show the dropped one-off index build as a frame-cost change. (2) The edit-phase point (unpolishedItems.indexOf, unindexedItems.removeOne) is minor, and those phases are not in the baseline. (3) The size of the share is unknown: over 91% of clocked `run` is stroking, so the share there is at most about 9%. It may be large on combinational_1000. That needs a run: `Scripts/profile_probe.sh baseline`, then `callgrind_annotate --inclusive=yes Scripts/profiling-out/probe_run<fit>_<circuit>_*.out | grep -E '_q_updateIndex|_q_polishItems'`. At 05-semantics the probe still has no processEvents and no uncounted frame, and App/ still sets no index method.
- **Corrected fix:** In run() and runFitted(), after showView() and the zoom setup and before the counted phase, paint one uncounted frame (PerfProbe::paintFrame). This polishes every item and builds the BSP index, as the application's first frame after a load does. Optionally call QCoreApplication::processEvents() after prepare()'s settling ticks as well. Do the same in frames() and pan() only if their numbers are meant as steady-state frames. Retake every baseline row with the new method and note the change in RENDERING_BASELINE.md.

### PROPS-1 (partly; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Integration/TestMainWindowGui.cpp:1704`
- **Quote:** const Status outputOff = TestUtils::inputStatus(led);

      // Also test with inputs ON to verify IC is actually processing signals
      swA->setOn(true);
      sim->update();
      const Status outputOn = TestUtils::inputStatus(led);
- **Problem:** testEmbeddedICSimulationAfterDeleteUndo is meant to show that an embedded IC still processes signals after delete and undo. It cannot fail for that. The IC is built from test_circuit.panda, which createMWFixture() writes as an InputSwitch and an Led that are not connected. So the IC's output does not depend on its input: outputOff and outputOn read the same status, and the reads after the undo compare against those same values. An undo that loses the IC's wiring leaves the LED undriven, which is the same reading the test captured beforehand, so the test still passes. Nothing asserts outputOff != outputOn, or that either value is a level. 0341f5bde turned these reads from bool to Status ('so a test expecting 0 fails on Unknown'), but this test expects no value, so the conversion did not make it able to fail.
- **Evidence:** Read 01-characterization:Tests/Integration/TestMainWindowGui.cpp:75-83: createMWFixture() adds `new InputSwitch()` and `new Led()` and saves with no connection. Lines 1513-1524: placeEmbeddedIC() embeds that file. Lines 1701-1725: the reads and the two QCOMPAREs against the captured values. 0341f5bde's message says master gives Unknown 'where nothing drives the LED'. The exact Status needs a run: `./build/test_wiredpanda TestMainWindowGui testEmbeddedICSimulationAfterDeleteUndo` with qDebug() of outputOff and outputOn; both are expected to be the same non-level. At 05-semantics the test is unchanged (lines 1788-1808).
- **At the tip:** 05-semantics:Tests/Integration/TestMainWindowGui.cpp:1788-1808 is identical.
- **Fix:** Give the test an IC whose output follows its input (for example a fixture with the switch wired to the LED, or a NOT). Assert that outputOff and outputOn are different levels before the delete. Then compare after the undo. Break it once by skipping the undo's reconnection.
- **Verifier:** The quote is exact (01-characterization:Tests/Integration/TestMainWindowGui.cpp:1701-1706). The fixture at lines 75-83, written by initTestCase at line 217, has an InputSwitch and an Led with no wire between them. ICLoader.cpp:380-417 swaps the inner LED for a Node whose input is unconnected. That input's default is Port's Status::Unknown (Port.h:217), and Node only sets required. So ElementSimState::updateInputs (ElementSimState.cpp:64-80) fails and the Node outputs Unknown, and ICSimulation::pullOutputsFromBoundary copies that out. The IC's output therefore never depends on its input: outputOff == outputOn, and the test cannot show that the IC 'is actually processing signals', as its comment claims. It would also pass if the undo lost the switch-to-IC wire. One part of the claim is wrong, though. A lost IC-to-LED wire, or an IC the undo never restored, would not give the same reading. With no connection, Simulation::updatePort(InputPort*) (Simulation.cpp:283-291) sets the LED's input to port->defaultValue(), and Led::updatePortsProperties (Led.cpp:221) sets that default to Status::Inactive, not the Unknown it read before. So the test still catches lost output wiring and a missing IC. It does not catch input wiring or processing. The exact statuses need a run: `./build/test_wiredpanda TestMainWindowGui testEmbeddedICSimulationAfterDeleteUndo` with qDebug() of outputOff and outputOn. Neither ledger mentions the test. At 05-semantics:Tests/Integration/TestMainWindowGui.cpp:1758-1808 and in createMWFixture (lines 77-85) the logic is the same; only the element construction changed.
- **Corrected fix:** Leave createMWFixture alone, since other tests share it. Give this test its own fixture in which the inner switch drives the inner LED (or goes through a NOT). Before the delete, assert the levels exactly: QCOMPARE(outputOff, Status::Inactive) and QCOMPARE(outputOn, Status::Active). Asserting only that they differ is not enough. After the undo, compare against those same levels. Break it on purpose once by dropping the undo's restoration of the input connection, and check that it fails.

### SCENE-2 (partly; medium; vacuous-check; at the tip: live)

- **Where:** `Tests/Integration/TestFiles.cpp:225`
- **Quote:** const QString goldenDir = QString(QUOTE(CURRENTDIR)) + "/Integration/SavedPayload/";
- **Problem:** Nothing fails on a SavedPayload golden whose input is gone. Rows come only from the input files present, so when an example, IC component, fixture or backward-compatibility file is removed or renamed, its .payload stays in the tree and is compared with nothing; a stray subdirectory is not caught either. Every other directory of goldens plan 1 adds has a stale-golden test (scene snapshot, snap paths, traces, IC previews, pointer, stacking, wire pixels), and the plan and ledger record that check failing for each. This set of 410 files has none.
- **Evidence:** git show 01-characterization:Tests/Integration/TestFiles.h: the only new slots are testSavedPayload_data and testSavedPayload. git grep -n 'SavedPayload' 05-semantics -- 'Tests/*.cpp' 'Tests/**.cpp' finds only TestFiles.cpp:184/196/225. git grep 'void testEvery' 01-characterization -- Tests/Integration/*.h lists testEveryGoldenHasAComponent (IcPreview), testEveryGoldenHasAFixture (Pointer), testEveryGoldenHasACircuit (Scene, Trace, Stacking), testEverySnapPathGoldenHasAPath and testEveryGoldenIsCompared (WirePixel); none covers SavedPayload. git ls-tree shows 306 BackwardCompatibility, 73 ICComponents, 21 Examples, 6 Fixtures and 4 Perf payloads plus header.bin.
- **At the tip:** 05-semantics: TestFiles still has only testSavedPayload and its _data function; no stale check for SavedPayload/.
- **Fix:** Add TestFiles::testEveryPayloadHasACircuit. Walk SavedPayload/ recursively, require each file other than header.bin to be <group>/<rel>.payload with <groupDir>/<rel>.panda present, and each top-level directory to be one of the five groups. Break it once with a stray .payload.
- **Verifier:** The core is real. TestFiles.h at 01-characterization adds only testSavedPayload_data/testSavedPayload. Rows come from the inputs present (TestFiles.cpp:184-193), and nothing lists SavedPayload/ to catch an orphaned .payload or a stray directory. 05-semantics has the same two slots. The supporting claim is overstated, though. Not "every other directory of goldens plan 1 adds" has a stale check: WireGeometry/ has none (SCENE-3), and neither has Translated/ (16 files, read through a fixed list in TestArduinoCodeGenUnit.cpp:554-559 and its SystemVerilog counterpart). The plan also does not require one here: only §3.1 asks for a second test that "fails on a golden whose circuit is gone", and PLAN_rules has no stale-golden rule. The ledger has no row for it. This is a coverage gap, not a vacuous check: every payload that is compared can still fail. The fix as proposed is right (walk SavedPayload/ recursively, allow header.bin and the five groups, map <group>/<rel>.payload to its .panda, break it once with a stray file).
- **Corrected fix:** Add a stale check (e.g. TestFiles::testEveryPayloadHasACircuit) as proposed, and record it breaking once in the ledger. Do the same for Tests/Integration/Translated/ if the author wants the rule to hold everywhere. Reword the rationale: the gap is consistency with §3.1's stale test, not a plan requirement.

### SIM-3 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:43`, commit `0341f5bde`
- **Quote:** seven wrong tests in `TestSimulation`, whose own comments say Unknown (an Rx with no Tx, or with an empty, mismatched or differently cased label, a Tx with no input, an AND with no inputs, a dangling wire), now expecting Unknown
- **Problem:** P1.19 classifies the seven changed TestSimulation expectations as wrong tests, not master defects for plan 2, and gives as evidence that the tests' own comments say Unknown. The commit message says the same ("master gives Unknown, as their comments say"). On master, most of those comments say the opposite or say nothing: testWirelessOrphanedRx says the Rx "should output its default (Inactive) status", testWirelessEmptyLabelIgnored says "LED stays inactive", testDanglingConnectionGraceful says "LED input stays inactive", and testWirelessLabelMismatchIsolation and testWirelessLabelCaseSensitive do not mention Unknown at all. Plan §4.4 requires each changed expectation to be named by its true cause, and plan 2 takes the ones where master is wrong. The stated basis for 'wrong test' is false for at least five of the seven, and the branch rewrote those comments to match the new expectation.
- **Evidence:** At 00-plans, Tests/Integration/TestSimulation.cpp, each function's comments: testWirelessOrphanedRx line 3 `// An Rx node with no matching Tx should output its default (Inactive) status.`; testWirelessEmptyLabelIgnored `// Empty labels are skipped — Rx has no Tx match, LED stays inactive.`; testDanglingConnectionGraceful `// logic is unknown → LED input stays inactive.`; testWirelessLabelMismatchIsolation and testWirelessLabelCaseSensitive have no comment about the LED's level. Only testWirelessTxUnconnectedInput and testUnconnectedRequiredInputGraceful mention Unknown reaching the LED. 0341f5bde's message: "Seven TestSimulation cases expected 0 where nothing drives the LED ... and master gives Unknown, as their comments say."
- **At the tip:** The ledger text is unchanged at 05-semantics, and the tests there expect Status::Unknown with the rewritten comments.
- **Fix:** Correct P1.19's note, and the record of the commit message, to name the real basis for each of the seven. Decide for the orphaned, empty-label, mismatched-label and case-sensitive Rx cases whether master's Unknown is a defect for plan 2 (the master tests documented Inactive) or a reading plan 5 changes, and give that decision a row.
- **Verifier:** The quotes are exact: 01:.claude/LEDGER_01_characterization.md:43 says "seven wrong tests in `TestSimulation`, whose own comments say Unknown", and 0341f5bde's message says "as their comments say". On master (00-plans, and the `-` lines of `git show 0341f5bde -- Tests/Integration/TestSimulation.cpp`): testWirelessTxUnconnectedInput says "propagates Unknown ... (Unknown → false)", testUnconnectedRequiredInputGraceful says "receives Status::Unknown → inputStatus returns false", and testDanglingConnectionGraceful says "logic is unknown → LED input stays inactive". So three of the seven do mention Unknown. The reviewer counts Dangling among those that say the opposite, so "at least five" is overstated: the false basis covers four. testWirelessOrphanedRx says "should output its default (Inactive) status" and testWirelessEmptyLabelIgnored "LED stays inactive"; testWirelessLabelMismatchIsolation and testWirelessLabelCaseSensitive state no level. The proposed fix's second half is also wrong. The 'wrong test' classification itself holds: 05:.claude/PLAN_05_semantics.md:148/758/942 specifies that an Rx with no Tx (and an Rx or Tx with an empty label) reads Unknown, so master's Unknown is the specified reading, not a plan-2 defect. The 'Inactive' in master's comments described the old bool reader, which mapped Unknown to false. The defect is only the stated evidence.
- **Corrected fix:** Reword P1.19's note, and 0341f5bde's message at the next rewrite of plan 1's branch, to give the real basis. Three of the seven comments already said the LED reads Unknown (read as false by the old bool reader). For the four Rx cases (no Tx, empty, mismatched or differently cased label), nothing drives the Rx, and the spec reads that as Unknown (plan 5 §2.2), so master's Unknown is correct and the old 'Inactive'/'false' expectation was an artifact of the bool reader. No plan-2 row is needed.

### DOCS-4 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:53`, commit `974dadd04`
- **Quote:** At `919300571`, whose code the branch's tip keeps, Build (run 40094865188), Sanitizers (40094865151), Lint (40094865160) and API docs (40094865141) are green
- **Problem:** The CI runs ran on 26e08f319, not on 919300571. The log (line 206) still says "slice 5 is green on CI at `26e08f319`", so the row and the log disagree. The restack rule says "a CI run ... keep their hash", yet this row's CI-run hash was re-mapped, and the edit sits inside a code commit (974dadd04, the feat(simulation) commit, which changes this ledger line). "Whose code the branch's tip keeps" is also false: 974dadd04, d3491cfde, b9af5e0df and 8651e562a change code after it.
- **Evidence:** `git show 974dadd04 -- .claude` shows `-At \`26e08f319\`` and `+At \`919300571\``. Running `git diff --stat 26e08f319 919300571 -- . ':!.claude'` gives no output, so the two differ only in docs. `git for-each-ref --contains 26e08f319` returns nothing. Ledger line 206: "P1.29 done: slice 5 is green on CI at `26e08f319`".
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Restore `26e08f319` in P1.29, as the CI-run rule requires, with "(code identical to 919300571)". Drop "whose code the branch's tip keeps". Keep ledger edits out of feat commits.
- **Verifier:** The core facts are right:
  - `git show 974dadd04 -- .claude` changes P1.29 from `26e08f319` to `919300571`.
  - The non-.claude diff between those two commits is empty.
  - 26e08f319 is on no ref.
  - Log line 206 still says "slice 5 is green on CI at `26e08f319`", so the row and the log disagree.
  - "Whose code the branch's tip keeps" is no longer true, since 974dadd04, d3491cfde, b9af5e0df and 8651e562a change code after it.

  Two points are overstated:
  - The restack rule does not plainly require keeping 26e08f319. It also says a citation of a replaced copy is re-mapped "where ... the copy's code is the current commit's", which applies here because the code is identical. What "keep their hash" protects is the CI run (the run ids, which are kept).
  - The edit sits in the feat commit only because 919300571 cannot name its own hash, and 974dadd04 is the next commit that touches the ledger. Ledger edits do not need to be kept out of feat commits as a general rule.

  The proper fix is to make the row and log line 206 cite the same hash. Either keep `26e08f319` in both with "(code identical to `919300571`)", or re-map both. Drop "whose code the branch's tip keeps". Carry the re-map in the next docs commit that touches the ledger (c1098e073) rather than in 974dadd04.
- **Corrected fix:** Make P1.29's row and log line 206 cite the same commit, for example `26e08f319` (code identical to `919300571`) in both. Drop "whose code the branch's tip keeps". Move the hash edit out of 974dadd04 into c1098e073, the next docs commit that touches the ledger.

### DOCS-8 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.h:13`, commit `790c6ec72`
- **Quote:** * unless WIREDPANDA_PERF_PROBE is set, since its run takes about 20 seconds; with it set, it is a smoke test on
- **Problem:** The figure is the gpu-canvas branch's run time, which the ledger contradicts on master:
  - P1.18 (line 42) says that on clocked_2000, the probe's default, "all 12 pass ... in 80 to 112 s, against about 20 s on the branch".
  - The 2026-10-24 log (line 193) says the same probe "passes its 12 checks (15 s)".
  - P1.40 then added run and runFitted (about 10 s native each on clocked_2000, per RENDERING_BASELINE.md).
  - Plan §4.3 still says "its 12 checks pass in about 20 s".
  The ledger's two figures disagree with each other, and none of the docs gives the current run.
- **Evidence:** `git show 01-characterization:Tests/Perf/TestPerfProbe.h` line 13. `git show 01-characterization:Tests/Perf/TestPerfProbe.cpp` line 46 makes clocked_2000 the default. Ledger lines 42 and 193. RENDERING_BASELINE.md: "clocked_2000 10.3 s / 5.5 s".
- **At the tip:** 05-semantics:Tests/Perf/TestPerfProbe.h:13 still says "about 20 seconds".
- **Fix:** Time the probe once on master's tip and state the one measured figure in the header, §4.3 and the ledger, or drop the duration from the comment. Settle the 80-112 s against 15 s contradiction in the ledger.
- **Verifier:** The doc inconsistencies are real, at the places cited:
  - TestPerfProbe.h:13 says "its run takes about 20 seconds".
  - Ledger P1.18 (line 42) says "all 12 pass on `clocked_2000` in 80 to 112 s, against about 20 s on the branch".
  - The 2026-10-24 log (line 193) says the probe "passes its 12 checks (15 s)" on relwithdebinfo at the tip.
  - d3491cfde added `run()` and `runFitted()` to the class. RENDERING_BASELINE.md gives their native runs on clocked_2000 as 10.3 s and 5.5 s, load included.

  The ledger's two figures disagree, perhaps by build type, which P1.18 does not state. The header's figure, however, is not clearly wrong: 15 s for the 12 checks plus roughly 16 s for the new phases is about 30 s, the same order as "about 20 seconds". The duration only gives the reason the class is skipped. The current figure needs a run: time `WIREDPANDA_PERF_PROBE=1 ./build-relwithdebinfo/test_wiredpanda TestPerfProbe`. Line 13 is unchanged at 05-semantics.
- **Corrected fix:** State the build type with each figure in the ledger: P1.18's 80-112 s against the log's 15 s on relwithdebinfo. In the header and §4.3, either drop the duration ("since its run takes tens of seconds") or replace it with one measured relwithdebinfo figure that includes run and runFitted.

### DOCS-10 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:79`, commit `09ead9b25`
- **Quote:** Two weaker points stay as they are: Build's one Windows ARM rerun (P1.31, read in Qt's source, not reproduced), and no test checks that the status bar reads `elementCount()` rather than walking the scene, which shows the same number.
- **Problem:** An unchecked claim exists only in the log's prose. The rules say "Nothing in prose only ... an unchecked claim written anywhere gets a ledger row". P1.2's done row claims "the status bar reads it", which no test checks. P1.2's tests compare elementCount() with a walk, never what SceneUiBinder displays. The first weak point has a row (P1.31); this one has none.
- **Evidence:** `git show e5098d65a -- Tests` adds TestScene::testElementCountAgreesAfterEveryMutation and testElementCountKeepsAForgottenElement; both compare scene counts only. `git grep -n elementCount 05-semantics -- Tests` finds no SceneUiBinder or status-bar check. The only reader is `01-characterization:App/UI/SceneUiBinder.cpp:59`.
- **At the tip:** No later test covers it.
- **Fix:** Give it a row: either a test that the status bar's text follows elementCount() (for example, a forgotten-id element still counted), or a recorded decision that it stays unchecked.
- **Verifier:** The quote at ledger line 79 is exact, and the decision to leave the point unchecked exists only in the log's prose with no row. That breaks PLAN_rules.md:67, "Nothing in prose only ... a user choice or an unchecked claim written anywhere gets a ledger row". The other weak point named in the same sentence does have a row (P1.31). However, P1.2's claim "the status bar reads it" is not unverified: 01-characterization:App/UI/SceneUiBinder.cpp:59 reads `scene->elementCount()` directly into the status text, which can be checked by reading. A new GUI test is not the proportionate fix.
- **Corrected fix:** Record the decision as a row, or in P1.2's notes: "the status bar's read of `elementCount()` (SceneUiBinder.cpp:59) is checked by reading, not by a test, at the user's 'yes' of 2026-10-22". A test is optional.

### HIST-8 (partly; low; doc; at the tip: live)

- **Where:** `Tests/README.md:308`, commit `d3491cfde`
- **Quote:** `Scripts/profile_probe.sh <phase|all|extents> [file.panda]` runs each phase under callgrind on the relwithdebinfo
- **Problem:** d3491cfde added the `run` and `runfit` phases, the `baseline` mode and two test slots, but did not update the probe's documentation, which 790c6ec72 had written. Tests/README.md still lists the phases without run and runfit and gives the usage as `<phase|all|extents> [file.panda]`, missing `baseline` and the `[tree]` argument. Plan §4.3 still says 'its 12 checks pass in about 20 s', though there are 14 after d3491cfde. TestPerfProbe.h still says 'its run takes about 20 seconds', while the ledger records 80 to 112 s for P1.18, and RENDERING_BASELINE.md records 10.3 s and 35 s native runs for a single run phase.
- **Evidence:** `git show --stat d3491cfde` changes only Scripts/profile_probe.sh and Tests/Perf/TestPerfProbe.{cpp,h}. The script's usage line at d3491cfde reads '<load|loadframes|...|run|runfit|extents|all|baseline> [file.panda] [tree]'. TestPerfProbe.h at 01-characterization declares 14 slots counting initTestCase. PLAN_01 line 283: 'with the variable set its 12 checks pass in about 20 s'.
- **At the tip:** README lines 307-314 and TestPerfProbe.h:13 are unchanged on 05-semantics.
- **Fix:** In d3491cfde, update Tests/README.md (phases, `baseline`, `[tree]`), plan §4.3's count, and the TestPerfProbe.h comment.
- **Verifier:** Confirmed: d3491cfde touches only Scripts/profile_probe.sh and Tests/Perf/TestPerfProbe.{cpp,h}. Tests/README.md:304-308 still lists phases without run and runfit, and gives the usage as '<phase|all|extents> [file.panda]'. The script's usage is '<load|...|run|runfit|extents|all|baseline> [file.panda] [tree]'. Both are unchanged at 05-semantics, lines 310 and 313. Overstated: PLAN_01 §4.3 line 283 ('in the default suite it took 16 to 22 s ...; with the variable set its 12 checks pass in about 20 s') describes the gpu-canvas branch's harness, as the next sentence ('What the branch learned') and ledger P1.18 ('against about 20 s on the branch') show. It is not a claim about plan 1's harness. TestPerfProbe.h:13 ('its run takes about 20 seconds') is wrong for plan 1, but 790c6ec72 introduced it (P1.18 recorded 80 to 112 s), not d3491cfde.
- **Corrected fix:** In d3491cfde, add run and runfit to the README's phase list and give the usage as `<phase|all|baseline|extents> [file.panda] [tree]`. In 790c6ec72, correct TestPerfProbe.h's 'about 20 seconds' to plan 1's measured time (80 to 112 s on clocked_2000). Leave the plan's §4.3 figures, which are the gpu-canvas branch's.

### HIST-11 (partly; low; design; at the tip: live)

- **Where:** `Tests/Integration/TestSceneSnapshot.cpp:533`, commit `a9812ce86`
- **Quote:** const QString golden = QString(QUOTE(CURRENTDIR)) + "/Integration/WireGeometry/" + QTest::currentDataTag();
- **Problem:** Tests/Integration/WireGeometry (84 goldens, a9812ce86) is the only per-file golden directory without a stale-golden test. If a fixture is renamed or removed, or an edit dropped from the row list, its .txt and .ports.txt goldens stay in the tree compared with nothing. Every other directory of goldens on the branch has such a test: SceneSnapshot, SnapPaths, PointerSnapshot, StackingSnapshot, WirePixelSnapshot, IcPreview and SimulationTraceSnapshot. testEveryGoldenHasACircuit() only scans sceneGoldensDir().
- **Evidence:** At 01-characterization, TestSceneSnapshot.cpp:454-476 testEveryGoldenHasACircuit() builds `QDir goldens(sceneGoldensDir())` and never reads WireGeometry/. The slots in TestSceneSnapshot.h are testWireGeometryAfterEdit_data/testWireGeometryAfterEdit, with no 'every golden has' counterpart, while testEverySnapPathGoldenHasAPath exists for SnapPaths.
- **At the tip:** 05-semantics has the same slot list in TestSceneSnapshot.h.
- **Fix:** Add testEveryWireGeometryGoldenHasARow, requiring each WireGeometry/<fixture>/<edit>[.ports].txt to match a fixture in Tests/Fixtures and an edit in the row list. Break it once with a stray golden.
- **Verifier:** The defect is real. testWireGeometryAfterEdit (TestSceneSnapshot.cpp:496-538) compares Integration/WireGeometry/<fixture>/<edit>[.ports].txt, 84 files. testEveryGoldenHasACircuit (:452-476) scans only sceneGoldensDir(), and no slot scans WireGeometry. 'The only per-file golden directory without one' is wrong, though. Tests/Integration/SavedPayload (411 files, from d3981002a) has none either: TestFiles.h declares only testFiles, testBackwardCompatibility and testSavedPayload with their _data slots. testSavedPayload compares goldenDir + row + '.payload' and never lists the directory. The same holds at 05-semantics.
- **Corrected fix:** Add a stale-golden test to each directory. For WireGeometry (in a9812ce86): every <fixture>/<edit>.txt and .ports.txt must match a Tests/Fixtures/*.panda and an edit in the row list. For SavedPayload (in d3981002a): every <group>/<file>.payload must match an input file of its group, and header.bin is allowed. Break each once with a stray golden.

### PERF-3 (partly; low; vacuous-check; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.cpp:380`
- **Quote:** QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep);
- **Problem:** The only check in run() and runFitted() (line 394) compares the probe's own counter with the product of its own constants: probe.now is changed only by phaseRun's `probe.now += kTickStep`. The check cannot fail for the defects the baseline's premise depends on: the simulation not reading the given time source, a clock not flipping at every 501 ms tick, or a clock's default frequency or edge condition changing. RENDERING_BASELINE.md and §4.7 rest on 'a 1 Hz clock flips at every tick, so every frame paints a changed circuit'. reportRun's status line is printed and never compared, and the script discards it. An even number of flips also leaves the clock at its starting level, so even the final state cannot tell 8 flips from 0. The ledger (P1.40) records breaking only TestSimulation's time-source test, not this check.
- **Evidence:** 01-characterization:Tests/Perf/TestPerfProbe.cpp:238-245 (phaseRun is the only writer of probe.now after construction), :378-381 and :392-395. Scripts/profile_probe.sh:110-124 keeps only the PASS line and 'Collected'. LEDGER P1.40: 'The time source shown to fail at each of its five reads ... (`testAGivenTimeSourceStepsTheClocks` ...)', with nothing on the probe's run checks.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Have phaseRun record each tick's clock level, or count Clock output changes in a small array the test reads afterwards; the cost is negligible next to a frame. For a circuit with a Clock, QCOMPARE the count of flips with kRunTicks, and break it once (for example with the time source not set) to show it fails.
- **Verifier:** The QCOMPARE at 01-characterization:Tests/Perf/TestPerfProbe.cpp:380 and :394 is tautological. probe.now is written only at construction and by phaseRun's `probe.now += kTickStep` over kRunTicks iterations (:238-245), so the check compares the loop with its own constants and cannot fail. The ledger records no break of it. The finding overstates what goes uncaught. The time source not being read, a change of the default 1 Hz, and the flip condition are pinned by TestSimulationUnit::testAGivenTimeSourceStepsTheClocks (01-characterization:Tests/Unit/Simulation/TestSimulation.cpp:349-394). That test expects flips at 501, 1001 and 1501 ms on a default Clock, and P1.40 records breaking it. What only the probe could check, and does not, is that its own fixtures' clocks flip at every 501 ms tick under startRun: the fixture's saved clock frequency, and that the simulation is started on the probe's time. Every frame painting a changed circuit rests on that. TestPerfProbe.cpp at 05-semantics differs only by renames and cachedCircuitBoundingRect.
- **Corrected fix:** Replace the tautological QCOMPARE with a real check. For example, have phaseRun count the ticks on which the fixture's Clock output changed (a small array the test reads afterwards). For a circuit with a Clock, QCOMPARE that count with kRunTicks. Break it once, for example by not calling setTimeSource or by stepping 499 ms, and record the break in the ledger. Otherwise drop the line, so the probe does not claim a check it lacks.

### PERF-7 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Perf/TestPerfProbe.cpp:102`
- **Quote:** /// Reads the circuit into the workspace and builds its simulation: what opening a file costs. The stream
  /// load never migrates the file on disk, which loading by file name does to an older format.
- **Problem:** The reason given for the stream load is false where the probe runs. test_wiredpanda's harness sets Application::migrationEnabled = false before any test, and WorkSpace::load(fileName) migrates only when `(version < FormatRev::current) && Application::migrationEnabled`. So loading by file name would not migrate either. Plan §4.3 repeats the claim ('the load reads a stream, since loading by file name migrates an older file on disk'). The real difference is that the stream overload skips setCurrentFile(), m_loadedVersion and the fileChanged signal that the application's open path pays, so 'what opening a file costs' is also overstated.
- **Evidence:** 01-characterization:Tests/Common/TestUtils.cpp sets `Application::migrationEnabled = false;  // Preserve backward-compatibility test files as-is` inside setupTestEnvironment(), which Tests/Runners/RunnerUtils.h:38 calls. 01-characterization:App/Scene/Workspace.cpp:473-523: load(fileName) calls setCurrentFile, then `bool needsMigration = (version < FormatRev::current) && Application::migrationEnabled;`, then load(stream...), then `emit fileChanged(m_fileInfo)`.
- **At the tip:** 05-semantics:Tests/Perf/TestPerfProbe.cpp:103 has the same comment, and TestUtils.cpp:107 still sets migrationEnabled = false.
- **Fix:** Either load by file name, which is the application's path and never migrates under the harness, or keep the stream load and state what it leaves out (setCurrentFile and fileChanged) instead of the migration reason. Correct §4.3 to match.
- **Verifier:** The quote at 01-characterization:Tests/Perf/TestPerfProbe.cpp:102-103 is exact. The harness sets `Application::migrationEnabled = false` in TestUtils::setupTestEnvironment() (Tests/Common/TestUtils.cpp:96), which runTestSuite calls first (Tests/Runners/RunnerUtils.h:38). WorkSpace::load(fileName) migrates only when `(version < FormatRev::current) && Application::migrationEnabled` (App/Scene/Workspace.cpp:497). So under test_wiredpanda, loading by file name would not migrate either. The comment and PLAN §4.3 line 293 give a reason that does not apply where the probe runs. The statement about load(fileName) is true of the application, so the comment is misleading rather than false. The 'what opening a file costs' point is minor: the stream overload skips file.exists, setCurrentFile, m_loadedVersion and the fileChanged emission, all cheap next to the load itself. The comment and TestUtils are unchanged at the tip.
- **Corrected fix:** Reword the comment and §4.3. Either load by file name (the application's path; the harness already disables migration), or keep the stream load and say it reads the circuit without the file bookkeeping (setCurrentFile, fileChanged) instead of citing migration.

### PERF-8 (partly; low; design; at the tip: live)

- **Where:** `.claude/RENDERING_BASELINE.md:10`
- **Quote:** | Plan | Commit | Qt | Compiler | clocked_2000 run | clocked_2000 runfit | combinational_1000 run | combinational_1000 runfit | ic_heavy run | ic_heavy runfit |
- **Problem:** The baseline compares callgrind instruction counts across plans taken weeks apart, but each row records only Qt and compiler. Other inputs also change the counted instructions: the glibc version (malloc and the IFUNC-selected string and memory routines), the valgrind version and the CPU features it reports (which choose glibc's and Qt's raster SIMD paths), and the installed fonts (the frames draw labels on the offscreen platform). The file itself attributes plan 3's 1.25% shift on combinational_1000 runfit entirely to glibc's allocator (`_int_malloc`, `unlink_chunk`), with no drawing code changed, but the table cannot show whether the machine's glibc, valgrind or fonts moved between rows.
- **Evidence:** 01-characterization:.claude/RENDERING_BASELINE.md:10-12 (columns Plan, Commit, Qt, Compiler only). 05-semantics:.claude/RENDERING_BASELINE.md, Plan 3 note: '1.25% more: all of it in glibc's allocator (`_int_malloc`, `unlink_chunk`), no drawing or element function differing above callgrind_annotate's threshold'. Scripts/profile_probe.sh does not print or record the environment.
- **At the tip:** Rows for plans 2 to 3 were added with the same columns.
- **Fix:** Have `profile_probe.sh baseline` print the environment (`valgrind --version`, `ldd --version | head -1`, the CPU model, `fc-match sans-serif`) and add those to each row, or record them once and add a column only when one changes.
- **Verifier:** The table at 01-characterization:.claude/RENDERING_BASELINE.md:10-12 records only Qt and compiler. The script records no environment: profile_probe.sh has no valgrind, glibc, CPU or font output. glibc, valgrind and installed fonts can change instruction counts between rows taken weeks apart, so this is a reasonable hardening. The cited evidence does not show the risk materialized. The plan 3 note attributes 1.25% to glibc's allocator functions (_int_malloc, unlink_chunk), which a different allocation sequence from code changes explains as well as a glibc upgrade. No row is shown to be skewed by an environment change. It is a gap that could mislead a future attribution, not a demonstrated error. At the tip, rows for plans 2 to 3 use the same columns.
- **Corrected fix:** Have `profile_probe.sh baseline` print the environment (valgrind --version, ldd --version | head -1, the CPU model, fc-match sans-serif). Record it once in the file's header, and add a note on any row taken after one of them changed.

### POINTER-2 (partly; low; design; at the tip: live)

- **Where:** `Tests/Integration/TestPointerSnapshot.cpp:797`, commit `e0cf4669f`
- **Quote:** QByteArray itemData;
      QDataStream stream(&itemData, QIODevice::WriteOnly);
      Serialization::writePandaHeader(stream);
      stream << pressPos << f.c.gate->pos();
      Serialization::serialize(f.scene->selectedItems(), stream, {.purpose = SerializationPurpose::InMemorySnapshot});
- **Problem:** Both clone-drop checks rebuild by hand what ClipboardManager::cloneDrag() writes (header, press position, centre of the selected elements, items) instead of taking the real drag's payload. These are TestPointerSnapshot::testCloneDropThroughSceneEvents and the SnapPaths 'clone-drop' row through dropClone() in TestSceneSnapshot.cpp:284-301. Nothing ties the two ends together. If cloneDrag() changed its stream (dropped the centre, or wrote positions in another order), handleCloneDrag() would misread every real Ctrl-drag while both goldens stayed green. Under offscreen the real payload is available: QDrag::exec() returns at once and the QDrag, with its QMimeData, outlives the event until deferred deletion.
- **Evidence:** 01-characterization:App/Scene/ClipboardManager.cpp:256-265 writes `stream << mousePos; serializeItems(...)`, and serializeItems (lines 281-293) writes the centroid of the selected elements' positions and then the items. SceneDropHandler::handleCloneDrag reads `stream >> offset; stream >> ctr;` then the items. The test's own stream (lines 797-803) and dropClone() (TestSceneSnapshot.cpp:286-301) copy that format by hand. Qt 6.9.3 qdnd.cpp:82-83 only deleteLater()s the QDrag, and qoffscreencommon.h:57 returns IgnoreAction without running a loop.
- **At the tip:** 05-semantics:Tests/Integration/TestPointerSnapshot.cpp:818-832 and TestSceneSnapshot.cpp:280-301 still build the payload by hand. ClipboardManager::cloneDrag() at the tip (lines 276-300) still writes the same stream.
- **Fix:** Start the drag for real with a Ctrl press through ScenePointer (offscreen, as CTest already runs this class). Take `findChildren<QDrag *>()` on the scene, copy `mimeData()->data(MimeType::CloneDrag)`, and send that payload as the enter, move and drop events, in both TestPointerSnapshot and the SnapPaths 'clone-drop' path. Hand-built mime data stays only where no QDrag can start.
- **Verifier:** The coupling gap is real. ClipboardManager.cpp:256-265 and 281-293 write header, mousePos, the centroid and the items. SceneDropHandler.cpp:100-110 reads offset, ctr and the items. TestPointerSnapshot.cpp:797-803 and dropClone() in TestSceneSnapshot.cpp:284-306 each rebuild that stream by hand, so a change to the writer alone would leave both goldens green. The same pattern already exists in master's TestScene::testDropEventHandlesCloneDragFormat and TestSceneDropHandler, which plan 1 did not introduce. The plan chose this approach on purpose (plan §3.4: 'exec() a test cannot drive'). The proposed fix, however, would start a real QDrag in TestSceneSnapshot's SnapPaths path. CTest pins offscreen only for TestPointerSnapshot (CMakeLists.txt:1111), so on CI's Windows jobs that would hang in startDoDragDrop, exactly as the P1.27 log (ledger line 105) records. The tip still builds both payloads by hand (TestPointerSnapshot.cpp:818-832, TestSceneSnapshot.cpp:280-305), and cloneDrag() at 05-semantics:ClipboardManager.cpp:276-300 writes the same stream.
- **Corrected fix:** Tie the hand-built payload to the writer in the one class that runs offscreen. In TestPointerSnapshot, start the real drag with a Ctrl press, take `findChildren<QDrag *>()` on the scene, and drop `mimeData()->data(MimeType::CloneDrag)` through enter/move/drop. Also QCOMPARE that payload byte for byte with what dropClone() builds for the same selection and press point (move dropClone into the shared test helpers). SnapPaths can then keep dropClone(), which the comparison now ties to cloneDrag(). The other option is to pin TestSceneSnapshot offscreen in CTest as well before it starts a real drag.

### POINTER-3 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_01_characterization.md:103`, commit `9bb21c92c`
- **Quote:** on `master` a wheel notch in at (120, 90) moves it from (-321, -232) to (-416, -317.6).
- **Problem:** The ledger quotes master's wheel-zoom drift with numbers its own golden contradicts. The view golden at the same commit records the notch at (120, 90) moving the cursor's scene point from (-266, 218) to (-416, 92). Plan §3.9 quotes a third pair: 'Measured: the scene point under the cursor moved from (-192, -142) to (-307.2, -227.2)'. The ledger numbers date from before the P1.27 fix, which made the view frameless at 800x600. The later log entry says only that the earlier 'hidden view resized to 800x600' was wrong; it does not correct the numbers.
- **Evidence:** `git show 01-characterization:Tests/Integration/GraphicsView/behaviours.txt` lines 32-33: `wheel in at 120,90 m11=1.2500 scroll=-640,25 ...` and `  cursor scene before -266.0000,218.0000 after -416.0000,92.0000`. PLAN_01_characterization.md:184 has the (-192, -142) figure. LEDGER line 105 corrects only the 800x600 claim of the earlier entry.
- **At the tip:** The 05-semantics ledger line 103 and plan line 184 keep these numbers. The tip's golden now records plan 2's fixed wheel (before -267,217 after -267.2,216.8), so only behaviours.txt at 01-characterization holds master's figures.
- **Fix:** Make the P1.12 log entry (and plan §3.9's 'Measured' sentence) quote master's numbers from the committed golden: (-266, 218) to (-416, 92) for the notch in at (120, 90) after the reset row. Or say the figures were taken on the old 624x464 viewport.
- **Verifier:** The ledger is stale; the plan is not. The ledger line 103 quote is exact and contradicts the committed golden: 01-characterization:Tests/Integration/GraphicsView/behaviours.txt:32-33 reads 'wheel in at 120,90 ... cursor scene before -266.0000,218.0000 after -416.0000,92.0000'. The golden has had only this one commit (9bb21c92c). Under the defect the drift is 0.6×(cursor − viewport centre). The ledger's drift (-95, -85.6) gives an offset y of -142.7, which is 90 − 232, the 464-high viewport. The golden's (-150, -126) gives -210, which is 90 − 300, the 800x600 viewport. So the ledger quotes the pre-P1.27 624x464 view, and the P1.27 entry (line 105) corrects only the zoom-to-selection sentence. Plan §3.9's 'Measured' sentence is a different matter. It gives a self-consistent measurement ((-192, -142) → (-307.2, -227.2) is exactly 1.6× the offset (-192, -142) on a 624x464 view centred at the origin). It does not claim to be the golden's row, so the golden does not contradict it; at most it leaves its setup unnamed. Both texts are unchanged at the tip (ledger line 103, plan line 184).
- **Corrected fix:** Correct the P1.12 log entry to the golden's master figures, (-266, 218) to (-416, 92) for the notch in at (120, 90) after the reset row, or note that its figures were taken on the earlier 624x464 viewport. The plan §3.9 sentence needs at most a note that it was measured on a 624x464 view centred at the origin.

### POINTER-4 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestStackingSnapshot.cpp:187`, commit `6c30770fc`
- **Quote:** /// Three labelled elements overlapping one another, bodies, ports and labels, each added above the last.
- **Problem:** Three overlapping elements get labels, but master's And and Or hide theirs, so only the Led's label is visible. The paint-versus-render checks (testOverlapPaintMatchesSceneRender, the rubber band, the routed wire) therefore test the stacking of one label, not 'bodies, ports and labels' of three elements. The helper's comment, commit 6c30770fc ('Three labelled elements overlap, bodies, ports and labels') and plan §3.8 ('three overlapping elements with their ports and labels') all overstate what is covered.
- **Evidence:** 01-characterization:Tests/Integration/StackingSnapshot/rubber_band.txt and undo_order.txt show `label of E1 z=0.0000 hidden` (And) and `label of E2 z=0.0000 hidden` (Or); only `label of E3 z=0.0000` (Led) is visible. paintInStackOrder() skips items that are not visible (TestStackingSnapshot.cpp:133).
- **At the tip:** 05-semantics:Tests/Integration/TestStackingSnapshot.cpp:187 keeps the comment, and the tip's rubber_band.txt still shows the And and Or labels hidden.
- **Fix:** Build the overlap from three types that show their label (for example Led, InputSwitch and a Display; plan 1's label golden lists the fourteen that do), so each label takes part in the render comparison. Otherwise, make the comment and plan §3.8 say that only the Led's label is shown.
- **Verifier:** The quote is exact at 01-characterization:Tests/Integration/TestStackingSnapshot.cpp:187. And and Or have no hasLabel in their metadata, so GraphicElement.cpp:65 `m_label->setVisible(metadata.hasLabel)` hides their labels, and setLabel() (line 477) does not show them. rubber_band.txt and undo_order.txt list 'label of E1/E2 ... hidden'. paintInStackOrder skips invisible items (line 133). So the pixel comparisons see only the Led's label, which belongs to the topmost element, and never a label stacked against another element's body. The comment and commit 6c30770fc ('Three labelled elements overlap, bodies, ports and labels') overstate that. Two parts of the finding are overstated. First, the text goldens still pin all three labels' places in the stack order, hidden flag included. Second, plan §3.8's 'A render of three overlapping elements with their ports and labels' describes the earlier branch's render as a reason pixels alone are not a stacking check, not this helper. Unchanged at the tip (05-semantics:TestStackingSnapshot.cpp:187; the tip's rubber_band.txt still shows E1 and E2 labels hidden). No ledger row records it.
- **Corrected fix:** Build the overlap from types whose label is visible (for example Led, InputSwitch and a Display from plan 1's label golden), with a lower element's label overlapping a higher element's body, so the render comparison covers label-versus-body stacking. Keep a morph target with a visible label in the undo test, then regenerate the three stacking goldens and break the order once. Otherwise, reword the helper's comment and the commit text to say only the top Led's label is shown.

### PROPS-2 (partly; low; vacuous-check; at the tip: live)

- **Where:** `Tests/Unit/Ui/TestLanguageManager.cpp:158`
- **Quote:** const QString catalog = QCoreApplication::applicationDirPath() + "/translatable_strings.ts";
      if (!QFile::exists(catalog)) {
          QSKIP("translatable_strings.ts is missing: build the translatable_strings_lupdate target first");
      }
- **Problem:** The strings golden reads whatever translatable_strings.ts is in the build directory. Nothing ties that file to the sources being tested. Locally, after a tr() string changes and only the test binary is rebuilt, the test compares the old extraction and passes. A .ts left in a build directory shared across branches is compared as if it were current. PLAN_rules lists this exact failure ('a translatable-strings golden compared with a stale extraction') among checks that passed while pinning nothing. The test also has no way to tell CI's one extraction job apart from any other: if that job ever ends up without the file, the test skips there too, the whole workflow stays green, and the golden pins nothing. CI is safe from staleness only because its build directory is fresh (build.yml caches ccache and Qt, not build-release).
- **Evidence:** Lines 156-161 at 01-characterization. CMakeLists.txt:472-482: the target is outside all and writes ${CMAKE_BINARY_DIR}/translatable_strings.ts. build.yml: the 'Extract translatable strings' step runs only for runner.os == 'Linux' && runner.arch == 'X64' && matrix.qt == '6.9.3' && matrix.cmake_args == '', and every other job skips. CLAUDE.md:135-137: 'a build that skips it compares a stale catalog and passes'. PLAN_rules.md:75. The test is unchanged at 05-semantics:Tests/Unit/Ui/TestLanguageManager.cpp:153-161.
- **Fix:** Fail rather than pass on a stale file: if the .ts is older than the test binary (QFileInfo::lastModified of the catalog against QCoreApplication::applicationFilePath()), fail with 'rebuild translatable_strings_lupdate'. Have the CI step export a variable (for example WIREDPANDA_REQUIRE_STRINGS_CATALOG=1) that turns the QSKIP into a QFAIL on that job.
- **Verifier:** The quote is exact (01-characterization:Tests/Unit/Ui/TestLanguageManager.cpp:158-161). The local staleness is a known, accepted part of the design, not an unrecorded defect. CLAUDE.md:135-137 states it ('a build that skips it compares a stale catalog and passes') along with its procedural guard (a change to tr() strings builds the target in the same commit). PLAN_01 §3.13 and its risk row at line 450 accept it. The proposed mtime fix is also wrong: test_wiredpanda is relinked after any C++ change, so its binary is newer than the .ts after almost every local rebuild. The golden would then fail on runs that touch no strings. The actionable part is CI. On the one job, a failed extraction step fails the job. But the job is chosen only by a hand-kept `if` that must match the matrix (build.yml:147, `matrix.qt == '6.9.3'`). If a matrix change stops that `if` matching, every job runs the test, every job skips it, and CI stays green with nothing pinned. Later Qt bumps did have to update that literal by hand: at 05-semantics:.github/workflows/build.yml:153 it reads `matrix.qt == '6.12.0'`. It still matches the matrix there (lines 56-60), so no skip has happened yet. The test is unchanged at 05-semantics:Tests/Unit/Ui/TestLanguageManager.cpp:153-161.
- **Corrected fix:** Keep the local QSKIP: the staleness is documented and the same-commit rule in CLAUDE.md is its guard. Have the CI extraction step export a variable, set in the same `if`-gated step through $GITHUB_ENV or in the Test step under the same condition. When that variable is set, the missing-file QSKIP becomes a QFAIL. Then the job that is meant to compare can never skip. Drop the mtime-against-binary comparison.

### PROPS-3 (partly; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_01_characterization.md:236`
- **Quote:** So the test skips until the target exists, and every check before a slice is finished, and CI, builds it before the suite.
- **Problem:** The plan's §3.13, its risk table ('Its own target, built before the suite by every check and by CI on one job'), the ledger's P1.17 row ('every check before a slice is finished builds it before the suite') and the test's comment ('the checks before a slice is finished and one CI job build it before the suite') all name a local suite run that builds the extraction as the guard against a stale catalog. ee4b01fd1, later on the same branch, rewrote PLAN_rules' 'Checked before it lands': locally a change is built only as far as its mutation runs need, and the whole suite is left to CI. So no local check builds the extraction any more, and CI's one job is the only guard. CLAUDE.md also names the file as `build/translatable_strings.ts`, but checks build relwithdebinfo (build-relwithdebinfo/) and CI builds release (build-release/); only the debug preset uses build/.
- **Evidence:** PLAN_01_characterization.md:236-237 and :450; LEDGER_01_characterization.md:40 (P1.17); Tests/Unit/Ui/TestLanguageManager.cpp:155-157; ee4b01fd1 diff to .claude/PLAN_rules.md (the new 'Checked before it lands' text, PLAN_rules.md:126 at 01-characterization); CMakePresets.json binaryDir 'build-release' and 'build-relwithdebinfo'; CLAUDE.md:135. All are unchanged at 05-semantics (PLAN_01 lines 237 and 450, LEDGER row 40, CLAUDE.md:150).
- **Fix:** Reword §3.13, the risk row, P1.17 and the test comment to say that CI's one Linux x86-64 Qt 6.9.3 job builds the extraction before the suite and that a local run must build the target first. In CLAUDE.md, name the file as `<preset build dir>/translatable_strings.ts`.
- **Verifier:** The quotes are exact. At 01-characterization, PLAN_01_characterization.md:236-237 and the risk row at :450 say every check before a slice is finished builds the extraction before the suite. So does the test comment at TestLanguageManager.cpp:155-157. ee4b01fd1 contradicts this. It is on the same branch (an ancestor of 01-characterization, after 00-plans) and rewrote PLAN_rules' 'Checked before it lands' (line 124 at 01-characterization, 126 at the tip): locally a change is built only as far as its mutation runs need, and the whole suite is left to CI. The plan's present-tense guard and the test comment are therefore stale, and CI's one job is the only automatic guard. Two parts are overstated. The ledger's P1.17 row (LEDGER:40) records what was done on 2026-10-23, when that rule was in force; it is history, and rewriting it would falsify the record. And `build/translatable_strings.ts` in CLAUDE.md:135 names the debug preset's directory (CMakePresets.json binaryDir 'build'), which is how CLAUDE.md names the build directory everywhere (`./build/test_wiredpanda`, 'Always build in build/'). That is a nit at most. At 05-semantics the stale wording remains: PLAN_01:236 and :450, the test comment at 153-157, and CLAUDE.md:150.
- **Corrected fix:** Reword PLAN_01 §3.13 (line 236), its risk row (line 450) and the TestLanguageManager comment to say what is still true. CI's one Linux x86-64 job builds the extraction before the suite. Locally, a change that adds or removes strings builds the target and updates the golden in the same commit. Leave the P1.17 ledger row as the historical record. The CLAUDE.md path needs no change, or at most 'the build directory's translatable_strings.ts'.

### SCENE-4 (refuted; low; bug; at the tip: n/a)

- **Where:** `Tests/Integration/TestSceneSnapshot.cpp:161`
- **Quote:** QString::number(endPort), TestUtils::snapshotPoint(connection->startPort()->scenePos()),
                            TestUtils::snapshotPoint(connection->endPort()->scenePos()));
- **Problem:** dumpWireGeometry() dereferences both of a wire's ports without a check. Yet wires are collected through ports, so a wire attached at one end only is reached, and wireEnd(), called on the lines just above, handles exactly that case: it returns -1 for a missing end. A fixture with a dangling wire (master allows them; P1.19 names a dangling-wire test in TestSimulation) would crash the whole test_wiredpanda process with a null dereference, losing every later row and class, instead of failing its row. dumpScene() handles the same case correctly.
- **Evidence:** git show 01-characterization:Tests/Integration/TestSceneSnapshot.cpp. Lines 78-85: wireEnd() says '... or -1 for a missing end' and checks `if (!port || !port->graphicElement())`. Lines 137-143: connections are gathered from each element's ports. Lines 148-149 call wireEnd(connection->startPort()) and wireEnd(connection->endPort()), then lines 161-162 dereference both unconditionally. Connection::startPort()/endPort() return raw pointers that may be null (Connection.cpp:98-99 falls back to m_startPos when m_startPort is null). At 05-semantics, TestSceneSnapshot.cpp:161-162 is unchanged.
- **At the tip:** 05-semantics: TestSceneSnapshot.cpp lines 161-162 still dereference startPort()/endPort() unguarded.
- **Fix:** Write a missing end as 'none', as wireEnd() writes -1, e.g. a lambda returning snapshotPoint(port->scenePos()) or "none" for a null port, so a dangling wire fails its golden rather than crashing.
- **Verifier:** The quoted lines are exact: dumpWireGeometry dereferences connection->startPort()/endPort() at lines 161-162 without a check. But no input this test reads can produce a one-ended wire. The dump runs only on the six Tests/Fixtures/*.panda files after the seven edits (move, rotate, flip, portcount, resize, rotate-body, flip-body). Loading goes through ConnectionSerializer::load (01-characterization:App/Wiring/ConnectionSerializer.cpp:70-91). That function returns before attaching anything if either port id is unknown, and otherwise calls setStartPort and setEndPort together with two non-null ports. So a loaded wire either has both ends or has no port at all, and a wire with no port is never reached, because the dump collects wires through ports. None of the seven edits detaches a wire: ChangePortSizeCommand is called with +1, and move, rotate and flip keep wires. The 'fixture with a dangling wire' scenario therefore cannot occur. The dangling-wire test in TestSimulation builds its wire in code, not from a fixture. wireEnd's -1 branch is defensive and is shared with dumpScene. At most this is a robustness nit, not a bug.

## Coverage

What each reviewer read and checked, in its own words.

### CI

Read the whole diff `git diff 00-plans 01-characterization -- .github MCP` (dependabot.yml, all 13 workflows, MCP/Client/pyproject.toml, requirements.in, requirements.txt, MCP/README.md), the full build.yml, coverage.yml, lint.yml, wasm.yml, fresh-deps.yml, sanitizers.yml triggers and the deploy.yml sentry-cli and appimagetool steps at 01-characterization. Also read every listed commit's message and diff (5d30f5b9d, add6e69a5, 756fd46b8, f9567546f, ce5346c99, 9ea3fcc7a, 2c79d9bbe, ad4f85a5d, 8651e562a, b9af5e0df, 919300571), ledger rows P1.24/P1.25/P1.30/P1.33-P1.42, and plan §4.6, §5 and P1.D7. Ran these checks:
  (1) Every pinned action SHA checked against GitHub's tag (`gh api repos/<o>/<r>/git/ref/tags/<tag>`, annotated tags dereferenced). All 14 actions match the release named in their comments and are consistent across workflows, including the three comments f9567546f corrected (checkout v7.0.1 = 3d3c42e5, setup-node v7.1.0 = 949feb24, ccache-action v1.2.24 = f09c25b4).
  (2) The lock's closure checked against PyPI requires_dist for every pinned version. It is complete for Python 3.14 with the universal markers, and also installs on 3.12. Every compiled package has cp314 wheels for win_arm64, win_amd64, macOS arm64, linux aarch64 and x86_64. No hash mode is used.
  (3) Dependabot's uv compile updater (dependabot-core uv/.../compile_file_updater.rb) reruns `--universal` and `--python-version` from the lock's header, so the lock is covered. deptry 0.25.1 has `requirements_files`.
  (4) install-qt-action a9c63c7's action.yml and main.ts: `setup-python` input and the ">=3.14" notice exist, and aqtinstall is installed with a plain pip install into the active Python. py7zr 1.1.0 and aqtinstall 3.3.0 do not conflict with the lock.
  (5) Release asset digests: sentry-cli 3.8.2 Windows and Darwin match. appimagetool build 951 now returns 404.
  (6) The emsdk tag 3.1.70 exists. aqtinstall is pinned at 11 of 11 installs. QT_FORCE_STDERR_LOGGING: 6 settings removed, none left, and it is set before the Application in runTestSuite. The Python version is 3.14 everywhere it is set (setup-python ×4, the lock header, the README command). The LF fix covers every text-mode write in Scripts.
  Not checked: the appimagetool 951 aarch64 and x86_64 digests (the files are gone), the symbolic fork commit c471d866d (left alone on purpose), and whether GitHub rejects or ignores a `reviewers` key. No workflow was run.

### SCENE

Read at 01-characterization: Tests/Common/Goldens.h/.cpp, Tests/Integration/TestSceneSnapshot.cpp/.h (scene snapshot, wire geometry, stale-golden test; snap paths and property kinds skimmed only), TestPortLayoutSnapshot.cpp, TestLabelSnapshot.cpp/.h, the TestFiles diff (testSavedPayload), Tests/Unit/Core/TestGoldens.cpp. Read PLAN_01 in full, the LEDGER_01 rows and the log through line 123, plus specific log lines (87, 92, 97, 206). Read P9.30 in LEDGER_09.

  Checked the case lists against master's code at 01-characterization:
  - ElementType enum (34 keys, 31 dumped) and every registerCreator.
  - min/max port constraints, hasLabel and rotatesGraphic for every GraphicElements/*.cpp.
  - The Mux and Demux size options in ElementEditor.cpp:406-445.
  - Label placement: GraphicElement::setLabelAnchor and updateLabelOrientation, the anchors set in AudioOutputElement, Node, TruthTable and ICLoader. They are fixed points, not text widths.
  - The boundingRect overrides (Text, IC, Mux).
  - Connection::updatePath: the renderingEnabled gate is the only one in App/, and paths are in scene coordinates.
  - WorkSpace::load(QString) against the stream overload (setCurrentFile is equivalent to passing contextDir), and WorkSpace::save(QString) against save(QDataStream).
  - readPayload, and the blob registry, which is a QMap.

  Counted golden contents:
  - Port layout: 152 headers, 151 of them element configurations, plus the IC; 13 "oriented first:" blocks.
  - Labels: 14 labelled types, 17 without a label, 1 that differs when oriented first.
  - WireGeometry: 84 files over 6 fixtures; the edit targets match the ledger.
  - SavedPayload: 410 files plus header.bin, and every .panda in the repository is covered.

  Scanned the payload goldens for local paths and theme strings: only the LED colours named in the ledger turned up. Checked the four-place registration and the CTest labels of TestGoldens, TestSceneSnapshot, TestPortLayoutSnapshot, TestLabelSnapshot and TestFiles; all are fine. Checked .gitattributes eol=lf for the text goldens; DPR and font independence of pictures and labels (no QFontMetrics or devicePixelRatio in App/Element); and number formatting (4 decimals, negative zero, exact 90-degree rotations). Checked the test comments for history or defect IDs; there are none. Checked every ledger hash for being on the branch.

  Not checked:
  - No build or run (static only).
  - SnapPaths and property-kinds rows (other units).
  - Whether QtTest runs a data function with zero rows once, which only a run would settle.
  - The perf-fixture generator.

### SIM

Read at 01-characterization, in full: Tests/Integration/TestSimulationTraceSnapshot.{h,cpp}, Tests/Integration/TestIcPreviewSnapshot.cpp, Tests/Unit/Common/TestPortReaders.cpp, and the helpers they call in Tests/Common/Goldens.cpp (loadCircuit, applyPortCounts, elementsById, dumpedTypes/leftOutOfDumps, compareWithGolden). Read the 00-plans..01 diffs of Tests/Common/TestUtils.{h,cpp} (readers, Bits), Tests/Integration/TestSimulation.cpp, Tests/Unit/Simulation/TestSimulation.{h,cpp} (testAGivenTimeSourceStepsTheClocks), TestClocksAdvanced, TestDanglingPointer, TestIc, TestICInline, TestLogicGates, TestSequentialLogic, TestSequential, TestLevel5ClockGatedDecoder, CpuTestUtils.h, and TestCommands (5a1bbe6c2), plus 42ba37c9b (TestICRegistry) and 974dadd04 (time source). Traced the master code those rely on: Simulation::update/start/stop/initialize/isRunning and m_now, Clock::updateClock/resetClock/setFrequency, ICRenderer's preview render (background fill, source rect), GraphicElementInput/InputRotary::setOn, TruthTable key size, Demux sizes, ElementType enum vs dumpedTypes. Checked registration of TestSimulationTraceSnapshot, TestIcPreviewSnapshot and TestPortReaders in all four places with labels, .gitattributes (eol=lf), unity-batch names. Sampled goldens with scripts: all 81 circuit traces (inputs/observed, distinct steps, most-common-step share), every run in elements.txt (distinct values per run), and all 73 IcPreview goldens (pin kinds, Clock pins, null previews, no 'matches' rows). Plan §3.5, §3.10, §4.4, §4.5, §4.7 and ledger rows P1.13/13a/13b, P1.14, P1.19, P1.20, P1.31, P1.40 compared with the code and commit messages; each finding re-checked at 05-semantics. Not checked: anything only a run could settle (no builds or tests were run); the perf probe (d3491cfde) beyond its time source; whether the 'Rx with no Tx reads Unknown' change is a defect in master or a wrong test, which is a semantics decision; the binary .panda files' clock frequencies (compressed).

### APP

I read the whole diff `git diff 00-plans 01-characterization -- App Scripts CMakeLists.txt` and the new Scripts/profile_probe.sh. Everything below is from reading at 01-characterization; nothing was built or run.

  **Element count (e5098d65a)**
  - Read Scene::addItem, removeItem and unsortedElements, all of SceneItemRegistry, ItemWithId and its destructor, sortByTopology (it keeps the size, so the status bar shows the same number as before), and SceneUiBinder's connections.
  - Traced every addItem/removeItem caller in App and MCP: the Commands.cpp helpers, MorphCommand, split-wire, ConnectionManager, Workspace, and ICRenderer's temporary QGraphicsScene (fed only freshly loaded items).
  - Grepped for anything that adds or removes items around the registry: QGraphicsScene::addItem/removeItem, scene()->removeItem, setParentItem (only the element label uses it) and clear() (no callers). Found none.
  - Checked the itemChange overrides for element walks during add or remove (none), the element and wire destructors (none touch the scene), forgetItemId's callers (tests only), and ~Scene member order against item teardown.
  - Result: the count stays right through add, delete, undo, redo, paste, morph, IC load and destruction, and the plan's "refactor keeps behaviour" claim holds.
  - The new tests leave out morph, split-wire and IC inline, but the debug-build assertion covers those paths, and CI's asan/ubsan presets build Debug, so the assertion runs there. I did not report it.

  **Time source (974dadd04)**
  - Grepped App and MCP for steady_clock, QElapsedTimer and the clock-reset functions. All five simulation clock reads (update, stop, both branches of start, initialize) now go through m_now, and every resetClock/shiftClock/updateClock caller is in Simulation.
  - No caller restores the default source, but each Simulation belongs to one workspace, so nothing needs to.
  - Read TestSimulation's new test and how TestPerfProbe uses the source. Nothing in WorkSpace or Scene teardown calls stop(), so the captured local time is never read after it goes away.

  **Volume (fbbd9ede4)**
  - Checked the slider write and read-back, SelectionCapabilities' qFuzzyCompare, and the setEnabled(false) guard around applyCapabilitiesToUi.
  - MCP reports the raw float, so the UI and MCP show nothing contradictory.

  **Scripts (8651e562a)**
  - All text-mode writes in Scripts/*.py now pass newline="\n"; the remaining write in fix_style.py is binary.
  - Path.write_text(newline=) needs Python 3.10, but fix_style.py already needs 3.10 (`str | None` in a field annotation), so I did not report it.

  **CMakeLists**
  - Checked the deferred lupdate target against update_translations' options, the add_test lines, label lists and ALL_TESTS entries for all 11 new classes, the runner and CMakeSources registrations, the RESOURCE_LOCK and ENVIRONMENT overlaps, and build.yml's extraction step.

  **profile_probe.sh**
  - Checked the phase table against TestPerfProbe's functions, the toggle-collect patterns, the binary directory against CMakePresets, the .gitignore entry for profiling-out, and the 501 ms × 8-tick constants against the rendering baseline record.

  **Not settled by static reading:** whether i386's -Wuseless-cast fires on `static_cast<int>(scene->elementCount())`. The same pattern already sat on the next line, and the ledger records CI green.

### INFRA

Read in full at 01-characterization: Tests/Common/Goldens.{h,cpp}, Tests/Unit/Core/TestGoldens.{h,cpp}, Tests/Unit/Common/TestPortReaders.{h,cpp}, and the 00-plans..01-characterization diff of Tests/Common/TestUtils.{h,cpp}, CMakeSources.cmake, CMakeLists.txt (add_test, labels, ALL_TESTS/GUI_TESTS, the ENVIRONMENT/RESOURCE_LOCK lines) and Tests/Runners/TestWiredpanda.cpp. I also read Tests/Runners/RunnerUtils.h (where setupTestEnvironment is called) and commit b9af5e0df (QT_FORCE_STDERR_LOGGING, checked against Qt 6.9.3's qlogging.cpp, which caches the variable on first use; it is set before Application, so that is fine).

  Registration: I cross-checked all 11 new classes (8 *Snapshot classes, TestPerfProbe, TestPortReaders, TestGoldens) with a script. Each is in CMakeSources (sorted), in the runner's include list and registry, in add_test, in a label list (integration, perf or unit) and in ALL_TESTS. The runner's class set equals the add_test set, and no test is in both ALL_TESTS and GUI_TESTS.

  Golden framework:
  - Regeneration happens only when GENERATE_EXPECTED_SNAPSHOTS is set, and nothing in CI, the presets or the scripts sets it.
  - A missing golden fails in all three forms (text, bytes, image).
  - Line endings: .gitattributes sets eol=lf, and all 410 .payload files are detected as binary.
  - QTest with zero data rows aborts at QFETCH (Qt source checked), so it is never a silent pass.
  - I checked that no anonymous-namespace name in the new files collides with another test file's (unity builds).

  Commit 0341f5bde: I read the full 6,946-line diff. I scripted checks for removed assertions, two-status comparisons, QVERIFY applied to a Status (static_cast<bool> would let Unknown pass), static_cast reads of a status, and weakened inequalities. Every converted assertion is equivalent or stricter, apart from the eight expectation changes the commit message names. Then I searched the whole Tests tree at 01-characterization for reads that turn a status into a bool. Only TestElementLogic:687 is left (finding INFRA-1). The other hits are guarded, drive an input, or count.

  Not checked: nothing was built or run. The goldens' contents and the per-suite dump logic belong to other units.

### POINTER

I read these in full at 01-characterization: Tests/Integration/TestPointerSnapshot.{h,cpp}, TestStackingSnapshot.cpp and TestWirePixelSnapshot.cpp, plus the snapping-path part of TestSceneSnapshot.cpp (snapPathsSetup/Dump/Apply, dropFromPalette, dropClone, testSnapPathsMatchGolden). I also read the TestGraphicsView and TestScene diffs against 00-plans, and in Tests/Common/Goldens.{h,cpp} the ScenePointer, ScopedRendering and the pixel-tolerance helpers.

  To check what the tests assume, I traced master's code at 01-characterization: Scene::eventFilter, itemAt, portAt, contextMenu, drawBackground, resizeScene and updateTheme; SceneInteraction press, move and release; ClipboardManager cloneDrag, serializeItems, copy and cut; SceneDropHandler handleCloneDrag and addFromMimeData; GraphicsView wheelEvent and zoomToFit; VisibilityManager; and the wire antialiasing switch and lock check in Connection and Clock. I also read Qt 6.9.3's source for QGraphicsScenePrivate::sendMouseEvent and mousePressEventHandler, QGraphicsItem's press and release handlers, QOffscreenDrag (it returns IgnoreAction at once), QDragManager::drag (the QDrag is deleteLater'd) and QCocoaDrag::drag.

  Goldens sampled: the pointer goldens (hit grids for simple_and, chain_a, parent_inline_ic and overlap, parsed per section to confirm the shown, gates-hidden and wires-hidden grids differ; error_wire's two statuses differ), the stacking goldens (rubber_band, wire_routing, undo_order), the SnapPaths goldens (paste, drag, clone-drop, split, mcp-create, mcp-instantiate-ic, nudge-right, drop) and GraphicsView/behaviours.txt.

  Registration checked: CMakeSources, the runner, add_test plus labels, ALL_TESTS, the clipboard RESOURCE_LOCK and the offscreen ENVIRONMENT, which no GUI_TESTS ENVIRONMENT overrides.

  Docs checked against the code: plan §3.4, §3.7, §3.8 and §3.9; the ledger rows P1.9, P1.10, P1.11, P1.12, P1.21 and P1.22 with their log entries; and the commit messages of e0cf4669f, 6c30770fc, 130ea7e50 and 9bb21c92c. Each finding was checked at 05-semantics.

  Not settled (only a run would settle them):
  - I could not explain from Qt's source alone why testShiftClickToggles ends with the Led selected. SceneInteraction toggles it on the press, and Qt's QGraphicsItem::mouseReleaseEvent toggles it again on a release that did not move. The ledger records the suite as green on CI, so I report nothing. The run that settles it is `./build/test_wiredpanda TestPointerSnapshot testShiftClickToggles`.
  - Font independence of the view golden's scroll rows rests on CI having passed on four platforms. An empty QGraphicsSimpleTextItem label appears to have an empty bounding rect.

  No defects found in: the hit-grid harness (its sampling, rendering on for wires, the gates-hidden and wires-hidden grids), the selection dumps (sorted tokens, never hash order), stacking order (Qt's insertion order), the wire-pixel goldens (no text, Light theme, antialiasing asserted, clock locked, tolerance 3 backed by CI), or the snapping-path dumps (added elements named "new" and sorted, independent of the hash seed).

### PROPS

Read at 01-characterization: the in-scope commits 44aafd9ce, 99892d3c8, 5cb743366, fbbd9ede4, 5a1bbe6c2, and 0341f5bde's hunks in TestMainWindowGui, TestArduino and TestSystemVerilogExport. Also read the full diffs of TestElementEditor (testWritesMatchGolden, testVolumeShownAsNearestPercent), TestElementHandler::testResponsesMatchGolden, TestSceneSnapshot::testPropertyKindsMatchGolden, the Arduino and SystemVerilog translated-codegen tests with TagEveryStringTranslator, TestLanguageManager::testTranslatableStringsMatchGolden, the CMake translatable_strings_lupdate target, the build.yml extraction step and matrix, and the TestCommands fast-path tests.

  Goldens: read types.txt (31 rows) and writes.txt (59 rows) in full. Sampled mcp_responses.txt (403 rows; set_element_properties for every type, plus the Led, Text, Clock, AudioBox, Buzzer, Display7 and Node rows). Diffed all 16 Translated goldens with a script: every translated line equals its English line once the tag and English's leading underscore are removed, which matches the commit's claim.

  Checked against master's code: the editableProperties() order, ElementEditor::applyProperty and its widget connections, the MCP ElementHandler (create, set_element_properties, set_input_value, get_output_value), Led::updatePortsProperties (hasColors only at input size 1), IC's ElementInfo (it has a creator and a label), dumpedTypes()/leftOutOfDumps, Simulation::initialize/restart, Clock::updateClock/resetClock (the TestCommands fast-path tests can fail: initialize resets every clock HIGH and a locked clock ignores wall time), compareWithGolden/readGolden, and .gitattributes (eol=lf).

  Things checked and found sound: the type list (31 = 34 enum keys minus IC, JKLatch and Unknown; IC is left out on purpose and the editor's non-descriptor fields have their own unit tests, so neither is reported); the counts (13 calls x 31 = 403); the id-1 assertion; the translator is installed and removed around generation, and the English goldens generated after a removal are untagged, so nothing is cached; the CI extraction runs on exactly one matrix job; the test binary sits in CMAKE_BINARY_DIR, where the .ts is written; no qsizetype, -Wshadow or unity-name problems in the added code; the ledger has rows for every in-scope commit; no golden reads anything font-, DPR- or hash-order-dependent apart from the masked Text size.

  Not checked (static review only): the exact Status the embedded-IC GUI test reads, and whether the 'gpu-canvas equality' claims in the commit messages hold.

### DOCS

I read the whole of PLAN_01_characterization.md and LEDGER_01_characterization.md at 01-characterization, PLAN_rules.md (lines 25 to 150), and the 00-plans..01-characterization diffs of CLAUDE.md, PLAN_rules.md, PLAN_02, PLAN_04, LEDGER_02/04/09 and RENDERING_BASELINE.md.

  **Ledger hashes:** I extracted all 57 hashes the ledger cites and checked each with `git cat-file`, `git merge-base --is-ancestor <h> 01-characterization` and its subject. Five are not on the branch:
  - 8c22fb5bf: the user's fix branch, as the ledger says.
  - c471d866d: an external crate commit.
  - 26e08f319 and 1819e7bb5: CI-run commits, unreachable from any ref.
  - a889067e6: an old copy that the restack should have re-mapped (DOCS-3).

  All hashes cited in commit messages are on the branch.

  **Commits per row:** all 34 commits that change code are in some row's Commits column. Six docs commits are in none (DOCS-2).

  **Recounts:**
  - Test classes: the add_test count at every code commit matches the ledger's suite sizes (216 to 227).
  - Four-place registration: checked for all 11 new test classes.
  - Golden file counts all match: SceneSnapshot 104, SavedPayload 410 + header, WireGeometry 84, traces 82, IcPreview 73 + PNG with two null, WirePixel 16 PNG, Stacking 27 + 3, SnapPaths 25 (18 + 7), Translated 16, strings 618, Properties 31/59/403 (13 calls of 11 commands per type), labels 14 labelled + IC and 17 label-less, port layout 152 headers with 13 oriented-first differences, view golden with 4 wheel rows (8 lines), 11 aqtinstall pins.
  - Golden sizes: four of the log's figures do not match the files (DOCS-9).
  - Plan §4.4's counts of test-reader calls on master: 592 inputStatus and 90 readMultiBitOutput calls, close to its figures.
  - The ICLoader.cpp:27 comparePorts reference is correct.
  - Scene's ascending items() order is confirmed by a P2.32 note.
  - CLAUDE.md's new claims are true of the branch: the no-unity/PCH Build job, the Sanitizers presets and paths-ignore, fix_style.py's passes and its missing --help, and the i386 qsizetype note.
  - P1.41 removes six workflow settings, and no workflow still sets the variable.
  - P1.42's three scripts write with newline="\n", and no other Python script writes in text mode.

  **Status at tip:** LEDGER_01 and PLAN_01 are unchanged from 01-characterization to 05-semantics. Only ae9d94050 later changed PLAN_rules to require code commits alone in rows.

  **Not checked:** I did not verify numbers that need a run: break results, callgrind counts, timings, and P4's 4,271/4,504 off-grid and 0/85 reorder counts. The goldens were sampled, not fully read. Plan §3.9's measured wheel-zoom coordinates are not in the golden and were not reconciled.

### PERF

Read at 01-characterization: Tests/Perf/TestPerfProbe.{h,cpp} (all), Scripts/profile_probe.sh (all), Tests/Fixtures/Perf/generate_perf_fixtures.py (all), .claude/RENDERING_BASELINE.md, PLAN_01 §4.2/4.3/4.7, the ledger rows P1.3/P1.18/P1.23/P1.25/P1.29/P1.40 and log, and the full diffs of 790c6ec72, d3491cfde, 974dadd04, 69268a97a and c1098e073 (registration in CMakeSources/CMakeLists/TestWiredpanda/ALL_TESTS, the README, PLAN_rules, the TestSimulation time-source test). I traced the code paths the probe relies on: Simulation::update/start/stop/initialize and the time source, Clock::updateClock/resetClock/shiftClock, WorkSpace::load (stream and file-name overloads), Scene's wire-AA budget, GraphicsView::paintEvent and resizeScene, TestUtils::setupTestEnvironment. I also read Qt 6.9.3's qgraphicsscene.cpp (_q_polishItems, drawItems, removeItemHelper), qgraphicsscenebsptreeindex.cpp (addItem/removeItem/estimateItems/_q_updateIndex/items()), qwidget.cpp show_sys and qhash.cpp's QT_HASH_SEED. I decompressed the four committed perf fixtures: element counts, wire counts and labels match the generator's docstring, and ic_heavy names its IC by the relative path "perf_ic_4gate.panda". Every position in the generator is on the 8 px grid. pylint with the repo's .pylintrc scores the generator 10/10, and shellcheck reports nothing on the script. I reproduced the script's relative-tree bug with a fake valgrind and a fake binary in scratch. Not done: no build or callgrind run, so the share of the one-time polish and BSP indexing in each counted phase (PERF-1) is not measured, and I could not regenerate the fixtures to compare their bytes. Every finding was checked at 05-semantics. Between 01-characterization and 05-semantics the probe changed only in renames and in using cachedCircuitBoundingRect, and the script and generator did not change.

### HIST

I read all 52 commits in 00-plans..01-characterization. For each one I read the message and `git show --stat`/`--name-status`, and I read the diffs of every CI, App, script and harness change in full: 5d30f5b9d, 42ba37c9b, fbbd9ede4, add6e69a5, 756fd46b8, ce5346c99, 9ea3fcc7a, 2c79d9bbe, ad4f85a5d, e5098d65a, 5a1bbe6c2, 974dadd04, d3491cfde, b9af5e0df, 8651e562a, 5cb743366, the CMake/runner hunks of every test commit, and the ledger hunks of 2e15b068c, 974dadd04, c1098e073 and f8a0015bc.

  Checks I scripted:
  - Every new test class (TestGoldens, TestSceneSnapshot, TestPortLayoutSnapshot, TestLabelSnapshot, TestPointerSnapshot, TestStackingSnapshot, TestWirePixelSnapshot, TestSimulationTraceSnapshot, TestIcPreviewSnapshot, TestPerfProbe, TestPortReaders) is registered in all four places within its own commit, with a label.
  - Every `TestUtils::`/`SnapshotAccess::` name and every `#include "..."` a commit adds already exists in that commit's tree (scratch uses.py and incl.py found nothing missing).
  - Every file path a commit's tests reference exists at that commit.
  - Each commit adds the goldens it compares (golden counts match the messages: 104, 84, 410+header, 30, 16, 25+1, 82, 73+png, 3, 16, 1), and no golden is touched by two commits.
  - Every hash cited in the plan 1 ledger and in commit messages resolves, and every branch commit appears in a Commits column (five do not).
  - Plan IDs that commits cite have rows at that commit.
  - Added comments contain no history or plan IDs (I grepped for P#.#, "plan N", "master", gpu-canvas).
  - LEDGER_01 and PLAN_01 are unchanged on 05-semantics. I checked each finding's status at the tip with `git grep`/`git log -S` on 05-semantics.

  Not done: I sampled goldens only by name and count, not content. Per the constraints I ran no builds or tests, so these stay unverified: unity-batch collisions (CI's matrix covers them), whether d3491cfde's run phases really flip the clock on every tick, and a possible teardown read through TestSimulation's time-source lambda after `now` goes out of scope (I could not confirm it statically, so it is not reported).

## Dispositions

The user's scope was "All live", as for review 00: the 64 live findings (45 confirmed, 19 partly) are fixed where a fix is
possible, and recorded where it is not. SCENE-4 is refuted and unchanged. The totals: 48 fixed, 10 partly fixed, 5 open,
1 decided (CI-5), 1 refuted.

The fixes are seven new commits on `01-characterization`, one per unit, placed after the branch's last commit and not
folded into the commits they correct. A fold would rewrite 01 and every hash above it, and the two message rewords and
the two hunk moves below already need such a rewrite, which is not done here.

| Commit | Units |
|---|---|
| `ef0b5c531` | PERF-1, PERF-3, PERF-7 (comment), HIST-9, DOCS-11, APP-3 |
| `7f33728a8` | PERF-2, PERF-8 (script) |
| `cfca6f43c` | INFRA-1, POINTER-1, POINTER-2 (partly), SCENE-2, SCENE-3, SCENE-5, HIST-7, HIST-10, HIST-11, INFRA-2, INFRA-3, SIM-4, POINTER-4 (comment) |
| `4befcbf3e` | SIM-1, SIM-2 (goldens regenerated) |
| `02d915d95` | PROPS-1, PROPS-2 |
| `0ca3f68a4` | CI-1, CI-4, INFRA-4, PROPS-3 (CLAUDE.md), PERF-4, DOCS-12, HIST-8 (README), APP-2 |
| `32ecffdf1` | PERF-6, PERF-8 (rows), PERF-1 (baseline retaken) |
| `593ef5334` | DOCS-1, DOCS-2, DOCS-3, DOCS-4, DOCS-5, DOCS-6, DOCS-7, DOCS-9, DOCS-10, DOCS-13, HIST-1, HIST-4, HIST-5, HIST-6, HIST-8, CI-2, CI-3, PERF-5, PERF-7 (§4.3), POINTER-3, POINTER-4 (§3.8), PROPS-3 (§3.13), SCENE-1, SCENE-6, SCENE-7, SIM-3, APP-1 |

Per finding:

| ID | Disposition | Where, or why not |
|---|---|---|
| CI-1 | Fixed | `0ca3f68a4`; both digests checked against the downloaded binaries |
| CI-2 | Fixed | `593ef5334` (P1.25 and P1.40 Commits columns) |
| CI-3 | Fixed | `593ef5334` (§4.6, §5 rows, P1.D7) |
| CI-4 | Fixed | `0ca3f68a4` |
| CI-5 | Decided | Accepted in P1.36 (`593ef5334`): the residual float is recorded, not pinned. A judgment call; pinning is the other option |
| DOCS-1 | Fixed | `593ef5334` |
| DOCS-2 | Partly | `593ef5334` names the commits; the dated log line for the 2026-11-01 rule change is not added |
| DOCS-3 | Fixed | `593ef5334` |
| DOCS-4 | Partly | The tip ledger cites `26e08f319`; the hunk still sits in `974dadd04` (HIST-3) |
| DOCS-5 | Fixed | `593ef5334` (§3.7 bound 3; §8 closed) |
| DOCS-6 | Fixed | `593ef5334` |
| DOCS-7 | Fixed | `593ef5334` |
| DOCS-8 | Partly | `ef0b5c531` drops the figure from the header; plan §4.3 and the ledger's 80–112 s against 15 s are not settled |
| DOCS-9 | Fixed | `593ef5334` (the four sizes restated in bytes or KiB) |
| DOCS-10 | Partly | Row P1.47 in `593ef5334`; no test that the status bar follows the count |
| DOCS-11 | Fixed | `ef0b5c531` |
| DOCS-12 | Fixed | `0ca3f68a4` |
| DOCS-13 | Fixed | Row P1.46 in `593ef5334`; the CI run for the commits is still to be recorded |
| HIST-1 | Fixed | `593ef5334` |
| HIST-2 | Open | Rewording `5cb743366`'s message rewrites 01 and every later hash |
| HIST-3 | Open | The two remap hunks in `2e15b068c` and `974dadd04` need the same rewrite. The tip ledger is correct |
| HIST-4 | Partly | The log's citation is remapped (`593ef5334`); earlier citations such as `0672a0937` in P1.25 remain (a rewrite) |
| HIST-5 | Partly | The intro and P1.D4 name the time source (`593ef5334`); the editor's rounding in `fbbd9ede4` is not named |
| HIST-6 | Partly | Row P1.46 in `593ef5334`; no dated P1.40 log line |
| HIST-7 | Fixed | `cfca6f43c` |
| HIST-8 | Fixed | `0ca3f68a4` (README), `593ef5334` (§4.3), `ef0b5c531` (header) |
| HIST-9 | Fixed | `ef0b5c531`; shown to fail with `setTimeSource` removed from `startRun` |
| HIST-10 | Fixed | `cfca6f43c` |
| HIST-11 | Fixed | `cfca6f43c`; shown to fail with a stray golden |
| INFRA-1 | Fixed | `cfca6f43c` |
| INFRA-2 | Fixed | `cfca6f43c`; shown to fail with a stray `.payload` |
| INFRA-3 | Fixed | `cfca6f43c` |
| INFRA-4 | Fixed | `0ca3f68a4` |
| PERF-1 | Fixed | `ef0b5c531` (warm-up); `32ecffdf1` (baseline retaken) |
| PERF-2 | Fixed | `7f33728a8` |
| PERF-3 | Fixed | `ef0b5c531`; shown to fail with `setTimeSource` removed |
| PERF-4 | Fixed | `0ca3f68a4` |
| PERF-5 | Fixed | `593ef5334` |
| PERF-6 | Fixed | `32ecffdf1` |
| PERF-7 | Fixed | `ef0b5c531` (comment), `593ef5334` (§4.3) |
| PERF-8 | Fixed | `7f33728a8` (script prints the environment), `32ecffdf1` (rows) |
| PERF-9 | Open | As HIST-3 |
| POINTER-1 | Fixed | `cfca6f43c`; shown to fail with `cloneDrag()` removed |
| POINTER-2 | Partly | `cfca6f43c`: the Ctrl-click's payload is the real one and the clone drop sends it. SnapPaths' `dropClone()` stays hand-built, since no view there can start a drag |
| POINTER-3 | Fixed | `593ef5334` (§3.9, and the ledger's P1.12 entry, use the golden's numbers) |
| POINTER-4 | Fixed | `cfca6f43c` (comment), `593ef5334` (§3.8) |
| PROPS-1 | Fixed | `02d915d95`; the fixture's wire removed fails the test |
| PROPS-2 | Fixed | `02d915d95`; shown to fail on a stale catalog, and on a missing one when the variable is set |
| PROPS-3 | Fixed | `0ca3f68a4` (CLAUDE.md), `593ef5334` (§3.13) |
| PROPS-4 | Open | As HIST-2 |
| SCENE-1 | Partly | `593ef5334` (§3.1 and §9). Ledger line 92 and plan 9's P9.30 are not updated, and plan 9 is not on this branch |
| SCENE-2 | Fixed | `cfca6f43c` |
| SCENE-3 | Fixed | `cfca6f43c`; shown to fail with a stray golden |
| SCENE-4 | Refuted | No change: `wireEnd()`, called just above the dump, already handles a wire with a missing end |
| SCENE-5 | Fixed | `cfca6f43c` |
| SCENE-6 | Fixed | `593ef5334` |
| SCENE-7 | Fixed | `593ef5334` |
| SIM-1 | Fixed | `4befcbf3e`; reset-style pins held inactive, asserted once in 16 steps (a design choice, see below) |
| SIM-2 | Fixed | `4befcbf3e`: the walk drives clocks; a flip-flop whose rising edge stops loading fails 24 traces |
| SIM-3 | Partly | Row P1.48 in `593ef5334`: whether master's Unknown is a plan 2 defect or a reading plan 5 changes is your decision |
| SIM-4 | Fixed | `cfca6f43c` |
| SIM-5 | Open | Rewording `2e15b068c`'s message rewrites 01 and every later hash |
| APP-1 | Fixed | `593ef5334` |
| APP-2 | Fixed | `0ca3f68a4` |
| APP-3 | Fixed | `ef0b5c531` |

Not done, and why:

- **The restack of 02 to 05 onto the new 01 tip.** It was attempted with `git rebase --update-refs` and aborted: it stopped
  on conflicts in test files and in the baseline table at plan 2, plan 3 and plan 4, and the golden conflicts need each
  restacked commit's goldens regenerated and checked against the code at that step. Every ref is back where it was
  (`05-semantics` at `150a07956`). Plan 02 to 04 still sit on the old 01 tip `c9a2fd79a`.
- **HIST-2, HIST-3, HIST-4, PERF-9, PROPS-4 and SIM-5.** Each rewrites 01 and every later hash, which then need the
  2026-12-10 remap. The open rows are listed in the ledger.
- **Verification not yet done.** The debug build's targeted classes pass (TestElementLogic, TestPointerSnapshot,
  TestSceneSnapshot, TestFiles, TestIC, TestStackingSnapshot, TestSimulationTraceSnapshot, TestLanguageManager,
  TestGraphicsView, TestPerfProbe with the flag, and the embedded IC GUI test). The full suite, the CI runs, and the
  baseline rows for plans 2 to 4 (taken before the warm-up, not comparable with plan 1's new row) are still to do.

Design choices to confirm:

- **SIM-1:** a reset, clear or preset pin is held inactive and asserted once in sixteen steps, with active-low names
  (a leading `~` or `-`) inactive when high. Matched on the label, case-insensitive.
- **SIM-2:** the circuit walk drives Clock elements too, so a clock's edges reach the registers it feeds.
- **PROPS-2:** the strings golden reads `WIREDPANDA_REQUIRE_STRINGS_CATALOG`. CI's extraction job sets it; a local run skips
  when the catalog is missing and fails when it is older than the test binary.
- **CI-5:** the residual Python float is recorded as accepted in P1.36, not pinned.
- **Known gap in the flip check:** a circuit with no clock passes the run phases' flip check trivially, since it has no
  clock output to flip. `clocked_2000` is the circuit whose clock must flip, and a probe run on it that counted zero
  clock outputs would pass the check too.
