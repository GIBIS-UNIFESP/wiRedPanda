# Adversarial validation of the redrafted stack (2026-12-21)

Target: `plans-redraft` at `63467eace8` (worktree `/var/tmp/wp-plans`), the plan and ledger files of plans 1 to 14
and the rules. Each pass reads a surface the earlier passes did not; each finding is recorded here when found, with
its disposition.

## Passes

1. IDs: every step-table row has a ledger row and the reverse; no ID twice; every cited ID exists.
2. Order: each plan's "Depends on", "Lands before" and branch lines against the rules' table; every use of a later
   plan's work is a hand-over, never a dependency.
3. Section references: every "§x.y" a plan cites, in itself or in another plan, names a heading whose topic matches.
4. Hand-overs: each "What other plans take" bullet against the receiving plan's own text, both ways.
5. Empirical: the claims about the code (files, functions, counts) read against the source on `05-semantics`.

## Findings

### Pass 1, IDs (scripted, read-only)

- Every step-table ID has a ledger row (no plan-only ID in any plan). Ledger-only rows are sub-rows, open questions
  and tasks found along the way, as the rules allow; the eight baseline rows added today are among them, like plan 5's
  P5.15 and the round's MC.12 before them. No ID is twice in a ledger's main table (plan 6's repeats are its
  adversarial-validation table, a second table by design).
- Every cited ID is defined by a row or a decision, except old IDs in "Was" columns, the rules' §5 map, plan 3's
  stub line naming the rows that left, and log lines of their date (P3.2, P3.12 to P3.16, P3.23, P3.27, P3.28, P8.12,
  P4.7e before its split). No defect.

### Pass 2, order (each plan's header; every reference to a later plan outside the hand-over sections)

- **F1. Plan 7 hands the runner and the editing session to plan 11; plan 10 owns both.** Plan 7 §2.12 (lines
  349 to 351): "Until plan 10 splits the scene into a document and plan 11 into an editing session … plan 10 moves the
  core and the count, plan 11 the runner"; its §8: "the runner, which plan 11's controller takes". Plan 10's §2.8 is
  the editing session and its §2.9 ends "the tab creates its simulation runner"; plan 11 builds only the controller.
  The pre-split text (`05-semantics:.claude/PLAN_06_core.md:349`, `:604`) said "a document and an editing session …
  plan 9 moves them" and "the runner, which its application layer takes": the redraft's split of that sentence was
  wrong. Introduced by `1a80668ba6` (plan 7). Fix: plan 10 for the session, the core, the count and the runner.
- **F2. Ports and wires leave the item tree in plan 10, but plan 1's hand-over names only plan 12 as keeping their
  accessors.** Plan 1 §9 (line 574): "a port's `pos()`, `scenePos()` and `transform()` and a wire's `path()`, which
  plan 12 keeps"; plan 12's P12.12 ("when ports and wires leave the item tree", its §2.4). But plan 10's §2.5 removes
  the port's item type and draws ports and wires by layers, so they leave the tree there, and plan 10 lands on its
  own: its §2.5 says nothing about those accessors. Plan 1's own §1 (line 64) already says "plans 10 and 12". Before
  the split one plan held both steps (`05-semantics` plan 1: "which plan 9 keeps"), so the redraft's mapping to plan
  12 alone introduced the gap (`b02b683ab8`, plan 1). Fix: plan 1 §9 names plans 10 and 12; plan 10's §2.5 keeps the
  accessors' meanings, held by plan 1's dumps, which already gate its landing.
