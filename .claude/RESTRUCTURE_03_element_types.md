# 03-element-types: restructure plan

Static analysis of the 159 commits in `583ea954d8..f42a95353a` (02c tip `583ea954d8`, branch tip `f42a95353a`): 74 commits change code, tests or a golden, and 85 are docs-only (plan and ledger text, restack records, hash re-maps). Every code hunk was read, in the full patch: the mechanical halves of the large test diffs were cancelled by a filter that maps the old accessors and the new parameter calls onto one spelling, and the remainder was read line by line. The docs commits are covered by class, not one by one; two of them (`dc595977d6`, `4a29c6cb72`) were read in full. No builds or tests have been run: this is a static analysis, and the compile claims below were checked by `git grep` at each commit, not by a compiler.

Hashes in the ledgers are stale by design and are not findings.

## Current state

| Group | Commits | What it is |
|---|---|---|
| 1. Safety net | 1 | `e2d912f175` pins every element body (geometry and pixels) before anything moves |
| 2. Rename and names | 6 | `a88059e7b5` rename, then ports from attributes, derived port names, help on demand, the model include check, `ElementMetadata` to `ElementTypeDescriptor` |
| 3. Tone and parameter store | 10 | The Tone property and the rotary pixmap go; the parameter store, the inputs', clock's, colours', audio outputs' and truth table's parameters; the flags and the save/load by schema |
| 4. Change funnel and presenters | 30 | One change funnel; measure and paint through presenters; pictures move to presentation; the picture slot, the displays, footprints, the IC, the label and the painter; the variant budget; perf commits; the kernel names; appearance slots saved by key |
| 5. Properties, MCP, audio, dispatch | 13 | `SetPropertyCommand` and the Tx rule; the editor's descriptors go; MCP's keyed table and writes through the command; the schema tests; the scene dispatches operations and double-clicks; the audio service; the shared test helpers |
| 6. Plain elements | 13 | The gates, constants and line; flip-flops; multiplexers and truth table; the segment displays; the LED; the buzzer and audio box; node and text; the inputs' interface; the clock; the rotary; the switch and push button; the base's parameter accessors go |
| 7. Golden record | 1 | `4a29c6cb72`: a docs commit that also removes two translatable-strings golden lines (`C6`, `C7`), which the code stopped translating at `a891dab8f9` |
| Docs | 85 | Ledger and plan records, restack records, hash re-maps, one `CLAUDE.md` bullet (`3b63652a8f`), one `CLAUDE.md` pitfall line inside a ledger commit (`585b99fe68`), the developer guide and release notes (`dc595977d6`), `RENDERING_BASELINE.md` (`5156b7b826`, `743ddfd7df`), and the tip's inventory re-line (`f42a95353a`) |

Groups 1 to 7 total 74 code-touching commits (73 plus `4a29c6cb72`); groups 1 to 6 are the 73 that change code.

## Blockers: the stack does not compile at the commits named

Each was verified by `git grep` at the commit named, and the residue was traced to the commit that clears it. A compile blocker breaks `ctest` and every target that includes the file, so each must be fixed in the commit that introduces it, not in a later one.

1. **`2d9905a3c6`: `new And` left in `Tests/Unit/Scene/TestScene.cpp:~1493`.** The commit deletes `GraphicElements/And.h`, and the include at line 44 goes with it. The line is replaced only in `07fe098f5c`. The test target does not build from `2d9905a3c6` to `07fe098f5c`. Fold the replacement (`ElementFactory::buildElement(ElementType::And)`, with `ElementFactory.h` included) into `2d9905a3c6`, and drop the hunk from `07fe098f5c`.

2. **`77df469bcd`: `emit gate->inlineEditRequested(gate);` at `Tests/Unit/Scene/TestScene.cpp:1426`.** The commit removes `Element::inlineEditRequested` (the signal) and does not touch this line. Seven commits (`77df469bcd` to `b478fd2229`) do not compile without the fix, which is `scene->doubleClicked(*gate)` (the double-click routing was verified against the Qt source for `8e39e03aac`). Fold the fix into `77df469bcd`.

3. **`f733540485`: `auto *flipFlop = new DFlipFlop();` at `Tests/Unit/Commands/TestCommands.cpp:1159`.** The hunk at line 1127 fixes only the first `DFlipFlop` construction in that file. The second is cleared at `07fe098f5c`. Fold the line into `f733540485`.

4. **`4304a11fbc`: the LED's residue.** `new Led()` or `std::make_unique<Led>()` remains at `Tests/Unit/Commands/TestCommands.cpp:1157`, `Tests/Integration/TestArduino.cpp:1735`, `Tests/Integration/TestSystemVerilogExport.cpp:305`, `Tests/Integration/TestMainWindowGui.cpp:94` and `Tests/System/TestBewavedDolphinGui.cpp:1045`, and `Tests/Unit/Wiring/TestConnection.cpp:20` still includes the deleted `App/Element/GraphicElements/Led.h`. All are cleared at `07fe098f5c`. Fold them into `4304a11fbc` as `buildElement(ElementType::Led)` (or `Element{ElementType::Led}`), and drop the include.

5. **`406d0f0876`: `App/UI/ElementEditor.cpp:1014` `static_cast<AudioBox *>(elm)->setAudio(filePath);`.** `AudioBox` is deleted in this commit. The line becomes `elm->setParam(ParamId::AudioFile, filePath)` in `8b6fcadb74`; fold that form into `406d0f0876`.

