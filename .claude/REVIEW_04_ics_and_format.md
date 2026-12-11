# Review of `04-ics-and-format`

A workflow review (run `wf_d0747c8f-7d6`): one reviewer per area, each finding then checked by an adversarial verifier that tried to refute it. Read-only and static: no builds or test runs. "At the tip" is the finding's state at `05-semantics`.

## Summary

- Findings: 73; confirmed 62, partly 10, needs a run 0, refuted 1, not verified 0.
- Of the confirmed, partly and needs-run findings, at the tip: fixed-later 2, live 70.

| Unit | Findings | Confirmed | Partly | Needs a run | Refuted | Not verified |
|---|---|---|---|---|---|---|
| SHARED | 4 | 4 | 0 | 0 | 0 | 0 |
| BUILD | 4 | 4 | 0 | 0 | 0 | 0 |
| RELOAD | 6 | 4 | 2 | 0 | 0 | 0 |
| FORMAT | 10 | 9 | 1 | 0 | 0 | 0 |
| EMBED | 11 | 10 | 1 | 0 | 0 | 0 |
| PINS | 10 | 9 | 1 | 0 | 0 | 0 |
| PLAN | 17 | 14 | 2 | 0 | 1 | 0 |
| HIST | 11 | 8 | 3 | 0 | 0 | 0 |

## Findings

Ordered by verdict (confirmed, partly, needs a run; refuted last), then severity.

### PINS-01 (confirmed; high; format; at the tip: live)

- **Where:** `App/Element/PinOrder.cpp:158`
- **Quote:** // By position, as a file without an order always gives them: a stable sort keeps the pins of one element in port order
  ...
      p1 = port1->pos();
      p2 = port2->pos();

      return (p1.x() < p2.x()) || (qFuzzyCompare(p1.x(), p2.x()) && (p1.y() < p2.y()));
