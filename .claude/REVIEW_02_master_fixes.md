# Review of `02-master-fixes`

A workflow review (run `wf_f07e11fd-64c`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 77; confirmed 58, partly 16, needs a run 0, refuted 3, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: fixed-later 4, live 68, superseded 2.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| ELEMENT | 4 | 3 | 1 | 0 | 0 | 0 |
| SIM-CODEGEN | 7 | 5 | 2 | 0 | 0 | 0 |
| EDITOR | 7 | 7 | 0 | 0 | 0 | 0 |
| MCP | 7 | 3 | 4 | 0 | 0 | 0 |
| SCENE-UNDO | 9 | 8 | 1 | 0 | 0 | 0 |
| SCENE-PLACE | 7 | 4 | 2 | 0 | 1 | 0 |
| IC | 4 | 3 | 1 | 0 | 0 | 0 |
| FUZZ | 7 | 6 | 1 | 0 | 0 | 0 |
| SERIAL | 4 | 2 | 2 | 0 | 0 | 0 |
| DOCS | 15 | 12 | 2 | 0 | 1 | 0 |
| HIST | 6 | 5 | 0 | 0 | 1 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### DOCS-1 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:108`
- **Quote:** A commit cannot name its own hash, so the latest that records work (`docs: record P2.92 done, CI green`) is named by its subject, and each one before it is listed by the next
- **Problem:** P2.81 says it lists every docs commit on the branch, the latest named by its subject (AU.14, AU.39). Its list stops at `53066dd22` and names 6134e57d8 by subject, but 15 docs commits follow 6134e57d8 and none of them is in any Commits column. This is the same gap AU.39 closed, back again.
- **Evidence:** python3 chk2.py (scratch) lists the commits that are in no Commits column: 6134e57d8, 473c374d4, 570ea89db, 9f9472faf, 1994a642c, f38987786, eb3bb8816, 47bc2646f, 4a3bb656e, a852498eb, d12f2cd7c, bf30264e4, e5f52d3db, 7ddf3780e, 027ee3e1a, 0e5188c8b (6134e57d8 is the one named by subject). `git log --oneline 01-characterization..02-master-fixes | tail -40` shows these 15 after 6134e57d8 ('docs: record P2.92 done, CI green').
- **At the tip:** LEDGER_02 is identical at 05-semantics (git diff 02-master-fixes 05-semantics -- .claude/LEDGER_02_master_fixes.md is empty).
- **Fix:** Add the 15 docs commits to P2.81 (6134e57d8 included), and name the latest one ('docs: record the restack of 2026-12-10') by its subject.
- **Verifier:** Re-ran the check myself. A script collected every backticked hash in the Commits column of every table row in 02-master-fixes:.claude/LEDGER_02_master_fixes.md and compared them with `git log 01-characterization..02-master-fixes`. Exactly these commits are in no Commits column: 6134e57d8, 473c374d4, 570ea89db, 9f9472faf, f38987786, 1994a642c, eb3bb8816, 47bc2646f, 4a3bb656e, a852498eb, d12f2cd7c, bf30264e4, e5f52d3db, 7ddf3780e, 027ee3e1a, 0e5188c8b. None of them appears anywhere else in the ledger either (grep count 0). P2.81 (line 108) ends at `53066dd22` and names 6134e57d8 by its subject. It also claims that 'each one before it is listed by the next', which is false for the 15 that follow. AU.39 (line 198) records closing this same gap on 2026-10-28. At 02-master-fixes, PLAN_rules still says 'every commit is listed in its row'. One nuance at the tip: ae9d94050 (02-master-fixes..05-semantics) changed the rule to 'every code commit is listed in its row (a record commit is named in the log)'. At the tip, then, the gap breaks P2.81's own wording, not the rule. The record commits are not named by hash in the log either, so the contradiction stays.
- **Corrected fix:** Either list the 15 later docs commits in P2.81 (6134e57d8 included) and name the newest, 'docs: record the restack of 2026-12-10', by its subject, or, under the tip's rule (ae9d94050), reword P2.81 so it lists the docs commits only up to 6134e57d8 and says later record commits are named in the log.

### DOCS-2 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:13`
- **Quote:** Each fix is a slice of its own: its row is done once its tip is checked (the plans' rules, §3) and CI is green on it,
  and its notes name the CI runs.
- **Problem:** P2.97, P2.98 and P2.100 to P2.106 are marked `done`, but neither their rows nor the log names a green CI run. P2.103 to P2.106 also give no tip check. P2.103's only check ran on 'the plan 4 tree's copy', not on plan 2's tip. The log lines after 2026-10-29 (P2.97 to P2.107) record no CI. By the ledger's own rule these rows are not done.
- **Evidence:** Script over the rows (scratch): P2.97..P2.106 have no 'CI green'. P2.102..P2.106 and P2.97/98 have no 'Tip checked'. P2.103 row: 'Checked: TestElementEditor 74 of 74 and TestCommands 105 of 105 on relwithdebinfo with the change applied to the plan 4 tree's copy'. P2.104 row is only 'Shown to fail: ... TestICInline's C5 probe changes its file first'. In the log, `grep -n CI` finds nothing after the 2026-10-29 line. P2.98 row records only failed runs (Builds 41118394616, 41118394917, 41118400270).
- **At the tip:** LEDGER_02 unchanged at 05-semantics.
- **Fix:** Name the green Build/Sanitizers/API-docs runs on plan 2's branch for P2.97, P2.98 and P2.100-P2.106, and a tip check for P2.103-P2.106 on 02-master-fixes. Until then, set those rows to `doing`.
- **Verifier:** I scanned rows P2.97 to P2.107 at 02-master-fixes. None contains 'CI green'. P2.98's only CI clause is the failed Builds 41118394616, 41118394917 and 41118400270. Only P2.100 and P2.101 carry 'Tip checked 2026-11-01'. P2.97, P2.98 and P2.102 to P2.106 have no tip check. P2.103 reads 'Checked: ... with the change applied to the plan 4 tree's copy'. P2.104 to P2.106 hold only their 'Shown to fail' clause. The log (from line 254) names no CI run after the 2026-10-28 line for P2.92 ('CI green at `b4509215d`'). The 2026-10-29 to 2026-12-10 lines have no CI clause. The header (lines 12-14) says a row is done once its tip is checked and CI is green, with the runs named. The ledger is unchanged at 05-semantics (empty diff).
- **Corrected fix:** Name the green Build, Sanitizers and API-docs runs on plan 2's branch, and a tip check on 02-master-fixes, in each of P2.97, P2.98 and P2.100 to P2.106 (P2.100 and P2.101 need only the CI runs). Until then, set those rows to `doing`.

### DOCS-5 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_02_master_fixes.md:916`
- **Quote:** | P2.105 | The combinational fill's undo keeps the columns it added (§2.33) | the helpers only | none
  | P2.106 | A registration over a name in use loses that name's blob on undo (§2.34) | the helpers only | none
- **Problem:** §9 ('The fixes and the goldens each touches') has no rows for P2.100, P2.101, P2.102, P2.103 or P2.104. Two of those change a golden: P2.101 adds 37 pairs to the translatable-strings golden, and P2.103 removes its 'Change appearance' line. §2.31's own text says P2.103 removes that golden string. P2.105 and P2.106 sit after §7.8's row, against the section order AU.37 restored, and they lack the closing pipe. This is the gap AU.11 and AU.37 closed, back again.
- **Evidence:** `git show --stat 21e3df371` lists Tests/Integration/TranslatableStrings/strings.txt | 37 +++. `git show 63621a923 -- .../strings.txt` shows '-ElementEditor\tChange appearance'. In s9.txt (scratch, plan lines 837-925) the rows for P2.92-P2.96 (§2.26-§2.30) come before P2.39, and P2.105/P2.106 come last, after P2.38/P2.51 (§7.8) and P2.40.
- **At the tip:** PLAN_02 changed only its 'Lands before' line by 05-semantics (15b58a821).
- **Fix:** Add §9 rows for P2.100-P2.104, naming the strings-golden changes for P2.101 and P2.103. Point P2.100 and P2.102, which have no section, to their ledger rows as P2.39 does. Move P2.105 and P2.106 after P2.96.
- **Verifier:** Plan §9 (02-master-fixes:.claude/PLAN_02_master_fixes.md lines 837-921) has no row for P2.100, P2.101, P2.102, P2.103 or P2.104. The plan does not mention P2.100 to P2.104 anywhere (grep 'P2.10[0-4]' is empty). Two of them change goldens: 21e3df371 changes 'Tests/Integration/TranslatableStrings/strings.txt | 37 +++', and 63621a923 removes '-ElementEditor\tChange appearance'. §2.31 says 'The fix removes the macro and its golden string'. P2.105 and P2.106 are the last two rows, after P2.38/P2.51 (§7.8) and P2.40. They lack the closing ' |', and §2.33/§2.34 should sit after P2.96 (§2.30). One small correction to the proposed fix: P2.101 has no plan section either, not only P2.100 and P2.102. The §9 table is unchanged at 05-semantics; the only diff there is the 'Lands before' line.
- **Corrected fix:** Add §9 rows for P2.100 to P2.104: P2.103 (§2.31) names the strings golden losing 'Change appearance', P2.104 is §2.32, and P2.101 names the strings golden's 37 new pairs. P2.100, P2.101 and P2.102 have no section and point to their ledger rows, as P2.39 does. Move P2.103 to P2.106 after P2.96 in section order and close the P2.105 and P2.106 rows with ' |'.

### DOCS-7 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:64`
- **Quote:** - **Two transmitters can no longer share a label by an edit** (P2.18): the inline label editor accepted it, and so did
    editing two nodes together.
- **Problem:** The release notes leave out several fixes a user or MCP client would notice. P2.107 says only P2.27 was left out on purpose. Missing:
  - P2.102: a buzzer's old tone played on for about 220 ms after a frequency change and after switch-off.
  - P2.100: the search tab kept memory pictures in the start-up theme until a restart.
  - P2.18a: typing a Tx label past another channel ('a' on the way to 'ab') popped a warning dialog midway.
  - P2.39: the Python MCP client failed, and desynchronized, on any response over 64 KiB.
  - P2.76: MCP `instantiate_ic` with a blob that fails to load left the undo macro open, nesting every later command.
  - P2.101: the context macro's error messages could never be translated.
- **Evidence:** RELEASE_NOTES.md (lines 1-130) cites no P2.18a, P2.39, P2.76, P2.100, P2.101 or P2.102 (grep for those IDs finds none). The P2.107 row says: 'P2.27 (the priority walk) is left out: no trace changed'. Row texts for P2.102, P2.100, P2.18a, P2.39 and P2.76 are quoted from the ledger above.
- **At the tip:** The plan 2 section is unchanged at 05-semantics (later commits only add plans 3 and 4).
- **Fix:** Add short items: the buzzer stops its old tone at once (P2.102); search-tab pictures follow the theme (P2.100); typing a Tx label no longer warns midway (P2.18a, beside P2.18); the Python client reads long responses (P2.39); an `instantiate_ic` whose blob fails changes nothing (P2.76); error messages from files and the waveform editor can be translated (P2.101).
- **Verifier:** 02-master-fixes:.claude/RELEASE_NOTES.md (130 lines) cites none of P2.18a, P2.39, P2.76, P2.100, P2.101 or P2.102. The ledger rows describe effects users would see: P2.102, the old tone 'about 220 ms over the new one, and as long after switch-off'. P2.100, the search tab's latch and flip-flop pictures stale 'until a restart'. P2.18a, typing 'ab' past a Tx 'a' 'warns in a dialog midway'. P2.39, the client fails on a response over 64 KiB and 'desynchronizes the commands after it'. P2.76, MCP `instantiate_ic` with an inline blob that fails 'the macro stayed open, the next commands nested in it'. P2.101, 40 messages never reached the catalogs. P2.107's row says only 'P2.27 (the priority walk) is left out: no trace changed'. The diff of RELEASE_NOTES between 02-master-fixes and 05-semantics is a single hunk that adds lines after 128, so the plan 2 section is unchanged.

### DOCS-9 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/BeWavedDolphin/BeWavedDolphin.cpp:648`
- **Quote:** const int columnsBefore = m_model->columnCount();
          setLength(truthTableSize, false);

          qCDebug(zero) << "Setting the signal according to its columns and clock period.";
          const auto [cells, oldValues] = snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount()));
- **Problem:** P2.105's fix only covers a fill that grows the grid. The default length is 32 columns, and a circuit with up to four inputs has a truth table of 16 or fewer, so the fill usually shrinks the grid. setLength() then drops the extra columns before the snapshot is taken, so their input values are never saved. On undo, SetLengthCommand::undo() calls setLength(columnsBefore), which grows the grid back with zero-filled inputs (growInputColumns). The user's values in those columns are lost. The undo is not the inverse the commit message and §2.33 claim ('undo takes the values back and then the length'). §2.33 also says the fill 'grows the grid', and the only test (testUndoCombinationalRevertsColumnGrowth) forces growth with setLength(2).
- **Evidence:** BeWavedDolphin.h:268 `int m_length = 32;`. setLength() shrinks with `m_model->setColumnCount(simLength); m_edited = true; return;` (BeWavedDolphin.cpp:691-697) and grows with `DolphinEdits::growInputColumns(*m_model, m_inputPorts, oldLength, simLength)` (:704). SetLengthCommand::undo(): `QUndoCommand::undo(); m_setLength(m_oldLength);` (DolphinCommands.cpp:63-67). The test in f79df06ab calls `dolphin->setLength(2, false)` first. Neither test at 05-semantics (TestBewavedDolphinGui.cpp:2426, :2444) sets input values past the truth table and undoes. Run that settles it: a test on createAndCircuit (2 inputs, 32 columns) that sets an input cell in column 10 to 1, triggers actionCombinational, undoes, and expects 32 columns with that cell still 1.
- **At the tip:** on_actionCombinational_triggered is unchanged at 05-semantics (BeWavedDolphin.cpp:641-660). The only later commits to the file are renames (d3ce33474, 4b04c3809).
- **Fix:** Snapshot the cells that a shrink removes before calling setLength(), and restore them in the undo after the length grows back. For example, snapshot allCellIndexes(m_inputPorts, columnsBefore) before setLength, or have SetLengthCommand keep the dropped columns. Add a test of a shrinking fill whose undo restores a value past the new length, and correct §2.33's 'grows'.
- **Verifier:** I traced the code at 02-master-fixes. on_actionCombinational_triggered (BeWavedDolphin.cpp:641-662) records columnsBefore, calls setLength(truthTableSize, false), and only then snapshots allCellIndexes(m_inputPorts, m_model->columnCount()), i.e. the cells after the shrink. setLength (lines 683-711) shrinks with `m_model->setColumnCount(simLength); m_edited = true; return;`, which drops the trailing columns and their values. SetLengthCommand::undo() (DolphinCommands.cpp) is `QUndoCommand::undo(); m_setLength(m_oldLength);`. The child SetCellsCommand restores only the snapshot cells. setLength(old) then grows and calls `DolphinEdits::growInputColumns(*m_model, m_inputPorts, oldLength, simLength)`, which zero-fills the input columns. The default is `int m_length = 32;` (BeWavedDolphin.h:268), and a circuit with up to 4 inputs has a truth table of at most 16, so this case is the common one. Its undo brings the columns back filled with zeros, losing the user's values. The only test, testUndoCombinationalRevertsColumnGrowth (TestBewavedDolphinGui.cpp:2418-2437), first calls `dolphin->setLength(2, false)` to force growth. On master the shrink also lost those values, and undo did not even restore the length. The defect is therefore older than P2.105, but P2.105's fix covers only the growing case, and the commit message and §2.33 ('undo takes the values back and then the length') imply a full inverse. At 05-semantics the function is unchanged (lines 641-661); later commits to the file are only d3ce33474 and 4b04c3809, both refactors. The run that would show it is the one the finding proposes.

### EDITOR-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:495`
- **Quote:** m_ui->checkBoxLocked->setCheckState(Qt::PartiallyChecked);
- **Problem:** After a selection with mixed lock states, the lock check box stays tristate for good, and clicks on it lock elements while it shows the mixed state. QCheckBox::setCheckState(PartiallyChecked) turns tristate on. Nothing in the editor turns it off: there is no setTristate anywhere in App/ at 02 or at the tip.

  The box then cycles Unchecked -> PartiallyChecked -> Checked, and `clicked` reports `checked == true` for PartiallyChecked. So:
  - For a later single unlocked switch, the first click locks it (SetPropertyCommand Locked=true) but the box shows the mixed state. A second click pushes nothing. Only a third click unlocks it.
  - On the mixed selection itself, the third click locks every element while the box shows 'mixed'.

  8fe14ce94 rewrote this field's slot (inputLocked -> setProperty(Locked, value)) but kept this behaviour from master.
- **Evidence:** 02:App/UI/ElementEditor.cpp:83 `connect(m_ui->checkBoxLocked, &QCheckBox::clicked, this, &ElementEditor::inputLocked);` and :492-496 (setCheckState Checked/Unchecked, or PartiallyChecked when !c.sameCheckState).

  Qt 6.9.3 qcheckbox.cpp:
  - setCheckState: `if (state == Qt::PartiallyChecked) { d->tristate = true; ...} setChecked(state != Qt::Unchecked);`
  - nextCheckState: `if (d->tristate) setCheckState((Qt::CheckState)((checkState() + 1) % 3));`

  `git grep -n setTristate 02-master-fixes -- App` and `git grep -n setTristate 05-semantics -- App` both find nothing.

  Run to confirm: a TestElementEditor slot that selects two switches (one locked), then one unlocked switch, clicks checkBoxLocked once, and checks `checkState()==Qt::Checked`. Today it reads PartiallyChecked.
- **At the tip:** 05-semantics:App/UI/ElementEditor.cpp:485-488 has the same setCheckState(PartiallyChecked) with no setTristate(false).
- **Fix:** In applyCapabilitiesToUi(), call `m_ui->checkBoxLocked->setTristate(!c.sameCheckState)` before setting the state. In inputLocked(), first call `setTristate(false)` and `setCheckState(value ? Qt::Checked : Qt::Unchecked)`, so a click on the mixed box goes to Checked and then cycles between two states. Add a test for both the single-switch and the mixed case.
- **Verifier:** The quote at 02:App/UI/ElementEditor.cpp:495 is exact. Qt 6.9.3 qcheckbox.cpp setCheckState(PartiallyChecked) sets `d->tristate = true` and then calls setChecked(true). nextCheckState() cycles `(checkState()+1)%3` while tristate is on. `git grep -n -i tristate 02-master-fixes -- App Tests` finds no setTristate anywhere, and the .ui code (ElementEditorUI.cpp:108-110) does not set it either, so tristate stays on.

  The slot path: clicked(isChecked()) -> inputLocked(value) -> SetPropertyCommand::apply. apply() returns nullptr when before == after, so 'push nothing' is right. Its write() only calls setSelected(true) on items that are already selected, so no selectionChanged fires and nothing resets the box.

  Both sequences are confirmed:
  - Single unlocked switch after a mixed selection: Unchecked -> Partially (lock pushed, box shows mixed) -> Checked (no change) -> Unchecked (unlock).
  - Mixed selection: Partially -> Checked (lock all) -> Unchecked (unlock all) -> Partially (locks all, box shows mixed).

  Existing tests (TestElementEditor.cpp:955-970 checks that the state reads PartiallyChecked, :1477 clicks a fresh single switch) never select a mixed set and then click. The defect is master's, carried through 8fe14ce94, and the ledger does not record it. At the tip it is live: 05:ElementEditor.cpp:485/487 are unchanged and there is still no setTristate.

### EDITOR-2 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:955`
- **Quote:** auto *audiobox = qobject_cast<AudioBox *>(m_elements[0]);
- **Problem:** With two or more AudioBoxes selected, the editor shows the 'choose audio file' button, but audioBox() sets the file and pushes the UpdateCommand for the first selected box only. The field then shows the new file name, as if it applied to the whole selection.

  397cf3e49 made this exact path one undoable step but kept the first-element-only write; its test selects a single box. Every other editor field writes every selected element that has the property (SetPropertyCommand::apply loops over m_elements; applyAppearance() snapshots and sets all of them).
- **Evidence:** - 02:App/UI/SelectionCapabilities.cpp:42 `c.hasAudioBox &= elm->hasAudioBox();`: the button stays offered for a selection made only of AudioBoxes.
  - 02:App/UI/ElementEditor.cpp:506-511 shows the button and `m_ui->lineCurrentAudioBox->setText(m_elements.size() > 1 ? m_manyAudios : ...)`.
  - :955-978 snapshots and calls setAudio on `audiobox` (m_elements[0]) only, pushes `new UpdateCommand({audiobox}, ...)`, then sets lineCurrentAudioBox to the file name.
  - TestElementEditor::testAudioBoxChangeIsUndoable (397cf3e49) adds one AudioBox only.

  Run to confirm: two AudioBoxes selected, a stubbed dialog returning a file, editor.audioBox(); then the second box's audio() is unchanged.
- **At the tip:** 05-semantics:App/UI/ElementEditor.cpp:950 `auto *audiobox = m_elements[0];`, still the first element only.
- **Fix:** Snapshot every selected AudioBox, set the file on each, and push one UpdateCommand over all of them, as applyAppearance() does. Alternatively, offer the button only for a single AudioBox. Extend the test to two boxes, with undo and redo.
- **Verifier:** 02:App/UI/ElementEditor.cpp:955-978 is as quoted. It takes m_elements[0] only, snapshots that box, sets its audio, pushes UpdateCommand({audiobox}) and sets lineCurrentAudioBox to the new file name.

  SelectionCapabilities.cpp:42 AND-reduces hasAudioBox, so a selection made only of AudioBoxes shows and enables the button. ElementEditor.cpp:506-511 shows m_manyAudios when more than one box is selected.

  Master (master:ElementEditor.cpp:954-967) had the same first-element-only write. 397cf3e49 (§3.3) added the snapshot and command but kept that scope. Its test uses one box, and the ledger and plan do not mention multi-selection.

  The proposed fix is right: snapshot every selected AudioBox and push one UpdateCommand over them, as applyAppearance() does at :730-748. Note that SetPropertyCommand's Audio property cannot be reused here: it applies to hasAudio() (the sound combo), not hasAudioBox().

  At the tip it is live: 05:ElementEditor.cpp:950 still does `auto *audiobox = m_elements[0];` (fd0f37f44 and 04ce6db9d changed nearby code, not the scope).

### EDITOR-3 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:288`
- **Quote:** connect(m_scene, &QGraphicsScene::selectionChanged,   this,    &ElementEditor::selectionChanged);
- **Problem:** The editor refills its fields only when the selection changes. An undo or redo of a property edit re-selects elements that are already selected, so no selectionChanged is emitted and the fields keep showing the undone value.

  The next edit then starts from that wrong value:
  - After undoing a colour pick (Red -> Blue), the combo still shows Blue, and picking Blue again emits no currentIndexChanged. The colour cannot be re-applied without picking another one first.
  - After undoing a delay or volume change, a key press on the slider steps from the undone position, not the element's value.
  - The lineCurrentAudioBox text keeps the undone file name.

  8fe14ce94 says undo and redo 'write those values and nothing else', and its tests check only the elements, never the fields after undo. Behaviour comes from master (UpdateCommand also re-selects only).
- **Evidence:** - 02:App/UI/ElementEditor.cpp:288-291 connect only selectionChanged, contextMenuPos, truthTableElementChanged and sendCommand. Nothing connects the editor to the undo stack (`git grep -n indexChanged 02-master-fixes -- App` finds only Scene.cpp:102, which feeds autosave, and SceneUiBinder.cpp:145, which feeds the palette's IC list).
  - 02:App/Scene/Commands.cpp SetPropertyCommand::write(bool): `for (auto *element : elements) { element->setSelected(true); }`. QGraphicsItem::setSelected returns early when the state is unchanged, so no selectionChanged.
  - 02:App/Scene/Scene.cpp:90 `connect(m_undoAction, &QAction::triggered, &m_undoStack, &QUndoStack::undo);`, a plain undo with no editor refresh.

  Run to confirm: select an Led, set comboBoxColor to Blue, call undoStack->undo(), then check `combo->currentData()=='Red'`. It stays 'Blue'.
- **At the tip:** 05-semantics ElementEditor.cpp still connects only to the scene's selectionChanged; SceneUiBinder.cpp:145 is the only other indexChanged listener.
- **Fix:** Refresh the editor (ElementEditor::update()) after an undo or redo on the bound scene's stack, for example from the undo and redo actions, or from a Scene signal the commands' undo()/redo() emit. Do not hook it to every indexChanged: a merge emits it while a field is being typed into, and the refill would end the edit session and overwrite the focused field. Add a test that undoes a colour pick and reads the combo.
- **Verifier:** 02:ElementEditor.cpp:288-291 connects only the scene's selectionChanged, contextMenuPos and truthTableElementChanged, plus sendCommand.

  Undo and redo do not cause a refresh:
  - SetPropertyCommand::write(bool) (02:Commands.cpp) and UpdateCommand::loadData (:586-589) only call setSelected(true) on elements that are already selected, so no selectionChanged is emitted.
  - The undo stack's indexChanged goes only to Scene::checkUpdateRequest, which emits circuitHasChanged (autosave), and to SceneUiBinder.cpp:145.
  - circuitHasChanged's listeners are Workspace (autosave), MinimapWidget, SceneUiBinder::updateStatusInfo and ExerciseEngine. None of them is the editor.

  The consequences follow: QComboBox emits currentIndexChanged only on an actual change, so re-picking the shown colour does nothing, and a slider key step starts from the widget's stale value.

  This is pre-existing on master, and 8fe14ce94's tests check only the elements after undo. The ledger does not record it. The reviewer's caution against refreshing on every indexChanged is sound: a merge emits indexChanged mid-session.

  At the tip it is live: 05:ElementEditor.cpp:287-289 has the same connections, and the commands still re-select only.

### ELEMENT-2 (confirmed; medium; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/ElementHandler.cpp:403`, commit `c57c962b1`
- **Quote:** const QPointF snapped = GraphicElement::snapToGrid({params.value("x").toDouble(), params.value("y").toDouble()});
      const int x = qRound(snapped.x());
      const int y = qRound(snapped.y());
- **Problem:** c57c962b1 made snapToGrid() keep a position past int's range in floating point, but two of its callers still convert the snapped double to int with qRound(): MCP's move_element (ElementHandler.cpp:403-404) and instantiate_ic (ICHandler.cpp:156-157). This is the same defect as P2.61, converting a double out of int's range, now one step later. The pattern was enumerated only inside snapToGrid. validateNumeric() rejects only NaN and infinity, and the schema has no bounds, so a request with x = 1e10 now reaches the qRound overflow. Before the fix, snapToGrid itself overflowed first.
- **Evidence:** - 02-master-fixes:MCP/Server/Handlers/BaseHandler.cpp:158-172 (validateNumeric) checks only isnan and isinf.
  - 02-master-fixes:MCP/schema-mcp.json gives move_element and instantiate_ic `"x": {"type": "number"}` with no minimum or maximum.
  - 02-master-fixes:MCP/Server/Handlers/ICHandler.cpp:155-157 has the same three lines.
  - Qt 6.9.3 qnumeric.h:354-355 defines `constexpr inline int qRound(double d) { return int(__builtin_round(d)); }`, which is undefined for |d| >= 2^31.
  - `git grep -n 'snapToGrid' 02-master-fixes -- MCP/Server` finds these two calls followed by qRound. The App callers all keep QPointF.
  - The P2.61 ledger row names only snapToGrid and the clipboard path.
  - Run to confirm: a TestElementHandler case calling move_element with x = 1e10 under the ubsan preset (float-cast-overflow).
- **At the tip:** 05-semantics:MCP/Server/Handlers/ElementHandler.cpp:435-437 and ICHandler.cpp:155-157 still apply qRound to the snapped value.
- **Fix:** Keep the snapped QPointF in both handlers and pass it to the command as is, or refuse positions outside a stated range in validateNumeric's callers. Add an MCP test with x = 1e10 for move_element and instantiate_ic.
- **Verifier:** I re-read 02-master-fixes. MCP/Server/Handlers/ElementHandler.cpp:402-404 snaps with snapToGrid and then calls `const int x = qRound(snapped.x());`, and ICHandler.cpp:155-157 does the same. ICHandler then calls icPtr->setPos(x, y) at line 212. validateNumeric (BaseHandler.cpp:158-172) rejects only NaN and infinity, and instantiate_ic does not call it at all. schema-mcp.json gives move_element and instantiate_ic `{"type": "number"}` for x and y, with no bounds. The local Qt 6.9.3 qnumeric.h:354-355 defines `int qRound(double d) { return int(__builtin_round(d)); }`, so an x of 1e10 is undefined behaviour. Master's own snapping was already undefined there (qRound(x/8)*8 overflows int). Between cf1a8b472 and c57c962b1, snapToGrid itself overflowed first. After P2.61 the overflow simply moved to these two qRound calls. P2.61's ledger row names only snapToGrid and the clipboard, so the fix did not cover every instance of the pattern. Both lines are unchanged at 05-semantics (ElementHandler.cpp:435-437, ICHandler.cpp:155-157). Confirming the undefined behaviour needs the ubsan run the finding names, but the static case is clear.
- **Corrected fix:** Drop the int conversion. move_element already builds `QPointF newPos(x, y)`, so pass the snapped QPointF directly. In instantiate_ic, call icPtr->setPos(pos). Add a TestElementHandler and TestICHandler case with x = 1e10 that checks the element lands at the snapped double position.

### ELEMENT-3 (confirmed; medium; bug; at the tip: fixed-later)

- **Where:** `App/IO/Serialization.cpp:647`, commit `12cd7b386`
- **Quote:** if (context.purpose == SerializationPurpose::PortableFile) {
                  elm->reportFailedPicture();
              }
- **Problem:** The report is gated on the purpose of the context passed to deserialize(), but an IC's circuit is always read with a PortableFile sub-context. ICLoader::loadFileDirectly (line 175) and ICLoader::deserializeAndLoad (line 342) hard-code `.purpose = SerializationPurpose::PortableFile`. So a snapshot restore that rebuilds an IC still throws out of undo() or redo() when a custom picture inside the IC's circuit is gone, though the commit says 'a snapshot's restore shows the slot's default and goes on'. Examples: undoing the deletion of a file-backed or embedded IC, or an UpdateCommand whose blob bytes changed. That is the P2.50 path, which ends the application on macOS. The preview path (ICLoader.cpp:416) catches the throw and shows no preview at all.
- **Evidence:** - 02-master-fixes:App/Element/ICLoader.cpp:175 builds `SerializationContext subCtx = {..., .purpose = SerializationPurpose::PortableFile, ...}` in loadFileDirectly. :342 does the same in deserializeAndLoad. :416 does the same for the preview, with `catch (const Pandaception &) { return; }`.
  - 02-master-fixes:App/Element/IC.cpp:173/177/185 call loadFromBlob and loadFile from IC::load whatever the outer context.purpose is.
  - UpdateCommand::loadData (Commands.cpp:584) uses InMemorySnapshot as the outer purpose, so IC::load runs inside an undo.
  - The commit was later fixed by 42a47ad28 ('fix(ic): a restore reads its ICs' circuits as a restore, and a preview shows a picture that is gone as its default'), on 02c-exception-boundaries, which adds SerializationContext::fallBackOnFailedFiles.
  - Plan 2's ledger has no row for it (grep for embedded, IC's circuit and nested combined with picture finds none).
- **At the tip:** Fixed by 42a47ad28 (02c-exception-boundaries). 05-semantics:App/IO/Serialization.cpp:678 checks `(context.purpose == SerializationPurpose::PortableFile) && !context.fallBackOnFailedFiles`.
- **Fix:** As 42a47ad28 does: carry the outer restore into the IC sub-contexts (a fallBackOnFailedFiles flag set by a snapshot restore and by the preview), and report only for a file being opened.
- **Verifier:** I verified this at 02-master-fixes. App/IO/Serialization.cpp:647-649 reports a failed picture only when `context.purpose == SerializationPurpose::PortableFile`. ICLoader.cpp:175 (loadFileDirectly), :342 (deserializeAndLoad) and :416 (the preview) all build their sub-context with `.purpose = SerializationPurpose::PortableFile`, so a circuit read for an IC always counts as a file. UpdateCommand::loadData (Commands.cpp:584) restores with InMemorySnapshot, but IC::load reaches these sub-contexts whatever the outer purpose. A restore that rebuilds an IC therefore still throws when a picture in the IC's circuit is gone. That contradicts 12cd7b386's claim that a snapshot's restore shows the default. The preview catches the Pandaception and shows nothing. Plan 2's ledger has no row for it. 02c-exception-boundaries' ledger records it as EB.14, fixed by 42a47ad28, which is contained in 02c, 03, 04 and 05-semantics.
- **Corrected fix:** Fixed later by 42a47ad28 (EB.14). It adds SerializationContext::fallBackOnFailedFiles, which ICLoader::withCarriedFiles sets for an in-memory restore and which the preview sets too. Serialization.cpp checks it at the tip (line 678).

### FUZZ-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzICBlob.cpp:188`, commit `685a7ee20`
- **Quote:** ic->loadFromBlob(bytes, /*contextDir=*/QString());
- **Problem:** Commit 685a7ee20 made 'every whole-file harness' load its input beside the repository's circuits, so that the IC files an input names resolve. It missed fuzz_ic_blob. That harness's raw path takes a whole .panda file (its own comment at line 133: 'The raw path's input is a whole .panda file, the IC corpus's'), but it still loads it with an empty context directory. With an empty directory, ExternalFilePath::resolve() returns the stored name unchanged, so a nested file-backed IC resolves against the process's current working directory. In practice the load stops with 'not found' at the first file-backed IC, or loads whatever file of that name sits in the current directory. 49 of the harness's 73 seeds (Tests/Integration/IC) name file-backed ICs, so most of its corpus never gets past that point. The 'Every harness that loads a whole .panda input (...)' list in README.md also leaves ic_blob out.
- **Evidence:** Every IC seed was extracted with `git show 02-master-fixes:<path>`, each payload decompressed with zlib, and the UTF-16 key 'fileBackedICs' searched for (script scratchpad/fixes-review/FUZZ/scan.py). Output: 'total 73 withFileBacked 49' (e.g. level9_cpu_16bit_risc.panda, level8_execute_stage.panda). Code path traced: ICLoader::deserializeAndLoad sets subCtx.contextDir = contextDir (empty) -> IC::load, IC.cpp:184 `loadFile(name, context.contextDir)` -> ICLoader::loadFile, ICLoader.cpp:104 `ExternalFilePath::resolve(fileName, contextDir)` -> ExternalFilePath.h:33 `if (storedPath.isEmpty() || contextDir.isEmpty()) return storedPath;` -> ICLoader.cpp:106-107 throws '%1 not found.'. The commit message of 685a7ee20 describes this same symptom for the other harnesses ('stopped at it (each one "not found")').
- **At the tip:** 05-semantics:Tests/Fuzz/FuzzICBlob.cpp:190 still passes QString().
- **Fix:** Copy the repository's circuits into a std::unique_ptr<QTemporaryDir> g_dir in LLVMFuzzerInitialize with FuzzCircuitDir::fill(g_dir->path(), "fuzz_ic_blob"), as the other whole-file harnesses do. Pass g_dir->path() to loadFromBlob(); the preview then picks it up through m_previewContextDir. Add ic_blob to the README's list.
- **Verifier:** The quote is exact (02-master-fixes:Tests/Fuzz/FuzzICBlob.cpp:188). I traced the path myself. ICLoader::loadFromBlob (ICLoader.cpp:429-433) calls deserializeAndLoad(ic, blob, contextDir). A nested IC whose name is not in the blob registry reaches IC.cpp:184, `loadFile(name, context.contextDir)`. That calls ICLoader.cpp:104 `ExternalFilePath::resolve(fileName, contextDir)`, and ExternalFilePath.h:34 returns the stored name unchanged when contextDir is empty, so the name resolves against the current working directory. ICLoader.cpp:106-107 then throws '%1 not found.'. I re-ran the seed count with my own script, which zlib-decompresses each of the 73 Tests/Integration/IC files at 02-master-fixes and reads the length of the fileBackedICs list: 'total 73 withkey 49 nonemptylist 49'. So 49 seeds name at least one IC file, e.g. level4_binary_counter_4bit.panda names 2. The ledger does not record this. P2.63 lists the harnesses it moved (deserialize, clipboard, codegen, ic_registry, round_trip), the ones that already had the directory (ic_file, copy_panda, undo), and the ones exempt because they build their own inputs (structured, old_format). It never mentions ic_blob, and P2.55 and P2.80 do not discuss file-backed ICs. README.md's list of whole-file harnesses leaves ic_blob out. The fix is right. FuzzCircuitDir::fill copies Tests/Integration recursively, which takes in Tests/Integration/IC, and ICLoader.cpp:372 stores contextDir in m_previewContextDir, so the preview resolves against the same directory. Status: the 05-semantics diff only renames includes and adds installPresenters(); line 190 still passes QString().

### FUZZ-2 (confirmed; medium; test; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzRoundTrip.cpp:159`, commit `1971e3a02`
- **Quote:** WorkSpace ws2;
      try {
          ws2.load(stream2, version2, g_dir->path());
      } catch (...) {
          return 0;
      }
- **Problem:** Commit 1971e3a02 turned the harness into a fixed-point check: in Phase 4, if the application's own save does not load, it traps (`__builtin_trap(); // the application's own save does not load`). Phase 3 hits the same condition on the first save (WorkSpace::save() of a circuit that loaded) and silently returns 0, as it also does when that save's header does not read (lines 151-155). The most common real case is exactly this one: open a file, File > Save, reopen fails. The harness discards it, and Phase 4 never runs on such an input. The comment above Phase 3 ('Any crash here is a save/load asymmetry — the serializer wrote something the deserializer can't handle') describes the throw as the asymmetry to catch, but a throw is not a crash. The commit's reason for not comparing the first save's bytes (older fields change form) does not apply to whether that save loads at all.
- **Evidence:** 02-master-fixes:Tests/Fuzz/FuzzRoundTrip.cpp:149-162 (Phase 3 returns 0 on a header or load exception) vs :196-203 (Phase 4: `catch (...) { __builtin_trap(); // the application's own save does not load }`). Both load bytes produced by `save()` = writePandaHeader + WorkSpace::save(QDataStream&) (lines 133-139). The commit message: 'the application's own file must save to the same bytes, or the harness traps. The first save is not compared, since a field read from an older format can change form' — it gives no reason the first save may fail to load.
- **At the tip:** 05-semantics:Tests/Fuzz/FuzzRoundTrip.cpp:176-181 unchanged.
- **Fix:** Trap in Phase 3 as Phase 4 does: `catch (...) { __builtin_trap(); // the application's first save does not load }`, for both the header read and the load. ws1 loaded, so its save must reload.
- **Verifier:** The quote is exact (FuzzRoundTrip.cpp:149-162). Phase 3 returns 0 when the header read or ws2.load() of the first save throws. Phase 4 (:196-203) traps on the same condition. Both load bytes from the same `save` lambda (:133-139: writePandaHeader + WorkSpace::save). The diff of 1971e3a02 shows Phase 3's silent returns were older code: the commit turned the harness into a fixed-point check but left them in place. Its message and the header comment (:20-22) justify only not comparing the first save's bytes with the second's; neither says why the first save could legitimately fail to load. ws1 loaded with the same g_dir, so a throw from ws2.load() means the application wrote a file it cannot reopen, the asymmetry the Phase 3 comment says it catches. The ledger's P2.70 row does not record it. Only a run could show whether trapping in Phase 3 turns up existing inputs. That does not change the static defect: such inputs are now discarded silently. At 05-semantics, Phase 3 (:168-181) still returns 0.

### HIST-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/BeWavedDolphin/BeWavedDolphin.cpp:651`, commit `f79df06ab`
- **Quote:** setLength(truthTableSize, false);

          qCDebug(zero) << "Setting the signal according to its columns and clock period.";
          const auto [cells, oldValues] = snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount()));