6. **`5069007228`: the `Node` class's residue.** The `Node` class is deleted in this commit, and three groups of tests still use it. (a) `std::unique_ptr<Node>(qobject_cast<Node *>(ElementFactory::buildElement(ElementType::Node)))` in `Tests/Integration/TestArduino.cpp:1728` and `Tests/Integration/TestSystemVerilogExport.cpp:298`, cleared at `07fe098f5c`. (b) `new Node()` at `Tests/Unit/Ui/TestElementEditor.cpp:1169`, `1172`, `1202` and `1206`, which the notes did not record: the lines persist through `07fe098f5c` (where they sit at 1166 to 1203) and are cleared only by `8b6fcadb74`. Fold the replacements (`std::unique_ptr<Element>(ElementFactory::buildElement(ElementType::Node))`, and `ElementFactory::buildElement(ElementType::Node)` for the `new Node()` sites) into `5069007228`. Checked by `git grep` at each commit: `new Node(` and `qobject_cast<Node` are absent from `8b6fcadb74` onward.

7. **`8e16364248`: `apply(...).command` and a mismatched `QCOMPARE`.** `Tests/Unit/Commands/TestCommands.cpp:1199` reads `.command` from `SetPropertyCommand::apply()`, which returns `SetPropertyCommand *` at this commit (`Commands.h:326`); the change to a value with `.command` is `382901b44a`. `TestCommands.cpp:2615-2616` (`testSetPropertyCommandSetsAnInputsLockAndValue`) compares `std::optional<ElementProperty>` with `ElementProperty` in `QCOMPARE`, which does not compile. Both persist to the tip. Fold `382901b44a` into `8e16364248`, and fix the `QCOMPARE` in that same commit.

8. **`9687d37120`: `Element::boundingRect() const final`.** `App/Element/GraphicElements/InputRotary.h:73` and `InputRotary.cpp:152` still override it, which is "cannot override final function". `eb2e2638aa` removes the rotary's override, and is the only commit where it is gone. Fold the rotary's override removal from `eb2e2638aa` into `9687d37120` (or rename it to `measureBoundingRect()`, as the notes' alternative). The commit that makes it final must be the one that stops the override.

Residue sweeps run for the removed accessors (`9d60e833f0`, `8b6fcadb74`) and for the removed classes (`And`, `Led`, `Node`, `AudioBox`, `DFlipFlop`, `GraphicElement`) found only the blockers above. Restrict such greps to `*.cpp` and `*.h`: a golden's text rows truncated the first sweep of `2d9905a3c6` and hid blocker 1.

## Behaviour and guarantee findings

9. **`05c9b6cb6d`: `checkLoad` runs after the data is applied on the old-format path.** In `Element::loadState` (`ElementSerializer.cpp:95-115`), the old-format path calls `checkLoad` after `applyTrailer` and `loadParameters`. The descriptor's doc says `checkLoad` runs "before any of it is applied". Fix in the commit: call `checkLoad(*this, record.inputCount, record.outputCount)` right after `readTrailer` on the old path, and drop the call after the apply.

10. **`eb2e2638aa`: the rotary's bounds lose the marks until `fe7b62b72f`.** The rotary's `boundingRect` override goes in `eb2e2638aa`, and the union that includes the marks is restored only in `fe7b62b72f`. `testRotaryMarksPastACustomPictureStayInTheBounds` should fail at `eb2e2638aa`. Fold `fe7b62b72f` into `eb2e2638aa`. Two more folds belong here: `f634ec73b4` (moves `ChangeBatch` up to include `setLabelAnchor`, which is the same construction batch), and `5d6115dca1` (a test expectation for the pivot move made in `eb2e2638aa`).

11. **`495d377536`: `shown()` returns a pointer into a `QHash` that a later `shown()` can evict.** The variant budget's `dropLeastRecentlyShown` removes entries, so a `const PictureVariant *` held across another `shown()` call dangles. Every caller found in this commit uses the pointer at once (the presenters' `paintBody` and `pictureRect`), so this is latent. Fix in the commit: say in the header that the pointer is valid until the next `shown()`. Open: grep the callers at the tip to confirm none holds it across a call.

12. **`3e72e36d7a` (N6): a stale failure for an empty slot.** In `appearanceChanged`, an empty asked path takes the `continue` before `m_failedPaths[slot].clear()` and before `m_pictures[slot]` is updated, so an earlier failure stays recorded for a slot that no longer asks for a file. Low severity. Open: whether an empty path is reachable (`setAlternativeAppearanceAt("")` or an equivalent). If it is, fix the order in `3e72e36d7a`.

13. **`d09c8b4c75`: `ElementHandler::KeyedProperty` and `keyedProperties()` move into `ElementHandler` here.** They were in an anonymous namespace in `fe86daf7e0`, and the move belongs in that commit, where the table is introduced. Fold the move into `fe86daf7e0`; the header then compiles at both commits (verified in the diff).

14. **`b9d49af309`: the MCP handler dereferences `scene` with no guard.** The old code had `if (scene)`; the new one does not. Verify at the tip whether `scene` can be null on that path. Open.

15. **`26da187b31`: `Element::setParam` on a wrong-kind value now asserts in debug.** The `Q_ASSERT_X` at `Element.cpp:~155-158` makes a debug build stop where the release build changes nothing. The commit's tests pass the right kind, so this changes a debug-only behaviour. Open: run-only check that no caller in `App/` or `MCP/` sends a wrong kind (grep finds none statically).

## Message and accuracy findings