- **F3. Ledger notes that moved with the presentation rows still cite plan 3's section numbers.** `LEDGER_04` P4.3b
  (line 32): "Deviation from §3.9's text", "§3.9's Labels bullet says what this delivers" and "§9's Plan 9 bullet
  names the hand-over" (plan 4's are §2.1 and §9's Plan 10 bullet); P4.7a (line 43): "§3.15 allows no silent no-op"
  (plan 4's §2.5 says it now). `LEDGER_03` P3.4's row (line 26): "as §3.11 has the scene do for every body", where
  §3.11 is now the stub pointing at plan 4 (plan 3's own §3.4 says "the hook plan 4's §2.3 uses"). Introduced by
  `ac72134003` and `2df50589b2` (the cut and plan 4). Fix: each names the section it means now.
- **F4 (minor, made stale by the redraft).** `LEDGER_03` P3.9j: "building each instance's internals (about 1.2 G) and
  deleting them (390 M) go with §2.7; plan 5's §2.2, §2.7 and P5.D1 record the measure". The bare §2.7 is plan 5's
  (plan 3 has no §2.7), and the internals now go in plan 8's last step (its §2.11, P8.15), plan 5's §2.7 removing only
  their other readers. Fix: "go with plan 8's last step (its §2.11)".

### Pass 3, section references (scripted for each file's own sections, read by hand for the rest)

- Own-section citations that name no heading: only F3's and F4's, plus citations of another plan's sections that the
  script could not attribute (plan 2's §2.13 to §2.18 and §4.2, plan 6's §2.0, plan 1's §3.1 and §4.8, the editor
  plan's old §2.10 to §2.14), each read and correct.
- **F5 (minor).** `LEDGER_02` AU.9 (line 191), as found: "clipboard, commands and ports are plan 9's; … the
  serializer plan 3's or 4's": the editor plan's old number unlabelled, and "4's" left at the ICs plan's old number
  (the renumbering matched "plan 4", not a bare "4's"). AU.10, AU.18 and AU.24 were relabelled yesterday; AU.9 was
  missed. Fix: "the editor plan's (plan 9 then)", "plan 3's or 5's".

### Pass 4, hand-overs (each "What other plans take" against the receiving plan, both ways)

- **F6. Plan 2 hands its presentation fixes to plan 3, and names no plan 4.** Plan 2's §3 is headed "In code plan 3
  rewrites" and its §13 "Plan 3" bullet keeps "the themed pictures", "the display's bounds", "the Text's hint" and
  "a custom picture that no longer loads shows its slot's default (§3.17, plan 4's P4.D2)"; §13 has no plan 4 bullet.
  Plan 4's header claims those very fixes ("its theme fix for the memory pictures, its §3.17 …, the display fix the
  picture key found, the hint's text"), and plan 3 after the cut no longer draws anything. Introduced by the cut,
  not fixed by `a04cbf3d8e`. Fix: §3's heading names plans 3 and 4; §13 gains a plan 4 bullet with the presentation
  fixes, taken out of plan 3's.
- **F7. The editor's split misplaces three hand-overs.** (a) Plan 10 §8 gives plan 12 "the session's visibility
  predicate and overlay state", but the overlay state as data is plan 11's (its §2.1, P11.1), which plan 12's header
  takes from plan 11; and the hand-over omits the presentation state off ports and wires (P10.11, §2.10), which plan
  10's own §2.10 says "plan 12's painters read". (b) Plan 9 §8 gives plan 11 "the selectors and the readout, in the
  application's layer": the layers are plan 10's (its §2.1); only BeWavedDolphin's controls left where they are is the
  controller's. Its bullets also put plan 11 before plan 6. Introduced by `3379a7a7aa` and `773240a923`.
- **F8 (minor). Hand-overs that name less than the receiver takes.** Plan 4's §9 has no plan 6 bullet, though plan 6's
  reference reads "plan 4's one element class" (its header); plan 1's §9 gives the memory probe to plans 5 and 8 but
  not to plan 10 or the round, whose headers take it ("the memory probe, where ports, wires and labels as plain objects
  show"; "its §4.2, §4.3 and §4.8"); plan 12's §8 omits the ports' slots in the core that plan 14's header takes from
  it.

### Pass 5, empirical (claims read against the code on `05-semantics`)

- **F9. Plan 6 says the reference flattens plan 5's decoded definitions; by design and in the code it reads its own.**
  Plan 6's header (line 17: "plan 5's shared IC definitions, decoded, which the reference flattens") and its §4.4
  bullet (line 1008: "flattening ICs from the definitions plan 5 shares, decoded") contradict the paragraph after it
  (line 1026: "The reference's own `.panda` reader (`PandaFile`, P6.4a) reads IC definitions and shares no code with
  the application's loader"), and the code: `Tests/Common/ReferenceNetlist.h:41` ("Its definition is read from its
  file by PandaFile, which has its own reader … so the reference never reads the instance's internal elements") and
  `ReferenceNetlist.cpp:73-86` (the IC's file path, nothing from the app's loader). Reading plan 5's decoded
  definitions would share a decoder error between the reference and plan 7's core, which compiles the same
  definitions: the independence the reference exists for. Pre-existing in part (`05-semantics` said "plan 4's shared
  IC definitions"); the redraft added "decoded" and made it the reason plan 5 lands first (`6d5843a8d2`, and plan 5's
  "Lands before: plan 6, whose reference simulator reads its definitions", `46ed152c33`). What plan 6 does take from
  plan 5 is the format its own reader reads (the saved pin order, the format fixes of plan 5's §1.2), and the
  boundary rule of plan 5's §2.8. Fix: plan 6's header and §4.4 bullet, plan 5's "Lands before" and §7, and plan 6's
  ledger log line, name the format, not the decoded definitions.

### Pass 6, the rules and the restructure itself

- **F10. The rules' §5 cites a file no branch holds.** It names `.claude/PROPOSAL_stack_from_scratch.md` as what the
  user approved; that file (and `PROPOSAL_shared_structure_stack.md`) is untracked in the primary checkout, so the
  citation resolves on no branch and the proposal is lost with the working tree. Fix: commit the proposal on
  `plans-redraft` beside the plans, or cite the approval without it.
- **F11. No row tracks the restack the redraft depends on.** The plans now place work where no branch has it:
  P1.50's commit is `668a32757b` on `03-element-types` (its row says done, P1.50b says where it was taken); plan 3's
  commits that hold plan 4's rows are to be split (LEDGER_03 line 12, LEDGER_04 line 13); plan 6's 215 commits are to
  be replayed over plan 5's new steps (P5.11, P5.20 to P5.22), which rewrite the IC's load and snapshot code that plan
  6's commits touch (`9f2173e5aa` changes `ICSimulation.cpp`); the branches are to be renamed (`03-element-types` to
  `03-element-model` and `04-element-presentation`, `04-ics-and-format` to `05-ics-and-format`, `05-semantics` to
  `06-semantics`) and `Scripts/check_stack.py`'s list with them; ten source files cite plan IDs that §5 renumbered.
  The proposal's §8 lists the last three as out of scope, but no ledger has a row for any of them, against the rule
  that every open item gets a row. Plan 1 says "slice 6 is the restructure's" for its own two rows only. Fix: rows
  for the restack in the ledgers whose branches it rebuilds (or one restack row in the rules' ledger-less §5, named
  by every ledger it touches), each saying what moves and how it is checked (the tip tree compared before and after,
  as the earlier restructures did).
- **F12 (nit).** The rules' line 4 grew to 154 characters with "(§5)"; every other line the redraft added is within
  120.

### Pass 7, the sections the redraft wrote (read whole)

- **F13. Plan 8 gates its last step on a memory figure the user has not set.** Its §2.11: "Shown to fail … by plan 1's
  memory probe, whose per-copy figure must fall to the state and the instance's own ports". Plan 1's P1.52 says the
  gates per copy are the user's to set, "until then each plan's end records the figures and no plan fails on them".
  "Must fall to" names no figure either, and the per-copy cost after plan 8 still holds the instance's port and label
  items, which plan 10 removes (plan 1's §4.8 names plan 10 for them). Introduced by `426eb0d4d4`. Fix: the deletion is
  shown by the accessor search; the probe records the drop against the figure before the step, and is held to a
  figure once P1.52 sets one.

### Pass 8, the ledgers' headers (branch and open lines)

- **F14. Plan 1's ledger says "Open decisions: none" with P1.52 open for the user.** P1.52, what memory each plan
  must reach, is "the user's to set" (its row), and every later plan's end records against it; plan 7's header names
  its own P7.38 the same way. Introduced by `b02b683ab8`. Fix: the open line names P1.52.
- Every other header's branch line follows the rules' table; the open lines of plans 5, 7, 9, 10, 12, 13 and 14 name
  rows that exist with the status they claim.

### Pass 9, the memory figures across plans

- **F15. One of the memory gates offered to the user cannot hold in the stack as drafted.** Plan 1 §8 (lines 555 to
  558) offers "at most 1 MB marginal per copy once the core simulates from compiled definitions", which is plan 7's
  switch; but plan 7 keeps every instance's internal elements through the switch for the exporters (its §2.15, P7.D9),
  and they are 82.6 MB per copy (plan 5 line 124, plan 1 line 424), so the marginal per copy stays near 80 MB until
  plan 8, unless the user takes P7.38 (built only when an exporter asks). The gates come from the shared-structure
  proposal, written before the export plan moved to follow the core. Fix: the offer ties that gate to plan 8 (or to
  P7.38 being taken), so P1.52 is not set to a figure no plan before 8 can meet.
- F10 widens: plan 1's §4.8 and §8 cite `.claude/PROPOSAL_shared_structure_stack.md` for the measurement and the
  gates, also untracked.
- The other figures agree where they repeat: 82.6 MB loaded and 84.3 MB simulated per copy (plan 1 §4.8, plan 5 §2.2),
  78 KB per copy per snapshot (plan 5 §2.7, its ledger's P5.21), 39,964 bytes of state.

### Pass 10, the ID scheme the user chose against the tables

- **F16. Plans 10, 11 and 12 have no "Was" column.** The user's choice was "Renumber IDs", with a "Was" column for
  each plan made of moved rows (the proposal's §8: "A plan made of moved rows (04, 10, 11, 12) numbers them from 1,
  with a 'Was' column"). Plan 4's table has it (`| Row | Was | Step | Slice |`); plans 10 (line 372), 11 (line 82)
  and 12 (line 154) have `| Row | Step | Slice |`, so the old ID of each row is found only in the rules' §5, and plan
  10's P10.12 to P10.17, whose old numbers are out of order (P9.14, P9.15, P9.16, P9.31, P9.28, P9.29), show nothing
  of it. Introduced by `3379a7a7aa`. Fix: the column, from §5's map, with "new" for P10.18, P11.4, P12.1 and "half
  of P9.11" for P10.11 and P12.1.
- **F17 (found fixing F9). Yesterday's cross-check broke the log's own rule.** It changed the 2026-11-04 log line of
  `LEDGER_06` from `PLAN_05_semantics.md` to `PLAN_06_semantics.md`, but the same ledger's 2026-12-21 line says "a log
  entry's file names are as they were", and no other ledger's old log line names a new file (searched). Introduced by
  `63467eace8`. Fix: the old name back.
- **F18 (found in a sweep of "plan 9" across every file). Four editor-meaning "plan 9" mentions survived.** LEDGER_02
  P2.38 ("plan 9's (P12.13 …)": plan 12's) and P2.40 ("plan 9's editor rework": the editor plan's, plans 10 to 12
  now); LEDGER_03 P3.7 ("Plan 9 extends it to six layers": plan 10) and its 2026-10-31 log line ("plan 9's label
  layer": plan 10's). Introduced by `a04cbf3d8e` (the ledgers' pass, which renamed the others). The rest of the sweep's
  hits mean temporal mode, plan 9's own, or are history ("plan 9 then"). Fixed.

## Dispositions (2026-12-21)

Every finding fixed in the commit that introduced it (a fixup, then `rebase -i --autosquash 05-semantics`), so each
commit reads as it should have. After the fold: 18 commits, the tree equal to the unfolded tip, no conflict marker in
any commit; each finding's old wording searched for and gone; plans 10 to 12's step tables each with the Was column and
every ID in its ledger. Five conflicts in the fold, each a later commit's edit to the same table row or log line,
resolved by keeping each commit's own change.

| Finding | Severity | Fixed in | What changed |
|---|---|---|---|
| F9 | important | plans 5 and 6, LEDGER_06 | The reference reads plan 5's format with its own reader (`PandaFile`), never plan 5's decoder, which plan 7 shares |
| F1 | important | plan 7 | Plan 10 moves the core, the count and the runner (its §2.9); plan 11 takes the count its clipboard and routing hold |
| F16 | important | plans 10 to 12 | The Was column, from the rules' §5 |
| F11 | important | LEDGER_03 to 06 | P3.31, P4.12, P5.23, P6.65: the restack's rows. The ten source files keep their old IDs, as §5 has code comments do |
| F15 | important | plan 1 | The 1 MB-per-copy gate holds from plan 8, or from plan 7 with P7.38 |
| F6 | medium | plan 2 | §3 is "In code plans 3 and 4 rewrite"; §13 gives plan 4 the themed pictures, the display's and the dial's bounds, the turning centre, the hint, §3.17 |
| F7 | medium | plans 9 and 10 | Plan 12 takes the presentation state, not the overlay state; plan 9's selectors go to plan 10, its bullets in order |
| F13 | medium | plan 8 | The probe records, and gates only once the user sets a figure (P1.52) |
| F14 | medium | LEDGER_01 | Open decisions: P1.52 |
| F2 | medium | plans 1, 10, 12, LEDGER_12 | Plan 10 keeps the accessors when ports and wires leave the item tree, plan 12 at the cut |
| F3 | minor | LEDGER_03, LEDGER_04 | Plan 3's old section numbers mapped to plan 4's |
| F18 | minor | LEDGER_02, LEDGER_03 | Four editor-meaning "plan 9"s |
| F4, F5, F8, F17 | minor | LEDGER_03, LEDGER_02, plans 1, 4, 12, LEDGER_06 | Section and plan references, the missing hand-overs, a log line's old file name |
| F10 | minor | the rules' and plan 1's commits | Both proposals committed with the commits that cite them |
| F12 | nit | the rename commit | The rules' header reflowed |

# Full validation (2026-12-21, at the user's "validate EVERYTHING")

Scope: every plan file, ledger and the rules on `plans-redraft` at `5ddd5e8fe1`, read in full, in stack order, each
plan with its ledger; claims about code checked on the branch the plan names (`master` for plans 1 and 2, the plan's
own branch for done rows, `05-semantics` for the tip). Numbered G1 on. Commit hashes in ledgers are stale by design and
not a finding.

## The rules

Checked: the evidence branches' counts (`gpu-canvas` 574 commits by 2026-10-20, of 655 now; `temporal-engine` 20 code
commits and 5 of review; `unified-event-engine` 55; `perf/load-hotspots` 93; `spike/gpu-scene` 5), `00-plans` from
`master`'s tip `f404b5285e`, the plans table against the files. The §5 map is checked with each plan below.

- **G1. The status vocabulary.** §3 allows `todo`, `doing`, `done`, `blocked`, `dropped`; §1 adds `carried`, which §3
  does not list. Two rows use a status neither defines: LEDGER_01 P1.47 `open`, LEDGER_02 AU.40 `open` ("no plan in
  the stack is recorded as owning `setLength()`, so it is open and unassigned"). Fix: §3 lists `carried`; P1.47 and
  AU.40 get a defined status, and AU.40 an owner (G2).

## Plan 1 and its ledger

Checked on `master`: `Scene.h:184-188` (the `items()` overloads default to `Qt::AscendingOrder`), `SceneUiBinder.cpp:59`
(the count from `scene->elements().size()`), `GraphicsView::wheelEvent`, the readers returning `bool` (`TestUtils.cpp:128,
146`); 100 test files call the readers (the plan says 99; the reads 656/9/139 lines with the definitions, the plan's
"about 590/5/90" without; not a finding). The memory figures agree with the proposal (84.3 − 64.6 = 19.7 MB; 84.3 MB /
39,964 B ≈ 2,100).

- **G2. P1.46 says done and open at once.** Status `done`; its note ends "Neither fix has run on a CI tip since the
  squash, so the row stays open." Fix: `todo` (or `blocked` on a CI run carrying both fixes), or the run recorded.
- **G3. P1.50b's mask removals have no rows where the work is.** P1.50b (todo) takes the body goldens on `master` with
  masks that "P2.92 and the floor's commit each remove". Plan 2a's §8 says it removes the blur masks, but LEDGER_02a
  has no row for it; plan 2's §2.26 and LEDGER_02's P2.92 (done) say nothing of plan 1's text masks, and plan 1's §9
  has no bullet for the floor's plan. After the restack P2.92's commit must delete the text masks and the floor a
  blur-mask path, each a change to done work with no row. Fix: a todo sub-row in each (P2.92a, a QF row), and plan 1
  §9 bullets for plans 2 and 2a naming them.
- **G4. The memory probe's assertions are undefined.** §4.8: "It asserts ratios and the marginal per copy, never
  absolute bytes", while P1.52 sets no figure and F13's fix says nothing fails on memory until the user sets one. A
  marginal per copy is a byte count; which ratio, against what bound, is not said. Fix: say what it asserts until P1.52
  is set (for example that the heap grows with N and each copy's figure is positive), and that the gates come with P1.52.
- **G5 (nit). `>## 7. Risks`.** The heading is a block quote (from `f0eeac4ae3` on `05-semantics`).

## Plan 2 and its ledger

Checked: the stack's chain, each consecutive pair an ancestor (00-plans to 05-semantics, exit 0 each); plan 2's
references to later plans under the new numbers (plan 6's §2.14 rebuild rule, P4.D2, plan 7's switch, plan 10's
indices, plan 12's BSP row), all right.

- **G6. Four code commits of plan 2's branch have no row (important).** Committed 2026-12-21 on `02-master-fixes` (and
  so in every later branch): `90dcd81287` the theme's port brushes and pens converted once (8.7 MB per copy of the
  16-bit CPU, half of plan 1 §4.8's "plan 2" memory figure), `df9a251e5b` a rollback records the embedded bytes it
  restored, `22ab116a5f` a drop payload that does not read is deleted (LEDGER_02c's log line 85 names the leak, no
  row), `2316b1b7a1` a stream error names its status. No row in any ledger, no PLAN_02 section, against the rules' §3
  "every code commit is listed in its row". P2.66's row (the wire index) also says nothing of the index kept only past
  16 wires, which `c4ca69610f` added for memory. Fix: rows P2.131 to P2.134 with their sections and §9 rows; P2.66's
  note amended.
- **G7. AU.40 is a `master` defect left without an owner (important).** Set Length and Auto Crop change a waveform's
  length with no undo step; the row says no plan owns `setLength()`. Plan 2's own §1 ("New defects": a defect found
  on `master` later gets its row here and is fixed by this file's rules) makes it plan 2's. Fix: a P2 row (through
  `SetLengthCommand`, which the row says exists), status todo.
- **G8. Plan 2 has not landed, and its ledger does not say so.** P2.110 to P2.130 (21 rows) are `doing`, "open until
  built and tested on the rebuilt branch"; AU.40 is open; plans 2a to 6 sit on the branch. The header's "Open
  decisions" names only settled items, and no row records the rebuilt branch's CI run. Fix: the header names the 21
  doing rows and what closes them (the rebuilt branch's build, suite and CI run), so the restack (P3.31 and on) waits on
  them or records that it does not.

## Plan 2a and its ledger

- **G9. The rendering baseline cannot run, and plan 1 owns no row for it (important).** Plan 1 §4.7 and the rules' §3
  have every plan's end run `Scripts/profile_probe.sh baseline`, which runs `run` and `runfit` on `clocked_2000`,
  `combinational_1000` and `ic_heavy` (`profile_probe.sh:166`). Since plan 1's change of 2026-12-14 (its log) both
  phases assert `check.clocks > 0` (`TestPerfProbe.cpp:421, 438`, on `01-characterization` and `05-semantics`), and
  `combinational_1000` has no clock (plan 1 §4.7 chose it as "no clock: the cost of frames of a circuit at rest"). So
  the script exits 1 at every plan's end: QF.7 and QC.6 are blocked on it "until the user rules", while LEDGER_01
  has no row for the defect and LEDGER_02a's header says "Open decisions: none". Every later plan's baseline row
  (P3.30, P4.11, P5.15, P6.64, P7.39 and on) inherits it. Fix: a plan 1 row (P1.53), owner of the fix (the clock check
  made conditional on a clocked circuit, or the circuit's phases checked another way), folded into plan 1's commit that
  added the check; LEDGER_02a's and 02b's headers name the blocked rows.
- **G10. The floor's order line keeps the old numbers.** Plan 2a line 13: "3 to 9, the model-cost round, then 10;
  plan 14 needs the floor". The redraft changed "plan 10" to "plan 14" in the clause but not the order. Fix: "3 to 12,
  the model-cost round (13), then 14". Introduced by `4f5ec67eac` (it renumbered half the sentence).
- **G11 (minor). The floor names a file `master` does not have.** §1.2 ("Read on `master`") and §1.3 cite
  `App/Core/AudioService.h:80` for the buzzer's Qt 6.7.3/6.8.3 comment; that file is plan 3's (`42edd4553e` on
  `03-element-types`). On `master` and `02a-qt-floor` the comment is `App/Element/GraphicElements/Buzzer.h:39`.
- **G12 (minor). QF.11 is done with no commit.** The cutoff raise is listed nowhere in the Commits column (the log
  places it in the code commit, `66e2d735f5`).

## Plan 2b and its ledger

- **G10 (widened).** Plan 2b line 11-12 has the same old order: "3 to 9, the model-cost round, then 10".
- **G13. Plan 2b's text stops at Qt 6.12.0 and omits five rows' work.** The title, the opening, §2.2 and QC.D3 say
  6.12.0; QC.9 (done, `2a70b1c4b5`) moved everything to 6.12.1, and §7's risk row still says "6.12.1 is taken when it
  ships". QC.8 (the aqtinstall stopgap), QC.10 (the macOS floor 14.4: deployment target, `LSMinimumSystemVersion`,
  the update checker's `macOsMeetsFloor()`), QC.11, QC.12 (the macOS drag marker) and QC.2f to QC.2h (the wasm,
  release and fresh-distro runs) have no section or step row in the plan; the macOS floor is a user-visible change
  the plan never names. Fix: the plan says 6.12.1, and a section and step rows for the macOS floor and the CI runs.
- **G14. QC.2b waits on something the rules forbid.** QC.2b is blocked "on the merge of the plans' branches into
  `master`", and the header says the same; the rules' §1 say nothing is merged into `master` (the user, 2026-10-21).
  So the row never closes, and the plan, whose landing needs every row closed, never lands. Fix: the user rules on what
  closes it (dropped, since branch protection is a repository setting outside the stack; or carried to whatever release
  step the user names), recorded.
- **G15. Plan 2b's open items are not in its header.** The header names QC.7 alone; QC.6 (blocked on the user's ruling
  on the probe, G9), QC.2f, QC.2g and QC.2h (each "needs the user's go-ahead"), QC.11 and QC.12 (a macOS run) are
  user choices or blocked rows too. Plan 2b has not landed (seven rows blocked) while four plans sit on it.

## Plan 2c and its ledger

- **G6 (corrected).** Two of G6's four commits have rows, in the wrong ledger: the stream error (`2316b1b7a1`) is
  LEDGER_02c's EB.11 and the leaked drop payload (`22ab116a5f`) its EB.12, both moved to `02-master-fixes` (EB.20, done
  2026-12-20, "so the move stands") while their rows stayed in 02c, where plan 2's AU.41 shows the practice of moving
  the row with the commit (QC.2a). The theme's brushes and pens (`90dcd81287`) and the rollback's recorded bytes
  (`df9a251e5b`) have no row in any ledger (searched for brush, rollback, rolled back). Fix: the first two rows moved to
  LEDGER_02 (EB.11 and EB.12 kept as pointers), the other two new P2 rows.
- **G16. LEDGER_02c says "Open decisions: none" with EB.24 blocked on the user's go-ahead** (per-commit builds of
  `fdb1c4675f` and `c50b6adf8e`). The plan has not landed while it waits. Fix: the header names EB.24, or the user's
  rules of 2026-10-23 and 2026-11-01 (the rules' §3: commits before the tip are not built one by one) close it as
  dropped.

## Plan 3 and its ledger

Checked: the plan's sections against plan 4's (§3.4's hook is plan 4's §2.3; §3.9 to §3.11 handed to plan 4's §2.1 to
§2.3; §3.13 hands where a click acts to plan 4's §2.4; §3.15 to plan 4's §2.5, plan 8's P8.15 and plan 12's ids), its
§9 hand-overs against plans 4 to 10, P3.26 carried to P8.15 (plan 8's last step, slice 7), and the split commit P3.31
must make (`aeb2cef2f`, recorded on P3.20 and P4.6). No finding beyond G9 (P3.30's baseline).

## Plan 4 and its ledger

- **G17 (minor). The rules' §5 map leaves out the rows split from plan 3's.** P4.6 (part of P3.20) and P4.10 (part of
  P3.25) are in plan 4's "Was" column but not in the map, which says P3.n stays P3.n "except the rows below"; a reader
  of an old citation of P3.20 or P3.25 is not sent to plan 4. Fix: the map's plan 4 row adds "P3.20 in part to P4.6,
  P3.25 in part to P4.10" (rules §5, from `8e082a5753`).
- **G18 (minor). P4.D3 and §6's risk row give the branch's count as `master`'s.** P4.D3 says "on `master` ... about
  2,360 constructions in 165 test files, plus 219 `new IC(`"; plan 3 §1 gives those for `03-element-types` and 2,111
  in 158 files with 192 `new IC(` for `master`. Inherited from the old P3.D9 (05-semantics' `PLAN_03_element_types.md`
  line 618). Fix: P4.D3 gives both counts, each with its branch.
- **G9 (widened).** P4.8 is `done` with a baseline taken while presentation was plan 3's, and P4.11's memory probe is
  `todo`: both wait on the baseline that cannot run.

## Plan 5 and its ledger

- **G19 (important; introduced by the first validation's F11 fix, in `5ddd5e8fe1`). The restack rows set checks the
  rules forbid.** P3.31 says "every commit built", P5.23 "every commit built", and P6.65 "the suite and the oracles
  green at the tip" as the local check. The rules' §3 say the commits a rebase rewrites are not built one by one and
  the whole suite is CI's (the user's words of 2026-10-23 and 2026-11-01), and EB.24 is blocked for exactly that reason.
  Fix: each row checked as the rules' §3 say: the tip trees compared (the split's tip with `03-element-types`'s but
  for P1.50's goldens; the renamed branches' tips unchanged), the ancestry pair by pair, conflict markers grepped in
  every commit, then the push and CI green.
- Checked: §2.7's ten test files (ten listed); P5.9's partner P7.29; §7's hand-overs against plans 6 to 10 (plan 9
  reads the delay key through the decoded definition, its lines 16 and 108); the header's open items against the rows
  not done (P5.11, P5.15, P5.15b, P5.15c, P5.20 to P5.23; P5.23 is not in the header: G20).
- **G20 (minor; F11's fix, `5ddd5e8fe1`). The restack rows are missing from their ledgers' headers.** LEDGER_03 and
  LEDGER_04 say "Open decisions: none" with P3.31, P3.30 and P4.6a, P4.11, P4.12 `todo`; LEDGER_05's "Open" list has
  no P5.23. The headers name what keeps each plan from landing, the restack first. Fix: each header names its restack
  row and its other `todo` rows.

## Plan 6 and its ledger

- **G21 (important). Evidence the plans cite in the scratch folder is gone, and the plan files do not say so.** The
  scratch folder is aged at 30 days (memory, 2026-10-20). Checked 2026-12-21, every scratch path in the plan and
  ledger files: 16 cited files are gone. LEDGER_06 already marks nine of its citations "(gone)" (lines 104, 200, 241,
  244, 383, 390, 400, 409), but these citations are unmarked:
  - PLAN_06 §3.3, lines 542, 643 and 660 to 663: the seven probe patches (`p530-*`, `validate-p53*`) and the N7
    worktree;
  - PLAN_06 §3.5 (lines 738, 739) and §3.6 (line 820): `n7-tree`, `corner-case-probes.patch` and
    `rulings-validation-probes.patch`;
  - LEDGER_02, lines 86, 112, 116, 183 and 210: `p259_probe.patch`, `probe/negzero.cpp` and `p263b/codegen/oom-b15f0fad`;
  - LEDGER_05, line 196: `p4_validation_probes.patch`;
  - LEDGER_06, line 380: `INVESTIGATION_P5.30b.md`.

  LEDGER_06's log of 2026-12-20 says "the probe files the rows cite are marked (gone)", and that marking pass covered
  only LEDGER_06's rows. The review and analysis records are left as written. The one file still present that a plan
  cites, `rulings-2026-11-11-probes.patch` (PLAN_06 line 846, LEDGER_06 line 424: R8 and R9, P6.D36 and P6.D37), will
  age out too. Fix:
  - each unmarked citation of a gone file gets "(gone)", as LEDGER_06 already does;
  - the surviving patch goes somewhere that does not age out, a probe branch as `probe/qc2d-yardstick` was, and its
    two citations move there.
- **G22 (minor). LEDGER_06's open-decision list leaves out P6.35,** which its validation table calls "Not decided. The
  window question stays with the user (open decisions)" and plan 6 §7 lists as not decided. It waits on P6.34's count
  first, so the list should name it as waiting on that count. Fix: add P6.35 to LEDGER_06's open list.
- **G20 (widened).** LEDGER_06's header lists the user's open decisions only: no line names P6.64 or the restack P6.65,
  and plan 6 §5's step table has neither of them, nor a sentence saying they are rows, as plans 3 and 4 have.
- Checked: plan 6's 117 step rows against LEDGER_06's (the same, plus P6.64 and P6.65); its hand-overs in §9 against
  plans 7 to 9; the header's dependence on plan 5's format through the reference's own reader; §4.12's CI note against
  the rules' §1 (nothing is merged into `master`).

## Plan 7 and its ledger

- **G23 (important). An open decision in plan 7 has no ledger row.** §2.13's table, row "The user's Restart starts
  every clock and output afresh": "Kept as a power-on of the core, or dropped, by name: an open decision for the user,
  with a runner test either way". LEDGER_07 has no row for it (no "Restart" anywhere in it), its header does not name
  it, and plan 7 §6 does not list it. Fix: a P7 row (P7.40) for the ruling, named in §6 and in the header's open
  decisions. Also minor: §4's step table and the sentence under it leave out P7.35 and P7.37, which are §2.3's steps,
  and P7.39, the baseline row.
- Checked: §1.1's counts on `master` (`Simulation.cpp` 693 lines, its header 212; 16 blockers in `Commands.cpp`,
  three in the workspace, two in the export controller, one each in the registry, clipboard, wire routing and
  BeWavedDolphin, as listed; `kMaxSettleIterations` 10; 95 test files call `initSimulation()` against the plan's 98,
  inside the counting method's spread). The hand-over of `KernelLogic` from P4.7b; §2.12's hand-over of the core and
  the count to plan 10 and of the suspend count to plan 11; §8 against plans 8 to 14; P7.38 in the header.

## Plan 8 and its ledger

- **G24 (important). P6.42d was decided on 2026-12-13, but two ledgers still list it as open.** P6.42d's own row says
  "Decided by the user as package C (2026-12-13); the moves are not started", and plan 8 §2.7 says "P6.42d's package
  C, chosen by the user". The ANALYSIS_05 record (line 1972) says package C covers P8.11, the P8.9 oracle part, the
  race-mark reference half and P8.D1's unseeding, with P8.D6 widened to every platform. But LEDGER_06's open-decision
  list, item 4, says "P6.42d: generate mode for the SV tests (row P6.42d). Waits on your ruling", and LEDGER_08's P8.20
  says "the sequencing is open; whether P8.D1's unseeding moves forward, which needs a separate ruling". These lines
  predate the redraft (05-semantics). Fix: LEDGER_06's item 4 moves to a "Ruled 2026-12-13" line, and P8.20 records
  package C's ruling and is carried (to P6.42d) or done as a decision, its log line dated.
- **G25 (minor). Plan 8 says both that the builder keeps no list of undriven inputs and that P8.7 reads "the builder's
  list of undriven inputs".** The header (line 13): "plan 7 keeps no list of undriven inputs ... the open-input query
  P8.7 builds on them"; §2.6 (line 144): "found through the builder's list of undriven inputs". Inherited from
  05-semantics (its lines 13 and 155). Fix: §2.6 says "through the open-input query P8.7 builds on the builder".
- Checked: §1.1's line counts on `master` (`ArduinoCodeGen.cpp` 1,443, `SystemVerilogCodeGen.cpp` 1,519, one
  `== Status::Active` each); `defaultValue()` reads, 11 in the Arduino exporter against the plan's 10 (the count
  includes a comment or a declaration; not a finding); §1.2's "no workflow installs iverilog" holds on `master` and
  `02-master-fixes`, while 05-semantics's `build.yml` installs it on Linux X64 (P6.42d); P8.15 closes P3.26; §8's
  hand-overs to plans 9 and 10.

## Plan 9 and its ledger

- **G26 (minor). Plan 9 §2.6 states two opposite rules for a running clock.** "A free-running clock never settles, so
  the answer says so instead of looping. Correction: a loop that oscillates in temporal mode (the ring oscillator)
  never settles ... A running clock settles, since the settle holds it." The first clause is what the correction
  withdraws, and the plans' rules keep no history in their text. Inherited from 05-semantics' `PLAN_07_temporal_mode.md`.
  Fix: the bullet states the corrected rule alone: an oscillating loop never settles, and the settle stops at its budget
  and says so; a running clock settles, since the settle holds it.
- Checked: §1.1's MCP claims on `master` (`set_input_value_response` is an object with `additionalProperties: false`;
  `simulation_control` takes an action); P9.18 and P9.19 from plan 8's P8.12 and P8.7; §2.2's decoded-definition read
  against plan 5 §7; the 20 ledger rows against §4's table and §6 (P9.20 is the baseline row).

## Plans 10 to 14 and their ledgers

- **G27 (minor). Plan 14 names a stale Qt ceiling and the old plan count.** §1.4 (line 140) says the matrix after plan
  2b is "the floor (6.8.3) and the ceiling (6.12.0, macOS 26), and the release is on 6.12.0", and §3's last pitfall
  (line 315) "the ceiling (6.12.0, plan 2b)"; QC.9 moved the ceiling and the release to 6.12.1 (the same drift as G13,
  inherited from 05-semantics' `PLAN_10_gpu_canvas.md`). Line 145 says the Qt floor's plan is "outside the ten plans",
  true of the old stack and not of fourteen: introduced by the redraft's renumbering (`89e70f9829`, plan 14). Fix:
  6.12.1 in both places; "outside the numbered plans".
- **G28 (minor). Plan 12 points to a decision on `CacheBackground` that no section makes.** §1 (and plan 10's §1.4)
  say the view keeps `GraphicsView`'s `CacheBackground` "or drops it by name with the reason (§2.1)"; §2.1 lists the
  surface `CanvasView` keeps and never names it, and no row of LEDGER_12 holds the choice. Inherited: the old editor
  plan pointed to its §2.11, which did not name it either. Fix: §2.1 states it (keep `CacheBackground`, or drop it by
  name with the reason), and P12.4's note carries it.
- **G29 (minor). Plan 10 §1.1 counts `addItem` 14 times in `Commands.cpp`;** `master` has 9 calls to `addItem` and 5
  to `addItems`, so the 14 is both. Inherited from the old editor plan. Fix: "`addItem` and `addItems` 14 (9 and 5)".
- Checked on `master` (all match): `Scene` as a word 1,373 times in 216 files and `GraphicElement` 1,489 in 241;
  `Scene.cpp` 1,386 and `Scene.h` 553 lines; 11 signals; every other `Commands.cpp` count; the module-qualified
  includes, 15 in five `*UI.cpp` files; 315 calls of Qt's selection API in `Tests`; plan 3's include check
  (`TestModelIncludeCheck`, 14 cases: 12 `expect_*` and 2 inline, with its CTest entry); `Scripts/profile_load.sh`'s
  four modes; `find_package(Qt6 6.2)` (6.9 for WebAssembly); the build matrix (6.8.3 and 6.9.3, macOS 15 on 6.8.3,
  macOS 26 on 6.9.3); the workflows plan 14 §2.12 names (fresh-deps has apt lines only; translate's `update-sources`
  is its one configuring job; the i386 job is in `build.yml`). `perf/load-hotspots`: 93 commits, 59 `perf`, 14 `docs`,
  11 `test`, 5 `fix`, 3 `refactor`, 1 `build`, as plan 13 §1.2 says. Every row the five plans cite exists (P2.33 to
  P2.89, EB.5, EB.13, P3.9j, P3.11, P4.3, P4.5b, P5.5, P5.6, P5.12, P1.23, P7.D1, P4.D5, plan 2's §2.13 to §2.18,
  plan 1's §4.2, §4.3 and §4.8). The baseline rows P10.19, P11.5, P12.14, MC.12 and P14.26 are ledger-only, as in
  plans 3 to 9. The ledgers' rows match each plan's §4 and §6; headers name their open questions.

## The rules' §5 map against the old ledgers

- Checked (read-only script over `05-semantics`' nine old ledgers, 443 rows, each ID's first row): every old row
  mapped by §5 lands on a row that exists in the new ledgers, and its step text matches (ratio ≥ 0.6, section numbers
  masked) for every row but P4.11 → P5.11, which the redraft rewrote on purpose (the IC hand-over is plan 5's), its note
  saying so; P8.15 no longer claims it. G17's two partial moves (P3.20, P3.25) are the map's only gap.

## Plan 2, the sections not read before (§2.10 on)

- **G30 (minor, same class as G21). Two review records plan 2 cites exist nowhere.** `full-pass.md` (PLAN_02 lines
  445 and 452, LEDGER_02 line 137, P2.110) and `refold-result.md` (PLAN_02 line 989, LEDGER_02 lines 156 and 157,
  P2.129 and P2.130) are in no branch (`master`, `02-master-fixes`, `05-semantics`), not in the scratch folder, and not
  on the disk. Inherited. Fix: each citation marked "(gone)", as LEDGER_06 marks its own; the findings they held are
  restated in the rows already, so nothing else is lost.
- **G31 (minor). Plan 2 §9 has no row for P2.109,** §2.36's fix (a save on Windows while Qt's watcher holds the
  target), though every other fix with a §2 section has one (P2.108 above it, P2.114 below). Inherited (absent on
  `02-master-fixes` and `05-semantics` too). Fix: `| P2.109 | A save on Windows while Qt's watcher reads the target
  (§2.36) | the helpers only | none |`. The other 23 LEDGER_02 rows absent from §9 are rounds, records, test repairs
  and harness fixes, which §9 (fixes and the goldens they touch) does not list.
- **G32 (minor). Plan 2 §13's bullet for plans 10 to 12 says "It keeps the clone drag's hot spot"** (line 1265): the
  redraft turned "Plan 9 keeps" into "Plans 10 to 12 keep" and left the singular. Introduced by `ade9e14653`. Fix:
  "They keep".
- Checked: §2.10 to §14 read in full. The renumbered references hold: §3's plans 3 and 4, §4's plan 5, §5's plan 7
  (with plan 6's §2.14 rebuild rule and plan 1's §4.5), §6's plan 8, §7's plans 10 to 12 (P2.89 plan 10's, §7.8's
  P12.13); P2.D5, P2.D7 and P2.D10's plan numbers; §13's per-plan list. The section texts of §2.37 to §7.11 cite older
  commit hashes than their rows; stale hashes are not a finding.

## Empirical pass (read-only scripts over plans-redraft)

- Cross-plan section references ("plan N's §x", "its §x"): 46, every one names a heading of that plan.
- Row and decision IDs cited in the plans: every one is a ledger row or a plan decision, but eight deliberate old IDs
  (the "Was" columns, plan 3's list of moved rows, plan 1's "P1.50 was plan 3's P3.2"; P3.D8a is defined).
- Own-section pointers in every ledger row's step and every plan's step table: 985, each an exact heading of its plan.
- **G33 (minor). Plan 2a still calls itself one commit.** Its opening ("in one small commit of its own"), its header
  ("one slice of one commit (§4)") and §4 ("One commit: the floor is one number") predate LEDGER_02a's restructure of
  2026-12-19, which split the commit into tests, code, docs and recipes, and CI, and says "the one-commit rule the
  branch was created under no longer holds". Inherited. Fix: the plan says one slice of four commits, as the ledger has
  it.
- **G34 (minor, with G24). Plan 8 still had iverilog on the Linux jobs only.** Package C (ANALYSIS_05 line 1972, the
  user's ruling of 2026-12-13) widens P8.D6 to every platform; plan 8 §2.8 said "iverilog joins the Linux jobs" and
  P8.D6 named no platform. Inherited. Fix: §2.8 and P8.D6 say every platform, citing package C and P8.20; folded with
  G24 into `f04259b198`.
- G28's fix, the decision stated: `CacheBackground` dropped by name. Read in Qt 6.9.3's `qgraphicsview.cpp`:
  `setTransform()` calls `recalculateContentSize()`, which sets `mustResizeBackgroundPixmap` (lines 469–471, 3860), so a
  zoom repaints the cached background; `scrollContentsBy()` scrolls the pixmap (lines 3650–3665), which the CPU
  backend's blit does too. `master` sets the mode twice (`GraphicsView.cpp:48`, `Workspace.cpp:54`); plans 10 and 12
  named only the first.
- **G35 (minor). Plans 8 to 14's step notes leave out their end-of-plan rows, and plan 8's table leaves out P8.13a.**
  A ledger-to-plan check (`check_rows.py`, every row's ID searched in its plan): plans 6 to 14 hold every row but the
  baseline-and-memory rows P8.21, P9.20, P10.19, P11.5, P12.14, MC.12 and P14.26, and plan 8's §2.9 step P8.13a. Plans
  1 to 5's sub-rows found along the way are not in their plans, which the rules allow (a plan names its steps; the
  ledger adds what is found). Fix: each plan's "rows too" note names its end row, folded into `6fb13c1cb5`, which made
  them the baseline-and-memory rows; P8.13a into plan 8's table, folded into `f04259b198`.
- Not a finding: LEDGER_06's header does not name P6.30b6, blocked; it is blocked on the plan's own P6.6 and P6.7,
  which its notes say as the rules' §3 asks, and the header lists the user's decisions. Every other ledger's blocked
  rows are in its header.

## The fold (2026-12-21)

Seventeen fixups folded by an autosquash rebase of `plans-redraft` onto `05-semantics`: the plan 2 group (G6 to G16,
G30 to G33) into `ade9e14653`; G18 into plan 4's commit; G19, G20, P6.66 (G21's surviving patch) and G23 into
`5ddd5e8fe1`; G21, G22 and G24's plan 6 lines into plan 6's; G21's LEDGER_05 line into plan 5's; G24's P8.20, G25,
G34 and P8.13a into plan 8's; G26 into plan 9's; G28 and G29 into plans 10 to 12's; G27 into plan 14's; G35's end
rows into `6fb13c1cb5`. Every conflict was a log line two commits appended at the same place, resolved by hand in the
order the pre-fold tip had them. Checks:

- The folded tip's tree equals the pre-fold tip's but for one log line in LEDGER_14, rewrapped in its resolution
  because the pre-fold line ran past 120 columns.
- No conflict marker in any of the 18 commits (`git grep` per commit); each consecutive pair an ancestor of the next.
- Re-run on the tip: the cross-plan references resolve (the only unresolved IDs are the 8 deliberate old ones); every
  ledger row of plans 6 to 14 is in its plan; every blocked row is in its ledger's header but P6.30b6 (not a finding,
  above); no trailing whitespace, one final newline per file.

The backup branch was deleted after the tree check. Nothing is pushed.

## Left for the user

Each has a ledger row and is named in its ledger's header:

- QC.2b (LEDGER_02b): `master`'s required checks wait on a merge into `master`, which the rules' §1 puts after the
  stack; dropped as a repository setting, or carried past plan 14 (G14).
- EB.24 (LEDGER_02c): a per-commit build the rules' §3 leaves out; run, or dropped (G16).
- P1.53 (LEDGER_01; QF.7 and QC.6 wait on it): how the rendering baseline's circuit with no clock passes the probe's
  clock check (G9).
- P7.40 (LEDGER_07): the user's Restart, kept as a power-on of the core or dropped (G23).
- P6.66 (LEDGER_06): where the last surviving probe patch is kept (G21).
- QC.2f to QC.2h (LEDGER_02b): go-ahead for the three dispatched runs.

## Found while weighing the open decisions (2026-12-21)

- **QC.2f's way to run is not available.** Its note offers "a `workflow_dispatch` run", but `wasm.yml` (on `master` and
  on the stack) has only `on: push: branches: [wasm]`, and its last two steps commit the build to `site` and dispatch
  `site.yml`; a workflow can be dispatched only if the default branch's copy declares `workflow_dispatch`, which
  `master`'s does not. `deploy.yml` and `fresh-deps.yml` declare it on `master`, and deploy's six upload and publish
  steps are guarded by `github.event_name == 'release'`, so QC.2g and QC.2h can be dispatched as their notes say.
- **QC.2b's count is seven, not six.** `master`'s required checks (`gh api .../branches/master/protection/
  required_status_checks`) are ten job names, each with its runner image and Qt version; seven name Qt 6.9.3. The row
  also names the `Qt6.12.0` jobs, which QC.9 renamed `Qt6.12.1`: every Qt or runner bump renames a required check.

## The rulings (2026-12-21)

All six were ruled on 2026-12-21 and written in six commits on `plans-redraft`:

- QC.2b dropped: `master`'s required checks are changed by hand in GitHub at the merge. Ten required jobs, eight of
  which the ceiling's matrix renames (seven `Qt6.9.3` jobs, and `ubuntu-24.04 Qt6.8.3` by its image).
- Every commit of the new stack built and tested on its own, at writing and at every rewrite (the rules' §3); rows
  P1.54, P2.136, QF.14 and QC.13; EB.24 unblocked and widened to its branch.
- P1.53: each baseline circuit checked by the kind it is declared (`PROBE_KIND`, `clocked` or `rest`).
- P7.40: Restart kept as a power-on of the core (P7.D12), in slice 6.
- P6.66: the probe patch let go; P6.7f asserts the clock's ruled waveform over the probe's 13 delays.
- QC.2g and QC.2h dispatched on the tip; QC.2f closes on the WebAssembly build in ordinary CI (QC.14).

The dispatches wait on a push: every local stack branch differs from its remote copy (the remote `02b-qt-ceiling` is
`0a8a37fc2d` of 2026-12-19, the local `3240175df4` of 2026-12-21), so a run dispatched now would build a stale tree.
The user chose "Wait for QC.14": once that job is on `02b-qt-ceiling`, the branch is pushed once and QC.2g and QC.2h
are dispatched on the same tip.
