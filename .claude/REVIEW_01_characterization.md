# Review of `01-characterization`: open findings

Findings from `.claude/REVIEW_01_characterization.md` that are still open. Fixed and refuted findings are removed, as their Dispositions record. The full review is in git history.

## Summary

- 2 of 65 findings are open: 1 fixed in content and waiting for a CI run (HIST-6), 1 waiting for a decision (SIM-3).
- Removed (63): 61 fixed, 1 decided (CI-5), 1 refuted (SCENE-4).

## Open findings

### HIST-6 (confirmed; medium; doc; fixed in content, open until CI)

- **Where:** `.claude/LEDGER_01_characterization.md:64`
- **Quote:** - 2026-10-31: P1.40 added at the user's word ("i want it done in one of the first plans so that we can then run it in
    the end of each plan to track IR"): plan 1 takes the rendering baseline, and every later branch is rebased onto it.
- **Problem:** P1.40, P1.41 and P1.42 are marked done, but no CI run is recorded for their commits and no slice row covers them. Slice 5's row, P1.29, records a CI run on 26e08f319, from before P1.40 existed. The §5 table assigns P1.40 to slice 5, which had already been checked. b9af5e0df removes the QT_FORCE_STDERR_LOGGING settings from build.yml and sanitizers.yml, so a CI run is the only check of that change, yet PLAN_rules says a plan lands only on a green run. P1.40 also has no dated 'done' log line: the log records only 'P1.40 added', while PLAN_rules requires a dated line for every status change.
- **Evidence:** The ledger rows P1.40 (line 64), P1.41 (65) and P1.42 (66) cite local runs only ('Suite 227/227, changed sources alone ...'; 'Shown to fail: without it, the run printed nothing'; 'run on Windows before the fix'). `grep -n 'P1.40' ledger` gives lines 64, 208-209 only, and line 208 is the 'added' entry. The P1.29 row lists `790c6ec72`, `5a1bbe6c2`, `0341f5bde`, and log line 206 says 'P1.29 done: slice 5 is green on CI at `26e08f319`'. `git show b9af5e0df --stat` lists .github/workflows/build.yml and .github/workflows/sanitizers.yml.
- **Fix:** Add a slice row, for example 'P1.40 to P1.42 green on CI', citing the Build, Sanitizers and Lint runs at the commit carrying b9af5e0df and 8651e562a, and add a dated 'P1.40 done' log line.
- **Verifier:** Rows P1.40-42 (lines 64-66) and log lines 208-213 record no CI run, and no slice row covers them. Line 208 is 'P1.40 added' with no dated 'done' line, against PLAN_rules:105 ('every status change gets a dated line'). PLAN_rules:131 says 'a plan lands only on a green run', and b9af5e0df changes build.yml and sanitizers.yml. It is worse than the finding says. `gh run list --branch 01-characterization` shows Build failed on every push after P1.40: e69abf813 (run 41258918330, copy of c1098e073), 6457e502f (41381762144, copy of 1a51b1c07) and 96aa07751 (41676795363, copy of 0b8290989). Each failed on job 'macos-15 Qt6.8.3', step 'Test'. None of this is in the ledger. The last green Build is 40094865188 on 26e08f319. A Build on the tip d4ccbd067 (48681142273) had no conclusion when checked.
- **Corrected fix:** Find the root cause of the macos-15 Qt6.8.3 test failures in runs 41258918330, 41381762144 and 41676795363, and fix them on plan 1's branch. Then add a slice row ('P1.40 to P1.42 green on CI') naming the failed runs, the fix, and the green Build, Sanitizers and Lint runs. Add a dated 'P1.40 done' log line.
- **Status (2026-12-13):** Fixed in content on `01-characterization`. P1.46 records the root causes and P1.46's note names the fixes: `1a37b86aa` for `TestUpdateChecker::testOnReplyFinishedNetworkErrorSkipsEverything` (macOS 15.8 returns EISCONN from `connect()`, and the wait returned false), and identifying the dialog by its text for `TestUpdateController::testDownloadUpdateNetworkErrorShowsWarning` (run 49041627086, which read an empty title). The dated 'P1.40 done' log line is added. No CI run has covered the rewritten tip, and nothing is pushed, so the finding stays open until a push's Build, Sanitizers and Lint pass, recorded in P1.46.

### SIM-3 (fixed in content; open on decision P1.48; medium; doc)

- **Where:** `.claude/LEDGER_01_characterization.md`, P1.19's note and P1.48's row; the message of `14e472cce` (formerly `0341f5bde`)
- **Status (2026-12-13):** The wording is fixed. P1.19's note no longer says "none a `master` defect": it names the seven `TestSimulation` expectations, three of whose comments say the LED reads Unknown (which the old reader read as 0), and four, the Rx cases, whose comments say Inactive or state no level. The commit message's "Eight expectations change" paragraph says the same.
- **Open (P1.48, the user's decision):** whether `master`'s Unknown for the orphaned, empty-label, mismatched-label and case-sensitive Rx cases is a plan 2 defect or the reading plan 5 keeps. The evidence is in the finding's verifier: `master`'s comments on those four say Inactive or state no level, while `PLAN_05`'s spec reads an Rx with no Tx as Unknown. No row decides it, and this finding stays open until P1.48 is decided.

## Waiting on

- **Push (HIST-6).** Nothing is pushed. A CI run on the fixes needs a push of 01 to 05, which is `--force-with-lease` on the rewritten branches, on the user's word.
- **Decision (SIM-3, P1.48).** Whether master's Unknown for the four Rx cases is a plan 2 defect or the reading plan 5 keeps.
- **Ledger hashes.** The 2026-12-13 rewrites (P1.19's note, P9.30's transform, P1.2, P1.18, P1.25, P1.46 and the two log lines) do not remap the ledgers' hashes, which the user deferred ("not yet, we are still going to change lots of things").
- **Verification.** The full suite, the CI runs, and the baseline rows for plans 2 to 4 have not run. The targeted classes pass in the debug build. On 2026-12-13, in the scratch build before the later message and ledger changes, TestPointerSnapshot passes 36 and TestSceneSnapshot passes 177, and TestPerfProbe ran three times (46 to 78 s on clocked_2000, the range now in P1.18).
- **Design choices to confirm:** SIM-1 (reset-style pins held inactive and asserted once in 16 steps), SIM-2 (the walk drives Clock elements), PROPS-2 (the strings golden reads `WIREDPANDA_REQUIRE_STRINGS_CATALOG`).
- **Known gap:** a circuit with no clock passes the run phases' flip check trivially. `clocked_2000` is the circuit whose clock must flip.