16. **`a891dab8f9`: the golden loses 7 lines, the message says nine.** The message says "their nine lines leave the golden" and "C6 to C7"; the commit removes `A6`, `B6`, `D6`, `E6`, `F6`, `G6` and `Tone:`. `ElementEditor C6` and `ElementEditor C7` stay until `4a29c6cb72`, which also removes them. `AudioOutput.cpp:56` keeps `C6` and `C7` as plain keys of a `QHash`, not as `tr()` sources, so the removal is right. Fold the `4a29c6cb72` line removals into `a891dab8f9`, and correct its message to say seven, with the reason for C6 and C7.

17. **`1c57f3562f`: the message overclaims its test.** The message says `TestParameters` checks each type's schema against the keys and defaults of its `save()` and `load()`. The test (`testEachTypeHasTheParametersOfItsSchema`) compares the written output with a hand-written `QHash` that lists only `Node`; it never calls `save()` or `load()`. Either implement the claim in the test, or reword the message. Medium.

18. **`a88059e7b5`: the rename carries two non-rename hunks.** `Simulation.cpp` (around line 648) turns `auto *successor = endPort->element(); if (successor)` into `if (auto *successor = endPort->element())`, and `TestSimulation.cpp` changes `qobject_cast<Node *>(buildElement(Node))` to `unique_ptr<Element>(buildElement(Node))`. Both are behaviour-neutral, but a rename commit should be provable by a substitution. Move both hunks into `0f9a84d5bb`, the next commit that restructures these files, or state them in the message.

19. **`585b99fe68`: `CLAUDE.md` edited inside a ledger record.** The commit "record P3.12c" also adds a GCC `-O3` pitfall line to the project's `CLAUDE.md`, indented with two spaces. A rules change does not belong in a ledger record. Move the `CLAUDE.md` hunk to its own commit (or to the commit that found the pitfall), and check its indentation against its neighbours.

20. **`bc36d2e87c`: a dead field.** It adds `ElementTypeDescriptor.hasColors`, the four `.hasColors = true` initialisers, and `ElementInfo.h:89`, and nothing reads them (`Element` now answers `offersParam`). Fold the removal into `bc36d2e87c` itself, so it does not land dead.

