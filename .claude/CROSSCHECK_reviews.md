# Cross-check of the eight branch reviews

A workflow (run `wf_f87a8286-a4d`) cross-checked the reviews in `REVIEW_00_plans.md` to `REVIEW_04_ics_and_format.md`: a second verifier re-derived every one of their findings from scratch, independent of the first; and five units looked across them for duplicates and shared causes, contradictions, the artifacts the restacks left (enumerated over the whole stack, not taken from the reviews), what no review covered, and which later plan each live code defect concerns. Read-only and static.

A finding's final verdict is the two verifiers' when they agree; confirmed against partly is partly; any other disagreement is disputed and listed with both reasons.

## Summary

- Findings: 628; re-verified by the second verifier: 628.
- The second verifier agreed with the first on 606.
- Final verdicts: confirmed 433, partly 171, needs-run 2, refuted 19, disputed 3.

| Branch reviewed | Findings | Confirmed | Partly | Needs a run | Refuted | Disputed | High | Medium | Live at the tip |
|---|---|---|---|---|---|---|---|---|---|
| `00-plans` | 204 | 125 | 65 | 0 | 13 | 1 | 0 | 57 | 153 |
| `01-characterization` | 65 | 44 | 19 | 0 | 1 | 1 | 0 | 7 | 63 |
| `02-master-fixes` | 77 | 56 | 18 | 0 | 3 | 0 | 0 | 21 | 68 |
| `02a-qt-floor` | 53 | 25 | 26 | 1 | 1 | 0 | 0 | 4 | 49 |
| `02b-qt-ceiling` | 48 | 31 | 16 | 0 | 0 | 1 | 0 | 7 | 47 |
| `02c-exception-boundaries` | 57 | 49 | 7 | 1 | 0 | 0 | 2 | 17 | 56 |
| `03-element-types` | 51 | 42 | 9 | 0 | 0 | 0 | 0 | 4 | 47 |
| `04-ics-and-format` | 73 | 61 | 11 | 0 | 1 | 0 | 4 | 18 | 70 |

### First verdict against second

| First \ Second | confirmed | partly | needs-run | refuted | none |
|---|---|---|---|---|---|
| confirmed | 433 | 14 | 1 | 0 | 0 |
| partly | 5 | 152 | 0 | 2 | 0 |
| needs-run | 0 | 0 | 2 | 0 | 0 |
| refuted | 0 | 0 | 0 | 19 | 0 |
| none | 0 | 0 | 0 | 0 | 0 |

### Where the defects that hold were introduced

The branch the second verifier found each defect introduced on (its owner), by the branch whose review reported it. A fix belongs on the owner's branch, the later branches restacked onto it.

| Reviewed | Owner | Findings |
|---|---|---|
| `00-plans` | `00-plans` | 155 |
| `00-plans` | `01-characterization` | 4 |
| `00-plans` | `02-master-fixes` | 3 |
| `00-plans` | `02a-qt-floor` | 3 |
| `00-plans` | `02b-qt-ceiling` | 2 |
| `00-plans` | `03-element-types` | 6 |
| `00-plans` | `05-semantics` | 17 |
| `01-characterization` | `01-characterization` | 60 |
| `01-characterization` | `master` | 3 |
| `02-master-fixes` | `02-master-fixes` | 38 |
| `02-master-fixes` | `master` | 36 |
| `02a-qt-floor` | `00-plans` | 6 |
| `02a-qt-floor` | `02-master-fixes` | 6 |
| `02a-qt-floor` | `02a-qt-floor` | 27 |
| `02a-qt-floor` | `master` | 13 |
| `02b-qt-ceiling` | `02-master-fixes` | 6 |
| `02b-qt-ceiling` | `02a-qt-floor` | 2 |
| `02b-qt-ceiling` | `02b-qt-ceiling` | 31 |
| `02b-qt-ceiling` | `master` | 8 |
| `02c-exception-boundaries` | `02-master-fixes` | 1 |
| `02c-exception-boundaries` | `02a-qt-floor` | 1 |
| `02c-exception-boundaries` | `02c-exception-boundaries` | 41 |
| `02c-exception-boundaries` | `master` | 14 |
| `03-element-types` | `03-element-types` | 47 |
| `03-element-types` | `master` | 4 |
| `04-ics-and-format` | `02c-exception-boundaries` | 1 |
| `04-ics-and-format` | `04-ics-and-format` | 66 |
| `04-ics-and-format` | `master` | 5 |

## The high-severity findings that hold

Severity as the second verifier re-assessed it.

- **02c-exception-boundaries:COMMANDS-1** (confirmed; at the tip: live; owner: master (RegisterBlobCommand::redo -> registerBlob -> makeBlobSelfContained is at master Commands.cpp:1131-1134, ICController.cpp:300/:440); 02c's inventory (1677e9b69, EB.5 rows) wrongly marks it closed): RegisterBlobCommand::redo() can throw, and it has no catch. It calls registerBlob(), which parses the blob (makeBlobSelfContained(): readPreamble/readPandaHeader, the depth cap at ICRegistry.cpp:429, nested file-backed ICs read from disk). Two callers pass raw bytes from a file the user picked, not the application's own snapshot. A file that does not read therefore throws inside QUndoStack::push(), a QtGui frame. Per the inventory's own UNDO row and EB.15, that ends the process on macOS even under the guardedSlot() above it. On Linux and Windows the command also leaks (EB.4: push() owns a comm
- **02c-exception-boundaries:ESCAPES-1** (confirmed; at the tip: live; owner: master (RegisterBlobCommand::redo → registerBlob, and both ICController pushes are the same at master Commands.cpp:1131-1134 and ICController.cpp:300/440); 02c-exception-boundaries left it open while its inventory marks UNDO closed by EB.5): RegisterBlobCommand::redo() can throw, and nothing catches it inside the command, so the throw leaves through QUndoStack::push()/redo(), which are Qt frames. The redo makes the blob self-contained by parsing it, and its file-backed dependencies are read from disk at redo time. Two UI pushes give it file bytes nobody has read first: - ICController::addEmbeddedICFromFile(), the Add Embedded IC button. - ICController::embedICByFile() when the file has no instances, reached by a drop on the embedded-IC drop zone. A picked file that does not parse (for example an empty .panda) throws inside m_undoS
- **04-ics-and-format:FORMAT-03** (confirmed; at the tip: live; owner: 04-ics-and-format (a0b27c6b9)): A change to a nested file N, one that only an outer file O's instances read, reloads O but never refreshes the registry's cached bytes for N. Only reloadFile(O) runs, which invalidates O. The watchFile(nested) call afterwards (line 204) finds N already cached and keeps the old bytes. Consequences: (a) A save after the reload writes N's copy as the new bytes (the outer IC's m_filesRead, read from disk by the internal IC, which has no file cache) with the OLD bytes' hash (copyOf hashes the registry cache). On reopen the hash disagrees with the unchanged file, so a spurious reload and undo step a
- **04-ics-and-format:PINS-01** (confirmed; at the tip: live; owner: 04-ics-and-format, 9f1f197a6 (git log -S 'PinOrder::loadedOrder'). 66abca3c8 still sorts the proxy Nodes (:392).): Before this branch, an IC's runtime pin order sorted the proxy Nodes' ports (ICLoader at 03 and master: `sortPorts(ic.m_internalInputs)`). All Nodes of one boundary element stand at `elm->pos()` and have the same port position (Node.cpp: input (0,16), output (32,16)), so the stable sort kept that element's pins in port-index order. 9f1f197a6 orders the boundary element's own ports instead (PinOrder::pinsOf puts `elm->outputPort(p)` in each PinRef, and ordered() sorts with comparePorts). The tie-break inside one element is now the element's own port positions, x first then y. Those positions ar
- **04-ics-and-format:RELOAD-1** (confirmed; at the tip: live; owner: 04-ics-and-format (f986dec5c, which makes only UpdateBlobCommand restore the captured files)): f986dec5c makes only UpdateBlobCommand restore an IC from its snapshot's files (ICLoader::restoreCapturedFiles, Commands.cpp:1775/1797). Every other restore that reloads a file-backed IC in place still compares the IC against the file on disk and reloads from it when the two differ. That covers DeleteItemsCommand::undo reloading the elements wired to what it deletes (`others`), UpdateCommand undo/redo, ChangePortSizeCommand::undo's readSaved and ICRegistry::rollbackElements. After a reload's undo, the IC holds the old definition v1 while the disk and the registry cache hold v2, so `fileUnchang
- **04-ics-and-format:SHARED-1** (confirmed; at the tip: live; owner: 04-ics-and-format (a0b27c6b9, which added filesToReload's nested path and the post-reload watchFile(nested) loop)): When a nested file changes, the registry's cached copy of that file is never refreshed. onFileChanged() decides whether a change is real by comparing the disk to the cache, and copyOf() uses the same cache for the document copy's hash. The only call to invalidate() is reloadFile(filePath) (ICRegistry.cpp:159). For a nested file with no instances of its own, filesToReload() leaves that file out and reloads only the outer file. The reload's later watchFile(nested) (:201-206) calls cachedFileBytes(), which returns the entry already cached and does not re-read it. The cache therefore keeps the pre

## Disputed findings

The two verifiers disagree; both reasons are given.

### 00-plans:P07-9

- **Finding:** CLAUDE.md does not say this: not on master, not on 00-plans, and not at the tip. It never mentions temporal mode. It states that the simulation is zero-delay with no propagation delays ('No Propagation Delays: Logic gates update instantaneously', 'Delay Model: Zero-delay for logic, real-time for clocks', 'No propagation delays' among the deliberate omissions). Plan 6's documentation step (P6.27) promises only to describe the core and the runner, not such a sentence. The step therefore targets text that does not exist, and misses the passages that will become false once delays are offered.
- **First (partly):** `for r in master 00-plans 05-semantics; do git show $r:CLAUDE.md | grep -n -i temporal; done` returns nothing at any ref. CLAUDE.md has only the zero-delay passages: master lines 118, 120, 153, 169 and 175; 00-plans lines 211, 213, 246, 262 and 268; 05-semantics lines 246, 248, 281, 297 and 303. Plan 6's documentation step does not promise such a sentence either: 00-plans PLAN_06 lines 406-407 say only that CLAUDE.md 'describe[s] the core and the runner', and LEDGER_06 P6.27 has no notes.

  The cited sentence therefore exists nowhere and is promised by nobody. The category is wrong, though: plan 7 edits CLAUDE.md after plan 6 has rewritten its simulation section ('the old engine's descriptions go'), so this is a cross-plan dangling reference, not a fact about master.

  The proposed fix is also not the proper one. It lists master's zero-delay lines, which plan 6's P6.27 rewrite may already change.
- **Second (refuted):** Plan 7 starts from 06-core, after plan 6's P6.27 has rewritten CLAUDE.md. P6.27's evidence row in PLAN_06@00-plans:605 (tip :624) is '`CLAUDE.md` and the developer guide on the core | `cf2ec8fd5`'. `git show cf2ec8fd5 -- CLAUDE.md` adds this line: '+- **Propagation Delays**: Each logic type has one (`propagationDelayParam`), used only by temporal mode, which the core and the runner support and the application does not offer yet'. The same commit also rewrites the 'Delay Model' and 'No propagation delays' lines into functional and temporal forms. So the parenthetical in PLAN_07:189 correctly describes the CLAUDE.md plan 7 will find, the one P6.27's cited rewrite produces. The first verifier said 'promised by nobody', which misses this evidence commit. At most there is a nit: P6.27's prose (PLAN_06:406-408) does not repeat the sentence itself.

### 01-characterization:CI-1

- **Finding:** The pinned appimagetool build no longer exists. go-appimage's rolling 'continuous' release replaced build 951 with 954 on 2026-11-12, before this branch's tip (2026-12-10). So the release workflow's Linux AppImage packaging, on both ubuntu-24.04 and ubuntu-24.04-arm, fails at this wget on the next published release. Nothing warns about it beforehand: deploy.yml runs only on a release or a manual dispatch, so no CI run exercises the pin, and the design ('when that build is replaced, the download fails here') means the breakage is found only when a release is cut.
- **First (confirmed):** The quote is exact at 01-characterization:.github/workflows/deploy.yml lines 196-207: APPIMAGETOOL_BUILD=951, with x86_64/aarch64 SHA-256 pins and wget from the go-appimage 'continuous' release. I re-ran the evidence. `curl -L` on appimagetool-951-x86_64.AppImage and appimagetool-951-aarch64.AppImage both returned 404. `gh api repos/probonopd/go-appimage/releases/tags/continuous` shows updated_at 2026-11-12T19:49:34Z, and the only appimagetool assets are build 954 (x86_64 sha256:eca98d94…492f, aarch64 sha256:f06bd2d3…2e0c), which match the reviewer's digests. The script runs under the default `bash -e` shell, so the wget fails and the AppImage packaging step stops on the next release. The comment above the pin and ledger row P1.37 do expect this ('the download fails when 951 goes and the pin moves'), but P1.37 is marked 'done' and has no open row for moving the pin. Build 951 is now gone, so the move that design calls for is overdue, and it is not a recorded open item. 05-semantics:.github/workflows/deploy.yml:200 still pins 951.
- **Second (needs-run):** Repository side re-derived: `git show 01-characterization:.github/workflows/deploy.yml` lines 196-207 and `git show 05-semantics:...deploy.yml` lines 197-208 pin APPIMAGETOOL_BUILD=951 with the same two digests and wget from go-appimage's 'continuous' release. The comment above it says the download 'fails here' when the build is replaced. Ledger P1.37 (05-semantics LEDGER_01:61) says the same and has no open row for moving the pin. The defect rests on one external fact: that build 951 has gone (404) and 954 replaced it on 2026-11-12. This task forbids network access, so I could not re-run the curl or gh api checks. Both earlier agents report the 404 from their own runs. If that holds, the next release's AppImage step fails loudly at the wget. That is medium, since the design expects the failure and the fix is a one-line pin move. Confirming needs one `curl -sIL` of the 951 URLs.

### 02b-qt-ceiling:HIST-7

- **Finding:** The branch adds code comments that carry defect IDs. The plans' rules say "Comments state live constraints, with no history" (PLAN_rules.md:97), and the task's rule is no comment with history or defect IDs. DragPreview.h:15 (d9a8257eb) cites "(issue #367)". Serialization.cpp:381 (102a27e60) cites "(QTBUG-150081, picked to 6.8)" and the history "until Qt 6.11.3 and 6.12.0 ... it reaches Q_UNREACHABLE". In both, the constraint is already stated without the ID: the compositor behaviour, and the Qt versions affected.
- **First (partly):** The quotes are exact: DragPreview.h:15 "(issue #367)" and Serialization.cpp:381 "(QTBUG-150081, picked to 6.8)", both added on the branch and both still at 05-semantics. The "history" charge does not hold. "until Qt 6.11.3 and 6.12.0 ... picked to 6.8" states which Qt versions the project still accepts (floor 6.8) that are affected, a live constraint, and the reviewer's own fix keeps that wording. On IDs, the plans' rule against "defect IDs in comments" (PLAN_rules.md:146) is under "Rules for every new test". The general rule (line 97) bans only history. App/ already has a standing convention of citing upstream and GitHub tickets in comments, unchanged by this branch: Application.cpp:105 and Application.h:118 (QTBUG-15197), Main.cpp:48 (QTBUG-145847), ICRegistry.cpp:98-100 (QTBUG-15197, issue #525), MainWindow.cpp:420 (issue #525), Serialization.cpp:515 and ToneGenerator.h:70 (issue #453). Judged by the project's own rules and practice, these two comments follow the house style. They count only under the task's broader "no defect IDs" wording, which makes them a nit at most. If that rule is applied, it would have to be applied to the existing comments too.
- **Second (refuted):** Both comments exist (05-semantics App/IO/Serialization.cpp:381, App/Scene/DragPreview.h:15). The project's rules do not make them defects. PLAN_rules.md:97 bans only history in comments. The ban on "defect IDs in comments" (line 146) is in the rules for new tests. "until Qt 6.11.3 and 6.12.0 ... picked to 6.8" states which still-supported Qt versions are affected, a live constraint given the 6.8 floor. App already cites upstream and issue tickets in comments: `git grep -E 'QTBUG-[0-9]+|issue #[0-9]+' 8f59a74aa -- App` gives 8 hits on master. The first verifier called it a nit at most, needing no change. I classify it as not a defect.

## Duplicates and shared causes

### DUPES-D63: Opening an unreadable .panda from the command line in GUI mode quits the application (duplicate; high)

- **Findings:** 02c-exception-boundaries:ESCAPES-4, 02c-exception-boundaries:UIREPORT-5
- **Statement:** MainWindow::loadPandaFile rethrows, and main()'s catch returns 1 before app.exec(). This is how a double-clicked file arrives.
- **Evidence:** `git show 05-semantics:App/Main.cpp | grep -n ...` shows 445 `window->loadPandaFile(inputFile);`, 447 `} catch (const std::exception &e) {`, 456 `return 1;` and 459 `return app.exec();`.
- **Owner:** 02c-exception-boundaries
- **Action:** In GUI mode, report and continue into app.exec(), on 02c (the EB.6 open-path commit), then restack.

### DUPES-D64: RegisterBlobCommand::redo() can throw through QUndoStack::push() for user-picked file bytes (duplicate; high)

- **Findings:** 02c-exception-boundaries:ESCAPES-1, 02c-exception-boundaries:COMMANDS-1
- **Statement:** redo() parses the blob (makeBlobSelfContained). Two ICController pushes pass raw file bytes, so a file that does not read throws through a Qt frame, which ends the process on macOS.
- **Evidence:** Both findings trace ICController::addEmbeddedICFromFile and embedICByFile into `new RegisterBlobCommand(...)`. `git log -S 'class RegisterBlobCommand'` gives d002e2320 (master). The boundary rule is 02c's (EB.5/EB.15).
- **Owner:** 02c-exception-boundaries
- **Action:** Validate with selfContainedBlob() inside the guarded slot before the push, on 02c, then restack.

### DUPES-D88: A document whose IC file changed into something unreadable no longer opens, though its copy loaded (duplicate; high)

- **Findings:** 04-ics-and-format:FORMAT-06, 04-ics-and-format:EMBED-02, 04-ics-and-format:BUILD-03
- **Statement:** reloadChangedFileCopies() calls reloadFile() outside any catch, and reloadFile rolls back and rethrows, so WorkSpace::load fails.
- **Evidence:** In `git show 05-semantics:App/Scene/ICRegistry.cpp | sed -n 156,240p`, reloadChangedFileCopies (from 211) calls reloadFile with no try, and reloadFile rethrows at 194. `git log -S reloadChangedFileCopies` gives 81636b9ba (04).
- **Owner:** 04-ics-and-format
- **Action:** Catch per file in reloadChangedFileCopies, keep the copy and report it, in 81636b9ba on 04.

### DUPES-D03: P1.40-P1.42 done with no CI run recorded (duplicate; medium)

- **Findings:** 01-characterization:HIST-6, 01-characterization:DOCS-13
- **Statement:** P1.40 (974dadd04, d3491cfde), P1.41 (b9af5e0df, which removes QT_FORCE_STDERR_LOGGING from CI steps) and P1.42 (8651e562a) are marked done. No green CI run is recorded after P1.29's run on 26e08f319.
- **Evidence:** `git show 05-semantics:.claude/LEDGER_01_characterization.md | grep -n 26e08f319` gives only line 206 (the 2026-10-24 slice-5 run). The P1.29 row cites runs 40057514077/000/022 on the slice's first record. No later run is cited.
- **Owner:** 01-characterization
- **Action:** Record a green CI run on 01-characterization's tip in the ledger (a slice row covering P1.40-P1.42), then restack.

### DUPES-D09: run()/runFitted() assert only the probe's own counter arithmetic (duplicate; medium)

- **Findings:** 01-characterization:DOCS-11, 01-characterization:PERF-3, 01-characterization:HIST-9
- **Statement:** The only checks added for the baseline's run phases compare probe.now - start with kRunTicks*kTickStep. Only phaseRun's own loop changes that value, so the checks cannot fail.
- **Evidence:** `git show 05-semantics:Tests/Perf/TestPerfProbe.cpp | sed -n 370,400p` shows `QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep);` twice, and no other check on the simulation.
- **Owner:** 01-characterization
- **Action:** In d3491cfde on 01-characterization, assert what the phase depends on (for example clocks flipped or outputs changed), break it once, then restack.

### DUPES-D15: The status-to-bool port readers were not all converted, so TestElementLogic still passes on Unknown (duplicate; medium)

- **Findings:** 00-plans:P01-6, 01-characterization:INFRA-1
- **Statement:** Plan 1 §4.4 converted only TestUtils' three readers instead of enumerating the pattern. TestElementLogic still compares `outputValue() == Status::Active` with an expected bool, so an Unknown or Error output passes a row that expects false. The plan-side finding is the same defect seen from 00-plans.
- **Evidence:** `git show 05-semantics:Tests/Unit/Logic/TestElementLogic.cpp | grep -n '== Status::Active'` gives 756: `QCOMPARE(notGate.outputValue() == Status::Active, expected);`. The same line is at 01-characterization:...:687.
- **Owner:** 01-characterization
- **Action:** In 0341f5bde (the port-reader conversion) on 01-characterization, enumerate `== Status::Active` in Tests/ and convert every reader to a status comparison, then restack.

### DUPES-D16: PLAN_rules' 'nothing landed is rewritten' lead-in contradicts its own body (duplicate; medium)

- **Findings:** 00-plans:P02-15, 00-plans:XOWN-4, 00-plans:P02a-6, 01-characterization:DOCS-1
- **Statement:** At 00-plans, the rule that a landed plan is never rewritten conflicted with plan 2's 'New defects' rows and plan 2a's pitfall. c1098e073 rewrote the body so that a landed plan is rewritten when work belongs to it, but left the bold lead-in saying the opposite.
- **Evidence:** `git show 05-semantics:.claude/PLAN_rules.md | sed -n 116,121p`: line 116 reads '**Each commit correct from its first line; nothing landed is rewritten.**' and line 121 reads 'A plan that has landed is rewritten too when work belongs to it'. `git show c1098e073 -- .claude/PLAN_rules.md` replaces '-...is never rewritten' with '+...is rewritten too'.
- **Owner:** 01-characterization
- **Action:** Fix the lead-in in c1098e073 on 01-characterization (introduced at 00-plans a5ce9d87f/eda363c41), then restack 02 to 05.

### DUPES-D24: Plans 3 and 9 both claim the element change funnel (duplicate; medium)

- **Findings:** 00-plans:P09-1, 00-plans:XOWN-2, 00-plans:XFWD-9
- **Statement:** Plan 3's P3.11 built Element::changed(ElementChanges), the change batch, the listener and TestElementChanges. Plan 9's §2.7 and P9.10 still present 'One change funnel' as new work.
- **Evidence:** `git show 05-semantics:.claude/PLAN_09_editor.md | grep -n 'One change funnel'` gives 272 '### 2.7 One change funnel and the document listener' and 458 '| P9.10 | One change funnel...'.
- **Owner:** 03-element-types
- **Action:** Reduce P9.10 to the document listener built on plan 3's funnel, in PLAN_09/LEDGER_09 on 03-element-types (the plan that made it stale), then restack.

### DUPES-D26: Plans 9 and 10 never name QC.1's drag ghost (DragPreview, a pixmap item at the top z) (duplicate; medium)

- **Findings:** 00-plans:P09-8, 00-plans:XFWD-12, 00-plans:P10-2
- **Statement:** 02b's QC.1 added a drag-ghost item to the scene. Plan 9's overlay and stacking lists, and plan 10's overlays and draw order, omit it, and P9.22 deletes the scene items.
- **Evidence:** `git show 05-semantics:.claude/PLAN_09_editor.md | grep -n 'DragPreview\|drag ghost'` finds nothing. `git show 05-semantics:.claude/PLAN_10_gpu_canvas.md | grep -n 'DragPreview\|ghost'` finds nothing.
- **Owner:** 02b-qt-ceiling
- **Action:** Add the ghost to PLAN_09 §1.2/§2.10 and PLAN_10 §2.8 on 02b-qt-ceiling (d9a8257eb made them stale), then restack.

### DUPES-D27: Plan 6 powers every clock on HIGH, against P5.D36 (a clock's delay is a phase) (duplicate; medium)

- **Findings:** 00-plans:P06-1, 00-plans:XFWD-5
- **Statement:** Plan 5 ruled that a clock's delay is a phase, so some clocks power on LOW. Plan 6's slot power-on and P6.6 still power every clock on HIGH, and no row takes P5.7f.
- **Evidence:** PLAN_06:126 says 'power-on value of every slot (... a clock HIGH ...)'. PLAN_05:272 says 'A clock's delay d ... is a phase (P5.D36)'. Both are from `git show 05-semantics:...`.
- **Owner:** 05-semantics
- **Action:** Add P5.D36 to PLAN_06 §2.5/P6.6 on 05-semantics (the plan in progress made the decision).

### DUPES-D30: Plan 6 deletes 'Error-first folds' that plan 5 rewrote into the live tag-rule logic (duplicate; medium)

- **Findings:** 00-plans:P06-4, 00-plans:XFWD-2
- **Statement:** The folds now follow plan 5's tag rule and are called by KernelLogic. Deleting them as dead Error-first folds would remove live logic.
- **Evidence:** `git show 05-semantics:.claude/PLAN_06_core.md | grep -n Error-first` gives line 65 and line 623 '| The switch; the Error-first folds removed |'.
- **Owner:** 05-semantics
- **Action:** Revise §1.3 and the deletion list on 05-semantics.

### DUPES-D32: Plan 8's testbench clock rule always powers on HIGH, against P5.D36 (duplicate; medium)

- **Findings:** 00-plans:P08-7, 00-plans:XFWD-6
- **Statement:** PLAN_08 says clocks are 'HIGH at an even edge count, edges at the shift plus k half periods', which contradicts the phase rule.
- **Evidence:** `git show 05-semantics:.claude/PLAN_08_export.md | grep -n 'even edge count'` gives line 130.
- **Owner:** 05-semantics
- **Action:** Rewrite the rule from P5.D36 on 05-semantics.

### DUPES-D40: The floor plan says a 6.8 floor needs neither Qt 6.7.3 fix, but P2.34 measured the buzzer crash on 6.8.3 (duplicate; medium)

- **Findings:** 02a-qt-floor:CODE-3, 02a-qt-floor:PLAN-1, 02a-qt-floor:COMPLETE-4
- **Statement:** PLAN_02a:127 and QF.D1:246 say a 6.8 floor does not need the two 6.7.3 fixes. Plan 2's P2.34 measured otherwise.
- **Evidence:** PLAN_02a:127-128 reads '...two Qt 6.7.3 fixes and blur masks for it, which a 6.8 floor does not'. LEDGER_02:59 (P2.34) reads '...the buzzer's crash does, SIGSEGV in five TestBuzzer runs of five ... So the floor needs P2.6's fix'. Origin: d69d9edc1 (00-plans).
- **Owner:** 00-plans
- **Action:** Correct PLAN_02a §1.6/QF.D1 on 02a-qt-floor, then restack.

### DUPES-D41: The buzzer teardown comment names only Qt 6.7, so under the 6.8 floor it reads as a dead workaround (duplicate; medium)

- **Findings:** 02a-qt-floor:CODE-1, 02a-qt-floor:COMPLETE-3, 02a-qt-floor:HIST-6
- **Statement:** The sink-before-generator order is needed on 6.8.3 (P2.34), but the comment names only Qt 6.7. Plan 3 moved the comment, unchanged, to AudioService.h.
- **Evidence:** 02a:Buzzer.h:38-39 reads 'Qt 6.7's sink touches its source device as it is destroyed'. `git grep -n 'Qt 6.7' 05-semantics -- App` gives AudioService.h:80 with the same reason. Origin: 4ef5355bd (02-master-fixes).
- **Owner:** 02a-qt-floor
- **Action:** Name 6.8.3 as well in Buzzer.h on 02a-qt-floor. The restack carries it through plan 3's move to AudioService.h.

### DUPES-D43: The documented aqt route never gets CMake 3.27, which Ubuntu 22.04 and Debian 12 do not ship (duplicate; medium)

- **Findings:** 00-plans:P02a-1, 02a-qt-floor:USERDOCS-1, 02a-qt-floor:CI-1, 02a-qt-floor:COMPLETE-5
- **Statement:** BUILD.md sends Debian 12 and Ubuntu 22.04/24.04 users to the aqt recipe, and CMakeLists requires CMake 3.27. Neither the recipe nor CONTRIBUTING installs a CMake that new, and fresh-deps installs CMake itself, so CI cannot see the gap.
- **Evidence:** `git show 05-semantics:CMakeLists.txt` line 5 reads 'cmake_minimum_required(VERSION 3.27...3.31)'. BUILD.md:21-28's apt and aqt lines contain no cmake. 02a:fresh-deps.yml:62 and :109 run 'apt-get install -y cmake ninja-build'. Master's BUILD.md also never installed CMake.
- **Owner:** 02a-qt-floor
- **Action:** Add `pip install 'cmake>=3.27'` to the recipe (and its CI copy) in 74b20a4f9 on 02a-qt-floor, then restack.

### DUPES-D53: QC.D4's 'back to an aqtinstall release' and §7's 'take 6.12.1' have no ledger row (duplicate; medium)

- **Findings:** 02b-qt-ceiling:BUILD-4, 02b-qt-ceiling:PLAN-3
- **Statement:** The two follow-ups are prose only, so CI stays pinned to an unreleased aqtinstall commit with nothing tracking it.
- **Evidence:** PLAN_02b:111 reads '...a release carries the fix, CI goes back to a release'. Line 131 reads '6.12.1 is taken when it ships'. `grep -n -i '6.12.1\|back to a release'` on the tip LEDGER_02b finds no row.
- **Owner:** 02b-qt-ceiling
- **Action:** Add two open rows to LEDGER_02b on 02b-qt-ceiling, then restack.

### DUPES-D54: wasm.yml and deploy.yml, changed for 6.12.0, never ran, and no row says so (duplicate; medium)

- **Findings:** 02b-qt-ceiling:BUILD-1, 02b-qt-ceiling:COMPLETE-2, 02b-qt-ceiling:PLAN-2
- **Statement:** 1295a5fe6 moved the WebAssembly build (Emscripten 3.1.70 to 5.0.5, wasm_multithread) and the releases to 6.12.0. QC.2 is done with no run or open row for either workflow.
- **Evidence:** `git show 1295a5fe6 --stat` lists deploy.yml (15 lines) and wasm.yml (16 lines). `grep -n -i 'wasm\|deploy.yml\|emscripten'` on the tip LEDGER_02b gives only QC.2a's zlib row (18), with no run.
- **Owner:** 02b-qt-ceiling
- **Action:** Run both workflows by hand on 02b-qt-ceiling and record the runs (or add open rows) in LEDGER_02b, then restack.

### DUPES-D56: The AUR PKGBUILD does not declare zlib, which the binary now links directly (duplicate; medium)

- **Findings:** 02b-qt-ceiling:LOADER-3, 02b-qt-ceiling:BUILD-5
- **Statement:** Since 102a27e60, wiredpanda links ZLIB::ZLIB on Linux. The AUR depends= still lists only the Qt packages.
- **Evidence:** `git show 05-semantics:Packaging/AUR/PKGBUILD | grep -n depends` gives 9 "depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')". `git log -S 'find_package(ZLIB REQUIRED)'` gives 102a27e60 (02b).
- **Owner:** 02b-qt-ceiling
- **Action:** Add 'zlib' in 102a27e60 on 02b-qt-ceiling, then restack.

### DUPES-D58: MCP move_element and instantiate_ic still qRound() an unbounded snapped double to int (undefined behaviour) (duplicate; medium)

- **Findings:** 02-master-fixes:ELEMENT-2, 02-master-fixes:SCENE-PLACE-4, 02-master-fixes:HIST-2
- **Statement:** c57c962b1 made snapToGrid() keep large positions in floating point. Both MCP handlers then convert the result to int with qRound, and validation rejects only NaN and inf.
- **Evidence:** `git grep -n qRound 05-semantics -- MCP/Server/Handlers/ElementHandler.cpp MCP/Server/Handlers/ICHandler.cpp` gives ElementHandler.cpp:436-437 `qRound(snapped.x())` and ICHandler.cpp:156-157. `git log -S` gives cf1a8b472 (02-master-fixes).
- **Owner:** 02-master-fixes
- **Action:** Keep the positions as double, or bound them, in cf1a8b472 on 02-master-fixes, then restack.

### DUPES-D59: The BeWavedDolphin selection handler indexes input elements by table row (rows are per port) (duplicate; medium)

- **Findings:** 02-master-fixes:SIM-CODEGEN-4, 02-master-fixes:HIST-4
- **Statement:** 6ef4310a0 fixed this pattern in saveToTxt only. A multi-port input shifts the selection.
- **Evidence:** `git show 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp | grep -n 'm_inputs.at(index.row())'` gives line 255. `git log -S` gives ec41c16c6 (master).
- **Owner:** master
- **Action:** Fix it on 02-master-fixes, beside 6ef4310a0 (a plan 2 row under 'New defects'), then restack.

### DUPES-D60: Undoing a combinational fill that shrinks the grid does not restore the truncated columns' values (duplicate; medium)

- **Findings:** 02-master-fixes:SIM-CODEGEN-5, 02-master-fixes:DOCS-9, 02-master-fixes:HIST-1
- **Statement:** setLength(truthTableSize) runs before snapshotCells(), so the cells removed by the shrink are never captured.
- **Evidence:** `git show 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp | sed -n 640,665p` shows `setLength(truthTableSize, false);` before `snapshotCells(allCellIndexes(m_inputPorts, m_model->columnCount()))`. `git log -S 'const int columnsBefore'` gives f79df06ab (02-master-fixes).
- **Owner:** 02-master-fixes
- **Action:** Snapshot all cells before the resize in f79df06ab on 02-master-fixes, then restack.

### DUPES-D62: The inventory check misses std::rethrow_exception, so Scene::throwCommandFailure has no row (duplicate; medium)

- **Findings:** 02c-exception-boundaries:INVENTORY-1, 02c-exception-boundaries:UIREPORT-7, 02c-exception-boundaries:ESCAPES-3
- **Statement:** The check's pattern `\bthrow\b` cannot match inside 'rethrow_exception'. Two real throw sites added by 02c are therefore unlisted while CI passes.
- **Evidence:** check_exception_inventory.py:40 uses `re.compile(r"\bthrow\b|...")`. `git grep -n rethrow_exception 05-semantics -- App MCP` gives Scene.cpp:729 and Workspace.cpp:837. `grep -c throwCommandFailure` on the tip EXCEPTION_INVENTORY gives 0.
- **Owner:** 02c-exception-boundaries
- **Action:** Extend the pattern in f780a8620 and add the rows in c32f50630 on 02c, then restack.

### DUPES-D65: An UpdateCommand that drops on push leaves the caller's change applied, with no undo step (duplicate; medium)

- **Findings:** 02c-exception-boundaries:COMMANDS-2, 02c-exception-boundaries:ELEMENTS-1
- **Statement:** Callers change the live elements before constructing UpdateCommand. When the first redo() drops, CommandUtils::drop leaves the elements changed, while the UI or MCP reports failure.
- **Evidence:** Commands.cpp:593 at the tip: '...because the change has already been applied by the time construction runs.' `git log -S 'void drop(QUndoCommand *command, Scene *scene)'` gives c32f50630 (02c).
- **Owner:** 02c-exception-boundaries
- **Action:** On a push-time drop, restore the 'before' snapshot (or push before mutating), in c32f50630 on 02c, then restack.

### DUPES-D70: From the inventory check's own commit, f780a8620, onward, 02c's commits fail that check (duplicate; medium)

- **Findings:** 02c-exception-boundaries:PLAN-4, 02c-exception-boundaries:HIST-1, 02c-exception-boundaries:HIST-2
- **Statement:** Restacks onto later plan-2 commits moved lines without re-lining the rows. b11a69787's message says the check passes when it does not.
- **Evidence:** On an exported tree of f780a8620, `python3 -I Scripts/check_exception_inventory.py` exits 1 ('...move or remove the row of each site that moved or went').
- **Owner:** 02c-exception-boundaries
- **Action:** Re-line the inventory inside each commit that moves a site (fold) on 02c, check every commit, then restack.

### DUPES-D71: From 25901d224 onward, 03's commits fail the exception-inventory check; only appended docs commits fix it (duplicate; medium)

- **Findings:** 03-element-types:HIST-01, 03-element-types:BUILD-2, 03-element-types:DESCRIPTOR-1, 03-element-types:EDIT-2
- **Statement:** Plan 3's code commits moved inventory sites without moving the rows: 25901d224 for the ICRegistry rows, cf73bde76 for the Commands catch rows. The rows are put right only by docs commits at the end.
- **Evidence:** On an exported tree of 25901d224, `python3 -I Scripts/check_exception_inventory.py` exits 1. `git show 25901d224 --stat | grep -c ICRegistry.cpp` gives 0, and `git show 25901d224:App/Scene/ICRegistry.cpp | grep -n guardedSlot` gives 104 while the commit rewrites the rows to :96.
- **Owner:** 03-element-types
- **Action:** Fold the re-lines into the commits that move sites on 03, then restack.

### DUPES-D72: b6d0f855a left 'ElementEditor C6/C7' in the strings golden; docs commit 8a98e3127 removed them, mislabelled (duplicate; medium)

- **Findings:** 03-element-types:GOLDENS-1, 03-element-types:HIST-02, 03-element-types:BUILD-1, 03-element-types:GOLDENS-2, 03-element-types:PLAN-1
- **Statement:** The Tone-box removal took 7 of its 9 strings out of the golden, so the strings test fails until a later restack-record commit removes C6/C7. That commit's message calls the change plan 2's 'Change appearance' removal.
- **Evidence:** `git show b6d0f855a -- .../strings.txt` removes A6, B6, D6, E6, F6, G6 and Tone:, only. `git show 8a98e3127 -- .../strings.txt` removes 'ElementEditor C6/C7', and its message says 'loses "Change appearance" (plan 2's removal)'. The tip golden no longer has C6/C7.
- **Owner:** 03-element-types
- **Action:** Fold the C6/C7 removal into b6d0f855a and fix 8a98e3127's message, on 03, then restack.

### DUPES-D82: 9f1f197a6 re-lines the ICLoader inventory rows to :405/:521, one past the sites (:404/:520) (duplicate; medium)

- **Findings:** 04-ics-and-format:PINS-08, 04-ics-and-format:HIST-1
- **Statement:** The inventory check fails from 9f1f197a6 until 52f4cf000 corrects it.
- **Evidence:** `git show 9f1f197a6 -- .claude/EXCEPTION_INVENTORY.md` adds 'ICLoader.cpp:405' and ':521'. `git show 9f1f197a6:App/Element/ICLoader.cpp` has the throw at 404 and the catch at 520. The check script exits 1 on an exported 9f1f197a6 and exits 0 on 52f4cf000 ('124 throw, 53 catch, 94 guardedSlot').
- **Owner:** 04-ics-and-format
- **Action:** Fold 52f4cf000's re-line into 9f1f197a6 on 04.

### DUPES-D87: A changed nested IC file never refreshes the registry's cache, so the guard and the copy's hash go stale (duplicate; medium)

- **Findings:** 04-ics-and-format:EMBED-03, 04-ics-and-format:EMBED-04, 04-ics-and-format:SHARED-1, 04-ics-and-format:FORMAT-03
- **Statement:** onFileChanged(nested) reloads only the outer files through filesToReload, and reloadFile() invalidates only its own argument. The nested entry stays at the old bytes, so the next change can be ignored as 'unchanged' and the document copy's hash is wrong.
- **Evidence:** ICRegistry.cpp at the tip: 112-117 compare against m_fileCache, 121-122 run `for (const auto &file : filesToReload(filePath)) reloadFile(file);`, and 159 is `invalidate(filePath)` for the outer only. Workspace.cpp copyOf() hashes `cachedFileBytes(file)`. `git log -S filesToReload` gives 52f4cf000 (04).
- **Owner:** 04-ics-and-format
- **Action:** Invalidate (or re-read) the reported nested path in onFileChanged, in 52f4cf000 on 04.

### DUPES-D89: Saving with an IC file missing writes an empty hash, losing the saved one (duplicate; medium)

- **Findings:** 04-ics-and-format:FORMAT-02, 04-ics-and-format:EMBED-07
- **Statement:** copyOf() derives the hash from the registry cache, which is empty for a missing file, so open-then-save is not byte-identical and the changed-since-save test breaks.
- **Evidence:** Workspace.cpp:54-57 at the tip: `const QByteArray &read = scene.icRegistry()->cachedFileBytes(file); return ICLoader::packFileCopy(read.isEmpty() ? QByteArray() : ICLoader::fileHash(read), bytes);`.
- **Owner:** 04-ics-and-format
- **Action:** Carry the loaded copy's hash forward when no bytes are cached, on 04 (81636b9ba/52f4cf000).

### DUPES-D91: Pre-4.1 IC records ignore the document's file copies (duplicate; medium)

- **Findings:** 04-ics-and-format:FORMAT-04, 04-ics-and-format:EMBED-01
- **Statement:** Only the QMap branch of IC::loadState calls savedFileCopy(). The pre-4.1 QString branch goes through ICLoader::loadFile from disk, even though the document saves copies for it.
- **Evidence:** `git log -S savedFileCopy 03-element-types..04-ics-and-format -- App/Element/IC.cpp` gives 81636b9ba. The findings cite IC.cpp:179-188 (the old path) and 241-244 (savedFileCopy).
- **Owner:** 04-ics-and-format
- **Action:** Consult the copies in the old-format path too, in 81636b9ba on 04.

### DUPES-D93: A portable save still writes every IC pin's shown, language-dependent name (duplicate; medium)

- **Findings:** 04-ics-and-format:PINS-02, 04-ics-and-format:PLAN-01
- **Statement:** P4.4 and §2.4 say portable streams hold no port names, yet Port::name() now returns a derived, translated name that is written.
- **Evidence:** Both cite ElementSerializer.cpp:150 (keepNames for IC ports) and 66abca3c8's derivation, e.g. 'Display7 A (' + translate("top") + ')'.
- **Owner:** 04-ics-and-format
- **Action:** Do not write derived names in portable streams, in 66abca3c8 on 04.

### DUPES-D94: A snapshot restore into a loaded IC fixes the pins' names, so derivation and language-following stop (duplicate; medium)

- **Findings:** 04-ics-and-format:PINS-03, 04-ics-and-format:PLAN-02
- **Statement:** §2.4's 'the loader gives a saved name only to a port it adds' is not implemented. Element::loadState assigns the saved names to existing ports.
- **Evidence:** Both cite ElementSerializer.cpp:474 and UpdateCommand's InMemorySnapshot reload, with P4.4 marked done.
- **Owner:** 04-ics-and-format
- **Action:** Implement the rule in 66abca3c8 on 04.

### DUPES-D97: The hover preview reloads nested ICs from disk, not from the bytes the instance used (duplicate; medium)

- **Findings:** 04-ics-and-format:SHARED-2, 04-ics-and-format:EMBED-08, 02c-exception-boundaries:IC-3
- **Statement:** renderPreview deserializes the definition with no carried files. Nested ICs therefore come from disk: a nested change is not reflected because the key is (definition, dir), a missing nested file blanks the preview, copies are ignored, and 02c's picture fallback does not reach nested ICs. One fix covers all three: render inside ICLoader::withCarriedFiles(instance's filesRead, restoring=true) and key on those bytes.
- **Evidence:** All three findings cite renderPreview (ICLoader.cpp:517-525) and the key `ICPreviewCache::preview(m_definition, m_previewContextDir)`, and the corrected fixes for SHARED-2, EMBED-08 and IC-3 all prescribe withCarriedFiles.
- **Owner:** 04-ics-and-format
- **Action:** On 04 (2b1a19761/81636b9ba), render from carried files and key on them. Put IC-3's restoring flag in 42a47ad28 on 02c, then restack.

### DUPES-R04: Exception-inventory rows are not re-lined in the commit that moves a site, so CI's check fails across 02c, 03 and 04 (root-cause; medium)

- **Findings:** 02c-exception-boundaries:PLAN-4, 02c-exception-boundaries:HIST-1, 02c-exception-boundaries:HIST-2, 03-element-types:HIST-01, 03-element-types:BUILD-2, 03-element-types:DESCRIPTOR-1, 03-element-types:EDIT-2, 04-ics-and-format:PINS-08, 04-ics-and-format:HIST-1
- **Statement:** One cause: re-lines are done in appended docs commits, and restacks shift lines without re-running the check per commit. This breaks CLAUDE.md's 'updates the rows in the same commit'. One fix: run check_exception_inventory.py on every commit of each restacked branch and fold the re-lines into the moving commits.
- **Evidence:** Exported trees: f780a8620 (02c) exit=1, 25901d224 (03) exit=1, 9f1f197a6 (04) exit=1, 52f4cf000 (04) exit=0.
- **Owner:** 02c-exception-boundaries
- **Action:** Fold per commit on 02c, 03 and 04 in order, restacking each time.

### DUPES-R07: Rows that only a later plan can close make 'landed = every row done or dropped' unreachable (root-cause; medium)

- **Findings:** 00-plans:XOWN-1, 00-plans:P05-1, 00-plans:P06-17, 02b-qt-ceiling:PLAN-1
- **Statement:** One cause: PLAN_rules defines landing as every row done or dropped and has no 'carried' status. P3.26, P4.11, P5.24, P5.27, P6.32 and QC.2b can each close only after later plans or an outside event, yet 02c, 03, 04 and 05 started on top of them. One fix: define a 'carried to plan N' status in PLAN_rules.
- **Evidence:** PLAN_rules:41 at the tip: 'finished: every row done or dropped'. LEDGER_05:109 (P5.24 'Set by plan 6's timing') and :113 (P5.27 'Carried by plan 6'). LEDGER_06:50 (P6.32 'Closed when plan 8 lands'). LEDGER_03:96 (P3.26 'Carried by plan 8'). LEDGER_02b:51 ('QC.2b waits on the merge into `master`').
- **Owner:** 00-plans
- **Action:** Amend PLAN_rules §1 on 00-plans (with the user's ruling) and mark the rows 'carried', then restack.

### DUPES-R12: Rows marked done after the last recorded CI run name no green run (root-cause; medium)

- **Findings:** 01-characterization:HIST-6, 01-characterization:DOCS-13, 02-master-fixes:DOCS-2, 02-master-fixes:DOCS-3
- **Statement:** One cause: items added after a slice's CI record (P1.40-P1.42; P2.97-P2.106, P2.59 and others) were closed with no run, against 'a plan lands only on a green run'. One fix: record a CI run on each branch's tip that covers them.
- **Evidence:** LEDGER_01 has no run after 26e08f319 (line 206). LEDGER_02 rows P2.100, P2.103 and P2.106 contain no run ID (grep empty). P2.97's numbers (41095180466) are the run where the defect was found, not a green run.
- **Owner:** 01-characterization
- **Action:** Record runs on 01 and 02, then restack.

### DUPES-R18: Plan 5's decisions (P5.D22, D34, D36, D37, F1/P5.32, P5.40-42b, P5.25a) never reached the plans 6, 7 and 8 files (root-cause; medium)

- **Findings:** 00-plans:P06-1, 00-plans:XFWD-5, 00-plans:P06-2, 00-plans:XFWD-1, 00-plans:P06-3, 00-plans:XFWD-4, 00-plans:P06-4, 00-plans:XFWD-2, 00-plans:P06-5, 00-plans:P06-10, 00-plans:P06-15, 00-plans:P06-6, 00-plans:P08-7, 00-plans:XFWD-6, 00-plans:P08-6, 00-plans:XFWD-8, 00-plans:P08-4, 00-plans:P07-6, 00-plans:XFWD-15
- **Statement:** One cause: plan 5 decides and builds what plans 6, 7 and 8 assume is still open, and its §9 hand-over is not mirrored in their texts. One fix: one pass on 05-semantics over PLAN_06, PLAN_07 and PLAN_08 against plan 5's decisions.
- **Evidence:** At the tip: PLAN_06:126 'a clock HIGH', :65/:623 'Error-first folds', :371 'as the canvas draws one', :478 P6.25. PLAN_08:130 'HIGH at an even edge count'. LEDGER_07:23 P7.4 cites P5.25. PLAN_05:272 has P5.D36.
- **Owner:** 05-semantics
- **Action:** Fix in one commit on 05-semantics (the plan in progress).

### DUPES-R19: Plans 6, 9 and 9a still claim or ignore work that plan 3 built (root-cause; medium)

- **Findings:** 00-plans:P09-1, 00-plans:XOWN-2, 00-plans:XFWD-9, 00-plans:P09-3, 00-plans:XFWD-10, 00-plans:P09-2, 00-plans:P09-14, 00-plans:P09-4, 00-plans:P06-8, 00-plans:XFWD-3, 00-plans:P09a-2, 00-plans:XFWD-14
- **Statement:** One cause: plan 3 built the change funnel, BodyMeasure, Operations, the include check, the presentation-side ElementPainter, KernelLogic and the shared glyphs and skin, but the later plans' texts were never re-read against it. One fix: a pass on 03-element-types over PLAN_06, PLAN_09 and PLAN_09a.
- **Evidence:** PLAN_09:272/458 'One change funnel'. PLAN_09:143/407 BodyMeasure. PLAN_06 has no KernelLogic (grep empty). PLAN_09a:63/64/69 list f0b494053, 3ed0d5211 and 4e2805ff4 as not done.
- **Owner:** 03-element-types
- **Action:** Update the plans on 03, then restack.

### DUPES-R20: The floor ignores P2.34: the 6.8 floor still needs P2.6's buzzer fix (root-cause; medium)

- **Findings:** 02a-qt-floor:CODE-3, 02a-qt-floor:PLAN-1, 02a-qt-floor:COMPLETE-4, 02a-qt-floor:CODE-1, 02a-qt-floor:COMPLETE-3, 02a-qt-floor:HIST-6
- **Statement:** One cause: plan 2a was written assuming 6.8 needs neither 6.7.3 fix, and P2.34's measurement was never folded back. This produces both the wrong plan claim (§1.6/QF.D1) and the buzzer comment that names only Qt 6.7 (now AudioService.h:80). One fix: correct the plan and the comment from P2.34 on 02a.
- **Evidence:** PLAN_02a:127 '...which a 6.8 floor does not'. LEDGER_02:59 'So the floor needs P2.6's fix'. AudioService.h:80 at the tip: 'which Qt 6.7's sink touches as it is destroyed'.
- **Owner:** 02a-qt-floor
- **Action:** Fix on 02a-qt-floor, then restack (the comment moves with plan 3).

### DUPES-R23: A command pushed after the live change is applied is left applied when its push drops (root-cause; medium)

- **Findings:** 02c-exception-boundaries:COMMANDS-2, 02c-exception-boundaries:ELEMENTS-1, 02c-exception-boundaries:UIREPORT-8
- **Statement:** One cause: UpdateCommand and UpdateBlobCommand are constructed after the caller mutates the scene, and a drop in the first redo() never restores the 'before' state. This hits the inline label editor, MCP set_element_properties and saveChildICBlob, whose push sits outside its rollback. One fix: restore the 'before' snapshot on a push-time drop.
- **Evidence:** Commands.cpp:593 at the tip: 'the change has already been applied by the time construction runs'. CommandUtils::drop is from c32f50630 (02c).
- **Owner:** 02c-exception-boundaries
- **Action:** Fix in c32f50630 on 02c, then restack.

### DUPES-R24: 02c's '...Reports...' tests never check that a report happened (root-cause; medium)

- **Findings:** 02c-exception-boundaries:UIREPORT-6, 02c-exception-boundaries:COMMANDS-6
- **Statement:** One cause: the suite runs with Application::interactiveMode = false, so handleException shows nothing and the tests assert only no-throw and unchanged counts. A swallowing catch passes all of them. One fix: give the tests a report counter (for example, count handleException calls or shown boxes) and assert it.
- **Evidence:** Tests/Common/TestUtils.cpp:105: `Application::interactiveMode = false;`. TestCommands.cpp:2107-2146 asserts only undo counts and QVERIFY_THROWS_EXCEPTION, with no report check.
- **Owner:** 02c-exception-boundaries
- **Action:** Add the report hook and assertions in EB.6/EB.13's commits on 02c, then restack.

### DUPES-R25: renderPreview reads nested ICs from disk with no carried files and no restoring flag (root-cause; medium)

- **Findings:** 04-ics-and-format:SHARED-2, 04-ics-and-format:EMBED-08, 02c-exception-boundaries:IC-3
- **Statement:** See DUPES-D97: one mechanism causes the stale cache key, the ignored copies and the missing nested fallback.
- **Evidence:** The corrected fixes of all three findings prescribe ICLoader::withCarriedFiles around renderPreview.
- **Owner:** 04-ics-and-format
- **Action:** One change on 04, plus the fallback flag in 42a47ad28 on 02c.

### DUPES-R26: An absent IC file is not tracked (m_absentFiles plus a directory watch) unless it is reloadFile's own argument (root-cause; medium)

- **Findings:** 04-ics-and-format:SHARED-3, 04-ics-and-format:EMBED-06
- **Statement:** One cause: watchFile() only calls addPath, and the absent-file handling lives in reloadFile for its own path. Neither a deleted nested file nor a file missing at open is ever watched for its return. One fix: shared absent-handling in watchFile and onFileChanged.
- **Evidence:** ICRegistry.cpp:70-78 at the tip: watchFile is cachedFileBytes() plus `m_fileWatcher.addPath(filePath)`, with no m_absentFiles.
- **Owner:** 04-ics-and-format
- **Action:** Fix on 04 (52f4cf000/81636b9ba).

### DUPES-R27: Reload and undo probes check only port counts, which Element::loadState restores even when the circuit is skipped (root-cause; medium)

- **Findings:** 04-ics-and-format:RELOAD-2, 04-ics-and-format:RELOAD-3
- **Statement:** One cause: the ports are rebuilt from the snapshot regardless of IC::loadState's skip, so port-count probes pass on a wrong circuit. One fix: also assert the definition (bytes, internal element types or a simulated output).
- **Evidence:** Both findings trace Element::loadState's addPort rebuild against the IC::loadState skip (blobUnchanged/fileUnchanged) and the probes at TestICInline.cpp:2053 and TestICRegistry.cpp:231.
- **Owner:** 04-ics-and-format
- **Action:** Strengthen the probes on 04.

### DUPES-R30: Plan 2's int-range overflow fixes each fixed one site instead of enumerating the pattern (root-cause; medium)

- **Findings:** 02-master-fixes:ELEMENT-2, 02-master-fixes:SCENE-PLACE-4, 02-master-fixes:HIST-2, 02-master-fixes:HIST-3, 02-master-fixes:SCENE-PLACE-6
- **Statement:** c57c962b1, fb52bf8ad and 47ca4f7a4 each fixed one instance of 'a finite double past int's range converted to int' (snapToGrid, the clone-drag image, the grid and the preview). Others remain: MCP move/instantiate qRound, export_image's `toSize()`, and cloneDrag's hot spot (superseded). One fix: enumerate qRound, toSize and toPoint over unbounded scene values.
- **Evidence:** `git grep -n qRound 05-semantics -- MCP/...` gives ElementHandler.cpp:436-437 and ICHandler.cpp:156-157. `git grep -n 'toSize()' 05-semantics -- MCP/Server/Handlers/FileHandler.cpp` gives 231 `generator.setSize(sceneRect.size().toSize());`.
- **Owner:** 02-master-fixes
- **Action:** Fix all sites on 02-master-fixes, then restack.

### DUPES-R31: 102a27e60 made zlib a hard dependency without updating README, DEVELOPER_GUIDE or the AUR depends (root-cause; medium)

- **Findings:** 02b-qt-ceiling:LOADER-3, 02b-qt-ceiling:BUILD-5, 02b-qt-ceiling:COMPLETE-3
- **Statement:** One cause and one fix: name zlib wherever the build dependencies are listed.
- **Evidence:** PKGBUILD:9 at the tip: depends=('qt6-base' 'qt6-multimedia' 'qt6-svg'). `git log -S 'find_package(ZLIB REQUIRED)'` gives 102a27e60 (02b). COMPLETE-3 adds README's Requirements and DEVELOPER_GUIDE:84.
- **Owner:** 02b-qt-ceiling
- **Action:** Fix in 102a27e60 on 02b, then restack.

### DUPES-R33: Two plans rely on scheduled workflows on branches that never become the default (root-cause; medium)

- **Findings:** 00-plans:P05-3, 00-plans:P02a-4
- **Statement:** GitHub runs schedules only from the default branch, and nothing merges into master. Plan 5's scheduled fallback (P5.D20, P5.26) and plan 2a's weekly aqt job therefore never fire. One fix: require a manual `gh workflow run --ref` (as PLAN_rules §3 already notes) wherever a plan counts on a schedule.
- **Evidence:** PLAN_rules:113-115 at the tip: '...on a schedule, so a push never runs them; a plan that needs the fresh distro workflow starts it on its branch by hand (`gh workflow run fresh-deps.yml --ref <branch>`).'
- **Owner:** 00-plans
- **Action:** Reword both mitigations on 00-plans, then restack.

### DUPES-R34: The scene rect can fall to or below the viewport after a view resize, undoing f26ea788c's corner-keeping (root-cause; medium)

- **Findings:** 02b-qt-ceiling:VIEW-2, 02b-qt-ceiling:VIEW-4
- **Statement:** One cause: nothing grows the scene when the viewport changes (a window resize, or the scroll bars appearing). One fix: a GraphicsView::resizeEvent override that grows the scene before Qt re-anchors (VIEW-2's corrected fix points to VIEW-4's).
- **Evidence:** `git grep -n resizeEvent 05-semantics -- App/Scene/GraphicsView.h App/Scene/GraphicsView.cpp` finds nothing.
- **Owner:** 02b-qt-ceiling
- **Action:** Add the override in f26ea788c on 02b, then restack.

### DUPES-D01: Plan 1 ledger omits c1098e073, ee4b01fd1, 1a51b1c07, 0b8290989, d4ccbd067 from every Commits column (duplicate; low)

- **Findings:** 01-characterization:CI-2, 01-characterization:DOCS-2, 01-characterization:HIST-1, 01-characterization:PERF-5
- **Statement:** Five commits on 01-characterization (the rendering-baseline record, the CI-checks rule change, the P1.41/P1.42 records and the restack record) appear in no Commits column of LEDGER_01. This contradicts P1.25 and the ledger header ('The Commits column lists every commit of the item').
- **Evidence:** For each hash, `git show 05-semantics:.claude/LEDGER_01_characterization.md | grep -c <h>` gives 0, and `git merge-base --is-ancestor <h> 01-characterization` succeeds for all five.
- **Owner:** 01-characterization
- **Action:** List them (c1098e073 under P1.40, the record commits under their rows) in LEDGER_01 on 01-characterization, then restack 02 to 05.

### DUPES-D02: P1.29's CI-run hash re-mapped 26e08f319 to 919300571 inside code commit 974dadd04 (duplicate; low)

- **Findings:** 01-characterization:DOCS-4, 01-characterization:PERF-9, 01-characterization:HIST-3
- **Statement:** A restack re-map rewrote P1.29's CI-run citation to a copy CI never ran on. The edit sits unmentioned in feat commit 974dadd04, and the log line 206 still says 26e08f319.
- **Evidence:** `git show 974dadd04 -- .claude/LEDGER_01_characterization.md` changes the P1.29 row from 26e08f319 to 919300571 (stat: LEDGER_01 2 +-). At the tip, LEDGER_01:206 still reads 'green on CI at `26e08f319`', and 26e08f319 is not an ancestor of 01-characterization.
- **Owner:** 01-characterization
- **Action:** Restore 26e08f319 in P1.29 (CI-run hashes are kept by the restack rule) and drop the ledger hunk from 974dadd04 by folding, on 01-characterization, then restack.

### DUPES-D04: LEDGER_01:97 cites the off-branch copy a889067e6 instead of c294bc9fa (duplicate; low)

- **Findings:** 01-characterization:SCENE-6, 01-characterization:DOCS-3, 01-characterization:HIST-4
- **Statement:** The 2026-10-22 log entry names the plan-correction commit by a pre-rebase hash. The 2026-12-10 re-map should have rewritten it to c294bc9fa.
- **Evidence:** a889067e6 is cited once in the tip LEDGER_01 (line 97), and `merge-base --is-ancestor a889067e6 01-characterization` fails. c294bc9fa is cited and is on the branch.
- **Owner:** 01-characterization
- **Action:** Replace a889067e6 with c294bc9fa in LEDGER_01 on 01-characterization, then restack.

### DUPES-D05: Plan 1 says it makes one production change, but it also adds Simulation::setTimeSource (duplicate; low)

- **Findings:** 01-characterization:HIST-5, 01-characterization:APP-1, 01-characterization:DOCS-6
- **Statement:** PLAN_01's intro (line 6) and P1.D4 (line 419) say plan 1 changes the application in one place, the element count. The branch also adds a production API, Simulation::setTimeSource/TimeSource (974dadd04).
- **Evidence:** `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n 'one place\|one production change'` gives lines 6 and 419. `git grep -n setTimeSource 01-characterization -- App` finds Simulation.cpp:61 and Simulation.h:115.
- **Owner:** 01-characterization
- **Action:** Revise PLAN_01's intro, §4.1 and P1.D4 on 01-characterization to name the time source, then restack.

### DUPES-D06: P1.D7 says every fix to master precedes the goldens, but P1.41 and P1.42 come after them (duplicate; low)

- **Findings:** 01-characterization:CI-3, 01-characterization:DOCS-7
- **Statement:** PLAN_01 §4.6 and P1.D7 say each fix was placed before the goldens. b9af5e0df (P1.41) and 8651e562a (P1.42) are after the goldens.
- **Evidence:** `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n 'placed before the goldens'` gives line 321 '(P1.D7)'. Per both findings, the two commits are at the branch's end, after the goldens.
- **Owner:** 01-characterization
- **Action:** Reword P1.D7 and §4.6 on 01-characterization (or move the two commits before the goldens), then restack.

### DUPES-D07: Tests/README.md's probe section misses the run/runfit phases and baseline/[tree] usage (duplicate; low)

- **Findings:** 01-characterization:APP-2, 01-characterization:DOCS-12, 01-characterization:PERF-4, 01-characterization:HIST-8
- **Statement:** d3491cfde added the run and runFitted phases and the script's baseline mode and [tree] argument without updating the README written by 790c6ec72.
- **Evidence:** `git show 05-semantics:Tests/README.md | grep -n -i 'runfit\|baseline'` finds no phase entry. Line 313 still gives the usage as `Scripts/profile_probe.sh <phase|all|extents> [file.panda]`.
- **Owner:** 01-characterization
- **Action:** Fold the README update into d3491cfde on 01-characterization, then restack.

### DUPES-D08: TestPerfProbe.h says the run takes about 20 seconds (gpu-canvas's time) (duplicate; low)

- **Findings:** 01-characterization:APP-3, 01-characterization:DOCS-8
- **Statement:** The class comment gives the gpu-canvas run time. The ledger measures 80 to 112 s on master's code, before run/runFitted were added.
- **Evidence:** `git show 05-semantics:Tests/Perf/TestPerfProbe.h | grep -n 'about 20'` gives 13: 'its run takes about 20 seconds'. `git log -S` on that text gives 790c6ec72 (01-characterization).
- **Owner:** 01-characterization
- **Action:** Fix the comment in 790c6ec72 (or d3491cfde) on 01-characterization, then restack.

### DUPES-D10: A TestIc comment cites plan 5 and decision P5.D17 (duplicate; low)

- **Findings:** 01-characterization:SIM-4, 01-characterization:INFRA-3, 01-characterization:HIST-7
- **Statement:** 0341f5bde puts a later plan, a decision ID and a measurement history into a test comment, which the comments rule forbids.
- **Evidence:** `git grep -n 'P5.D17' 05-semantics -- Tests/Integration/TestIc.cpp` gives 456: '(plan 5 reads that pin as Unknown, P5.D17). Measured: ...'. `git log -S P5.D17` gives 0341f5bde (01).
- **Owner:** 01-characterization
- **Action:** Restate it as the live constraint in 0341f5bde on 01-characterization, then restack.

### DUPES-D11: The WireGeometry goldens have no stale-golden check (duplicate; low)

- **Findings:** 01-characterization:SCENE-3, 01-characterization:HIST-11
- **Statement:** The 84 WireGeometry goldens have no check that each still matches a fixture and edit. testEveryGoldenHasACircuit walks only the SceneSnapshot goldens.
- **Evidence:** `git grep -n WireGeometry 05-semantics -- Tests/Integration/TestSceneSnapshot.cpp` gives only the compare sites (532-533). The EveryGolden slots are TestSceneSnapshot.cpp:453, IcPreview, Pointer, Stacking and Trace, and none covers WireGeometry.
- **Owner:** 01-characterization
- **Action:** Add the check in a9812ce86 on 01-characterization, break it once, then restack.

### DUPES-D12: The SavedPayload goldens have no stale-golden check (duplicate; low)

- **Findings:** 01-characterization:INFRA-2, 01-characterization:SCENE-2
- **Statement:** TestFiles::testSavedPayload's rows come from the inputs that exist, so a removed input leaves its .payload golden compared with nothing.
- **Evidence:** `git grep -n 'EveryGoldenHas' 05-semantics -- Tests` lists no TestFiles slot. TestFiles.cpp:184-225 builds rows from the inputs and reads Integration/SavedPayload/.
- **Owner:** 01-characterization
- **Action:** Add TestFiles::testEveryPayloadGoldenHasAnInput in the SavedPayload commit (d3981002a) on 01-characterization, break it once, then restack.

### DUPES-D13: TestSceneSnapshot.h lists only P1.12's snapping paths, not the seven P1.12a added (duplicate; low)

- **Findings:** 01-characterization:SCENE-5, 01-characterization:HIST-10
- **Statement:** The class comment stops at the original set. It omits duplicate, clone-drop, add-without-drag, split and the three MCP paths that the folded P1.12a fixup tests.
- **Evidence:** `git show 05-semantics:Tests/Integration/TestSceneSnapshot.h | sed -n 8,22p` lists 'the aligns, distributes, rotations, flips, a move, two nudges, a drag, a drop from the palette and a paste' and no MCP path.
- **Owner:** 01-characterization
- **Action:** Update the comment in 9bb21c92c on 01-characterization, then restack.

### DUPES-D14: 5cb743366's message predates its folded P1.17a fixup (duplicate; low)

- **Findings:** 01-characterization:HIST-2, 01-characterization:PROPS-4
- **Statement:** The message says the lupdate target extracts over wiredpanda and wiredpanda_lib. The committed code collects every translation source target.
- **Evidence:** `git show 5cb743366 --format=%B -s` line 3 says 'qt_add_lupdate over wiredpanda and wiredpanda_lib'. `git show 5cb743366 -- CMakeLists.txt` adds `qt_collect_translation_source_targets(source_targets)`.
- **Owner:** 01-characterization
- **Action:** Reword 5cb743366's message on 01-characterization, then restack.

### DUPES-D17: Plan 2's §9 heading speaks of pull requests (fixed later) (duplicate; low)

- **Findings:** 00-plans:P02-16, 00-plans:XOWN-7
- **Statement:** At 00-plans, §9 was titled 'Pull requests and the goldens each touches', which contradicts the stacking rules.
- **Evidence:** `git show 00-plans:.claude/PLAN_02_master_fixes.md | grep -n '^## 9'` gives 392 'Pull requests and the goldens each touches'. At 05-semantics, line 837 reads 'The fixes and the goldens each touches'.
- **Owner:** 00-plans
- **Action:** None at the tip; it was already fixed. Record both as one finding.

### DUPES-D18: PLAN_06 says plan 9 starts from a master holding the core (duplicate; low)

- **Findings:** 00-plans:P06-16, 00-plans:XOWN-6
- **Statement:** This pre-stacking wording survives: nothing is merged into master, and plan 9 starts from 08-export.
- **Evidence:** `git show 05-semantics:.claude/PLAN_06_core.md | sed -n 16,18p` gives 'then plan 9, which starts from a `master` holding the core.'
- **Owner:** 00-plans
- **Action:** Reword PLAN_06:18 on 00-plans, then restack every branch.

### DUPES-D19: Plans 1 and 2 misstate where AnchorUnderMouse applies in the wheel-zoom defect (duplicate; low)

- **Findings:** 00-plans:P01-1, 00-plans:P02-8
- **Statement:** Both plans say AnchorUnderMouse applies only to Qt's own wheel handler, so scale() pivots about the centre. In fact QGraphicsView::setTransform() applies it, and scale() calls that, so the real defect is the extra centerOn().
- **Evidence:** `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n AnchorUnderMouse` gives line 182 '(`AnchorUnderMouse` applies only to Qt's own wheel handler'. PLAN_02:711 gives 'calls `scale()`, which pivots about the view's centre (`AnchorUnderMouse`...'.
- **Owner:** 00-plans
- **Action:** Correct both plans' text on 00-plans (each plan's file is also edited on its own branch), then restack.

### DUPES-D20: Plan 1's creatable-type counts double-count the IC (duplicate; low)

- **Findings:** 00-plans:P01-2, 00-plans:P01-3
- **Statement:** IC has a creator on master, so the count of fifteen label types counts the IC twice. Lines 43 and 144 were fixed later. Corrected 2026-12-25: 32 types have a creator, so the 31 leaves the IC out, and the plan now says "other than the IC".
- **Evidence:** tip_note for P01-2: 'Line 209 still says "the 31 creatable types"'. `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n '31 creatable'` gives line 209.
- **Owner:** 00-plans
- **Action:** Check line 209's count on 01-characterization's PLAN_01 and reword it if needed, then restack.

### DUPES-D21: A rebuild reset every element's outputs and no plan owned keeping them (fixed by P2.25a) (duplicate; low)

- **Findings:** 00-plans:P02-1, 00-plans:P05-4
- **Statement:** Plan 2's §5.1 kept only the clocks, and plan 5 assumed plan 2 made rebuilds keep state. This is the same gap seen from the two plans.
- **Evidence:** `git show 05-semantics:.claude/PLAN_02_master_fixes.md | grep -n P2.25a` gives 632 'Found while fixing it (P2.25a)' and 900 '| P2.25a | A rebuild keeps the outputs (§5.1)'.
- **Owner:** 00-plans
- **Action:** None; it was fixed on 02-master-fixes (3e330cf46).

### DUPES-D23: P9.27 repeats plan 1's P1.23 (the BSP rebuild question) (duplicate; low)

- **Findings:** 00-plans:P01-14, 00-plans:P09-7
- **Statement:** Plan 9's row P9.27 asks the same question as P1.23. It was answered by P1.23 and P2.38, yet P9.27 stays todo. P01-14 was refuted as a defect of plan 1, but it is the same pair.
- **Evidence:** `git show 05-semantics:.claude/LEDGER_09_editor.md | grep '^| P9.27 '` gives '...| todo | | Plan 1's probe. Measured 2026-10-25 on `02-master-fixes` (P2.38...): yes.' LEDGER_01 has P1.23 on the same question.
- **Owner:** 00-plans
- **Action:** Close or drop P9.27, pointing to P1.23/P2.38, on 00-plans, then restack.

### DUPES-D25: Plan 9 restates BodyShape/BodyMeasure, which plan 3 already built (duplicate; low)

- **Findings:** 00-plans:P09-3, 00-plans:XFWD-10
- **Statement:** P9.23 and §2.1 list BodyMeasure as plan 9's model content. Plan 3 installed it, and its BodyShape has a third field (decoration).
- **Evidence:** `git show 05-semantics:.claude/PLAN_09_editor.md | grep -n BodyMeasure` gives lines 143 and 407.
- **Owner:** 03-element-types
- **Action:** Point P9.23 and §2.1 to plan 3's BodyMeasure, on 03-element-types, then restack.

### DUPES-D28: Plan 6's P6.25 redoes the counters' reset and the JK reset, which plan 5 already did (duplicate; low)

- **Findings:** 00-plans:P06-2, 00-plans:XFWD-1
- **Statement:** P5.42 and P5.41 already did this work. PLAN_06 §2.14 and P6.25 still schedule it for slice 7.
- **Evidence:** `git show 05-semantics:.claude/PLAN_06_core.md | grep -n P6.25` gives 478: '| P6.25 | The counters' reset input, their embedders regenerated; the JK's reset helper (§2.14) | 7 |'.
- **Owner:** 05-semantics
- **Action:** Drop or retarget P6.25 on 05-semantics.

### DUPES-D29: Plan 6 proposes again how outputs show Unknown/Error, which P5.D37 already decided (duplicate; low)

- **Findings:** 00-plans:P06-3, 00-plans:XFWD-4
- **Statement:** P5.D37 (a mark over the picture, implemented in b78c7ee63) already decides this. PLAN_06:371 still proposes 'as the canvas draws one', and P6.31 asks the user again.
- **Evidence:** `git show 05-semantics:.claude/PLAN_06_core.md | grep -n 'as the canvas draws'` gives line 371.
- **Owner:** 05-semantics
- **Action:** Replace it with P5.D37 on 05-semantics.

### DUPES-D31: Plan 6's deletion list omits KernelLogic/ClockTiming, where plan 3 moved the per-type logic (duplicate; low)

- **Findings:** 00-plans:P06-8, 00-plans:XFWD-3
- **Statement:** P3.23b moved the logic into App/Simulation/KernelLogic.{h,cpp}, and its header hands it to plan 6. Plan 6 §1.3 still counts per-class updateLogic() sites.
- **Evidence:** `git show 05-semantics:.claude/PLAN_06_core.md | grep -n KernelLogic` finds nothing.
- **Owner:** 03-element-types
- **Action:** Name KernelLogic and ClockTiming in PLAN_06 §1.3/§2.13 on 03-element-types, then restack.

### DUPES-D33: Plan 8 ignores P5.42b's 64-step warm-up in the differential vectors (duplicate; low)

- **Findings:** 00-plans:P08-6, 00-plans:XFWD-8
- **Statement:** Plan 5's warm-up already handles the six circuits, and plan 8's x-as-x comparison replaces it. Plan 8 neither reckons with it nor lists it among what goes.
- **Evidence:** Both findings cite kWarmupSteps = 64 in Tests/Common/TestUtils.cpp (P5.42b). PLAN_08:156 is unchanged at the tip (finding status: live).
- **Owner:** 05-semantics
- **Action:** Name the warm-up in plan 8's 'what goes' on 05-semantics.

### DUPES-D34: Plan 8's P8.1 restates work plans 1 and 2 already own (exported names independent of the interface language) (duplicate; low)

- **Findings:** 00-plans:P08-12, 00-plans:XFWD-7
- **Statement:** P2.29 and P1.16 already make and pin language-independent export names. XFWD-7 was refuted on its 'plans 3 and 4' part, but the two findings describe the same overlap.
- **Evidence:** Both cite P2.29's testSketchDoesNotFollowTheInterfaceLanguage/testModuleDoesNotFollowTheInterfaceLanguage. P08-12 quotes §2.1's own 'Plan 2's fix is kept'.
- **Owner:** 00-plans
- **Action:** Reduce P8.1 to what is new, on 00-plans, then restack.

### DUPES-D35: Plan 9a still lists as candidates optimisations plan 3 already made (duplicate; low)

- **Findings:** 00-plans:P09a-2, 00-plans:XFWD-14
- **Statement:** P3.12b and P3.9j already do f0b494053, 4e2805ff4 and 3ed0d5211. The round's table still lists them.
- **Evidence:** `git show 05-semantics:.claude/PLAN_09a_model_cost.md | grep -n 'f0b494053\|4e2805ff4\|3ed0d5211'` gives rows at lines 63, 64 and 69, none marked done.
- **Owner:** 03-element-types
- **Action:** Mark them done by plan 3 in PLAN_09a on 03-element-types, then restack.

### DUPES-D36: PLAN_rules and plan 10 still say CI covers Qt 6.8 and 6.9; the ceiling's inventory missed them (duplicate; low)

- **Findings:** 00-plans:P10-1, 00-plans:XFWD-13, 02a-qt-floor:XPLAN-2, 02b-qt-ceiling:PLAN-4
- **Statement:** Since 1295a5fe6, CI builds 6.8.3 and 6.12.0. QC §1.3's list of places naming 6.9 left out PLAN_rules:132 and PLAN_10:313/412.
- **Evidence:** PLAN_rules:132 at 05-semantics reads 'CI, which covers Qt 6.8 and 6.9'. PLAN_10:313 reads 'CI on 6.8 and 6.9'. `git log -S` gives ee4b01fd1 and aadd965db for those texts.
- **Owner:** 02b-qt-ceiling
- **Action:** Update both texts in 1295a5fe6 (or a QC.2 docs commit) on 02b-qt-ceiling, then restack.

### DUPES-D37: Plan 7's gate cites P5.25 (a decision, done) instead of P5.25a (the covering rule's work, todo) (duplicate; low)

- **Findings:** 00-plans:P07-6, 00-plans:XFWD-15
- **Statement:** P7.4 closes when P5.13 and P5.25 have closed, so the gate checks nothing about the rule actually being in the spec.
- **Evidence:** `git show 05-semantics:.claude/LEDGER_07_temporal_mode.md | grep -n P5.25` gives 23 '| P7.4 | ... | Closes when plan 5's P5.13 and P5.25 have'.
- **Owner:** 05-semantics
- **Action:** Cite P5.25a in PLAN_07 line 87 and LEDGER_07 P7.4 on 05-semantics.

### DUPES-D38: Plan 2a says master's aqt recipe installs no compiler, which its own ledger disproved (duplicate; low)

- **Findings:** 00-plans:P02a-2, 02a-qt-floor:PLAN-4
- **Statement:** python3-pip pulls build-essential through Recommends, and QF.4's run measured a compiler arriving. The plan text (§1.5, QF.D3) and 74b20a4f9's message still say there was none.
- **Evidence:** `git show 05-semantics:.claude/PLAN_02a_qt_floor.md | grep -n 'no compiler'` gives 95 'it installs no compiler' and 253 'had no compiler'. Origin: d69d9edc1 (00-plans).
- **Owner:** 00-plans
- **Action:** Correct §1.5 and QF.D3 in PLAN_02a on 02a-qt-floor (and 74b20a4f9's message), then restack.

### DUPES-D39: QT_DISABLE_DEPRECATED_BEFORE still names the 6.2 floor (duplicate; low)

- **Findings:** 00-plans:P02a-5, 02a-qt-floor:CODE-4, 02a-qt-floor:COMPLETE-1
- **Statement:** The floor moved to 6.8, but the deprecation cutoff stayed at 0x060200, so APIs deprecated between 6.3 and 6.8 still compile.
- **Evidence:** `git show 05-semantics:CMakeLists.txt | grep -n QT_DISABLE_DEPRECATED_BEFORE` gives 48 '=0x060200'. `git log -S` gives 42d63e355 (master).
- **Owner:** 02a-qt-floor
- **Action:** Raise it to 0x060800 in 74b20a4f9 on 02a-qt-floor, then restack.

### DUPES-D42: commitWhenWritten() is justified only by a Qt 6.7 defect absent at the floor (duplicate; low)

- **Findings:** 02a-qt-floor:CODE-2, 02a-qt-floor:PLAN-6, 02a-qt-floor:COMPLETE-2, 02a-qt-floor:HIST-5
- **Statement:** P2.34 found that 6.8.2, 6.8.3 and 6.9.3 refuse the commit themselves. The helper's comment still gives only Qt 6.7 as the reason, and the floor's enumeration skipped comments.
- **Evidence:** `git show 05-semantics:App/IO/FileUtils.h | sed -n 43-45` reads '...Qt 6.7's commit() replaces the target with the truncated file even then'. Origin: d8670cbbd (02-master-fixes).
- **Owner:** 02a-qt-floor
- **Action:** Reword the comment (or decide to keep the helper as defence in depth) in 74b20a4f9 on 02a-qt-floor, then restack.

### DUPES-D44: BUILD.md puts the binary in build/, but the release preset builds into build-release/ (duplicate; low)

- **Findings:** 02a-qt-floor:CI-6, 02a-qt-floor:USERDOCS-2, 02a-qt-floor:COMPLETE-8
- **Statement:** The documented `cmake --preset release` build lands in build-release/, not build/. The floor's fresh-deps jobs run ./build-release/wiredpanda.
- **Evidence:** BUILD.md:82 at the tip reads 'located at `wiredpanda/build/wiredpanda`'. CMakePresets.json:25 has '"binaryDir": "build-release"'. The same text is on master (BUILD.md:72, from 3344a278a).
- **Owner:** master
- **Action:** Under PLAN_02's 'New defects', give it a row in plan 2 and fix it on 02-master-fixes, or in 74b20a4f9's rewrite of BUILD.md on 02a. Then restack.

### DUPES-D45: The dev container installs only qtmultimedia, not qtimageformats (duplicate; low)

- **Findings:** 02a-qt-floor:CI-7, 02a-qt-floor:USERDOCS-5
- **Statement:** Every other route (the recipes, CI, deploy) installs `qtmultimedia qtimageformats`. The dev container does not.
- **Evidence:** `git show 05-semantics:.devcontainer/Dockerfile | sed -n 12,15p` gives 'aqt install-qt linux desktop 6.12.0 linux_gcc_64 \ -m qtmultimedia \'.
- **Owner:** 02a-qt-floor
- **Action:** Add qtimageformats in 74b20a4f9 on 02a-qt-floor, then restack.

### DUPES-D46: LEDGER_02a's Branch line names 9f9472faf, not the real fork 0e5188c8b (duplicate; low)

- **Findings:** 02a-qt-floor:PLAN-3, 02a-qt-floor:COMPLETE-6, 02a-qt-floor:HIST-3
- **Statement:** The restacks onto P2.104/P2.106 and the 2026-12-10 rewrite left the Branch line at P2.98's record.
- **Evidence:** LEDGER_02a:10 reads 'from `02-master-fixes` at `9f9472faf`'. `git merge-base 02a-qt-floor 02-master-fixes` gives 0e5188c8b, which is `git rev-parse 02-master-fixes`.
- **Owner:** 02a-qt-floor
- **Action:** Set it to 0e5188c8b on 02a-qt-floor, then restack.

### DUPES-D47: QF.7 cites the unreachable adc9c7258; RENDERING_BASELINE cites 3a8bfebb3 (duplicate; low)

- **Findings:** 02a-qt-floor:PLAN-2, 02a-qt-floor:COMPLETE-7, 02a-qt-floor:HIST-1
- **Statement:** The baseline hash in the ledger was not re-mapped, so the two documents disagree.
- **Evidence:** adc9c7258 is cited twice in the tip LEDGER_02a (QF.7 and log line 46), and `merge-base --is-ancestor adc9c7258 02a-qt-floor` fails. RENDERING_BASELINE.md:14 gives '| 02a | `3a8bfebb3` |', which is on the branch.
- **Owner:** 02a-qt-floor
- **Action:** Cite 3a8bfebb3 in LEDGER_02a on 02a-qt-floor, then restack.

### DUPES-D48: PLAN_02c still puts the exception boundaries right after the floor (duplicate; low)

- **Findings:** 02a-qt-floor:XPLAN-3, 02a-qt-floor:HIST-2, 02c-exception-boundaries:PLAN-7
- **Statement:** 15b58a821 inserted the ceiling and updated the Depends-on and Branch lines. It left the intro and §4 saying 'right after the Qt 6.8 floor' and 'fails on the floor's branch first'.
- **Evidence:** PLAN_02c at the tip, line 7: 'It comes right after the Qt 6.8 floor, before plan 3.' Line 69: 'fails on the floor's branch first'. The text is from 77b993645 (02-master-fixes).
- **Owner:** 02a-qt-floor
- **Action:** Finish the renumbering in 15b58a821 on 02a-qt-floor, then restack.

### DUPES-D49: Plan 2b's QC.3 points to §5 (Decisions); the issue question is in §6 (duplicate; low)

- **Findings:** 02a-qt-floor:XPLAN-7, 02b-qt-ceiling:HIST-6, 02b-qt-ceiling:PLAN-7
- **Statement:** The steps table sends QC.3 to §5, but the open question about issue #367 is in §6, which the ledger cites.
- **Evidence:** PLAN_02b:94 at the tip reads '| QC.3 | Issue #367's resolution ... (§5) |'. Headings: 96 '## 5. Decisions', 114 '## 6. Claims to check and open questions'. `git log -S` gives 15b58a821 (02a-qt-floor).
- **Owner:** 02a-qt-floor
- **Action:** Change it to §6 in 15b58a821 on 02a-qt-floor, then restack.

### DUPES-D50: QC.2 reads 'Waiting on CI CI green'; QC.2d keeps 'Being probed on ...' (duplicate; low)

- **Findings:** 02b-qt-ceiling:BUILD-6, 02b-qt-ceiling:COMPLETE-5, 02b-qt-ceiling:HIST-5, 02b-qt-ceiling:PLAN-6
- **Statement:** Status updates were appended rather than replaced, so rows marked done still read as open.
- **Evidence:** `git show 05-semantics:.claude/LEDGER_02b_qt_ceiling.md | grep -o 'Waiting on CI CI green'` matches. The QC.2d row contains 'Being probed on `probe/qc2d-yardstick` (`c4fa6100b`)'. `git show 71cda4843` adds the fused text.
- **Owner:** 02b-qt-ceiling
- **Action:** Replace the stale status text in 71cda4843 (and the QC.2d record) on 02b-qt-ceiling, then restack.

### DUPES-D51: QC.5 cites the off-branch 59d41bbcd; RENDERING_BASELINE cites b060c198a (duplicate; low)

- **Findings:** 02b-qt-ceiling:HIST-1, 02b-qt-ceiling:PLAN-5
- **Statement:** The ceiling's baseline hash was not re-mapped.
- **Evidence:** 59d41bbcd is cited twice in the tip LEDGER_02b, and `merge-base --is-ancestor 59d41bbcd 02b-qt-ceiling` fails. RENDERING_BASELINE.md:15 gives '| 02b | `b060c198a` |', which is on the branch.
- **Owner:** 02b-qt-ceiling
- **Action:** Cite b060c198a in LEDGER_02b on 02b-qt-ceiling, then restack.

### DUPES-D52: 1295a5fe6's message omits the folded /wd4702 and its CLAUDE.md bullet (duplicate; low)

- **Findings:** 02b-qt-ceiling:PLAN-9, 02b-qt-ceiling:HIST-4
- **Statement:** A fold after a CI failure added MSVC's /wd4702 and a CLAUDE.md pitfall. The message describes only the version bumps.
- **Evidence:** `git show 1295a5fe6 -- CMakeLists.txt CLAUDE.md` adds '/wd4702' and the 'MSVC's C4702' bullet. `git show 1295a5fe6 -s --format=%B | grep -ic 4702` gives 0.
- **Owner:** 02b-qt-ceiling
- **Action:** Reword 1295a5fe6's message on 02b-qt-ceiling, then restack.

### DUPES-D55: DEVELOPER_GUIDE's Windows step selects Multimedia and SVG, not Image Formats (duplicate; low)

- **Findings:** 02a-qt-floor:USERDOCS-7, 02b-qt-ceiling:BUILD-2, 02b-qt-ceiling:COMPLETE-4
- **Statement:** Every install route installs Multimedia and Image Formats: the recipes, CI and deploy since the floor, and BUILD's Windows list since f28065cf2. The developer guide still asks for SVG.
- **Evidence:** At the tip, DEVELOPER_GUIDE.md:154 reads 'Install [Qt 6.12.0](...) with Multimedia and SVG modules.' BUILD.md:6 reads '...Qt Multimedia and Qt Image Formats'. At 02a, DEVELOPER_GUIDE.md:136 gives the same SVG text.
- **Owner:** 02a-qt-floor
- **Action:** Fix the step in 74b20a4f9 on 02a-qt-floor (where Image Formats became the module set), then restack. f28065cf2 rebases on top.

### DUPES-D57: loadList() says every set and list is sized up front, but `connections` is never reserved (duplicate; low)

- **Findings:** 02-master-fixes:SCENE-UNDO-8, 02b-qt-ceiling:TESTS-2
- **Statement:** P2.60's comment and records say everything is sized up front. The connections list grows by reallocation.
- **Evidence:** `git show 05-semantics:App/Scene/Commands.cpp | sed -n 60,100p` reserves `listed` and `elements` (lines 74 and 78) but declares `QList<QGraphicsItem *> connections;` (92) with no reserve. The comment is from 8fee08df8 (02-master-fixes).
- **Owner:** 02-master-fixes
- **Action:** Reserve it, or correct the comment, in 8fee08df8 on 02-master-fixes, then restack.

### DUPES-D61: The inventory's throw breakdown 124+11+1 sums to 136, not 135 (duplicate; low)

- **Findings:** 02c-exception-boundaries:INVENTORY-3, 02c-exception-boundaries:PLAN-6
- **Statement:** The headline count does not match its parts.
- **Evidence:** `git show 05-semantics:.claude/EXCEPTION_INVENTORY.md | sed -n 6p` gives '135 `throw` sites (124 `PANDACEPTION`s, 11 bare rethrows, one `std::runtime_error`)'. `git log -S` gives 4e8efa2df (02c).
- **Owner:** 02c-exception-boundaries
- **Action:** Recount and fix the line in 4e8efa2df on 02c, then restack.

### DUPES-D66: The ICDropZone and TrashButton test comments carry '(EB.8)' (duplicate; low)

- **Findings:** 02c-exception-boundaries:HIST-4, 02c-exception-boundaries:IC-7
- **Statement:** Comments must state live constraints with no plan IDs.
- **Evidence:** `git grep -n 'EB\.8' 05-semantics -- Tests` gives TestICDropZone.cpp:100 and TestTrashButton.cpp:199. `git log -S` gives 2cf0ed98a (02c).
- **Owner:** 02c-exception-boundaries
- **Action:** Drop the ID in 2cf0ed98a on 02c, then restack.

### DUPES-D67: LEDGER_02c's Branch line names 9ae31e413, which is not an ancestor; the fork is 9bcc3310f (duplicate; low)

- **Findings:** 02c-exception-boundaries:HIST-6, 02c-exception-boundaries:PLAN-3
- **Statement:** The base hash was not re-mapped after the restacks.
- **Evidence:** LEDGER_02c:11 at the tip reads 'from `02b-qt-ceiling` at `9ae31e413`'. `merge-base --is-ancestor 9ae31e413 02c-exception-boundaries` fails. `git merge-base 02c-exception-boundaries 02b-qt-ceiling` gives 9bcc3310f.
- **Owner:** 02c-exception-boundaries
- **Action:** Set it to 9bcc3310f on 02c, then restack.

### DUPES-D68: EB.16 cites the off-branch a3273bf96; RENDERING_BASELINE cites 7d72bdf75 (duplicate; low)

- **Findings:** 02c-exception-boundaries:HIST-7, 02c-exception-boundaries:PLAN-2
- **Statement:** The baseline hash was not re-mapped.
- **Evidence:** a3273bf96 is cited twice in the tip LEDGER_02c (EB.16 and log line 119) and is off-branch. RENDERING_BASELINE.md:16 gives '| 02c | `7d72bdf75` |'.
- **Owner:** 02c-exception-boundaries
- **Action:** Cite 7d72bdf75 on 02c, then restack.

### DUPES-D69: 02c's CI-run citations were re-mapped to commits CI never ran on (duplicate; low)

- **Findings:** 02c-exception-boundaries:HIST-5, 02c-exception-boundaries:PLAN-1
- **Statement:** The restack treated CI-run hashes as change hashes. For example, line 73 cites a79c181a0 for runs that ran on 7affbfef8.
- **Evidence:** LEDGER_02c:73 at the tip reads '`a79c181a0` for EB.5 (Build 40966577050, ...)'. `merge-base --is-ancestor a79c181a0 02c-exception-boundaries` fails.
- **Owner:** 02c-exception-boundaries
- **Action:** Restore the CI-run hashes on 02c, then restack.

### DUPES-D73: CLAUDE.md's 'Code Evidence' still cites And::updateLogic, a class plan 3 deleted (duplicate; low)

- **Findings:** 03-element-types:PLAN-7, 03-element-types:BUILD-4
- **Statement:** The AND logic now lives in KernelLogic's andGate().
- **Evidence:** `git show 05-semantics:CLAUDE.md | grep -n And::updateLogic` gives line 263. The text is from f00b291e7 (master), and the class was deleted by 704104c33 (03).
- **Owner:** 03-element-types
- **Action:** Update CLAUDE.md in 704104c33 on 03, then restack.

### DUPES-D74: TestElementFactory keeps a transitional `|| ownClass` escape and a P3.23 comment after P3.23 finished (duplicate; low)

- **Findings:** 03-element-types:PLAN-8, 03-element-types:HIST-06, 03-element-types:BUILD-5
- **Statement:** Every type but the IC is now a plain Element, so the allowance is dead and the comment carries a plan ID.
- **Evidence:** `git show 05-semantics:Tests/Unit/Factory/TestElementFactory.cpp | grep -n ownClass` gives 460 and 465 `QVERIFY2(KernelLogic::of(kind) || ownClass, key);`. `git log -S '|| ownClass'` gives 704104c33 (03).
- **Owner:** 03-element-types
- **Action:** Remove it in P3.23's last commit on 03, then restack.

### DUPES-D75: TestScene.h's mute test names the removed AudioOutputElement (duplicate; low)

- **Findings:** 03-element-types:TESTS-4, 03-element-types:BUILD-6
- **Statement:** The comment and the slot name (testMuteSilencesAllAudioOutputElements) describe a base class plan 3 deleted.
- **Evidence:** `git show 05-semantics:Tests/Unit/Scene/TestScene.h | grep -n AudioOutputElement` gives 150 and 152. `git grep 'class AudioOutputElement' 05-semantics -- App` finds nothing.
- **Owner:** 03-element-types
- **Action:** Rename and reword in 4b66eea00 on 03, then restack.

### DUPES-D76: P3.27 cites the off-branch 3d8c16258; the baseline table cites a85e40cb9 (duplicate; low)

- **Findings:** 03-element-types:PLAN-5, 03-element-types:HIST-07
- **Statement:** The baseline hash was not re-mapped despite the '2026-12-10 every hash re-mapped' entry.
- **Evidence:** 3d8c16258 is cited once in the tip LEDGER_03 and is not an ancestor of 03-element-types. RENDERING_BASELINE.md:17 gives '| 3 | `a85e40cb9` |'.
- **Owner:** 03-element-types
- **Action:** Cite a85e40cb9 on 03, then restack.

### DUPES-D78: TestICDefinition and TestICPreviewCache are in no ctest label list (duplicate; low)

- **Findings:** 04-ics-and-format:SHARED-4, 04-ics-and-format:BUILD-01, 04-ics-and-format:HIST-10
- **Statement:** Each is registered in three of the four required places but has no LABELS, so `ctest -L` skips it. Master's TestICRegistry and TestICUnit have the same gap. Counted 2026-12-25: so have 64 more of its classes, 66 in all (P2.152).
- **Evidence:** `git show 05-semantics:CMakeLists.txt` has add_test at lines 1073-1074 and ALL_TESTS at 1259, and lines 1100-1206 (every set_tests_properties LABELS block) contain neither name. On master, TestICRegistry and TestICUnit are likewise only at lines 981-982 and 1149.
- **Owner:** 04-ics-and-format
- **Action:** Add the label in 6d41176f7 and 2b1a19761 on 04 (and for TestICRegistry/TestICUnit under plan 2's new-defects rule).

### DUPES-D79: 66abca3c8 and P4.4 say 368 payloads changed, all by dropped suffixes; it is 410, 42 of them from F-21/C-10 (duplicate; low)

- **Findings:** 04-ics-and-format:FORMAT-07, 04-ics-and-format:PINS-06, 04-ics-and-format:PLAN-04, 04-ics-and-format:HIST-2
- **Statement:** The message and the ledger miscount the golden changes and leave out the folded unlabelled-boundary rename.
- **Evidence:** `git show 66abca3c8 --stat | grep -c .payload` gives 410. LEDGER_04:24 at the tip reads '368 saved payloads changed'.
- **Owner:** 04-ics-and-format
- **Action:** Fix the P4.4 row and 66abca3c8's message on 04.

### DUPES-D80: P4.12's '362 and 48' split is wrong: all 410 payloads gain both order keys (duplicate; low)

- **Findings:** 04-ics-and-format:FORMAT-08, 04-ics-and-format:PINS-07, 04-ics-and-format:PLAN-03, 04-ics-and-format:HIST-3
- **Statement:** 9f1f197a6's message ('each of the 410 gains the two order keys') is right. The ledger row and F-29 are wrong.
- **Evidence:** LEDGER_04:269 at the tip reads '362 and 48 on the P4.12 commit'. All four findings counted inputOrder/outputOrder in 410 of 410 payloads.
- **Owner:** 04-ics-and-format
- **Action:** Correct the P4.12 row and F-29 on 04.

### DUPES-D81: P4.13 claims expected failures for D6, D7, D-S1 and D-C12 that do not exist (duplicate; low)

- **Findings:** 04-ics-and-format:RELOAD-6, 04-ics-and-format:PLAN-05, 04-ics-and-format:HIST-4
- **Statement:** D6 and D7 are fixed on 04, and D-S1 and D-C12 were fixed on plan 2. The ledger elsewhere says plan 4 leaves no expected failure.
- **Evidence:** LEDGER_04:34 at the tip: the P4.13 row (commits 8427d8158, 76c8b225d). The findings grep QEXPECT_FAIL and find no such mark.
- **Owner:** 04-ics-and-format
- **Action:** Correct the P4.13 row and the two commits' messages on 04.

### DUPES-D83: The ICRegistry catch rows' in-text line references are stale (e.g. 'rethrown (:163)' for :194) (duplicate; low)

- **Findings:** 04-ics-and-format:BUILD-02, 04-ics-and-format:EMBED-11, 04-ics-and-format:PLAN-07
- **Statement:** Plan 4 re-lined only the first column, which is all the checker reads.
- **Evidence:** EXCEPTION_INVENTORY.md:220 at the tip reads '`ICRegistry.cpp:191` ... rethrown (`:163`)'. `git show 05-semantics:App/Scene/ICRegistry.cpp | grep -n 'throw;'` gives 194, 406 and 490.
- **Owner:** 04-ics-and-format
- **Action:** Re-line the in-row references in 81636b9ba's inventory hunk on 04.

### DUPES-D84: LEDGER_04 names d8f9e8765 as the merge-base; it is off-branch, and the real one is 590ac9737 (duplicate; low)

- **Findings:** 04-ics-and-format:PLAN-09, 04-ics-and-format:HIST-8
- **Statement:** The branch base hash was not re-mapped.
- **Evidence:** LEDGER_04:10 at the tip reads '(the merge-base with `03-element-types` is `d8f9e8765`)'. `merge-base --is-ancestor d8f9e8765 04-ics-and-format` fails. `git merge-base 04-ics-and-format 03-element-types` gives 590ac9737, which is 03's tip.
- **Owner:** 04-ics-and-format
- **Action:** Cite 590ac9737 on 04.

### DUPES-D85: The 2026-12-10 re-map collapsed distinct hashes in LEDGER_04 into one (duplicate; low)

- **Findings:** 04-ics-and-format:PLAN-08, 04-ics-and-format:HIST-8
- **Statement:** The log now compares a commit with itself, and F-19 names the same hash as both the defect and the fix.
- **Evidence:** LEDGER_04:261 at the tip reads 'Code difference `ae9d94050` to `ae9d94050`'. Line 207 reads 'Name `ab73d69a5` as where the defect text lived; `ab73d69a5` is where the fix landed'.
- **Owner:** 04-ics-and-format
- **Action:** Restore the original distinct hashes (0eb46b493/1352fb1bd, 470f44301/1dbbde833) re-mapped individually, on 04.

### DUPES-D86: P4.2a's line citations (1578/1579) are stale (1642/1643 at a0b27c6b9, 1700/1701 at the tip) (duplicate; low)

- **Findings:** 04-ics-and-format:PLAN-13, 04-ics-and-format:HIST-9
- **Statement:** The mutation's validity is argued from lines that moved.
- **Evidence:** Both findings read TestICRegistry at a0b27c6b9 and at 04-ics-and-format and agree on 1642/1643 and 1700/1701.
- **Owner:** 04-ics-and-format
- **Action:** Re-cite in the P4.2a row on 04.

### DUPES-D90: A copy of an IC file embeds that file's own fileCopies, which no reader uses (bytes duplicated) (duplicate; low)

- **Findings:** 04-ics-and-format:FORMAT-05, 04-ics-and-format:EMBED-05
- **Statement:** Copies are whole files. Once IC files are saved by this version, each copy carries its own nested copies while the document also stores each nested file.
- **Evidence:** Both findings cite Workspace.cpp:70-86 (the whole-bytes copy) and ICDefinition dropping 'fileCopies' on read.
- **Owner:** 04-ics-and-format
- **Action:** Strip the inner fileCopies from a copy, on 04 (52f4cf000).

### DUPES-D92: Plan 4 §2.6/P4.D2 still put copies in 'the store embedded ICs use'; the code uses a separate fileCopies entry (duplicate; low)

- **Findings:** 04-ics-and-format:EMBED-10, 04-ics-and-format:PLAN-10, 00-plans:P04-1
- **Statement:** P04-1 showed that the blob store would turn file-backed ICs into embedded ones on reopen. The code avoided that with `fileCopies`, but the plan and the decision were never revised and no decision records the change.
- **Evidence:** PLAN_04 at the tip, lines 204 and 293: 'in the store embedded ICs use'. `git grep -n fileCopies 05-semantics -- App/IO/Serialization.cpp` gives 842-858.
- **Owner:** 04-ics-and-format
- **Action:** Revise §2.6 and P4.D2 with the basis for the change, on 04.

### DUPES-D95: The release note's NaN-origin explanation contradicts the code comment and P4.3 (duplicate; low)

- **Findings:** 04-ics-and-format:FORMAT-10, 04-ics-and-format:PLAN-06
- **Statement:** The note says the origin check is never reached. The code, its comment and the test say it is the only check that refuses a NaN-positioned line or text.
- **Evidence:** Both cite RELEASE_NOTES.md:237 against the code comment and testGeneratePreviewPixmapWithANaNOriginIsNoOp.
- **Owner:** 04-ics-and-format
- **Action:** Correct the release note on 04.

### DUPES-D96: 9f1f197a6's message and P4.12 omit the changed TestWorkspaceFileops expectation (100 to 104) (duplicate; low)

- **Findings:** 04-ics-and-format:PINS-09, 04-ics-and-format:HIST-6
- **Statement:** A third changed test expectation, and a text golden, go unnamed.
- **Evidence:** Both cite TestWorkspaceFileops.cpp:268 changed by 9f1f197a6, and the message lists only the TestSerialization and TestCommands probes.
- **Owner:** 04-ics-and-format
- **Action:** Reword 9f1f197a6 and the P4.12 row on 04.

### DUPES-D98: CLAUDE.md and PLAN_02 name only ruff, pyright and mypy for the MCP client; CI runs more (duplicate; low)

- **Findings:** 00-plans:RULES-6, 00-plans:P02-12
- **Statement:** The Lint workflow also runs ruff format --check, pyrefly, vulture, pylint, deptry and lint-imports, so a change that passes the three named tools can still fail CI.
- **Evidence:** CLAUDE.md:141 at the tip reads 'the MCP client is checked with ruff, pyright'. PLAN_02:74 reads 'ruff, pyright and mypy pass over the client'. `git show master:.github/workflows/lint.yml` has 'ruff format --check' (76), 'pyrefly check' (85), vulture (88) and deptry (93). Origins: e742284e3 and fc610180b (00-plans).
- **Owner:** 00-plans
- **Action:** List the full tool set in both on 00-plans, then restack.

### DUPES-R01: Every plan's rendering-baseline row cites a pre-restack copy, while RENDERING_BASELINE.md cites the live one (root-cause; low)

- **Findings:** 02a-qt-floor:PLAN-2, 02a-qt-floor:COMPLETE-7, 02a-qt-floor:HIST-1, 02b-qt-ceiling:HIST-1, 02b-qt-ceiling:PLAN-5, 02c-exception-boundaries:HIST-7, 02c-exception-boundaries:PLAN-2, 03-element-types:PLAN-5, 03-element-types:HIST-07
- **Statement:** One cause: the restack re-map updated RENDERING_BASELINE.md but not the ledgers' baseline rows (QF.7, QC.5, EB.16, P3.27). The baseline rows' Commits columns are also empty (QF.7, EB.16, QC.5 at the tip). One fix: re-map each baseline citation to the hash in RENDERING_BASELINE.md.
- **Evidence:** Cited and off-branch: adc9c7258 (LEDGER_02a), 59d41bbcd (LEDGER_02b), a3273bf96 (LEDGER_02c), 3d8c16258 (LEDGER_03), all failing `merge-base --is-ancestor`. RENDERING_BASELINE.md:14-17 gives 3a8bfebb3, b060c198a, 7d72bdf75 and a85e40cb9, all ancestors.
- **Owner:** 02a-qt-floor
- **Action:** Fix each ledger on its own branch (02a, 02b, 02c, 03), then restack. Add a check to the restack procedure that every cited change hash resolves on its branch.

### DUPES-R02: The ledgers' 'Branch: from X at <hash>' lines are not moved when a branch is restacked (root-cause; low)

- **Findings:** 02a-qt-floor:PLAN-3, 02a-qt-floor:COMPLETE-6, 02a-qt-floor:HIST-3, 02c-exception-boundaries:HIST-6, 02c-exception-boundaries:PLAN-3, 04-ics-and-format:PLAN-09, 04-ics-and-format:HIST-8, 02a-qt-floor:XPLAN-5
- **Statement:** One cause: the restacks re-map hashes cited as changes but leave the Branch line's fork hash. LEDGER_03's line (11f7685b4) is off-branch too, and no finding names it. One fix: set each Branch line to `git merge-base <branch> <parent>` at each restack.
- **Evidence:** Off-branch fork hashes at the tip: LEDGER_02a 9f9472faf (an ancestor, but the merge-base is 0e5188c8b), LEDGER_02c 9ae31e413, LEDGER_03 11f7685b4 and LEDGER_04 d8f9e8765, each failing `merge-base --is-ancestor`. The merge-bases are 0e5188c8b, 9bcc3310f, c740be374 and 590ac9737.
- **Owner:** 02a-qt-floor
- **Action:** Fix LEDGER_02a, 02c, 03 and 04 on their branches, then restack.

### DUPES-R03: The 2026-12-10 hash re-map went wrong across ledgers (root-cause; low)

- **Findings:** 01-characterization:DOCS-4, 01-characterization:PERF-9, 01-characterization:HIST-3, 02c-exception-boundaries:HIST-5, 02c-exception-boundaries:PLAN-1, 01-characterization:SCENE-6, 01-characterization:DOCS-3, 01-characterization:HIST-4, 04-ics-and-format:PLAN-08
- **Statement:** The same re-map pass rewrote CI-run hashes it should have kept (LEDGER_01 P1.29, LEDGER_02c:73), missed change hashes it should have rewritten (LEDGER_01:97 a889067e6), and collapsed distinct hashes into one (LEDGER_04:207/261). One fix: redo the re-map with the rule applied (CI and validation hashes kept, change hashes mapped one to one) and check every cited hash with merge-base.
- **Evidence:** `git show 974dadd04 -- LEDGER_01` changes 26e08f319 to 919300571. LEDGER_02c:73 cites the off-branch a79c181a0. LEDGER_01:97 cites the off-branch a889067e6. LEDGER_04:261 reads 'Code difference `ae9d94050` to `ae9d94050`'.
- **Owner:** 01-characterization
- **Action:** Fix each ledger on its branch (01, 02c, 04), then restack.

### DUPES-R05: The inventory check validates only each row's first cell, so line numbers in the row text drift unseen (root-cause; low)

- **Findings:** 02c-exception-boundaries:INVENTORY-2, 02c-exception-boundaries:ELEMENTS-3, 02c-exception-boundaries:HIST-8, 04-ics-and-format:BUILD-02, 04-ics-and-format:EMBED-11, 04-ics-and-format:PLAN-07
- **Statement:** One cause (check_exception_inventory.py checks only the first-column file:line) and one fix: have the checker validate the `:NNN` references inside rows (or drop line numbers from the prose).
- **Evidence:** EXCEPTION_INVENTORY.md:220 at the tip says ':163' while the rethrow is at ICRegistry.cpp:194. The ElementHandler rows (findings) are one off since ad84b9d72. The checker is from f780a8620 (02c).
- **Owner:** 02c-exception-boundaries
- **Action:** Extend the checker in f780a8620 on 02c, re-line the rows on 02c and 04, then restack.

### DUPES-R06: Pre-stacking wording ('on master', 'master holding X', 'recreated from master') survives a5ce9d87f (root-cause; low)

- **Findings:** 00-plans:P06-16, 00-plans:XOWN-6, 00-plans:XOWN-5, 00-plans:RULES-10, 00-plans:RULES-1, 00-plans:P09a-4, 00-plans:P06-9, 00-plans:XFWD-16, 00-plans:P09-15
- **Statement:** One cause: the stacking commit a5ce9d87f updated PLAN_rules §1 and §3 but not the other sentences that treat master as where plans land or where counts are taken. One fix: a sweep on 00-plans that rewords 'master' to the branch a plan starts from.
- **Evidence:** At the tip: PLAN_06:18 'starts from a `master` holding the core'; PLAN_05:1192 and 1247 ('`master`'s trace goldens hold them', 'are on `master` before this plan starts'); PLAN_09a:141 'counted on `master` as plan 9 leaves it'; PLAN_09:180 'taken again on'; PLAN_rules:11 'recreated from `master`' and :61 'A count is taken ...'.
- **Owner:** 00-plans
- **Action:** Do one wording sweep on 00-plans, then restack every branch.

### DUPES-R08: The rules say ledgers name each step's slice, but no ledger has a slice column (root-cause; low)

- **Findings:** 00-plans:P01-15, 00-plans:P10-13, 00-plans:P05-13
- **Statement:** One cause: the ledger template from 00-plans has no slice field, while PLAN_rules §3 requires the ledger to name each step's slice. One fix: add the column (or reword the rule to the plans' step tables) once, for every ledger.
- **Evidence:** PLAN_rules:110: 'A plan's steps are grouped in slices, its ledger naming each step's'. The tip header of LEDGER_01, 03, 05, 06 and 10 is '| ID | Item | Status | Commits | Notes |'.
- **Owner:** 00-plans
- **Action:** Decide once on 00-plans, then restack.

### DUPES-R09: Check rows give no break-on-purpose although every ledger header promises one (root-cause; low)

- **Findings:** 00-plans:P01-9, 00-plans:P01-10, 00-plans:P04-11, 00-plans:P02a-9, 00-plans:P03-10, 00-plans:P05-12, 00-plans:P09a-8, 00-plans:P10-7, 00-plans:P09-11, 02a-qt-floor:PLAN-9
- **Statement:** One pattern, reported per instance: each ledger's header says 'Each row's notes say how its check is shown to fail', and PLAN_rules §2 requires each check to fail once. Many check rows in plans 1, 2a, 3, 4, 5, 9, 9a and 10 name no break.
- **Evidence:** The tip headers of LEDGER_01, 02a, 03, 04, 05, 09, 09a and 10 all read 'Each row's notes say how its check is shown to fail'. LEDGER_10:26-30 (P10.7, 8, 10, 11) notes say only 'Parity renders'.
- **Owner:** 00-plans
- **Action:** Add a break to each named row on the owning plan's branch (planned plans on 00-plans), then restack.

### DUPES-R10: Open items and unchecked claims left in prose with no ledger row (root-cause; low)

- **Findings:** 02a-qt-floor:PLAN-5, 02b-qt-ceiling:BUILD-4, 02b-qt-ceiling:PLAN-3, 02b-qt-ceiling:BUILD-1, 02b-qt-ceiling:COMPLETE-2, 02b-qt-ceiling:PLAN-2, 04-ics-and-format:PLAN-15, 01-characterization:DOCS-10, 02-master-fixes:DOCS-10, 00-plans:P10-14
- **Statement:** One rule ('an open item, a user choice or an unchecked claim written anywhere gets a ledger row') was missed in each branch. Examples: the floor's release note, QC.D4 and 6.12.1, the never-run wasm/deploy workflows, plan 4's unverified re-maps and limits, P1.2's status-bar claim, §2.33's Set Length undo, and Canvas Painter.
- **Evidence:** Examples at the tip: LEDGER_02b has no row for 'back to a release' or '6.12.1' (grep empty) and none for wasm/deploy runs. LEDGER_04:10 says hash replacements are 'unverified' with no row.
- **Owner:** 00-plans
- **Action:** Add the rows on each owning branch (02a, 02b, 04, 01, 02, and 00-plans for plan 10), then restack.

### DUPES-R11: Commits in no Commits column across ledgers; the 'every commit listed' rule cannot cover record commits (root-cause; low)

- **Findings:** 01-characterization:CI-2, 01-characterization:DOCS-2, 01-characterization:HIST-1, 01-characterization:PERF-5, 02-master-fixes:DOCS-1, 02b-qt-ceiling:COMPLETE-6, 03-element-types:PLAN-2, 03-element-types:PLAN-9, 00-plans:RULES-8
- **Statement:** One cause: RULES-8. A record commit cannot list itself, so the rule is unattainable for docs and record commits, and in practice record, cleanup and sub-row commits go unlisted (01, 02, 02b QC.5, 03 3617c558a and sub-rows). One fix: state in PLAN_rules how record commits are cited (for example, named in the log), then apply it per ledger.
- **Evidence:** Five 01 commits have 0 citations in LEDGER_01 (DUPES-D01). LEDGER_02b QC.5 has an empty Commits cell (row 26). 3617c558a is cited nowhere in LEDGER_03 (per PLAN-2).
- **Owner:** 00-plans
- **Action:** Rule fix on 00-plans, then per-ledger fixes on 01, 02, 02b and 03, then restack.

### DUPES-R13: Status updates appended to row notes instead of replacing them, so done rows read as open (root-cause; low)

- **Findings:** 02b-qt-ceiling:BUILD-6, 02b-qt-ceiling:COMPLETE-5, 02b-qt-ceiling:HIST-5, 02b-qt-ceiling:PLAN-6, 02-master-fixes:DOCS-14
- **Statement:** The same editing pattern on two ledgers: 'Waiting on CI CI green' (QC.2), 'Being probed on ...' (QC.2d, P2.91), and P2.90 holding both Fix: and Fixed:.
- **Evidence:** LEDGER_02b at the tip: QC.2 contains 'Waiting on CI CI green' and QC.2d 'Being probed on `probe/qc2d-yardstick`'. LEDGER_02: P2.91 contains 'Being probed on branch `probe/p291-cursor`', and P2.90 contains both 'Fix: one request per pass' and 'Fixed: one queue on every platform'.
- **Owner:** 02-master-fixes
- **Action:** Clean the rows on 02 and 02b, then restack.

### DUPES-R14: Fixups folded into commits without updating their messages (root-cause; low)

- **Findings:** 02b-qt-ceiling:PLAN-9, 02b-qt-ceiling:HIST-4, 01-characterization:HIST-2, 01-characterization:PROPS-4, 01-characterization:SIM-5, 02-master-fixes:SCENE-UNDO-6, 02b-qt-ceiling:HIST-3
- **Statement:** One cause: the autosquash fold keeps the original message. 1295a5fe6 lacks /wd4702, 5cb743366 lacks the target collection, 2e15b068c lacks testClocksHoldWhileStepped, 13e1e6244 still says a double-click is not recorded, and 1295a5fe6 left a screenshot that f28065cf2 fixed. One fix: re-read and reword each message after a fold.
- **Evidence:** `git show 1295a5fe6 -s --format=%B | grep -ic 4702` gives 0 while the diff adds /wd4702. 5cb743366's message says 'over wiredpanda and wiredpanda_lib' while the diff has qt_collect_translation_source_targets.
- **Owner:** 01-characterization
- **Action:** Reword each message on its branch (01, 02, 02b), then restack.

### DUPES-R15: Code comments carrying plan IDs, defect IDs or history, against the comment rule (root-cause; low)

- **Findings:** 01-characterization:SIM-4, 01-characterization:INFRA-3, 01-characterization:HIST-7, 02c-exception-boundaries:HIST-4, 02c-exception-boundaries:IC-7, 02c-exception-boundaries:HIST-3, 02b-qt-ceiling:HIST-7, 02-master-fixes:HIST-5, 03-element-types:BUILD-5, 03-element-types:PLAN-8, 03-element-types:HIST-06, 04-ics-and-format:HIST-11
- **Statement:** One rule broken per instance: 'Comments state live constraints, with no history or defect IDs'. Instances: TestIc 'P5.D17', TestICDropZone/TestTrashButton '(EB.8)', TestCommands.h defect IDs, DragPreview.h 'issue #367', TestSerialization bugA-I, TestElementFactory 'P3.23', ICRegistry 'Cluster D'.
- **Evidence:** `git grep -n 'EB\.8' 05-semantics -- Tests` gives 2 hits. TestIc.cpp:456 contains 'P5.D17'. TestElementFactory.cpp:465 has the ownClass escape with its P3.23 comment.
- **Owner:** 01-characterization
- **Action:** Fix each comment in its introducing commit on its branch (01, 02, 02b, 02c, 03, 04), then restack.

### DUPES-R16: Plan 3 removed classes and accessors without sweeping the comments and docs that name them (root-cause; low)

- **Findings:** 03-element-types:TESTS-1, 03-element-types:TESTS-2, 03-element-types:TESTS-3, 03-element-types:TESTS-4, 03-element-types:TESTS-5, 03-element-types:TESTS-6, 03-element-types:PARAMS-2, 03-element-types:PARAMS-4, 03-element-types:PLAIN-1, 03-element-types:PLAIN-2, 03-element-types:DESCRIPTOR-3, 03-element-types:BUILD-6, 03-element-types:PLAN-7, 03-element-types:BUILD-4
- **Statement:** One cause: the subclass and accessor removals (AudioOutputElement, Buzzer/AudioBox classes, setWirelessMode, m_locked, hasDelay, setColor, And::updateLogic, the descriptor's loaded hook) were not enumerated across comments, test names and CLAUDE.md. One fix: grep each removed name and update every hit in the removing commit.
- **Evidence:** At the tip: TestScene.h:150-152 'AudioOutputElement'. CLAUDE.md:263 'And::updateLogic'. `git grep 'class AudioOutputElement' 05-semantics -- App` finds nothing.
- **Owner:** 03-element-types
- **Action:** Fold the comment updates into each removing commit on 03, then restack.

### DUPES-R17: The GraphicElement-to-Element rename's search-and-replace produced wrong names in comments (root-cause; low)

- **Findings:** 03-element-types:GOLDENS-5, 03-element-types:TESTS-7, 03-element-types:BUILD-3
- **Statement:** One cause: 4b04c3809's textual rename. It turned 'GraphicElementSerializer tr context' into 'ElementSerializer tr context' (the class keeps Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer)) and 'GraphicElement::loadNew/OldFormat' (already wrong on master, where the functions belong to GraphicElementSerializer) into the nonexistent 'Element::loadNewFormat'. More sites carry it than were reported: FuzzICFile.cpp:99, FuzzOldFormat.cpp:8-9 and PandaMutator.h:187.
- **Evidence:** `git grep -n 'Element::loadNewFormat\|Element::loadOldFormat\|ElementSerializer tr context' 05-semantics -- Tests/Fuzz App/Element/ElementSerializer.cpp` gives 9 hits. ElementSerializer.h:43 has `Q_DECLARE_TR_FUNCTIONS(GraphicElementSerializer)`. master's GraphicElementSerializer.h:59-60 declares loadOldFormat and loadNewFormat.
- **Owner:** 03-element-types
- **Action:** Correct every site in 4b04c3809 on 03, then restack.

### DUPES-R21: Plan 2's late fixes (P2.100-P2.106) were never threaded into §9 or §13 (root-cause; low)

- **Findings:** 02-master-fixes:DOCS-5, 02-master-fixes:DOCS-6
- **Statement:** One cause: P2.100-P2.106 were added after AU.10 without updating plan 2's cross-reference tables, both the goldens table and the rewriting plans' 'Depends on'. One fix: add them to both tables.
- **Evidence:** `git show 05-semantics:.claude/PLAN_02_master_fixes.md | sed -n '/^## 9/,/^## 10/p' | grep -c 'P2.10[0-4]'` gives 0. `sed -n '/^## 13/,$p' | grep -c 'P2.104\|P2.106'` gives 0.
- **Owner:** 02-master-fixes
- **Action:** Update §9 and §13 on 02-master-fixes, then restack.

### DUPES-R22: The exception boundaries' renumbering (2b to 2c) by 15b58a821 stopped partway (root-cause; low)

- **Findings:** 02a-qt-floor:XPLAN-3, 02a-qt-floor:HIST-2, 02c-exception-boundaries:PLAN-7, 02a-qt-floor:XPLAN-6, 02b-qt-ceiling:TESTS-7, 02-master-fixes:DOCS-12, 02a-qt-floor:XPLAN-5
- **Statement:** One cause: 15b58a821 put the ceiling at 2b but left references to the old order. 'plan 2b's EB.4' remains in Tests/Fuzz/README.md and LEDGER_02 (105, 220, 439); PLAN_02c's intro and §4 remain; LEDGER_03's base was stale (fixed later); and at 02-master-fixes, PLAN_rules names a branch `02b-exception-boundaries`. One fix: grep '2b' references to EB and the floor order and update them.
- **Evidence:** `git grep -n "plan 2b's EB" 05-semantics -- Tests .claude` gives Tests/Fuzz/README.md:290 and LEDGER_02_master_fixes.md:105, 220 and 439. `git show 02-master-fixes:.claude/PLAN_rules.md | sed -n 21p` gives '`02b-exception-boundaries`'.
- **Owner:** 02a-qt-floor
- **Action:** Fix the plan 2 files' references on 02-master-fixes (where they live) and PLAN_02c in 15b58a821 on 02a, then restack.

### DUPES-R28: P4.8's promised revision of plan 4 §1.2 ('the undo restores nothing') was never made (root-cause; low)

- **Findings:** 04-ics-and-format:PLAN-12, 04-ics-and-format:RELOAD-3
- **Statement:** P4.8 is done, but §1.2 still states the pre-fix behaviour for every case, and RELOAD-3 shows that the sentence was wrong for the shrinking and two-instance cases.
- **Evidence:** PLAN-12: 'Across the branch the plan file changes in one line only (§2.9)'. RELOAD-3's corrected fix: 'Revise or drop plan §1.2's sentence, as P4.8 promised.'
- **Owner:** 04-ics-and-format
- **Action:** Revise §1.2 on 04 and name the commit in P4.8.

### DUPES-R29: Two golden directories (WireGeometry, SavedPayload) lack the stale-golden check every other one has (root-cause; low)

- **Findings:** 01-characterization:SCENE-3, 01-characterization:HIST-11, 01-characterization:INFRA-2, 01-characterization:SCENE-2
- **Statement:** One cause: addFileRows() catches only a missing directory, so suites must add an 'every golden has an input' slot, and plan 1 did so for all but these two. HIST-11's 'only directory' is wrong: SavedPayload also lacks one.
- **Evidence:** `git grep -n EveryGoldenHas 05-semantics -- Tests` lists TestIcPreviewSnapshot, TestPointerSnapshot, TestSceneSnapshot:453, TestSimulationTraceSnapshot and TestStackingSnapshot, with no TestFiles and no WireGeometry slot.
- **Owner:** 01-characterization
- **Action:** Add both checks on 01 (see D11 and D12).

### DUPES-R32: ee4b01fd1 left the suite to CI, but plan texts still rely on a local whole-suite run (root-cause; low)

- **Findings:** 01-characterization:PROPS-3, 02a-qt-floor:XPLAN-8, 00-plans:RULES-5
- **Statement:** One cause: the 2026-11-01 rule change ('the whole suite and the rest are CI's') was not propagated. PLAN_01 §3.13, its risk row and the TestLanguageManager comment still name a local suite run as the guard, and PLAN_02b's pitfall still requires one. RULES-5's compile-alone rule was reversed the same way (superseded).
- **Evidence:** `git log -S 'which covers Qt 6.8 and 6.9' -- PLAN_rules.md` gives ee4b01fd1 (01), the commit that rewrote the rule. The findings quote PLAN_01:236 and PLAN_02b:86 at the tip.
- **Owner:** 01-characterization
- **Action:** Reword PLAN_01 on 01 and PLAN_02b on 02a, then restack.

### DUPES-R35: Plan 4's 'header in file order' rests on a misread of master and was never revised after landing (root-cause; low)

- **Findings:** 00-plans:P04-2, 04-ics-and-format:PLAN-11
- **Statement:** Master's header was already position-sorted like the pins (P04-2). Plan 4 then landed the pins' order and saved order keys, yet §2.4 and P4.D3 still say 'in file order', and no test builds the undo scene.
- **Evidence:** PLAN_04 at the tip: 270 '| P4.4 | ... the header in file order', 296 'P4.D3 ... in file order', 323 'Header and pins from one rule in file order'.
- **Owner:** 04-ics-and-format
- **Action:** Revise §2.4, P4.D3 and the risk row on 04 to the order that landed.

### DUPES-R36: Plans 3 and 4 change fuzz harnesses without the run their rules required; the rule itself later changed (root-cause; low)

- **Findings:** 00-plans:P04-4, 00-plans:P03-9, 00-plans:RULES-12
- **Statement:** PLAN_rules at 00-plans required a slice that changes a harness to finish after an overnight run, and plans 3 and 4 did not account for it. The rule was later replaced by coverage-guided rounds (RULES-12), which superseded or fixed both plan findings.
- **Evidence:** Finding statuses: P04-4 superseded, P03-9 fixed-later, RULES-12 superseded. CLAUDE.md's Fuzzing section at the tip: 'a change that adds or changes a harness lands after its rounds'.
- **Owner:** 00-plans
- **Action:** None at the tip, beyond confirming that plans 3 and 4 recorded their rounds.

*Coverage:* I scanned all 628 findings three ways: a per-file dump of every problem statement (DUPES/byfile.txt, 780 lines, read in full), a TF-IDF cosine pass over every pair of findings (DUPES/sim.txt, the 300 pairs above 0.25, each pair read), and an index of distinctive tokens (row IDs, Class::method names) shared across findings (DUPES/tokens.txt). Each candidate cluster was confirmed against the full problem text (DUPES/show.py) and against the tree. Where it lives at the tip I read it with `git show 05-semantics:<file>`, `git grep`, `git merge-base --is-ancestor` and `git log -S`. I ran Scripts/check_exception_inventory.py on exported trees of f780a8620, 25901d224, 9f1f197a6 and 52f4cf000. The result is 97 duplicate clusters and 36 root-cause groups, covering 341 distinct finding keys. The key lists are validated against findings.json in DUPES/keys.txt. Candidate pairs rejected after reading: 03:HIST-03/PRESENT-2 (different caches: variants are now bounded by dropLeastRecentlyShown, ElementPictures.cpp:257-276, while PRESENT-2 is about Picture bases); P02a-8/02a:HIST-7; P09-2/02:SCENE-UNDO-6; P08-13/P08-14; P09a-3/P10-8; 02:IC-1/04:FORMAT-03; 02a:CI-4/USERDOCS-8; 02b:VIEW-1/VIEW-5; P02-2/02:SIM-CODEGEN-7; P06-15/P08-4 as a duplicate (they share only a root cause, kept in R18). Singletons are skipped. Owners come from `git log -S` (first commit) plus `merge-base --is-ancestor` against each branch.

## Contradictions

### CONTRA-1: Re-mapping QF.7/QC.5/EB.16 to the baseline's hash makes the ledger cite a tree that was never measured (fix-conflict; medium)

- **Findings:** 02a-qt-floor:HIST-1, 02a-qt-floor:PLAN-2, 02a-qt-floor:COMPLETE-7, 02a-qt-floor:PLAN-7, 02b-qt-ceiling:HIST-1, 02b-qt-ceiling:PLAN-5, 02c-exception-boundaries:HIST-7, 02c-exception-boundaries:PLAN-2
- **Statement:** HIST-1, PLAN-2, COMPLETE-7 and their 02b and 02c siblings fix the measurement hash by re-mapping it to RENDERING_BASELINE.md's commit (3a8bfebb3, b060c198a, 7d72bdf75). HIST-1's verifier calls that re-map 'right for a rendering measurement' because the two copies have the same code. PLAN-7 says 3a8bfebb3 is not the measured tree. PLAN-7 is right. The off-branch hash (adc9c7258) and the baseline's hash (3a8bfebb3) have identical code, and both hold plan-2 code written after the 2026-10-31 measurement. So neither names the tree that was measured. The re-map alone would leave both records citing an unmeasured tree. The 12-10 rule (a check run on code that has changed since keeps its hash) cannot be met either: no surviving copy predates the measurement, and the cited copies are on no ref.
- **Evidence:** `git diff --stat adc9c7258 3a8bfebb3 -- App Scripts MCP Tests/Perf` prints nothing. `git log --format='%h %ad %s' --date=short 1994a642c..3a8bfebb3 -- App MCP` lists 21e3df371 (2026-11-01) and 9515322e5, 63621a923, ab73d69a5, f79df06ab, 9462a490a (2026-11-02), plus 97eb70b47 (10-31). The same six post-10-31 commits are under b060c198a and 7d72bdf75. 05-semantics LEDGER_02a:24 reads 'Measured 2026-10-31 at `adc9c7258`', and QC.5 and EB.16 also say 'Measured 2026-10-31'. All copies (adc9c7258, 3a8bfebb3, a85c729ba, 18c003a0c) have committer date 2026-11-02, so `git log --all --grep` finds no 10-31 copy. `git for-each-ref --contains` gives 0 refs for adc9c7258, 59d41bbcd and a3273bf96. The rule text is at 05-semantics LEDGER_01_characterization.md:217-220.
- **Action:** Do not apply the bare re-map. In QF.7, QC.5 and EB.16, and in their RENDERING_BASELINE rows, cite the on-branch copy as the measurement's 'place on this branch'. State that the measured tree came before P2.101 to P2.106 (and P1.41/P1.42), which later restacks put beneath it, the way P3.27 words it. Or re-measure at the current commit.

### CONTRA-7: IC-5's option to keep 'files' off the clipboard would block the fix that RELOAD-1 and P04-3 need (fix-conflict; medium)

- **Findings:** 02c-exception-boundaries:IC-5, 04-ics-and-format:RELOAD-1, 00-plans:P04-3
- **Statement:** IC-5's corrected fix offers to restrict writing and reading an IC's 'files' entry to undo/redo snapshots, keeping it out of the clipboard and the clone drop. RELOAD-1's corrected fix makes every InMemorySnapshot restore load the carried bytes. Paste and clone are InMemorySnapshot reads, so that same rule would close P04-3: a pasted file-backed IC whose old definition an undo restored currently loads the file's new bytes. Option (a) removes the bytes P04-3 needs. P04-3's evidence ('the clipboard ... carries no file copies') is also stale since f027faf0f: the clipboard's IC records carry 'files', as IC-5 shows. P04-3's conclusion still holds, because carried bytes are used only when the file is gone or under restoreCapturedFiles, which only UpdateBlobCommand runs.
- **Evidence:** 05-semantics:App/Element/IC.cpp:90-97 writes 'files' for any InMemorySnapshot. IC.cpp:205-212 reads it for any InMemorySnapshot, inside withCarriedFiles. ICLoader.cpp:129 `if (!onDisk || s_icRestoreCaptured)`. s_icRestoreCaptured is set only at ICLoader.cpp:485-490 (restoreCapturedFiles), and `git grep restoreCapturedFiles 05-semantics -- App` finds only Commands.cpp:1775/1797. ClipboardManager.cpp:321/:336 and SceneDropHandler.cpp:102 use InMemorySnapshot (per IC-5).
- **Action:** Take IC-5's option (b): record that paste and clone restore from carried files, and apply IC-1's save fix to them. Implement RELOAD-1's every-restore semantics, with a paste probe after a reload's undo that closes P04-3. Drop option (a), or give P04-3 another way to carry the definition. Correct P04-3's evidence about what the clipboard carries.

### CONTRA-10: P02-15 says the tip PLAN_rules removes the landed-plan conflict; DOCS-1 and XOWN-4's verifier show it is still there (contradiction; low)

- **Findings:** 00-plans:P02-15, 00-plans:XOWN-4, 01-characterization:DOCS-1
- **Statement:** P02-15 is marked superseded on the grounds that tip PLAN_rules lines 121-125 'remove the conflict'. 01 DOCS-1 (confirmed live) and XOWN-4's verifier find that the same §3 bullet's bold title still says 'nothing landed is rewritten', the opposite of its body. DOCS-1 is right: the conflict now sits inside one bullet.
- **Evidence:** `git show 05-semantics:.claude/PLAN_rules.md | sed -n 116,125p`: line 116 reads '- **Each commit correct from its first line; nothing landed is rewritten.**', and line 121 reads 'A plan that has landed is rewritten too when work belongs to it'.
- **Action:** Mark P02-15 as residual-live, with the same fix as DOCS-1 and XOWN-4: retitle the bullet to match its body.

### CONTRA-11: Reviews read the record-commit rule two ways, and RULES-8's fixed-later ignores seven stale ledger headers (contradiction; low)

- **Findings:** 02b-qt-ceiling:PLAN-8, 04-ics-and-format:PLAN-14, 00-plans:RULES-8, 01-characterization:CI-2, 01-characterization:DOCS-2, 01-characterization:HIST-1, 02-master-fixes:DOCS-1
- **Statement:** 02b PLAN-8's verifier reads PLAN_rules' '(a record commit is named in the log)' as requiring each record commit's own hash in the log, and lists every 02b record commit as breaking it. 04 PLAN-14's verifier refutes exactly that reading, using ae9d94050's message: the log line names the code commit it records, and the rule asks for code commits only. PLAN-14 matches the author's intent. 00-plans RULES-8 calls the rule 'fixed-later', but only LEDGER_04's header was narrowed. The headers of the 01, 02, 02a, 02b, 02c, 03 and 05 ledgers still say 'The Commits column lists every commit of the item'. 01 CI-2, DOCS-2 and HIST-1 and 02 DOCS-1 rest on that stale text together with the ledgers' own explicit claims (P1.25, P2.81).
- **Evidence:** `git log -1 ae9d94050`: 'A record commit changes only the ledger, and the log line names the code commit it records ... the rule asks for code commits only.' 05-semantics PLAN_rules.md:70 reads 'every code commit is listed in its row (a record commit is named in the log)'. My scan of each ledger's 'The Commits column lists' sentence finds 'every commit of the item' in LEDGER_01, 02, 02a, 02b, 02c, 03, 05 and 06, and 'the code commits of the item; a record commit is named in the log' only at LEDGER_04:8.
- **Action:** Drop PLAN-8's verifier's list of 'unnamed' record commits. Mark RULES-8 as partly fixed, and narrow the other ledger headers to PLAN_rules:70's wording (done 2026-12-25, in all sixteen). Keep 01 and 02's findings only for the false claims made in P1.25 and P2.81 themselves.

### CONTRA-12: HIST-5 says plan 2 kept commitWhenWritten only while master declares 6.2; the CODE-2/COMPLETE-2 verifiers say it is kept on every Qt (contradiction; low)

- **Findings:** 02a-qt-floor:HIST-5, 02a-qt-floor:CODE-2, 02a-qt-floor:COMPLETE-2, 02a-qt-floor:PLAN-6
- **Statement:** HIST-5's problem says plan 2 kept the fix 'only while master declares 6.2', so at the floor it has no recorded reason. The CODE-2 and COMPLETE-2 verifiers say P2.D9 and §2.5 keep it as right on every Qt. The verifiers are right: 'while master declares 6.2' gives the reason plan 2 owns the fix, not a time limit on it. All four corrected fixes agree: keep the helper and reword the two comments that cite Qt 6.7.
- **Evidence:** 02a-qt-floor LEDGER_02_master_fixes.md:28 (P2.5): 'Right on every Qt; plan 2's while `master` declares 6.2 (P2.D9)'. PLAN_02_master_fixes.md:956-958 (P2.D9): 'The two Qt 6.7.3 fixes are plan 2's ... each fix is right on every Qt (no commit after a failed write ...)'. :86-88: 'Both are right on every Qt ... and land as `master`'s fixes while it still declares Qt 6.2'.
- **Action:** Correct HIST-5's premise. Apply the shared corrected fix (keep commitWhenWritten, reword FileUtils.h:43-45 and TestFileUtils.cpp:216, record it under the floor's §1.3).

### CONTRA-13: Tip-status labels that contradict the finding's own tip note or verifier (contradiction; low)

- **Findings:** 00-plans:P05-9, 00-plans:P01-5, 00-plans:P06-11, 00-plans:P10-15, 00-plans:RULES-10
- **Statement:** Several findings carry a tip status their own record contradicts. P05-9 is labelled fixed-later, its tip_note says 'No tip ledger row names #880', and its verifier says a todo row (P5.13a) records the open #880 probe. The verifier is right, so the item is open but recorded, not fixed. P01-5 is labelled fixed-later while its note says the tip plan's §3.4 and §3.7 still do not say rendering is on: the ledger is fixed, the plan text is not. P06-11, P10-15 and RULES-10 are refuted yet carry tip status 'live', so a count of live findings includes them.
- **Evidence:** `git show 05-semantics:.claude/LEDGER_05_semantics.md | sed -n 97p` contains 'probe the covering rule's sufficiency now (#880 shape, a single-cause later edge)' in the todo row P5.13a. `git show 05-semantics:.claude/PLAN_01_characterization.md | grep -n -i render` finds no rendering-on statement in §3.4 (lines 93-100) or §3.7. findings.json shows (refuted, live) for 00-plans:P06-11, P10-15 and RULES-10, and REVIEW_00_plans.md:2190/2260/2280 prints 'refuted ... at the tip: live'.
- **Action:** Relabel P05-9 as live-recorded (open in P5.13a) and correct its tip_note. Relabel P01-5 as partly fixed (plan text live). Set the tip status of refuted findings to n/a so the live counts exclude them.

### CONTRA-3: Stale Branch-line bases are blamed on the 12-10 rewrite, whose rule exempts a branch's base (contradiction; low)

- **Findings:** 02c-exception-boundaries:HIST-6, 02c-exception-boundaries:PLAN-3, 03-element-types:PLAN-5, 03-element-types:HIST-07, 04-ics-and-format:PLAN-09, 04-ics-and-format:HIST-8, 02a-qt-floor:PLAN-3, 02a-qt-floor:COMPLETE-6, 02a-qt-floor:HIST-3, 02-master-fixes:DOCS-13
- **Statement:** 02c HIST-6, 03 PLAN-5 and HIST-07 call the stale Branch-line hashes a miss of the 12-10 log line 'every hash cited re-mapped'. The 12-10 rule itself says 'a branch's base ... keep their hash', as DOCS-13's and 02a HIST-3's verifiers cite. So the rewrite was right to leave the bases alone, and the stated basis of those findings is wrong. The defect they describe is still real. Each header hash is a later restack copy, so it is neither the base at creation nor the current merge-base, and two of them are on no ref.
- **Evidence:** LEDGER_01:217-220 at 05-semantics: '...a check run on code that has changed since, a CI run, a branch's base and a named earlier copy keep their hash'. The header hashes: 9ae31e413 (02c) has committer date 2026-10-31 although the branch was 'created 2026-10-29'. 11f7685b4 (03) has 2026-10-31 for 'created 2026-10-30'. 9f9472faf (02a) has 2026-11-02 for 'created 2026-10-28'. `git for-each-ref --contains` gives 0 refs for 9ae31e413, 11f7685b4 and d8f9e8765. The current merge-bases are 02a 0e5188c8b, 02c 9bcc3310f, 03 c740be374 and 04 590ac9737 (`git merge-base`).
- **Action:** Correct the cited cause (the 11-02 restacks, not the 12-10 rewrite), and apply 02a HIST-3's corrected fix to every ledger. Decide whether the Branch line records the base at creation or the current one, then write it as a reachable creation point plus the current merge-base.

### CONTRA-4: The same inventory-history defect is labelled live in some reviews and fixed-later in others; EDIT-2 also names the wrong first failing commit (contradiction; low)

- **Findings:** 03-element-types:EDIT-2, 03-element-types:DESCRIPTOR-1, 03-element-types:HIST-01, 03-element-types:BUILD-2, 04-ics-and-format:PINS-08, 04-ics-and-format:HIST-1, 02c-exception-boundaries:HIST-1, 02c-exception-boundaries:PLAN-4
- **Statement:** Each of these findings reports intermediate commits that fail check_exception_inventory.py while the branch tip passes. 02c HIST-1/PLAN-4 and 03 HIST-01/BUILD-2 label this live. 03 EDIT-2/DESCRIPTOR-1 and 04 PINS-08/HIST-1 label it fixed-later. The failing commits are ancestors of 05-semantics and only a history rewrite removes them, so the consistent label is live (tree fixed, history broken). EDIT-2 also says the break 'starts at 40f56dd26, outside this unit'. That is wrong: it starts at 25901d224, as HIST-01, BUILD-2 and DESCRIPTOR-1 say. Their counts agree: HIST-01's 68 are code commits only, inside BUILD-2's 145.
- **Evidence:** My runs of `python3 -I Scripts/check_exception_inventory.py` on git-archive exports give 5ca57178e rc=0 and 25901d224 rc=1 ('ICRegistry.cpp:104 ... does not hold', ':96 ... no guardedSlot site'). 40f56dd26~1 and 40f56dd26 give rc=1 with the same lines. In `git rev-list --reverse 02c-exception-boundaries..03-element-types`, 25901d224 is #12 and 40f56dd26 is #37. On 02c, commits #38 f780a8620 to #56 e001091ad give rc=1 (19 commits) and 9ca21e8ca/c740be374 give rc=0 (CONTRA/02c_inv.txt). All are ancestors of 05-semantics.
- **Action:** Mark all eight findings as live (history), fixed in the tree. Correct EDIT-2's start commit to 25901d224. Fix them together in one rewrite that gives each commit its own inventory rows.

### CONTRA-5: PINS-08 and HIST-1 disagree on how many commits fail after 9f1f197a6, and PINS-08's fold fix would write wrong lines (contradiction; low)

- **Findings:** 04-ics-and-format:PINS-08, 04-ics-and-format:HIST-1
- **Statement:** PINS-08 (and its verifier) say the check fails on 9f1f197a6 and three later commits: 2b3012c02, aa5622da1 and 1fd7fb017. HIST-1 says four. HIST-1 is right: 2c936e689 fails too. PINS-08's fix, 'fold the two line corrections into 9f1f197a6', is the same flaw HIST-1's verifier found in HIST-1's own fix. 52f4cf000 re-lines the rows to 407 and 524 for its own moves, so folding them into 9f1f197a6 is wrong there. 9f1f197a6 needs 404 and 520.
- **Evidence:** My runs on exported trees: 9f1f197a6, 2b3012c02, aa5622da1, 2c936e689 and 1fd7fb017 each give rc=1 with 'ICLoader.cpp:404 ... does not hold', ':405 ... no throw site', ':520', ':521'. 52f4cf000 gives rc=0 ('124 throw, 53 catch, 94 guardedSlot'). These are commits 21 to 26 of `git rev-list --reverse 03-element-types..04-ics-and-format`.
- **Action:** Use HIST-1's corrected fix: write ICLoader.cpp:404 and :520 in 9f1f197a6, and leave 52f4cf000's own 404→407 and 520→524 re-line. Correct PINS-08's list to four commits, adding 2c936e689.

### CONTRA-6: FORMAT-02's verifier says a document opened with its IC file missing saves byte for byte; EMBED-07 says it does not (contradiction; low)

- **Findings:** 04-ics-and-format:FORMAT-02, 04-ics-and-format:EMBED-07
- **Statement:** FORMAT-02's verifier calls claim (1) overstated: 'with the file missing at both the open and the save, the empty hash round-trips byte for byte'. EMBED-07 (confirmed) says a document that holds hash H, opened with the file gone and saved with no edit, is not byte-identical. EMBED-07 is right, and FORMAT-02's claim (1) describes the same case. The registry caches nothing for a file it cannot open, so copyOf writes an empty hash in place of H. The verifier's round trip holds only for a document whose saved hash was already empty.
- **Evidence:** 04-ics-and-format:App/Scene/Workspace.cpp:54-58: `const QByteArray &read = scene.icRegistry()->cachedFileBytes(file); return ICLoader::packFileCopy(read.isEmpty() ? QByteArray() : ICLoader::fileHash(read), bytes);`. ICRegistry.cpp:40-62: when open fails, it returns a static empty QByteArray and does not insert into m_fileCache.
- **Action:** Keep FORMAT-02's claim (1) as stated. Both corrected fixes already agree: keep the hash the document was opened with when the registry holds no bytes, and never write an empty hash.

### CONTRA-2: P3.27's mid-plan hash: PLAN-5's re-map breaks the rule that DOCS-13's verifier and HIST-07 apply (fix-conflict; low)

- **Findings:** 03-element-types:PLAN-5, 03-element-types:HIST-07, 02-master-fixes:DOCS-13
- **Statement:** 03 PLAN-5's fix re-maps P3.27's mid-plan measurement from 2c33767a1 to 3405e3661 to match RENDERING_BASELINE.md. DOCS-13's verifier holds that a check run on code that has since changed keeps its hash, and HIST-07 re-maps only 3d8c16258. Those two are right. 2c33767a1 is the original copy from 10-31, the tree that was measured. 3405e3661 differs from it in 34 App files, so the ledger's 2c33767a1 follows the 12-10 rule, and the baseline file's 3405e3661 is the citation that names an unmeasured tree. Both fixes also keep P3.27's claim that 3d8c16258 (= a85e40cb9) differs from the measured sources 2ca08484e 'only by P2.102's two sink calls'. That claim is false: P2.103 to P2.106 are under it too.
- **Evidence:** `git log -1 --format='%cd' 2c33767a1` gives 2026-10-31 and 3405e3661 gives 2026-11-03. `git diff --stat 2c33767a1 3405e3661 -- App MCP` shows '34 files changed, 276 insertions(+), 95 deletions(-)'. `git diff --stat 2ca08484e 3d8c16258 -- App MCP` shows 9 files: BeWavedDolphin.cpp, DolphinCommands.{h,cpp}, AudioService.cpp, Commands.{h,cpp}, ICRegistry.{h,cpp} and ElementEditor.cpp (124+/13-). The P3.27 row is at 05-semantics LEDGER_03:97, the baseline citation of 3405e3661 at RENDERING_BASELINE.md:51, and the rule at LEDGER_01:217-220. 2c33767a1 and 2ca08484e are each on 0 refs.
- **Action:** Apply HIST-07's re-map of 3d8c16258 to a85e40cb9 only. Keep 2c33767a1, and make RENDERING_BASELINE.md:51 say the mid-plan count was taken at 2c33767a1, whose on-branch place 3405e3661 now carries later plan-2 code. Correct 'differs only by P2.102's two sink calls' to name P2.102 to P2.106. Since the kept hashes are on no ref, record their trees, or note that they may be pruned.

### CONTRA-8: RELOAD-4's original fix narrows captured restores while RELOAD-1 widens them (fix-conflict; low)

- **Findings:** 04-ics-and-format:RELOAD-4, 04-ics-and-format:RELOAD-1
- **Statement:** RELOAD-4's proposed fix is to limit the captured-file restore to a reload's own UpdateBlobCommand. RELOAD-1 says every other restore is already wrong because it reads the disk, and asks for captured semantics on all snapshot restores. Applied together, the two fixes undo each other. The verifiers settled it in RELOAD-1's favour: RELOAD-4's corrected fix drops the narrowing and keeps an honest copy hash instead, and RELOAD-1's corrected fix depends on that hash change. The raw RELOAD-4 fix must not be used.
- **Evidence:** `git grep -n restoreCapturedFiles 05-semantics -- App` gives only Commands.cpp:1775/1797, so only UpdateBlobCommand restores captured bytes. ICLoader.cpp:129 shows that any other restore with the file on disk reads cachedFileBytes. The verifier texts are in findings.json (RELOAD-4 corrected_fix: 'Do not limit the captured restore to the reload's command alone'; RELOAD-1 corrected_fix: 'Do this together with the hash fix in RELOAD-4').
- **Action:** Implement RELOAD-1's corrected fix together with RELOAD-4's corrected hash fix (the per-file bytes last shown to the user). Treat RELOAD-4's original 'limit to the reload's command' as withdrawn.

### CONTRA-9: P02a-5's corrected fix (deprecation cutoff to 0x060800 in the floor commit) breaks the build, as 02a's verifiers show (fix-conflict; low)

- **Findings:** 00-plans:P02a-5, 02a-qt-floor:CODE-4, 02a-qt-floor:COMPLETE-1
- **Statement:** 00-plans P02a-5's corrected fix still says 'raise it to 0x060800 in the floor's commit'. The verifiers of 02a CODE-4 and COMPLETE-1 show that this removes QApplication::setActiveWindow, which three tests call on purpose. The build then fails unless those calls are replaced first, and a lower override in one translation unit cannot work because of the shared precompiled header. The 02a verifiers are right.
- **Evidence:** /home/torres/Qt/6.9.3/gcc_64/include/QtWidgets/qapplication.h:82-85: `#if QT_DEPRECATED_SINCE(6, 5) ... static void setActiveWindow(QWidget* act); #endif`. `git grep -n setActiveWindow 05-semantics -- Tests` finds calls at TestFileDialogProvider.cpp:51, TestMainWindowGui.cpp:102 and TestElementEditor.cpp:88, each commented as required for offscreen. CMakeLists.txt:48 is still 0x060200.
- **Action:** Replace P02a-5's fix with COMPLETE-1's corrected fix. Either swap the three calls for an activation helper that works offscreen and then raise the cutoff (0x060400 is the highest that compiles without the swap), or record with a QF row why the cutoff stays.

*Coverage:* I read all 628 findings, grouped by file (CONTRA/byfile.txt), by commit (CONTRA/bycommit.txt) and by tip status, and checked every refuted or needs-run verdict (CONTRA/refuted.txt) against the confirmed findings it touches. I also pulled out the "partly" verdicts that dispute a confirmed sibling (CONTRA/partly_pairs.txt). Every candidate contradiction was settled by reading the refs with git show, git diff, git log and git for-each-ref. I also ran Scripts/check_exception_inventory.py on exported trees: 03 commits 5ca57178e, 25901d224 and 40f56dd26~1/40f56dd26; 04 commits 21 to 26; and all 02c commits from f780a8620 on (outputs in CONTRA/inv*). Some rule-wording overlaps did not lead to opposite claims, and I did not pursue them. That covers circuit bounds (P04-10/P09-6), the drag ghost (DRAG-1/P10-2), the plan-8 attribution (XOWN-3/XFWD-7), the wasm push fix (already corrected by both verifiers) and FORMAT-01/PINS-04 ordering. Pure duplicates were left to the DUPES unit.

## Artifacts the restacks left

### RESTACK-4: 02a: the ledger and RENDERING_BASELINE.md cite different copies of the floor's baseline measurement (citation-split; medium)

- **Findings:** 02a-qt-floor:HIST-1, 02a-qt-floor:PLAN-2, 02a-qt-floor:COMPLETE-7, 02a-qt-floor:HIST-4
- **Statement:** QF.7's row (LEDGER_02a:24) and its log line (:46) say the baseline was measured at adc9c7258. No ref reaches that commit. RENDERING_BASELINE.md:14 cites 3a8bfebb3 for the same measurement: the same subject, the same author date (10-31 20:40), and the same numbers (clocked_2000 21.98 G vs 21,975,138,126). The two copies' App trees are identical, and their Tests trees differ only in TestICRegistry.cpp. Under the policy at LEDGER_01:217-220, a copy whose code is the current commit's is re-mapped, so the ledger should cite 3a8bfebb3. The split holds at every tip from 02a-qt-floor to 05-semantics.
- **Evidence:** At 02a, 02b, 02c, 03, 04 and 05, `git show <tip>:.claude/RENDERING_BASELINE.md` gives `| 02a | \`3a8bfebb3\``, and the ledger gives "Measured 2026-10-31 at `adc9c7258`". `git merge-base --is-ancestor adc9c7258 05-semantics` gives no, and reach.json lists no ref containing it. `git diff --shortstat adc9c7258 3a8bfebb3 -- App Tests` gives 1 file changed (TestICRegistry.cpp).
- **Action:** In 02a's ledger, re-map QF.7's row and its log line to 3a8bfebb3 in the commit that wrote them, as the 12-10 policy requires. Then restack.

### RESTACK-5: 02b: the ledger (59d41bbcd) and RENDERING_BASELINE.md (b060c198a) disagree on the ceiling's baseline commit (citation-split; medium)

- **Findings:** 02b-qt-ceiling:HIST-1, 02b-qt-ceiling:PLAN-5, 02b-qt-ceiling:COMPLETE-6, 02b-qt-ceiling:HIST-2, 02a-qt-floor:HIST-1
- **Statement:** QC.5 (LEDGER_02b:26) and its log line (:54) cite 59d41bbcd, which no ref reaches. RENDERING_BASELINE.md:15 cites b060c198a, which is on the branch. Both commits have the subject "docs: record the Qt ceiling rebased onto plan 1's rendering baseline" and the author time 10-31 20:40:19. Their App trees are identical, and their Tests trees differ only in TestICRegistry.cpp, so the policy requires the re-map. The split holds at every tip from 02b-qt-ceiling to 05.
- **Evidence:** The tip comparison prints `LEDGER_02b_qt_ceiling: Measured 2026-10-31 at \`59d41bbcd\`` beside `| 02b | \`b060c198a\`` at every tip from 02b to 05. `git diff --shortstat 59d41bbcd b060c198a -- App Tests` gives 1 file changed, 28/25. reach.json: none.
- **Action:** Re-map QC.5's row and log line to b060c198a in the commit that recorded them.

### RESTACK-6: 02c: EB.16 cites a3273bf96, while RENDERING_BASELINE.md cites 7d72bdf75, for the same measurement (citation-split; medium)

- **Findings:** 02c-exception-boundaries:HIST-7, 02c-exception-boundaries:PLAN-2, 02a-qt-floor:HIST-1
- **Statement:** LEDGER_02c:32 and :119 cite a3273bf96, which no ref reaches. RENDERING_BASELINE.md:16 cites 7d72bdf75, which is on the branch. Both have the subject "docs: record the exception boundaries rebased onto plan 1's rendering baseline" and the author time 10-31 20:40:20. Their App trees are identical, and only TestICRegistry.cpp differs. The split holds at every tip from 02c to 05.
- **Evidence:** `git show 05-semantics:.claude/RENDERING_BASELINE.md` line 16 reads `| 02c | \`7d72bdf75\``. LEDGER_02c:32 reads "Measured 2026-10-31 at `a3273bf96`". `git merge-base --is-ancestor a3273bf96 05-semantics` gives no, and reach.json lists no ref. `git diff --shortstat a3273bf96 7d72bdf75 -- App Tests` gives 1 file changed.
- **Action:** Re-map EB.16's row and log line to 7d72bdf75 in the commit that wrote them.

### RESTACK-7: 03: P3.27's two baseline counts cite copies other than RENDERING_BASELINE.md's, and in one pair the baseline is the side that breaks the policy (citation-split; medium)

- **Findings:** 03-element-types:PLAN-5, 03-element-types:HIST-07
- **Statement:** The end-of-plan count is a defect in the ledger. LEDGER_03:97 calls 3d8c16258 "its place on this branch". 3d8c16258 is on no branch, and its App and Tests trees are identical to a85e40cb9's, which RENDERING_BASELINE.md:17 cites. It should be re-mapped. 2ca08484e, which the same sentence names as on no branch, is an allowed named copy.

  The mid-plan count is also split, but the other way round. LEDGER_03:97 and :180 cite 2c33767a1, while RENDERING_BASELINE.md:51 cites 3405e3661. These two copies differ in 34 App files, so this was a check run on code that has changed since, and the policy keeps its hash. The ledger's 2c33767a1 complies, and the baseline's 3405e3661 is the re-map the policy forbids. PLAN-5 treats the ledger as the stale side for this pair.
- **Evidence:** `git diff --shortstat 3d8c16258 a85e40cb9 -- App Tests` gives no output (the trees are identical). `git diff --shortstat 2c33767a1 3405e3661 -- App` gives 34 files changed, 276 insertions and 95 deletions. `git log -1 --format='%ad %cd'`: 2c33767a1 has author and commit dates of 10-31 20:41 and 10-31 21:53. The policy is at `git show 05-semantics:.claude/LEDGER_01_characterization.md` lines 217-220.
- **Action:** Re-map 3d8c16258 to a85e40cb9 in P3.27. For the mid-plan count, either put back the measured copy (2c33767a1) at RENDERING_BASELINE.md:51, or state that the count was taken on 2c33767a1's code. Do not re-map 2c33767a1 in the ledger.

### RESTACK-9: LEDGER_01 credits slice 5's CI runs to 919300571 in P1.29 but to 26e08f319 in its own log (citation-split; medium)

- **Findings:** 01-characterization:HIST-3, 01-characterization:PERF-9
- **Statement:** P1.29 (LEDGER_01:53) says "At `919300571`, whose code the branch's tip keeps, Build (run 40094865188) ...". Log line 206 says "slice 5 is green on CI at `26e08f319`", and no ref reaches 26e08f319. Code commit 974dadd04 made the row's edit without mentioning it (RESTACK-11). The two commits differ only in 7 .claude files and have no code difference. Even so, the policy says a CI run keeps its hash, so the row should name 26e08f319. PERF-9 says "a different tree (7 files differ)": that is true, but all 7 differences are .claude docs.
- **Evidence:** `git diff --stat 26e08f319 919300571` lists 7 files, all under .claude/. `git diff --name-only 26e08f319 919300571 -- . ':!.claude' | wc -l` gives 0. `git show 974dadd04 -- .claude/` changes "At `26e08f319`" to "At `919300571`" in P1.29.
- **Action:** Remove the P1.29 hunk from 974dadd04 so the row keeps 26e08f319, the commit CI ran. If the row should also say whose code the tip keeps, name 919300571 for that alone.

### RESTACK-1: 02c: the inventory check fails at 19 consecutive commits, from the commit that adds it to e001091ad (inventory-run; medium)

- **Findings:** 02c-exception-boundaries:HIST-1, 02c-exception-boundaries:PLAN-4, 02c-exception-boundaries:HIST-2
- **Statement:** First failing commit: f780a8620 ("ci: check the exception inventory against the sources"), which fails with 162 differences. Last failing commit: e001091ad. First passing commit: 9ca21e8ca ("docs: re-line the exception rows for the waveform and blob undo fixes"). The run is 19 of 02c's 21 commits from f780a8620 to the tip, and two of them are code commits: f780a8620 and 42a47ad28. The count of differences falls from 162 to 62 at 3628b1815, then to 42 at b11a69787, then to 0 at 9ca21e8ca. At f780a8620 the differences are spread across these sources: Serialization.cpp 64, BeWavedDolphin.cpp 38, ICRegistry.cpp 20, DolphinFile.cpp 16, Serializer.cpp 10, DolphinModelBuilder.cpp 6, CircuitExporter.cpp 4 and Commands.cpp 4. At b11a69787 two kinds of row are still off: the Commands.cpp:1735/1757 catches, which sit at 1745/1767, and 19 BeWavedDolphin guardedSlot rows, each off by 5. That contradicts b11a69787's own claim that the check passes. The existing findings are right on every count: HIST-1 says 19 commits from f780a8620 through e001091ad, and PLAN-4 says 19 of 21.
- **Evidence:** `git rev-list f780a8620^..02c-exception-boundaries | wc -l` gives 21. I ran each commit's own Scripts/check_exception_inventory.py on a `git archive <c> App MCP Scripts .claude/EXCEPTION_INVENTORY.md` export. It gives rc=1 at f780a8620 (n=162), 42a47ad28, 2d2017234, 1bd9ebd74, c35e048de and 7d72bdf75 (each n=162), at 3628b1815 (n=62), at b11a69787 (n=42), and at e001091ad (rc=1, checked directly). It gives rc=0 at 9ca21e8ca and at c740be374, with "124 throw, 53 catch, 94 guardedSlot". Output at RESTACK/out/<sha>.txt.
- **Action:** Rewrite 02c so that each commit whose code moved a site, or whose restack moved one, carries its own re-lined rows: fold the corrections now in 3628b1815, b11a69787 and 9ca21e8ca into the commits that moved the lines. Then re-run the check at every commit of the branch. If the history is kept as it is instead, record the failing run in the ledger and remove b11a69787's claim that the check passes.

### RESTACK-2: 03: the inventory check fails at 145 consecutive commits (68 of them code), 25901d224..bbd294572 (inventory-run; medium)

- **Findings:** 03-element-types:BUILD-2, 03-element-types:HIST-01, 03-element-types:DESCRIPTOR-1, 03-element-types:EDIT-2
- **Statement:** First failing commit: 25901d224. Last failing commit: bbd294572 ("docs: re-map the hashes in 03-element-types's ledgers after the restack onto plan 2's P2.106"). First passing commit: 0cc247005. The run is 145 of the branch's 158 commits, and 68 of them are not docs commits. The differences build up as follows:
  - 25901d224: 2. It writes ICRegistry guardedSlot :96 while the site is at :104.
  - b6d0f855a: 10. The Commands.cpp catches go stale.
  - cf73bde76: 14.
  - f1933e17d: 18.
  - d3ce33474: 68. The BeWavedDolphin guardedSlot rows go stale.
  - ec8ce477c: 66.
  - 0cc247005: 0.
  The two correcting commits are docs commits appended at the end of the branch, and the commits that moved the sites never got the fixes. The counts in BUILD-2 (145 of 158) and HIST-01 (all 68 code commits) are exact.
- **Evidence:** `git rev-list 25901d224^..bbd294572 | wc -l` gives 145. Excluding subjects that start with docs leaves 68. `git rev-list --count 02c-exception-boundaries..03-element-types` gives 158. The per-commit check results (RESTACK/per_commit.txt) are: 25901d224 rc=1 n=2, b6d0f855a n=10, cf73bde76 n=14, f1933e17d n=18, d3ce33474 n=68, ec8ce477c n=66, 0cc247005 rc=0. I checked bbd294572 directly and it gives rc=1. `git diff 5ca57178e 25901d224 -- .claude/EXCEPTION_INVENTORY.md` changes `ICRegistry.cpp:104` to `:96`, while 25901d224's diff does not touch ICRegistry.cpp.
- **Action:** When 03 is next rewritten, fold the corrections in ec8ce477c and 0cc247005 back into the commits that moved each site: 25901d224's ICRegistry rows, the Commands.cpp catches of b6d0f855a and cf73bde76, and d3ce33474's BeWavedDolphin guardedSlot rows. Then run the check at every commit, not only at the tip.

### RESTACK-12: 01: two code commits edit LEDGER_01 without saying so (unmentioned-edit; medium)

- **Findings:** 01-characterization:HIST-3, 01-characterization:PERF-9
- **Statement:** 2e15b068c ("test: pin what master's simulation computes step by step") changes `a02cf3b4d` to `8f9f71c22` in P1.25's Commits column. 974dadd04 ("feat(simulation): read the time through a source a caller can give") changes P1.29's CI commit from 26e08f319 to 919300571, which causes RESTACK-9. Neither message mentions a ledger.
- **Evidence:** mixed.txt lists both commits as touching LEDGER_01_characterization.md (1 line each) alongside code. `git log -1 --format=%B <c> | grep -ci 'inventory|ledger|EXCEPTION_INV|PLAN_0|.claude'` gives 0 for both. The hunks come from `git show --format= -U0 <c> -- .claude/LEDGER_01_characterization.md`.
- **Action:** Move the P1.25 hunk into the docs commit that records P1.25. Drop the P1.29 hunk (see RESTACK-9).

### RESTACK-15: A restack docs commit, 8a98e3127, edits a test golden, and its message describes that edit wrongly (unmentioned-edit; medium)

- **Findings:** 03-element-types:GOLDENS-2, 03-element-types:PLAN-1, 03-element-types:HIST-02, 03-element-types:BUILD-1
- **Statement:** 8a98e3127 ("docs: record element types rebased onto the exception boundaries' new hashes, the hashes re-mapped") changes Tests/Integration/TranslatableStrings/strings.txt by removing `ElementEditor	C6` and `ElementEditor	C7`. Those are b6d0f855a's leftovers: that commit removed only 7 of the 9 lines its message claims. 8a98e3127's message says instead that the golden "loses 'Change appearance' (plan 2's removal)". It also says that "the exception boundaries' ledger and the rendering baseline cite the new hashes", but its diff touches only LEDGER_03_element_types.md and strings.txt. This is the reverse of item (3): a docs commit that carries a code-side fix its message does not describe.
- **Evidence:** `git show --name-only --format= 8a98e3127` lists .claude/LEDGER_03_element_types.md and Tests/Integration/TranslatableStrings/strings.txt. `git show 8a98e3127 -- Tests/Integration/TranslatableStrings/strings.txt` shows `-ElementEditor	C6` and `-ElementEditor	C7`, and the context lines keep `Change appearance to ...`. The full message comes from `git log -1 --format=%B 8a98e3127`.
- **Action:** Fold the C6 and C7 removal into b6d0f855a, whose message already claims nine lines. Make 8a98e3127's message describe only the files it changes.

### RESTACK-8: Build 40135689835 is cited at cf2d4176b in LEDGER_02 and at 71b508d49 in LEDGER_02c (citation-split; low)

- **Findings:** 02c-exception-boundaries:HIST-5
- **Statement:** LEDGER_02:39 (P2.16) says "CI at `cf2d4176b` failed both macOS jobs (Build 40135689835 ...)". LEDGER_02c:31 (EB.15) cites the same run as "(`71b508d49`, Build 40135689835)". The two commits are copies with the same subject ("docs: record P2.15 green on CI, and P2.16") and the same author time, and they differ in 19 non-.claude files. The policy says a CI run keeps its hash, so LEDGER_02's off-branch cf2d4176b is the compliant side, and EB.15's re-map to 71b508d49 breaks the policy. The split holds at every tip from 02c to 05.
- **Evidence:** runsplit.py, which pairs each 11-digit run ID with the hash in the same sentence, reports run 40135689835 at tips 02c to 05 as [('71b508d49', on the branch, LEDGER_02c:31), ('cf2d4176b', not on the branch, LEDGER_02:39)]. `git diff --name-only cf2d4176b 71b508d49 -- . ':!.claude' | wc -l` gives 19.
- **Action:** Put back cf2d4176b, the commit the run built, in EB.15's row, so both ledgers name the commit CI ran on.

### RESTACK-3: 04: the inventory check fails at 5 consecutive commits, 9f1f197a6..1fd7fb017 (PINS-08 undercounts) (inventory-run; low)

- **Findings:** 04-ics-and-format:HIST-1, 04-ics-and-format:PINS-08
- **Statement:** First failing commit: 9f1f197a6, which writes ICLoader rows :405 and :521 while the sites are at :404 and :520. The run continues through 2b3012c02, aa5622da1, 2c936e689 and 1fd7fb017. First passing commit: 52f4cf000. HIST-1 says "the four commits after it", which is right. PINS-08 names only three (2b3012c02, aa5622da1, 1fd7fb017) and leaves out 2c936e689 ("docs: record P4.9 done at aa5622da1"), which also fails.
- **Evidence:** `git log --reverse --format='%h %s' 9f1f197a6^..1fd7fb017` lists 9f1f197a6, 2b3012c02, aa5622da1, 2c936e689 and 1fd7fb017. Running the check directly on an export of 2c936e689 gives rc=1. The output at 9f1f197a6 reads: `ICLoader.cpp:404: a throw site ... does not hold`, `:405 ... no throw site is there`, `:520 ... catch ... does not hold`, `:521 ... no catch site`. 52f4cf000 gives rc=0.
- **Action:** Fold 52f4cf000's re-line of the two ICLoader rows into 9f1f197a6. Correct PINS-08's count to four commits after 9f1f197a6, including 2c936e689.

### RESTACK-10: Unreported: LEDGER_03:94 (P3.24) compares screenshots at two copies on no branch whose App code is current (stale-citation; low)

- **Statement:** P3.24's manual pass says "Against the same driver on plan 2c's tip at `64a4d460d`, Qt 6.12.0 both, all 36 at `90cfcf4d0` pixel-identical". No ref reaches either commit. Their copies on the stack are 41b61fd29 (on 02c, 6 commits below its tip) and 62a1dee04 (on 03). Each pair has identical App trees, and the Tests trees differ only in TestICRegistry.cpp. Under the policy, these copies' code is the current commit's, so both hashes should have been re-mapped. None of the eight reviews reported this.
- **Evidence:** cites.py and reach.py show both commits as not on the branch and reached by no ref, at tips 03 to 05. `git log --format=%s` matching finds 64a4d460d's current copy at 41b61fd29 and 90cfcf4d0's at 62a1dee04. `git merge-base --is-ancestor 41b61fd29 02c-exception-boundaries` succeeds, and `git log --oneline 41b61fd29..02c-exception-boundaries | wc -l` gives 6. `git diff --shortstat 64a4d460d 41b61fd29 -- App Tests` and `git diff --shortstat 90cfcf4d0 62a1dee04 -- App Tests` each give 1 file changed.
- **Action:** In the commit that recorded P3.24, re-map 64a4d460d to its current copy and 90cfcf4d0 to 62a1dee04. Alternatively, mark them as named earlier copies.

### RESTACK-11: Other non-ancestor citations that name a change, or a check or base on an intermediate copy (stale-citation; low)

- **Findings:** 02c-exception-boundaries:PLAN-1, 02c-exception-boundaries:HIST-5, 02c-exception-boundaries:PLAN-3, 02c-exception-boundaries:INVENTORY-3, 02c-exception-boundaries:PLAN-6, 04-ics-and-format:HIST-8, 04-ics-and-format:PLAN-09, 01-characterization:HIST-4
- **Statement:** These citations are not on the branch and do not fall in the policy's allowed classes. Each holds at every tip from the one where it first appears through 05.
  - LEDGER_02c:114, "Tip checked at `2db3ddd6e`": an intermediate copy of 1bd9ebd74, committed 11-02 15:00, while the check is dated 10-30.
  - LEDGER_02c:73 a79c181a0 and :81 27072dba2: CI citations at intermediate copies, both committed 11-02, cited for 10-29/30 runs.
  - EXCEPTION_INVENTORY.md:13, "run on `141c90949`": a count taken on an 02b copy committed 10-31 21:31, after the 10-30 recount.
  - LEDGER_04:10: names d8f9e8765 as "the merge-base with `03-element-types`", which is false. The merge-base is 590ac9737, and d8f9e8765 is on no branch.
  - LEDGER_01:97, "the plan's corrections are `a889067e6`": a change citation of a copy reached only from probe/* refs. Its code equals that of c294bc9fa, which is on the branch.
  - LEDGER_04:198, "commit `9f7788ac1`'s subject says none remain": a commit no ref reaches, with no copy on the stack.
  The base lines 02c:11 (9ae31e413), 02c:50 (927dc3b83), 03:11/107 (11f7685b4) and 02a:35 (f73422ab7) fall in the policy's allowed "branch's base" class, but the reviews report them as wrong fork points.
- **Evidence:** `git merge-base 03-element-types 04-ics-and-format` gives 590ac9737. `git log -1 --format='%h a=%ad c=%cd'` gives 2db3ddd6e c=11-02 15:00 and 141c90949 c=10-31 21:31. cidate.py lists a79c181a0 and 27072dba2 as committed 2026-11-02 against log dates of 10-29 and 10-30. `git diff --stat a889067e6 c294bc9fa` shows only .claude changes, and reach.json puts a889067e6 on probe/qc2d-yardstick and probe/drag-ghost only. 9f7788ac1 has no subject match in master..05.
- **Action:** Re-map the change citations (a889067e6 to c294bc9fa, 2db3ddd6e to 1bd9ebd74) and fix LEDGER_04's merge-base claim to 590ac9737. For the CI and count citations, restore the copy the run or count actually used, or name the copy as an earlier one. Drop 9f7788ac1, or name it as an earlier, dropped commit.

### RESTACK-13: 03 and 02c: 18 code commits re-line the exception inventory without saying so; two more describe their edit wrongly (unmentioned-edit; low)

- **Findings:** 03-element-types:HIST-01, 03-element-types:EDIT-2, 03-element-types:DESCRIPTOR-1
- **Statement:** These code commits edit .claude/EXCEPTION_INVENTORY.md, and their messages never mention the inventory, a ledger or .claude:
  - 02c: 42a47ad28 (15 rows).
  - 03: b6d0f855a (6), edc85fb14 (1), 7612c409c (2), e7a14e236 (3), dc56d682a (2), 9ca589162 (1), cc91b4676 (12), 73b437f80 (1), 0ab1faa7a (6), aa116aaac (6), 53868b2e8 (6), 500a324a5 (3), 78a966958 (5), 8576e45c2 (6), f1933e17d (18), 8926ce3a9 (12) and d3ce33474 (24).
  Two more mention the edit but describe it wrongly. cf73bde76 says it moved "six command catches", but its diff renames the Demux and IC rows (load to loadState) and moves no Commands.cpp row. 25901d224 says the rows "follow the lines", but it sets the ICRegistry rows to :96 while the site is at :104. The reviews reported only these two mismatches, not the 18 silent edits. The other 03 code commits that edit the inventory do mention it.
- **Evidence:** mixed.txt and mixed_detail.txt: `git show --stat=200 --format= <c> -- .claude` and the message grep give inv/ledger-mentions=0 for each commit listed. `git show --format= -U0 cf73bde76 -- .claude/EXCEPTION_INVENTORY.md` changes the ElementAppearance.cpp row from 338 to 335 and renames the Demux.cpp:246 and IC.cpp:158 rows from `load()` to `loadState()`.
- **Action:** When 02c and 03 are next rewritten, add one sentence to each message saying which inventory rows move. Correct cf73bde76's and 25901d224's sentences to describe what their diffs do.

### RESTACK-14: 04 and 05: code commits edit the inventory, ledger or plan without saying so (unmentioned-edit; low)

- **Findings:** 04-ics-and-format:HIST-7, 04-ics-and-format:HIST-6, 04-ics-and-format:PINS-08
- **Statement:** In 04:
  - 81636b9ba (34 rows), a0b27c6b9 (13), 66abca3c8 (8) and 52f4cf000 (30) re-line inventory rows without saying so.
  - 6d41176f7 and 2b1a19761 also move P4.2 and P4.3 from todo to done, with mutation notes, in LEDGER_04 (HIST-7).
  - 9f1f197a6 re-lines the inventory one line off (RESTACK-3) and rewords PLAN_04 §2.9 from "boundary elements' ids" to "pins' port serial ids" (HIST-6).
  No review reported the silent inventory edits.

  In 05, 22b799047 ("status folds: an Error is a tag on an Unknown ...") moves P5.32 from todo to doing in LEDGER_05 without saying so. 05 has not been reviewed.
- **Evidence:** mixed_detail.txt and the message grep give 0 mentions for each commit listed. `git show --format= -U0 6d41176f7 -- .claude/LEDGER_04_ics_and_format.md` changes `| todo |` to `| done |` in P4.2, and the same command on 2b1a19761 does the same for P4.3. The same command on 22b799047 for .claude/LEDGER_05_semantics.md changes P5.32 from todo to doing. On 9f1f197a6 for PLAN_04 it shows the §2.9 wording change.
- **Action:** Move the ledger status flips into the record commits named for them (eb82a9827, 256c90078, and 05's next record). Name the inventory and plan edits in the code commits' messages.

*Coverage:* (1) Inventory runs. `git rev-list --reverse f780a8620^..05-semantics` lists 328 commits, none of them merges. 93 of them touch App/, MCP/Server/, .claude/EXCEPTION_INVENTORY.md or the check script (`git rev-list ... -- App MCP/Server .claude/EXCEPTION_INVENTORY.md Scripts/check_exception_inventory.py`). For each of those 93, I exported App, MCP, Scripts and the inventory with `git archive <c> ... | tar -x` and ran that commit's own `python3 Scripts/check_exception_inventory.py`. The script has only one commit in its history, f780a8620. Every other commit took the result of the last tested commit before it. 72 of the 93 fail, in exactly three runs (RESTACK-1 to 3). I re-checked the run edges and the tips directly: 2c936e689, e001091ad and bbd294572 give rc=1, and c740be374, 590ac9737, 0dc09d998 and 657d85b7b give rc=0 with "124 throw, 53 catch, 94 guardedSlot". Nothing fails after 52f4cf000. Results are in /tmp/claude-1000/s/255042384893/scratchpad/crosscheck/RESTACK/per_commit.txt and runs.txt, and each commit's output is in out/<sha>.txt.

  (2) Stale citations. For every .md in `git ls-tree <tip> .claude/` at all nine tips, I took every 7-40-character hex token that has both a letter and a digit. I resolved each with `git rev-parse --verify <t>^{commit}` and tested ancestry with `rev-list <tip>`. I then checked which of 151 refs reach each non-ancestor, and sorted it as either a copy of a stack commit (same subject as a commit in master..05, or reached by no ref, or only by probe/* refs) or a commit outside the stack. Scripts and data: cites.py, reach.py, lineage.py, classify.py, and cites.json, reach.json, lineage.json and classified.json. At 05-semantics, excluding the REVIEW files:
  - 271 citation lines (139 commits) name stack copies that are not on the branch.
  - 345 lines name outside branches: gpu-canvas (including the PLAN_02, 03, 06 and 09 evidence tables, whose subjects match stack commits but whose commits are reached only from gpu-canvas), spike/gpu-scene, perf/load-hotspots, temporal-engine, qtquick-rewrite and fix/inline-label-editor-dangling-target. These are named sources, not restack leftovers.
  - Hashes that do not resolve are external: c471d866d (the symbolic crate), a4ad34d5 (Mutter), 076e1659807d (install-qt-action), 8a2c3b50 (I99T) and f83308347 (a tree).
  - No tip cites a commit of a later stack branch: the "stack" reachability class came out empty.

  I classified the stack copies against the restack policy at LEDGER_01:217-220. That policy keeps the hash of a CI run, of a branch's base, of a named earlier copy, and of a check run on code that has changed since. It re-maps a change, and a copy whose code is the current commit's. I compared code with `git diff --shortstat <old> <copy> -- App Tests`. Allowed:
  - About 166 CI-run lines in LEDGER_01, 02, 02b, 02c, 03 and 04. LEDGER_02 alone has 129 lines naming 50 commits, every one a "CI green/failed at" or Build-run sentence.
  - Bases: 02c:11/50/55, 03:11/107, 02a:35 and 04:10.
  - Named copies: 2ca08484e, 0eb46b493, a7a538357, 16e0b0243, 85c69ada8, 1a3abfe97, ff23bd95e and 6e4e71c48 (LEDGER_05:386 and PLAN_05 R2), and the probes b459df797 and c4fa6100b.
  - Audit anchors 4b113b957, 59b6a703a and a2a37f576 (02-master-fixes:DOCS-13 was refuted on this point).
  - Checks on code that changed since:
    - 4ea3e17e3 (LEDGER_04:31/297): 12 App files differ from aa5622da1, and LEDGER_04:180 names it.
    - 4b884bf0e (LEDGER_05:74, PLAN_05:913): Tests differ from ec8d9dda6.
    - 2c33767a1 (LEDGER_03:97/180): 34 App files differ from 3405e3661.

  I did not check against gh which commit each CI run's head was, because there was no network. That claim stays with 02c-exception-boundaries:HIST-5. The 575 lines in the REVIEW_*.md files quote or name old copies as the subjects of findings. I sampled 46 whose context has no copy, re-map or ancestor word, and every one was a quote or evidence. They are allowed. Defects and splits are in RESTACK-4 to 10.

  Run splits (runsplit.py): I paired each 11-digit run ID with the single hash in the same sentence, across files. That found one cross-file split (RESTACK-8). A separate check (cidate.py) compared each cited commit's committer date with its log line's date. It is a weak signal, because the 12-10 rewrite kept committer dates, but it agrees with HIST-5 for a79c181a0 and 27072dba2.

  (3) Unmentioned edits. In master..05 there are 54 commits that touch both .claude/ and other files (mixed.txt). I checked each code commit's full message with `git log -1 --format=%B | grep -ci 'inventory|ledger|EXCEPTION_INV|PLAN_0|.claude'`, then read the hunks (mixed_detail.txt). 28 code commits edit .claude/ without saying so (RESTACK-11 to 14). Two more mention the edit but describe it wrongly: cf73bde76 (03-element-types:EDIT-2) and 25901d224 (03-element-types:DESCRIPTOR-1). One docs commit, 8a98e3127, edits a test golden that its message describes wrongly (RESTACK-15).

## What no review covered, and new findings

### GAPS-7: Plan 5's 51 code commits, with 665+/406- lines across 18 App files, have no review (gap; high)

- **Statement:** None of the eight workflow reviews covers 04-ics-and-format..05-semantics (116 commits, 51 of them code). REVIEW_05_reference_rounds.md reviews only the P5.4b-P5.6 report (07531d3f1..ec8d9dda6) and its spec questions. It cites none of the application-changing commits:
  - 22b799047: StatusOps folds
  - 506c9cda7: kernels, 29 files
  - cf0938d5a: power-on values
  - f2cee1f5b and 9f168bd01: memory stores Unknown
  - 3de64b1b4: restart
  - b78c7ee63: OutputMark, 32 files
  - 779db7659 and e21fed04f
  My static spot checks at the tip found no defect in these areas:
  - The exception inventory passes on every 05 commit that touches App/MCP (124/53/94).
  - fix_style changes nothing in 829 files.
  - 4-place registration of the 4 new test classes is complete, with labels.
  - CMakeSources is sorted, and a transitive emulation of CheckModelIncludes finds 0 violations.
  - No tr() string changed.
  They did find GAPS-1 to GAPS-5. Behaviour (kernels, folds, marks, the restart rule) has not been reviewed.
- **Evidence:** `git log --format=%h 04-ics-and-format..05-semantics | wc -l` gives 116. `git diff --stat 04-ics-and-format..05-semantics -- App MCP` gives '18 files changed, 665 insertions(+), 406 deletions(-)', including App/Simulation/KernelLogic.cpp (496 lines), App/Core/StatusOps.h, App/Element/OutputMark.h and App/Presentation/PicturePresenters.cpp. `grep -c <hash> .claude/REVIEW_05_reference_rounds.md` gives 0 for 22b799047, 506c9cda7, cf0938d5a, f2cee1f5b, 9f168bd01, 3de64b1b4, b78c7ee63, d5a3721ba, 779db7659 and e21fed04f. The inventory runs (scratch inv/<hash>) each print 'The inventory holds every site: 124 throw, 53 catch, 94 guardedSlot'.
- **Owner:** review workflow
- **Action:** Run the same per-area review workflow on 05-semantics's code commits (engine and kernels, presentation marks, IC components and goldens, tests, ledger), before plan 5 is called done.

### GAPS-10: Plan 2's plan text added on its branch was read only in parts; §10 Decisions and many §2/§3/§7 sections were never checked (gap; medium)

- **Statement:** PLAN_02_master_fixes.md grew by 623 inserted lines on 00-plans..02-master-fixes. The DOCS unit read only the intro, §1, §2.1, §2.25-§2.34, §9 and §11-§14. Code units read the sections of their own commits. The review cites no part of these sections:
  - §2.4-§2.15, §2.18, §2.27 and §2.28
  - §3.1, §3.2, §3.4, §3.5, §3.7-§3.14 and §3.17
  - §5.2 and §6.3
  - §7.1-§7.7
  - §10 (Decisions), of whose rulings it cites only P2.D9
  So the decisions written or changed on the branch were never checked against what landed.
- **Evidence:** `git diff --stat 00-plans..02-master-fixes -- .claude/PLAN_02_master_fixes.md` gives 623 insertions. `git show 02-master-fixes:.claude/PLAN_02_master_fixes.md | grep -n '^#'` puts §10 Decisions at :922-986. `grep -o -E '§ ?[0-9]+(\.[0-9]+)?' .claude/REVIEW_02_master_fixes.md | sort -u` shows none of the sections listed. `grep -o 'P2\.D[0-9]+'` finds only P2.D9. The DOCS coverage text says 'PLAN_02_master_fixes.md (intro, §1, §2.1, §2.25-§2.34, §9, §11-§14)'.
- **Owner:** review workflow
- **Action:** Have one doc unit read the uncited sections and every P2.D decision at 02-master-fixes against the code and the ledger rows.

### GAPS-11: CI results were checked for only three branches; the rest rely on the ledgers' 'green' records (gap; medium)

- **Statement:** Only three reviews inspected real CI runs: 01's CI unit (action pins via gh api), 02c's PLAN unit (gh run view on every run ID its ledger cites) and 04's BUILD unit (Build run 41676795106 on c162d8ffa, whose code equals the tip's). The reviews of 02, 02a, 02b and 03 say they did not verify the cited runs: 02 DOCS 'whether each cited CI run is green on GitHub (needs network)', 02a CI 'CI run IDs', 03 BUILD 'CI's Build workflow settles them'. Without network I could not check them either. GAPS-1 shows the gap is real: a Lint failure sits on the 05 tip.
- **Evidence:** `grep -c -E 'gh (run|api)|[Rr]un [0-9]{10,}'` per review gives 00:1, 01:11, 02:0, 02a:1, 02b:0, 02c:7, 03:0, 04:1. The quoted 'not checked' lines are in each review's Coverage section (e.g. REVIEW_02_master_fixes.md, DOCS unit).
- **Owner:** review workflow
- **Action:** Resolve every CI run ID cited in LEDGER_02, 02a, 02b and 03 with `gh run view --json headSha,conclusion`. Check that each head's tree matches the commit it stands for, and run the Lint, Build and Sanitizers workflows on the current 05 tip.

### GAPS-12: Claims no review could settle statically: Qt 6.12, 6.8 and 6.7 implementations, platform GUI behaviour, and runtime (gap; medium)

- **Statement:** Every unit worked from Qt 6.9.3's sources. Only headers exist for 6.12.0, the CI ceiling, and nothing for 6.8 or 6.7, so these stay open:
  - 6.12's QGraphicsView and QGraphicsScene implementations (02b COMPLETE and DRAG)
  - QAudioSink::reset() on 6.7 (02 ELEMENT)
  - QSaveFile on 6.8 (02a)
  - whether update_translations collects object libraries on 6.8 (00 P09)
  - macOS Cocoa drag on 6.12 and QtWayland's leave ordering (02b DRAG)
  - clang, MSVC and i386 -Werror diagnostics and Apple clang on macos-26 (03 BUILD, 04 BUILD)
  - every 'needs a run' finding: wheel clamp, morph reselect, double-click, IC-4's stall, BUILD-03, and others
  I could not settle any of them without builds or network.
- **Evidence:** `ls ~/Qt` gives 6.12.0 and 6.9.3. `ls ~/Qt/*/` shows Src only under 6.9.3. The not-checked lists are quoted in REVIEW_02a_qt_floor.md, REVIEW_02b_qt_ceiling.md and REVIEW_02c_exception_boundaries.md (Coverage), REVIEW_02_master_fixes.md (ELEMENT, SCENE-PLACE, IC) and REVIEW_04_ics_and_format.md (BUILD, HIST).
- **Owner:** review workflow
- **Action:** Run the named runs on a relwithdebinfo build in one batch, with the CI matrix for the platform-specific ones. Then mark each 'needs a run' finding confirmed or refuted in findings.json.

### GAPS-8: Fuzzing never reaches plan 4's new metadata (fileCopies, inputOrder, outputOrder) in malformed form (gap; medium)

- **Statement:** Plan 4 added three keys that a load parses: fileCopies (a nested {bytes, hash} map, unpacked by ICLoader::unpackFileCopy) and inputOrder/outputOrder (PinOrder::savedOrder, then ordered()). No fuzz harness builds them, the dictionary has no entry for them, and none of the 410 .panda seed sources holds them. FuzzRoundTrip reads only the well-formed copies and orders the application itself writes. So corrupted copies, hashes and order lists, such as duplicate, missing, non-numeric or oversized keys, are reached only by chance. No review checked fuzz coverage for 03 or 04: 04's BUILD unit records only 'No ... Tests/Fuzz changes' and that the harnesses use no removed API. This is against CLAUDE.md's fuzzing practice of changing the harness, seeds or dictionary to reach what a round misses.
- **Evidence:** `git grep -n -i 'fileCopies\|inputOrder\|outputOrder' 05-semantics -- Tests/Fuzz` gives nothing. `git show 05-semantics:Tests/Fuzz/panda.dict` has key_inputLabels, key_outputLabels, key_embeddedICs, key_fileBackedICs and key_blobRegistry, but no fileCopies or order key. build-seed-corpus.sh takes every *.panda under Examples/, Tests/BackwardCompatibility, Tests/Fixtures and Tests/Integration. A UTF-16BE key scan of all 410 .panda files archived from 05 prints '410 {'fileCopies': 0, 'inputOrder': 0, 'outputOrder': 0}'. App readers: Serialization.cpp:839-846 (deserializeFileCopies), ICLoader.cpp:567-572 (unpackFileCopy), PinOrder.cpp savedOrder/ordered.
- **Owner:** plan 4 (or the fuzz infrastructure owner)
- **Action:** Add dictionary tokens for the three keys and seed files that hold copies and orders, e.g. by saving a seeded circuit with a file-backed IC through WorkSpace::save at harness start-up. Then run one coverage round of fuzz_deserialize and fuzz_round_trip and read llvm-cov on unpackFileCopy and PinOrder::ordered.

### GAPS-1: Lint workflow fails on 05-semantics: a 121-column line in the up-down counter generator (new-finding; medium; verified: partly)

- **Statement:** Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235 is 121 characters long: `            and_id = await self.create_element("And", reset_and_x, 100.0 + (i * VERTICAL_STAGE_SPACING), f"reset_and{i}")`. ruff.toml sets line-length = 120. CI's 'Python lint (Scripts/Fixtures/Generators)' job runs `ruff check` and `ruff format --check` over Tests/Integration/IC/Generators/ (lint.yml:119 and :122), and a push touching Tests/Integration/IC/Generators/** triggers it (lint.yml:19). So both steps fail from 779db7659 to the tip. The same commit wrapped the matching lines in ic_builder_helpers.py correctly.
- **Evidence:** On an archive of 05-semantics (tree-05-semantics), `ruff check Scripts/ Tests/Fixtures/ Tests/Integration/IC/Generators/` gives `E501 Line too long (121 > 120) --> Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235:121`, 'Found 1 error.' `ruff format --check` gives 'Would reformat: Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py'. `git blame -L 235,235 05-semantics -- <file>` gives 779db76592 (2026-11-03). `git show 779db7659:<file> | sed -n 235p | awk '{print length}'` gives 121. Local ruff is 0.15.14 and CI pins ruff==0.15.22 (MCP/Client/requirements.txt); E501 behaves the same in both. The same checks on an archive of 04-ics-and-format pass: 'All checks passed!' and '83 files already formatted'. pylint is 10.00/10 at both refs.
- **Owner:** plan 5 (05-semantics)
- **Action:** Wrap the call as ruff format does (`and_id = await self.create_element(` with the arguments on the next line) and fold the change into 779db7659.
- **Verifier:** The facts hold, but this is not new: the tip already records it. 05-semantics:Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235 is 121 characters long (`awk '{print length}'` gives 121). `git blame` gives 779db76592. ruff.toml sets line-length = 120. lint.yml watches 'Tests/Integration/IC/Generators/**' on push, and its 'Python lint (Scripts/Fixtures/Generators)' job runs `ruff check` and `ruff format --check` over that directory. On my own archive of 05-semantics, ruff 0.15.14 reports 'Found 1 error.' and 'Would reformat: .../create_level5_up_down_counter_4bit.py'. On 04-ics-and-format it reports 'All checks passed!' and '83 files already formatted'. None of the 628 findings covers it (grep of index.tsv and findings.json). However, 05-semantics:.claude/CI_FAILURES_restack_20261210.md:167-174 ('## 7. 05: Lint, ruff E501') already records the same line, the same cause (779db7659, ruff not run before the push) and the same fix (wrap the call in 779db7659). That file was added by 585e57705, the tip commit. So the defect is real and still open, but it is already known and recorded, not a gap.

### GAPS-2: Plan 5 lands component and engine changes before the goldens they change, so intermediate commits fail the suite (new-finding; medium; verified: confirmed)

- **Statement:** 779db7659 adds a Reset input to the modulo and up-down counter components (.panda), but their goldens are regenerated only in later commits. The SystemVerilog goldens come in 917cdde1e (3rd commit after) and the SavedPayload, SceneSnapshot, IcPreview and trace goldens in bab15ac4c (5th after). In the same way, f2cee1f5b ('flip-flops store Unknown where data changes in the edge's round') leaves the trace goldens to 819c68eb1. At 779db7659 the saved-payload test compares a 6-input component with a 5-input golden. This breaks PLAN_rules.md:93 ('The application works after every commit') and :116 ('Each commit correct from its first line ... A fix to a commit of the plan in progress is folded into that commit'). No review covered plan 5's code commits, so none caught it.
- **Evidence:** `git show 779db7659:Tests/Integration/SavedPayload/ICComponents/level5_modulo_counter_4bit.payload`, decoded with the EMBED decoder, gives `inputCount 5`, `inputLabels ['Clock', 'Modulo[0]', ..., 'Modulo[3]']`. The component at 05 decodes to `inputCount 6`, `inputLabels [... 'Reset']`. `git show 779db7659:Tests/Integration/SystemVerilog/level5_modulo_counter_4bit.sv | grep -i reset` finds only preset lines; at 917cdde1e line 93 reads `input reset,`. In `git log --reverse 04-ics-and-format..05-semantics` the order is 779db7659 (#60), 71b44c626 (#61), 917cdde1e (#62), bab15ac4c (#64), f2cee1f5b (#70), 819c68eb1 (#71). `git show --stat bab15ac4c` lists the SavedPayload, SceneSnapshot, IcPreview and SimulationTraceSnapshot files of both counters.
- **Owner:** plan 5 (05-semantics)
- **Action:** Fold 917cdde1e and bab15ac4c into 779db7659 (71b44c626's TestUtils change too, if the differential needs it at that commit), and 819c68eb1 into f2cee1f5b. Then compare the tip tree with a backup, as PLAN_rules §3 requires.
- **Verifier:** `git log --reverse 04-ics-and-format..05-semantics` gives 779db7659 (#60), 71b44c626 (#61), 917cdde1e (#62), bab15ac4c (#64), f2cee1f5b (#70), 819c68eb1 (#71). `git show --stat`: 779db7659 changes the two counter .panda files, the generators and the tests, but no golden. 917cdde1e changes only the two .sv goldens. bab15ac4c changes the IcPreview, SavedPayload (.payload), ICComponents and Components trace goldens of both counters. f2cee1f5b changes KernelLogic.cpp and unit tests. 819c68eb1 changes 16 trace goldens. The tip's own ledger confirms the intermediate failure: LEDGER_05 log 324-326 says 'The first full run after the counter commits failed the scene, IC preview, saved payload and trace goldens of the two counters; they were regenerated in bab15ac4c.' The ledger records the failure, but never as a rule breach. PLAN_rules.md:116 says 'Each commit correct from its first line', and fixes are folded. Earlier plans fold goldens with their cause: 17c2b40cb 'the IC components are regenerated on the grid' carries 219 golden files. No other branch has a separate regenerate commit (`git log master..04 | grep -i regenerat`). No finding among the 628 covers plan 5's commits, since no branch-05 keys exist. One nuance: :93 'the application works' is about the app, so the stronger basis is :116 together with the suite failing at #60 to #63 and #70.

### GAPS-17: Checks no review ran that came out clean: Python lint at 04, actionlint, translated docs, exercises (checked-no-defect; low)

- **Statement:** Never-run checks I ran, with no defect found:
  - Python lint of MCP/Client at 04: ruff check and format, mypy, pyright, and pylint with the repository rcfile.
  - Python lint of Scripts/Fixtures/Generators at 04: ruff and pylint. At 05 only GAPS-1 fails; mypy on the client is clean.
  - actionlint over all workflows at master and at 05: the same 30 shellcheck notes, 25 in deploy.yml and 5 in aur-publish.yml, all pre-existing; six in deploy.yml are errors, false ones, on two PowerShell steps read as shell.
  - BUILD_es.md and BUILD_pt_BR.md changed in the same commits as BUILD.md (74b20a4f9, 1295a5fe6, f28065cf2). DEVELOPER_GUIDE has no translated copies.
  - Exercise and Tour JSON resolve element types by ElementType enum keys (README: 'must exactly match one of the enum keys'), which no branch renamed. The only UI objectName removed is the audio combo, which no Tour references.
  - The exception inventory, fix_style, test registration, the CMakeSources sort and model-include layering at 05 (see GAPS-7).
- **Evidence:** At tree-04-ics-and-format/MCP/Client: `ruff check .` gives 'All checks passed!', `ruff format --check .` gives '52 files already formatted', `mypy .` gives 'Success: no issues found in 52 source files', pyright gives '0 errors, 0 warnings', and pylint gives 10.00/10. Scripts at 04: 'All checks passed!', '83 files already formatted', pylint 10.00/10. `actionlint -oneline` with positions stripped gives 30 lines in both trees, and `diff` shows only line shifts. `git show --stat f28065cf2 1295a5fe6 74b20a4f9` lists the BUILD, BUILD_es and BUILD_pt_BR changes together. `git grep -n -i 'comboBoxAudio\|labelAudio' 05-semantics` hits only labelAudioBox (the AudioBox file label, still present).
- **Owner:** review workflow
- **Action:** None. Record these as covered in the cross-check.

### GAPS-14: EMBED's open note (two regenerated counters lack fileCopies) is not a defect: no committed .panda carries copies (claim-checked; low)

- **Statement:** 04's EMBED unit left one question open: the level5 up-down and modulo counter .panda files regenerated on 05 by 779db7659 have fileBackedICs but no fileCopies. Every committed .panda is like this: 57 of the 94 files in Examples and the IC components, and 100 of all 410, list file-backed ICs in their metadata, and none carries copies or order keys, because the components are never re-saved by plan 4's writer. The saved-payload goldens of these two counters at 05, written by the current WorkSpace::save, do hold fileCopies, inputOrder and outputOrder with valid SHA-256 hashes. So the two files are consistent with the rest and need nothing. The headers' old-style labels ('Q[0] 1 [White]') show the files were generated before 66abca3c8 and carried through the restack. That is harmless, since a load derives pin names.
- **Evidence:** Decoding Examples and Tests/Integration/IC/Components at 05 prints 'files 94 with fileCopies 0 with nonempty fileBackedICs 57'. A key scan of all 410 .panda files prints {'fileCopies': 0, 'inputOrder': 0, 'outputOrder': 0}. `dec.py` on 05's SavedPayload/ICComponents/level5_modulo_counter_4bit.payload gives `inputOrder [...,'458752']`, `fileCopies bytes 1472`, and 'COPY level1_d_flip_flop.panda ... sha(bytes)==hash True'. The 04 and 05 components of level4_binary_counter_4bit decode identically, also without copies.
- **Owner:** review workflow
- **Action:** None. Mark EMBED's 'Outside this unit' note resolved.

### GAPS-15: PINS-01's permutation reaches no shipped example, component, fixture or perf file; the BackwardCompatibility files remain unchecked (claim-checked; low)

- **Findings:** 04-ics-and-format:PINS-01
- **Statement:** PINS left open whether any shipped file has the boundary elements whose pins 9f1f197a6 permutes: a rotary with 3+ outputs, a Display14/16, or a rotated or flipped multi-port I/O element. The 104 scene goldens at 04 cover Examples (21), Fixtures (6), ICComponents (73) and Perf (4). They hold no InputRotary, Display14 or Display16. The 7 multi-port I/O elements (Display7 and multi-input LEDs) all have rot=0, flipX=0 and flipY=0. Display7's ports sort by position in index order: x=0 for indices 0-3 and x=64 for 4-7, with y ascending (Display7.cpp:81-88). So no shipped IC in those sets changes order. The 306 BackwardCompatibility files have no text golden, and string search cannot tell types in old formats, so they stay open. PINS-01 is still a format defect for user files.
- **Evidence:** `git grep -l -E 'Display14|Display16|InputRotary' 04-ics-and-format -- Tests/Integration/SceneSnapshot` gives no output. An awk filter over the `^E .*type=(Display7|...|Clock)` lines for elements with more than 1 port and a non-zero rotation or flip prints nothing. Counting multi-port I/O elements gives 7. `git grep -A30 Display7 04-ics-and-format -- App/Element/GraphicElements/Display7.cpp` shows the port table at :81-88. A sanity check of the BackwardCompatibility string scan found no 'counter' token even in display-4bits.panda, so that method is inconclusive.
- **Owner:** plan 4
- **Action:** Keep PINS-01's fix. To bound the exposure, decode the element types of the BackwardCompatibility files, e.g. by extending the FORMAT unit's qds.py to element records.

### GAPS-16: 02c's unread Qt claim holds: QUndoStack::push calls redo() before it takes the command (claim-checked; low)

- **Statement:** 02c's ESCAPES unit took from the ledger, without reading Qt's source, that a throw from redo() inside QUndoStack::push leaks the command. In Qt 6.9.3, push() calls `cmd->redo()` first and only afterwards stores, merges or deletes cmd. A throw from redo() therefore leaves cmd owned by no one unless the caller deletes it. The second half of the claim, that the process ends on macOS, needs a run.
- **Evidence:** /home/torres/Qt/6.9.3/Src/qtbase/src/gui/util/qundostack.cpp:567-571: `void QUndoStack::push(QUndoCommand *cmd) { Q_D(QUndoStack); if (!cmd->isObsolete()) cmd->redo();` Storage (`d->command_list`), merge (`cur->mergeWith(cmd)`) and `delete cmd` all come after, at :573-607.
- **Owner:** plan 2c
- **Action:** Cite qundostack.cpp:567-571 in EB.4 and EB.15 as the source of the leak claim.

### GAPS-13: WASM and Deploy were never built on any branch; the WASM-only code that changed was read once, statically (gap; low)

- **Statement:** 02b's BUILD-1 records that the WASM and Deploy workflows were not run, and no later branch ran them. The WASM-only code in App changed on the stack in WorkspaceManager::openFile: the WASM file-content callback now calls openPandaFile(), which wraps loadPandaFile in a guardedSlot, because 'Called back later, from the browser's event, outside the guarded slot that asked'. Statically this is correct. 04's fileCopies, which saveFileAs's /tmp save writes into the downloaded file, should let a browser user's file-backed ICs load from the copies. Neither has been exercised in a WASM build, and the zlib-from-source branch (`if(WIN32 OR EMSCRIPTEN)`, FetchContent zlib v1.3.2) has been built only on Windows.
- **Evidence:** Searching `git diff master..04-ics-and-format -- App MCP Tests CMakeLists.txt` for Q_OS_/EMSCRIPTEN hits CMakeLists.txt (`if(WIN32 OR EMSCRIPTEN)`) and test files only. `git grep -l Q_OS_WASM 05-semantics -- App` lists 6 files. `git diff master..05-semantics -- App/UI/WorkspaceManager.cpp` changes the WASM openFile lambda (`openPandaFile(fileName)`). `git show 05-semantics:App/UI/WorkspaceManager.cpp | sed -n 393,512p` shows the WASM open and save paths.
- **Owner:** plans 02b and 4
- **Action:** Trigger wasm.yml by hand (workflow_dispatch) on 04-ics-and-format. In the browser, check an open and a save-as of a circuit with a file-backed IC.

### GAPS-18: Plan 2's eleven test(fuzz) commits were never read one by one (gap; low)

- **Statement:** Unlike plan 2's other code commits, these eleven fuzz-harness commits are named in no review: 4c6c84ea5, 8b4e41ed0, 8973ff8f8, 2928ca335, bd045c042, 9ee2e1271, 3a01015a1, 4687b0c39, d464df24c, e3a24c513 and 98dda26c2. The FUZZ unit read all 12 harnesses, PandaMutator.h, FuzzSeed.h and the scripts in their final state at 02, plus nine other fuzz commits. HIST read every code commit's message and stat but not these diffs. So the content is covered in its final state, but no one checked per commit whether each message matches its diff or whether each commit stands alone (e.g. registers its own harness changes). 02 SCENE-PLACE also did not decode the binary payload goldens 17c2b40cb changed.
- **Evidence:** cov.py lists these 11 among 02-master-fixes' 127 commits with no hash in REVIEW_02_master_fixes.md. The other 116 are docs. REVIEW_02 FUZZ Coverage: 'Read the commit messages and diffs of 89de56c14, cefe2e8f4, 4725f0e02, 56ef3a9be, aeda34e55, 685a7ee20, 1971e3a02, 6558ece1c and 57335b00c'. SCENE-PLACE: 'I did not decode the binary .panda/.payload goldens beyond their headers.'
- **Owner:** review workflow
- **Action:** Have a HIST-style pass read the eleven diffs against their messages, and decode 17c2b40cb's SavedPayload changes with the FORMAT unit's tools.

### GAPS-9: No review assessed what the branches do to the shipped .ts translations (gap; low)

- **Statement:** Reviewers checked the translatable-strings golden and its contexts (03's BUILD and GOLDENS ran lupdate), but none checked the 40 .ts catalogs. Compared with the pt_BR catalog, 19 translated (context, source) pairs no longer exist in the source from 03 on (10 already at 02c). Examples:
  - ElementEditor 'Change appearance'
  - ElementEditor 'Prevent this element from being toggled by clicking it during simulation.', reworded to 'During simulation, a locked element ignores clicks ...'
  - the nine tone notes 'A6'..'G6', 'C7' and 'Tone:'
  - ElementFactory 'Unknown element type: %1'
  - five SplitCommand messages and two ToggleTruthTableOutputCommand messages
  Their translations are lost until Weblate retranslates. This is expected under 'catalogs refreshed at release', but no review recorded it, so the release notes and the release's catalog refresh have no list of what to retranslate.
- **Evidence:** ts.py parses `git show 05-semantics:App/Resources/Translations/wpanda_pt_BR.ts`, keeping finished translations, and compares them with each ref's Tests/Integration/TranslatableStrings/strings.txt. It gives 618 translated pairs and 0 absent at 01-characterization, 10 absent at 02c, and 19 absent at 03, 04 and 05. The pairs are listed in scratch GAPS/ts.txt. `diff` of the 01 and 02c goldens shows '< ElementEditor Change appearance' and '> ElementEditor During simulation, a locked element ignores clicks and its trigger key, and a locked clock stops.' `git log -S'Change appearance' 01-characterization..02c-exception-boundaries -- App` gives 63621a923.
- **Owner:** plans 2 and 3 (release notes)
- **Action:** Record in the release checklist, or the plan 2 and plan 3 release-notes drafts, which translated strings each plan rewords or drops, so the release's catalog refresh asks translators for them.

### GAPS-3: Seven plan-5 code commits are in no ledger row, and four of them are unfolded style fixups (new-finding; low; verified: confirmed)

- **Statement:** PLAN_rules.md:107 says 'every code commit is listed in its row', and :116 says a fix to a commit of the plan in progress is folded into it. On 04-ics-and-format..05-semantics there are 51 code commits (commits touching files outside .claude/). Seven of them appear in no LEDGER_05 Commits column: 4f30c9d5b, def287113, 25ffe5d09, 932c820e2, 5209d3b26, 5980e47b4 and e92bdf420. Four are comment-wrapping or wording fixups of the commit just before them, left as separate commits:
  - 5980e47b4 wraps the testLevelsMatchMaster comment from ea5562972.
  - 932c820e2 and 25ffe5d09 fix the stable-data test from 5209d3b26.
  - 4f30c9d5b wraps the huge-length test from def287113.
- **Evidence:** A script over `git log 04-ics-and-format..05-semantics` (skipping commits whose files are all under .claude/) matched each commit against the 9-character hashes in `git show 05-semantics:.claude/LEDGER_05_semantics.md`. It reports 'code commits 51 not in ledger 7'. `grep -c` on each 7-character prefix in the ledger gives 0. `git show 4f30c9d5b` changes only the comment lines of TestReferenceNetlist::testHugeNestedLengthIsRefused (wrapping 'without allocating for the claim'). `git show 5980e47b4` re-wraps the comment of TestReferenceKernels::testLevelsMatchMaster. The script also found seven ledger hashes that are not ancestors of 05 (16e0b0243, 1a3abfe97, 4b884bf0e, 6e4e71c48, 85c69ada8, b28bb61ad, ff23bd95e). These are evidence and former copies (e.g. log line 277: '30dec0101 (formerly 16e0b0243)'), so I have not reported them.
- **Owner:** plan 5 (05-semantics)
- **Action:** Fold the four style commits into the commits they fix. Add def287113, 5209d3b26 and e92bdf420 to the Commits columns of their rows (P5.4 or P5.5).
- **Verifier:** I re-ran the check: for each commit in 04-ics-and-format..05-semantics with a file outside .claude/, I grepped the 7-character prefix in `git show 05-semantics:.claude/LEDGER_05_semantics.md`. Result: 'code 51 missing 7', and the seven are exactly 4f30c9d5b, def287113, 25ffe5d09, 932c820e2, 5209d3b26, 5980e47b4 and e92bdf420. The four style commits are fixups of earlier plan-5 commits. `git show 4f30c9d5b` only re-wraps the comment of testHugeNestedLengthIsRefused from def287113 (log #32 then #33). 5980e47b4 re-wraps the testLevelsMatchMaster comment from ea5562972 (#22 then #23). 932c820e2 and 25ffe5d09 (#28, #29) re-wrap and re-word the comment of testMemoryMatchesMasterOnStableData from 5209d3b26 (#26). One small inaccuracy: the docs commit 7e559da47 sits between 5209d3b26 and 932c820e2, so these are not literally 'just before'. The ledger log names the tests (lines 271-272 and 282) without hashes. The P5.4 row lists only ce943a36b, 40823c8ed and c8aafbd96, and the P5.5 row only 0748aa513, ea5562972, 5373b7286 and 2ef01bb17. That breaks PLAN_rules.md:107 ('every code commit is listed in its row'). The seven non-ancestor ledger hashes are as stated, and leaving them out is reasonable. No duplicate in findings.json.

### GAPS-4: Modulo counter generator's docstring omits the Reset input 779db7659 added (new-finding; low; verified: confirmed)

- **Statement:** Tests/Integration/IC/Generators/create_level5_modulo_counter_4bit.py:8 still reads 'Inputs: CLK (Clock), Modulo[0-3] (4-bit modulo value)', and :16 reads 'D[i] = inc[i] AND NOT(equal)'. 779db7659 added a Reset input to the modulo mode of CounterBuilder (ic_builder_helpers.py: `reset_id = await self.create_element("InputSwitch", ..., "Reset")`, with D now gated by `reset_and_ids`). The up-down generator's docstring was updated ('Inputs: CLK (Clock), Direction ..., Enable, Reset').
- **Evidence:** `git show 05-semantics:Tests/Integration/IC/Generators/create_level5_modulo_counter_4bit.py | sed -n 1,30p` shows lines 8 and 16 as quoted. `git show 779db7659 -- Tests/Integration/IC/Generators/ic_builder_helpers.py` adds the Reset switch, not_reset and reset_and gating under `if mode == "modulo"`. The decoded 05 component has inputLabels [..., 'Reset'].
- **Owner:** plan 5
- **Action:** Add Reset to the Inputs line and the D equation of the modulo generator's docstring, folded into 779db7659.
- **Verifier:** In `git show 05-semantics:.../create_level5_modulo_counter_4bit.py`, line 8 reads 'Inputs: CLK (Clock), Modulo[0-3] (4-bit modulo value)' and line 16 reads '- D[i] = inc[i] AND NOT(equal)'. No commit in 04..05 touches the file (`git log 04-ics-and-format..05-semantics -- <file>` is empty). `git show 779db7659 -- ic_builder_helpers.py` adds `reset_id = await self.create_element("InputSwitch", ..., "Reset")` in the modulo branch, a not_reset Not gate and the reset_and{i} And gates. It routes gate_and to reset_and to D, so D = inc AND NOT(equal) AND NOT(Reset). The up-down generator's docstring was updated: line 4 is 'Inputs: CLK (Clock), Direction ..., Enable, Reset' and line 29 is 'D[i] = Mux(...) AND NOT(Reset)'. No duplicate among the findings.

### GAPS-5: Only plan 5's code commits lack a conventional type prefix (new-finding; low; verified: confirmed)

- **Statement:** `DEVELOPER_GUIDE.md` and `CONTRIBUTING.md` ask for conventional commits. Every non-docs commit on 01..04 has a 'type(scope):' subject. On 05, 15 code commits have none, among them the application's semantic changes: 22b799047 'status folds: ...', 506c9cda7 'kernels read both ways: ...', cf0938d5a, f2cee1f5b, 9f168bd01, 3de64b1b4, b78c7ee63 and 779db7659.
- **Evidence:** Per branch, `git log --format=%s <prev>..<b> | grep -v -E '^[a-z]+(\([^)]*\))?!?: ' | wc -l` gives 0 for 01, 02, 02a, 02b, 02c, 03 and 04, and 15 for 05-semantics. The 15 hashes are listed by the same grep on 04-ics-and-format..05-semantics.
- **Owner:** plan 5
- **Action:** Reword these subjects (fix(sim), test(ic) and so on) in the autosquash rebase that GAPS-2 and GAPS-3 call for.
- **Verifier:** Per branch, `git log --format=%s <prev>..<b> | grep -v -E '^[a-z]+(\([^)]*\))?!?: ' | wc -l` gives 0 for 01, 02, 02a, 02b, 02c, 03 and 04, and 15 for 05-semantics. The 15 are 22b799047, 506c9cda7, cf0938d5a, 45bbe1b2a, 8329317e6, 779db7659, 71b44c626, 917cdde1e, bab15ac4c, e21fed04f, f2cee1f5b, 819c68eb1, 9f168bd01, 3de64b1b4 and b78c7ee63. The rule is in `DEVELOPER_GUIDE.md` and `CONTRIBUTING.md`, which this search (PLAN_rules.md, CLAUDE.md, PLAN_05) left out. Low severity.

### GAPS-6: merge-corpora.sh leaves out fuzz_undo (pre-existing; noticed by plan 2's FUZZ unit but not reported) (new-finding; low; verified: confirmed)

- **Statement:** Tests/Fuzz/merge-corpora.sh lists 11 harnesses (lines 34-44) while there are 12. fuzz_undo is missing, so its corpus never takes part in the cross-harness merge. The 02 FUZZ unit noticed this and dropped it as predating the branch. It is a real gap, though outside CLAUDE.md's registration list (presets, unattended script, coverage report).
- **Evidence:** `git show 05-semantics:Tests/Fuzz/merge-corpora.sh | grep -n fuzz_` lists fuzz_deserialize, ic_blob, structured, waveform, clipboard, old_format, ic_registry, codegen, round_trip, ic_file and copy_panda at :34-44, and no fuzz_undo. `git ls-tree 05-semantics Tests/Fuzz/` has FuzzUndo.cpp. master has the same omission (`grep -n fuzz_undo` gives nothing).
- **Owner:** plan 2 / fuzz
- **Action:** Add "fuzz_undo:${ROOT}/${BUILD_DIR}/seed-corpus" to the list, on the branch that owns fuzz infrastructure (plan 2), or record it as master's.
- **Verifier:** `git show 05-semantics:Tests/Fuzz/merge-corpora.sh` lists HARNESSES at :34-44 with 11 entries and no fuzz_undo. `git ls-tree 05-semantics Tests/Fuzz/` has 12 Fuzz*.cpp, FuzzUndo.cpp among them. CMakeLists.txt:849 registers fuzz_undo, and CMakePresets.json:241 and :260, run-unattended.sh:127 and :141, and coverage-report.sh:75 all include it, so merge-corpora.sh is the only script missing it. On master, merge-corpora.sh and FuzzUndo.cpp were both added in 8fbbd64b8 (2026-05-11), and the list has not changed since, so the omission dates from master. 05-semantics:.claude/REVIEW_02_master_fixes.md:1439 says this was 'noticed but not reported: merge-corpora.sh leaves fuzz_undo out of its harness list'. 02-master-fixes:FUZZ-3 is about the scripts' shared corpus, not this omission, so it is not a duplicate. No ledger row records it.

*Coverage:* I read the Coverage sections of all eight REVIEW_<branch>.md files (00, 01, 02, 02a, 02b, 02c, 03, 04) and REVIEW_05_reference_rounds.md. Scripts and outputs are in /tmp/claude-1000/s/255042384893/scratchpad/crosscheck/GAPS/.

  Commits each review names. cov.py compares every branch's commits (prev..branch) with the hashes in its review:
  - 00: 3 of 16 named. The other 13 are "docs: add plan N" commits, reviewed through the plan files themselves.
  - 01: 48 of 52. a83b6e9dd is unnamed, but HIST read all 52.
  - 02: 119 of 246. 116 docs commits are unnamed, plus 11 test(fuzz) commits.
  - 02a: 14 of 14. 02b: 26 of 26. 04: 33 of 33.
  - 02c: 47 of 58. All 11 unnamed commits are docs.
  - 03: 81 of 158. 73 docs commits are unnamed, plus 4 refactors. The refactors fall inside PLAIN's f1933e17d..04ce6db9d range: `git log f1933e17d^..04ce6db9d` lists 35f5cb894, 76a04151b, af0a689e7 and a4b6502f7.

  Changed files: files.py lists every changed file whose name appears nowhere in its review. Apart from goldens, these are covered by commit-level reading.

  Checks no review ran, which I ran on exported trees:
  - Python lint at 04 and at 05.
  - actionlint at master and at 05.
  - The exception inventory per commit for plan 5.
  - fix_style, the four-place test registration, the CMakeSources sort and the transitive model-include rule, all at 05.
  - The commit-to-row match for LEDGER_05.
  - A comparison of the .ts catalog (pt_BR) with the strings golden at 01, 02c, 03, 04 and 05.
  - A decode of every .panda file at 05 for the plan-4 keys, and a scan of the SceneSnapshot goldens for the element types PINS-01 depends on.
  - A search for WASM, Windows and macOS conditionals in the master..04 diff.
  - Qt 6.9.3's QUndoStack::push source.

  I spot-checked the open questions EMBED, PINS and 02c ESCAPES left. I made no builds, ran no tests, used no network, and left the repository untouched.

## Live defects the later plans must account for

### FORWARD-16: Plan 8's last step rewrites the IC's loadState and save and the document's copy source, which carry most of plan 4's live IC defects (forward-impact; high)

- **Findings:** 04-ics-and-format:RELOAD-1, 04-ics-and-format:RELOAD-2, 04-ics-and-format:RELOAD-4, 04-ics-and-format:RELOAD-5, 04-ics-and-format:FORMAT-04, 04-ics-and-format:EMBED-01, 04-ics-and-format:PINS-03, 04-ics-and-format:PLAN-02, 02c-exception-boundaries:IC-1, 02c-exception-boundaries:IC-4, 02c-exception-boundaries:IC-5, 02c-exception-boundaries:UIREPORT-8, 04-ics-and-format:FORMAT-02, 04-ics-and-format:EMBED-07, 04-ics-and-format:FORMAT-05, 04-ics-and-format:EMBED-05, 04-ics-and-format:EMBED-03, 04-ics-and-format:FORMAT-03, 04-ics-and-format:SHARED-1
- **Statement:** P8.15 removes the IC's own save() and loadState(), turns its definition into a parameter read through the registry, and moves the definitions into the document's registry. The live defects sit in exactly that code. Snapshot restores compare against disk instead of the snapshot's bytes (RELOAD-1/4/5). The rollback in saveChildICBlob reloads with the new blob still registered (RELOAD-2) and the push that drops leaves the parent changed (UIREPORT-8). The pre-4.1 branch never consults the document's copies (FORMAT-04/EMBED-01). loadState renames existing pins (PINS-03/PLAN-02). Every IC, nested ones included, keeps m_filesRead, and InMemorySnapshot 'files' reach the clipboard (02c IC-4/IC-5). A restored IC keeps a missing m_file, so the save fails (02c IC-1). The document's copies come from ic->definitionFileBytes() and ic->filesRead(), the IC state P8.15 removes. Their hashes come from a registry cache that goes stale for nested files (SHARED-1/FORMAT-03/EMBED-03) or empty for missing files (FORMAT-02/EMBED-07), and nested copies are duplicated per level (FORMAT-05/EMBED-05). P8.15 says only that 'tests that edit an instance's internals are rewritten'. It states none of these rules.
- **Evidence:** PLAN_08 §2.11 lines 206-213, row P8.15. PLAN_06 §2.15 lines 419-426. 05-semantics:App/Scene/Workspace.cpp:52-88 (copyOf hashes `scene.icRegistry()->cachedFileBytes(file)`; fileCopiesOf reads `ic->definitionFileBytes()` and `ic->filesRead()`). 05-semantics:App/Element/IC.cpp:96 `map.insert("files", files)`, :206 reads 'files' for any InMemorySnapshot, :231/:241 blobUnchanged and savedFileCopy only on the QMap path. ElementSerializer.cpp:474/524/744/779 setName.
- **Owner:** plan 8 §2.11 (P8.15)
- **Action:** PLAN_08 §2.11 / P8.15 lists the rules the registry-based IC must hold, each with the probe its finding proposes. A snapshot restore gives back the definition the snapshot carries, readable file or not. Old-format records consult the document's copies. A loader names only the pins it adds. Rollbacks restore the old blob before reloading. Clipboard payloads carry no 'files'. A save copes with a restored IC whose file is gone. The copies' hashes keep the saved hash when a file is unread, and refresh for nested files. Each nested file is stored once. If the fixes land on plans 2c and 4 first, P8.15 keeps their tests green.

### FORWARD-23: Plan 9 moves the commands and their push onto the document, but must keep, or fix, the exception boundaries 02c left open (forward-impact; high)

- **Findings:** 02c-exception-boundaries:ESCAPES-1, 02c-exception-boundaries:COMMANDS-1, 02c-exception-boundaries:ESCAPES-2, 02c-exception-boundaries:COMMANDS-2, 02c-exception-boundaries:ELEMENTS-1, 02c-exception-boundaries:COMMANDS-3, 02c-exception-boundaries:COMMANDS-4, 02c-exception-boundaries:COMMANDS-5, 02c-exception-boundaries:COMMANDS-6
- **Statement:** Two blob commands can still throw out of redo() through QUndoStack: RegisterBlobCommand parses the blob, and RenameBlobCommand re-reads every blob (ESCAPES-1/2, COMMANDS-1). Every UpdateCommand is pushed after the live elements changed, so a dropped push leaves the change with no history entry (COMMANDS-2, ELEMENTS-1). A dropped undo still moves the stack index (COMMANDS-3). A dropped push still discards the redo history (COMMANDS-4). abandon() asserts on a reachable state (COMMANDS-5). The tests named for a report never check one (COMMANDS-6). Plan 9 makes 'commands depend on the document only', moves the command push, with its breadcrumb, into the model, wraps 'the blob command's undo and redo' in bulk scopes, and has the session apply each command's selection 'when the undo stack's index changes'. That last rule would apply an undo's selection even when the undo was dropped.
- **Evidence:** 05-semantics:App/Scene/Commands.cpp:1615-1618 RegisterBlobCommand::redo() calls registerBlob() with no catch, and :642-657 UpdateCommand redo. 05-semantics:App/Scene/Scene.cpp:701-716 pushCommand/undo, then throwCommandFailure(). PLAN_09 §2.1 table line 142 (model: commands; 'the document's command push leaves a breadcrumb, as Scene::receiveCommand does'), §2.7 lines 277-278, §2.8 lines 298-299, §2.9 line 312, Depends-on line 12 (the exception boundaries' plan).
- **Owner:** plan 9 §2.7/§2.8/§2.9
- **Action:** PLAN_09 §2.9 (P9.16) states the boundary rules the document's push and undo keep: no throw leaves redo() or undo(); a change is applied by the command, not before the push; a dropped undo leaves the index where it was; a dropped push keeps the redo history. Each comes with a test that checks a report was made. §2.8: the session applies a selection only after an undo or redo that was not dropped. If 02c's rewrite fixes these first, plan 9 keeps their tests.

### FORWARD-6: Plan 6's changed-slot publication would make a reload's reset output status stick while running (forward-impact; high)

- **Findings:** 02-master-fixes:SCENE-UNDO-2
- **Statement:** An in-place reload (an UpdateCommand on a flip-flop, latch, VCC or GND) calls setDefaultStatus on its outputs. The guard spares only connected inputs, so the output port and every wire it drives show the default while the simulated value is unchanged. Today the visual push repairs this on the next running tick. Plan 6's runner publishes only the slots that changed, and §2.7 keeps a surviving node's outputs across a rebuild, so the slot never changes and the wrong status persists while running. Plan 6 also makes 'an element's output value read its port', which turns the display error into a value error. Plan 9 ends it structurally (a port's status() reads the core through its slot), but §2.5 only states the input half of the rule.
- **Evidence:** 05-semantics:App/Wiring/Port.cpp:215-225: `if (isInput() && !m_connections.isEmpty()) { return; } setStatus(defaultStatus);`. PLAN_06 §2.11 lines 315-317 ('the output slots that changed since the last publication'), §2.7 lines 215-217, §2.13 lines 355-356 ('Output ports show what the runner publishes, an element's output value reads its port'). PLAN_09 §2.5 lines 221-222 ('setting a port's default leaves a connected input on its wire') and §2.14 lines 411-412.
- **Owner:** plan 6 §2.11/§2.13; plan 9 §2.5
- **Action:** PLAN_06 §2.11/§2.13: a port takes its default only while it has no slot, or a rebuild or reload republishes every surviving output slot. Add a runner test that reloads a running D flip-flop with Q Active wired to an LED and checks that the port and the LED stay Active. PLAN_09 §2.5: extend the default rule to outputs (a port with a slot reads it).

### FORWARD-11: Plan 7's delay field, and plan 6's phase display, inherit the editor's stale-after-undo and untranslated-placeholder defects (forward-impact; medium)

- **Findings:** 02-master-fixes:EDITOR-3, 02-master-fixes:EDITOR-4
- **Statement:** The property editor refills its fields only on selectionChanged, so after undoing a delay edit the field still shows the undone value, and the next key press steps from it (EDITOR-3). Plan 7 §2.3's test checks that the undo changes the timing, not that the field shows it. Plan 6 takes the editor's display of a clock delay beyond ±0.5 (plan 5 §9), which has the same refresh path. A multi-selection whose delays differ would show a '<Many ...>' placeholder built once and never retranslated (EDITOR-4), although plan 7 requires its labels to be translatable. Plan 9's session applies the selection when the undo index changes, but re-selecting the same elements emits nothing, so the stale field survives plan 9 too.
- **Evidence:** 05-semantics:App/UI/ElementEditor.cpp:287 connects only `QGraphicsScene::selectionChanged`. ElementEditor.h:182/185 default-initialise the placeholders (finding TIP). PLAN_07 §2.3 lines 108-114. PLAN_05 §9 (Plan 6 bullet: 'the editor's display of a delay beyond ±0.5'). PLAN_09 §2.8 lines 298-299, §2.6 lines 268-269 ('emits selectionChanged() once, only if something changed').
- **Owner:** plan 7 §2.3; plan 6 (clock phase display); plan 9 §2.8
- **Action:** PLAN_07 §2.3 (P7.2) adds: the field shows the restored delay after undo and redo, tested; and a mixed-delay selection's placeholder follows a language change. Either do it there or require EDITOR-3/EDITOR-4 fixed on plan 2 first. PLAN_09 §2.8: the editor refreshes on the undo stack's index change, not only on selection.

### FORWARD-12: Plan 7 rewrites set_input_value without the undo step P2.14 requires (forward-impact; medium)

- **Findings:** 02-master-fixes:SCENE-UNDO-3
- **Statement:** MCP's set_input_value flips a switch's saved state with no command: no undo, and no modified flag. Plan 7 P7.7 rewrites this handler to run the core's settle and declare a response, and says nothing about recording the change as one undoable command.
- **Evidence:** 05-semantics:MCP/Server/Handlers/ElementHandler.cpp:652 `element->setOn(value);` with no recordOperation. PLAN_07 §2.6 lines 156-160, row P7.7 line 222.
- **Owner:** plan 7 §2.6 (P7.7)
- **Action:** PLAN_07 §2.6 / P7.7: set_input_value records the change through the scene's input-operation command (one undo step; setting the same value pushes nothing) before the settle, with a test of undoStack count and the clean state. Or land SCENE-UNDO-3's fix on plan 2 first and have P7.7 keep it.

### FORWARD-13: Plan 7's new MCP commands and fields hit the client's two hand-kept model lists and its unbounded or non-finite fields (forward-impact; medium)

- **Findings:** 02-master-fixes:MCP-4, 02-master-fixes:MCP-1, 02-master-fixes:MCP-3
- **Statement:** The client parses through COMMAND_MODELS but types the result as the hand-kept MCPCommandTypes union. A model in the map but not in the union (ListConnectionsCommand) makes every parse raise a beartype error that send_command swallows (MCP-4). Plan 7 adds new client models for mode, speed and simulated time, waveform options and the delay, so each one risks the same split. Plan 7's P7.14 asks the client to take its bounds from the schema. MCP-1 shows the schema lacks a maximum on appearance_index, and MCP-3 shows the client's float fields accept NaN and inf by default. Any float plan 7 adds (a speed) needs allow_inf_nan=False.
- **Evidence:** 05-semantics:MCP/Client/protocol/helpers.py:39 imports ListConnectionsCommand, :61-70 MCPCommandTypes union (it is absent), :118 map entry, :155 `def parse_mcp_command(...) -> MCPCommandTypes`. PLAN_07 §2.6 lines 154-165, P7.14 lines 258-260, Pitfalls line 210.
- **Owner:** plan 7 §2.6
- **Action:** PLAN_07 §2.6 / P7.6, P7.9 and P7.14: each new model goes in both lists, and a test asserts that every COMMAND_MODELS value is a member of get_args(MCPCommandTypes); or the return type becomes MCPCommand. Float fields refuse NaN and inf. Fix MCP-4 on plan 2 first if possible.

### FORWARD-14: Plan 8's move to the builder fixes the exporters' wireless scope and Tx choice, but plan 8 and plan 6's P6.32 do not name these defects (forward-impact; medium)

- **Findings:** 02-master-fixes:SIM-CODEGEN-2, 02-master-fixes:SIM-CODEGEN-3
- **Statement:** Both exporters resolve wireless Rx against one top-level Tx map: an Rx inside an IC never finds its IC's Tx and exports x or LOW (SIM-CODEGEN-2). They also pick the first Tx in a different order from the simulation (SIM-CODEGEN-3). Plan 5's spec (§2.2) and reference already define per-scope resolution, and a duplicate Tx reading Error. Plan 6's builder resolves per scope, and plan 8's P8.2/P8.3 put the exporters on it and refuse two drivers, which removes both defects. But plan 6 keeps `Scene::wirelessTxInputPorts` for the exporters until plan 8, and P6.32 describes the interim disagreement only as 'follow the Tx and read master's order and Unknown'. That omits the IC-scope case, where the exporters disagree with master's simulation too. Plan 8 has no test that exports wireless inside an IC.
- **Evidence:** 05-semantics:App/CodeGen/ArduinoCodeGen.cpp:144 and SystemVerilogCodeGen.cpp:460 `m_txInputPorts = Scene::wirelessTxInputPorts(m_elements);`. Plan 5's only codegen change is the highLow and fourState comments (`git diff 04-ics-and-format 05-semantics -- App/CodeGen`). PLAN_05 §2.2 lines 148-150, §4.4 'Wireless per scope'. PLAN_06 §2.3 lines 131-132, §2.13 lines 398-400, P6.32 lines 552-554. PLAN_08 §2.2 lines 89-97.
- **Owner:** plan 8 §2.2; plan 6 P6.32
- **Action:** PLAN_08 §2.2 (P8.2/P8.3) names SIM-CODEGEN-2/3 as fixed by the builder, with tests: wireless_passthrough exported by both generators, an Rx inside an IC reading its IC's Tx, and two Tx on one channel refused. PLAN_06 P6.32 adds 'an Rx inside an IC reads no Tx' to the list of interim export disagreements.

### FORWARD-15: Plan 8's identifiers rest on untranslated source names, which a label edit's reload overwrites with the shown text (forward-impact; medium)

- **Findings:** 04-ics-and-format:PINS-02, 04-ics-and-format:PINS-03, 04-ics-and-format:PLAN-01, 04-ics-and-format:PLAN-02
- **Statement:** Plan 8 §2.1 keeps 'port names from source names' and 'the file header's pin names from source names', so the export does not depend on the interface language. But Element::loadState calls Port::setName(name) on an IC's existing pins, and setName(name) sets both the shown name and m_sourceName to that text, clearing the derivation. After an UpdateCommand (a label edit, undo or redo) on an IC whose blob or file is unchanged, the pins' source names become the shown, possibly translated, text (PINS-03/PLAN-02). The exporters then read it through sourceName(). A portable save also still writes the shown, translated pin names (PINS-02/PLAN-01).
- **Evidence:** 05-semantics:App/Wiring/Port.cpp:194-204: `setName(name)` calls `setName(name, name)`, which sets `m_sourceName = sourceName` and `m_nameSource = nullptr`. 05-semantics:App/Element/ElementSerializer.cpp:474, :524, :744 and :779 call `->setName(name)`. 05-semantics:App/CodeGen/ArduinoCodeGen.cpp:283-284, :320 and :387-388 read `sourceName()`. PLAN_08 §2.1 lines 81-85.
- **Owner:** plan 8 §2.1; plan 9 §2.14
- **Action:** PLAN_08 §2.1 (P8.1) adds a probe: an IC in a scene under the tagging translator, an UpdateCommand pushed, undone and redone, then exported; the identifiers hold no translated text. That requires PLAN-02/PINS-03 fixed on plan 4 (a saved name only on a port the loader adds) before plan 8 starts. PLAN_09 §2.14 ('name (derived when asked)') keeps the same rule.

### FORWARD-17: Plan 9 moves the IC preview's rendering into plan 4's preview cache, whose key and inputs are wrong (forward-impact; medium)

- **Findings:** 04-ics-and-format:SHARED-2, 04-ics-and-format:EMBED-08, 02c-exception-boundaries:IC-3
- **Statement:** The preview cache is keyed only by (outer definition, directory). It renders nested ICs from disk, not from the bytes the instance read: stale after a nested change (SHARED-2), wrong or absent for document copies (EMBED-08). Its missing-file fallback does not reach nested ICs (02c IC-3). Plan 9 §2.3 moves the preview's rendering into that cache in the application, and §2.12 makes the IC preview an export-mode drawing.
- **Evidence:** PLAN_09 §2.3 lines 187-188 ('the preview's rendering ... moves to plan 4's preview cache in the application'), §2.12 lines 360-361, Depends-on lines 18-19. Finding TIPs: ICPreviewCache.{h,cpp}, ICLoader.cpp and ICDefinition.cpp are unchanged in 04..05 (`git diff --stat 04-ics-and-format 05-semantics -- App` lists none of them).
- **Owner:** plan 9 §2.3
- **Action:** PLAN_09 §2.3 (P9.2): the moved preview renders inside the instance's carried files, its key includes a hash of the nested bytes it used, and nested ICs take the fallback. Add probes for a nested change in session and a nested file gone. Alternatively, require SHARED-2/EMBED-08/IC-3 fixed on plans 4 and 2c before P9.2.

### FORWARD-18: Plan 9's orientation rewrite must re-route wires when a new picture moves the turning centre (forward-impact; medium)

- **Findings:** 02-master-fixes:ELEMENT-1
- **Statement:** When a picture of another size moves a rotated, unflipped element's centre, its ports move but its wires are not re-routed. setTransformOriginPoint sends only ItemTransformOriginPointHasChanged, which itemChange ignores, and setTransform(identity) on an unchanged matrix sends nothing. Plan 9 §2.4 replaces Qt's rotation and origin with one explicit transform, and lists only ItemPositionHasChanged and ItemTransformHasChanged as the re-route triggers. §2.14 makes the body shape a value whose centre a custom appearance's image size sets. Plan 9 thus rewrites both halves without naming the picture-change case.
- **Evidence:** 05-semantics:App/Element/Element.cpp:665 `if ((change == ItemPositionHasChanged) || (change == ItemRotationHasChanged) || (change == ItemTransformHasChanged))`. There is no ItemTransformOriginPointHasChanged in Element.cpp (git grep). PLAN_09 §2.4 lines 198-202, §2.14 lines 405-407.
- **Owner:** plan 9 §2.4
- **Action:** PLAN_09 §2.4 (P9.3): a change of the body's centre (a picture or appearance change) re-routes the element's wires, tested with a rotated And wired to an LED given a 96x48 picture, and with a rotated Mux.

### FORWARD-19: Plan 9's registry bounds and new view must not carry the view's stale-bounds and scroll-range defects, and the wheel tests it relies on are vacuous (forward-impact; medium)

- **Findings:** 02b-qt-ceiling:VIEW-1, 02b-qt-ceiling:VIEW-2, 02b-qt-ceiling:VIEW-3, 02b-qt-ceiling:VIEW-4, 02-master-fixes:SCENE-PLACE-3
- **Statement:** A move, rotate or flip never marks the cached circuit bounds dirty (VIEW-1). The corner a drop keeps jumps when the scroll bars first appear (VIEW-2). Zoom to fit centres against the old scene rect (VIEW-3). Nothing resizes the scene when the view grows (VIEW-4). Plan 9 §2.4 makes bounds come from the registry, and §2.11's CanvasView keeps 'zoom to fit snapped down to a step' and 'scroll ranges as resizeScene computes them'. It reproduces this behaviour and relies on it, without naming these cases. The two wheel tests plan 9 would migrate (P9.21) as pins of 'the wheel zoom that keeps the point under the cursor' compare against a scene rect that resizeScene has already replaced (SCENE-PLACE-3).
- **Evidence:** 05-semantics:App/Scene/Commands.cpp MoveCommand undo/redo calls only setAutosaveRequired (lines 556-590 read). `git grep 'm_circuitBoundingRectDirty = true'` finds only Scene.cpp:368. PLAN_09 §2.4 lines 205-209, §2.11 lines 337-341, Depends-on lines 20-21, P9.21 line 469. Finding TIP: TestGraphicsView.cpp:353-383 is unchanged.
- **Owner:** plan 9 §2.4/§2.11
- **Action:** PLAN_09 §2.4 (P9.4): the registry's bounds update on every placement change (move, rotate and flip, with their undo and redo), tested after a drag. §2.11 (P9.19): the view keeps its scroll bars from toggling after the first layout, fits against a grown rect, and resizes the scene on a view resize. P9.21: replace the two wheel tests with ones that hold a tight rect, or rely on testZoomKeepsItsPivotPastTheSceneRect.

### FORWARD-20: Plan 9 keeps plan 2's 'snapping and rendering past int's range in floating point', which MCP's move, IC placement and SVG export do not yet follow (forward-impact; medium)

- **Findings:** 02-master-fixes:ELEMENT-2, 02-master-fixes:SCENE-PLACE-4, 02-master-fixes:HIST-2, 02-master-fixes:HIST-3
- **Statement:** MCP's move_element and instantiate_ic snap in floating point, then qRound to int (undefined behaviour, or an assert on Qt 6.12, for x = 1e10). MCP's export_image SVG branch converts an unbounded circuit extent with toSize(). Plan 9 lists plan 2's fix 'snapping and rendering past int's range computed in floating point' among those it keeps. §2.10 has MCP's move and IC placement snap explicitly in the controller, and §2.4 moves MCP's image export onto the registry's bounds. Plan 9 rewrites all three sites and would treat a fix that is still incomplete as done.
- **Evidence:** 05-semantics:MCP/Server/Handlers/ElementHandler.cpp:436-437 and ICHandler.cpp:156-157 `const int x = qRound(...)`. MCP/Server/Handlers/FileHandler.cpp:231 (finding TIP). PLAN_09 Depends-on lines 24-26, §1.2 lines 70-72, §2.10 lines 328-330, §2.4 lines 207-209.
- **Owner:** plan 9 §2.10/§2.4
- **Action:** PLAN_09 §2.10/§2.4: MCP's move and IC placement keep the snapped position as doubles (setPos(snapped)), and instantiate_ic validates x and y. The image export bounds its size in floating point before toSize(). Add tests at x = 1e10 and 1e12. Better, land the fix on plan 2 so plan 9's 'kept fix' is true.

### FORWARD-21: Plan 9's controller ports five live interaction defects one to one, and its clone-drag move has no pin (forward-impact; medium)

- **Findings:** 01-characterization:POINTER-1, 03-element-types:EDIT-1, 02-master-fixes:SCENE-UNDO-4, 02-master-fixes:SCENE-PLACE-5, 02c-exception-boundaries:UIREPORT-9
- **Statement:** Plan 9 moves the Ctrl clone drag out of the scene's event filter and relies on 'plan 1's pointer and wire-geometry goldens' to pin the moved behaviour. testCtrlClickOnElementAddsAndStartsCloneDrag still passes if cloneDrag() is removed (POINTER-1). The double-click-as-press rule plan 9 restates ('the scene records which item last held the mouse') is implemented for elements only: a wire that took the press is not recorded (EDIT-1). Trigger keys fire while the inline label editor has focus (SCENE-UNDO-4). The morph shortcut re-selects by itemAt() and can pick an overlapping element (SCENE-PLACE-5). A foreign blob drop is accepted while hovering and then silently ignored (UIREPORT-9). §2.10 ports these state machines 'one to one'.
- **Evidence:** 05-semantics:Tests/Integration/TestPointerSnapshot.cpp:399-412 asserts only selection and undo count. 05-semantics:App/Scene/Scene.cpp:1685 `m_lastHolder = elementOf(mouseGrabberItem());`. PropertyShortcutHandler.cpp:260 and :288 `m_scene->itemAt(elmPosition)`. PLAN_09 §1.2 lines 77-80, §2.6 lines 260-261, §2.10 lines 319-325, §3 lines 424-425 and 433, Risks line 541.
- **Owner:** plan 9 §2.6/§2.10/§3
- **Action:** PLAN_09 §2.6/§2.10 (P9.8, P9.17, P9.18): the controller tests assert a clone drag starts (a QDrag with the CloneDrag MIME, or the controller's drag request); the last holder is any item, wires included; a key goes to a focused inline editor before triggers and nudges; the morph re-selects by id (commands already carry ids, §2.8); a drop the scene cannot use is refused at hover. Plan 1's POINTER-1 fix should land before P9.8.

### FORWARD-29: Plan 10's build and packaging step edits exactly the files these live CI and packaging defects sit in (forward-impact; medium)

- **Findings:** 01-characterization:CI-1, 02a-qt-floor:CI-1, 02a-qt-floor:CI-2, 02a-qt-floor:CI-3, 02a-qt-floor:CI-7, 02a-qt-floor:USERDOCS-4, 02a-qt-floor:USERDOCS-5, 02b-qt-ceiling:LOADER-3, 02b-qt-ceiling:BUILD-5, 02b-qt-ceiling:BUILD-1, 02b-qt-ceiling:COMPLETE-2, 02b-qt-ceiling:PLAN-2, 02b-qt-ceiling:COMPLETE-1
- **Statement:** P10.1 adds qtshadertools and the private-dev packages to the aqt recipe and the build documents' apt and pacman lines, the fresh-deps apt lines, the dev container's Dockerfile, the AUR PKGBUILD and the release and CI workflows. In those same files: BUILD.md never says how to get CMake 3.27 while fresh-deps pre-installs it (02a CI-1). The translation-block check matches lines anywhere (CI-2). The distro and minimum-cmake apt lines are hard-coded apart from BUILD.md (CI-3). The Dockerfile lacks qtimageformats, keeps libxcb-xinerama0 and pins no aqtinstall (CI-7, USERDOCS-4/5). The PKGBUILD lacks zlib (LOADER-3/BUILD-5). Plan 10 relies on the release and wasm workflows, which have never run on Qt 6.12 or emsdk 5.0.5 (BUILD-1, COMPLETE-2, PLAN-2). deploy.yml's appimagetool pin 951 no longer exists (01 CI-1). The macOS release's floor silently became 14.4 (COMPLETE-1), which plan 10's macOS GPU default (P10.D3) inherits.
- **Evidence:** PLAN_10 §2.12 lines 258-271, P10.1 line 319. 05-semantics:.github/workflows/fresh-deps.yml:62, :70, :109, :236-238 (hard-coded apt lines; cmake pre-installed). .devcontainer/Dockerfile:10 (unpinned aqtinstall), :13 (`aqt install-qt linux desktop 6.12.0 linux_gcc_64`, `-m qtmultimedia` per TIP), :38 libxcb-xinerama0. Packaging/AUR/PKGBUILD:9 `depends=('qt6-base' 'qt6-multimedia' 'qt6-svg')`. .github/workflows/deploy.yml:200 `APPIMAGETOOL_BUILD=951`.
- **Owner:** plan 10 §2.12
- **Action:** PLAN_10 §2.12 (P10.1) names these as prerequisites to fix on their own plans (01, 02a, 02b) before its plumbing edits, or as part of P10.1: the recipe's CMake step, block-by-block translation checks, apt lines extracted from BUILD.md, the Dockerfile's module set and pin, zlib in the PKGBUILD depends, a declared macOS deployment target, and one recorded run each of the wasm and deploy workflows on 6.12. Otherwise its 'a missing module fails the job' guarantee is tested on workflows that fail for other reasons.

### FORWARD-30: Plan 10's own text and PLAN_rules still say CI covers Qt 6.8 and 6.9; CI is 6.8.3 and 6.12.0 (forward-impact; medium)

- **Findings:** 02a-qt-floor:XPLAN-2, 02b-qt-ceiling:PLAN-4
- **Statement:** PLAN_10's pitfall and risk table rely on 'CI on 6.8 and 6.9' to catch QRhi changes in a Qt minor release, and PLAN_rules says CI 'covers Qt 6.8 and 6.9'. Since the ceiling, the matrix is 6.8.3 and 6.12.0, so the QRhi range between floor and ceiling is wider than plan 10 assumes. Plan 10 §1.4 still describes CI as 6.8.3 and 6.9.3, with its Metal probe on macOS 26 with 6.9.3. Today's macos-26 job runs 6.12.0, where the probe was never repeated.
- **Evidence:** PLAN_10 line 313 ('CI on 6.8 and 6.9.') and line 412 (risk table), §1.4 lines 137-138 and 148-149. 05-semantics:.claude/PLAN_rules.md:132 ('CI, which covers Qt 6.8 and 6.9'). 05-semantics:.github/workflows/build.yml:59 `qt: [6.8.3, 6.12.0]` and :65 `{ os: macos-26, qt: '6.12.0' ... }`.
- **Owner:** plan 10 §1.4/§3/§7; PLAN_rules
- **Action:** Change PLAN_10:313 and :412 and PLAN_rules.md:132 to 'the floor and the ceiling (6.8 and 6.12)'. Restate §1.4's CI pairs, and add a P10 row to repeat the Metal read-back probe on macos-26 with Qt 6.12.0 before the parity renders rely on it.

### FORWARD-4: Plan 6's move of the element-logic tests would carry a status-to-bool read that Unknown passes (forward-impact; medium)

- **Findings:** 01-characterization:INFRA-1
- **Statement:** TestElementLogic::testNotGateViaBuilder still compares `outputValue() == Status::Active` with a bool, so Unknown or Error passes the expected=false row. Plan 5 edited this file in four commits and made combinational outputs power on Unknown (cf0938d5a), which makes the blind spot likelier, but left the line. Plan 6 §2.13 moves the element-logic tests onto the core with 'each keeps its expectation'. That keeps a bool expectation that cannot tell a non-level from 0, against plan 6's own rule (§1.3, P6.20) that readers tell non-levels apart.
- **Evidence:** 05-semantics:Tests/Unit/Logic/TestElementLogic.cpp:756 `QCOMPARE(notGate.outputValue() == Status::Active, expected);`. `git log 04-ics-and-format..05-semantics -- Tests/Unit/Logic/TestElementLogic.cpp` gives 9f168bd01, f2cee1f5b, cf0938d5a and 506c9cda7. PLAN_06 §2.13 lines 364-366: 'the element logic, IC, feedback and integration tests move off updateLogic ... each keeps its expectation'. Lines 369-371: each place 'its test reading the port's Status through plan 1's readers'.
- **Owner:** plan 6 §2.13
- **Action:** PLAN_06 §2.13 (P6.19/P6.20) should say that every moved test compares the Status exactly (QCOMPARE against Status::Active/Inactive or TestUtils::level), and that the search for `== Status::Active` also covers Tests/. The INFRA-1 fix itself belongs to plan 1's rewrite (P1.19).

### FORWARD-5: Plan 6's runner must name the case of a build while stopped, then an edit, then a start; plan 5 §1 overstates plan 2's clock fix (forward-impact; medium)

- **Findings:** 02-master-fixes:SIM-CODEGEN-1
- **Statement:** At the tip, a simulation initialized while stopped with no pause recorded (Restart while paused, then an MCP update or a BeWavedDolphin sweep), then edited, then started, keeps stale clock references, and every clock catches up one half-period per tick. Plan 6's runner design avoids this: running time accrues only while the timer runs. But its runner tests and its table of master's behaviours do not name this sequence. Plan 6 §2.11 also says 'A test's update() runs the core up to the present', and does not say whether an update while stopped advances running time. Plan 5 §1 states 'plan 2 fixes the rebuild', which SIM-CODEGEN-1 shows is incomplete.
- **Evidence:** 05-semantics:App/Simulation/Simulation.cpp: start() runs `if (!wasInitialized) initialize();`, then `if (m_hasPausedAt) ... else if (wasInitialized) reset`. initialize() keeps clocks: `if (freshStart || !ClockTiming::hasPhase(*element)) ClockTiming::reset(...)`. 3de64b1b4, plan 5's restart fix, touches only Element.cpp and ElementSimState (`git show --stat`), not clocks. PLAN_06 §2.11 lines 307-312 (running time) and 318 (update()). The test list at 327-333 has no stopped-update-then-start case. PLAN_05 §1 lines 44-46.
- **Owner:** plan 6 §2.11/§2.13; plan 5 §1
- **Action:** PLAN_06 §2.11 adds a runner test: update() while stopped, then a structural edit, then the clock advanced 2 s, then start. Expect no catch-up edges. It also states that update() while stopped accrues no running time. §2.13's behaviour table names master's catch-up burst as dropped. PLAN_05 §1 should say plan 2 fixes the rebuild 'except a build while stopped with no pause recorded (SIM-CODEGEN-1)'.

### FORWARD-7: The perf probe's run phases check nothing, and plans 6, 9, 09a and 10 rely on them (forward-impact; medium)

- **Findings:** 01-characterization:DOCS-11, 01-characterization:PERF-3, 01-characterization:HIST-9, 01-characterization:PERF-2
- **Statement:** run() and runFitted() assert only the probe's own tick arithmetic, so a clock that stops flipping (a time source not read, a timer not started) still passes. Plan 6's switch moves the probe's setTimeSource from Simulation to the runner, which is exactly the change this check cannot see. Plan 6 §2.16, plan 9's P9.25/P9.27, the model-cost round's MC.2/MC.3 and plan 10 all count with this harness. 09a's MC.2 requires each new phase to assert its state but says nothing about the existing run phases. Separately, Scripts/profile_probe.sh fails on a relative tree argument (PERF-2), and 09a's MC.1 re-derives only profile_load.sh.
- **Evidence:** 05-semantics:Tests/Perf/TestPerfProbe.cpp:380 and :394 `QCOMPARE(probe.now - start, PerfProbe::kRunTicks * PerfProbe::kTickStep);`, and :232 `probe.simulation->setTimeSource(...)`. PLAN_06 §2.13 lines 352-353 ('Every caller ... reaches the runner, the tests ... included'), §2.16 lines 430-433. PLAN_09a §2.1 lines 126-137 (MC.1 names `Scripts/profile_load.sh`; MC.2 'Each phase asserts the state it is meant to reach'). PLAN_09 lines 429-430 and 527-528. PLAN_10 lines 23-24.
- **Owner:** plan 6 §2.13/§2.16; model-cost round MC.1/MC.2
- **Action:** PLAN_06 §2.13: when the probe moves to the runner, its run phases assert that the fixture's clocks flip on every tick (break it once by dropping the time source). PLAN_09a MC.2: extend 'each phase asserts its state' to plan 1's existing run and frame phases, and list profile_probe.sh's relative-path fix under MC.1. Better still, fix both on plan 1 (P1.40) before plan 6 starts.

### FORWARD-9: Plan 6's builder and rebuild rule rely on IC reload behaviour that plan 4 leaves wrong (forward-impact; medium)

- **Findings:** 04-ics-and-format:SHARED-1, 04-ics-and-format:EMBED-04, 04-ics-and-format:FORMAT-03, 04-ics-and-format:RELOAD-1
- **Statement:** Plan 6 promises that 'a changed nested file recompiles its users' and that 'a reload of a file-backed IC that keeps its definition keeps its state'. Two live plan-4 defects break those premises. (1) The registry never refreshes its cache for a nested file that only an outer IC reads (SHARED-1, FORMAT-03, EMBED-04). After the first change, later reports reload spuriously, and a revert to the original bytes is not seen. (2) After a reload is undone, the IC holds v1 while disk and registry hold v2, so an unrelated in-place restore (a label edit's undo) compares against disk and silently reloads v2 (RELOAD-1). Under plan 6 that swap changes the IC's definition, and §2.7's rule then powers its nodes on afresh: a label undo would lose the IC's state.
- **Evidence:** PLAN_06 §2.3 lines 135-137 and 152 ('a nested change recompiling its users'), §2.7 lines 220-223. Per the finding TIPs, no commit in 04-ics-and-format..05-semantics touches ICRegistry.cpp, IC.cpp or ICLoader.cpp; checked with `git diff --stat 04-ics-and-format 05-semantics -- App`, whose App changes are only CodeGen, Core/StatusOps, Element, Presentation and Simulation/KernelLogic. 05-semantics:App/Element/IC.cpp:231-262 has the blobUnchanged and fileUnchanged checks.
- **Owner:** plan 6 §2.3/§2.7, P6.29
- **Action:** PLAN_06 §2.3/§2.7 (P6.29) adds lockstep or builder cases: a nested file changed twice, then reverted, recompiles its users each time; and a reload, its undo, then an unrelated label edit and its undo, keeps the IC's definition and its node state. These pass only once SHARED-1 and RELOAD-1 are fixed on plan 4, so plan 6 lists them as prerequisites.

### FORWARD-2: Plan 5's reference already orders pins by port index, unlike the app's PinOrder; ledger P5.4a says otherwise (plan5-carries; medium)

- **Findings:** 04-ics-and-format:PINS-01
- **Statement:** The reference's pin order breaks ties inside one boundary element by port index: a stable sort on the element's position only. That is PINS-01's proposed fix, and it matches master. The app at the tip breaks those ties by port position (comparePorts' secondary key). Ledger row P5.4a says the reference gives 'pins in the order `PinOrder` gives', which is not what the code does. Any pin that no saved inputOrder/outputOrder names therefore maps differently in the reference and in the app, and in plan 6's builder, which reads the IC instance's ports: a rotary with 3 or more outputs, Display14 or Display16, or a turned multi-port boundary element. Plan 6's lockstep (§2.9) would report this as a difference until PINS-01 is settled on plan 4.
- **Evidence:** 05-semantics:Tests/Common/PandaFile.cpp:61-67 `precedes` compares `a.pos` (the element's position only). :356-368 builds `positional` per element in port order and runs `std::stable_sort(..., precedes)`. 05-semantics:App/Element/PinOrder.cpp: after `if (p1 != p2)` on the elements' positions, `p1 = port1->pos(); p2 = port2->pos(); return (p1.x() < p2.x()) || ...`. 05-semantics:.claude/LEDGER_05_semantics.md:59 (P5.4a): 'pins in the order `PinOrder` gives ... its pins come from the reader's own pin order (saved order, then position)'. PLAN_06 §2.3 lines 133-135: the builder's IC pins read 'the instance's input ports'.
- **Owner:** plan 5 (P5.4a); plan 6 §2.9
- **Action:** In plan 5, correct P5.4a's wording to say the reference ties by port index, as master did, and add a row that links PINS-01. Plan 5 should not move the reference to the app's current comparator. PINS-01 is fixed on plan 4 (port-index ties), and plan 6 §2.9 / P6.9 names the multi-port boundary case as a lockstep case once both sides use one tie-break.

### FORWARD-10: Plan 6's new fuzz harness would run its coverage rounds on a polluted shared seed corpus (forward-impact; low)

- **Findings:** 02-master-fixes:FUZZ-3
- **Statement:** coverage-round.sh rebuilds seeds into build-fuzzer/seed-corpus, which run-unattended.sh and merge-corpora.sh also use as the writable shared corpus, and never empties it. Plan 6 adds a libFuzzer harness that lands only after its coverage rounds (CLAUDE.md). Those rounds would copy and replay every input the other harnesses found, so its coverage reports mix in other harnesses' inputs.
- **Evidence:** PLAN_06 §2.9 lines 264-268 ('registered in both fuzzer presets, the unattended-run script and the coverage report, with its own corpus directory, and checks its seed at start-up'). Finding TIP: coverage-round.sh, run-unattended.sh and build-seed-corpus.sh are unchanged between 02-master-fixes and 05-semantics; no plan 5 commit touches Tests/Fuzz (absent from `git diff --stat 04-ics-and-format 05-semantics`).
- **Owner:** plan 6 §2.9
- **Action:** Fix FUZZ-3 on plan 2 (per-round seed directory) before plan 6's harness runs its rounds, or have PLAN_06 §2.9 require that the harness's rounds seed from a directory of their own.

### FORWARD-22: Plan 9's selection image through the CPU backend's export mode must not copy the drag picture's defects (forward-impact; low)

- **Findings:** 02b-qt-ceiling:DRAG-1, 02b-qt-ceiling:DRAG-2, 02b-qt-ceiling:DRAG-3, 02b-qt-ceiling:DRAG-4
- **Statement:** The clone-drag picture is a full scene->render(), so it includes the opaque theme background and grid dots (DRAG-1). An IC's palette ghost is the generic 64x64 icon, not the IC's real size (DRAG-2). Both QDrags have no pixmap, so macOS draws its default dotted marker (DRAG-3). selectionDragPicture shows every unselected item afterwards, which reveals wires and gates the view toggles hid (DRAG-4). Plan 9 routes 'the selection image' and 'the clipboard image' through the CPU backend's export mode, which draws 'the background and the grid', and makes view toggles a predicate (P9.D3). That fixes DRAG-4 structurally if the image respects the predicate. Plan 10's host check covers palette drag and drop.
- **Evidence:** 05-semantics:App/Scene/ClipboardManager.cpp:225 `scene->render(&painter, ...)`. Scene.cpp:278 still calls QGraphicsScene::drawBackground (finding TIP). PLAN_09 §2.10 lines 324-325, §2.12 lines 356-361, P9.D3 lines 491-492, §2.3 line 186 (ElementLabel moves). PLAN_10 §2.1 lines 173-174.
- **Owner:** plan 9 §2.10/§2.12
- **Action:** PLAN_09 §2.10/§2.12: the selection image is drawn without background or grid and only for the selection, never by toggling item visibility. A palette IC's ghost is built from the IC the drop creates. Each QDrag gets a transparent 1x1 pixmap. Tests: a transparent padding pixel, a hidden wire that stays hidden, and an IC ghost rect equal to the dropped IC's.

### FORWARD-24: Plan 9's hidden selection API moves BeWavedDolphin's row-to-element selection, which indexes elements by row (forward-impact; low)

- **Findings:** 02-master-fixes:SIM-CODEGEN-4, 02-master-fixes:HIST-4
- **Statement:** BeWavedDolphin's selection handler indexes m_inputs, a list of elements, by table row, although rows are one per port. With a multi-port rotary, a row selects the wrong element or none, and that selection drives Delete. Plan 9 hides the Qt selection API 'so its callers move at compile time' and lists BeWavedDolphin among the callers switched, so this call site is rewritten there.
- **Evidence:** 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp:253-256 `if (index.row() < m_inputs.size()) { m_inputs.at(index.row())->setSelected(true); }`. PLAN_09 §2.8 lines 297-298, §2.14 lines 398-400.
- **Owner:** plan 9 §2.8/§2.14
- **Action:** When PLAN_09 P9.15/P9.20 moves this caller, it selects m_rows.at(row).element for input rows, with a two-port rotary plus switch test. Or fix it on plan 2 first.

### FORWARD-25: Plan 9 rewrites item removal, but the paste-undo ratio test it would keep cannot catch a per-item scene walk (forward-impact; low)

- **Findings:** 02b-qt-ceiling:TESTS-1, 02b-qt-ceiling:TESTS-3
- **Statement:** The paste-undo test's ratio bound catches only Qt-like quadratic costs. A P2.60-class walk of the scene's items per removed item measured 2.6 to 2.9 and passes the bound of 5 (TESTS-1). An unexposed window is reported as a paste failure (TESTS-3). Plan 9 replaces Scene::removeItem and the registry with the document's id-ordered maps and spatial indices, and claims to keep plan 2's linear-time command fixes.
- **Evidence:** 05-semantics:Tests/Unit/Scene/TestScene.cpp:2161 and :2121 (finding TIPs). PLAN_09 Depends-on lines 23-26, §2.9 lines 303-309.
- **Owner:** plan 9 §2.9
- **Action:** PLAN_09 §2.9 (P9.16): pin the removal's growth deterministically (items visited per removed item, through a test hook) rather than by a timing ratio, and report the exposure failure separately.

### FORWARD-26: Plan 9's sprites and plan 10's atlases draw from presenters and picture versions with live defects and unpinned states (forward-impact; low)

- **Findings:** 02-master-fixes:ELEMENT-4, 03-element-types:PRESENT-1, 03-element-types:PRESENT-2, 03-element-types:PRESENT-3, 03-element-types:GOLDENS-3, 03-element-types:GOLDENS-4
- **Statement:** RotaryPresenter draws its marks and arrow outside its measured bounds when the dial face is custom (ELEMENT-4). A sprite of 'the area of element coordinates covered' would clip them, as the device cache does now. Picture versions do not reach a second slot of one element holding the same path (PRESENT-1), yet plan 9 §2.7 relies on 'elements showing one picture file take a new version together'. Superseded versions are never released (PRESENT-2), which plan 10's atlas memory work (P10.23) meets. The level slot is defined twice (PRESENT-3). The body goldens plan 9's sprite parity relies on do not pin the wireless node in Dark (GOLDENS-3) or custom pictures in slots other than the shown one (GOLDENS-4). Plan 5's body-harness change (b78c7ee63) added Unknown and Error marks and one custom-picture Error state, but none of these.
- **Evidence:** 05-semantics:App/Presentation/PicturePresenters.cpp:353-394 (RotaryPresenter::paintOverlay, no measure override; finding TIP). `git diff 04-ics-and-format 05-semantics -- Tests/Integration/TestElementBodySnapshot.cpp` adds driveStatuses states only; TestElementBodySnapshot.cpp:438 `add(ElementType::Node, nodeStates());` is unthemed. PLAN_09 §2.7 lines 285-286, §2.12 lines 364-373 (sprite key and test). PLAN_10 §2.6 lines 214-219, P10.23.
- **Owner:** plan 9 §2.7/§2.12; plan 10 §2.6
- **Action:** PLAN_09 §2.12 (P9.11/P9.12): the sprite area comes from a measure that unites everything the presenter draws, and is tested with a custom-face rotary. Add Node in Dark and a custom picture in a non-shown slot to the body goldens before the painters move. §2.7 notes PRESENT-1 as a prerequisite. PLAN_10 P10.23 counts retained superseded versions.

### FORWARD-27: Plans 7, 8, 9 and 09a rely on payload and wire-geometry goldens that have no stale check and no round-trip check (forward-impact; low)

- **Findings:** 01-characterization:SCENE-2, 01-characterization:SCENE-3, 04-ics-and-format:FORMAT-09
- **Statement:** Later plans use plan 1's and plan 4's goldens as proof that bytes and geometry hold. Plan 7: files and snapshots at the delay's default 'keep their bytes'. Plan 8: 22 payload goldens are renamed by the builder's order. The model-cost round: 'every file reads and saves as before: plan 1's payload goldens'. Plan 9: the wire-geometry goldens run on both views. But a removed or renamed fixture leaves its SavedPayload or WireGeometry golden compared with nothing (SCENE-2/3), and no test reloads a saved file and saves it again byte for byte for files holding pins or snapped positions (FORMAT-09). Plan 6 regenerates examples and components (P6.25/P6.26), where a stale golden would go unnoticed.
- **Evidence:** Finding TIPs: TestFiles has only testSavedPayload; TestSceneSnapshot has no WireGeometry stale check at 05-semantics. PLAN_07 §2.2 lines 95-97. PLAN_08 §2.2 lines 90-91. PLAN_09a §2.4 lines 157-158, Pitfalls lines 191-192, Risks line 249. PLAN_09 Depends-on line 19, P9.D4 line 495, Risks line 540.
- **Owner:** plans 7, 8, 9, 09a
- **Action:** Land the SavedPayload and WireGeometry stale checks (plan 1) and the second-save comparison (plan 4) before plan 6 starts. Otherwise PLAN_07 §2.2 and PLAN_09a §2.4 add the load-save-compare round trip to their own byte claims, and PLAN_09 §2.14 adds the WireGeometry stale check.

### FORWARD-28: Plans 7, 9 and 10 rely on a translatable-strings golden that silently compares a stale extraction (forward-impact; low)

- **Findings:** 01-characterization:PROPS-2
- **Statement:** testTranslatableStringsMatchGolden reads whatever build/translatable_strings.ts exists, and only its own target refreshes it. Plan 3's history shows the cost: GOLDENS-1/HIST-02/BUILD-1 kept the golden wrong for about 60 to 133 commits unnoticed. Plan 9 relies on this golden to show moved translation contexts (§3 Pitfalls, §2.2's layer targets as lupdate sources), plan 7 adds translatable selector and dialog labels, and plan 10's GPU target adds strings through the translation workflow.
- **Evidence:** 05-semantics:Tests/Unit/Ui/TestLanguageManager.cpp:155 ('Every (context, source) pair the translatable_strings_lupdate target extracts into the build directory'). PLAN_09 §2.2 lines 171-173, §3 lines 440-441, Risks line 544. PLAN_07 §2.4 line 125, §2.5 line 146, §2.8 lines 190-191. PLAN_10 §2.12 lines 258-261.
- **Owner:** plans 7, 9, 10
- **Action:** PLAN_09 §2.2 (P9.1) and PLAN_07's string-adding rows name building the translatable_strings target before running the golden in their verification. Better, adopt PROPS-2's CI fix on plan 1 (a QFAIL where the extraction job ran).

### FORWARD-8: Plan 6 would move a vacuous embedded-IC delete/undo test onto the core (forward-impact; low)

- **Findings:** 01-characterization:PROPS-1
- **Statement:** testEmbeddedICSimulationAfterDeleteUndo builds its IC from an unconnected switch and LED, so its output cannot depend on its input, and an undo that loses the IC's wiring still passes. Plan 6 §2.13 moves the IC and integration tests onto the core 'each keeps its expectation', and plan 8's P8.15 rewrites tests that read an inline IC's internals. Both would keep a test that pins nothing.
- **Evidence:** 05-semantics:Tests/Integration/TestMainWindowGui.cpp:1788-1808 is unchanged from 01 (finding TIP). PLAN_06 §2.13 lines 364-368. PLAN_08 §2.11 lines 211-213.
- **Owner:** plan 6 §2.13
- **Action:** PLAN_06 §2.13 names this test among those rewritten. Its fixture's inner switch drives the inner LED, and it asserts exact levels before the delete and after the undo. Or fix it on plan 1 first.

### FORWARD-31: History-only defects: no forward plan text, but plan 5's branch sits on the broken commits (no-forward-owner; low)

- **Findings:** 03-element-types:GOLDENS-1, 03-element-types:PLAN-1, 03-element-types:HIST-02, 03-element-types:BUILD-1, 03-element-types:HIST-01, 03-element-types:BUILD-2, 03-element-types:HIST-03, 02c-exception-boundaries:PLAN-4
- **Statement:** These are defects of intermediate commits, not of the tip: strings golden drift (GOLDENS-1/PLAN-1/HIST-02/BUILD-1), exception-inventory drift (HIST-01/BUILD-2; 02c PLAN-4), and an unfolded bound (HIST-03). No unstarted plan's text needs to change. Plan 5 does not repeat the inventory pattern. Running Scripts/check_exception_inventory.py on exports of each of plan 5's eight App-touching commits and the tip passed every time. Plan 5 adds no tr() strings, and the strings golden is unchanged in 04..05. When plans 2c and 3 are rewritten, plan 5's branch must be restacked and its ledger hashes re-mapped.
- **Evidence:** Exports via `git archive <c> App MCP .claude/EXCEPTION_INVENTORY.md Scripts/check_exception_inventory.py`, then `GIT_DIR=/nonexistent python3 -I Scripts/check_exception_inventory.py`. For 22b799047, 506c9cda7, cf0938d5a, f2cee1f5b, 9f168bd01, d5a3721ba, 3de64b1b4, b78c7ee63 and 05-semantics every run gave exit=0, 'The inventory holds every site: 124 throw, 53 catch, 94 guardedSlot'. `git diff --stat 04-ics-and-format 05-semantics -- Tests/Integration/TranslatableStrings` is empty. `git diff 04-ics-and-format 05-semantics -- App` adds no tr() or translate() call (grep).
- **Owner:** restack of 05-semantics
- **Action:** None for plans 5-10's text. The RESTACK unit owns the restack of 05-semantics after plan 2c's and plan 3's folds.

### FORWARD-32: IC registry, watcher, workspace-save and registration defects that no later plan rewrites (no-forward-owner; low)

- **Findings:** 02-master-fixes:IC-1, 02-master-fixes:IC-2, 02-master-fixes:IC-3, 04-ics-and-format:SHARED-3, 04-ics-and-format:EMBED-06, 04-ics-and-format:BUILD-03, 04-ics-and-format:FORMAT-06, 04-ics-and-format:EMBED-02, 04-ics-and-format:RELOAD-3, 04-ics-and-format:FORMAT-01, 04-ics-and-format:PINS-04, 04-ics-and-format:PINS-05, 04-ics-and-format:SHARED-4, 04-ics-and-format:BUILD-01, 04-ics-and-format:HIST-10, 02c-exception-boundaries:IC-2
- **Statement:** The registry's watch handling (extract's stale cache and missing watch, a deleted nested file losing its watch, a document opened with a file absent), reloadChangedFileCopies throwing out of the open, the inline-tab blob saved without a pin order, autosave mutating the kept pin order, the tour's off-grid clocks, RemoveICFileCommand's trash collision, RELOAD-3's ledger and plan correction, and the two unlabeled test classes all stay in code that plans 5-10 do not rewrite. Plan 9 keeps WorkSpace in the application, and moves ICRegistry into the document without changing its watch logic; plan 6 only swaps the registry's blocker for the suspend count. Plan 5 does not touch these files: its App changes are CodeGen comments, StatusOps, Element, Presentation and KernelLogic.
- **Evidence:** `git diff --stat 04-ics-and-format 05-semantics -- App` lists App/CodeGen/SystemVerilogCodeGen.*, App/Core/StatusOps.h, App/Element/{Element,ElementSimState,ICSimulation,OutputMark,Parameters,Led,AudioBox,Buzzer,DLatch}, App/Presentation/* and App/Simulation/KernelLogic.cpp; no ICRegistry, Workspace, WorkspaceManager or MainWindow. PLAN_09 §2.1 line 158 ('the workspace stays in the application'), §2.9 lines 303-304. PLAN_06 §2.12 lines 337-346. Plan 5 labels its own four test classes (CMakeLists diff: 'unit' foreach and ALL_TESTS).
- **Owner:** plans 2, 2c, 4 (rewrite)
- **Action:** Fix each on its own plan's rewrite (2, 2c, 4). Plan 9's P9.16, which moves ICRegistry into the document, should not re-break the watch logic. Its registry tests are compiler-checked moves, so no text change is required.

### FORWARD-33: UI, BeWavedDolphin-fill, serialization and loader defects that no later plan rewrites or relies on (no-forward-owner; low)

- **Findings:** 02-master-fixes:EDITOR-1, 02-master-fixes:EDITOR-2, 02-master-fixes:EDITOR-5, 02-master-fixes:EDITOR-6, 02-master-fixes:SIM-CODEGEN-5, 02-master-fixes:DOCS-9, 02-master-fixes:HIST-1, 02-master-fixes:SCENE-UNDO-5, 02-master-fixes:SERIAL-1, 02-master-fixes:SERIAL-2, 03-element-types:DESCRIPTOR-2, 02c-exception-boundaries:ESCAPES-4, 02c-exception-boundaries:UIREPORT-1, 02c-exception-boundaries:UIREPORT-2, 02c-exception-boundaries:UIREPORT-3, 02c-exception-boundaries:UIREPORT-4, 02c-exception-boundaries:UIREPORT-5, 02c-exception-boundaries:UIREPORT-6, 02c-exception-boundaries:ELEMENTS-2, 02b-qt-ceiling:LOADER-1, 02b-qt-ceiling:LOADER-2
- **Statement:** These defects sit in code no plan 5-10 step rewrites: the editor's lock tristate, AudioBox first-only, Tab past a refused label and trigger uppercasing; BeWavedDolphin's combinational fill undo after a shrink; the MCP load test that never loads; SetPropertyCommand's trigger text; the corrupted-payload test misnamed; the morph undo text; main()'s quit on an unreadable CLI file; failed-open tab focus; the orphan sub-circuit save reporting success; autosave dropping its entry before writing; reload closing the tab first; report tests checking no report; and ElementType narrowing. The app-side LOADER-1/2 also belong here (the reference copy is FORWARD-1). Plan 7's P7.8 edits BeWavedDolphin for temporal sweeps but not on_actionCombinational_triggered. Plan 7's P7.2 adds an editor field through the schema's SetPropertyCommand, not the lock, audio or trigger paths. Plan 9's §2.3 edits main() only for migration and theme setup.
- **Evidence:** 05-semantics:App/BeWavedDolphin/BeWavedDolphin.cpp:641-660: `setLength(truthTableSize, false)` comes before `snapshotCells(...)` (read). PLAN_07 §2.5 lines 135-150 (no combinational fill). PLAN_07 §2.2 line 100 ('The schema's setter is the only writer'). PLAN_09 §2.3 lines 183-186. Finding TIPs confirm each site unchanged at 05-semantics (e.g. ElementEditor.cpp:950 `m_elements[0]`, Main.cpp:441-456 `return 1`).
- **Owner:** plans 2, 2b, 2c, 3 (rewrite)
- **Action:** Fix each on its own plan's rewrite (2, 2b, 2c, 3). No plan 5-10 text changes.

### FORWARD-34: Tooling, fuzz-harness and Qt-floor comment defects that no later plan touches (no-forward-owner; low)

- **Findings:** 01-characterization:CI-4, 02-master-fixes:MCP-5, 02-master-fixes:MCP-7, 02-master-fixes:FUZZ-1, 02-master-fixes:FUZZ-2, 02-master-fixes:FUZZ-4, 02-master-fixes:FUZZ-5, 02a-qt-floor:CODE-1, 02a-qt-floor:CODE-2, 02a-qt-floor:CODE-4, 02a-qt-floor:PLAN-6, 02a-qt-floor:COMPLETE-1, 02a-qt-floor:COMPLETE-2, 02a-qt-floor:COMPLETE-3, 02a-qt-floor:HIST-5, 02b-qt-ceiling:PLAN-3
- **Statement:** Dependabot's dead reviewers key; the MCP client's stderr drain readline and its 64 KiB guard measured on the wrong serialization; four existing fuzz harnesses (the IC blob's empty context directory, round trip phase 3 not trapping, raw.panda persisting, copy_panda's unchecked seeds); the buzzer and QSaveFile comments still justified by Qt 6.7; QT_DISABLE_DEPRECATED_BEFORE still 0x060200; and 02b's untracked commitments (6.12.1, an aqtinstall release). None of plans 5-10 edits these sites. Plan 6 adds a new harness but does not change these four. Plan 6's audio-service and plan 9's layer moves do not rewrite the buzzer comment's code. The only plan that would meet the deprecation macro is plan 9's P9.1 target split, which must carry the compile definition to each layer as it stands.
- **Evidence:** Finding TIPs: 05-semantics:App/Core/AudioService.h:80, App/IO/FileUtils.h:44, Tests/Unit/Serialization/TestFileUtils.cpp:216 and CMakeLists.txt:48 are unchanged, and no plan 5 commit touches Tests/Fuzz, MCP/Client or .github/dependabot.yml (`git diff --stat 04-ics-and-format 05-semantics`). PLAN_06 §2.9 lines 264-268 (new harness only). PLAN_09 §2.1 lines 150-152.
- **Owner:** plans 1, 2, 2a, 2b (rewrite)
- **Action:** Fix on plans 1, 2, 2a and 2b. When P9.1 creates the layer targets, keep QT_DISABLE_DEPRECATED_BEFORE applied to every layer (or raise it per COMPLETE-1's fix first).

### FORWARD-1: Plan 5's reference .panda reader copies the app's inflate defects, with a weaker guard (plan5-carries; low)

- **Findings:** 02b-qt-ceiling:LOADER-1, 02b-qt-ceiling:LOADER-2
- **Statement:** Plan 5's own .panda reader (P5.4a, commit e92bdf420: 'inflates its payload bounded, as the app does') reproduces both 02b loader defects in test code. It allocates the declared size (up to 1 GiB) when the compressed bytes are empty (LOADER-1). It accepts bytes after Z_STREAM_END (LOADER-2). It also has no expansion-ratio check at all, which the app's readPayload has. Plan 5 fuzzes this reader on purpose (30dec0101 and def287113 add adversarial tests), so the bound is a claim plan 5 relies on.
- **Evidence:** `git show 05-semantics:Tests/Common/PandaFile.cpp | sed -n 72,98p`: `if ((expected > kMaxPayload) || ...) return nullopt; QByteArray decompressed(static_cast<qsizetype>(expected), Qt::Uninitialized); ... if ((result != Z_STREAM_END) || (zs.avail_out != 0))`. There is no empty-input test and no avail_in check. Compare 05-semantics:App/IO/Serialization.cpp:362-364, where the ratio clause applies only when compressedBytes > 0, and :377 and :396. `git log 04-ics-and-format..05-semantics -- Tests/Common/PandaFile.cpp` gives c8aafbd96, e92bdf420 and 30dec0101. TestReferenceNetlist.cpp:569-570 fuzzes the reader.
- **Owner:** plan 5 (P5.4a)
- **Action:** In plan 5, while P5.4a is still on the branch, give PandaFile::inflatePayload the same three checks the app's fix will get: refuse an empty stream with a nonzero size before allocating, refuse avail_in != 0 after Z_STREAM_END, and apply the ratio bound. Add a reader test for each, and note in the P5.4a row that the reader follows LOADER-1/2's fix rather than the current app code.

### FORWARD-3: Plan 5 repeats plan 3's unsorted test registration and keeps the dead ownClass slack in a test it edited (plan5-carries; low)

- **Findings:** 03-element-types:HIST-04, 03-element-types:HIST-06, 03-element-types:BUILD-5
- **Statement:** Plan 5 inserts its four new add_test lines out of alphabetical order. This is the pattern HIST-04 shows plan 3 needed a cleanup commit for. Separately, plan 5's 9f168bd01 edits testEachKernelIsComputedByItsLogicOrDrivesItself, the function HIST-06/BUILD-5 name, adding DLatch to its history map. It leaves the dead `|| ownClass` escape and the 'until its family's subclass goes (P3.23)' comment in place.
- **Evidence:** `git show 05-semantics:CMakeLists.txt | sed -n 1019,1028p`: TestSettings, TestSignalDelegate, TestSimulation, TestSimulationBlocker, then TestRandomCircuit, TestReferenceKernels, TestReferenceNetlist, TestReferenceSimulator, then TestSimulationTraceSnapshot. The rest of the list is sorted, and TestRAMCell1Bit and TestRecentFiles are at 1008-1009. `git diff 04-ics-and-format 05-semantics -- Tests/Unit/Factory/TestElementFactory.cpp` adds `{KernelKind::DLatch, 2}`. Lines 447-465 at the tip still hold `ownClass` and `QVERIFY2(KernelLogic::of(kind) || ownClass, key)`. CMakeSources.cmake and the label and ALL_TESTS lists are correct for plan 5's classes (diff read).
- **Owner:** plan 5; plan 6 P6.19
- **Action:** Fold a sort of the four add_test lines into the commit that added them, and drop the ownClass escape in plan 5's restack once plan 3's 67b700ce5 carries the fix. Plan 6's P6.19 rewrites this test when updateLogic goes, so it must not carry the escape forward.

*Coverage:* In scope: 164 findings from the 01 to 04 reviews whose first verifier said confirmed or partly, whose tip status is live, and whose category is a code-defect category. All 164 are assigned to at least one item below; coverage was checked by script (FORWARD/assign.py: missing [], extra []). Plans read in full at 05-semantics: PLAN_06, 07, 08, 09, 09a and 10. PLAN_05 read in §1, §2.1-2.4, §2.11-2.16, §4.4, §4.16, §9 and §10. I read every non-.claude change in 04-ics-and-format..05-semantics (`git diff --stat`, 135 files) and spot-read the hunks that touch a finding's site: SystemVerilogCodeGen, Element/ElementSimState (3de64b1b4), PicturePresenters/Led, TestElementLogic, TestElementFactory, TestElementBodySnapshot, CMakeLists/CMakeSources and PandaFile. I spot-checked every defect site I cite at 05-semantics with git grep or git show. I also exported each of plan 5's 8 App-touching commits and the tip, and ran Scripts/check_exception_inventory.py on each export (git disabled, so the script used the exported root). All 9 passed with 124 throw, 53 catch and 94 guardedSlot sites, so plan 5 does not repeat the inventory-drift pattern. Not done: no builds or runs. Whether any repository IC component has a multi-port boundary element, which decides whether PINS-01's divergence shows up in plan 6's lockstep today, was not checked. Kinds used: plan5-carries (3), forward-impact (25), plus no-forward-owner (4 items: findings whose fix stays with the landed plan's rewrite because no later plan rewrites or relies on the code). Scratch files are in /tmp/claude-1000/s/255042384893/scratchpad/crosscheck/FORWARD/.

## Every finding's two verdicts

| Finding | First | Second | Final | Severity (second) | At the tip (second) | Owner (second) |
|---|---|---|---|---|---|---|
| 00-plans:P01-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-10 | confirmed | confirmed | confirmed | low | live | 00-plans (fbeaa32ef, plan 1 and its ledger) |
| 00-plans:P01-11 | partly | partly | partly | low | live | 00-plans (fbeaa32ef) |
| 00-plans:P01-12 | partly | confirmed | partly | low | live | 00-plans (fbeaa32ef) |
| 00-plans:P01-13 | partly | partly | partly | low | live | 00-plans (fbeaa32ef, plan 1 §3.1; 19801219b, plan 5's reliance) |
| 00-plans:P01-14 | refuted | refuted | refuted | low | n/a | master |
| 00-plans:P01-15 | partly | partly | partly | low | live | 00-plans (a5ce9d87f, the rules line; fbeaa32ef, the ledger template) |
| 00-plans:P01-2 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-3 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-4 | confirmed | confirmed | confirmed | low | live | 00-plans (fbeaa32ef, docs: add plan 1; repeated in plan 2 by fc610180b) |
| 00-plans:P01-5 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-6 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-7 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1; plan 2's fc610180b lacked the item) |
| 00-plans:P01-8 | confirmed | confirmed | confirmed | low | live | 00-plans (fbeaa32ef, docs: add plan 1) |
| 00-plans:P01-9 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (fbeaa32ef, docs: add plan 1 with its ledger) |
| 00-plans:P02-1 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (fc610180b, docs: add plan 2; the premise it misses is plan 5's, 198012 |
| 00-plans:P02-10 | partly | partly | partly | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-11 | partly | partly | partly | low | fixed-later | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-12 | confirmed | confirmed | confirmed | low | live | 00-plans (fc610180b; the same understatement is in CLAUDE.md from e742284e3) |
| 00-plans:P02-13 | partly | partly | partly | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-14 | confirmed | confirmed | confirmed | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-15 | confirmed | confirmed | confirmed | low | superseded | 00-plans (fc610180b, against the rules of c5fa77508) |
| 00-plans:P02-16 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-2 | confirmed | confirmed | confirmed | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-4 | partly | partly | partly | medium | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-5 | partly | partly | partly | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-6 | partly | partly | partly | low | fixed-later | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-7 | confirmed | confirmed | confirmed | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-8 | confirmed | confirmed | confirmed | medium | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02-9 | confirmed | confirmed | confirmed | low | live | 00-plans (fc610180b, docs: add plan 2) |
| 00-plans:P02a-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (d69d9edc1, the plan's premise that the recipe is how 22.04/24.04/Debia |
| 00-plans:P02a-2 | confirmed | confirmed | confirmed | low | live | 00-plans (d69d9edc1), an unchecked claim inherited from gpu-canvas records; repe |
| 00-plans:P02a-3 | partly | partly | partly | low | fixed-later | 00-plans (d69d9edc1) |
| 00-plans:P02a-4 | confirmed | confirmed | confirmed | medium | live | 00-plans (d69d9edc1 wrote the row; a5ce9d87f stacked the branches without updati |
| 00-plans:P02a-5 | partly | partly | partly | low | live | 00-plans (d69d9edc1, the inventory's omission); the 0x060200 value itself is mas |
| 00-plans:P02a-6 | partly | partly | partly | low | superseded | 00-plans (a5ce9d87f added PLAN_rules' 'never rewritten' rule, which conflicts wi |
| 00-plans:P02a-7 | partly | partly | partly | low | fixed-later | 00-plans (d69d9edc1) |
| 00-plans:P02a-8 | partly | partly | partly | low | fixed-later | 00-plans (d69d9edc1) |
| 00-plans:P02a-9 | partly | partly | partly | low | live | 00-plans (d69d9edc1) |
| 00-plans:P03-1 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (7e244f451, 'docs: add plan 3, element types as data, with its ledger') |
| 00-plans:P03-10 | partly | partly | partly | low | fixed-later | 00-plans (7e244f451) |
| 00-plans:P03-11 | refuted | refuted | refuted | low | n/a | 00-plans (7e244f451) |
| 00-plans:P03-12 | confirmed | confirmed | confirmed | low | live | 00-plans (7e244f451) |
| 00-plans:P03-13 | refuted | refuted | refuted | low | n/a | 00-plans (7e244f451) |
| 00-plans:P03-14 | confirmed | confirmed | confirmed | low | live | 00-plans (7e244f451) |
| 00-plans:P03-15 | confirmed | confirmed | confirmed | low | superseded | 00-plans (7e244f451) |
| 00-plans:P03-2 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (7e244f451) |
| 00-plans:P03-3 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (7e244f451) |
| 00-plans:P03-4 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (7e244f451) |
| 00-plans:P03-5 | partly | partly | partly | medium | live | 00-plans (7e244f451) |
| 00-plans:P03-6 | confirmed | confirmed | confirmed | low | live | 00-plans (7e244f451) |
| 00-plans:P03-7 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (7e244f451) |
| 00-plans:P03-8 | confirmed | confirmed | confirmed | low | live | 00-plans (7e244f451) |
| 00-plans:P03-9 | partly | partly | partly | low | fixed-later | 00-plans (7e244f451) |
| 00-plans:P04-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (201aa1e18) |
| 00-plans:P04-10 | confirmed | confirmed | confirmed | low | live | 00-plans (201aa1e18) |
| 00-plans:P04-11 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (201aa1e18) |
| 00-plans:P04-12 | refuted | refuted | refuted | low | n/a | 00-plans (201aa1e18) |
| 00-plans:P04-13 | confirmed | confirmed | confirmed | low | live | 00-plans (201aa1e18) |
| 00-plans:P04-2 | confirmed | confirmed | confirmed | medium | live | 00-plans (201aa1e18) |
| 00-plans:P04-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (201aa1e18) for the plan's gap; the paste behaviour itself is master's  |
| 00-plans:P04-4 | confirmed | partly | partly | low | superseded | 00-plans (201aa1e18, 'docs: add plan 4 ... with its ledger') |
| 00-plans:P04-5 | confirmed | confirmed | confirmed | medium | live | 00-plans (201aa1e18) |
| 00-plans:P04-6 | confirmed | confirmed | confirmed | low | live | 00-plans (201aa1e18) |
| 00-plans:P04-7 | confirmed | confirmed | confirmed | low | live | 00-plans (201aa1e18) |
| 00-plans:P04-8 | confirmed | confirmed | confirmed | low | live | 00-plans (201aa1e18) |
| 00-plans:P04-9 | partly | partly | partly | low | live | 00-plans (201aa1e18) |
| 00-plans:P05-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (19801219b, plan 5 rows; a5ce9d87f/eda363c41, the landing and start rul |
| 00-plans:P05-10 | confirmed | confirmed | confirmed | low | live | 00-plans (19801219b) |
| 00-plans:P05-11 | confirmed | confirmed | confirmed | low | live | 00-plans (19801219b) |
| 00-plans:P05-12 | partly | partly | partly | low | live | 00-plans (19801219b) |
| 00-plans:P05-13 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (19801219b) |
| 00-plans:P05-14 | partly | partly | partly | low | live | 00-plans (19801219b) |
| 00-plans:P05-2 | confirmed | confirmed | confirmed | medium | live | 00-plans (19801219b) |
| 00-plans:P05-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (19801219b) |
| 00-plans:P05-4 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (19801219b plan 5 line 660; fc610180b plan 2 §5.1 scoped to clocks) |
| 00-plans:P05-5 | confirmed | confirmed | confirmed | medium | live | 00-plans (19801219b) |
| 00-plans:P05-6 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (19801219b) |
| 00-plans:P05-7 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (19801219b) |
| 00-plans:P05-8 | confirmed | confirmed | confirmed | medium | live | 00-plans (19801219b) |
| 00-plans:P05-9 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (19801219b) |
| 00-plans:P06-1 | confirmed | confirmed | confirmed | medium | live | 05-semantics, a18a32a48 (the rulings of 2026-11-11, P5.D36, made the 'clock HIGH |
| 00-plans:P06-10 | confirmed | confirmed | confirmed | medium | live | 05-semantics, 9c577b02d (W3 and the empty-label rule added to plan 5, 2026-11-09 |
| 00-plans:P06-11 | refuted | refuted | refuted | low | n/a | n/a (not a defect) |
| 00-plans:P06-12 | confirmed | confirmed | confirmed | low | live | 00-plans, 86a4d9a2f |
| 00-plans:P06-13 | partly | partly | partly | low | live | 00-plans, 86a4d9a2f |
| 00-plans:P06-14 | confirmed | confirmed | confirmed | low | live | 00-plans, 86a4d9a2f |
| 00-plans:P06-15 | confirmed | confirmed | confirmed | low | live | 05-semantics, 29877941f (dropped the flag from the plan text, adding P6.35, but  |
| 00-plans:P06-16 | partly | partly | partly | low | live | 00-plans, 86a4d9a2f (wrote it). a5ce9d87f redefined `master` in PLAN_rules witho |
| 00-plans:P06-17 | confirmed | confirmed | confirmed | low | live | 00-plans, 86a4d9a2f (P6.32 and P6.28 'after') under the landing rule of a5ce9d87 |
| 00-plans:P06-18 | confirmed | confirmed | confirmed | low | live | 00-plans, 86a4d9a2f |
| 00-plans:P06-2 | confirmed | confirmed | confirmed | low | live | 05-semantics, 779db7659/917cdde1e (the counters' reset, P5.42) and 45bbe1b2a (th |
| 00-plans:P06-3 | confirmed | confirmed | confirmed | medium | live | 05-semantics, a18a32a48 (the P5.D37 ruling) and b78c7ee63 (P5.43a, implemented) |
| 00-plans:P06-4 | confirmed | confirmed | confirmed | low | live | 05-semantics, 22b799047 (status folds changed to the tag rule) |
| 00-plans:P06-5 | confirmed | confirmed | confirmed | medium | live | 05-semantics, cf0938d5a (F5/P5.40: the engine powers on combinational outputs Un |
| 00-plans:P06-6 | partly | partly | partly | low | live | 05-semantics, 506c9cda7 (the failure path removed, P5.32) and f2cee1f5b/9f168bd0 |
| 00-plans:P06-7 | partly | partly | partly | low | live | 00-plans, 86a4d9a2f (the table framed on master's engine, though PLAN_02@00-plan |
| 00-plans:P06-8 | partly | partly | partly | low | live | 03-element-types, 704104c33 and 3d657d8a0 (KernelLogic.h and ClockTiming.h added |
| 00-plans:P06-9 | partly | partly | partly | low | live | 00-plans, 86a4d9a2f |
| 00-plans:P07-1 | partly | partly | partly | medium | live | 00-plans (2c384d4f6) |
| 00-plans:P07-10 | partly | partly | partly | low | live | 00-plans, 2c384d4f6 |
| 00-plans:P07-2 | confirmed | confirmed | confirmed | medium | live | 00-plans (2c384d4f6, with 19801219b and 86a4d9a2f handing it over) |
| 00-plans:P07-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (2c384d4f6) |
| 00-plans:P07-4 | confirmed | confirmed | confirmed | medium | live | 00-plans (2c384d4f6) |
| 00-plans:P07-5 | partly | partly | partly | low | live | 00-plans (2c384d4f6) for §2.5's wording; the open question was answered later on |
| 00-plans:P07-6 | confirmed | confirmed | confirmed | low | live | 00-plans, 2c384d4f6 (plan 7 added). P5.25a was already a separate todo row in 19 |
| 00-plans:P07-7 | partly | partly | partly | low | live | 05-semantics, 7bd53b762 (the second pass of plan 5's corner-case review hands th |
| 00-plans:P07-8 | confirmed | confirmed | confirmed | low | live | 00-plans, 2c384d4f6 |
| 00-plans:P07-9 | partly | refuted | disputed | low | n/a | n/a (not a defect) |
| 00-plans:P08-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-10 | partly | partly | partly | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-11 | partly | partly | partly | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-12 | partly | partly | partly | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-13 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-14 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-15 | partly | partly | partly | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-16 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7) for the plan's omission; the sketch ignoring the phase is m |
| 00-plans:P08-17 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-18 | refuted | refuted | refuted | low | n/a | none (no defect); P5.42d was found and analysed on 05-semantics |
| 00-plans:P08-2 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-4 | confirmed | confirmed | confirmed | medium | live | 00-plans (eb5ea1fd7); made worse on 05-semantics by 29877941f (plan 6 drops the  |
| 00-plans:P08-5 | partly | partly | partly | low | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-6 | confirmed | confirmed | confirmed | medium | live | 05-semantics (e21fed04f added the warm-up, and K23 handed it to plan 8 without p |
| 00-plans:P08-7 | confirmed | confirmed | confirmed | medium | live | 05-semantics (a18a32a48, the 2026-11-11 ruling P5.D36; plan 8 matched plan 5 at  |
| 00-plans:P08-8 | confirmed | confirmed | confirmed | medium | live | 00-plans (eb5ea1fd7) |
| 00-plans:P08-9 | confirmed | confirmed | confirmed | medium | live | 00-plans (eb5ea1fd7) |
| 00-plans:P09-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (a7a66577a, plan 9 added; plan 3's §3.8/P3.11 already owned the funnel  |
| 00-plans:P09-10 | confirmed | confirmed | confirmed | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-11 | confirmed | confirmed | confirmed | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-12 | partly | partly | partly | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-13 | confirmed | partly | partly | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-14 | partly | partly | partly | low | live | 03-element-types (66cf05d8a built CheckModelIncludes.cmake, TestModelIncludeChec |
| 00-plans:P09-15 | refuted | refuted | refuted | low | n/a | none (not a defect); text from 00-plans a7a66577a |
| 00-plans:P09-16 | confirmed | confirmed | confirmed | low | live | 01-characterization (2b1ac55a6 added P9.30 without plan text); 02-master-fixes f |
| 00-plans:P09-2 | partly | partly | partly | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-3 | partly | partly | partly | low | live | 03-element-types (4ec68fc80 added `QRectF decoration` to BodyShape without updat |
| 00-plans:P09-4 | confirmed | confirmed | confirmed | low | live | 00-plans (a7a66577a) |
| 00-plans:P09-5 | partly | partly | partly | low | live | 02-master-fixes (04b07437b, AU.18 rewrote §2.4 but left P9.3's titles) |
| 00-plans:P09-6 | partly | partly | partly | low | live | 02-master-fixes (P2.48 `0f44ce945`/§7.7 and AU.18 04b07437b, which added 'the ci |
| 00-plans:P09-7 | partly | partly | partly | low | live | 01-characterization (790c6ec72 answered P1.23 without closing or updating plan 9 |
| 00-plans:P09-8 | confirmed | confirmed | confirmed | medium | live | 02a-qt-floor (15b58a821 planned the ghost as a scene item, PLAN_02b line 82, wit |
| 00-plans:P09-9 | confirmed | confirmed | confirmed | medium | live | 00-plans (a7a66577a) |
| 00-plans:P09a-1 | confirmed | confirmed | confirmed | low | live | 00-plans, df134a3dc (the model-cost round's plan added) |
| 00-plans:P09a-2 | confirmed | confirmed | confirmed | low | live | 03-element-types: 25901d224 (port tooltip removed, P3.6a) and the picture-librar |
| 00-plans:P09a-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (df134a3dc, the round's plan) |
| 00-plans:P09a-4 | confirmed | confirmed | confirmed | low | live | 00-plans (a5ce9d87f made it stale; df134a3dc wrote it while plans still landed o |
| 00-plans:P09a-5 | partly | partly | partly | low | live | 00-plans (df134a3dc) |
| 00-plans:P09a-6 | partly | partly | partly | low | live | 00-plans (df134a3dc) |
| 00-plans:P09a-7 | confirmed | partly | partly | low | live | 01-characterization (c1098e073 added the rule after 09a's ledger existed) |
| 00-plans:P09a-8 | confirmed | confirmed | confirmed | low | live | 00-plans (df134a3dc) |
| 00-plans:P09a-9 | confirmed | confirmed | confirmed | low | live | 00-plans (df134a3dc added the round without updating plan 1's §9) |
| 00-plans:P10-1 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821 planned the move of CI to 6.12 without updating plan 10) |
| 00-plans:P10-10 | confirmed | confirmed | confirmed | low | live | 00-plans (aadd965db, plan 10 added; `git log -S 'degenerate join vertex'`) |
| 00-plans:P10-11 | partly | partly | partly | low | live | 00-plans (aadd965db) |
| 00-plans:P10-12 | confirmed | confirmed | confirmed | low | live | 00-plans (aadd965db) |
| 00-plans:P10-13 | confirmed | confirmed | confirmed | low | live | 00-plans (aadd965db) |
| 00-plans:P10-14 | confirmed | confirmed | confirmed | low | live | 00-plans (aadd965db) |
| 00-plans:P10-15 | refuted | refuted | refuted | low | n/a | n/a (not a defect; text from 00-plans aadd965db) |
| 00-plans:P10-2 | confirmed | confirmed | confirmed | medium | live | 02a-qt-floor (15b58a821 planned the ghost as a scene item); code on 02b-qt-ceili |
| 00-plans:P10-3 | confirmed | confirmed | confirmed | medium | live | 00-plans (aadd965db) |
| 00-plans:P10-4 | partly | partly | partly | low | live | 00-plans (aadd965db) |
| 00-plans:P10-5 | confirmed | confirmed | confirmed | medium | live | 00-plans (aadd965db) |
| 00-plans:P10-6 | confirmed | confirmed | confirmed | medium | live | 00-plans (aadd965db) |
| 00-plans:P10-7 | confirmed | confirmed | confirmed | medium | live | 00-plans (aadd965db) |
| 00-plans:P10-8 | confirmed | confirmed | confirmed | medium | live | 00-plans (aadd965db) |
| 00-plans:P10-9 | confirmed | confirmed | confirmed | low | live | 00-plans (aadd965db) |
| 00-plans:RULES-1 | confirmed | confirmed | confirmed | low | live | 00-plans (written correctly in c5fa77508, when each plan branched from master; m |
| 00-plans:RULES-10 | refuted | refuted | refuted | low | n/a | 00-plans (c5fa77508), not a defect |
| 00-plans:RULES-11 | refuted | refuted | refuted | low | superseded | 00-plans (c5fa77508), not a defect |
| 00-plans:RULES-12 | refuted | refuted | refuted | low | superseded | 00-plans (c5fa77508, e742284e3), not a defect |
| 00-plans:RULES-13 | confirmed | confirmed | confirmed | low | live | 00-plans (e742284e3) |
| 00-plans:RULES-2 | partly | partly | partly | low | live | 01-characterization (c1098e073, which rewrote the body to allow rewriting landed |
| 00-plans:RULES-3 | confirmed | confirmed | confirmed | low | superseded | 00-plans (e742284e3) |
| 00-plans:RULES-4 | partly | partly | partly | low | fixed-later | 00-plans (e742284e3) |
| 00-plans:RULES-5 | refuted | refuted | refuted | low | superseded | 00-plans (c5fa77508), not a defect |
| 00-plans:RULES-6 | confirmed | confirmed | confirmed | low | live | 00-plans (e742284e3) |
| 00-plans:RULES-7 | confirmed | confirmed | confirmed | low | superseded | 00-plans (e742284e3) |
| 00-plans:RULES-8 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (c5fa77508) |
| 00-plans:RULES-9 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (e742284e3) |
| 00-plans:XFWD-1 | partly | partly | partly | medium | live | 05-semantics (779db7659 and 45bbe1b2a did the work; plan 5 at 00-plans :604-605  |
| 00-plans:XFWD-10 | partly | partly | partly | low | live | 00-plans (a7a66577a; plan 3 at 00-plans already declared BodyShape (:363) and de |
| 00-plans:XFWD-11 | confirmed | confirmed | confirmed | medium | live | 02-master-fixes (77b993645 added plan 2c's file with the §11 hand-off, first on  |
| 00-plans:XFWD-12 | confirmed | confirmed | confirmed | medium | live | 02b-qt-ceiling (d9a8257eb, QC.1, first on 02b-qt-ceiling; plans 9 and 10 were no |
| 00-plans:XFWD-13 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (1295a5fe6 'build: use Qt 6.12.0' made the text stale; the text i |
| 00-plans:XFWD-14 | partly | partly | partly | low | live | 03-element-types (df82529c0, P3.9j, did the glyph half without marking 09a's row |
| 00-plans:XFWD-15 | confirmed | partly | partly | low | live | 00-plans (2c384d4f6 'docs: add plan 7 ...') |
| 00-plans:XFWD-16 | partly | partly | partly | low | live | 00-plans (PLAN_06 text from 86a4d9a2f, PLAN_09 text from a7a66577a) |
| 00-plans:XFWD-2 | partly | partly | partly | low | live | 05-semantics (22b799047 made the description stale; at 00-plans, master's folds  |
| 00-plans:XFWD-3 | partly | partly | partly | low | live | 03-element-types (704104c33 created KernelLogic, first on 03-element-types) |
| 00-plans:XFWD-4 | confirmed | confirmed | confirmed | medium | live | 05-semantics (the ruling a18a32a48 (P5.D37) and b78c7ee63 (P5.43a) made plan 6's |
| 00-plans:XFWD-5 | partly | confirmed | partly | medium | live | 05-semantics (a18a32a48, the ruling that made a clock's delay a phase; at 00-pla |
| 00-plans:XFWD-6 | confirmed | confirmed | confirmed | medium | live | 05-semantics (a18a32a48, P5.D36; at 00-plans, PLAN_05:209 had 'edges ... at `pha |
| 00-plans:XFWD-7 | refuted | refuted | refuted | low | n/a | n/a (not a defect; row from 00-plans eb5ea1fd7) |
| 00-plans:XFWD-8 | partly | partly | partly | low | live | 05-semantics (e21fed04f, first on 05-semantics) |
| 00-plans:XFWD-9 | partly | partly | partly | low | live | 00-plans (a7a66577a; the plan 3/plan 9 overlap was already present at 00-plans,  |
| 00-plans:XOWN-1 | confirmed | confirmed | confirmed | medium | live | 00-plans (the carried rows written with plans 3-6, 7e244f451/201aa1e18/19801219b |
| 00-plans:XOWN-2 | confirmed | confirmed | confirmed | low | live | 00-plans (a7a66577a, plan 9 added while plan 3's §3.8 funnel, 7e244f451, was alr |
| 00-plans:XOWN-3 | confirmed | confirmed | confirmed | low | live | 00-plans (eb5ea1fd7, plan 8 added) |
| 00-plans:XOWN-4 | confirmed | confirmed | confirmed | medium | fixed-later | 00-plans (plan 2's rule fc610180b against PLAN_rules' 'never rewritten' from a5c |
| 00-plans:XOWN-5 | partly | partly | partly | low | live | 00-plans (19801219b wrote it; a5ce9d87f's stacking left it stale) |
| 00-plans:XOWN-6 | confirmed | confirmed | confirmed | low | live | 00-plans (86a4d9a2f wrote it; a5ce9d87f's stacking left it stale) |
| 00-plans:XOWN-7 | confirmed | confirmed | confirmed | low | fixed-later | 00-plans (fc610180b; left stale by a5ce9d87f) |
| 01-characterization:APP-1 | confirmed | confirmed | confirmed | low | live | 01-characterization (974dadd04 added the second production change; the 'one plac |
| 01-characterization:APP-2 | confirmed | confirmed | confirmed | low | live | 01-characterization (d3491cfde 'test: count the instructions of a circuit's fram |
| 01-characterization:APP-3 | confirmed | confirmed | confirmed | low | live | 01-characterization (790c6ec72 'test: count the instructions of master's load, e |
| 01-characterization:CI-1 | confirmed | needs-run | disputed | medium | live | 01-characterization (9ea3fcc7a 'ci: pin the release's tools, each checked by its |
| 01-characterization:CI-2 | confirmed | confirmed | confirmed | low | live | 01-characterization (docs commits c1098e073, ee4b01fd1, 1a51b1c07, 0b8290989, d4 |
| 01-characterization:CI-3 | confirmed | confirmed | confirmed | low | live | 01-characterization (b9af5e0df and 8651e562a placed after the goldens; the plan  |
| 01-characterization:CI-4 | confirmed | confirmed | confirmed | low | live | 01-characterization (756fd46b8 added the uv entry with `reviewers`; the github-a |
| 01-characterization:CI-5 | confirmed | confirmed | confirmed | low | live | 01-characterization (ce5346c99 'ci: pin the Qt installer to aqtinstall 3.3.0') |
| 01-characterization:DOCS-1 | confirmed | confirmed | confirmed | low | live | 01-characterization (c1098e073 changed the body and left the title) |
| 01-characterization:DOCS-10 | partly | partly | partly | low | live | 01-characterization (09ead9b25, the log entry at line 79) |
| 01-characterization:DOCS-11 | confirmed | confirmed | confirmed | low | live | 01-characterization (d3491cfde) |
| 01-characterization:DOCS-12 | confirmed | confirmed | confirmed | low | live | 01-characterization (d3491cfde added run/runfit/baseline without touching the RE |
| 01-characterization:DOCS-13 | confirmed | confirmed | confirmed | low | live | 01-characterization (974dadd04, d3491cfde, b9af5e0df, 8651e562a and their record |
| 01-characterization:DOCS-2 | confirmed | confirmed | confirmed | low | live | 01-characterization (c1098e073, ee4b01fd1, 1a51b1c07, 0b8290989, d4ccbd067 left  |
| 01-characterization:DOCS-3 | confirmed | confirmed | confirmed | low | live | 01-characterization (the 2026-12-10 restack; the stale hash is carried by 919300 |
| 01-characterization:DOCS-4 | partly | partly | partly | low | live | 01-characterization (974dadd04 carries the hash edit) |
| 01-characterization:DOCS-5 | partly | partly | partly | low | live | 01-characterization (the bound widened to 3 during P1.27/P1.21 without updating  |
| 01-characterization:DOCS-6 | confirmed | confirmed | confirmed | low | live | 01-characterization (974dadd04 added the production API; c1098e073 wrote §4.7 wi |
| 01-characterization:DOCS-7 | confirmed | confirmed | confirmed | low | live | 01-characterization (b9af5e0df, 8651e562a and their records 1a51b1c07, 0b8290989 |
| 01-characterization:DOCS-8 | partly | partly | partly | low | live | 01-characterization (790c6ec72 wrote the header line; d3491cfde added run phases |
| 01-characterization:DOCS-9 | confirmed | confirmed | confirmed | low | live | 01-characterization (the slice records that logged P1.8, P1.11, P1.13, P1.14) |
| 01-characterization:HIST-1 | confirmed | confirmed | confirmed | low | live | 01-characterization: the records after landing (c1098e073, ee4b01fd1, 1a51b1c07, |
| 01-characterization:HIST-10 | confirmed | confirmed | confirmed | low | live | 01-characterization, 9bb21c92c (git log -S) |
| 01-characterization:HIST-11 | partly | partly | partly | low | live | 01-characterization, a9812ce86 (WireGeometry); also d3981002a (SavedPayload) |
| 01-characterization:HIST-2 | confirmed | confirmed | confirmed | low | live | 01-characterization, 5cb743366 |
| 01-characterization:HIST-3 | confirmed | confirmed | confirmed | low | live | 01-characterization, 974dadd04 and 2e15b068c (placed by the 2026-12-10 restack) |
| 01-characterization:HIST-4 | confirmed | confirmed | confirmed | low | live | 01-characterization (missed by the 2026-12-10 restack's remap; f8a0015bc and 8f9 |
| 01-characterization:HIST-5 | partly | partly | partly | low | live | 01-characterization: c1098e073 adds §4.7 and the P1.40 row without updating the  |
| 01-characterization:HIST-6 | confirmed | confirmed | confirmed | medium | live | 01-characterization: the records c1098e073, 1a51b1c07 and 0b8290989 mark P1.40 t |
| 01-characterization:HIST-7 | confirmed | confirmed | confirmed | low | live | 01-characterization, 0341f5bde (git log -S'P5.D17') |
| 01-characterization:HIST-8 | partly | partly | partly | low | live | 01-characterization: d3491cfde (README not updated); 790c6ec72 (TestPerfProbe.h  |
| 01-characterization:HIST-9 | confirmed | confirmed | confirmed | medium | live | 01-characterization, d3491cfde |
| 01-characterization:INFRA-1 | confirmed | confirmed | confirmed | low | live | master (59e005ad8, per `git log -S`; present at 00-plans:687), missed by 01-char |
| 01-characterization:INFRA-2 | confirmed | confirmed | confirmed | low | live | 01-characterization (d3981002a) |
| 01-characterization:INFRA-3 | confirmed | confirmed | confirmed | low | live | 01-characterization (0341f5bde) |
| 01-characterization:INFRA-4 | confirmed | confirmed | confirmed | low | live | master (`git show master:CLAUDE.md` already says '192 test classes' while 00-pla |
| 01-characterization:PERF-1 | partly | partly | partly | medium | live | 01-characterization (790c6ec72 prepare/showView; d3491cfde run/runFitted and the |
| 01-characterization:PERF-2 | confirmed | confirmed | confirmed | low | live | 01-characterization (790c6ec72; its line 38 already has `TREE="${3:-...}"` and ` |
| 01-characterization:PERF-3 | partly | partly | partly | low | live | 01-characterization (d3491cfde) |
| 01-characterization:PERF-4 | confirmed | confirmed | confirmed | low | live | 01-characterization (d3491cfde for run/runfit/baseline; 790c6ec72 for the missin |
| 01-characterization:PERF-5 | confirmed | confirmed | confirmed | low | live | 01-characterization (c1098e073 unlisted in P1.40; later docs commits unlisted) |
| 01-characterization:PERF-6 | confirmed | confirmed | confirmed | low | live | 01-characterization, c1098e073 (git log -S'fan-out of 2,000' finds only it) |
| 01-characterization:PERF-7 | partly | partly | partly | low | live | 01-characterization, 790c6ec72 (comment, git log -S); the plan's §4.3 sentence c |
| 01-characterization:PERF-8 | partly | partly | partly | low | live | 01-characterization, c1098e073 (creates RENDERING_BASELINE.md with the Plan/Comm |
| 01-characterization:PERF-9 | confirmed | confirmed | confirmed | low | live | 01-characterization, 974dadd04 (the hunk was placed by the 2026-12-10 restack, r |
| 01-characterization:POINTER-1 | confirmed | confirmed | confirmed | medium | live | 01-characterization (e0cf4669f 'test: pin what a pointer reaches and what each g |
| 01-characterization:POINTER-2 | partly | partly | partly | low | live | 01-characterization (e0cf4669f adds testCloneDropThroughSceneEvents; 9bb21c92c a |
| 01-characterization:POINTER-3 | partly | partly | partly | low | live | 01-characterization (f5102c5eb, the P1.12 log entry; `git log -S'(-321, -232)'`  |
| 01-characterization:POINTER-4 | partly | partly | partly | low | live | 01-characterization (6c30770fc) |
| 01-characterization:PROPS-1 | partly | partly | partly | medium | live | master (9b2a0c6d9 'test: port GUI tests from tests-gui branch' added the test; ` |
| 01-characterization:PROPS-2 | partly | partly | partly | low | live | 01-characterization (5cb743366) |
| 01-characterization:PROPS-3 | partly | partly | partly | low | live | 01-characterization (ee4b01fd1 made the text stale; the sentence itself comes fr |
| 01-characterization:PROPS-4 | confirmed | confirmed | confirmed | low | live | 01-characterization (5cb743366, the folded P1.17a fixup) |
| 01-characterization:SCENE-1 | confirmed | confirmed | confirmed | low | live | 01-characterization (69e9cdf65 added the xf= read; the plan text corrected in c2 |
| 01-characterization:SCENE-2 | partly | partly | partly | low | live | 01-characterization (d3981002a 'test: pin the payload master saves for every cir |
| 01-characterization:SCENE-3 | confirmed | confirmed | confirmed | low | live | 01-characterization (a9812ce86 'test: pin the wires' geometry after each kind of |
| 01-characterization:SCENE-4 | refuted | refuted | refuted | low | n/a | 01-characterization (a9812ce86) — not a defect |
| 01-characterization:SCENE-5 | confirmed | confirmed | confirmed | low | live | 01-characterization (9bb21c92c; testPropertyKindsMatchGolden from 44aafd9ce) |
| 01-characterization:SCENE-6 | confirmed | confirmed | confirmed | low | live | 01-characterization (the log entry, last rewritten in 919300571 per `git log -S` |
| 01-characterization:SCENE-7 | confirmed | confirmed | confirmed | low | live | 01-characterization (2b1ac55a6 'docs: record slice 2 of plan 1') |
| 01-characterization:SIM-1 | confirmed | confirmed | confirmed | medium | live | 01-characterization (2e15b068c 'test: pin what master's simulation computes step |
| 01-characterization:SIM-2 | confirmed | confirmed | confirmed | medium | live | 01-characterization (2e15b068c) |
| 01-characterization:SIM-3 | partly | partly | partly | low | live | 01-characterization (0341f5bde, its message and P1.19's note) |
| 01-characterization:SIM-4 | confirmed | confirmed | confirmed | low | live | 01-characterization (0341f5bde, per `git log -S'P5.D17' 00-plans..05-semantics - |
| 01-characterization:SIM-5 | confirmed | confirmed | confirmed | low | live | 01-characterization (2e15b068c) |
| 02-master-fixes:DOCS-1 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (the record commits from 6134e57d8 on, last 0e5188c8b) |
| 02-master-fixes:DOCS-10 | confirmed | confirmed | confirmed | low | live | master (Set Length and Auto Crop push no command); the prose-only record comes f |
| 02-master-fixes:DOCS-11 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (fd756f9ce wrote 'so five harnesses check one'; AU.33's correcti |
| 02-master-fixes:DOCS-12 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (3a252a90c and 035493f8c wrote 'plan 2b's EB.4', 77b993645 added |
| 02-master-fixes:DOCS-13 | refuted | refuted | refuted | low | n/a | n/a (not a defect) |
| 02-master-fixes:DOCS-14 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (the record commits of P2.60, P2.90, P2.91, P2.98) |
| 02-master-fixes:DOCS-15 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (443f0b3a4) |
| 02-master-fixes:DOCS-2 | confirmed | confirmed | confirmed | medium | live | 02-master-fixes (record commits 570ea89db, 9f9472faf, eb3bb8816, 47bc2646f, d12f |
| 02-master-fixes:DOCS-3 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (the 2026-10-28 record commits) |
| 02-master-fixes:DOCS-4 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (bf30264e4, which added only the row) |
| 02-master-fixes:DOCS-5 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (record commits eb3bb8816, 47bc2646f, d12f2cd7c, bf30264e4, e5f5 |
| 02-master-fixes:DOCS-6 | partly | partly | partly | low | live | 02-master-fixes (the records of P2.92-P2.106 did not extend §13) |
| 02-master-fixes:DOCS-7 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (443f0b3a4, plan 2's release notes) |
| 02-master-fixes:DOCS-8 | partly | partly | partly | low | live | 02-master-fixes (443f0b3a4) |
| 02-master-fixes:DOCS-9 | confirmed | confirmed | confirmed | medium | live | 02-master-fixes (f79df06ab's incomplete fix; on master a shrinking fill's lost c |
| 02-master-fixes:EDITOR-1 | confirmed | confirmed | confirmed | medium | live | master (master:ElementEditor.cpp:81 and :479 identical) |
| 02-master-fixes:EDITOR-2 | confirmed | confirmed | confirmed | medium | live | master (master:ElementEditor.cpp:948-967 first-element-only) |
| 02-master-fixes:EDITOR-3 | confirmed | confirmed | confirmed | medium | live | master |
| 02-master-fixes:EDITOR-4 | confirmed | confirmed | confirmed | low | live | master (master:ElementEditor.h:151-160 same initializers) |
| 02-master-fixes:EDITOR-5 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (5b15067c9; master connected textChanged -> apply(), master:Elem |
| 02-master-fixes:EDITOR-6 | confirmed | confirmed | confirmed | low | live | master (master:ElementEditor.cpp:834-838 uppercases every text unconditionally); |
| 02-master-fixes:EDITOR-7 | confirmed | confirmed | confirmed | low | live | master (master:ElementEditor.h:116-122 same comments) |
| 02-master-fixes:ELEMENT-1 | partly | partly | partly | medium | live | master (master:App/Element/ElementAppearance.cpp:316 and :351 already call setTr |
| 02-master-fixes:ELEMENT-2 | confirmed | confirmed | confirmed | low | live | master (master ElementHandler.cpp:255-256, ICHandler.cpp:157-158: qRound(x/8)*8  |
| 02-master-fixes:ELEMENT-3 | confirmed | confirmed | confirmed | medium | fixed-later | master (the throw on any failed picture, removed for top-level restores by 02's  |
| 02-master-fixes:ELEMENT-4 | confirmed | confirmed | confirmed | low | live | master (`git diff master 02-master-fixes -- InputRotary.cpp` is empty) |
| 02-master-fixes:FUZZ-1 | confirmed | confirmed | confirmed | medium | live | master (master FuzzICBlob.cpp:135 already passed QString()); 685a7ee20's 'every  |
| 02-master-fixes:FUZZ-2 | confirmed | confirmed | confirmed | medium | live | master (master FuzzRoundTrip.cpp:142/149 Phase 3 returns 0); 1971e3a02 made the  |
| 02-master-fixes:FUZZ-3 | partly | partly | partly | low | live | 02-master-fixes (coverage-round.sh created by 4c6c84ea5; 4725f0e02 claims a fres |
| 02-master-fixes:FUZZ-4 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (243d4475c; `git log -S'filePath("raw.panda")'` gives only it) |
| 02-master-fixes:FUZZ-5 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (959904a7b introduced writeNamingFile) |
| 02-master-fixes:FUZZ-6 | confirmed | confirmed | confirmed | low | live | master (8fbbd64b8 wrote the comment, already wrong there: master's `path` was al |
| 02-master-fixes:FUZZ-7 | confirmed | confirmed | confirmed | low | live | master (the sentence is in master's header, and master's generators already hand |
| 02-master-fixes:HIST-1 | confirmed | confirmed | confirmed | medium | live | 02-master-fixes (f79df06ab) |
| 02-master-fixes:HIST-2 | confirmed | confirmed | confirmed | medium | live | master (master ElementHandler.cpp:255-256 and ICHandler.cpp:157-158 already did  |
| 02-master-fixes:HIST-3 | confirmed | confirmed | confirmed | low | live | master (master FileHandler.cpp:227 has the same line) |
| 02-master-fixes:HIST-4 | confirmed | confirmed | confirmed | low | live | master (master BeWavedDolphin.cpp:256 has the same m_inputs.at(index.row())) |
| 02-master-fixes:HIST-5 | confirmed | partly | partly | low | live | 02-master-fixes: the bug-ID and history comments come from 58dd5db2d (bugB, `git |
| 02-master-fixes:HIST-6 | refuted | refuted | refuted | low | fixed-later | master. The segment port names were translated once at construction on master: m |
| 02-master-fixes:IC-1 | confirmed | confirmed | confirmed | medium | live | master (master ICRegistry.cpp:313 reloads with loadFile with no invalidate); wid |
| 02-master-fixes:IC-2 | confirmed | confirmed | confirmed | low | live | master (master Scene.cpp:147 is the only watchFile call site) |
| 02-master-fixes:IC-3 | confirmed | confirmed | confirmed | low | live | master (master ICRegistry.cpp:236-248 loads fileBytes against contextDir and reg |
| 02-master-fixes:IC-4 | partly | partly | partly | low | live | 02-master-fixes (869320bc9) |
| 02-master-fixes:MCP-1 | partly | partly | partly | low | live | master (master ElementHandler.cpp:463 already converted with toInt(), default 0) |
| 02-master-fixes:MCP-2 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (ffec3a38f made the server refuse 'Space'; master's handler acce |
| 02-master-fixes:MCP-3 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (06f095ff0 removed ge/le from move_element and instantiate_ic; m |
| 02-master-fixes:MCP-4 | confirmed | confirmed | confirmed | low | live | master (master helpers.py: ListConnectionsCommand imported (33) and in command_m |
| 02-master-fixes:MCP-5 | partly | partly | partly | low | live | master (master:mcp_infrastructure.py:169 same stderr.readline()) |
| 02-master-fixes:MCP-6 | partly | partly | partly | low | live | 02-master-fixes (3f767df9f; master's onStdinReadable processed each line synchro |
| 02-master-fixes:MCP-7 | partly | partly | partly | low | live | 02-master-fixes (bda6ffeb0) |
| 02-master-fixes:SCENE-PLACE-1 | confirmed | confirmed | confirmed | medium | fixed-later | 02-master-fixes (058b227cb, an incomplete fix of master's wheel zoom, which re-c |
| 02-master-fixes:SCENE-PLACE-2 | confirmed | confirmed | confirmed | low | fixed-later | 02-master-fixes (058b227cb; master's centerOn was direction-aware) |
| 02-master-fixes:SCENE-PLACE-3 | partly | partly | partly | low | live | 02-master-fixes (058b227cb) |
| 02-master-fixes:SCENE-PLACE-4 | confirmed | confirmed | confirmed | low | live | master (master ElementHandler.cpp:255-256 `qRound(x / snap) * snap` into int); c |
| 02-master-fixes:SCENE-PLACE-5 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (267a6cc65 restacks the morph's replacement; it re-breaks what 0 |
| 02-master-fixes:SCENE-PLACE-6 | partly | partly | partly | low | superseded | master (master ClipboardManager.cpp:272 `drag->setHotSpot(offset.toPoint())`); f |
| 02-master-fixes:SCENE-PLACE-7 | refuted | refuted | refuted | low | n/a | 02-master-fixes (17c2b40cb), though there is no defect |
| 02-master-fixes:SCENE-UNDO-1 | confirmed | partly | partly | medium | superseded | 02-master-fixes (13e1e6244, recordOperation wrapping QGraphicsScene::mousePressE |
| 02-master-fixes:SCENE-UNDO-2 | partly | partly | partly | medium | live | master (Port::setDefaultStatus set every port's status, master App/Wiring/Port.c |
| 02-master-fixes:SCENE-UNDO-3 | confirmed | confirmed | confirmed | medium | live | master (master ElementHandler.cpp:546 `inputElement->setOn(value)` unrecorded; 1 |
| 02-master-fixes:SCENE-UNDO-4 | confirmed | confirmed | confirmed | medium | live | master (master Scene.cpp:1249-1276, the unconditional trigger loop); 13e1e6244 m |
| 02-master-fixes:SCENE-UNDO-5 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (e0aeea743) |
| 02-master-fixes:SCENE-UNDO-6 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (13e1e6244, after the fold) |
| 02-master-fixes:SCENE-UNDO-7 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (comment from 3e37b3bd4, made stale by b877b691f) |
| 02-master-fixes:SCENE-UNDO-8 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (8fee08df8) |
| 02-master-fixes:SCENE-UNDO-9 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (13e1e6244) |
| 02-master-fixes:SERIAL-1 | partly | partly | partly | low | live | master (master's undo of a trigger edit reloaded an UpdateCommand snapshot throu |
| 02-master-fixes:SERIAL-2 | partly | partly | partly | low | live | master (master TestSerialization.cpp:943 testInvalidElementTypeInStream with the |
| 02-master-fixes:SERIAL-3 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (26d835cad) |
| 02-master-fixes:SERIAL-4 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (f8484d028 made master's comment stale) |
| 02-master-fixes:SIM-CODEGEN-1 | confirmed | confirmed | confirmed | medium | live | 02-master-fixes (fa688722e keeps clocks with a phase on a rebuild; 817815962 mad |
| 02-master-fixes:SIM-CODEGEN-2 | confirmed | confirmed | confirmed | medium | live | master (top-level-only m_txInputPorts already used for unconnected Rx); made wor |
| 02-master-fixes:SIM-CODEGEN-3 | confirmed | confirmed | confirmed | low | live | master (order mismatch for unwired Rx); the false 'same as the simulation' claim |
| 02-master-fixes:SIM-CODEGEN-4 | confirmed | confirmed | confirmed | low | live | master (master:BeWavedDolphin.cpp:256 identical) |
| 02-master-fixes:SIM-CODEGEN-5 | confirmed | confirmed | confirmed | medium | live | master (master:BeWavedDolphin.cpp:642-660 already snapshots after the shrink and |
| 02-master-fixes:SIM-CODEGEN-6 | partly | partly | partly | low | live | 02-master-fixes (581fee96c wrote the line-172 and line-192 comments; master's te |
| 02-master-fixes:SIM-CODEGEN-7 | partly | partly | partly | medium | fixed-later | master (01-characterization:Simulation.cpp:503 and master:Simulation.cpp:497 cal |
| 02a-qt-floor:CI-1 | confirmed | confirmed | confirmed | medium | live | master (BUILD.md never asked for CMake; master's fresh-deps.yml:58 already pre-i |
| 02a-qt-floor:CI-2 | confirmed | confirmed | confirmed | medium | live | 02a-qt-floor (74b20a4f9 added the translation check; master had none) |
| 02a-qt-floor:CI-3 | partly | partly | partly | low | live | master (master's fresh-deps.yml:66 and :107 hard-coded the list); 74b20a4f9 rewr |
| 02a-qt-floor:CI-4 | refuted | refuted | refuted | low | n/a | n/a (not a defect on Ubuntu 26.04) |
| 02a-qt-floor:CI-5 | needs-run | needs-run | needs-run | low | live | 02a-qt-floor (74b20a4f9 added the macOS block's line 40); the Linux line at :26  |
| 02a-qt-floor:CI-6 | confirmed | confirmed | confirmed | low | live | master (master BUILD*.md:72-74 and README*.md:40 carry the same sentence; master |
| 02a-qt-floor:CI-7 | partly | partly | partly | low | live | master (master's Dockerfile:13-14 installed -m qtmultimedia only while master's  |
| 02a-qt-floor:CODE-1 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (4ef5355bd, 2026-10-25, wrote 'Qt 6.7's sink' only, though PLAN_ |
| 02a-qt-floor:CODE-2 | partly | partly | partly | low | live | 02a-qt-floor (74b20a4f9 left the comment; its text comes from d8670cbbd in 02-ma |
| 02a-qt-floor:CODE-3 | confirmed | confirmed | confirmed | low | live | 00-plans (d69d9edc1, 2026-10-21, written before P2.34's 2026-10-25 measurement;  |
| 02a-qt-floor:CODE-4 | partly | partly | partly | low | live | 02a-qt-floor (74b20a4f9 left master's 0x060200, against the floor plan's own rul |
| 02a-qt-floor:COMPLETE-1 | partly | partly | partly | low | live | master, 42d63e355 (set 0x060200 with the 6.2 floor); missed by the floor (00-pla |
| 02a-qt-floor:COMPLETE-2 | partly | partly | partly | low | live | 02-master-fixes, d8670cbbd (fix(io): a save whose write fails is not committed) |
| 02a-qt-floor:COMPLETE-3 | confirmed | confirmed | confirmed | low | live | 02-master-fixes, 4ef5355bd (fix(buzzer): the sink is destroyed before its tone g |
| 02a-qt-floor:COMPLETE-4 | confirmed | confirmed | confirmed | low | live | 00-plans, d69d9edc1 (added the floor's plan with this text) |
| 02a-qt-floor:COMPLETE-5 | partly | partly | partly | medium | live | master (cmake_minimum_required 3.27 and a BUILD.md that names no CMake source bo |
| 02a-qt-floor:COMPLETE-6 | confirmed | partly | partly | low | live | 02a-qt-floor (header last set by 31f5679c7; left stale by 83e3b9899, 4ecce316d,  |
| 02a-qt-floor:COMPLETE-7 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor, c807dc28a |
| 02a-qt-floor:COMPLETE-8 | confirmed | confirmed | confirmed | low | live | master, ec2dbaafd (chore(presets): give release / sentry / macos presets their o |
| 02a-qt-floor:HIST-1 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor, c807dc28a |
| 02a-qt-floor:HIST-2 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor, 15b58a821 (the renumbering that stopped partway) |
| 02a-qt-floor:HIST-3 | partly | partly | partly | low | live | 02a-qt-floor (31f5679c7 last set the header; the restacks after it left it) |
| 02a-qt-floor:HIST-4 | partly | partly | partly | low | n/a | 02a-qt-floor: 83e3b9899 and 4ecce316d (cite objects that do not exist); the 12-1 |
| 02a-qt-floor:HIST-5 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor (74b20a4f9, 'build: raise the Qt floor to 6.8', raised the floor wi |
| 02a-qt-floor:HIST-6 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (4ef5355bd, 'fix(buzzer): the sink is destroyed before its tone  |
| 02a-qt-floor:HIST-7 | partly | partly | partly | low | live | 02a-qt-floor (74b20a4f9) |
| 02a-qt-floor:PLAN-1 | confirmed | confirmed | confirmed | low | live | 00-plans, d69d9edc1 (added the floor's plan with this text); left stale after pl |
| 02a-qt-floor:PLAN-2 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor, c807dc28a (wrote adc9c7258 at ledger :24 and :46) |
| 02a-qt-floor:PLAN-3 | confirmed | partly | partly | low | live | 02a-qt-floor: the header was last set by 31f5679c7 (to 9f9472faf), and the resta |
| 02a-qt-floor:PLAN-4 | partly | partly | partly | low | live | 00-plans, d69d9edc1 (§1.5 :94 and QF.D3 'had no compiler'); 02a-qt-floor, 74b20a |
| 02a-qt-floor:PLAN-5 | confirmed | partly | partly | low | live | 00-plans, d69d9edc1 (the plan's 'written at the release' deferral); the per-plan |
| 02a-qt-floor:PLAN-6 | confirmed | confirmed | confirmed | low | live | 02-master-fixes: 4ef5355bd (the Buzzer.h comment) and d8670cbbd (FileUtils.h and |
| 02a-qt-floor:PLAN-7 | partly | partly | partly | low | live | 02a-qt-floor: the 2026-11-02 restacks (83e3b9899, 4ecce316d, c807dc28a) put P2.1 |
| 02a-qt-floor:PLAN-8 | partly | partly | partly | low | live | 00-plans, d69d9edc1 (rows deleted and QF.8 renumbered on 2026-10-21); 02a-qt-flo |
| 02a-qt-floor:PLAN-9 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor, 74b20a4f9 (added the aqt-macos job; QF.4/QF.5 record no break of i |
| 02a-qt-floor:USERDOCS-1 | confirmed | confirmed | confirmed | medium | live | master (master BUILD.md:57-69 also asks only for Ninja); 74b20a4f9 (02a) rewrote |
| 02a-qt-floor:USERDOCS-2 | confirmed | confirmed | confirmed | low | live | master |
| 02a-qt-floor:USERDOCS-3 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor (74b20a4f9 added the aqt and aqt-macos jobs without updating the ro |
| 02a-qt-floor:USERDOCS-4 | confirmed | confirmed | confirmed | low | live | master (Dockerfile:36 on master); 74b20a4f9 dropped it from BUILD.md only |
| 02a-qt-floor:USERDOCS-5 | partly | partly | partly | low | live | master (the Dockerfile's -m qtmultimedia and unpinned aqtinstall are master's);  |
| 02a-qt-floor:USERDOCS-6 | confirmed | confirmed | confirmed | low | fixed-later | 02a-qt-floor, 74b20a4f9 (wrote the 'workaround for Qt 6.9' sentence). The code c |
| 02a-qt-floor:USERDOCS-7 | partly | partly | partly | low | live | master, 82d012df8 (wrote 'Multimedia and SVG modules'). The contradiction with B |
| 02a-qt-floor:USERDOCS-8 | partly | partly | partly | low | live | 02a-qt-floor, 74b20a4f9 (added the fallback naming Fedora) |
| 02a-qt-floor:USERDOCS-9 | partly | confirmed | partly | low | live | master, 82d012df8 (docs: add comprehensive developer guide) |
| 02a-qt-floor:XPLAN-1 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821 wrote PLAN_02b §1.2/§7); the code without a picture land |
| 02a-qt-floor:XPLAN-2 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821, PLAN_02b §1.3's list left out the plans' 'CI on 6.8 and |
| 02a-qt-floor:XPLAN-3 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor (15b58a821 renumbered the plan to 2c and updated lines 9/12 but not |
| 02a-qt-floor:XPLAN-4 | partly | partly | partly | low | live | 02a-qt-floor (883576040) |
| 02a-qt-floor:XPLAN-5 | confirmed | confirmed | confirmed | low | fixed-later | 02-master-fixes (77b993645 renamed PLAN_03's base to 02b-exception-boundaries an |
| 02a-qt-floor:XPLAN-6 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821 renumbered the exception boundaries to 2c; the rows were |
| 02a-qt-floor:XPLAN-7 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor (15b58a821) |
| 02a-qt-floor:XPLAN-8 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821 wrote the pitfall, 2026-10-28); it conflicts only since  |
| 02a-qt-floor:XPLAN-9 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821) |
| 02b-qt-ceiling:BUILD-1 | partly | partly | partly | medium | live | 02b-qt-ceiling (1295a5fe6; zlib-from-source under emcc from 102a27e60) |
| 02b-qt-ceiling:BUILD-2 | confirmed | confirmed | confirmed | low | live | master (82d012df8 wrote 'with Multimedia and SVG modules' while master's CI alre |
| 02b-qt-ceiling:BUILD-3 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (1295a5fe6 made the claim false; the sentence was written in 02a' |
| 02b-qt-ceiling:BUILD-4 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (QC.D4 text from d2050cf2d; §7's '6.12.1 is taken when it ships'  |
| 02b-qt-ceiling:BUILD-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (102a27e60) |
| 02b-qt-ceiling:BUILD-6 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (71cda4843, `git log -S'Waiting on CI CI'`) |
| 02b-qt-ceiling:COMPLETE-1 | partly | partly | partly | medium | live | master (deploy.yml already built on macos-26 with no deployment target at master |
| 02b-qt-ceiling:COMPLETE-2 | confirmed | confirmed | confirmed | medium | live | 02b-qt-ceiling (1295a5fe6 for emsdk and Qt; 102a27e60 for the EMSCRIPTEN zlib br |
| 02b-qt-ceiling:COMPLETE-3 | partly | partly | partly | low | live | 02b-qt-ceiling (102a27e60 added the hard dependency) |
| 02b-qt-ceiling:COMPLETE-4 | confirmed | confirmed | confirmed | low | live | master (82d012df8; bumped by 1295a5fe6 on 02b, where the fix belongs) |
| 02b-qt-ceiling:COMPLETE-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (71cda4843 for 'Waiting on CI CI'; 2f6eb8df0 for QC.2d's 'Being p |
| 02b-qt-ceiling:COMPLETE-6 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling: 2ef494e2b added QC.5 with an empty Commits cell, citing 69ad716e |
| 02b-qt-ceiling:DRAG-1 | confirmed | confirmed | confirmed | medium | live | 02b-qt-ceiling (d9a8257eb removed `painter.setOpacity(0.0)`) |
| 02b-qt-ceiling:DRAG-2 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (d9a8257eb) |
| 02b-qt-ceiling:DRAG-3 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (d9a8257eb removed setPixmap/setHotSpot from both drags) |
| 02b-qt-ceiling:DRAG-4 | partly | partly | partly | low | live | master (the hide/show loop is in d9a8257eb^ ClipboardManager.cpp:251/269; `git l |
| 02b-qt-ceiling:HIST-1 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (2ef494e2b cited 69ad716ea; the restack records re-mapped it, end |
| 02b-qt-ceiling:HIST-2 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (9f9c8ad11, c0fd7ea75, b060c198a, 3a8d9bc62 and a69fc610b; the fa |
| 02b-qt-ceiling:HIST-3 | partly | partly | partly | low | live | 02b-qt-ceiling (1295a5fe6) |
| 02b-qt-ceiling:HIST-4 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (1295a5fe6, 3d66e2c28) |
| 02b-qt-ceiling:HIST-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (71cda4843 for 'Waiting on CI CI green'; 2f6eb8df0 for '11.5 Prob |
| 02b-qt-ceiling:HIST-6 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor (15b58a821, 'plan the Qt ceiling apart from the floor', which wrote |
| 02b-qt-ceiling:HIST-7 | partly | refuted | disputed | low | n/a | 02b-qt-ceiling (d9a8257eb, 102a27e60), if it counted as a defect |
| 02b-qt-ceiling:LOADER-1 | partly | partly | partly | low | live | 02b-qt-ceiling (102a27e60 replaced qUncompress; the ratio guard itself is master |
| 02b-qt-ceiling:LOADER-2 | partly | partly | partly | low | live | master (cd20a3331's qUncompress already ignored input after Z_STREAM_END; 102a27 |
| 02b-qt-ceiling:LOADER-3 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (102a27e60) |
| 02b-qt-ceiling:PLAN-1 | partly | partly | partly | low | live | 02b-qt-ceiling (7e603aea1 recorded QC.2b blocked; 71cda4843 declared 'the Qt cei |
| 02b-qt-ceiling:PLAN-2 | partly | partly | partly | medium | live | 02b-qt-ceiling (1295a5fe6 moved wasm.yml and deploy.yml to 6.12.0 and Emscripten |
| 02b-qt-ceiling:PLAN-3 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (QC.D4's 'CI goes back to a release' added in d2050cf2d; the §7 ' |
| 02b-qt-ceiling:PLAN-4 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (1295a5fe6 moved build.yml to [6.8.3, 6.12.0] and left the senten |
| 02b-qt-ceiling:PLAN-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (2ef494e2b, then the restack records; 94ddcf7d8 set 59d41bbcd) |
| 02b-qt-ceiling:PLAN-6 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (71cda4843; 2f6eb8df0) |
| 02b-qt-ceiling:PLAN-7 | partly | partly | partly | low | live | 02a-qt-floor (15b58a821 wrote the plan with '(§5)') |
| 02b-qt-ceiling:PLAN-8 | partly | partly | partly | low | live | 02b-qt-ceiling (37f492047, 606abeeff, 9f9c8ad11, c0fd7ea75, 94ddcf7d8) |
| 02b-qt-ceiling:PLAN-9 | partly | confirmed | partly | low | live | 02b-qt-ceiling (1295a5fe6, 3d66e2c28) |
| 02b-qt-ceiling:TESTS-1 | partly | partly | partly | low | live | 02-master-fixes (0b08731c7, P2.59's test; 02b only added the log line in eb128ee |
| 02b-qt-ceiling:TESTS-2 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (8fee08df8, P2.60 with QC.2d's sizing fold; `git show 8fee08df8  |
| 02b-qt-ceiling:TESTS-3 | partly | partly | partly | low | live | 02-master-fixes (0b08731c7; `git log -S'qWaitForWindowExposed(&workspace)) {'` g |
| 02b-qt-ceiling:TESTS-4 | partly | partly | partly | low | live | 02-master-fixes (0b08731c7 wrote the comment; `git log -S'refuses every other pr |
| 02b-qt-ceiling:TESTS-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (eb128ee8d, with its record 3a8d9bc62) |
| 02b-qt-ceiling:TESTS-6 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (8fee08df8 and 0b08731c7 messages, rewritten by the QC.2d/P2.97  |
| 02b-qt-ceiling:TESTS-7 | confirmed | confirmed | confirmed | low | live | 02-master-fixes (README line from 57335b00c; ledger rows P2.78/AU.8/AU.34 and lo |
| 02b-qt-ceiling:VIEW-1 | confirmed | confirmed | confirmed | medium | live | master (37a81f396, 'cache Scene::itemsBoundingRect()'; master's MoveCommand call |
| 02b-qt-ceiling:VIEW-2 | confirmed | confirmed | confirmed | medium | live | 02b-qt-ceiling (f26ea788c: its corner-keeping fix and synchronous tests) |
| 02b-qt-ceiling:VIEW-3 | confirmed | confirmed | confirmed | low | live | master (zoomToFit's scale-then-centerOn order; `git diff 8f59a74aa 02b-qt-ceilin |
| 02b-qt-ceiling:VIEW-4 | partly | partly | partly | low | live | master (the scene is not resized when the view resizes or a tab is shown; the de |
| 02b-qt-ceiling:VIEW-5 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (f26ea788c made the comment stale and did not touch SceneInteract |
| 02b-qt-ceiling:VIEW-6 | confirmed | confirmed | confirmed | low | live | 02b-qt-ceiling (93a8f1d36, 'docs: record QC.4a done', per git log -S) |
| 02c-exception-boundaries:COMMANDS-1 | confirmed | confirmed | confirmed | high | live | master (RegisterBlobCommand::redo -> registerBlob -> makeBlobSelfContained is at |
| 02c-exception-boundaries:COMMANDS-2 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries, c32f50630 (adds CommandUtils::drop and the first-redo  |
| 02c-exception-boundaries:COMMANDS-3 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries, c32f50630 (drops on undo) |
| 02c-exception-boundaries:COMMANDS-4 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, c32f50630 (drops in redo) and ad84b9d72 (push drops re |
| 02c-exception-boundaries:COMMANDS-5 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, cd39f1012 (abandon's Q_ASSERT_X) made reachable by c32 |
| 02c-exception-boundaries:COMMANDS-6 | confirmed | partly | partly | low | live | 02c-exception-boundaries, ad84b9d72 (adds all three tests) |
| 02c-exception-boundaries:COMMANDS-7 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: line 27's 'only reloads nodes' from 1677e9b69, the BUI |
| 02c-exception-boundaries:ELEMENTS-1 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: c32f50630 (UpdateCommand redo drops after the caller m |
| 02c-exception-boundaries:ELEMENTS-2 | confirmed | confirmed | confirmed | low | live | master (Enums.cpp:79 `static_cast<ElementType>(temp)` is on master); 02c-excepti |
| 02c-exception-boundaries:ELEMENTS-3 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: ad84b9d72 (the QScopeGuard include shifted the catches |
| 02c-exception-boundaries:ELEMENTS-4 | confirmed | confirmed | confirmed | low | live | master (the comment is at master ElementHandler.cpp:102 and was already wrong ab |
| 02c-exception-boundaries:ELEMENTS-5 | confirmed | confirmed | confirmed | low | superseded | 02c-exception-boundaries, fd0f37f44 (git blame TestAudioBox.cpp:341-344) |
| 02c-exception-boundaries:ESCAPES-1 | confirmed | confirmed | confirmed | high | live | master (RegisterBlobCommand::redo → registerBlob, and both ICController pushes a |
| 02c-exception-boundaries:ESCAPES-2 | confirmed | confirmed | confirmed | medium | live | master (renameBlob with the per-blob renameBlobReference loop before emit is at  |
| 02c-exception-boundaries:ESCAPES-3 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: f780a8620 (pattern), c32f50630 (Scene::throwCommandFai |
| 02c-exception-boundaries:ESCAPES-4 | confirmed | confirmed | confirmed | medium | live | master (Main.cpp:437-455 at master is identical) |
| 02c-exception-boundaries:HIST-1 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: rows written in f780a8620's ancestors, left stale by t |
| 02c-exception-boundaries:HIST-2 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, b11a69787 and 3628b1815 |
| 02c-exception-boundaries:HIST-3 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, cd39f1012 made them stale (the texts come from master: |
| 02c-exception-boundaries:HIST-4 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, 2cf0ed98a |
| 02c-exception-boundaries:HIST-5 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, e001091ad wrote a79c181a0/27072dba2 (`git log -S`); EB |
| 02c-exception-boundaries:HIST-6 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, 3628b1815 (`git log -S9ae31e413`) |
| 02c-exception-boundaries:HIST-7 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, e001091ad (`git log -Sa3273bf96`) |
| 02c-exception-boundaries:HIST-8 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, 2cf0ed98a (moved the handlers without re-lining), with |
| 02c-exception-boundaries:IC-1 | confirmed | confirmed | confirmed | medium | live | master (copyPandaFile's copy-or-throw, master Serialization.cpp:825-829, and the |
| 02c-exception-boundaries:IC-2 | partly | partly | partly | low | live | 02c-exception-boundaries, 56422bb72 (adds RemoveICFileCommand and the controller |
| 02c-exception-boundaries:IC-3 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, 42a47ad28 |
| 02c-exception-boundaries:IC-4 | partly | partly | partly | low | live | 02c-exception-boundaries, f027faf0f |
| 02c-exception-boundaries:IC-5 | partly | partly | partly | low | live | 02c-exception-boundaries, f027faf0f |
| 02c-exception-boundaries:IC-6 | needs-run | needs-run | needs-run | low | live | 02c-exception-boundaries, 56422bb72 |
| 02c-exception-boundaries:IC-7 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, 2cf0ed98a (git blame TestICDropZone.cpp:100, TestTrash |
| 02c-exception-boundaries:INVENTORY-1 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: f780a8620 (the check's pattern), with the unlisted sit |
| 02c-exception-boundaries:INVENTORY-2 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 1677e9b69 / 824905db5 for the ICController and BUILD r |
| 02c-exception-boundaries:INVENTORY-3 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 4e8efa2df (introduced the '124 `PANDACEPTION`s' text) |
| 02c-exception-boundaries:INVENTORY-4 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries (the inventory, 1677e9b69 line) |
| 02c-exception-boundaries:INVENTORY-5 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: f780a8620 |
| 02c-exception-boundaries:INVENTORY-6 | partly | partly | partly | low | live | 02c-exception-boundaries: f780a8620 |
| 02c-exception-boundaries:PLAN-1 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, e001091ad (wrote a79c181a0, 27072dba2, 2db3ddd6e); c74 |
| 02c-exception-boundaries:PLAN-2 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries, e001091ad |
| 02c-exception-boundaries:PLAN-3 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 3628b1815 last wrote line 11 (d558089a1 -> 9ae31e413); |
| 02c-exception-boundaries:PLAN-4 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: re-lines appended in 3628b1815 (under a baseline-only  |
| 02c-exception-boundaries:PLAN-5 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: 1677e9b69 wrote the inventory without macro sites, and |
| 02c-exception-boundaries:PLAN-6 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 4e8efa2df (EB.1 begun) introduced '124'; the audit 1bd |
| 02c-exception-boundaries:PLAN-7 | confirmed | confirmed | confirmed | low | live | 02a-qt-floor: 15b58a821 (it put the ceiling between the floor and this plan, upd |
| 02c-exception-boundaries:PLAN-8 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 824905db5 (EB.D4), 8e86f171a (EB.D5, EB.D6) and 22e6ae |
| 02c-exception-boundaries:PLAN-9 | partly | partly | partly | low | live | 02-master-fixes: 77b993645 (the plan written on 02-master-fixes with §1's counts |
| 02c-exception-boundaries:UIREPORT-1 | confirmed | confirmed | confirmed | low | live | master for loadPandaFile's close path (master WorkspaceManager.cpp:305-310); 02c |
| 02c-exception-boundaries:UIREPORT-10 | confirmed | confirmed | confirmed | low | live | master (doc already wrong at master Workspace.h:80-83: master save() has the QMe |
| 02c-exception-boundaries:UIREPORT-11 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: 1677e9b69 (EB.1 inventory paths) |
| 02c-exception-boundaries:UIREPORT-2 | confirmed | confirmed | confirmed | medium | live | master (master Workspace.cpp:270 'Save is a no-op' and :828 'Orphaned child tab' |
| 02c-exception-boundaries:UIREPORT-3 | confirmed | confirmed | confirmed | medium | live | master (928ce2ab09, an ancestor of master per `git merge-base --is-ancestor`) |
| 02c-exception-boundaries:UIREPORT-4 | confirmed | confirmed | confirmed | medium | live | master (master WorkspaceManager.cpp:498-501 has the same closeTab-then-loadPanda |
| 02c-exception-boundaries:UIREPORT-5 | confirmed | confirmed | confirmed | medium | live | master (Main.cpp GUI branch identical on master) |
| 02c-exception-boundaries:UIREPORT-6 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: bebdce8a8, bf1882f9a, d698a8220, c5d900fd9, 2ad7347eb  |
| 02c-exception-boundaries:UIREPORT-7 | confirmed | confirmed | confirmed | medium | live | 02c-exception-boundaries: f780a8620 (pattern), c32f50630 / 7a447a30b (sites) |
| 02c-exception-boundaries:UIREPORT-8 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries: c32f50630 (UpdateBlobCommand drop) and ad84b9d72 (push |
| 02c-exception-boundaries:UIREPORT-9 | partly | partly | partly | low | live | master (master SceneDropHandler.cpp:65-67 and :144-146 have the same silent retu |
| 03-element-types:BUILD-1 | confirmed | confirmed | confirmed | medium | live | 03-element-types (b6d0f855a; 8a98e3127 message) |
| 03-element-types:BUILD-2 | confirmed | partly | partly | medium | live | 03-element-types (25901d224, b6d0f855a, cf73bde76, f1933e17d, d3ce33474, … as re |
| 03-element-types:BUILD-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (4b04c3809) |
| 03-element-types:BUILD-4 | confirmed | confirmed | confirmed | low | live | 03-element-types (704104c33) |
| 03-element-types:BUILD-5 | confirmed | confirmed | confirmed | low | live | 03-element-types (704104c33 added it; dead since 67b700ce5) |
| 03-element-types:BUILD-6 | confirmed | confirmed | confirmed | low | live | 03-element-types, 4b66eea00 (refactor(element): the buzzer and the audio box are |
| 03-element-types:DESCRIPTOR-1 | confirmed | confirmed | confirmed | low | fixed-later | 03-element-types (25901d224, restack resolution that re-lined ICRegistry rows to |
| 03-element-types:DESCRIPTOR-2 | confirmed | confirmed | confirmed | low | live | master (8f59a74aa:App/Scene/Commands.cpp:707 already used `elements.constFirst() |
| 03-element-types:DESCRIPTOR-3 | partly | partly | partly | low | fixed-later | 03-element-types (25901d224 removed Port::setToolTip, making ICLoader's 'IC pin  |
| 03-element-types:DESCRIPTOR-4 | confirmed | confirmed | confirmed | low | live | master (8f59a74aa:App/Element/ElementMetadata.cpp:13 has the same 'insertion ord |
| 03-element-types:EDIT-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (500a324a5 introduced `m_lastHolder = elementOf(mouseGrabberIte |
| 03-element-types:EDIT-2 | confirmed | confirmed | confirmed | low | fixed-later | 03-element-types (cf73bde76) |
| 03-element-types:GOLDENS-1 | confirmed | confirmed | confirmed | low | fixed-later | 03-element-types (b6d0f855a) |
| 03-element-types:GOLDENS-2 | confirmed | confirmed | confirmed | low | live | 03-element-types (8a98e3127 message; b6d0f855a message and ledger P3.9a) |
| 03-element-types:GOLDENS-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (3021f6309 harness; 4ec68fc80 made the indicator read the theme |
| 03-element-types:GOLDENS-4 | partly | partly | partly | low | live | 03-element-types (3021f6309, P3.2) |
| 03-element-types:GOLDENS-5 | confirmed | confirmed | confirmed | low | live | master (8f59a74aa:Tests/Fuzz/README.md:21 already says `GraphicElement::loadOldF |
| 03-element-types:HIST-01 | confirmed | confirmed | confirmed | medium | live | 03-element-types (25901d224, b6d0f855a, cf73bde76, f1933e17d, d3ce33474, … as re |
| 03-element-types:HIST-02 | confirmed | confirmed | confirmed | medium | live | 03-element-types (b6d0f855a; 8a98e3127 message) |
| 03-element-types:HIST-03 | partly | partly | partly | low | live | 03-element-types (8fd29d42d for the rasters); master for the unbounded renderer  |
| 03-element-types:HIST-04 | confirmed | confirmed | confirmed | low | live | 03-element-types (3617c558a; unsorted inserts from 3021f6309, cf73bde76, 90eb3a5 |
| 03-element-types:HIST-05 | confirmed | confirmed | confirmed | low | live | 03-element-types (4931c7547) |
| 03-element-types:HIST-06 | confirmed | confirmed | confirmed | low | live | 03-element-types (704104c33 added it; dead since 67b700ce5) |
| 03-element-types:HIST-07 | confirmed | confirmed | confirmed | low | live | 03-element-types (bbd294572 wrote 3d8c16258; 8a94f463a the header base; left sta |
| 03-element-types:HIST-08 | partly | partly | partly | low | live | 03-element-types (53868b2e8 message) |
| 03-element-types:PARAMS-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (40f56dd26, schema serialization) |
| 03-element-types:PARAMS-2 | confirmed | confirmed | confirmed | low | live | 03-element-types (d3ce33474 removed the descriptor's `loaded` member that 40f56d |
| 03-element-types:PARAMS-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (e70eadaf9 added the volume spec's non-finite refusal after 40f |
| 03-element-types:PARAMS-4 | confirmed | confirmed | confirmed | low | live | 03-element-types (1aa21b242 moved the lock to ParamId::Locked; 500a324a5 moved p |
| 03-element-types:PERF-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (a749785bf, which added elementsInIdOrder() reading m_elementsI |
| 03-element-types:PLAIN-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (04ce6db9d removed the hooks and the plan made every type but I |
| 03-element-types:PLAIN-2 | confirmed | confirmed | confirmed | low | live | 03-element-types (04ce6db9d 'the base's parameter accessors go' removed setColor |
| 03-element-types:PLAN-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (b6d0f855a, with the misnamed fix in 8a98e3127) |
| 03-element-types:PLAN-2 | confirmed | confirmed | confirmed | low | live | 03-element-types (3617c558a / ledger 2026-10-31 audit) |
| 03-element-types:PLAN-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (1b2a20d40 wrote the plan-3 release notes) |
| 03-element-types:PLAN-4 | confirmed | confirmed | confirmed | low | live | 03-element-types (1b2a20d40, 2026-11-02, introduced the 'Not yet confirmed by ea |
| 03-element-types:PLAN-5 | confirmed | confirmed | confirmed | low | live | 03-element-types (3d8c16258 written by bbd294572's re-map, header base by 8a94f4 |
| 03-element-types:PLAN-6 | confirmed | confirmed | confirmed | low | live | 03-element-types (3e33e44b0, the P3.23h/P3.23-done record) |
| 03-element-types:PLAN-7 | confirmed | confirmed | confirmed | low | live | 03-element-types (704104c33) |
| 03-element-types:PLAN-8 | confirmed | confirmed | confirmed | low | live | 03-element-types (704104c33 for the P3.23 clause and ownClass; cc91b4676 for 'pl |
| 03-element-types:PLAN-9 | confirmed | partly | partly | low | live | 03-element-types (ledger rows; P3.23's empty Commits from 3e33e44b0) |
| 03-element-types:PRESENT-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (9ca589162, 'a new or failed version of a picture file reaches  |
| 03-element-types:PRESENT-2 | confirmed | confirmed | confirmed | low | live | 03-element-types (8fd29d42d moved picture loading into the append-only ElementPi |
| 03-element-types:PRESENT-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (d3ce33474 added InputLevel::levelSlot after f2243f633 added Le |
| 03-element-types:TESTS-1 | confirmed | confirmed | confirmed | low | live | 03-element-types (04ce6db9d) |
| 03-element-types:TESTS-2 | partly | partly | partly | low | live | 03-element-types (40d34244a/04ce6db9d) for :97, :249 and TestElementProperties.c |
| 03-element-types:TESTS-3 | confirmed | confirmed | confirmed | low | live | 03-element-types (831d97b0d/4b66eea00/04ce6db9d) |
| 03-element-types:TESTS-4 | confirmed | confirmed | confirmed | low | live | 03-element-types (4b66eea00) |
| 03-element-types:TESTS-5 | confirmed | confirmed | confirmed | low | live | 03-element-types (40d34244a/04ce6db9d removed setWirelessMode) |
| 03-element-types:TESTS-6 | confirmed | partly | partly | low | live | 03-element-types (04ce6db9d made the hasDelay() comment that b6d0f855a rewrote s |
| 03-element-types:TESTS-7 | partly | partly | partly | low | live | master (8fbbd64b8 fuzz suite; scope/lines already stale on master and 02c), carr |
| 04-ics-and-format:BUILD-01 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (6d41176f7, 2b1a19761) |
| 04-ics-and-format:BUILD-02 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: Workspace refs (:809, :922, :326) and the TIMER row's :767 we |
| 04-ics-and-format:BUILD-03 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (81636b9ba, which added reloadChangedFileCopies and its call i |
| 04-ics-and-format:BUILD-04 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (81636b9ba, which moved the call from onFileChanged into reloa |
| 04-ics-and-format:EMBED-01 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (52f4cf000) |
| 04-ics-and-format:EMBED-02 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format, 81636b9ba (git log -S reloadChangedFileCopies: only 81636b9ba |
| 04-ics-and-format:EMBED-03 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: 52f4cf000 added the nested copies whose hash goes stale (Work |
| 04-ics-and-format:EMBED-04 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format, a0b27c6b9 (git log -S filesNesting: a0b27c6b9; its onFileChan |
| 04-ics-and-format:EMBED-05 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format, 52f4cf000. At 81636b9ba, fileCopiesOf stored only top-level f |
| 04-ics-and-format:EMBED-06 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 81636b9ba (a missing file opens from the copy). 52f4cf000 ext |
| 04-ics-and-format:EMBED-07 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 81636b9ba (`read.isEmpty() ? QByteArray() : ICLoader::fileHas |
| 04-ics-and-format:EMBED-08 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: 52f4cf000 for the nested-gone case. The preview's cache key i |
| 04-ics-and-format:EMBED-09 | partly | partly | partly | low | live | 04-ics-and-format: the notes sentence is from 9f4c90c46 (git log -S), and the 52 |
| 04-ics-and-format:EMBED-10 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: 81636b9ba diverged from the 00-plans text without updating it |
| 04-ics-and-format:EMBED-11 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: a0b27c6b9 first left the parentheticals stale. At 81636b9ba t |
| 04-ics-and-format:FORMAT-01 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (9f1f197a6) |
| 04-ics-and-format:FORMAT-02 | partly | confirmed | partly | medium | live | 04-ics-and-format (81636b9ba; copyOf's empty-hash fallback is already in 81636b9 |
| 04-ics-and-format:FORMAT-03 | confirmed | confirmed | confirmed | high | live | 04-ics-and-format (a0b27c6b9) |
| 04-ics-and-format:FORMAT-04 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (52f4cf000, which copies nested files and promises they load f |
| 04-ics-and-format:FORMAT-05 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (52f4cf000, which added the separate nested copies on top of 8 |
| 04-ics-and-format:FORMAT-06 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (81636b9ba) |
| 04-ics-and-format:FORMAT-07 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (66abca3c8 message; ledger P4.4 row from 8affd5131) |
| 04-ics-and-format:FORMAT-08 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (P4.12 row from 2b3012c02; outcome line '362 and 48' from 3643 |
| 04-ics-and-format:FORMAT-09 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (9f1f197a6 added the saved pin order without a save-load-save  |
| 04-ics-and-format:FORMAT-10 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (9f4c90c46; `git log -S 'no element reaches it'`) |
| 04-ics-and-format:HIST-1 | partly | partly | partly | low | fixed-later | 04-ics-and-format, 9f1f197a6 |
| 04-ics-and-format:HIST-10 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 6d41176f7 (TestICDefinition) and 2b1a19761 (TestICPreviewCach |
| 04-ics-and-format:HIST-11 | partly | partly | partly | low | live | master (`git grep 'Cluster D' master` gives App/Scene/ICRegistry.cpp:114); 81636 |
| 04-ics-and-format:HIST-2 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 66abca3c8 (message) and 8affd5131 (P4.4 row) |
| 04-ics-and-format:HIST-3 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, df8862f2a (`git log -S'362 of them gaining'`) |
| 04-ics-and-format:HIST-4 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 76c8b225d and 8427d8158 (messages) and 91885c86d (P4.13 row t |
| 04-ics-and-format:HIST-5 | partly | partly | partly | low | live | 04-ics-and-format, 8427d8158 |
| 04-ics-and-format:HIST-6 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f1f197a6 |
| 04-ics-and-format:HIST-7 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 81636b9ba (message); 6d41176f7 and 2b1a19761 (unmentioned led |
| 04-ics-and-format:HIST-8 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 20281208e (:10) and 36433e9da (:207, :261), both as rewritten |
| 04-ics-and-format:HIST-9 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 7bcbf7d60 |
| 04-ics-and-format:PINS-01 | confirmed | confirmed | confirmed | high | live | 04-ics-and-format, 9f1f197a6 (git log -S 'PinOrder::loadedOrder'). 66abca3c8 sti |
| 04-ics-and-format:PINS-02 | confirmed | confirmed | confirmed | medium | live | master for the write (master:App/Element/GraphicElementSerializer.cpp:135 has th |
| 04-ics-and-format:PINS-03 | partly | partly | partly | medium | live | master (master:GraphicElementSerializer.cpp:334/383/562/596 setName on existing  |
| 04-ics-and-format:PINS-04 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f1f197a6 (git log -S m_orderedAt; the other hit, 36433e9da,  |
| 04-ics-and-format:PINS-05 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f1f197a6 (snap on load). The off-grid placement predates it  |
| 04-ics-and-format:PINS-06 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: the 66abca3c8 message, and the P4.4 row added by 8affd5131 (g |
| 04-ics-and-format:PINS-07 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: the P4.12 row's split was written by df8862f2a (git log -S '3 |
| 04-ics-and-format:PINS-08 | confirmed | confirmed | confirmed | low | fixed-later | 04-ics-and-format, 9f1f197a6 (re-lined by 52f4cf000) |
| 04-ics-and-format:PINS-09 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f1f197a6 |
| 04-ics-and-format:PINS-10 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: 9f1f197a6 for the IC.h comment and the unused Element* overlo |
| 04-ics-and-format:PLAN-01 | confirmed | confirmed | confirmed | medium | live | master for the write (master GraphicElementSerializer.cpp:135). On 04-ics-and-fo |
| 04-ics-and-format:PLAN-02 | confirmed | partly | partly | medium | live | master (setName on existing IC ports, master GraphicElementSerializer.cpp:334/38 |
| 04-ics-and-format:PLAN-03 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: df8862f2a for the P4.12 row's 362/48 split, 36433e9da for the |
| 04-ics-and-format:PLAN-04 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: the 66abca3c8 message, and the P4.4 row from 8affd5131 |
| 04-ics-and-format:PLAN-05 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format: the 'four defects' text is from 91885c86d/fe6b2500f, and '5A' |
| 04-ics-and-format:PLAN-06 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f4c90c46 (`git log -S'is defence-in-depth: no element reache |
| 04-ics-and-format:PLAN-07 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, several commits: f986dec5c (CHILD's `:888`; the rethrow moved |
| 04-ics-and-format:PLAN-08 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 36433e9da (the validation record; the 2026-12-10 restack's ha |
| 04-ics-and-format:PLAN-09 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 20281208e (the Branch line, as rewritten; `git log -S` names  |
| 04-ics-and-format:PLAN-10 | partly | partly | partly | low | live | 04-ics-and-format, 81636b9ba (moved the copies into the `fileCopies` metadata en |
| 04-ics-and-format:PLAN-11 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 66abca3c8/9f1f197a6 (the header built from the pins' order; t |
| 04-ics-and-format:PLAN-12 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 3ec335d85 (the P4.8 note; `git log -S'so their wording is rev |
| 04-ics-and-format:PLAN-13 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 7bcbf7d60 (the row text; `git log -S'line 1578 at this commit |
| 04-ics-and-format:PLAN-14 | refuted | refuted | refuted | low | n/a | 04-ics-and-format, ae9d94050 (the rule's wording) |
| 04-ics-and-format:PLAN-15 | partly | partly | partly | low | live | 04-ics-and-format, 20281208e (:10, as rewritten by the restack) and 36433e9da (F |
| 04-ics-and-format:PLAN-16 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 6d41176f7 (shipped kDefaultBudget) and 1fd7fb017 (P4.10's rec |
| 04-ics-and-format:PLAN-17 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format, 9f4c90c46 (release-notes draft) omitting a0b27c6b9's change |
| 04-ics-and-format:RELOAD-1 | confirmed | confirmed | confirmed | high | live | 04-ics-and-format (f986dec5c, which makes only UpdateBlobCommand restore the cap |
| 04-ics-and-format:RELOAD-2 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format for the probe (76c8b225d); the rollback order itself is master |
| 04-ics-and-format:RELOAD-3 | partly | partly | partly | low | live | 04-ics-and-format (ledger text: 3ec335d85 for P4.8 and the P4.1 edge-probe recor |
| 04-ics-and-format:RELOAD-4 | partly | partly | partly | medium | live | 04-ics-and-format (f986dec5c, the captured restore applied to every UpdateBlobCo |
| 04-ics-and-format:RELOAD-5 | confirmed | confirmed | confirmed | low | live | 02c-exception-boundaries (f027faf0f, carried files used only when the file is go |
| 04-ics-and-format:RELOAD-6 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (fe6b2500f wrote the P4.13 sentence; 76c8b225d/8427d8158 messa |
| 04-ics-and-format:SHARED-1 | confirmed | confirmed | confirmed | high | live | 04-ics-and-format (a0b27c6b9, which added filesToReload's nested path and the po |
| 04-ics-and-format:SHARED-2 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (2b1a19761, the preview cache keyed by definition; the nested  |
| 04-ics-and-format:SHARED-3 | confirmed | confirmed | confirmed | medium | live | 04-ics-and-format (a0b27c6b9) |
| 04-ics-and-format:SHARED-4 | confirmed | confirmed | confirmed | low | live | 04-ics-and-format (6d41176f7 TestICDefinition, 2b1a19761 TestICPreviewCache) |
