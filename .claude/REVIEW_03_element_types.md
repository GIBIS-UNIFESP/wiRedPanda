# Review of `03-element-types`

A workflow review (run `wf_cebd56fb-d2e`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 51; confirmed 45, partly 6, needs a run 0, refuted 0, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: fixed-later 3, live 48.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| PERF | 1 | 1 | 0 | 0 | 0 | 0 |
| PLAIN | 2 | 2 | 0 | 0 | 0 | 0 |
| PARAMS | 4 | 4 | 0 | 0 | 0 | 0 |
| DESCRIPTOR | 4 | 3 | 1 | 0 | 0 | 0 |
| PRESENT | 3 | 3 | 0 | 0 | 0 | 0 |
| EDIT | 2 | 2 | 0 | 0 | 0 | 0 |
| GOLDENS | 5 | 4 | 1 | 0 | 0 | 0 |
| PLAN | 9 | 9 | 0 | 0 | 0 | 0 |
| TESTS | 7 | 5 | 2 | 0 | 0 | 0 |
| HIST | 8 | 6 | 2 | 0 | 0 | 0 |
| BUILD | 6 | 6 | 0 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### BUILD-1 (confirmed; medium; test; at the tip: live)

- **Where:** `Tests/Integration/TranslatableStrings/strings.txt:178`, commit `b6d0f855a`
- **Quote:** ElementEditor	C6
  ElementEditor	C7
- **Problem:** b6d0f855a removes the Tone box and its translate("ElementEditor", "C6") to "C7" calls. Its message says "'Tone:' and C6 to C7 ... their nine lines leave the golden", but it removes only 7 lines: Tone:, A6, B6, D6, E6, F6, G6. C6 and C7 stay in the golden. So TestLanguageManager::testTranslatableStringsMatchGolden fails at all 133 commits b6d0f855a..8a98e3127^. The fix came in a docs commit, 8a98e3127, whose message gives the wrong cause for the golden change: "The strings golden loses 'Change appearance' (plan 2's removal)". Its diff in fact removes C6 and C7, and both "Change appearance to ..." lines are still in the golden. This breaks the rule that every golden change is named by its cause, and it makes every commit in that window fail the golden test, which hurts bisecting.
- **Evidence:** I ran lupdate -tr-function-alias tr+=PANDACEPTION -extensions cpp,h,ui -no-obsolete -I <root> over the lib and app sources of each exported commit, then diffed against that commit's golden:
  - 02c and 03 tip: no diff.
  - b6d0f855a: `< ElementEditor\tC6`, `< ElementEditor\tC7`.
  - The same 2-line diff at every commit from 19 (b6d0f855a) to 151 (5aaa2e0dc).
  - 8a98e3127: 0.

  `git show b6d0f855a -- .../strings.txt | grep -c '^-[^-]'` → 7.
  `git grep '"C6"' b6d0f855a -- App` finds only Buzzer.cpp's note map, which is not a tr() call.
  `git show 8a98e3127 -- .../strings.txt` shows `-ElementEditor\tC6`, `-ElementEditor\tC7` under the message quoted above.
  `git grep 'Change appearance' 8a98e3127 -- .../strings.txt` still finds both lines.
- **At the tip:** The golden is correct in the tree at 03 and 05. The defect is in history: b6d0f855a and 8a98e3127 are ancestors of 05-semantics, and the ledger does not record it.
- **Fix:** Fold the C6/C7 removal into b6d0f855a, so that it removes all nine lines as its message says. Then drop that hunk from 8a98e3127 and correct its message, which should not mention 'Change appearance'.
- **Verifier:** I re-read both commits. b6d0f855a's message says the Tone box's label and its eight note names leave the golden, "their nine lines". Its strings.txt hunk removes only seven lines: A6, B6, D6, E6, F6, G6 and Tone:. `ElementEditor\tC6` and `ElementEditor\tC7` stay as context lines. b6d0f855a also removes the only tr() sources of C6 and C7, which were in b6d0f855a^:App/UI/ElementEditorUI.cpp:305 and :312. After it, `git grep '"C6"\|"C7"\|>C6<\|>C7<' b6d0f855a -- App MCP ':!*.ts'` finds only Buzzer.cpp's note map (not a tr() call) and two comments in Buzzer.h. TestLanguageManager::testTranslatableStringsMatchGolden compares the whole extracted set against the golden, so the two extra golden lines fail it from b6d0f855a until the next commit that touches strings.txt. That commit is 8a98e3127, whose diff is exactly `-ElementEditor\tC6` and `-ElementEditor\tC7`. Its message instead says "The strings golden loses 'Change appearance' (plan 2's removal)", yet `git grep 'Change appearance' 8a98e3127 -- strings.txt` still finds both lines (178 and 498). Both commits are ancestors of 05-semantics. Neither the ledger nor the plan mentions the C6/C7 golden lines. I did not re-run lupdate on each commit; the static evidence above settles it.
- **Corrected fix:** Fold the two C6/C7 removals into b6d0f855a, so its golden hunk drops all nine lines its message names. 8a98e3127 then leaves strings.txt untouched; remove its "The strings golden loses 'Change appearance' (plan 2's removal)" sentence.

### BUILD-2 (confirmed; medium; build-ci; at the tip: live)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:268`, commit `25901d224`
- **Quote:** -| `App/Scene/ICRegistry.cpp:104` | `ICRegistry::onFileChanged()` | Stays |
  +| `App/Scene/ICRegistry.cpp:96` | `ICRegistry::onFileChanged()` | Stays |
- **Problem:** The exception inventory is out of step with the code at 145 of the branch's 158 commits, from 25901d224 to bbd294572. CI's Exception inventory check would fail at any of them. The inventory was put right only by two appended docs commits at the end (ec8ce477c, 0cc247005). They were not folded into the commits that moved the rows. This differs from the branch's own practice: the ledger's 2026-10-30 entry folds P3.9a's rows into its commit, "the check run at every tip from here". It also differs from how d1a82755d's row was handled.

  How the windows build up:
  - 25901d224, whose message says "The exception inventory's rows follow the lines", moves the ICRegistry rows back from 104/155 to 96/126, while the site stays at 104.
  - From b6d0f855a the Commands.cpp catch rows are stale as well.
  - From d3ce33474, 22 BeWavedDolphin guardedSlot rows are stale, each one line off.

  The ledger does not record these windows.
- **Evidence:** I exported App, MCP/Server, .claude/EXCEPTION_INVENTORY.md and Scripts/check_exception_inventory.py at each commit of `git rev-list 02c-exception-boundaries..03-element-types` and ran `python3 Scripts/check_exception_inventory.py` (summary in .../BUILD/inv_hist2.txt):
  - Commits 1–11: OK.
  - From 25901d224: fails on `App/Scene/ICRegistry.cpp:104: a guardedSlot site the inventory's ... table does not hold` and `ICRegistry.cpp:96: ... but no guardedSlot site is there`.
  - From b6d0f855a: Commands.cpp catch rows at 434/458/638/655/... while the sites are at 431/455/634/651/...
  - From d3ce33474: BeWavedDolphin.cpp rows 339...1051 while the sites are at 338...1050; 68 errors at 04ce6db9d.
  - ec8ce477c: still fails (BeWavedDolphin, Commands).
  - 0cc247005 and 590ac9737: OK.

  `git show 25901d224 -- .claude/EXCEPTION_INVENTORY.md` shows the rows changed from 104 to 96. The tip (03) and 05-semantics both pass.
- **At the tip:** The tree passes at 03 and at 05-semantics (124 throw, 53 catch, 94 guardedSlot). The broken intermediate commits are ancestors of 05-semantics.
- **Fix:** Rewrite the history so that each commit carries its own inventory rows: fold ec8ce477c's ICRegistry rows into 25901d224, and fold 0cc247005's Commands and BeWavedDolphin rows into the commits that moved those lines (from b6d0f855a and d3ce33474 on). Then run the check at every commit of the restack, not only at the tip.
- **Verifier:** I exported App, MCP/Server, .claude/EXCEPTION_INVENTORY.md and Scripts/check_exception_inventory.py at each of the 158 commits and ran that commit's own checker. Results are in /tmp/claude-1000/s/255042384893/scratchpad/types-review/BUILD-verify/inv_summary.txt and inv_out.txt.
  - Commits 1-11: rc=0.
  - Commits 12 (25901d224) to 156 (bbd294572): rc=1, which is 145 commits.
  - Commits 157 (0cc247005) and 158: rc=0.

  At 25901d224: `ICRegistry.cpp:104: a guardedSlot site the inventory's ... table does not hold` and `ICRegistry.cpp:96: ... no guardedSlot site is there`. Its diff moves the WATCH row from `:104` to `:96`, although its message says "The exception inventory's rows follow the lines".

  The reviewer's per-window details are slightly off:
  - At b6d0f855a the stale Commands catch rows are 1116/1458/1745/1767, with the sites at 1113/1451/1738/1760.
  - Rows 638/655 (sites 637/654) go stale from cf73bde76.
  - Rows 434/458 (sites 432/456) go stale from f1933e17d, which takes it to 18 errors.
  - From d3ce33474 it is 25 BeWavedDolphin guardedSlot sites (50 lines), not 22.

  The failure also contradicts two records on the branch. The ledger's 2026-10-30 entry (LEDGER_03:137-139) says P3.9a's rows were folded into its commit and "the check run at every tip from here". ec8ce477c's message says "the checker passes again", yet ec8ce477c still fails with 66 error lines on Commands.cpp and BeWavedDolphin.cpp. No ledger row records these windows. All of these commits are ancestors of 05-semantics, and the tree passes at 03 and 05.
- **Corrected fix:** In the restack, give each commit the inventory rows for the lines it leaves:
  - Fold ec8ce477c's ICRegistry rows into 25901d224.
  - Fold 0cc247005's Commands.cpp rows into the commits that shift those lines: b6d0f855a for 1113/1451/1738/1760, cf73bde76 for 637/654, f1933e17d for 432/456.
  - Fold 0cc247005's BeWavedDolphin rows into d3ce33474.
  Then run Scripts/check_exception_inventory.py at every commit of the restack. Drop the false "the checker passes again" from ec8ce477c's message, or let that commit vanish in the fold.

### GOLDENS-1 (confirmed; medium; test; at the tip: live)

- **Where:** `Tests/Integration/TranslatableStrings/strings.txt:178`, commit `b6d0f855a`
- **Quote:** ElementEditor	C6
  ElementEditor	C7
- **Problem:** b6d0f855a removed the Tone combo box, its label and its eight note names, whose only tr() sites were ElementEditorUI.cpp:305-312. Its strings golden edit removed seven lines (A6, B6, D6, E6, F6, G6, Tone:) but left 'ElementEditor\tC6' and 'ElementEditor\tC7'. So testTranslatableStringsMatchGolden fails on b6d0f855a and on every code commit after it up to 04ce6db9d: 60 commits. Each ledger row in that span says 'strings golden unchanged'. That passed only because the test reads build/translatable_strings.ts, which only its own target refreshes (the stale-catalog pitfall in CLAUDE.md). The two lines were finally removed by the docs commit 8a98e3127, so the change and its golden are split across a refactor commit and an unrelated record commit.
- **Evidence:** lupdate (Qt 6.12.0, -I <tree> -tr-function-alias tr+=PANDACEPTION -extensions cpp,h,ui -no-obsolete App MCP/Server) on an export of each commit, compared with that commit's golden. At 02c-exception-boundaries and at 03-element-types: 0 differences, which validates the method. At b6d0f855a: `diff pairsB.txt strings.txt` -> `177a178,179 > ElementEditor	C6 > ElementEditor	C7`. The per-commit run (scratch percommit.log) gives DIFF=2 for all 60 code commits from b6d0f855a through 04ce6db9d and DIFF=0 for 4b04c3809, edc85fb14, 5ca57178e, 25901d224, 72534ddf6 and 8a98e3127. `git grep '"C6"' b6d0f855a^ -- App/` -> App/UI/ElementEditorUI.cpp:305 `QCoreApplication::translate("ElementEditor", "C6")`. At b6d0f855a the only C6/C7 left are the untranslated keys in Buzzer.cpp:146. `git show 8a98e3127 -- strings.txt` -> `-ElementEditor	C6` `-ElementEditor	C7`.
- **At the tip:** The golden is correct at 03 and 05. The defect is in the history: b6d0f855a..04ce6db9d, all ancestors of 05-semantics, each fail the strings golden.
- **Fix:** Move the two-line removal into b6d0f855a, so its golden loses all nine lines as its message says, and drop that hunk from 8a98e3127. Then re-map the hashes.
- **Verifier:** `git show b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` removes 7 lines: A6, B6, D6, E6, F6, G6 and Tone:. 'ElementEditor\tC6' and 'ElementEditor\tC7' stay. At b6d0f855a^ the only tr sites for those two strings are App/UI/ElementEditorUI.cpp:305 and :312 (`QCoreApplication::translate("ElementEditor", "C6")` / "C7"). At b6d0f855a, `git grep '"C6"\|"C7"'` across the whole tree finds only untranslated uses: Buzzer.cpp:146's note map, the fuzz and test sources, and snapshot labels. No translation context holds them. At 04ce6db9d no tr or translate of C6/C7 exists in App/ or MCP/. Between 02c and 03, only two commits touch the golden: b6d0f855a and 8a98e3127. 8a98e3127 is the one that drops '-ElementEditor\tC6' and '-ElementEditor\tC7'. So the golden is stale from b6d0f855a until 8a98e3127. TestLanguageManager::testTranslatableStringsMatchGolden compares it with a freshly extracted translatable_strings.ts, so it fails on every code commit in that span. One correction: `git log --oneline b6d0f855a^..04ce6db9d`, without the docs commits, gives 65 code commits (b6d0f855a included), not 60. The ledger does not record the gap. P3.9a says 'Strings golden: nine lines gone', and the later rows say 'strings golden unchanged'. Both commits are ancestors of 05-semantics, so the defect is in the history every later branch carries.
- **Corrected fix:** Rewrite history. Fold the two-line removal (C6, C7) into b6d0f855a's golden edit, so it removes all nine lines its message and P3.9a claim. Drop that hunk from 8a98e3127 and fix that commit's message (see GOLDENS-2). Then restack 04-ics-and-format and 05-semantics and re-map the hashes cited in the ledgers.

### HIST-01 (confirmed; medium; build-ci; at the tip: live)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:268`, commit `25901d224`
- **Quote:** | `App/Scene/ICRegistry.cpp:96` | `ICRegistry::onFileChanged()` | Stays |
- **Problem:** The exception inventory is out of step with the sources at all 68 code commits from 25901d224 to 04ce6db9d, so CI's Exception inventory check fails at each of them. The rows are put right only by two docs commits appended at the end: ec8ce477c (ICRegistry) and 0cc247005 (BeWavedDolphin's guardedSlot rows and Commands.cpp's catch rows).

  Several messages claim the rows moved when they did not:
  - 25901d224: "The exception inventory's rows follow the lines". It actually set the ICRegistry rows to :96 while the site is at :104.
  - cf73bde76: "six command catches moved in the same commit".
  - d3ce33474 moved BeWavedDolphin.cpp up a line and re-lined its throw and catch rows, but not its 25 guardedSlot rows.

  The ledger's 2026-10-30 note says the inventory was folded into P3.9a and "the check run at every tip from here". No ledger line records the two re-line commits.
- **Evidence:** I ran `python3 -I Scripts/check_exception_inventory.py` on each commit's exported tree (App, MCP/Server, the inventory, the script):
  - rc=0 at only 13 of 158 commits: the docs commits up to 5ca57178e, 0cc247005 and 590ac9737.
  - rc=1 at every code commit from 25901d224 to 04ce6db9d (68 commits).

  First appearance of each mismatch:
  - 25901d224: `App/Scene/ICRegistry.cpp:104: a guardedSlot site the inventory ... does not hold` and `ICRegistry.cpp:96: in the inventory ... but no guardedSlot site is there`. `git grep -n guardedSlot 25901d224 -- App/Scene/ICRegistry.cpp` gives `:104`, while the inventory at 25901d224, lines 36 and 268, names `ICRegistry.cpp:96`. At 5ca57178e both name :104.
  - b6d0f855a: Commands.cpp catch rows at 1116/1458/1745/1767, the sites at 1113/1451/1738/1760.
  - d3ce33474: `BeWavedDolphin.cpp:338 ... 783` guardedSlot sites not held.

  All of these disappear only at 0cc247005 ("docs: re-line the exception inventory's BeWavedDolphin and Commands rows after the restack onto plan 2's P2.105"). ec8ce477c's message says the restack "put five ICRegistry rows back at the lines they had before the watch fix".
- **At the tip:** The tree at 05-semantics passes the check (124 throw, 53 catch, 94 guardedSlot), but the 68 failing commits are unchanged in its history.
- **Fix:** Fold ec8ce477c and 0cc247005 into the commits that moved the lines, so each commit's rows match its own tree: ICRegistry rows into 25901d224; Commands.cpp catch rows into b6d0f855a, 42045874b, cf73bde76, 32e97a298, 73b437f80, f1933e17d, d3ce33474, 4072e1617 and 04ce6db9d; BeWavedDolphin guardedSlot rows into d3ce33474. Then re-run the checker on every commit of the restack, not only the tip.
- **Verifier:** I ran Scripts/check_exception_inventory.py on every commit's exported tree. The scratch dir is not a git repo, so ROOT falls back to the exported tree. rc=0 at 13 commits: bab0c5ad3 through 3831de4b0, which include the code commits 3021f6309, 4b04c3809, edc85fb14 and 5ca57178e, plus 0cc247005 and 590ac9737. rc=1 at all 68 code commits from 25901d224 to 04ce6db9d. The reviewer's 'docs commits up to 5ca57178e' is loose wording; the count is right. New mismatches first appear exactly at the commits the reviewer lists: 25901d224 (ICRegistry, 2 lines); b6d0f855a, 42045874b, cf73bde76, 32e97a298, 73b437f80, f1933e17d, 4072e1617 and 04ce6db9d (Commands.cpp); d3ce33474 (8 Commands.cpp lines plus 50 BeWavedDolphin.cpp lines). Message claims: 25901d224's inventory diff turns `ICRegistry.cpp:104` into `:96` (both the WATCH prose and the guardedSlot row), while `git grep guardedSlot 25901d224 -- App/Scene/ICRegistry.cpp` gives :104. Its message still says 'The exception inventory's rows follow the lines.' cf73bde76's message says 'six command catches moved in the same commit', but its inventory diff touches no Commands.cpp row (0 lines; only the ElementAppearance, Demux and IC rows). The ledger's L139 note promises the check at every tip only. Neither ec8ce477c nor 0cc247005 is cited anywhere in the ledger.
- **Corrected fix:** Fold ec8ce477c's ICRegistry rows into 25901d224. Fold 0cc247005's Commands.cpp catch rows into b6d0f855a, 42045874b, cf73bde76, 32e97a298, 73b437f80, f1933e17d, d3ce33474, 4072e1617 and 04ce6db9d (each takes the rows its own tree needs), and its BeWavedDolphin guardedSlot rows into d3ce33474. Then run the checker on every commit of the restack, not only the tip, and drop the two docs commits.

### HIST-02 (confirmed; medium; test; at the tip: live)

- **Where:** `Tests/Integration/TranslatableStrings/strings.txt:178`, commit `b6d0f855a`
- **Quote:** ElementEditor	C6
  ElementEditor	C7
- **Problem:** b6d0f855a removes the Tone box. Its message says the eight note names and "Tone:" "leave the translatable strings, and their nine lines leave the golden". Its diff removes only seven lines (A6, B6, D6, E6, F6, G6, Tone:). "ElementEditor C6" and "ElementEditor C7" stay in the golden although no source extracts them any more.

  TestLanguageManager::testTranslatableStringsMatchGolden compares exactly, so it fails from b6d0f855a until 8a98e3127. That is a docs commit ("docs: record element types rebased ..."): it drops the two lines while its message says the golden "loses 'Change appearance' (plan 2's removal)". "Change appearance to ..." is still in the golden after it.

  The result: a code commit whose message is false about its golden, a broken strings golden across the plan's code commits, and a test-golden change hidden in a docs commit under a wrong cause.
- **Evidence:** - `git show b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` shows `-ElementEditor\tA6`, `-B6`, `-D6`, `-E6`, `-F6`, `-G6`, `-Tone:` (7 lines). C6 and C7 remain as context lines.
  - `git grep -n 'C6$\|C7$' b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` gives lines 178 and 179.
  - `git grep -n '>C6<\|"C6"\|"C7"' b6d0f855a -- App MCP` finds only Buzzer.cpp:146's QHash note map (not translatable), comments and the .ts catalogs. ElementEditorUI.cpp's `translate("ElementEditor", "C6")`, present at 02c line 305, is gone.
  - `git show 8a98e3127 -- Tests/Integration/TranslatableStrings/strings.txt` gives `-ElementEditor\tC6`, `-ElementEditor\tC7`.
  - `git grep -n 'Change appearance' 8a98e3127^ 8a98e3127 -- .../strings.txt` shows "Change appearance to ..." in both.

  Run that would settle the failure: at b6d0f855a, `cmake --build --preset debug --target translatable_strings_lupdate && ./build/test_wiredpanda TestLanguageManager testTranslatableStringsMatchGolden`.
- **At the tip:** The 05-semantics golden has no C6/C7 lines; the defect is in the history (b6d0f855a to 5aaa2e0dc) and in the two messages.
- **Fix:** Fold 8a98e3127's two-line removal into b6d0f855a, so its golden diff removes the nine lines its message names. Correct 8a98e3127's message (it then changes no test file).
- **Verifier:** `git show b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` removes 7 lines (A6, B6, D6, E6, F6, G6, Tone:), but its message says 'their nine lines leave the golden'. `ElementEditor\tC6` and `ElementEditor\tC7` are still at lines 178-179 at b6d0f855a. Their only extractor was ElementEditorUI.cpp's `translate("ElementEditor", "C6")`/`"C7"` (02c lines 305/312), which b6d0f855a deletes. No App or MCP source at b6d0f855a holds them; the only matches are Buzzer's QHash note map, which is not translatable, and comments. The target runs lupdate with `-no-obsolete`, so vanished strings are not extracted. The test compares the whole sorted set with compareWithGolden, so it fails from b6d0f855a on. The two lines are removed only by 8a98e3127, the one other commit on the branch to touch the golden, a docs commit. Its message says the golden 'loses "Change appearance" (plan 2's removal)', yet 'Change appearance to ...' remains in the golden at 8a98e3127 (lines 178 and 498).
- **Corrected fix:** Fold 8a98e3127's removal of the C6/C7 lines into b6d0f855a, so its diff removes the nine lines its message names. Reword 8a98e3127's message so it no longer claims a golden change: after the fold it touches no test file.