- **Problem:** Before this branch, an IC's runtime pin order sorted the proxy Nodes' ports (ICLoader at 03 and master: `sortPorts(ic.m_internalInputs)`). All Nodes of one boundary element stand at `elm->pos()` and have the same port position (Node.cpp: input (0,16), output (32,16)), so the stable sort kept that element's pins in port-index order. 9f1f197a6 orders the boundary element's own ports instead (PinOrder::pinsOf puts `elm->outputPort(p)` in each PinRef, and ordered() sorts with comparePorts). The tie-break inside one element is now the element's own port positions, x first then y. Those positions are not in index order for several elements: InputRotary with 3 or more outputs (ports placed around the dial), Display14 and Display16 (G2/H/J and K..N sit below the first columns), and any rotated or flipped multi-port Input/Output element (layoutPorts calls `m_orientation.orientPort(port)` on non-rotatable elements). For every file saved before this branch (no inputOrder/outputOrder), such an IC's pins are permuted against 03/master. Wires in existing documents then land on different internal signals and the circuit changes silently. The first save of the IC file then writes the permuted order for good. This breaks the format rule ('older files read as before'), plan §2.4 ('Pins of a multi-port element keep port order') and §2.9 ('exactly as master computes it'). The code comment at :62 states the opposite of what the comparator does. No golden covers the case: the sequence check over all 410 payloads at 9f1f197a6 found no reordering.
- **Evidence:** `git show 03-element-types:App/Element/ICLoader.cpp | grep -n 'sortPorts\|m_internalInputs.append\|nodeElm->setPos'` gives :378 sortPorts(ic.m_internalInputs), :556 nodeElm->setPos(elm->pos()), :570 m_internalInputs.append(nodeInput). master is the same (:292, :385, :399). At 04, ICLoader.cpp:346 `PinOrder::loadedOrder(elements, true, ...)` runs on the boundary elements' ports, and PinOrder.cpp:64-65 does the stable_sort with comparePorts(a.port, b.port). An emulation of comparePorts (py/order.py) gives:
  - InputRotary with 4 outputs [(32,0),(64,32),(32,64),(0,32)]: 03 runtime [0,1,2,3], 04 [3,0,2,1].
  - InputRotary with 3 outputs: [0,1,2] at 03, [2,0,1] at 04.
  - Display14: 04 gives [0,1,2,3,8,9,10,4,5,6,7,11,12,13,14].
  - Display16: 04 gives [0,1,2,3,4,10,11,12,5,6,7,8,9,13,14,15,16].
  The Display14/16 port positions are at Display14.cpp:68-84 and Display16.cpp:72-90; the InputRotary layouts are at InputRotary.cpp:62-70. Probe that settles it: save a circuit with a 4-output InputRotary as the only input, strip inputOrder/outputOrder (TestIC's rewriteMetadata), load it as an IC at 66abca3c8 and at 9f1f197a6, and compare ic.inputPort(i)->sourceName() for each i.
- **Fix:** Inside one element, order the positional pins by port index, not by the port's local position. Matching master exactly means comparing the element positions only, stably, over pinsOf's file-order elements and index-order ports. Correct the comment at :62, and add a probe for an older file with a 4-output InputRotary, or a Display14, as a boundary element.
- **Verifier:** Re-read independently. 03-element-types:App/Element/ICLoader.cpp:378 runs `sortPorts(ic.m_internalInputs)` over the proxy Nodes' ports. Every Node of one boundary element is set to `elm->pos()` (:556), and all Node input ports share one local position, so comparePorts' secondary key ties and std::stable_sort keeps them in port-index order. 66abca3c8 still does this (:392). 9f1f197a6 changes it. At 04, ICLoader.cpp:346 takes the order from PinOrder::loadedOrder, which goes through pinsOf (PinOrder.cpp:27, `pin.port = elm->outputPort(p)`, the element's own ports) and then ordered(). Its stable_sort (:64-65) calls comparePorts, whose tie-break inside one element is `port1->pos()` with x first (:158-161). The ports at 04: InputRotary.cpp:60 for 4 outputs is {(32,0),(64,32),(32,64),(0,32)}, which sorts to [3,0,2,1]; :59 for 3 outputs gives [2,0,1]. In Display14.cpp:68-84, G2/H/J (indices 8-10) sit at x=0, so the order becomes [0,1,2,3,8,9,10,4,5,6,7,11,...]. For a file with no inputOrder/outputOrder, ICLoader.cpp:382-389 builds m_internalInputs/Outputs in that order, so the IC's pins are permuted against 03/master and existing wires bind to other signals. The next save also writes the permuted order (Workspace.cpp:489-490). The comment at PinOrder.cpp:62 says the opposite of what the code does, and plan §2.4 ('Pins of a multi-port element keep port order') is broken. The ledger has no row for this; its validation section does not cover it. Unchanged at 05-semantics (no commit touches PinOrder.cpp or ICLoader.cpp). Master's header (buildPortMetadata at 03:663) already used this position tie-break, so before the branch the header and the runtime pins disagreed. The fix should follow the runtime pins, which are what wires bind to.
- **Corrected fix:** Inside one element, order by port index: compare element positions only, with a stable sort over pinsOf's file-order elements and index-order ports, which reproduces master's runtime order. The insertion step at PinOrder.cpp:94 must use the same comparator. WorkSpace::pinsInOrder feeds m_scene.elements(), not file order, so elements standing at the same position may still tie differently there. Correct the comment at :62 and the stale ICLoader.h:75 wording. Add an older-file probe (inputOrder/outputOrder stripped) with a 4-output InputRotary or a Display14 as a boundary element, comparing each pin's sourceName with port-index order.

### PLAN-01 (confirmed; high; format; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:150`
- **Quote:** const bool keepNames = !slim || (element.elementType() == ElementType::IC);
- **Problem:** Plan §2.4 says "portable streams hold no port names for any element" (PLAN_04:182). Commit 66abca3c8 says "no pin name is saved in the interface language", and ledger P4.4 is done. But a portable save still writes every IC pin's name as shown. Port::name() returns m_nameSource(), the translated derived name, so a document holding an IC that is saved under a non-English interface writes the pins' translated names into the IC element's port records. The release notes' "The saved file still holds the source-language name" (RELEASE_NOTES.md:223) is false, and the "still" contradicts plan §1.2, which says names used to be saved translated. The P4.4 probe testSavedHeaderHoldsNoInterfaceLanguage saves a circuit with one Display7 and no IC element, so it checks only the header metadata, never an IC's port records.
- **Evidence:** 04-ics-and-format:App/Element/ElementSerializer.cpp:150 keepNames, and :163/:184 `tempMap.insert("name", port->name());`. Port.cpp:176-179 `return m_nameSource ? m_nameSource() : m_name;`. TestIC.cpp:497 testPinNameIsDerivedAndShowsTheCurrentLanguage shows name() contains "_T" under TagTranslator. TestIC.cpp:579-597 saves saveDisplayCircuit() (no IC) and reads only metadata "outputLabels". git log 03-element-types..04-ics-and-format -- App/Element/ElementSerializer.cpp: no commit. To settle by a run: in TestICUnit, build a WorkSpace holding an IC loaded from saveDisplayCircuit's file, install TagTranslator, save it, and search the payload for UTF-16 "_T".
- **At the tip:** 05-semantics:App/Element/ElementSerializer.cpp:150 unchanged; no 04..05 commit touches the file.
- **Fix:** Write no IC port names in PortableFile streams, or write sourceName(). Add the plan's "a portable save holds no pin name" probe on a document holding an IC, shown to fail. Correct the release-notes sentence.
- **Verifier:** The quote at 04-ics-and-format:App/Element/ElementSerializer.cpp:150 is exact. Lines 162-163 and 183-184 then write `tempMap.insert("name", port->name())` for IC ports even in slim (PortableFile) streams. Port::name() (App/Wiring/Port.cpp:176-178) returns `m_nameSource ? m_nameSource() : m_name`. ICLoader::loadBoundaryPorts (ICLoader.cpp:673/680) installs a name source on every IC pin. TestIC.cpp:497 shows that source returns translated text under TagTranslator, so a portable save made under a non-English interface writes translated pin names into the IC element's port records. This contradicts plan §2.4 ("portable streams hold no port names for any element", PLAN_04:182), P4.4's done status, and RELEASE_NOTES.md:223. The only save probe, testSavedHeaderHoldsNoInterfaceLanguage (TestIC.cpp:579-597), saves saveDisplayCircuit(), a lone Display7 with no IC, and reads only metadata outputLabels. Nothing in the ledger, the validation section included, records this. Loading is unaffected: a fresh IC adds the ports, then loadFile re-derives the names. The leak is in the bytes written, which depend on the interface language. One correction to the reviewer's evidence: the 03..04 log is empty because line 150 predates plan 4, and P4.4 claimed the fix without touching it. To settle by a run: save a workspace holding an IC under TagTranslator and grep the file for UTF-16BE "_T".
- **Corrected fix:** Write no port names for any element in PortableFile streams (keepNames = !slim), as §2.4 says. The minimal alternative is to write port->sourceName() for IC ports. In English the two are equal, so no golden changes, and a 5.2 reader still finds names. Add a probe in TestICUnit that saves a document holding an IC under TagTranslator and shows the file holds no "_T". Break it once by restoring port->name(). Correct RELEASE_NOTES.md:223.

### PLAN-02 (confirmed; high; bug; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:474`
- **Quote:** element.m_ports.inputs().value(port)->setName(name);
- **Problem:** Plan §1.2's second defect (an embedded IC whose blob is unchanged skips the reload, so its pins keep the saved text and stop following the language) and §2.4's rule "The loader gives a saved name only to a port it adds" are not implemented, yet P4.4 is done. Element::loadState still calls Port::setName on an IC's existing pins, which clears m_nameSource. IC::loadState then skips the rebuild when the blob or file is unchanged (blobUnchanged at IC.cpp:231 and fileUnchanged at :258), so a label edit's UpdateCommand freezes every pin name in the language of the snapshot. Neither test §2.4 asks for exists: "an embedded IC reloaded through the skipped path under the translator keeps its derived names" and the serializer test re-pinned to the new rule. TestElementSerializer::testLoadInputOutputPortRenamesExistingIcPorts still asserts the old rename (`QCOMPARE(ic->inputPort(0)->name(), QString("renamed_in"))`, TestElementSerializer.cpp:444), the opposite of PLAN_04:184-186. The release notes claim a pin "changes when the language does".
- **Evidence:** 04-ics-and-format:App/Element/ElementSerializer.cpp:473-475 `if (element.elementType() == ElementType::IC) { element.m_ports.inputs().value(port)->setName(name); }` (also :524, :744, :779). Port.cpp setName(name, sourceName): `m_nameSource = nullptr;`. IC.cpp:153 calls Element::loadState first, and :235 `if (!blobUnchanged) { loadFromBlob(...) }`. git grep -i derived in Tests/*.h finds only testPinNameIsDerivedAndShowsTheCurrentLanguage and testEmbeddedICPinNamesAreDerivedToo, which load from a blob directly and never through UpdateCommand. The ledger has no row for the gap. To settle by a run: load an embedded IC, edit its label through UpdateCommand, install TagTranslator, and expect a pin name containing "_T".
- **At the tip:** 05-semantics:App/Element/ElementSerializer.cpp:474/524/744/779 and TestElementSerializer.h:40 unchanged.
- **Fix:** Give a saved name only to a port the load adds, or re-apply the derived name source on the skip paths. Re-pin testLoadInputOutputPortRenamesExistingIcPorts as §2.4 says. Add the skipped-path translator probe. Reopen P4.4, or add a P4.4a row, until done.
- **Verifier:** The quote at ElementSerializer.cpp:474 is exact (also :524, and the old-format :744/:779). For an IC that already has ports, Element::loadState calls Port::setName(name). That reaches setName(name, sourceName), which sets `m_nameSource = nullptr` (Port.cpp:199-203). IC::loadState (IC.cpp:153) then skips the rebuild when `blobUnchanged` (IC.cpp:226-232) or `fileUnchanged` (:258-263), so loadBoundaryPorts never re-installs the derived name. A label edit's UpdateCommand (InMemorySnapshot, not slim, so names are written) therefore freezes the pins at the snapshot's language. This is the second defect of plan §1.2, which §2.4 says to fix ("The loader gives a saved name only to a port it adds"). No other code re-applies the name source: updatePortsProperties/applyAttributes only touches descriptor attributes. TestElementSerializer.cpp:403-444 still asserts `QCOMPARE(ic->inputPort(0)->name(), QString("renamed_in"))`, the opposite of §2.4's re-pinned rule. The two derived-name probes (TestIC.cpp:497, :627) load directly and never take the skipped path. A search of every installTranslator test (TestIc.cpp:360, TestScene.cpp:3783 and the others) finds no skipped-path probe. The ledger has no row for this.
- **Corrected fix:** In loadInputPort/loadOutputPort (and the old-format :744/:779), give a saved name only to a port the load adds (the else branch), and leave existing IC pins alone. Re-pin testLoadInputOutputPortRenamesExistingIcPorts to the §2.4 rule: the pin keeps its port object and its name, and its saved id maps to it. Add the §2.4 probe: an embedded IC whose label is edited through UpdateCommand under TagTranslator still has a pin name containing "_T". Do the same for a file-backed IC (the fileUnchanged path), and show both fail before the fix. Reopen P4.4, or add P4.4a.

### RELOAD-1 (confirmed; high; bug; at the tip: live)

- **Where:** `App/Element/IC.cpp:252`
- **Quote:** const auto file = ICLoader::fileBytes(*this, name, context.contextDir);
- **Problem:** f986dec5c makes only UpdateBlobCommand restore an IC from its snapshot's files (ICLoader::restoreCapturedFiles, Commands.cpp:1775/1797). Every other restore that reloads a file-backed IC in place still compares the IC against the file on disk and reloads from it when the two differ. That covers DeleteItemsCommand::undo reloading the elements wired to what it deletes (`others`), UpdateCommand undo/redo, ChangePortSizeCommand::undo's readSaved and ICRegistry::rollbackElements. After a reload's undo, the IC holds the old definition v1 while the disk and the registry cache hold v2, so `fileUnchanged` is false and `loadFile` reads v2. Plan §2.5 promises that "The document can differ from the file until the file changes again", but the first such undo silently puts back the definition the user just undid. The new port count is applied outside any command, and wires on ports that disappear are cascade-deleted with no undo step. A document reopened with a kept copy (P4.6: copy v1, file v2) has the same problem, because Scene::deserializationContext (Scene.cpp:253-258) never passes `fileCopies` to snapshot restores.
- **Evidence:** Read at 04-ics-and-format:
  - App/Element/IC.cpp:252-264: `fileBytes` → `fileUnchanged` requires `m_filesRead.value(file->first) == file->second` → `loadFile(name, context.contextDir, context.fileCopies)`.
  - App/Element/ICLoader.cpp:128-129: `const bool onDisk = ...; if (!onDisk || s_icRestoreCaptured)`. When the file is on disk, carried bytes are used only under restoreCapturedFiles.
  - `git grep -n restoreCapturedFiles 04-ics-and-format -- App/` finds only Commands.cpp:1775 and :1797 (UpdateBlobCommand).
  - Commands.cpp:262-271 `readItems` calls `elm->load(stream, context)` on `others`. Commands.cpp:49-65 `storeOtherIds` puts the IC into `others` when a wire to it, or an element wired to it, is deleted.
  - ICRegistry.cpp:156-198: the reload leaves the cache at v2 (invalidate, then reload through the cache). UpdateBlobCommand::undo never restores the cache.
  - Scene.cpp:253-258: the context sets only `blobRegistry`.
  - The existing probe testUndoOfAnUnrelatedEditLeavesTheReload (TestICRegistry.cpp:1201) pushes a bare `QUndoCommand`, so it cannot reach this path.
  Run that settles it (new probe in TestICRegistry): saveSwitchesToLeds(path,1); addFileIC; switch→ic input 0; saveSwitchesToLeds(path,2); reportChanged; undo (ic 1 input); receiveCommand(new DeleteItemsCommand({theWire}, scene)); undo; QCOMPARE(ic->inputSize(), 1). Predicted: 2. Then `./build/test_wiredpanda TestICRegistry <probe>`.
- **At the tip:** No commit in 04-ics-and-format..05-semantics touches IC.cpp, ICLoader.cpp, Commands.cpp, Scene.cpp or ICRegistry.cpp.
- **Fix:** Have every snapshot restore return the IC its snapshot captured, not only UpdateBlobCommand. Either let IC::loadState use the carried bytes for any InMemorySnapshot restore (apply restoreCapturedFiles semantics in readElements, readItems, readSaved and rollbackElements), or keep the document's restored definitions where Scene::deserializationContext can supply them as `fileCopies`. Add the probe above, plus variants for UpdateCommand undo, port-size undo and a reopened document with a kept copy.
- **Verifier:** The quote is exact at 04 App/Element/IC.cpp:252. Only UpdateBlobCommand::redo/undo (Commands.cpp:1775/1797) run under ICLoader::restoreCapturedFiles; `git grep restoreCapturedFiles 04-ics-and-format -- App/` finds nothing else. Every other restore goes through IC::loadState with Scene::deserializationContext (Scene.cpp:253-258), which sets only blobRegistry and no fileCopies. After a reload's undo the IC holds v1 (m_filesRead={path:v1}). The registry cache holds v2, because reloadFile invalidates (ICRegistry.cpp:159) and the reload then reads through the cache. ICLoader::fileBytes (ICLoader.cpp:183, `!onDisk || s_icRestoreCaptured` false) therefore returns v2, `m_filesRead.value(file->first) == file->second` is false, and loadFile reads v2 from the cache (ICLoader.cpp:148-159). It is worse than the reviewer says. UpdateCommand::redo (Commands.cpp:642) runs on QUndoStack::push (Scene::pushCommand:704) and loads m_newData. So editing only the IC's label after the reload's undo puts v2 back at once, before any undo. The label edit's own undo then skips the body (v2 == disk), so v1 never returns. The DeleteItemsCommand path is as described: loadItems → readItems(others) at Commands.cpp:262-271. The kept-copy reopen case holds by the same reading, since savedFileCopy needs context.fileCopies and the scene context never sets it. The ledger's validation section does not record this. Settled by reading; the reviewer's probe in TestICRegistry, plus a variant that pushes an UpdateCommand label edit after the undo, would demonstrate it at run time.
- **Corrected fix:** A snapshot restore must give back the definition its snapshot holds, not the file's current bytes. In IC::loadState's InMemorySnapshot path: when the snapshot carries bytes for the IC's file and they equal m_filesRead, skip the load whatever the disk holds. When they differ, load the carried bytes, which is the captured semantics for every snapshot restore. Do this together with the hash fix in RELOAD-4, or a file change that no instance was shown is lost. Probes: the reviewer's DeleteItemsCommand case, a label edit pushed after the reload's undo, ChangePortSizeCommand undo, and a reopened document with a kept copy followed by a label edit. Each probe compares the definition bytes, not only the port counts.

### SHARED-1 (confirmed; high; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:143`, commit `a0b27c6b9`
- **Quote:** const QStringList nesting = filesNesting(filePath);
      if (!findICsByFile(filePath).isEmpty() || nesting.isEmpty()) {
          files.append(filePath);
      }
- **Problem:** When a nested file changes, the registry's cached copy of that file is never refreshed.

  onFileChanged() decides whether a change is real by comparing the disk to the cache, and copyOf() uses the same cache for the document copy's hash. The only call to invalidate() is reloadFile(filePath) (ICRegistry.cpp:159). For a nested file with no instances of its own, filesToReload() leaves that file out and reloads only the outer file. The reload's later watchFile(nested) (:201-206) calls cachedFileBytes(), which returns the entry already cached and does not re-read it. The cache therefore keeps the pre-change bytes for the rest of the session.

  Consequences, with leaf v1 nested in outer and leaf then changed to v2 (outer reloaded, inner IC now v2, cache still v1):
  (a) Changing the leaf back to v1 is ignored: the disk (v1) equals the cache (v1), so onFileChanged() returns at :115-117. The outer instance keeps v2 while the disk holds v1.
  (b) A second report of the same save, or a touch, reloads again: the disk (v2) differs from the cache (v1). Each one adds another 'Update IC blobs' undo step. The comment at :109-110 says this case changes nothing.
  (c) A save writes the nested copy as packFileCopy(hash(cache v1), bytes v2), so the copy's hash and bytes disagree. On reopen with the disk at v2, reloadChangedFileCopies() (:224) sees hash(v2) != hash(v1) and pushes a reload that changes nothing. With the disk back at v1, it treats the copy as unchanged and keeps v2 against a v1 disk.
  After an undone nested reload the copy is {hash v1, bytes v1}, so reopening re-applies the reload the user undid. That is the opposite of the own-file behaviour that testReopenAfterGrowingUndoKeepsTheRestoredDefinition pins.
- **Evidence:** Read 04-ics-and-format:App/Scene/ICRegistry.cpp:
  - :70-78 watchFile() calls cachedFileBytes(filePath), which fills the cache only on a miss (:48-51).
  - :111-118 is the 'unchanged' early return.
  - :143-154 filesToReload() omits the changed file when only nesting files hold it.
  - :159 `invalidate(filePath);` is for the reloaded (outer) file only.
  - :201-206 is the watch loop.
  `git grep -n "invalidate(" 04-ics-and-format -- App` finds only ICRegistry.cpp:159 for the registry.
  Inner ICs read from disk, not through the registry: Scene.cpp:163 is the only setFileCache() call, so the leaf's cache entry is not touched by the reload.
  Workspace.cpp:54-58: `const QByteArray &read = scene.icRegistry()->cachedFileBytes(file); return ICLoader::packFileCopy(... ICLoader::fileHash(read), bytes);`, used for nested files at :80-86 with `read.value(nested)` as the bytes.
  No TestICRegistry test changes a nested file back, reports it twice, or saves after a nested reload.
  Not run. A probe with reportChanged() would show (a) to (c): leaf 2→1 inputs, report, leaf 1→2, report, then check the inner IC's input count and undoStack()->count().
- **At the tip:** No commit in 04-ics-and-format..05-semantics touches App/Scene/ICRegistry.cpp or App/Scene/Workspace.cpp.
- **Fix:** In onFileChanged(), once a change is found to be real, call invalidate(filePath) whether or not filePath is in filesToReload(), so the reload's watchFile(nested) re-reads it. Alternatively, make watchFile() refresh the entry of a nested file the reload just read.

  Add TestICRegistry probes using reportChanged(): a nested file changed back, the same nested save reported twice (still one undo step), and save-and-reopen after a nested reload (no reload on open).
- **Verifier:** I re-read the code at 04-ics-and-format and the claim holds.
  - Scene::addItem (Scene.cpp:165-169) calls watchFile(nested), and watchFile() -> cachedFileBytes() (ICRegistry.cpp:44-62, 70-78) caches the leaf's v1 bytes.
  - On a leaf-only change, onFileChanged (:111-118) sees disk != cache and calls reloadFile() for each entry of filesToReload(leaf). When only outer nests the leaf, that list is [outer] (:147-151). reloadFile invalidates only outer (:159), the only invalidate() call in App.
  - The inner leaf is read by ICLoader::loadFileDirectly from disk (ICLoader.cpp:232-238), because an inner IC has no file cache: setFileCache is called only in Scene.cpp:163.
  - The post-reload watchFile(nested) (:201-206) is a cache hit, so the cache keeps v1 for the rest of the session.

  The consequences follow:
  - (a) A change back to v1 matches the stale cache and takes the early return at :115-117.
  - (b) A repeated report of v2 reloads again. UpdateBlobCommand has no mergeWith, so each one adds an undo step.
  - (c) copyOf (Workspace.cpp:54-58) hashes the cache entry (v1) but packs read.value(nested) from IC::m_filesRead, which recordFilesRead at IC.cpp:326 sets to v2. So the saved copy's hash and bytes disagree. After an undone nested reload the copy is {hash v1, bytes v1}, so reopening with disk v2 reloads again. The own-file path instead re-caches v2 on reload.

  No TestICRegistry nested test (:1666-1880) saves after a nested reload, changes a nested file back, or reports one twice. Neither the ledger rows (P4.2a, P4.6a) nor its validation passes (F-01, F-10, F-16) record this. ICRegistry.cpp and Workspace.cpp are unchanged in 04-ics-and-format..05-semantics.
- **Corrected fix:** The reviewer's fix is right. In onFileChanged, once a change is found to be real, refresh the reported path's entry: call invalidate(filePath) before the reload loop, so the reload's watchFile(nested) re-reads it. If the reload throws, call watchFile(filePath) afterwards to re-cache it. Either way the cache holds what the instances now read, and copyOf's nested hash matches the own-file rule (cache = disk at the last reload). Add the three TestICRegistry probes: a nested file changed back; the same nested save reported twice, still one undo step; save and reopen after a nested reload (no reload on open), and after its undo (the restored definition is kept).

### BUILD-03 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:665`, commit `81636b9ba`
- **Quote:** m_scene.icRegistry()->reloadChangedFileCopies(fileCopies, contextDir);
- **Problem:** If an IC file changed on disk since the save and no longer reads (corrupt, emptied, truncated), the whole document now fails to open, even though its copy has already loaded every IC. Plan section 2.6 says a file changed since the save 'comes in as the same undoable reload as during a session'. In a session the same failed reload keeps the instance and the stack and reports the error (testCorruptFileKeepsInstanceAndStack). On open, the reload's rethrow propagates out of WorkSpace::load and the tab is closed.
- **Evidence:** 04-ics-and-format:App/Scene/ICRegistry.cpp reloadChangedFileCopies (lines ~215-237): a file that opens and whose hash differs goes into `reloads`, and each entry gets `reloadFile(file)` with no catch. reloadFile:189-195: `try { reloadTargetsAtomically(...ic->loadFile(filePath)...) } catch (...) { ...; throw; }`. WorkSpace::load (Workspace.cpp:665) calls it unguarded. WorkspaceManager.cpp:302-310: `try { m_currentTab->load(fileName); } catch (...) { m_currentTab->scene()->undoStack()->clear(); closeTab(m_tabIndex); throw; }`. In the session the same throw is caught by onFileChanged's guardedSlot (ICRegistry.cpp:106) and the instance stays (TestICRegistry.cpp:940-969 checks inputSize 2 and an empty stack after writing 'not a circuit at all'). The reopen tests cover only a changed good file (testReopenChangedFileReloadsWithAnUndo, :1394) and a missing file (testReopenMissingFileKeepsTheCopy, :1432). No test covers a changed file that does not read. This is a code reading; a run settles it (see fix).
- **At the tip:** 05-semantics: Workspace.cpp:665 still calls reloadChangedFileCopies; ICRegistry.cpp and WorkspaceManager.cpp are unchanged (git diff 04-ics-and-format 05-semantics on those files is empty).
- **Fix:** Make the open behave like the session: catch the failed reload per file inside reloadChangedFileCopies, so the copy stays in use and the remaining files still reload, then report the failure (as the session's guardedSlot reports it) instead of failing the open. Add a test modelled on testReopenChangedFileReloadsWithAnUndo that writes "not a circuit at all" over the IC file before `reopened.load(savedPath)`. It should check that load does not throw, inputSize is 2 and there is no undo step. Run with `./build/test_wiredpanda TestICRegistry`.
- **Verifier:** Re-read at 04-ics-and-format. Workspace.cpp:665 `m_scene.icRegistry()->reloadChangedFileCopies(fileCopies, contextDir);` has no try. ICRegistry.cpp:214-236 puts every file that opens and whose hash differs from the saved one into `reloads`, then calls `reloadFile(file)` on each with no catch. reloadFile:189-195 is `try { reloadTargetsAtomically(... ic->loadFile(filePath) ...) } catch (...) { ...; throw; }`, and reloadTargetsAtomically:483-491 rethrows. WorkSpace::load(const QString&) (:524-574) has no catch either. So the exception reaches WorkspaceManager::loadPandaFile (WM.cpp:302-310), which clears the stack, closes the tab and rethrows, and the MCP/CLI callers of WorkSpace::load get the throw too. In the session the same reloadFile throw is caught by onFileChanged's guardedSlot (:106). testCorruptFileKeepsInstanceAndStack (TestICRegistry.cpp:940-970) shows the instance stays at 2 inputs with an empty stack. Plan §2.6 says 'a file changed since the save comes in as the same undoable reload as during a session'. Ledger P4.6 tests only the good-changed and missing cases on open. The F-10/F-11 validation rows are about a missing nested file and the session preview, not this case, so nothing in the ledger records it. One nuance: on master a document whose IC file is corrupt also failed to open, because there were no copies. So this is not a regression against master. It is a §2.6 case the branch's copy could have covered and does not. The same applies to an emptied or truncated file, which opens, gets a new hash and fails to parse. A locked file fails file.open() and keeps the copy.
- **Corrected fix:** Catch per file in ICRegistry::reloadChangedFileCopies. On failure, reloadFile has already rolled back and emitted definitionChanged; the copy stays in use and the remaining files still reload. Keep the failure, for example the first exception or a message list. Report it the way the session does (a queued Application::guardedSlot rethrow), or return it so WorkspaceManager::loadPandaFile shows it next to its duplicate-Tx message, and the open does not fail. The new catch needs its own row in .claude/EXCEPTION_INVENTORY.md in the same commit, and the reloadFile/reloadTargetsAtomically rows need re-lining. Add a test modelled on testReopenChangedFileReloadsWithAnUndo that writes "not a circuit at all" (and, separately, an empty file) over the IC file before `reopened.load(savedPath)`. It checks that there is no throw, inputSize()==2, that the IC keeps its file link and that undoStack()->canUndo() is false. Run `./build/test_wiredpanda TestICRegistry`, and break it once by removing the catch to see it fail.

### EMBED-01 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Element/IC.cpp:188`, commit `52f4cf000`
- **Quote:** loadFile(m_file, context.contextDir, context.fileCopies);
- **Problem:** Only the V_4_1+ (QMap) branch of IC::loadState looks up the document's copies (`savedFileCopy(context, name)`, IC.cpp:241-244). The pre-4.1 branch (IC.cpp:179-188) calls IC::loadFile, and ICLoader::loadFile (ICLoader.cpp:119-171) never consults `fileCopies` for the file it loads: it passes the map down and throws "%1 not found." (ICLoader.cpp:145) when the file is not on disk.

  So when a copied IC file is in a pre-4.1 format, the files it nests are always read from disk. The document stores their copies but never reads them:
  - Reopened with such a nested file gone, the document fails to open. This contradicts the 52f4cf000 message ("On open, the outer IC's circuit loads its nested files from the copies") and the release notes ("Opened with a file gone, it keeps the circuit it had").
  - If the nested file changed on disk, the open reads the new bytes directly. The undo of the following reload then returns to the disk's new definition, not to the copy.
- **Evidence:** dec.py on Tests/Integration/SavedPayload/BackwardCompatibility/v2.3.3/box.payload at 04-ics-and-format: `fileBackedICs ['jkflipflop.panda', 'input.panda', 'display-4bits.panda', 'display-3bits.panda']`; `COPY dflipflop.panda ... ver ['WiredPanda 2.1']`; `COPY jkflipflop.panda ... ver ['WiredPanda 2.1']`. dflipflop is nested only, inside jkflipflop, whose copy is version 2.1. VersionInfo.h:24 gives `hasLabels = v >= V_1_2` and :60 gives `hasQMapFormat = v >= V_4_1`, so the nested IC takes the old branch.

  The copy's records hold the old string path ('r/home/lellis/projetos/wpanda-app/examples/dflipflop.panda'), which is what that branch reads.

  scan.py finds the same shape in 12 goldens: v2.3/display-4bits-counter, v2.3.3/box, v2.4.0/{box,notes}, v4.0.0-rc/{box,display-4bits-counter,notes}, v4.0.0-rc2/{display-4bits-counter,ic,notes} and v4.0.0-rc3/{display-4bits-counter,ic}.

  The 52f4cf000 tests only build current-format files (saveNestingFile). Settling run: in a TestICRegistry probe, copy Tests/BackwardCompatibility/v2.3.3/*.panda to a QTemporaryDir, load box.panda, save it as doc.panda, delete dflipflop.panda, then `WorkSpace().load(doc)`. Expected: no throw. Read: throws "…/dflipflop.panda not found."
- **At the tip:** IC.cpp and ICLoader.cpp are unchanged between 04-ics-and-format and 05-semantics.
- **Fix:** In the pre-4.1 branch, look up the stripped name in the copies first, as the QMap branch does: `if (auto copy = savedFileCopy(context, m_file)) loadFileCopy(m_file, *copy, context.contextDir, context.fileCopies); else loadFile(...)`. Add a probe built from a pre-4.1 fixture whose nested file is deleted before the reopen.
- **Verifier:** Quote exact at 04-ics-and-format IC.cpp:188. The pre-4.1 branch (IC.cpp:179-188) calls loadFile(m_file, ...), and m_file is reduced to a bare file name. ICLoader::loadFile (ICLoader.cpp:119-171) never calls savedFileCopy: it consults only the snapshot's carried files and the disk, and throws "%1 not found." at :145. Only the QMap branch looks up the copy (IC.cpp:241-244). The copy keys are ExternalFilePath::forWriting(nested, PortableFile), which is QFileInfo(path).fileName() (ExternalFilePath.h:52-58), so the same bare name would have matched had it been looked up.

  The fixture claim is re-checked: `git show 04-ics-and-format:Tests/BackwardCompatibility/v2.3.3/jkflipflop.panda` starts with the header "WiredPanda 2.1" and holds the UTF-16 string "dflip". A document saved by this branch that uses jkflipflop.panda therefore loads the outer IC from its copy (loadFileCopy → deserializeAndLoad with version 2.1), and the inner dflipflop takes the old-format branch and reads the disk.

  A second consequence also holds. If the nested file changed, the outer's m_filesRead records the disk's new bytes, so the snapshot UpdateBlobCommand captures carries the new bytes, and the undo cannot return to the copy. The ledger does not record this: P4.6a's mutations and F-10 concern current-format files only. Only a test run would observe the exact throw, but the static path has no alternative branch. IC.cpp and ICLoader.cpp are unchanged at 05-semantics (`git diff --stat 04-ics-and-format 05-semantics` lists neither file).
- **Corrected fix:** As proposed: in the pre-4.1 branch, look up the stripped name with savedFileCopy(context, m_file) and call loadFileCopy when a copy exists, otherwise loadFile. Probe it with a document saved over the v2.3.3 fixtures whose dflipflop.panda is deleted before the reopen, and a second probe where dflipflop.panda is changed, checking that the open's reload undoes to the copy.

### EMBED-02 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:232`, commit `81636b9ba`
- **Quote:** reloadFile(file);
- **Problem:** On open, an IC file that changed since the save is reloaded over the copy by reloadChangedFileCopies(), which runs reloadFile() outside any catch. If the changed file no longer loads, reloadFile() rolls the instances back to the copy and rethrows (ICRegistry.cpp:189-194). The rethrow then leaves WorkSpace::load (Workspace.cpp:665), and WorkspaceManager::loadPandaFile closes the new tab (WorkspaceManager.cpp:304-310). Files that no longer load include a corrupt file, one truncated by a sync tool, one saved by a newer release, or a new nesting cycle.

  The document therefore fails to open, although its copy had already loaded. In a session the same reload keeps the instance and its definition (testCorruptFileKeepsInstanceAndStack, TestICRegistry.cpp:940).

  Plan §2.6 says a changed file "comes in as the same undoable reload as during a session". The release notes say a document with a file gone keeps its circuit. At 03-element-types a broken file also failed the open, but then there was no copy to fall back to.
- **Evidence:** ICRegistry.cpp:211-233 at 04-ics-and-format: the loop `for (const auto &file : std::as_const(reloads)) { reloadFile(file); }` has no try. ICRegistry.cpp:189-194: `} catch (...) { m_scene->setCircuitUpdateRequired(); emit definitionChanged(filePath); throw; }`. Workspace.cpp:665: `m_scene.icRegistry()->reloadChangedFileCopies(fileCopies, contextDir);`, not inside a try. WorkspaceManager.cpp:302-310: `try { m_currentTab->load(fileName); } catch (...) { ...closeTab(m_tabIndex); throw; }`.

  Settling run: a probe like testReopenChangedFileReloadsWithAnUndo, but with `writeBytes(path, "not a circuit at all")` in place of the rewrite. Read: `reopened.load(savedPath)` throws "Invalid file format". Expected: it opens with the copy's two inputs and reports the file.
- **At the tip:** ICRegistry.cpp and Workspace.cpp are unchanged at 05-semantics.
- **Fix:** In reloadChangedFileCopies(), catch a failed reload per file (reloadTargetsAtomically has already rolled the instances back to the copy), keep the copy, and report the file (for example, collect the failures and show them once after the load). Add a probe with a corrupt changed file.
- **Verifier:** At 04-ics-and-format, reloadChangedFileCopies (ICRegistry.cpp:211-233) calls reloadFile(file) with no try. reloadFile rethrows after rolling back (ICRegistry.cpp:189-194, `} catch (...) { m_scene->setCircuitUpdateRequired(); emit definitionChanged(filePath); throw; }`). The rethrow then passes up unguarded through WorkSpace::load (Workspace.cpp:665).

  WorkspaceManager::loadPandaFile catches it (WorkspaceManager.cpp:301-310): it clears the undo stack, closes the tab and rethrows. The document whose copy had already loaded therefore fails to open.

  A corrupt changed file does throw on the reload path. reloadFile invalidates the cache, IC::loadFile reads through the registry cache, and the result goes to deserializeAndLoad → ICDefinition::acquire, which parses.

  The ledger does not record this case. Its reload probes ("a locked, emptied, corrupt or deleted file", ledger:88-90) are in-session watcher probes, and none is a reopen with a changed file that no longer loads. ICRegistry.cpp, Workspace.cpp and WorkspaceManager.cpp are unchanged at 05-semantics.
- **Corrected fix:** As proposed: catch the failure per file in reloadChangedFileCopies. reloadTargetsAtomically has already rolled the targets back to the copy, so keep the copy and report the files that failed once, after the load. The new catch site needs an EXCEPTION_INVENTORY row (see EMBED-11). Add a probe that reopens with a corrupt changed file.

### EMBED-04 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:148`, commit `a0b27c6b9`
- **Quote:** if (!findICsByFile(filePath).isEmpty() || nesting.isEmpty()) {
- **Problem:** This has the same root cause as EMBED-03. For a file that only an outer IC nests, the cache entry the onFileChanged guard compares against ("A report whose bytes are the ones the cache holds changes nothing", ICRegistry.cpp:109-118) stays at the bytes from when the outer IC was added. Two consequences:
  - Every further report for the same save, such as the mtime-only change rewriteLater makes or an editor's second write or touch, again finds bytes ≠ cache. Each one reloads the outer IC and pushes another no-op UpdateBlobCommand, so the undo stack fills with identical reload steps (a reload storm).
  - Writing the file back to its original bytes is seen as "no change". The outer IC then keeps the newer nested definition while the disk holds the old one.
- **Evidence:** ICRegistry.cpp:113-118: `const auto cached = m_fileCache.constFind(filePath); if (cached != m_fileCache.constEnd() && cached.value() == bytes) { watchFile(filePath); return; }`. The nested path's entry is written only by watchFile (:70-77) through cachedFileBytes, which reads only when the entry is absent (:48). It is removed only by invalidate() in reloadFile(filePath) (:159), and filesToReload() (:143-153) omits a nested-only file.

  testNestedFileChangeReachesTheOuterInstance (TestICRegistry.cpp:1666-1704) checks `definitionChangedSpy.count() == 1` right after `wait()` returns, so a second queued report is not observed.

  Settling run: in that test, add `QTest::qWait(500); QCOMPARE(definitionChangedSpy.count(), 1); QCOMPARE(scene->undoStack()->count(), 1);`. Also write the leaf back to two inputs, `reportChanged()`, and expect the outer's inner IC to have 2 inputs.
- **At the tip:** ICRegistry.cpp is unchanged at 05-semantics.
- **Fix:** In onFileChanged, after the comparison fails, refresh the changed path's cache entry: `invalidate(filePath); cachedFileBytes(filePath);` before reloading the files that nest it. A later identical report then matches, and a write back to the original bytes is seen as a change.
- **Verifier:** Same root as EMBED-03, verified in the same trace. The guard at ICRegistry.cpp:113-118 compares against m_fileCache[leaf], which for a nested-only file keeps the bytes from when the outer IC was added.

  A second report of the same save, or a touch (inotify reports attribute changes as fileChanged), again finds bytes ≠ cache and reloads the outer. Each reload pushes a new UpdateBlobCommand, and nothing makes an identical one obsolete: the UpdateBlobCommand constructor (Commands.cpp:1743-1761) never calls setObsolete, and Scene::pushCommand pushes unconditionally. The result is repeated no-op undo steps.

  Writing the leaf back to its original bytes matches the stale cache, so the guard returns early, and the outer keeps the newer nested definition.

  The existing test checks the signal count immediately after the first report only. Not in the ledger (D1-D4 are plan 2's top-level-file probes). Unchanged at 05-semantics.
- **Corrected fix:** As proposed, one change with EMBED-03: in onFileChanged, after the comparison fails, invalidate(filePath) and re-read it, or let the post-reload watchFile re-read it, before reloading the nesting files. Add the two probes: a second identical report pushes no step, and a write-back to the original bytes reloads the outer.

### EMBED-05 (confirmed; medium; format; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:78`, commit `52f4cf000`
- **Quote:** copies.insert(name, copyOf(scene, ic->file(), definition));
- **Problem:** A copy is the IC file's whole bytes. Once an IC file is itself saved by this branch, those bytes include that file's own `fileCopies` of everything it nests. The document stores that file's copy and also a separate copy of each nested file (lines 79-86). The inner copies are never read: ICDefinition drops the key (ICDefinition.cpp:83), and nested loads use the document's map.

  The size multiplies with each nesting level. In a chain doc → A → B → C, C's bytes appear 4 times. The deepest file is stored 2^(depth-1) times, up to kMaxICNestingDepth 16. The duplicated compressed blobs sit beyond zlib's 32 KiB window for anything but small files, so compression does not remove them.

  The same inner copies do not help when the file is used as an IC either. Inserted into another circuit with its nested files gone, it still fails, because the copies it carries are discarded.
- **Evidence:** ICDefinition.cpp:83-85 at 04: `for (const char *key : {"embeddedICs", "blobRegistry", "fileCopies"}) { m_metadata.remove(...); }`. deserializeAndLoad and loadFileDirectly set `subCtx.fileCopies = fileCopies` (ICLoader.cpp:247, :422), which is the document's map, never the definition's.

  growth.py over Tests/Integration/IC/Components plus the ICComponents goldens. Today the component files carry no copies ("component files on disk: 73 with fileCopies: 0"), and level9_multi_cycle_cpu_8bit's copies total about 36,588 bytes. Once each component is saved by this branch (as the MCP generators' save_circuit → WorkSpace::save would do), the file alone would be about 179,077 bytes, and a document using it about twice that. level9_cpu_16bit_risc: 65,498 → about 172,638 bytes.

  The ledger records no growth limit. Exact sizes need a regeneration run, then the copies summed.
- **At the tip:** Unchanged at 05-semantics. The two components regenerated there have no copies (see coverage).
- **Fix:** Either have the IC load path use a file's own `fileCopies` for its nested files and stop storing those nested files again at the document level when the outer copy already carries them, or store each distinct file once (for example keyed by its hash) and reference it. In either case, test the size of a three-level chain.
- **Verifier:** At 04-ics-and-format, fileCopiesOf (Workspace.cpp:62-89) stores ic->definitionFileBytes(), which is m_filesRead.value(m_file) (IC.cpp:107-110): the whole file, including that file's own `fileCopies` metadata once it was saved by this branch. It then stores a separate copy of each nested file (:79-86).

  The inner copies are dead weight. ICDefinition's constructor removes "fileCopies" from the metadata (ICDefinition.cpp:83-85). Nested loads use only the document's map (subCtx.fileCopies = fileCopies, ICLoader.cpp:247, :422), and when the IC is inserted from disk, loadFromDrop passes no map.

  The count for doc → A → B → C holds: C appears inside A's copy twice (A's own copies of B, which carries C, and of C), once inside the document's copy of B, and once on its own, so 4 times. The growth is exponential in nesting depth, capped only by kMaxICNestingDepth.

  P4.6a's row lists other limits but not this duplication. The reviewer's exact byte sizes need a regeneration run; the mechanism does not. Unchanged at 05-semantics.
- **Corrected fix:** Store each distinct file once. The simplest proper form keeps the document-level map flat, as now, and strips the `fileCopies` entry from each copy's bytes before storing it, since the copy's bytes are only parsed for the definition and the hash is stored separately. Otherwise make the nested load use the file's own copies and drop the document-level duplicates. Add a size test on a three-level chain saved by the branch.

### FORMAT-01 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:349`, commit `9f1f197a6`
- **Quote:** QMap<QString, QVariant> metadata;
          Serialization::serializeBlobRegistry(m_scene.icRegistry()->blobMap(), metadata);
- **Problem:** Saving an inline (embedded) IC tab writes the blob with no inputOrder/outputOrder, even though the same commit makes that tab take the order and then snap on load (WorkSpace::loadFromBlob, Workspace.cpp:887-889: takeLoadedOrder, Element::snapLoaded, recordPlacedPins). The blob's next load (saveChildICBlob -> IC::loadFromBlob -> processLoadedItems) finds no saved order and orders the pins by their already-snapped positions. This is the case §2.9 says must never happen ('no load ever snaps an element whose position still decides an order'): two pins whose rows were less than half a grid apart can swap, and the parent's wires, bound to IC ports by index, then attach to the other pin. A moved pin's place, as pinsInOrder() keeps it, is dropped as well.
- **Evidence:** git show 04-ics-and-format:App/Scene/Workspace.cpp: lines 349-356 (the m_isInlineIC branch of save(const QString&)) build a metadata map holding only embeddedICs. The only writers of inputOrder are Workspace.cpp:489-490 in save(QDataStream&), which the inline branch does not call. `git grep -n inputOrder 04-ics-and-format -- App` finds no other writer. Lines 887-889 (loadFromBlob) take the order and snap. ICLoader.cpp:346-348 then reads the order from the blob's metadata, falling back to positions when it is absent. `git grep -n inputOrder 04-ics-and-format -- Tests` finds nothing in TestICInline, so no test covers it. TestICUnit::testAnOlderFileKeepsItsPinsOrderByPosition shows the swap mechanics: A at (100,20) and B at (0,23) snap to (104,24) and (0,24).
- **At the tip:** Workspace.cpp is unchanged in 04-ics-and-format..05-semantics.
- **Fix:** Write the inline blob's pin order the way save(QDataStream&) does: inputOrder/outputOrder from pinsInOrder() (and the header keys). Better, build the inline blob's metadata through the same helper. Add a TestICInline probe: an embedded IC with two pins that the snap swaps, edited in its tab and saved, keeps its pin order.
- **Verifier:** The quote is exact. At 04-ics-and-format:App/Scene/Workspace.cpp:348-356, the m_isInlineIC branch of save(const QString&) builds metadata with only serializeBlobRegistry. inputOrder/outputOrder are written only at :489-490 in save(QDataStream&), which that branch never calls (`git show 9f1f197a6 -- App/Scene/Workspace.cpp` adds the keys there and nowhere else). The same commit makes loadFromBlob (:887-889) take the order, then snap, then recordPlacedPins, so the tab's own pinsInOrder keeps the loaded order. The blob it hands to saveChildICBlob has no order, and ICLoader::processLoadedItems (ICLoader.cpp:346-348) calls PinOrder::loadedOrder with an empty saved list. PinOrder::ordered (PinOrder.cpp:60-67) then returns the order by position (comparePorts, y then x), and those positions were snapped by the tab's load. Two consequences follow. A blob from an older file whose close rows the snap merges (A (100,20) and B (0,23) both reach y=24) reorders A,B into B,A. A blob whose saved inputOrder contradicts its positions loses that order. The ledger and its validation section record nothing about the inline save path.
- **Corrected fix:** Build the inline blob's metadata with the same helper save(QDataStream&) uses: header counts and labels, inputOrder/outputOrder from pinsInOrder(), and the blob registry. Then both save paths write one set of keys. Add a TestICInline probe: an embedded IC from an older-format blob with two pins the snap reorders (or a saved order that contradicts the positions), opened in its tab, saved, and the parent IC's pin order and its wires checked.

### FORMAT-03 (confirmed; medium; format; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:159`, commit `a0b27c6b9`
- **Quote:** // Forget the file's cached bytes, so the next read is from disk
      invalidate(filePath);
- **Problem:** A change to a nested file N, one that only an outer file O's instances read, reloads O but never refreshes the registry's cached bytes for N. Only reloadFile(O) runs, which invalidates O. The watchFile(nested) call afterwards (line 204) finds N already cached and keeps the old bytes. Consequences: (a) A save after the reload writes N's copy as the new bytes (the outer IC's m_filesRead, read from disk by the internal IC, which has no file cache) with the OLD bytes' hash (copyOf hashes the registry cache). On reopen the hash disagrees with the unchanged file, so a spurious reload and undo step appear, and the next save changes the hash: no byte-for-byte round trip. (b) If N is later changed back to its original bytes, onFileChanged's early return (lines 112-118: bytes equal to the cached bytes 'change nothing') swallows the report, and the outer instance keeps the newer definition while the file holds the older one.
- **Evidence:** ICRegistry.cpp:143-153 filesToReload: N itself is appended only if it has direct instances (`if (!findICsByFile(filePath).isEmpty() || nesting.isEmpty()) files.append(filePath);`). Line 159 invalidates only the file reloaded. `git grep -n 'invalidate(' 04-ics-and-format -- App/Scene` shows no other call. Lines 202-205 call watchFile(nested), which uses cachedFileBytes and never re-reads a cached entry (lines 44-62). Scene.cpp's addItem caches N on add via watchFile. Workspace.cpp:85 `copies.insert(nestedName, copyOf(scene, nested, read.value(nested)));` pairs IC bytes with the registry hash. TestICRegistry's nested tests (1666-1887) never save after an in-session nested change and never revert a nested file. The run that would show it: testNestedFileChangeReachesTheOuterInstance's setup, then save, reopen and assert !canUndo(). Or rewrite the leaf back to 2 inputs and assert that the outer reloads.
- **Fix:** In reloadFile (or in onFileChanged, before reloading the files that nest it), invalidate the changed file's own cache entry too, so the nested reload re-caches N. Add the save-reopen and revert probes.
- **Verifier:** filesToReload (ICRegistry.cpp:143-153) leaves out the changed nested file N when it has no direct instances. reloadFile(O) invalidates only O (:159; `invalidate(` has no other caller). The nested N inside O is loaded by an internal IC, which has no file cache (setFileCache is called only at Scene.cpp:163, for scene-level ICs). So ICLoader::loadFile falls through to loadFileDirectly and reads N's new bytes from disk into the outer IC's m_filesRead. The loop at :202-205 then calls watchFile(N), and cachedFileBytes keeps the stale entry, since it reads only on a cache miss. Effects: (a) fileCopiesOf (Workspace.cpp:85) pairs read.value(N), the new bytes, with copyOf's hash of the old cached bytes. On reopen, reloadChangedFileCopies sees a mismatch and pushes a spurious reload, and the next save writes a different hash. (b) If N is reverted to its old bytes, onFileChanged's early return (:112-118) matches the stale cache and swallows the report, so the outer instance keeps the newer definition. The ledger's F-10, F-16 and P4.2a rows do not cover the stale nested cache.
- **Corrected fix:** In onFileChanged, invalidate the changed file's own cache entry before reloading the files that nest it, so the later watchFile(nested) re-reads it. This matters whether or not N has direct instances. Add a save-reopen probe (assert !canUndo after reopen) and a revert probe (the outer instance reloads back).

### FORMAT-04 (confirmed; medium; format; at the tip: live)

- **Where:** `App/Element/IC.cpp:188`, commit `52f4cf000`
- **Quote:** loadFile(m_file, context.contextDir, context.fileCopies);
- **Problem:** An IC record in the pre-4.1 layout (V_1_2..V_4_1, the plain-QString path) never consults the document's copies. Only the QMap path looks a copy up (IC.cpp:241, savedFileCopy). The document still saves a copy of every file such an IC nests, because m_filesRead records it. So for an IC library in an older format (an outer IC file of format < 4.1 that nests another file), the nested copy is written but never read: (a) if the nested file is gone, opening the document throws '... not found' and the document does not open, the very case P4.6a fixed for current-format files; (b) if the nested file changed, the open reads it from disk, then reloadChangedFileCopies reloads the outer instance, and that reload's undo snapshot already holds the disk version, so the undo cannot return to the document's copy.
- **Evidence:** IC.cpp:178-189 (old path) against 241-244 (copy lookup on the QMap path only). ICLoader::loadFile (ICLoader.cpp:119-172) passes fileCopies through and never looks one up for its own file, so it throws 'not found' at line 141 when the file is absent. Decoded tip goldens (tools/oldnest.py) record such copies, for example BackwardCompatibility/v2.3/display-4bits-counter.payload: fileBackedICs ['jkflipflop.panda','display-4bits.panda'], copies {display-4bits.panda: format 1.7, jkflipflop.panda: 2.1, dflipflop.panda: 2.1}. dflipflop is nested in jkflipflop (format 2.1 < 4.1). The same holds for v1.8-beta/sequential, v2.4.0/notes, v4.0.0-rc*/... (20 documents). TestNestedFileGoneKeepsItsCopy uses only current-format files. The run that would show it: load Tests/BackwardCompatibility/v2.3/display-4bits-counter.panda, save to a temp dir, delete dflipflop.panda there, and load the saved document.
- **Fix:** On the old-format path, look up savedFileCopy(context, m_file) first and call loadFileCopy when one exists, as the QMap path does. Add a probe built from a BackwardCompatibility document whose nested file is gone.
- **Verifier:** IC.cpp:178-189 (the V_1_2..V_4_1 plain-QString path) calls loadFile(m_file, contextDir, fileCopies) directly. Only the QMap path looks a copy up (:241-244, savedFileCopy). ICLoader::loadFile (ICLoader.cpp:119-172) never looks up a copy of its own file and throws '%1 not found.' at :141 when the file is absent and no snapshot carries it. I decoded the golden Tests/Integration/SavedPayload/BackwardCompatibility/v2.3/display-4bits-counter.payload at 04-ics-and-format with my own script. Its fileCopies are dflipflop.panda, display-4bits.panda and jkflipflop.panda, each byte-identical to the repository file and hashed with the repository file's SHA-256. jkflipflop.panda's header is 'WiredPanda 2.1' and its records name dflipflop, so in a document this branch saves, the copy of jkflipflop (a QMap-path record, loaded from its copy) holds an old-path record for dflipflop. That record reads disk only. With dflipflop.panda gone, the open throws and WorkspaceManager::loadPandaFile closes the tab. With dflipflop changed, its nested copy's hash mismatches and jkflipflop reloads; the reload's snapshot already carries the disk bytes, so the undo cannot return to the copy. Migration does not help: the copy holds the bytes as read, which are the pre-migration old format. The ledger's limits list only the per-file closure and blob-nested files.
- **Corrected fix:** On the old-format path, look up savedFileCopy(context, m_file) (m_file is already the bare name that copies are keyed by) and call loadFileCopy when a copy exists, as the QMap path does. Add a probe built from a BackwardCompatibility document (for example v2.3/display-4bits-counter) saved to a temp dir, with the nested dflipflop.panda deleted before the reopen.

### FORMAT-05 (confirmed; medium; format; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:70`, commit `52f4cf000`
- **Quote:** const QByteArray definition = ic->definitionFileBytes();
- **Problem:** A document's copy of an IC file is the file's full bytes, including that file's own fileCopies entry (its copies of the files it nests) whenever the IC file was itself saved by this version. No reader ever uses those inner copies: ICDefinition drops 'fileCopies' from every definition's metadata, and nested lookups use the top document's map. The document also stores each nested file again under its own name. A file N levels down is therefore stored about 2^(N-1) times in an outer document, and documents grow with nesting depth for no reader's benefit, once a user's IC library is saved by this version.
- **Evidence:** ICDefinition.cpp:83-85 `for (const char *key : {"embeddedICs", "blobRegistry", "fileCopies"}) { m_metadata.remove(...); }`: a definition never reads its own fileCopies. `git grep -n deserializeFileCopies 04-ics-and-format -- App` finds only Workspace.cpp:633, the top document. Workspace.cpp:70-86 stores definitionFileBytes() (= m_filesRead[m_file], the file's bytes) plus every nested file. TestICRegistry::saveNestingFile (TestICRegistry.cpp:804-816) saves the outer file through WorkSpace::save, so in testNestedFileIsCopiedInTheDocument the leaf already appears twice. Model (/tmp/claude-1000/s/255042384893/scratchpad/ics-review/FORMAT/tools/growth.py: each ICComponents file re-saved from its tip golden, with each copy replaced by the re-saved bytes of the file it names): level9_multi_cycle_cpu_8bit.panda is 3,704 B in the repo, 37,454 B saved once, and 226,795 B once its components are saved by this version. level9_cpu_16bit_risc goes 57,468 -> 200,391, level8_execute_stage 9,499 -> 42,706.
- **Fix:** Do not carry an IC file's own fileCopies inside a document's copy. Either strip that entry when packing a copy (keeping the hash of the file as read), or write fileCopies only in top-level documents and not in files used as ICs. Then add a test in which a nested file appears once in a document whose IC file was saved by this version.
- **Verifier:** Workspace.cpp:70 stores definitionFileBytes() (IC.cpp:107-109, m_filesRead[m_file], the file's bytes as read), and :80-86 store each nested file again under its own name. A file saved by this version carries its own fileCopies (Workspace.cpp:493-494). That entry is read only for a top-level document (Serialization::deserializeFileCopies is called only at Workspace.cpp:633). ICDefinition.cpp:83-85 drops 'fileCopies' from every definition, and nested lookups use the top document's map (ICLoader.cpp:247/422 pass the caller's fileCopies). nestedFiles() is every transitive file (m_filesRead minus m_file). For a linear chain, the leaf appears 2^(k-2) times in level k's file and 2^(N-1) times in a document holding level N. The copies are compressed payloads, so the outer compression cannot deduplicate them. The growth is bounded by the nesting depth limit and is not unbounded per save, but it is exponential and serves no reader. I did not re-run the reviewer's growth model; the mechanism is established by reading the code.
- **Corrected fix:** Strip the inner 'fileCopies' entry from an IC file's bytes when packing them as a document copy (re-encode the payload). Keep the hash of the full file as read, and make what the IC records as read (m_filesRead) consistent with the stripped copy, so the unchanged-file checks (IC.cpp:252-263) and the byte-for-byte round trip still hold. The alternative of writing fileCopies only in files never used as ICs is unworkable: any saved document can be placed as an IC. Add a test in which a nested file appears once in a document whose IC file was saved by this version.

### FORMAT-06 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:231`, commit `81636b9ba`
- **Quote:** for (const auto &file : std::as_const(reloads)) {
          reloadFile(file);
      }
- **Problem:** If an IC file changes after the save into something that no longer loads (corrupt, emptied, truncated), the document no longer opens, although it holds a good copy that IC::loadState has already loaded. reloadChangedFileCopies calls reloadFile, which rethrows the load failure (line 194). Nothing between it and WorkSpace::load (Workspace.cpp:665) catches, so the load throws. §2.6 says a changed file 'comes in as the same undoable reload as during a session', and in a session such a file keeps the instance and its stack (testCorruptFileKeepsInstanceAndStack, testEmptiedFileKeepsInstanceAndStack).
- **Evidence:** ICRegistry.cpp:186-195 `try { reloadTargetsAtomically(...); } catch (...) { ...; emit definitionChanged(filePath); throw; }`. ICRegistry.cpp:211-233 has no try. Workspace.cpp:665 calls it with no handler. In a session the same throw is caught by Application::guardedSlot in onFileChanged (ICRegistry.cpp:107-124). The tests at TestICRegistry.cpp:940-1022 cover only the session. The run that would show it: save a document with a file-backed IC, writeBytes(path, "not a circuit"), then WorkSpace::load the document (expect an exception today).
- **Fix:** In reloadChangedFileCopies, treat a reload that throws as during a session: keep the copy's definition and report the failure (catch Pandaception per file, as the guarded slot does), so the document opens. Add a reopen-with-corrupt-file probe.
- **Verifier:** In ICRegistry.cpp:186-195, reloadFile rethrows after its rollback (`catch (...) { ...; emit definitionChanged(filePath); throw; }`). reloadChangedFileCopies (:211-233) has no try, and WorkSpace::load calls it at Workspace.cpp:665 with no handler. The throw leaves WorkSpace::load(fileName), and WorkspaceManager::loadPandaFile (WorkspaceManager.cpp:300-310) clears the stack, closes the tab and rethrows. So a document whose IC file was corrupted or emptied after the save does not open, although IC::loadState had already loaded its good copy. In a session the same failure is caught by guardedSlot in onFileChanged, and the instance and stack are kept (testCorruptFileKeepsInstanceAndStack, testEmptiedFileKeepsInstanceAndStack). §2.6 says a changed file comes in 'as the same undoable reload as during a session'. No reopen-with-corrupt-file test exists. The ledger's F-11 covers only the session.
- **Corrected fix:** In reloadChangedFileCopies, catch a reload's failure per file, as the session does: the rollback already keeps the copy's definition. Report it to the user without aborting the open (collect the messages and show them after the load, or route them through the same reporting guardedSlot uses), and leave the exception inventory rows in step. Add a probe that saves, writes 'not a circuit' to the IC file, reopens, and asserts the document opens with the copy's definition.

### HIST-2 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:24`, commit `66abca3c8`
- **Quote:** Saved payloads changed: 368 golden payloads, the backward-compatibility files among them. Every changed string in them is a dropped " [...]" suffix, the clock frequency or LED colour; header.bin is unchanged.
- **Problem:** 66abca3c8 changes 410 payload goldens, not 368. 42 of them hold no " [" at all, so none of their changes is a dropped suffix. They change because an unlabelled boundary element's header pin name now takes the element's type name (the F-21/C-10 fallback folded into this commit). That cause is not named in the message or in the P4.4 row ("Goldens: 368 saved payloads changed ... every change is a dropped '[...]' suffix"), which breaks the rule that every golden change is named by its cause.
- **Evidence:** `git show --name-only --format= 66abca3c8 | grep -c .payload` gives 410. A script checks each payload's old and new bytes for UTF-16BE " [": 346 drop it, 22 still hold it, and 42 never held it. The 42 are display-3bits and display-4bits under every BackwardCompatibility version and Examples (+128 bytes each), plus v1.8-beta/simples and v4.0.0-rc/simples (+22 bytes each). String diff of Examples/display-3bits.payload: `- G (middle)` becomes `+Display7 G (middle)`, and likewise for all 8 segments. String diff of v4.0.0-rc/simples.payload: `inputLabels` gains `+InputButton`. These are header (inputLabels/outputLabels) names.
- **At the tip:** The commit message is unchanged history; the P4.4 row at 05-semantics still says 368 with every change a dropped suffix.
- **Fix:** Name the second cause and the true count (410: 368 suffix drops, 42 header names of unlabelled boundary elements taking the type name) in 66abca3c8's message and in the P4.4 row.
- **Verifier:** `git show --name-only --format= 66abca3c8 | grep -c '\.payload$'` gives 410. I classified each payload by whether its old and new bytes hold UTF-16BE ' ['. 346 drop it, 22 hold it before and after, and 42 never held it. The 42 are display-3bits and display-4bits under every BackwardCompatibility version and Examples (+128 bytes each), plus v1.8-beta/simples and v4.0.0-rc/simples (+22 bytes each). A string diff of Examples/display-3bits.payload shows outputLabels ' G (middle)' becoming 'Display7 G (middle)', and the same for all 8 segments. v4.0.0-rc/simples gains 'InputButton' in inputLabels. These come from the type-name fallback for unlabelled boundaries (F-21/C-10), which was folded into 66abca3c8. The commit message ('368 golden payloads ... Every changed string ... is a dropped " [...]" suffix') and the P4.4 row ('368 saved payloads changed ... every change is a dropped "[...]" suffix') name neither the count nor this cause. F-29's '368 exact' was measured before the fold, so the ledger does not already record this. The ledger at 05-semantics is identical to 04-ics-and-format.

### PINS-02 (confirmed; medium; format; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:150`
- **Quote:** const bool keepNames = !slim || (element.elementType() == ElementType::IC);
  ...
          if (keepNames) {
              tempMap.insert("name", port->name());
- **Problem:** A portable file, the document on disk, still writes every IC pin's shown name. After 66abca3c8 that is the derived name evaluated in the current interface language: a display segment pin gives 'Display7 A (' + translate("top") + ')'. So a document holding an IC whose circuit has a display saves interface-language text, and the same document saved under two languages gives different bytes. Several records claim otherwise: 66abca3c8's subject and body ('no pin name saved in the interface language', 'a file holds no name in the interface language'); plan §2.4 ('portable streams hold no port names for any element'); the release notes ('The saved file still holds the source-language name'). The planned test 'a portable save holds no pin name' does not exist: testSavedHeaderHoldsNoInterfaceLanguage checks only the header's outputLabels. The writing predates the branch, but this commit's stated goal leaves it in place.
- **Evidence:** At 04, ElementSerializer.cpp:150 and :163/:184 write `port->name()` for IC ports when slim (PortableFile) is true. Port::name() returns `m_nameSource()` (Port.cpp:178), which for a display pin is the DisplaySegments.cpp:29 lambda calling QCoreApplication::translate. Golden v100.0/display-4bits-counter.payload at 04 holds the IC port entries `'name', 'Display7 D (bottom)', 'name', 'Display7 A (top)'` (py/find.py), in English only because the suite has no translator. RELEASE_NOTES.md:223: 'The saved file still holds the source-language name.' `git grep -n 'portable save\|holds no pin name' 04-ics-and-format -- Tests` finds no test. Probe that settles it: under TestICUnit's TagTranslator, save a WorkSpace that holds an IC of saveDisplayCircuit() and search the decompressed payload for '_T'.
- **Fix:** Write no name for IC ports in PortableFile streams, as for other elements: the load names every pin from the circuit. Or write port->sourceName(). Add the planned probe that a portable save under a translator holds no '_T'. Correct the release-note line.
- **Verifier:** At 04, ElementSerializer.cpp:118 has `slim = (purpose == PortableFile)`, and :150 `keepNames = !slim || (element.elementType() == ElementType::IC)`. Lines :163/:184 then write `port->name()`, which is `m_nameSource()` (Port.cpp:178). For an IC pin this is the ICLoader.cpp:63-66 lambda, which evaluates the boundary port's translated name. I decoded Tests/Integration/SavedPayload/BackwardCompatibility/v100.0/display-4bits-counter.payload at 04. It holds the IC port entries 'name' -> 'Display7 G (middle)', 'Display7 A (top)' and so on, separate from the header's outputLabels. They are English only because the suite has no translator. Records that say otherwise: 66abca3c8's subject and body ('a file holds no name in the interface language'), RELEASE_NOTES.md:223 ('The saved file still holds the source-language name') and plan §2.4 ('portable streams hold no port names for any element ... a portable save holds no pin name'). `git grep` finds only testSavedHeaderHoldsNoInterfaceLanguage (TestIC.cpp:579-600), which checks just the header's outputLabels; the planned portable-save probe does not exist. The writing predates the branch, but the commit claims to fix it and does not. Unchanged at 05-semantics.
- **Corrected fix:** Write port->sourceName() for IC ports in PortableFile streams. That is the minimal fix: an older release still finds a name, and the sub-circuit load renames every pin anyway. Dropping the name, as §2.4 says, needs a check that 5.2's reader handles an IC port entry with no name. Either way the payload goldens with IC pins change and must be named by this cause. Add the planned probe: under TagTranslator, save a WorkSpace holding an IC of saveDisplayCircuit() and assert the payload holds no '_T'. Correct RELEASE_NOTES.md:223.

### PINS-06 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:24`, commit `66abca3c8`
- **Quote:** Goldens: 368 saved payloads changed (`TestFiles`, `testSavedPayload`, which includes the backward-compatibility files); every change is a dropped "[...]" suffix (the clock frequency or LED colour), checked by comparing each payload's strings with the old ones
- **Problem:** The P4.4 row and commit 66abca3c8's message ('Saved payloads changed: 368 golden payloads ... Every changed string in them is a dropped " [...]" suffix') do not describe what the commit changes. The F-21/C-10 fix (an unlabelled boundary takes its type's name; a single-pin element drops its port name) was folded into this commit, but the count and the cause were not updated. 410 payloads change, not 368. 42 of them have no suffix at all; for example, the display goldens change ' A (top)' to 'Display7 A (top)'. 409 of the 410 gain strings that are not a suffix-stripped old string: unlabelled boundaries become 'InputSwitch', 'Clock', 'InputButton', 'Led', 'Display7 ...', and ' 1 [White]' becomes 'Led', dropping the LED port name '1' as well as the colour. Each golden change must be named by its cause. F-29's '368, 368 exact' is stale for the same reason.
- **Evidence:** `git diff --name-only 66abca3c8^ 66abca3c8 | grep payload | wc -l` gives 410. py/cnt.py on 66abca3c8^ vs 66abca3c8 gives `string-multiset-diff 410 same 0 Counter({'added-not-prefix': 409, 'suffix': 368, 'nosuffix': 42})`. py/cat.py gives, among others: 508 '+Led', 420 '- 1 [White]', 226 '+Clock', 212 '+InputSwitch', 23 '+InputButton', 126 each '- G (middle)' becoming '+Display7 G (middle)'. v1.8-beta/simples.payload: removed {}, added {'InputButton': 1}.
- **At the tip:** The commit message cannot change without a rewrite. The ledger row is unchanged at 05-semantics.
- **Fix:** Correct the P4.4 row and F-29 to 410 payloads, naming both causes: the dropped header suffix, and the header now naming pins as the pins do (the type name for an unlabelled boundary, no port name for a single pin). If history is rewritten again, reword the commit message.
- **Verifier:** `git diff --name-only 66abca3c8^ 66abca3c8 | grep -c payload` gives 410. I wrote my own QString scanner, which pairs QDataStream UTF-16BE length prefixes and compares string multisets per file (scratch py/cmp.py). It gives files 410: 368 with a ' [...]' suffix removed, 42 with none, and 409 that gain a string not explained by a stripped suffix. The top changes are +Led 508, '- 1 [White]' 420, +Clock 226, +InputSwitch 212, '- A (top)' to '+Display7 A (top)' 126 each, and 'Q 1 [White]' to 'Q'. v1.8-beta/simples.payload changes as removed {} and added {'InputButton': 1}. So the P4.4 row's '368 saved payloads changed ... every change is a dropped "[...]" suffix' and the commit message are wrong. The F-21/C-10 fix folded into this commit (type-name fallback, no port name for a single pin) changed the goldens without being named. F-29's '368, 368 exact' is stale for the same reason. The ledger is unchanged at 05-semantics.

### PLAN-03 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:33`
- **Quote:** Goldens: 410 saved payloads changed, 362 of them gaining the `inputOrder` and `outputOrder` keys and 48 changed in value only (ICComponents 30, Examples 7, BackwardCompatibility/v100.0 7, Fixtures 3, Perf 1; a payload gains the keys when its new strings hold them and its old ones did not
- **Problem:** The golden cause split is wrong. All 410 payloads changed by 9f1f197a6 gain both keys, and none of their parents holds either. The commit message ("each of the 410 gains the two order keys") is right and the ledger row contradicts it. The validation record's F-29 split (341/69) is wrong too. Saving always writes both keys (Workspace.cpp:473-474), so no payload can be "value only". For example, all four Perf payloads gain inputOrder, while the row counts "Perf 1" as value only.
- **Evidence:** A Python scan over `git show --name-only 9f1f197a6` (.payload files), checking for UTF-16BE "inputOrder" and "outputOrder" in `git show 9f1f197a6^:<f>` and `git show 9f1f197a6:<f>`, gives Counter({(False, True, False, True): 410}). A second scan that also inflates every nested zlib stream of the parents gives Counter({False: 410}). A string diff of Perf/ic_heavy.payload shows `+inputOrder +65536 +131072 ... +outputOrder`. 9f1f197a6:App/Scene/Workspace.cpp:473-474 always assign metadata["inputOrder"] and metadata["outputOrder"].
- **At the tip:** LEDGER_04 unchanged in 04-ics-and-format..05-semantics.
- **Fix:** State that all 410 payloads gain both keys, and that the other changes are the snapped positions and one text golden. Correct F-29's note.
- **Verifier:** I re-ran the scan myself over the 410 .payload files of `git show --name-only 9f1f197a6`, testing the parent and the commit for UTF-16BE "inputOrder" and "outputOrder". Result: Counter({(False, True, False, True): 410}). Every payload gains both keys and no parent holds either. A deeper scan that also inflates the parents' zlib streams gives Counter({False: 410}). This matches the commit message ("each of the 410 gains the two order keys") and contradicts LEDGER_04:33's "362 ... and 48 changed in value only". It also contradicts the outcome note (:269, "F-29 ... re-measured: 362 and 48") and the verification line (:173) that cites P4.12's row as the payload split. 9f1f197a6:App/Scene/Workspace.cpp always assigns both keys (04 tip: Workspace.cpp:489-490 `metadata["inputOrder"] = ...; metadata["outputOrder"] = ...;`), so no payload saved after the commit can lack them.
- **Corrected fix:** Rewrite P4.12's golden note to say all 410 payloads gain both keys. Name the remaining differences as the snapped positions, plus the one text golden (wireless_passthrough). Correct F-29's outcome note (:269) and drop the 362/48 split.

### PLAN-04 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:24`
- **Quote:** Goldens: 368 saved payloads changed (`TestFiles`, `testSavedPayload`, which includes the backward-compatibility files); every change is a dropped "[...]" suffix (the clock frequency or LED colour)
- **Problem:** Commit 66abca3c8 changes 410 payloads, not 368. 42 of them hold no " [" suffix in the parent at all. They change because an unlabelled boundary now takes its type's name (the F-21/C-10 fix folded into this commit), for example outputLabels " G (middle)" becoming "Display7 G (middle)", and v1.8-beta/simples gaining "InputButton". Those 42 goldens are not named by their cause in the row or the commit message, which repeats "368 golden payloads ... Every changed string in them is a dropped \" [...]\" suffix". The plans' rules require every golden change to be named by its cause.
- **Evidence:** `git show --name-only --format= 66abca3c8 | grep -c '\.payload$'` prints 410. A Python classification on the parent: 346 have the suffix only before, 22 before and after, and 42 never (all display-3bits/display-4bits files across the BackwardCompatibility versions and Examples, plus two simples.payload). A UTF-16 string diff of Examples/display-3bits.payload shows `- G (middle)` / `+&Display7 G (middle)`, and v1.8-beta/simples.payload shows `+InputButton`.
- **At the tip:** Ledger and commit unchanged at 05-semantics.
- **Fix:** Correct the row to 410, and name the second cause (the type-name fallback for unlabelled boundaries, 42 payloads plus the others it touches).
- **Verifier:** `git show --name-only --format= 66abca3c8` lists 410 .payload files, not 368. I classified each with my own QDataStream string extractor, looking for " [" strings before and after: 346 have the suffix only before, 22 before and after, and 42 never. The 42 are every display-3bits/display-4bits payload across the BackwardCompatibility versions and Examples, plus v1.8-beta/simples and v4.0.0-rc/simples. String diffs: Examples/display-3bits.payload changes `- G (middle)` to `+Display7 G (middle)` (each segment), and v1.8-beta/simples.payload gains `+InputButton`. That is the type-name fallback for unlabelled boundaries (F-21/C-10, folded into this commit), not a dropped suffix. Both the commit message ("368 golden payloads ... Every changed string in them is a dropped \" [...]\" suffix") and LEDGER_04:24 miss this second cause, against the rule that every golden change is named by its cause.
- **Corrected fix:** Correct P4.4's row (and the commit message on the next rewrite) to 410 payloads. Name the second cause: an unlabelled boundary takes its type's name (F-21/C-10). It accounts for the 42 suffix-free payloads and may also touch some of the 368.

### PLAN-05 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:34`
- **Quote:** The expected failures that remain hold four defects the probes found (D6, D7, D-S1, D-C12); none is fixed here, and D5 is fixed by P4.5.
- **Problem:** P4.13's row contradicts the ledger's own defects section and the tip. D6 is fixed (P4.6), D7 is fixed (P4.2a), and D-S1 and D-C12 never had a code mark (F-08). The ledger says "Plan 4 leaves no expected failure of its own" (line 93), and the only QEXPECT_FAIL at the tip is TestPortReaders. The same row cites "35 mutations on the App code, 5A", but no "5A" label exists in the mutation table. F-06 flagged this, and the outcome section lists F-06 as "fixed in the records".
- **Evidence:** `git grep -n QEXPECT_FAIL 04-ics-and-format -- Tests` finds only Tests/Unit/Common/TestPortReaders.cpp:131. LEDGER_04:93: "Plan 4 leaves no expected failure of its own: D6 is fixed (P4.6), D7 is fixed (`a0b27c6b9`), and D-S1 and D-C12 were fixed on plan 2 ...; no code mark existed for them here." Mutation table lines 108-146 label only `(5B)`.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Rewrite P4.13's note to say no expected failure remains, that D6/D7 are fixed on plan 4 and D-S1/D-C12 on plan 2, and drop "5A" or label the table.
- **Verifier:** LEDGER_04:34 (P4.13) reads "The expected failures that remain hold four defects the probes found (D6, D7, D-S1, D-C12); none is fixed here". The same ledger's defects section (:93) says D6 is fixed (P4.6), D7 is fixed (a0b27c6b9), and D-S1/D-C12 were fixed on plan 2 with no code mark, and rows :97-102 agree. `git grep -n QEXPECT_FAIL 04-ics-and-format -- Tests` finds only Tests/Unit/Common/TestPortReaders.cpp:131. "5A" appears nowhere in PLAN_04 or LEDGER_04 except this row. The probe list (:86) and the mutation table (:145-146) label only 5B. The outcome lists F-06 as "fixed in the records", but only the count changed (19 to 35) and "5A" stayed.
- **Corrected fix:** Rewrite P4.13's note: no expected failure of plan 4's remains. D6 (P4.6) and D7 (P4.2a) are fixed on plan 4, and D-S1/D-C12 on plan 2 (f79df06ab, 9462a490a). Replace "5A" with a label the table uses, or with "35 mutations on the App code".

### PLAN-06 (confirmed; medium; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:237`
- **Quote:** The origin check in the preview guard is defence-in-depth: no element reaches it, since a NaN origin also gives a NaN width, which the size check already catches.
- **Problem:** The release note contradicts the code comment, the P4.3 row and the review outcome. They say a line or a text at a NaN position has a finite size, so only the origin check refuses it, and that testGeneratePreviewPixmapWithANaNOriginIsNoOp fails with the check removed (F-17).
- **Evidence:** 04-ics-and-format:App/Element/ICRenderer.cpp:66-67 "The origin is checked too: a line or a text at a NaN position has a finite size, so a check of the size alone passes it." LEDGER_04:23 (P4.3): "a line at a NaN x, whose size is finite, so only the origin check refuses it ... the origin check removed (F-17) fails `testGeneratePreviewPixmapWithANaNOriginIsNoOp` (1 failed)". LEDGER_04:268 says the same.
- **At the tip:** Plan 4's release-notes section unchanged at 05-semantics.
- **Fix:** Replace the sentence: the origin check refuses a line or text item at a NaN position, whose size stays finite.
- **Verifier:** RELEASE_NOTES.md:237-238 at 04 says the origin check is defence-in-depth that no element reaches. ICRenderer.cpp:66-67 says "a line or a text at a NaN position has a finite size, so a check of the size alone passes it." The P4.3 row (LEDGER_04:23) says testGeneratePreviewPixmapWithANaNOriginIsNoOp uses a line at a NaN x that only the origin check refuses, and that removing the check fails it (F-17). The outcome (:268) says the same. The note repeats the superseded F-18 reading (:234, "For Elements the size check returns first"), which the later fix reversed. Unchanged at 05-semantics (RELEASE_NOTES.md:237).
- **Corrected fix:** Replace the sentence: the preview guard also checks the origin, since a line or a text at a NaN position keeps a finite size, and a test covers it (testGeneratePreviewPixmapWithANaNOriginIsNoOp).

### RELOAD-2 (confirmed; medium; test; at the tip: live)

- **Where:** `Tests/Integration/TestICInline.cpp:2053`
- **Quote:** QCOMPARE(ic->inputSize(), origPorts.first);
- **Problem:** P4.14's seam probe says "the first must come back to the old definition", but it checks only port counts and the blob name. Element::loadState restores those from the snapshot even when IC::loadState skips the circuit. That skip does happen: WorkSpace::saveChildICBlob calls rollbackElements while the registry still holds the new blob, and only restores the old blob afterwards. The first target's `m_loadedBlobSnapshot` is the new blob (IC.cpp:352) and the registry's bytes are also the new blob, so `blobUnchanged` is true and the old circuit is never reloaded. The rolled-back target is left with simple_and's 2-in/1-out ports around chain_c's 1-input NOT circuit, and the probe passes. The ledger counts this probe as the check of the rollback (P4.14, mutations seam-rollback-*). In production the path is reached only through the seam, as the LCOV note at ICRegistry.cpp:469 says, so the defective rollback order predates the branch and is latent.
- **Evidence:** Read at 04-ics-and-format:
  - App/Scene/Workspace.cpp:939 `m_scene.icRegistry()->setBlob(targetBlobName, blob);`, :951 `ICRegistry::rollbackElements(updated, oldData, &m_scene);`, :952 `m_scene.icRegistry()->setBlob(targetBlobName, oldBlob);` (rollback before the registry is restored).
  - App/Element/IC.cpp:220 `blobBytes = context.blobRegistry->value(name)`; :231-236 `blobUnchanged = (m_blobName == name) && (m_loaded || m_circuitAdopted) && (m_loadedBlobSnapshot == blobBytes)` skips `loadFromBlob`.
  - IC.cpp:352 `m_loadedBlobSnapshot = blob;`. Scene.cpp:256 uses the live registry.
  - ElementSerializer.cpp:478 `element.m_ports.addPort(name, false);` (ElementPorts.cpp:54: "No max-size guard"); this puts the second input back.
  - Fixtures (generate_inline_ic_fixtures.py:11,14): simple_and has 2 InputSwitches, chain_c 1 (NOT).
  Run that settles it: add `QCOMPARE(ic->definitionFileBytes()...)`, or compare a simulated output or the preview against an untouched IC, to testSaveChildICBlobFailureAtALaterTargetRollsBackTheEarlierOnes, then run `./build/test_wiredpanda TestICInline testSaveChildICBlobFailureAtALaterTargetRollsBackTheEarlierOnes`. Predicted: the first target's circuit is chain_c.
- **At the tip:** Workspace.cpp and TestICInline.cpp are unchanged in 04-ics-and-format..05-semantics.
- **Fix:** In saveChildICBlob's catch, restore the old blob before rollbackElements (or clear the skip, for example by resetting m_loadedBlobSnapshot, on the updated targets). Make the probe check the circuit, not only the ports: compare the definition or blob each target holds, or a simulated output that differs between simple_and and chain_c.
- **Verifier:** The quote is exact at TestICInline.cpp:2053. Workspace.cpp:939 sets the new blob, :951 runs rollbackElements(updated, oldData) and :952 restores oldBlob, in that order. In the rollback, IC::loadState takes the exactMatch branch, and blobBytes is the registry's value, which is still chain_c (IC.cpp:220). The first target's m_loadedBlobSnapshot is also chain_c (IC.cpp:352, set by loadFromBlob), and m_loaded is true (ICLoader.cpp:400). So blobUnchanged is true and loadFromBlob(andBlob) never runs. Element::loadState rebuilds the ports from the snapshot regardless: ElementSerializer.cpp:478 addPort with no max guard re-adds the second input, and removeSurplus does nothing. The rolled-back target therefore shows simple_and's 2-in/1-out ports and blob name around chain_c's circuit, and every check at :2048-2055 passes. The seam-rollback-elements-removed mutation catches only a missing rollback, not this ordering. The ledger has no row for it. In production this is latent, because every target gets the same bytes (the LCOV note at rollbackElements), so it is reached only through the seam. The ordering defect itself predates the branch (45bcf163e); the probe that counts it as checked is the branch's (76c8b225d). It would self-heal on the next UpdateCommand, because the registry then differs from m_loadedBlobSnapshot.
- **Corrected fix:** In saveChildICBlob's catch, call setBlob(targetBlobName, oldBlob) before ICRegistry::rollbackElements. The probe should then compare each target's circuit, not only its ports and name: for example its internal element count or types against an IC loaded from andBlob, or a simulated output that differs between AND and NOT.

### SHARED-2 (confirmed; medium; bug; at the tip: live)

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

### SHARED-3 (confirmed; medium; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:166`, commit `a0b27c6b9`
- **Quote:** // A deleted file takes its watch with it, so its directory is watched for the file's return
      if (!QFileInfo::exists(filePath)) {
          m_absentFiles.insert(filePath);
- **Problem:** A deleted nested file loses its watch for good. The absent-file handling only covers the file passed to reloadFile(), which for a nested change is the outer file (it exists), never the nested file that was deleted.

  The outer reload then throws, because the inner IC's file is not found, and reloadFile() rethrows at :194 before the loop that re-watches nested files (:201-206). The nested file therefore ends up:
  - without a watch (the comment at :166 says a deletion removes it),
  - not in m_absentFiles,
  - with its directory unwatched.

  When the file is recreated, with the same or different content, nothing reloads, and later edits are never seen for the rest of the session. The outer instance keeps the old inner circuit while the disk differs.

  The own-file case is handled: testDeletedFileKeepsInstanceAndStack shows a deleted and recreated own file reloading. The nested case added by a0b27c6b9 has no equivalent path or test.
- **Evidence:** Read 04-ics-and-format:App/Scene/ICRegistry.cpp:
  - :111 skips the bytes check when the file is gone.
  - :121-123 call reloadFile() for each entry of filesToReload(leaf), which is [outer] when only outer nests the leaf (:147-151).
  - :166-173 test `QFileInfo::exists(filePath)` for outer only.
  - :189-195 `catch (...) { ...; throw; }`.
  - :201-206 is the re-watch, which is never reached after the throw.
  - :235-255 onDirectoryChanged() acts only on m_absentFiles.
  ICLoader.cpp:144-146 throws `"%1 not found."` for a missing inner file when nothing is carried.
  TestICRegistry.cpp at the tip has no test that deletes a nested file (grep of QFile::remove: only :892, :915, :1449 and :1800; :1800 deletes before open, not during a session).
  Not run. Probe: outer nests leaf; remove leaf and report it; save leaf again with 1 input; wait. The inner IC never reaches 1 input.
- **At the tip:** ICRegistry.cpp is unchanged in 04-ics-and-format..05-semantics.
- **Fix:** In onFileChanged(), when filePath no longer exists, add it to m_absentFiles and watch its directory, whatever filesToReload() returns. Or move the absent-file handling out of reloadFile() into onFileChanged(), keyed on the reported path. Add a probe for a nested file deleted and recreated in a session.
- **Verifier:** The claim holds. With leaf deleted and nested only by outer:
  - onFileChanged skips the bytes check (:111). filesToReload(leaf) is [outer] (:147-151), and reloadFile(outer) runs its absent-file branch (:167-173) only for outer, which exists.
  - The reload throws. Outer's deserializeAndLoad builds the inner IC through IC::load (PortableFile context, so carried is empty at IC.cpp:205-212). savedFileCopy finds no copy, because the reload passes no fileCopies. ICLoader::fileBytes returns nullopt, and ICLoader::loadFile throws PANDACEPTION("%1 not found.") at ICLoader.cpp:144-146.
  - reloadTargetsAtomically rolls back and rethrows (:488-491). reloadFile rethrows at :191-194, before the re-watch loop at :201-206.
  - QFileSystemWatcher drops a deleted file's path, as the comment at :166 says. The leaf is now unwatched, not in m_absentFiles, and its directory is unwatched. onDirectoryChanged (:235-255) acts only on m_absentFiles, so recreating the leaf is never seen.

  If the leaf also has its own instance, filesToReload includes it and the own-file branch covers it. So only the nested-only case is broken. TestICRegistry has no in-session deletion of a nested file. testNestedFileGoneKeepsItsCopy and the ledger's F-10 probe cover only opening a document with the nested file already gone. ICRegistry.cpp is unchanged at 05-semantics.
- **Corrected fix:** The reviewer's fix is right. Move the absent-file handling into onFileChanged, keyed on the reported path: when !QFileInfo::exists(filePath), insert it into m_absentFiles and watch its directory, whatever filesToReload() returns. Then run the reloads; reloadFile keeps its own branch for its own path. Also consider catching per file in the filesToReload loop, so one failing outer file does not stop the other nesting files from reloading. Add a TestICRegistry probe: outer nests leaf; remove leaf and report it; recreate leaf with 1 input; the inner IC reaches 1 input.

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

### BUILD-01 (confirmed; low; test; at the tip: live)

- **Where:** `CMakeLists.txt:1065`, commit `6d41176f7`
- **Quote:** add_test(NAME TestICDefinition COMMAND test_wiredpanda TestICDefinition WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME TestICPreviewCache COMMAND test_wiredpanda TestICPreviewCache WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
- **Problem:** The two new test classes are registered in three of the four places CLAUDE.md requires (sources, runner, add_test plus ALL_TESTS) but in no label list. CLAUDE.md:167 says: 'an add_test line and the label list in CMakeLists.txt (without the label, ctest -L skips it)'. `ctest -L unit` therefore runs neither class. CI is unaffected because it selects with -LE gui.
- **Evidence:** `git grep -n "TestICRegistry\|TestICDefinition\|TestICPreviewCache" 04-ics-and-format -- CMakeLists.txt` returns only :1065, :1066, :1067 (add_test) and :1250 (ALL_TESTS). None of the LABELS foreach lists (:1100-1193) names them. Introduced by 6d41176f7 (TestICDefinition) and 2b1a19761 (TestICPreviewCache). Neighbours TestICRegistry and TestICUnit are also unlabelled, but that predates the branch.
- **At the tip:** 05-semantics:CMakeLists.txt:1073-1074 add_test and :1259 ALL_TESTS only; still no LABELS entry.
- **Fix:** Add TestICDefinition and TestICPreviewCache to a `unit` LABELS foreach, for example 'Element and Component Unit Tests' (CMakeLists.txt ~1146-1152). Optionally label the pre-existing unlabelled TestICRegistry and TestICUnit too.
- **Verifier:** `git show 04-ics-and-format:CMakeLists.txt`: TestICDefinition and TestICPreviewCache appear only in add_test (:1065, :1066) and ALL_TESTS (:1250). No `set_tests_properties ... LABELS` foreach names them, and the ALL_TESTS loop (:1259) sets only FIXTURES_SETUP. CLAUDE.md:169 at 04 requires 'an add_test line and the label list in CMakeLists.txt (without the label, ctest -L skips it)'. The ledger has no record of it. For context: a script over the file finds 68 of 239 add_test names unlabelled, among them the pre-existing TestICRegistry and TestICUnit, so the gap is long-standing, but the two classes this branch adds break the stated rule. At 05-semantics the CMakeLists diff adds labels only for the new TestRandomCircuit/TestReference* classes; these two are still unlabelled.
- **Corrected fix:** Add TestICDefinition and TestICPreviewCache to a `unit` LABELS foreach, for example the 'Element and Component Unit Tests' list (:1146-1152), in the commits that add them (6d41176f7 and 2b1a19761), or in a fold. Labelling TestICRegistry/TestICUnit is optional, since that gap predates the branch.

### BUILD-04 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:469`, commit `81636b9ba`
- **Quote:** elm->load(stream, ctx); // LCOV_EXCL_LINE — reloadTargetsAtomically()'s three current callers (onFileChanged/embedICsByFile/extractToFile) all apply the SAME file or blob bytes to every target in a batch
- **Problem:** The comment names onFileChanged as a caller of reloadTargetsAtomically. Since 81636b9ba the call is in reloadFile (:190), which both onFileChanged and the new open-time reloadChangedFileCopies reach. onFileChanged no longer calls reloadTargetsAtomically.
- **Evidence:** `grep -n reloadTargetsAtomically App/Scene/ICRegistry.cpp` at the tip: calls at :190 (inside reloadFile, `void ICRegistry::reloadFile` introduced by 81636b9ba per `git log -S`), :396 (embedICsByFile) and :447 (extractToFile). onFileChanged (:95-122) calls filesToReload/reloadFile only.
- **At the tip:** 05-semantics:App/Scene/ICRegistry.cpp still contains the text (grep -c gives 1). The file is unchanged since 04.
- **Fix:** Name the callers as reloadFile/embedICsByFile/extractToFile.
- **Verifier:** ICRegistry.cpp:469 at 04 reads `elm->load(stream, ctx); // LCOV_EXCL_LINE — reloadTargetsAtomically()'s three current callers (onFileChanged/embedICsByFile/extractToFile) ...` (quote exact). The call sites of reloadTargetsAtomically at 04 are :190 (inside reloadFile), :396 (embedICsByFile) and :447 (extractToFile). onFileChanged (:95-123) calls only filesToReload/reloadFile, and reloadFile is also reached from reloadChangedFileCopies (:233) on open. Ledger F-03 records that the move of the call from onFileChanged into reloadFile happened at 81636b9ba, which made the comment stale. The count 'three' is still right and the reasoning (same bytes for every target in a batch) still holds for reloadFile. Only the first name is wrong. ICRegistry.cpp is unchanged between 04-ics-and-format and 05-semantics (git diff --stat empty).
- **Corrected fix:** Name the callers reloadFile/embedICsByFile/extractToFile. Optionally note that reloadFile is reached from both the watch and the open.

### EMBED-03 (confirmed; low; format; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:56`, commit `52f4cf000`
- **Quote:** const QByteArray &read = scene.icRegistry()->cachedFileBytes(file);
- **Problem:** A nested file's copy stores the outer IC's bytes for it (`read.value(nested)`). Its hash, however, comes from the registry's cache of that path, and for a file that only an outer IC nests the cache is never refreshed after a change.

  Why the cache stays stale: filesToReload() adds the changed file itself only when it has its own instances or nothing nests it (ICRegistry.cpp:148). reloadFile() invalidates only the file it reloads (:159). The post-reload watchFile(nested) (:201-205) keeps the entry because cachedFileBytes() reads only when the path is absent (:48).

  Result: after a nested file changes in a session, saving writes copy = new bytes but hash = SHA-256(old bytes). Every open with the file as saved then reloads the outer IC, adding an undo step and leaving the document modified, until a save from a fresh session corrects the hash.
- **Evidence:** Traced at 04-ics-and-format:
  1. Scene.cpp:166-169 caches the leaf's bytes when the outer IC is added (watchFile → cachedFileBytes).
  2. The leaf is rewritten. onFileChanged (ICRegistry.cpp:111-123) sees bytes ≠ cache, and filesToReload(leaf) returns only [outer] (:146-152).
  3. reloadFile(outer) invalidates the outer file only (:159). The outer's internal IC has no fileCache (setFileCache only at Scene.cpp:163), so it reads the new leaf from disk, and m_filesRead[leaf] becomes the new bytes.
  4. watchFile(leaf) (:204) leaves the old cache entry.
  5. Save: copyOf (Workspace.cpp:54-58) packs bytes = new with hash = fileHash(old).
  6. Reopen: reloadChangedFileCopies (:224-229) computes hash(new on disk) ≠ saved → reload.

  No test covers a nested change in a session followed by a save and a reopen. Settling run: testUndoOfANestedFilesReloadRestoresIt without the undo, then save, reopen, and `QVERIFY(!reopened.scene()->undoStack()->canUndo())`. Read: fails.
- **At the tip:** Workspace.cpp and ICRegistry.cpp are unchanged at 05-semantics.
- **Fix:** Make reloadFile() (or onFileChanged) invalidate and re-read the cache entry of the changed file itself even when only nesting files reload. For example, call invalidate(filePath) in onFileChanged before the filesToReload() loop. Add the probe above.
- **Verifier:** Traced at 04-ics-and-format.
  1. Scene::addItem (Scene.cpp:165-170) calls watchFile for every nested file, which fills m_fileCache[leaf].
  2. onFileChanged(leaf): the bytes differ from the cache. filesToReload (ICRegistry.cpp:143-153) returns only the nesting outer file when the leaf has no top-level instances.
  3. reloadFile(outer) invalidates only the outer path (:159).
  4. The outer's inner IC has no file cache, since setFileCache is called only in Scene::addItem, so loadFileDirectly reads the new leaf from disk and records it in m_filesRead (ICLoader.cpp:225-229).
  5. watchFile(leaf) afterwards (:201-205) calls cachedFileBytes, which only fills an absent entry (:48), so the stale bytes stay.
  6. The only cache removals are invalidate() in reloadFile and nowhere else (`git grep -n "invalidate(\|m_fileCache"` shows only ICRegistry.cpp:48/51/62/67/114/115/159).
  7. On save, copyOf (Workspace.cpp:54-58) packs read.value(leaf), the new bytes, with fileHash(cache[leaf]), the old bytes. On reopen with the file unchanged, reloadChangedFileCopies sees hash(disk) ≠ saved hash and reloads, pushing an undo step.

  Not in the ledger: F-01 covers only the top-level case. Unchanged at 05-semantics.
- **Corrected fix:** Refresh the registry's read of the changed path itself. In onFileChanged, once the comparison fails, call invalidate(filePath) before reloading the nesting files. The post-reload watchFile(nested) then re-reads it, so the saved hash is the file as last read, as F-01 intends. Do not hash the copy's bytes instead: after an undone reload the hash must deliberately differ from the copy (testReopenAfterGrowingUndoKeepsTheRestoredDefinition). The same refresh fixes EMBED-04.

### EMBED-06 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:76`, commit `81636b9ba`
- **Quote:** m_fileWatcher.addPath(filePath);
- **Problem:** A document opened with an IC file (or a nested file) gone now opens from the copy. This state is new with this branch; before, the open failed.

  Scene::addItem then calls watchFile(), which tries to watch a path that does not exist and does nothing else. It does not insert the path into m_absentFiles or watch its directory. A deleted file during a session is handled differently: reloadFile does both (ICRegistry.cpp:166-172, "A deleted file takes its watch with it, so its directory is watched for the file's return").

  So when the file comes back (restored from a backup, a git checkout, or a sync), the session never reloads it. The IC keeps the copy until the document is reopened.
- **Evidence:** ICRegistry.cpp:70-77 at 04: `cachedFileBytes(filePath); if (!m_fileWatcher.files().contains(filePath)) { m_fileWatcher.addPath(filePath); }`. m_absentFiles is written only at :168 (in reloadFile), and onDirectoryChanged (:236-255) acts only on m_absentFiles. Scene.cpp:165-170 calls watchFile for the file and each nested file. testReopenMissingFileKeepsTheCopy (TestICRegistry.cpp:1432) does not restore the file.

  Settling run: after `reopened.load(savedPath)` with the file removed, `saveSwitchesToLeds(path, 1)` and wait for definitionChanged. Read: no signal.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** In watchFile(), when the file does not exist, insert it into m_absentFiles and watch its directory, as reloadFile() does.
- **Verifier:** At 04-ics-and-format, watchFile (ICRegistry.cpp:70-77) calls cachedFileBytes, which warns and caches nothing for a missing file, then m_fileWatcher.addPath(filePath). For a nonexistent path addPath fails, and nothing else follows.

  m_absentFiles is written only in reloadFile (:166-172), and onDirectoryChanged (:236-255) acts only on m_absentFiles. reloadChangedFileCopies skips a file that cannot be opened (:224-226). So an IC opened from its copy with the file gone has neither a file watch nor a directory watch, and the file's return is never noticed in the session.

  This state is new on this branch: P4.6 made a missing file keep the copy, where before the open failed. Not in the ledger. Unchanged at 05-semantics.
- **Corrected fix:** As proposed: when watchFile finds the file absent, insert it into m_absentFiles and watch its directory, sharing the code reloadFile uses. Add a probe that reopens with the file gone, restores it, and expects definitionChanged plus an undoable reload, or no reload if the restored bytes match the saved hash.

### EMBED-07 (confirmed; low; format; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:57`, commit `81636b9ba`
- **Quote:** return ICLoader::packFileCopy(read.isEmpty() ? QByteArray() : ICLoader::fileHash(read), bytes);
- **Problem:** When the registry holds no bytes for a file (the file was gone when the document opened, so the copy stands), the save writes an empty hash. The saved hash is lost.

  So a document opened with an IC file missing and saved with no edit is not byte-identical to what was opened. When the file returns unchanged, every later open sees hash(file) ≠ "" and reloads, adding an undo step and leaving the document modified, although the file is exactly the copy.

  No winner is defined for the case of an empty hash with the file present. It always reloads.
- **Evidence:** Workspace.cpp:54-58 at 04. ICRegistry.cpp:44-62: cachedFileBytes returns an empty array for a file it cannot open. reloadChangedFileCopies (:224-229) compares `ICLoader::fileHash(file.readAll()) == savedHash`, which an empty savedHash never matches.

  Settling run: testReopenMissingFileKeepsTheCopy, then `reopened.save(second)`, compare second's bytes with savedPath's (they differ in the hash), restore the file with the same bytes, reopen second, and `QVERIFY(!canUndo())`. Read: fails.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Fall back to the copy's own bytes, `ICLoader::fileHash(bytes)`, when the registry holds none, or keep the hash read from the opened document for an IC loaded from a copy, so a save with the file gone writes back the hash it read.
- **Verifier:** At 04-ics-and-format, copyOf (Workspace.cpp:54-58) writes `read.isEmpty() ? QByteArray() : ICLoader::fileHash(read)`. cachedFileBytes returns the static empty array for a file it cannot open (ICRegistry.cpp:49-60). So saving a document opened with an IC file gone (or a nested file gone) writes an empty hash in place of the one it read, and the document saved with no edit is not byte-identical to the one opened.

  When the file comes back unchanged, reloadChangedFileCopies compares fileHash(disk) against the empty hash, never matches, and reloads, adding an undo step and marking the document modified on every open.

  Not in the ledger. The ledger tests a missing file keeping the copy, but not a save in that state. Unchanged at 05-semantics.
- **Corrected fix:** Keep the hash read from the opened document: when the registry holds no bytes for the file, write back the saved hash it was opened with. This needs the copies' hashes kept per file, for example in the registry from WorkSpace::load. Of the reviewer's two options, only this one is correct. Falling back to fileHash(bytes), the copy's own bytes, is wrong after an undone reload: there the saved hash deliberately differs from the copy (it is the file as last read, F-01), and replacing it with the copy's hash would make a later reopen with the file present reload where it should keep the copy.

### EMBED-08 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Element/ICLoader.cpp:517`, commit `52f4cf000`
- **Quote:** SerializationContext context = {.portMap = portMap, .version = definition.version(), .purpose = SerializationPurpose::PortableFile, .contextDir = contextDir, .fallBackOnFailedFiles = true};
- **Problem:** The hover preview re-reads the definition's records with no `fileCopies`. For an IC loaded from a document copy, the preview's nested ICs are read from disk, not from the copies the circuit was built from:
  - With a nested file gone, the preview throws and shows nothing ("The circuit no longer loads ... no preview").
  - After undoing the open's reload, the preview shows the disk's nested definition (its pin count), not the copy's.

  The preview cache key (definition, directory; IC.cpp:369 `ICPreviewCache::preview(m_definition, m_previewContextDir)`) omits which nested bytes the instance uses.
- **Evidence:** ICLoader.cpp:493-529 at 04: the context has no fileCopies, and Pandaception returns `{}`. IC.cpp:369. fileCopies reaches deserializeAndLoad and loadFileDirectly only (:247, :422).

  Settling run: in testNestedFileGoneKeepsItsCopy, add `QVERIFY(!reopenedIC->preview().isNull())`. Read: null.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Give the preview the bytes the instance actually read: for example, carry the instance's m_filesRead as carried files, or the document's copies, into renderPreview's context, and add them to the preview cache key.
- **Verifier:** At 04-ics-and-format, renderPreview (ICLoader.cpp:493-529) builds its context with no fileCopies and no carried files. Its catch returns {} on any Pandaception. fallBackOnFailedFiles covers only pictures and sounds (Serialization.cpp:678). So for an IC built from a document copy whose nested file is gone, the preview is null, and after an undone open-reload it shows the disk's nested definition.

  The cache key in ICPreviewCache::preview (ICPreviewCache.cpp:50-66) is the definition's identity plus the directory. ICDefinition::acquire (ICDefinition.cpp:96-117) returns the same live definition for the same path and bytes. The staleness is therefore wider than the reviewer says: in a session, after a nested file changes and the outer reloads, the outer's bytes are unchanged, so the same definition object comes back, and the cached preview keeps the old nested pins even after the reload.

  Not in the ledger. P4.2a notes the outer definition's staleness until reload, but not that the preview stays stale after it. Unchanged at 05-semantics.
- **Corrected fix:** Render the preview from the bytes the instance read: run renderPreview inside ICLoader::withCarriedFiles(instance's m_filesRead, ...) so that its nested loads take those bytes, and make the nested files' bytes (or a hash of them) part of the preview cache key. A nested change then misses the cache, as does a copy-based instance. Add probes for a nested file gone and for a nested change in session, checking the preview's pin count.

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

### FORMAT-07 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:24`, commit `66abca3c8`
- **Quote:** Goldens: 368 saved payloads changed (`TestFiles`, `testSavedPayload`, which includes the backward-compatibility files); every change is a dropped "[...]" suffix (the clock frequency or LED colour), checked by comparing each payload's strings with the old ones: the rest is the length prefix shifting.
- **Problem:** P4.4's golden attribution, and the commit message of 66abca3c8 ('Saved payloads changed: 368 golden payloads ... Every changed string in them is a dropped " [...]" suffix'), do not match the commit. 410 payloads change, not 368. Most of the changed header labels are not suffix drops: a single-port element's " 1" is dropped, and an unlabelled boundary takes its type name (the F-21/C-10 fallback folded into this commit). The rule 'every golden change is named by its cause' is not met for those changes.
- **Evidence:** `git diff --name-only 66abca3c8^ 66abca3c8 -- Tests/Integration/SavedPayload | wc -l` = 410. Decoding every payload at 81636b9ba and 66abca3c8 (tools/cmp.py) shows only inputLabels/outputLabels change, with the tail identical in all 410. Classifying each changed label (tools/labels2.py): 125 'drop [..]' (e.g. 'C [1 Hz]'->'C'); 1,384 'drop " 1"' (e.g. 'Q 1 [White]'->'Q'); 961 'empty label -> type name' (e.g. ' [0.5 Hz]'->'Clock', null->'InputSwitch', ''->'InputButton'); 1,008 'empty label + port -> type + port' (e.g. ' G (middle)'->'Display7 G (middle)'); 0 unexplained.
- **At the tip:** Neither the ledger nor the commit is changed on 05-semantics.
- **Fix:** Correct the P4.4 row (and the commit message on the next rewrite): 410 payloads, header labels only, with these causes: the suffix dropped, the single-port ' 1' dropped, and the type name for an unlabelled boundary.
- **Verifier:** `git diff --name-only 66abca3c8^ 66abca3c8 -- Tests/Integration/SavedPayload` lists 410 files, not 368. My own decoder over the 410 shows the tail after the metadata identical in all of them, with only inputLabels (255 payloads) and outputLabels (393) changed. Changed labels: 125 drop only ' [..]' (for example 'C [1 Hz]'->'C'); 1,384 drop ' 1' along with the suffix ('Q 1 [White]'->'Q'); 1,969 take the type name for an empty label (' [0.5 Hz]'->'Clock', ' G (middle)'->'Display7 G (middle)'). My split of the last group (453 + 1,516) differs from the reviewer's (961 + 1,008) only in how it buckets them; the total matches, and nothing is unexplained. The ledger's P4.4 row and the commit message both say 368 payloads, each a dropped '[...]' suffix. The validation section's F-29 cites '368' for a pre-fold commit, which no longer matches this commit.
- **Corrected fix:** Correct P4.4's goldens note (and the commit message on the next rewrite): 410 payloads, header labels only, with three causes: the clock or LED suffix dropped, a single-port element's ' 1' dropped, and the type name taken by an unlabelled boundary (the F-21/C-10 fallback).

### FORMAT-08 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:33`, commit `9f1f197a6`
- **Quote:** Goldens: 410 saved payloads changed, 362 of them gaining the `inputOrder` and `outputOrder` keys and 48 changed in value only (ICComponents 30, Examples 7, BackwardCompatibility/v100.0 7, Fixtures 3, Perf 1;
- **Problem:** P4.12's split, repeated as 'F-29 (the counts re-measured: 362 and 48 on the P4.12 commit)' at line 269, is contradicted by the payloads. Every one of the 410 gains both keys: WorkSpace::save writes them unconditionally and no parent payload had them. Only 13 also change in value (element positions snapped), 12 of them in BackwardCompatibility v1.8-beta/v2.3/v2.3.3/v2.4.0/v4.0.0-rc/rc2 and 1 in ICComponents (wireless_passthrough). None is in Examples, v100.0, Fixtures or Perf. The commit message of 9f1f197a6 states this correctly; the ledger does not.
- **Evidence:** tools/cmp.py on 66abca3c8 -> 9f1f197a6: '397 (tail_same, added inputOrder,outputOrder)', '13 (tail_diff, added inputOrder,outputOrder)'. tools/taildiff.py: every differing 8-byte run in the 13 tails is a double moved to a multiple of 8 (e.g. 279.333->280, 473->472, 100->104), 0 unexplained. Workspace.cpp:489-490 write both keys for every file.
- **Fix:** Replace the split with the measured one: all 410 gain both keys, and 13 of them (listed) also move off-grid elements onto the half grid. Drop the '362 and 48' from the outcome line.
- **Verifier:** I re-ran my own classifier on 66abca3c8 -> 9f1f197a6: 410 changed payloads, and all 410 gain both inputOrder and outputOrder. 397 have identical tails and 13 have differing tails (positions). No other metadata key changes. The 13 are v1.8-beta counter, dflipflop-masterslave, dflipflop and tflipflop; v2.3/v2.3.3/v2.4.0 dflipflop; v4.0.0-rc counter, dflipflop-masterslave and tflipflop; v4.0.0-rc2 dflipflop-masterslave and tflipflop; and ICComponents/wireless_passthrough. Workspace.cpp:489-490 writes both keys for every file. So the ledger's P4.12 split ('362 ... and 48 changed in value only (ICComponents 30, Examples 7, v100.0 7, Fixtures 3, Perf 1)') and the outcome line 'F-29 (the counts re-measured: 362 and 48 ...)' are both wrong. The validation table's F-29 ('341 gained both keys; 69 kept their inflated length') is wrong too. The commit message's 'each of the 410 gains the two order keys' is right.
- **Corrected fix:** Replace the split in P4.12 and in the outcome line with the measured one: all 410 gain both keys, and 13 of them (listed above) also move off-grid elements onto the half grid.

### FORMAT-09 (confirmed; low; test; at the tip: live)

- **Where:** `Tests/Integration/TestFiles.cpp:196`, commit `9f1f197a6`
- **Quote:** void TestFiles::testSavedPayload()
- **Problem:** No test checks that a file this version writes reads back and saves again byte for byte when it holds a pin order (or snapped positions). testSavedPayload compares only the first save of each source file with its golden. testFiles/testBackwardCompatibility re-load the saved file but compare item counts only. The two byte-for-byte tests (testReopenedDocumentSavesAgainByteForByte, testNestedFileCopyRoundTripsByteForByte) use documents whose only element is the IC, so their inputOrder/outputOrder lists are empty. testASavedOrderIsKeptOnSave compares the inputOrder key alone. A change in how saved keys are mapped back through portMap (PinOrder::loadedOrder -> liveKey), or a second snap moving a position, would pass every test.
- **Evidence:** TestFiles.cpp:196-232 (one save, compared with the golden). TestFiles.cpp:62-87 and 147-167 (round trip by item count). TestICRegistry.cpp:1465-1492 and 1858-1887: the documents hold addFileIC only. TestIC.cpp:792-822 compares savedIdsOf(again, "inputOrder") only. `git grep -n -i 'byte for byte\|ByteForByte' 04-ics-and-format -- Tests` finds no other such test outside appearances and the un-run fuzz harness.
- **Fix:** In testSavedPayload, load the saved bytes into a second WorkSpace, save again, and compare the payloads, for every golden row: Examples and ICComponents hold pins and copies, and BackwardCompatibility holds off-grid files. Alternatively, add a byte-for-byte probe of a document with pins whose saved order contradicts their snapped positions.
- **Verifier:** TestFiles::testSavedPayload (TestFiles.cpp:196-232) compares only the first save with its golden. testFiles (:63-88) and testBackwardCompatibility (:153-175) reload and compare item counts only. testReopenedDocumentSavesAgainByteForByte (TestICRegistry.cpp:1465-1492) and testNestedFileCopyRoundTripsByteForByte (:1858-1887) build documents holding only addFileIC, so their order lists are empty and no position is off-grid. testASavedOrderIsKeptOnSave (TestIC.cpp:799-821) checks savedIdsOf(again, "inputOrder") only. The only save-load-save byte comparison of whole documents is Tests/Fuzz/FuzzRoundTrip.cpp, which no CI job runs (CLAUDE.md, Fuzzing). So the format rule's 'reads back and saves again byte for byte' is untested for documents holding pins, a saved order or snapped positions.
- **Corrected fix:** In testSavedPayload, load the first saved bytes into a second WorkSpace, save again and compare the payloads, for every row (Examples and ICComponents hold pins and copies; BackwardCompatibility holds off-grid files). Then break the round trip once (for example, drop the liveKey mapping in PinOrder::loadedOrder) and check that it fails.

### FORMAT-10 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:237`, commit `9f4c90c46`
- **Quote:** dropped on a theme change. The origin check in the preview guard is defence-in-depth: no element reaches it, since a
- **Problem:** The release notes' contributor note says the origin check is never reached because a NaN origin also gives a NaN width. The code comment and P4.3's row say the opposite: a line or a text at a NaN position has a finite size, so only the origin check refuses it, and testGeneratePreviewPixmapWithANaNOriginIsNoOp (a line at a NaN x) depends on it.
- **Evidence:** git show 04-ics-and-format:App/Element/ICRenderer.cpp:66-67 `// The origin is checked too: a line or a text at a NaN position has a finite size, so a check of the size alone // passes it.` Ledger line 23 (P4.3): 'a line at a NaN x, whose size is finite, so only the origin check refuses it'. The release-notes text was introduced in 9f4c90c46 (`git log -S"no element reaches it"`).
- **Fix:** Reword the note to match the code: the origin check refuses a line or a text at a NaN position, whose bounds keep a finite size.
- **Verifier:** Line 237 of 04-ics-and-format:.claude/RELEASE_NOTES.md reads 'The origin check in the preview guard is defence-in-depth: no element reaches it, since a NaN origin also gives a NaN width, which the size check already catches.' The code contradicts it. 04-ics-and-format:App/Element/ICRenderer.cpp:66-67 reads '// The origin is checked too: a line or a text at a NaN position has a finite size, so a check of the size alone // passes it.' Tests/Unit/Elements/TestIC.cpp:338-347, testGeneratePreviewPixmapWithANaNOriginIsNoOp, builds a Line at a NaN x and relies on the origin check. P4.3's row and the review outcome ('a line or a text at a NaN position renders, so the origin check is tested by a line at a NaN x') agree with the code. `git log -S"no element reaches it"` names 9f4c90c46. The line is unchanged on 05-semantics.
- **Corrected fix:** Reword the contributor note to match the code: the origin check refuses a line or a text at a NaN position, whose bounds keep a finite size; testGeneratePreviewPixmapWithANaNOriginIsNoOp covers it.

### HIST-3 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:33`, commit `9f1f197a6`
- **Quote:** Goldens: 410 saved payloads changed, 362 of them gaining the `inputOrder` and `outputOrder` keys and 48 changed in value only (ICComponents 30, Examples 7, BackwardCompatibility/v100.0 7, Fixtures 3, Perf 1;
- **Problem:** The P4.12 row's split, recorded as the F-29 re-measurement, is wrong. Every one of the 410 payloads gains exactly one `inputOrder` and one `outputOrder`, and none held either before. The commit message ("each of the 410 gains the two order keys") is the accurate record; the ledger contradicts it.
- **Evidence:** A script over `git show 9f1f197a6^:<f>` and `git show 9f1f197a6:<f>` for all 410 payloads gives Counter({(old has inputOrder=False, old has outputOrder=False, new count inputOrder=1, new count outputOrder=1): 410}). A string diff of all 410 finds no changed string other than the two key names and numeric values.
- **At the tip:** The same text is at 05-semantics:.claude/LEDGER_04_ics_and_format.md:33.
- **Fix:** Correct the P4.12 row and the F-29 outcome line to: all 410 gain both keys; positions change where an element was off the half grid.
- **Verifier:** I counted the UTF-16BE 'inputOrder'/'outputOrder' occurrences in all 410 payloads 9f1f197a6 changes, at its parent and at the commit. The result is Counter({(old inputOrder 0, old outputOrder 0, new 1, new 1): 410}): every payload gains both keys exactly once, and none held them before. The P4.12 row (ledger line 33: '362 of them gaining the `inputOrder` and `outputOrder` keys and 48 changed in value only ...') and the outcome line ('F-29 (the counts re-measured: 362 and 48 on the P4.12 commit)') contradict this. The commit message ('each of the 410 gains the two order keys') is right. F-29's own validation entry gives yet another split (341/69). The ledger is unchanged at 05-semantics.

### HIST-4 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:34`, commit `76c8b225d`
- **Quote:** 76c8b225d: "One is an expected failure: registering over a name already in use loses that name's blob on undo." 8427d8158: "The waveform fill's undo keeps the columns it added, an expected failure in TestBewavedDolphinGui." P4.13 row: "The expected failures that remain hold four defects the probes found (D6, D7, D-S1, D-C12)"
- **Problem:** Neither commit adds the expected failure its message claims. D-C12 and D-S1 were fixed on plan 2 (9462a490a, f79df06ab, both ancestors of the base), and the probes they name pass with no mark. The P4.13 row repeats the claim for D-S1 and D-C12, contradicting the ledger's own defect table, which says "no code mark existed here". The F-08 correction covered only that table.
- **Evidence:** QEXPECT_FAIL count across Tests: 5 at 499d9210c and 5 at 76c8b225d (76c8b225d adds none). `git grep -n QEXPECT_FAIL 76c8b225d -- Tests/Integration/` returns nothing. `testRegisterBlobCommandOverAnExistingNameKeepsIt` is context in the 76c8b225d diff (it already exists in base). `git grep -n QEXPECT_FAIL 8427d8158 -- Tests/System/TestBewavedDolphinGui.cpp` returns nothing; 8427d8158 adds only `testRedoCombinationalFillsTheCellsAgain`, unmarked. 8427d8158 adds 4 marks, all in TestICRegistry.
- **At the tip:** The messages are history; the P4.13 row is unchanged at 05-semantics.
- **Fix:** Reword both messages to say those probes pass because plan 2 fixed D-C12 and D-S1, and change the P4.13 row to name D6 and D7 as the only defects held by expected failures.
- **Verifier:** `git grep -n QEXPECT_FAIL` gives 5 marks at both 499d9210c and 76c8b225d, so 76c8b225d adds none. 76c8b225d touches only TestICInline among the tests, and `testRegisterBlobCommandOverAnExistingNameKeepsIt` already exists at 76c8b225d^ (TestICInline.cpp:6192). 8427d8158 adds exactly 4 marks, all in TestICRegistry (lines 617, 685, 928, 1056 of its diff). Its TestBewavedDolphinGui change adds only `testRedoCombinationalFillsTheCellsAgain`, with no mark. The P4.13 row ('The expected failures that remain hold four defects the probes found (D6, D7, D-S1, D-C12); none is fixed here') contradicts the ledger's own line 93 and its D-S1/D-C12 table rows ('no code mark existed here'). F-08 corrected only those table rows. The four marks 8427d8158 adds hold D5 (the growing-reload undo, twice), D6 (reopen) and D7 (nested file), not D-S1 or D-C12. The proposed fix leaves out D5.
- **Corrected fix:** Reword 76c8b225d's message and 8427d8158's message: the D-C12 and D-S1 probes pass because plan 2 fixed them (9462a490a, f79df06ab). Change the P4.13 row to say the marks it added hold D5 (two probes), D6 and D7, each later fixed on plan 4 (f986dec5c, 81636b9ba, a0b27c6b9).

### HIST-6 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestWorkspaceFileops.cpp:268`, commit `9f1f197a6`
- **Quote:** QCOMPARE(elem->pos(), QPointF(104, 0)); // snapped to the grid on load
- **Problem:** 9f1f197a6's message lists its changed test expectations as "two TestSerialization probes" and the TestCommands probe. It does not name this third changed expectation (TestWorkspaceFileops::testSavePreservesElementData, 100 to 104), or the text golden Tests/Integration/SceneSnapshot/ICComponents/wireless_passthrough.txt (Node x 100 to 104, Led x 300 to 304). Its edit of the plan (§2.9, "boundary elements' ids" to "pins' port serial ids") is unmentioned too. The golden rule wants every golden change named by its cause in the commit.
- **Evidence:** `git show --stat 9f1f197a6` lists Tests/Integration/TestWorkspaceFileops.cpp (2 +-), Tests/Integration/SceneSnapshot/ICComponents/wireless_passthrough.txt (10 +-) and .claude/PLAN_04_ics_and_format.md (2 +-). The diff shows `-QCOMPARE(elem->pos(), QPointF(100, 0));` and `+... QPointF(104, 0)`. The message body names only TestSerialization and TestCommands.
- **At the tip:** The commit message is unchanged history; only the ledger's P4.12 row names the text golden.
- **Fix:** Add the TestWorkspaceFileops expectation, the wireless_passthrough scene golden (both caused by the snap on load) and the plan correction to 9f1f197a6's message.
- **Verifier:** `git show --stat 9f1f197a6` lists Tests/Integration/TestWorkspaceFileops.cpp, Tests/Integration/SceneSnapshot/ICComponents/wireless_passthrough.txt and .claude/PLAN_04_ics_and_format.md. The diff changes `QCOMPARE(elem->pos(), QPointF(100, 0));` to `QPointF(104, 0)); // snapped to the grid on load` (04-ics-and-format:Tests/Integration/TestWorkspaceFileops.cpp:268). It moves the Node from x 100 to 104 and the Led from 300 to 304 in the text golden. It changes the plan's §2.9 from 'the boundary elements' ids' to 'the pins' port serial ids'. The message names only the TestSerialization and TestCommands expectations and the payloads. Only the ledger's P4.12 row names the text golden.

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

### HIST-8 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:10`
- **Quote:** **Branch:** `04-ics-and-format`, from `03-element-types` at `5aaa2e0dc` (the creation point; the merge-base with `03-element-types` is `d8f9e8765`)
- **Problem:** The ledger's hash citations do not match the history:
  - d8f9e8765 is not an ancestor of 04-ics-and-format. It is an earlier copy of 0cc247005 (same subject), and the real merge-base is 590ac9737.
  - The 2026-12-10 re-map collapsed distinct hashes into one, which makes some statements self-contradictory. Line 207 (F-19): "The `renamed.tmp` text is in `ab73d69a5` (a pre-fold plan 3 version; not an ancestor of the tip...)", yet ab73d69a5 is an ancestor, and the line ends "Name `ab73d69a5` as where the defect text lived; `ab73d69a5` is where the fix landed."
  - Line 261 reads "Code difference `ae9d94050` to `ae9d94050`".
- **Evidence:** `git merge-base 03-element-types 04-ics-and-format` gives 590ac9737. `git merge-base --is-ancestor d8f9e8765 04-ics-and-format` fails (NOT). `git log -1 --format=%s d8f9e8765` and the same for 0cc247005 give the identical subject "docs: re-line the exception inventory's BeWavedDolphin and Commands rows after the restack...". `git merge-base --is-ancestor ab73d69a5 04-ics-and-format` succeeds (anc). Ledger lines 207 and 261 read as quoted.
- **At the tip:** Lines 10, 207 and 261 are unchanged at 05-semantics.
- **Fix:** Cite the merge-base as 590ac9737. Restore distinct citations in F-19 and on line 261, or reword them to the commits that now exist (for example, say the renamed.tmp text lived in a commit no longer on any branch).
- **Verifier:** `git merge-base 03-element-types 04-ics-and-format` gives 590ac9737 (the tip of 03-element-types). `git merge-base --is-ancestor d8f9e8765 04-ics-and-format` fails. d8f9e8765 and 0cc247005 have the same subject, and 0cc247005 is an ancestor, so d8f9e8765 is an earlier copy cited as the current merge-base. Ledger line 207 says ab73d69a5 is 'not an ancestor of the tip', but `git merge-base --is-ancestor ab73d69a5 04-ics-and-format` succeeds. The same line ends by naming ab73d69a5 both as where the defect text lived and as where the fix landed. Line 261 reads 'Code difference `ae9d94050` to `ae9d94050`'. The ledger is byte-identical at 05-semantics.

### HIST-9 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:22`, commit `a0b27c6b9`
- **Quote:** at its `definitionChangedSpy.count() == 1` check (0 instead of 1, line 1578 at this commit and 1579 on the tip); the reload's undo cleared right after it fails the same test at its `canUndo()` check (line 1579 at this commit and 1580 on the tip)
- **Problem:** The P4.2a row's line citations are stale. The checks are at 1642/1643 at a0b27c6b9 and at 1700/1701 at 04-ics-and-format.
- **Evidence:** `git show a0b27c6b9:Tests/Unit/Elements/TestICRegistry.cpp | grep -n` gives `1642: QCOMPARE(definitionChangedSpy.count(), 1);` and `1643: QVERIFY(scene->undoStack()->canUndo());`. At 04-ics-and-format the same pair is at 1700/1701.
- **At the tip:** The row is unchanged at 05-semantics.
- **Fix:** Re-line the citations (1642/1643 at a0b27c6b9; 1700/1701 at the tip), or cite the test function without line numbers.
- **Verifier:** `git show a0b27c6b9:Tests/Unit/Elements/TestICRegistry.cpp` has `testNestedFileChangeReachesTheOuterInstance()` at 1608, `QCOMPARE(definitionChangedSpy.count(), 1);` at 1642 and `QVERIFY(scene->undoStack()->canUndo());` at 1643. At 04-ics-and-format the same pair is at 1700/1701 (the function at 1666). The P4.2a row's '1578 ... 1579' and '1579 ... 1580' match neither. The row is unchanged at 05-semantics.

### HIST-10 (confirmed; low; test; at the tip: live)

- **Where:** `CMakeLists.txt:1065`, commit `6d41176f7`
- **Quote:** add_test(NAME TestICDefinition COMMAND test_wiredpanda TestICDefinition WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
- **Problem:** The two new test classes, TestICDefinition (6d41176f7) and TestICPreviewCache (2b1a19761), get a source entry, a runner entry, an add_test line and an ALL_TESTS entry, but no LABELS entry. CLAUDE.md lists the label list as one of the four required registrations ("without the label, `ctest -L` skips it"), so `ctest -L unit` runs neither class. This is a pre-existing pattern: TestICRegistry and TestICUnit are unlabelled too, as are 66 tests at the base.
- **Evidence:** A script over `git show <ref>:CMakeLists.txt` lists tests with no LABELS. The 03-element-types list (66 tests) includes TestICRegistry and TestICUnit. The 04-ics-and-format list adds TestICDefinition and TestICPreviewCache, and 05-semantics still lists both. Only the add_test and ALL_TESTS lines appear in `git show 6d41176f7 -- CMakeLists.txt` and `git show 2b1a19761 -- CMakeLists.txt`.
- **At the tip:** Both classes are still unlabelled at 05-semantics.
- **Fix:** Add TestICDefinition and TestICPreviewCache (and the existing TestICRegistry and TestICUnit) to the 'Element and Component Unit Tests' foreach at CMakeLists.txt:1145, in the commits that add each class.
- **Verifier:** At 04-ics-and-format, CMakeLists.txt has `add_test(NAME TestICDefinition ...)` at 1065 and `add_test(NAME TestICPreviewCache ...)` at 1066. Both are in the ALL_TESTS list (1250), but no LABELS assignment names either. Every LABELS line besides the `foreach` blocks (TestDanglingPointer, TestPerfProbe, gui) was checked. A script over each ref's add_test names against the labelled names shows both unlabelled at 04-ics-and-format and at 05-semantics, and TestICRegistry and TestICUnit already unlabelled at 03-element-types. CLAUDE.md names the label list as one of the four registrations, so the two new classes miss one. The gap for the older two predates the branch.

### PINS-04 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:1046`
- **Quote:** given = PinOrder::keysOf(ordered);
      for (const auto &pin : pins) {
          m_orderedAt.insert(pin.key, pin.elementPos);
      }
- **Problem:** pinsInOrder() rewrites the workspace's kept pin order and each pin's recorded position every time save(QDataStream&) runs, and autosave() runs it on a timer. Undo does not cover that state. Suppose a pin is moved or deleted, an autosave fires, and the user undoes the edit. The pin is then no longer at m_orderedAt[key] (overwritten with the moved position), or no longer in `given` (dropped), so the next explicit save places it by position. Without the autosave in between, it keeps its saved place. Whenever the kept order differs from the positional one, the IC's pin order therefore depends on autosave timing, not on the user's edits. That is the case this feature exists for: a file whose saved order its positions contradict, such as an older file whose close pins the snap swapped. A changed pin order rewires the IC's instances in other documents.
- **Evidence:** At 04, Workspace.cpp:800 is `save(stream);` inside WorkSpace::autosave(). :480-481 call pinsInOrder(true/false) in save(QDataStream&). :1033-1036 keep a key only while `m_orderedAt.value(key) == position.value()`. :1040-1048 prune keys that are gone, reassign `given`, and record current positions. m_inputOrder, m_outputOrder and m_orderedAt are plain members (Workspace.h), with no command restoring them. Probe that settles it: load a file whose saved inputOrder is [B, A] with A above B. Move A, call autosave(), undo the move, save, and compare the saved inputOrder with the result without the autosave.
- **Fix:** Compute the order in save() without mutating the workspace (a const pinsInOrder), and update the kept order and positions only on an explicit save to the document's file. Or record them with the undo stack.
- **Verifier:** At 04, WorkSpace::save(QDataStream&) calls the non-const pinsInOrder(true/false) (Workspace.cpp:480-481), and WorkSpace::autosave calls save(stream) (:800). pinsInOrder keeps a key only while `m_orderedAt.value(key) == position.value()` (:1034). It drops the map entries of pins that are gone (:1041-1045), overwrites `given` (:1046) and records every pin's current position (:1047-1049). m_inputOrder, m_outputOrder and m_orderedAt are plain members (Workspace.h:215-217). Only pinsInOrder and takeLoadedOrder write them, and no command restores them. Trace: given=[B,A] with A above B. Move A, and an autosave runs: A is not kept, so it is inserted by position, given becomes [A,B] and m_orderedAt[A] becomes the moved position. Undo the move and save: A no longer matches m_orderedAt, so it goes by position and the result is [A,B]. Without the autosave, given=[B,A] still matches and [B,A] is saved. So the saved pin order depends on autosave timing. The ledger's F-26 covers only the map's growth. Unchanged at 05-semantics.

### PINS-05 (confirmed; low; format; at the tip: live)

- **Where:** `App/UI/MainWindow.cpp:1610`
- **Quote:** clock1->setPos(-160, -60);
          clock2->setPos(-160,  60);
- **Problem:** The tour action setupWaveformDemo (Tours/ui-overview.json:55) places two clocks off the half grid: 60/8 = 7.5. Every other placement path snaps (P2.42), and these setPos calls are exact. Since 9f1f197a6 a load snaps every element, so a document saved after the tour reopens with the clocks at y = ±64. Its next save differs from the file it was opened from, which breaks 'a file the application writes reads back and saves again byte for byte'. Before this commit the load kept positions exactly and the round trip held.
- **Evidence:** `git grep -n 'setPos(' 04-ics-and-format -- App MCP/Server` filtered for unsnapped element placements leaves MainWindow.cpp:1595 (0,0), :1610-1613 and the undo/morph restores. Constants.h:12 gridSize = 16; Element::snapToGrid steps gridSize/2 = 8, std::round(7.5) = 8, so 60 becomes 64. Element::snapLoaded runs in WorkSpace::load (Workspace.cpp:659). Still present at 05-semantics:App/UI/MainWindow.cpp:1610. Probe that settles it: run the action in a tab, save, load, save again, and compare the two files' decompressed payloads.
- **Fix:** Place the demo's elements on the half grid (for example (-160, ±64)), or pass them through Element::snapToGrid.
- **Verifier:** At 04, MainWindow.cpp:1610-1611 places the clocks with `clock1->setPos(-160, -60)` and `clock2->setPos(-160,  60)` and adds them through AddItemsCommand, which does not snap. The action is reachable from Tours/ui-overview.json:55. Element::snapToGrid steps Constants::gridSize/2 = 8 by default (Element.h:384) and rounds with std::round (Element.cpp:434): 60/8 = 7.5 rounds to 8, giving 64, and -60 gives -64. WorkSpace::load snaps every element (Workspace.cpp:659, Element::snapLoaded). So a document saved after the tour reopens with the clocks at y=±64, and its next save differs, breaking the byte-for-byte rule that held before 9f1f197a6. Still present at 05-semantics:App/UI/MainWindow.cpp:1610-1611.

### PINS-07 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:33`, commit `9f1f197a6`
- **Quote:** Goldens: 410 saved payloads changed, 362 of them gaining the `inputOrder` and `outputOrder` keys and 48 changed in value only
- **Problem:** All 410 payloads gain both keys at 9f1f197a6, and none holds either key at its parent, so no payload 'changed in value only'. The commit message ('each of the 410 gains the two order keys') is right; the ledger row is wrong. So is the validation outcome's 'F-29 (the counts re-measured: 362 and 48 on the P4.12 commit)'.
- **Evidence:** py/keys.py checks the UTF-16BE byte strings of both keys in every payload: `9f1f197a6^ payloads 410 with both keys 0` and `9f1f197a6 payloads 410 with both keys 410`.
- **Fix:** State that all 410 payloads gain both keys, and drop the 362/48 split in P4.12 and in the outcome line for F-29.
- **Verifier:** My own script (py/keys.py) searches every payload 9f1f197a6 changes for the UTF-16BE bytes of 'inputOrder' and 'outputOrder'. At 9f1f197a6^ none of the 410 has either key; at 9f1f197a6 all 410 have both. The payloads are uncompressed: the strings decode directly. So P4.12's '362 of them gaining ... and 48 changed in value only' is wrong, and so is the validation outcome's 'F-29 (the counts re-measured: 362 and 48 on the P4.12 commit)'. That outcome line also contradicts the F-29 table row's own '341 gained both keys; 69 kept their inflated length'. The commit message's 'each of the 410 gains the two order keys' is right. The ledger is unchanged at 05-semantics.

### PINS-08 (confirmed; low; build-ci; at the tip: fixed-later)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:45`, commit `9f1f197a6`
- **Quote:** +| `App/Element/ICLoader.cpp:405` | `ICLoader::deserializeAndLoad()`: an IC's file that does not read |
- **Problem:** 9f1f197a6 re-lined the inventory one line off. The throw is at ICLoader.cpp:404 and the renderPreview catch at :520, but the commit writes :405 and :521. Scripts/check_exception_inventory.py fails on 9f1f197a6 and on the three commits after it (2b3012c02, aa5622da1, 1fd7fb017) until 52f4cf000 re-lines them. CLAUDE.md asks for the rows to be updated in the same commit, and the validation outcome claims 'the inventory re-lined by the checker in the owning commit'.
- **Evidence:** Running the check on `git archive 9f1f197a6` gives 'App/Element/ICLoader.cpp:404: a throw site the inventory's 'Throw sites' table does not hold', ':405: in the inventory ... but no throw site is there', ':520: a catch site ... does not hold', ':521: ... no catch site is there'. The same four lines appear at aa5622da1 and 52f4cf000^. 66abca3c8 and 52f4cf000 pass ('124 throw, 53 catch, 94 guardedSlot').
- **At the tip:** Re-lined by 52f4cf000 (feat(ic): a document keeps a copy of each file its ICs nest); 04-ics-and-format and 05-semantics pass.
- **Fix:** In the next history rewrite, fold the two line corrections into 9f1f197a6 so every commit passes the check.
- **Verifier:** I re-ran `python3 -I Scripts/check_exception_inventory.py` on `git archive` extracts. It exits 0 at 66abca3c8, 52f4cf000 and 04-ics-and-format, and exits 1 at 9f1f197a6, 2b3012c02, aa5622da1 and 1fd7fb017. At 9f1f197a6 it reports exactly 'ICLoader.cpp:404: a throw site ... does not hold', ':405: ... no throw site is there', ':520: a catch site ... does not hold' and ':521: ... no catch site is there'. `git show 9f1f197a6 -- .claude/EXCEPTION_INVENTORY.md` adds the rows `ICLoader.cpp:405` and `:521`, and 52f4cf000's diff re-lines them. The ledger's F-04 recorded an earlier pair of commits as failing and the outcome claims they were fixed in the owning commit. This off-by-one is not recorded.

### PINS-09 (confirmed; low; doc; at the tip: live)

- **Where:** `Tests/Integration/TestWorkspaceFileops.cpp:268`, commit `9f1f197a6`
- **Quote:** QCOMPARE(elem->pos(), QPointF(104, 0)); // snapped to the grid on load
- **Problem:** 9f1f197a6 changes this test's expectation from (100, 0) to (104, 0), but neither its message nor the P4.12 row names the change. The message lists 'two TestSerialization probes' and 'The TestCommands off-grid probe'. The row lists the same, plus wireless_passthrough. The commit message also omits the changed scene-snapshot golden ICComponents/wireless_passthrough.txt (the Node at 100 becomes 104, the LED at 300 becomes 304). Every changed expectation and golden must be named with its cause.
- **Evidence:** `git show 9f1f197a6 -- Tests/Integration/TestWorkspaceFileops.cpp` shows `-QCOMPARE(elem->pos(), QPointF(100, 0)); +QCOMPARE(elem->pos(), QPointF(104, 0)); // snapped to the grid on load`. `git show 9f1f197a6 -- Tests/Integration/SceneSnapshot/ICComponents/wireless_passthrough.txt` shows the 100 to 104 and 300 to 304 moves. The message's 'Test expectations:' paragraph names neither.
- **Fix:** Add TestWorkspaceFileops::testSavePreservesElementData to the P4.12 row's list of changed expectations. Name it, and the wireless_passthrough golden, in the message at the next rewrite.
- **Verifier:** `git show 9f1f197a6 -- Tests/Integration/TestWorkspaceFileops.cpp` shows `-QCOMPARE(elem->pos(), QPointF(100, 0));` and `+QCOMPARE(elem->pos(), QPointF(104, 0)); // snapped to the grid on load`, inside TestWorkspaceFileops::testSavePreservesElementData (line 268 at 04). The commit's 'Test expectations:' paragraph names only the two TestSerialization probes and the TestCommands probe. Neither its message nor the P4.12 row mentions TestWorkspaceFileops, and `grep -i Fileops` on the ledger finds nothing. The message also omits ICComponents/wireless_passthrough.txt, whose diff moves the Node from 100 to 104 and the LED from 300 to 304. The row does name that golden. The ledger is unchanged at 05-semantics.

### PINS-10 (confirmed; low; doc; at the tip: live)

- **Where:** `App/Element/IC.h:130`
- **Quote:** /// Scans \a elements for Input/Output groups, sorts by Y/X position, and builds labels.
      static PortMetadata buildPortMetadata(const QVector<PinRef> &inputs, const QVector<PinRef> &outputs);
- **Problem:** Comments the two commits leave stale:
  - IC.h:130 still describes the removed element-scanning, position-sorting function on an overload that takes ordered pins and does neither.
  - SystemVerilogCodeGen.cpp:185 ('Unreachable: buildPortLabels()/ICLoader::loadBoundaryPorts() falls back...') and TestIC.cpp:86 ('buildPortLabels() (ICLoader.cpp) composes each boundary port's name') name buildPortLabels(), which 66abca3c8 removed.

  ICLoader::buildPortMetadata(const QVector<Element *> &), kept by 9f1f197a6 (ICLoader.h:75-76, ICLoader.cpp:690), has no caller left.
- **Evidence:** `git show 04-ics-and-format:App/Element/IC.h | sed -n 130,131p` shows the comment on the PinRef overload. `git grep -n 'buildPortLabels' 04-ics-and-format -- App Tests` gives App/CodeGen/SystemVerilogCodeGen.cpp:185 and Tests/Unit/Elements/TestIC.cpp:86, with no definition left. `git grep -n buildPortMetadata 04-ics-and-format -- App MCP Tests` shows the only callers use the PinRef overload (ICLoader.cpp:306, Workspace.cpp:482, IC.cpp:379). The same holds at 05-semantics.
- **Fix:** Reword IC.h:130 to say what the overload does (counts and source names of the given pins, in their order). Point the two comments at boundarySourceName()/pinNameOf(). Remove the unused Element* overload.
- **Verifier:** At 04, IC.h:130-131 reads `/// Scans \a elements for Input/Output groups, sorts by Y/X position, and builds labels.` above `buildPortMetadata(const QVector<PinRef> &inputs, const QVector<PinRef> &outputs)`, which takes pins that are already ordered. `git grep buildPortLabels 04-ics-and-format -- App Tests MCP` finds only the comments at SystemVerilogCodeGen.cpp:185 and TestIC.cpp:86; no definition is left. Every buildPortMetadata call uses the PinRef overload (ICLoader.cpp:306, Workspace.cpp:482, IC.cpp:379). The Element* overload (ICLoader.h:76, ICLoader.cpp:690) has no caller in App, MCP or Tests. All of this holds at 05-semantics: IC.h:130, SystemVerilogCodeGen.cpp:186 after d5a3721ba moved it a line, TestIC.cpp:86, and ICLoader.cpp:690 still uncalled.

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

### PLAN-08 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:261`
- **Quote:** - Code difference `ae9d94050` to `ae9d94050`: `Tests/Unit/Elements/TestICRegistry.cpp:854` plus seven `.claude/` ledger and doc files.
- **Problem:** The restack's hash re-map collapsed distinct commits, a case of the "replacements are unverified" the Branch line admits. The record originally read "`0eb46b493` to `1352fb1bd`" and now compares a commit with itself. F-19 (line 207) now reads "The `renamed.tmp` text is in `ab73d69a5` (a pre-fold plan 3 version; not an ancestor of the tip ...)" and "Name `ab73d69a5` as where the defect text lived; `ab73d69a5` is where the fix landed". In the original the two hashes were 470f44301 and 1dbbde833. ab73d69a5 is a plan 2 commit, an ancestor of the tip, and holds renamed-saving.panda, not renamed.tmp.
- **Evidence:** `git show c162d8ffa:.claude/VALIDATION_04_ics_and_format.md | grep 'Code difference'` gives "`0eb46b493` to `1352fb1bd`", and its F-19 row names `470f44301` and `1dbbde833`. `git merge-base --is-ancestor ab73d69a5 04-ics-and-format` succeeds, and `git branch --contains ab73d69a5` lists 02-master-fixes. `git grep -n 'renamed.tmp\|renamed-saving' ab73d69a5 -- Tests` gives only TestICRegistry.cpp:656 renamed-saving.panda.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Restore the original pair at line 261. In F-19, keep 470f44301 as an off-branch earlier copy and map only the fix to ab73d69a5 (dropping "not an ancestor").
- **Verifier:** LEDGER_04:261 at 04 reads "Code difference `ae9d94050` to `ae9d94050`". The original, at c162d8ffa:.claude/VALIDATION_04_ics_and_format.md:80, reads "`0eb46b493` to `1352fb1bd`", and both hashes still resolve as commits. Lines 257-260 kept 0eb46b493/1352fb1bd, so only :261 was collapsed. In F-19 (:207), the original names 470f44301 (which `git grep` shows holds `renamed.tmp` at TestICRegistry.cpp:656) and 1dbbde833. Both became ab73d69a5. ab73d69a5 is an ancestor of 04-ics-and-format ("fix(ic): a report of unchanged bytes pushes no undo step...") and holds only `renamed-saving.panda` (:656), so "not an ancestor of the tip" and "where the defect text lived" are both false for it.
- **Corrected fix:** Restore "`0eb46b493` to `1352fb1bd`" at :261. Both are off-branch CI-run citations, which may name commits off the branch. In F-19, keep 470f44301 as the off-branch earlier copy holding renamed.tmp, and map only the fix to ab73d69a5.

### PLAN-09 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:10`
- **Quote:** **Branch:** `04-ics-and-format`, from `03-element-types` at `5aaa2e0dc` (the creation point; the merge-base with `03-element-types` is `d8f9e8765`)
- **Problem:** d8f9e8765 is not an ancestor of 04-ics-and-format and is on no branch. After the 2026-12-10 restack, the merge-base with 03-element-types is that branch's tip, 590ac9737.
- **Evidence:** `git merge-base 03-element-types 04-ics-and-format` gives 590ac9737. `git merge-base --is-ancestor d8f9e8765 04-ics-and-format` fails. `git branch -a --contains d8f9e8765` prints nothing.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** State the current merge-base, 590ac9737 (03-element-types' tip after the restack).
- **Verifier:** `git merge-base 03-element-types 04-ics-and-format` gives 590ac9737, which is 03-element-types' tip. `git merge-base --is-ancestor d8f9e8765 04-ics-and-format` fails, and `git branch -a --contains d8f9e8765` prints nothing. The ledger line says, in the present tense, "the merge-base with `03-element-types` is `d8f9e8765`". (5aaa2e0dc, the creation point, is still an ancestor.)
- **Corrected fix:** State the merge-base as 590ac9737 (03-element-types' tip after the 2026-12-10 restack). Alternatively, mark d8f9e8765 as the pre-restack value.

### PLAN-11 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:179`
- **Quote:** - The file header's pin names follow the same rule, in the order the file holds the elements, not the topological
- **Problem:** Plan §2.4 and P4.D3 ("for the pins and the file header, in file order") say the header lists pins in the file's element order, and that "Its test makes such a scene by an undo". What landed puts the header in the pins' order, from positions and later the saved inputOrder/outputOrder. The ledger notes this in passing ("The header order is the pins' order") but neither the plan nor the decision is revised. No test makes the scene by an undo.
- **Evidence:** LEDGER_04:24 "The header order is the pins' order, which `buildPortMetadata` already took from the positions." Of the tests that read inputLabels/outputLabels (TestIC.cpp, TestDolphinModelBuilder.cpp, Fuzz/panda.dict), none calls undo(), per a grep -c 'undo()' of each file at 04-ics-and-format.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Revise §2.4 and P4.D3 to the pins' (saved) order with its basis, or add the undo-made test and the file-order header.
- **Verifier:** PLAN_04:179-181 (§2.4) and P4.D3 say the header lists pins "in the order the file holds the elements", and that "Its test makes such a scene by an undo". At 04, Workspace.cpp:482-487 builds inputLabels/outputLabels from `IC::buildPortMetadata(inputs, outputs)`, which follows the pins' order (PinOrder, positions or the saved inputOrder/outputOrder). The ledger notes this only in passing (:24, "The header order is the pins' order"), and neither §2.4 nor P4.D3 was revised. Every test that reads inputLabels/outputLabels/inputOrder/outputOrder (TestIC.cpp, TestDolphinModelBuilder.cpp, Fuzz/panda.dict) has zero undo calls, and no test mentions co-located or stacking order.
- **Corrected fix:** Revise §2.4 and P4.D3 to the pins' saved order (the header names the pins as the loaded IC orders them), with the basis that header and pins can no longer disagree. Alternatively, add the undo-built co-located-inputs test the plan names, run against the pins' order.

### PLAN-12 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:29`
- **Quote:** §1.2 and §2.5 still describe a defect that the tip does not have for those cases, so their wording is revised in P4.5 to name the growing and repeated cases; the reopen case stands
- **Problem:** P4.8 is done on a promise P4.5 never kept. Across the branch the plan file changes in one line only (§2.9), so §1.2 still says the undo "restores nothing" with "one input after the reload, still one after its undo" for every case. The ledger names no commit for the revision.
- **Evidence:** `git diff 03-element-types 04-ics-and-format -- .claude/PLAN_04_ics_and_format.md` shows one hunk, at line 250. PLAN_04:49-53 is unchanged.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Revise §1.2 and §2.5 as P4.8 says, or reword P4.8's note to drop the promise.
- **Verifier:** LEDGER_04:29 (P4.8, done) says §1.2 and §2.5 "are revised in P4.5". `git diff 03-element-types 04-ics-and-format -- .claude/PLAN_04_ics_and_format.md` has one hunk, at :250 (§2.9). §1.2 (PLAN_04:49-56) still says "one input after the reload, still one after its undo" for all cases. Neither P4.5's row nor its log line names a plan revision.
- **Corrected fix:** Revise §1.2 (and §2.5 if it is meant) to name the cases plan 2 left: the growing reload, the repeated reload and the reopen. Otherwise, reword P4.8's note to drop the promise.

### PLAN-13 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:22`
- **Quote:** (`ICRegistry.cpp` and this test's body are unchanged since this commit): the nested reload removed from `ICRegistry::onFileChanged` fails `TestICRegistry::testNestedFileChangeReachesTheOuterInstance` at its `definitionChangedSpy.count() == 1` check (0 instead of 1, line 1578 at this commit and 1579 on the tip)
- **Problem:** P4.2a's row bases its mutation's validity on claims that are false.
  - ICRegistry.cpp changed after a0b27c6b9, in 6d41176f7 and 52f4cf000.
  - The cited line numbers are wrong: the check is at 1642 at the commit and 1700 at the tip, not 1578/1579. The canUndo line is likewise 1643 and 1701, not 1579/1580.
  - The mutation "removed from `ICRegistry::onFileChanged`" no longer maps directly, because the reload moved into reloadFile/filesToReload.
- **Evidence:** `git log --format=%h 03-element-types..04-ics-and-format -- App/Scene/ICRegistry.cpp` gives 52f4cf000 6d41176f7 a0b27c6b9 81636b9ba. `git diff --stat a0b27c6b9 04-ics-and-format -- App/Scene/ICRegistry.cpp`: 22 insertions, 8 deletions. a0b27c6b9:TestICRegistry.cpp:1642 is `QCOMPARE(definitionChangedSpy.count(), 1);`. At the tip the test starts at :1666, with the check at :1700 and canUndo at :1701.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Re-run the mutation on the tip's ICRegistry.cpp and cite the tip's lines, or drop the "unchanged since" claim.
- **Verifier:** `git log 03-element-types..04-ics-and-format -- App/Scene/ICRegistry.cpp` shows 6d41176f7 and 52f4cf000 after a0b27c6b9. `git diff a0b27c6b9 04-ics-and-format -- App/Scene/ICRegistry.cpp` moves the nested reload out of onFileChanged into filesToReload() and also uses it in reloadChangedFileCopies. TestICRegistry.cpp itself changed after a0b27c6b9 (6d41176f7, aa5622da1, 52f4cf000). The cited checks are at a0b27c6b9:1642/1643 and 04:1700/1701, not 1578/1579 or 1579/1580. So the claim "`ICRegistry.cpp` ... unchanged since this commit" is false, and so are both line pairs.
- **Corrected fix:** Re-run both mutations on the tip's ICRegistry.cpp: drop the nesting files from filesToReload, and clear the undo after the reload. Cite the tip's lines (:1700, :1701) and drop the "unchanged since" claim.

### PLAN-16 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/PLAN_04_ics_and_format.md:113`
- **Quote:** The budget is measured, the largest bundled ICs' parse against their memory (P4.10); should re-parsing on a reopen prove cheap, released definitions are not kept at all.
- **Problem:** The plan hands the cache budget's measurement, and the choice between keeping released definitions or not, to P4.10. P4.10's row measures only the bytes key's cost. ICDefinition ships kDefaultBudget = 32 MiB with no recorded measurement of parse cost against memory, and no decision on the "not kept at all" alternative. P4.2's row only checks that the bundled examples' charge stays under 32 MiB.
- **Evidence:** 04-ics-and-format:App/Element/ICDefinition.cpp:19-20 `constexpr qsizetype kDefaultBudget = 32 * 1024 * 1024;`. LEDGER_04:31 (P4.10) covers callgrind of acquire and the file reads only. LEDGER_04:21 "the 32 MiB budget is not reached by them".
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Add a row (P4.10a) for the budget measurement and the keep-or-not choice, or revise §2.2 to state how 32 MiB was chosen.
- **Verifier:** PLAN_04:113-115 (§2.2) says "The budget is measured, the largest bundled ICs' parse against their memory (P4.10); should re-parsing on a reopen prove cheap, released definitions are not kept at all." But §5 and the ledger's P4.10 (:31) define and measure only the cost of the bytes key. ICDefinition.cpp:19 ships `constexpr qsizetype kDefaultBudget = 32 * 1024 * 1024;`. P4.2's row (:21) measures the memory side (charge against heap growth with mallinfo2; the 21 examples are charged 16.7 KB, so 32 MiB is not reached). Nothing records the parse cost of a reopen against that memory, how 32 MiB was chosen, or the keep-or-not-at-all choice. (A small understatement in the finding: P4.2 does measure the memory side, not only the budget check.)
- **Corrected fix:** Add a row (P4.10a) that measures the re-parse cost of the largest bundled ICs on a reopen against their charge, and records the keep-or-drop decision and the basis for 32 MiB. Alternatively, revise §2.2 to state the budget's actual basis.

### PLAN-17 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:228`
- **Quote:** ### Reloading an IC's file
- **Problem:** The release notes leave out a user-visible change: during a session, a change to a file an IC nests now reloads the instances that nest it, with an undo (P4.2a, D7). Before, nothing happened. The "A document keeps the IC files it uses" item covers only the reopen case.
- **Evidence:** LEDGER_04:22 (P4.2a, D7, `a0b27c6b9`). DEVELOPER_GUIDE.md:1032 "A change to a nested file reloads the instances of the files that nest it, with an undo". Plan 4's release-notes section has no P4.2a item (lines 200-242).
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Add an item under "Reloading an IC's file" citing P4.2a.
- **Verifier:** Plan 4's release-notes section at 04 has a "Reloading an IC's file" heading at line 227, not 228. Its only item is the undo of a reload (P4.5, P4.8). The "A document keeps the IC files it uses" item covers copies and the reopen case only. P4.2a (a0b27c6b9, D7) makes a change to a nested file reload the instances that nest it, with an undo, during a session; before, nothing happened (D7, "not reported to the outer instance"). DEVELOPER_GUIDE.md:1032 documents it. The notes have no item for this user-visible change.
- **Corrected fix:** Add an item under "Reloading an IC's file" (RELEASE_NOTES.md:227), citing P4.2a: a change to a file an IC nests now reloads the ICs that use it, as one step that undo reverts.

### RELOAD-5 (confirmed; low; bug; at the tip: live)

- **Where:** `App/Element/ICLoader.cpp:234`
- **Quote:** throw PANDACEPTION("Error opening file: %1", file.errorString());
- **Problem:** A snapshot carries the bytes of every IC file the circuit read, but a non-reload restore uses them only when the file is gone (`!onDisk`). Suppose the file still exists but cannot be read: chmod 000, or on Windows another program holding an exclusive lock, after a watcher report has invalidated the cache. Then IC::loadState's `fileBytes` returns nullopt, `fileUnchanged` is false and loadFileDirectly throws. UpdateCommand::undo (and DeleteItemsCommand/ChangePortSizeCommand undo) catch the throw and drop the command. The undo of an unrelated edit to that IC, such as a label edit, is lost from the stack even though the IC did not change and its snapshot holds the bytes. This predates the branch; f986dec5c rewrote this branch of loadFile and fileBytes without covering it.
- **Evidence:** Read at 04-ics-and-format:
  - ICLoader.cpp:128-141 (carried only when `!onDisk || s_icRestoreCaptured`); :188-200 fileBytes returns nullopt when the open fails; :232-234 loadFileDirectly throws.
  - IC.cpp:258-264: `file &&` is part of `fileUnchanged`.
  - Commands.cpp:633-637 UpdateCommand::undo: `catch (const std::exception &) { CommandUtils::drop(this, m_scene); return; }`.
  - ICRegistry.cpp:15-29 cachedFileBytes does not cache a failed open. ICRegistry.cpp:158 reloadFile `invalidate(filePath)`.
  The same shape exists at 03-element-types (IC.cpp:197).
  Run that settles it (Linux): label edit through UpdateCommand on a file-backed IC; chmod 000 the file; reportChanged; undo; QCOMPARE(ic->label(), old) (predicted: unchanged, and the stack count drops).
- **At the tip:** ICLoader.cpp and IC.cpp are unchanged in 04-ics-and-format..05-semantics.
- **Fix:** In IC::loadState and ICLoader::loadFile/fileBytes, fall back to the carried bytes when an existing file cannot be read during a snapshot restore. Or treat an unreadable file with carried bytes equal to m_filesRead as unchanged.
- **Verifier:** The quote is exact at ICLoader.cpp:234. The scenario holds by reading. reloadFile invalidates the cache, and the reload itself throws inside guardedSlot when the file is unreadable, leaving the instance as it was. In a later UpdateCommand::undo, IC::loadState calls fileBytes. The file is on disk and the restore is not captured, so the carried bytes are skipped (ICLoader.cpp:183). cachedFileBytes returns empty without caching (ICRegistry.cpp:47-58), and QFile::open fails, so fileBytes returns nullopt (:197-200). `file &&` makes fileUnchanged false (IC.cpp:258), loadFile → loadFileDirectly throws (:233-234), and UpdateCommand::undo's catch calls CommandUtils::drop, which sets the command obsolete (Commands.cpp:174-178). The snapshot carries bytes equal to m_filesRead, so nothing needed reloading. The defect predates the branch: 03's IC.cpp:197-200 and ICLoader::fileBytes (03:191-210) have the same shape. It is pre-existing and low severity, and occurs only while the file is unreadable. The ledger does not record it; testLockedFileKeepsInstanceAndStack covers only the reload, not a later undo.
- **Corrected fix:** In IC::loadState, when the snapshot carries bytes for the IC's file equal to m_filesRead, treat the IC as unchanged without needing the file to be readable. More generally, let fileBytes/loadFile fall back to the carried bytes when an existing file cannot be opened during a snapshot restore.

### RELOAD-6 (confirmed; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:34`
- **Quote:** The expected failures that remain hold four defects the probes found (D6, D7, D-S1, D-C12); none is fixed here, and D5 is fixed by P4.5.
- **Problem:** The records contradict the code and each other:
  (1) P4.13's row says expected failures remain for D6, D7, D-S1 and D-C12 and that none is fixed here. At the tip, D6 and D7 are fixed on this branch and no mark remains, and D-S1/D-C12 never had a mark (the ledger's own line 93 and the D rows say so).
  (2) The D-S1 and D-C12 rows' Probe column still reads "expected failure in `TestBewavedDolphinGui`" and "expected failure in `TestICInline` (two marks)", while their Status says "no code mark existed here".
  (3) The messages of 76c8b225d ("One is an expected failure: registering over a name already in use loses that name's blob on undo") and 8427d8158 ("The waveform fill's undo keeps the columns it added, an expected failure in TestBewavedDolphinGui") claim marks their diffs do not add. Validation finding F-08 corrected only the Status wording.
  (4) D5's Probe column lists three probes, but f986dec5c unmarks four (it also unmarks testTwoWritesInARowSettleToTheLast).
- **Evidence:** - `git show 76c8b225d:Tests/Integration/TestICInline.cpp | grep -n QEXPECT_FAIL` prints nothing.
  - `git show 8427d8158 -- Tests/System/TestBewavedDolphinGui.cpp` adds testRedoCombinationalFillsTheCellsAgain with no QEXPECT_FAIL.
  - `git grep -n QEXPECT_FAIL 04-ics-and-format -- Tests/` finds only TestPortReaders.cpp:131.
  - Ledger lines 34, 98, 102, 103 at 04 (identical at 05-semantics, lines 34/102/103).
  - `git show f986dec5c -- Tests/` removes the marks in testReloadThatAddsAnInputUndoesCleanly, testTwoReloadsUndoInOrder (2), testTwoWritesInARowSettleToTheLast and testChangeAfterUndoDiscardsTheRedo.
- **At the tip:** The ledger is unchanged in 04-ics-and-format..05-semantics, and both commits are ancestors of 05-semantics.
- **Fix:** Rewrite P4.13's sentence to say what is true at the tip: D5, D6 and D7 are fixed on plan 4 by their commits, D-S1 and D-C12 on plan 2, and no mark remains. Change the D-S1/D-C12 Probe cells to the probes that exist. Add testTwoWritesInARowSettleToTheLast to D5's probes. Reword the two commit messages when the branch is next rewritten.
- **Verifier:** Each part checks out. (1) Ledger line 34 (P4.13) says 'The expected failures that remain hold four defects ... (D6, D7, D-S1, D-C12); none is fixed here'. The same ledger's 'Defects found by the probes' paragraph says D6 and D7 are fixed on plan 4 and that D-S1 and D-C12 never had a code mark. `git grep -n QEXPECT_FAIL 04-ics-and-format -- Tests/` finds only TestPortReaders.cpp:131. (2) Lines 102-103: the Probe cells still read 'expected failure in `TestBewavedDolphinGui`' and 'expected failure in `TestICInline` (two marks)', while Status says no code mark existed. F-08 corrected only the Status. (3) `git show 76c8b225d | grep -c QEXPECT_FAIL` gives 0, yet its message says 'One is an expected failure'. 8427d8158's diff adds QEXPECT_FAIL only in TestICRegistry (four marks), none in TestBewavedDolphinGui, yet its message claims a waveform expected failure. (4) D5's Probe cell (line 98) lists three probes. f986dec5c removes marks from four tests, adding testTwoWritesInARowSettleToTheLast, which P4.5's own row lists. The ledger is unchanged in 04..05-semantics.

### SHARED-4 (confirmed; low; test; at the tip: live)

- **Where:** `CMakeLists.txt:1065`, commit `6d41176f7`
- **Quote:** add_test(NAME TestICDefinition COMMAND test_wiredpanda TestICDefinition WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME TestICPreviewCache COMMAND test_wiredpanda TestICPreviewCache WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
- **Problem:** The two new test classes, TestICDefinition (6d41176f7) and TestICPreviewCache (2b1a19761), have add_test lines, runner entries, CMakeSources entries and ALL_TESTS entries, but no LABELS. CLAUDE.md lists the label as one of the four places a new QTest class is registered: "without the label, ctest -L skips it". So `ctest -L unit` runs neither class. The neighbouring TestICRegistry and TestICUnit are also unlabeled; that is pre-existing, which is why this is low severity.
- **Evidence:** A Python scan of each branch's CMakeLists.txt (scratch: /tmp/claude-1000/s/255042384893/scratchpad/ics-review/SHARED/cm_*.txt), comparing add_test names with every set_tests_properties ... LABELS list:
  - 03-element-types: 237 tests, 72 unlabeled.
  - 04-ics-and-format: 239 tests, 74 unlabeled; the two added are TestICDefinition and TestICPreviewCache.
  `grep -n TestICDefinition` on the tip's CMakeLists.txt finds only :1065 (add_test) and :1250 (ALL_TESTS).
- **At the tip:** The 05-semantics CMakeLists.txt still has 74 unlabeled tests, these two included.
- **Fix:** Add TestICDefinition and TestICPreviewCache to the 'unit' foreach list ("Element and Component Unit Tests" or "Factory and Core Element Tests").
- **Verifier:** In 04-ics-and-format:CMakeLists.txt, TestICDefinition (:1065) and TestICPreviewCache (:1066) have add_test lines and ALL_TESTS entries (:1250), but they appear in no set_tests_properties ... LABELS list (:1095-1266). CLAUDE.md's 'Tests' section names the label list as one of the four registration places ('without the label, ctest -L skips it'). The ledger has no row for it: the 'labels' it mentions are C-01's pin labels and CI's build labels.

  The reviewer's totals are off. My scan (scratch: /tmp/claude-1000/s/255042384893/scratchpad/ics-review/SHARED-verify/scan.py) counts GUI_TESTS as labeled 'gui' and gives 237 tests / 66 unlabeled on 03-element-types, 239 / 68 on 04-ics-and-format, and 243 / 68 on 05-semantics. The reviewer's 72/74 does not count the GUI tests' label. The delta of exactly these two classes is the same either way. The neighbours TestICRegistry and TestICUnit were already unlabeled, so the severity is low.
- **Corrected fix:** Add TestICDefinition and TestICPreviewCache to a 'unit' foreach list, for example 'Element and Component Unit Tests' or 'Core Functionality Tests'.

### FORMAT-02 (partly; medium; format; at the tip: live)

- **Where:** `App/Scene/Workspace.cpp:57`, commit `81636b9ba`
- **Quote:** const QByteArray &read = scene.icRegistry()->cachedFileBytes(file);
      return ICLoader::packFileCopy(read.isEmpty() ? QByteArray() : ICLoader::fileHash(read), bytes);
- **Problem:** When an IC's file is missing at save time, the copy is saved with an empty hash. Missing is one of §2.6's four defined cases: the copy is kept and the document opens. Two problems follow. (1) A document that was written with hash H, reopened while the file is gone, and saved again now holds an empty hash: it does not save again byte for byte. (2) When that document is next opened with the file back and identical to the copy, ICRegistry::reloadChangedFileCopies compares SHA-256(file) with the empty hash, finds them unequal, and reloads. The document opens with a spurious reload step on the undo stack (stack not clean), whose undo returns an identical definition. The same happens for a file that is unreadable at save.
- **Evidence:** Workspace.cpp:54-58 (copyOf). ICRegistry.cpp:44-62: cachedFileBytes returns a static empty QByteArray when the file cannot be opened. Scene::addItem -> watchFile caches nothing for a missing file. ICRegistry.cpp:224 `if (!file.open(QIODevice::ReadOnly) || ICLoader::fileHash(file.readAll()) == savedHash) { continue; }` never matches an empty savedHash, so line 231 reloadFile runs. TestICRegistry::testReopenMissingFileKeepsTheCopy (TestICRegistry.cpp:1432-1463) opens with the file missing but never saves again. testReopenedDocumentSavesAgainByteForByte (1465) runs only with the file present. The run that would show it: save a doc, delete the IC file, load and save to a second path, then compare bytes. Then restore the file, load, and assert !canUndo().
- **Fix:** When the file is not readable at save time, keep the hash the document was opened with: carry the copy's saved hash on the IC, or in a workspace map from the copies read in WorkSpace::load. Never write an empty hash. Add the two probes above.
- **Verifier:** The mechanism is real. Workspace.cpp:54-58 copyOf hashes cachedFileBytes(file). ICRegistry.cpp:44-62 returns a static empty array, and caches nothing, when the file cannot be opened. So a save while the file is missing (Scene::addItem's watchFile cached nothing) writes an empty hash. On a later open with the file back, ICRegistry.cpp:224 compares SHA-256 (never empty) with the empty hash, the comparison fails, and reloadFile pushes an UpdateBlobCommand at open. testReopenMissingFileKeepsTheCopy asserts !canUndo only while the file is still missing. The open therefore carries a reload step even when the restored file equals the copy, and the document opens dirty. This needs no run to see: the code path is unconditional. Overstated: claim (1), that the document does not save again byte for byte, compares saves made under different conditions (file present, then file deleted). With the file missing at both the open and the save, the empty hash round-trips byte for byte. The real loss is information: the hash the document was opened with is dropped, which breaks §2.6's 'hash of the file as last read' when nothing was read in the session.
- **Corrected fix:** Keep the copy's saved hash when the file cannot be read at save time: record the hash of each copy read in WorkSpace::load (or on the IC loaded from a copy) and use it in copyOf when cachedFileBytes is empty. Never write an empty hash for a copy that had one. Probe: save with the file present, delete the file, open and save elsewhere, restore the identical file, open, then assert !canUndo() and an unmodified stack.

### HIST-1 (partly; medium; build-ci; at the tip: fixed-later)

- **Where:** `.claude/EXCEPTION_INVENTORY.md:108`, commit `9f1f197a6`
- **Quote:** | `App/Element/ICLoader.cpp:405` | `ICLoader::deserializeAndLoad()`: an IC's file that does not read | ... and | `App/Element/ICLoader.cpp:521` | `ICLoader::renderPreview()` | A definition that no longer loads: no preview |
- **Problem:** 9f1f197a6 re-lines two ICLoader rows one line too far. The throw is at :404 and the catch at :520, but the rows say :405 and :521. CI's Exception inventory workflow therefore fails on 9f1f197a6 and on the four commits after it. 52f4cf000 corrects it, so the commit that moved the sites does not carry its own inventory update.
- **Evidence:** I ran `python3 -I Scripts/check_exception_inventory.py` on a `git archive` of each commit. It exits 1 on 9f1f197a6, 2b3012c02, aa5622da1, 2c936e689 and 1fd7fb017 with: "App/Element/ICLoader.cpp:404: a throw site the inventory's 'Throw sites' table does not hold / ICLoader.cpp:405: in the inventory's 'Throw sites' table, but no throw site is there / ICLoader.cpp:520: a catch site ... / ICLoader.cpp:521: ... no catch site is there". Every other commit passes with 124 throw, 53 catch and 94 guardedSlot sites. `git show 9f1f197a6:App/Element/ICLoader.cpp` puts `throw PANDACEPTION("IC nesting depth limit...` at line 404 and `} catch (const Pandaception &) {` at line 520. `git show 52f4cf000 -- .claude/EXCEPTION_INVENTORY.md` removes the :405 and :521 rows. The ledger's F-04 records only the earlier failing pair, which is now fixed.
- **At the tip:** Fixed by 52f4cf000 on this same branch; the five intermediate commits still fail the check.
- **Fix:** Fold 52f4cf000's re-line of these two rows (and any others that 9f1f197a6 moved) into 9f1f197a6, so every commit passes the inventory check.
- **Verifier:** The defect is real. I ran `python3 -I Scripts/check_exception_inventory.py` on a `git archive` of each commit. It exits 0 on 66abca3c8, 52f4cf000 and 04-ics-and-format (124 throw, 53 catch, 94 guardedSlot). It exits 1 on 9f1f197a6, 2b3012c02, aa5622da1, 2c936e689 and 1fd7fb017, each time with the four ICLoader.cpp 404/405 and 520/521 mismatch lines. In `git show 9f1f197a6:App/Element/ICLoader.cpp` the throw `throw PANDACEPTION("IC nesting depth limit (%1) exceeded — blob may be maliciously crafted"` is at 404 and `} catch (const Pandaception &) {` is at 520. 9f1f197a6's own inventory hunk re-lines them 410->405 and 525->521, so both rows land one line off. The ledger's F-04 outcome says the inventory was 're-lined by the checker in the owning commit', which these commits contradict. Two parts of the finding are wrong. First, 52f4cf000 does not correct the bad lines: it re-lines 405->407 and 521->524 for its own code moves, and only those new values match the sites at 52f4cf000 (throw at 407, catch at 524). Second, the proposed fix (fold 52f4cf000's re-line into 9f1f197a6) would put 407/524 into 9f1f197a6, which is still wrong there. Also, CI runs only on pushed heads, so 'CI fails on' these commits means the check fails when run on them.
- **Corrected fix:** In 9f1f197a6, set the two rows to `App/Element/ICLoader.cpp:404` (deserializeAndLoad throw) and `App/Element/ICLoader.cpp:520` (renderPreview catch), the lines at that commit. 52f4cf000's hunk then re-lines 404->407 and 520->524 for its own moves. Afterwards, re-run the checker on every commit and correct the F-04 outcome line.

### PINS-03 (partly; medium; bug; at the tip: live)

- **Where:** `App/Element/ElementSerializer.cpp:474`
- **Quote:** if (element.elementType() == ElementType::IC) {
                  element.m_ports.inputs().value(port)->setName(name);
              }
- **Problem:** A snapshot restore into an IC that is already loaded fixes its pins' names, and the derivation 66abca3c8 introduces is lost. UpdateCommand (a label edit, its undo and redo) reloads the IC from an InMemorySnapshot. Element::loadState first gives each existing IC port the snapshot's saved name with setName(name). setName clears m_nameSource and sets m_sourceName to the same shown text. IC::loadState then skips the sub-circuit load when the blob or the file is unchanged (IC.cpp:231-237 blobUnchanged, :262 fileUnchanged), so loadBoundaryPorts never runs setNameSource again. After a label edit under a non-English interface, a display-segment pin keeps the old language when the language changes, and its sourceName is translated text. SystemVerilogCodeGen.cpp:183/:209 build the IC module's port names from sourceName(), so generated code then carries interface-language names. Plan §2.4 names this trap ('a property edit on an embedded IC must keep the derived names') and its test ('an embedded IC reloaded through the skipped path under the translator keeps its derived names'). The test is absent: testEmbeddedICPinNamesAreDerivedToo loads the blob only once. The same path also runs for :524 (outputs). The ledger has no row for it.
- **Evidence:** At 04: ElementSerializer.cpp:474 and :524 setName(name) on existing IC ports, in the QMap port loader used by current-format streams. Port.cpp setName(name) calls setName(name, name), which sets `m_nameSource = nullptr; m_sourceName = sourceName`. IC.cpp:221-237 has the comment 'A cosmetic property edit (e.g. the label field...) re-serializes and reloads this IC via UpdateCommand' and `if (!blobUnchanged) { loadFromBlob(...) }`. ElementSerializer.cpp:150 keepNames is true for InMemorySnapshot. TestIC.cpp:638-650 (testEmbeddedICPinNamesAreDerivedToo) makes no second load or UpdateCommand. Probe that settles it: load saveDisplayCircuit() as an embedded IC in a scene, install TagTranslator, push an UpdateCommand changing the IC's label, remove the translator, then check that outputPort(0)->name() and sourceName() hold no '_T'.
- **Fix:** In the port loader, do not rename an IC port the element already has (plan §2.4: 'The loader gives a saved name only to a port it adds'), or re-apply the pins' PinName functions after the skipped load. Add the planned skipped-path probe.
- **Verifier:** The mechanism is real. Both IC-only loops (ElementSerializer.cpp:473-475 for inputs, :523-525 for outputs) call `setName(name)` on ports the IC already has. Port.cpp:199-204 clears m_nameSource and sets m_sourceName to the saved text, which is the shown, translated name (keepNames is true for InMemorySnapshot). IC::loadState then skips the sub-circuit load when the blob is unchanged (IC.cpp:231-237) or the file is unchanged (:258-264), so loadBoundaryPorts' setNameSource (ICLoader.cpp:673/:680) never runs again. The pin stays frozen in the old language, and its sourceName, which SystemVerilogCodeGen uses, becomes the translated text. No test covers the skipped path: TestIC.cpp:627-648 loads only once. The ledger has no row. The trigger is overstated, though. At 04 a GUI label edit does not take this path: ElementEditor::apply goes through SetPropertyCommand, which calls element.setLabel() directly (Commands.cpp:764-781, :887ff) without reloading a snapshot. The IC.cpp:222-223 comment saying the label edit goes 'via UpdateCommand' is itself stale. The GUI's UpdateCommand callers do not reach an IC either: appearance needs every selected element to canChangeAppearance (SelectionCapabilities.cpp:66), and the audiobox, shortcut and trigger paths do not apply. The reachable trigger is MCP set_element_properties with 'rotation' or 'appearance' on an IC (ElementHandler.cpp:564/:604 push an UpdateCommand). Its undo and redo reload the snapshot into the live IC through CommandUtils::readElements (Commands.cpp:206-216). The reviewer's probe, which pushes an UpdateCommand directly, still settles it.
- **Corrected fix:** As the plan says, give a saved name only to a port the loader adds: drop the setName on existing IC ports at :474 and :524, since the sub-circuit load names them on every non-skipped path. Add the planned skipped-path probe: an embedded IC of saveDisplayCircuit() in a scene, TagTranslator installed, an UpdateCommand on the IC pushed, undone and redone, the translator removed, then outputPort(0)->name() and sourceName() hold no '_T'. Reword the stale IC.cpp:222-223 comment to name the paths that still reload through UpdateCommand.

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

### EMBED-09 (partly; low; doc; at the tip: live)

- **Where:** `.claude/RELEASE_NOTES.md:216`, commit `52f4cf000`
- **Quote:** the save, the new definition comes in as one step that undo reverts.
- **Problem:** reloadChangedFileCopies() calls reloadFile() once per file it collects. Each call pushes its own UpdateBlobCommand (ICRegistry.cpp:197-198), and no merge or macro applies.

  So two IC files changed since the save make two undo steps. So does one nested file that also has top-level instances: filesToReload returns [leaf, outer]. The release notes say "one step that undo reverts", and the 52f4cf000 message says "reloads the instances that nest it as one undoable step".

  Undoing only the last step leaves the instances mixed: the outer IC is back on the copy while the top-level leaf keeps the new definition.
- **Evidence:** ICRegistry.cpp:229-232 at 04: `for (const auto &file : std::as_const(reloads)) { reloadFile(file); }`. :197-198: `auto *cmd = new UpdateBlobCommand(...); m_scene->receiveCommand(cmd);`. `git grep -n mergeWith 04-ics-and-format -- App/Scene/` lists only SetPropertyCommand::mergeWith (Commands.cpp:926).
- **At the tip:** RELEASE_NOTES.md is unchanged at 05-semantics.
- **Fix:** Either wrap the open's reloads in one undo macro (beginMacro/endMacro around the loop in reloadChangedFileCopies), which would make the claim true, or change the notes and the message to "one step per changed file".
- **Verifier:** The mechanism is real. reloadChangedFileCopies loops reloadFile per file (ICRegistry.cpp:229-232), and each call pushes its own UpdateBlobCommand (:197-198). No macro or merge applies: the only mergeWith in App/Scene is SetPropertyCommand's.

  The overstatement is for two distinct changed files. The release notes (RELEASE_NOTES.md:213-215) read "opened with a file changed since the save, the new definition comes in as one step that undo reverts". Read per file, that holds: each changed file is one step.

  It is false for one changed nested file that also has top-level instances. filesToReload returns [leaf, outer] (:146-152), so one file change makes two steps, and undoing one leaves the top-level leaf and the outer IC on different definitions. That contradicts both the notes and 52f4cf000's "reloads the instances that nest it as one undoable step". The in-session onFileChanged path (:120-122) has the same two-step split. Unchanged at 05-semantics.
- **Corrected fix:** Make one file change one undo step: wrap the reloads that one change causes (filesToReload's list, in both onFileChanged and reloadChangedFileCopies) in a single macro, or a parent UpdateBlobCommand, with the failure rollback covering all of them. Keep "one step per changed file" as the documented rule for several changed files, or wrap the whole open's reloads in one macro as well. Then the notes are true as written. Add a probe with a leaf that has top-level and nested instances.

### HIST-5 (partly; low; doc; at the tip: live)

- **Where:** `Tests/Unit/Elements/TestICRegistry.cpp:871`, commit `8427d8158`
- **Quote:** testRenameOverReloadsInstance sometimes fails in TestICRegistry; it passed on the last runs and is not yet explained.
- **Problem:** 8427d8158's message reports an unexplained flake in a test the commit does not touch. The cause the ledger later found (F-19: the `renamed.tmp` assertion) was already gone from the base: at 8427d8158 the test writes `renamed-saving.panda`, a fix from ab73d69a5, an ancestor of the base. The message also misstates its own TestICRegistry probes: it names "two reloads undone in turn" (testTwoReloadsUndoInOrder, added by 499d9210c), and it omits most of the 20 probes it adds (corrupt, emptied and locked file; embed and extract undo; a reload while the simulation runs; a file in another directory; two files changing at once; a deleted instance's change).
- **Evidence:** `git grep -n 'renamed.tmp\|renamed-saving' 8427d8158 -- Tests/Unit/Elements/TestICRegistry.cpp` gives 864: `dir.filePath("renamed-saving.panda")`. `git log -S'renamed-saving' 03-element-types -- Tests` gives ab73d69a5. `git show 8427d8158 -- Tests/Unit/Elements/TestICRegistry.h` adds 20 slots, none of them a two-reloads-in-turn test.
- **At the tip:** The commit message is unchanged history.
- **Fix:** Drop the flake sentence (or point to F-19), and list the probes the commit actually adds.
- **Verifier:** The probe-list part is right. `git show 8427d8158 -- Tests/Unit/Elements/TestICRegistry.h` adds 20 slots (the corrupt, emptied and locked file; embed and extract undo; the simulation-running reload; another directory; two files at once; a deleted instance's change; and others). `testTwoReloadsUndoInOrder` already exists at 499d9210c:TestICRegistry.cpp:309, so the message names a probe it does not add and omits most of the probes it does add. The flake sentence is overstated as a defect. It records an observation made when the commit was written. That the test already writes `renamed-saving.panda` at 8427d8158 (line 864, and in the base at 03-element-types:655, from ab73d69a5) shows only that F-19's ASan cause was in a superseded version. It does not prove the observation false: F-02's watcher-timing race is still in these tests. Pointing to F-19/F-02 is enough; dropping the sentence is not required.
- **Corrected fix:** List the 20 probes 8427d8158 actually adds, and drop 'two reloads undone in turn' (499d9210c). Keep the flake sentence but point it to F-19 (a superseded version's renamed.tmp assertion) and F-02 (watcher timing), or drop it.

### HIST-11 (partly; low; doc; at the tip: live)

- **Where:** `App/Scene/ICRegistry.cpp:185`, commit `81636b9ba`
- **Quote:** // inside loadFile and Cluster D throws on the next undo lookup.
- **Problem:** 81636b9ba moves this comment into the new ICRegistry::reloadFile (it shows as an added line in the diff) but keeps a history and ID reference ("Cluster D") that names no live constraint. The text predates the branch (03-element-types:App/Scene/ICRegistry.cpp:146); the commit re-adds it instead of restating the constraint.
- **Evidence:** In `git show 81636b9ba -- App/Scene/ICRegistry.cpp` this is an added line under `+void ICRegistry::reloadFile`. `git grep -n 'Cluster D'` finds it at 03-element-types:146, at 04-ics-and-format:185 and at 05-semantics:185.
- **At the tip:** Unchanged at 05-semantics:App/Scene/ICRegistry.cpp:185.
- **Fix:** Restate the comment as the constraint, for example: "the wires would otherwise be cut by setInputSize/setOutputSize inside loadFile and the undo could not find them", with no cluster ID.
- **Verifier:** The text 'inside loadFile and Cluster D throws on the next undo lookup.' is at 04-ics-and-format:App/Scene/ICRegistry.cpp:185 and unchanged at 05-semantics. 81636b9ba only re-indents it when extracting reloadFile (diff: -73/+97). It predates the branch (03-element-types:App/Scene/ICRegistry.cpp:146), so it is pre-existing, not authored here. The claim that the comment 'names no live constraint' is wrong. Its surrounding lines state the constraint: the wires are cascade-deleted by setInputSize/setOutputSize inside loadFile, and the undo lookup then throws. Only the 'Cluster D' ID is out of line with the no-IDs-in-comments rule.
- **Corrected fix:** Replace 'and Cluster D throws on the next undo lookup' with 'and the undo's lookup of those wires throws'. Keep the rest of the comment; no cluster ID.

### PLAN-15 (partly; low; doc; at the tip: live)

- **Where:** `.claude/LEDGER_04_ics_and_format.md:12`
- **Quote:** **Open:** P4.11 (carried by plan 8's P8.15); P4.15, the rendering baseline.
- **Problem:** Several open or unchecked items appear only in prose, with no row, against the rule "An open item, a user choice or an unchecked claim written anywhere gets a ledger row":
  - the unverified hash replacements (line 10), which PLAN-08 and PLAN-09 show went wrong;
  - the Windows-only locked-file test and the windows-11-arm timing (F-02);
  - the rulings cited from the other machine (P4.D1, P4.D5, D3, D8 and the §2.3 origin wording), "left as worded";
  - F-14 and F-15, "unrecoverable";
  - the limits that a file nested only inside an embedded IC's blob is not copied and that copies are per file;
  - P4.10's re-measure finding a second open and read per instance in loadFileDirectly (0.31%), which the user's ruling did not cover.
- **Evidence:** LEDGER_04:10 "those replacements are unverified". :176-180 ("Not run here"), :271 ("Not decided here"), :27 (P4.6a "Limits"), :31 (P4.10 re-measure). The Open: line (:12) lists only P4.11 and P4.15.
- **At the tip:** Unchanged at 05-semantics.
- **Fix:** Give each a row (or sub-ID) with its status, and list them on the Open: line.
- **Verifier:** Real: some open or unchecked items have no row, against PLAN_rules' "An open item, a user choice or an unchecked claim written anywhere gets a ledger row":
  - :10, "those replacements are unverified" (and PLAN-08/09 show some went wrong);
  - F-14/F-15, "unrecoverable" (:271);
  - the rulings cited from the other machine, "left as worded" (:178, :271).

  Overstated:
  - The two limits (a file nested only inside an embedded blob is not copied; copies per file) are in P4.6a's own row (:27, "Limits: ..."), so they have a row.
  - P4.10's re-measure (the 0.31% second read in loadFileDirectly) is recorded in P4.10's row (:31). It is a measurement in a done row, not an unrowed open item, though whether the ruling covers it is arguable.
  - The Windows locked-file test and the windows-11-arm timing are assigned to CI, and the CI section (:257-260) records the Windows jobs passing on 1352fb1bd.
- **Corrected fix:** Add rows, or sub-IDs, with a status for the unverified hash replacements, F-14/F-15, and the rulings cited from the other machine. List the open ones on the Open: line. Leave the P4.6a limits and the P4.10 measurement in their rows.

### PLAN-14 (refuted; low; doc; at the tip: n/a)

- **Where:** `.claude/PLAN_rules.md:70`
- **Quote:** same change, and every code commit is listed in its row (a record commit is named in the log).
- **Problem:** Plan 4's commit ae9d94050 changed the shared rules to require that each record commit be named in the log. Plan 4's own ledger names none of its 19 record commits there. Only ae9d94050, df8862f2a and 000dc9a05 are cited anywhere, and only in the validation section.
- **Evidence:** A loop over `git log --format=%h 03-element-types..04-ics-and-format`, taking the commits whose files are all under .claude/ and grepping the ledger log (lines 273 onward), found log=0 for all 19 (20281208e, 3ec335d85, fe6b2500f, 91885c86d, 000dc9a05, 28fd2fa64, 7bcbf7d60, eb82a9827, 256c90078, 8affd5131, 2b3012c02, 2c936e689, 1fd7fb017, e797fbe0d, cafe51627, ae9d94050, df8862f2a, 36433e9da, 0dc09d998).
- **At the tip:** No 04..05 commit touches PLAN_rules.md.
- **Fix:** Name each record commit in a later log line (e.g. in the next record), or word the rule as what the ledgers do.
- **Verifier:** The finding reads "(a record commit is named in the log)" as requiring each record commit's own hash in the ledger log. The commit that wrote the rule says otherwise. ae9d94050's message: "A record commit changes only the ledger, and the log line names the code commit it records. Listing it in the row would put a record in nearly every row, so the rule asks for code commits only." Under that intent, a record commit's content is a log line naming the code commit, and the ledger's log does that (e.g. "P4.6 done (`81636b9ba`)"). A record commit cannot even cite its own hash, which does not exist yet. At most the parenthetical's wording is ambiguous, which is a style point and not a defect.

## Coverage

What each reviewer read and checked, in its own words.

### SHARED

Read in full: `git show` of a0b27c6b9, 6d41176f7, 2b1a19761 and aa5622da1, including their App, test, CMake and runner hunks. Read at 04-ics-and-format: App/Scene/ICRegistry.{h,cpp}, App/Element/ICDefinition.cpp, App/Element/ICPreviewCache.{h,cpp}, App/Element/ICLoader.cpp (lines 60-580), App/Element/ICRenderer.cpp, IC.cpp (loadState, adoptLoadedCircuit, itemChange), Scene::addItem, Workspace.cpp copyOf/fileCopiesOf, ThemeManager::setTheme, Tests/Unit/Elements/TestICDefinition.cpp, TestICPreviewCache.cpp, and the TestICRegistry helpers and nested, deletion and copy-hash tests. Also read the plan's §2.2 and §2.3 and the ledger's P4.2, P4.2a and P4.3 rows and its validation passes (F-01 to F-29, C-01 to C-15), so nothing the ledger records is reported again.

  Checked with no defect found:
  - ICDefinition's cache bookkeeping: live, released and LRU states, the budget, drop and trim, and no orphaned entries.
  - Definitions are immutable: the blob registry and records are copied before use, so no instance changes a shared definition.
  - Instance lifetime: each instance holds its definition through a shared_ptr, and undo and the clipboard hold bytes, not definitions.
  - Cycles: loadFileDirectly's s_loadingFiles plus the depth cap stop an A-nests-B-nests-A cycle, and the throw is caught by guardedSlot.
  - Concurrency: no QtConcurrent, QThreadPool, std::thread or moveToThread in App/ or MCP/Server.
  - The file-cache handoff: Scene::addItem sets the cache after QGraphicsScene::addItem; itemChange clears it.
  - The preview key does not need DPR or language: the renderer uses a fixed-size QPixmap and draws only user labels and file names.
  - The theme hook is connected after the first render.
  - The four-place registration of TestICDefinition and TestICPreviewCache, apart from the labels (SHARED-4).

  Status at the tip: `git log 04-ics-and-format..05-semantics` touches none of ICRegistry, ICDefinition, ICPreviewCache, ICLoader, IC, Scene or Workspace, and the CMake diff does not touch these labels, so every finding is live.

  Not run (static review only):
  - The scenarios in SHARED-1 to SHARED-3 are traced from the code, not executed. Each finding names the probe that would confirm it, in TestICRegistry using reportChanged(), and in TestICPreviewCache.
  - That Qt drops a watch when its file is deleted comes from the project's own comment (ICRegistry.cpp:166) and the existing own-file deletion test, not from Qt's source.

### BUILD

Read: the full App/MCP diff 03-element-types..04-ics-and-format (2673 lines; saved to /tmp/claude-1000/s/255042384893/scratchpad/ics-review/BUILD/app.diff), the test diff (4708 lines; tests.diff), and at the tip every new source in full: ICDefinition.{h,cpp}, ICPreviewCache.{h,cpp}, PinOrder.{h,cpp}, ICFileCache.h, the changed parts of ICRegistry.cpp, Workspace.cpp, IC.cpp and ICLoader.cpp, Scene.cpp's addItem hunk, and the CMakeLists.txt test/label/ALL_TESTS sections.

  Checks run:
  - Registration of the two new classes (TestICDefinition, TestICPreviewCache): source list, runner include and registry, add_test, ALL_TESTS: all present. The label list is missing (BUILD-01).
  - CMakeSources sort: a case-insensitive adjacency script (sortcheck.py) over the tip and the base. The only inversion is the pre-existing RESOURCES one (Interface.qrc before Fonts.qrc), so F-25 is fixed.
  - Unity-collision scan of the new anonymous-namespace names (Entry, Cache, cache, drop, trim, kDefaultBudget, PreviewEntry, PreviewCache, copyOf, fileCopiesOf, savedFileCopy, boundaryLabel, boundarySourceName, pinNameOf, pinNamesOf): none collide. Commands.cpp's drop is in the named CommandUtils namespace.
  - windows.h macro names in the two test files that now include windows.h: none.
  - Narrowing scans (qsizetype to int, a QWARN, a float passed as qreal, a structured-binding capture): clean.
  - Scripts/fix_style.py run on a scratch copy of the tree: 808 files checked, 0 changed. The repo stayed clean.
  - No tr(), translate() or PANDACEPTION text was added or removed, so the translatable-strings golden is unaffected. No Scripts, MCP, .github, cmake or Tests/Fuzz changes. The fuzz harnesses use no removed API (previewPixmap, genericProperties, old buildPortMetadata).
  - Scripts/check_exception_inventory.py on the exported tip and on the base: both pass with the same counts (124 throw, 53 catch, 94 guardedSlot). The branch adds no throw, catch or guardedSlot site.
  - New routes to existing throws, traced to their entry points:
    - WorkSpace::load -> ICRegistry::reloadChangedFileCopies -> reloadFile rethrow. Reached through WorkspaceManager::loadPandaFile, inside OPEN-Q's guardedSlot, and through MCP.
    - IC::loadState -> savedFileCopy -> readBoundedBlobMap. Its rows already list OPEN-Q and MCP.
    - The hover path ICPreviewCache::preview -> renderPreview, which catches Pandaception as the base did.
    - Scene::addItem -> watchFile, which does not throw.
    - None of these escapes into Qt. One is a boundary that aborts the whole open where the spec asks for the session's behaviour (BUILD-03).
  - CI (read-only gh): Build run 41676795106 on c162d8ffa, whose App/MCP/Tests/CMake code is identical to the tip's (git diff --stat is empty). Every job passed: debian-i386, ubuntu GCC 13 release, mega unity, no unity/PCH, ubuntu arm, windows 2025 Qt 6.12/6.8.3, windows-11-arm, macos-15 Qt 6.8.3. The run counts as failed only because macos-26 Qt6.12.0 was cancelled: the API shows no runner and no steps (queued 71 minutes, never picked up), so that is not a code failure. Sanitizers, Exception inventory and Lint passed on c162d8ffa. The runs on the tip 0dc09d998 were still queued.

  Not checked:
  - Apple clang on macos-26 (that job never ran on this code). Clang, ASan and UBSan locally, by project rule.
  - No build or test was run. BUILD-03 needs the probe described in its fix to confirm empirically.

  Ledger items not re-reported: F-04, F-25, C-07.

### RELOAD

I read all five unit commits in full with `git show`: dcf3a4557, 499d9210c, 76c8b225d, 8427d8158 and f986dec5c. I also read the code around them at 04-ics-and-format, exported to /tmp/claude-1000/s/255042384893/scratchpad/ics-review/RELOAD/: ICLoader.cpp, IC.cpp, the UpdateBlobCommand, UpdateCommand, DeleteItemsCommand and ChangePortSizeCommand parts of Commands.cpp, and the readItems/loadList helpers. In ICRegistry.cpp I read onFileChanged, reloadFile, reloadTargetsAtomically, rollbackElements and embedICsByFile/extractToFile. I also read Scene::deserializationContext, Workspace.cpp (saveChildICBlob, fileCopiesOf/copyOf), the ElementSerializer port load (addPort/removeSurplusInputs), ElementPorts::addPort, ConnectionSerializer::load and ClipboardManager. For comparison I read IC::loadState at 03-element-types.

  On the test side I read every reload-undo probe in TestICRegistry (lines 150-400 and 826-1420), the seam probe in TestICInline, and the save, reopen and ten-cycle helpers in TestSceneUndoredo. I traced the QEXPECT_FAIL marks across dcf3a4557, 499d9210c, 8427d8158 and f986dec5c. No reload mark remains at 04; the only one left is TestPortReaders:131, which is outside plan 4. I read the plan (§1.2, §2.1, §2.5, §2.6) and the whole ledger, including its validation section, so as not to re-report what it already records. For status_at_tip I checked 05-semantics: `git log 04-ics-and-format..05-semantics` shows no change to ICLoader.*, IC.cpp, Commands.cpp, ICRegistry.cpp, Scene.cpp, Workspace.cpp, ElementSerializer.cpp, TestICRegistry.cpp, TestICInline.cpp or the plan-4 ledger, so every finding is live.

  Not done (static review only): no build and no test run. Each finding names the run that would settle it. I did not read TestCommands, TestPropertyShortcutHandler or the TestICController probe bodies in full; I sampled TestSceneUndoredo's save/reopen probes and the cycle helpers. I did not check reload-during-open-macro paths beyond confirming that every beginMacro/endMacro pair in App/ is synchronous. I did not decode any .panda files, since no format question arose in this unit.

### FORMAT

Read at 04-ics-and-format: App/IO/Serialization.cpp (header, payload, metadata, blob registry, new fileCopies functions), App/Scene/Workspace.cpp (save(stream), save(fileName) including the inline-IC branch, load, loadFromBlob, pinsInOrder/takeLoadedOrder, copyOf/fileCopiesOf), App/Element/IC.cpp (loadState old and QMap paths, copy lookup), ICLoader.cpp (loadFile, loadFileDirectly, migrateFile, processLoadedItems, deserializeAndLoad, loadFileCopy, pack/unpack, fileHash, header naming), ICRegistry.cpp (cache, watch, onFileChanged, filesToReload, reloadFile, reloadChangedFileCopies), ICDefinition.cpp, PinOrder.cpp/.h, ElementSerializer port save, VersionInfo predicates, TestFiles.cpp (testSavedPayload, testBackwardCompatibility), the TestICRegistry copy/nested/reopen tests and the TestICUnit pin-order tests, DEVELOPER_GUIDE format section, plan 4's section of RELEASE_NOTES.md, plan and ledger (including the adversarial-validation section; nothing it records is reported again). Commit messages of the four golden-changing commits.

  Goldens: I extracted Tests/Integration/SavedPayload at 03-element-types, 81636b9ba, 66abca3c8, 9f1f197a6, 52f4cf000 and the tip into /tmp/claude-1000/s/255042384893/scratchpad/ics-review/FORMAT/g. Then I decoded all 410 payloads with a Python QDataStream reader I wrote (tools/qds.py, meta.py, copies.py, cmp.py, labels2.py, taildiff.py, nestedcmp.py). This covers all of BackwardCompatibility (22 version dirs), Examples, ICComponents, Fixtures and Perf, not a sample. Every changed byte has a named cause:
  - 81636b9ba: 180 payloads gain fileCopies only, with the element tail unchanged.
  - 66abca3c8: 410 payloads, inputLabels/outputLabels only. Of 3,478 changed labels, 125 drop a [..] suffix, 1,384 drop " 1", 961 change from empty to the type name, and 1,008 change from an empty label plus port name to the type name plus port name.
  - 9f1f197a6: all 410 gain inputOrder/outputOrder. 13 also change the tail, and every differing double is a position moved to the 8-px grid.
  - 52f4cf000: 70 payloads, fileCopies only. The old copies are kept and nested copies added, 3,336,330 -> 4,099,478 bytes.
  - No change was left without a cause.

  Layout and copy checks:
  - All 496 copies at the tip are QMap{bytes,hash}, with hash = SHA-256(bytes).
  - Every copy is byte-identical to the IC file in the tree.
  - Copy keys are bare file names, so no absolute paths are saved.
  - The order keys are decimal makeSerialId values, matching the code. Slim streams write no port serial ids; connected ports' ids appear in connection records.

  Format version: FormatRev and header.bin are unchanged, by design (P4.D4).

  Status at tip: 04-ics-and-format is an ancestor of 05-semantics, and `git log 04-ics-and-format..05-semantics` touches none of Workspace.cpp, ICRegistry.cpp, IC.cpp, ICLoader.cpp, ICDefinition.cpp, the ledger or the release notes. Every finding is live.

  Not checked: no builds and no test runs, per the constraints. Each finding names the run that would confirm it. The growth figures (FORMAT-05) come from a Python model that re-compresses the goldens with zlib level 6, not from the application.

### EMBED

Read in full: `git show` of 81636b9ba and 52f4cf000 (App code and tests; the goldens were decoded, not diffed). At 04-ics-and-format I read IC.cpp/.h (save, loadState, loadFile, loadFileCopy, savedFileCopy), ICLoader.cpp (loadFile, fileBytes, loadFileDirectly, deserializeAndLoad, renderPreview, loadFileCopy, pack/unpack/fileHash), ICDefinition.cpp's constructor, ICRegistry.cpp (cachedFileBytes, watchFile, onFileChanged, filesNesting, filesToReload, reloadFile, reloadChangedFileCopies, onDirectoryChanged), Workspace.cpp (copyOf, fileCopiesOf, save(), save(stream), load(fileName), load(stream), autosave), Scene::addItem's watch hooks, WorkspaceManager::loadPandaFile, ExternalFilePath.h, Serialization's header/payload/bounded readers and deserialize/serializeFileCopies, and VersionInfo. I compared with 03-element-types and with master's bounded readers (master has the same FormatRev::current Rev101 and treats a QByteArray metadata value as an unknown key it ignores, so an older reader skips `fileCopies`). I read the plan's §2.6 and P4.D2, the ledger's P4.6 and P4.6a rows, its verification and limits, and the adversarial-validation section. Anything those record as found or open is not reported here: F-01, F-10, F-16, the per-file not per-instance limit, and blobs not copied.

  Decoded with a Python QDataStream reader of my own, kept in /tmp/claude-1000/s/255042384893/scratchpad/ics-review/EMBED/. dec.py, scan.py and growth.py ran over all 411 SavedPayload goldens and the 73 component files:
  - Every copy's hash is the SHA-256 of its bytes.
  - Keys are bare file names, and the QMap order is deterministic.
  - The size claims in 52f4cf000 check out exactly (3,336,330 to 4,099,478 bytes), and the golden counts are 180 and 70.

  Verified, no finding: exact bytes, keys and packing are deterministic; no format bump is needed because the key is additive; an older release ignores the key; a document without copies reads as before; the "file present, same hash" path; unity-build name collisions (none); header includes for CI's compile-alone build; no new tr() strings.

  Considered and not reported:
  - Copies embed old IC files verbatim, so a document now carries the absolute paths those pre-4.1 files hold (for example 'C:/Users/Torres/Dropbox/...' inside the v4.0.0-rc2 copies). The same bytes already travel in the IC file that the Save step copies next to the document.
  - An unreadable file is treated as gone, and the user is not told; both are by design.

  Not run (read-only, no builds): every behavioural claim below is from reading the code, with the exact probe that would settle it given in each finding.

  Outside this unit: at 05-semantics, the regenerated Tests/Integration/IC/Components/level5_up_down_counter_4bit.panda and level5_modulo_counter_4bit.panda (779db7659) have `fileBackedICs` but no `fileCopies`, which the tip's WorkSpace::save would write. They were probably generated before the copies existed and carried through the restack. This was not investigated further.

### PINS

Read both commits in full: 66abca3c8 (pin names) and 9f1f197a6 (pin order and snap on load), code and tests, with their records. Compared ICLoader (processLoadedItems, loadBoundaryElement, buildPortMetadata, migrateFile, renderPreview) across master, 03-element-types, 66abca3c8^, 9f1f197a6^ and 04-ics-and-format. Also read in full at 04: PinOrder.cpp/h, the Workspace save/load/loadFromBlob/autosave/pinsInOrder/takeLoadedOrder/recordPlacedPins, Port name functions, DisplaySegments, the Display7/14/16, InputRotary, Led and Node port attributes, Element layoutPorts/itemChange/snapLoaded, the ElementSerializer port-name save and load, the IC::loadState skip path, and the codegen and MCP readers of port names. Read the plan (sections 2.4 and 2.9, decisions D3 to D5), the ledger rows P4.4 and P4.12 with the whole adversarial-validation section (F-*/C-* are not re-reported), the RELEASE_NOTES plan-4 section and the DEVELOPER_GUIDE pin text.

  Decoded saved-payload goldens with a Python QString extractor (scripts in /tmp/claude-1000/s/255042384893/scratchpad/ics-review/PINS/py/):
  - String multisets and sequences on both commits against their parents.
  - Order-key presence counted at 9f1f197a6^ and 9f1f197a6.

  Ran Scripts/check_exception_inventory.py on archives of 66abca3c8, 9f1f197a6, aa5622da1, 52f4cf000^, 52f4cf000 and 04-ics-and-format. Emulated PinOrder::comparePorts in Python for multi-port boundary elements. Checked each finding against 05-semantics: the only later commits touching these files (d5a3721ba, 506c9cda7) are unrelated.

  Not run (no builds or tests): every runtime claim is from code reading. Each finding names the probe that would settle it. I did not check whether any shipped example or user IC contains an InputRotary with 3 or more outputs, a Display14/16, or a rotated or flipped multi-port boundary element as a boundary; no saved-payload golden does.

### PLAN

I read all of PLAN_04_ics_and_format.md, LEDGER_04_ics_and_format.md (rows, the undo-probe section, "Verification and limits at the tip", "Adversarial validation, pass 2", the log), RENDERING_BASELINE.md, RELEASE_NOTES.md's plan 4 section, and the plan-4 diffs of PLAN_rules.md and EXCEPTION_INVENTORY.md. CLAUDE.md is unchanged in 03-element-types..04-ics-and-format.

  Hash and commit checks:
  - Every 9-to-40-character hash in the plan, ledger, release notes and baseline was checked for existence, for ancestry of 04-ics-and-format with merge-base --is-ancestor, and for its subject.
  - Every one of the 33 commits was classified as code or record. All 14 non-.claude commits appear in a row's Commits column.
  - The validation section was compared with its pre-fold copy (c162d8ffa:.claude/VALIDATION_04_ics_and_format.md) to find re-map errors.

  Code claims checked by static reading at 04-ics-and-format:
  - ICDefinition (key, charge, main-thread assert, 32 MiB budget).
  - ICLoader includes and the ICFileCache seam.
  - ElementSerializer's port-name save and load.
  - IC::loadState's skip paths.
  - Port::setName.
  - ICRenderer's origin guard.
  - Test names cited by the ledger (all exist).
  - Registration of TestICDefinition and TestICPreviewCache (all four places).

  Golden counts and causes, decoded with Python from git show of the .payload blobs, each commit against its parent:
  - 66abca3c8: 410 changed. 42 of them hold no " [" suffix.
  - 81636b9ba: 180 changed.
  - 52f4cf000: 70 changed, 3,336,330 to 4,099,478 bytes. Matches the ledger.
  - 9f1f197a6: 410 changed. All gain both order keys; no parent holds them, nested zlib streams included.

  Exception inventory: I exported the tree with git archive and ran Scripts/check_exception_inventory.py. It passes (124/53/94). I also read the catch rows' notes against the throw; lines at 03, 04 and 05.

  Status at the tip: git diff 04-ics-and-format..05-semantics shows no change to LEDGER_04, PLAN_04, plan 4's RELEASE_NOTES section, ElementSerializer.cpp or TestElementSerializer, and the inventory notes are still stale at 05.

  Not checked:
  - Anything needing a build or a run: test counts, mutation results, callgrind numbers, the 5.2.2 compatibility check. The runs that would settle PLAN-01 and PLAN-02 are named in those findings.
  - The rulings cited from another machine.
  - CI run IDs.

### HIST

I read all 33 commits in 03-element-types..04-ics-and-format: each message and stat, and the full App and Tests diffs of the 13 code commits. Checks I ran:
  - Every QEXPECT_FAIL added or removed, counted per commit. The 8 marks added by dcf3a4557, 499d9210c and 8427d8158 are all removed in f986dec5c (5), 81636b9ba (2) and a0b27c6b9 (1). Only the TestPortReaders mark from base remains.
  - Self-containment: a scan of identifiers added by each code commit that do not exist in App/MCP at that commit but do exist at 05-semantics found none (only comment words). Test helpers and seams exist in each commit's own tree.
  - Scripts/check_exception_inventory.py run on an export of every commit (34 trees). It fails on 9f1f197a6 through 1fd7fb017.
  - Registration of the two new test classes in the four places.
  - Added comments scanned for history and IDs.
  - Every 9-character hash in the ledger resolved and checked for ancestry.
  - Payload goldens decoded statically (UTF-16BE strings and key counts) for 66abca3c8 and 9f1f197a6; payload byte totals for 52f4cf000 and 81636b9ba (these match their messages).
  - Scripts/fix_style.py run on an exported tip tree: no changes.
  - Status at 05-semantics checked for each finding.

  Not done:
  - No build or test run, so whether each intermediate commit compiles and passes is unverified. The exact run would be, per code commit: `cmake --build --preset relwithdebinfo` followed by `./build-relwithdebinfo/test_wiredpanda TestICRegistry` (and TestICInline, TestCommands, TestSceneUndoredo, TestICDefinition, TestICPreviewCache, TestICUnit, TestFiles).
  - Payload decoding is by string extraction, not a full QVariant parse.
  - Defects outside HIST (preview staleness after a nested-file change, per-nest undo steps) were not examined.

  Scratch files are in /tmp/claude-1000/s/255042384893/scratchpad/ics-review/HIST/.
