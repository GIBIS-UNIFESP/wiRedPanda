# Review of `00-plans`: open findings

Two findings from the workflow review (run `wf_7ed617c6-ed4`) remain open. Their plan-text fixes are in place; the work they describe is not. The other findings are fixed or were refuted; their history is in git under `.claude/REVIEW_00_plans.md`.

## Open findings

### P07-9 (partly; low; fact-on-master; at the tip: plan text fixed in `0d6f73870` on 00-plans; CLAUDE.md change pending plan 7)

- **Where:** `.claude/PLAN_07_temporal_mode.md:189`
- **Quote:** the project's `CLAUDE.md` (which says the application does not offer temporal mode yet)
- **Problem:** CLAUDE.md does not say this: not on master, not on 00-plans, and not at the tip. It never mentions temporal mode. It states that the simulation is zero-delay with no propagation delays ('No Propagation Delays: Logic gates update instantaneously', 'Delay Model: Zero-delay for logic, real-time for clocks', 'No propagation delays' among the deliberate omissions). Plan 6's documentation step (P6.27) promises only to describe the core and the runner, not such a sentence. The step therefore targets text that does not exist, and misses the passages that will become false once delays are offered.
- **Evidence:** for r in master 00-plans 05-semantics: git show $r:CLAUDE.md | grep -n -i 'temporal' returns no match. Matches for 'Zero-delay'/'Propagation Delays':
  - master lines 118, 120, 153, 169, 175;
  - 00-plans lines 211, 213, 246, 262, 268;
  - 05-semantics lines 246, 248, 281, 297, 303.

  00-plans PLAN_06 line 406: 'the project's `CLAUDE.md` simulation section and the developer guide's chapter on the engine describe the core and the runner'.
- **At the tip:** §2.8 is the same at 05-semantics.
- **Fix:** Name what P7.12 changes in CLAUDE.md's 'Digital Logic Simulation' section: the zero-delay-only statements (Logic Element Behavior, Timing Characteristics, Delay Model, the 'No propagation delays' omission). Rewrite them for a functional mode plus an offered temporal mode with per-element delays.
- **Verifier:** `for r in master 00-plans 05-semantics; do git show $r:CLAUDE.md | grep -n -i temporal; done` returns nothing at any ref. CLAUDE.md has only the zero-delay passages: master lines 118, 120, 153, 169 and 175; 00-plans lines 211, 213, 246, 262 and 268; 05-semantics lines 246, 248, 281, 297 and 303. Plan 6's documentation step does not promise such a sentence either: 00-plans PLAN_06 lines 406-407 say only that CLAUDE.md 'describe[s] the core and the runner', and LEDGER_06 P6.27 has no notes.

  The cited sentence therefore exists nowhere and is promised by nobody. The category is wrong, though: plan 7 edits CLAUDE.md after plan 6 has rewritten its simulation section ('the old engine's descriptions go'), so this is a cross-plan dangling reference, not a fact about master.

  The proposed fix is also not the proper one. It lists master's zero-delay lines, which plan 6's P6.27 rewrite may already change.
- **Corrected fix:** Make plan 6's P6.27 say that its CLAUDE.md simulation section describes the core's temporal mode as reachable only from tests until plan 7 offers it. Then make P7.12 name that passage, plus any 'zero-delay only' statement plan 6 keeps (Logic Element Behavior, Delay Model, the 'No propagation delays' omission), as what it rewrites. Alternatively, drop the parenthetical and list the passages P7.12 changes.

### XFWD-8 (partly; low; cross-plan; at the tip: §2.7 fixed in `b9ac100d7` on 00-plans; the removal waits on P5.42d's package C)

- **Where:** `PLAN_08_export.md:156`
- **Quote:** **Expected values** come from plan 6's core through the lockstep harness, the reference agreeing in-domain.
- **Problem:** Plan 5's P5.42b added a warm-up to the differential vectors: kWarmupSteps = 64 in Tests/Common/TestUtils.cpp, with a non-level after the warm-up still failing. That is a test-side workaround for the power-on Unknowns that plan 8's x-as-x comparison replaces. Plan 8's 'name what goes' does not list it, so it would survive into a harness that reads x as x and mask outputs that never leave x. P5.42d, the pending 'package C' ruling, may also move P8.9 and P8.11 forward.
- **Evidence:** git show 05-semantics:Tests/Common/TestUtils.cpp lines 708-714 (kWarmupSteps = 64; e21fed04f, P5.42b). LEDGER_05 P5.42d is open. ref:00-plans:PLAN_08_export.md:155-160.
- **At the tip:** `b9ac100d7` on 00-plans makes §2.7 name the warm-up as removed with plan 8 and cross-reference P5.42d's package C, which moves the check into plan 5. The warm-up is still in the code (`Tests/Common/TestUtils.cpp:714`).
- **Fix:** In §2.7, name the P5.42b warm-up (e21fed04f) as removed when expected values come from the core with x as x. Add a check that an output still x after power-on is compared as x and not skipped. Add a cross-reference to P5.42d.
- **Verifier:** Tests/Common/TestUtils.cpp:708-716 at the tip has `constexpr int kWarmupSteps = 64;` (e21fed04f, P5.42b). `grep -i warm` over the tip's PLAN_08/LEDGER_08 finds nothing, so plan 8 does not name it among what goes. Two parts are overstated. (1) The masking claim: the warm-up runs unrecorded only until every output is a level, at most 64 steps, and its comment says 'a circuit still Unknown after the bound fails in the checked run below'. An output that never leaves x is therefore still checked after the bound, and only the first steps go unchecked. (2) The gap is already tracked open in plan 5's ledger. P5.42d (todo, a user decision) at the tip says: 'Analysed 2026-12-10: neither; P8.11 and the P8.9 oracle brought forward (the differential on every run, x as x, the warm-up gone, ...); package C'. The removal may therefore happen on plan 5's branch rather than plan 8's.
- **Corrected fix:** Once P5.42d is decided, plan 8 §2.7 names the P5.42b warm-up (e21fed04f) as removed, either by plan 8 or by plan 5 if package C brings P8.9/P8.11 forward, and cross-references P5.42d. Its check is that the power-on steps are compared x as x and not skipped.

## Waiting on

- **P5.42d:** decided by the user as package C: P8.11, the P8.9 oracle and P8.D1's unseeding move into plan 5. The moves have not started, and the warm-up's removal lands with them. The ledger's P5.42d row holds the decision.
- **P6.27 and P7.12:** P6.27's wording is done on 00-plans (`0d6f73870`) and is in the local rebuilt 02–05, not yet pushed. P7.12 rewrites CLAUDE.md's simulation section, which is plan 7's work and has not started, so P07-9 stays open until plan 7 lands.