21. **`b986f5e349`: a comment names a removed field.** `Commands.cpp:1261` (the LCOV note on the morph's delay copy) says "Clock is the only element type with hasDelay=true", and the flag is gone in this commit. Reword it in `b986f5e349`, to "a Delay".

22. **`489b840b91`: a duplicate load of the AudioBox's file.** On a changed path load, `parameterChanged` calls `loadAudio`, and then the descriptor's `loaded` hook calls it again. Correct, but wasteful. Open: confirm whether `19b6fd8e9c`'s removal of `loaded` resolves it at the tip; if not, drop the call in the hook when the path changed.

23. **`dc595977d6` (docs) and the release notes.** The guide's claims (the symbols, the IC overrides, the 31 element files, the Tone box, the 0.35 default volume, the `GraphicElement` removal) were checked against the code at the commit and hold. The release-notes section for plan 3 is 69 lines, names plan IDs, and says "not yet confirmed by ear" for the audio; the project's release-notes style is short and user-facing. Keep the guide. Move the release-notes section out of the commit, or trim it when the release is cut. Open: the release notes say "files saved by this version open in the previous release", beside an on-disk change (appearance slots saved by key) and a refusal rule for slots added later. Nothing read establishes the first claim. Needs a ledger row before it is published.

24. **`36aa56ab0b`: `TestDisplays.cpp` includes too little.** `testASegmentsNewLevelRepaintsTheDisplay` (around lines 588-639) calls `QCoreApplication::processEvents` and `std::as_const` without `<QCoreApplication>` and `<utility>`. The project's per-source CI build compiles each file alone, so this fails there. Add the two includes in `36aa56ab0b`.

25. **`77df469bcd` (nit): `trackHover` emits two signals for one position.** It emits `icPreviewRequested` and then `icPreviewMoved` in one call (`previewAt(hovered, true)` then `previewAt(hovered, false)`). The old code emitted `Requested` on enter and `Moved` only on a move. Verify against `SceneUiBinder`. Open.

## Inventory (branch-wide, process)

26. **The exception inventory fails at 65 of the 66 commits that touch `App/` or `MCP/Server/`.** `Scripts/check_exception_inventory.py` runs on a `git archive` of each commit (`inv_range.txt`, format `<hash> rc=N findings=M`). Only `a88059e7b5` passes. The failures run from 2 to 220 findings: `19b6fd8e9c`, `ac755cb7ac`, `4c60a008d1`, `07fe098f5c` have 218 each, and `8b6fcadb74` has 220. The tip (`f42a95353a`) passes only because of its re-line commit. Project rule (`CLAUDE.md`, "Exception sites"): an edit above a site moves its row in the same commit. Fold each commit's row moves into that commit; drop `f42a95353a`. Two specific rows: `05c9b6cb6d` leaves `Demux.cpp:245` stale and adds an unclassified throw at `Demux.cpp:76`.

## Per-commit verdicts (the 74 code-touching commits, in branch order)

Verdicts use the plan's vocabulary: **keep**, **fold** (into the commit named), **move** (to another commit or branch), **split**. A fold is a hunk that belongs to another commit's subject: a fix for a compile error, a missing row or a golden line. "Verified" means the notes record the commit's claims checked against the code at it.

### Groups 1 to 3

| # | Commit | Subject (short) | Verdict | Folds and fixes |
|---|---|---|---|---|
| 1 | `e2d912f175` | pin every element body's geometry and pixels | keep | Test-only, the safety net for the rest of the branch. Every helper it uses exists at the base. Nit: blank line before the closing brace at `TestElementBodySnapshot.cpp:703`. |
| 2 | `a88059e7b5` | rename GraphicElement to Element | keep; **move** two hunks | Move the `Simulation.cpp` `if (auto *successor …)` change and the `TestSimulation.cpp` `unique_ptr` change to `0f9a84d5bb` (finding 18). Otherwise a pure rename, verified by substitution. |
| 3 | `0f9a84d5bb` | ports take places and names from attributes | keep | Takes the two hunks from `a88059e7b5`. Adds `testPortUpdateKeepsFieldsAttributesLeaveUnset` and `testRxInputStaysOptionalThroughEditUndoRedo`; the "shown to fail" claims are open (run-only). The `rotatesGraphic` set is verified (only Buzzer, Clock, Display7/14/16, InputButton/GND/Switch/VCC, Led). |
| 4 | `004e60d379` | a segment's port name is derived when asked | keep | No finding recorded. |
| 5 | `6b4323c877` | name an element and show its help text on demand | keep | Test renames only, with the names verified. |
| 6 | `ec48551c30` | check that the model includes no presentation header | keep | CMake part read in full: `cmake/CheckModelIncludes.cmake` and `Tests/Build/TestModelIncludeCheck.cmake`. Registration of the test is not re-checked here. |
| 7 | `f04f4021c8` | rename ElementMetadata to ElementTypeDescriptor | keep | Mechanical rename checked by `mech.sh`, plus the API change it names. |
| 8 | `a891dab8f9` | remove the tone property no type has | keep; **fold** | Fold `4a29c6cb72`'s `C6` and `C7` golden removals into it, and correct the message to seven lines and the reason (finding 16). |
| 9 | `43e65d5280` | drop the rotary switch's pixmap nothing reads | keep | Read; `m_rotary` has no reader in the commit. Grep at the tip is still open (optional). |
| 10 | `1c57f3562f` | keep an element's parameters in a typed store | keep; **reword** | Reword the message, or implement its `save()`/`load()` claim in `testEachTypeHasTheParametersOfItsSchema` (finding 17). Otherwise verified: unknown `Led` colours map to White as before. |
| 11 | `6345ddd185` | the inputs' level, lock and selection as parameters | keep | Checked; no finding recorded. |
| 12 | `374886a615` | the clock's frequency and delay as parameters | keep | Checked; no finding recorded. |
| 13 | `bc36d2e87c` | the LED's and the displays' colours as parameters | keep; **fold** | Fold the removal of the dead `ElementTypeDescriptor.hasColors` (and its four initialisers and `ElementInfo.h:89`) into it (finding 20). |
| 14 | `2454bb84a3` | the audio outputs' frequency, sound file and volume as parameters | keep | `Element::frequency`/`setFrequency`/`delay`/`setDelay` stay `virtual` until this commit, so Buzzer's overrides compile; verified. |
| 15 | `71a30d791c` | the truth table's bits as a parameter | keep | Checked; no finding recorded. |
| 16 | `b986f5e349` | take the parameter flags from the schema | keep; **fix** | Reword the LCOV comment at `Commands.cpp:1261` in this commit (finding 21). |
| 17 | `489b840b91` | save and load the parameters by schema | keep; **open** | Slim save rules match the old save bodies, verified. The duplicate AudioBox load (finding 22) is open against `19b6fd8e9c`. |

### Group 4: the change funnel and presenters (18 to 47)

| # | Commit | Subject (short) | Verdict | Folds and fixes |
|---|---|---|---|---|
| 18 | `9687d37120` | report each change of an element through one funnel | keep; **fix** | Compile blocker 8: take the rotary's `boundingRect` override removal from `eb2e2638aa` (or rename it). Read in full. |
| 19 | `eb2e2638aa` | measure and paint bodies through presenters | keep; **fold** | Takes `fe7b62b72f` (the rotary union, finding 10), `f634ec73b4` and `5d6115dca1` (rows 20 and 21). |
| 20 | `f634ec73b4` | the label anchor is set inside the construction batch | **fold** into 19 | Moves `ChangeBatch` up to include `setLabelAnchor`: the same batch `eb2e2638aa` introduces. Title "fix(element)" with an empty body. |
| 21 | `5d6115dca1` | a larger appearance reports its placement too | **fold** into 19 | A test expectation for the pivot move made in `eb2e2638aa`. Test-only. |
| 22 | `fe7b62b72f` | the presenter's measure takes in the dial's turns | **fold** into 19 | Restores the rotary's union, so the bounds include the marks from `eb2e2638aa` on (finding 10). |
| 23 | `8bcd488ef0` | load and draw pictures in presentation | keep | Large (about 1,000 diff lines): a move with an API rename, which would not compile split. Note the size in the message. |
| 24 | `3e72e36d7a` | pick the picture slot shown from the element's state | keep; **open** | Finding 12 (N6): an earlier failure can stay recorded for an emptied slot. Fix the order if an empty path is reachable. |
| 25 | `08c3dcacff` | draw the displays' segments and the rotary's dial in presentation | keep | Large, but one coherent move. A split (PicturePresenters extraction, then the displays) was considered and not needed. |
| 26 | `db48e11269` | draw the multiplexers' and the truth table's bodies in presentation | keep | Read; no finding. |
| 27 | `cb14593f72` | draw the IC's body in its presenter | keep | Read; the pivot is as before. |
| 28 | `85c4fa4d34` | draw the wireless indicator and the text hint in presenters | keep | Could be split (outline API, presenters, Text); verdict keep, since the message's single narrative holds. The Text string's translation context is verified unchanged. |
| 29 | `e639b0dd98` | name the Light picture and draw the theme handed | keep | Large but coherent; nit-level split option only. Dark siblings verified through the picture-pair test. |
| 30 | `a2622885dc` | place the label in presentation | keep | Read; no finding. |
| 31 | `082e0c0576` | draw the elements with ElementPainter | keep; **fold** 36 | `ElementPainter` and the body painter; the CMake entries for `TestElementPainter` are in four places. Takes `d900dfa663` (row 36) if that sort applies to its entries. |
| 32 | `006286aab1` | test the picture library's non-SVG fallback | keep | Test-only. |
| 33 | `495d377536` | bound the pictures' variants by the bytes they hold | keep; **fold** a doc line | Finding 11: say in `shown()`'s header that the pointer is valid until the next call. Open: check the callers at the tip. |
| 34 | `fbe44c9295` | draw a footprint as measured, never as whole numbers | keep | Read; no finding. |
| 35 | `ce75c56471` | keep the checks of a model with a stub or no measure installed | keep | Verified: the stub test restores `installPresenters` via `qScopeGuard`; the child-process test follows the suite's `QT_NO_DEBUG` convention. |
| 36 | `d900dfa663` | put plan 3's tests in sorted order | **fold** into 31 | CMake sort only. Fold into `082e0c0576` (row 31), which adds the entries it sorts; the sorted order is verified. |
| 37 | `86eef2a3dc` | lay a label's text out only in a scene | keep | Verified: `itemChange` on scene entry calls `showLabelText()`; `labelShown()` returns the stored text. |
| 38 | `b2a0d6968a` | measure each label text once, within a budget in bytes | keep | Read; no finding. |
| 39 | `49a1148780` | list the elements in their id order instead of sorting every item | keep | Verified: the registry is a `std::map<int, ItemWithId *>` at the parent; the `dynamic_cast` is safe because `Element` derives from `ItemWithId`. |
| 40 | `0ecf3953f8` | share each port kind's glyph instead of building it per port | keep | Verified: `static const QPainterPath` in static member functions; `kRadius` access is fine. |
| 41 | `5b45e88e1f` | show a picture without labels in one variant | keep | Verified: `hasLabels` exists (`ElementPictures.cpp:35`); the test counts both themes. |
| 42 | `291a5251b6` | name each type's simulation kernel in its descriptor | keep; **open** | Verified: the descriptor includes `Parameters.h`; 23 types = 20 named kinds + 3 Input + 2 Constant. Open (run-only): a test assumes a port is Active without a simulation update. |
| 43 | `9d7d0dfe69` | key what each presenter draws | keep | Read; no finding. |
| 44 | `3595ff8ee3` | a new or failed version of a picture file reaches every element showing it | keep | Read; the fix is the one its title names. |
| 45 | `2666a2b6b2` | measure every body again on a language change | keep | Verified: only `Element` defines `languageChanged` after the commit; `Scene.cpp:1057` is the single caller. Perf note in the message is correct: every element re-measures on a language change. |
| 46 | `a23d801c0c` | an element's appearance list starts as its type's defaults | keep | Verified: no remaining use of the removed descriptor field `alternativeAppearances` in `App/` or `Tests/`. |
| 47 | `9081238bfc` | save appearance slots by key | keep | Verified: `Text` (body, text) and `InputRotary` (body, arrow) keep their older positions; dropped keys are skipped (`applyRecord`, index < 0). |

### Group 5: properties, MCP, audio and dispatch (48 to 60)

| # | Commit | Subject (short) | Verdict | Folds and fixes |
|---|---|---|---|---|
| 48 | `8e16364248` | set a property through the parameter schema | keep; **fix** | Compile blocker 7: fold `382901b44a` (row 50) into it, and fix the `QCOMPARE` at `TestCommands.cpp:2615-2616`. |
| 49 | `f9a511eea6` | keep the volume a double, an older float read as its decimal | keep | Verified. The removed comment about the float's precision is fine. |
| 50 | `382901b44a` | hold the Tx rule in the property command | **fold** into 48 | Blocker 7 (`apply(...).command` at `TestCommands.cpp:1199`). The Tx rule is held in the command (verified). |
| 51 | `9d60e833f0` | drop the editor's property descriptors | keep | Verified: `PropertyDescriptor` and `editableProperties` are gone (grep clean); the `PropertyKind` order matches the old one. |
| 52 | `fe86daf7e0` | read and check properties through one keyed table | keep; **fold** 54's move | Takes the `KeyedProperty` and `keyedProperties()` move from row 54 (finding 13). Nit: the `wireless_mode` refusal text changed. Open: `mcp_responses.txt` covers only `Node` `list_elements`. |
| 53 | `b9d49af309` | set properties through the property command | keep; **open** | Finding 14: the handler dereferences `scene` without the old `if (scene)` guard. Fractional `wireless_mode` is refused (verified against Qt's `toInteger`). |
| 54 | `d09c8b4c75` | hold schema-mcp.json's element properties to the specs | keep; **fold** its move into 52 | Schema test verified against the schema JSON. The move of `KeyedProperty` into `ElementHandler` belongs in `fe86daf7e0` (finding 13). |
| 55 | `cf2a2d5c86` | pin how the scene dispatches an input's operations | keep; **open** | Its mutation claims cannot be checked statically (run-only). |
| 56 | `8e39e03aac` | operations from the descriptor, dispatched by the scene | keep | Double-click paths verified against the Qt source (`QGraphicsScene` delivery). |
| 57 | `239e467195` | one application service plays the audio elements | keep | Verified: the service's destruction order, `addItem` ordering and the CMake registration. Nits: a comment says "debug build asserts" with no `Q_ASSERT`; a double sync (identify the two calls). |
| 58 | `77df469bcd` | the scene acts on double-clicks and tracks the hover over ICs | keep; **fix** | Blocker 2: `emit gate->inlineEditRequested(gate)` at `TestScene.cpp:1426` becomes `scene->doubleClicked(*gate)`. Finding 25 (`trackHover` emits two signals; verify against `SceneUiBinder`). |
| 59 | `d2547e1230` | the casts the base already answers become type checks | keep | Read; no finding. |
| 60 | `26da187b31` | the shared helpers take elements, not switches and LEDs | keep; **open** | Compile verified. Finding 15: `Element::setParam`'s `Q_ASSERT_X` on a wrong-kind value changes the debug build (run-only check). |

### Group 6: the plain elements (61 to 73)

| # | Commit | Subject (short) | Verdict | Folds and fixes |
|---|---|---|---|---|
| 61 | `b478fd2229` | a type's information is keyed by its ElementType | keep | Verified: `ElementInfo<T>` is keyed by `ElementType`. The move happens before the gate classes are deleted, so each specialisation is carried. |
| 62 | `2d9905a3c6` | the gates, the constants and the line are plain elements | keep; **fix** | Blocker 1: take the `TestScene.cpp` replacement of `new And` from `07fe098f5c` (with `ElementFactory.h`). Verified: VCC and GND defaults through the descriptor's `outputAttributes`; the `KernelLogic` bodies are identical. |
| 63 | `f733540485` | the flip-flops and the latches are plain elements | keep; **fix** | Blocker 3: `TestCommands.cpp:1159` `new DFlipFlop()`. Nit N1: the memory-kernel comment at `ElementTypeDescriptor.h:46` applies to `DLatch` only. |
| 64 | `05c9b6cb6d` | the multiplexers and the truth table are plain elements | keep; **fix** | Finding 9 (`checkLoad` after the apply on the old path). Inventory rows: `Demux.cpp:245` stale; `Demux.cpp:76` unclassified. |
| 65 | `36aa56ab0b` | the segment displays are plain elements | keep; **fix** | Finding 24: add `<QCoreApplication>` and `<utility>` to `TestDisplays.cpp`. Verified: translation contexts and the pin remap coverage. Mutation check open. |
| 66 | `4304a11fbc` | the LED is a plain element | keep; **fix** | Blocker 4: the five `Led` constructions and the deleted `Led.h` include in `TestConnection.cpp`. Nit: `testSink` removed. Open: the two-driver mutation (`testShownSlotWithTwoDriversOnAnInput`). |
| 67 | `406d0f0876` | the buzzer and the audio box are plain elements | keep; **fix** | Blocker 5 (`ElementEditor.cpp:1014`). Nits: `ElementEditor.cpp:523` comment reads `/* AudioBox */`; the `Element.cpp` `externalFiles` comment ends in a dangling "but a resource's". Open: the audio mutations. |
| 68 | `5069007228` | the node and the text are plain elements | keep; **fix** | Blocker 6 (a) `TestArduino.cpp:1728`, `TestSystemVerilogExport.cpp:298`; (b) `TestElementEditor.cpp:1169`, `1172`, `1202`, `1206`. Nits: a blank line in the detached comment above `node()` in `KernelLogic.cpp`; `TestSerialization.cpp` replaces `QVERIFY(loaded != nullptr)` with `elements.first()`, which is undefined on an empty list: restore `QVERIFY(!elements.isEmpty())`. |
| 69 | `19b6fd8e9c` | the inputs' interface is the element's | keep; **open** | Nit: the `QVERIFY(sw1 && sw2)` guard at `TestSelectionCapabilities.cpp:179-180` is removed; verified harmless. Open: the repaint mutation checks. |
| 70 | `ac755cb7ac` | the clock is a plain element | keep; **open** | Nit: null guards dropped where `buildElement` replaces `new Clock` (`TestClocksAdvanced`, `TestClock`); verified. `ClockTiming` equals the old members; the translatable golden is unchanged. Open: clock mutations. |
| 71 | `4c60a008d1` | the rotary switch is a plain element | keep; **open** | Verified: `layoutPorts()` has one caller (`Element.cpp:551`); the rotary's appearance equals the old override. Open: nine mutation claims (run-only). |
| 72 | `07fe098f5c` | the switch and the push button are plain elements | keep; **fix** | Clears the residue of blockers 1, 3, 4 and 6(a) (the `TestScene`, `TestCommands`, `Led` and integration `Node` lines). Its own `Node` residue in `TestElementEditor` stays until `8b6fcadb74`. Nits: `TestSystemVerilogExport.cpp:1017` dereferences `pin.m_elm` before the check (guard with `pin.m_elm &&`); a `DEVELOPER_GUIDE` paragraph runs past the line length. Open: four mutations. |
| 73 | `8b6fcadb74` | the base's parameter accessors go | keep; **fold** 1 nit | Clears AUD-1 (`ElementEditor.cpp:1014`) and, in `TestElementEditor.cpp`, the `new Node()` residue of blocker 6(b), which the commit rewrites as `buildElement`. Nit N8b-1: stale comments naming `Element::setColor()` at `ElementEditor.cpp:308` and `TestElementEditor.cpp:325`, folded here. Verified: `setParam` on an absent parameter asserts; no residue. Open: thirteen mutations in the message. |

### Group 7: the golden record (74)

| # | Commit | Subject (short) | Verdict | Folds and fixes |
|---|---|---|---|---|
| 74 | `4a29c6cb72` | record element types rebased onto the exception boundaries' new hashes | **drop** as a commit | Its `strings.txt` removal of `ElementEditor C6` and `C7` (verified: no `tr()` source remains) is **folded into** `a891dab8f9` (row 8). Its ledger hash re-map is a docs record and follows the restack. |

## Docs commits (85)

The 85 docs-only commits are plan and ledger text (79), restack and hash records, two rendering-baseline commits, two `CLAUDE.md` edits, the developer guide and release notes, and the tip's inventory re-line. The analysis treats the ledger records as a class. What was checked in each group is stated, and what was not is named.

- **Ledger, plan and restack records (79).** `record P3.x ...`, `re-map the hashes ...`, `record the restack of ...`, `rebased onto ...`, `drop P3.10a ...`. Hash re-maps are not findings. These squash into one final docs commit, placed last (the 02c plan's policy). The open decision is in the open items: the branch's commit cadence rule would keep one record per sub-item; the 02c precedent squashes them.
- **Plan and branch creation (the first docs commits).** `0b26f75945` ("plan 3's branch created") and `3cad68a8cf` (the plan). These squash into one docs commit at the bottom.
- **`3b63652a8f` (`CLAUDE.md`, the `windows.h` macros bullet).** Read: indentation matches its neighbours. Keep as its own docs commit, since it is a rule change, not a record.
- **`585b99fe68` (record P3.12c, which also edits `CLAUDE.md`).** Finding 19: move the `CLAUDE.md` hunk out of the ledger record, to its own commit (or the commit that found the pitfall).
- **`5156b7b826` and `743ddfd7df` (`RENDERING_BASELINE.md`).** Plan 3's rendering baseline, taken mid-plan and at its end. Not code. Keep, in the final docs commit; the baseline is a record of a measurement.
- **`dc595977d6` (the developer guide and the release notes).** The guide is read and its claims hold at the commit (finding 23). Keep the guide in the final docs commit. Move the release-notes section out, or trim it when the release is cut (finding 23).
- **`4a29c6cb72` (the ledger re-map and the strings).** The strings removal folds into `a891dab8f9` (row 74). The ledger re-map squashes with the rest.
- **`f42a95353a` (the tip's inventory re-line).** Drop. Its re-lines go into each commit that moves a site (finding 26). Its tip passes only because it re-lines the whole inventory, which hides the per-commit failures.

Docs commits not read one by one: the ledger and plan records. Their claims are the ledger's own and were not re-derived from the code; the hash citations in them are stale by design.

## Proposed final order (bottom to top)

The branch's commits stay in the order they have, with the folds applied, the two hunks of `a88059e7b5` moved, and the docs squashed as above.

1. Docs: the branch's plan and ledger creation (`0b26f75945`, `3cad68a8cf`, and the plan's first records).
2. `e2d912f175` (the snapshot pin).
3. `a88059e7b5` (the rename, without its two non-rename hunks), `0f9a84d5bb` (+ those two hunks), `004e60d379`, `6b4323c877`, `ec48551c30`, `f04f4021c8`.
4. `a891dab8f9` (+ `4a29c6cb72`'s `C6`/`C7` lines, corrected message), `43e65d5280`, `1c57f3562f` (reworded), `6345ddd185`, `374886a615`, `bc36d2e87c` (+ dead field removal), `2454bb84a3`, `71a30d791c`, `b986f5e349` (+ comment), `489b840b91`.
5. `9687d37120` (+ the rotary's `boundingRect` override removal), `eb2e2638aa` (+ `fe7b62b72f`, `f634ec73b4`, `5d6115dca1`), `8bcd488ef0`, `3e72e36d7a`, `08c3dcacff`, `db48e11269`, `cb14593f72`, `85c4fa4d34`, `e639b0dd98`, `a2622885dc`, `082e0c0576` (+ `d900dfa663`), `006286aab1`, `495d377536` (+ the `shown()` lifetime line), `fbe44c9295`, `ce75c56471`, `86eef2a3dc`, `b2a0d6968a`, `49a1148780`, `0ecf3953f8`, `5b45e88e1f`, `2666a2b6b2`, `291a5251b6`, `9d7d0dfe69`, `3595ff8ee3`, `a23d801c0c`, `9081238bfc`.
6. `8e16364248` (+ `382901b44a` and the `QCOMPARE` fix), `f9a511eea6`, `9d60e833f0`, `fe86daf7e0` (+ `d09c8b4c75`'s `KeyedProperty` move), `b9d49af309`, `d09c8b4c75` (the test only), `cf2a2d5c86`, `8e39e03aac`, `239e467195`, `77df469bcd` (+ the `doubleClicked` fix), `d2547e1230`, `26da187b31`.
7. `b478fd2229`, `2d9905a3c6` (+ the `TestScene` replacement), `f733540485` (+ the `TestCommands` line), `05c9b6cb6d` (+ the `checkLoad` order and the inventory rows), `36aa56ab0b` (+ the includes), `4304a11fbc` (+ the five `Led` constructions and the `Led.h` include), `406d0f0876` (+ the `ElementEditor` line), `5069007228` (+ the `Node` residue in both groups, blocker 6, and the test nits), `19b6fd8e9c`, `ac755cb7ac`, `4c60a008d1`, `07fe098f5c` (nits only; its residue hunks move up), `8b6fcadb74` (+ the stale comments).
8. Docs: the ledger, plan, the restack records, `RENDERING_BASELINE.md`, the guide (`dc595977d6`, without the release notes), and `585b99fe68`'s `CLAUDE.md` hunk moved out as its own commit.

## Consequences

- **Blocker fixes move earlier, so later commits lose hunks.** `07fe098f5c` carries the residue of blockers 1, 3 and 4 and of blocker 6(a) (the `TestScene` `new And`, the `TestCommands` `new DFlipFlop`, the five `Led` constructions and their include, the two `Node` lines in the integration tests), and `8b6fcadb74` carries blocker 5's `ElementEditor` line and blocker 6(b)'s four `TestElementEditor` lines. Those hunks drop out of the later commits once the fixes sit in their own commits, or the rebase reports a conflict or a no-op. Each drop is checked at the commit it leaves.
- **Every fold moves a commit's inventory rows and its golden lines with it.** Each rewritten commit is checked by `Scripts/check_exception_inventory.py` on its own export, as 02c's plan requires.
- **The stack above 03 restacks.** `04-ics-and-format` and `05-semantics` sit on this branch, and their ledger hashes go stale (expected). The restack is local; nothing is pushed, per the standing rule.
- **Two messages change, not their diffs.** `1c57f3562f` and `a891dab8f9` are reworded (findings 16 and 17).

## Verification required

The analysis is static. Nothing here has been built or run, and the user runs the exec, per the standing instruction. Checks that matter for this restructure:

- Every blocker fix compiles at its own commit. The exec command (`git rebase -i --exec 'cmake --preset debug && cmake --build --preset debug && …'`) does this once the rebase is run; blockers 1 to 8 are the ones it would stop on.
- `python3 Scripts/check_exception_inventory.py` exits 0 on each rewritten commit's export (static, no build). The check runs on `git archive` of each commit, as the earlier analysis did.
- The translatable-strings golden matches the strings in each commit that adds or removes `tr()` text (`a891dab8f9` with `4a29c6cb72`'s lines; the rename's `Element.cpp` context). The `translatable_strings_lupdate` target refreshes it: the golden check needs that target built first.
- The rotary's bounds at `eb2e2638aa` (finding 10): `testRotaryMarksPastACustomPictureStayInTheBounds` passes there after the fold.
- `checkLoad` (finding 9): break the check's order on purpose once (move it after the apply), and confirm the fixed commit's test fails on the broken order before trusting it. Project rule: every new check is broken on purpose once.
- `e2d912f175`'s goldens are regenerated on a 64-bit platform only; the i386 atlases are checked by `testEveryTypeHasACase` as they stand.

## Open items

Each open item is a ledger row in waiting, not a finding that has been closed.

- **Run-only mutation claims, by commit:** `0f9a84d5bb` ("shown to fail"), `4304a11fbc` (`testShownSlotWithTwoDriversOnAnInput`), `406d0f0876` (the audio tests), `5069007228` (the node tests), `19b6fd8e9c` (the repaint tests), `ac755cb7ac` (the clock tests), `4c60a008d1` (nine mutations), `07fe098f5c` (four mutations), `8b6fcadb74` (thirteen mutations), `cf2a2d5c86` (its mutation claims), `36aa56ab0b` (the repaint test), `291a5251b6` (the port-Active assumption). Each needs a debug build and one deliberate break; not doable statically.
- **Verify at the tip:** finding 11 (`shown()`'s callers hold the pointer only for one call); finding 12 (N6, whether an empty path is reachable); finding 14 (`b9d49af309`'s `scene` guard); finding 15 (no caller in `App/` or `MCP/` sends a wrong-kind value to `setParam`); finding 22 (whether `19b6fd8e9c` removed the duplicate load); finding 25 (`trackHover` against `SceneUiBinder`).
- **Docs:** finding 23's claim, "files saved by this version open in the previous release", needs a ledger row or a correction before the release notes state it. The release-notes section of plan 3 belongs outside this commit set.
- **Blocker 8's fix is a choice:** fold the override removal into `9687d37120`, or rename the rotary's override to `measureBoundingRect()` (two hunks). The fold is smaller; the rename keeps the override's code in `9687d37120` until `eb2e2638aa` removes it. Pick one when the fix is made.

## Decision for the user

- **Docs squash.** This plan squashes the 79 ledger and plan records into one final docs commit, as 02c's plan did. The global commit-cadence rule (commit each sub-item when it is done) would keep one record per sub-item. Say which you want; the plan assumes the squash.

## Cleanup (not done; needs approval)

- Backup refs `refs/backup/05-semantics-before-6bec-fix` (`1e1b0e5b34`) and `refs/backup/02-master-fixes-before-6bec-fix` (`7fb901aedb`).
- Scratch worktrees under `/var/tmp/wiredpanda-scratch/` (`r03`, `r04`) and the archives there (`inv-*`, `invr/`, `led_tests.txt`, `node_tests_all.txt`, `nm_filter.py`, `nm_filter8b.py`, `03_names.txt`).
- The exec worktree at `/var/tmp/wiredpanda-exec` (detached, clean) is the one the user's exec uses; leave it.

## Not committed

This plan is written to the working tree and not committed, as the 02a and 02b plans were until the user asked. Commit it when asked.

