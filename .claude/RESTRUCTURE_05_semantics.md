# 05-semantics: pending work

Branch `05-semantics`: 145 commits above `04-ics-and-format`. The App four-state code, the reference oracle and simulator, the random-circuit and trace code, the docs diff, and the earlier-branch reviews and restructure plans on the tip were read in full. Nothing has been built, tested, linted or run for this analysis; that waits for validation at the end of the stack.

## Decisions for you

- **P5.6b, a zero-delay loop's event.** Option A (the inputs read Unknown, as §2.7 is written) or option B (one cause's changes arrive together). Recommended: B. B changes §2.7, §2.15 and §4.4, the reference, three tests and the L1–L10 mutants. See `REVIEW_05_reference_rounds.md`, item 1.
- **Review packages A–D** in `REVIEW_05_reference_rounds.md` ("The rulings asked, in packages"). Package A first: P5.6b and the Unknown rules depend on it.
- **D2, a history rewrite:** the folds, the split and the message corrections (items 73–81). Every hash changes, so the rewrite must leave the tip tree byte-identical.
- **D3, release notes** and whether the export's power-on change is intended for users (items 68 and 69).
- **D4, the four hash-format goldens in `84567fc`** (item 82): print them readably, or reword the message to say they were checked by regeneration only.
- **D6, the 133 review findings** (items 83–88): either disposition each one, or close the review as superseded, with the live ones moved into ledger rows first.
- **The 12 plan and ledger files for plans 06–10** (`PLAN_06`–`PLAN_10`, `PLAN_09a`, `LEDGER_06`–`LEDGER_10`, `LEDGER_09a`), added by `10b45e5856` on this branch. No decision recorded on whether they stay here.

## Code: the four-state kernels (App)

Read in full: `App/Simulation/KernelLogic.cpp` (462 lines), `App/Element/OutputMark.h`.

1. **`readBothWays` costs 2^n per evaluation, twice per memory element.** It enumerates every reading of the Unknown or Error inputs; `runMemory` calls it for Q and ~Q, and the `decides` loop adds a factor of n. The worst case is an all-Unknown 11-input mux: 2,048 readings, plus about 2 × 11 × 2,048 kernel calls per tick. Not measured. Action: measure an all-Unknown mux and truth table per tick, then keep the enumeration or add a closed form for mux and demux.

## Code: the reference oracle (Tests/Common)

Read in full: `ReferenceKernels.h` (86 lines), `ReferenceKernels.cpp` (322 lines).

6. **The oracle and the kernel use different mechanisms for the same rule.** The oracle (`referenceMemoryStep`) takes every order of the inputs that change in one step and merges the outcomes; the kernel (`runMemory`) keeps each input's last sampled level and marks reads Unknown. They agree on every test case. Nothing proves they agree on all cases. Add a probe that changes two inputs in one round, in each combination, and compares oracle and kernel.
7. **The SR flip-flop's S and R.** The oracle uses the current S and R at the edge; the kernel uses the last sampled ones (`KernelLogic.cpp`, `srFlipFlop`, `r[6]`, `r[7]`). They differ only when S or R changes in the edge's round. Confirm with the probe in item 6.

## Code: the reference simulator and the tests (Tests)

Read in full: `ReferenceSimulator.h` (274 lines), `ReferenceSimulator.cpp` (2,242 lines), `ReferenceNetlist.h` and `.cpp`, `RandomCircuit.h` and `.cpp`, `PandaFile.h` and `.cpp`, `TraceEngine.h` and `.cpp`.

20. **`PandaFile`'s reader shares the format revision and the element type descriptor with the app** (`App/Element/ElementTypeDescriptor.h`, `App/Versions.h`), so a revision change, or a descriptor's `key` or `group`, moves both. Add a test that loads a fixture written at the previous format revision.
25. **Brace style is mixed** in `RandomCircuit.h` and across `Tests/Common` headers. Pick one form for the directory's new headers. Nit.

## Tests: pending fixes

28. **`testReaderAgreesWithTheLoader`** compares pin counts only. Compare element types and parameter values too.
30. **`testMemoryStoresWhatEveryOrderAgreesOn`** (`TestReferenceSimulator.cpp`, around line 725) checks only `isLevel`, which a wrong level passes. Give each `Case` its expected one-at-a-time level and compare it.
33. **`testUnlockAtAnEdgeTimeRunsThatEdge`** (line 2237) uses `QEXPECT_FAIL(..., Abort)`, the only code-side record of P5.8b. The ledger row is still `todo`; keep it open until the fix removes the marker.
34. **The SR flip-flop's S = R = 1 case with stored Q high, at the reference level.** The App level is written (`testSRFlipFlopNotPermittedWithQHighIsUnknown`, not run). The reference's `testMemoryOutOfDomainRowsAreUnknown` still drives Q low only (item 43).
35. **No unit test drives an Unknown select with agreeing data, for the demux.** The mux test (`testMuxUnknownSelectWithAgreeingDataReadsTheData`) is written, not run. The demux analogue is not. This is P5.32c.
38. **`testSelfContainingIcTerminates`** asserts `errorNets() >= 1`, which accepts any number of errors. Pin the count the loop yields, read from a run.
42. **Test counts disagree.** P5.6 says "43 cases"; the 2026-12-11 log says "TestReferenceSimulator 73 of 73"; the tip has 71 test functions in `TestReferenceSimulator.cpp` and 21 in `TestReferenceNetlist.cpp`, where P5.4a says 19. Take the counts from one `test_wiredpanda` run, and state the command.
43. **P5.36a stays open** until the stored-Q-high case exists at both levels. The log's close with P5.6a (2026-12-20 entry added) is superseded; the App level is written, the reference level is item 34.