### PLAN-1 (confirmed; medium; test; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:31`, commit `b6d0f855a`
- **Quote:** Strings golden: nine lines gone.
- **Problem:** P3.9a's commit removed the Tone box's label and all eight note names from the code. It took only seven lines out of the translatable-strings golden, leaving `ElementEditor\tC6` and `ElementEditor\tC7` behind, although its message and P3.9a's row both say nine lines left. The two stale lines were then dropped by a docs commit, 8a98e3127, whose message credits plan 2's removal of "Change appearance" instead. The result: the strings golden is out of step for 64 code commits (b6d0f855a up to 8a98e3127~1), and the golden change that finally lands is named by the wrong cause. That breaks both CLAUDE.md's rule that a change removing tr() strings updates the golden in the same commit and the rule that every golden change is named by its cause.
- **Evidence:** `git show b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` removes only A6, B6, D6, E6, F6, G6 and Tone: (7 lines), while its message says "their nine lines leave the golden". `git show b6d0f855a:Tests/Integration/TranslatableStrings/strings.txt | grep -nP '\tC[67]$'` gives 178:ElementEditor C6 and 179:ElementEditor C7. `git grep -n C6 b6d0f855a -- App/UI` finds nothing; at 02c the strings came from App/UI/ElementEditorUI.cpp:305/312 `QCoreApplication::translate("ElementEditor", "C6")` / `"C7"`. `git show 8a98e3127 -- Tests/Integration/TranslatableStrings/strings.txt` removes exactly `-ElementEditor C6` and `-ElementEditor C7`, but its message says "The strings golden loses \"Change appearance\" (plan 2's removal)". Both refs still hold their "Change appearance to ..." lines (180 and 500 before, 178 and 498 after). TestLanguageManager.cpp:185-187 compares the catalog with the golden exactly (`QVERIFY2(mismatch.isEmpty(), ...)`). To confirm with a run: at b6d0f855a, `cmake --build --preset debug` (all targets, translatable_strings_lupdate included), then `./build/test_wiredpanda TestLanguageManager`.
- **At the tip:** 05-semantics stacks on these commits unchanged: b6d0f855a and 8a98e3127 are both ancestors of the tip.
- **Fix:** Fold the two-line removal into b6d0f855a so that its golden drops all nine lines, and reword 8a98e3127's message so it no longer claims a golden change. No golden edit is then left in a docs commit.
- **Verifier:** `git show b6d0f855a -- Tests/Integration/TranslatableStrings/strings.txt` removes only A6, B6, D6, E6, F6, G6 and Tone: (7 lines). The commit message says "their nine lines leave the golden", and the P3.9a row says "Strings golden: nine lines gone." `b6d0f855a:strings.txt` still holds 178 `ElementEditor\tC6` and 179 `ElementEditor\tC7`. No source at b6d0f855a translates them: the only "C6"/"C7" left in App/MCP are the buzzer's untranslated note map and the .ts catalogs, which lupdate does not read as sources. At 02c they came from ElementEditorUI.cpp:305 `QCoreApplication::translate("ElementEditor", "C6")`. TestLanguageManager::testTranslatableStringsMatchGolden compares the catalog with strings.txt. `git show 8a98e3127 -- strings.txt` removes exactly C6 and C7. Its message credits "Change appearance" (plan 2's removal), but both "Change appearance to ..." lines are still present at 8a98e3127~1, at 8a98e3127 and at 03. One small correction: b6d0f855a plus the 64 non-docs commits in b6d0f855a..8a98e3127 make 65 code commits with the stale golden, not 64. Whether the suite really fails there can only be shown by a run: at b6d0f855a, build all targets, then `./build/test_wiredpanda TestLanguageManager`. The static evidence is unambiguous, though. Both commits are ancestors of 05-semantics.
- **Corrected fix:** Fold the C6/C7 removal into b6d0f855a, so that its golden drops all nine lines as its message says. Reword 8a98e3127's message to drop the claim that the golden loses "Change appearance"; 8a98e3127 then changes no golden.

### PLAN-3 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:177`
- **Quote:** - **Values are checked against each property's range** (P3.19a, P3.19c): a volume within [0, 1], a delay within
    [-1, 1], a wireless mode within [0, 2], an LED's or display's colour among the five names (White, Red, Green, Blue,
    Purple), and a frequency by the element's own rule (a clock's must give a half-period of at least a microsecond, a
    buzzer's must be finite and positive). Before, the volume was not bounded and the frequency had a minimum of 0
    instead of its rule.
