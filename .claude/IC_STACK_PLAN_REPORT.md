# ICs in the stack plans: what to settle before plan 5 is written

For the agent working on the stack. It covers how plans 5 to 8 stop building a nested IC's inner elements.

**Result.** The design and the order of the plans hold. The weak point is P5.20 together with P5.11: the decoded
definition lacks data its readers need, and nobody takes over the checks that today happen only because the inner
elements are built. MG.4 is still todo, so this can be settled before `05-ics-and-format` is written.

**Nothing here is a ruling.** Section 1 lists what only the user can decide. The rest are findings and proposed changes.

## How it was checked

- Documents: first `00-plans` at `7e43ff97c`, then what changed up to `beb54c433` (2026-12-25). The points that its
  validation settled were taken out of this report. On 2026-12-26 neither `00-plans` nor the branches below had changed.
- Code that was built and run (Linux, GCC 13.4, Qt 6.9.3, RelWithDebInfo): `03-element-model` at `996b2fb46` and the old
  `05-semantics` at `9f775666a`. `03-element-model` was rebased since, to `0d79e692f`. The two differ by small clean-ups
  in 19 files under `App/` and `Tests/`.
- `04-element-presentation` at `1fa1d3a4f` came after the runs. It was read, not run. Its IC code differs from
  `03-element-model`'s in a few lines of `IC.cpp`, `ICLoader.cpp` and `ClipboardManager.cpp`. **Line numbers below are this
  branch's**, except in section 4, which are `05-semantics`'s.
- **Ran** means a probe showed it and a second, separately written probe checked it. Where the two disagreed, the
  corrected result is given.
- **Read** means it comes from the code or the documents only. Write a failing test before fixing it.
- "The 73 components" are the IC components of these two branches.

## 1. Decisions for the user (all open)

1. **Move P8.15 to right after P8.3?** Recommended. After P8.3 neither the core nor the exporters should read the inner
   elements, so they need not stay through slices 2 to 6.
   - It changes "last step" in P8.D10 and P7.D9. Their basis, "once neither reads them", still holds.
   - Text to change with it: P8.15's slice, PLAN_08 §2.11, PLAN_07 §2.15, PLAN_05 §2.7 and §7. P3.26's fold moves along.
   - P7.38 can then be closed: P7.32 forbids a release in the span it would cover.
   - That slices 2 to 6 don't need the inner elements was read from the plan, not from code. Search the exporters and
     their tests for the accessors once P8.3 is in.