- **Problem:** The combinational fill's undo now restores the length, but not the values in the columns the fill removed. The fill shrinks the grid (setLength(truthTableSize)) before it takes the undo snapshot, so the snapshot covers only the columns left after the shrink. SetLengthCommand::undo() then grows the grid back through setLength(old, true), which zero-fills the new input columns (DolphinEdits::growInputColumns). The default grid is 32 columns (m_length = 32 in BeWavedDolphin.h), and any circuit with 5 or fewer input ports has a truth table of 32 rows or fewer. So for most circuits the fill shrinks the grid, and undoing it brings back the old length with every input value past the truth table's length set to 0 instead of what the user drew. The commit's test only grows the grid: it sets the length to 2 before the fill.
- **Evidence:** git show 02-master-fixes:App/BeWavedDolphin/BeWavedDolphin.cpp, lines 642-664: setLength(truthTableSize, false) runs before snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount())). Lines 683-711 (setLength): the shrink branch calls m_model->setColumnCount(simLength); the grow branch calls DolphinEdits::growInputColumns(*m_model, m_inputPorts, oldLength, simLength), which fills zeros. DolphinCommands.cpp SetLengthCommand::undo(): QUndoCommand::undo(); m_setLength(m_oldLength). BeWavedDolphin.h:268: `int m_length = 32;`. The test testUndoCombinationalRevertsColumnGrowth calls `dolphin->setLength(2, false);` and its comment reads "Two columns, so the fill of an AND's four input patterns has to grow the grid". Neither the plan's §2.33 nor ledger row P2.105 covers the shrink case. To settle with a run: in TestBewavedDolphinGui, for an AND circuit at the default 32 columns, set input cell (0, 10) to 1, trigger actionCombinational, undo, and check model->index(0,10) is 1 (it reads 0).
- **At the tip:** 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp:647-650 is unchanged.
- **Fix:** Take the undo snapshot over the columns before the fill (all of columnsBefore) so it includes the columns the shrink removes. Or have SetLengthCommand save the removed columns' input values when it shrinks and restore them after growing back on undo. Add a test of a shrinking fill whose undo restores a value past the truth table's length.
- **Verifier:** At 02-master-fixes:App/BeWavedDolphin/BeWavedDolphin.cpp:646-650, `setLength(truthTableSize, false)` runs before `snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount()))`, so when the grid shrinks the snapshot covers only the columns that are left. setLength's shrink branch calls `m_model->setColumnCount(simLength)`, which drops the trailing columns. SetLengthCommand::undo (DolphinCommands.cpp:63-67) undoes its child SetCellsCommand first, restoring only those cells, and then calls setLength(old, true). That grow path is DolphinEdits::growInputColumns, which writes 0 into every input cell in [old, new). m_length defaults to 32 (BeWavedDolphin.h:268), and an AND has 2 input ports, so the truth table is 4 columns and the fill shrinks the grid. Undo then brings back 32 columns, with zeros wherever the user had drawn values in columns 4-31. The test only covers growth (`setLength(2, false)` first). Before f79df06ab the shrink could not be undone at all, so this is an incomplete fix, not a regression: the commit says the undo 'takes the values back and then the length', and for a shrinking fill it does not. P2.105 and §2.33 cover only growth. The tip's code (05-semantics:647-662) is the same; only renames touched the file later. The reviewer's first proposed fix will not work as stated: SetCellsCommand's constructor reads the new values from the model, which no longer has the removed columns after the shrink, and its undo runs before the length is restored, so writing to those columns would go out of range.
- **Corrected fix:** Take a snapshot of the input cells over all columnsBefore columns before calling setLength(). On undo, restore the length before restoring the values the shrink removed. One way: give SetLengthCommand the removed columns' input values when newLength < oldLength, and have its undo call setLength(old), which grows and zero-fills, and then write those values back before run(). Another way: put the removed-column restore in its own child command, ordered so it runs after the length undo. Add a test at the default 32 columns with an AND: set input (0,10)=1, run the combinational fill, undo, and check that model->index(0,10) is 1 and columnCount is 32.

### HIST-2 (confirmed; medium; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/ElementHandler.cpp:403`, commit `c57c962b1`
- **Quote:** const QPointF snapped = GraphicElement::snapToGrid({params.value("x").toDouble(), params.value("y").toDouble()});
      const int x = qRound(snapped.x());
      const int y = qRound(snapped.y());
- **Problem:** c57c962b1 fixed undefined behaviour from rounding a finite position past int's range to an int, but only inside snapToGrid(). Two callers still do the same conversion: cf1a8b472 rewrote MCP's move_element (ElementHandler.cpp:403-404) and instantiate_ic (ICHandler.cpp:156-157) to snap and then qRound() the snapped double to int. The only checks on x and y are validateNumeric(), which allows any finite double, and a schema of plain "number". So move_element or instantiate_ic with x = 1e12 converts an out-of-range double to int (UB), the same defect c57c962b1 fixed. 06f095ff0 also removed the Python client's ±2^31 position bound ("positions were bounded at +-2^31, where the server takes any finite number"), so the client now sends exactly these values. That breaks the rule to enumerate a pattern, not its instances.
- **Evidence:** git show cf1a8b472 -- MCP/Server shows the snapToGrid-then-qRound lines written in both handlers. git show c57c962b1 -- App changes only GraphicElement::snapToGrid. MCP/Server/Handlers/BaseHandler.cpp:158-172 (validateNumeric) checks only that the value is a double and not NaN or infinite. In schema-mcp.json, move_element's and instantiate_ic's x and y are {"type": "number"} with no bounds. ICHandler.cpp:155-157 has the same `const int x = qRound(pos.x());`. Ledger row P2.61 and plan §2.16 name only snapToGrid. To settle with a run: in a ubsan or fuzzer build, send move_element {element_id, x: 1e12, y: 0}; UBSan reports "1e+12 is outside the range of representable values of type 'int'".
- **At the tip:** 05-semantics:MCP/Server/Handlers/ElementHandler.cpp:436-437 and ICHandler.cpp:156-157 still qRound the snapped position.
- **Fix:** Keep the snapped QPointF (setPos(snapped), and pass the doubles to the command and the response) in both handlers, as create_element already does; or refuse a coordinate outside int's range. Add a test with x = 1e12 that the sanitizer job catches.
- **Verifier:** 02-master-fixes:MCP/Server/Handlers/ElementHandler.cpp:402-404 is `const QPointF snapped = GraphicElement::snapToGrid(...); const int x = qRound(snapped.x()); const int y = qRound(snapped.y());`, and ICHandler.cpp:155-157 is the same. After c57c962b1, snapToGrid (GraphicElement.cpp:221-227) returns `std::round(pos/step)*step + 0.0` with no bound, so qRound gets the full value. move_element checks x and y only with validateNumeric (BaseHandler.cpp:158-172: isDouble, not NaN or inf). handleInstantiateIC does not call validateNumeric at all. The handlers already had this on master (`qRound(params.value("x").toDouble() / snap) * snap`). cf1a8b472 changed them to call the helper but kept the int qRound, and c57c962b1 fixed only the helper. With Qt 6.9.3, qRound(double) is `int(d + copysign(0.5,d))`, which is UB past INT_MAX. With Qt 6.12, qCheckedFPConversionToInteger Q_ASSERTs in debug builds, so the server aborts, and the conversion is still UB in release. 06f095ff0 removed the client's ±2^31 bound. The plan-2 ledger has no row for these handlers. At the tip, ElementHandler.cpp:436-437 and ICHandler.cpp:156-157 still call qRound.
- **Corrected fix:** Keep the snapped QPointF as doubles in both handlers: setPos(snapped), and pass doubles to MoveCommand and the JSON response, as create_element does. Also call validateNumeric on x and y in instantiate_ic. Add a test that sends x = 1e12 to each handler and checks the element's pos().x() is 1e12. A debug build with Qt 6.12 already catches the old code through qRound's assertion.

### IC-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:378`
- **Quote:** reloadTargetsAtomically(targets, oldData, [&](IC *ic) { ic->loadFile(filePath, fileDir); });
- **Problem:** extractToFile() writes the blob to filePath, then reloads the extracted ICs with ic->loadFile(). For an IC in a scene, that load reads ICRegistry::cachedFileBytes(path) (ICLoader.cpp:115-119: `const QByteArray &cached = reg->cachedFileBytes(fileInfo.absoluteFilePath()); if (!cached.isEmpty()) { deserializeAndLoad(ic, cached, ...`). Nothing invalidates m_fileCache[filePath] after the write, so if the path was cached before, the extracted instances load the old bytes, not the blob just written.

  b1106e3fc makes one Extract action extract every selected blob, one save dialog each. If the user names the same file in both dialogs, the first extraction caches blob A's bytes. The second writes blob B over the file, but its instances load A from the cache, and blob B is removed from the registry. B's circuit is then gone from the session: B's instances show A. On disk the file holds B, so after a save and reopen every instance, A's included, loads B.

  The default single-blob flow hits the same stale cache: embed adder.panda (blob "adder"), edit the blob, then Extract with the suggested name contextDir/adder.panda. That path is still cached from the original file-backed instances (watchFile caches it since ab73d69a5, and loadFile cached it anyway). The instances load the pre-edit circuit. The still-active watch then reports the write, the bytes differ from the cache, and the instances reload under a second "Update N IC blobs" undo step separate from the extraction.