## Engine and spec

45. **The SystemVerilog export seeds Mux and Demux outputs to 0**, against its own comment. `App/CodeGen/SystemVerilogCodeGen.cpp` 725–729 says "Unseeded: the simulator starts them Unknown", and the next line is `reg <var> = 1'b0;`. `93a5b96029` removed the same seed from feedback gates and left Mux and Demux alone. Ledger row P5.45 records it. Either drop the seed to match the comment, which is what `93a5b96029` chose for other gates, or fix the comment. Check it under the generate-mode run (`GENERATE_EXPECTED_SYSTEMVERILOG=1`) first, since that is the only run that sees the difference. Set the variable for that command only; a plain run must not export it.
47. **Plan §5's step table lacks the 20 ledger rows added after it:** P5.44 to P5.63. Give each a slice, then add it to §5 after its parent row, as the earlier 24 were.

## Rulings waiting on you (`REVIEW_05_reference_rounds.md`)

53. **Code changes the review proposes, all waiting for rulings:** (a) and (b)–(j) and the packages; item 1 (P5.6b) and item 2 (memory per input, reopened by the 2026-12-10 probe, P5.6e); item 4 (A-alone tier); item 5 (publications due at the budget, package D); the Rx default (item 10).
54. **Status of the review's items at the tip:**
    - (f), the `keepsState` branch it would delete: still at `ReferenceSimulator.cpp` 1341–1342.
    - (h), a rebuilt clock keeping its old reference: still as built (1313–1315; `nextDue` 1147).
    - P5.20's silent pass counter: `m_counters.unconvergedPasses += …` at 2144, 2149, 2177, with no hard failure.
    - P5.43, `Element::isValid`: still at `Element.cpp:850`.
    - P5.4f, the current-format-only gate: `PandaFile.cpp` 463–465 (`version != FormatRev::current`).
    - Item 10, an Rx with no Tx: the reference returns Unknown (`ReferenceNetlist.cpp` 343–344), not the port's default, so §2.2 and the reference disagree.
55. **`ANALYSIS_05_corrections.md` proposes; it decides nothing.** Two things in it are stale: its P5.42d synthesis cites the `highLow` seeds (`highLow` is gone; the Mux and Demux seeds at 726–731 remain, item 45), and it plans iverilog in "every job that runs the suite" (the tip installs it on the Linux x64 build only; the P5.42d row says so). Its critic's gaps: no single owner for how each kind of Unknown is read (its "conflict 8"); three incompatible identities for a definition ("conflict 3"); the §2.14 survival sentence edited by five recommendations; and a staleness check between "built from" and "stored now" that nobody proposes.

## Ledger, log and validation

65. **P5.8b's row** stays `todo` until the QEXPECT_FAIL marker (item 33) is removed.

## Docs and release

68. **Release notes have no plan 5 section.** `.claude/RELEASE_NOTES.md` ends at plan 4. Add one, in plan 4's form, covering: outputs start Unknown; flip-flops and latches store Unknown where data changes in an edge's round; the output mark on LEDs, segments, buzzers and audio boxes; the export's power-on change (item 69). This is D3.
69. **The export's power-on change is user-visible and unrecorded.** `93a5b96029` removes the seeded `reg` declarations and `highLow()` from the SystemVerilog export, so a feedback node starts `x` where it started at 0. Decide whether the change is intended (D3), and record it.
71. **`CROSSCHECK_reviews.md`** was read earlier, but its 05-relevant items are not yet recorded or checked at the tip: DUPES-R18, DUPES-D27/28/29/30/32/33/37, GAPS-1 to GAPS-5, FORWARD-1 to FORWARD-4.
72. **The 60 earlier-branch docs commits** are classified by file only (their content is not read). Say if you want them read.

## Commits and messages (D2)

The folds are commits that a reader of the final branch would not need on their own, each into the commit it corrects or depends on.