2. **Fix three known defects while `05-ics-and-format` is written, not in MG.7?** Recommended (section 4). It is an
   exception to "the open reviews wait" (the rules' §6).
3. **What should wires do when a changed IC file has a pin inserted or removed?** Today they keep the pin's position and
   end on other pins without a message (section 5, item 7). Keep and test it, or decide otherwise.
4. **P6.4f**, already open in its row: should the reference read embedded ICs?

## 2. What holds (ran)

- **One shared definition gives the right values.** A flat program made from the records alone, with one block of values
  per copy, equals today's engine on all 73 components, in every part, nested output and pin after every tick. An
  independent version in Python gives the same result.
- **P5.2 works:** the 8-bit multi-cycle CPU (`level9_multi_cycle_cpu_8bit`) parses its 27 files once each for 191
  instances. A second copy parses nothing.
- **P2.150 works** on `03-element-model`, for files and embedded ICs, up to three levels deep.
- **The gain P8.15 expects is real:**

| On `03-element-model`                     | 8-bit multi-cycle CPU | 16-bit CPU      |
|-------------------------------------------|-----------------------|-----------------|
| Heap per copy today                       | 46.8 MB               | 105.6 MB        |
| Share of the inner elements               | about 99 %            | about 99 %      |
| Each further copy without them            | 0.22 MB               | 0.35 to 0.37 MB |
| Instructions to load one copy today       | 873 M                 | 1,795 M         |
| The same, each file's elements built once | 325 M                 | 690 M           |
| Each further copy then                    | 0.8 M                 | 1.3 M           |

- **P5.20's decode is cheap:** 8.0 % and 8.6 % of the build of every copy for these two CPUs, on `05-semantics`. It is
  extra cost until the inner elements go. The IC-heavy fixture was not measured.

## 3. Changes to the rows

### P5.20, the decoded definition

PLAN_05 §2.7 lists pins (order, name, required, level), each element's kind, ports, parameters and levels, the element
count, the nested files and, since `beb54c433`, the pictures and sounds. Missing:

| Add                                  | Why                                                        | Basis |
|--------------------------------------|------------------------------------------------------------|-------|
| Wires, element ids and labels        | The netlist and the exporters need them                    | Ran   |
| The element and port behind each pin | 12 of 15 files without a saved order got another pin order | Ran   |
| Port names of multi-port elements    | 5 of the 21 Examples differ without them                   | Ran   |
| Names in translatable form           | The finished text goes stale after a language change       | Ran   |

- The builder goes by ascending element id. The wireless mode is a parameter, so it is covered.
- For files without a saved order, fix the pin order at decode; it depends on where the ports stand.
- The 5 Examples differ in the display's segment names.
- For the pictures and sounds: a sound's path is a parameter, but a picture is an appearance slot. P2.150 collects both
  from the built elements, at `ICLoader.cpp:383`.

Rules the row also needs:

- **Nested ICs by name only.** The definition is found by its own path and bytes, so after a nested file changes the outer
  definition is the same object. In the probe its record said 2 pins and the built nested IC had 3. Resolve nested
  definitions per instance, or put their bytes in the key. **Ran.**
- **The clock pin.** 7 of the 73 components fail the row's own test, only in the level of their clock pin: the decode
  gives Unknown (PLAN_05 §2.8) and the built element Error. They are `level8_fetch_stage`, `level8_memory_stage`,
  `level9_cpu_16bit_risc`, `level9_fetch_stage_16bit`, `level9_memory_stage_16bit`, `level9_multi_cycle_cpu_8bit` and
  `level9_single_cycle_cpu_8bit`. Change the loader's level in the same step, or name the exception. Setting only the
  default to Unknown is not enough: the IC then doesn't run at all, every output reads Unknown, and the pin still shows
  Error. **Ran.**
- **Where ports, required flags and levels come from.** The descriptor functions take a live element: `sourceLevel`,
  `inputAttributes` and `outputAttributes` (`ElementTypeDescriptor.h:110`, `:159` and `:161`). The multiplexers, the
  displays and the node read it. Either let them take the parameters and port counts instead, or say that a definition is
  decoded by building its elements once. Plan 4 is done, so the choice is P5.20's now, and its row doesn't name it.
  **Read.**
- **Older formats.** Format 4 and older store values field by field, read into a live element. 103 of the
  BackwardCompatibility files are like that; the 203 keyed ones decode correctly apart from the port names above. Decode
  the older ones by building once, or write a second reader. **Ran** for the keyed files, counted for the others.
- **The cache's charge** must count the decoded form, and the measured cost needs a limit. **Read.**

**The checks the decode must take over.** Today they happen only while the inner elements are built. With a trial patch that
skips the build, all of these went silent. **Ran.**

| Check                            | Today                                  | Without the build                     |
|----------------------------------|----------------------------------------|---------------------------------------|
| Circular nesting                 | Refused, `ICLoader.cpp:256`            | Opens, places and embeds silently     |
| More than 16 levels              | Refused, `ICLoader.cpp:245` and `:448` | Opens silently                        |
| A missing picture                | Refused, `ElementAppearance.cpp:189`   | Opens silently                        |
| A missing sound                  | Refused, `AudioBox.cpp:79`             | Opens silently                        |
| A sub-circuit tab saved too deep | Refused and rolled back                | Saved silently                        |
| Saving to another folder         | Copies the files used inside ICs       | Leaves them out                       |
| "Make self-contained"            | Names the files still needed           | Says "Circuit is now self-contained." |

- P5.20's row now names the pictures and sounds, so a save can copy them. It doesn't say that a missing one is refused.
- The save of a sub-circuit tab is refused only because it rebuilds the parent's IC.
- PLAN_07 §2.3 refuses only the depth, at the build of the netlist. The refusal would move from opening the file to
  running it. Nothing in plans 5, 7 and 8 names the circle, and a decode that follows nested files without this check
  may never end.
- A kept definition must hold its own depth, and the check adds the depth of the place that uses it. Otherwise a cache hit
  skips the count (ran).
- A picture that disappears changes neither path nor bytes, so its existence must be checked on every load (ran).
- A damaged element at any depth is refused today (`Serialization.cpp`). Keep that too. **Read.**

### P5.11, the reference as a parameter

- **It would react to the wrong thing.** `Element::setParam()` returns false on an equal value before `parameterChanged()`
  (`Element.cpp:205`). A reload or a blob edit keeps the name and changes the bytes, so nothing would happen. A rename
  changes only the name, so it would rebuild and clear the flip-flops inside. React to a change of the resolved definition.
  **Read.**
- **Do everything that can fail first:** resolve and decode, then change the IC. A failed load otherwise leaves it half
  changed. **Read.**
- **The rules of CROSSCHECK's FORWARD-16** were addressed to P8.15, and that work is P5.11's now. No plan or ledger cites
  FORWARD-16. P5.17 and P5.18 fixed two of its items (RELOAD-1, RELOAD-4); name the rest in the row. **Read.**
- **Files are still read per instance.** One load of the 8-bit multi-cycle CPU opens its 27 files 381 times and keeps
  191 buffers: 129,245 bytes, where 36,588 would do. A second copy that parses nothing opens them 381 times again.
  `IC4_BYTES_OPTIONS.md` now expects that an instance keeps no read of its own after P5.11. The row doesn't say it: add
  it, with a test that counts the opens. **Ran.**
- `IC4_BYTES_OPTIONS.md` now lists the readers of `m_filesRead`: the snapshots, the document's copies, the check that the
  files are unchanged, the registry's `takeFilesRead()` and the save of files that are gone. Say in the row what each
  reads instead. **Read.**

### P5.21, undo snapshots and the clipboard

The row takes in the clipboard, duplicate and clone drag now. These points stay open in it:

- **The 78 KB per copy belongs to a file reload, not to a blob edit.** One snapshot of the 16-bit CPU holds 76.2 KB per
  file-backed copy (7.6 MB for 100 copies, two snapshots per step). An embedded copy holds 12.5 KB, partly because of the
  defect in section 6. Measure reloads of a file with 100 file-backed copies. **Ran.**
- With each file stored once, about 10.7 KB per copy remains, 1.14 MB per snapshot for 100 copies. **Ran.**
- **Key by path and content hash, not by name**, as the row still has it. After an undone reload one scene can hold two
  versions of one file, and two folders can hold files of the same name. By name, both would be restored as one circuit.
  **Read.**

### P5.22, the tests

- The list is nearly right now. Only `TestElementHandler` can go: it no longer reads inner elements.
- The search must include the `m_internal*` members. "Finds none" contradicts P5.20's and P5.11's own checks, which compare
  with built elements, so that search belongs to P8.15.
- Tests that show "nothing was rebuilt" by comparing inner elements would compare the shared definition with itself.
- With an empty inner list, `TestArduino` skips its functional check without a word.

All **read**.

### P5.24 and the order of the steps

- The row keeps P2.150's three tests now. They do catch the loss: with the file list not collected they fail in 7 rows.
  **Ran.**
- `keptFiles` and `s_readingForPreview` exist on plan 2's branch only. Since plan 2c the code is `s_carriedFiles`
  (`ICLoader.cpp:107`). **Read.**
- PLAN_05 §3 orders the steps P5.20, P5.11, P5.21, P5.22. The rules' §6 and MG.4 say P5.20, P5.21, P5.22, P5.11.
- P5.19 (dropped) says a paste reads the file's current bytes. The user's later ruling EB.22 says a paste uses the
  carried files.

### Plan 6

- **P6.4d is bigger than its row says.** It blocks every component that holds a wired IC, combinational ones included:
  placed as an IC, 24 of the 73 run and 49 abort; opened as a document, 48 run and 25 abort. With nested ICs given their
  ports, all 73 run both ways. P7.9 needs it first. **Ran.**
- **P6.4e and P6.4f are right as written.** An embedded IC reads all Unknown with `errorNets()` 1 while `unsupported`
  stays 0, so a lockstep must check `errorNets()`. **Ran.**
- **P6.30b5 is half out of date.** The stale value is fixed on `03-element-model` by `5acd595af`; the old `05-semantics` lacks
  that fix. The one-tick delay remains, and if a latch's enable falls on that tick the value is lost for good. Test on the
  canvas as well as inside an IC: the old rule fails more often there. **Ran.**
- **P6.30b3 is right.** Passing `iterativeSettle()`'s result up restores the warning and the sweeps, but doesn't give the
  Unknown of §2.7. **Ran.**
- **PLAN_06 §3.5, second pass** ("BeWavedDolphin's sweep starts every kernel fresh") is false for memory inside an IC; see
  section 5, item 1. **Ran.**
- **§4.15 misses two differences:** a rebuild keeps Unknown (§2.14), and a memory chain moves in one instant (§3.8). **Read.**
- **P6.48** has "Ruling open", and no row of plan 7 or 9 waits for it. **Read.**

### Plan 7

- **An IC output with no wire inside** fails the build in PLAN_07 §2.3 and reads its port's default in PLAN_06 §2.2. Choose
  one. **Read.**
- **P7.9's walks** must not change data and clock in one step. With separate steps, engine and reference agree on all 22
  components with flip-flops; with every pin changed at once, all 22 differ. Gate-built latches need a rule, since the
  reference often reads Unknown there. Leave wireless receivers out of the comparison: `observed()` reads their empty
  input. **Ran.**
- **P7.40's test contradicts itself:** it reads the restarted flip-flop as Unknown, and its K12 case as Q 0. PLAN_06 §2.4
  says Q low. **Read.**
- **Compiled definitions are kept "only while a build uses them"** (§2.3), but P8.2's exporters read them. Say how long they
  live, and that they keep names, labels and the module nesting. **Read.**

### Plan 8

- **P8.2: put the renumbering in a commit of its own.** Today every element counts in the variable numbers, texts and lines
  included. Three causes will move the goldens, and they can be told apart (**ran**, on the 58 shipped circuits with ICs):
  - leaving out texts changes numbers only (no shipped IC holds one today)
  - leaving out nodes also removes lines, in 7 circuits
  - another order moves lines, in 40 of 58 `.sv` and 47 of 55 `.ino`
- **Export the goldens from a freshly opened file.** The SystemVerilog of 7 circuits, all without ICs, changes after the
  simulation has run, because a loop's start value is read from the live state. **Ran.**
- **P8.2, SystemVerilog modules:** key a module by its definition and the nested ones it resolves to, not by the blob's name
  (section 5, item 3).
- **P8.15 deletes a loader that does more than build elements.** Name the new owner of:
  - the "not found", circular and depth errors
  - the list of pictures and sounds
  - the rewrite of older IC files (`ICLoader.cpp:301`), which must run only for bytes just read from the disk, never for a
    document's copy, an undo or a preview
  - writing back an IC's files that are gone, on a save

## 4. Known defects that would be copied into `05-ics-and-format`

All three are live at the tip of `05-semantics`. RESTRUCTURE_05 names each fix, and no ledger row carries them, so they wait
for MG.7. P5.3 and P5.12 are marked done although their code fails here. All **ran**.

1. **PINS-01, wires on the wrong pins without a message. Take this one first.** An older file without a saved order gets
   another pin order when an input or output element has several ports: a four-output rotary gives 3, 0, 2, 1 instead of
   0, 1, 2, 3. Rotaries with 10 and 16 ports, `Display14` and `Display16` are permuted too; `Display7` is not. The cause is
   the tie-break by port position in `PinOrder::comparePorts()`. It was compared with `03-element-model`; `master` has the
   same comparison code as that branch, but was not run.
   *Fix:* compare the elements' positions only and keep the port order. No shipped file shows the defect, so the test needs a
   file of its own without a saved order.
2. **BUILD-03, EMBED-02, FORMAT-06: a document no longer opens.** If an IC file, outer or nested, was changed into something
   unreadable since the save, the whole document is refused, although it holds a good copy. The same happens when the outer
   file is good but one it nests is gone. The cause is that `ICRegistry::reloadChangedFileCopies()` has no catch
   (`ICRegistry.cpp:250`).
   *Fix:* catch per file, keep the copy, report once.
3. **SHARED-2, EMBED-08: a stale or empty hover preview.** After a nested file changes, the preview stays old even after the
   reload. If the nested file was missing at the first hover, it stays empty for good. `ICPreviewCache.cpp:59` compares only
   the definition and the folder. PLAN_05 §2.3 already asks for the right behaviour, and REVIEW_04's heading for SHARED-2
   wrongly calls the code fixed.
   *Fix:* put the nested bytes the instance read in the key.

## 5. Defects with no row

| # | Defect                                                            | Where                                       | Basis            |
|---|-------------------------------------------------------------------|---------------------------------------------|------------------|
| 1 | A waveform doesn't reset the flip-flops inside ICs                | `WaveformSimulator.cpp:111`, `IC.cpp:398`   | Ran on 03 and 05 |
| 2 | A save can make the nesting circular, without a message           | The save and the placing of an IC           | Ran on 03        |
| 3 | Different embedded ICs of one name share one SystemVerilog module | `SystemVerilogCodeGen.cpp:21`               | Read             |
| 4 | A pasted embedded IC can become the tab's circuit of that name    | `ClipboardManager.cpp:164`                  | Read             |
| 5 | After an undone reload, three actions use the file's circuit      | `ICController.cpp`, `Workspace.cpp:280-318` | Read             |
| 6 | Two IC files of one name become one on a save elsewhere           | `Serialization.cpp:918`                     | Read             |
| 7 | A changed pin list rewires without a message                      | Wires are kept by pin position              | Ran on 03        |
| 8 | A refused save of a sub-circuit tab still changes the tab         | `Workspace.cpp:280-318`                     | Ran on 03        |
| 9 | MCP's `list_ics` can rewrite older IC files                       | `ICHandler.cpp:273`                         | Read             |

1. The waveform calls `resetSimState()` on the canvas elements, and it doesn't reach an IC's inner elements, though a
   comment in `IC.cpp` says it does. With one click between two runs, a toggling flip-flop in an IC gave 0110… and then
   1001…; on the canvas both runs were equal. `master` reads the same but was not run. *Fix:* `IC` resets its inner
   elements too, as its `saveSimState()` does, tested with a click between two waveforms. On `04-element-presentation`
   `Element::resetSimState()` is no longer virtual (`Element.h:470`), so an override alone would not be called.
2. With `b` open, place `a`, which uses `b`, and save. The status bar says the file was saved, and then neither file opens.
3. `icModuleKey()` is "embedded:" plus the name, so the second circuit is exported as the first.
4. The clipboard's circuit is skipped when the tab already has that name. There is no message.
5. The three are embedding, "Make self-contained" and saving a sub-circuit tab into its parent. They replace the circuit
   shown with the file's, and refuse if the file is gone.
6. The files come from two folders. The copy keeps a file that already exists, so the second one is not copied.
7. With the first input removed, the wire of A lands on B, that of B on C, and the last is dropped. The tab isn't marked as
   changed, and after a save the dropped wire is lost.
8. The IC inside the tab has already become embedded when the save is refused.
9. It loads every file of the folder with the rewrite of older files left on.

Items 2 to 6 fit best with the plan 5 and plan 8 rows that rewrite that code. Item 1 needs a row in plan 2 or plan 6.

## 6. Keep from `03-element-model` when the old branches are recreated

- **Embedding.** The old `05-semantics` embeds 5 of the 73 components incompletely: they still read nested files from the disk
  and don't load without them. `03-element-model` embeds all 73 whole. Keep its `ICRegistry::makeBlobSelfContained()`
  (P2.143). **Ran.**
- **The idle rule** of `5acd595af`, which the old `05-semantics` lacks. **Ran.**
- **P2.150 and `s_carriedFiles`** in the loader, which also came after the old branches. P5.24 names P2.150 now, but not
  `s_carriedFiles`.

## 7. Not checked

- Plans 11 to 14 for ICs, and the web build.
- `04-element-presentation` and `master` were read, not run.
- Of `00-plans` after `7e43ff97c`: only the changes that touch ICs and plans 5 to 8 were read closely.
- The decode of format 4 and older, and the cost on the IC-heavy fixture.
- P5.21's 100 edits of 100 copies. Single edits of 1, 10 and 100 copies were run, and 5 edits of one copy.
- Embedded ICs, clocks running in real time, and buttons and rotaries as sources in the flat program of section 2.
- The items marked **Read**.

The probe sources are on the PC where this ran, outside the repository. Ask the user if you want them.
