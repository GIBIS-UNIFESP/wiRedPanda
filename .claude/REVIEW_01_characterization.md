# Review of `01-characterization`: open findings

Findings from `.claude/REVIEW_01_characterization.md` that are still open. Fixed and refuted findings are removed, as their Dispositions record. The full review is in git history.

## Summary

- 0 of 65 findings are open.
- Removed (65): 62 fixed, 2 decided (CI-5, SIM-3), 1 refuted (SCENE-4). SIM-3 was decided on 2026-12-14: plan 5 keeps Unknown for an Rx with no transmitter (P1.48).

## Open findings

None.

## Waiting on

- **Ledger hashes.** The 2026-12-13 rewrites (P1.19's note, P9.30's transform, P1.2, P1.18, P1.25, P1.46 and the two log lines) do not remap the ledgers' hashes, which the user deferred ("not yet, we are still going to change lots of things").
- **Verification.** The full suite, the CI runs, and the baseline rows for plans 2 to 4 have not run. The targeted classes pass in the debug build. On 2026-12-13, in the scratch build before the later message and ledger changes, TestPointerSnapshot passes 36 and TestSceneSnapshot passes 177, and TestPerfProbe ran three times (46 to 78 s on clocked_2000, the range now in P1.18).
- **Design choices to confirm:** SIM-1 (reset-style pins held inactive and asserted once in 16 steps), SIM-2 (the walk drives Clock elements), PROPS-2 (the strings golden reads `WIREDPANDA_REQUIRE_STRINGS_CATALOG`).
- **Known gap:** a circuit with no clock passes the run phases' flip check trivially. `clocked_2000` is the circuit whose clock must flip.