73. **Fold the comment rewraps and wording** (`style(sim)`): `38af964` into `74e3fa3`; `3507f1e` into `48a37f2`; `12c9f98` and `a3c1ce7` into `cdd96e7`. `a3c1ce7` is labelled `style` but changes the comment's content (it adds the held ruling), so it is not a style commit.
74. **Fold the rename into the commit that made the class:** `95b43a6` (`Circuit` to `HandCircuit`) into `a937a1f`, which added `class Circuit` to `TestReferenceSimulator.cpp`. The rename avoids a unity-build clash with `struct Circuit` in `TestPointerSnapshot.cpp`, a clash the commit itself introduced.
75. **Fold the flip-flop goldens into the rule that changed them:** `84567fc` into `841c1cc`. The latch golden change in `765e483` stays with its latch change.
76. **Fold the counters' reset input, its preamble and its goldens:** `63fbe54` with `284f665`, `fe48593` and `b91b40e`. The goldens depend on the preamble, which sits between them, so the change does not stand alone until they are together.
77. **Fold the surviving hunks of `26eb354` into `1814d23`**, the rule they describe. Its `highLow()` comment is deleted by `93a5b96` anyway.
78. **Split `0905463`** (test-only, `fix(sim)`) into two commits: the `.panda` reader's container bounds (`Tests/Common/PandaFile.cpp`) and the reference's refusal of a self-containing IC (`ReferenceNetlist.cpp`/`.h`, `TestReferenceNetlist.cpp`). The `fix(sim)` label on a test-only commit should also be checked; nothing in `App/` changes.
79. **Message: `93a5b96` has a title and no body.** The body should state the export's behaviour change, its reason, and its effect on users (item 69).
80. **Message: `b91b40e` says "snapshot goldens"** but also regenerates `SavedPayload/ICComponents/*.payload` (2 binary files), `SceneSnapshot/ICComponents/*.txt` (2), `IcPreview/*.txt` (2) and `SimulationTraceSnapshot/Components/*.txt` (2). Name them in the body, or fold per item 76.
81. **Message: `bca0dbb` says "every existing cell is unchanged" for the six atlases.** The atlases are PNGs, so the claim is not checkable from git. Say that the snapshot test is the check, in the verification step.

## Message and goldens (D4)

82. **`84567fc` says "only the memory elements' rows change".** Checked in part. The 19 table goldens without counters change 11,823 cells, all to `U`. The two counter goldens change 369 cells between 0 and 1 (197 in up-down, `observed=8`; 172 in modulo, `observed=10`); the file does not say which element each column is, so the claim that these are memory outputs is not verified. It needs the column-to-element map the golden test writes. The four hash-format goldens (CPU and fetch stage) change 6,211 hex digits, which a reader cannot map to elements. Either print them readably, or state in the message that they were checked by regeneration only. This is D4.

## Review findings (D6)

These come from the review files on the tip. Each item lists the findings it covers, with their IDs.

### `REVIEW_05_semantics.md`: 133 findings not named in Verification