- **Problem:** The MCP section announces changes that an MCP client cannot see, because 02c already behaved this way. At 02c, set_element_properties already refused a volume outside [0, 1], a delay outside [-1, 1] and a colour not among the five names, and it refused a frequency through the element's own rule (acceptsFrequency). The command schema already bounded the volume to [0, 1]. Every value was already checked before any was set, and the request was already one UpdateCommand. The only real schema changes are to the reported Element object (frequency's minimum gone, wireless_mode added) and the commands' colour enum. The release-notes rule asks for true, user-facing items, so "Before, the volume was not bounded..." and "A request's property writes are one undo step and all or nothing (P3.19b)" (line 184) misinform users.
- **Evidence:** 02c-exception-boundaries:MCP/Server/Handlers/ElementHandler.cpp:68 `!kColors.contains(params.value("color").toString())`; :79 `if (!element.acceptsFrequency(params.value("frequency").toDouble()))`; :88 delay `< -1.0 ... > 1.0`; :124 `(params.value("volume").toDouble() < 0.0) || (params.value("volume").toDouble() > 1.0)`. In handleSetElementProperties at 02c: "Every value is checked before any is set, so a refused request changes nothing" (refusal() before any setter), then a single `scene->pushCommand(new UpdateCommand({element}, oldData, scene))`. 02c-exception-boundaries:MCP/schema-mcp.json:1666-1667 and 1868-1869 give the volume `"minimum": 0, "maximum": 1` in both commands. `git diff 02c-exception-boundaries 03-element-types -- MCP/schema-mcp.json` shows only the Element object's frequency/delay bounds, "audio", wireless_mode, and the commands' colour enum, frequency exclusiveMinimum and audio.
- **At the tip:** The plan 3 section of RELEASE_NOTES.md is the same at 05-semantics (only plan 4's heading follows it).
- **Fix:** Restate the MCP items as the changes that really happened: the schema's colour enum, the frequency's exclusive minimum dropped from the schema (the element's rule decides, as before), and wireless_mode reported in list_elements. Drop the "Before, ..." sentence and the all-or-nothing/one-step item, or say they are unchanged.
- **Verifier:** 02c:MCP/Server/Handlers/ElementHandler.cpp already did everything the notes announce. It refused a colour not among the five kColors (:68), a frequency through acceptsFrequency (:79, the buzzer's rule isfinite && > 0, the clock's own), a delay outside [-1, 1] (:88), a volume outside [0, 1] (:124), a wireless mode outside 0..2 (:155) and a duplicate Tx label through refusal() (:161-166). refusal() ran before any setter ("Every value is checked before any is set", :484), and the request was one UpdateCommand from a snapshot taken first (:497, :643), rotation and appearance included. The 02c schema already bounded the commands' volume to [0, 1] (1666-1667, 1868-1869). The 02c..03 schema diff only removes the Element object's frequency minimum and delay bounds, drops "audio", adds wireless_mode, adds the commands' colour enum and removes frequency's exclusiveMinimum. P3.19a-c's own rows describe moving the checks into keyed properties and apply(), not new client-visible refusals. So "Before, the volume was not bounded and the frequency had a minimum of 0 instead of its rule" (RELEASE_NOTES.md:180-181) and the all-or-nothing/one-step item (:184-185) describe no client-visible change. The plan 3 section is the same at 05-semantics.
- **Corrected fix:** State the real schema changes: the commands' colour enum, frequency's exclusiveMinimum dropped (the element's rule decides, as before), and wireless_mode in list_elements' Element. Drop the "Before, ..." sentence and the one-step/all-or-nothing item, or mark them as unchanged behaviour.

### BUILD-3 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:44`, commit `4b04c3809`
- **Quote:** // readPortList() and removePortFromMap() are static members (not file-local helpers) so their
  // load-error PANDACEPTION throws extract under the ElementSerializer tr context.
- **Problem:** The rename's search-and-replace turned "GraphicElementSerializer tr context" into "ElementSerializer tr context" in two comments: here and at line 611 ("PANDACEPTION throw extracts under the ElementSerializer tr context."). The class deliberately keeps Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer), so its catalogs keep their translations. Its strings therefore extract and translate under "GraphicElementSerializer", not "ElementSerializer". The comments now state the wrong context, and someone who trusts them could 'fix' the macro and lose 14 translated messages.
- **Evidence:** 03:App/Element/ElementSerializer.h:43: `Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer)`.
  02c:App/Element/GraphicElementSerializer.cpp:40 and :478: "...extract under the GraphicElementSerializer tr context."
  `git log -S 'extract under the ElementSerializer tr context' 02c..03` → 4b04c3809.
  lupdate over 03's sources puts all 14 throws under `GraphicElementSerializer`, which matches the golden.
- **At the tip:** 05-semantics:App/Element/ElementSerializer.cpp:44 and :611 are unchanged.
- **Fix:** In 4b04c3809, keep "GraphicElementSerializer tr context" in both comments, or say "under the class's tr context (GraphicElementSerializer)".
- **Verifier:** Both comments read as quoted:
  - 03:App/Element/ElementSerializer.cpp:44: "...extract under the ElementSerializer tr context."
  - 03:App/Element/ElementSerializer.cpp:611: "PANDACEPTION throw extracts under the ElementSerializer tr context."

  The context is set by 03:App/Element/ElementSerializer.h:43, `Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer)`, and the header's own comment at :39-42 says the strings extract under "GraphicElementSerializer". The golden at 03 has 14 `GraphicElementSerializer` lines and 0 `ElementSerializer` lines. At 02c the same comments (GraphicElementSerializer.cpp:40, :478) named GraphicElementSerializer. `git log -S 'extract under the ElementSerializer tr context' 02c..03` points to 4b04c3809. Both lines are unchanged at 05-semantics. The header states the real context next to the macro, which lowers the risk, but the .cpp comments still name a context that does not exist.
- **Corrected fix:** Change both comments (ElementSerializer.cpp:44 and :611) to say "the class's tr context (GraphicElementSerializer)". Make the change in 4b04c3809, where the wording first appeared.

### BUILD-4 (confirmed; low; doc; at the tip: live)

- **Where:** `CLAUDE.md:263`, commit `704104c33`
- **Quote:** // Immediate combinational logic with 4-state Status (And::updateLogic)
- **Problem:** The project guide's 'Code Evidence' block still cites `And::updateLogic`. 704104c33 removed the And class: the gate's logic is now `KernelLogicDetail::andGate()` in App/Simulation/KernelLogic.cpp, which calls `element.simUpdateInputsAllowUnknown()` and `element.setOutputValue(...)`. The branch edited the clock lines of the same block (3d657d8a0: `ClockTiming::update`, `halfPeriodOf(element)`) but left the AND lines describing code that no longer exists.
- **Evidence:** 03:CLAUDE.md:263 as quoted.
  `git show 03:App/Simulation/KernelLogic.cpp` lines 18-24 hold `void andGate(Element &element) { if (!element.simUpdateInputsAllowUnknown()) return; element.setOutputValue(StatusOps::statusAndAll(element.simInputs())); }`.
  `git grep 'And::updateLogic' 03 -- App` finds nothing.
  `git log -S 'void andGate' 02c..03` → 704104c33.
- **At the tip:** 05-semantics:CLAUDE.md:263 is unchanged.
- **Fix:** Cite `KernelLogic.cpp`'s `andGate()` and quote its body: `element.simUpdateInputsAllowUnknown()` and `element.setOutputValue(...)`.
- **Verifier:** 03:CLAUDE.md:263 reads `// Immediate combinational logic with 4-state Status (And::updateLogic)`, followed by bare `simUpdateInputsAllowUnknown()` and `setOutputValue(...)` calls. `git grep 'And::updateLogic\|class And\b' 03 -- App` finds nothing; at 02c the code was App/Element/GraphicElements/And.cpp:50. At 03 the logic is `KernelLogicDetail::andGate(Element &element)` in App/Simulation/KernelLogic.cpp, at about lines 18-24, and it calls `element.simUpdateInputsAllowUnknown()` and `element.setOutputValue(StatusOps::statusAndAll(element.simInputs()))`. The branch did edit this block: `git diff 02c 03 -- CLAUDE.md` adds the `ClockTiming::update` and `halfPeriodOf(element)` lines, through 3d657d8a0. The AND lines were left as they were. 05-semantics:CLAUDE.md:263 is unchanged.
- **Corrected fix:** Cite `KernelLogicDetail::andGate` (App/Simulation/KernelLogic.cpp) and quote its body with the `element.` receivers. Do it in the commit that deleted And's class (704104c33), or in 3d657d8a0 next to the clock edit.

### BUILD-5 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Unit/Factory/TestElementFactory.cpp:447`, commit `704104c33`
- **Quote:** // A kind updateLogic() computes has its logic (KernelLogic), or, until its family's subclass goes (P3.23), a
      // subclass that computes it; ...
          const bool ownClass = (element->metaObject() != &Element::staticMetaObject);
  ...
              QVERIFY2(KernelLogic::of(kind) || ownClass, key);
- **Problem:** P3.23 is done at 03: every type but IC is a plain Element. IC's kind is Instance, which this branch never reaches. So the `|| ownClass` escape at line 465 is dead allowance, and the comment states a transitional condition with a plan ID. The rules ask for comments to state live constraints with no history or IDs. The leftover disjunct also weakens the check: a future type that gets its own Element subclass would pass without a KernelLogic entry for its kind.
- **Evidence:** `git grep -n 'class \w* : public Element\b' 03-element-types -- App` finds only `App/Element/IC.h:31:class IC : public Element`.
  The ledger marks P3.23 done (3e33e44b0 "P3.23 done").
  `git log -S "until its family's subclass goes (P3.23)" 02c..03` → 704104c33.
  05-semantics:TestElementFactory.cpp:460 and :465 are unchanged.
- **At the tip:** Still present at 05-semantics lines 447, 460 and 465.
- **Fix:** Drop `ownClass` and require `KernelLogic::of(kind)` for every kind that is not a source, None or Instance. Rewrite the comment without the transitional clause and the P3.23 reference.
- **Verifier:** 03:Tests/Unit/Factory/TestElementFactory.cpp:447-448 still says "or, until its family's subclass goes (P3.23), a subclass that computes it". Line 460 computes `ownClass` and line 465 is `QVERIFY2(KernelLogic::of(kind) || ownClass, key);`. `git grep -nE 'public Element([ ,{]|$)' 03 -- App MCP Tests` finds only App/Element/IC.h:31 and a test-local CountingNode in TestParameters.cpp, which the factory never builds. IC's kernel is Instance, which takes the other branch at line 462. So `ownClass` can never decide the result at 03. The ledger marks P3.23 done (row 79; 2026-11-02 entry "P3.23h done (04ce6db9d); P3.23 done"). The dead disjunct would let a future factory type with its own Q_OBJECT subclass pass without KernelLogic. The comment also carries a plan ID and a transitional clause. Lines 447, 460 and 465 are unchanged at 05-semantics.
- **Corrected fix:** Remove `ownClass` (line 460) and make line 465 `QVERIFY2(KernelLogic::of(kind), key);`. Rewrite the comment as "A kind updateLogic() computes has its logic (KernelLogic); a source drives its outputs itself...", without the P3.23 clause. Break it once on purpose (a non-source kind's logic dropped) to show it fails. Fold this into the commit that removed the last plain-element subclass (04ce6db9d or the P3.23 closing commit).

### BUILD-6 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestScene.h:150`, commit `4b66eea00`
- **Quote:** // Scene::mute() must silence every AudioOutputElement subclass (Buzzer and AudioBox),
- **Problem:** 4b66eea00 deleted AudioOutputElement, Buzzer and AudioBox as classes: they are now plain elements played by AudioService. This test's comment and its slot name (testMuteSilencesAllAudioOutputElements, TestScene.cpp:2791) still describe subclasses of a class that no longer exists. It is the only remaining reference to the class in App, MCP, Tests and Scripts.
- **Evidence:** `git grep -n 'AudioOutputElement' 03-element-types -- App MCP Tests Scripts` finds only TestScene.h:150, TestScene.h:152 and TestScene.cpp:2791.
  `git log --diff-filter=D 02c..03 -- App/Element/GraphicElements/AudioOutputElement.h` → 4b66eea00.
- **At the tip:** 05-semantics:Tests/Unit/Scene/TestScene.h:150 is unchanged.
- **Fix:** Say "every audio element (a buzzer and an audio box)" in the comment, and rename the slot to match, for example testMuteSilencesEveryAudioElement.
- **Verifier:** `git grep -n AudioOutputElement 03 -- App MCP Tests Scripts` finds only Tests/Unit/Scene/TestScene.h:150, TestScene.h:152 and TestScene.cpp:2791. The comment reads "Scene::mute() must silence every AudioOutputElement subclass (Buzzer and AudioBox)", and the slot is testMuteSilencesAllAudioOutputElements. The class was deleted in 4b66eea00 (`git log --diff-filter=D ... AudioOutputElement.h`). The test body at 03 already builds both through ElementFactory::buildElement(ElementType::Buzzer/AudioBox) and checks AudioService::instance().playback(...)->muted, so only the comment and the name are stale. The same three hits remain at 05-semantics. Renaming the slot affects nothing registered: the runner and CTest key on class names, not slots.
- **Corrected fix:** In 4b66eea00, reword the comment to "Scene::mute() must silence every audio element (a buzzer and an audio box)". Optionally rename the slot to match, for example testMuteSilencesEveryAudioElement, in both TestScene.h and TestScene.cpp.

### DESCRIPTOR-1 (confirmed; low; build-ci; at the tip: fixed-later)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:268`, commit `25901d224`
- **Quote:** | `App/Scene/ICRegistry.cpp:96` | `ICRegistry::onFileChanged()` | Stays |
- **Problem:** 25901d224 moved the inventory's ICRegistry rows from :104 to :96 and changed the WATCH row's rethrow from :155 to :126. ICRegistry.cpp did not change in that commit: its guardedSlot() is still at line 104 and the rethrow at 155. The inventory is therefore wrong for this commit and every later one up to 04ce6db9d, about 30 commits, so CI's Exception inventory check fails on each of them. The ledger's P3.6 row says the inventory check passes at 25901d224, which is untrue for the commit as it stands on the branch. ec8ce477c fixed it later as an appended fix commit instead of being folded back into 25901d224.
- **Evidence:** I exported each commit with `git archive <c> App MCP Scripts .claude/EXCEPTION_INVENTORY.md` and ran `python3 -I Scripts/check_exception_inventory.py`. Results: 4b04c3809, edc85fb14 and 5ca57178e exit 0. 25901d224 exits 1 with "App/Scene/ICRegistry.cpp:104: a guardedSlot site the inventory's '`guardedSlot()` uses' table does not hold" and "App/Scene/ICRegistry.cpp:96: in the inventory's ... table, but no guardedSlot site is there". 72534ddf6, b6d0f855a, 9af7f363f, bd5ef9b71, dc56d682a and 66cf05d8a fail the same way. `git diff 5ca57178e 25901d224 --stat -- App/Scene/ICRegistry.cpp` shows no change, and `git show 25901d224:App/Scene/ICRegistry.cpp` has `Application::guardedSlot(` at line 104 and `throw;` at line 155. The diff of 25901d224 contains `-| `App/Scene/ICRegistry.cpp:104` ...` / `+| `App/Scene/ICRegistry.cpp:96` ...`. Walking the inventory's history, the bad row is present from b6d0f855a through 04ce6db9d and gone at ec8ce477c ("docs: re-line the ICRegistry rows the restack left at their pre-fix lines"). LEDGER_03 row P3.6 states: "Tip checked 2026-10-30: ... the inventory check passes".
- **At the tip:** Fixed on 03-element-types itself by ec8ce477c (the rows read :104 again at 03 and 05). The commits from 25901d224 to 04ce6db9d still fail the check; the ledger does not record this.
- **Fix:** Fold the ec8ce477c correction (ICRegistry.cpp:104, and :155 in the WATCH row) into 25901d224 so each commit passes the check, and keep the restack's inventory remap step from re-applying the pre-fix lines.
- **Verifier:** I re-ran the check myself on exported trees. `python3 -I Scripts/check_exception_inventory.py` exits 0 at 5ca57178e, which is 25901d224's parent. It exits 1 at 25901d224 and at 04ce6db9d, both times with "App/Scene/ICRegistry.cpp:104: a guardedSlot site the inventory's '`guardedSlot()` uses' table does not hold" and "App/Scene/ICRegistry.cpp:96: in the inventory's ... table, but no guardedSlot site is there". `git diff 25901d224~1 25901d224 --stat -- App/Scene/ICRegistry.cpp` is empty. At 25901d224, ICRegistry.cpp has `Application::guardedSlot(this, [this, &filePath] {` at line 104 and `throw;` at line 155. The commit's own diff changes the WATCH row to `(ICRegistry.cpp:96), its rethrow at :126` and the guardedSlot row to `ICRegistry.cpp:96`, while its message claims "The exception inventory's rows follow the lines." ec8ce477c's message confirms the cause: the restack's conflict resolution "put five ICRegistry rows back at the lines they had before the watch fix". LEDGER P3.6 says "the inventory check passes" and records nothing of this. One correction to the reviewer: the span is larger than "about 30 commits". `git rev-list --count 25901d224~1..04ce6db9d` gives 133 commits on the branch that fail, 31 of which touch the inventory; the bad row is in each of those 31 inventory versions and gone at ec8ce477c. ec8ce477c does not make the check pass either. It still exits 1, on stale App/Scene/Commands.cpp catch rows (431/434, 455/458, ...), and 0cc247005 re-lines those afterwards. At 03-element-types and at 05-semantics the check exits 0 ("124 throw, 53 catch, 94 guardedSlot").
- **Corrected fix:** Re-line the rows in 25901d224 (ICRegistry.cpp:104 in the guardedSlot-uses table; :104 and rethrow :155 in the WATCH row), then restack so that every commit from 25901d224 to 04ce6db9d carries the correct rows. Also fold 0cc247005's Commands.cpp re-lining back to where those rows went stale, so ec8ce477c's window passes too. After the restack, run the checker on every commit whose App/, MCP/ or inventory changed, not only at the tip. Correct P3.6's 'the inventory check passes' wherever it does not hold.

### DESCRIPTOR-2 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/Commands.cpp:1088`, commit `25901d224`
- **Quote:** setText(tr("Morph %1 elements to %2").arg(elements.size()).arg(elements.constFirst()->translatedName()));
- **Problem:** The morph command's undo text should name the type the elements become, but %2 is filled from the first old element's name. Morphing three And gates to Or puts "Morph 3 elements to And" in the undo stack and Edit menu. The bug predates the branch (02c used objectName(), the same old name). 25901d224 rewrote this line, turning objectName() into translatedName(), and kept the wrong source. The target type, m_newType, is available in the constructor.
- **Evidence:** At 03-element-types, App/Scene/Commands.cpp lines 1076-1088: `MorphCommand::MorphCommand(const QList<Element *> &elements, ElementType type, ...) : ... m_newType(type) { ... for (auto *oldElm : elements) { ... m_types.append(oldElm->elementType()); } setText(tr("Morph %1 elements to %2").arg(elements.size()).arg(elements.constFirst()->translatedName())); }`. At 02c, Commands.cpp line 1056 reads `.arg(elements.constFirst()->objectName())`, where objectName was the element's own translated type name. No test checks the text: `git grep -n -i "morph.*text()" 03-element-types -- Tests` finds none.
- **At the tip:** Same line at 05-semantics, App/Scene/Commands.cpp:1089.
- **Fix:** Use `.arg(ElementFactory::translatedName(type))` (or m_newType) and add a test that the undo text names the target type.
- **Verifier:** At 03-element-types, App/Scene/Commands.cpp:1088 reads `setText(tr("Morph %1 elements to %2").arg(elements.size()).arg(elements.constFirst()->translatedName()));`. Here `elements` is the list of old elements (ElementsCommand(elements, ...)), and the target type is the `type` parameter stored in `m_newType(type)`. So %2 names the type being replaced, not the type the elements become. At 02c, line 1056 used `.arg(elements.constFirst()->objectName())`, the old element's name as well, so the bug predates the branch; 25901d224 rewrote the line and kept the wrong source. A static `ElementFactory::translatedName(const ElementType type)` exists (ElementFactory.h:67). No ledger or plan row records the defect; PLAN_03:319 only lists the morph's undo text among the readers moved to translatedName(). The same line is at 05-semantics, Commands.cpp:1089. This is a pre-existing defect, not one the refactor introduced.
- **Corrected fix:** Change the line to `setText(tr("Morph %1 elements to %2").arg(elements.size()).arg(ElementFactory::translatedName(type)));`, which keeps the tr() context and string unchanged. Add a test that morphs And to Or and checks that the command's text() names Or.

### DESCRIPTOR-4 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/ElementTypeDescriptor.cpp:10`, commit `72534ddf6`
- **Quote:** // QMap (not QHash): registrations happen via static-inline lambdas in each
      // element's .cpp translation unit before QApplication::exec() runs, and
      // iteration order over this registry is otherwise unspecified between
      // runs/platforms unless insertion order is preserved — some serialization
      // paths rely on that.
- **Problem:** The comment describes an order and a dependency that do not exist. QMap iterates in key order and never keeps insertion order. registry() is private, and no code iterates it: of(), add() and has() are its only users, so no serialization path relies on its order. The comment predates the branch (ElementMetadata.cpp at 02c); 72534ddf6 carried it into the new descriptor file unchanged.
- **Evidence:** `git grep -n "registry()" 03-element-types -- App` lists only ElementTypeDescriptor.cpp:8 (definition), :22 (add), :27 (of), :42 (has) and the private declaration at ElementTypeDescriptor.h:214. No other code reaches the map. The same comment text is in `git show 02c-exception-boundaries:App/Element/ElementMetadata.cpp`, lines 10-15.
- **At the tip:** Unchanged at 05-semantics, ElementTypeDescriptor.cpp:10-15.
- **Fix:** State the live constraint instead, for example: a node-based map, so the descriptor references elements hold (Element::m_descriptor) stay valid as types are added; registered single-threaded at start-up.
- **Verifier:** At 03-element-types, ElementTypeDescriptor.cpp:10-15 says the QMap is used because insertion order must be preserved for 'some serialization paths'. A QMap iterates in key order and never in insertion order. `git grep -n "registry()" 03-element-types -- App MCP Tests` finds the descriptor registry's definition (:8), add (:22), of (:27) and has (:42), plus the private declaration at ElementTypeDescriptor.h:214. The other hits belong to the presenter registry in App/Presentation/ElementPresenter.cpp. Nothing iterates the map. At 02c the comment was the same (ElementMetadata.cpp:10-15) and had the same three users, so the comment predates the branch and 72534ddf6 carried it over unchanged. The real constraint is different: Element holds `const ElementTypeDescriptor &m_descriptor` (Element.h:841), and `of()` returns `reg[type]`. Node-based storage keeps those references valid when later add() calls insert other types, and a QHash would not guarantee that on rehash. The text is unchanged at 05-semantics, ElementTypeDescriptor.cpp:10-15.
- **Corrected fix:** Replace the comment with the live constraint: a node-based map, because elements keep references to their descriptor (Element::m_descriptor, returned by of()) and inserting another type must not move existing entries; filled single-threaded by the types' static registrations at start-up, then only read.

### EDIT-1 (confirmed; low; behaviour; at the tip: live)

- **Where:** `App/Scene/Scene.cpp:1679`
- **Quote:** m_lastHolder = elementOf(mouseGrabberItem());
- **Problem:** The scene stands in for Qt's lastMouseGrabberItem, but it records only elements. elementOf() maps a Connection grabber to nullptr. Qt, though, records any item that took the press, a selectable Connection included, and then turns a double-click on another item into a press. Sequence: a left press on a wire (SceneInteraction::mousePress returns false for a Connection, so Qt grabs it because Connection is ItemIsSelectable), the release, then a second press within the double-click interval and distance on an InputSwitch. Before, Qt delivered this to the switch as a press and the switch toggled. Now m_lastHolder is null, so mouseDoubleClickEvent takes the `else if (target)` branch: doubleClicked(*target) opens the inline label editor and the switch does not toggle. A button does not go down and a rotary does not step either. The commit messages (500a324a5, 8576e45c2) say the scene records the holder 'as Qt's'.
- **Evidence:** Qt 6.9.3 qtbase/src/widgets/graphicsview/qgraphicsscene.cpp mousePressEventHandler: `&& item != lastMouseGrabberItem && lastMouseGrabberItem)` turns the double-click into a press, and `lastMouseGrabberItem = item;` is set for any accepting item. 03-element-types:App/Wiring/Connection.cpp:25 `setFlag(QGraphicsItem::ItemIsSelectable);`. 03-element-types:App/Scene/SceneInteraction.cpp:54-131 returns false for a left press on a non-port item. 03-element-types:App/Scene/Scene.cpp:1679 `m_lastHolder = elementOf(mouseGrabberItem());`, and 1747-1753: `const Element *lastHolder = m_lastHolder; ... if (lastHolder && (lastHolder->scene() == this) && (target != lastHolder)) { operatePress(event); } else if (target) { doubleClicked(*target); }`. Old (02c): Qt sends the converted event to InputSwitch::mousePressEvent, which toggles. New: doubleClicked() starts the label edit. Not run: needs the TestScene slot described in coverage.
- **At the tip:** 05-semantics:App/Scene/Scene.cpp:1685 and 1753-1759 are unchanged.
- **Fix:** Record whether any item took the press, not only an element. For example, keep `QPointer<QGraphicsObject>` or a flag set from mouseGrabberItem() != nullptr together with the element. In mouseDoubleClickEvent, operate the press when the last grabber is non-null, still in this scene, and differs from the item now grabbing. Add a test with a Connection press before the double-click.
- **Verifier:** The quote is exact: 03-element-types:App/Scene/Scene.cpp:1679 has `m_lastHolder = elementOf(mouseGrabberItem());`, and elementOf() returns nullptr for any grabber that has no Element ancestor. mouseDoubleClickEvent at 1747-1753 runs operatePress() only when `lastHolder && (lastHolder->scene() == this) && (target != lastHolder)`, and otherwise calls doubleClicked(*target), which starts the label editor. A Connection does take a left press. It is `setFlag(QGraphicsItem::ItemIsSelectable)` (Connection.cpp:25, unchanged from 02c) and has no mousePressEvent override. Qt 6.9.3 QGraphicsItem::mousePressEvent (qgraphicsitem.cpp:7019) accepts a left press on a selectable item. SceneInteraction::mousePress (03:SceneInteraction.cpp:54-131) returns false for a non-port item, so the press reaches Qt. In Qt's mousePressEventHandler (qgraphicsscene.cpp:1405-1440), any accepting item becomes `lastMouseGrabberItem = item`. The release keeps it (4017), and only clearMouseGrabber() after a press nothing took (1009/1454) or removal (674) clears it. A later double-click on a different item is then turned into a press. At 02c that press reached InputSwitch::mousePressEvent (02c InputSwitch.cpp:77-84: `if (!m_locked && (event->button() == Qt::LeftButton)) { setOn(!m_isOn); ...}`), so the switch toggled and no label edit started. At 03, with a Connection as the last grabber, m_lastHolder is null, so the same gesture edits the label. A related case: press element A, then press a wire, then double-click A. Qt makes that a press (A differs from the wire), but the new code edits the label. The ledger's P3.20b row covers only 'a press nothing took' and 'the holder gone from the scene', not a grabber that is not an element. Tip: Scene.cpp at 05-semantics:1685 and 1753 are unchanged. The only 03..05 commits touching Scene.cpp are 6d41176f7 and a0b27c6b9 (IC), so it is live. A real reproduction still needs the user's double-click distance (Qt default about 5 px) between the wire and the switch. A scene event test can send the press and double-click directly.
- **Corrected fix:** Store the item Qt records, not the element. Keep the last grabber as any QGraphicsItem (for example `QGraphicsItem *m_lastGrabber`, set to mouseGrabberItem() after each press that reaches Qt). Clear it where m_lastHolder is cleared now (Scene::removeItem, at the item==m_lastHolder check near line 189) and after a press nothing took (grabber null). In mouseDoubleClickEvent, call operatePress() when that grabber is non-null, still in this scene, and not the item grabbing after the base call. Otherwise call doubleClicked() on the element. Add scene event tests for a wire press followed by a double-click on a switch, and for an element press, then a wire press, then a double-click on that element. Each must toggle.

### EDIT-2 (confirmed; low; build-ci; at the tip: fixed-later)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:1`
- **Quote:** The inventory rows of
  reportFailedPicture()'s throw and six command catches moved in the same commit.
- **Problem:** cf73bde76 removes a line above two catch sites in App/Scene/Commands.cpp (638→637, 655→654) but does not move their inventory rows. Its diff changes only the ElementAppearance, Demux and IC rows. Its message still says the six command catch rows moved. As a result, the exception-inventory check fails at cf73bde76 and at every later commit of this unit, with two more mismatches than at its parent. CI's Exception inventory workflow would fail on any of these commits checked out alone. The parent already failed on the other four Commands rows and on the ICRegistry row, a breakage that starts at 40f56dd26, outside this unit.
- **Evidence:** `python3 -I Scripts/check_exception_inventory.py` on a git-archive export of cf73bde76^ (d7c3d4195) reports 10 mismatches: Commands.cpp:1113/1451/1740/1762 plus the ICRegistry row. At cf73bde76 it reports 14, adding `App/Scene/Commands.cpp:637: a catch site the inventory's 'Catch sites' table does not hold`, `:654 ...`, and `App/Scene/Commands.cpp:638: in the inventory's 'Catch sites' table, but no catch site is there`, `:655 ...`. All 11 unit commits fail the check. `git show cf73bde76 --stat` shows `.claude/EXCEPTION_INVENTORY.md | 6 +-` (3 rows). At 03-element-types the check passes: 'The inventory holds every site: 124 throw, 53 catch, 94 guardedSlot'.
- **At the tip:** Fixed at the tip by 0cc247005 ('re-line the exception inventory's BeWavedDolphin and Commands rows after the restack') and ec8ce477c ('re-line the ICRegistry rows the restack left at their pre-fix lines'). Only bisected commits are affected.
- **Fix:** When the stack is next rewritten, fold the Commands.cpp row moves into cf73bde76 (and the ICRegistry row into 40f56dd26) so that each commit passes check_exception_inventory.py and the commit message matches its diff.
- **Verifier:** I re-ran the check on git-archive exports. `python3 -I Scripts/check_exception_inventory.py` on cf73bde76^ reports 10 mismatch lines: Commands.cpp 1113/1451/1740/1762 vs rows 1116/1458/1745/1767, plus ICRegistry 104 vs 96. On cf73bde76 it adds `App/Scene/Commands.cpp:637`/`:654` 'a catch site the inventory ... does not hold' and `:638`/`:655` 'in the inventory ... but no catch site is there', 14 lines in all. cf73bde76's Commands.cpp diff removes `elm->update();` at line 504, which shifts the UpdateCommand catches by one. Its inventory diff changes only three rows: ElementAppearance.cpp:338→335, and the Demux and IC rows renamed to loadState(). The message nevertheless says 'The inventory rows of reportFailedPicture()'s throw and six command catches moved in the same commit'. Later commits still fail: 04ce6db9d has 18 Commands/ICRegistry mismatch lines, and ec8ce477c itself still has 16 Commands ones. 03-element-types passes ('124 throw, 53 catch, 94 guardedSlot'). The fixing commits 0cc247005 (Commands rows) and ec8ce477c (ICRegistry rows) are ancestors of 03-element-types itself, not in 03..05. So the defect is limited to the intermediate commits (117 commits from cf73bde76^ to 0cc247005^) and to cf73bde76's message, which its diff contradicts. Plan 4's ledger (05:LEDGER_04 line ~287) records the ICRegistry re-line. Plan 3's ledger names neither 0cc247005 nor ec8ce477c. CI runs the check on pushed tips only, so the failure exists only for a commit checked out alone.
- **Corrected fix:** When the stack is next rewritten, fold 0cc247005's Commands.cpp row moves into the commits whose code moved each catch (cf73bde76 for the 637/654 shift, and earlier commits for the 1113/1451/1740/1762 shifts). Fold ec8ce477c's ICRegistry rows into the restacked commit that left them behind. Each commit then passes check_exception_inventory.py and cf73bde76's message matches its diff. Until then, record the two re-line commits in plan 3's ledger.

### GOLDENS-2 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:31`, commit `8a98e3127`
- **Quote:** The strings golden loses "Change appearance" (plan 2's removal).
- **Problem:** 8a98e3127's message says its strings golden edit removes "Change appearance" (plan 2's removal). The diff actually removes 'ElementEditor\tC6' and 'ElementEditor\tC7', the leftovers of P3.9a (b6d0f855a). No bare "Change appearance" line was in the golden at 02c or at 8a98e3127^; both have only 'Change appearance to ...', and it stays. The records disagree too: ledger P3.9a (line 31) and b6d0f855a's message say "Strings golden: nine lines gone" / "their nine lines leave the golden", but b6d0f855a's diff removes seven. The rule that every golden change is named by its cause is broken in both places.
- **Evidence:** `git show 8a98e3127 -- Tests/Integration/TranslatableStrings/strings.txt` shows only `-ElementEditor	C6` and `-ElementEditor	C7`. `git show <ref>:Tests/Integration/TranslatableStrings/strings.txt | grep -n 'Change appearance'` at 02c-exception-boundaries and at 8a98e3127^ shows only 'ElementEditor	Change appearance to ...' and 'QObject	Change appearance to ...', both kept. `git show b6d0f855a -- strings.txt` removes 7 lines (A6, B6, D6, E6, F6, G6, Tone:). Ledger line 31: 'Strings golden: nine lines gone.'
- **At the tip:** 8a98e3127, b6d0f855a and the ledger row are unchanged in 05-semantics' history.
- **Fix:** After folding the C6/C7 removal into b6d0f855a (GOLDENS-1), drop the 'Change appearance' sentence from 8a98e3127's message, or reword it to name the actual cause if the hunk stays. Keep P3.9a's 'nine lines gone' true by making b6d0f855a's diff remove nine lines.
- **Verifier:** 8a98e3127's message says: 'The strings golden loses "Change appearance" (plan 2's removal).' Its diff of strings.txt removes only 'ElementEditor\tC6' and 'ElementEditor\tC7'. I ran `git show <ref>:Tests/Integration/TranslatableStrings/strings.txt | grep -n 'Change appearance'` at 02c-exception-boundaries, at 8a98e3127^ and at 8a98e3127. Every ref has only 'ElementEditor\tChange appearance to ...' and 'QObject\tChange appearance to ...', and both are kept. The golden never lost a line named "Change appearance", so the stated cause does not match the change. The other side holds too: b6d0f855a's message ('their nine lines leave the golden') and ledger line 31 (P3.9a, 'Strings golden: nine lines gone.') claim nine lines, but its diff removes seven. This breaks the rule that every golden change is named by its cause, in two places.
- **Corrected fix:** Together with GOLDENS-1's fold, make b6d0f855a remove all nine lines, so its message and P3.9a become true. Then remove the 'Change appearance' sentence from 8a98e3127's message, because after the fold that commit no longer changes the golden. If the hunk stays in 8a98e3127 instead, name its real cause there: the leftovers of P3.9a's C6 and C7.

### GOLDENS-3 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Integration/TestElementBodySnapshot.cpp:387`, commit `3021f6309`
- **Quote:** add(ElementType::Node, nodeStates());
- **Problem:** The body harness pins only the latches and flip-flops in both themes (themed=true). The wireless node's indicator is painted in the theme's m_connectionUnknown, Inactive, Active or Error colour, and those differ between Light and Dark. So the node's Tx/Rx bodies are pinned only in Light. 4ec68fc80 then deliberately changed the Dark behaviour: the indicator now takes its colour from the theme it is drawn in and follows a theme switch at once. No golden or test checks that change: no test in Tests/ draws a wireless node under Theme::Dark (TestWirelessNode checks the Carried value and a repaint only). A presenter that ignored context.theme for the indicator, for example reading ThemeManager at the level's last change as before, would pass the whole suite.
- **Evidence:** ThemeManager.cpp at 03: Light m_connectionInactive=Qt::darkGreen, m_connectionActive=Qt::green, m_connectionUnknown=(140,140,140). Dark: (65,150,130), (115,255,220), (160,160,160). PicturePresenters.cpp NodePresenter::paintOverlay: `case Status::Active: color = context.theme.m_connectionActive;`. TestElementBodySnapshot.cpp:380-383 passes `true` for the six memory types only. The files at 03 that use both Theme::Dark and WirelessMode are TestElementBodySnapshot.cpp (Node is not themed there) and TestScene.cpp, whose wireless tests use no theme. Commit 4ec68fc80: 'The indicator's and the hint's colours are read from the theme they are drawn in, so they follow a theme switch at once'.
- **At the tip:** At 05-semantics, TestElementBodySnapshot.cpp:438 still has `add(ElementType::Node, nodeStates());` with no themed flag, and no test there draws a node in Dark.
- **Fix:** Pin the Node case in both themes (add(ElementType::Node, nodeStates(), true), which adds Node_dark.png and a 'T Node_dark' block). Alternatively, add a presenter test that draws a Tx node in Dark and checks the indicator's pixel colour against the Dark theme's connection colours. Break it once by having the overlay read ThemeAttributes of the Light theme.
- **Verifier:** TestElementBodySnapshot.cpp:387 at 03 reads `add(ElementType::Node, nodeStates());`. themed defaults to false, and only the six memory types pass true (lines 380-383), so themesOf() pins Node in Light only. drawBody() calls element->paint(), which reaches NodePresenter::paintOverlay (PicturePresenters.cpp:328-353 at 03). paintOverlay picks `context.theme.m_connection*`, and those colours differ between the themes: Light (140,140,140), darkGreen, green; Dark (160,160,160), (65,150,130), (115,255,220) (ThemeManager.cpp:159-161 and 204-206). 4ec68fc80 and the P3.13d row name 'the colours come from the theme drawn in' as a deliberate difference. None of the fifteen mutations listed there makes the indicator read another theme. I searched every test at 03 that uses Theme::Dark for WirelessMode or ElementType::Node and found: TestElementBodySnapshot (Node not themed); TestMainWindowGui (testThemeSwitching has no node, and the node in testChangeDelay is not drawn); TestScene (its wireless tests set no theme). TestElementPainter's theme tests draw only a DFlipFlop. So nothing checks the new behaviour. At 05-semantics line 438 is still `add(ElementType::Node, nodeStates());`, and the only later change to the harness is b78c7ee63.
- **Corrected fix:** Pin Node in both themes: `add(ElementType::Node, nodeStates(), true)`. This regenerates Node_dark.png and adds the 'T Node_dark' block, and the commit names that cause. Break it once: make NodePresenter::paintOverlay take its colours from attributes of Theme::Light (or from ThemeManager's current theme) and show that it fails. Alternatively, extend TestElementPainter::testAnElementIsDrawnWhollyInTheThemeHanded with a Tx node carrying Active, drawn in each theme while the other is current.

### GOLDENS-5 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/README.md:21`, commit `4b04c3809`
- **Quote:** | `fuzz_old_format`  | `FuzzOldFormat.cpp`   | The pre-4.1 flat binary path (`Element::loadOldFormat`) and its per-version / per-element-type branches. |
- **Problem:** The rename edited this row from `GraphicElement::loadOldFormat` to `Element::loadOldFormat`, but no such member exists. The function is `ElementSerializer::loadOldFormat`, and it was `GraphicElementSerializer::loadOldFormat` at 02c. The rename carried a wrong owner forward instead of naming the real one.
- **Evidence:** `git grep -n loadOldFormat 03-element-types -- App` gives only ElementSerializer.cpp:245/367 and ElementSerializer.h:75 (`static void loadOldFormat(Element &element, ...)` in class ElementSerializer). At 02c: GraphicElementSerializer.cpp:240 `void GraphicElementSerializer::loadOldFormat(...)`. `git diff 02c-exception-boundaries 03-element-types -- Tests/Fuzz/README.md` shows the line rewritten to `Element::loadOldFormat`.
- **At the tip:** 05-semantics:Tests/Fuzz/README.md:21 still reads `Element::loadOldFormat`.
- **Fix:** Name `ElementSerializer::loadOldFormat` in the row, in 4b04c3809, where the line was rewritten.
- **Verifier:** `git show 4b04c3809 -- Tests/Fuzz/README.md` rewrites row 21 from `GraphicElement::loadOldFormat` to `Element::loadOldFormat`. `git grep -n loadOldFormat 03-element-types -- App MCP` finds only ElementSerializer.cpp:245/367 and ElementSerializer.h:75 (`static void loadOldFormat(Element &element, ...)` in class ElementSerializer). No Element member has that name. The wrong owner was already wrong at 02c: the function was GraphicElementSerializer::loadOldFormat (GraphicElementSerializer.cpp:240), not a GraphicElement member. The rename touched the line and carried the error forward instead of naming the real owner. At 05-semantics, README.md:21 still reads `Element::loadOldFormat` and the function is still ElementSerializer::loadOldFormat. Aside: the same rename left ElementSerializer.h:5 reading 'reads/writes a Element'.
- **Corrected fix:** In 4b04c3809, where the row was rewritten, name `ElementSerializer::loadOldFormat`, then restack the later branches.

### HIST-04 (confirmed; low; build-ci; at the tip: live)

- **Where:** `CMakeLists.txt:878`, commit `3617c558a`
- **Quote:** -add_test(NAME TestElementBodySnapshot COMMAND test_wiredpanda TestElementBodySnapshot WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
- **Problem:** 3617c558a ("build: put plan 3's tests in sorted order") is a cleanup commit. It fixes the unsorted registrations six earlier plan-3 commits made:
  - 3021f6309 put TestElementBodySnapshot among the MCP handler tests.
  - cf73bde76, 90eb3a560, 8fd29d42d, 4ec68fc80 and 81f812514 placed TestElementChanges, TestElementPresenters, TestElementPictures, TestElementOutline and TestElementPainter out of order in CMakeSources.cmake and add_test.

  It was never folded into those commits, although the ledger says the audit's "test list order" fix was folded into the rows' commits. It is the one code commit of the plan that no ledger row cites.

  5ee8c5181 is likewise a later test-only commit. It adds the checks that P3.12a's commit 90eb3a560 claims ("A program that never installs them stops at a debug assertion"). Its own message says the row's claim "was a probe, not kept".
- **Evidence:** - `git show 3617c558a`: moves the add_test lines of TestElementBodySnapshot, TestElementPainter, TestElementPictures, TestElementPresenters and TestElementOutline, and the CMakeSources.cmake entries of TestElementPainter/TestElementPresenters.
  - `for h in <code commits>; grep -c h LEDGER_03` reports only `NOT IN LEDGER: 3617c558a build: put plan 3's tests in sorted order`.
  - Ledger line 170 lists "test list order" among the audit fixes. Lines 175-176: "the audit's fixups folded into their rows' commits (autosquash, seven messages reworded to match)".
- **At the tip:** The registrations are sorted at the tip; the unsorted inserts and the separate cleanup commit remain in 05-semantics's history.
- **Fix:** Fold each hunk of 3617c558a into the commit that added that registration, and fold 5ee8c5181 into 90eb3a560. Otherwise, cite them in the ledger's rows and stop saying the fixes were folded.
- **Verifier:** `git show 3617c558a` moves the add_test lines of TestElementBodySnapshot, TestElementPainter, TestElementPictures, TestElementPresenters and TestElementOutline, and the CMakeSources.cmake .cpp/.h entries of TestElementPainter and TestElementPresenters. `git log -S` gives the commits that added each registration: 3021f6309, cf73bde76, 90eb3a560, 8fd29d42d, 4ec68fc80 and 81f812514. Scanning every non-docs commit against the ledger, 3617c558a is the only one the ledger never cites. The audit line (L165-170) lists 'test list order' among the fixes, and L175 says the fixups were folded into their rows' commits. 5ee8c5181's message: 'P3.12a's row says a debug build stops ... but that was a probe, not kept'. It adds the tests that 90eb3a560's message implies; it is cited in P3.12a's row, but it is an unfolded audit fixup. Minor point: TestElementBodySnapshot's add_test at 3021f6309 is alphabetically placed within the MCP handler block, so only its block is wrong. The CMakeSources.cmake order, which CLAUDE.md requires sorted, was violated by 90eb3a560 and 81f812514.
- **Corrected fix:** Fold each hunk of 3617c558a into the commit that added that registration (3021f6309, cf73bde76, 90eb3a560, 8fd29d42d, 4ec68fc80, 81f812514), and fold 5ee8c5181 into 90eb3a560. Failing that, cite both in the ledger's rows and correct the 'folded' log line.

### HIST-05 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/Element.cpp:160`, commit `4931c7547`
- **Quote:** Q_ASSERT_X(false, "Element::setParam()", "a value not of its parameter's kind");
- **Problem:** 4931c7547 is typed "test:" and its message describes only the shared test helpers. It also changes the application's contract: Element::setParam() now asserts on a value of another kind, where it silently returned false before, and Element.h's documentation is rewritten to call this a broken invariant. The message only says "one passed an int, which setParam() refuses as another kind", which reads as existing behaviour.

  The ledger confirms this was the second session's fix, folded into the commit ("a value of another kind passed to setParam() was a silent no-op...; it asserts now, folded into 4931c7547"). The message was not reworded, so the commit's subject and body do not name its one App change. 04ce6db9d later relies on it ("as a value of another kind became in P3.23a").
- **Evidence:** `git show 4931c7547 -- App` shows the Element.cpp hunk:
  - `-    if ((spec == nullptr) || (value.index() != spec->defaultValue.index())) {`
  - `+    if (spec == nullptr) {` ... `+        Q_ASSERT_X(false, "Element::setParam()", "a value not of its parameter's kind");`

  Element.h's \returns is rewritten to "A value of another kind than the parameter's is a broken invariant: it asserts, and a release build changes nothing." The message (`git show -s 4931c7547`) mentions no App change. Ledger: "the second session's review of P3.23a: a value of another kind passed to `setParam()` was a silent no-op, which §3.15 forbids; it asserts now, folded into `4931c7547`".
- **At the tip:** The commit is unchanged in 05-semantics's history.
- **Fix:** Reword 4931c7547: say that setParam() now asserts on a value of another kind (and why), and either use a refactor type or split the App change into its own commit ahead of the helper change.
- **Verifier:** `git show 4931c7547 -- App` changes Element.cpp from `if ((spec == nullptr) || (value.index() != spec->defaultValue.index())) { return false; }` to a separate branch with `Q_ASSERT_X(false, "Element::setParam()", "a value not of its parameter's kind");`. It also rewrites Element.h's \returns to call this a broken invariant. The commit is typed `test:` and its message describes only the helpers; 'one passed an int, which setParam() refuses as another kind' reads as existing behaviour. The ledger confirms the assertion was the second session's fix, 'folded into `4931c7547`', and the message was not reworded. Line correction: at 03-element-types the assert is at App/Element/Element.cpp:202, not 160 (160 is its line at 4931c7547); at 05-semantics it is line 203.
- **Corrected fix:** Reword 4931c7547: name that Element::setParam() now asserts on a value of another kind, as a broken invariant per §3.15, with a release build changing nothing. Better, split that App change into its own refactor/fix commit ahead of the helper change.

### HIST-06 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Unit/Factory/TestElementFactory.cpp:447`, commit `704104c33`
- **Quote:** // A kind updateLogic() computes has its logic (KernelLogic), or, until its family's subclass goes (P3.23), a
      // subclass that computes it;
- **Problem:** 704104c33 added a transitional comment and escape hatch for while families still had subclasses: a kind may lack KernelLogic if the element has its own class (`QVERIFY2(KernelLogic::of(kind) || ownClass, key)`). P3.23 finished at 67b700ce5 ("Element is left with one subclass, the IC"). The IC's kind, Instance, is handled in the branch before this one, so `ownClass` can no longer be true here. The check is meant to say that every computed kind has its logic; it still carries dead slack. The comment states history and a plan ID ("until its family's subclass goes (P3.23)"), against the rule that comments state live constraints with no IDs. The other transitional "(P3.23)" comments 704104c33 and 8926ce3a9 added were removed along the way; this one was missed.
- **Evidence:** `git grep -n 'public Element\b' 03-element-types -- App MCP` gives only `App/Element/IC.h:31: class IC : public Element`. In TestElementFactory.cpp at 03-element-types:
  - `460: const bool ownClass = (element->metaObject() != &Element::staticMetaObject);`
  - `465: QVERIFY2(KernelLogic::of(kind) || ownClass, key);`, inside the else of `if (KernelLogic::isSource(kind) || (kind == KernelKind::None) || (kind == KernelKind::Instance))`.

  Scanning each commit's added comments for plan IDs shows 704104c33 and 8926ce3a9 adding "until those go (P3.23)" comments in App, gone by the tip; this test comment survives.
- **At the tip:** 05-semantics:Tests/Unit/Factory/TestElementFactory.cpp:447 still holds the comment.
- **Fix:** In the commit that removes the last family subclass (67b700ce5), drop `ownClass` and assert `QVERIFY2(KernelLogic::of(kind), key)`. Reword the comment to the live rule, with no plan ID.
- **Verifier:** At 03-element-types, Tests/Unit/Factory/TestElementFactory.cpp:447-448 reads 'or, until its family's subclass goes (P3.23), a subclass that computes it'. Line 460 computes `ownClass` and line 465 asserts `QVERIFY2(KernelLogic::of(kind) || ownClass, key);` in the else branch of `if (KernelLogic::isSource(kind) || (kind == KernelKind::None) || (kind == KernelKind::Instance))`. In App and MCP only `class IC : public Element` remains (IC.h:31), and IC's descriptor sets `kernel = KernelKind::Instance` (IC.cpp:37), so `ownClass` cannot be true in that branch: the escape is dead slack. 67b700ce5's message says 'Element is left with one subclass, the IC.' The comment carries history and a plan ID, against PLAN_rules 'Comments state live constraints, with no history'. At 05-semantics, lines 447, 460 and 465 are unchanged; its only later touch, 9f168bd01, leaves them.
- **Corrected fix:** In 67b700ce5, drop `ownClass`, assert `QVERIFY2(KernelLogic::of(kind), key)`, and reword the comment to the live rule without the plan ID.

### HIST-07 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:97`, commit `590ac9737`
- **Quote:** `3d8c16258`, its place on this branch, differs from them only by P2.102's two sink calls
- **Problem:** The ledger's last entry says "every hash cited re-mapped in every commit and message" (2026-12-10). Two citations still name commits off the branch as if they were on it:
  - P3.27's notes call 3d8c16258 "its place on this branch". Neither 03-element-types nor 02c holds it; the commit with its subject on the branch is a85e40cb9.
  - The header (line 11) and the creation log (line 107) give the branch base as "from 02c-exception-boundaries at 11f7685b4". 11f7685b4 is not on 02c-exception-boundaries: its subject's commit there is c35e048de, and the branch now starts at c740be374. P3.9j's "against the base 11f7685b4" is a measurement and may stand.
- **Evidence:** - `git merge-base --is-ancestor 3d8c16258 03-element-types` fails (my ancestor scan lists `3d8c16258 docs: record P3.25, the guide read again and the release notes drafted` as not an ancestor). `git log --format='%h %s' 03-element-types | grep 'record P3.25'` gives `a85e40cb9`.
  - `git merge-base --is-ancestor 11f7685b4 02c-exception-boundaries` gives offbase. `git log 02c-exception-boundaries | grep 'rebased onto P2.97'` gives `c35e048de`. `git rev-parse --short 03-element-types~158` gives `c740be374`.
- **At the tip:** The 05-semantics copy of LEDGER_03_element_types.md is identical (lines 11, 97 and 107 unchanged).
- **Fix:** Re-map 3d8c16258 to a85e40cb9 in P3.27's notes. State the base as c740be374 (or say 11f7685b4 was the base at creation, before the restacks).
- **Verifier:** 3d8c16258, 11f7685b4 and 2ca08484e are ancestors of neither 03-element-types nor 02c-exception-boundaries. On the branch, the commit with 3d8c16258's subject ('docs: record P3.25, the guide read again and the release notes drafted') is a85e40cb9. The ledger at L97 still calls 3d8c16258 'its place on this branch'. 2ca08484e is explicitly marked as held by no branch, so that one is fine. 11f7685b4's subject ('docs: record the exception boundaries rebased onto P2.97 and P2.98...') is c35e048de on 02c. The merge base with 02c, and 02c's tip, is c740be374. The header L11 states the base as `11f7685b4` as a current fact, and so does the creation log L107. L40's 'against the base 11f7685b4' is a measurement citation and may stand. This contradicts L248's 'every hash cited re-mapped in every commit and message'. The 05-semantics copy has the same lines: no diff, 4 matching lines.
- **Corrected fix:** Re-map 3d8c16258 to a85e40cb9 at L97. At L11 give the current base c740be374. At L107, either re-map 11f7685b4 to c35e048de or say it was the base at creation, before the restacks.

### PARAMS-1 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:274`, commit `40f56dd26`
- **Quote:** /// Returns \a stored, a file's value, as \a spec's kind, as the old loaders read it: nothing for a number that does not
  /// read as one; for a flag, a string or a bit array, whatever QVariant converts the value to.
- **Problem:** The comment says fromVariant() reads a value 'as the old loaders read it: nothing for a number that does not read as one'. ElementSerializer.h:66-68 says the same. That is not what the old int and delay loaders did. They took an unreadable value as 0 and applied it: Node set None, InputRotary selected output 0, and the clock set its delay to 0. The new code drops the value and keeps the element's current one. The ledger (P3.10) names only the clock's delay. TestParameters even asserts the new behaviour, which differs from the old loader on a live element.
- **Evidence:** Old, at 02c-exception-boundaries:
  - Node.cpp:202 `const int raw = map.value("wirelessMode", 0).toInt();` then setWirelessMode(...): a value that is not an int becomes None.
  - InputRotary.cpp:350 `m_currentPort = map.value("currentPort").toInt();` then setOn(true, m_currentPort): output 0 is selected.
  - Clock.cpp:162-166 `double delayValue = map.value("delay").toDouble(&ok); if (!ok) { delayValue = 0.0; }` then setDelay(0.0).

  New, at 03-element-types:
  - ElementSerializer.cpp:281-284 `const int number = stored.toInt(&ok); return ok ? std::optional<ParamValue>(number) : std::nullopt;`, and loadParameters (lines 350-352) skips the key on nullopt.
  - Tests/Unit/Elements/TestParameters.cpp:626-629: a rotary set to 1, then `loadMap(rotary, {{"currentPort", "first"}}, ...)`, then `QCOMPARE(... Position, 1)`. The old loader would have left it at 0.

  The ledger's P3.10 row says only: "dropped where the clock's delay read as 0". On a fresh element (every file load) the result is the same, so this is a wording defect, not a user-visible one.
- **At the tip:** `git log 03-element-types..05-semantics -- App/Element/ElementSerializer.cpp` is empty; the comment is at line 274 at 05-semantics.
- **Fix:** Reword both comments to say what the code does: a number that does not read as its kind is dropped, where the old int loaders (Node, rotary) and the delay loader took it as 0. The result is the same on a fresh element. Name the Node and rotary cases in P3.10 next to the delay.
- **Verifier:** The quote is exact. At 03-element-types:App/Element/ElementSerializer.cpp:274-284, fromVariant() returns std::nullopt when `stored.toInt(&ok)` or `toDouble(&ok)` fails, and loadParameters (lines 350-352) then skips setParam, so the element keeps its current value. ElementSerializer.h:66-69 makes the same 'as the old loaders read it' claim. I read the old loaders at 02c-exception-boundaries and they do something else. Node.cpp:202 `const int raw = map.value("wirelessMode", 0).toInt();` followed by setWirelessMode(...) turns an unreadable value into 0, which is None. InputRotary.cpp:349-350 `if (map.contains("currentPort")) { m_currentPort = map.value("currentPort").toInt(); }` sets 0. Clock.cpp's `if (!ok) { delayValue = 0.0; }` followed by setDelay sets 0. So all three old int and delay loaders took the value as 0 rather than dropping it. The ledger's P3.10 row names only one case: 'A file number that does not read as one is dropped where the clock's delay read as 0'. Node and rotary are not mentioned. TestParameters.cpp:624-628 at 03 asserts the new behaviour on a live rotary (set to 1, load "first", still 1), where the old loader would have given 0. On a fresh element the result is identical (the defaults are None and 0), so no file load changes. This is a wording defect only. `git log 03-element-types..05-semantics -- App/Element/ElementSerializer.cpp App/Element/ElementSerializer.h` is empty.
- **Corrected fix:** Reword both the .cpp comment and the .h \details to state the live rule without claiming it matches the old loaders: a number that does not read as its spec's kind is dropped, keeping the element's value; on a fresh element this matches the old loaders, which read it as 0. Name the node's wireless mode and the rotary's selection next to the clock's delay in P3.10's dropped-behaviour sentence.

### PARAMS-2 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/ElementSerializer.h:70`, commit `d3ce33474`
- **Quote:** * the descriptor's readOlderKeys and loaded follow.
- **Problem:** loadParameters()'s documentation names the descriptor's `loaded` hook, which 40f56dd26 added. The hook no longer exists at 03-element-types: d3ce33474 removed the field without updating this doc. The every-load rule is now `showSourceLevels()` on types that have a sourceLevel.
- **Evidence:** `git log -G 'std::function<void\(Element &element\)> loaded' 02c-exception-boundaries..03-element-types -- App/Element/ElementTypeDescriptor.h` lists 40f56dd26 (which added it) and d3ce33474 (which removed it). `git grep -n '\bloaded\b' 03-element-types -- App/Element/ElementTypeDescriptor.h` finds no such member. ElementSerializer.cpp:359-362 at 03 ends loadParameters with `if (descriptor.sourceLevel) { element.showSourceLevels(); }`.
- **At the tip:** The line is still at ElementSerializer.h:70 at 05-semantics.
- **Fix:** Replace 'readOlderKeys and loaded follow' with 'readOlderKeys follows, and an input type (sourceLevel) drives its levels on its outputs'.
- **Verifier:** At 40f56dd26, ElementTypeDescriptor.h:71 has `std::function<void(Element &element)> loaded{};`, and ElementSerializer.cpp:345-346 calls it. d3ce33474 removes that member (`-    std::function<void(Element &element)> loaded{};`), and its commit message says 'the descriptor's loaded hook, with no type left using it, goes'. At 03-element-types, `git grep -w loaded` on ElementTypeDescriptor.h finds nothing, while ElementSerializer.h:70 still reads ' * the descriptor's readOlderKeys and loaded follow.' loadParameters actually ends with `if (descriptor.sourceLevel) { element.showSourceLevels(); }` (ElementSerializer.cpp:358-361). The same stale text is at 05-semantics:ElementSerializer.h:70.
- **Corrected fix:** Replace 'the descriptor's readOlderKeys and loaded follow' with 'the descriptor's readOlderKeys follows; then, whatever the version, an input type (one with a sourceLevel) shows its levels on its outputs (Element::showSourceLevels())'.

### PARAMS-3 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzRoundTrip.cpp:70`, commit `e70eadaf9`
- **Quote:** /// Returns whether \a a and \a b are the same value, a NaN the same as a NaN: a volume takes any value, and a file can
  /// hold a NaN one, which reads back as itself.
- **Problem:** e70eadaf9 made the volume's spec refuse a value that is not finite, so a file's NaN volume now loads as the default. Every other double parameter (the clock's frequency and delay, the buzzer's frequency) also refuses non-finite values. No element can hold a NaN any more, so this comment is false and the NaN branch of sameValue() is dead. The harness comment was written in 40f56dd26 and was not updated when e70eadaf9 changed the rule.
- **Evidence:** App/Element/AudioOutput.cpp:38-41 at 03: `// A volume that is not finite is refused, leaving the volume as it was: a file's loads as the default` and `return std::isfinite(volume) ? std::optional<ParamValue>(volumeTaken(volume)) : std::nullopt;`. TestParameters.cpp:645-653 asserts that infinity and NaN from a file load as the default. The clock's frequency and delay (Clock.cpp:55-59, 69-72) and the buzzer's frequency (Buzzer.cpp:47-49) refuse non-finite values too.
- **At the tip:** The text is unchanged at FuzzRoundTrip.cpp:70 at 05-semantics.
- **Fix:** Either remove the NaN special case and compare with `a == b`, or reword the comment to state the live constraint: no parameter takes a non-finite value, and the NaN case only guards a future spec that would. Rerun the harness smoke test (`-runs=1`) after the change.
- **Verifier:** The quote at 03-element-types:Tests/Fuzz/FuzzRoundTrip.cpp:70-71 is exact. There are five double parameters at 03, and every one refuses a non-finite value in its accept function: the volume (AudioOutput.cpp:30-44, `std::isfinite(volume) ? ... : std::nullopt`, used by both Buzzer and AudioBox), the buzzer's frequency (Buzzer.cpp:48, `std::isfinite(frequency) && (frequency > 0.0)`), the clock's frequency (Clock.cpp:55-59, `std::isfinite(frequency) && ...`) and the clock's delay (Clock.cpp:69-74, `if (!std::isfinite(delay)) return std::nullopt;`). Element::setParam (Element.cpp:194-217) always applies accept, and every loader path goes through it: loadParameters, readBeforeMap and readOlderKeys. restoreParam bypasses accept, but its only callers are updatePortsProperties (which uses accept's own result), resetSimState (spec defaults) and the rotary's Position. None of these produces a NaN double. So no element can hold a NaN. The comment's 'a volume takes any value ... reads back as itself' is false, and the NaN branch of sameValue() is dead. e70eadaf9 introduced the refusal and its test (TestParameters.cpp:645-653), but it did not touch FuzzRoundTrip.cpp. The ledger only records the harness's NaN handling as of P3.10 ('a NaN volume equal to itself'), which was true then. It records no open row for this. The comment is unchanged at 05-semantics:FuzzRoundTrip.cpp:70.
- **Corrected fix:** Preferred fix: remove sameValue() and compare with `a == b`, since no parameter takes a non-finite value. Then rebuild the harness in the fuzzer preset and run its `-runs=1` smoke test, as CLAUDE.md requires for a changed harness. If the guard is kept as a safety net, reword the comment to the live constraint: every double parameter's accept refuses a non-finite value, so this case only guards a future spec that might not.

### PARAMS-4 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestInputRotary.cpp:613`, commit `1aa21b242`
- **Quote:** // mousePressEvent()'s "!m_locked && button==LeftButton" guard is the one place that
      // actually respects the lock
- **Problem:** 1aa21b242 moved the inputs' lock into the parameter store (ParamId::Locked) and removed m_locked. Five test comments still name the removed member as where the lock is kept and checked. This one also says the lock is checked in one place, an element's mousePressEvent(). At 03 the lock is checked in Scene's press and release handlers and in ClockTiming. That breaks the rule that comments state live constraints.
- **Evidence:** `git grep -n m_locked 03-element-types -- Tests App` finds only comments:
  - Tests/Unit/Elements/TestInputElements.cpp:204 "deliberately ignores m_locked"
  - Tests/Unit/Elements/TestInputRotary.cpp:425 "deliberately ignores m_locked -- only mousePressEvent()'s interactive path checks the lock"
  - TestInputRotary.cpp:613 (quoted)
  - TestInputRotary.cpp:689 "bare m_locked"
  - TestInputRotary.cpp:712 "since m_locked is true"

  The same comments existed at 1aa21b242 (lines 213, 439, 552, 625, 648). At 03 the lock is checked at App/Scene/Scene.cpp:1629, 1681 and 1729 and at App/Element/ClockTiming.cpp:56 (`element.isLocked()`). Element.cpp:149 `bool Element::isLocked() const { return hasParam(ParamId::Locked) && param<bool>(ParamId::Locked); }`.
- **At the tip:** All five comments are still present at 05-semantics (git grep m_locked 05-semantics -- Tests).
- **Fix:** Reword the five comments to name the lock parameter (ParamId::Locked, isLocked()) and its real check sites: the scene's press and release handling, and the clock's timing. For example: 'setOn() is the programmatic API and ignores the lock; only the scene's pointer and key handling checks isLocked()'.
- **Verifier:** `git grep -n m_locked 03-element-types -- Tests App MCP` finds only test comments, at TestInputElements.cpp:204 and TestInputRotary.cpp:425, 613, 689 and 712. The member itself went in 1aa21b242: `git grep m_locked 1aa21b242~1 -- App` finds ElementInput.h:105 `bool m_locked = false;`, and the same grep at 1aa21b242 finds none. The lock is now ParamId::Locked, read through Element::isLocked() (Element.cpp:149). The comments at 425 and 613 and in TestInputElements also say an element's mousePressEvent() is the only place the lock is checked. At 03, no element has a mousePressEvent: in App/Element only ElementLabel defines one. The lock is checked in Scene::operateTriggered (Scene.cpp:1629, key triggers), in the scene's press (1681) and release (1729) handlers, and in ClockTiming.cpp:56. So 'the one place' is wrong twice over. Line 689 ('bare m_locked') and line 712 ('since m_locked is true') only name the removed member. They are still stale, though less misleading. All five are unchanged at 05-semantics (same grep).
- **Corrected fix:** Reword the five comments to name the lock parameter (ParamId::Locked, isLocked()/setLocked()) and its real check sites. For example: 'setOn() is the programmatic API and ignores the lock; the scene checks isLocked() on a pointer press or release and on a key trigger, and a locked clock does not tick (ClockTiming)'. At 689, say 'the bare lock flag'. At 712, say 'since the lock is set'.

### PERF-1 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/SceneItemRegistry.h:95`
- **Quote:** /// The registered items of each kind in id order, for nextOfKind().
      std::map<int, ItemWithId *> m_elementsInIdOrder;
- **Problem:** a749785bf made m_elementsInIdOrder the source of Scene::unsortedElements() through the new elementsInIdOrder(). Its size, compared with m_countedElements, now decides whether the registry or the scene walk gives the element list. The member's comment still says the map exists only for nextOfKind(). Someone editing the order map's upkeep (forgetOrder, registerItem) would not learn from the comment that Scene::elements() and unsortedElements() now depend on it, or that a release build has no check of that order.
- **Evidence:** git show a749785bf -- App/Scene/SceneItemRegistry.h adds elementsInIdOrder(), which reads m_elementsInIdOrder, but leaves the member's comment unchanged. 03-element-types:App/Scene/SceneItemRegistry.cpp:43-54 builds the list from m_elementsInIdOrder and returns std::nullopt when its size differs from m_countedElements. 03-element-types:App/Scene/Scene.cpp:382-399 (unsortedElements) uses that list and checks it against elementsByStacking() only under Q_ASSERT, so in debug builds alone.
- **At the tip:** git log --oneline 03-element-types..05-semantics -- App/Scene/SceneItemRegistry.h prints nothing, so the comment is unchanged at 05-semantics.
- **Fix:** Name both users in the comment, for example: "The registered items of each kind in id order: nextOfKind() restacks by it, and elementsInIdOrder() gives Scene::unsortedElements() the elements in stacking order from it."
- **Verifier:** The quote is exact. 03-element-types:App/Scene/SceneItemRegistry.h:95-96 reads "/// The registered items of each kind in id order, for nextOfKind()." above "std::map<int, ItemWithId *> m_elementsInIdOrder;". `git show a749785bf -- App/Scene/SceneItemRegistry.h` shows the commit adding only the includes and the elementsInIdOrder() declaration (header line 55). It leaves the member comment as it was. SceneItemRegistry.cpp:43-54 at 03-element-types builds the list from m_elementsInIdOrder and returns std::nullopt when its size differs from m_countedElements.size(). Scene.cpp's unsortedElements() uses that list, so Scene::elements() does too, and it checks the order against elementsByStacking() only through Q_ASSERT. That check runs in debug builds only, as its own comment says. The member therefore has a second user, the scene's element list, which its comment does not name. The finding is minor and the comment is incomplete rather than false, but it breaks the rule that comments state live constraints. The ledger's P3.9j row records a749785bf as done and does not mention the comment. At the tip, `git log --oneline 03-element-types..05-semantics -- App/Scene/SceneItemRegistry.h App/Scene/SceneItemRegistry.cpp` prints nothing, and 05-semantics:App/Scene/SceneItemRegistry.h still holds "for nextOfKind()", so the finding is live. The proposed fix is sound. A shorter version that keeps the stacking claim where it lives (Scene::unsortedElements() and restack()) would also do: "for nextOfKind() and elementsInIdOrder(), the scene's element list".
- **Corrected fix:** Change the comment at SceneItemRegistry.h:95 to name both readers, for example: "/// The registered items of each kind in id order: nextOfKind() reads them, and elementsInIdOrder() gives Scene::unsortedElements() the elements from them, so this order must match the scene's stacking (Scene::restack())."

### PLAIN-1 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/Element.h:47`, commit `04ce6db9d`
- **Quote:** * \brief Abstract base class for all graphical circuit elements in wiRedPanda.
   ...
   * circuit element must implement.  Concrete subclasses cover gates, flip-flops,
   * I/O elements, integrated circuits, and all other element types.
   ...
   * - Polymorphic hooks for clock frequency, audio, color, and truth-table
   *   features that only a subset of elements support.
- **Problem:** Element's class documentation still describes the model this unit removed. It says concrete subclasses cover gates, flip-flops, I/O elements and every other type, and that the base has polymorphic hooks for frequency, audio, colour and truth table. After this unit every type except IC is a plain Element defined by its descriptor. 04ce6db9d deleted the colour/frequency/audio/volume/delay/wireless accessors and has-flags; callers now use offersParam()/param<T>()/setParam(). The file brief at line 5 ('Abstract base class for all graphical circuit elements.') is also wrong: Element is instantiated directly ('new Element(constraints.type)', 'Element andGate{ElementType::And};' in tests). The ledger's P3.25 fixed the same claims in DEVELOPER_GUIDE.md but not in the header.
- **Evidence:** git show 03-element-types:App/Element/Element.h | grep -n 'Abstract base class\|Concrete subclasses\|Polymorphic hooks' -> 5, 47, 51, 61. git grep -n 'updateLogic() override' 03-element-types -- App -> only App/Element/IC.h:112, so IC is the only subclass left. git show --format= 04ce6db9d -- App/Element/Element.h removes 'void setColor(const QString &color);', 'bool hasColors() const;', 'void setWirelessMode(WirelessMode mode);' and 'bool hasWirelessMode() const;'. The ledger (P3.25, and the 2026-11-01 log line 214) records fixing these claims in the guide only. The same text is at 05-semantics:App/Element/Element.h lines 5, 47, 51 and 61.
- **At the tip:** Unchanged at 05-semantics (App/Element/Element.h:47-62).
- **Fix:** Rewrite the brief and details: Element is the one concrete element class, each type is defined by its ElementTypeDescriptor (ports, kernel, parameters, appearance), IC is the only subclass, and type-specific features are parameters reached through offersParam()/param<T>()/setParam(). Drop the 'Polymorphic hooks' bullet and fix the line-5 file brief.
- **Verifier:** The quotes match 03-element-types:App/Element/Element.h exactly, at lines 5, 47, 51-52 and 61-62. `git grep ': public Element'` at 03-element-types finds only App/Element/IC.h:31, so IC is the one subclass left. `git show 04ce6db9d -- App/Element/Element.h` removes setColor, hasColors, setWirelessMode, hasWirelessMode, setAudio and setVolume. That commit is an ancestor of 03-element-types. The ledger fixed the same claims only in DEVELOPER_GUIDE.md: P3.25 at line 95, and the log at line 214 says the guide's 'abstract base' was 'untrue since before plan 3'. No row covers the header. One nuance: the 'Abstract' wording was already wrong before plan 3, as ledger line 214 says. The 'concrete subclasses cover gates, flip-flops...' and 'Polymorphic hooks for ... audio, color' claims became wrong in this plan. A related stale comment the reviewer missed is Element.h:535: 'a clock's override gives its frequency'. No clock override exists. Clock.cpp:83 sets descriptor.genericProperties, and Element::genericProperties (Element.cpp:704-706) calls the descriptor's function. At 05-semantics, Element.h lines 5, 47, 51 and 61 are unchanged.
- **Corrected fix:** Rewrite the line-5 file brief and the class brief and details. Element is the one concrete element class, and each type is its ElementTypeDescriptor: ports, kernel, parameters, appearance slots and genericProperties. IC is the only subclass. Type-specific settings are parameters reached through offersParam(), param<T>() and setParam(). Drop the 'Polymorphic hooks' bullet. Also reword Element.h:535 to say that a type's descriptor supplies the text: an LED's colour, a clock's frequency.

### PLAIN-2 (confirmed; low; doc; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:301`, commit `04ce6db9d`
- **Quote:** // item data stores the untranslated English colour name used internally
      // by Element::setColor(); item text is the translated display name.
- **Problem:** Comments still name accessors that 04ce6db9d deleted, so a reader is sent to functions that no longer exist:
  - ElementEditor.cpp:301 names Element::setColor(). The colour is now set with setParam(ParamId::Colour, …).
  - ElementEditor.cpp:673 says 'setWirelessMode() hides the replaced port'. The mode is now set with setParam(ParamId::Wireless, …), and Node's outputAttributes/inputAttributes hide the port.
  - Commands.cpp:677's LCOV_EXCL comment justifies unreachability with 'hasWirelessMode() is purely type-based (Node always true, every other type false)'. That method is gone; the check is now offersParam(ParamId::Wireless).
- **Evidence:** git show 03-element-types:App/UI/ElementEditor.cpp | grep -n 'Element::setColor\|setWirelessMode() hides' -> 301, 673. git show 03-element-types:App/Scene/Commands.cpp | grep -n 'hasWirelessMode() is purely' -> 677. git grep -n -E 'setColor|setWirelessMode|bool hasWirelessMode' 03-element-types -- App/Element/Element.h App/Element/Element.cpp -> no output. 04ce6db9d removes the declarations ('-    void setColor(const QString &color);', '-    void setWirelessMode(WirelessMode mode);', '-    bool hasWirelessMode() const;'). git grep at 05-semantics finds all three comments: ElementEditor.cpp:301, ElementEditor.cpp:673, Commands.cpp:678.
- **At the tip:** Still present at 05-semantics: App/UI/ElementEditor.cpp:301 and :673, App/Scene/Commands.cpp:678.
- **Fix:** Reword the three comments to the current API:
  - ElementEditor.cpp:301: the colour name ParamId::Colour stores.
  - ElementEditor.cpp:673: setting ParamId::Wireless hides the replaced port.
  - Commands.cpp:677: offersParam(ParamId::Wireless), which only a Node's schema offers.
- **Verifier:** All three comments are quoted exactly at 03-element-types: App/UI/ElementEditor.cpp:301 ('by Element::setColor()'), App/UI/ElementEditor.cpp:673 ('setWirelessMode() hides the replaced port'), and App/Scene/Commands.cpp:677 ('hasWirelessMode() is purely type-based'). `git grep -E 'setColor|setWirelessMode|hasWirelessMode|hasColors'` over Element.h and Element.cpp at 03-element-types returns nothing. Commit 04ce6db9d ('the base's parameter accessors go') deletes those declarations. The snapshot the LCOV comment justifies now filters on `elm->offersParam(ParamId::Wireless)` (Commands.cpp, snapshotWirelessState). The comment's reasoning still holds: a schema offers the parameter by type alone. Only the method it names is gone. The ledger has no row for these comments. At 05-semantics all three remain: ElementEditor.cpp:301 and :673, Commands.cpp:678.
- **Corrected fix:** ElementEditor.cpp:301: 'the untranslated English colour name ParamId::Colour stores'. ElementEditor.cpp:673: 'setting ParamId::Wireless hides the replaced port (Node's port attributes)'. Commands.cpp:677: 'offersParam(ParamId::Wireless) depends only on the type's schema (only a Node offers it)'.

### PLAN-2 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:71`, commit `3617c558a`
- **Quote:** P3.7 transitive include check, P3.11 matrix, P3.12a stub and death tests, P3.12b variant cap and non-SVG test, P3.12c play order, P3.13b footprints drawn as measured, P3.13c unloaded IC drawn, P3.13d every align and distribute function, P3.10 and P3.9 wording, P3.4's plan sentence, test list order
- **Problem:** Code commit 3617c558a ("build: put plan 3's tests in sorted order", which changes CMakeLists.txt and CMakeSources.cmake) appears in no row's Commits column and is never named in the log. The audit line lists "test list order" among fixes "folded into their rows", but this one stayed a separate commit. PLAN_rules says "every commit is listed in its row", and the ledger's own rule says "The Commits column lists every commit of the item."
- **Evidence:** `git log --oneline 02c-exception-boundaries..03-element-types | grep -v ' docs'` filtered against every hash in the rows leaves only `3617c558a build: put plan 3's tests in sorted order`. `grep -n 3617c558a LEDGER_03_element_types.md` finds nothing. `git show --stat 3617c558a`: CMakeLists.txt 10, CMakeSources.cmake 8.
- **At the tip:** The ledger is the same at 05-semantics.
- **Fix:** Add 3617c558a to the Commits column of the row whose tests it sorts (or to a sub-row of the audit), and name it in the 2026-10-31 audit line.
- **Verifier:** 3617c558a ("build: put plan 3's tests in sorted order", CMakeLists.txt 10 and CMakeSources.cmake 8) is an ancestor of 03. I checked every non-docs commit in 02c..03 against the ledger text, and it is the only one the ledger never names. The audit line lists "test list order" among fixes "folded into their rows", but this one stayed a separate commit. The line number is wrong: the quote is at LEDGER_03_element_types.md:168 (the 2026-10-31 audit log line), not line 71. The ledger is the same at 05-semantics.
- **Corrected fix:** Add 3617c558a to the Commits column of the row the audit folded test list order into, and name it in the 2026-10-31 audit line (ledger line 168).

### PLAN-4 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:172`
- **Quote:** (an input Active plays), mute is per tab, and a pause works as before. **Not yet confirmed by ear**:
    the manual pass (P3.24) still has to hear every audio element, including a frequency change while playing.
- **Problem:** The release notes still say the audio has not been confirmed by ear, but P3.24 is done: the ledger records every audio element heard "all as expected", the frequency change while playing included, which is how P2.102 was found and fixed. The draft was never brought up to date after P3.24, even in the 2026-12-10 rewrite that rebuilt the notes "from the commit that drafted it".
- **Evidence:** LEDGER_03 row P3.24: status `done`, "The audio done 2026-11-02 with P2.102 in, each heard by the user or captured from the sink's monitor". Log: "2026-11-02: P3.24's audio done by the second session's pass, all as expected." and "2026-11-02: P3.24 done". P3.25's row: "playback in one service (P3.21, marked not yet heard until P3.24)".
- **At the tip:** Same text at 05-semantics.
- **Fix:** Drop the "Not yet confirmed by ear" sentence. If useful, note that the manual pass heard every audio element, and that P2.102's tail fix is in plan 2's notes.
- **Verifier:** RELEASE_NOTES.md:172-173 at 03 says "Not yet confirmed by ear: the manual pass (P3.24) still has to hear every audio element". The P3.24 row is `done`. The log has "2026-11-02: P3.24's audio done by the second session's pass, all as expected" and "2026-11-02: P3.24 done", and the frequency change while playing was heard, which is how P2.102 was found. The notes were written in 1b2a20d40 (P3.25), before P3.24 was done, and the 2026-12-10 rewrite (ledger lines 245-247) took this plan's section "from the commit that drafted it" without updating it. The text is unchanged at 05-semantics.
- **Corrected fix:** Drop the "Not yet confirmed by ear" sentence. Optionally say that the manual pass heard every audio element.

### PLAN-5 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:97`
- **Quote:** At the plan's end, measured 2026-11-02 on the sources of `2ca08484e`, which no branch holds since plan 2's P2.102 was put beneath it: `3d8c16258`, its place on this branch, differs from them only by P2.102's two sink calls
- **Problem:** P3.27's row says 3d8c16258 is the measured commit's place on this branch, but 3d8c16258 is not an ancestor of 03-element-types. The baseline table cites `a85e40cb9` for the same commit and `3405e3661` for the mid-plan count, where the row still says `2c33767a1`. The ledger header's branch point, `11f7685b4`, is not an ancestor either: the current branch point is c740be374, and the re-mapped commit on 02c is c35e048de. Plan 2's and 2a's ledgers re-mapped their branch points. All of this contradicts the 2026-12-10 log line "every hash cited re-mapped in every commit and message", and the row now disagrees with the baseline it records.
- **Evidence:** `git merge-base --is-ancestor 3d8c16258 03-element-types` fails (OFF); the same for 2c33767a1 and 11f7685b4. RENDERING_BASELINE.md at 03: `| 3 | \`a85e40cb9\` |` and "(`3405e3661`, the audit fixes P3.9j and P3.12b)". `git diff --stat 3d8c16258 a85e40cb9` touches only .claude/, the exception-inventory workflow, Scripts/check_exception_inventory.py and CLAUDE.md, so a85e40cb9 is its re-mapped place. Ledger line 11: "**Branch:** `03-element-types`, from `02c-exception-boundaries` at `11f7685b4`"; `git log --oneline 02c-exception-boundaries | grep 'rebased onto P2.97 and P2.98'` gives c35e048de as the same commit re-mapped.
- **At the tip:** The ledger is the same at 05-semantics.
- **Fix:** In P3.27, cite a85e40cb9 as its place on this branch and 3405e3661 for the mid-plan count, matching RENDERING_BASELINE.md. For the header, either re-map it (c35e048de) or write it the way plan 4's ledger does: the creation point plus the current merge-base.
- **Verifier:** `git merge-base --is-ancestor` fails on 03-element-types for 3d8c16258, 2c33767a1, 11f7685b4 and 2ca08484e. a85e40cb9 has the same subject as 3d8c16258, and `git diff --stat` between them touches only .claude/, the exception-inventory workflow, its script and CLAUDE.md. RENDERING_BASELINE.md at 03 cites a85e40cb9 (row 3) and 3405e3661 (mid-plan); 3405e3661 has the same subject as 2c33767a1. c35e048de is 11f7685b4 re-mapped on 02c (same subject), and the current merge-base with 02c is c740be374. So the P3.27 row and the header contradict the baseline and the 2026-12-10 line "every hash cited re-mapped". One part of the proposed fix is wrong: plan 4's header is no good model. Its merge-base d8f9e8765 is itself off 05-semantics, and its header admits its replacements are unverified. The ledger is the same at 05.
- **Corrected fix:** In P3.27, cite a85e40cb9 as the measured commit's place and 3405e3661 for the mid-plan count, as RENDERING_BASELINE.md does. Re-map the header's branch point to c35e048de, or name the current fork point c740be374 next to the creation date. Do not copy plan 4's header, whose merge-base hash is also off the branch.

### PLAN-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:233`, commit `04ce6db9d`
- **Quote:** The four debug-only failures (`TestElementPresenters`, `TestICUnit`, `TestCommands`, `TestScene`) are left as found: none touches a parameter, and none was checked against the commit before.
- **Problem:** Four test classes fail in a debug build at the end of P3.23. P3.23h's notes put this down to two NaN tests that a debug Qt's QTransform sanitizes and two linear-growth timings past the 300 s watchdog. They were left as found, and whether they fail on the commit before was never checked. That makes them an open item and an unchecked claim, recorded only as prose in a log line and in a done row's notes. PLAN_rules' "Nothing in prose only" requires such an item to get its own row, and the later practice on 05-semantics ("plan 5's ledger gives the open points of its done rows their own rows") does the same. No later ledger picks the failures up.
- **Evidence:** PLAN_rules.md:69 at 03: "An open item, a user choice or an unchecked claim written anywhere gets a ledger row in the same change". P3.23h row: "the debug suite, 233 of 233, the other four failing in a debug build only and touching no parameter (two NaN tests a debug Qt's `QTransform` sanitizes, two linear-growth timings past the 300 s watchdog)". `git grep -n 'TestICUnit\|TestElementPresenters' 05-semantics -- '.claude/LEDGER_*.md'` finds no row for these failures.
- **At the tip:** No row at 05-semantics.
- **Fix:** Add a row (P3.30 or a P3.23h sub-row) for the four debug-only failures: run them on 02c and on 04ce6db9d~1 in a debug build to show whether plan 3 caused them, and record the cause or the fix.
- **Verifier:** Ledger line 233 at 03 reads: "The four debug-only failures (TestElementPresenters, TestICUnit, TestCommands, TestScene) are left as found: none touches a parameter, and none was checked against the commit before." The P3.23h done row explains them in prose only (two NaN tests a debug Qt's QTransform sanitizes, and two linear-growth timings past the 300 s watchdog). PLAN_rules.md:69 at 03 says "Nothing in prose only. An open item, a user choice or an unchecked claim written anywhere gets a ledger row". `git grep -i 'sanitizes|debug build only|debug-only|four debug' 05-semantics -- '.claude/*.md'` finds only these two lines in LEDGER_03, so no later ledger gives the failures a row.
- **Corrected fix:** Add a row (a P3.23h sub-row or P3.30) for the four debug-only failures. Run each in a debug build at 04ce6db9d~1 and on 02c to show whether plan 3 introduced it, then record the cause or the fix.

### PLAN-7 (confirmed; low; doc; at the tip: live)

- **Where:** `CLAUDE.md:263`, commit `704104c33`
- **Quote:** // Immediate combinational logic with 4-state Status (And::updateLogic)
- **Problem:** CLAUDE.md's "Code Evidence" still names And::updateLogic and quotes `setOutputValue(StatusOps::statusAndAll(simInputs()))`. P3.23b deleted the And class: the AND logic is now `andGate(Element &)` in App/Simulation/KernelLogic.cpp, calling `element.setOutputValue(...)`. Plan 3 updated the clock snippet in the same block (3d657d8a0, `ClockTiming::update`) but left this one stale.
- **Evidence:** `git grep -n 'And::updateLogic' 03-element-types -- App` finds nothing. 03-element-types:App/Simulation/KernelLogic.cpp:18-24 has `void andGate(Element &element)` and `element.setOutputValue(StatusOps::statusAndAll(element.simInputs()));`. App/Element/GraphicElements/And.cpp holds only the descriptor. `git diff 02c-exception-boundaries 03-element-types -- CLAUDE.md` rewrites the clock snippet's comment and code and leaves the And line.
- **At the tip:** 05-semantics:CLAUDE.md:263 still reads "(And::updateLogic)".
- **Fix:** Name the current site, `andGate()` in KernelLogic.cpp, and quote its code with the `element.` receiver, in the same change that made the gates plain elements (704104c33).
- **Verifier:** 03:CLAUDE.md:263 reads `// Immediate combinational logic with 4-state Status (And::updateLogic)`, and :267 quotes `setOutputValue(StatusOps::statusAndAll(simInputs()));`. `git grep 'And::updateLogic' 03 -- App` finds nothing. 03:App/Simulation/KernelLogic.cpp has `void andGate(Element &element)` calling `element.setOutputValue(StatusOps::statusAndAll(element.simInputs()));`. The And class went in 704104c33 ("the gates, the constants and the line are plain elements"). Plan 3 edited CLAUDE.md in 3d657d8a0 for the clock snippet and left this one. 05-semantics:CLAUDE.md:263 is unchanged; 03..05 touches only the sequential-element lines.
- **Corrected fix:** Name andGate() in App/Simulation/KernelLogic.cpp and quote it with the element. receivers (`element.simUpdateInputsAllowUnknown()`, `element.setOutputValue(StatusOps::statusAndAll(element.simInputs()))`), in 704104c33.

### PLAN-8 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Factory/TestElementFactory.cpp:447`, commit `704104c33`
- **Quote:** // A kind updateLogic() computes has its logic (KernelLogic), or, until its family's subclass goes (P3.23), a
      // subclass that computes it;
- **Problem:** The comment states a transitional allowance ("until its family's subclass goes (P3.23)"). P3.23 is done and every type except the IC (KernelKind::Instance, already excluded) is a plain Element, so the comment describes a state that no longer exists, and the `|| ownClass` arm it justifies is dead. It also cites a plan ID, as does the comment at lines 492-493, "(plan 3's P3.17)" and "(PLAN_03 §3.7)". PLAN_rules forbids this: "no history or defect IDs in comments"; comments state live constraints.
- **Evidence:** 03-element-types:.claude/PLAN_rules.md:146 "no history or defect IDs in comments". `git log -S'(P3.23)' 02c..03 -- Tests/Unit/Factory/TestElementFactory.cpp` gives 704104c33; `-S"plan 3's P3.17"` gives cc91b4676. Line 465: `QVERIFY2(KernelLogic::of(kind) || ownClass, key);`, where `ownClass = (element->metaObject() != &Element::staticMetaObject)` is false for every non-IC type once P3.23h has landed.
- **At the tip:** 05-semantics:Tests/Unit/Factory/TestElementFactory.cpp:447 and :493 still carry the IDs.
- **Fix:** Drop the transitional clause and the `|| ownClass` arm, so a kernel kind without logic fails. Reword lines 492-493 to state the constraint without plan IDs: the table is the released positional format, and a row extended is a slot that older versions refuse.
- **Verifier:** The quote is exact at 03:Tests/Unit/Factory/TestElementFactory.cpp:447. Its comment allows "until its family's subclass goes (P3.23)", and line 465 is `QVERIFY2(KernelLogic::of(kind) || ownClass, key);`. At 03 the only class deriving from Element in App/MCP is IC (`git grep -nE 'class \w+ *(final)? *: *public (Element|IC)\b'` gives only App/Element/IC.h:31), and IC's KernelKind::Instance takes the other branch. So ownClass is false wherever that arm is reached, and the allowance is dead and can hide a missing KernelLogic only for a future subclass. Lines 492-493 cite "plan 3's P3.17" and "PLAN_03 §3.7", against PLAN_rules.md:146 "no history or defect IDs in comments". At 05-semantics the same text is at 447, 465 and 493-494; that file's 03..05 diff only adds DLatch to the history map.
- **Corrected fix:** Drop the "until its family's subclass goes (P3.23)" clause, ownClass and the `|| ownClass` arm, so that every non-source kernel kind other than None and Instance must have its KernelLogic. Reword lines 492-493 without plan IDs: the table is the released positional format, and extending a row adds a slot that older versions refuse.

### PLAN-9 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_03_element_types.md:44`
- **Quote:** | P3.12 | The presenter registry, installed by one explicit call; the body's measure and shape; the picture library (§3.9) | done | `90eb3a560` `8fd29d42d` `f2243f633` |
- **Problem:** Parent rows list their sub-rows' commits only in part, so a parent's Commits column does not list every commit of the item. P3.12 leaves out 5ee8c5181 (P3.12a) and 565c6ecfd, cbbef39d2 and 69a29a56c (P3.12b). P3.13 leaves out 8f1ef96ab (P3.13b). P3.9 lists P3.9a to P3.9i but none of P3.9j's eight commits. P3.23 lists none of its sub-rows' twelve, whereas P3.9, P3.16, P3.19 and P3.20 do list theirs.
- **Evidence:** The rows extracted from the ledger: P3.12's Commits `90eb3a560 8fd29d42d f2243f633`; P3.12a's `90eb3a560 5ee8c5181`; P3.12b's `8fd29d42d 565c6ecfd cbbef39d2 69a29a56c`; P3.13's `ad179df57 93d47f07a c6e43c230 4ec68fc80`; P3.13b's `93d47f07a 8f1ef96ab`; P3.9j's `e7a14e236 90eb3a560 d1a82755d f43dea134 ca517b6df 77411c1f4 a749785bf df82529c0`, of which d1a82755d, f43dea134, ca517b6df, 77411c1f4, a749785bf and df82529c0 appear in no other row; P3.23's Commits are empty.
- **At the tip:** The ledger is the same at 05-semantics.
- **Fix:** Make each parent's Commits column the union of its sub-rows' commits, or state in the ledger's rules that a split parent lists none and leave P3.9, P3.12, P3.13, P3.16, P3.19 and P3.20 the same way.
- **Verifier:** The extracted rows match the report. P3.12 lists `90eb3a560 8fd29d42d f2243f633` and leaves out 5ee8c5181 (P3.12a) and 565c6ecfd, cbbef39d2 and 69a29a56c (P3.12b). P3.13 leaves out 8f1ef96ab (P3.13b). P3.9 lists P3.9a-i but none of P3.9j's commits. P3.23's Commits column is empty, while P3.23g lists the union of its sub-rows g1-g4, and P3.16, P3.19 and P3.20 list all of theirs. The ledger's rule is "The Commits column lists every commit of the item". Every one of these commits does appear in some sub-row, so this is an inconsistency between parent rows rather than an unlisted commit (the one unlisted commit is PLAN-2's). The ledger is the same at 05.
- **Corrected fix:** Pick one convention for split items and apply it to every parent. Either each parent lists the union of its sub-rows' commits (add the missing P3.9j, P3.12a/b, P3.13b and all P3.23 sub-row commits), or the rules state that a split parent lists none and the existing parents are cleared.

### PRESENT-1 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Element/ElementAppearance.cpp:151`, commit `9ca589162`
- **Quote:** const qsizetype slot = m_loadedPaths.indexOf(path);
          const std::optional<PictureId> version = m_failedPaths.at(slot).isEmpty() ? m_pictures.at(slot) : std::nullopt;
- **Problem:** Commit 9ca589162 says a new or failed version of a picture file reaches every element showing it. That breaks when the path appears in more than one slot of one element. The loop skips a slot whose path is unchanged (lines 97-99) and appends the path to `loaded` from the slot that actually loaded it (lines 128-130). The version is then read from `m_loadedPaths.indexOf(path)`, the first slot holding that path. If that first slot loaded the path earlier, its old version is compared with `versions[path]`, nothing differs, and nothing is passed on. The result: the element itself shows the old version in its earlier slot and the new one in the new slot, every other element keeps the old version, and `versions[path]` stays stale. The same happens with a failure. If the earlier slot failed and the new slot loads the file now that it is back, the version read is `nullopt`, which equals the stored one, so every other element keeps its default. The element's own earlier slot is also never updated, because `showVersion()` is only called for `other != this` (line 161).
- **Evidence:** Read at 03-element-types:App/Element/ElementAppearance.cpp:96-99 (`if (asked == m_loadedPaths.at(slot)) { continue; }`), 128-130 (`loaded.append(asked);`), 150-165 (indexOf / `changed = (last != end) && (last.value() != version)` / `if (other != this) other->showVersion(...)`).

  Scenario: an InputSwitch shows custom file P in slot 0 (off), loaded as v1, and another switch also shows P. The user edits P on disk, toggles the first switch on and picks P for the on state (`applyAppearance` sets slot 1 only). Slot 1 loads v2. `loaded = [P]`, `indexOf(P) == 0`, so `version = m_pictures[0] = v1 == versions[P]` and `changed` is false. The second switch keeps v1, and so does the first switch's slot 0.

  TestElementPictures::testOnlyAFileIsWatched puts one path in two slots but never edits the file in between, so no test reaches this case. At 05-semantics the same lines are unchanged (`git show 05-semantics:App/Element/ElementAppearance.cpp` lines 129 and 151).
- **At the tip:** `git log 03-element-types..05-semantics -- App/Element/ElementAppearance.cpp` is empty.
- **Fix:** Record the slot each path was loaded into: append `{asked, slot}` to `loaded` and read `m_pictures`/`m_failedPaths` at that slot. When the version changed, also apply it to this element's own other slots with the same path, for example by calling `showVersion(path, version)` on `this` as well, after the loop. Add a test that edits the file between the two slots' loads.
- **Verifier:** I re-read 03-element-types:App/Element/ElementAppearance.cpp:95-165 and the quote is exact. The loop skips a slot whose path did not change (97-99) and appends `asked` from the slot that loaded it (128-130). The version is then read at `m_loadedPaths.indexOf(path)` (151), which is the first slot holding that path, not the slot that loaded it. `showVersion` is only called for `other != this` (161). Element::applyAppearance (Element.cpp:473-491) writes only the slot `shownSlot` gives. For InputSwitch, InputButton and Clock that is InputLevel::levelSlot, which is 1 while the input is on. So the reviewer's scenario happens. A switch shows P in slot 0, loaded as v1, so versions[P] = v1. P is edited on disk, so ElementPictures::load gives a new id, because the version key includes the mtime and size (ElementPictures.cpp:331-336). The switch, now on, gets P in slot 1, and slot 1 loads v2. The code then reads m_pictures[0] = v1, `changed` is false, and versions[P] is set back to v1. Other elements keep v1, and so does this switch's own slot 0. The failure case works the same way: slot 0 failed earlier, so nullopt is read and compared with the stored nullopt. The P3.16b ledger row does not mention this, and testOnlyAFileIsWatched never edits the file between the two loads. `git log 03-element-types..05-semantics -- App/Element/ElementAppearance.cpp` is empty, and lines 151 and 161 are unchanged at the tip.
- **Corrected fix:** The proposed fix is right. Record the slot each path was loaded into, as (path, slot) pairs in `loaded`, and read m_pictures and m_failedPaths at that slot. When the version changed, also call showVersion(path, version) on this element, so its other slots holding the path take the new version. The slot that just loaded it already matches and is skipped. Add a test that edits the file between the two slots' loads, in both the new-version and the failure-recovery directions.

### PRESENT-2 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Presentation/ElementPictures.cpp:365`, commit `8fd29d42d`
- **Quote:** const auto id = static_cast<PictureId>(pictures.pictures.size());
      pictures.pictures.push_back(std::move(picture));
      pictures.ids.insert(version, id);
- **Problem:** Every version of every picture file ever loaded is kept until the program exits. That includes its decoded raster (`Picture::base`), its SVG source, and the `ids` entry. Nothing removes a `Picture` except the post-routine at exit. The header says this is bounded: "Versions are not dropped: their number is bounded by the pictures the program shows, not by circuit size." That does not hold. Each edit of a custom picture on disk, followed by a load (picking the file again, reopening the circuit, pasting, an undo snapshot), adds a version. Since 9ca589162 moves every element showing the path to the new version, the old one is shown by nobody and is still kept.

  Before the refactor, decoded pictures lived in the bounded shared QPixmapCache plus each element's own `m_basePixmap`, which was freed when the element switched pictures or was destroyed. Memory now grows by one full raster per edit for the rest of the session. A 2048x2048 custom PNG is 16 MiB per edit. This is outside `variantBudget`, which charges only the variants.
- **Evidence:** At 03-element-types:App/Presentation/ElementPictures.cpp:338-368 the `load()` function only appends to the library. `git grep -n "pictures.erase\|pictures.pop\|ids.remove" 05-semantics -- App/Presentation` finds nothing, and the only clear is the `qAddPostRoutine` at lines 358-362.

  The header comment is at 03-element-types:App/Presentation/ElementPictures.h:45-48. Before the refactor, at 02c-exception-boundaries:App/Element/ElementAppearance.cpp:288-292 the comment reads "QPixmap::load() already caches internally via the shared QPixmapCache ... (see MainWindow's setCacheLimit() call for the app-wide budget)", and the picture was held per element in `m_basePixmap`.

  TestElementPictures::testAFileChangedOnDiskIsANewVersion makes such a superseded version and checks nothing about its memory.
- **At the tip:** ElementPictures.cpp and .h are unchanged between 03-element-types and 05-semantics.
- **Fix:** Drop a file version once no element shows it and it is not the latest for its path, for example by counting the slots holding each PictureId in ElementAppearance and releasing the Picture's base and source, along with its `ids` entry, at zero. Alternatively, charge superseded versions to a byte budget the way variants are. Either way, correct the header's claim and add a test that loads N edited versions and checks that the held bytes stay bounded.
- **Verifier:** At 03-element-types:App/Presentation/ElementPictures.cpp:324-368, load() only appends to `pictures` and inserts into `ids`. The only place either is cleared is the qAddPostRoutine (358-362). Nothing else in App/Presentation erases, pops or resets them; I grepped for `.base`, `.source` and erase/remove/clear. chargeOf (ElementPictures.cpp:244-254) charges only an oriented raster and a renderer, so a Picture's base raster is never counted against variantBudget. Before the refactor (02c-exception-boundaries:App/Element/ElementAppearance.cpp:288-299), a picture was held by each element in m_basePixmap and in the shared QPixmapCache, which MainWindow.cpp:164 bounds with setCacheLimit(100000). A superseded version was therefore freed once no element held it and the cache evicted it. Since 9ca589162, every element moves to the new version, so the old one is shown by nobody, yet its base and SVG source stay until exit. Memory grows by one decoded raster for each on-disk edit that is followed by a load. The header (ElementPictures.h:45-46) says the number of versions is 'bounded by the pictures the program shows'. That is true only in the loose sense of every version ever shown, so it is misleading. Severity is low. The ledger does not record this. ElementPictures.cpp and ElementPictures.h are unchanged between 03-element-types and 05-semantics.
- **Corrected fix:** Count the slots that show each PictureId, kept up to date in ElementAppearance as slots change and as appearances are destroyed. When the count reaches zero and the id is not the path's latest version, release that Picture's base, source and variants and remove its `ids` entry. Ids are vector indices, so keep the vector slot and empty it rather than erasing it. Alternatively, charge superseded bases to a byte budget. Correct the header's 'bounded' sentence and add a test that loads N edited versions and checks the bytes held stay bounded.

### PRESENT-3 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Presentation/PicturePresenters.cpp:180`, commit `f2243f633`
- **Quote:** int LevelPresenter::pictureSlot(const Element &element) const
  {
      return element.param<bool>(ParamId::On) ? 1 : 0;
  }
- **Problem:** The rule "a level input shows slot 0 off and slot 1 on" exists twice. Presentation has it in `LevelPresenter::pictureSlot()`. The model has it in `InputLevel::levelSlot()`, which is the descriptor's `shownSlot` for InputButton, InputSwitch and Clock and decides the slot a custom appearance replaces (`Element::applyAppearance()`). PLAN_rules says each rule lives in one place. If the two drift apart, a custom picture is put in one slot while another slot is shown, and nothing ties them together. The LED shows the safe pattern: its presenter reads `ParamId::Lit`, which `refresh()` keeps at the descriptor's `shownSlot`, so its rule exists once.
- **Evidence:** At 03-element-types:App/Presentation/PicturePresenters.cpp:180-183 (quoted). At 03-element-types:App/Element/InputLevel.cpp:32-35: `int levelSlot(const Element &element) { return element.param<bool>(ParamId::On) ? 1 : 0; }`, which InputButton.cpp:34, InputSwitch.cpp:34 and Clock.cpp:37 install as `descriptor.shownSlot = InputLevel::levelSlot;`. ElementTypeDescriptor.h:179-181 documents `shownSlot` as "the slot \a element shows now, the one a custom appearance replaces alone". d3ce33474 (an ancestor of 03-element-types) added `levelSlot` after f2243f633 had added the presenter's copy. The ledger has no row for `levelSlot` (I grepped the ledger).
- **At the tip:** At 05-semantics, PicturePresenters.cpp:302-305 and InputLevel.cpp:32-35 still hold both copies.
- **Fix:** Have the presenter read the model's rule: `LevelPresenter::pictureSlot()`, or the base `ElementPresenter::pictureSlot()` whenever a descriptor has a `shownSlot`, returns `element.descriptor().shownSlot(element)`. Alternatively, keep the slot in a parameter the way the LED's Lit is kept, so the slot is defined in one place.
- **Verifier:** Both copies exist at 03-element-types. App/Presentation/PicturePresenters.cpp:180-183 has `return element.param<bool>(ParamId::On) ? 1 : 0;`. App/Element/InputLevel.cpp:32-35 has levelSlot with the same body, installed as `descriptor.shownSlot` for InputButton, InputSwitch and Clock. Element::applyAppearance (Element.cpp:481) uses it to choose the slot a custom picture replaces. PLAN_rules.md:95 says 'Each rule lives in one place'. d3ce33474 added levelSlot after f2243f633 had already added the presenter's copy. The ledger rows P3.12c and P3.16b do not mention the duplication. Presentation may read the model, and Element::descriptor() is public (Element.h:166), so the presenter can call the model's rule directly. Both copies are still present at 05-semantics, at PicturePresenters.cpp:302-305 and InputLevel.cpp:32-35. Severity is low: this is a single-source-of-truth rule, and there is no divergence yet.
- **Corrected fix:** Have LevelPresenter::pictureSlot() return `element.descriptor().shownSlot(element)`, or InputLevel::levelSlot(element). Do not take the reviewer's alternative of making the base ElementPresenter::pictureSlot() call shownSlot whenever a descriptor has one. The LED's shownSlot computes the slot from the current inputs, while its presenter deliberately shows ParamId::Lit, the slot from its last refresh (P3.12c). Routing the LED through shownSlot would change that behaviour.

### TESTS-1 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestElement.h:40`, commit `04ce6db9d`
- **Quote:** // previousColor()/nextColor()/colorNameToIndex()'s fallback branches, for an element type
      // that never overrides color() (e.g. And, whose base color() always returns "")
  ...
      // Base setColor()/setAudio()/setVolume()/setFrequency()/setDelay() no-ops, and the
- **Problem:** The comments on two slots of the renamed test class describe APIs this branch removed. The colour-cycle test (testColourCycleStartsAtWhiteFromANameOutsideIt) now drives ElementColour::previous/next/indexOf. testATypeHasNoneOfTheParametersOnlyOthersHave now checks offersParam/setParam refusing a parameter outside the type's schema; there are no base setters left to be no-ops, and no color() override.
- **Evidence:** At 03, App/ and MCP/ have no previousColor, nextColor, colorNameToIndex, setColor(, setAudio(, setVolume(, setFrequency( or setDelay( on Element. Commit 04ce6db9d (P3.23h, "the base's parameter accessors go") removed them. git grep at 05-semantics still finds both comments at TestElement.h:40 and :48.
- **Fix:** Reword both comments in terms of the code they describe: ElementColour::previous/next/indexOf for a name outside the cycle, and Element::offersParam()/setParam() refusing a parameter the type's schema lacks.
- **Verifier:** At 03-element-types, TestElement.h:40-41 and :48-49 match the quote exactly. TestElement.cpp's testColourCycleStartsAtWhiteFromANameOutsideIt drives ElementColour::previous/next. testATypeHasNoneOfTheParametersOnlyOthersHave checks hasParam/offersParam, plus setParam refusing in release builds. No previousColor, nextColor or colorNameToIndex exists in App/ or MCP/ at 03; at 02c they were GraphicElement.cpp:504/:595. Commit 04ce6db9d removed them (git log -S). The base set*() setters are gone too: the only App hits for setColor/setVolume/setFrequency are QPalette, the audio sink and ToneGenerator. blobName() still exists, so that half of the second comment holds. The ledger records nothing on these comments. Both lines are unchanged at 05-semantics (TestElement.h:40 and :48).
- **Corrected fix:** Reword both comments as proposed. Also consider renaming the slot testColorNameToIndexUnknownColorDefaultsToZero, which still names colorNameToIndex; its body calls ElementColour::indexOf.

### TESTS-3 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestAudioBox.cpp:217`, commit `04ce6db9d`
- **Quote:** // setAudio() takes a directly-usable path as-is -- no contextDir resolution of its
- **Problem:** TestAudioBox's comments and one failure message still describe the AudioBox class and its accessors, which this branch deleted:
  - line 217: setAudio() takes a directly-usable path
  - line 244: QFAIL("setAudio() threw: %1")
  - lines 271 and 301: AudioBox::load() is wired to ExternalFilePath::forReading()
  - line 366: "Then AudioBox::save adds its QMap"
  - lines 441-442: audio() and the setAudio() call
  - TestAudioElementHelpers.h:25: the caller asserts its own post-condition (audio()/frequency()…)
  The tests now call setParam(ParamId::AudioFile, …), and the load path is ElementSerializer's parameter map with the spec's fileReference. A failure would print a message naming a function that does not exist.
- **Evidence:** At 03, App/ has no `setAudio(` and no `AudioBox::` scope: AudioBox.cpp is only a descriptor registration. The ledger's P3.23e3 row (4b66eea00) says the Buzzer, AudioBox and AudioOutputElement classes are gone, and P3.23h (04ce6db9d) removed audio()/setAudio(). git grep at 05-semantics still finds all the TestAudioBox lines, and the helper comment at TestAudioElementHelpers.h:32.
- **Fix:** Name setParam(ParamId::AudioFile, …), param<QString>(ParamId::AudioFile) and ElementSerializer's file-reference load in these comments, and change the QFAIL text to "setParam(AudioFile) threw".
- **Verifier:** Every quoted line at 03 matches. TestAudioBox.cpp:217 says setAudio() takes, :244 has QFAIL "setAudio() threw: %1", :271/:301 say AudioBox::load(), :366 says AudioBox::save adds its QMap, and :442 says setAudio() call. TestAudioElementHelpers.h:25 says audio()/frequency(). The bodies call setParam(ParamId::AudioFile, …) and param<QString>(ParamId::AudioFile). At 03, App/ has no setAudio( and no AudioBox:: scope. setAudio was removed by 831d97b0d/04ce6db9d and the class by 4b66eea00, and the ledger records nothing on these comments. At 05-semantics all are still present; the helper line is now TestAudioElementHelpers.h:32.

### TESTS-4 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestScene.h:150`, commit `4b66eea00`
- **Quote:** // Scene::mute() must silence every AudioOutputElement subclass (Buzzer and AudioBox),
- **Problem:** The comment and the slot it describes, testMuteSilencesAllAudioOutputElements (TestScene.h:152, TestScene.cpp:2791), name the AudioOutputElement base class, which this branch removed. Buzzer and AudioBox are now plain Elements of two types whose sound AudioService plays and mutes per document.
- **Evidence:** At 03, App/ has no AudioOutputElement. Ledger P3.23e3 (4b66eea00): "Buzzer, AudioBox and `AudioOutputElement` … The three classes gone." git grep at 05-semantics still finds the comment at TestScene.h:150 and the slot name at TestScene.h:152 and TestScene.cpp:2791.
- **Fix:** Say "every audio output type (Buzzer and AudioBox)" and "AudioService's per-document mute", and rename the slot to something like testMuteSilencesEveryAudioOutput in the header, the source and any caller.
- **Verifier:** TestScene.h:150 at 03 reads exactly "Scene::mute() must silence every AudioOutputElement subclass (Buzzer and AudioBox),". The slot testMuteSilencesAllAudioOutputElements is at TestScene.h:152 and TestScene.cpp:2791. 4b66eea00 removed AudioOutputElement (git log -S 'class AudioOutputElement'). The test builds plain Elements and checks AudioService::playback()->muted. Scene::mute still exists (Scene.cpp:1165), so only the class name is stale. All three locations are unchanged at 05-semantics. Renaming the slot is optional; the stale class name in the comment is the defect.

### TESTS-5 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestSceneUndoredo.cpp:1441`, commit `04ce6db9d`
- **Quote:** // Set to Tx mode (hides output port) — connection not deleted by setWirelessMode
- **Problem:** These comments say setWirelessMode hides the port. That method is gone: the mode is ParamId::Wireless, set through WirelessNode::setMode or a SetPropertyCommand, and the node's port follows from parameterChanged(). TestElementEditor.cpp:1033 makes the same claim ("setWirelessMode() hides the port but doesn't delete the connection itself; wirelessModeChanged()'s …").
- **Evidence:** At 03, App/ defines no setWirelessMode; the only remaining mention is a comment at App/UI/ElementEditor.cpp:673. Commit 04ce6db9d removed the Node accessor. git grep at 05-semantics finds TestSceneUndoredo.cpp:1443 (moved from 1441) and TestElementEditor.cpp:1033.
- **Fix:** Name WirelessNode::setMode (or setting ParamId::Wireless) as what hides the port in both comments.
- **Verifier:** TestSceneUndoredo.cpp:1441 at 03 reads "Set to Tx mode (hides output port) — connection not deleted by setWirelessMode", and the next line calls WirelessNode::setMode(*nodeElm, WirelessMode::Tx). TestElementEditor.cpp:1033 reads "setWirelessMode() hides the port but doesn't delete the connection itself". No setWirelessMode definition remains in App/; App/UI/ElementEditor.cpp:673 carries the same stale name in a comment, which should be fixed too. At 05-semantics the comments are at TestSceneUndoredo.cpp:1443 and TestElementEditor.cpp:1033.
- **Corrected fix:** Name WirelessNode::setMode (ParamId::Wireless) in both test comments, and in App/UI/ElementEditor.cpp:673's comment.

### TESTS-6 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Commands/TestCommands.cpp:782`, commit `04ce6db9d`
- **Quote:** // reachable here — no two current element types share hasDelay().)
      ...
      // Use a non-default volume (the default is 0.5) so this genuinely proves the carry-over rather
- **Problem:** testMorphPreservesVolume's comment names hasDelay(), which this branch removed: the check is now offersParam(ParamId::Delay). It also says the default volume is 0.5, but the buzzer the test builds defaults to AudioOutput::kBuzzerVolume = 0.35 (the audio box's default is kBoxVolume). The test still works, because 0.25 differs from both defaults, but the stated reason is wrong. The 0.5 may predate this branch; the hasDelay() name is this branch's.
- **Evidence:** At 03, App/Element/Element.h has no hasDelay (only hasTruthTable at :330). Ledger P3.23h (04ce6db9d) removed the base accessors. App/Element/AudioOutput.h:24 has `inline constexpr double kBuzzerVolume = 0.35;`, and ledger P3.29 says "the buzzer's default 0.35". git grep at 05-semantics finds the hasDelay() comment at TestCommands.cpp:762.
- **Fix:** Say "no two current element types both offer ParamId::Delay" and "the buzzer's default is AudioOutput::kBuzzerVolume (0.35)".
- **Verifier:** TestCommands.cpp:782 at 03 reads "no two current element types share hasDelay().)". This branch rewrote that comment in b6d0f855a, keeping hasDelay(), and 04ce6db9d then removed Element::hasDelay (git log -S 'bool hasDelay() const'). The test checks offersParam(ParamId::Volume). The "default is 0.5" text predates the branch: at 02c, Buzzer.h:27-30 already had kDefaultVolume = 0.35f, as the finding allows. At 03, AudioOutput.h has kBuzzerVolume = 0.35 and kBoxVolume = 0.5. Both lines are present at 05-semantics (TestCommands.cpp:762 and :767).

### HIST-03 (partly; medium; bug; at the tip: live)

- **Where:** `App/Presentation/ElementPictures.cpp:139`, commit `8fd29d42d`
- **Quote:** QHash<Orientation, PictureVariant> variants;
- **Problem:** 8fd29d42d moves the oriented picture variants out of the bounded QPixmapCache into a per-picture QHash keyed by orientation, with no eviction. Its message names the move ("The variants are kept per picture instead of in QPixmapCache") but not that they are now unbounded.

  An angle can be any value (MCP sets one), so from 8fd29d42d until cbbef39d2 a client turning an element through many angles grows memory without end. A later commit of the same plan, cbbef39d2 ("fix(element): bound the pictures' variants by the bytes they hold"), repairs it and states the cause.

  The same commit also left two TestElementAppearance tests vacuous. 565c6ecfd says they "still passed, testing nothing" and removes them. Both fixes belong in 8fd29d42d under the plan's rule that each commit is correct from its first line. The ledger's 2026-10-31 line says "the audit's fixups folded into their rows' commits (autosquash...)", listing "P3.12b variant cap and non-SVG test", yet both remain separate commits.
- **Evidence:** - `git grep -n 'QPixmapCache' 02c-exception-boundaries -- App` gives `App/Element/ElementAppearance.cpp:143/171` (`QPixmapCache::find`/`insert`) and `App/UI/MainWindow.cpp:164: QPixmapCache::setCacheLimit(100000);`, so the old rasters were bounded.
  - `git grep -n 'QPixmapCache\|QHash<Orientation' 8fd29d42d -- App/Presentation/ElementPictures.cpp` gives only `139: QHash<Orientation, PictureVariant> variants;`.
  - cbbef39d2's message: "The rasters used to live in QPixmapCache, which is bounded ... An angle can be any number (MCP sets one), so a client turning an element through many angles grew them without end."
  - 565c6ecfd's message: "Since the picture library builds each variant from the source read at load (P3.12b), deleting or overwriting the file before a rotation reaches none of the fallbacks they named; both still passed, testing nothing."
  - Ledger lines 168-176 (the audit list and the fold).
- **At the tip:** The code is bounded from cbbef39d2 on; 8fd29d42d (unbounded variants, vacuous tests) is unchanged in 05-semantics's history.
- **Fix:** Fold cbbef39d2 (the byte budget and its tests) and 565c6ecfd (the vacuous tests' removal and the non-SVG fallback test) into 8fd29d42d, and reword its message. Drop them from P3.12b's Commits column.
- **Verifier:** Real, but overstated in two ways.

  (1) Only the rasters became unbounded. 02c's `sharedSvgRenderer()` already kept a static `QHash<QString, std::shared_ptr<QSvgRenderer>>` keyed by path, mtime and canonical angle, and its comment says 'Never evicted'. Only the rasters (`orientedSvgPixmap`, `QPixmapCache` with MainWindow's `setCacheLimit(100000)`) were bounded before. cbbef39d2's own message says so: 'the renderers were not'. So 8fd29d42d made the rasters unbounded; the renderers' unbounded growth is older.

  (2) The code defect itself is recorded. Ledger P3.12b row (L46): 'the variants per picture were unbounded under MCP's arbitrary angles ... `cbbef39d2` bounds the variants'. The row also says 565c6ecfd replaces TestElementAppearance's vacuous tests. So the defect is not a new finding.

  What stands is the history defect. PLAN_rules.md L116-117 says 'A fix to a commit of the plan in progress is folded into that commit'. The ledger's 2026-10-31 line says 'the audit's fixups folded into their rows' commits (autosquash...)'. Yet 565c6ecfd, cbbef39d2, 8f1ef96ab, 5ee8c5181 and 3617c558a all remain standalone commits after 81f812514. 8fd29d42d's message does not say that the rasters lose their bound.
- **Corrected fix:** Fold cbbef39d2 and 565c6ecfd into 8fd29d42d and reword its message to name the byte budget. For the same reason, fold 8f1ef96ab into 93d47f07a and 5ee8c5181 into 90eb3a560. Then re-map the P3.12a, P3.12b and P3.13b Commits columns and make the ledger's 'folded' line true.

### DESCRIPTOR-3 (partly; low; doc; at the tip: fixed-later)

- **Where:** `App/Element/ElementTypeDescriptor.h:94`, commit `25901d224`
- **Quote:** const char *translatedName = nullptr; ///< Untranslated element name used for tooltips (QT_TRANSLATE_NOOP).
- **Problem:** Since 25901d224, neither elements nor ports carry a Qt tooltip. The name is read on demand by translatedName() and helpText() for the scene's help event, by log and error messages, and by the morph text. The descriptor field's comment still says the name is used for tooltips. ICLoader.cpp:81 at 03 likewise still says the bracketed generic properties are there "so the IC pin tooltip carries enough context", but 25901d224 removed Port's setToolTip(); the pin's name now appears only in the scene's hover label.
- **Evidence:** In 25901d224's diff, Port.cpp drops `setToolTip(name);` and `setToolTip(m_nameSource());`, and Element.cpp drops `setToolTip(m_translatedName);`. Element.h at 03 line 557: "so no element carries a tooltip of its own". ElementTypeDescriptor.h:94 at 03 is quoted above (blame: 73d3fae419, unchanged since). ICLoader.cpp:81-82 at 03: "// Append generic properties (e.g. clock frequency) in brackets so the IC pin tooltip / carries enough context for the user to identify the signal".
- **At the tip:** ElementTypeDescriptor.h:94 has the same text at 05-semantics. The ICLoader comment is gone at 05, removed by 66abca3c8 ("a pin's name is derived when asked").
- **Fix:** Describe translatedName as the type's name shown as its help text and in messages (translatedName()/helpText()), and, if the 03 tree is touched, say "hover label" in place of "IC pin tooltip" in ICLoader.
- **Verifier:** The descriptor half is refuted. Scene::helpEvent at 03 (Scene.cpp:1854-1863) takes `element->helpText()`, which is translatedName(), and shows it with `QToolTip::showText(...)`. The type's name is therefore still what the user sees as the element's tooltip, so 'Untranslated element name used for tooltips' at ElementTypeDescriptor.h:94 is accurate. The comment does not list every use, but that is not a contradiction. The ICLoader half is real. ICLoader.cpp:81-82 at 03 reads '// Append generic properties (e.g. clock frequency) in brackets so the IC pin tooltip // carries enough context', but since 25901d224 no port sets a tooltip, and a pin's name appears only in the scene's hover label (Scene::helpEvent -> m_connectionManager.showHoverLabels(port)). This comment was already loose at 02c, whose helpEvent also intercepted ports before the native tooltip, but 25901d224's removal of Port::setToolTip makes it plainly false. It is gone at 05-semantics, removed by 66abca3c8 ('feat(ic): a pin's name is derived when asked...'), which is an ancestor of 05-semantics and not of 03-element-types.
- **Corrected fix:** Leave ElementTypeDescriptor.h:94 as it is: the name is still shown as the element's tooltip, through Scene::helpEvent. Only the ICLoader comment needs changing, 'IC pin tooltip' to 'pin's hover label', and 66abca3c8 already does this at 05-semantics.

### GOLDENS-4 (partly; low; test; at the tip: live)

- **Where:** `Tests/Integration/TestElementBodySnapshot.cpp:365`, commit `3021f6309`
- **Quote:** add(type, inputCounts({2, 8}) + ((type == ElementType::And) ? customAppearances(custom) : QList<BodyState>{}));
- **Problem:** The plan moved appearance slots into data and drawing into presenters. The body harness's custom-picture states reach only 9 of the 27 types whose descriptor sets canChangeAppearance = true: And, InputButton, InputSwitch, Clock, InputRotary, Led, Display7/14/16. It never calls setAppearanceAt(), so no type is pinned with a custom picture in a slot other than the one shown. Not pinned:
  - the two-slot types in their other state: a switch, button or clock 'off' with a custom off picture, or Buzzer/AudioBox stopped/playing;
  - the themed memory types with a custom picture;
  - the Node with a custom picture of another size, whose indicator decoration rectangle is fixed at {30,-6,20,20} or {-18,-6,20,20};
  - Not, InputVcc, InputGnd, Line and the gates other than And.
  The ledger's P3.2 row title promises 'every type, orientation and picture state'.
- **Evidence:** `git grep -n 'canChangeAppearance\s*=' 03-element-types -- App/Element/GraphicElements` lists 27 types. The harness's custom states are customAppearances() (And only, line 365), switchable()'s 'on custom.png' (line 209), ledStates' 'in=1 Red on custom.png' (234), displayStates' 'Red all custom.svg' (259) and rotaryStates' 'out=4 at=1 custom.png' (287). `grep -n setAppearanceAt TestElementBodySnapshot.cpp` gives no match. Ledger line 20: '| P3.2 | Body goldens of every type, orientation and picture state ...'.
- **At the tip:** Unchanged at 05-semantics. The only later edit to the harness is b78c7ee63 (P5.43a, output marks).
- **Fix:** Add custom-picture states for each appearance-capable type, at least one per slot for the multi-slot types: setAppearanceAt(0, png) while showing slot 1, then the reverse; Buzzer/AudioBox playing with a custom on picture; a memory type with a custom picture in both themes; a Tx and an Rx node with a custom picture of another size. Regenerate the goldens on the commit that adds them, and show each new state failing once.
- **Verifier:** The narrow facts hold. 27 types set canChangeAppearance = true (`git grep` gives 27 matches). The harness's custom-picture states cover And, InputButton, InputSwitch, Clock, InputRotary, Led and Display7/14/16 only. The harness never calls setAppearanceAt(). setAppearance(false, ...) goes through Element::applyAppearance (Element.cpp:473-492), which writes only `m_descriptor.shownSlot(*this)`, so every custom state is in the slot that is shown. The finding overstates the risk, though, because unit tests at 03 already pin several of the 'not pinned' cases. A custom picture in a slot that is not shown is covered by TestElementAppearance::testRenderRasterAppearance / testMissingPictureShowsItsSlotsDefault / testUndecodablePictureShowsItsSlotsDefault (switch slot 1, then setOn(true)). Buzzer and AudioBox playing with a custom picture are covered by TestElementPictures::testAnAudioOutputShowsWhetherItPlays (setAppearanceAt(1) shown only while Playing). A custom file ignoring the theme is covered by TestElementPictures:544/549 (`shown(custom, Dark) == shown(custom, Light)`). The Node item is not a refactor risk: its indicator was already placed at fixed positions at 02c (Node.cpp:163 `setPos(30, -6)`, :169 `setPos(2, -6)`), as it is now. Not, Vcc, Gnd, Line and the other gates draw through the same PicturePresenter path that And's custom states exercise. What remains real: no golden pins a custom picture in the slot that is not shown for the button or the clock, or for a memory type, and P3.2's title, 'every type, orientation and picture state', claims more than the harness pins. Status at the tip: unchanged at 05-semantics (only b78c7ee63 touches the harness).
- **Corrected fix:** Either make P3.2's title name what it pins (every type and orientation in its default pictures, with custom pictures in the shown slot for a sample of types), or add a few states with real reach: a clock and a button off with a custom off picture, set with setAppearanceAt(0) while on and then turned off; and a DFlipFlop with a custom picture in both themes. Regenerate on the commit that adds them, and break each once. Adding states for every gate and for Node gains nothing over the existing unit tests.

### HIST-08 (partly; low; doc; at the tip: live)

- **Where:** `MCP/schema-mcp.json:135`, commit `53868b2e8`
- **Quote:** - Element no longer bounds the delay or the wireless mode, which P3.19a had bounded.
- **Problem:** 53868b2e8's message says P3.19a (0ab1faa7a) bounded both the delay and the wireless mode in schema-mcp.json's Element definition. 0ab1faa7a added only wireless_mode's [0, 2]. The delay's minimum -1 and maximum 1 were already on master and 02c, so the message misattributes the delay bound to plan 3.
- **Evidence:** - `git show 0ab1faa7a -- MCP/schema-mcp.json` adds only `"wireless_mode": {"type": "integer", "minimum": 0, "maximum": 2}`.
  - `git show 02c-exception-boundaries:MCP/schema-mcp.json | sed -n 120,160p` already shows `"delay": {"type": "number", "minimum": -1, "maximum": 1}`.
  - `git show 53868b2e8 -- MCP/schema-mcp.json` removes both bounds.
- **At the tip:** The message is unchanged in 05-semantics's history.
- **Fix:** Reword 53868b2e8: Element no longer bounds the wireless mode (P3.19a's) or the delay (bounded before plan 3).
- **Verifier:** The facts check out. `git show 0ab1faa7a -- MCP/schema-mcp.json` adds only `wireless_mode` with minimum 0 and maximum 2. 02c's schema-mcp.json:135-139 already gives Element's `delay` minimum -1 and maximum 1, and `git log -S'"maximum": 1'` over the branch finds only 53868b2e8, which removes it. However, the sentence 'Element no longer bounds the delay or the wireless mode, which P3.19a had bounded' is grammatically ambiguous: the relative clause can attach to 'the wireless mode' alone, and then it is true. The defect is an ambiguous attribution, not a plainly false one. The real gap is that the message does not say the delay's bound was the pre-plan schema's.
- **Corrected fix:** Reword 53868b2e8: 'Element no longer bounds the delay (bounded since before plan 3) or the wireless mode (bounded by P3.19a).'

### TESTS-2 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestWirelessNode.cpp:97`, commit `04ce6db9d`
- **Quote:** // Calling setWirelessMode with the current mode must not corrupt state.
- **Problem:** Comments in the converted wireless tests name the node methods this branch removed. Line 97 names setWirelessMode, but the test calls WirelessNode::setMode. Line 158 says "branch of saveProperties()/loadProperties() is exercised", but those are now ElementSerializer::saveParameters/loadParameters driven by ParamId::Wireless's spec. Line 249 and TestElementProperties.cpp:632 say "hasWirelessMode() must return …", but the tests assert offersParam(ParamId::Wireless) and Element has no hasWirelessMode() any more; only SelectionCapabilities::hasWirelessMode and VersionInfo::hasWirelessMode(version) remain.
- **Evidence:** At 03, App/ has no setWirelessMode definition (one App comment, ElementEditor.cpp:673), no saveProperties or loadProperties, and no Element::hasWirelessMode (grep: only VersionInfo.h:69 and ElementEditor's c.hasWirelessMode). At 02c, GraphicElement::hasWirelessMode() was at GraphicElement.cpp:148. Commits 40d34244a (P3.9c) and 04ce6db9d (P3.23h) removed them. git grep at 05-semantics still finds TestWirelessNode.cpp:97, :158 and :249 and TestElementProperties.cpp:632.
- **Fix:** Name WirelessNode::setMode/mode, the serializer's parameter map (ParamId::Wireless's key) and Element::offersParam(ParamId::Wireless) in these four comments.
- **Verifier:** Three of the four comments are real and this branch made them stale. TestWirelessNode.cpp:97 says setWirelessMode. TestWirelessNode.cpp:249 and TestElementProperties.cpp:632 say hasWirelessMode() must return, but the code asserts offersParam(ParamId::Wireless). Element::hasWirelessMode was GraphicElement.h:130 at 02c, and setWirelessMode existed there; 40d34244a and 04ce6db9d removed them. The fourth comment, :158 (saveProperties()/loadProperties()), was already stale before this branch: `git grep -E 'saveProperties|loadProperties' 02c-exception-boundaries -- App MCP` returns nothing, so the branch did not create it, though it is still wrong. App/ also keeps two hasWirelessMode() comments the finding misses: Commands.cpp:677 and Node.cpp:73, the latter correctly naming VersionInfo's. All four test lines are unchanged at 05-semantics.
- **Corrected fix:** Reword the four comments as proposed. Note that the :158 one predates the branch, and that App/Scene/Commands.cpp:677's 'hasWirelessMode() is purely type-based' should now say offersParam(ParamId::Wireless).

### TESTS-7 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzStructured.cpp:251`, commit `4b04c3809`
- **Quote:** // loading path in Element::loadNewFormat (lines 338-342 of
      // ElementSerializer.cpp) which was entirely dark before this.
- **Problem:** The rename pass turned "GraphicElement::loadNewFormat" and "GraphicElementSerializer.cpp" into "Element::loadNewFormat" and "ElementSerializer.cpp" but kept the line numbers. There is no Element::loadNewFormat; the function is ElementSerializer::loadNewFormat. At 03, ElementSerializer.cpp:338-342 is the per-type parameter-map loop, not the appearance (skinName) loading, which starts around line 576. The same holds for FuzzOldFormat.cpp:361 ("the \"contextDir + \"/\" + name\" branch (line 577 of ElementSerializer.cpp)"): line 577 is not that branch, and the path is now resolved inside ExternalFilePath::forReading (line 591). The same wrong scope also appears at FuzzStructured.cpp:148 and :168, FuzzICFile.cpp:99, PandaMutator.h:187 and Tests/Fuzz/README.md:21 (Element::loadOldFormat). The 2026-11-01 review fixed a different fuzz comment (the per-type loaders), not these.
- **Evidence:** At 03, ElementSerializer.h:75-76 declares `static void loadOldFormat(Element &element, …)` and `static void loadNewFormat(Element &element, …)` as members of ElementSerializer. ElementSerializer.cpp:338-345 reads `const QMap<QString, QVariant> map = Serialization::readBoundedMetadata(stream); for (const ParamSpec &spec : descriptor.parameters)`. Line 576 is `const QString name = entry.value("skinName").toString();` and line 591 is `ExternalFilePath::forReading(name, context.contextDir, …)`. The rename commit is 4b04c3809. git grep at 05-semantics finds every one of these lines unchanged.
- **Fix:** Replace Element::loadNewFormat/loadOldFormat with ElementSerializer::loadNewFormat/loadOldFormat throughout Tests/Fuzz, and name functions (loadPixmapAppearanceName, ExternalFilePath::forReading) in place of line numbers, which drift.
- **Verifier:** The comments are stale, but they predate this branch. At 02c they already read 'GraphicElement::loadNewFormat (lines 338-342 of GraphicElementSerializer.cpp)' and 'line 577 of GraphicElementSerializer.cpp'. GraphicElement had no loadNewFormat at 02c (only GraphicElementSerializer::loadNewFormat, .cpp:265), and 02c's lines 338-342 are port loading while 577 is loadTrigger. So both the wrong scope and the wrong line numbers are pre-existing, from master's 8fbbd64b8 fuzz suite. 4b04c3809's rename only carried them over. At 03 the quotes match: FuzzStructured.cpp:251-252; ElementSerializer.cpp:338-345 is the parameter-map loop and :576/:591 hold skinName and forReading. The finding also misses FuzzOldFormat.cpp:8-9 (Element::loadNewFormat / Element::loadOldFormat) and Tests/Unit/Elements/TestClock.cpp:429 (Element::loadOldFormat()). The ledger's 2026-11-01 note on a fuzz loader comment covers a different comment. Everything is unchanged at 05-semantics.
- **Corrected fix:** Replace Element::loadNewFormat/loadOldFormat with ElementSerializer::loadNewFormat/loadOldFormat in FuzzStructured.cpp:148/:168/:251, FuzzICFile.cpp:99, FuzzOldFormat.cpp:8-9, PandaMutator.h:187, Tests/Fuzz/README.md:21 and TestClock.cpp:429. Replace the line numbers with function names: ElementSerializer's appearance-map loop and ExternalFilePath::forReading for skinName at FuzzStructured.cpp:251; loadPixmapAppearanceName → ExternalFilePath::forReading at FuzzOldFormat.cpp:361. Drop 'which was entirely dark before this', which is history. Classify as pre-existing, carried through the rename.

## Coverage

What each reviewer read and checked, in its own words.

### PERF

I read all seven commits in full with `git show`: d1a82755d, ca517b6df, 77411c1f4, a749785bf, df82529c0, 69a29a56c and f43dea134. For each I read the code around the change at 03-element-types and the code it replaced at 02c-exception-boundaries or the commit's parent. I checked each optimisation for exactness, statically only.

  - **d1a82755d (successor lists).** `Scene::sortByTopology()` and `Simulation::buildSuccessorGraph()` keep the order in which successors are first reached. Duplicate wires, self-loops and a wireless edge that duplicates a physical wire each still give one edge, because the shared `listed[source]` set spans both loops. Successor entries are still created only when a source has a successor. The ArduinoCodeGen call site (IC internals) is unaffected. A duplicated element in the input list would differ, but no caller passes one.
  - **ca517b6df (label laid out only in a scene).** Every reader of the label item is either in a scene or goes through `labelSceneBoundingRect()`, which calls `showLabelText(true)`:
    - `labelShown()`, `ElementPresenter` and `InlineLabelEditor`;
    - `ICRenderer`'s temporary scene, which fires `ItemSceneHasChanged`;
    - `CircuitExporter`, the clipboard image and MCP's `FileHandler`, which all render scenes;
    - the tests that read the child item (TestICFixtureLayout, TestGoldens, TestElementAdvanced), which either use scene elements or read only position and transform.

    No other `m_label->setText()` exists. The font is applied at least as often as before, and the label's bounds come from `m_labelShape`, not from the item.
  - **77411c1f4 (label box cache).** `LabelMetrics::font()` is a function-local static constant, so a cache keyed by text alone returns what a fresh measure would. A language change changes the text, and so the key. Application fonts are added only at start-up (Application.cpp; LanguageManager under WASM). An over-budget insert is handled, because `QCache` drops it. The measuring is on the GUI thread only: no QtConcurrent or QThread code is in App or MCP/Server.
  - **a749785bf (elements in id order).**
    - `Scene::items()` defaults to `Qt::AscendingOrder` (Scene.h:201), which is bottom first. Elements have z 0 and no parent, and `restack()` is the only `stackBefore`.
    - The registry's order map is always a subset of the counted elements. I traced `registerItem`, `unregisterItem` and `forget`, which are identity-checked, and `forgetItemId`. So the size check implies the two sets are equal.
    - No `setId` is called on a registered item: Serialization's temporary ids apply only to ids <= 0.
    - Element's base order (`QGraphicsObject`, then `ItemWithId`) keeps the registry and the walk consistent during destruction.
    - Every add and remove path that could put the two out of step would already have failed the existing count assert.
  - **df82529c0 (shared port glyphs).** The glyph is geometry only. Pen and brush stay per port (theme and state), and `setPath` is called only in the two constructors.
  - **69a29a56c (one variant for a picture without labels).** Before the change, an unlabelled SVG's oriented variant was already the base pixmap plus a renderer of the unmodified source, and a raster's was the base. So one shared variant is identical. The Dark sibling carries its own `labelled` flag, and the variant's size and charge are unchanged.
  - **f43dea134 (fuzz harness).** The guard is declared after `ws`, so it runs before the workspace goes, on every return path.

  Other checks:
  - The exception inventory check passes on an archive of 03-element-types (124 throw, 53 catch, 94 `guardedSlot`).
  - All hashes cited by ledger rows P3.9j and P3.12b are ancestors of the branch, except 11f7685b4 (the measurement base) and 30b9cdc1b (a CI run), which the rules allow off the branch.
  - No new test class was added, so no new registration is needed. The new code's casts and includes look clean for GCC, clang, the i386 build and PCH.
  - The tests were not weakened. The one assertion that changed, `variantCount == 16` becoming 16 or 1, is named by the commit. The 1-variant test uses And, which rotates its graphic, so it can fail.
  - At 05-semantics none of the reviewed functions changed.

  Not checkable statically:
  - The measured figures: 140 bytes per cache entry, 5.0 MiB of variants, and the instruction counts.
  - Peak memory of `TestUtils::fanOutGrowth` at 64,000 wires (about 192k Not gates alive at once) under CI's ASan. Running `ctest --preset asan -R TestScene` and `-R TestSimulationUnit` with `/usr/bin/time -v` would settle it.
  - Whether the debug-build `Q_ASSERT(elements_ == elementsByStacking())` holds on every path the suite exercises. `ctest --preset debug` would settle that.

  Result: no behaviour, format, bug, test or build defect in this unit; one low doc gap.

### PLAIN

I read all 14 commits of the unit with git show and git diff (f1933e17d through 04ce6db9d), against their parents and 02c-exception-boundaries. No builds and no test runs; everything was static reading.

  **Removed classes compared one by one.** For each removed class I compared the old header and source with where its overrides and members now live: the descriptor fields and hooks (inputAttributes/outputAttributes, kernel through KernelLogic::of, kernelState, bodyFollowsPorts, inputsForOutputs, checkLoad, pictureFollowsInputs, shownSlot/slotFollowsInputs, appearanceStates, genericProperties, reportFailedFiles, sourceLevel/setLevel/levelsRestored, trContext), the ParamSpec flags, and the helpers InputLevel, ClockTiming, AudioOutput, ElementColour, WirelessNode and DisplaySegments. The classes covered:
  - Gates, VCC, GND, Line, Not.
  - The four flip-flops and two latches: logic, the power-on history in kernelState against the old member initialisers, and the order of reset/save/restore.
  - Mux, Demux and TruthTable: layout, port bounds, load check, the 256-row table.
  - Display7, Display14 and Display16: refresh, segment names, translation contexts.
  - LED: colour index, validity, shown slot, appearance states.
  - Buzzer, AudioBox and the old AudioOutputElement: volume, playing picture, note map, failed-file report.
  - Node and Text.
  - GraphicElementInput and ElementInput: isOn/setOn, outputSize, updateOutputs, appearance, On → picture and level.
  - Clock (timing and phase), InputRotary (clamping, layout, reset/restore of the selection, the waveform path) and InputSwitch/InputButton (state contexts).

  **Elsewhere in the code.**
  - Element.cpp at 03: setParam/restoreParam/showParam, updatePortsProperties and showSourceLevels, layoutPorts, resetSimState/saveSimState/restoreSimState.
  - ElementSerializer: load order, saveParameters skipping key-less specs.
  - Every converted caller: ArduinoCodeGen, SystemVerilogCodeGen, Commands (truth table, morph, SetPropertyCommand), ElementEditor, the MCP ElementHandler, SelectionCapabilities, PropertyShortcutHandler, Simulation, WaveformSimulator (capture, restore, sweep), DolphinModelBuilder, AudioService, Scene, ConnectionManager, PicturePresenters, ICLoader, Port::setRequired.

  **Type checks.** Every old qobject_cast, dynamic_cast or qgraphicsitem_cast to a removed class, in App/, MCP/ and the tests, admits exactly the old set of types. In particular, the Input group is exactly {InputSwitch, InputButton, InputRotary, Clock}, and every param<T>() call added in 04ce6db9d sits behind a type, offersParam or hasParam guard.

  **Other checks.**
  - The tests' removed assertions: only cast null-checks, plus the items the ledger names.
  - The two non-source changes (the MCP golden for the rotary, and a comment in the IC generator).
  - CMakeSources: still sorted.
  - The new sources' includes.
  - Translation contexts of the moved strings.
  - References left to removed accessors.

  **Not checked.** Every line of every test hunk, the DEVELOPER_GUIDE prose (the ledger's P3.25 covers it), and the exception-inventory line numbers (CI checks them). Excluded as the ledger already records them: the LED's updateLogic copy, the rotary ignoring setOn(false), MCP set_input on a rotary, the restored rotary selection, the AudioBox failed-path cache, the setRequired guard, the Wired parameter, setParam's assert, and the colour cycle. Apart from the two doc findings below, no behaviour, bug, test or build defect turned up.

### PARAMS

I read all 11 commits in full with git show (40d34244a, 1aa21b242, 20d5dbdb8, 21e033ec0, 831d97b0d, 42045874b, 6c6e52a04, 40f56dd26, e70eadaf9, cc91b4676, 5b9bdc93a). I checked each against the code at 03-element-types and the code before it at 02c-exception-boundaries.

  **Old code read (02c).** I exported and read the save() and load() of every type that wrote its own map: AudioBox, Buzzer, Clock, Display7, Display14, Display16, InputButton, InputRotary, InputSwitch, Led, Node and TruthTable. I also read AudioOutputElement, GraphicElementInput and GraphicElementSerializer (the appearance save and load, and the pre-4.1 name loader). The old capability flags, VersionInfo predicates and default constants came from the same tree. A `git grep` confirmed that these 12 types plus the IC are the only ones that ever wrote a map or overrode load().

  **New code read (03).** Parameters.h/.cpp, ElementSerializer.cpp (saveParameters, loadParameters, fromVariant, the keyed appearance save and load), ElementTypeDescriptor.h/.cpp, AudioOutput.cpp, InputLevel.cpp, and every type's schema: parameters, mapSince, readBeforeMap, readOlderKeys, since and appearanceSlots. Also TestParameters.cpp, the TestElementSerializer appearance tests, the FuzzRoundTrip change, the ledger rows P3.9 to P3.9i, P3.10, P3.16d, P3.17 and P3.29, plan §2.1 to §2.4, §3.5 to §3.7 and P3.D12.

  **Compared per type and per parameter.** For each I compared the key, the default, the QVariant type written, when a portable file omits it, the accept rule against the old setter, the version gates (mapSince 4.1, 4.2 and 4.4; the delay's since 4.3; the bare values before 4.1 under hasClock, hasAudio and hasLockState; Display7's two input permutations; the buzzer's note key) and the conversion of a file value that does not read. Everything matches the old code. The written bytes are the same types and keys, so the payload-golden claim holds as far as reading can show. The only difference is how a number that does not read is handled: it is now dropped where Node, InputRotary and the clock's delay used to read 0. That gives the same result on a fresh element, but the code comments misstate it (PARAMS-1).

  **Volume.** I checked volumeTaken() by hand: it is idempotent, maps a widened float to its shortest decimal, keeps 0.8, 0.5 and 0.375, and refuses non-finite values. An older version reads the new double with toFloat() as the same float. The MCP golden change of three lines is named.

  **Appearance slots.** Every type's slot keys and pictures at 03 match the old default lists position by position (compared mechanically). Text and the rotary keep their old positions through appearancePositions. A keyed entry sits at its old position, so older readers that read by position still read every slot they knew. The IC still drains old names and refuses entries. Trailing empty maps are now dropped from a slim file, which older readers accept.

  **Also checked.** The truth-table bits are resized to 2048, and the toggle command now copies and sets the table. The clock's frequency rule (half-period at least 1 µs) and its delay range [-1, 1] match the old setter and old MCP, as do the buzzer's frequency rule and the [0, 1] volume range. TestParameters is registered in all four places. The has* flags against the old constraints and the descriptor registry's lifetime were also checked.

  **Not checked.** No build and no test run was allowed. Not checked here:
  - whether the BackwardCompatibility fixtures and the payload goldens still pass;
  - the i386 x87 behaviour of volumeTaken()'s float comparisons (would need the Debian i386 CI job, `test_wiredpanda TestParameters`);
  - presenter, MCP and editor routing, which other units cover.

  **Result.** No behaviour, format or bug defect turned up in this unit's commits. Four doc findings remain. All four are still live at 05-semantics, since nothing in 03-element-types..05-semantics touches those lines.

### DESCRIPTOR

Read in full (git show) all ten commits: 4b04c3809, edc85fb14, 5ca57178e, 25901d224, 72534ddf6, b6d0f855a, 9af7f363f, bd5ef9b71, dc56d682a and 66cf05d8a. I compared them with the code at 02c-exception-boundaries and at 03-element-types.

  Ports from attributes: I set each of the 15 removed updatePortsProperties() overrides beside the attribute tables, and beside the descriptor lambdas at 03. That covers the flip-flops, the latches, Mux, Demux, the three displays, the rotary, LED, Node and TruthTable. Names, positions, required flags and defaults all match the old code. Displays, the only overrides that called rotatePorts(), are non-rotatable, so the base's per-port orientPort() is equivalent. Port.setName(name) set the source name to the name, as before. The Demux and Mux guards are equivalent given the port-count invariants.

  Segment names derived on demand: I checked their lifetime, the source names, the saved bytes (slim files do not save non-IC port names) and the loader's IC-only setName(). Help text on demand: I compared Scene::helpEvent with Qt's QGraphicsScene::helpEvent, including the InlineLabelEditor proxy case. I also checked every reader of objectName() or toolTip(), and the retranslation path (MainWindow, Scene::retranslateUi, Text).

  Removed tone property: I grepped App, MCP (C++, schema, Python), Tests and the docs at 03. Nothing is left. MCP previously refused "audio" for every type, and the buzzer's note is still read from older files through setNote(). The rotary's m_rotary had no reader.

  Renames: I checked both against a rename-normalised diff (only mechanical changes and re-sorted CMake label lists), confirmed the test names are the same in CMakeLists, and confirmed the translation contexts GraphicElement and GraphicElementSerializer are kept and the strings golden is unchanged except the nine tone lines. ElementType keys: all 32 types except Unknown and JKLatch are registered once, and each key matches its constraints.type. Kernel table: every type checked against the old clock-lock logic.

  Layering check (66cf05d8a): I read the script and its test, and exported the 03 tree to scratch. Running cmake -P on that tree passes. A Python walk found no model include chain that reaches a header outside the CMake lists. pch.h holds only Qt headers, so no hole there. In unity batches, model sources come before presentation sources. A forward-declared type used as complete would fail CI's no-unity/no-PCH compile. The App/Presentation files match PRESENTATION_* exactly. I found no actionable gap.

  Exception inventory: I ran Scripts/check_exception_inventory.py on an export of each of the ten commits. It fails from 25901d224 onward (finding 1).

  Not checked: no builds or test runs, so per-commit compile-alone, Werror and clang issues are unverified. One example: InputRotary.cpp at edc85fb14 uses QHash without including <QHash>; 03 includes it. Running `cmake --preset relwithdebinfo && cmake --build --preset relwithdebinfo` at edc85fb14 with ENABLE_UNITY=OFF and ENABLE_PCH=OFF would settle that. The QGraphicsScene::items() point-versus-pixel-rect difference in helpEvent is cosmetic and not reported.

### PRESENT

I read all 17 commits in full with `git show`: 90eb3a560 8fd29d42d f2243f633 ad179df57 93d47f07a c6e43c230 4ec68fc80 7612c409c e7a14e236 81f812514 565c6ecfd cbbef39d2 8f1ef96ab 5ee8c5181 f74452429 9ca589162 9f8e900c9. I exported App/, Tests/ and the CMake files at 03-element-types and at 02c-exception-boundaries to /tmp/claude-1000/s/255042384893/scratchpad/types-review/PRESENT/{new,old}, and the plan and ledger to the same directory.

  At 03-element-types I read every App/Presentation file in full: ElementPresenter, PicturePresenters, FootprintPresenters, ElementPictures, ElementPainter and LabelMetrics. I also read BodyMeasure, BodyPainter, PictureLibrary, LabelMeasure, ElementAppearance, Element's measure/flush/label/paint code, and the tests TestElementPictures, TestElementPainter, TestAppearanceKey, TestElementPresenters (the 5ee8c5181 part) and the key test in TestElementBodySnapshot.

  I compared the old drawing code at 02c with the new, type by type:
  - Display7, Display14 and Display16: every input-to-segment slot map is identical to the old one, and so are the 64x64 union and the colour index.
  - InputRotary: marks, arrow and pivot match.
  - Mux, Demux, TruthTable and IC: trapezoid geometry, insets, render hints, logo counter-orientation, notch, embedded tint and the footprint translation all match.
  - Node: the wireless indicator matches (SVG, positions, mirror, no smoothing, the colour per Status).
  - Text: the hint matches (font, place, colour alpha, layout as QGraphicsSimpleTextItem does it, context "Text"). I checked against Qt 6.9 source that childrenBoundingRect counts hidden children, so the hint's place is part of the body whether it shows or not, as before.
  - The selection rectangle is drawn over the same rectangle as the old boundingRect for every type.
  - Label anchors and turn per type match: default (0,64), Node (0,32), audio (64,34), TT/IC below the footprint, IC at 90 degrees.
  - The level, audio and LED slot choices match.
  - The themed Light/Dark pictures, SVG label counter-orientation and the variant/renderer fallbacks match, as does the orientation canonicalisation.

  I checked each presenter's AppearanceKey against its paintBody and found no state missing. I checked the variant budget's accounting and eviction, the label box cache, the segment, indicator and dark-sibling caches, language re-measure, theme repaint, the no-measure-installed and stub tests, that the new test classes are registered in all four places, that every program calls installPresenters(), and that the lupdate sources include App/Presentation.

  I also read the Qt 6.9 QGraphicsScene DeviceCoordinateCache code: a size change reallocates the cache and update() exposes all, so a missing invalidateRenderCache() in flushChanges is not a defect.

  Not checked: nothing was built or run. Pixel parity rests on the commits' statements that the goldens are unchanged, and the claim that Mux/Demux footprints are whole-numbered (8f1ef96ab) would need `ctest --preset relwithdebinfo -R TestElementBodySnapshot` to confirm. For tip status I compared each file against 05-semantics (`git log 03-element-types..05-semantics -- App/Presentation App/Element/ElementAppearance.cpp` shows only b78c7ee63, which does not touch these lines).

### EDIT

I read all 11 unit commits in full, with the before state at 02c-exception-boundaries (or the commit's parent) and the code at 03-element-types: cf73bde76, 32e97a298, 73b437f80, ba3f8f693, 0ab1faa7a, aa116aaac, 53868b2e8, faaa32928, 500a324a5, 78a966958, 8576e45c2. Diffs and file exports are in /tmp/claude-1000/s/255042384893/scratchpad/types-review/EDIT/.

  What I checked, by topic:
  - **Change funnel.** Element::changed/ChangeBatch/flushChanges, latched bounds, listener lookup at ItemSceneHasChanged, Scene::reportElementChange. I also read the head of TestElementChanges.
  - **Property command.** SetPropertyCommand apply/write/undo/redo/mergeWith, reverse-order undo, the Tx rule through Scene::duplicateTxLabel(moved), and TestCommands' new Tx test.
  - **Element editor.** ElementEditor 02c vs 03 in full: setProperty/applyEdits, label/labelEditingFinished, wireless mode applied before the wire macro, value via valueProperty, lock, trigger, the audio combo removed, SelectionCapabilities gating.
  - **ba3f8f693.** The Goldens propertyKinds order matches the old editableProperties order.
  - **MCP.** keyedProperties table, refusal() messages vs the old ones, the Tx refusal moved into the command, and the schema-mcp test.
  - **Operations.** Descriptor press/release for switch, button and rotary vs the old setOn(); Scene::operatePress/operateTriggered/recordOperation; locks; SceneInteraction press routing.
  - **Audio.** AudioService sync/release/mute, Simulation::updatePlaying (Playing is transient), the scene add/remove paths.
  - **Double-click and hover.** Compared against Qt 6.9.3 qgraphicsscene.cpp: lastMouseGrabberItem handling, the double-click-to-press conversion, hover dispatch.

  Other checks: test registration of TestAudioService and TestElementChanges in all four places; ran Scripts/check_exception_inventory.py on git-archive exports of every unit commit, of 02c and of the tip; checked status at 05-semantics with `git log 03-element-types..05-semantics` for Scene.cpp, Commands.cpp and ElementHandler.cpp.

  Dropped as not defects or as named in commit messages: the MCP error-message rewording; the MCP Tx check that no longer refuses an unchanged label or mode on a channel that is already shared (aa116aaac and 0ab1faa7a name the rule shared with the command); the label field now applying to all elements (0ab1faa7a).

  Not checked: no build or test run (read-only). In particular I did not drive the double-click scenario in a running scene; the run that would confirm it is a TestScene slot that presses and releases on a Connection, then sends a GraphicsSceneMouseDoubleClick on an InputSwitch, and checks that the switch toggles and no inline label editor starts. Of TestElementChanges I read only the first 150 lines. I did not read faaa32928's test bodies line by line. Ledger: I grepped only for inventory entries.

### GOLDENS

I read every golden and fixture change on 02c-exception-boundaries..03-element-types. The goldens that changed are TranslatableStrings/strings.txt (b6d0f855a, 8a98e3127), Properties/mcp_responses.txt (e70eadaf9, 0ab1faa7a, d3ce33474), StackingSnapshot/Examples/wireless-nodes.txt (4ec68fc80) and BodySnapshot/bodies.txt plus its 41 PNG atlases and the i386 Mux/Demux atlases (added in 3021f6309; bodies.txt changed again only in 4ec68fc80). I also read the comment-only edits to the IC generators and the two test READMEs. For each changed golden I compared the diff with the cause its commit message and ledger row give:
  - mcp_responses: the volume 0.3499999940395355 becomes 0.35 on 3 lines; the Node gains wireless_mode on 2 lines; the rotary's set_input_value now returns an error on 1 line. All three are named.
  - wireless-nodes: exactly 8 indicator lines are removed.
  - bodies.txt in 4ec68fc80: I scripted the check. 144 child lines are removed (128 node, 16 Text). The 128 Tx/Rx lines change only in bounds, to -6,-6,56,38 and -18,-6,56,38, which is exactly the union of the old body bounds -6,0,44,32 and the old child rectangles. No PNG changed after 3021f6309, as claimed.
  - e70eadaf9 says "no payload golden holds a volume". I checked every SavedPayload golden for the UTF-16 key 'volume' and found none.
  - I checked that the names the generator comments and READMEs cite exist at 03.

  Strings golden: I ran lupdate from Qt 6.12.0 (static extraction only, on git-archive exports in scratch) with the target's options plus -I at the tree root. Its output matches the golden exactly at 02c and at 03, which validates the method. I then ran it on every commit in the range that touches App/, MCP/Server or the golden.

  Body harness (3021f6309 and its later edits): I read the harness at 03 in full and its diff since 3021f6309. It covers every creatable type (testEveryTypeHasACase over the ElementType enum minus IC, JKLatch and Unknown, plus IC from a file and embedded) in all 16 orientations. Port counts cover gates at 2 and 8, Mux, Demux and TruthTable 2 to 8, LED 1 to 4, and rotary 2 to 16. It is deterministic in the ways I could check: atlas DPR is 1, nothing in App/Presentation reads devicePixelRatio, antialiasing hints are set explicitly, Text's font-dependent bounds and cell are masked, the custom-picture path is reduced to its file name, and the i386 atlases have their own guard. The ledger P3.2/P3.2a rows record it being broken on purpose (pixel, glow, Text mask, i386 cases), and later rows record mutations the text golden caught. Registration of the 12 test classes added on the branch is complete in all four places (TestElement lacks a ctest label, but TestGraphicElement lacked one at 02c too).

  I ran the TestModelIncludeCheck.cmake script against CheckModelIncludes.cmake in scratch: 14 cases passed.

  Not checked: I ran no build or test. Whether the C++ goldens (body, MCP, stacking, payload, scene) still match the code at 03 can only be settled by running `./build/test_wiredpanda TestElementBodySnapshot TestElementHandler TestStackingSnapshot` and the payload/scene snapshot classes on a full build. The per-commit strings check settles everything finding 1 needs without a build.

### PLAN

Read in full at 03-element-types: .claude/PLAN_03_element_types.md (705 lines) and its word diff against 02c-exception-boundaries; .claude/LEDGER_03_element_types.md (all 81 rows and the whole log); .claude/RENDERING_BASELINE.md (its plan 3 row and notes); .claude/RELEASE_NOTES.md (the plan 3 section); the CLAUDE.md diff; the diffs to PLAN_04, PLAN_09 and LEDGER_09. Checks run: every row hash exists, is an ancestor of 03-element-types, and has a subject that fits its row (74 hashes; only 97eb70b47, P3.28's, lies below 02c, and the row explains it). Every commit in 02c..03 was matched against the rows: one code commit (3617c558a) is in no row, and one docs commit (8a98e3127) changes a test golden. Every hash cited in the ledger and the plan was tested for ancestry: the plan's off-branch hashes are gpu-canvas citations, which are allowed, and the ledger's are mostly CI or measurement citations, except P3.27's "its place on this branch" and the header's branch point. P3.D1 to P3.D12 and P3.D8a are each defined once and used consistently. Every row ID appears in the log except P3.16c. For the open items, P3.26 is the only todo row and "Open decisions: none" is accurate. Recounted at 02c: GraphicElement.h's 763 lines, 35 virtual declarations and the .cpp's 853 lines; 31 subclasses; 15 updatePortsProperties overrides; 10 tr() files; 3 element QPointers. Recounted at 03: the presenter classes against §3.9; the body goldens at 4.76 MB (§3.1 says about 4.5 MB); 293 files in the rename; the four-place registration of the 12 new or renamed test classes, all present; the rendering baseline percentages against the table; the strings golden's history (two commits); MCP's checks at 02c against the release notes. Scripts/check_exception_inventory.py was run on an exported 03 tree and passes (124 throw, 53 catch, 94 guardedSlot). CLAUDE.md's code evidence was checked against 03. Status at the tip came from diffing each document at 03 against 05-semantics: the plan 3 ledger, plan and baseline are unchanged, and the plan 3 release-notes section is unchanged. Not checked: whether the editor's Tx item in the release notes describes a real change (another unit's editor comparison); and, for each P3.23 family, whether its "name what goes" list matches every behaviour dropped, which belongs to the per-type behaviour units. Nothing was built and no test was run.

### TESTS

Read the full diff of `git diff 02c-exception-boundaries..03-element-types -- Tests/` (no .txt, .payload or .png) and exported both trees to /tmp/claude-1000/s/255042384893/scratchpad/types-review/TESTS/{old,new}. Static reading only: no builds, no test runs.

  Checks across the whole diff:
  - Assertions counted per test function (QVERIFY, QCOMPARE, QFAIL, QTRY_*), old against new.
  - Test functions removed against those added, to tell renames from drops.
  - Element type swaps in the mechanical conversions (old class against new ElementType, per hunk).
  - Every slot declared and defined.
  - Four-place registration (CMakeSources.cmake sorted, the runner's include and registry entry, add_test plus a label, ALL_TESTS) for all 12 new or renamed classes.
  - Duplicate anonymous-namespace and static names across test files (unity collisions).
  - The commit or ledger row behind every golden change outside the body snapshots.
  - Stale names in comments, using grep counts against App/MCP at 03 and git grep at 05-semantics.

  Results of those checks:
  - Every removed test function has a named cause (a commit, ledger rows P3.23e2 and P3.13c, or the commits that removed rotated malformed-SVG tests and themePath/updateTheme tests) or a stronger replacement: colorIndex became shownSlot, setWaveformValue became the high/low level tests, tooltip became helpText, setAudio became setNote, the playback tests moved to TestAudioService.
  - The remaining assertion reductions are cast checks (`QVERIFY(x != nullptr)` after qobject_cast) or hasAudio checks, which P3.9a removed.
  - Registration is complete. TestElement has no ctest label, but neither did TestGraphicElement at 02c, so that is pre-existing and like about 65 other classes.
  - No new unity name collisions.

  Read closely:
  - New test classes: TestAudioService, TestElementChanges, TestAppearanceKey, TestElementPresenters, TestElementOutline, TestParameters (spot checks), TestElementBodySnapshot structure.
  - The new IC hover tests in TestIC.
  - Goldens.cpp/.h (propertyKinds, pixmapIdentity).
  - TestPropertyShortcutHandler, TestSerialization, TestSceneConnections, TestTruthTable.
  - The IC integration test conversions: setOff became setOn(false) and the final values are set explicitly.
  - MCP TestElementHandler and TestBaseHandler.
  - The fuzz harnesses: FuzzUndo, FuzzRoundTrip's new parameter round-trip trap, FuzzOldFormat, FuzzStructured.

  No reads of freed memory found: the removed-IC hover test removes the item before it takes ownership, and m_hoveredIC is a QPointer that removeItem clears.

  Not checked:
  - Whether the regenerated body-snapshot and PNG goldens are correct (they were excluded).
  - TestSceneUndoredo, TestElementEditor and TestMainWindowGui beyond their per-function assertion counts and the comments listed below.

  Ledger rows P3.9c, P3.9i, P3.23e3, P3.23h and P3.29 and the 2026-11-01 review note (a fuzz comment naming the gone loaders, folded) were checked so as not to report anything twice. None of the findings below is recorded in the ledger.

### HIST

I read every one of the 158 commits in 02c-exception-boundaries..03-element-types by subject. For the 72 non-docs commits I read the full message and the stat. For the commits that were in question I read the diff itself: b6d0f855a, 8fd29d42d, cbbef39d2, 565c6ecfd, 5ee8c5181, 8f1ef96ab, 3617c558a, 4931c7547, 0ab1faa7a, 53868b2e8, d3ce33474, e70eadaf9, 4ec68fc80, ec8ce477c, 0cc247005, 8a98e3127 and 590ac9737.

  Checks run on every commit's tree, each exported into the scratch directory:
  - Scripts/check_exception_inventory.py, on all 158 commits.
  - The strings golden (Tests/Integration/TranslatableStrings/strings.txt) compared with the tr()/translate/QT_TRANSLATE_NOOP literals in App and MCP. This is a substring heuristic. I confirmed the C6/C7 case by hand with git grep.
  - cmake/CheckModelIncludes.cmake, the model include check, on every code commit from 66cf05d8a. It passes everywhere. I confirmed it catches an injected presentation include.
  - Scripts/fix_style.py on every code commit. Nothing to fix in any commit; I confirmed it does fix an injected out-of-order include.
  - The four-place registration of the 9 new QTest classes, each at the commit that adds it: all present.
  - CMakeSources.cmake lists against the files in each tree: consistent.
  - A scan of every added comment, per commit and at the tip, for plan IDs and history wording.
  - Every hash the ledger cites, checked for whether it is an ancestor of 03-element-types; the ledger's rows' Commits columns checked against the code commits.
  - Golden and fixture changes per commit, matched against the causes the messages name. mcp_responses.txt and bodies.txt match their messages.

  I also checked every finding's status at 05-semantics: 03-element-types is an ancestor; the exception inventory check passes there; the ledger copy and TestElementFactory.cpp are unchanged.

  What I could not check:
  - Whether each intermediate commit compiles and passes its tests (no builds allowed). My grep for declarations removed but still used produced only false positives (overrides, same-named members). It neither confirms nor rules out a commit that fails to build.
  - The "shown to fail by N mutations" claims in the messages.
  - Per-commit layering completeness beyond the include script.

### BUILD

Exported 02c-exception-boundaries, 03-element-types, 05-semantics and single commits with git archive into /tmp/claude-1000/s/255042384893/scratchpad/types-review/BUILD/. The repository was only read.

  CMakeSources.cmake. Every list is sorted, every listed file exists and none is listed twice. Every App/, Tests/ and MCP/ .cpp/.h is listed, except Main.cpp and Tests/Fuzz/*, which are listed elsewhere, as at 02c. Removed files are gone, and nothing outside .claude, *.md and *.ts names them. I checked this at every one of the 158 commits.

  Model include check. I ran cmake/CheckModelIncludes.cmake with the branch's lists: it passes at the tip and at every commit after 66cf05d8a. I also grepped the model files for presentation names used without an include, by forward declaration or bare name. The only hits are in comments, plus the model's own BodyPainter interface. pch.h holds only Qt and the standard library. I read Tests/Build/TestModelIncludeCheck.cmake.

  Unity collisions. I parsed anonymous-namespace, file-static and named-namespace definitions per target (lib and test) at both refs, plus file-scope `using namespace` leaks in tests (mega-unity order and batches of 8) and new #defines in .cpp files. No new collision. The two leaked same-name helpers (rectText, describe into TestPortLayoutSnapshot) are resolved by lookup inside the anonymous namespace. The EmptyMeasure and g_installed duplicates sit in distinct named namespaces.

  PCH-only includes. I simulated the include order of every .cpp at both refs against the Qt 6.12 and libstdc++ headers and diffed undefined and forward-only uses: nothing new apart from parser noise (QChar, QTest, namespaces).

  Windows macros. I checked the transitive project headers after <windows.h> in Main.cpp, TestUtils.cpp and MCPProcessor.cpp for Windows macro names: none.

  Strict-warning pitfalls. I grepped the added lines for useless casts, reserve() casts, qgraphicsitem_cast, QWARN, structured-binding and init-capture patterns, and shadowing: nothing actionable.

  Test registration. All 12 new test classes are registered in all four places.

  Exception inventory. Scripts/check_exception_inventory.py passes at 03 and at 05. I also ran it at all 158 commits (finding BUILD-2).

  Translations. I ran Qt 6.12's lupdate with the CMake options (-tr-function-alias tr+=PANDACEPTION, -I root) over the lib and app sources. Its output equals the committed strings.txt golden exactly at 02c and at the tip, so no translation context was lost in the renames. I also ran it at all 158 commits (finding BUILD-1). Q_DECLARE_TR_FUNCTIONS, QT_TRANSLATE_NOOP and translate() contexts at run time match the extraction for the element strings (trContext per type, GraphicElement, GraphicElementSerializer, ElementAppearance, Led/Clock/InputButton/InputSwitch/Text/AudioBox/Demux). PANDACEPTION_WITH_CONTEXT sites are all marked.

  Not checked, since it needs a build: GCC 13/15 -O3 -Werror, clang, MSVC and i386 diagnostics on the new code (CI's Build workflow settles them); actual unity and no-PCH compiles; .ts catalog contents beyond their contexts (catalogs are refreshed at release).
