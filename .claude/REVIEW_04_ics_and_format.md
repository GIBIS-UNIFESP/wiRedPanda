# Review of `04-ics-and-format`: open findings

Findings from `.claude/REVIEW_04_ics_and_format.md` that are still open. Refuted findings and those the review labels fixed on a later branch are removed. The full review is in git history.

No disposition record exists for this review, so the remaining findings are open as far as this file shows. Their "at the tip" labels describe the branch at review time.

## Summary

- 70 of 73 findings are open. Removed: 2 fixed on the stack (PINS-08, HIST-1), 1 refuted (PLAN-14).

## Open findings

### BUILD-03 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:665`, commit `81636b9ba`
- **Quote:** m_scene.icRegistry()->reloadChangedFileCopies(fileCopies, contextDir);
- **Problem:** If an IC file changed on disk since the save and no longer reads (corrupt, emptied, truncated), the whole document now fails to open, even though its copy has already loaded every IC. Plan section 2.6 says a file changed since the save 'comes in as the same undoable reload as during a session'. In a session the same failed reload keeps the instance and the stack and reports the error (testCorruptFileKeepsInstanceAndStack). On open, the reload's rethrow propagates out of WorkSpace::load and the tab is closed.
- **Evidence:** 04-ics-and-format:App/Scene/ICRegistry.cpp reloadChangedFileCopies (lines ~215-237): a file that opens and whose hash differs goes into `reloads`, and each entry gets `reloadFile(file)` with no catch. reloadFile:189-195: `try { reloadTargetsAtomically(...ic->loadFile(filePath)...) } catch (...) { ...; throw; }`. WorkSpace::load (Workspace.cpp:665) calls it unguarded. WorkspaceManager.cpp:302-310: `try { m_currentTab->load(fileName); } catch (...) { m_currentTab->scene()->undoStack()->clear(); closeTab(m_tabIndex); throw; }`. In the session the same throw is caught by onFileChanged's guardedSlot (ICRegistry.cpp:106) and the instance stays (TestICRegistry.cpp:940-969 checks inputSize 2 and an empty stack after writing 'not a circuit at all'). The reopen tests cover only a changed good file (testReopenChangedFileReloadsWithAnUndo, :1394) and a missing file (testReopenMissingFileKeepsTheCopy, :1432). No test covers a changed file that does not read. This is a code reading; a run settles it (see fix).
- **At the tip:** 05-semantics: Workspace.cpp:665 still calls reloadChangedFileCopies; ICRegistry.cpp and WorkspaceManager.cpp are unchanged (git diff 04-ics-and-format 05-semantics on those files is empty).
- **Fix:** Make the open behave like the session: catch the failed reload per file inside reloadChangedFileCopies, so the copy stays in use and the remaining files still reload, then report the failure (as the session's guardedSlot reports it) instead of failing the open. Add a test modelled on testReopenChangedFileReloadsWithAnUndo that writes "not a circuit at all" over the IC file before `reopened.load(savedPath)`. It should check that load does not throw, inputSize is 2 and there is no undo step. Run with `./build/test_wiredpanda TestICRegistry`.
- **Verifier:** Re-read at 04-ics-and-format. Workspace.cpp:665 `m_scene.icRegistry()->reloadChangedFileCopies(fileCopies, contextDir);` has no try. ICRegistry.cpp:214-236 puts every file that opens and whose hash differs from the saved one into `reloads`, then calls `reloadFile(file)` on each with no catch. reloadFile:189-195 is `try { reloadTargetsAtomically(... ic->loadFile(filePath) ...) } catch (...) { ...; throw; }`, and reloadTargetsAtomically:483-491 rethrows. WorkSpace::load(const QString&) (:524-574) has no catch either. So the exception reaches WorkspaceManager::loadPandaFile (WM.cpp:302-310), which clears the stack, closes the tab and rethrows, and the MCP/CLI callers of WorkSpace::load get the throw too. In the session the same reloadFile throw is caught by onFileChanged's guardedSlot (:106). testCorruptFileKeepsInstanceAndStack (TestICRegistry.cpp:940-970) shows the instance stays at 2 inputs with an empty stack. Plan §2.6 says 'a file changed since the save comes in as the same undoable reload as during a session'. Ledger P4.6 tests only the good-changed and missing cases on open. The F-10/F-11 validation rows are about a missing nested file and the session preview, not this case, so nothing in the ledger records it. One nuance: on master a document whose IC file is corrupt also failed to open, because there were no copies. So this is not a regression against master. It is a §2.6 case the branch's copy could have covered and does not. The same applies to an emptied or truncated file, which opens, gets a new hash and fails to parse. A locked file fails file.open() and keeps the copy.
- **Corrected fix:** Catch per file in ICRegistry::reloadChangedFileCopies. On failure, reloadFile has already rolled back and emitted definitionChanged; the copy stays in use and the remaining files still reload. Keep the failure, for example the first exception or a message list. Report it the way the session does (a queued Application::guardedSlot rethrow), or return it so WorkspaceManager::loadPandaFile shows it next to its duplicate-Tx message, and the open does not fail. The new catch needs its own row in .claude/EXCEPTION_INVENTORY.md in the same commit, and the reloadFile/reloadTargetsAtomically rows need re-lining. Add a test modelled on testReopenChangedFileReloadsWithAnUndo that writes "not a circuit at all" (and, separately, an empty file) over the IC file before `reopened.load(savedPath)`. It checks that there is no throw, inputSize()==2, that the IC keeps its file link and that undoStack()->canUndo() is false. Run `./build/test_wiredpanda TestICRegistry`, and break it once by removing the catch to see it fail.

### SHARED-2 (partly; medium; doc; the code is fixed in 93a9865343, plan §2.3 is not)

- **Where:** `App/Element/ICPreviewCache.cpp:58`, commit `2b1a19761`
- **Quote:** if (found->definition.lock() == definition && found->contextDir == contextDir) {
              c.entries.splice(c.entries.begin(), c.entries, found);
              return c.entries.front().pixmap;
- **Problem:** The hover preview is keyed only by (outer definition, directory), but what it draws depends on the nested IC files as they were on disk at the first hover. renderPreview() deserializes the definition's records, and its inner file-backed ICs load their files from disk (they have no file cache, and no fileCopies or carried files are passed).

  When a nested file changes, a0b27c6b9 reloads the outer instance. That reload calls ICDefinition::acquire(outerPath, the same outer bytes), which returns the same live definition. So the old preview is served again: the nested IC is still drawn with its old pins.

  Worse, a preview rendered while a nested file was briefly missing or half-written (an editor writing in steps) is kept as null for as long as any instance holds the definition. It stays null even after the nested file returns and the outer instance reloads.

  The preview also ignores a document's nested copies: an instance built from a copy, or a nested reload that was undone, shows the disk's nested circuit in its preview, not its own.

  The documentation claims otherwise. ICPreviewCache.h:24 says "a reload, which replaces it, leaves its preview behind to go". Plan §2.3 says it "reads no file on hover, cannot race the watcher" and "A reload replaces the definition, so the old preview goes with it". Neither holds for a nested reload, and TestICPreviewCache::testCircuitThatNoLongerBuildsHasANullPreviewKept relies on the hover reading the nested file from disk.
- **Evidence:** Read 04-ics-and-format:
  - ICLoader.cpp:416 `const auto definition = ICDefinition::acquire(path, bytes);` is called before resetInternalState(), while the instance still holds the old definition.
  - ICDefinition.cpp:105-109 returns the live entry for the same path and bytes.
  - ICLoader.cpp:493-530: renderPreview() deserializes with `.contextDir = contextDir, .fallBackOnFailedFiles = true` and no fileCopies, and returns {} on a Pandaception.
  - ICPreviewCache.cpp:58-61 is the cache hit; IC.cpp:369 calls `ICPreviewCache::preview(m_definition, m_previewContextDir)`.
  - TestICPreviewCache.cpp:184-193 loads outer, removes inner.panda, and expects a null preview that is kept.
  The ledger's P4.2a row covers the outer definition's staleness until reload; neither P4.3 nor the validation passes mention the preview after a nested reload.
  Not run. Probe: outer nests leaf(2 inputs); hover; rewrite leaf to 1 input and report it; after the reload, ICPreviewCache::renderCount() is unchanged and the pixmap cacheKey() is the same.
- **At the tip:** ICPreviewCache.{h,cpp}, ICLoader.cpp and ICDefinition.cpp are unchanged in 04-ics-and-format..05-semantics.
- **Fix:** Add the nested state to the preview key. Options:
  - Key by the instance's filesRead() contents, or a hash of them, as well as the definition and directory.
  - Drop the previews of definitions an instance holds when ICRegistry reloads it for a nested file, for example a ICPreviewCache::forget(definition) called from reloadFile().
  - Render the preview through the same carried files the instance read.
  Correct ICPreviewCache.h:24 and plan §2.3 to match.
  Add a TestICPreviewCache probe: a nested change after a hover renders again, and a nested file that returns after a null preview renders.
- **Verifier:** The claim holds as stated.
  - ICPreviewCache::preview (ICPreviewCache.cpp:58-61) keys only on definition.lock() == definition and contextDir.
  - renderPreview (ICLoader.cpp:493-530) deserializes definition.records() with no fileCopies and no carried files. Each inner file-backed IC therefore goes through IC::load -> ICLoader::loadFile -> loadFileDirectly, which reads the disk. So 'it reads no file on hover' (plan §2.3, line 158) is false for nested ICs.
  - On a nested reload, ICRegistry::reloadFile(outer) -> IC::loadFile -> deserializeAndLoad calls ICDefinition::acquire(path, bytes) at ICLoader.cpp:416, before resetInternalState, while ic.m_definition still holds the live definition. For unchanged outer bytes, acquire returns that same live shared_ptr (ICDefinition.cpp:105-108).
  - The cached pixmap, or a kept null from a hover while the nested file was gone, is therefore served after the reload. That contradicts ICPreviewCache.h:23-24 ('a reload, which replaces it, leaves its preview behind') and plan §2.3 line 159 ('A reload replaces the definition, so the old preview goes with it').

  P4.2a's row covers the outer definition being stale until the outer instance reloads, not after it. The validation passes (F-11, F-17, F-18, F-28) do not cover the preview after a nested reload. The relevant files are unchanged at 05-semantics.
- **Corrected fix:** The fix that best matches §2.3's intent is to render the preview from the bytes the instance actually read, not the disk. Pass the instance's filesRead() into renderPreview through ICLoader::withCarriedFiles plus restoreCapturedFiles. Then make those files part of the key, for example a hash of the instance's filesRead, so instances whose nested state differs (one reloaded, one undone) don't share a picture, and a nested reload renders again.

  A lighter fix is ICPreviewCache::forget(definition), called from ICRegistry::reloadFile; that alone still reads the disk on hover. Either way, correct ICPreviewCache.h:24 and plan §2.3. Add probes: a nested change after a hover renders again; a nested file that returns after a null preview, once the outer instance reloads, renders a non-null preview.

### BUILD-02 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:220`, commit `81636b9ba`
- **Quote:** | `App/Scene/ICRegistry.cpp:191` | `ICRegistry::reloadFile()` | A reload that fails: the scene marked for update, `definitionChanged` emitted, rethrown (`:163`) | Stays: rethrows to its `guardedSlot()` (WATCH) |
- **Problem:** Every line reference inside the text of catch rows 220-224 is stale. The checker validates only the first column, so CI passes. Since 81636b9ba the in-row references no longer name the code they describe, and a0b27c6b9..52f4cf000 re-lined only the first column. Row 220's disposition also misses the route this branch added: reloadFile's rethrow now also reaches WorkSpace::load's callers (OPEN-Q, MCP) through reloadChangedFileCopies, not only the WATCH guardedSlot.
- **Evidence:** At the exported tip:
  - ICRegistry.cpp:163 is `m_fileWatcher.addPath(filePath);`. reloadFile's rethrow is :194 (row 220 says :163).
  - :362 is `}`. embedICsByFile's rethrow is :406 (row 221 says :362).
  - :446 is `const QString fileDir = ...`. reloadTargetsAtomically's rethrow is :490, and its callers' catches are :191 and :404 (row 222 says :446, :160, :360).
  - Workspace.cpp:809 is `autosaves.append(m_autosaveFileName);`. The guardedSlot is :837 (row 223 says :809).
  - Workspace.cpp:922 is blank. The rethrow is :953 and save()'s call is :366 (row 224 says :922 and :326).
  At 81636b9ba these refs were already wrong: Workspace.cpp:809 was `return;` with the guardedSlot at :811, and :922 was rollbackElements with the throw at :924. Scripts/check_exception_inventory.py matches only `^\| `([^`]+:\d+)` \|` (ROW regex, line 45), so it cannot see these refs.
- **At the tip:** 05-semantics:.claude/EXCEPTION_INVENTORY.md:220-224 hold the same stale references.
- **Fix:** Re-line the in-row references to the tip's lines (:194, :406, :490 with :191/:404, :837, :953 with :366). Add the OPEN-Q/MCP route through WorkSpace::load -> reloadChangedFileCopies to row 220's disposition and to the WATCH entry-path row (line 36), or to a note.
- **Verifier:** Rows 220-224 of .claude/EXCEPTION_INVENTORY.md at 04-ics-and-format were read against the exported sources. At ICRegistry.cpp, :163 is `m_fileWatcher.addPath(filePath);` (rethrow is :194), :362 is `}` (rethrow :406), :446 is `const QString fileDir = ...` (rethrow :490), and :160/:360 are blank/`}` (the callers' catches are :191/:404). At Workspace.cpp, :809 is `autosaves.append(m_autosaveFileName);` (guardedSlot :837), :922 is blank (rethrow :953) and :326 is `QFileInfo fi(QDir(contextDir), icFile);` (the saveChildICBlob call is :366). The checker's ROW regex reads only the first column, so CI cannot see these. One attribution needs correcting. The ICRegistry in-row refs were still right at 81636b9ba (:160 catch, :163 throw, :360/:362, :444/:446). They went stale at a0b27c6b9, which re-lined only column one (183/390/474), and again at 6d41176f7/52f4cf000. Only the Workspace refs (:809, :922, :326) were already wrong at 81636b9ba (:809 `return;`, :811 guardedSlot, :922 rollbackElements, :924 throw). At 03-element-types all five rows' refs were correct. The reviewer also missed a sixth stale ref of the same kind: the TIMER entry-path row (line 35) says autosaveOnTimer is at `:767`, which is blank at 04; the function is at Workspace.cpp:826. The disposition point holds: reloadFile's rethrow now also reaches WorkSpace::load's callers through reloadChangedFileCopies (see BUILD-03). 05-semantics changes the inventory only in CodeGen/AudioBox rows, so rows 35 and 220-224 are identical there.
- **Corrected fix:** Re-line the in-row refs to the 04 lines: row 220 rethrow :194; row 221 :406; row 222 rethrow :490 with callers :191 (reloadFile), :404 (embedICsByFile) and the extraction (:447); row 223 guardedSlot :837; row 224 rethrow :953, save()'s call :366. Also row 35 (TIMER): autosaveOnTimer :826. Extend row 220's disposition with the open route (WorkSpace::load -> reloadChangedFileCopies -> OPEN-G/OPEN-Q/MCP boundaries). If BUILD-03's fix lands, the route becomes a catch in reloadChangedFileCopies that needs its own row instead. On 05-semantics, re-line again against its own line numbers.

### EMBED-10 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:203`, commit `81636b9ba`
- **Quote:** The document keeps a copy of each file-backed IC's definition, with a hash of the file as last read, in the store
- **Problem:** Plan §2.6 (lines 203-204, "in the store embedded ICs use") and decision P4.D2 (lines 292-293) still say the copies go into the embedded-IC (blob) store. The code writes them under a separate `fileCopies` metadata entry (Serialization.cpp:851-860, Workspace.cpp:495), and a test requires that they stay out of the blob registry (testFileCopyIsSavedInItsOwnEntry).

  The ledger's P4.6 row records the change as "not the blob registry (B3)". No row or finding with the ID B3 exists in the ledger or the plan.
- **Evidence:** `grep -n "B3"` over the ledger and plan at 04-ics-and-format: only ledger line 26 cites "(B3)". The plan's §2.6 and P4.D2 text is unchanged at 05-semantics (`git show 05-semantics:.claude/PLAN_04_ics_and_format.md | sed -n 200,206p`).
- **At the tip:** The plan is unchanged at 05-semantics.
- **Fix:** Update §2.6 and P4.D2 to name the `fileCopies` entry and why it is separate (an earlier release lists no embedded IC for it). Replace "(B3)" with the ID of the row or finding that made the decision, or remove it.
- **Verifier:** `git show 04-ics-and-format:.claude/PLAN_04_ics_and_format.md`: §2.6 ("in the store embedded ICs use", lines 203-204) and P4.D2 ("in the store embedded ICs use") still place the copies in the embedded-IC store. The code writes them to a separate `fileCopies` metadata entry (Workspace.cpp:492-495, Serialization.cpp:842-858), and the ledger's P4.6 row says so.

  `git grep -n "\bB3\b" 04-ics-and-format -- .claude/` finds only the ledger's line 26; no row, finding or decision is named B3. The ledger's validation summary (line 267) credits the decision to F-30 ("the copies sit in their own metadata entry, not the blob registry"), though F-30 has no row in that validation table either. The same "(B3)" text and plan text are present at 05-semantics.
- **Corrected fix:** Update §2.6 and P4.D2 to name the `fileCopies` metadata entry and why it is separate (an earlier release lists no embedded IC for it), and replace "(B3)" with F-30, the validation finding the ledger's summary credits.

### EMBED-11 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:220`, commit `52f4cf000`
- **Quote:** | `App/Scene/ICRegistry.cpp:191` | `ICRegistry::reloadFile()` | A reload that fails: the scene marked for update, `definitionChanged` emitted, rethrown (`:163`) | Stays: rethrows to its `guardedSlot()` (WATCH) |
- **Problem:** The catch rows for ICRegistry.cpp have stale line references in their text. The first column, which the checker reads, is current.
  - Row 220 says rethrown at `:163`; the rethrow is at `:194`.
  - Row 221 says `:362`; it is at `:406`.
  - Row 222 says `:446`, with callers `:160` and `:360`; the lines are `:490`, `:190` and `:403`.

  81636b9ba had them right. a0b27c6b9 and 52f4cf000 re-lined only the first column.

  Row 220 also says the rethrow goes only to its guardedSlot() (WATCH). Since 81636b9ba it also leaves WorkSpace::load through reloadChangedFileCopies (Workspace.cpp:665), which the open paths reach (see EMBED-02).
- **Evidence:** `git show <c>:.claude/EXCEPTION_INVENTORY.md` rows 220-222 with `grep -n "        throw;$"` on ICRegistry.cpp:
  - At 81636b9ba: rethrown (`:163`), with the throw at 163; (`:362`) at 362; (`:446`) at 446.
  - At 52f4cf000 and 04-ics-and-format: still (`:163`)/(`:362`)/(`:446`), but the throws are at 194, 406 and 490.
  The rows are the same at 05-semantics. `Scripts/check_exception_inventory.py` checks only the site column, so CI passes.
- **At the tip:** Rows 220-222 are unchanged at 05-semantics (the inventory diff there touches other files only).
- **Fix:** Re-line the parenthetical references in rows 220-222 (`:194`, `:406`, `:490`, callers `:190`, `:403`). Add the open path (WorkSpace::load via reloadChangedFileCopies) to row 220's disposition, or change the code as in EMBED-02 and record the new catch.
- **Verifier:** At 04-ics-and-format, the throw;/catch lines of ICRegistry.cpp are: catch :191 / rethrow :194, catch :404 / rethrow :406, catch :488 / rethrow :490. The inventory's rows 220-222 still say rethrown (`:163`), (`:362`) and (`:446`), with callers `:160` and `:360`. At 81636b9ba those were exactly the rethrow and catch lines (163/362/446, catches 160/360). So the parenthetical references went stale in the later commits, while the site column and rows 143-147 were re-lined. The checker reads only the site column, so CI passes.

  The caller references in row 222 are partly mis-corrected by the reviewer. At 81636b9ba `:160` and `:360` were the callers' catch lines, so today's equivalents are `:191` and `:404`. The calls themselves are at `:190` and `:396`. The reviewer's `:403` matches neither.

  Row 220's disposition ("rethrows to its guardedSlot() (WATCH)") omits the unguarded open path through reloadChangedFileCopies → WorkSpace::load (Workspace.cpp:665), which EMBED-02 confirms. The rows are identical at 05-semantics.
- **Corrected fix:** Re-line row 220 to rethrown (`:194`), row 221 to (`:406`), and row 222 to (`:490`) with callers `:191` and `:404` (their catches, as the rows cited originally) and the extraction. Then either add the open path (reloadChangedFileCopies via WorkSpace::load) to row 220's disposition, or fix EMBED-02 and add a row for the new catch.

### HIST-7 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:125`, commit `81636b9ba`
- **Quote:** fix(ic): a document keeps a copy of each file-backed IC's definition, with the hash of its file

  On open, the copy stands for the file while the file is unchanged or gone; a file changed since the save loads over it as a reload, so the undo of that reload returns to the copy. The goldens of documents holding file-backed ICs gain the copies.
- **Problem:** 81636b9ba's message omits most of its diff:
  - The new `fileCopies` metadata entry, a format extension (Serialization.cpp:858 `metadata["fileCopies"] = copyBytes;`).
  - The move of the reload body out of ICRegistry::onFileChanged into a new ICRegistry::reloadFile.
  - The rewrite of TestDanglingPointer::bug7 to check reloadFile instead of onFileChanged.
  - The removal of the two reopen QEXPECT_FAIL marks (D6).
  Separately, code commits 6d41176f7 and 2b1a19761 edit the ledger, setting their own rows P4.2 and P4.3 to `done` with mutation notes, without saying so. The record commits eb82a9827 and 256c90078 that follow are titled as if they did that.
- **Evidence:** `git show 81636b9ba -- Tests/Unit/Simulation/TestDanglingPointer.cpp` shows `+QVERIFY2(onChanged.contains("reloadFile(")`. `git show 81636b9ba -- App/Scene/ICRegistry.cpp` shows `+void ICRegistry::reloadFile(const QString &filePath)`. The 81636b9ba Tests diff removes two `QEXPECT_FAIL("", "a reopened document brings the file's new definition back", Continue);`. `git show 6d41176f7 -- .claude/LEDGER_04_ics_and_format.md` shows `-| P4.2 | ... | todo |` and `+| P4.2 | ... | done |`; 2b1a19761 does the same for P4.3.
- **At the tip:** The commit history is unchanged at 05-semantics.
- **Fix:** Name the `fileCopies` entry, the reloadFile extraction, the TestDanglingPointer change and the removed marks in 81636b9ba's message. Move the P4.2 and P4.3 row edits from the code commits into their record commits, or name them in the code commits' messages.
- **Verifier:** 81636b9ba's message is three sentences. Its diff adds the `fileCopies` metadata entry (Serialization.cpp: `if (metadata.contains("fileCopies"))` and `metadata["fileCopies"] = copyBytes;`). It extracts `void ICRegistry::reloadFile(const QString &filePath)` and adds `reloadChangedFileCopies`. It rewrites TestDanglingPointer to check `onChanged.contains("reloadFile(")`, a hunk moved here by F-03. It removes two `QEXPECT_FAIL("", "a reopened document brings the file's new definition back", Continue);`. The message names none of these. Separately, 6d41176f7 and 2b1a19761 each change the ledger (P4.2 and P4.3 `todo`->`done`, with mutation notes); their messages do not say so, and their record commits eb82a9827 and 256c90078 only add the hash. The ledger records the F-03 hunk move but not the message gap.

### PLAN-07 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:220`
- **Quote:** | `App/Scene/ICRegistry.cpp:191` | `ICRegistry::reloadFile()` | A reload that fails: the scene marked for update, `definitionChanged` emitted, rethrown (`:163`)
- **Problem:** Plan 4 re-lined the catch rows, but their notes now point at the wrong lines. At 03-element-types the notes were right (":337", ":421", ":888"); plan 4 introduced the stale values. Stale notes at 04:
  - ICRegistry.cpp:191 says rethrown at :163; the rethrow is at :194.
  - :404 says :362; it is :406.
  - :488 says :446 and callers :160/:360; the rethrow is :490 and the callers :190/:396.
  - Workspace.cpp:831 says guardedSlot :809; it is :837.
  - Workspace.cpp:950 says :922; it is :953.
  The checker reads only the first column, so CI passes, and the ledger claims the inventory was corrected ("re-lined 29 rows and five notes' line references").
- **Evidence:** `git show 04-ics-and-format:App/Scene/ICRegistry.cpp | grep -n 'throw;'` gives 194, 406, 490. Workspace.cpp `throw;` is at 953 and guardedSlot at 837. reloadTargetsAtomically is called at ICRegistry.cpp:190, :396 and :447. `git log 03-element-types..04-ics-and-format -S'rethrown (`:163`)' -- .claude/EXCEPTION_INVENTORY.md` gives 81636b9ba. At 03-element-types the rows read "rethrown (`:337`)", "(`:421`)", "(`:888`)".
- **At the tip:** 05-semantics:.claude/EXCEPTION_INVENTORY.md:220-224 hold the same notes, and the rethrows are still at 194/406/490/953.
- **Fix:** Re-line the notes' line references in the owning commits (81636b9ba, 52f4cf000).
- **Verifier:** The rethrows at 04 are ICRegistry.cpp:194, :406 and :490. The reloadTargetsAtomically callers are :190, :396 and :447. Workspace.cpp has guardedSlot at :837, the rethrow at :953, and `m_parentWorkspace->saveChildICBlob` at :366. Inventory rows 220-224 still say :163, :362, :446 (callers :160/:360), :809, :922, and also ":326" in row 224, which the reviewer missed. At 03-element-types every note matched its source (:155/:337/:421, :778, :888, :325). `git log -S'rethrown (`:163`)'` names 81636b9ba. The reviewer missed other references plan 4 left stale. Row 35 (TIMER) cites `Workspace.cpp:80` and autosaveOnTimer `:767`, which are now :121 and :826. Row 41 (CHILD) cites saveChildICBlob `:849`, rethrow `:888` and the save call `:325`, which are now :911, :953 and :366. The checker reads only the first column, so CI passes. These lines are unchanged at 05-semantics.
- **Corrected fix:** Re-line every in-note line reference to ICRegistry.cpp and Workspace.cpp: rows 35, 41 and 220-224, not only the five catch rows. Fold each correction into the commit that last moved the line. Consider having check_exception_inventory.py verify backticked `:N` references in the same file's notes.

### PLAN-11 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:179`
- **Quote:** - The file header's pin names follow the same rule, in the order the file holds the elements, not the topological
- **Problem:** Plan §2.4 and P4.D3 ("for the pins and the file header, in file order") say the header lists pins in the file's element order, and that "Its test makes such a scene by an undo". What landed puts the header in the pins' order, from positions and later the saved inputOrder/outputOrder. The ledger notes this in passing ("The header order is the pins' order") but neither the plan nor the decision is revised. No test makes the scene by an undo.
- **Evidence:** LEDGER_04:24 "The header order is the pins' order, which `buildPortMetadata` already took from the positions." Of the tests that read inputLabels/outputLabels (TestIC.cpp, TestDolphinModelBuilder.cpp, Fuzz/panda.dict), none calls undo(), per a grep -c 'undo()' of each file at 04-ics-and-format.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Revise §2.4 and P4.D3 to the pins' (saved) order with its basis, or add the undo-made test and the file-order header.
- **Verifier:** PLAN_04:179-181 (§2.4) and P4.D3 say the header lists pins "in the order the file holds the elements", and that "Its test makes such a scene by an undo". At 04, Workspace.cpp:482-487 builds inputLabels/outputLabels from `IC::buildPortMetadata(inputs, outputs)`, which follows the pins' order (PinOrder, positions or the saved inputOrder/outputOrder). The ledger notes this only in passing (:24, "The header order is the pins' order"), and neither §2.4 nor P4.D3 was revised. Every test that reads inputLabels/outputLabels/inputOrder/outputOrder (TestIC.cpp, TestDolphinModelBuilder.cpp, Fuzz/panda.dict) has zero undo calls, and no test mentions co-located or stacking order.
- **Corrected fix:** Revise §2.4 and P4.D3 to the pins' saved order (the header names the pins as the loaded IC orders them), with the basis that header and pins can no longer disagree. Alternatively, add the undo-built co-located-inputs test the plan names, run against the pins' order.

### PLAN-16 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:113`
- **Quote:** The budget is measured, the largest bundled ICs' parse against their memory (P4.10); should re-parsing on a reopen prove cheap, released definitions are not kept at all.
- **Problem:** The plan hands the cache budget's measurement, and the choice between keeping released definitions or not, to P4.10. P4.10's row measures only the bytes key's cost. ICDefinition ships kDefaultBudget = 32 MiB with no recorded measurement of parse cost against memory, and no decision on the "not kept at all" alternative. P4.2's row only checks that the bundled examples' charge stays under 32 MiB.
- **Evidence:** 04-ics-and-format:App/Element/ICDefinition.cpp:19-20 `constexpr qsizetype kDefaultBudget = 32 * 1024 * 1024;`. LEDGER_04:31 (P4.10) covers callgrind of acquire and the file reads only. LEDGER_04:21 "the 32 MiB budget is not reached by them".
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Add a row (P4.10a) for the budget measurement and the keep-or-not choice, or revise §2.2 to state how 32 MiB was chosen.
- **Verifier:** PLAN_04:113-115 (§2.2) says "The budget is measured, the largest bundled ICs' parse against their memory (P4.10); should re-parsing on a reopen prove cheap, released definitions are not kept at all." But §5 and the ledger's P4.10 (:31) define and measure only the cost of the bytes key. ICDefinition.cpp:19 ships `constexpr qsizetype kDefaultBudget = 32 * 1024 * 1024;`. P4.2's row (:21) measures the memory side (charge against heap growth with mallinfo2; the 21 examples are charged 16.7 KB, so 32 MiB is not reached). Nothing records the parse cost of a reopen against that memory, how 32 MiB was chosen, or the keep-or-not-at-all choice. (A small understatement in the finding: P4.2 does measure the memory side, not only the budget check.)
- **Corrected fix:** Add a row (P4.10a) that measures the re-parse cost of the largest bundled ICs on a reopen against their charge, and records the keep-or-drop decision and the basis for 32 MiB. Alternatively, revise §2.2 to state the budget's actual basis.

### PLAN-10 (partly; medium; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:203`
- **Quote:** The document keeps a copy of each file-backed IC's definition, with a hash of the file as last read, in the store embedded ICs use, and the IC keeps its link to its file (P4.D2).
- **Problem:** Plan §2.6 and decision P4.D2 (PLAN_04:292-293) still put the copies "in the store embedded ICs use" (the blob registry). What landed is a separate `fileCopies` metadata entry, which also holds the files the ICs nest (P4.6a, growing 70 goldens by 763,148 bytes). The plan and decision were not revised. No decision records the change of store or the nested copies, or their basis (a user ruling or a measurement). The ledger justifies the store with "(B3)" and the outcome with "F-30", and neither is defined anywhere in .claude/.
- **Evidence:** 04-ics-and-format:DEVELOPER_GUIDE.md:1022 "keeps a copy of each file's definition under the `fileCopies` metadata entry". LEDGER_04:26 "The copies sit in their own metadata entry, `fileCopies`, not the blob registry (B3)". `git grep -n '\bB3\b\|F-30' 04-ics-and-format -- .claude` gives only LEDGER_04:26 and :267. `git diff 03-element-types 04-ics-and-format -- .claude/PLAN_04_ics_and_format.md` changes only line 250.
- **At the tip:** PLAN_04 unchanged at 05-semantics.
- **Fix:** Revise §2.6 and P4.D2 (or add P4.D6) to state the `fileCopies` entry and the nested copies, with their basis. Define or replace B3 and F-30.
- **Verifier:** Confirmed: PLAN_04:202-203 (§2.6) and P4.D2 (:292-293) still put the copies "in the store embedded ICs use". The code, DEVELOPER_GUIDE.md and P4.6's row use a separate `fileCopies` metadata entry, and the only change to PLAN_04 across the branch is §2.9 (line 250). "B3" appears only at LEDGER_04:26. "F-30" appears only in the outcome list (:267) and has no row in the findings table, which jumps from F-29 to C-01. Overstated: the nested copies do have a recorded basis. P4.6a cites "§2.6, F-10", and F-10's row (:200) argues that §2.6's "each file-backed IC's definition" covers them, with probes. The unrecorded part is the change of store and its reason ("an earlier release lists no embedded IC for them", checked on 5.2.2), not the nested copies.
- **Corrected fix:** Revise §2.6 and P4.D2 to name the `fileCopies` metadata entry and the nested files' copies. Give the store's basis: an older release then sees no embedded IC, checked on 5.2.2. Replace "(B3)" and "F-30" with references that resolve, or add an F-30 row.

### RELOAD-3 (partly; medium; test; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestICRegistry.cpp:231`
- **Quote:** QCOMPARE(ic->inputSize(), 2);
      QCOMPARE(source->outputPort(0)->connections().size(), 1);
- **Problem:** The reload-undo probes check only `inputSize()`/`outputSize()` and the wire. Element::loadState rebuilds an IC's ports from the snapshot's port list (addPort with no max guard; surplus removed only down to the locked minimum), even when IC::loadState skips the definition. On 03-element-types, before f986dec5c, a shrinking reload's undo therefore skipped the body (`fileUnchanged`: m_filesRead v2 == disk v2) but re-added the port. The IC came back with v1's two ports around v2's one-input circuit, and testReloadUndoRestoresTheInputAndItsWire's in-session checks, testTwoInstancesOfOneFileUndoRestoreBoth and testOutputWireCutAndRestoredByUndo all pass on that wrong state. The growing case failed only because surplus ports cannot drop below the locked minimum, which matches exactly what P4.1 observed. So P4.8's conclusion, "Plan 2 fixed the shrinking case and the two-instance case", is wrong: §1.2's "restores nothing" held for the definition. These probes also cannot fail if f986dec5c's App change is reverted (only the reopen half of the first one would). P4.8 also says §1.2's wording "is revised in P4.5", but plan §1.2 at 04 still reads "Undoing an IC's reload after its file changed restores nothing."
- **Evidence:** Read at 03-element-types:
  - App/Element/IC.cpp:197-200 `const bool fileUnchanged = ...` / `if (!fileUnchanged) {`.
  - ElementSerializer.cpp:478 `element.m_ports.addPort(name, false);`.
  - ElementSerializer.cpp removeSurplusInputs: `while ((element.inputSize() > ...) && (inputSize_ >= ...minInputSize()))`, where ICLoader.cpp:661-662 locks min == max.
  - Ledger line 20 (P4.1): "the tip passes the two instances and the shrinking undo, and fails the growing undo".
  - Ledger line 29 (P4.8): "Plan 2 fixed the shrinking case and the two-instance case ... their wording is revised in P4.5".
  - .claude/PLAN_04_ics_and_format.md:48 at 04 is unrevised.
  Run that settles it: at 04 with f986dec5c's App hunks reverted, run `./build/test_wiredpanda TestICRegistry testTwoInstancesOfOneFileUndoRestoreBoth testOutputWireCutAndRestoredByUndo testReloadUndoRedoRoundTrip`. Predicted: they pass.
- **At the tip:** TestICRegistry.cpp and the plan-4 ledger are unchanged in 04-ics-and-format..05-semantics.
- **Fix:** Make the reload-undo probes check the definition, not just the ports: for example `QCOMPARE(ic->definitionFileBytes(), v1Bytes)`, or drive the input the reload removed and read the matching output through the simulation. Correct P4.1/P4.8: the shrinking and two-instance undo restored only the port count before P4.5. Either revise §1.2 as P4.8 says or drop that sentence.
- **Verifier:** The doc half is real. At 03-element-types, IC.cpp:195-200 skips the load when m_filesRead equals the cached disk bytes, and there is no carried-bytes comparison. ICLoader::fileBytes (03:191-210) reads the disk or cache first. Element::loadState re-adds ports (ElementSerializer.cpp:478) and trims surplus only down to the locked minimum (:796). So at 03 a shrinking or two-instance reload's undo restored the port count and the wire around v2's body, and a growing undo failed only because the surplus port cannot go below min. P4.8's 'Plan 2 fixed the shrinking case and the two-instance case' is therefore wrong. P4.8 also says §1.2 is 'revised in P4.5', but `git log 03-element-types..04-ics-and-format -- .claude/PLAN_04_ics_and_format.md` shows only 9f1f197a6, which touches §2.9. §1.2 (plan line 49) still reads 'restores nothing'. The test half is overstated at 04. The claim that the probes cannot fail with f986dec5c's App hunks reverted held only at f986dec5c itself. a0b27c6b9 later added `carriedUnchanged` to IC.cpp (`git log -S carriedUnchanged`). At 04, with f986's ICLoader/Commands hunks reverted, the snapshot's carried {path:v1} differs from m_filesRead {path:v2}, so loadFile reads v2 from disk, the port count drops to 1 and the probes fail. At 04 a body skip implies the snapshot's bytes equal the IC's, so the port-only checks are weaker than ideal but not blind. The quoted lines are at TestICRegistry.cpp:228-229, not 231.
- **Corrected fix:** Correct P4.1 and P4.8: at 03 the shrinking and two-instance undo restored only the port count and the wire; the definition stayed v2 until P4.5. Revise or drop plan §1.2's sentence, as P4.8 promised. Optionally strengthen the reload-undo probes with a definition check, such as comparing ic->definitionFileBytes() with v1's bytes. Do not claim they are blind to a revert of f986dec5c at 04.

### RELOAD-4 (partly; medium; bug; at the tip: live)

- **Where:** `App/Element/ICLoader.cpp:129`
- **Quote:** if (!onDisk || s_icRestoreCaptured) {
- **Problem:** f986dec5c makes every UpdateBlobCommand restore use the snapshot's files, not just a reload's. That includes the undo of an embed and the redo of an extract. While an IC is embedded, a change to its former file pushes no reload, because findICsByFile skips embedded ICs. ICRegistry::reloadFile invalidates the cache and returns. Undoing the embed then makes the IC file-backed again with the file's old bytes, while the disk holds newer bytes and no reload is pending; before this commit, that undo read the file. The next save writes the copy with the hash of what the registry now reads from disk (Workspace.cpp copyOf → cachedFileBytes). On reopen the file matches the hash, so the copy is kept and the file's change is never offered as a reload. The document holds a definition its file never had in the user's view, and a hash that says the file is unchanged. The extract case is the same: extract, undo, edit the extracted file, redo.
- **Evidence:** Read at 04-ics-and-format:
  - ICLoader.cpp:126-141: under restoreCapturedFiles the carried bytes win even when the file is on disk.
  - Commands.cpp:1775/1797 apply this to every UpdateBlobCommand, which embedICsByFile (ICRegistry.cpp:409), extractToFile (:451) and saveChildICBlob (Workspace.cpp) also create.
  - ICRegistry.cpp:156-176 `reloadFile`: `invalidate(filePath)`, then `if (targets.isEmpty()) { emit definitionChanged(filePath); return; }`.
  - ICRegistry.cpp:58-71 `findICsByFile` compares `ic->file()`, which is cleared for an embedded IC (ICLoader::loadFromBlob `ic.m_file.clear()`).
  - Workspace.cpp:55-57 `copyOf`: hash of `scene.icRegistry()->cachedFileBytes(file)`.
  - ICRegistry.cpp:271-279 `reloadChangedFileCopies` skips a file whose hash matches.
  Run that settles it (new probe): addFileIC(v1); embedICsByFile; rewriteLater(path, v2); reportChanged; undo; QCOMPARE(ic->inputSize(), v2Inputs) (predicted: v1's); save; reopen; QCOMPARE(reopened undo count, 1) (predicted: 0).
- **At the tip:** ICLoader.cpp, Commands.cpp, ICRegistry.cpp and Workspace.cpp are unchanged in 04-ics-and-format..05-semantics.
- **Fix:** Limit the captured-file restore to a reload's own command (a flag on the UpdateBlobCommand that ICRegistry::reloadFile creates). Otherwise, when a restore makes an IC file-backed with bytes that differ from the file, queue the same undoable reload that onFileChanged would push, or save that copy with the hash of the bytes it holds, so a reopen offers the file's change.
- **Verifier:** The embed case holds by reading. A file-backed IC is watched when added (Scene.cpp:165-169), and embedding does not unwatch it. ICLoader::loadFromBlob clears m_file (ICLoader.cpp:537), so findICsByFile (ICRegistry.cpp:80-91) skips the embedded IC. A file change then goes onFileChanged → reloadFile, which invalidates the cache and returns with no targets (:156-180). The embed's undo runs under restoreCapturedFiles and loads the carried v1 (ICLoader.cpp:129-141) and never touches the cache. On save, copyOf (Workspace.cpp:54-57) calls cachedFileBytes, which re-reads disk v2 and stores hash(v2) next to copy v1. On reopen, reloadChangedFileCopies (ICRegistry.cpp:223-226) skips the file because the hash matches, so the change is never offered. Before f986dec5c the undo read disk v2. The extract case does not hold. Extraction converts the ICs in place, with no addItem, so the extracted file is never watched (watchFile is called only at Scene.cpp:166/168 and ICRegistry.cpp:116/204). Its bytes stay in the registry cache from the extract's loadFile, so pre-f986 redo also loaded the cached old bytes. copyOf then hashes those cached old bytes, and a reopen does offer the edited file as a reload. The ledger does not record the embed case.
- **Corrected fix:** Do not limit the captured restore to the reload's command alone. That brings back a silent disk read whose port changes happen inside another command's undo. Instead, make the copy's hash honest about what the document was shown: ICRegistry keeps, per file, the bytes it last loaded into an instance or presented as a reload. An invalidate with no targets, such as a change while every instance is embedded, does not update them, and copyOf hashes those bytes rather than a fresh read. The reopen then offers the change. Alternatively, when a restore makes an IC file-backed again with bytes that differ from the file, queue the undoable reload onFileChanged would push. Probe: addFileIC(v1), embed, rewrite to v2, report, undo the embed, save, reopen, and expect one undoable reload.