83. **Partly fixed:** READERS-2 (`PandaFile.cpp` 470 catches `bad_alloc` around `parsePayload`; the claim that allocations are sized from file bytes outside the guard is not re-checked); OPEN-9 (the 2026-12-10 six-Nand probe answers it; the ruling is open).
84. **Live in code:** ENGINE-1 (P5.30c); KERNELS-3 (a plain Unknown replaces changed data at `KernelLogic.cpp` 209–216); KERNELS-5 and TODO-A-7 (the reference copies `muxSelectLines` and the Mux and Demux kernels); KERNELS-6 and REF-ROUNDS-5 (the D latch rule is written twice: `referenceDLatch` and `memoryLevels`); READERS-1 (`PandaFile.cpp` 60–61, "as the app orders pins"); TODO-A-16's wireless labels (L0 to L2 only, `RandomCircuit.cpp` 424); TODO-B-11 (`atMostInFlatOrder`, which is the flat order the sweep is meant to check); REF-ROUNDS-2 (the covering-rule comment at `ReferenceSimulator.cpp` 1876); TESTS-11 (the modulo generator's docstring has no Reset input, `create_level5_modulo_counter_4bit.py` 8).
85. **Not settled** (the cited code moved, or the claim needs a run): READERS-4 (`ReferenceSimulator.cpp` 1411 is not `observed()`); REF-ROUNDS-1 (the cited line is a `branchOf` lambda, not the `settleLoop` call); REF-ROUNDS-3 (`followOrders` at 921 has a `thenB` branch the finding does not mention); KERNELS-2 (depends on P5.36 and P5.6d); TODO-A-5 (whether the sweep checks the production kernels); KERNELS-4 (the spec's deciding-input wording, guide 930; the XOR case not run).
86. **History** (commit messages or attribution; a fix needs D2): ENGINE-2, ENGINE-3, TESTS-1, TESTS-3, KERNELS-10, KERNELS-11, HIST-BUILD-10, HIST-BUILD-11, HIST-BUILD-13, HIST-BUILD-18, HIST-BUILD-20, LEDGER-13, LEDGER-21, TESTS-8, HIST-BUILD-14, LEDGER-2, READERS-7 (commits missing from a row's Commits column; not re-checked against each row). Also HIST-BUILD-09 and LEDGER-1 (fixed in the log; their CI result is not in the record).
87. **Ledger, plan and guide, live:**
    - Open decisions: HIST-BUILD-19, LEDGER-8, OPEN-1, TODO-A-12, TODO-B-14. The open-decisions list (`LEDGER_05_semantics.md` 14–16) names P5.6b only; P5.6e, P5.4f, P5.42d and P5.13a wait on the user and are not on it.
    - Headers and counts: HIST-BUILD-15, LEDGER-6, OPEN-17.
    - Missing rows: OPEN-18, TODO-A-18, LEDGER-3 (item 47).
    - Missing probe patches: OPEN-5 (item 59).
    - Plan §8 and §9 still name the narrow fix: OPEN-7, TODO-B-12, TESTS-6, LEDGER-11 (plan 1603 and 1620).
    - P5.30 says 17 goldens; the commit changes 16: ENGINE-4, TESTS-9, LEDGER-16 (plan §6, P5.D25).
    - P5.43b repeats `b78c7ee63`: LEDGER-5, HIST-BUILD-17, TESTS-7, TODO-B-9 (item 51).
    - P5.6a's status and the P5.36a close: TODO-A-14, OPEN-12, LEDGER-14 (item 43).
    - Blocking chain for P5.30b6 and the deadlock: OPEN-3, TODO-B-1, ENGINE-5, TODO-B-2, LEDGER-12, OPEN-11.
    - Plan's P5.30f fix design: KERNELS-1 (plan 764–767 would class Error held steady as a change).
    - Not individually re-checked: OPEN-2, OPEN-6 (a ruling), OPEN-8 (order of work), OPEN-14, OPEN-15, OPEN-16 (§6 lacks the 2026-11-03 second-reader ruling), LEDGER-9, LEDGER-15, LEDGER-17, LEDGER-18, LEDGER-19, TODO-A-2, TODO-A-3, TODO-A-6, TODO-A-9, TODO-A-10, TODO-A-11, TODO-A-13, TODO-B-4, TODO-B-5, TODO-B-6, TODO-B-7, TODO-B-8, TODO-B-10, TODO-B-15, TESTS-4, READERS-6.
88. **Spec text, live** (the plan or guide states the wording the finding quotes; not re-decided): OPEN-10; SPEC-02 (§2.10 "from a level"; `PLAN_05` 267–270); SPEC-01 (no time quantum); SPEC-03 (And(1,1,0) under §2.5 and §2.12); SPEC-04 (alias chain with no end); SPEC-05 (an Rx with a wire and no Tx); SPEC-06 (P5.D6 still says "else Error"; plan 1399–1402); SPEC-07 (plan 173); SPEC-08 (the promise is in the guide only); SPEC-09 (the SR example has no "toggled from" qualifier; plan 116–118); SPEC-10 (§2.0 and the guide word sampling differently); SPEC-12 (P5.29's step cannot pass as written; ledger 116); SPEC-13 (a memory's own Q as an input); REF-TIME-1 (a half period that is not a whole nanosecond); REF-TIME-2 (P5.D36's grid against P5.D14's settle hold).

### `REVIEW_05_reference_rounds.md` and `ANALYSIS_05_corrections.md`

Covered by items 53–55.

### Earlier-branch reviews and restructure plans on the tip

89. **`RESTRUCTURE_04_ics_and_format.md`, still live:** item 20 (`TestSceneUndoredo::testPasteAfterUndoDiscardsTheRedo`, `TestSceneUndoredo.cpp:3067`, builds `AddItemsCommand`s and never pastes; the rename is pending); item 16 (`buildPortMetadata`'s doc comment at `IC.h:128` says "scans elements, sorts by Y/X position"; the function takes `inputs` and `outputs` lists, `IC.h:129`); item 24 (a depth-two file-nesting probe; not found, and `TestICRegistry.cpp:422` covers blob nesting); item 25 (a v2.3 off-grid test; `offGridCase` is gone, not found by grep); item 27 (the raw `ICFileCache` pointer, `IC.h:86` and `IC.cpp:338–345`; still open).
90. **`RESTRUCTURE_03_element_types.md`, still live:** item 15 (`Element::setParam` still asserts on a wrong-kind value, `Element.cpp:204`; the debug run and the caller check are not done).
91. **`RESTRUCTURE_02c_exception_boundaries.md`:** items 1 (`c52c623b39` and `45e2798af6` do not compile on their own), 5 (`d181476d79`'s split) and 9 (the inventory table at `1920ddce22`) are commit-level and need the fold (D2). Not checked at the tip.
92. **`REVIEW_02_master_fixes.md`:** FUZZ-1 to FUZZ-7 are fuzz rounds, postponed by you on 2026-12-17. Not a finding.
93. **`REVIEW_02a_qt_floor.md`:** XPLAN-1 (the palette's drag has no picture on the IC trash buttons and drop zones; `TrashButton.cpp` and `ICDropZone.cpp` accept the palette's drag type; §1.2 says both drags end in the scene), not re-checked against the plan text. USERDOCS-7: the tip's `DEVELOPER_GUIDE.md:154` still reads "Multimedia and SVG", so only BUILD.md's wording is fixed. HASHES-1: a re-map finding; the stale-hash rule says it is not a finding, so withdraw it.
94. **`REVIEW_04_ics_and_format.md`** (70 of 73 findings open, per the review). None of the App changes it cites is changed by a 04..05 commit, and the ledger text it quotes is unchanged. Every finding below is live at the tip unless stated. None was re-run; the review's run commands are the checks to do.
    - **Copies read on the snapshot path (RELOAD-1, high):** `IC::loadState` reads the disk when the file exists, and only `UpdateBlobCommand` uses the carried bytes. A reload's undo returns the disk's v2 instead of v1 (`IC.cpp:252`, `ICLoader.cpp:128-129`); a reopened document with a kept copy shows the same fault (`Scene.cpp:253-258` never sets `fileCopies`). Fix: restore the snapshot's definition on every InMemorySnapshot restore.
    - **Embed and extract undo (RELOAD-4, partial):** a captured restore makes an IC file-backed again with bytes that differ from the file; the change is never offered on reopen. Fix: the review's "make the copy's hash honest" option, with the embed probe. The extract case does not hold.
    - **Unreadable file on undo (RELOAD-5, pre-existing, low):** an unreadable existing file drops a later undo (`ICLoader.cpp:234`, `Commands.cpp:633-637`).
    - **Restore order and port-only probes (RELOAD-2 latent; RELOAD-3 partial):** `Workspace.cpp:939-952` restores the new blob after `rollbackElements`; `testSaveChildICBlobFailureAtALaterTargetRollsBackTheEarlierOnes` checks ports, not circuits (`TestICInline.cpp:2053`); the reload-undo probes check port counts only (`TestICRegistry.cpp:228-229`). Plan §1.2 still says "restores nothing" (`PLAN_04:48-53`).
    - **Nested-file cache, one root (SHARED-1, EMBED-03, EMBED-04, FORMAT-03; EMBED-09 for the step count):** `onFileChanged` never refreshes a nested-only file's cache entry, so a revert is swallowed, a repeat report pushes another no-op step, and `copyOf` pairs new bytes with an old hash (`ICRegistry.cpp:111-118`, `:143-153`, `:159`; `Workspace.cpp:54-58`). A reload of a leaf with top-level and nested instances makes two undo steps (`:146-152`). Fix: invalidate the changed path before the reload loop. This is the highest-value cluster after RELOAD-1.
    - **Open-time reload failure (EMBED-02, FORMAT-06, BUILD-03; same root):** `reloadChangedFileCopies` (`ICRegistry.cpp:211-233`, called at `Workspace.cpp:665`) has no catch, so a changed IC file that no longer reads makes the whole document fail to open. Fix: catch per file, keep the copy, report once; add an EXCEPTION_INVENTORY row (EMBED-11).
    - **Pre-4.1 copy lookup (EMBED-01, FORMAT-04; same root):** the old branch (`IC.cpp:179-188`) never calls `savedFileCopy`, so a nested file gone or changed in a pre-4.1 outer file is read from disk. Fix: look up the copy first, as the QMap branch does; probe on `Tests/Integration/SavedPayload/BackwardCompatibility/v2.3/display-4bits-counter.payload` with `dflipflop.panda` deleted.
    - **Copy size (EMBED-05, FORMAT-05; same root):** `fileCopiesOf` (`Workspace.cpp:62-89`) stores an IC file's full bytes, including its own `fileCopies`, and each nested file again; a file N levels down is stored about 2^(N-1) times. Mechanism confirmed by reading; the sizes are the reviewer's model, not a run. Fix: strip the inner `fileCopies` when packing a copy; a size test on a three-level chain.
    - **Missing-file save and watch (FORMAT-02 partial, EMBED-07; EMBED-06, SHARED-3):** a copy saved while its file is missing gets an empty hash (`Workspace.cpp:57`); `watchFile` on a missing file never adds it to `m_absentFiles` (`ICRegistry.cpp:70-77`); a nested file deleted in a session is never re-watched after the outer reload throws (`:166`, `:201-206`). Fix: keep the hash read from the document; handle an absent file in `watchFile`.
    - **Preview (SHARED-2, EMBED-08):** the hover preview is keyed by (definition, directory) and reads nested files from disk (`ICPreviewCache.cpp:58-61`, `ICLoader.cpp:493-529`), so a nested reload or a copy-based instance shows a stale or null preview. `ICPreviewCache.h:24` and plan §2.3 are wrong too. Fix: key by bytes.
    - **Pin order and names:**
        - PINS-01 (high): the runtime pin order for an older file uses each boundary element's own port positions as the tie-break (`PinOrder.cpp:158-161`). For multi-port elements whose port index is not in position order (4-output `InputRotary`, `Display14`/`Display16`), the IC's pins are permuted against master, and wires bind to other signals. The review's emulation gives [3,0,2,1] for a 4-output InputRotary. Fix: order by port index, compare element positions only, and fix the comment at `:62`. Take this first; it silently changes existing circuits.
        - PLAN-01 and PINS-02: a portable save writes IC pin names as shown (`ElementSerializer.cpp:150`, `:163/:184`), so the bytes depend on the interface language. `RELEASE_NOTES.md:223` is false. Fix: `keepNames = !slim`, or write `sourceName()`; a probe under TagTranslator.
        - PLAN-02 with PINS-03: `setName` on existing IC ports (`ElementSerializer.cpp:474`, `:524`, `:744`, `:779`) clears the derived name source, and the skipped reload path never restores it (`IC.cpp:153`, `:235`). A label or rotation undo in a translated language freezes the names. `testLoadInputOutputPortRenamesExistingIcPorts` asserts the old rename (`TestElementSerializer.cpp:444`). Fix: give a saved name only to a port the load adds; re-pin the test.
        - FORMAT-01: an embedded IC tab's save writes no `inputOrder`/`outputOrder` (`Workspace.cpp:349-356`), so the next load re-orders by snapped positions. Fix: build the inline blob's metadata through the same helper as `save(QDataStream&)`.
        - PINS-04: `pinsInOrder()` mutates the kept order from `save()` and `autosave()` (`Workspace.cpp:480-481`, `:800`, `:1033-1049`), which undo does not cover, so the saved order depends on autosave timing. Fix: a const order in `save()`; update the kept order only on an explicit save.
        - PINS-05: the tour's clocks are set at y=±60 (`MainWindow.cpp:1610-1611`), off the half grid; the load snaps them to ±64, so the next save differs. Fix: place them at ±64, or pass them through `snapToGrid`.
    - **Golden accounting in the 04 ledger** (HIST-2, PINS-06, PLAN-04, FORMAT-07 for `66abca3c8`; PLAN-03, HIST-3, PINS-07, FORMAT-08 for `9f1f197a6`; HIST-6, PINS-09): `66abca3c8` changes 410 payloads, not 368: 346 drop a ` [...]` suffix, and 42 change because unlabelled boundaries take their type name (F-21/C-10). `9f1f197a6` gives all 410 payloads both order keys, and 13 also move off-grid elements; the ledger's 362/48 split is wrong. The `TestWorkspaceFileops` expectation (100 to 104) and `wireless_passthrough` are not named in its message. Fix: correct P4.4, P4.12 and F-29 (`LEDGER_04`:24, :33, :269); reword the messages under D2.
    - **Byte-for-byte round trip (FORMAT-09):** no test saves and reloads a document holding pins and snapped positions and compares bytes; `testSavedPayload` compares one save with its golden. Fix: a second-save comparison in `testSavedPayload`, and a probe where the saved order contradicts the positions.
    - **Tests and CMake** (BUILD-01, SHARED-4, HIST-10; BUILD-04; BUILD-02): `TestICDefinition` and `TestICPreviewCache` have no `LABELS` entry, so `ctest -L unit` skips them; the 05 CMake diff adds labels only for the new `TestRandomCircuit`/`TestReference*` classes. `ICRegistry.cpp:469` names `onFileChanged` as a caller of `reloadTargetsAtomically`; the callers are `reloadFile`, `embedICsByFile` and `extractToFile`.
    - **Ledger and plan wording** (PLAN-05, HIST-4, RELOAD-6; PLAN-06, FORMAT-10; PLAN-07, BUILD-02, EMBED-11; PLAN-08, PLAN-09, HIST-8; PLAN-10, EMBED-10; PLAN-11 to PLAN-17; HIST-5, HIST-7, HIST-9, HIST-11; PINS-10):
        - P4.13's "four defects ... none is fixed here" contradicts the ledger's own defects section; the D-S1/D-C12 probe cells name marks that do not exist; the `76c8b225d` and `8427d8158` messages claim marks they do not add (`LEDGER_04:22-34`, `:93`, `:98-103`).
        - `RELEASE_NOTES.md:237` says the origin check is never reached; the code and P4.3 say a NaN-positioned line or text is refused only by it (`ICRenderer.cpp:66-67`).
        - `EXCEPTION_INVENTORY.md:220-224` (and rows 35 and 41) carry stale line references; the checker reads only the first column, so CI passes. Re-line them on the tip's numbers (`ICRegistry.cpp` rethrows at `:194`, `:406`, `:490`; `Workspace.cpp` guardedSlot `:837`, rethrow `:953`).
        - The ledger's merge-base is `d8f9e8765`, not an ancestor; `590ac9737` is current. Line 261 reads "`ae9d94050` to `ae9d94050`"; the original pair was "`0eb46b493` to `1352fb1bd`". F-19 names `ab73d69a5` as "not an ancestor", but it is one (`LEDGER_04:10`, `:207`, `:261`).
        - `PLAN_04:202-203` and P4.D2 still put the copies in the embedded-IC store; the code writes a separate `fileCopies` entry. "(B3)" and "F-30" resolve to nothing (`LEDGER_04:26`, `:267`).
        - `PLAN_04:179-181` (header order follows file order) is not what landed (the pins' order); no test makes the scene by an undo.
        - `PLAN_04:113-115`: the 32 MiB budget and the "keep released definitions or not" choice have no row (P4.10 measures the bytes key only). `RELEASE_NOTES.md:227`: the nested-reload change (P4.2a) is missing from the release notes.
        - The 05 ledger's open-items list (`LEDGER_04:12`) omits the unverified hash replacements, F-14/F-15 and the rulings cited from the other machine (PLAN-15).
        - Smaller: the mutation line numbers in P4.2a (`1578/1579`) do not match the tests (1642/1643 at `a0b27c6b9`, 1700/1701 at the tip), and the ICRegistry the mutation names has changed (PLAN-13). `ICRegistry.cpp:185` says "Cluster D" (HIST-11). `ICPreviewCache.h:24` and plan §2.3 (HIST-7, SHARED-2). `TestRenameOverReloads`'s flake sentence in `8427d8158`'s message (HIST-5; keep or point to F-19/F-02). `81636b9ba`'s message omits the `fileCopies` entry and the reload extraction (HIST-7). `IC.h:130` describes a removed scan and an unused `Element*` overload of `buildPortMetadata`; `SystemVerilogCodeGen.cpp:185` and `TestIC.cpp:86` name `buildPortLabels()`, which is gone (PINS-10).
    - Not verified here: every claim rests on the review's reading and its own runs, none repeated. The run commands in each finding are the checks to do. The P4.13 rewrite and the inventory re-line are doc work and need no decision.
    - The ledger's open-items list and plan §1.2 are doc work for P4.13 and the inventory.
95. **`REVIEW_03_element_types.md`** (48 of 51 findings open, per the review).
    - **History, to fold under D2 (items 73–81):** the strings golden's `ElementEditor` C6 and C7 lines (BUILD-1, GOLDENS-1, GOLDENS-2, HIST-02, PLAN-1); the tip has none. The exception inventory is out of step with the sources at 145 of 158 commits, from `25901d224` to `bbd294572` (BUILD-2, HIST-01). Fold `ec8ce477c`, `0cc247005` and `8a98e3127` into the commits that moved the lines. Both need a run at each restack commit, not only at the tip.
    - **Code, small:** `TestElementFactory.cpp:447/460/465` keeps the dead `|| ownClass` escape and the P3.23 clause (BUILD-5, HIST-06, PLAN-8). `CLAUDE.md:267` says `(And::updateLogic)`; the function is `andGate()` (BUILD-4, PLAN-7). `ElementSerializer.cpp:44` and `:731` name the wrong tr context (`ElementSerializer`, not `GraphicElementSerializer`) (BUILD-3). `Element.h` still carries the abstract-base brief at `:5/48` and the "Polymorphic hooks" bullet at `:62`; `ElementEditor.cpp:308` names `Element::setColor()`; `Commands.cpp:721` says `hasWirelessMode()` (PLAIN-1, PLAIN-2).
    - **Code, behaviour:** `Commands.cpp:1135` takes `%2` from the old elements, not the target type (DESCRIPTOR-2): "Morph 3 elements to And" when morphing to Or. `Scene.cpp:1727` records the holder as an element only, so a double-click after a wire press starts a label edit where Qt's press used to toggle the switch (EDIT-1; the review's fix stores the grabbed item). `PicturePresenters.cpp:317` repeats the `ParamId::On ? 1 : 0` rule that `InputLevel::levelSlot` defines (PRESENT-3). `ElementAppearance.cpp:151` reads a version from the first slot that holds a path, not the slot that loaded it, so an edit between two slots' loads is missed (PRESENT-1, with a scenario in the review). `ElementPictures.cpp` keeps every superseded version's raster until exit (PRESENT-2; the "bounded" sentence at `ElementPictures.h:46` is false).
    - **Tests, comments and names still naming removed APIs:** `TestElement.h:40/48`, `TestAudioBox.cpp:217/244/442`, `TestScene.h:150` (`AudioOutputElement`), `TestCommands.cpp:769` (`hasDelay()`, and the default-volume reason), `TestWirelessNode.cpp:97`, `TestInputRotary.cpp:425/613/689/712` (`m_locked`, "the one place"), `TestSceneUndoredo.cpp` and `TestElementEditor.cpp:1033` (`setWirelessMode`), and the fuzz comments that name `Element::loadNewFormat`/`loadOldFormat` with stale line numbers (`Tests/Fuzz/README.md:21`, `FuzzStructured.cpp:251`, `FuzzOldFormat.cpp:8-9, 361`, `TestClock.cpp:429`) (TESTS-1 to TESTS-7, GOLDENS-5, TESTS-2).
    - **Tests, coverage:** `TestElementBodySnapshot.cpp:365/387/438` pins the Node only in Light, so the indicator's theme rule (GOLDENS-3) is unpinned. The custom-picture states reach 9 of 27 appearance-capable types (GOLDENS-4; retitle P3.2, or add a few states). `FuzzRoundTrip.cpp:70`'s NaN comment is false: every double parameter refuses a non-finite value, so the NaN branch is dead (PARAMS-3).
    - **Params and comments:** `ElementSerializer.cpp:274` says the new `fromVariant` behaves "as the old loaders read it", but the old node, rotary and delay loaders took an unreadable value as 0 (PARAMS-1). `ElementSerializer.h:70` names the removed `loaded` hook (PARAMS-2). `SceneItemRegistry.h:95` names one reader of `m_elementsInIdOrder`, not the second (PERF-1).
    - **Ledger and notes:** `RELEASE_NOTES.md:172` says "not yet confirmed by ear" for P3.24, which is done (PLAN-4). `RELEASE_NOTES.md:177-185` (plan 3's MCP items) describe bounds the client already had at 02c (PLAN-3). `LEDGER_03:97` cites `3d8c16258` as "its place on this branch", which is `a85e40cb9` (HIST-07, PLAN-5). `LEDGER_03:71` and `:44` leave `3617c558a` and the split parents' commit lists incomplete (PLAN-2, PLAN-9). `LEDGER_03:233` leaves four debug-only failures with no row (PLAN-6). `3617c558a` (test-order cleanup, no row), `4931c7547` (a `test:` commit carrying an App assert: `Element.cpp` now asserts on a wrong-kind value; HIST-05), `53868b2e8` (message blames plan 3 for the delay bound; HIST-08), `8fd29d42d` (unbounded variants, fixed later by `cbbef39d2` and `565c6ecfd`; HIST-03, partly), and `3617c558a`, `5ee8c5181`, `8f1ef96ab` (late fixups as separate commits, against the ledger's "folded" line; HIST-04).
    - **Behaviour findings to settle with a scene event test:** the morph undo text (DESCRIPTOR-2) and the Scene double-click (EDIT-1).
    - **Downgraded by the review:** HIST-03's renderer claim is overstated (the SVG renderers were never bounded); PARAMS-1's ledger note is wording only on a fresh element.
96. **`REVIEW_02c_exception_boundaries.md`** (44 of 57 open, per the review). Checked against the tip. Still live:
    - COMMANDS-5: `CommandUtils::abandon` still asserts (`Commands.cpp:172`).
    - COMMANDS-4: partly. A push no longer drops for an update; the redo tail's handling for other commands is not checked.
    - UIREPORT-8: `Workspace.cpp:963` still pushes outside the try, and its comment still calls the drop a handled path. Fix: wrap the push in the same try, roll back the targets and the blob before rethrowing; test with a TestCommands fault hook.
    - IC-4: `ICLoader.cpp:97`, `:137`, `:160` still record every read for every IC, so each instance's snapshot carries every file in its tree. Fix: assign `m_filesRead` only to scene-level ICs; carry each file once per payload. Measure with heaptrack on `ic_heavy.panda` and a level9 CPU IC.
    - IC-5: `IC.cpp:207` still reads the `files` entry for every `InMemorySnapshot`, including the clipboard and clone drops, so a paste in another wiRedPanda can load a circuit from bytes the clipboard carries. Decide: restrict `files` to undo and redo snapshots, or record that paste restores from carried files and correct `SerializationContext.h`.
    - IC-2: partly. The undo reports the failure (`Commands.cpp:1747-1751`) and its text is corrected; the `m_pathInTrash` handling is not re-checked.
    - UIREPORT-6: partly. The GUI-test helper sets `interactiveMode` (`TestMainWindowGui.cpp:517-518`); the per-test list is not re-checked.
    - PLAN-5: the 05 inventory has no macro section, and the check has no macro pattern.
    - HIST-8 and INVENTORY-2: in-row line references are stale. The BUILD row cites `Scene.cpp:1568/1645/1725`; the handlers are at `:1616` (key), `:1711` (press), `:1789` (double-click). The ICRegistry row (`EXCEPTION_INVENTORY.md:212`) says `rethrown (:163)`.
    - HIST-3: `TestCommands.h:59` reads "Regression: D13"; `:113` reads "remaining upstream-lookup-fails throws". The review says both contradict the tests; not re-checked.
    - HIST-4: `TestICDropZone.cpp:100` carries "(EB.8)" and says the drop "changes nothing, both without a throw". The TestTrashButton copy was not found.
    - HIST-5 and PLAN-1: the ledger cites `a79c181a0` for CI run `40966577050`, which ran on `7affbfef8` (`LEDGER_02c` line 82, and the EB.15 citation). Restore the run's commit.
    - Not checked, or history: PLAN-4 and HIST-1, HIST-2 (the inventory check fails in history at 19 commits from `f780a8620`; a rewrite under D2), PLAN-8's EB.D1 row, PLAN-9 (the plan's §1 counts), COMMANDS-6's report check.

## Verification still owed

97. **Validation at the end of the stack:** build, `ctest`, mutation checks, lint and per-commit compile. The rule is that these run at the end, not per commit.
98. **Not verified:** the PNG content in `bca0dbb` and `5fdb67a`; the four hash-format goldens in `84567fc` (item 82); the test-only hunks other than the named commits; CI status (including the two items in item 86 that were fixed without a CI result on record).