- **Evidence:** ICRegistry.cpp:355-365 writes filePath with QSaveFile, then line 378 calls loadFile, and nothing in between calls invalidate(filePath). ICLoader.cpp:115-126 is the cache path. ICRegistry.cpp:42-61: cachedFileBytes returns the cached entry whenever one exists. `git grep -n "invalidate(" 02-master-fixes -- App/Scene/ICRegistry.cpp` finds only the definition (line 63) and onFileChanged (line 120). ICController.cpp:309-324 calls extractToFile once per blob, each with the file name its dialog returned, and never checks for a name already written. No ledger row mentions the cache on extraction (grep of LEDGER_02 for 'extract' and 'watch').
- **At the tip:** 05-semantics:App/Scene/ICRegistry.cpp:421-455 extractToFile is unchanged. 05-semantics:App/Element/ICLoader.cpp:152-154 still loads from `cache->cachedFileBytes(fileInfo.absoluteFilePath())`. The only invalidate() call left is in onFileChanged (ICRegistry.cpp:159).
- **Fix:** In extractToFile(), call invalidate(filePath) after the commit and before the reload, or store the written bytes as the cache entry. In ICController::extractSelectedIC(), refuse a file name already written in the same run. Test: two blobs with different circuits extracted to one path in one action. The second blob's instances must show the second circuit (and the action should be refused or warned). Also: extract an edited blob over the file it came from, which must give exactly one undo step and show the edited circuit.
- **Verifier:** The quote is exact (02-master-fixes:App/Scene/ICRegistry.cpp:378). extractToFile() (lines 352-389) writes filePath with QSaveFile and then reloads every target with ic->loadFile(filePath, fileDir). Nothing in between calls invalidate(filePath): `git grep -n "invalidate("` finds only the definition (63) and onFileChanged (120). The targets are in a scene, so ICLoader::loadFile (ICLoader.cpp:115-126) reads reg->cachedFileBytes(fileInfo.absoluteFilePath()), and cachedFileBytes (ICRegistry.cpp:42-61) returns any entry it already holds. The cache key is the absolute path, and so is watchFile's (it is ic->file(), set from absoluteFilePath()), so the keys match.

  Scenario 1, the same name twice in one action: ICController::extractSelectedIC (ICController.cpp:309-324) loops over the blobs and calls extractToFile with each dialog's name, and never checks `written` for a repeat. The first call caches blob A's bytes. The second writes B but loads A, then removes blob B. The extracted file is never watched (see IC-2), so no report corrects it.

  Scenario 2, extracting over the file a blob came from: the suggested name is QDir(contextDir).absoluteFilePath(blobName + ".panda"). The original instances' path was cached by watchFile (line 74) when they were added to the scene (Scene.cpp:154), and no file watch is ever removed (the only removePath is for directories, line 184). So the instances load the pre-edit bytes. Then onFileChanged sees disk bytes that differ from the cache, invalidates, reloads and pushes a second UpdateBlobCommand (lines 136-160). That the second step appears depends on the watcher firing on QSaveFile's rename; static reading makes it very likely, and a run would confirm it.

  The ledger has no row for this (P2.44's row covers b1106e3fc's multi-blob extract but not the cache; P2.104 covers the watch's unchanged-bytes reports). At 05-semantics, extractToFile (ICRegistry.cpp:421-455) is unchanged, loadFile still reads ic.fileCache()->cachedFileBytes() (ICLoader.cpp:152-154), and ICRegistry is that ICFileCache. invalidate() is still called only from onFileChanged (line 159).
- **Corrected fix:** In extractToFile(), after the commit and before reloadTargetsAtomically(), call invalidate(filePath). Or better, set m_fileCache[filePath] to the bytes just written, so the cache matches the disk and a later watcher report of those same bytes is a no-op, not a second undo step. In extractSelectedIC(), refuse (or warn about) a file name already in `written`. Tests: (a) two blobs with different circuits extracted to one path in one action; (b) an edited blob extracted over the file it came from: one undo step, the edited circuit, and no second step after the watcher report is pumped.

### MCP-2 (confirmed; medium; doc; at the tip: live)

- **Where:** `MCP/schema-mcp.json:1654`, commit `ffec3a38f`
- **Quote:** "description": "Keyboard shortcut for input elements (e.g. 'A', 'Space')"
- **Problem:** ffec3a38f made the server refuse any trigger other than one letter, digit or space, or an empty string. The schema still gives 'Space' as an example, which the server now refuses, in both set_element_properties (line 1654) and update_element (line 1856). The schema declares no pattern and no colour enum, so clients that build requests from the schema or from describe_command send values the server rejects. The client's new schema check (test_command_models_match_schema) only compares the client against the schema, so it cannot catch this.
- **Evidence:** 02-master-fixes:MCP/Server/Handlers/ElementHandler.cpp:96-98: `static const QRegularExpression editorKey("^[A-Za-z0-9 ]?$"); if (!params.value("trigger").isString() || !editorKey.match(...).hasMatch()) return kind("trigger", "one letter, digit or space, or empty");`, so "Space" (5 characters) is refused. `git grep -n "Space'" 02-master-fixes -- MCP/schema-mcp.json` returns lines 1654 and 1856. Colours: ElementHandler.cpp:32 kColors {White, Red, Green, Blue, Purple}, while schema line 1635 says only "Element color" with no enum.
- **At the tip:** 05-semantics MCP/schema-mcp.json:1651 and 1849 still say (e.g. 'A', 'Space'), and ElementHandler.cpp:156 still uses the same regex.
- **Fix:** Describe the trigger as "one letter, digit or a space (' '), or empty to clear" and add `"pattern": "^[A-Za-z0-9 ]?$"` to both trigger entries. Give both color entries `"enum": ["White","Red","Green","Blue","Purple"]`. Extend test_command_models_match_schema to compare patterns, or give the client models the same constraints.
- **Verifier:** 02-master-fixes:MCP/schema-mcp.json lines 1654 and 1856 both read "Keyboard shortcut for input elements (e.g. 'A', 'Space')". ElementHandler.cpp:96-98 now refuses anything outside `^[A-Za-z0-9 ]?$` ("one letter, digit or space, or empty"), so the schema's own example "Space" is refused. On master (8f59a74aa ElementHandler.cpp:410-417) it was accepted as QKeySequence("Space"). The colour entries (1633-1635, 1835-1837) are just {"type": "string", "description": "Element color"}, with no enum of kColors {White, Red, Green, Blue, Purple}. The client model (commands.py:346,350) is a plain str, so test_command_models_match_schema compares two unconstrained descriptions and cannot catch this. At the tip, 05-semantics:MCP/schema-mcp.json:1651 and 1849 are unchanged, and ElementHandler.cpp:156 keeps the regex. 53868b2e8 ("hold schema-mcp.json's element properties to the specs") did not change these lines.

### SCENE-PLACE-1 (confirmed; medium; bug; at the tip: fixed-later)

- **Where:** `App/Scene/GraphicsView.cpp:184`, commit `058b227cb`
- **Quote:** const QPointF drift = viewportTransform().map(pinned) - QPointF(cursor);
          horizontalScrollBar()->setValue(horizontalScrollBar()->value() + qRound(drift.x()));
- **Problem:** The wheel zoom fails to keep the point under the cursor in ordinary use, not only at a real scene edge.

  In a WorkSpace, zoomIn()/zoomOut() emit zoomChanged, which runs Scene::resizeScene() (Workspace.cpp:72) before the drift correction. resizeScene() tightens the scene rect to circuit ∪ (pre-correction visible area + 100), quantized to 256. Before that, scale() under AnchorUnderMouse scrolled against the previous, equally tight rect and was clamped.

  The correction then needs the viewport to reach up to 0.25*W/s scene units past the old visible edge (zoom-out, cursor at a viewport edge; W = viewport width in px, s = scale). The rect only has between 100 and 356 extra units, so the scroll bars clamp and the point slides. Right after a load, Workspace::load sets the rect to the bare circuit bounds, so the first wheel-out drifts too.
- **Evidence:** Code path: GraphicsView.cpp:200-216 (zoomIn/zoomOut: scale(), then emit zoomChanged()); Workspace.cpp:72 connects zoomChanged to Scene::resizeScene; Scene.cpp:828-866 (resizeScene: tightRect = bounds ∪ visibleScene+100, quantizeOutward, restores the scroll values).

  Example: W=1600 px at s=0.64, cursor at the left edge, wheel out. The new viewport must reach about 625 units past the old right edge; the rect allows at most 356 + 256.

  The branch's tests miss it: 800x600 viewport at s=1 needs at most 200 units, inside the margin.

  Confirmed later by 3d66e2c28's message: "A zoom step that showed more than the scene rect moved the view: Qt clamps the scroll bars to the scene rect, and scale() pivoted before zoomChanged let resizeScene() grow it."

  Run to settle at 02-master-fixes: testWheelKeepsCursorPoint with layOutView resizing to 1600x900, two zoomOut() calls first, and the cursor at (10,450).
- **At the tip:** 3d66e2c28 (02b-qt-ceiling) routes every zoom through zoomToLevel(), which calls Scene::growSceneOver() for the target view before setTransform() and the drift scroll.
- **Fix:** Grow the scene rect over the target viewport (pinned - pivot/scale, size viewport/scale) before scaling and scrolling, and emit zoomChanged afterwards. This is what 3d66e2c28 does.
- **Verifier:** The quote is exact (02-master-fixes GraphicsView.cpp:184-186). zoomIn()/zoomOut() call scale() and then emit zoomChanged (GraphicsView.cpp:200-216). Workspace.cpp:72 connects zoomChanged to Scene::resizeScene. resizeScene (Scene.cpp:828-866) sets quantizeOutward(bounds ∪ visible+100). After a load, Workspace.cpp:605-606 sets the bare circuit bounds.

  Qt 6.9.3's centerView (qgraphicsview.cpp:482-491) pivots through centerOn(), and centerOn() clamps to the current scene rect. So scale() is clamped by the old rect, and the drift correction is clamped by the rect resizeScene builds from the post-scale view. Once a zoom-out shows more than the margin allows, the pinned point slides.

  The reviewer's numeric bound is loose. The old rect can reach up to about 356 units past the old visible edge, and the rect after resizeScene about 356 more, so roughly 712 in total, not 356+256. A rect narrower than the new viewport also gets centred by Qt. The defect does not depend on that bound, though. 3d66e2c28's message states it: "A zoom step that showed more than the scene rect moved the view: Qt clamps the scroll bars to the scene rect, and scale() pivoted before zoomChanged let resizeScene() grow it." The ledger's P2.31 row does not record it; it says only that "the scroll bars clamp to the scene rect".
- **Corrected fix:** As the reviewer proposes, and as 3d66e2c28 (02b-qt-ceiling) does: grow the scene over the target view (Scene::growSceneOver()) before setTransform(), scroll the pinned point back, then emit zoomChanged.

### SCENE-PLACE-4 (confirmed; medium; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/ElementHandler.cpp:403`, commit `cf1a8b472`
- **Quote:** const QPointF snapped = GraphicElement::snapToGrid({params.value("x").toDouble(), params.value("y").toDouble()});
      const int x = qRound(snapped.x());
      const int y = qRound(snapped.y());
- **Problem:** move_element (and instantiate_ic, ICHandler.cpp:155-157, same three lines) snaps in floating point, then converts the snapped coordinate to int with qRound.

  validateNumeric only rejects NaN and inf, and the schema has no bounds, so a client's x=1e10 reaches qRound:
  - Qt 6.8/6.9 (CI at this branch): int(d + copysign(0.5, d)), undefined behaviour.
  - Qt 6.12 (devcontainer): qCheckedFPConversionToInteger Q_ASSERTs (abort in a debug build), then Result(value).

  The int serves no purpose: the result goes back into QPointF(x, y). create_element, rewritten in the same commit, keeps the double, so the three MCP placements disagree.

  P2.61 (c57c962b1) fixed exactly this class in snapToGrid() ("Every move, paste, drop and alignment snaps, so any finite position past about 2^31 reached it") but left these two conversions.
- **Evidence:** BaseHandler.cpp:158-172 (validateNumeric: isDouble, !isnan, !isinf only). schema-mcp.json: x/y are plain "type": "number".

  Qt 6.9.3 qnumeric.h:364-365 `constexpr inline int qRound(double d) { return int(d + __builtin_copysign(0.5, d)); }`. Qt 6.12.0 qnumeric.h:517-525 (Q_ASSERT range checks, then `return Result(value);`).

  ElementHandler.cpp:419-421 `QPointF newPos(x, y); element->setPos(newPos);`; ICHandler.cpp:212 `icPtr->setPos(x, y);`.

  The ledger has no row for these handlers (grep move_element finds only P2.42's mention).
- **At the tip:** 05-semantics MCP/Server/Handlers/ElementHandler.cpp:435-437 and ICHandler.cpp:155-157 are unchanged (GraphicElement renamed to Element).
- **Fix:** Use the snapped QPointF directly: `element->setPos(snapped)` and `icPtr->setPos(pos)`, with no int intermediate. Add an MCP test that moves an element to x=1e10 and reads it back.
- **Verifier:** The quote is exact: ElementHandler.cpp:402-404, and ICHandler.cpp:155-157 has the same lines. validateNumeric (BaseHandler.cpp:158-172) rejects only non-double, NaN and inf; instantiate_ic does not call it at all. schema-mcp.json gives move_element and instantiate_ic x/y only {"type": "number"}, with no bounds.

  At 02-master-fixes, snapToGrid rounds in floating point (P2.61, c57c962b1), so 1e10 stays 1e10 and then reaches qRound(). The Qt 6.9.3 SSE2 path (qnumeric.h:364-365) is int(d + copysign(0.5, d)): out-of-range double-to-int conversion, undefined behaviour. CI at the branch uses Qt 6.8.3/6.9.3 (build.yml:55).

  P2.61's row says "Every move, paste, drop and alignment snaps, so any finite position past about 2^31 reached it", but it fixed only snapToGrid. cf1a8b472 rewrote these lines and kept the int. The UB itself predates the branch (master's qRound(x/snap)), but it is the same pattern left behind. The ledger has no row for it. The lines are unchanged at 05-semantics (ElementHandler.cpp:436-437, ICHandler.cpp:156-157). Minor overstatement: for in-range inputs the snapped value is integral, so the three MCP placements agree there.
- **Corrected fix:** Drop the int intermediates: element->setPos(snapped) in move_element, and icPtr->setPos(pos) in instantiate_ic. Give instantiate_ic the same validateNumeric checks on x/y that move_element has. Add an MCP test that moves an element to x=1e10 and reads it back.

### SCENE-UNDO-1 (confirmed; medium; bug; at the tip: superseded)

- **Where:** `App/Scene/Scene.cpp:677`, commit `13e1e6244`
- **Quote:** operation();

      QList<GraphicElement *> changed;
      ...
          if (!element || (snapshot(*element) == before.at(i))) {
              continue;
          }
- **Problem:** recordOperation() records every change to its target elements during operation(), including changes another writer has already pushed as its own command inside it. A press on an element whose inline label editor is open commits the label inside QGraphicsScene::mousePressEvent(). InlineLabelEditor pushes an UpdateCommand for it, then recordOperation sees the same element changed and pushes a second UpdateCommand covering the label too. One user edit becomes two undo steps: the first undo reverts everything (for a switch, both the toggle and the label) and the second does nothing. That breaks the fix's own rule that an operation is one undoable command.
- **Evidence:** Qt 6.9.3 qgraphicsscene.cpp QGraphicsScenePrivate::mousePressEventHandler() runs `if (!stickyFocus && !setFocus && !sceneModality) q->setFocusItem(nullptr, Qt::MouseFocusReason);` (or sets focus on the pressed item) before it delivers the press. The proxy's QLineEdit loses focus and emits editingFinished. 02-master-fixes:App/Scene/InlineLabelEditor.cpp:74 `QObject::connect(lineEdit, &QLineEdit::editingFinished, lineEdit, [this] { commit(); });` and :117 `m_scene->receiveCommand(new UpdateCommand({m_target}, oldData, m_scene));`. Scene.cpp:1536 wraps QGraphicsScene::mousePressEvent in recordOperation(pressTargets(event), ...). pressTargets includes the pressed element, and Scene.cpp:661-698 compares its pre-press snapshot (old label) with its state afterwards (new label) and pushes `new UpdateCommand(changed, oldData, this)`. SceneInteraction::mousePress does not commit the editor first. Run to confirm: in TestInputElements, double-click an And's label to open the editor, set the line edit's text, send a left GraphicsSceneMousePress on the And's body; undoStack()->count() rises by 2 where it should rise by 1.
- **At the tip:** 500a324a5 (refactor(element): operations from the descriptor, dispatched by the scene) runs QGraphicsScene::mousePressEvent() outside recordOperation and wraps only element->operate(); the 02-master-fixes code, which the plan rewrites in place, still has it
- **Fix:** Commit any open inline edit before taking the snapshots (m_inlineLabelEditor.commit() at the top of Scene::mousePressEvent() and mouseDoubleClickEvent()). Or record only the element's own operation, not Qt's whole press dispatch, as 500a324a5 later does. Add the test above.
- **Verifier:** The quote is exact (02-master-fixes:App/Scene/Scene.cpp:661-698; mousePressEvent at 1532-1537 wraps the whole QGraphicsScene::mousePressEvent in recordOperation(pressTargets(event), ...)). Every step of the path checks out. pressTargets() takes its snapshots first, so the pressed element still has its old label. Qt 6.9.3 qgraphicsscene.cpp mousePressEventHandler changes focus before it delivers the press. GraphicElement does not set ItemIsFocusable (git grep finds none in App), so the scene runs `q->setFocusItem(nullptr, Qt::MouseFocusReason)` (line ~1379). QGraphicsProxyWidget::focusOutEvent (qgraphicsproxywidget.cpp:1401-1418) calls removeSubFocusHelper. QLineEdit::focusOutEvent (qlineedit.cpp:1959-1963) then emits editingFinished when d->edited is set, and both typing and setText() set it (qlineedit_p.cpp:126, 275). InlineLabelEditor.cpp:74 connects editingFinished to commit(), which pushes `new UpdateCommand({m_target}, oldData, m_scene)` (:117). UpdateCommand has no id()/mergeWith (Commands.h:193-211), so nothing merges. recordOperation then finds the pressed element's snapshot differs (the label) and pushes a second UpdateCommand. The result is two undo steps for one user edit. This happens only when the press lands on the element being edited, as the reviewer's run describes. The ledger has no row for it (no inline/editingFinished hit). At the tip, 05-semantics Scene::mousePressEvent (Scene.cpp:1672-1680) runs QGraphicsScene::mousePressEvent() first and then operatePress(), which wraps only element->operate(). The label commit lands before the snapshot, so the defect is gone. The reviewer's run is sound as written, since setText sets edited. It needs the proxy to really hold scene focus (a shown, active view).
- **Corrected fix:** At 02-master-fixes, commit any open inline edit before the snapshots: call m_inlineLabelEditor.commit() at the top of Scene::mousePressEvent() and mouseDoubleClickEvent(), before recordOperation(). Alternatively, snapshot only after Qt's dispatch and wrap only the element's own operation, as 500a324a5 later does. Test: open the editor, type into it, press on the same element's body, and expect undoStack()->count() to rise by exactly 1.

### SCENE-UNDO-3 (confirmed; medium; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/ElementHandler.cpp:650`, commit `13e1e6244`
- **Quote:** auto *inputElement = dynamic_cast<GraphicElementInput *>(element);
      if (inputElement) {
          inputElement->setOn(value);
- **Problem:** P2.14's rule is that every input operation that changes saved state is one undoable command, so the circuit shows it was modified. The fix enumerated the mouse press and trigger key but missed MCP's set_input_value. That handler still flips a switch's saved on-state with no command: it cannot be undone, and since the undo stack's clean state is the document's modified flag, the tab does not show the change and closing does not prompt. This is exactly the defect §3.6 describes for the trigger keys. set_element_properties got one step per request in P2.19, and the editor's value field goes through SetPropertyCommand.
- **Evidence:** 02-master-fixes:MCP/Server/Handlers/ElementHandler.cpp:634-660 handleSetInputValue calls setOn(value) and simulation()->update() and pushes nothing. InputSwitch saves its on-state: the removed InputSwitch::mousePressEvent and the new recordOperation detect its change through save(). Plan §3.6: 'since the undo stack's clean state is the document's modified flag, the file is not even marked modified'. The ledger has no row for set_input_value: grep of LEDGER_02 and PLAN_02 at 02-master-fixes finds none.
- **At the tip:** 05-semantics ElementHandler.cpp:634: `element->setOn(value);` still unrecorded
- **Fix:** Wrap the setOn() in currentScene()->recordOperation({element}, [&]{ ... }), so a change of saved state is one UpdateCommand and nothing is pushed when the value is unchanged (a button's held state saves nothing). Add a TestElementHandler case checking undoStack()->count() and isClean().
- **Verifier:** The quote is exact (02-master-fixes MCP/Server/Handlers/ElementHandler.cpp:649-651). handleSetInputValue calls setOn(value) and simulation()->update() and pushes no command. InputSwitch::save writes isOn into every snapshot (InputSwitch.cpp:96-97), so the change is to saved state. Plan §3.6 (plan.md:449-452) names exactly this defect for the trigger keys: no command, no undo, and the document not marked modified because the undo stack's clean state is the modified flag. P2.14's ledger title is 'Every input operation that changes saved state is one undoable command'. The MCP path is an instance the fix did not enumerate. Neither the ledger nor the plan has a set_input_value row (grep finds none), and no test checks undo or isClean around set_input_value. It is still live at 05-semantics ElementHandler.cpp:651-652 (`element->setOn(value);`). One design caveat for the fix: MCP clients drive truth-table sweeps through this call. Recording it costs an UpdateCommand (its constructor and redo reload the element under a SimulationBlocker) and an undo step for every value that actually changes the switch. That is still the rule P2.14 states, and recordOperation pushes nothing when the value is unchanged.
- **Corrected fix:** Wrap the setOn() in currentScene()->recordOperation({element}, [&] { element->setOn(value); }) before simulation()->update(). Test in TestElementHandler: set_input_value on a switch raises undoStack()->count() by 1 and makes the stack not clean, and setting the same value again pushes nothing.

### SIM-CODEGEN-1 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Simulation/Simulation.cpp:383`, commit `fa688722e`
- **Quote:** } else if (wasInitialized) {
          // Initialized but with no recorded pause (e.g. initialize() ran directly via a
          // structural edit while stopped): the clocks' references are stale by an unknown
          // amount, so reset them to now.
- **Problem:** A rebuild now keeps each existing clock's phase reference (fa688722e), and start() now resets stale references only `if (wasInitialized)` (817815962). The case left out is a simulation that was initialized while stopped with no recorded pause, then invalidated by a structural edit, then started. start() rebuilds, the rebuild keeps the stale references, nothing shifts them (no pause recorded) and nothing resets them (wasInitialized is false). Clock::updateClock() then catches up one half-period per 1 ms tick, a burst of edges into every clocked element, for any gap under 5 s. On the base, initialize() reset every clock to now, so this is a regression. P2.82 fixed only the case where a pause was recorded.
- **Evidence:** Code read at 02-master-fixes:
  - Simulation.cpp:346-349: stop() records m_pausedAt only `if (m_timer.isActive())`.
  - Simulation.cpp:489-491: initialize() calls `if (freshStart || !clock->hasPhase()) { clock->resetClock(globalTime); }`, so a kept clock keeps its old m_startTime.
  - Simulation.cpp:513-516: a fresh start clears m_hasPausedAt.
  - Simulation.cpp:361-393: start() runs `if (!wasInitialized) initialize();`, then `if (m_hasPausedAt) shift ... else if (wasInitialized) reset`, so neither branch runs when wasInitialized is false and no pause is recorded.
  - Clock.cpp:62-95: updateClock() does `if (elapsed > m_interval) { m_startTime += m_interval; setOn(!m_isOn); }` once per tick, and resyncs only past kMaxCatchUpGap = 5 s.

  Reachable as follows: Play off (pause recorded), then Restart (m_freshStart). An update() while stopped then runs a fresh initialize at T2 and clears the pause. That update can be MCP `simulation_control update`, or BeWavedDolphin's sweep (WaveformSimulator.cpp:145 calls m_simulation->update(); its SimulationBlocker leaves a stopped simulation alone). Next, any structural edit (Scene::setCircuitUpdateRequired → invalidate()), then Play at T3. Every kept clock replays (T3−T2)/halfPeriod toggles, one per tick. A headless WorkSpace that calls update(), edits and then start() reaches the same path. Confirming run: TestSimulationUnit with setTimeSource(): update(), add a Clock by AddItemsCommand, advance the source by 2 s, start(), count toggles over 3 updates.
- **At the tip:** 05-semantics Simulation.cpp:379-412 has the same `else if (wasInitialized)` structure, and initialize() still keeps clocks that have a phase (line 506).
- **Fix:** Make a rebuild that runs while stopped behave like a pause. When initialize() runs with the timer inactive and no pause recorded, record m_pausedAt = globalTime and set m_hasPausedAt, so the next start() shifts every clock (kept and new) to now. The alternative is to drop the `wasInitialized` condition, at the cost of a forced HIGH. Add a test with an injected time source covering restart, update, edit and start.
- **Verifier:** The quote at 02-master-fixes Simulation.cpp:383-386 is exact. Re-traced: stop() (342-354) records m_pausedAt only while the timer is active. start() (356-400) runs initialize() only when !wasInitialized, shifts if m_hasPausedAt, and resets only `else if (wasInitialized)`. initialize() (426-550) keeps every clock with hasPhase() (`if (freshStart || !clock->hasPhase()) clock->resetClock(globalTime)`) and clears m_hasPausedAt on a fresh start (513-516). update() (66-102) runs initialize() lazily while stopped but advances clocks only `if (m_timer.isActive())`. So this sequence reaches it: stop at T0, restart() (m_freshStart, invalidate), an update() while stopped at T2 (the fresh initialize resets the clocks to T2 and clears the pause), a structural edit (invalidate), then start() at T3. That start() rebuilds and keeps the T2 references, and neither the shift nor the reset runs. Clock::updateClock (Clock.cpp:61-93) then toggles once per tick until it catches up, for any gap under kMaxCatchUpGap = 5 s. The intermediate update() is reachable from MCP `simulation_control update` and `set_input_value` (SimulationHandler.cpp:76, ElementHandler.cpp:654), and from BeWavedDolphin's sweep (WaveformSimulator.cpp:145; its SimulationBlocker leaves a stopped simulation stopped). On 01-characterization, initialize() reset every clock (line 474), so there was no burst and this is a regression of fa688722e. The ledger's P2.82/AU.25 cover only the case with a recorded pause. Tip: 05-semantics Simulation.cpp:379-402 has the same structure, and :506 keeps clocks with ClockTiming::hasPhase. Only a run with setTimeSource() could show the toggle count; the static trace is complete.
- **Corrected fix:** The proposed fix is right, with one detail. Any initialize() that runs while the timer is inactive and has no pause recorded (including the fresh-start path, after line 514 clears m_hasPausedAt) should set m_pausedAt = globalTime and m_hasPausedAt = true. The next start() then shifts every clock, kept or new, by the real stopped interval. Test: in TestSimulationUnit with an injected time source, run stop, restart, update, an AddItemsCommand, advance the source by 2 s, then start, and expect at most one toggle per clock over 3 updates.

### SIM-CODEGEN-2 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/CodeGen/SystemVerilogCodeGen.cpp:102`, commit `8a19cb37b`
- **Quote:** if (auto *txInputPort = m_txInputPorts.value(elm->label(), nullptr)) {
- **Problem:** Both generators resolve a wireless Rx against one map of the top-level Tx nodes (`m_txInputPorts = Scene::wirelessTxInputPorts(m_elements)`, built once in generate()). The simulation scopes wireless channels to each IC instead (ICSimulation::initialize calls connectWirelessElements(ic.m_internalElements), and the top level uses only top-level elements). This has two consequences:
  - An Rx inside an IC never finds the Tx in the same IC. The SystemVerilog module drives the Rx from its unconnected default (1'bx), and the Arduino sketch, which flattens ICs, drives it LOW.
  - An Rx inside an IC whose label matches a top-level Tx is now redirected out of its scope, even when a wire reaches it (8a19cb37b moved the lookup ahead of the wire). In SystemVerilog the module's m_varMap is cleared, so the lookup lands in the branch marked unreachable (`return "1'b0"; // LCOV_EXCL_LINE`). In Arduino it reads a top-level variable.

  The commit claims the Rx follows its Tx "as the simulation does". The pattern was fixed for the top level only.
- **Evidence:** Code read at 02-master-fixes:
  - SystemVerilogCodeGen.cpp:460 and ArduinoCodeGen.cpp:147 build the map from m_elements only.
  - SystemVerilogCodeGen.cpp:341-363: generateSingleICModule() clears m_varMap and never rebuilds m_txInputPorts for the IC.
  - ArduinoCodeGen.cpp:705-713: assignVariablesRec() recurses into IC internals with the same map, and assignLogicOperator() reads an Rx Node's input through otherPortName() (ArduinoCodeGen.cpp:1218).
  - ICSimulation.cpp:28-29: `Simulation::connectWirelessElements(ic.m_internalElements);`.
  - Tests/Integration/TestSimulation.cpp:861 testWirelessInsideIC loads Tests/Fixtures/.../wireless_passthrough.panda (InputSwitch → Tx("W") ... Rx("W") → LED) and checks that the simulation passes the signal.
  - `git grep wireless_passthrough 02-master-fixes` finds no codegen test.

  Confirming run: export a circuit holding that IC with both generators, then check the module's output assign or the sketch's IC output assignment.
- **At the tip:** 05-semantics still builds m_txInputPorts once from m_elements (ArduinoCodeGen.cpp:144, SystemVerilogCodeGen.cpp:460).
- **Fix:** Resolve wireless channels per scope, as the simulation does. Build the Tx map from the element list being emitted: the IC's internal elements in generateSingleICModule(), and each IC's internals during the Arduino recursion, saving and restoring the map around the recursion. Add a test that exports wireless_passthrough with each generator and checks the passthrough, plus a test of an IC-internal wired Rx whose label matches a top-level Tx.
- **Verifier:** The quote at SystemVerilogCodeGen.cpp:102 is exact. Both generators build the map once from the top-level elements: SV generate() at :460 and Arduino generate() at :147, both calling `Scene::wirelessTxInputPorts(m_elements)`, which does not recurse (Scene.cpp:429-440). In SV, generateSingleICModule() (341-454) saves and clears m_varMap but never touches m_txInputPorts. In Arduino, the IC recursion (ArduinoCodeGen.cpp:690-730) calls assignVariablesRec on the IC's internals with the same map. The simulation scopes channels per IC (ICSimulation.cpp:29, `Simulation::connectWirelessElements(ic.m_internalElements)`, already so on 01-characterization). An IC-internal Rx therefore never resolves to its own IC's Tx. That part predates 8a19cb37b, whose old code used the same top-level map in the unconnected branch. 8a19cb37b did make it worse: its diff moved the lookup ahead of the wire check, so an IC-internal Rx that a wire reaches is now redirected to a same-labelled top-level Tx. Inside an SV module, m_varMap is cleared, so the lookup reaches the `return "1'b0"; // LCOV_EXCL_LINE` branch marked unreachable (:121). The commit and the ledger's P2.30 say "as the simulation does", and the ledger does not record the scope gap. No codegen test uses wireless_passthrough: git grep finds only TestSimulation.cpp:864-867. Tip: 05-semantics ArduinoCodeGen.cpp:144 and SystemVerilogCodeGen.cpp:460 are unchanged. A run would be needed to show the exported text, but the code path is unambiguous.
- **Corrected fix:** Scope the map as the simulation does. In generateSingleICModule(), save m_txInputPorts next to m_varMap, set it to Scene::wirelessTxInputPorts(ic->internalElements()), and restore it at the end. In the Arduino IC recursion, do the same around assignVariablesRec(sortedInternal), after the external inputs are read with the outer map. Tests: export wireless_passthrough with both generators and check that the output follows the input. Also test an IC-internal Rx that a wire reaches, whose label matches a top-level Tx: it must export its wire's driver.

### SIM-CODEGEN-5 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/BeWavedDolphin/BeWavedDolphin.cpp:648`, commit `f79df06ab`
- **Quote:** setLength(truthTableSize, false);
- **Problem:** The combinational fill sets the length to 2^inputs whether that grows or shrinks the grid. The fix makes the length part of the undo step, but it snapshots only the cells left after the resize. When the fill shrinks the grid, the input values in the truncated columns are never saved. Undo calls setLength(columnsBefore, true), whose growing branch zero-fills them (DolphinEdits::growInputColumns). So the undo brings the length back with the user's waveform zeroed past 2^inputs. Shrinking is the common case: the default length is 32 (BeWavedDolphin.h:268), so any circuit with at most 4 input ports shrinks. The test covers only growth: it sets the length to 2 first.
- **Evidence:** Code read at 02-master-fixes:
  - BeWavedDolphin.cpp:646-662: columnsBefore is read, then setLength(truthTableSize, false), then `snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount()))` after the resize, then `new SetLengthCommand(..., columnsBefore, m_model->columnCount())`.
  - BeWavedDolphin.cpp:691-697: the shrink branch is `m_model->setColumnCount(simLength)`, which drops the trailing columns.
  - BeWavedDolphin.cpp:700-705 and DolphinEdits.cpp:75-85: the grow branch zero-fills `col = oldLength .. newLength`.
  - DolphinCommands.cpp SetLengthCommand::undo undoes the child and then calls `m_setLength(m_oldLength)`.
  - The test testUndoCombinationalRevertsColumnGrowth calls `dolphin->setLength(2, false)` first.

  Confirming run: a 2-input circuit at length 32, a 1 written in column 10, the fill, then undo: column 10 reads 0.
- **At the tip:** 05-semantics BeWavedDolphin.cpp:641-664 is identical.
- **Fix:** Before the resize, snapshot the input cells over max(columnsBefore, truthTableSize) columns, or have the step save the truncated columns' values and restore them after the length is undone. Add a test row that shrinks: the default length, a value written past 2^inputs, the fill, then undo restores that value.
- **Verifier:** The quote at BeWavedDolphin.cpp:648 is exact. on_actionCombinational_triggered (642-665) reads columnsBefore, calls setLength(truthTableSize, false), and only then snapshots `allCellIndexes(m_inputPorts, m_model->columnCount())`, the post-resize count. setLength's shrink branch (691-697) is `m_model->setColumnCount(simLength)`, which drops the trailing columns. SetLengthCommand::undo (DolphinCommands.cpp:63-67) runs the child SetCellsCommand::undo first and then m_setLength(m_oldLength). The grow branch then zero-fills columns oldLength..newLength through DolphinEdits::growInputColumns (DolphinEdits.cpp:75-85). The default m_length is 32 (BeWavedDolphin.h:268), so a circuit with at most 4 input ports shrinks the grid. The test (TestBewavedDolphinGui.cpp:2418-2437) sets the length to 2 first and checks only the column count. The data loss in the truncated columns predates f79df06ab, since undo previously did not restore the length at all. The fix is incomplete, though: its undo now brings the columns back zeroed. Tip: 05-semantics BeWavedDolphin.cpp:641-664 is identical.
- **Corrected fix:** The proposal's first option is not enough by itself. SetLengthCommand::undo undoes its children before it restores the length, so a cell snapshot taken over max(columnsBefore, truthTableSize) would restore the truncated columns before they exist. Snapshot the input cells in columns truthTableSize..columnsBefore-1 before the resize, and restore them after setLength(columnsBefore) on undo. Either use a step whose undo restores the length first and then the cells, or give SetLengthCommand the truncated values to write back after it grows. Test row: the default length of 32, a 1 written in column 10 of a 2-input circuit, the fill, then undo: the length is 32 and column 10 reads 1.

### DOCS-3 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:117`
- **Quote:** - 2026-10-28: P2.59, P2.88, P2.90, P2.91, P2.93, P2.94, P2.95 and P2.96 done, CI green at `28d0d7765` (Build
    40777021436, Sanitizers 40777021424, API docs 40777021473).
- **Problem:** Rows P2.59, P2.88, P2.90, P2.91, P2.92 and P2.93 to P2.96 do not name the CI runs that the log says they passed (28d0d7765 and, for P2.92, b4509215d). The ledger header requires 'its notes name the CI runs'. AU.22 fixed the same kind of row/log gap for P2.57 and P2.60 to P2.62.
- **Evidence:** Per-row scan (scratch): none of these rows contains 'CI green'. P2.90's only CI clause is the failure at `2209b1cf6`. Log lines 261-263 of the ledger hold the green runs.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Copy each log line's CI clause into its rows.
- **Verifier:** Per-row scan at 02-master-fixes: P2.59's CI clauses are failures ('the first push ... failed on macOS 26 at 4') and the QC fold. P2.88's only 'CI' match is inside a test name. P2.90's is the failure at `2209b1cf6`, P2.91's the Windows failure, P2.92's and P2.93's 'CI's warnings'. P2.94, P2.95 and P2.96 have no CI clause at all. None of these rows contains 'CI green'. The green runs are only in the log: '2026-10-28: P2.59, P2.88, P2.90, P2.91, P2.93, P2.94, P2.95 and P2.96 done, CI green at `28d0d7765` (Build 40777021436, ...)' and 'P2.92 done, CI green at `b4509215d` (Build 40781755259, ...)'. By contrast, P2.57 and P2.60 to P2.62 carry their 'CI green 2026-10-26 at `2eb3417b5`' in the row, which is the header's rule ('its notes name the CI runs').
- **Corrected fix:** Copy each log line's CI clause into its rows: `28d0d7765` (Build 40777021436, Sanitizers 40777021424, API docs 40777021473) into P2.59, P2.88, P2.90, P2.91 and P2.93 to P2.96, and `b4509215d` (Build 40781755259, Sanitizers 40781755111, API docs 40781755258) into P2.92.

### DOCS-4 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:130`
- **Quote:** | P2.103 | The appearance tile grid's undo macro can never open: its branch runs for one selected element, and the coverage pass excluded its lines instead of removing them (§2.31) | done | `63621a923` |
- **Problem:** P2.103 is `done` but has no line in the log, and its row has no date. The rules say every status change gets a dated log line. Every other row from P2.97 to P2.107 has one.
- **Evidence:** `grep -n 'P2.103' log_sec.txt` (the ledger's '## Log' section) finds nothing. The log jumps from 'P2.102 added and done' to 'P2.104 added and done'.
- **Fix:** Add a dated 'P2.103 added and done (`63621a923`)' line with its source, and the date found in the row.
- **Verifier:** The log section (ledger line 254 on) goes from '2026-11-02: P2.102 added and done (`9515322e5`)' straight to '2026-11-02: P2.104 added and done (`ab73d69a5`)'. No log line mentions P2.103. P2.103's record commit bf30264e4 adds only the row to the ledger ('.claude/LEDGER_02_master_fixes.md | 1 +') and §2.31 to the plan, with no log line. The row gives no date. The header (lines 6-10) requires 'Every status change gets a dated line in the log'. The ledger is unchanged at 05-semantics.
- **Corrected fix:** Add, between the P2.102 and P2.104 lines: '2026-11-02: P2.103 added and done (`63621a923`): the appearance tile grid's unreachable undo macro removed (§2.31)'. The date is 63621a923's commit date, Mon Nov 2 2026.

### DOCS-10 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_02_master_fixes.md:389`
- **Quote:** were. The Set Length action is not an undo step either; it is not changed here.
- **Problem:** §2.33 records an open defect on master in prose: Set Length changes the waveform with no undo step. Auto Crop, which also calls setLength(), has none either. Neither has a ledger row in plan 2 or any other plan. The rules require each open item to get a row.
- **Evidence:** `git grep -n -i 'set length' 02-master-fixes -- .claude` finds only PLAN_02:386 and :389, and the same search at 05-semantics only PLAN_02:389. BeWavedDolphin.cpp:667-680 (on_actionSetLength_triggered) and :774-779 (on_actionAutoCrop_triggered) call setLength() and push no command.
- **Fix:** Give Set Length and Auto Crop a row: plan 2's (a defect on master, fixed through SetLengthCommand, which now exists), or the plan that rewrites BeWavedDolphin's editing.
- **Verifier:** `git grep -n -i 'set length|setlength|auto ?crop|autocrop'` over .claude at 02-master-fixes finds only PLAN_02 lines 386 and 389 ('The Set Length action is not an undo step either; it is not changed here.'). At 05-semantics it finds the same two lines plus two EXCEPTION_INVENTORY rows, which are not rows recording this gap. LEDGER_04's undo probes (P4.13) list S1 SetCellsCommand but not Set Length or Auto Crop. In BeWavedDolphin.cpp at 02-master-fixes, on_actionSetLength_triggered (667-680) calls `setLength(dialog.length(), true)` and on_actionAutoCrop_triggered (773-779) calls `setLength(lastNonZero + 1, true)`. Neither pushes a command, and a shrink through either loses the dropped columns' values. PLAN_rules: 'Nothing in prose only. An open item ... gets a ledger row in the same change.'

### DOCS-11 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:24`
- **Quote:** `fuzz_ic_file` has since dropped its start-up circuit for the repository's circuits (P2.74), so five harnesses check one.
- **Problem:** P2.1's row says five harnesses check a start-up seed. Only four call FuzzSeed::requireAccepted(): fuzz_clipboard dropped its check with P2.64 and fuzz_ic_file with P2.74. AU.33 corrected this to four in §2.1, the README and AU.15, but missed P2.1's row.
- **Evidence:** `git grep -n requireAccepted 02-master-fixes -- Tests/Fuzz` shows calls only in FuzzCodeGen.cpp, FuzzICRegistry.cpp, FuzzStructured.cpp and FuzzUndo.cpp. The README says 'Four harnesses (`codegen`, `ic_registry`, `structured`, `undo`)...'. AU.33: 'four harnesses check their seed ... §2.1 and AU.15 four'.
- **Fix:** Change the clause to 'so four harnesses check one (fuzz_clipboard's check went with P2.64)'.
- **Verifier:** `git grep -n requireAccepted 02-master-fixes -- Tests/Fuzz` shows calls only in FuzzCodeGen.cpp (295, 325), FuzzICRegistry.cpp (347), FuzzStructured.cpp (527, 558) and FuzzUndo.cpp (401, 441), which is four harnesses. README line 87 says 'Four harnesses (`codegen`, `ic_registry`, `structured`, `undo`)', and plan §2.1 (line 44) says 'four harnesses'. P2.1's row (ledger line 24) still says 'so five harnesses check one'. AU.33 records correcting §2.1, the README and AU.15 to four, and P2.1's row was missed. The ledger is unchanged at 05-semantics.

### DOCS-12 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_rules.md:21`
- **Quote:** | 4 | Exception boundaries | `PLAN_02c_exception_boundaries.md` | `02b-exception-boundaries` |
- **Problem:** At 02-master-fixes the exception-boundaries plan has two names. Its file is PLAN_02c, but its branch is given as `02b-exception-boundaries`, which does not exist: the branch is 02c-exception-boundaries, and 02b is the Qt ceiling. The same 02b name appears in PLAN_02c's and LEDGER_02c's own headers, in PLAN_03's 'from 02b-exception-boundaries', and in the ledger's 'plan 2b's EB.4' (lines 105, 167, 193, 220, 439). Yet ledger lines 125, 128 and 522 call it 'plan 2c'. The 2026-12-10 log line claims the plans were 'named after their branches'.
- **Evidence:** `git branch --list '02*'` gives 02-master-fixes, 02a-qt-floor, 02b-qt-ceiling, 02c-exception-boundaries. `git grep -n '02b-exception' 02-master-fixes -- .claude` hits PLAN_rules.md:21, PLAN_02c:12, LEDGER_02c:11 and PLAN_03:18. At 05-semantics the ledger still reads 'plan 2b's EB.4' (lines 105, 220, 439).
- **At the tip:** PLAN_rules, PLAN_02c and PLAN_03 were fixed by 15b58a821 ('the exception boundaries now 2c'), but LEDGER_02's 'plan 2b's EB.4', 'plan 2b's ledger' and 'plan 2b's commit' are unchanged at 05-semantics.
- **Fix:** In LEDGER_02, rename every 'plan 2b' that means the exception boundaries to 'plan 2c'.
- **Verifier:** At 02-master-fixes, PLAN_rules.md:21 is '| 4 | Exception boundaries | `PLAN_02c_exception_boundaries.md` | `02b-exception-boundaries` |'. PLAN_02c line 12 and LEDGER_02c line 11 also say `02b-exception-boundaries`. The actual branches are 02a-qt-floor, 02b-qt-ceiling and 02c-exception-boundaries. LEDGER_02 uses 'plan 2b' for the exception boundaries at lines 105, 167, 193 (twice), 220 and 439: 'the leak itself is plan 2b's EB.4', and EB.4 is a row of LEDGER_02c_exception_boundaries.md:20. Yet it uses 'plan 2c' at lines 125 and 128, and '2b' for the ceiling at lines 124 and 125 ('`02b`'s', 'plan 2, 2a and 2b'). At the tip, 15b58a821 fixed PLAN_rules, PLAN_02c and PLAN_03. `git grep 'plan 2b'` on LEDGER_02 at 05-semantics still hits 105, 167, 193, 220 and 439, all meaning the exception boundaries, while the 2026-12-10 log line says the plans were 'named after their branches'.
- **Corrected fix:** In LEDGER_02, rename to 'plan 2c' every 'plan 2b' that means the exception boundaries (lines 105, 167, 193 twice, 220, 439). Keep line 124's '`02b`'s' and line 125's 'plan 2, 2a and 2b', which mean the Qt ceiling.

### DOCS-14 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_02_master_fixes.md:117`
- **Quote:** Test: a batch whose first request's queued work runs before its second is handled Fixed: one queue on every platform, one request per pass through a queued call
- **Problem:** Several done rows keep planning text fused into the result, with no full stop between them, so they read as open:
  - P2.90 holds both the planned 'Fix:'/'Test:' and the actual 'Fixed:'/'Tests'.
  - P2.91 keeps 'Being probed on branch `probe/p291-cursor`: ... offscreen (the same work, no window) Shown on the probe branch' and 'no window hung Recurred 2026-10-29'.
  - P2.98: 'Passes on Qt 6.9.3 and 6.12.0 here Moved here 2026-10-30'.
  - P2.60: 'compiled alone and at `-O3` On macOS the test read'.
  The ledger's header also still says 'P2.36 may wait on the user, once measured', though P2.36 is done with no trace changed.
- **Evidence:** Regex scan of the rows (scratch) for a lowercase/backtick character followed by ' Fixed|Shown|Recurred|Moved|On macOS' returns rows P2.60 (line 87), P2.90 (117), P2.91 (118) and P2.98 (125). Ledger line 16: '**Open decisions:** P2.36 may wait on the user, once measured.' The P2.36 row is `done`: 'passes unchanged ... So P2.27 lands.'
- **Fix:** Remove the superseded planning sentences in P2.90 and P2.91 ('Test: a batch ... is handled', 'Being probed on branch ...'). Add the missing full stops in P2.60, P2.91 and P2.98. Change the header clause to 'P2.36 is settled: measured, no trace changed'.
- **Verifier:** I verified each quote at 02-master-fixes. P2.90 (line 117) holds 'Fix: one request per pass, ... Test: a batch whose first request's queued work runs before its second is handled Fixed: one queue on every platform...', with no full stop and the planning text kept. P2.91 (line 118) has 'Being probed on branch `probe/p291-cursor`: ... offscreen (the same work, no window) Shown on the probe branch', plus 'no window hung Recurred 2026-10-29'. P2.98 has 'Passes on Qt 6.9.3 and 6.12.0 here Moved here 2026-10-30'. P2.60 has 'compiled alone and at `-O3` On macOS the test read'. Header line 16, 'Open decisions: P2.36 may wait on the user, once measured.', is stale: P2.36 is `done` ('passes unchanged ... So P2.27 lands.'). These are low-severity editorial gaps. The ledger is unchanged at 05-semantics.

### DOCS-15 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:110`
- **Quote:** - **Requests run one at a time** (P2.90), so a script that writes many at once gets each answered in order.
- **Problem:** The item says P2.90 made batched requests get answered in order. They were already handled in order: the POSIX reader handled each buffered line in turn, and the Windows reader posted each line as its own signal, also in order. What P2.90 changed is that each request now gets its own pass of the event loop, which removed the quadratic cost of a batch's undo (P2.59, P2.90). As written, a reader would infer that answers used to come out of order.
- **Evidence:** LEDGER P2.90: 'on POSIX onStdinReadable() handles every complete line it read before returning, so a client that writes several requests at once ... runs them with no pass of the event loop between ... an undo of 4,000 added elements: 67% of its instructions in the index's pending list'. PLAN_02 §12: 'quadratic in --mcp from a batch run in one pass (P2.90, fixed)'.
- **Fix:** Reword, e.g.: 'A script that sends many requests at once no longer slows down: each request runs in its own pass (P2.90); undoing a large batch was quadratic.'
- **Verifier:** master's MCPProcessor::onStdinReadable (master:MCP/Server/Core/MCPProcessor.cpp:193-231) reads, splits the lines and calls processIncomingData(line) for each in turn. The file has no async, singleShot, invokeMethod or queued path, so each response was written before the next request ran, i.e. answers already came in order. On Windows, P2.90's row says the reader 'posts each line as its own signal', also in order. P2.90's row describes what actually changed: no pass of the event loop ran between buffered requests, so polish and index work piled up ('an undo of 4,000 added elements: 67% of its instructions in the index's pending list'). §12 calls that 'quadratic in --mcp from a batch run in one pass'. The release note's 'so a script that writes many at once gets each answered in order' implies a reordering that never happened. The plan 2 section is unchanged at 05-semantics.

### EDITOR-4 (confirmed; low; bug; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:316`
- **Quote:** // Refresh the editor with the current selection in case any visible text
      // (e.g. "Many values") needs to be re-translated.
- **Problem:** This is the same defect f886dd5ad fixed for Text (§3.15: translated text set once at construction, which nothing sets again), in another place.

  The ten multi-selection placeholders (m_manyAudios ... m_manyWirelessModes) are member initializers evaluated once, when the editor is built. retranslateUi() refills the fields from those same members, so after a language change every '<Many ...>' placeholder stays in the old language. The comment above says the opposite.

  The truth-table dialog's title (`m_tableBox->setWindowTitle(tr("Truth Table"))`, constructor line 75) is also set once and never again: ElementEditorUi::retranslateUi does not cover m_tableBox.
- **Evidence:** - 02:App/UI/ElementEditor.h:178-187, e.g. `QString m_manyLabels   = tr("<Many labels>");`, are default member initializers. No other assignment exists (`git grep -n "m_manyLabels *=" 02-master-fixes -- App` finds only the header).
  - 02:App/UI/ElementEditor.cpp:310-322: retranslateUi() = m_ui->retranslateUi(this) + fillColorComboBox() + selectionChanged().
  - :357 and :502 refill the fields with m_manyLabels and m_manyTriggers.
  - MainWindow.cpp:1003 calls elementEditor->retranslateUi() on a language change.

  Run to confirm: install TestUtils::TagEveryStringTranslator, call editor.retranslateUi() with two differently labelled switches selected, and read lineEditElementLabel. It stays untagged.
- **At the tip:** 05-semantics:App/UI/ElementEditor.h:182/185 still default-initialise the placeholders, ElementEditor.cpp:73 still sets the dialog title once, and the retranslateUi comment at :316-317 is unchanged.
- **Fix:** Assign the placeholders, and the truth-table dialog's title, in a function called from both the constructor and retranslateUi(). Before re-filling, remove the old-language placeholder items from the combo boxes, since prepareCombo() looks placeholders up by text. Add a test with the tagging translator.
- **Verifier:** 02:App/UI/ElementEditor.h:178-187 are default member initializers using tr(), and `git grep` finds no other assignment to them.

  retranslateUi() (02:ElementEditor.cpp:310-322) calls m_ui->retranslateUi, fillColorComboBox and selectionChanged(). selectionChanged refills the fields from those same old-language members, so the comment at :316-317 ('in case any visible text (e.g. "Many values") needs to be re-translated') is contradicted by the code. MainWindow::retranslateUi calls m_ui->elementEditor->retranslateUi().

  m_tableBox's title is set once at :75. ElementEditorUi::retranslateUi has no access to it (`git grep tableBox` finds only ElementEditor.cpp).

  prepareCombo (:133-150) finds placeholders by text, so the reviewer's note about removing old-language items before refilling is correct: otherwise both languages' placeholders would remain in the combos.

  This is the same pattern as §3.15 (f886dd5ad, Text's hint), which fixed only that one instance, and the ledger has no row for this one. At the tip it is live: 05:ElementEditor.h:177-185 and ElementEditor.cpp:73 and :316-317 are unchanged.

### EDITOR-5 (confirmed; low; bug; at the tip: live)

- **Where:** `App/UI/ElementTabNavigator.cpp:83`
- **Quote:** m_editor->setCurrentElements({elm});
- **Problem:** 5b15067c9 holds the warning for a refused Tx label until the label field is left (editingFinished: Return or focus-out). The editor's own Tab navigation leaves the field's element without leaving the field.

  ElementTabNavigator handles Tab on lineEditElementLabel before the line edit sees it, switches the selection with setCurrentElements() (which refills the field), and gives the field focus again. So editingFinished never fires: a duplicate Tx label typed and then Tabbed away from is dropped without any warning, and the element keeps its old label.

  Before 5b15067c9 (and on master), the same input warned at once, on the keystroke.
- **Evidence:** - 02:App/UI/ElementEditor.cpp:628: labelChanged() returns without setting when `!duplicateTxLabel(label, std::nullopt).isEmpty()`.
  - :634-649: only labelEditingFinished() warns.
  - :70 installs m_tabNavigator on lineEditElementLabel.
  - 02:App/UI/ElementTabNavigator.cpp:51-98: on Key_Tab it loops `m_editor->setCurrentElements({elm})`, then `widget->setFocus(); event->accept(); return true;`, with no focus-out and so no editingFinished (Qt 6.9.3 qlineedit.cpp:1961 emits it on focus-out or Return only).

  Run to confirm: two Tx nodes 'a' and 'y' plus another element, 'y' selected; keyClicks 'a' into lineEditElementLabel, then keyClick Key_Tab. The AutoDismisser count is 0 and 'y' keeps 'y'.
- **At the tip:** 05-semantics: labelChanged() still sets nothing for a refused label, the warning is still only in labelEditingFinished(), and ElementTabNavigator.cpp:83-98 is unchanged.
- **Fix:** Before the navigator switches elements, end the field's edit as leaving it would, e.g. call the editor's labelEditingFinished() (or a generic 'finish the focused field') when the label field is the one Tab was pressed in. Add a test that Tabs away from a refused label.
- **Verifier:** The outcome is confirmed, but the mechanism is slightly misstated.

  What is as claimed: 02:ElementTabNavigator.cpp:51-98 handles Tab on the label field, loops setCurrentElements({elm}), refocuses the field and returns true. labelChanged (02:ElementEditor.cpp:624-632) sets nothing for a refused label, and only labelEditingFinished (:634-649) warns. Master warned at once: its labelChanged called apply(), which ran the duplicate check (master:ElementEditor.cpp:91, 635).

  Correction: editingFinished does not necessarily 'never fire'. In a live app, setCurrentElements first sets m_elements to the next element, then calls setEnabled(false). Qt's QWidgetPrivate::setEnabled_helper then calls clearFocus() on the focused child line edit, which sends a FocusOut, and QLineEdit::focusOutEvent emits editingFinished because d->edited is set. By then the editor is disabled, so editable() is false, and m_elements already holds the next element. labelEditingFinished therefore skips the warning and only ends the session. In a test whose window is not active there is no focus-out at all.

  Either way the typed duplicate is dropped silently and the element keeps its label.

  The proposed fix (finish the label edit before the navigator switches elements) works for both paths. A test should drive it with an active window or call the navigator directly.

  At the tip it is live: 05:ElementEditor.cpp:616-637 still warns only in labelEditingFinished behind editable(), setCurrentElements (:323-342) still swaps m_elements before disabling, and ElementTabNavigator.cpp is unchanged.

### EDITOR-6 (confirmed; low; bug; at the tip: live)

- **Where:** `App/UI/ElementEditor.cpp:832`
- **Quote:** if (const QString upper = cmd.toUpper(); (cmd != m_manyTriggers) && (upper != cmd)) {
- **Problem:** 62663aec4 excluded only the placeholder from uppercasing, but the field gets one other kind of text that is not typed: the element's own trigger name, which the editor fills in. That text is still uppercased. 62663aec4's message says the field 'uppercases a typed key and leaves its placeholder as it is', but the text it gets from the editor is uppercased too.

  The validator accepts a space. QKeySequence(" ") is Qt::Key_Space, and toString() (PortableText) gives "Space", so on every refill a Space trigger shows as "SPACE". The same happens to any multi-character key name a file holds ("Ctrl+1" -> "CTRL+1"). The editor is disabled while it fills the field, so no command is pushed: the defect is in what the field shows.
- **Evidence:** - 02:App/UI/ElementEditor.cpp:53, validator `[a-z]| |[A-Z]|[0-9]` (a space is accepted).
  - :502 `m_ui->lineEditTrigger->setText(c.hasSameTrigger ? firstElement->trigger().toString() : m_manyTriggers);`
  - :832-835: any text other than the placeholder whose uppercase differs is set again, uppercased.
  - Qt 6.9.3 qkeysequence.cpp:1166-1175: a 1-character accel gives `accelRef.at(0).toUpper().unicode()` (0x20 = Key_Space); line 390 maps `Qt::Key_Space` to "Space".

  Run to confirm: set InputSwitch trigger QKeySequence(" "), select it, and read lineEditTrigger->text(). It reads "SPACE", not "Space".
- **At the tip:** 05-semantics:App/UI/ElementEditor.cpp:827, same condition.
- **Fix:** Uppercase only text the user typed: skip it while the editor fills the field (e.g. `if (!editable())`, which is false while setCurrentElements() has the editor disabled), or compare against the text the editor last set. Add the Space trigger to testManyTriggersPlaceholderKeepsItsCase or a sibling test.
- **Verifier:** 02:ElementEditor.cpp:832 is as quoted, and the validator at :53 accepts a space.

  What happens to a Space trigger:
  - A typed ' ' is set via QKeySequence(' '). In Qt 6.9.3, assign() -> decodeString() takes the 1-character path `accelRef.at(0).toUpper().unicode()`, which gives 0x20 = Key_Space.
  - toString() (PortableText) maps Key_Space through the keyname table to "Space", because encodeString excludes Key_Space from the char path at line 1299.
  - The refill at :502 calls setText("Space"). textChanged -> triggerChanged: the uppercase differs, so it calls setText("SPACE"). The second call's size is greater than 1, so no setProperty is made. The editor is disabled anyway, so editable() is false.

  So the field shows "SPACE" and pushes nothing, as stated.

  This is master behaviour that 62663aec4 kept. Its message and §3.16 say the field 'uppercases a typed key', but text the editor fills in is still uppercased.

  The proposed fix is right: skip uppercasing while the editor fills the field (!editable() / !isEnabled()).

  At the tip it is live: 05:ElementEditor.cpp:827 is unchanged.

### EDITOR-7 (confirmed; low; doc; at the tip: live)

- **Where:** `App/UI/ElementEditor.h:149`
- **Quote:** /// Slot: the user toggled the input-count lock check box.
- **Problem:** 8fe14ce94 rewrote inputLocked() and outputValueChanged() to set ElementProperty::Locked and ElementProperty::Value, but the doc comments for both slots still describe something else:
  - inputLocked is the element's interaction lock (checkBoxLocked), not an 'input-count lock'.
  - outputValueChanged (line 153: 'the output value combo box (for truth-table outputs)') sets an input's level or a rotary switch's position; it has nothing to do with truth tables.

  The neighbouring comments for inputIndexChanged and outputIndexChanged (lines 147 and 151) also say 'spin box' for what are combo boxes (comboBoxInputSize and comboBoxOutputSize).
- **Evidence:** - 02:App/UI/ElementEditor.h:147-154.
  - 02:App/UI/ElementEditor.cpp:814-826: outputValueChanged -> `setProperty(ElementProperty::Value, value.toInt(), false)` and inputLocked -> `setProperty(ElementProperty::Locked, value, false)`.
  - :84-85 connect comboBoxInputSize and comboBoxOutputSize (QComboBox).
  - 8fe14ce94's message: 'the value field a rotary switch's position, any other input's level'.
- **At the tip:** 05-semantics:App/UI/ElementEditor.h:146-152 has the same four comments.
- **Fix:** Reword the four comments: lock = 'the user toggled the element's lock (it ignores clicks and its trigger key)'; value = 'the user picked an input's value (a rotary switch's position, any other input's level)'; size = 'via the input/output count combo box'.
- **Verifier:** 02:App/UI/ElementEditor.h:147-154 is exactly as quoted:
  - 'input-count lock check box' for inputLocked, which sets ElementProperty::Locked (:822-826).
  - 'output value combo box (for truth-table outputs)' for outputValueChanged, which sets an input's Value: rotary position or level (:814-820, Commands.cpp write()).
  - 'spin box' for comboBoxInputSize and comboBoxOutputSize, which are QComboBoxes (:84-85, qOverload<int>(&QComboBox::currentIndexChanged)).

  These comments predate the branch. 8fe14ce94's header diff did not touch them, but it rewrote both slots' bodies and its message describes the value field differently, so the comments contradict the code. This is a low-severity doc defect, not in the ledger.

  At the tip it is live: 05:App/UI/ElementEditor.h:146-152 has the same four comments.

### ELEMENT-4 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Element/GraphicElements/InputRotary.cpp:229`, commit `0c6193803`
- **Quote:** rotaryArrowRenderer().render(painter, QRectF(0, 0, 64, 64));
- **Problem:** 0c6193803 fixed elements that draw in the built-in picture's 64x64 box whatever picture they show, but only for the three displays. InputRotary has the same pattern. Its paint() draws a tick mark per port at a fixed (30.2, 8.727) and the built-in arrow in a fixed QRectF(0,0,64,64), both turned about pixmapCenter(), which with a custom dial face is the custom picture's centre. InputRotary has no boundingRect() override, so its bounds are the picture plus the ports, and the arrow and marks are drawn outside them, where the device cache clips them. Concrete case: a 20x20 custom dial with 2 positions at position 1 (180 degrees). The ports at (32,0) and (32,64) plus the picture give bounds of about x in [0,38]. The arrow's hub circle (centre (32,32), r 8.2) turns about (10,10) to centre (-12,-12), entirely outside the bounds. With a large face (200x200) the tick marks at 45 degrees land at y of about -10, also outside.
- **Evidence:** - 02-master-fixes:App/Element/GraphicElements/InputRotary.cpp:191-235 (paint): `const QPointF center = pixmapCenter();` (line 202), `const QRectF mark = QRectF{30.2, 8.727, 3.6, 6.4};`, rotation about `center`, then `rotaryArrowRenderer().render(painter, QRectF(0, 0, 64, 64));`.
  - InputRotary has `.canChangeAppearance = true` (line 25).
  - `git grep -n '::boundingRect() const' 02-master-fixes -- App/Element/GraphicElements/` lists Demux, Display7/14/16, Mux, Text and TruthTable, but not InputRotary. GraphicElement::boundingRect() (GraphicElement.cpp:173-176) is `portsBoundingRect().united(pixmap().rect())`, and Port::boundingRect is the roughly 10-unit glyph plus 1.
  - rotary_arrow.svg is 64x64 with its hub circle at cx=32 cy=32 r=8.21.
  - Run to confirm: TestDisplays' pixel-in-bounds check, applied to an InputRotary with a 20x20 custom picture, outputSize 2, position 1.
- **At the tip:** 05-semantics:App/Presentation/PicturePresenters.cpp:353-394 (RotaryPresenter::paintOverlay) still draws the marks and the 64x64 arrow about element.pixmapCenter(). RotaryPresenter has no measure() override, so PicturePresenter::measure (line 262) gives the picture rect alone, while SegmentDisplayPresenter::measure unites QRectF(0,0,64,64).
- **Fix:** Give the rotary's bounds the turned 64x64 box its marks and arrow are drawn in, for example by uniting the box rotated about pixmapCenter(), or by drawing the marks and arrow scaled to the picture's rect. Add the displays' pixel-in-bounds test for the rotary.
- **Verifier:** I re-read 02-master-fixes:App/Element/GraphicElements/InputRotary.cpp. In paint() (lines 191-233), the mark QRectF{30.2, 8.727, 3.6, 6.4} and `rotaryArrowRenderer().render(painter, QRectF(0, 0, 64, 64))` are both rotated about pixmapCenter(). That is the custom picture's centre, since canChangeAppearance is true (line 25) and setAppearance replaces slot 0. InputRotary has no boundingRect() override, so GraphicElement::boundingRect() is `portsBoundingRect().united(pixmap().rect())` (GraphicElement.cpp:173-176). With 2 positions, the ports sit at (32,0) and (32,64) (lines 82-83). Take a 20x20 face at position 1: the 180-degree turn about (10,10) maps the 0..64 box to -44..20 on both axes, outside the bounds of about [0,38]x[-6,70]. Elements use DeviceCoordinateCache (GraphicElement.cpp:89), so the drawing is clipped. 0c6193803 fixed this pattern only for Display7, Display14 and Display16. The branch does not touch InputRotary.cpp (`git log 01-characterization..02-master-fixes -- InputRotary.cpp` is empty), so this was on master before plan 2 and not a regression. No ledger row mentions the rotary's bounds. At the tip, RotaryPresenter::paintOverlay (PicturePresenters.cpp:353-395) draws the same thing and RotaryPresenter has no measure() override. One more point: the marks and arrow are laid out on the 64-unit scale, and so are the ports. With a face of another size they do not sit on the dial at all, so clipping is only part of the problem.
- **Corrected fix:** Draw the marks and arrow in the picture's own frame: map the 64x64 layout onto pictureRect, or turn it about the 64-box centre (32,32) and unite that box into the bounds, as the displays unite QRectF(0,0,64,64). Do not unite a box turned about a centre that does not match the layout. Add the displays' pixel-in-bounds check for an InputRotary with a 20x20 custom face, at every position and outputSize.

### FUZZ-4 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzICRegistry.cpp:291`, commit `243d4475c`
- **Quote:** try { reg->extractToFile("raw", g_dir->filePath("raw.panda")); } catch (...) {}
- **Problem:** Path C writes raw.panda into g_dir, the shared context directory that holds the repository's circuits and that every later input's definition resolves its IC files against. Nothing removes it: the function clears only extracted.panda (line 219) and overwrites def.panda and unused.panda. So raw.panda persists from one input to the next, and a later definition naming 'raw.panda' loads the previous input's circuit. The result of a unit then depends on the inputs before it, so a finding may not reproduce when its input is replayed alone. The function plainly intends per-input state, since it removes extracted.panda for exactly this reason.
- **Evidence:** 02-master-fixes:Tests/Fuzz/FuzzICRegistry.cpp:215-221: `const QString extractedPath = g_dir->filePath("extracted.panda"); ... QFile::remove(extractedPath); writeFile(filePath, definition); writeFile(unusedPath, definition);`. Line 291 writes raw.panda into the same g_dir. ICRegistry.cpp:355-365: extractToFile writes the blob with a QSaveFile to the given path. g_dir is the scene's context directory (line 225 `scene->setContextDir(dir)`), and line 258 loads `ic->loadFile(filePath, dir)`.
- **At the tip:** 05-semantics:Tests/Fuzz/FuzzICRegistry.cpp:292.
- **Fix:** Remove raw.panda at the start of exerciseDefinition alongside extracted.panda, or extract into a per-input QTemporaryDir, as FuzzUndo does with its outDir.
- **Verifier:** Exact at 02-master-fixes:Tests/Fuzz/FuzzICRegistry.cpp:291. exerciseDefinition removes only extracted.panda (:219) and overwrites def.panda and unused.panda (:220-221); raw.panda is never removed. ICRegistry::extractToFile (ICRegistry.cpp:352-360) writes the blob to the given path with QSaveFile. g_dir is the scene's context directory (:225) and the directory definitions load against (:258), so a later input that names raw.panda resolves to the file an earlier input left. It is narrow. Every input that reaches :291 overwrites the file, so only inputs that stop earlier (a definition that does not load, :261, or one over the size bound, :265) leave the previous input's copy in place. And only an input whose bytes name 'raw.panda' sees it; no seed or panda.dict entry does, so only a mutation would. Still, the harness's state leaks from one unit to the next, which can make a finding fail to reproduce when replayed alone. The severity of 'low' fits. The suggested fix, removing raw.panda with extracted.panda at the start, is the minimal proper one. The ledger does not record this. At 05-semantics, :292 still writes raw.panda and only extracted.panda is removed (:220).

### FUZZ-5 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzCopyPanda.cpp:68`, commit `959904a7b`
- **Quote:** void writeNamingFile(const QString &name, const QStringList &fileBackedICs)
  {
      QMap<QString, QVariant> meta;
      meta.insert("fileBackedICs", fileBackedICs);
      ...
          file.write(FuzzSeed::pandaFile(meta, [](QDataStream &) {}));
- **Problem:** fuzz_copy_panda writes 32 circuits of its own at start-up with FuzzSeed::pandaFile() (fuzz_shared, fuzz_chain_1..15, fuzz_outer_0..15), and every input's second step copies one of them. Nothing checks they read. copyPandaFile() swallows a preamble it cannot read (`catch (...) { return; }`) and skips a file whose header it does not recognize. So if these files stopped decoding, the chain and duplicate-name copies would silently copy one file and recurse into nothing, the silent failure FuzzSeed's header comment describes. CLAUDE.md says each seeded harness checks its seed at start-up, and README.md lists only 'Four harnesses (codegen, ic_registry, structured, undo)' as building circuits at start-up, leaving copy_panda out. requireAccepted() cannot be reused as is: it rejects a circuit with no elements.
- **Evidence:** 02-master-fixes:Tests/Fuzz/FuzzCopyPanda.cpp:68-79 and :112-122 (32 writeNamingFile calls in LLVMFuzzerInitialize, no check afterwards). Serialization.cpp copyPandaFile: `if (magicHeader != MAGIC_HEADER_CIRCUIT) {... return;}` and `try { preamble = readPreamble(stream); } catch (...) { return; }`. README.md: 'Four harnesses (`codegen`, `ic_registry`, `structured`, `undo`) also build circuits of their own at start-up ... Each checks them with `FuzzSeed::requireAccepted()`'.
- **At the tip:** 05-semantics FuzzCopyPanda.cpp still has no check; README still says four harnesses.
- **Fix:** After writing them, read each file back with Serialization::readPreamble() and abort the harness, naming the file, unless its metadata's fileBackedICs equals what was written. Alternatively, add a FuzzSeed::requireMetadata() variant for item-less files, and list copy_panda in the README.
- **Verifier:** 02-master-fixes:Tests/Fuzz/FuzzCopyPanda.cpp:68-79 writes the files with FuzzSeed::pandaFile(). :114-122 writes 32 of them in LLVMFuzzerInitialize (fuzz_shared, fuzz_chain_1..15, fuzz_outer_0..15), and nothing checks them afterwards. Serialization.cpp copyPandaFile returns silently on a bad magic (:873-877) and on a readPreamble throw (:896-900, `catch (...) { return; }`). So undecodable naming files would silently stop the chain, depth-limit and visited-twice paths, the silent failure FuzzSeed.h:7-9 describes. README.md:87 says 'Four harnesses (codegen, ic_registry, structured, undo) also build circuits of their own at start-up', and copy_panda also does. The ledger's AU.33 settled the count at four from the requireAccepted() call sites only, so this omission is not recorded. requireAccepted() cannot be reused as is: it rejects a circuit with no elements, and these files hold no items. The fix proposed (read back each file's preamble and compare fileBackedICs, or add a metadata-only check, and list copy_panda in the README) is appropriate. Unchanged in substance at 05-semantics, and README:87 still says four.

### FUZZ-6 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzICRegistry.cpp:386`, commit `243d4475c`
- **Quote:** // Always exercise both paths so the seed corpus (which all start with 'W'
      // = 0x57 = 87, falling only in the via-load branch) also covers the direct
      // registry API.  Use `path` to vary which sub-operations are exercised within
      // exerciseRegistryDirect (e.g. whether to also call exerciseViaLoad after).
- **Problem:** Commit 243d4475c sends every .panda input, including all 'W'-starting seeds, to path C (exerciseDefinition) before this code, and rewrote the header to say path B runs 'when the last byte is below 170'. This comment still says the 'W' seeds reach this branch, that they 'fall only in the via-load branch', and that `path` varies sub-operations inside exerciseRegistryDirect. None of this is true: `path` is consumed from the input's end and only gates exerciseViaLoad.
- **Evidence:** 02-master-fixes:Tests/Fuzz/FuzzICRegistry.cpp:367-370 `if (PandaMutator::isPandaFile(data, size)) { exerciseDefinition(...); return 0; }` (isPandaFile is true for 'WPCF'); :374 `const uint8_t path = fdp.ConsumeIntegral<uint8_t>();` (FuzzedDataProvider takes integrals from the end); :393 `if (path < 170)` is its only use. Header :31-33: '... and also path B when the last byte is below 170.'
- **At the tip:** 05-semantics:Tests/Fuzz/FuzzICRegistry.cpp:388.
- **Fix:** Rewrite the comment to state the live behaviour: an input that is not a .panda file always runs path A, and runs path B too when its last byte is below 170.
- **Verifier:** The comment at 02-master-fixes:Tests/Fuzz/FuzzICRegistry.cpp:386-389 is quoted exactly. PandaMutator::isPandaFile (PandaMutator.h:360-366) is true for 'WPCF', 'WiredPanda' and 'WiRedPanda' prefixes and for a leading 0 byte. Since 243d4475c added :367-370, every 'W'-starting seed goes to exerciseDefinition and returns before this code, so 'the seed corpus ... falling only in the via-load branch' is false. `path` is consumed at :374 (FuzzedDataProvider takes integrals from the end) and its only use is `if (path < 170)` at :393, which gates exerciseViaLoad. It does not vary sub-operations inside exerciseRegistryDirect. The file header (:31-33) already states the live behaviour, so the two contradict each other. The comment predates 243d4475c, but that commit's routing made it stale. Still present at 05-semantics:388.

### FUZZ-7 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Fuzz/FuzzCodeGen.cpp:18`, commit `6558ece1c`
- **Quote:** * If the circuit contains unsupported elements (IC, Clock with generate())
   * the generators throw PANDACEPTION — all exceptions are caught.
- **Problem:** Commit 6558ece1c rewrote this header's strategy paragraph to say non-.panda inputs build 'elements of every type the generators take, ICs among them', and its start-up workspace exists to generate IC modules. The next paragraph, left unchanged, still calls IC and Clock unsupported elements that make the generators throw. The harness's own design contradicts that, and so do both generators, which handle ElementType::IC and ElementType::Clock.
- **Evidence:** 02-master-fixes:Tests/Fuzz/FuzzCodeGen.cpp:11-16 (rewritten strategy) vs :18-19. FuzzCodeGen.cpp:75-76 'A workspace with an IC element ... built and generated once'. SystemVerilogCodeGen.cpp:153-232 collectICTypes() builds IC modules; ArduinoCodeGen.cpp:410 `case ElementType::Clock:` and :440 `case ElementType::IC:`.
- **At the tip:** 05-semantics:Tests/Fuzz/FuzzCodeGen.cpp:18 unchanged.
- **Fix:** Drop the stale sentence, or replace it with the cases in which the generators actually throw (e.g. a circuit that does not fit the board's pins) — all of which the harness catches.
- **Verifier:** 02-master-fixes:Tests/Fuzz/FuzzCodeGen.cpp:18-19 is quoted exactly, right after the strategy paragraph 6558ece1c rewrote, which says the harness builds 'ICs among them'. Both generators handle IC and Clock. In ArduinoCodeGen.cpp, IC elements are emitted by the block ending in `continue` (~:690-731), and the 'Element type not supported' throw at :783 is LCOV_EXCL_LINE, with a comment saying it is unreachable for IC, and for Clock as an input-only type. SystemVerilogCodeGen.cpp handles ElementType::IC/Clock at :742-746, :1248-1252 and :1300-1307. The throws the generators can actually raise are: a file that cannot be opened (Arduino :31, SV :39), the Arduino board pin limit (:1092), and a testbench file that cannot be opened (:1304). So the sentence contradicts the code and the harness's own design. Unchanged at 05-semantics:18.
- **Corrected fix:** Replace the sentence with the cases that actually throw: an output file that cannot be opened, or an Arduino circuit needing more I/O pins than the largest board has. The harness catches every exception.

### HIST-3 (confirmed; low; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/FileHandler.cpp:231`, commit `fb52bf8ad`
- **Quote:** generator.setSize(sceneRect.size().toSize());
- **Problem:** fb52bf8ad and 47ca4f7a4 fixed one pattern: a finite extent past int's range converted with QSizeF::toSize() before it is bounded, which is undefined behaviour (in the clone-drag image, the grid and the IC preview). MCP export_image's SVG branch still converts the unbounded circuit extent: sceneRect is circuitBoundingRect() plus padding (c44fea794 changed this function), and a file or an MCP create_element/move_element can put an element at any finite position. CircuitExporter::renderScaledImage scales before toSize(), so it is safe; this line was missed.
- **Evidence:** git grep -n 'toSize()' 01-characterization -- MCP/Server/Handlers/FileHandler.cpp shows the line already on master (FileHandler.cpp:227). git show 02-master-fixes:MCP/Server/Handlers/FileHandler.cpp, lines 219-232: `QRectF sceneRect = scene->circuitBoundingRect(); ... sceneRect.adjust(-padding, ...); ... generator.setSize(sceneRect.size().toSize());` with no bound. CircuitExporter.cpp:57-72 bounds first: `const qreal scale = (std::min)({1.0, kMaxImageDimension / ...})`. Plan §2.17 and ledger P2.62 name only buildDragImage and drawBackground. To settle with a run: under UBSan, load a circuit with an element at x = 1e12 and call export_image with format svg.
- **At the tip:** 05-semantics:MCP/Server/Handlers/FileHandler.cpp:231 is unchanged.
- **Fix:** Bound or scale the size in floating point before toSize(), as renderScaledImage does (the viewBox keeps the scene rect). Add a test exporting an SVG of a circuit spanning past int's range.
- **Verifier:** 02-master-fixes:MCP/Server/Handlers/FileHandler.cpp:231 `generator.setSize(sceneRect.size().toSize());` takes the size of circuitBoundingRect() plus a clamped padding, with no bound. In Qt 6.9.3, QSizeF::toSize() is `QSize(qRound(wd), qRound(ht))`, which is UB past int's range. The ledger quotes that exact UBSan site (qnumeric.h:365) in 47ca4f7a4. The project's floor is Qt 6.9 / 6.8 at both 02-master-fixes and the tip (CMakeLists.txt:37-39). So this is the same pattern fb52bf8ad and 47ca4f7a4 fixed, and P2.62 and §2.17 do not name it. The tip's line 231 is unchanged. Two corrections to the reproduction: (1) toSize() reads the extent, not the position, so one element at x = 1e12 gives a small size; the circuit needs elements spread past ~2^31 apart, e.g. one at 0 and one at 1e12. (2) Qt 6.12's QSizeF::toSize() uses qSaturateRound, which is well defined, so the run has to use Qt < 6.12, e.g. ~/Qt/6.9.3.
- **Corrected fix:** Bound the size in floating point before converting it, e.g. scale it to at most kMaxImageDimension as CircuitExporter::renderScaledImage does, and keep setViewBox(sceneRect) so the drawing still covers the whole scene. Test: an SVG export of a circuit with elements at x = 0 and x = 1e12, under UBSan with Qt 6.9.

### HIST-4 (confirmed; low; bug; at the tip: live)

- **Where:** `App/BeWavedDolphin/BeWavedDolphin.cpp:255`, commit `6ef4310a0`
- **Quote:** if (index.row() < m_inputs.size()) {
              m_inputs.at(index.row())->setSelected(true);
- **Problem:** 6ef4310a0 fixed one place where the waveform treated an input element's index as its row, although rows are one per port (saveToTxt). The selection handler a few lines away still does it. With a two-port rotary sorted before a switch, rows 0-1 are the rotary's ports and row 2 is the switch. Selecting row 1 highlights the switch in the circuit, and selecting the switch's row 2 highlights nothing. m_rows already maps each row to its element; snapshot() at line 438 uses it for exactly this reason.
- **Evidence:** DolphinModelBuilder.cpp:124: `appendRows(result.rows, result.inputs, RowKind::Input, [](const GraphicElementInput *e) { return e->outputSize(); });` adds one row per output port of each input element. BeWavedDolphin.h:264-267: `QVector<DolphinModelBuilder::Row> m_rows;` ("one entry per row: element, port..."). BeWavedDolphin.cpp:436-438: "a row is one PORT, so an element index is not a row index". The 6ef4310a0 diff touches only line 521. git grep shows lines 255-256 are the only remaining m_inputs.at(row) use.
- **At the tip:** 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp:254-255 is unchanged.
- **Fix:** Select m_rows.at(index.row()).element for input rows (kind == RowKind::Input). Add a test with a two-port rotary and a switch, selecting the switch's row.
- **Verifier:** 02-master-fixes:App/BeWavedDolphin/BeWavedDolphin.cpp:253-256 has `if (index.row() < m_inputs.size()) { m_inputs.at(index.row())->setSelected(true); }`. DolphinModelBuilder.cpp builds input rows one per output port (`appendRows(..., [](const GraphicElementInput *e) { return e->outputSize(); })`), with inputs sorted by label. snapshot() (lines 436-438) states that an element index is not a row index. 6ef4310a0 fixed only saveToTxt's split, and its own test uses a two-port InputRotary. With a two-port rotary sorted before a switch, selecting row 1 highlights the switch and selecting row 2 (the switch) highlights nothing. Pre-existing on master, and an instance of the same pattern that the fix missed. No ledger row records it. The tip's 05-semantics:253-256 is unchanged.
- **Corrected fix:** For each selected index whose row < m_rows.size() and whose m_rows.at(row).kind == RowKind::Input, select m_rows.at(row).element. Add a test with a two-port rotary labelled 'A' and a switch labelled 'B': selecting row 2 selects the switch, and selecting row 1 selects the rotary.

### HIST-5 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Serialization/TestSerialization.cpp:1845`, commit `81565d99d`
- **Quote:** // the wires to the inputs it no longer has are dropped, never attached to the freed ports (the use-after-free
      // libFuzzer found as bugB_ic_blob_shrink, whose reproducer's blob no longer decompresses).
- **Problem:** Comments added by 58dd5db2d and 81565d99d tell history and name the finder and the fuzz finding: who found it (libFuzzer), the bugA-bugI IDs, and what the old reproducers did ("whose reproducer now throws before any wire is built", "the load now refuses both", "whose reproducer now stops at its first record's type"). That is what AU.31 removed from the plan's other comments ("no finder, no old code narrated"). These were written after AU.31. Also, 81565d99d left the section header stale: it still says each test reads a fixture that "previously crashed" and that the contract is "load() must throw cleanly or succeed". After that commit, three tests build their stream in code, and each test requires its check's exact message.
- **Evidence:** git log -S"libFuzzer found as bugB" gives 58dd5db2d; git log -S"libFuzzer's bugE" gives 81565d99d. 02-master-fixes:Tests/Unit/Serialization/TestSerialization.cpp lines 1822, 1845, 1917-1919, 1941, 1965-1966 hold these comments. Lines 1813-1816: "Each fixture is a malformed .panda byte stream that previously crashed the deserializer ... the fix: load() must throw cleanly or succeed — never abort." Tests at 1818-1838 and 1938-1948 use currentFormatFile() instead of a fixture and QCOMPARE or startsWith on loadErrorOf().
- **At the tip:** 05-semantics:Tests/Unit/Serialization/TestSerialization.cpp:1849, 1872, 1944, 1968, 1992 still hold the same text.
- **Fix:** Fold into 58dd5db2d and 81565d99d: each comment states the constraint it guards (e.g. "a load that throws deletes its wires before its elements"), without libFuzzer, bug IDs or what the reproducer did. Rewrite the section header to say each test reaches the check its defect needs and requires that check's message.
- **Verifier:** 02-master-fixes:Tests/Unit/Serialization/TestSerialization.cpp lines 1821-1822, 1845, 1917-1919, 1941 and 1965-1966 hold comments that name libFuzzer, bugA/B/E/G/I and what the old reproducers did ('whose reproducer now throws before any wire is built', 'whose reproducer's blob no longer decompresses', 'the load now refuses both'). `git log -S` attributes these to 58dd5db2d (bugB) and 81565d99d (the rest). Those are P2.94 and P2.96, found on 2026-10-28 after AU.31, whose fix ('no finder, no old code narrated') rewrote earlier comments. The header at 1813-1816 ('Each fixture ... previously crashed ... load() must throw cleanly or succeed') dates from 1684293b1 and is stale after 81565d99d: three tests now build their streams in code (testFuzzRegressionCleanupUAF, ICBlobShrink, ElementStreamMapOOM), and each test QCOMPAREs or startsWith-checks one exact error message. The ledger does not record this. The same text is at the tip (05-semantics lines 1838-1849, 1872, 1944-1946, 1968, 1992-1993). Fixture file names such as bugC_*.bin are paths, not comments, and can stay.
- **Corrected fix:** Fold a fix into 58dd5db2d and 81565d99d so each comment states only the constraint it guards. Rewrite the section header to say that each test reaches the check its defect needs and requires that check's message, without 'previously crashed'.

### IC-2 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/Scene.cpp:154`
- **Quote:** m_icRegistry.watchFile(ic->file());
- **Problem:** An IC's file is watched only when the IC is added to a scene (Scene::addItem). extractToFile() turns embedded ICs that are already in the scene into file-backed ones through ic->loadFile() and UpdateBlobCommand, and never adds an item. So the file Extract writes is never watched. A later edit to that file, from another tab of the application or an outside editor, never reaches the instances until the document is reopened. Deleting the file and making it again does not reach them either, although ab73d69a5's directory watch was meant to cover that. Every other file-backed IC reloads on such a change.
- **Evidence:** `git grep -n "watchFile(" 02-master-fixes -- App MCP` lists only Scene.cpp:154 and ICRegistry.cpp:114 (onFileChanged's own re-watch). extractToFile (ICRegistry.cpp:352-389) and UpdateBlobCommand::redo/undo (Commands.cpp:1471-1505, loadData then reconnectConnections) call neither watchFile() nor Scene::addItem for the targets. The same holds on master (`git grep -n "watchFile(" master -- App`), so the gap is older than the branch. ab73d69a5's file-watcher fix did not cover it, and no ledger row records it.
- **At the tip:** At 05-semantics, watchFile is called from Scene.cpp:166-168 (on add) and ICRegistry.cpp:116/204 (onFileChanged). extractToFile (ICRegistry.cpp:421-455) still watches nothing.
- **Fix:** In extractToFile(), call watchFile(filePath) once the reload succeeds (redo of the step leaves the watch in place). Test: extract a blob, rewrite the extracted file with a different circuit, then report the change through the watcher (TestUtils::waitFor). The instances must reload.
- **Verifier:** The quote is exact (02-master-fixes:App/Scene/Scene.cpp:154, inside Scene::addItem's IC branch, `if (!ic->file().isEmpty())`). `git grep -n "watchFile(" 02-master-fixes -- App MCP` gives only Scene.cpp:154 and ICRegistry.cpp:114 (onFileChanged's re-watch). extractToFile (ICRegistry.cpp:352-389) turns scene instances into file-backed ones with ic->loadFile and UpdateBlobCommand. It never adds an item and never calls watchFile, so a newly named extracted file is never watched. Later edits to it, and a delete followed by a recreate (ab73d69a5's directory watch works only for files that are already watched), do not reach the instances until the document is reopened. This is older than the branch: master has the same single watchFile call site. No ledger row records it: P2.104 / §2.32 covers only watched files. At 05-semantics, watchFile is called from Scene.cpp:166/168 and ICRegistry.cpp:116/204, and extractToFile (421-455) still watches nothing. Strictly this is pre-existing, not introduced by the branch, but ab73d69a5's fix does not cover this path.
- **Corrected fix:** Once the reload in extractToFile() succeeds, call watchFile(filePath), and at the tip also watchFile on each target's nestedFiles(), as onFileChanged does. Apply it together with IC-1's fix so the cache holds the written bytes. Test: extract a blob, rewrite the file with a different circuit, wait for the watcher report (TestUtils::waitFor), and check that the instances reload.

### IC-3 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:299`
- **Quote:** (void)selfContainedBlob(blobName, fileBytes);
      auto ic = std::make_unique<IC>();
      ic->loadFromBlob(fileBytes, contextDir);
- **Problem:** createEmbeddedIC() loads the new IC from the raw fileBytes against the caller's contextDir. The blob it registers, through RegisterBlobCommand -> registerBlob -> selfContainedBlob, resolves the file's file-backed dependencies against m_scene->contextDir() (makeBlobSelfContained, lines 462 and 470). A dependency missing from the scene's directory only logs "dependency ... not found ... skipping" (line 472).

  MCP's instantiate_ic with inline:true takes absolute IC paths (ICHandler.cpp:144-163, `icDirectory = QFileInfo(fullPath).absolutePath()`). For a file outside the scene's directory that nests a file-backed IC, the placed instance loads correctly from icDirectory, while the registered blob silently lacks the dependency. Any later load from the registry then cannot resolve the nested file: a reopen after save, or an IC::load whose blob bytes differ from m_loadedBlobSnapshot (= raw fileBytes). b3f2b382e's comment says the pre-check covers "the blob made self-contained, as registering it does, and the IC loaded from it". The IC is not loaded from that blob, so the pre-check cannot catch this mismatch. The mismatch was already on master; b3f2b382e only kept it.
- **Evidence:** ICRegistry.cpp:295-311 (createEmbeddedIC), 207-217 (registerBlob/selfContainedBlob), 460-488 (fileBackedICs resolved with `QDir(contextDir)` where `contextDir = m_scene->contextDir()`, missing files skipped with a warning). ICLoader.cpp:342 shows deserializeAndLoad's sub-context using the caller's contextDir. IC.cpp:168-174: blobUnchanged requires `m_loadedBlobSnapshot == blobBytes`, and the snapshot is the raw fileBytes while the registry holds the rewritten self-contained bytes, so the next IC::load reloads from the registry blob. A run would confirm the throw: instantiate_ic inline with an absolute path in another directory whose circuit nests a file-backed IC, then a label edit or a save and reopen.
- **At the tip:** 05-semantics:App/Scene/ICRegistry.cpp:364-380 is identical, and makeBlobSelfContained still uses m_scene->contextDir() (lines 531/539).
- **Fix:** Pass contextDir through to selfContainedBlob()/RegisterBlobCommand so the registered blob resolves dependencies where the instance did. Load the IC from the self-contained bytes (the value selfContainedBlob returns, not discarded), so the instance and the registry agree. Correct the comment. Test: an inline instantiate of a file nesting a file-backed IC, from a directory other than the scene's. The registered blob must embed the dependency, and a reload from the registry must succeed.
- **Verifier:** The quote is exact (02-master-fixes:App/Scene/ICRegistry.cpp:299-301). The instance is loaded from the raw fileBytes against the caller's contextDir. The blob registered by RegisterBlobCommand::redo -> registerBlob -> selfContainedBlob resolves the file's "fileBackedICs" against m_scene->contextDir() (lines 460-472), and a missing dependency only logs a warning and is skipped. MCP's handleInstantiateIC (ICHandler.cpp:144-202) accepts absolute paths and passes icDirectory = QFileInfo(fullPath).absolutePath(). A nested file-backed IC is saved by bare file name (IC::save -> ExternalFilePath::forWriting returns QFileInfo(path).fileName() for PortableFile). So when the file lives outside the scene's directory, the instance resolves its nested file against icDirectory while the registered blob silently lacks it. Worse, if the scene's directory holds a different file with the same name, that file is silently embedded instead.

  IC::loadFromBlob sets m_loadedBlobSnapshot to the raw bytes (IC.cpp:249). The registry holds the re-serialized bytes, because metadata.remove("fileBackedICs") sets modified. So IC::load's blobUnchanged check (IC.cpp:168-169) fails on the next reload and reloads from the registry blob against the scene's directory. The ledger's P2.76 row covers only the open macro, not this. b3f2b382e's comment "the IC loaded from it" is inaccurate: the IC is loaded from fileBytes, not from the self-contained blob. This is pre-existing on master and reachable only through MCP's inline instantiate_ic, so the severity is low.

  What a later reload does is not settled statically: at 02 the nested load likely throws, while at the tip some contexts carry fallBackOnFailedFiles. Exact run: instantiate_ic inline:true with an absolute path to a file in another directory that nests a file-backed IC, then a label edit via the element editor, or a save and reopen. At 05-semantics, createEmbeddedIC (ICRegistry.cpp:364-380) is identical and makeBlobSelfContained still uses m_scene->contextDir() (lines 531/539).
- **Corrected fix:** Give selfContainedBlob()/makeBlobSelfContained() a contextDir parameter. Have createEmbeddedIC compute `const QByteArray contained = selfContainedBlob(blobName, fileBytes, contextDir)`, load the IC from `contained`, and register `contained` with a RegisterBlobCommand that stores it as is (setBlob, not registerBlob, which would re-resolve against the scene's directory). The instance, its m_loadedBlobSnapshot and the registry then hold the same bytes. Correct the comment. Test: an inline instantiate, from a directory other than the scene's, of a file nesting a file-backed IC. The registered blob must embed the dependency, and a reload from the registry (label edit through UpdateCommand, or a save and reopen) must succeed.

### MCP-3 (confirmed; low; bug; at the tip: live)

- **Where:** `MCP/Client/protocol/commands.py:332`, commit `06f095ff0`
- **Quote:** x: Annotated[float, Field(description="New X coordinate")]
          y: Annotated[float, Field(description="New Y coordinate")]
- **Problem:** 06f095ff0 removed the ±2^31 bounds from the move_element and instantiate_ic positions because the server takes any finite number. It did not keep the finiteness check: pydantic floats accept NaN and ±inf by default. Before, ge/le refused both (NaN fails every comparison). Now the client passes move_element(x=nan) or instantiate_ic(x=inf). json.dumps writes these as `NaN`/`Infinity`, which is not JSON, so the server answers a ParseError with id null instead of the client refusing the command. create_element at line 52 kept its `validate_coordinates` math.isfinite check; Move (332-333) and InstantiateIc (285-286) have none. The same gap exists for set_element_properties rotation (line 348, unbounded float) and frequency (gt=0 still accepts inf).
- **Evidence:** 02-master-fixes:MCP/Client/protocol/commands.py:52-73: CreateElementCommand has `@field_validator("x", "y") ... if not math.isfinite(v): raise ValueError`. Lines 285-286 and 332-333 have no validator. mcp_infrastructure.py:364: `request_json = json.dumps(request) + "\n"` (allow_nan defaults to True). The jsonschema check accepts NaN as a number. Server MCPProcessor::processCommand answers parse errors with `QJsonValue()` as the id.
- **At the tip:** 05-semantics commands.py:285-286 and 332-333 are unchanged; the only isfinite check is still create_element's.
- **Fix:** Use `Annotated[float, Field(allow_inf_nan=False, ...)]` (or the shared finiteness validator) for every position in the move_element, instantiate_ic and ElementSpec models and for rotation, as the server requires. Add a parameter-validation test that NaN and inf are refused before sending.
- **Verifier:** 06f095ff0's diff replaces `Field(ge=-2147483648, le=2147483647, ...)` with an unbounded `Field(description=...)` for x and y in CreateElement, InstantiateIc and MoveElement. Only CreateElementCommand keeps its `@field_validator("x","y")` math.isfinite check (commands.py:66-72). At 02-master-fixes, InstantiateIc (285-286) and Move (332-333) have no validator, and `git grep allow_inf_nan` finds nothing in MCP/Client. Pydantic v2 floats accept NaN and inf by default, and the bounds that used to reject them are gone. The schema has `"x": {"type": "number"}` with no bounds, so jsonschema accepts them. mcp_infrastructure.py:364 calls `json.dumps(request)`, which emits NaN/Infinity. The server's MCPProcessor.cpp:305-309 answers QJsonParseError with `QJsonValue()` as the id. One correction: the rotation (float on master) and frequency (master `ge=0` already accepted inf) gaps predate the commit. Only move_element's and instantiate_ic's NaN/inf acceptance is a regression from 06f095ff0. At the tip, commands.py:285-286 and 332-333 are unchanged, and the only isfinite check is still line 71.

### MCP-4 (confirmed; low; bug; at the tip: live)

- **Where:** `MCP/Client/protocol/helpers.py:61`, commit `06f095ff0`
- **Quote:** MCPCommandTypes = (
      NewCircuitCommand
      | CloseCircuitCommand
- **Problem:** 06f095ff0 made COMMAND_MODELS the single map the client parses by, and added each new model to both the map and the MCPCommandTypes union. But ListConnectionsCommand is in the map ("list_connections") and not in the union, and `parse_mcp_command` is `@beartype` with return type MCPCommandTypes. So parsing list_connections raises BeartypeCallHintReturnViolation, which is not a ValueError. validate_command_pydantic catches only (ValidationError, ValueError), so the exception reaches send_command's `except Exception: pass` ("Validation system error - continue"). Every list_connections request therefore skips both the client's pydantic and its JSON-schema validation. The new test compares only COMMAND_MODELS with the schema, so it cannot see the gap. The gap already existed on master.
- **Evidence:** Comparing the union with the map in /tmp/claude-1000/s/255042384893/scratchpad/fixes-review/MCP/helpers.py: the union has 42 members, the map 43; missing from the union = {'ListConnectionsCommand'}. helpers.py:154-162: `@beartype def parse_mcp_command(...) -> MCPCommandTypes: ... return cast(MCPCommandTypes, model_class(**data))`. mcp_schema_validator.py:212 `except (ValidationError, ValueError)`. mcp_infrastructure.py send_command: `except Exception: # Validation system error - continue with basic validation\n pass`. Probe with beartype 0.22.9: a @beartype function annotated `-> A | B` returning C raises BeartypeCallHintReturnViolation, isinstance ValueError False.
- **At the tip:** 05-semantics helpers.py names ListConnectionsCommand only in the import (39) and the map (118), not in the union. This was already the case on master (8f59a74aa).
- **Fix:** Add ListConnectionsCommand to MCPCommandTypes, or annotate parse_mcp_command's return as MCPCommand so it does not depend on a second hand-kept list. Add an assertion to test_command_models_match_schema that each map value is a member of the union (typing.get_args(MCPCommandTypes)).
- **Verifier:** I parsed 02-master-fixes:MCP/Client/protocol/helpers.py: MCPCommandTypes has 42 members and COMMAND_MODELS has 43. The only one missing from the union is ListConnectionsCommand, which subclasses MCPCommand directly (commands.py:172), not any member of the union. parse_mcp_command is `@beartype` with `-> MCPCommandTypes`, and typing.cast does nothing at run time. A local probe with beartype 0.22.9 raises BeartypeCallHintReturnViolation, whose MRO is BeartypeCallHintViolation, BeartypeHintViolation, BeartypeException, Exception: not a ValueError. validate_command_pydantic catches only (ValidationError, ValueError) (mcp_schema_validator.py:212). The exception therefore leaves comprehensive_command_validation before it returns the JSON-schema result too, and send_command's `except Exception: pass` (mcp_infrastructure.py:360-362) sends the request unvalidated. The gap is pre-existing: on master, helpers.py lists ListConnectionsCommand only at the import (33) and the map (109). 06f095ff0 made the map the single source and added other models to the union without catching it. At the tip, helpers.py names it only at lines 39 and 118. The ledger has no entry.

### SCENE-PLACE-2 (confirmed; low; bug; at the tip: fixed-later)

- **Where:** `App/Scene/GraphicsView.cpp:185`, commit `058b227cb`
- **Quote:** horizontalScrollBar()->setValue(horizontalScrollBar()->value() + qRound(drift.x()));
- **Problem:** In a right-to-left layout the horizontal correction goes the wrong way. QGraphicsView maps a right-to-left horizontal scroll bar inversely (scrollX = min + max - value), so adding drift.x moves the view left instead of right, and the pinned point ends 2x drift away from the cursor.

  master's centerOn() went through the view's own right-to-left-aware mapping. The app ships ar/fa/he translations, which switch the layout direction (QT_LAYOUT_DIRECTION).
- **Evidence:** git ls-tree 02-master-fixes App/Resources/Translations/ lists wpanda_ar.ts, wpanda_fa.ts and wpanda_he.ts.

  Qt's QGraphicsViewPrivate::updateScroll() uses scrollX += hbar->minimum() + hbar->maximum() - hbar->value() when isRightToLeft().

  The fix at tip adds `const int direction = isRightToLeft() ? -1 : 1; ... setValue(value() + (direction * qRound(drift.x())))` (05-semantics GraphicsView.cpp:233-234). Its test testZoomKeepsItsPivotPastTheSceneRect has a Qt::RightToLeft row; no test at 02-master-fixes sets a layout direction.
- **At the tip:** 3d66e2c28 ("in either layout direction") negates the horizontal step for right-to-left layouts.
- **Fix:** Negate the horizontal scroll step when isRightToLeft(), and add a right-to-left row to the wheel test.
- **Verifier:** The quote is exact (GraphicsView.cpp:185). In Qt 6.9.3, QGraphicsViewPrivate::updateScroll() (qgraphicsview.cpp:565-577) computes scrollX += hbar->minimum() + hbar->maximum() - hbar->value() when isRightToLeft(). A larger hbar value therefore moves the view the other way, and adding +drift.x pushes the pinned point a further drift away (2x drift total).

  The drift is not zero in practice. centerView pivots on lastMouseMoveScenePoint, which goes stale after a scroll, and the clamp of SCENE-PLACE-1 adds more. master's centerOn() was direction-aware. ar/fa/he .ts catalogs ship at 02-master-fixes. No test at 02-master-fixes sets a layout direction (git grep RightToLeft/setLayoutDirection finds nothing in TestGraphicsView.cpp). 3d66e2c28 adds `direction = isRightToLeft() ? -1 : 1` and a Qt::RightToLeft row in testZoomKeepsItsPivotPastTheSceneRect.
- **Corrected fix:** Negate the horizontal step when isRightToLeft() and add a right-to-left row to the test, as 3d66e2c28 does.

### SCENE-PLACE-5 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/PropertyShortcutHandler.cpp:236`, commit `267a6cc65`
- **Quote:** // MorphCommand replaces the element in-place; re-select via position because
          // the old pointer is now invalid after the command's redo()
          auto *item = m_scene->itemAt(elmPosition);
          if (item) {
              item->setSelected(true);
          }
- **Problem:** After the morph shortcut, the morphed element is re-selected by itemAt() at its old top-left corner. Since 0b8dce8fa, itemAt() returns the topmost item at a point. Since 267a6cc65, the morph's replacement (added with the old id) is restacked below every element with a larger id.

  So where a later-added element covers the morphed one's top-left corner (or comes within 4 px of it), the shortcut selects that other element, not the morphed one. A second press of the shortcut then morphs the wrong element.

  0b8dce8fa's message lists "the morph's re-selection" among what the topmost hit fixes; 267a6cc65 re-breaks it for any morphed element with a smaller id than its overlapper. The same code is in prevElement() (line 264).
- **Evidence:** Commands.cpp:1095-1099 (replaceElements: removeItem(oldElm); updateItemId(newElm, oldId); m_scene->addItem(newElm)).

  Scene.cpp:153 `restack(item, iwid->id(), kind);` and :176-183, which call stackBefore() on the next-larger-id element.

  Scene.cpp:577 `items(pos, Qt::IntersectsItemShape, Qt::DescendingOrder)`, so the topmost element comes first.

  Example: an And A (id 1) at (16,16) and an And B (id 2) at (0,0), so B is drawn over A's top-left corner. Select A by clicking its exposed lower-right part, press the next-element shortcut: A' (id 1) is restacked below B, and itemAt((16,16)) returns B.

  Run to settle: TestPropertyShortcutHandler with that layout, calling nextElement() and checking selectedElements() == {the element now holding id 1}.
- **At the tip:** 05-semantics App/Scene/PropertyShortcutHandler.cpp:258-263 and :288-291 still re-select via itemAt(elmPosition); Scene::restack() is still in addItem (Scene.cpp:153).
- **Fix:** Re-select by identity: record element->id() before pushing the MorphCommand and select m_scene->itemById(id) afterwards. Do this in both nextElement() and prevElement().
- **Verifier:** The quote is exact (PropertyShortcutHandler.cpp:234-239 in nextElement; the same code is in prevElement around line 262). The path is traced as follows:
  - MorphCommand::replaceElements (Commands.cpp:1095-1099) removes the old element, calls updateItemId(newElm, oldId) and addItem(newElm).
  - Scene::addItem calls restack(item, id, kind) (Scene.cpp:140), which calls stackBefore() on the next-larger-id element of the same kind (Scene.cpp:166-173).
  - Scene::itemAt (Scene.cpp:574-600) takes items(pos, IntersectsItemShape, DescendingOrder), so the topmost element comes first.
  - Nothing in replaceElements selects the new element.

  So when a larger-id element covers the morphed element's scenePos(), the topmost-first loop returns that other element, and it is the one that gets selected. The ledger's P2.32 row says "the morph's re-selection follow[s]" the topmost fix. 267a6cc65 re-breaks that, and the ledger has no row for it. The code is unchanged at 05-semantics (PropertyShortcutHandler.cpp:260, 288; Scene.cpp:153 restack). A run of the proposed TestPropertyShortcutHandler case would show it, but the code path alone is unambiguous.
- **Corrected fix:** Re-select by identity: record element->id() before pushing the MorphCommand and select m_scene->itemById(id) (as a GraphicElement) afterwards, in both nextElement() and prevElement(). Add a test with a larger-id element overlapping the morphed one's origin.

### SCENE-UNDO-4 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/Scene.cpp:1473`, commit `13e1e6244`
- **Quote:** recordOperation(triggered, [&inputs] {
              for (auto *input : std::as_const(inputs)) {
                  input->setOn();
              }
          });
      }

      QGraphicsScene::keyPressEvent(event);
- **Problem:** Scene::keyPressEvent() fires element triggers before forwarding the key to the scene's focus item, with no check for a focused text field. Typing a label in the inline label editor (a QGraphicsProxyWidget QLineEdit in the scene) toggles every switch and steps every rotary whose trigger matches the typed letter. This predates the branch (master's loop did the same), but 13e1e6244 now pushes an undo command for each such stray keystroke, interleaved with the label edit.
- **Evidence:** GraphicsView::keyPressEvent (02-master-fixes:App/Scene/GraphicsView.cpp:125-143) forwards to QGraphicsView::keyPressEvent, which sends the key to the scene. Scene::keyPressEvent (Scene.cpp:1454-1481) runs the trigger loop and recordOperation before `QGraphicsScene::keyPressEvent(event)` hands the key to the focused proxy. InlineLabelEditor::start() calls `lineEdit->setFocus()` on a widget added with m_scene->addWidget(). Master 8f59a74aa:App/Scene/Scene.cpp keyPressEvent has the same unconditional loop. Run to confirm: an InputSwitch with trigger A and an And whose inline editor is open; send QKeyEvent(KeyPress, Qt::Key_A) to the scene; the switch toggles and undoStack()->count() rises.
- **At the tip:** 05-semantics Scene::keyPressEvent calls operateTriggered(event, Operation::Press) with no focus check
- **Fix:** Skip triggers (and nudgeSelection) when the scene's focusItem() is a widget taking text input (focusItem() && focusItem()->isWidget()), or while the inline label editor is active. Add the test above.
- **Verifier:** The quote is exact (02-master-fixes Scene.cpp:1446-1481). The trigger loop and recordOperation run before `QGraphicsScene::keyPressEvent(event)` hands the key to the scene's focus item. With the inline editor open, the keyboard focus widget is the view. GraphicsView::keyPressEvent (GraphicsView.cpp:125-143) calls QGraphicsView::keyPressEvent, which sends the event to the scene and so reaches Scene::keyPressEvent. A QLineEdit accepting ShortcutOverride does not stop that KeyPress. Every letter typed in the label editor that matches a trigger therefore toggles a switch or steps a rotary. Since 13e1e6244 each such keystroke also pushes an UpdateCommand. Master 8f59a74aa Scene.cpp:1249-1273 had the same unconditional loop (without the command), and InlineLabelEditor exists on master, so the reviewer is right that it predates the branch and the branch makes it worse. The same root also lets nudgeSelection() move the selected element on an arrow key typed into the editor. The ledger has no row for it. It is live at 05-semantics: Scene::keyPressEvent and keyReleaseEvent call operateTriggered() with no focus check, and git grep finds no focusItem use in App/Scene.
- **Corrected fix:** In Scene::keyPressEvent and keyReleaseEvent, when focusItem() is a widget (the inline editor's proxy), skip the trigger operations and nudgeSelection() and let QGraphicsScene deliver the key. GraphicsView's spacebar pan wants the same check. Test: an InputSwitch with trigger A and an And whose inline editor holds focus. Send Key_A to the scene: the switch does not toggle and undoStack()->count() is unchanged.

### SCENE-UNDO-5 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Unit/MCP/TestFileHandler.cpp:103`, commit `e0aeea743`
- **Quote:** QVERIFY(handler.handleCommand("save_circuit", {{"filename", path}}, 1).contains("result"));

      // The file loads as it is, and the answer names each channel it gives more than one Tx
      const QJsonObject response = handler.handleCommand("load_circuit", {{"filename", path}}, 1);
- **Problem:** testHandleLoadCircuitNamesDuplicateTxLabels saves the current tab to `path` and then load_circuit's the same path. save_circuit makes that tab's file the path, so WorkspaceManager::loadPandaFile() finds the tab already open, switches to it and returns without loading. The answer's duplicate_tx_labels comes from the in-memory scene the test built, not from a file load. The test's comment ('The file loads as it is') does not hold, and a load that lost or altered the Tx nodes would still pass.
- **Evidence:** 02-master-fixes:App/UI/WorkspaceManager.cpp:291-296 `if (workspace->fileInfo() == newFileInfo) { m_tab->setCurrentIndex(i); return; }`. WorkspaceManager::save → WorkSpace::save (Workspace.cpp:401) `setCurrentFile(fileName_);` sets m_fileInfo = QFileInfo(path). FileHandler::handleLoadCircuit then reads `currentScene()->duplicateTxLabels(scene->items())`, which is the tab the test populated with AddItemsCommand.
- **At the tip:** 05-semantics TestFileHandler.cpp has the same save-then-load of one path in one MainWindow
- **Fix:** Save the circuit from a separate WorkSpace (as TestWorkspaceManager::saveTxNodes does), or load into a fresh MainWindow, so load_circuit really reads the file. Check that the loaded tab is a new one.
- **Verifier:** Verified on 02-master-fixes. The test is at Tests/Unit/MCP/TestFileHandler.cpp:87-111 (save at line 102, load at 105, a few lines off from the reported 103). It saves the current tab to `path` and then load_circuit's the same path. FileHandler::handleSaveCircuit runs MainWindow::save, which calls WorkspaceManager::save, which calls WorkSpace::save. That ends with setCurrentFile(fileName_) (Workspace.cpp:405), so m_fileInfo = QFileInfo(path). handleLoadCircuit calls MainWindow::loadPandaFile, which goes straight to WorkspaceManager::loadPandaFile. There `if (workspace->fileInfo() == newFileInfo) { m_tab->setCurrentIndex(i); return; }` (WorkspaceManager.cpp:291-296) returns before any load. The duplicate_tx_labels in the answer therefore come from the in-memory scene the test built with AddItemsCommand. The test does still fail without the handler's report, so it is not wholly vacuous. But its comment 'The file loads as it is' is false, and nothing in it tests a load. The same pattern is live at 05-semantics (TestFileHandler.cpp:99-107, and loadPandaFile:287-297 has the same early return).
- **Corrected fix:** Write the circuit from a separate WorkSpace (as TestWorkspaceManager does), or save from one MainWindow and load_circuit in a fresh one, so the load really reads the file. Assert that the load opened a new tab, for example by tab count or that currentTab() changed.

### SCENE-UNDO-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_02_master_fixes.md:456`, commit `13e1e6244`
- **Quote:** (through the view's transform), each standing for its element. A double-click is not recorded: every input has a
  label, so a double-click opens the label's editor and changes nothing saved;
- **Problem:** Plan §3.6 and 13e1e6244's commit message both say a double-click is not recorded, and the commit's 'Tests:' list omits the double-click test. The code in that same commit wraps Scene::mouseDoubleClickEvent() in recordOperation() and adds testADoubleClickOnAnotherSwitchIsOneUndoableCommand. The ledger's P2.14 row records the later fold ('A double-click on an element other than the one that last held the mouse ... is recorded too'), but the plan and commit message were not updated to match.
- **Evidence:** 02-master-fixes:App/Scene/Scene.cpp:1604-1610 `// Qt gives a double-click on an element other than the one that last held the mouse to it as a press ... what that press does is one undoable change too` / `recordOperation(pressTargets(event), [this, event] { QGraphicsScene::mouseDoubleClickEvent(event); });`. `git show 13e1e6244` message: 'A double-click is not recorded: every input has a label, so a double-click opens its editor.' The ledger row P2.14 (LEDGER_02_master_fixes.md:37) describes the fold.
- **At the tip:** 05-semantics:.claude/PLAN_02_master_fixes.md:456 still says 'A double-click is not recorded'
- **Fix:** Reword §3.6 and the commit message: a double-click on an element other than the one that last held the mouse is a press and is recorded, and one on that element edits its label and records nothing. Add the double-click test to the commit's Tests list.
- **Verifier:** 02-master-fixes:.claude/PLAN_02_master_fixes.md:456-457 says 'A double-click is not recorded: every input has a label, so a double-click opens the label's editor and changes nothing saved'. The message of 13e1e6244 says 'A double-click is not recorded: every input has a label, so a double-click opens its editor.', and its Tests: list has no double-click test. Yet `git show 13e1e6244` contains `recordOperation(pressTargets(event), [this, event] { QGraphicsScene::mouseDoubleClickEvent(event); });` and adds testADoubleClickOnAnotherSwitchIsOneUndoableCommand, which is in the same commit after the fold. The ledger's P2.14 row records the fold, but the plan's §3.6 and the commit message contradict the code. 05-semantics:.claude/PLAN_02_master_fixes.md:456 still has the sentence. Only one later commit touches the plan, and it does not change this text.
- **Corrected fix:** Reword §3.6 and the commit message: a double-click on an element other than the one that last held the mouse is a press and is recorded as one command, and one on that element opens its label editor and records nothing. Add testADoubleClickOnAnotherSwitchIsOneUndoableCommand to the commit's Tests list and §3.6's tests.

### SCENE-UNDO-7 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Wiring/Port.cpp:200`, commit `b877b691f`
- **Quote:** // simulation pulls an input from its driver only while running. It takes the default when its wire goes
      // (updateConnections()).
- **Problem:** The comment 3e37b3bd4 added says a connected input takes its default through updateConnections() when its wire goes. After b877b691f, detaching a wire no longer calls updateConnections(): detachConnection() calls revalidateStatus(), the function that applies the default. The comment names the wrong path.
- **Evidence:** 02-master-fixes:App/Wiring/Port.cpp detachConnection() ends with `revalidateStatus();`, and revalidateStatus() holds `if (m_connections.empty() && isInput()) { setStatus(defaultValue()); return; }`. updateConnections() is now only the moved-port path.
- **At the tip:** 05-semantics App/Wiring/Port.cpp:219-220 still says '(updateConnections())'
- **Fix:** Say the default comes from revalidateStatus(), which detachConnection() runs when the wire goes.
- **Verifier:** 02-master-fixes Port.cpp:198-200 says 'It takes the default when its wire goes (updateConnections())'. Since b877b691f (diff verified), detachConnection() ends with revalidateStatus(), not updateConnections(), and revalidateStatus() holds `if (m_connections.empty() && isInput()) { setStatus(defaultValue()); return; }`. updateConnections() still calls revalidateStatus(), but only on the moved-port path (itemChange). So the comment names the wrong function for wire removal. The Port.h doc ('takes the default when the wire goes') is fine. 05-semantics Port.cpp:218-220 has the same text.
- **Corrected fix:** Say the input takes its default from revalidateStatus(), which detachConnection() runs when the wire goes.

### SCENE-UNDO-8 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/Commands.cpp:69`, commit `8fee08df8`
- **Quote:** // not n squared. Each is sized for the items up front: a large block reallocated as it grows is a fresh one to
      // fault in on every call, which on macOS costs more than the list's walk
- **Problem:** The comment and the commit/ledger (P2.60: 'Each is now sized for the items up front') say every set and list in loadList() is sized up front. `connections` is never reserved. `listed` is reserved for items.size() but receives the elements plus every wire found through their ports, so it outgrows its block whenever the items are elements whose wires were not passed in. That is the reallocation the comment says the sizing avoids.
- **Evidence:** 02-master-fixes:App/Scene/Commands.cpp:90 `QList<QGraphicsItem *> connections;` (no reserve). Lines 72-73 `QSet<QGraphicsItem *> listed; listed.reserve(items.size());`, then inserts both elements and connections (lines 79-118).
- **At the tip:** 05-semantics loadList has the same comment and the unreserved `connections`
- **Fix:** Either reserve `connections`, and size `listed` for the elements plus their wires, or reword the comment to say which containers are sized.
- **Verifier:** 02-master-fixes App/Scene/Commands.cpp:66-118. The comment 'Each is sized for the items up front' and the message of 8fee08df8 ('Each set and list is sized for the items up front') both cover every container, but `QList<QGraphicsItem *> connections;` (line ~90) is never reserved. `listed` is reserved to items.size() but receives the elements plus every wire reached through their ports, so it outgrows that size whenever the items are elements whose wires were not passed in. `elements` (reserved to items.size()) also grows at `elements.append(connections)`. That is the reallocation the commit says the sizing avoids. This is a doc and accuracy defect; the code's behaviour is correct. 05-semantics Commands.cpp:71-92 is unchanged: the same comment and an unreserved `connections`.
- **Corrected fix:** Either reserve `connections`, and size `listed` and `elements` for the elements plus their wires (count them in a first pass), or reword the comment and the record to name which containers are sized and say they can still grow when the wires come from the ports.

### SCENE-UNDO-9 (confirmed; low; design; at the tip: live)

- **Where:** `App/Scene/Scene.cpp:666`, commit `13e1e6244`
- **Quote:** QDataStream stream(&data, QIODevice::WriteOnly);
          element.save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
  ...
      Serialization::writePandaHeader(oldStream);
  ...
          oldStream.writeRawData(before.at(i).constData(), static_cast<int>(before.at(i).size()));
- **Problem:** recordOperation() writes each element's 'before' snapshot on a QDataStream left at the build's default version (Qt_6_x). It then splices those bytes after a panda header, which sets Qt_5_12, and UpdateCommand::undo() reads them back as Qt_5_12. The command's new data, written by UpdateCommand's constructor, and every other snapshot (InlineLabelEditor, MCP, the old InputSwitch code) write the element after writePandaHeader at Qt_5_12. Today's element maps (QPointF, double, QString, bool, quint64, QKeySequence) stream the same at both versions, so nothing reads wrongly now. But undo depends on that coincidence: any element field whose stream form differs by version would restore corrupted on undo of a click or trigger key.
- **Evidence:** 02-master-fixes:App/IO/Serialization.cpp:325-327 writePandaHeader sets `stream.setVersion(QDataStream::Qt_5_12)`, and readPandaHeader (:380-382) the same. Scene.cpp:663-668 the snapshot lambda never sets a version. Qt 6.9.3 QVariant::load maps type ids by s.version(), so the stream version matters to the format. GraphicElementSerializer::save writes `stream << map` (QMap<QString,QVariant>).
- **At the tip:** 05-semantics Scene::recordOperation (Scene.cpp:733) has the same unversioned snapshot lambda
- **Fix:** Call stream.setVersion(QDataStream::Qt_5_12) in the snapshot lambda, or write the header first and strip it, so the old and new data share one stream version.
- **Verifier:** The quote is exact (02-master-fixes Scene.cpp:663-668 and 683-690). The snapshot lambda's QDataStream never calls setVersion, so it writes at Qt's default version (Qt 6.x). writePandaHeader and readPandaHeader both set Qt_5_12 (Serialization.cpp:327, 382), and UpdateCommand::loadData reads oldData at Qt_5_12. One correction: the claim that today's maps 'stream the same at both versions' is not exact. Every snapshot writes 'trigger' as a QVariant<QKeySequence> (GraphicElementSerializer.cpp:125-126; not slim for InMemorySnapshot). Qt 6.9.3 QVariant::save (qvariant.cpp:1303-1322) writes QKeySequence's type id as 0x100b at Qt 6 but remaps it to the Qt 5 id (75) below Qt_6_0. So the spliced bytes already differ from what a Qt_5_12 writer produces. They still decode, only because QVariant::load at Qt_5_12 (qvariant.cpp:1242-1250) remaps only ids in Qt 5's GUI range 64-87, the user type and the size policy, and leaves 4107 as QKeySequence. The data elements carry today (QPointF, double, QString, bool, quint64, QKeySequence) therefore restore correctly, but only by that coincidence. A field whose own stream format changed with the version, such as a QFont, would come back corrupted on the undo of a click or trigger key. Every other snapshot writer (InlineLabelEditor, UpdateCommand's constructor, MCP) writes after writePandaHeader at Qt_5_12. The unversioned snapshot lambda is still live in 05-semantics Scene::recordOperation (Scene.cpp:733-740).
- **Corrected fix:** Call stream.setVersion(QDataStream::Qt_5_12) in the snapshot lambda, or better, have a Serialization helper set it so every snapshot writer uses one stream version. Old and new data then share the version the reader assumes.

### SERIAL-3 (confirmed; low; doc; at the tip: live)

- **Where:** `App/IO/Serialization.cpp:678`, commit `26d835cad`
- **Quote:** // scene or an IC. A snapshot's wires always attach, so an undo's count of the items it restores still holds
- **Problem:** The comment's claim, and the commit message's 'a file's load', are false for clipboard snapshots, and the fix changes a behaviour it does not name or test. Copy, cut, duplicate and clone-drag serialize m_scene->selectedItems(), and a wire is selectable on its own. So a copy of element A plus the selected wire A→B, with B unselected, holds a wire whose B port is in no portMap on paste (Scene::deserializationContext starts with an empty map). ConnectionSerializer::load returns without attaching it. On master, AddItemsCommand then added an invisible port-less wire to the scene, saved with the circuit. After 26d835cad the paste drops it. That is an improvement, but the comment says such snapshots do not exist, and no test pins the paste path. Ledger P2.95's 'no snapshot of undo, paste, drop ... gave any' comes from the suite, which has no such selection.
- **Evidence:** 02-master-fixes:App/Wiring/Connection.cpp:24 `setFlag(QGraphicsItem::ItemIsSelectable);`. App/Scene/ClipboardManager.cpp:45 `serializeItems(m_scene->selectedItems(), stream);`; readItems builds the context from Scene::deserializationContext (Scene.cpp:233-238, which leaves portMap empty) and deserializes. ClipboardManager::addItems pushes AddItemsCommand(items). ConnectionSerializer::load: `if (!context.portMap.contains(id1) || !context.portMap.contains(id2)) { return; }`. Serialization.cpp:677-682 drops the unattached wire.
- **At the tip:** 05-semantics:App/IO/Serialization.cpp:708-709 carries the same comment.
- **Fix:** Reword the comment: an undo's snapshot always holds its wires' ports (loadList records the far elements in otherIds), while a file or a clipboard may hold a wire whose port is absent, and that wire is dropped. Add a test: copy an element with a selected wire to an unselected element, paste, and assert there is no wire without ports (it fails on master).
- **Verifier:** The quote is exact (02-master-fixes:App/IO/Serialization.cpp:677-682). A wire is selectable on its own (Connection.cpp:24 `setFlag(QGraphicsItem::ItemIsSelectable)`), and ClipboardManager::copy/duplicate pass m_scene->selectedItems() to serializeItems. That function calls Serialization::serialize with purpose InMemorySnapshot, and serialize (Serialization.cpp:571-576) writes every selected Connection with no filter on whether both ends are selected. readItems starts from an empty portMap (ClipboardManager.cpp:325-328; Scene::deserializationContext at Scene.cpp:233-238 adds nothing to it). ConnectionSerializer::load returns early when either id is missing (ConnectionSerializer.cpp:70-72). So a clipboard snapshot can hold a wire that does not attach, which contradicts 'A snapshot's wires always attach'. Before 26d835cad, AddItemsCommand added that port-less wire to the scene. Now it is dropped. That is an improvement, but neither the commit nor P2.95 names it, and no test covers paste. P2.95 claims only that the suite's snapshots gave no such wire. The ledger has no row for the paste case. At the tip, the comment is unchanged at 05-semantics:App/IO/Serialization.cpp:708-709.
- **Corrected fix:** As proposed. Reword the comment: an undo's snapshot always holds its wires' ports, because the far elements are saved with it, so its item count holds; a file or a clipboard selection may hold a wire whose other end it lacks, and that wire is dropped. Add a test: copy an element plus a selected wire to an unselected element, paste, and assert the paste adds no wire without ports and no item beyond the element. It fails with the drop removed.

### SERIAL-4 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/ICLoader.cpp:491`, commit `f8484d028`
- **Quote:** // are empty.  In a fuzz-corrupted blob, extra ports may have connections that
  // were not re-routed; drainConnections() in the port destructor would free
- **Problem:** Since f8484d028, a blob whose input element has an input port, or whose output element has an output port, is refused by validatePortCounts() before the IC is built. Those are the only unrouted boundary ports. 81565d99d's README and ledger P2.96 say so explicitly: 'the boundary wires its fix detaches cannot arise from a load'. The comment still says a corrupted blob can reach this loop. The loop is now unreachable from any load, and it would leave a half-attached wire in m_internalConnections, which 26d835cad's rule says never happens. The comment states a live constraint that the code no longer allows.
- **Evidence:** 02-master-fixes:App/Element/ICLoader.cpp:489-503. Boundary constraints read from each element's ElementInfo: InputButton, InputSwitch, InputRotary and Clock have no input ports (maxInputSize unset, so 0); Led, Display7/14/16, Buzzer and AudioBox have no output ports. GraphicElementSerializer::validatePortCounts (GraphicElementSerializer.cpp:513-532) runs in every element load. ICLoader reaches boundary elements only through Serialization::deserialize (ICLoader.cpp:179, 346, 420). Tests/Fuzz/README.md at 02-master-fixes records bugE as retired: 'the load now refuses as above its type's maximum before the IC is built'.
- **At the tip:** 05-semantics:App/Element/ICLoader.cpp:636 has the same comment.
- **Fix:** Restate the comment as the invariant: a boundary element's unrouted ports never hold wires, because the load refuses such counts. Then either keep the loop as a defensive guard that says so, or replace it with an assertion.
- **Verifier:** The quote is exact (02-master-fixes:App/Element/ICLoader.cpp:489-495). loadBoundaryElement re-routes only an input element's output ports and an output element's input ports. The detach loop touches the others: input ports of ElementGroup::Input types and output ports of ElementGroup::Output types. Every Input-group type (InputButton, InputSwitch, InputRotary, Clock) sets no maxInputSize (default 0, ElementInfo.h:26). Every Output-group type (Led, Display7/14/16, Buzzer, AudioBox) sets no maxOutputSize (default 0, ElementInfo.h:28). GraphicElementSerializer::load calls validatePortCounts (:227) after both the old and the new format loaders and before any wire is read, so such ports never exist after a load. ICLoader gets its elements only from deserialize. P2.96 and Tests/Fuzz/README.md (bugE) say so explicitly ('cannot arise from a load'), yet the comment still says a fuzz-corrupted blob reaches the loop. The comment is master's (master ICLoader.cpp:425); f8484d028 made it stale and 81565d99d recognised that without updating it. Its other claim, that the loop would leave a half-attached wire, is hypothetical, since the loop is unreachable. At the tip, the same comment is at 05-semantics:App/Element/ICLoader.cpp:636, and the refusal still exists (ElementSerializer.cpp:654/661).
- **Corrected fix:** Restate the comment as the invariant: a boundary element's unrouted ports hold no wires, because the load refuses any input element with an input port and any output element with an output port. Then keep the loop as a stated defensive guard, or replace it with Q_ASSERT that those connection lists are empty.

### SIM-CODEGEN-3 (confirmed; low; bug; at the tip: live)

- **Where:** `App/CodeGen/SystemVerilogCodeGen.cpp:460`, commit `8a19cb37b`
- **Quote:** m_txInputPorts = Scene::wirelessTxInputPorts(m_elements);
- **Problem:** Commit 8a19cb37b and ledger row P2.30 say that both generators now take "the first Tx on its channel, the one the simulation takes" ("the same first-Tx rule as the simulation's buildTxMap()"). The rule is the same, but the order it walks is not:
  - The generators walk m_elements, which is Scene::elements(): topological priority, with ties in QGraphicsScene::items() stacking order.
  - The simulation walks its elements sorted by (Y, X) position.

  With two Tx nodes on one channel, which a load or a paste can still bring in (P2.88 only reports them), the exported code can follow a different Tx than the simulation does.
- **Evidence:** Code read at 02-master-fixes:
  - ExportController.cpp:41 and :71 call `auto elements = tab->scene()->elements();`.
  - Scene.cpp:385-425: Scene::elements() returns sortByTopology(items(rect)) with a stable_sort on priority.
  - Simulation.cpp:448-457: initialize() stable-sorts the items by (Y, then X).
  - Simulation.cpp:594-605: buildTxMap() keeps the first Tx in that order.

  Example: TxA at (0,100) is driven by switch A, TxB at (0,0) by switch B, and both are named "CH". Both Tx nodes are sinks with priority 1, so the generators' choice depends on stacking order, while the simulation always picks TxB, which has the smaller Y.
- **At the tip:** 05-semantics buildTxMap is still first-wins over the (Y,X) order (Simulation.cpp:607-618), and the codegen map still comes from m_elements.
- **Fix:** Give the simulation and the generators one Tx-selection function over one defined order: for example, a shared helper that sorts the candidates by the simulation's (Y, X) rule, or by id. Otherwise, change the commit's and the ledger's claim. Add a test with two Tx nodes on one channel whose stacking order and position order disagree.
- **Verifier:** The quote at SystemVerilogCodeGen.cpp:460 is exact. Both exporters receive `tab->scene()->elements()` (ExportController.cpp, `auto elements = tab->scene()->elements();`). That is sortByTopology(unsortedElements()) (Scene.cpp:358-361, 401-426): QGraphicsScene::items() order, stable-sorted by priority only. Scene::wirelessTxInputPorts keeps the first Tx in that order. The simulation stable-sorts simulationItems() by (Y, X) (Simulation.cpp:448-457) before buildTxMap keeps its first Tx (594-605). Two Tx nodes on one channel can still exist: P2.88 only reports them on load or paste. Tx nodes typically tie on priority, so the order the generators use comes from stacking, not position, and the claim in 8a19cb37b and P2.30 ("the one the simulation takes", "the same first-Tx rule as the simulation's buildTxMap()") does not hold for duplicates. The order mismatch also existed on master for unwired Rx; what is new is the claim. The ledger does not record it. Tip: 05-semantics buildTxMap (Simulation.cpp:607-618) is still first-wins over the (Y, X) order, and the codegen map still comes from m_elements.
- **Corrected fix:** Give the simulation and Scene::wirelessTxInputPorts one selection over one defined order. For example, a shared helper that picks a channel's first Tx by the simulation's (Y, then X) rule, used by buildTxMap and by both generators. Alternatively, until plan 8 makes the exporters refuse duplicate channels, correct the commit's and P2.30's wording. Test: two Tx nodes on one channel whose stacking order and position order disagree, checking that both exports follow the Tx the simulation picks.

### SIM-CODEGEN-4 (confirmed; low; bug; at the tip: live)

- **Where:** `App/BeWavedDolphin/BeWavedDolphin.cpp:255`, commit `6ef4310a0`
- **Quote:** if (index.row() < m_inputs.size()) {
              m_inputs.at(index.row())->setSelected(true);
- **Problem:** 6ef4310a0 fixed saveToTxt(), which used the number of input elements where the table has one row per input port. The same pattern remains in on_tableView_selectionChanged(), which indexes m_inputs, a list of elements, by the table row. With an input that has several ports (a rotary), selecting a row selects the wrong element in the circuit editor, or none. That selection then drives the main window's actions, such as Delete. The fix enumerated an instance, not the pattern (PLAN_rules), although inputRow() and snapshot() in the same file already document "a row is one PORT, so an element index is not a row index".
- **Evidence:** Code read at 02-master-fixes:
  - BeWavedDolphin.cpp:243-260 (selectionChanged) indexes m_inputs by index.row().
  - BeWavedDolphin.cpp:416-420 (inputRow): "Indexes m_rows, not m_inputs: a multi-port input occupies one row PER PORT, so an element index is not a row index."
  - WaveformSimulator.cpp:132-140 shows that m_rows descriptors carry `.kind` and `.element`.

  Example: a 2-port rotary followed by a switch gives rows 0 and 1 for the rotary and row 2 for the switch, while m_inputs = [rotary, switch]. Selecting row 1 selects the switch. Selecting row 2 selects nothing (2 < 2 is false).
- **At the tip:** 05-semantics BeWavedDolphin.cpp:253-256 is unchanged.
- **Fix:** Walk m_rows: for each selected index, take `m_rows.at(row)` when its kind is RowKind::Input and select its element. Add a test with a rotary of two ports and a switch, select each row, and check which element is selected in the scene.
- **Verifier:** The quote at BeWavedDolphin.cpp:255-256 is exact. m_inputs comes from DolphinModelBuilder::collect's `result.inputs`, one entry per input element (DolphinModelBuilder.cpp:81). The rows are built with one row per output port (`appendRows(..., [](const GraphicElementInput *e) { return e->outputSize(); })`, :124). So on_tableView_selectionChanged (243-261) indexes an element list by a port row. inputRow() in the same file (416-428) states the rule this breaks: "a multi-port input occupies one row PER PORT, so an element index is not a row index". P2.3 (6ef4310a0) fixed only saveToTxt, and the ledger has no row for the selection handler. With a 2-port rotary followed by a switch, row 1 selects the switch and row 2 selects nothing. Tip: 05-semantics BeWavedDolphin.cpp:254-255 is unchanged.
- **Corrected fix:** Walk m_rows: for each selected index with row < m_rows.size() and m_rows.at(row).kind == RowKind::Input, select m_rows.at(row).element. Test: a 2-port rotary and a switch. Select each row and check which scene element is selected: rows 0 and 1 give the rotary, row 2 the switch.

### DOCS-6 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_02_master_fixes.md:1033`
- **Quote:** - **Plan 4** keeps the IC's tooltip and the embed and extract on every selected IC, fixes the three defects of §8
    that change the format, and adds the saved pin order with snapping on load. In the loader, registry and preview it
    rewrites, it keeps §2's fixes there: an IC's preview scaled before it is rounded (§2.20), rendered only when shown
    (§2.21, §2.24), an IC's load taking its ports' keys from the record the load keeps (§2.22), and an embedded IC that
    fails to load leaving no undo macro open (§2.23).
- **Problem:** AU.10 made §13 and each rewriting plan's 'Depends on' name the §2 fixes in code that plan rewrites. The later fixes §2.26-§2.34 (P2.92-P2.106) were never added. P2.104 (§2.32, ICRegistry's file watch) and P2.106 (§2.34, RegisterBlobCommand) are in plan 4's registry and IC controller. P2.105 (§2.33) is in BeWavedDolphin, which plan 7 builds on. P2.95 (§2.29) is in the serializer that plan 3/4 move. §2.32 itself says plan 4 keeps the reload's undo, yet it sits under '§2. In code no plan rewrites'. Plan 4's 'Depends on' still stops at '§2.20 to §2.24', and plan 7's names only the text export.
- **Evidence:** git show 02-master-fixes:.claude/PLAN_04_ics_and_format.md lines 8-14: '...its §2.20 to §2.24...'. PLAN_07 lines 12-16 name 'BeWavedDolphin's text export' only. A search of plans 3, 4, 7, 9 at 05-semantics for '§2.2[6-9]|§2.3[0-4]|P2.10[0-6]' finds no match. Commits: ab73d69a5 touches App/Scene/ICRegistry.cpp, 9462a490a App/Scene/Commands.cpp, f79df06ab App/BeWavedDolphin/*. PLAN_02:381 says 'the undo of a reload (P4.5) and its reopen (P4.6) stay in plan 4'.
- **At the tip:** At 05-semantics plans 3, 4, 7 and 9 still do not name §2.26-§2.34.
- **Fix:** Extend §13 and the 'Depends on' lines of plans 4 (§2.32, §2.34), 7 (§2.33) and 3/4 (§2.29) with the fixes each keeps, as AU.10 did.
- **Verifier:** The text is as quoted. §13 (plan lines 1025-1049) stops at §2.20 to §2.24 for plan 4. Plan 4's 'Depends on' parenthesis lists only §4.1, §4.2 and §2.20 to §2.24. Plan 7's names only 'BeWavedDolphin's text export with its rows by port'. At 05-semantics, no plan among 3, 4, 7, 9 and 9a cites §2.26 to §2.34 or P2.100 to P2.106, except plan 3's mention of P2.92. The finding is overstated in two ways. (1) Plan 4's line does say 'plan 2's fixes in the loader, registry, preview and IC controller, which this plan keeps', so §2.32 and §2.34 are covered in general terms, just not enumerated. (2) Plans 3 and 4 have landed by the tip, and plan 4's own ledger at 05-semantics records these fixes (LEDGER_04 line 91 'The file-watch defects D1 to D4 are fixed on plan 2 (P2.104)'; lines 102-103 name P2.105 and P2.106). So the risk is moot for plans 3 and 4. The remaining gap is plan 2's §13, plus the plans not yet run that take this code: plan 7 (BeWavedDolphin's sweeps, P2.105's fill) and plan 9 (the editor). The claim that §2.32 under '§2. In code no plan rewrites' contradicts itself is weak: §2.19 to §2.25 sit there too and AU.10 accepted that.
- **Corrected fix:** Extend plan 2's §13 with the later §2 fixes each later plan keeps (§2.32 and §2.34 for plan 4, §2.33 for plan 7, §2.29 for the serializer's owner). Add §2.33 to plan 7's 'Depends on'. Plans 3 and 4 have landed and their ledgers already record P2.104 to P2.106, so their headers need at most a note.

### ELEMENT-1 (partly; medium; bug; at the tip: live)

- **Where:** `App/Element/ElementOrientation.cpp:106`, commit `eb5100786`
- **Quote:** /// transform for a rotatable element, the ports for a non-rotatable one. Rotation needs nothing, as it turns about
      /// the item's transform origin, which the appearance moves with the centre.
- **Problem:** When a new picture of another size moves the centre of a rotated, unflipped element, its ports move in the scene but their wires are never re-routed. setPixmap() and setRenderPixmap() move the origin with setTransformOriginPoint(pixmapCenter()) and then call recentreOrientation(). For a rotatable element with no flip, recentre() calls setFlipMatrix(), which calls setTransform(QTransform()) on an unchanged identity matrix, which Qt drops, so no ItemTransformHasChanged is sent. Qt's setTransformOriginPoint sends only ItemTransformOriginPointHasChanged, which GraphicElement::itemChange ignores. The ports are children whose pos() does not change, and they lack ItemSendsScenePositionChanges, so Port::itemChange is not told either. A flipped element is correct only because its flip matrix changes and that notice refreshes the wires. eb5100786 states that rotation needs nothing, but rotation needs its wires refreshed.
- **Evidence:** - 02-master-fixes:App/Element/ElementAppearance.cpp:319-320 runs `m_owner->setTransformOriginPoint(pixmapCenter()); m_owner->recentreOrientation();`.
  - 02-master-fixes:App/Element/GraphicElement.cpp:353 refreshes wires only on `(change == ItemPositionHasChanged) || (change == ItemRotationHasChanged) || (change == ItemTransformHasChanged)`.
  - `git grep ItemTransformOriginPointHasChanged 02-master-fixes -- App` returns nothing.
  - Qt 6.9.3 qgraphicsitem.cpp:4197-4225: setTransformOriginPoint sends only ItemTransformOriginPointHasChanged. qgraphicsitem.cpp:4477: `if (d_ptr->transformData->transform == newTransform) return;`.
  - Port.cpp:19-23 sets only ItemSendsGeometryChanges, and its comment says an element's moves reach the wires through GraphicElement::itemChange.
  - Scenario: an And gate with wires, rotated 90 degrees, given a 96x48 picture in the property editor (ElementEditor::applyAppearance calls setAppearance and then UpdateCommand, whose redo reloads the same angle, a no-op in Qt). The origin moves from (32,32) to (48,24), so every port moves by (I-R)*(16,-8) = (8,-24) px in the scene and its wires stay where they were.
  - The same happens to a rotated Mux or Demux whose port count changes: updatePortsProperties re-routes the wires at the old origin, then setRenderPixmap moves the origin.
  - TestElementAppearance::testPictureOfAnotherSizeKeepsPortsWhateverTheOrder compares port positions only, with no scene or wires, so it cannot catch this.
  - Run to confirm: a test in a WorkSpace that connects an And to a Led, calls setRotation(90) then setAppearance(false, wide.png) with Application::renderingEnabled on, and compares the wire's end point with the port's scenePos().
- **At the tip:** 05-semantics:App/Element/Element.cpp:315-316 (pictureReplaced) still calls setTransformOriginPoint(m_body.centre) then recentreOrientation(). Element::itemChange still reacts only to Position, Rotation and Transform changes, and ElementOrientation::recentre() (ElementOrientation.cpp:105-119) is unchanged.
- **Fix:** Refresh every port's wires whenever the transform origin moves: handle ItemTransformOriginPointHasChanged in GraphicElement::itemChange alongside the other three geometry changes. Add a test with wires on a rotated, unflipped element given a picture of another size, and with a rotated Mux whose port count changes.
- **Verifier:** The defect is real, but the finding overstates it in two ways. First, eb5100786 did not cause it: master already called setTransformOriginPoint(pixmapCenter()) in setPixmap and setRenderPixmap (master:App/Element/ElementAppearance.cpp:316 and :351) with no wire refresh. Second, the quoted comment is at App/Element/ElementOrientation.h:68, not ElementOrientation.cpp:106. That comment is about where the ports end up, which it gets right; it says nothing about wires. The trace holds at 02-master-fixes. The Qt 6.9.3 source (Src/qtbase/src/widgets/graphicsview/qgraphicsitem.cpp:4197-4225) shows that setTransformOriginPoint sends only ItemTransformOriginPointChange and ItemTransformOriginPointHasChanged. GraphicElement::itemChange (GraphicElement.cpp:353) handles only Position, Rotation and Transform changes. For a rotatable element that is not flipped, recentre() calls setFlipMatrix(), which calls setTransform(QTransform()) on an identity matrix that is already set, and Qt returns early. Port::itemChange (Port.cpp:143) reacts only to the port's own position or transform, and since P2.58 ports no longer carry ItemSendsScenePositionChanges. Nothing else refreshes the wires. ElementEditor::applyAppearance calls setAppearance and then pushes an UpdateCommand. Its redo's load re-sets the same port positions, the same angle and the identity transform, and Qt drops all three. Port::updateConnections is called only from GraphicElement.cpp:356 and Port.cpp:144. For a Mux, updatePortsProperties first moves the ports (re-routing their wires about the old origin), then generatePixmap() calls setRenderPixmap, which moves the origin. ChangePortSizeCommand::redo does not refresh wires afterwards. A wire that stays where it was after a rotated element is given a picture of another size is therefore real. The ledger has no row for it (no hit for 'transform origin' or 're-route' beyond P2.40 and P2.58). It is a defect on master that the branch left alone, not a regression or a wrong claim in eb5100786. Only a run can settle it: the WorkSpace test with rendering on described in the finding.
- **Corrected fix:** In GraphicElement::itemChange (Element::itemChange at the tip, Element.cpp:665), add ItemTransformOriginPointHasChanged to the changes that call updateConnections() on every port. This also covers Mux and Demux, whose origin moves after their ports. Test in a WorkSpace with Application::renderingEnabled on: an And wired to a Led, rotated 90 degrees and then given a 96x48 picture; and a rotated Mux wired to a Led whose input count changes. In both, compare each wire's end with its port's scenePos(). File it as a defect on master that plan 2 missed, not as a fault in eb5100786's comment.

### SCENE-UNDO-2 (partly; medium; bug; at the tip: live)

- **Where:** `App/Wiring/Port.cpp:201`, commit `3e37b3bd4`
- **Quote:** if (isInput() && !m_connections.isEmpty()) {
          return;
      }
      setStatus(defaultStatus);
- **Problem:** The fix covers one instance of the pattern. An in-place reload lays out the element's ports again and sets the default of every port, outputs included. The guard spares only connected inputs, so a reload (UpdateCommand redo/undo, an inline label edit) of a flip-flop, latch, VCC or GND resets its connected Q/~Q (or constant) output to the default. OutputPort::setStatus fans that out through every wire to the downstream input ports, while the element's simulated output is unchanged. With the simulation stopped, nothing pushes the real value back. This is the same shape as the ~Preset defect the commit fixes. The function's documentation, which the commit cites as its rule, says the default is 'the status applied when the port has no connection', which holds for outputs too.
- **Evidence:** 02-master-fixes:App/Element/GraphicElementSerializer.cpp:230 `element.updatePortsProperties();` on every load. App/Element/GraphicElements/DFlipFlop.cpp:69 `outputPort(0)->setDefaultStatus(Status::Inactive);` (also DLatch, SR/JK/T flip-flops, InputVCC, InputGND). Port.cpp OutputPort::setStatus: `for (auto *conn : connections()) { conn->setStatus(status); }`. Connection::setStatus: `if (endPort()) { endPort()->setStatus(status); }`. Port.h:153 doc `Sets the status applied when the port has no connection.` Simulation::pushVisualStatuses() re-pushes outputs only from update(). Run to confirm: in TestCommands, wire Data/Clock/~Preset of a DFlipFlop, assert ~Preset, sim->update() so Q is Active, wire Q to an Led, reload the flip-flop via UpdateCommand (label edit) without a sim update; QCOMPARE(flipFlop->outputPort(0)->status(), Status::Active) and the Led's input status fail.
- **At the tip:** 05-semantics: Port::setDefaultStatus keeps the input-only guard (Port.cpp:215-225); Element.cpp:534 applyAttributes still sets .defaultStatus for Q/~Q (DFlipFlop.cpp:47-48, DLatch, JK, InputVCC/GND)
- **Fix:** Leave any connected port's status alone in setDefaultStatus(), as the documentation states. An unconnected output can take the default, a connected one keeps what the simulation or its wire set. Or, after a reload, re-push each output from element->outputValue(). Add the output case to testUpdateCommandKeepsAWiredPresetOnItsWire.
- **Verifier:** The core claim holds. Port::setDefaultStatus (02-master-fixes Port.cpp:195-204) guards only `isInput() && !m_connections.isEmpty()`. GraphicElementSerializer::load (:230) calls updatePortsProperties() on every in-place reload, and DFlipFlop.cpp:69-70, DLatch, SR latch and SR/JK/T flip-flops all call outputPort(n)->setDefaultStatus(...). OutputPort::setStatus fans the status out through every wire. The reload does not reset the simulated value: load never calls resetSimState(), so element->outputValue() keeps the real Q while the port shows the default. UpdateCommand::refreshRuntimeState only calls setPropertyUpdateRequired(), which neither invalidates the simulation nor re-pushes ports. Two corrections. (1) It is understated: a running simulation does not repair it either. Simulation::update returns early on an idle tick (`if (!sourceChanged && m_atFixedPoint)`), pushing visuals only when m_visualsDirty is set, and nothing in UpdateCommand sets it. So the port stays wrong until some input or clock changes, not only while the simulation is stopped. (2) It is overstated for InputVCC and InputGND: their default equals their constant output, so resetting to the default changes nothing. The proposed fix is also incomplete. Leaving only connected ports alone still resets an unconnected Q/~Q port, and its colour, to the default while the simulated value differs. The ledger has no row for outputs (P2.26 covers inputs only). The same input-only guard is live at 05-semantics Port.cpp:215-225, and applyAttributes still sets defaultStatus on every layout.
- **Corrected fix:** Make an output port's status follow the element's simulated value after a reload, connected or not. One way is to re-push every output from element->outputValue(i) at the end of an in-place load or in UpdateCommand::refreshRuntimeState(), as Simulation::updatePort(OutputPort*) does. Another is to have setDefaultStatus() on an output record the default without overwriting a status the simulation set, applying it only to a fresh port. Test: a DFlipFlop with Q Active, both wired to an Led and unwired. Reload it via UpdateCommand without a sim update, and again with sim->update() on an idle circuit. The Q port, ~Q and the Led's input must keep their simulated values.

### SERIAL-2 (partly; medium; test; at the tip: live)

- **Where:** `Tests/Unit/Serialization/TestSerialization.cpp:1051`, commit `5ffa7cb06`
- **Quote:** QTest::ignoreMessage(QtWarningMsg, "qUncompress: Input data is corrupted");
- **Problem:** testInvalidElementTypeInStream is named for an invalid element type but never reaches the element-type field. It overwrites bytes 20-23, which fall inside the compressed payload, so the load always stops in qUncompress. This is the exact defect 58dd5db2d fixed in five sibling tests ('each load stopped in qUncompress, before the ... field the test names, and passed whatever the loader did with it'), and this test was not enumerated. Instead, 5ffa7cb06 pinned the decompression refusal with an ignoreMessage. That makes the test's own 'if load succeeds despite the corruption' branch (lines 1053-1058) dead: if decompression tolerated the bytes, the missing warning would fail the test. No other test loads a current-format record with an unknown ElementType through deserialize (ElementFactory::buildElement's 'Unknown element type' throw). The same applies to testTruncatedFileRecovery: its comment says 'Truncate to 70% of original size (cuts off mid-element)' (line 1213), but it truncates the compressed bytes and stops in qUncompress (ignoreMessage '(-5)' at line 1218).
- **Evidence:** 02-master-fixes:Tests/Unit/Serialization/TestSerialization.cpp:1037-1041, the test's own comment: "NOT surgical field corruption ... byte offsets 20-23 land inside the compressed blob -- this flips arbitrary compressed bytes, not the element-type field". Line 1051 has the ignoreMessage added by 5ffa7cb06. Serialization::readPayload (App/IO/Serialization.cpp:338-375) decompresses before any record is read. `git grep -n "Unknown element type" 02-master-fixes -- Tests/Unit Tests/Integration` finds only the strings golden. Ledger P2.94 lists the five rewritten tests and not this one.
- **At the tip:** 05-semantics TestSerialization.cpp:1062-1100 still corrupts bytes 20-23 of the compressed blob (now with failOnAnyWarning()), so the element-type field is still never reached. testTruncatedFileRecovery at the tip expects the decompression throw but keeps the '(cuts off mid-element)' comment.
- **Fix:** Rebuild the test with currentFormatFile(): a GraphicElement record whose ElementType is out of range or Unknown, inside a valid compressed payload. Require the 'Unknown element type' message, as 81565d99d does for the fuzz tests, and show it fails with buildElement's check taken out. Correct testTruncatedFileRecovery's comment to say the compressed payload is cut; mid-element truncation is testPayloadEndingInsideAnElement's job.
- **Verifier:** The quote is exact (02-master-fixes TestSerialization.cpp:1051). The test does stop in qUncompress and never reaches the element-type field. But the test and its comment come from master (master TestSerialization.cpp:943-973), and the comment openly says 'NOT surgical field corruption ... flips arbitrary compressed bytes, not the element-type field specifically. Still a legitimate robustness/fuzz-style check'. P2.93 (5ffa7cb06) deliberately pinned the decompression warning it provokes, while P2.94 rewrote only the five tests whose comments claimed to reach a field. So this is a misleading name on a pre-existing test, not a branch-introduced vacuous test, and 'medium' overstates it. The coverage gap is also smaller than claimed. Serialization::deserialize (Serialization.cpp:625-635) passes the read ElementType straight to ElementFactory::buildElement, and TestElementFactory::testBuildElementInvalidType (Tests/Unit/Factory/TestElementFactory.cpp:81-91) already checks that buildElement throws for ElementType::Unknown. Only the stream-level path is untested. testTruncatedFileRecovery's '(cuts off mid-element)' comment (line 1213) is wrong, but it is also master's (master:1128). At the tip, TestSerialization.cpp:1062-1101 is unchanged except that failOnAnyWarning() replaces the ignoreMessage, and the truncation comment is still at :1249.
- **Corrected fix:** Low priority, test and doc. Either rename testInvalidElementTypeInStream to say what it tests (a corrupted compressed payload is refused) and fix testTruncatedFileRecovery's comment to say the compressed payload is cut, or rebuild the first test with the current-format helpers (P2.94's) so that an element record carries an out-of-range or Unknown ElementType inside a valid compressed payload. The rebuilt test should require buildElement's 'Unknown element type' message and fail with that check removed.

### DOCS-8 (partly; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:130`
- **Quote:** - A buzzer's teardown no longer crashes on Qt 6.7.3 and 6.8.3 (P2.6).
- **Problem:** The notes reserve 'For contributors' for 'Changes that nothing outside can see'. Yet P2.6 is an application crash that P2.34 reproduced on Qt 6.8.3, the floor's version ('So the floor needs P2.6's fix'), and a user of a distribution build on 6.8 would see it. Meanwhile P2.5 is listed as a user-facing Files item ('on Qt versions whose save reported success'), though P2.34 shows no Qt at or above the 6.8 floor has that defect. The two placements are swapped.
- **Evidence:** RELEASE_NOTES.md:9-10: 'Changes that nothing outside can see (the fuzzers, the tests, the build) are under "For contributors"'. LEDGER P2.34: 'the failed commit does not show (6.8.3's commit() refuses ...); the buzzer's crash does, SIGSEGV in five TestBuzzer runs of five ... So the floor needs P2.6's fix.' RELEASE_NOTES.md:86 lists P2.5 under Files.
- **Fix:** Move P2.6 to a user-facing section ('closing or deleting a sounding buzzer no longer crashes on Qt 6.8'). Drop P2.5 from the user-facing list, or move it to contributors with the Qt 6.7 note.
- **Verifier:** The P2.6 half is real. RELEASE_NOTES.md lines 8-10 reserve 'For contributors' for 'Changes that nothing outside can see', yet line 130 lists P2.6 there. P2.34 shows the crash on Qt 6.8.3, the floor ('SIGSEGV in five TestBuzzer runs of five ... So the floor needs P2.6's fix'), and its row says 'For the release notes'. Anyone running a build on Qt 6.8.x sees an application crash, so it belongs in a user-facing section. The claim that the placements are swapped is overstated. The P2.5 item is qualified ('on Qt versions whose save reported success') and accurate as written. Per P2.34 no Qt at or above the 6.8 floor has that defect, but master declares Qt 6.2 until the floor plan (P2.D9). Whether any supported Qt still shows it depends on whether the floor ships in the same release as plan 2. Dropping or moving P2.5 is a judgment call, not a defect.
- **Corrected fix:** Move P2.6 to a user-facing section, e.g. under Waveforms or Simulation: 'Closing or deleting a sounding buzzer no longer crashes on Qt 6.7 and 6.8 (P2.6)'. Keep P2.5 as qualified, or note that it affects only Qt below 6.8 if the floor ships in the same release.

### FUZZ-3 (partly; low; test; at the tip: live)

- **Where:** `Tests/Fuzz/coverage-round.sh:53`, commit `4725f0e02`
- **Quote:** SEEDS="${ROOT}/${FUZZ_DIR}/seed-corpus"
  "${SCRIPT_DIR}/build-seed-corpus.sh" "${SEEDS}" > /dev/null
  ...
      cp "${SEEDS}/"* "${CORPUS}/"
- **Problem:** Commit 4725f0e02 says every round 'reseeds its corpus with the repository's circuits as they are now (the seed corpus rebuilt ...)'. But the directory it rebuilds into, build-fuzzer/seed-corpus, is also the writable corpus that run-unattended.sh gives eleven harnesses at once, and merge-corpora.sh rewrites it in place. build-seed-corpus.sh only runs mkdir -p and copies over it; it never empties it. So after any campaign or merge, each round copies into the harness's own corpus (and the clipboard seed pass replays) every input the other harnesses found: FuzzedDataProvider bytes, waveforms, clipboards. Circuits since deleted or moved in the repository also stay, under their old path-hash names. That contradicts the commit's claim, and the CLAUDE.md rule that each harness keeps its own corpus directory.
- **Evidence:** run-unattended.sh:26 `CORPUS="${ROOT}/${BUILD_DIR}/seed-corpus"`, and lines 130-141 launch 11 harnesses with "${CORPUS}" as their only corpus (libFuzzer writes new units into the first corpus directory). merge-corpora.sh:19-20: 'The existing seed corpora are replaced in-place', with HARNESSES mapping 10 harnesses to seed-corpus. build-seed-corpus.sh:27 `mkdir -p "${OUT_DIR}"` and :36 `cp "${src}" "${OUT_DIR}/${hash}-$(basename "${src}")"`: no removal. coverage-round.sh:60 `cp "${SEEDS}/"* "${CORPUS}/"` and :64 `... -runs=0 "${SEEDS}"`.
- **At the tip:** coverage-round.sh, run-unattended.sh and build-seed-corpus.sh are unchanged between 02-master-fixes and 05-semantics.
- **Fix:** Build each round's seeds into a fresh directory that only the round uses (e.g. `SEEDS="${ROUNDS}/../seeds"; rm -rf "${SEEDS}"`, then build-seed-corpus.sh), or make build-seed-corpus.sh empty its output first and give run-unattended.sh one working corpus per harness, so seed-corpus stays the repository's circuits.
- **Verifier:** The facts check out. coverage-round.sh:53-54 rebuilds into build-fuzzer/seed-corpus, and build-seed-corpus.sh:27/36 only runs mkdir -p and copies, so it never empties the directory. run-unattended.sh:26 and :130-141 give eleven harnesses that same directory as their only (writable) corpus. merge-corpora.sh:19-20 and :34-44 replace it in place. coverage-round.sh:60 copies all of it into the harness's round corpus, and :64 replays it for clipboard. It is overstated, though. Pollution by other harnesses' units happens only if run-unattended.sh or merge-corpora.sh has run in the same build directory. That follows from run-unattended's shared corpus, which predates plan 2 (no plan-2 commit touches those scripts), and the extra inputs make rounds slower and noisier, not wrong. The commit's real goal, that a regenerated circuit replaces its stale copy, is met. The part that holds without any condition is that a circuit since deleted or renamed in the repository stays in seed-corpus under its old hash name, so 'the repository's circuits as they are now' is not quite what each round gets. The proper fix is local to coverage-round.sh: build each round's seeds into a directory of its own that is emptied first (e.g. `SEEDS="${ROUNDS}/seeds"; rm -rf "${SEEDS}"`, then build-seed-corpus.sh), and copy and replay from there. Changing run-unattended.sh's shared corpus layout is a separate, older matter. All four scripts are unchanged at 05-semantics.
- **Corrected fix:** In coverage-round.sh, build the seeds into a directory of the round's own that is emptied first (`SEEDS="${ROUNDS}/seeds"; rm -rf "${SEEDS}"; build-seed-corpus.sh "${SEEDS}"`), and copy and replay from it. Leave run-unattended.sh's shared corpus to a separate change.

### IC-4 (partly; low; design; at the tip: live)

- **Where:** `App/Element/ICLoader.cpp:420`
- **Quote:** items = Serialization::deserialize(elementsStream, context);
- **Problem:** Since 869320bc9, the first hover after each load calls IC::preview() -> renderPreview(). That deserializes the IC's whole definition on the GUI thread, loading every nested IC's sub-circuit, and only then does ICRenderer::generatePreviewPixmap() check `elements.size() > ICPreviewPopup::MaxElementCount` (500) and throw the result away. Before, the preview reused the items the load had already parsed, so a hover cost nothing extra. Now an IC with a large definition (one of the level9 CPU fixtures, a register file) stalls the popup for a full re-parse, for a preview that is never drawn. This happens once per instance per load, since each instance keeps its own m_previewRendered flag and every reload clears it. The commit measured only a four-gate IC ("a preview renders in 2 ms").
- **Evidence:** ICLoader.cpp:375-427 (renderPreview parses everything, then calls generatePreviewPixmap). ICRenderer.cpp:117-121 (the element-count check after the parse). ICPreviewPopup.cpp:118 (`const QPixmap &preview = ic->preview();` inside executeShow). ICLoader.cpp:266-267 (each load clears m_previewRendered). The ledger's P2.72 row puts level9_cpu_16bit_risc.panda at 1.9 s to load as an IC in the coverage build. The stall size is not measured; the exact run is in coverage.
- **At the tip:** Changed form: 2b1a19761 caches one preview per definition and directory (ICPreviewCache), so the cost is now once per definition rather than per instance. 05-semantics:App/Element/ICLoader.cpp:493-527 still deserializes everything before ICRenderer::generatePreviewPixmap(items) applies the 500-element limit.
- **Fix:** Count the definition's top-level elements before deserializing it (or have the load record the count), and return no preview above MaxElementCount without parsing. Test: a definition over the limit asks for its preview without deserializing it, for example by asserting on a deserialize counter or a callgrind instruction ratio, not wall time.
- **Verifier:** The mechanism is real. Since 869320bc9, IC::preview() (IC.cpp:252-259) calls ICLoader::renderPreview (ICLoader.cpp:375-427), which fully deserializes the definition, nested ICs included, before ICRenderer::generatePreviewPixmap checks `elements.size() > ICPreviewPopup::MaxElementCount` (ICRenderer.cpp:118). Before 869320bc9, processLoadedItems passed the load's own items to generatePreviewPixmap (the diff's removed lines), so a definition over the limit cost nothing extra. The commit's "a preview renders in 2 ms" was measured only on a four-gate IC. At 02 the cost is per instance per load (processLoadedItems clears m_previewRendered).

  The finding's main example is wrong, though. level9_cpu_16bit_risc does draw a preview: its golden, Tests/Integration/IcPreview/level9_cpu_16bit_risc.txt, starts `preview null=0 ink=1`. For that IC the re-parse is needed, not thrown away. Only definitions with more than 500 top-level elements waste the parse. Among the goldens these are level9_register_file_32x16 and level7_instruction_decoder_8bit (both `preview null=1 ink=0`). So the defect is a hover-time re-parse discarded for those few large definitions. It is a minor performance issue whose size is unmeasured. No ledger row (P2.72/P2.77/AU.19) records it. At 05-semantics, 2b1a19761 caches one preview per definition and directory, but renderPreview (ICLoader.cpp:493-529) still deserializes everything before generatePreviewPixmap applies the limit (ICRenderer.cpp:36), so it is live in changed form.
- **Corrected fix:** Decide that the preview is skipped before re-parsing. At 02, processLoadedItems already holds the load's items, so record there whether the top-level element count exceeds MaxElementCount (or record the count) and have renderPreview return early. At the tip, count the ICDefinition's top-level element records once and skip the deserialize above the limit. Test: a definition over the limit asks for its preview, and a deserialize counter (or a callgrind instruction ratio, not wall time) shows that no deserialization ran. Break it on purpose by removing the early return.

### MCP-1 (partly; low; bug; at the tip: live)

- **Where:** `MCP/Server/Handlers/ElementHandler.cpp:143`, commit `ffec3a38f`
- **Quote:** const bool named = whole("appearance_index") && std::any_of(states.cbegin(), states.cend(), [&params](const auto &state) {
              return state.first == params.value("appearance_index").toInt();
          });
- **Problem:** The new check is meant to refuse an appearance_index that names none of the element's states. But a whole number outside int range passes whole(), and QJsonValue::toInt() then returns its default, 0. Index 0 is a state on every element, so the request is accepted. The handler reads the index the same way (line 568: `params.value("appearance_index").toInt()`), so it sets slot 0's picture and reports appearance_index 0, not the index the client sent. Nothing earlier stops this value: the schema and the client model give appearance_index a minimum of 0 and no maximum.
- **Evidence:** 02-master-fixes:MCP/schema-mcp.json:1674-1678 (`"appearance_index": {"type": "integer", "minimum": 0, ...}`, no maximum); MCP/Client/protocol/commands.py `appearance_index: Annotated[int, Field(ge=0)]`. ElementHandler.cpp:49-51 `whole` = finite and equal to its floor, so 4294967296 passes. Qt 6's QJsonValue::toInt returns defaultValue (0) for an Integer that does not fit an int. GraphicElement::appearanceStates() defaults to {{0, "Default"}}, and Led/Clock/switch overrides all include 0. The tests (testSetElementPropertiesRefusesAnAppearanceIndexOutOfRange) only try 99 and -2. Confirming run: a TestElementHandler case sending {appearance: ":/Components/Output/Led/RedLed.svg", appearance_index: 4294967296} to an Led and expecting a refusal.
- **At the tip:** 05-semantics ElementHandler.cpp:195-196 has the same check, and line 591 still sets `params.value("appearance_index").toInt()`.
- **Fix:** Compare the value as a double before converting: `const double index = params.value("appearance_index").toDouble(); ... state.first == index`. Or refuse values outside [0, INT_MAX] before calling toInt(). Add a maximum to the schema's two appearance_index entries, and a test with 2^32.
- **Verifier:** The core defect is real. At 02-master-fixes, ElementHandler.cpp:49-51 `whole` only checks that the value is finite and equal to its floor, so 4294967296 passes. Qt's own source (/home/torres/Qt/6.9.3/Src/qtbase/src/corelib/serialization/qjsonvalue.cpp:697-716) shows QJsonValue::toInt returns the default 0 for an Integer or Double outside int range. The check at line 144 therefore compares 0 with each state, and line 568 `int appearanceIndex = ... .toInt()` sets slot 0 and reports appearance_index 0. The schema (`"minimum": 0`, no maximum) and the client (`Field(ge=0)`) do not stop it. One claim is overstated: index 0 is not a state on every element. Led::appearanceStates() (Led.cpp:257-280) returns {m_colorIndex, m_colorIndex+1} with m_colorIndex = 2*colorNameToIndex(color), 18.. or 10.. for 2 to 4 inputs. So a red, green, blue or purple single-input LED, or any multi-input LED, refuses the value by accident. Every other element accepts it as index 0: the default {0,Default}, Clock, InputButton, InputSwitch, and the default white 1-input Led (m_colorIndex = 0, Led.h:75). The reviewer's confirming test (a default Led, 2^32) would fail as described. The ledger (P2 row for ffec3a38f, line 43) does not record it. At the tip, ElementHandler.cpp:195-196 and 591 have the same code.
- **Corrected fix:** Range-check before converting. Read `const double index = params.value("appearance_index").toDouble();`, require whole() and index within [0, INT_MAX] (or compare `state.first == index` as doubles), then convert. Add `"maximum": 2147483647` to the schema's two appearance_index entries and `le=2**31-1` to the client field. Test with 4294967296 on a default (white, one-input) Led and on a Switch, expecting a refusal.

### MCP-5 (partly; low; bug; at the tip: live)

- **Where:** `MCP/Client/mcp_client/mcp_infrastructure.py:190`, commit `bda6ffeb0`
- **Quote:** line_bytes = await asyncio.wait_for(self.process.stderr.readline(), timeout=1.0)
- **Problem:** bda6ffeb0 fixed asyncio's 64 KiB line limit for stdout only (read_line in the response reader and the invalid-JSON test). The stderr drain still uses StreamReader.readline(), which raises ValueError on a line over the limit. The drain loop catches only TimeoutError and CancelledError, so the ValueError reaches the outer `except Exception: pass` and the drain task ends silently. From then on nothing reads the server's stderr. Once its pipe buffer fills, the server blocks writing stderr and stops answering on stdout: the deadlock the drain's docstring says it exists to prevent. test_basic_protocol.py:129 also still uses stdout.readline(); it only reads short error responses.
- **Evidence:** 02-master-fixes:MCP/Client/mcp_client/mcp_infrastructure.py:174-208: the docstring says "Without actively draining this pipe, the buffer can fill up (~64KB), causing the process to block when writing to stderr". The loop: `except asyncio.TimeoutError: continue / except asyncio.CancelledError: break` inside `try: ... except Exception: pass`. `git grep -n 'readline()' 02-master-fixes -- MCP/Client` lists this line and test_basic_protocol.py:129 next to read_line. The commit says read_line is used only by "the response reader and the invalid-JSON test".
- **At the tip:** 05-semantics mcp_infrastructure.py:190 still calls stderr.readline().
- **Fix:** Read stderr with read_line(self.process.stderr), or catch ValueError/LimitOverrunError inside the loop and continue. Use read_line in test_error_handling as well.
- **Verifier:** The mechanism is real. At 02-master-fixes, mcp_infrastructure.py:190 still calls `self.process.stderr.readline()`. CPython's StreamReader.readline turns LimitOverrunError into ValueError. The inner handlers catch only TimeoutError and CancelledError (200-205), so a stderr line over 64 KiB ends the drain task through the outer `except Exception: pass` (207-209), and stderr is never read again. test_basic_protocol.py:129 also still uses stdout.readline() for short error responses. It is overstated in two ways. (1) It is a pre-existing gap the commit left unswept, not something bda6ffeb0 introduced: master's line 169 had the same call, and the commit message scopes read_line to "the response reader and the invalid-JSON test". (2) Nothing found writes such a line. `git grep qWarning|qDebug|qInfo|qCritical|std::cerr` in MCP/Server finds only short fixed messages (MCPProcessor.cpp:79,142,253; MCPValidator.cpp:301), and no App qWarning dumps byte arrays or JSON. The deadlock needs a >64 KiB stderr line followed by another ~64 KiB of stderr, so it is a latent robustness gap rather than a reachable failure today. The proposed fix (read stderr with read_line, or catch ValueError in the loop and continue) is right.

### MCP-6 (partly; low; design; at the tip: live)

- **Where:** `MCP/Server/Core/MCPProcessor.cpp:262`, commit `3f767df9f`
- **Quote:** m_pendingLines.append(lines);
- **Problem:** Before this commit, onStdinReadable handled each chunk's lines as it read them. A client that kept writing without reading responses was held back: the server blocked writing responses to stdout, stopped reading stdin, and the client's writes blocked. Now the drain loop reads all available stdin into m_pendingLines and only one line is handled per pass of the event loop. The queue has no limit and the notifier stays enabled, so whatever a client writes is buffered in server memory before any response is written. The header treats stdin as untrusted and caps a single line at kMaxStdinLineBytes, but the queue of lines is now unbounded. The commit message does not mention this behaviour change. (The Windows reader already posted one event per line without a limit.)
- **Evidence:** 02-master-fixes:MCP/Server/Core/MCPProcessor.cpp:203-211: `for (;;) { read(...); if (bytesRead > 0) { enqueueLines(extractStdinLines(m_stdinBuffer, chunk)); continue; // drain whatever else is buffered`. Lines 260-283: enqueueLines appends with no limit; processNextLine takes one line per queued call. MCPProcessor.h comments on extractStdinLines: "stdin is not a trusted channel in --mcp/--mcp-gui mode ... clears buffer instead of growing it without bound".
- **At the tip:** 05-semantics MCPProcessor.cpp:260-269 is unchanged.
- **Fix:** Keep the backpressure: when m_pendingLines passes a small limit (a few hundred lines or a byte budget), disable m_stdinNotifier in enqueueLines. Re-enable it in processNextLine once the queue drains below the limit. Do the same on Windows by having the reader wait.
- **Verifier:** The change is real and unnamed. Before 3f767df9f, onStdinReadable processed each 4 KiB chunk's lines synchronously, so a blocking response write stalled stdin reading. Now each activation drains stdin until EAGAIN into m_pendingLines (MCPProcessor.cpp:203-211, 260-269) with no limit, and only one line is processed per pass. The notifier stays enabled. Neither the commit message nor the ledger row P2.90 (line 117) mentions losing that backpressure. The finding's "whatever a client writes is buffered in server memory before any response is written" is overstated. One response is still written per pass: sendResponse (lines 387-393) uses a blocking QTextStream write and flush on stdout, and only stdin is set O_NONBLOCK (lines 164-168). Once a non-reading client lets about 64 KiB of responses fill the stdout pipe, the write blocks the event loop and reading stops. So the queue is bounded by what the client writes in the window before that, not by a server limit. It can still be very large in that window, and Windows (one queued signal per line) already had it on master. The proposed fix (disable m_stdinNotifier above a queue limit, re-enable it in processNextLine) is proportionate. At the tip, MCPProcessor.cpp:262 still appends without a limit.

### MCP-7 (partly; low; test; at the tip: live)

- **Where:** `MCP/Client/tests/test_basic_protocol.py:216`, commit `bda6ffeb0`
- **Quote:** if len(json.dumps(result)) <= 64 * 1024:
              self.report_failure("Long response: the listing is not longer than 64 KiB, so it tests nothing")
- **Problem:** This guard is meant to prove that the response line passed asyncio's 64 KiB limit. But it measures Python's re-serialization with the default separators (', ' and ': '), not the compact line the server sends (QJsonDocument::Compact). That overstates the size by about 16%. With 700 gates there is enough margin. But between about 480 and 519 gates the wire line is under 64 KiB while the guard still passes, so the test would no longer exercise read_line, and a later edit to the count or the element fields could make it vacuous without the guard noticing.
- **Evidence:** Estimate using the And row the golden shows (`{"element_id":1,"height":64,"input_size":2,"label":"","output_size":1,"rotation":0,"type":"And","width":76,"x":..,"y":..}`): n=700: compact line with envelope 88,662 bytes vs json.dumps(result) 102,626; n=480: 60,598 (under 65,536) vs 70,162 (guard passes). Server side: MCPProcessor::sendResponse uses `doc.toJson(QJsonDocument::Compact)`.
- **At the tip:** 05-semantics test_basic_protocol.py:216 is unchanged.
- **Fix:** Measure the compact form: `len(json.dumps(result, separators=(",", ":"))) <= 64 * 1024`. Better, make read_line report how many limit-sized chunks it joined, and assert that the long response took more than one.
- **Verifier:** The quote is exact (02-master-fixes:MCP/Client/tests/test_basic_protocol.py:216). The guard measures `json.dumps(result)` with Python's default ', ' and ': ' separators and without the JSON-RPC envelope, while the server sends `doc.toJson(QJsonDocument::Compact)` (MCPProcessor.cpp:390). I reproduced the reviewer's estimate with the fields handleListElements emits for an And: n=700 gives a wire line of 88,662 bytes against a guard measure of 102,626; n=480 gives 60,598 against 70,162; n=519 gives 65,574. The guard therefore overstates by about 16% and would pass at about 480-519 gates while the wire line is under 64 KiB. It is overstated as a defect: the test as committed (700 gates) does exceed the limit by about 24 KB, so it is not vacuous today. The imprecision only matters if a later edit lowers the count or trims the element fields. The ledger has no entry. At the tip, line 216 is unchanged.
- **Corrected fix:** Measure the wire form: `len(json.dumps({"jsonrpc": "2.0", "id": ..., "result": result}, separators=(",", ":")))`, or simply `json.dumps(result, separators=(",", ":"))` for a lower bound, then compare that against 64 * 1024. A sturdier guard is for read_line to report the number of LimitOverrunError chunks it joined, with the test asserting at least one.

### SCENE-PLACE-3 (partly; low; test; at the tip: live)

- **Where:** `Tests/Unit/Scene/TestGraphicsView.cpp:376`, commit `058b227cb`
- **Quote:** QVERIFY2(sceneRect.adjusted(-2, -2, 2, 2).contains(visible),
- **Problem:** testWheelNearSceneEdgeKeepsViewInsideSceneRect compares the view against its local `sceneRect` (-400,-200 1200x1000). The scene stops using that rect at the first resetZoom(): the WorkSpace's zoomChanged→resizeScene replaces it with a quantized visible+100 rect on every resetZoom and every wheel zoom.

  So the test never runs against the tight rect it describes and never exercises the scroll-bar clamp. It passes on the fix only because a cursor-pinned zoom from a viewport centred in that rect stays inside it.

  testWheelKeepsCursorPoint has the same flaw: its setSceneRect(QRectF(-1e5, -1e5, 2e5, 2e5)) (line 297, "With room to scroll") is discarded the same way. Neither test can catch SCENE-PLACE-1.
- **Evidence:** Workspace.cpp:72 `connect(&m_view, &GraphicsView::zoomChanged, &m_scene, &Scene::resizeScene);`; GraphicsView.cpp resetZoom() emits zoomChanged.

  The ledger's P2.31 row records master's failure as "the visible area at -512.5 against a rect from -400". The scroll bars clamp to the scene's own rect, so a visible area at -512.5 means the scene rect then started at or below -512 (a 256-quantized resizeScene rect), not at the test's -400.
- **At the tip:** The test is unchanged at 05-semantics (TestGraphicsView.cpp:353-383). There, zoomToLevel() grows the scene rect, which contradicts the test's "lets the view scroll only so far" even more. 3d66e2c28 added a separate test, testZoomKeepsItsPivotPastTheSceneRect.
- **Fix:** Compare against workspace.scene()->sceneRect() read after the wheel, or use a plain Scene/view without the resizeScene connection when the clamp is the subject. Otherwise rename and recomment both tests to say what they actually check.
- **Verifier:** The defect is real. Both tests build a WorkSpace (TestGraphicsView.cpp:295, 359), whose zoomChanged is connected to resizeScene (Workspace.cpp:72). Each loop iteration starts with resetZoom(), which emits zoomChanged, so the scene rect becomes quantizeOutward(visible+100): about (-512,-512,1024,1024) for the 800x600 view. That replaces both the -1e5 rect and the local (-400,-200,1200,1000) before any wheel.

  The ledger's own failure text on master ("the visible area at -512.5 against a rect from -400") fits this. -512.5 lies within the test's 2-unit slack of the real -512 rect, so master failed only against the stale local rect. A correctly pinned zoom from the centred start stays inside the local rect at all four corners (worked through: the zoom-out at (20,20) gives visible x from -205; at (780,580) it gives x from -395 and y from -145). So neither test exercises the clamp or can catch SCENE-PLACE-1. The test is unchanged at 05-semantics (TestGraphicsView.cpp:353-383).

  The first proposed fix is wrong. Comparing against workspace.scene()->sceneRect() read after the wheel is vacuous, because Qt clamps the scroll bars to the scene's own rect, so the visible area is always inside it unless the rect is narrower than the viewport.
- **Corrected fix:** Do not compare the view against the live scene rect, since that check is vacuous. Either make the tight rect actually hold during the test (a plain Scene/GraphicsView without the resizeScene connection, or a circuit whose bounds define the rect) and check that the pinned point stays under the cursor where the rect allows it, or remove testWheelNearSceneEdgeKeepsViewInsideSceneRect in favour of 3d66e2c28's testZoomKeepsItsPivotPastTheSceneRect. Recomment testWheelKeepsCursorPoint: its 'room to scroll' comes from resizeScene's 100-unit margin, not from the -1e5 rect.

### SCENE-PLACE-6 (partly; low; bug; at the tip: superseded)

- **Where:** `App/Scene/ClipboardManager.cpp:288`, commit `fb52bf8ad`
- **Quote:** QPointF offset = view->transform().map(mousePos - rect.topLeft());
      drag->setHotSpot(offset.toPoint());
- **Problem:** fb52bf8ad bounds the clone-drag image's extent in floating point before converting it to int. The same function, cloneDrag(), still converts the unbounded hot-spot offset with QPointF::toPoint().

  For the selection the fix targets (elements spanning past int's range, e.g. a legacy file at 2.5e60), mousePos - rect.topLeft() is just as far out of range. On Qt 6.8/6.9, which CI uses at this branch, toPoint() is qRound(), int(d + copysign(0.5, d)), so this is the same undefined behaviour.

  The hot spot is also not scaled with the image: once buildDragImage() caps the image at kMaxDragImageDimension, the hot spot lies outside it.

  The fuzz harness calls buildDragImage() and cannot drive QDrag::exec(), so it never reached this line.
- **Evidence:** ClipboardManager.cpp:209-227: mappedSize is scaled to kMaxDragImageDimension before toSize(). ClipboardManager.cpp:254-262: rect is the union of the selected elements' sceneBoundingRect.

  Qt 6.9.3 qpoint.h:405-408 `return QPoint(qRound(xp), qRound(yp));`; qnumeric.h:364-365 `return int(d + __builtin_copysign(0.5, d));`.

  .github/workflows/build.yml at 02-master-fixes: `qt: [6.8.3, 6.9.3]`.
- **At the tip:** At 05-semantics no setHotSpot remains in App/. d9a8257eb ("the scene draws the drag's picture where the drop will put it") replaced the QDrag pixmap and hot spot.
- **Fix:** Compute the hot spot in the image's own coordinates: map it by the same scale applied to mappedSize and bound it to the image size (e.g. image.rect().center() when the extent was capped) before converting it to int.
- **Verifier:** The UB part is real. ClipboardManager.cpp:287-288 at 02-master-fixes is `QPointF offset = view->transform().map(mousePos - rect.topLeft()); drag->setHotSpot(offset.toPoint());`. Qt 6.9.3's QPointF::toPoint uses qRound, and qRound's SSE2 form int(d+copysign(0.5,d)) is out-of-range conversion UB. fb52bf8ad bounded only buildDragImage's extent in floating point. When the press is on a selected element far (past int's range) from the selection's top-left, as in the fuzz finding's 2.5e60 span with Select All, the offset is out of range too.

  The second sub-claim is immaterial. buildDragImage paints with painter.setOpacity(0.0) (ClipboardManager.cpp:224-225), so the drag image is fully transparent, and a hot spot outside it has no visible effect.

  Superseded at tip: d9a8257eb (in 02-master-fixes..05-semantics) removes `drag->setHotSpot(offset.toPoint())`, and git grep finds no setHotSpot in App/ at 05-semantics.
- **Corrected fix:** Bound the offset in floating point before converting it, e.g. clamp it to the (capped) image's rect, or scale it by the same factor as mappedSize. The image is transparent, so only the UB matters. Moot at the tip, where d9a8257eb removed the hot spot.

### SERIAL-1 (partly; low; bug; at the tip: live)

- **Where:** `App/Scene/Commands.cpp:626`, commit `0dfe5632a`
- **Quote:** case ElementProperty::Trigger:      return element.trigger().toString();
  ...
  case ElementProperty::Trigger:      element.setTrigger(QKeySequence(value.toString())); return;
- **Problem:** 0dfe5632a fixed one instance of 'a trigger round-tripped through its text is lost' (the loader) but missed the other one on the branch. SetPropertyCommand (added earlier on the branch by 8fe14ce94, P2.17) captures the before and after values of a trigger edit as `trigger().toString()` and writes them back through `QKeySequence(QString)`. For the triggers P2.69 is about (Qt::Key_unknown, whose text is empty), the undo value is "", so undo restores an empty trigger. The next save then drops it: exactly the loss 0dfe5632a fixed in the load. On master the editor's edit went through an UpdateCommand binary snapshot, which kept the QKeySequence, so this is also a regression from master.
- **Evidence:** 02-master-fixes:App/Scene/Commands.cpp:626 (read) and :651 (write). SetPropertyCommand::apply (:661-676) builds `before` from read(). SetPropertyCommand::undo → write(false) → write(*element, m_property, m_before.at(i)) (:726-734). ElementEditor::triggerChanged → setProperty(ElementProperty::Trigger, cmd, true) (App/UI/ElementEditor.cpp:838). 0dfe5632a's own message and ledger P2.69 state that Qt::Key_unknown's text is empty and that only a file holds such a trigger. Scenario: open a file whose switch has trigger Qt::Key_unknown (loads intact since 0dfe5632a), type 'A' in the trigger field, press Ctrl+Z, save: the file has no trigger. MorphCommand (Commands.cpp:1056) copies the QKeySequence itself and is fine. `git log 01-characterization..02-master-fixes` order: 8fe14ce94 is commit 37 and 0dfe5632a is commit 130.
- **At the tip:** 05-semantics:App/Scene/Commands.cpp:759 still reads `element.trigger().toString()` and :777 writes `element.setTrigger(QKeySequence(*text))`; Commands.h:289 documents Trigger as 'Held as the key sequence's portable text'.
- **Fix:** Hold the trigger in SetPropertyCommand as the QKeySequence itself (QVariant::fromValue(element.trigger()) / value.value<QKeySequence>(), and at the tip a key-sequence alternative in ParamValue), as the loader now does. Converting the editor's text to a QKeySequence happens once, in ElementEditor. Add a test: a switch with Qt::Key_unknown, a trigger edit, an undo, and a compare against QKeySequence(Qt::Key_unknown).
- **Verifier:** The defect is real. At 02-master-fixes:App/Scene/Commands.cpp:626, SetPropertyCommand::read returns `element.trigger().toString()`, and :651 writes back `element.setTrigger(QKeySequence(value.toString()))`. Qt 6.9.3's qkeysequence.cpp:1227-1228 (QKeySequencePrivate::encodeString) returns an empty string for Qt::Key_unknown. So with a Key_unknown switch selected, typing 'A' records before = "" (ElementEditor::triggerChanged at :828-839 calls setProperty(ElementProperty::Trigger, cmd, true)), and undo writes QKeySequence(""), an empty trigger. This is the same text round-trip that 0dfe5632a removed from loadNewFormat, and the ledger has no row for it (P2.17 and P2.69 do not mention it).

  Overstated: it is not a regression from master. Master's ElementEditor::apply snapshotted the element into an UpdateCommand, and undo reloaded that snapshot through GraphicElementSerializer::loadNewFormat, which on master read `element.setTrigger(map.value("trigger").toString())` (master GraphicElementSerializer.cpp:287-288). So master's undo also lost Key_unknown. Master's apply() also re-applied every editable property, the trigger field's empty text included. The finding is an instance of the pattern that P2.69's fix missed, not a regression.
- **Corrected fix:** As proposed: SetPropertyCommand holds the trigger as the QKeySequence itself (read: QVariant::fromValue(element.trigger()); write: value.value<QKeySequence>()). At the tip, ParamValue gets a key-sequence alternative instead of the 'portable text' (Commands.h:309). The editor converts its text to a QKeySequence once. Test: a switch with QKeySequence(Qt::Key_unknown), a trigger edit through the editor, an undo, and QCOMPARE against QKeySequence(Qt::Key_unknown). It fails with the text round-trip put back.

### SIM-CODEGEN-6 (partly; low; doc; at the tip: live)

- **Where:** `App/Core/Priorities.h:172`, commit `581fee96c`
- **Quote:** // A successor pending on the stack closes a feedback loop and is left out.
- **Problem:** The comment says a pending successor closes a feedback loop, and the walk's comment (line 192) and ledger row P2.27 say "a producer ranks above its consumer". After the fix, the stack still holds pending siblings, not only ancestors: a node pushes all of its unvisited successors at once. So a successor of a sibling that is still pending on the stack is treated as feedback although it closes no loop, and the producer can still rank level with or below its consumer. In cyclic graphs this ordering also feeds Scene::sortByTopology(), so the Arduino generator emits statements in it: a sketch without sequential elements runs computeLogic() once per loop and reads that consumer stale for a pass.
- **Evidence:** Trace of the fixed legacyCalculatePriorities (Priorities.h:144-200) on elements [X,S1,S2,L1,L2] with successors X→{S1,S2}, S2→{S1}, L1⇄L2 (the cycle sends it down the legacy path):
  - X pushes S1 and S2 (lines 171-176).
  - S2 is on top, and its successor S1 is in inStack, so it is skipped as "feedback". allProcessed stays true and S2 = 1.
  - S1 = 1, then X = 2.

  S2 drives S1 but they tie, and std::stable_sort (Scene.cpp:422) leaves S1 first. Arduino: ArduinoCodeGen.cpp:595-609 emits a single computeLogic() when m_hasSequential is false.
- **At the tip:** 05-semantics Priorities.h:172 and :192 still carry both statements.
- **Fix:** Either track the DFS path (nodes already expanded and not yet assigned), so that only an ancestor counts as feedback and a pending sibling is waited for, measuring the change against plan 1's traces as §5.3 requires; or correct both comments and the ledger row to say that a pending sibling is also left out and can rank level with its consumer.
- **Verifier:** The quote at Priorities.h:172 is exact, and the trace holds. With X→{S1,S2} and S2→{S1}, X pushes S1 and S2. S2 skips S1 because it is in inStack and takes priority 1, then S1 takes 1 and X takes 2. S2 and S1 tie, so stable_sort (Scene.cpp:422) keeps their element order. The line-172 comment ("closes a feedback loop"), the line-192 comment ("a producer ranks above its consumer") and the P2.27 row are therefore imprecise for pending siblings. Two things make the finding overstated. First, the function's own header (Priorities.h:116-130, rewritten by 581fee96c itself) already says this walk "mis-classifies pending *siblings* as feedback and produces iteration-order-dependent priorities", though only for cycle-free graphs. Read in context, line 192 is about the successor a node pushed itself. Second, calculatePriorities' doc (221-226) says the cyclic order is deliberately kept, because the simulation settles iteratively and gate-built latches settle under this order. The reviewer's first option, tracking the DFS path, would change exactly that load-bearing order. The Arduino effect is limited: one loop() pass reads stale in a sketch with feedback but no native memory (ArduinoCodeGen.cpp:595-609), and the next loop() converges. This is a doc defect, not a walk bug. Tip: 05-semantics Priorities.h:121, :172 and :192 are unchanged; the only later commit is a rename (4b04c3809).
- **Corrected fix:** Correct the documentation, not the walk. At line 172, say that a successor pending on the stack is left out whether it closes a loop or is a sibling still pending. At line 192, limit the claim to the successors a node pushed itself. In the header, say the sibling misclassification also applies to the acyclic parts of a cyclic graph. Reword P2.27's row to match. Change the walk only as a separate, measured change under §5.3.

### SIM-CODEGEN-7 (partly; low; bug; at the tip: fixed-later)

- **Where:** `App/Simulation/Simulation.cpp:525`, commit `3e330cf46`
- **Quote:** elm->initSimulationVectors(elm->inputSize(), elm->outputSize(), !freshStart);
- **Problem:** Commit 3e330cf46 separates a rebuild (keep outputs) from a restart ("every element on a restart start from the defaults"), but a restart resets only the outputs. The flip-flops' edge-detection history (m_simLastClk, m_simLastValue) keeps its values from before the restart. The restart also starts every Clock HIGH. A flip-flop whose last clock was low therefore sees a rising edge and latches its stale last D. The result: after Restart, Q depends on pre-restart history and differs from a fresh load, where the history is the power-on (Inactive, Active). resetSimState(), which resets both and recurses into ICs, is used only by the waveform sweep. This was already the case on the base.
- **Evidence:** Code read at 02-master-fixes:
  - ElementSimState.cpp:31-57: initVectors() touches only connections, inputs and outputs.
  - DFlipFlop.cpp:69-91: updateLogic() latches m_simLastValue on `clk == Active && m_simLastClk == Inactive`.
  - DFlipFlop.h:50-51 sets the power-on defaults to Inactive/Active.
  - DFlipFlop.cpp:104-111: resetSimState() resets them.
  - `git grep 'resetSimState()' 02-master-fixes -- App` finds only WaveformSimulator.cpp:121 as a caller.
  - Simulation.cpp:489-491: freshStart calls resetClock(), which does setOn() (Clock.cpp:222).
- **At the tip:** Fixed by 3de64b1b4 "a restart starts each kernel afresh, so it fabricates no edge (P5.32b)": at 05-semantics, Element::initSimulationVectors() reseeds kernelState from the descriptor when the outputs are not kept.
- **Fix:** (Done in plan 5.) In plan 2's terms: when the outputs are not kept, also reset each element's history, for example by calling resetSimState() on a fresh start, which recurses into ICs.
- **Verifier:** The behaviour is real. ElementSimState::initVectors (ElementSimState.cpp:32-58) resets connections, inputs and outputs only. DFlipFlop::updateLogic (DFlipFlop.cpp:69-91) latches m_simLastValue on `clk == Active && m_simLastClk == Inactive`. resetSimState(), which restores that history, is called in App only from WaveformSimulator.cpp:121. initialize() on a fresh start resets every clock HIGH. So after a Restart, Q depends on the history from before the restart. It is not a defect of 3e330cf46, though. 01-characterization's initialize() called initSimulationVectors the same way (line 503), so the behaviour predates plan 2. The phrase "every element on a restart start from the defaults" in 3e330cf46 and P2.25a is about outputs, and for outputs it holds (keepOutputs = !freshStart). The status at the tip is right: 3de64b1b4 ("a restart starts each kernel afresh, so it fabricates no edge (P5.32b)") is in 02-master-fixes..05-semantics, and per its stat and message it reseeds each element's history when outputs are not kept, IC internals included, with a test.
- **Corrected fix:** Nothing is left to do: plan 5's 3de64b1b4 (P5.32b) fixed it. If it is recorded against plan 2 at all, record it as a pre-existing defect on master, not as an incompleteness of 3e330cf46.

### DOCS-13 (refuted; low; doc; at the tip: n/a)

- **Where:** `.claude/LEDGER_02_master_fixes.md:139`
- **Quote:** Tracks the gaps a full audit of plan 2 found on 2026-10-27, at `02-master-fixes`'s tip `4b113b957`, before the plan
- **Problem:** The three audits are dated by branch tips that are no longer on the branch: 4b113b957 (line 139 and line 202), 59b6a703a (225) and a2a37f576 (237). Each is a pre-rewrite copy of a commit that now has another hash. AU.38 ruled that the header names the audited tip 'by its current hash', and the 2026-12-10 log says every cited hash was re-mapped.
- **Evidence:** `git merge-base --is-ancestor` fails for all three. By subject, the on-branch equivalents are 2b6a83b35 ('docs: record P2.59 counted...'), 1f33b9596 ('docs: record AU.11, AU.13 to AU.15, and P2.81...') and 9f388dbf2 ('docs: record AU.16, AU.17 and AU.21 to AU.23 done...').
- **Fix:** Re-map the three tips to 2b6a83b35, 1f33b9596 and 9f388dbf2, and include audit-tip sentences in the re-mapping script.
- **Verifier:** The facts are right: 4b113b957, 59b6a703a and a2a37f576 are not ancestors of 02-master-fixes, and the matching commits by subject are 2b6a83b35, 1f33b9596 and 9f388dbf2. But keeping the old hashes follows the re-mapping policy of the 2026-12-10 restack. 05-semantics:.claude/LEDGER_01_characterization.md:217-220 says: 'a check run on code that has changed since, a CI run, a branch's base and a named earlier copy keep their hash'. Each audit was a check run on a specific tree, and that tree has changed since: `git diff 4b113b957 2b6a83b35 --stat` shows 33 files differ (709+/336-), from the later folds. Re-mapping to 2b6a83b35 would name a tree the audit never read. The old hashes are still reachable (`git branch -a --contains 4b113b957` lists probe/drag-ghost, probe/qc2d-yardstick and origin/probe/qc2d-yardstick, and the same holds for the other two), so the citations resolve. The only remaining blemish is wording: plan 2's own 2026-12-10 log line says 'every hash cited re-mapped in every commit and message' without the exception plan 1's line states, and AU.38's row describes the earlier rule. That is not the defect reported.

### HIST-6 (refuted; low; bug; at the tip: fixed-later)

- **Where:** `App/Element/GraphicElement.cpp:234`, commit `f886dd5ad`
- **Quote:** port->setName(prefix + metaObject()->tr(description, nullptr) + ')', prefix + QString::fromUtf8(description) + ')');
- **Problem:** f886dd5ad's diagnosis was "set once, at construction, and nothing set it again": GraphicElement::retranslate() is the only refresh on a language change. It fixed only Text's hint (and 1335bff71 the IC's tooltip). The segment displays' port names have the same defect: Display7/14/16 translate them once, at construction, through setDescribedPortName(), which 4c3e1b444 added. GraphicElement::retranslate() refreshes only the object name and the tooltip, so after a language change existing displays keep showing their port names in the old language (in hover labels and waveform row labels).
- **Evidence:** 02-master-fixes:App/Element/GraphicElement.cpp:841-847: retranslate() sets m_translatedName, setPortName (setObjectName) and setToolTip, and nothing else. Display14.cpp:98-112 and Display16.cpp:104-118 call setDescribedPortName(..., QT_TR_NOOP(...)) in the constructor. The only retranslate() overrides are Text.cpp:80 and IC.cpp:392. At the tip, Port::setNameSource (05-semantics:App/Wiring/Port.cpp:206) derives the name when asked.
- **At the tip:** 5ca57178e "refactor(element): a segment's port name is derived when asked, with its source"
- **Fix:** In plan 2 itself: re-apply the described port names from the displays' retranslate() (or give Port a name source looked up when asked, as 5ca57178e later did), with a test that retranslates a Display7 under the tagging translator.
- **Verifier:** The observation is accurate: at 02-master-fixes, GraphicElement::retranslate() (lines 841-846) refreshes only the name and tooltip, and Display7/14/16 set their segment port names once, through setDescribedPortName(). Master had the same behaviour (`port->setName("G (" + tr("middle") + ")")`). But plan 2 records this as deliberately left to plan 3. PLAN_02_master_fixes.md §6.2 (around line 690, the section 4c3e1b444 implements) says: 'Plan 3 moves the source names into its port descriptors, and the displayed names follow the language there.' Plan 3 did it in P3.5 (5ca57178e, 'the 40 segment names of the three displays follow the language'), and the follow-up tooltip case is P3.6a (25901d224). So this is a recorded deferral, not a defect plan 2 missed, and it is fixed later in the stack.

### SCENE-PLACE-7 (refuted; low; doc; at the tip: n/a)

- **Where:** `Tests/Integration/IC/Components/level2_priority_encoder_8to3.panda:0`, commit `17c2b40cb`
- **Quote:** Goldens: the saved payloads and scene snapshots of the 72 regenerated components, and the 8-to-1 mux's preview.
- **Problem:** The commit message (and ledger row P2.42) say only snapping changed. Three components also changed on-disk format, which neither mentions:
  - level2_priority_encoder_8to3.panda: 42873 → 1455 bytes
  - level3_comparator_4bit.panda: 36317 → 1382 bytes
  - level4_comparator_4bit.panda: 36317 → 1382 bytes

  master's b86081964 had written these three in an older, uncompressed header format, and the regeneration rewrites them in the current FormatRev 101 compressed form. The loaded content is otherwise identical: every changed scene snapshot differs only in positions. So the change is benign but unrecorded, and these fixtures no longer exercise the older header.
- **Evidence:** Header bytes from `git show 17c2b40cb^:<f> | head -c 16 | xxd -p` against 17c2b40cb:
  - old: 57504346 00000002 00000005 00000001
  - new: 57504346 00000001 00000065 0000374a (the other 69 components were already 00000001 00000065)

  `git show b86081964 --stat` shows the bloat, e.g. level2_priority_encoder_8to3.panda 1473 → 42873.

  The script /tmp/claude-1000/s/255042384893/scratchpad/fixes-review/SCENE-PLACE/cmp/cmp.py masks pos=/scene=/rect= in all 72 changed SceneSnapshot goldens and prints "files 72 nonpos-diff 0".
- **At the tip:** A commit-message/ledger wording point; the regenerated files are correct.
- **Fix:** Have the commit message and P2.42's row name the side effect, e.g. "three components master's b86081964 had rewritten in the older uncompressed format are written in the current one again".
- **Verifier:** The byte facts reproduce. At 17c2b40cb^ the three files start 57504346 00000002 00000005 00000001 (42873/36317/36317 bytes), and at 17c2b40cb they start 57504346 00000001 00000065 (1455/1382/1382 bytes). The other 69 changed components already had the 00000001 00000065 header. Re-running the reviewer's cmp.py prints "files 72 nonpos-diff 0".

  Nothing in the record is contradicted, though. The commit message and P2.42's row say the 72 components were regenerated and their "saved payloads" goldens changed. Regenerating writes the current format by definition, and the old header was an accident of master's b86081964 run, not a fixture meant to exercise an older format. No statement is false, no behaviour or golden changed beyond what the named cause (regeneration) explains, and there is nothing to fix in code. At most this is an optional extra sentence, which is not a defect.

## Coverage

What each reviewer read and checked, in its own words.

### ELEMENT

I read all 12 commits in full with `git show` (129525dba, f8484d028, 84bad279b, 12cd7b386, 0c6193803, eb5100786, 8a107c656, c57c962b1, b1c8bb051, 67056c072, 4ef5355bd, 9515322e5). I also read the code around them at 02-master-fixes: ElementAppearance.cpp/.h, ElementOrientation.cpp/.h, GraphicElement.cpp (boundingRect, itemChange, updateTheme, flags), GraphicElementSerializer.cpp (port and appearance loading, validatePortCounts), Demux.cpp, Mux.cpp, InputRotary.cpp, Display7/14/16, Buzzer.cpp/.h, AudioOutputElement.cpp, AudioBox's ownership order, Port.cpp (flags, itemChange, boundingRect), Serialization::deserialize, ICLoader (sub-contexts), IC::load, UpdateCommand, ElementEditor (picker and applyAppearance), and the MCP ElementHandler/ICHandler position, appearance and validateNumeric paths.

  Checks made:
  - Every optional port and its default, by grep.
  - Every type whose pixmapPath follows the theme (only the six latches and flip-flops; IC's empty path returns early).
  - Every paint() and boundingRect() override, looking for other drawing done in a fixed box.
  - Every snapToGrid caller.
  - Against the Qt 6.9.3 sources in /home/torres/Qt/6.9.3/Src: setTransformOriginPoint sends only ItemTransformOriginPointHasChanged, setTransform returns early when the matrix is unchanged, qRound is int(__builtin_round(d)), and QPulseAudioSink::reset() is stop(DiscardRingbuffer).
  - Plan 2's ledger, so nothing it already records is repeated here.
  - Each finding's status at the tip: 05-semantics source, and `git log -S` for the later fix.

  Found sound, nothing to report: 129525dba's defaults, f8484d028's maximum and Demux checks (Mux derives its select lines from inputSize, so it is self-consistent), 84bad279b's theme and snapshot slots and its tests (each restores the theme), the -0 fix (no fast-math flag anywhere), 67056c072's label regex against the bundled SVG label paths (no transform attribute, no id), 8a107c656 (Port handles ItemTransformHasChanged with ItemSendsGeometryChanges), and the Buzzer destructor order (AudioBox creates its player before its output, so no inverse case).

  Not checked:
  - Qt 6.7's QAudioSink::reset() behaviour: no 6.7 source here.
  - The exception inventory and its check script do not exist at 02-master-fixes, so nothing there could be checked.
  - Nothing was run (no build, no tests). The runs that would confirm findings 1 to 3 are named in each finding.

### SIM-CODEGEN

I read all ten commits in full with `git show`: fa688722e, 3e330cf46, 581fee96c, 817815962, 04c346345, 4c3e1b444, 8a19cb37b, bb63a14af, 6ef4310a0 and f79df06ab. I also read the surrounding code at 02-master-fixes:
  - Simulation.cpp/.h, Clock.cpp/.h, ElementSimState.cpp, GraphicElement.cpp and DFlipFlop.cpp/.h
  - ICSimulation.cpp, Priorities.h, and Scene.cpp's sortByTopology, wirelessTxInputPorts and setCircuitUpdateRequired
  - every call site of start/stop/restart/invalidate/update in App/ and MCP/Server
  - ArduinoCodeGen.cpp: otherPortNameImpl, generate, assignVariablesRec, the tick driver, loop and assignLogicOperator
  - SystemVerilogCodeGen.cpp: otherPortName, findFeedbackElements, generateSingleICModule, generate, declareInputs/Outputs, declareAuxVariablesRec, emitSequentialBlock, assignVariablesRec, generateLogicExpression and loop
  - ExportController, WaveformSimulator, and BeWavedDolphin.cpp: setLength, the combinational fill, saveToTxt, selectionChanged, inputRow and snapshot
  - DolphinCommands, DolphinEdits and SignalModel::setValue

  I checked the plan (§2.3, §2.33, §5.1–5.3, §6.1–6.3) and the ledger rows P2.3, P2.25, P2.25a, P2.27, P2.30, P2.36, P2.79, P2.82, P2.88, P2.105 and AU.25 so that nothing already recorded is reported again. I checked every finding at 05-semantics.

  Things I checked and found sound:
  - The rebuild keeps state for clocks, flip-flops, ICs and nested ICs.
  - Displays, which have no outputs, are unaffected.
  - The fast-path RebuildProbe is not vacuous: a failed input read turns the outputs Unknown.
  - The paused-rebuild shift.
  - The priority walk's pop of the top node and its LCOV invariant.
  - Truth-table reg names are unique and each is declared once.
  - Every top-level gate gets a variable.
  - Sensitivity lists name only identifiers or constants.
  - The untranslated names, and the IC pins' source labels (genericProperties is untranslated).
  - No new tr() strings, throw sites or test classes are added, so no registration is needed.

  Not checked, because static reading cannot settle it: whether iverilog, yosys and verilator accept every emitted module (the suite's TestSystemVerilogExport does that), and the runtime confirmation of each finding. The run that would confirm each one is given in its evidence or fix.

### EDITOR

I read all 13 commits in full with `git show`: 397cf3e49, 8ef01798e, 62663aec4, 889647934, 8fe14ce94, 5b15067c9, 2dd1238d5, e3abeab2e, 63621a923, 97eb70b47, 21e3df371, f886dd5ad and 19c73c686. I also read the code around them at 02-master-fixes: the whole of ElementEditor.cpp and ElementEditor.h, SetPropertyCommand and UpdateCommand in Commands.cpp, SelectionCapabilities.cpp, ElementTabNavigator.cpp, Scene::receiveCommand/recordOperation/checkUpdateRequest, the scene's key press and release handling, the undo action wiring in Scene.cpp, SceneUiBinder, MainWindow's retranslate loop, AudioBox::setAudio, InputSwitch, GraphicElementInput, GraphicElement's constructor and retranslate, ElementPalette::updateTheme and ElementLabel::updateTheme. I checked these against the plan-2 ledger (P2.11-P2.24, P2.49, P2.83, P2.92, P2.100, P2.101, P2.103 and the audit rows AU.1-AU.36), plan 2's sections 3.15, 3.16 and 6.2, and the plan-2c ledger (EB.3).

  Behaviour I confirmed by reading Qt 6.9.3's source (no runs):
  - QLineEdit: when editingFinished is emitted.
  - QAbstractSlider and QSlider: order of the absolute-set click and setSliderDown.
  - QCheckBox: tristate stays on once set.
  - QKeySequence: a single space is parsed as Key_Space and written back as "Space".

  The other checks:
  - **i18n:** all 40 PANDACEPTION_WITH_CONTEXT sites at 02 carry QT_TRANSLATE_NOOP in the same context. tr() changes in 2dd1238d5, 63621a923 and 21e3df371 update the translatable-strings golden; 8fe14ce94 and 5b15067c9 add no new strings.
  - **Test registration:** no new test classes; every new slot is in an existing registered class.
  - **Unity builds:** the new helper namespace is named.
  - **Undo merging:** I traced QUndoStack's merge and obsolete handling against SetPropertyCommand's id(), mergeWith() and first redo. I found no wrong merge.
  - **Excluded as already recorded:** the AudioBox undo throwing on a missing file (EB.3, 02c) and port-name retranslation (plan 2 §6.2, which hands it to plan 3).
  - **Not checked:** nothing was built or run. I did not check clang, MSVC or i386 builds, and I did not reproduce the GUI behaviours below. The exact runs that would confirm them are given in each finding.

### MCP

I read all eleven commits in full with `git show` (diffs saved under /tmp/claude-1000/s/255042384893/scratchpad/fixes-review/MCP/): c668755b7, 70ab1591e, 78b494903, 06f095ff0, 48aa16dc7, 0a9d50ac1, c44fea794, 2331c372b, ffec3a38f, bda6ffeb0 and 3f767df9f.

  I also read this code around them at 02-master-fixes:
  - **Server:** all of ElementHandler.cpp (refusal(), set_element_properties, get_output_value, update_element, morph); SetPropertyCommand::appliesTo/read/write; Clock::halfPeriod and acceptsFrequency; Buzzer::acceptsFrequency; ElementAppearance::setAppearance/setAppearanceAt and the appearanceStates overrides; colour names in GraphicElement and the editor; the editor's trigger validator; BaseHandler's integer and port validators; FileHandler's export path; Scene::circuitBoundingRect and every itemsBoundingRect user; how ConnectionManager adds hover labels.
  - **Processor:** MCPProcessor.cpp/.h (startProcessing, stopProcessing, onStdinReadable, extractStdinLines, enqueueLines, processNextLine, finishInput, processCommand, StdinReader), how Main.cpp wires `--mcp`/`--mcp-gui`, MainWindow::closeEvent, and the processEvents call in ThemeManager.
  - **Client:** commands.py, helpers.py (the COMMAND_MODELS map against the MCPCommandTypes union), the domain models, results.py, the send/read path in mcp_infrastructure.py (read_line, the stderr drain, the lack of response-id matching), and the exception handling in mcp_schema_validator.py.
  - **Client tests:** mcp_test_base.py (run_test_method's failure accounting, report_failure, record_limitation), the rewritten test_sequential.py, the timing test in test_waveform_analysis, test_basic_protocol, every remaining ❌/📋 print site, and the unused timing_test decorator.
  - **Schema:** set_element_properties and update_element (trigger, appearance_index, delay, frequency, padding), and its draft version.
  - **Ledger and tip:** P2.4, P2.7, P2.19, P2.33, P2.39, P2.45–P2.47b, P2.90 and the "audit of plan 2" section, so nothing the ledger already records is repeated. Each finding's status was checked at 05-semantics.

  **Checked and clean:** test registration (only new slots in existing classes); unity-batch name collisions (named namespaces); undo symmetry and wire-severing macro in set_element_properties; read_line's LimitOverrunError arithmetic; Windows reader ordering (data before finished); no aboutToQuit handlers, so the tests' nested exec() is safe; execUntil's 30 s guard is a hang guard, not a timing bound; the empty-circuit export now uses circuit bounds everywhere.

  **Not run (static review only):**
  - MCP-1 rests on Qt 6's QJsonValue::toInt contract, not a run. To confirm: a TestElementHandler case sending appearance_index 4294967296 with a loadable picture to an Led.
  - MCP-4 was confirmed only with a standalone beartype probe (beartype 0.22.9: a return outside the union raises BeartypeCallHintReturnViolation, which is not a ValueError), not with the project code. To confirm: `python3 -c "from protocol.helpers import parse_mcp_command; parse_mcp_command({'jsonrpc':'2.0','method':'list_connections','params':{},'id':1})"` from MCP/Client.
  - MCP-6's growth was not measured.

### SCENE-UNDO

Read each of the 13 commits in full with `git show`: 13e1e6244, 5c2dcfbe1, 697a956e5, 3e37b3bd4, b877b691f, 06c95856b, 14fbef398, 8fee08df8, 0afcc1699, 845eb0802, 0b08731c7, e0aeea743 and d8670cbbd. I read the code around them at 02-master-fixes:
  - Scene.cpp: recordOperation, pressTargets, the key/mouse/double-click handlers, duplicateTxLabel(s) and the property and circuit update paths.
  - Commands.cpp: loadList, storeOtherIds, saveItems, loadItems, UpdateCommand, MorphCommand, copyProperties, replaceElements, transferPortConnections.
  - Port.cpp and Port.h in full, and Connection::setStatus.
  - GraphicElement::itemChange and sceneEvent, the GraphicElementSerializer save/load and port-layout path, and DFlipFlop's port layout.
  - InlineLabelEditor, ElementEditor::refusesTxChannel and truthTable(), SceneDropHandler, ClipboardManager (paste, duplicate, readItems, addItems), Serialization::deserialize's cleanup guard, Workspace and WorkspaceManager load/save/openICInTab.
  - MCP: FileHandler load/save, ElementHandler refusal(), set_element_properties and set_input_value.
  - FileUtils::commitWhenWritten and the five QSaveFile users, and the Python client models.
  - Qt 6.9.3 sources: QVariant::load and QGraphicsScenePrivate::mousePressEventHandler.

  For the tests I read every test the commits added. I checked test registration (existing classes), the clipboard RESOURCE_LOCK for TestScene, the strings golden for the new tr() strings, and the ledger rows P2.5, P2.14, P2.16, P2.18, P2.18a, P2.19, P2.26, P2.38, P2.51, P2.57-60, P2.66, P2.87, P2.88, P2.97 and AU.1-39, so nothing below repeats what they record.

  I grepped every label and wireless-mode writer, every setOn caller, every setDefaultStatus caller, every QSaveFile commit and every focus/key path. Status at tip was checked against 05-semantics for each finding.

  Not checked, because each needs a run: whether a connected output's default reset (finding 2) shows while the simulation is stopped or idle; the double record (finding 1); and the trigger keys typed into the inline editor (finding 4). Each finding gives the exact test to run. No builds or runs were made.

  Checked and found sound:
  - Morph undo symmetry and ownership.
  - The duplicate-Tx rule at the editor, inline editor and MCP writers; paste, duplicate, clone-drag, load and IC-tab reporting.
  - Wiring geometry after attach, detach, move and transform without ItemSendsScenePositionChanges.
  - The port set/list consistency, including drainConnections.
  - The order and dedup of loadList.
  - Paste's read-before-record and its partial-read cleanup.
  - commitWhenWritten on every QSaveFile save.
  - The paste-undo linearity test: clipboard lock, rendering on, repaint before undo, large size first.

### SCENE-PLACE

Read in full with `git show`: 0f44ce945, 058b227cb, 0b8dce8fa, 052ad5a2b, cf1a8b472 (App/MCP and the test diffs), 17c2b40cb (the generator .py changes, plus a script over all 72 changed SceneSnapshot goldens), 267a6cc65, fb52bf8ad and 0dfa5a6a6. I also read the code around them at 02-master-fixes: GraphicsView.cpp in full; in Scene.cpp, addItem/restack, itemAt/itemsAt/portAt, selectedItems, cachedCircuitBoundingRect/circuitBoundingRect, resizeScene, drawBackground, nudgeSelection, moveElementsTo, the mouse handlers, eventFilter and pressTargets. Also SceneInteraction.cpp in full, SceneItemRegistry, and in Commands.cpp the Rotate, Move, Flip, Morph and Split commands and loadItems/loadList. Plus ClipboardManager (cloneDrag, buildDragImage, serializeItems, addItems), CircuitExporter, ICRenderer, Workspace (constructor, load, loadFromBlob, save), MinimapWidget, PropertyShortcutHandler, MCP ElementHandler (create_element, move_element), ICHandler (instantiate_ic), BaseHandler::validateNumeric and the MCP schema, Serialization::serialize, and CMakeLists (test env and labels). Qt's qRound/toPoint/toSize came from the local Qt 6.9.3 and 6.12.0 headers; CI at 02-master-fixes builds 6.8.3 and 6.9.3.

  Pattern checks at 02-master-fixes:
  - Every itemsBoundingRect() reader: only ICRenderer's throwaway QGraphicsScene and GraphicsView's non-Scene fallback remain, both fine.
  - Every hit-test call site (items(pos/rect), itemAt, portAt).
  - Every selectedItems() caller.
  - Every setPos/moveBy caller in App and MCP: every placing edit snaps except the ones the ledger names (tour demo, morph).
  - Every toSize/toPoint/toRect in App.
  - Every updateItemId-then-addItem path: all restack through addItem.

  17c2b40cb: all 72 SceneSnapshot golden diffs differ only in pos=/scene=/rect= values (script at /tmp/claude-1000/s/255042384893/scratchpad/fixes-review/SCENE-PLACE/cmp/cmp.py prints "files 72 nonpos-diff 0"). The SavedPayload goldens keep their sizes. Three components also changed their on-disk format (finding 7).

  For each finding I checked the tip (05-semantics) with git log/grep; the wheel defects are fixed in 3d66e2c28 (on 02b-qt-ceiling).

  Not checked:
  - Nothing was built or run, so the wheel-clamp and morph re-selection findings are static traces; each names the run that would settle it.
  - I did not rerun the exception-inventory or fix_style checks; the ledger records CI green for these commits.
  - I did not decode the binary .panda/.payload goldens beyond their headers.
  - I did not read the MinimapWidget test rewrites line by line, or 052ad5a2b's four TestScene tests beyond their descriptions.

### IC

Read each of the nine commits in full with `git show` (1335bff71, b1106e3fc, 47ca4f7a4, d5ef948d6, d3eff1590, b3f2b382e, 869320bc9, ab73d69a5, 9462a490a), tests included. Read the code they touch as it stands at 02-master-fixes: App/Element/ICLoader.cpp and IC.cpp (the IC's load, the key lookup, the preview and retranslate), ICRenderer.cpp, ICPreviewPopup::executeShow, App/Scene/ICRegistry.cpp in full (cache, watcher, directory watch, createEmbeddedIC, embedICsByFile, extractToFile, self-contained blobs), RegisterBlobCommand and UpdateBlobCommand in Commands.cpp, ICController.cpp (selectedICs, runAsOneStep, embed, extract, make self-contained, embed by file), the port loading in GraphicElementSerializer.cpp, Scene::addItem's watchFile, Scene::receiveCommand, ClipboardManager's paste macro, and the MCP instantiate_ic and embed callers. I also grepped for every beginMacro, toSize(), setToolTip, watchFile, RegisterBlobCommand and portMap-walk site.

  Ruled out:
  - Embedding or extracting several ICs and undoing the step: the child commands act on separate targets, and redo/undo on push matches a single command.
  - The macro in createEmbeddedIC: nothing that can throw is left inside it. The other macros are covered by AU.8.
  - The new key lookup gives the same keys as the old reverse map, duplicate keys included.
  - The tooltip clear covers every load path.
  - The other toSize() sites are already scaled before rounding.
  - The cases where a watched file's cached bytes and its instances could differ.
  - Collisions between the new test helpers in a unity batch.
  - The CPU-timer ratio test on Windows: it uses cycle counts there.

  Skipped because the ledger already records them: removePortFromMap's whole-map walk (P2.73's row) and the macro sites (AU.8). EXCEPTION_INVENTORY.md does not exist at 02-master-fixes, so no inventory finding applies.

  Not checked:
  - No builds or runs, as instructed.
  - IC-4's stall size needs measuring: a relwithdebinfo build, an IC from Tests/Fixtures/Perf/level9_cpu_16bit_risc.panda (or another definition over 500 elements) placed in a scene, then `perf stat -e task-clock` or callgrind around the first ICPreviewPopup::executeShow().
  - IC-3's follow-on throw needs a run: instantiate_ic with inline:true and an absolute path in another directory whose circuit nests a file-backed IC, then a label edit or a save and reopen.

  Tip status: for each finding I checked 05-semantics with `git log 02-master-fixes..05-semantics` and `git show 05-semantics:<file>`.

### FUZZ

Read in full at 02-master-fixes: all 12 harnesses (FuzzDeserialize, FuzzICBlob, FuzzStructured, FuzzWaveform, FuzzClipboard, FuzzOldFormat, FuzzICRegistry, FuzzCodeGen, FuzzRoundTrip, FuzzICFile, FuzzCopyPanda, FuzzUndo), the shared headers PandaMutator.h, FuzzSeed.h and FuzzCircuitDir.h, the scripts coverage-round.sh, coverage-report.sh, run-unattended.sh, build-seed-corpus.sh and merge-corpora.sh (first 60 lines), README.md, the panda.dict diff, the fuzzer and fuzzer-coverage configure and build presets, and the fuzzer blocks of CMakeLists.txt. Read the commit messages and diffs of 89de56c14, cefe2e8f4, 4725f0e02, 56ef3a9be, aeda34e55, 685a7ee20, 1971e3a02, 6558ece1c and 57335b00c, plus the full 01..02 diffs of FuzzOldFormat, FuzzICRegistry and FuzzRoundTrip. Traced the app code the findings depend on: Serialization::readPandaHeader, readPayload, readDolphinHeader, copyPandaFile and createVersionedBackup; ICLoader::loadFile, deserializeAndLoad and renderPreview; IC::load's name resolution; ExternalFilePath::resolve; ICRegistry::extractToFile; WorkSpace::save and load; Scene::receiveCommand; ClipboardManager's MIME handling; SystemVerilogCodeGen's IC module keying. Also read the fuzz regression tests in TestSerialization.cpp and hexdumped the five "harness"-status regression inputs to confirm which harness path each takes.

  Checked against CLAUDE.md "Fuzzing". All 12 harnesses are in both build presets, in run-unattended.sh and in coverage-report.sh. Six harnesses check the circuits they build at start-up; copy_panda's start-up files are not checked (FUZZ-5). The mutator checks out: splice() stays in bounds, every return path is at most MaxSize (an oversized re-encode falls back to LLVMFuzzerMutate), and the result is deterministic given Seed apart from LLVMFuzzerMutate itself. Per-input temporary directories are freed and the global ones are removed at exit. Every regression input is either replayed by a test or documented with its status. Also traced and judged not defects: the serial-ID formula in FuzzUndo's wired seed, the depth-16 arithmetic of FuzzCopyPanda's chains, the legacy byte order in FuzzWaveform's dolphin header, a structured codegen input reusing one IC name, and the clipboard flag combinations (flags 8 and up reach the legacy-registry layout).

  Not checked, because each needs a run:
  - Whether aeda34e55's static-destruction removal of the QTemporaryDir runs cleanly after Qt's own statics are gone. Run: `./build-fuzzer/fuzz_deserialize -runs=1`, then check that no `qt_temp-*`/`fuzz_*` directory is left in `$TMPDIR`.
  - How many fuzz_ic_blob corpus files load before and after the fix in FUZZ-1. Run: `./build-fuzzer-coverage/fuzz_ic_blob -runs=0 build-fuzzer/seed-corpus-ic` with LLVM_PROFILE_FILE set, then compare llvm-cov hit counts on ICLoader::processLoadedItems.

  Every finding is still live at 05-semantics; later commits only renamed GraphicElement, changed includes and touched unrelated comments in these files. Two things noticed but not reported: merge-corpora.sh leaves fuzz_undo out of its harness list (it predates the branch and is outside CLAUDE.md's registration list), and two comments in FuzzOldFormat are inexact (a "WiRedPanda 4" example the code never writes; a predated "excluding IC" type list) — dropped as trivial.

### SERIAL

I read all eight commits in full with `git show` (f8484d028, 0dfe5632a, 58dd5db2d, 26d835cad, 81565d99d, 5ffa7cb06, 71c3616e2, f5d577c69). I also read the code around them at 02-master-fixes:
  - GraphicElementSerializer.cpp in full: both load formats, readPortList, removeSurplus*, the trigger and appearance loaders.
  - Demux.cpp and Mux.cpp: the port invariants, updatePortsProperties and updateLogic.
  - Every element load() override, plus the TruthTable key and InputRotary currentPort bounds.
  - ElementPorts::addPort.
  - Serialization::deserialize, serialize, writePandaHeader, writePayload and readPayload.
  - ConnectionSerializer::load, and Connection's destructor and set*Port.
  - Every caller of deserialize: Commands loadItems/loadList, ClipboardManager copy/paste/duplicate, Workspace, ICLoader.
  - ICLoader::processLoadedItems and loadBoundaryElement, and IC::load.
  - SetPropertyCommand read/write/undo, MorphCommand copyProperties, and the MCP trigger path.
  - UpdateChecker.cpp, ExerciseTourResources.cpp, the MainWindow startExercise/startTour warnings, and the MCPProcessor/MCPValidator warning sources (checked against each ignoreMessage string).
  - TestSerialization.cpp, TestUpdateChecker.cpp, TestDolphinExporter.cpp and TestExerciseTourResources.cpp at the branch.
  - The CMakeLists.txt structure: cmake_minimum 3.27, test_wiredpanda unconditional, no other writer of schema-mcp.json, no reference to the removed copy_mcp_schema_tests target.
  - The CI matrix Qt versions (6.8.3/6.9.3, Debian trixie for i386), to judge whether the exact qUncompress warning strings hold.
  - Element constraints of every boundary type, which confirms 81565d99d's claim that bugE is unreachable.
  - Demux constructors at tags 1.9.1, 2.1, 4.2.1, 4.7.0 and 5.x (2 in / 2 out, or derived), which backs the claim that no release wrote a Demux with mismatched inputs.
  - The ledger rows P2.52, P2.69 and P2.93–P2.96 and the audit section, so nothing already recorded is re-reported.

  Status at tip: each finding was checked at 05-semantics (Commands.cpp, ElementSerializer.cpp, Serialization.cpp, ICLoader.cpp, TestSerialization.cpp).

  Not checkable statically, because they need runs:
  - Whether every exact ignoreMessage string, such as "qUncompress unexpected zlib error:  (-5)" and the SVG/PDF QPainter messages, is emitted on every CI platform. Run: `./build/test_wiredpanda TestSerialization TestFileHandler TestCircuitExporter TestDolphinExporter -maxwarnings 0` on each CI job.
  - Whether every backward-compatibility fixture and example still loads under validatePortCounts. Run: `./build/test_wiredpanda TestFiles` plus the BackwardCompatibility tests.
  - The CMake rule (f5d577c69) and 71c3616e2's local-server test showed no defect on reading.

### DOCS

Read at 02-master-fixes: LEDGER_02_master_fixes.md (every row's ID/status/Commits, the audit section, the log; the notes of rows P2.1, P2.5/6, P2.32-P2.107 and the AU rows in full), PLAN_02_master_fixes.md (intro, §1, §2.1, §2.25-§2.34, §9, §11-§14), RELEASE_NOTES.md in full, and the 01-characterization..02-master-fixes diffs of CLAUDE.md, PLAN_rules.md, RENDERING_BASELINE.md, LEDGER_08/09, PLAN_02a/05, plus the "Depends on" lines of plans 3, 4, 7, 9. Scripted checks (scratch: /tmp/claude-1000/s/255042384893/scratchpad/fixes-review/DOCS/chk.py, chk2.py, hashes.txt): every hash in every P2/AU Commits column exists, is an ancestor of 02-master-fixes, and its subject matches its row; all 108 non-docs commits are in a Commits column (three only in AU rows); every backticked hash in the three docs exists, and the off-branch ones are CI runs, gpu-canvas evidence, or the audit tips. Spot-checked against code: the tests named in rows P2.82-P2.106 exist; the fuzz regression sizes in AU.1; the seed-check count; the 40 PANDACEPTION_WITH_CONTEXT sites and the 37 golden pairs in P2.101; that no bundled SVG has <text> left; the buzzer sink reset(); the combinational fill and SetLengthCommand. Each finding's status was checked at 05-semantics. LEDGER_02 and the plan 2 section of RELEASE_NOTES are unchanged there, and PLAN_02 changed one line. Not checked: whether each cited CI run is green on GitHub (needs network); the ledger's measured timings; the long diffs of PLAN_09, PLAN_04 and PLAN_02c beyond their headers. DOCS-9 is a static trace; the run that settles it is in its fix.

### HIST

I read the message and diff stat of all 107 code commits in 01-characterization..02-master-fixes, and the whole diff of about 20 of them: 6ef4310a0, 2331c372b, 0f44ce945, 058b227cb, 052ad5a2b, cf1a8b472 (MCP part), c57c962b1, b1c8bb051, 0dfe5632a, 3f767df9f, 5ffa7cb06, 63621a923, ab73d69a5, f79df06ab, 9462a490a, 2dd1238d5, 8fee08df8 (TestUtils), 19c73c686 and f5d577c69 (CMake). I also read the test parts of 58dd5db2d, 26d835cad and 81565d99d.

  Systematic checks:
  - **Markers in added lines:** every code commit's added lines were scanned for history and defect-ID markers (P2.x, AU.x, master, "no longer", "now", libFuzzer/bugX, "previously"). I also diffed 01-characterization against 02-master-fixes for new comment markers.
  - **Test names:** every test name in each commit message exists in that commit's tree. The only miss is the renamed testOnlyTheLoadedICRendersAPreview, and its message says it was renamed.
  - **Registration:** no commit adds a new test class, so the four-place registration does not apply. Every fix that adds a test slot also changes the class header in the same commit.
  - **Helpers:** the serialization helpers (wiresWithoutPorts, loadErrorOf, currentFormatFile) are present in the commit that uses them.
  - **Strings golden:** each commit that changes tr()/QT_TRANSLATE_NOOP lines also updates the golden, except where the string stays the same: f79df06ab's QObject "Edit waveform" is already there, and 8fe14ce94 and f886dd5ad only move lines.
  - **Python lint:** ruff and pyflakes come out clean on the MCP client tree at c668755b7, 78b494903, 06f095ff0, 48aa16dc7, 0a9d50ac1, bda6ffeb0 and ffec3a38f.
  - **Docs commits:** I sampled eight (cfe6c5dfc, 6690e8a6c, f715cdaf9, 548c56182, 9f9472faf, d12f2cd7c and others) against their diffs. Each message matched; 548c56182's "folded into their fixes" matches how the history was rewritten.
  - **Folding:** the follow-up fixes of the plan's own defects (817815962, e3abeab2e, b1c8bb051, aeda34e55, 845eb0802) are deliberate under the audit's rule that a code fix is a new commit (AU.25 to AU.30), so I did not report them.
  - **Ledger and tip:** I checked the ledger, plan 2 and the later plans so as not to report anything already recorded, and I checked every finding at 05-semantics.

  Not done: I did not read every hunk of the largest commits (8fe14ce94, ffec3a38f, bb63a14af, 13e1e6244, the fuzz-harness rewrites), the binary or golden contents, or CI runs. No builds or runs (as required); claims only a run can settle name the exact run.

## Dispositions

Scope: "All live". Each finding is dispositioned on `02-master-fixes`, where the fixes were made, and the commits are on that branch. The fixes are the branch's own commits, not new ones for this review. Hashes are the 02 copies: `39ff40a28` and `ef5ee3fa4` were rewritten, and their 02 copies are `6c8c163a0` and `791a96a8f`.

How each entry was checked: most are matched to a commit by its subject and the finding's problem, and not re-read against the code, so each is a claim to confirm. Entries marked "checked" were read in the code. Entries marked "not verified" have no disposition yet and are open.

| Finding | Disposition | Commit | Note |
|---|---|---|---|
| DOCS-1 | fixed | `dfbc6d607` | P2.81 now says where its list stops |
| DOCS-2 | fixed (doing) | `ca173b884` | P2.97, P2.98, P2.100 to P2.106 set to `doing`; no green CI run is named for them |
| DOCS-3 | fixed | `ca173b884` | CI runs named from the 2026-10-28 log lines |
| DOCS-4 | fixed | `ca173b884` | P2.103's dated log line added |
| DOCS-5 | fixed | `06e1213ce` | §9 rows for P2.100 to P2.106 in order |
| DOCS-6 | partly | `06e1213ce` | §13 names the later fixes; plans 3, 4 and 7's own 'Depends on' lines are on their branches, pending the restack |
| DOCS-7 | fixed | `df626f089` | six user-facing items added |
| DOCS-8 | fixed | `df626f089` | P2.6 moved to user-facing; P2.5 moved to contributors with the Qt 6.7 note |
| DOCS-9 | fixed | `aa8e02491`, `48de5edfc` | the code restores the dropped columns; §2.33 corrected |
| DOCS-10 | fixed (row added) | `dfbc6d607` | AU.40 records the Set Length and Auto Crop defect; the defect itself is not fixed, and no plan owns it |
| DOCS-11 | fixed | `dfbc6d607` | four harnesses |
| DOCS-12 | fixed | `dfbc6d607` | plan 2c's name for the exception boundaries |
| DOCS-13 | refuted | none | the audits' dates are as recorded |
| DOCS-14 | fixed | `fa48b1d16` | superseded text removed, full stops, a stray pipe escaped |
| DOCS-15 | fixed | `df626f089` | P2.90's note now says what the fix changed |
| EDITOR-1 | fixed | `6fb85fea5` | lock box leaves its tristate state |
| EDITOR-2 | fixed | `ec306402a` | the audio file goes to every selected AudioBox |
| EDITOR-3 | fixed | `8dce3f84a` | undo and redo refill the editor's fields |
| EDITOR-4 | fixed | `196133b63` | multi-selection placeholders and the truth table title follow a language change |
| EDITOR-5 | fixed | `21feb0b29` | leaving the label field by Tab warns about a refused Tx label |
| EDITOR-6 | fixed | `992527f3f` | an element's own trigger is shown as its name |
| EDITOR-7 | fixed | `651bd7c2f` | slot comments name the controls they handle |
| ELEMENT-1 | fixed | `8ff0f5d26` | a rotated element's wires follow its ports when a new picture moves the origin |
| ELEMENT-2 | fixed | `6c8c163a0` | MCP move and IC placement keep a snapped position past int's range |
| ELEMENT-3 | fixed later, on the stack | `3469fc442` (on `02c-exception-boundaries`) | the restore reads its ICs' circuits as a restore, with the fallback flag; not on this branch |
| ELEMENT-4 | fixed | `791a96a8f` | a dial picture smaller than the dial keeps its marks; golden updated in the same commit |
| FUZZ-1 | fixed, compile-check only | `ad5d40730` | fuzz_ic_blob loads beside the circuits; no fuzz round run |
| FUZZ-2 | fixed, compile-check only | `11ead48c5` | the round trip traps when the first save does not reload |
| FUZZ-3 | fixed, compile-check only | `8b5fc8f2f` | coverage rounds build their seeds into their own folder |
| FUZZ-4 | fixed, compile-check only | `e368c2aeb` | ic_registry removes its raw.panda with the other per-input files |
| FUZZ-5 | fixed, compile-check only | `3c814fa01` | checked: copy_panda reads each file's `fileBackedICs` back with `readPreamble` (`FuzzCopyPanda.cpp:80`) |
| FUZZ-6 | fixed, compile-check only | none identified | checked: `FuzzICRegistry.cpp:33` and `:390` state that path B runs only below 170; the commit is not identified |
| FUZZ-7 | fixed, compile-check only | `1e2f9484b` | checked: the stale "IC and Clock unsupported" sentence is gone from `FuzzCodeGen.cpp` |
| HIST-1 | fixed | `aa8e02491`, `297c61dc6` | the undo restores the columns the fill removed |
| HIST-2 | fixed | `6c8c163a0` | the caller's int conversion of a snapped position |
| HIST-3 | fixed | `8cac6173b` | checked: `renderScaledImage` scales before `toSize()` (`CircuitExporter.cpp:60-72`); the SVG nominal size is bounded in `8cac6173b` |
| HIST-4 | fixed | `3835c06c8` | a selected waveform row highlights the element that owns it |
| HIST-5 | fixed, comment only | `6bc1f64ed` | the header names its inputs and the check each reaches; the six bug IDs and the fuzzer are gone |
| HIST-6 | refuted | none | the diagnosis is accurate on this branch |
| IC-1 | fixed | `1a4b2d3cd` | extraction reloads instances from the bytes just written |
| IC-2 | fixed | `602a29e3f` | a file an extraction writes is watched |
| IC-3 | fixed | `5f99e6ff8` | an inline instance's embedded blob resolves its dependencies beside its file |
| IC-4 | fixed | `35f70164a` | a definition with no elements, or past the preview's limit, is not read again |
| MCP-1 | fixed | `f4406ea0a` | an appearance_index beyond int's range is refused |
| MCP-2 | fixed | `fd0eb7be5` | the schema gives the colour enum and the trigger pattern the server enforces |
| MCP-3 | fixed | `223338ca4` | the client refuses non-finite numbers before sending |
| MCP-4 | fixed | `084248417` | list_connections is in the command union |
| MCP-5 | fixed | `691d3dc18` | the stderr drain reads a line past the stream limit |
| MCP-6 | partly | `ff5cb9324` | stdin reading pauses at 256 queued lines on POSIX; the Windows reader is unchanged, a decision |
| MCP-7 | fixed | `eb4544a4e` | the long-response guard measures the compact line the server sends |
| SCENE-PLACE-1 | fixed | `a79f015a8` | the wheel zoom keeps the point under the cursor |
| SCENE-PLACE-2 | fixed | `0e5aca7a2` | the right-to-left horizontal correction |
| SCENE-PLACE-3 | fixed | `0e5aca7a2` | the test compares against the view's own scene rect |
| SCENE-PLACE-4 | fixed | `6c8c163a0` | move_element and instantiate_ic snap, then keep the int range |
| SCENE-PLACE-5 | fixed | `7fa82f068` | a morph shortcut selects the morphed element by its id; checked |
| SCENE-PLACE-6 | fixed, no test | `473481c1e` | the clone drag's hot spot is held inside the ghost image |
| SCENE-PLACE-7 | refuted | none | the commit's format change is recorded elsewhere |
| SCENE-UNDO-1 | superseded | none | the stack's tip no longer has the defect |
| SCENE-UNDO-2 | fixed | `9bb521d60` | a reload keeps a connected output at the value it drives |
| SCENE-UNDO-3 | fixed | `b00e440a1` | every input operation is one undoable command |
| SCENE-UNDO-4 | fixed | `32128438d` | a key typed into the inline label editor is text, not a trigger |
| SCENE-UNDO-5 | fixed | `094fd0fb9` | the duplicate-label test loads the file, not its open tab |
| SCENE-UNDO-6 | fixed (plan) | `425a39b3f` | plan §3.6 says a double-click is recorded; the commit message is unchanged |
| SCENE-UNDO-7 | already fixed | none | no commit on this branch |
| SCENE-UNDO-8 | already fixed | none | no commit on this branch |
| SCENE-UNDO-9 | fixed, no test | `5540c2175` | an operation's before snapshot is written at the header's stream version |
| SERIAL-1 | fixed | `63aea19c7` | a trigger edit holds the key sequence, so undo keeps a key with no text |
| SERIAL-2 | fixed | `63e4d1cc8` | an unknown element type is refused by name, in a valid payload |
| SERIAL-3 | fixed | `063c4f9d2` (test), `73eaee01a` (comment) | the paste test fails with the drop disabled and passes on the fix; the comment states the invariant |
| SERIAL-4 | fixed | `73eaee01a` | checked: `ICLoader.cpp:504-508` states the invariant and keeps the loop as its guard |
| SIM-CODEGEN-1 | fixed | `7be6a8f9f` | checked: `initialize()` records the pause when the timer is stopped (`Simulation.cpp:529-530`) |
| SIM-CODEGEN-2 | fixed | `fec4d002f` | the generators take a channel's Tx by the simulation's position order |
| SIM-CODEGEN-3 | fixed | `fec4d002f` | checked: all four generator sites call `Scene::wirelessTxInputPorts`, and `Simulation.cpp:27` documents the one order |
| SIM-CODEGEN-4 | fixed | `3835c06c8` | the waveform selection handler uses rows, as the save does |
| SIM-CODEGEN-5 | fixed | `aa8e02491` | the combinational fill's undo snapshots the cells it removes |
| SIM-CODEGEN-6 | fixed | none identified | checked: `Priorities.h:118-124` states that the legacy walk mis-classifies pending siblings as feedback; the commit that wrote it is not identified |
| SIM-CODEGEN-7 | fixed later | none | the restart's outputs are reset on the stack, not on this branch |

Tally, by finding (77): 67 fixed, of which some have no test or only a compile check (SCENE-PLACE-6, SCENE-UNDO-9, and the FUZZ items marked compile-check only); 2 partly (DOCS-6, MCP-6); 2 already fixed on this branch with no commit here (SCENE-UNDO-7, SCENE-UNDO-8); 2 fixed later on the stack, not on this branch (SIM-CODEGEN-7, and ELEMENT-3, whose fix is `3469fc442` on `02c-exception-boundaries`); 1 superseded (SCENE-UNDO-1); no open item; 3 refuted (DOCS-13, HIST-6, SCENE-PLACE-7); and none unverified.

No finding is unverified or open now. The defect DOCS-10 describes (Set Length and Auto Crop change the waveform's length with no undo step) is recorded as AU.40 in the ledger; no plan in the stack owns it, so its fix is not made in this review.
