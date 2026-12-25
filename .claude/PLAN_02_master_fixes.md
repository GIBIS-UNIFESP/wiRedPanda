# Plan 2: fixes to `master`

Every defect the branch found that exists on `master`, each fixed in a small commit of its own on plan 2's branch,
with a test that fails on `master`'s code first and every line of plan 1's goldens it changes named by this cause. A
plan that later rewrites the fixed code keeps the fix, pinned by its test, so the rewrite preserves behaviour. A
defect whose fix is itself another plan's decision is that plan's: a change to the document format (plan 5) or the new
simulation semantics (plan 7's switch); §8 lists them.

- **Depends on:** plan 1, landed. The plans run one at a time, in their order (the plans' rules, §1), so every fix
  has all of plan 1's goldens and helpers; §9 names the rows each rests on.
- **Lands before:** the Qt 6.8 floor's plan, the Qt ceiling's plan, the exception boundaries' plan, then plan 3.
- **Branch and ledger:** `02-master-fixes`, from `01-characterization` once plan 1 has landed, each fix a slice of its
  own (the plans' rules, §1 and §3).
  `LEDGER_02_master_fixes.md` has a row for every fix, check and open question below, and a new row for every defect
  found on `master` later.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing"; this
  file states plan 2's own. Its decisions are numbered P2.D1 on.

## 1. How a fix lands

- **The test first.** The fix's test is written and run on `master`, where it must fail; the failure goes in the
  commit message. Then the fix, in the same commit, so the commit is correct from its first line.
- **Golden lines named.** The golden lines a fix changes are regenerated in its commit, each named in the message by
  this cause. A golden that changes beyond what the fix explains stops the fix until the extra lines are explained.
- **Strings.** A fix that adds or changes a translatable string updates the translatable-strings golden in the same
  commit (plan 1's target, built before the suite); the `.ts` catalogs are refreshed at release, not here.
- **Kept by the plan that rewrites the code.** The fixes are grouped below by the plan that later rewrites their code;
  that plan keeps each fix, and its test stays green through the rewrite.
- **Reproduced first where unchecked.** Four defects were seen on the branch or read on `master` but not run there
  (§3.13 to §3.15, §2.7's chain); each is reproduced on `master` before its fix is written, and one that does not
  reproduce is closed in the ledger with what was run.
- **New defects.** A defect found on `master` later, by plan 1's goldens, its test readers or any plan's work, gets
  its row here when it is found, and is fixed by this file's rules.

## 2. In code no plan rewrites

### 2.1 Fuzz seeds never reach their targets

Seven harnesses (ICBlob, ICFile, ICRegistry, Clipboard, CodeGen, Undo, Structured) write the raw serialized seed behind
a file header that promises a compressed payload, so every seed is rejected at decompression and the fuzzers start
from nothing. Fix: serialize into a buffer and write it with `Serialization::writePayload()` behind the header;
Structured also needs its two IC blobs; the hand-built streams of v5.1 and older stay raw, as their versions require.

A seed check runs in each seeded harness's `LLVMFuzzerInitialize` (four harnesses; ICBlob builds its blob per input and
has no fixed seed, Clipboard pastes the clipboards its corpus holds, P2.64, and ICFile loads the repository's circuits
instead, P2.74): the header, the decompression and the metadata must decode, and the circuit must load into a scratch
workspace with at least one element, or the harness aborts naming itself and the reason. `readPandaHeader()` throws on
an unrecognized header instead of returning a null version, so the check's first header read sits inside a `try`: on the
branch it first did not, and an empty seed ended the harness through `std::terminate` without naming it. Each check is
shown to fail by a seed that fails it (no elements, an unknown header, an empty seed), and each harness runs once on its
seeds (`-runs=1`) as a start-up check. The harnesses run on the user's machine in coverage-guided rounds, not in CI
(P2.D10).

### 2.2 The fuzzers get no coverage feedback from the code under test

`master`'s `CMakeLists.txt` adds `-fsanitize=fuzzer-no-link` to each harness target alone, so libFuzzer sees the
harness's own edges: on the branch the core's harness saw 154 edges in three minutes, against 27,474 with the
libraries instrumented. Fix: `ENABLE_FUZZER` adds the flag project-wide. Shown by one harness's edge count before and
after. The harnesses run with `Tests/lsan_suppressions.txt`, which the scripts set; without it six harnesses report
leaks in `libfontconfig` and `libexpat`, with no application frames.

### 2.3 BeWavedDolphin's text export splits the rows by element count

`BewavedDolphin::saveToTxt()` passes `m_inputs.size()`, the number of input elements, to
`DolphinExporter::writeTruthTableText()` as the number of input rows, while the rows are per port (`m_inputPorts`), so
the split between inputs and outputs falls in the wrong row whenever an input element has more than one port. Fix: the
number of input ports. Test: a waveform of a circuit whose input element has several ports, exported as text, the
split after the last input port's row.

### 2.4 The Python MCP client rejects negative clock delays

`MCP/Client/domain/models.py` and `MCP/Client/protocol/commands.py` declare the clock delay `Field(ge=0)`, while the
server accepts [-1, 1]. Fix: the client takes [-1, 1] in both. Test: the client's own tests send a negative delay and
refuse one outside the range; the client's lint jobs pass, as CI runs them: ruff check and format, mypy, pyright, pyrefly, vulture, pylint, deptry and
lint-imports.

### 2.5 A save that fails part-way reports success on Qt 6.7.3

When a write fails (a full disk, a quota), 6.7.3's `QSaveFile::flush()` returns false and `error()` is `WriteError`,
yet `commit()` returns true and the truncated file replaces the target; 6.9.3's `commit()` returns false and writes
nothing. `master`'s commit-failure tests (in the workspace, Dolphin file, IC registry and IC tests), which cap the file
size at 16 bytes with `ScopedTinyFsizeLimit` (`RLIMIT_FSIZE`, `SIGXFSZ` ignored), fail on 6.7.3. Fix: one helper that
flushes and checks `error()` before `commit()` and otherwise leaves the file uncommitted, so its destructor discards
it, used by the five saves that call `commit()` directly: the workspace's save and autosave (`Workspace`),
`ICRegistry::extractToFile()`, the IC migration in `ICLoader` and `DolphinFile::save()`. A test commits over an
existing file and fails a commit over it, which keeps its contents; it fails on 6.7.3 with the check removed. `master`'s
CI has no 6.7.3 job, and the Qt floor that follows this plan (6.8) adds none, so this fix and the next are shown to fail
on a local 6.7.3 build. Both are right on every Qt (no commit after a failed write; a sink destroyed before its source)
and land as `master`'s fixes while it still declares Qt 6.2 (P2.D9).

### 2.6 A buzzer's destruction crashes on Qt 6.7.3 and 6.8.3

Plan 3 rewrites this code (its audio service replaces the element subclasses) and keeps this order (§13 names it).

`~QObject` deletes children in creation order, the `ToneGenerator` before the `QAudioSink`; 6.7.3's sink, as it is
destroyed, disconnects from its source device, already gone, and crashes (`TestBuzzer::testPlayIdempotency`; gdb shows
`disconnectImpl` on the generator's address, then SIGSEGV in QtCore). 6.9.3 does not touch the source. Fix: a
destructor that deletes the sink first. `TestBuzzer` passes on 6.7.3 (five runs on the branch) and on 6.9.3. AudioBox,
a `QMediaPlayer`, is fine on both.

### 2.7 An MCP client that closes the connection leaves the application waiting on a question

When stdin reaches its end, `MCPProcessor` calls `QCoreApplication::quit()`, and `MainWindow::closeEvent()` then asks
"Are you sure?" whenever no tab has unsaved changes; nobody is left to answer, so a script that closed the application
waits until it is killed. Fix: one processor function marks the main window as disconnected and then quits, and all three
quit sites go through it: the end of input, an unrecoverable read error on POSIX, and the Windows reader's
`StdinReader::finished` signal, which `master` connects straight to `QCoreApplication::quit`. A window with no unsaved
changes then closes without the question, while tabs with unsaved changes still get their save prompts. The defect is
known from reading the code: the branch's test checked only that a clean window asks the question on close and that
one marked disconnected closes with none. This test runs the application's `exec()` and drives the whole chain, failing
on `master` first: the client closes its end of a stdin pipe from inside the test, the processor's input reaches its
end, `quit()` runs, and a clean window closes with no question asked. `quit()` is a no-op outside `exec()`, so the test
cannot call it directly. The Windows stdin path reaches the same function through its own connection; the branch never
compiled it on Windows, and CI's Windows jobs do.

### 2.8 `ItemWithId`'s destructor comment

The comment by its `LCOV_EXCL` marker gives the wrong reason: the deleting destructor never runs because no bare
`ItemWithId` exists, not because nothing deletes through a base pointer. A comment-only change, with no build or test.

### 2.9 The Python MCP client's models and the schema disagree with the server

Found while fixing §2.4, by comparing every command model of the client with `MCP/schema-mcp.json`, field by field
and bound by bound. The client has no model for seven commands the server takes (`export_arduino`,
`export_systemverilog`, `get_theme`, `set_theme`, `get_effective_theme`, `list_commands`, `describe_command`), so
it refuses to send them; `update_element`, a wrapper for `set_element_properties`, lacks seven of its fields, so the
client refuses them; `get_output_value` lacks the optional `port`; `create_waveform` has an `elements` field the
server does not take; `export_image`'s padding has no maximum, where the server clamps at 2000; a connection's ports
stop at 63, though an element has up to 256; positions are bounded at ±2³¹ where the server takes any finite number;
and `morph_element` takes any string as its type, where the schema lists the types. Each was checked against the
server, and the schema itself disagrees with the server in places: the two property commands' parameters differ
(frequency's minimum 0 where the server refuses 0, a volume unbounded in one and [0, 1] in the other, `update_element`
without `wireless_mode` or a required `element_id`), and `extract_ic`'s `blob_name` and `save_circuit`'s filename
may be empty where the server refuses an empty one. Fix: the schema follows the server, the two property commands
taking equal parameters; every client model follows the schema, `update_element` taking `set_element_properties`'
parameters, the commands' models in one map the client parses by. Test: every schema command has a model in that map,
with the same fields, required fields, numeric bounds, minimum lengths and enumerated values; shown to fail by a field,
a bound, a command and an enumeration removed in turn.

### 2.10 `get_output_value` on an input answers an error

The schema requires a `status` in `get_output_value`'s result, and the server checks every response against it before
sending; an input element's read set only its value, so reading any switch, button, rotary or clock answered an
internal validation error. It also ignored the port, reading a rotary's port 0 whatever was asked. Fix: an input reads
the state of the port asked for, range-checked, as high or low. Tests: plan 1's MCP responses golden also checks each
response against the schema (on `master` only the inputs' reads fail it); an input's read per port. Golden: the eight
reads of the four input types gain their status.

### 2.11 The MCP client suite passes with failed checks

A check helper records a failure in the suite's error list and returns false; a test that drops the result passes,
and the suite reports no failure: CI's run of the commit plan 1 landed on printed §2.10's error, then "Failed: 0".
The dropped results: four `assert_success` calls on a simulation's start in the sequential tests (which then return
`all_passed`, still true, when the start fails), four `verify_output_value` calls in the simulation and workflow
tests, and a connection's `assert_success` in the circuit builder. Fix: a test whose checks recorded a failure fails,
whatever it returns, which covers the builder's; and each test uses its checks' results. Shown to fail with §2.10's
fix removed, by the workflow test's result and, with that result dropped again, by its checks alone.

Two more forms of the same defect (P2.47a, P2.47b). A test that prints a failure ("❌") and goes on, with no result
and no recorded error: a scan of every such print found 45 candidates. Each real one fails its test. The performance
tests' wall-time and memory thresholds print one too, and enforcing them would put absolute wall-time bounds in
tests, so each becomes a recorded limitation. And the suite's limitations ("📋", monitored, not enforced) are never
recorded: `record_limitation()` is called nowhere, though 38 sites print one and pass, and at least one hides a test
that cannot pass, a clock-gating test that never toggles its master clock and so reads its flip-flop low. Each site is
a real limitation of the engine, recorded; a defect of the test, fixed; or a failure, counted.

### 2.12 Two build rules race on the JSON schema's copy

`CMakeLists.txt` copies `MCP/schema-mcp.json` next to `wiredpanda` and next to `test_wiredpanda` in two custom
commands. Outside macOS's bundle both executables share a directory, so both rules write one file, and Ninja runs them
in parallel: a build can stop at "Error copying file" (P2.52, found on CI). Fix: one rule whose commands copy to each
executable's directory in turn. Shown by two parallel copies of the schema to one destination failing locally.

### 2.13 A failed paste leaves the undo stack in an open macro

`ClipboardManager::paste()` opens a "Paste" undo macro and registers the clipboard's new embedded-IC blobs before it
reads the items, so a clipboard whose items or blobs do not read throws with the blobs registered and the macro still
open: every later edit is recorded into it, and undo is lost for the session (P2.57, found by `fuzz_clipboard`'s
coverage rounds). Fix: paste reads everything first, the blobs made self-contained as registering them would and the
items read against the registry they will join, and only then records the macro. Shown by
`TestScene::testPasteOfUnreadableItemsChangesNothing` and `testPasteOfUnreadableBlobChangesNothing`.

### 2.14 Moving an element walks every port in the scene

Each `Port` sets `ItemSendsScenePositionChanges` so its wires follow its element. Qt keeps every item with that flag
in one list and, on each move of any item with children, calls `isAncestorOf()` on all of them, so moving k elements
costs k times the scene's port count: pasting 4,000 wired gates took 1.6 s, four times longer per doubling, and drag
and align grew the same way (P2.58, found by `fuzz_clipboard`'s coverage rounds as a slow unit, the cause counted
under callgrind). Fix: an element re-routes its wires on its own `ItemPositionHasChanged`, and a port on its own move
or transform, both through `ItemSendsGeometryChanges`. Shown by `TestScene::testNoItemMakesEveryMoveWalkTheScene`;
`TestSceneSnapshot::testWireGeometryAfterEdit` keeps the wires following. Undoing the same paste grew faster than
the paste in a probe and is linear in the GUI, where a paste fits the scene rect and a pass of the event loop polishes
and indexes the items before an undo can come (P2.59). `--mcp` gives neither: its edits never fit the scene rect, so
Qt's index of a circuit beyond 640x480 puts every item outside in the border leaves (P2.89, plan 10's: fitting the
rect after every command costs a walk of the circuit each, and MCP adds and removes one item a request, which stays
near linear; plan 10's indices do not depend on a scene rect), and it runs every request a client wrote at once in one
pass, so a removal searches Qt's lists of items not yet polished or indexed (P2.90). Fix of P2.90: the requests go
through one queue on every platform, one per pass, through a queued call that comes after whatever Qt queued while the
previous request ran; the end of input quits once the queue is empty. Tests: a call queued as the first of two
requests pushes its command runs before the second is answered; three requests written with the end of input all
answered. P2.59's test pins the GUI's undo of a paste: pasted through the clipboard, a shown view painting it, then
undone. The undo's time against the paste's grows 0.9 to 1.7 times from 250 elements to 16,000, eight copies of the
test running at once, and must stay under 5; an undo that comes before Qt polishes and indexes the paste grows it 8 to
10 times. Its window runs its event loop between the paste, the paint and the undo, outside the times, as it would
between a user's actions, and is shown without taking the foreground: on Windows a window that reads no message for
five seconds is hung, and the ghost Windows puts in its place takes the desktop's foreground and refuses every other
process a move of the cursor, which the suite's other tests share (P2.91).

### 2.15 A command over n items deduplicates them in n squared

`CommandUtils::loadList()`, which every add, delete and paste command runs over its items, deduplicated elements and
wires with linear searches, and `storeOtherIds()` checked each wire's far end against the ids the same way, so a
command over 16,000 wired gates spent 236 ms there, four times longer per doubling (P2.60, found with P2.58). Fix:
sets answer membership, the lists keeping their order. Shown by `TestCommands::testLoadListGrowsLinearly`, which times
`loadList()` against a walk of the same items, since the walk's cache misses alone grow faster than n.

### 2.16 Snapping a position past int's range is undefined

`GraphicElement::snapToGrid()`, which every move, paste, drop and alignment runs, rounded to an `int` and multiplied in
`int`, so a finite position past about 2^31, which a file may hold, was undefined behaviour (P2.61, found by
`fuzz_clipboard`'s coverage rounds pasting a legacy file's element at -5e153). Fix: rounding in floating point. Shown
by `TestGraphicElement::testSnapToGridKeepsAPositionBeyondIntRange`. Found by the audit (P2.85): rounding in floating
point keeps the sign of a small negative value, so a coordinate just left of or above the origin snapped to -0, which
a saved file writes as other bytes than the +0 an int gave; adding zero gives +0, checked by the same test.

### 2.17 Rendering a selection that reaches past int's range is undefined

A clone-drag image, or any headless render, of elements spanning a finite distance past `int`'s range converted that
extent to `int` twice before bounding it: `ClipboardManager::buildDragImage()` capped the image's size after rounding
the extent to whole pixels, and `Scene::drawBackground()` converted the exposed rect's edges before its grid bound
(P2.62, found by `fuzz_clipboard`'s coverage rounds). Fix: both bound in floating point first. Shown by
`TestScene::testBuildDragImageClampsAnExtentBeyondIntRange`; `testGridIsNotDrawnBeyondIntRange` pins the grid,
counting the points a render draws: on master's code GCC's build draws five, at x = 0.

### 2.18 A port's wires are attached and detached in time quadratic in its fan-out

`Port::attachConnection()` checked for a duplicate with `QList::contains()` and `detachConnection()` removed with
`QList::removeAll()`, each scanning the port's whole list, so wiring one output to n inputs, moving those wires and
deleting them cost n squared; an IC's reload does all three with the wires of a clock or bus fanned out inside it
(P2.66, found by `fuzz_ic_registry`'s coverage rounds). Fix: a set beside the list for membership, the list keeping
its order and each wire once, so a removal stops where the wire is found. A port keeps the set only past 16 wires and
drops it when it falls back to 16: a short list costs less to scan than a set costs to hold, which plan 1's memory
probe counts per copy. Shown by `TestPort::testFanOutGrowsLinearly`, its fan-out and spread timed in turn within each
run, so that a load which comes and goes falls on both.

### 2.19 A trigger whose text does not parse back is lost on the next load

`GraphicElementSerializer::save()` writes an element's trigger as the key sequence itself, and `loadNewFormat()` read
it back through its text, so a sequence whose text does not parse back, such as `Qt::Key_unknown`'s (empty), was
dropped by the next load. The editor takes only a letter, a digit or a space, so only a file holds such a trigger
(P2.69, found by `fuzz_round_trip`'s coverage rounds, from an old-format file). Fix: the load reads back the key
sequence the save wrote, and only another type through its text. Shown by `TestSerialization::testTriggerLoadsAsSaved`.

### 2.20 An IC's preview of a body past int's range is undefined

`ICRenderer::generatePreviewPixmap()` rounded the IC body's extent to whole pixels (`QSizeF::toSize()`) before
scaling it to the popup's bounds, so a finite extent past `int`'s range was an undefined conversion (P2.71, found by
`fuzz_ic_file`'s coverage rounds, the class of §2.17). Fix: scaled in floating point first. Shown by
`TestICUnit::testGeneratePreviewPixmapFitsAnExtentBeyondIntRange`, whose 10:1 extent GCC's build made a square.

### 2.21 Every nested IC renders a preview no one can see

`ICLoader::processLoadedItems()` rendered a hover preview (`ICRenderer::generatePreviewPixmap()`, up to 500x350) for
every IC it loaded, the ICs nested inside another's circuit too, which no scene holds and no hover reaches; a circuit
of thousands of nested ICs held one for each (P2.72, found as an out-of-memory by `fuzz_ic_file`'s coverage rounds:
`Tests/Fixtures/Perf/ic_heavy.panda` loaded as an IC peaked at 1.2 GB, 776 MB of it in 7,494 previews). Fix: only the
IC a load starts from (nesting depth 1) renders one. §2.24 replaced that with previews rendered when shown, which
renders none for a nested IC either; its test, `TestICUnit::testAPreviewRendersOnlyWhenShown`, shows both.

### 2.22 An IC's load searches every port loaded before it

`IC::load()` keeps the keys its ports were registered under across the sub-circuit load that rebuilds them, and found
them by inverting the whole port map, every port the load had registered so far, once per IC: a circuit of n ICs among
m ports cost n times m (P2.73, found as a timeout by `fuzz_ic_file`'s coverage rounds, a quarter of
`ic_heavy.panda`'s load). Fix: `GraphicElement::load()` records the keys it registers, in port order, in the
serialization context, and `IC::load()` takes its keys from that record. Shown by
`TestICUnit::testLoadGrowsLinearlyInICs`, its two maps' reloads timed in turn within each run.

### 2.23 An embedded IC that fails to load leaves its undo macro open

`ICRegistry::createEmbeddedIC()`, which the MCP server's `instantiate_ic` calls with whatever file it is given,
opened an undo macro, then pushed the command that registers the blob and loaded the IC inside it; bytes that did
not load threw out of the macro, leaving it open, so every later command became a step of it, and the IC leaked
(P2.76, found reading `fuzz_undo`'s targets). Fix: the blob made self-contained and the IC loaded before the macro
opens. Shown by `TestICRegistry::testCreateEmbeddedICLeavesNothingWhenItsBlobFailsToLoad`. The blob's own files are
looked for in the folder the file came from, not the scene's, where an IC beside it was not found and was dropped from
the blob, so the saved project did not open again. Shown by
`testCreateEmbeddedICResolvesDependenciesWhereItsInstanceDoes`.

### 2.24 Every IC in a circuit renders a hover preview as it loads

`ICLoader::processLoadedItems()` rendered each IC's hover preview (up to 500x350, 32 bits) as it loaded, though only
an IC under the cursor shows one, and each instance of one IC rendered its own copy: opening
`Tests/Fixtures/Perf/ic_heavy.panda`, 2,000 instances of a four-gate IC, took 4.1 s and 1.17 GB, 2,000 previews of
368 KB (P2.77, found as an out-of-memory by `fuzz_undo`'s coverage rounds). Fix: the preview is rendered when the
popup first shows it (`IC::preview()`), from the definition the IC loaded read again, its bytes or its file, so the
original inputs and outputs are drawn rather than the proxy Nodes that replace them; a load only drops the previous
one. The same file opens in 1.6 s and 206 MB, and a preview renders in 2 ms. Shown by
`TestICUnit::testAPreviewRendersOnlyWhenShown`; the 74 preview goldens (73 texts and a picture) are unchanged.

### 2.25 SystemVerilog export grows exponentially with a top-level circuit's depth

`SystemVerilogCodeGen` kept a top-level logic gate's output as its expression and wrote it into every input it
drove, while inside an IC's module each output had a wire and an `assign`; a signal reaching a later gate along two
paths was written twice, doubling at every such gate: `Tests/Fixtures/Perf/combinational_1000.panda` exported 309 MB
in 2.2 s with a 1.33 GB peak (P2.79, found as an out-of-memory by `fuzz_codegen` once P2.63 loaded the seed corpus).
Fix: every gate drives a declared variable at the top level too, read by name; the inlining's recursion and the code
that only an expression needed go. That file exports 65 KB in 32 ms. Shown by
`TestSystemVerilogCodeGenUnit::testModuleGrowsLinearlyWithDepth`; `TestSystemVerilogExport::testSystemVerilogExportFlat`
checks twelve building blocks exported with their gates at the top level against the engine, which no other export
did.

### 2.26 Element labels ask for a font family macOS lacks

An element's label font was `QFont("Sans Serif")`, a fontconfig alias that macOS and Windows do not have, so the first
label made Qt build its whole table of family aliases; CI's macOS jobs warned of it in 149 test classes (P2.92, found
reading CI's warnings). Fix: the label asks for the family the platform gives a sans-serif style hint, at the same
default size, so Linux keeps Noto Sans and its goldens. Shown by
`TestGraphicElement::testLabelFontIsAFamilyThePlatformHas`: the font's family is one the font database has, under that
name. The toolbar's and BeWavedDolphin's SVG icons named `sans-serif` for their text, which Qt SVG reads as one
family's name, and the memory elements' pin letters named Noto Sans: each text is now its outline, so no picture needs
a font. The pin letters, kept upright on a rotated or flipped element by counter-orienting each `<text>`, are marked
`class="pin-label"`, which that counter-orientation now reaches too. Shown by
`TestGraphicElement::testBundledPicturesDrawTheirTextAsOutlines`: no bundled SVG holds a text element; the latch's
rotate and flip tests show the letters still counter-oriented. Plan 1's body goldens, taken on `master`, mask the
memory pictures' text, which differs by platform there (P1.50b); this commit removes those masks (P2.92a).

### 2.27 Tests print the warnings they provoke instead of expecting them

About twenty warnings the negative tests provoke on purpose were printed, not expected: a failure path that stopped
being taken went unnoticed, and a new warning hid among them (P2.93, found reading CI's warnings). Fix: each test
expects the warnings it provokes (`QTest::ignoreMessage`): the exporters' failed `QPainter::begin()`, the loads of
corrupted and truncated saves, the exercise and tour scans and merges, MCP's, the update checker's and the main
window's. A message whose wording is the platform's (the SVG device's error) is matched by pattern. The update checker
reads a download URL only on a build a release asset is published for, so its test skips on one with none. Shown by
the suite's warnings from the code under test going to zero, but for the five tests of §2.28, and by one expected
message changed, which fails its test. The platform's own messages (the offscreen plugin's unsupported calls, audio and
VA-API on runners without them) stay.

### 2.28 Five serialization tests stop before what they test

`TestSerialization`'s tests of invalid UTF-8 in a label, a mismatched element count, an extreme position and a malformed
connection write their streams by hand, in no format the loader reads now: each save's payload is compressed, so the
load fails in `qUncompress` and never reaches the label, the count, the position or the connection. The fuzz regression
for an IC whose blob shrinks its ports (`testFuzzRegressionICBlobShrink`) stops there too, so the use-after-free it
guards is never reached. Each passes whatever the loader does with the field it names (P2.94, found by P2.93's
inventory). Fix: each stream built in the current format, the field named corrupted inside the payload, and the
regression's input re-derived so it reaches `IC::load()`. Test: each reaches its field, shown by the fix it guards put
back.

### 2.29 A wire whose ports a load does not find stays in the scene

`ConnectionSerializer::load()` leaves a wire without ports when the file names a port it does not hold, and
`Serialization::deserialize()` returns it with the rest, so `WorkSpace::load()` adds a wire that joins nothing to the
scene: the test of a malformed wire leaves one, and an IC shrunk by its circuit leaves one for each input it lost
(P2.95, found by P2.94's tests). It draws nothing, but it is an item of the scene, saved again with the circuit. Fix:
`Serialization::deserialize()` drops a wire it cannot attach, for every caller; across the suite no snapshot's wire
fails to attach, so an undo's count of the items it restores still holds. Test: no wire without ports after either
load, shown by the drop taken out.

### 2.30 The fuzz regressions are not shown to reach their defects

The fuzz README says each reproducer is clean against the current tree, which a reproducer that no longer reaches its
defect also is: `bugB`'s stopped in `qUncompress` for as long as its test passed (§2.28). The others pinned by
`TestSerialization` and `TestDolphinSerializer` were not checked to reach the code their fix changed (P2.96, found by
P2.94). Fix: each reproducer's test shown to fail, or the reproducer to crash, with its fix taken out; one that does
not is rebuilt as P2.94's were, or retired. Found: every test passed on any exception, and four reproducers no longer
reach their defect (`bugA`, `bugG` and `bugI` rebuilt, `bugE`'s defect unreachable from a load since the port-count
check); each other test of `TestSerialization` now requires the message of its fix's check, traced reached under gdb.
The tests of the two headers' length bounds still pass without their bound (P2.96a).

### 2.31 The appearance tile grid's undo macro can never open

The appearance picker's tile branch (`ElementEditor::updateElementAppearance()`) opened an undo macro for a
multi-element selection. The grid is shown only for one selected element (`applyCapabilitiesToUi()`), and the element
list is written only by `setCurrentElements()`, which applies that rule straight after, so the macro's guard is never
true. Its `beginMacro()` and `endMacro()` carried `LCOV_EXCL_LINE` with the reason in prose, so the coverage pass hid
the dead code rather than removing it. The fix removes the macro, its golden string ("Change appearance", used nowhere
else) and the loop: the branch changes the one selected element, in one step. A test pins the invariant the removal
rests on (the grid hidden for two multi-state elements, the fallback one step over both, the grid back for one): it
passes before and after, so it is a pin, not a failing test first. Placed here because no later plan rewrites the tile
branch; plan 3 rewrites the editor around it, and the restack keeps the removal under that rewrite.

### 2.32 The IC file watch reports changes that are not changes, and loses a file that returns

A watched IC file's change report reloaded every instance and pushed an undo step even when the bytes were the
instances' own: a touch, a second report of one save (a rename over the file), or a rewrite with the same bytes. A
file deleted and made again never reached its instances, because the watch went with the file and was not added again.
The registry caches a watched file's bytes when the file is first watched. A report whose bytes match the cache keeps
the watch and changes nothing. A deleted file's directory is watched, and the file reloads when it is back. Held in
`TestICRegistry` by `testReportOfUnchangedBytesChangesNothing` (a rewrite, a touch, a second report of one save),
`testRenameOverAWatchedFileReloadsItsInstanceOnce` and `testAFileMadeAgainReachesItsInstance` (another circuit, one
step; the same one, none). Shown to fail: with the comparison disabled, the first two; with the directory watch
disabled, the third. An existing probe, `TestICInline`'s C5, called the handler on
an unchanged file and expected a step; it now changes the file first. Placed here as the watcher's own fault; the undo
of a reload (P5.5) and its reopen (P5.6) stay in plan 5.

### 2.33 The combinational fill's undo keeps the columns it added

The waveform's combinational fill sets the grid to the truth table's length before it fills the values, and the length
was not part of its step: an undo reverted the values and left the columns. The fill's step is now a `SetGridCommand`,
which holds the length and the input values before and after: undo and redo each set one length and then its values, so
the columns the fill added go and those it dropped come back with their values. The default grid is 32 columns, so a
circuit of up to four inputs usually shrinks it. Shown to fail: `TestBewavedDolphinGui::testUndoRedoCombinational`, with
a row for a fill that adds columns, one that keeps the length and one that drops columns. The Set Length action was not
an undo step either; §2.45 makes it one.

### 2.34 A registration over a name in use gives back the blob it replaced

`RegisterBlobCommand`'s undo removed the name, so a registration over a name already in use lost the blob that held it.
The command now records the blob when the name is in use, and its undo restores that blob, removing the name only when
there was none. Callers pick a free name, so this is reached only by a caller that does not. Shown to fail:
`TestICRegistry::testUndoOfARegistrationGivesBackWhatTheNameHeld`, three rows (a free name, one in use, one in use by an
empty blob), with the name gone after the undo.

### 2.35 `get_output_value` answers a boolean that reads Unknown and Error as low

`224a2bb29` gave `get_output_value` a four-state `status` and kept `value`, a boolean true only for high, which the
schema calls a "lossy convenience". Every output check in the MCP client read `value`: the truth-table and state-table
helper, `verify_output_value`, and the reads in the topology, sequential and waveform tests and the example. Most also
took a failed read as `False`. So a check that expects a low passes on an output that is Unknown or Error, or that
could not be read. A gate with no inputs drives Unknown, and an oscillating region is made Unknown, so these are reached.
Fix: the result is `status` alone, the schema requiring it and nothing else. The client reads it through one helper,
`read_output_status()`, which records a failed read and returns None. Expected tables keep `True`/`False` for levels and
name `"unknown"` or `"error"` where they are meant. `OutputValueResult`, the client's unused model of the result, which
forbade `status`, becomes `status` alone. An MCP client that reads `value` must read `status` instead; the release notes
say so. A client test, `test_logic_gate_unconnected_input_reads_unknown`, reads an And with one input unconnected as
Unknown. Shown to fail: with `value` put back, three `TestElementHandler` checks (the result's keys, the unconnected
And's result, the golden's schema check); with the reader folding Unknown and Error to low, the new client test.
Golden: every `get_output_value` read in plan 1's MCP responses loses its `value`, and nothing else changes.

### 2.36 A save on Windows fails while Qt's file watcher reads the file it replaces

Every save writes through `QSaveFile`. Its `commit()` replaces the target with `MoveFileEx()`, which Windows refuses
("Access is denied") while any handle is open on the target, even one that shares deletion. When a document's IC
registry watches the file being saved, Qt's watcher thread opens every watched file in the directory, for its
attributes alone, whenever that directory changes, and the save's own temporary file makes it change. So a save of an
IC file that another tab uses fails now and then. A Process Monitor capture on the Windows CI runner found that every
one of 200 failed replaces overlapped such an open, by another thread of the same process whose stack is all in
`Qt6Core.dll`. Qt 6.12 and its development branch replace the same way. Fix: `FileUtils::commitWhenWritten()`, which
every save calls, renames the written file onto the target through its own handle with POSIX semantics
(`FileRenameInfoEx`, Windows 10 1607). That replaces a target a reader holds open with delete sharing. Where the file
system lacks them, `commit()` replaces it as before. A reader that does not share deletion, as `QFile` reads on Windows,
still keeps the target, and the save fails, saying why. Tests (`TestFileUtils`): the save replaces a target held as the
watcher holds it, and on Windows a target `QFile` holds is kept and no temporary file is left. To be shown to fail
on the Windows runner, the only place it can: the first test with the POSIX rename removed.

### 2.37 A waveform's selected row highlights the element at its index

A waveform's selected-row highlight went to the element at the row's index, not to the element that owns the row, so a
selection showed the wrong element. The fix highlights the owning element. Its selection check comes from `068deda74`,
on master; a later commit fixed another site. Found by the review of this branch (`full-pass.md`, gone, round 4) as a standalone
commit, `f8a80b635`. Open until built and tested on the rebuilt branch.

### 2.38 A key typed into a focused scene widget is text

The inline label editor took a key typed into it as a trigger (`9c873f569`), and a space typed into a
focused scene widget panned the view. Both are fixed in one commit: a key typed into a focused widget is text, not a
trigger or a pan (folded into this commit). Both come from the review of this branch (`full-pass.md`, gone): the key handling is a repair of
an earlier commit, and the space fix shares this commit (P2.115).

### 2.39 The MCP stderr drain reads a line past the stream limit

The stderr drain ended at the stream's line limit rather than reading the line that crosses it. The fix reads that
line. An earlier fix had scoped its change to stdout. Standalone commit `dcfa25884`; the drain predates the branch
(`108d043b7`). Open until built and tested on the rebuilt branch.

### 2.40 `instantiate_ic` refuses a non-numeric x or y

A non-numeric `x` or `y` placed the instance at 0. The handler refuses such a value. Standalone commit `045ab90ec`; all
of its removed lines predate the branch (`1e8afe1c4`). Open until built and tested on the rebuilt branch.

### 2.41 An SVG export bounds the nominal size of a circuit spread past int's range

The SVG export's nominal size for a circuit spread past `int`'s range is now bounded. Standalone commit `b9b387f0a`; the
`setSize` line predates the branch (`108d043b7`). Open until built and tested on the rebuilt branch.

### 2.42 The fuzz regression banner names the fixtures, not the tool that made them

The banner above the fuzz regression fixtures named the tool that made them, not the fixtures themselves. Standalone
test commit `16855e0f8`; the removed banner line predates the branch (`1684293b1`). Open until built and tested.

### 2.43 An unknown element type is refused by name, in a valid compressed payload

The serialization test that feeds an unknown element type in a valid compressed payload refuses it by name. Standalone
test commit `ca6d9ca41`; the test body predates the branch (`ceafac997`). Open until built and tested.

### 2.44 The fuzz regressions' header names its inputs and the check each reaches

The header above the fuzz regressions names each input and the check that reaches it, with no bug IDs or fuzzer names.
Standalone test commit `ebdcbe4e2`; six removed lines predate the branch (`7b0f11dfd`). Open until built and tested.

### 2.45 Set Length and Auto Crop change a waveform's length with no undo step

BeWavedDolphin's Set Length action and its Auto Crop called `setLength()` directly, so the waveform's length changed
with no undo step, the values in the columns it dropped were gone, and the undo of an earlier edit in one of them found
no cell there (P2.135, found by §2.33's review as AU.40). Fix: both push §2.33's `SetGridCommand`; the length the
waveform already has is no step. Tests: `testUndoRedoLength`, a row for columns added, one for columns dropped and one
for Auto Crop, each failing without the fix; `testTheSameLengthAgainIsNoUndoStep`.

### 2.46 The loader inflates a payload with zlib, not `qUncompress()`

Before Qt 6.11.3 and 6.12.0 (QTBUG-150081), `qUncompress()` reaches `Q_UNREACHABLE`, undefined behaviour in a release
build, when its input ends before the zlib stream does, as a truncated `.panda` file's does. A header that claimed
another size than the stream held, and bytes after the stream, were accepted. `Serialization::inflatePayload()` inflates
it with zlib in one call, into a buffer of the size the header gives, and throws unless the stream ends exactly filling
it (P2.157, found by plan 2b as QC.2a). A Linux build needs zlib's headers; Windows and WebAssembly build it from
source. Shown by `testCompressedPayloadMustFillItsDeclaredSize`,
`testEmptyPayloadDeclaringASizeIsRefusedBeforeAllocating` and the truncation tests, which fail on `qUncompress()`'s
warning.

### 2.47 Loading a waveform keeps the undo steps of the one before, and a paste is no step

BeWavedDolphin's Load replaces the length and the input values and leaves the undo stack as it was, so the next undo
writes the earlier waveform's values, or its whole grid, over the loaded one, whose file the window now names: a Save
then writes the mix to it (P2.158). Paste changes cells and pushes no step, so an undo after it takes back the edit
before it, and nothing takes back the paste (P2.159). Both are on `master`. Fix: a load that succeeded clears the stack,
as a new waveform does, before the waveform is linked to the project, which can throw; it is no step of its own, since
its undo would leave the old waveform under the loaded file's name. A paste pushes one step over the cells it wrote.

## 3. In code plans 3 and 4 rewrite

### 3.1 SR and T flip-flops ignore every input while one input is open

`SRFlipFlop`'s S and R and `TFlipFlop`'s T default to Unknown, against their comments, which say Inactive. An Unknown
input fails the input check, so with S or R open an SR flip-flop ignores everything (S high on a clock edge with R open
leaves Q at 0, and with S open ~Preset does nothing), and with T open a T flip-flop ignores even ~Preset and ~Clear.
Across every type, port count and orientation they are the only three optional inputs whose default is Unknown, apart
from an Rx node's input, which reads Unknown by design without a Tx. Fix:
Inactive, as the comments say and as the Arduino export already reads an open input (P2.D2). Tests: an SR flip-flop set
with R open and reset with S open; a T flip-flop preset, clocked (hold) and cleared with T open. Shown to fail by each
default put back to Unknown in turn. Goldens: the port layout's S, R and T default fields (48 lines on the branch);
the scene snapshot of `display-3bits-counter`, which records its three T flip-flops' default (their T is wired, so
only that field changes); any trace with S, R or T open.

### 3.2 The loader accepts port counts above a type's maximum

The loader adds every port a file lists and trims only down to the type's minimum. Measured on `master` by rewriting a
saved element's port lists: a Demux with 8 outputs and 2 inputs aborts a debug build when simulated (`QList::at` out of
range), a truth table with 9 inputs aborts on its key, and a release build reads out of bounds; a Demux with 2 outputs
and 4 inputs loads two unnamed required inputs. No release wrote such files: from 1.9.1 to 5.2.2 no type's maximum
shrank, and a Demux's inputs always followed its outputs. Fix: the serializer refuses a count above the type's maximum
(an IC is exempt, its counts coming from its definition, loaded after the ports), and the Demux's load refuses inputs
other than its data input and the select lines its outputs need. Tests: a truth table at its maximum loads and one
input or output more is refused; a Demux missing select lines, and one with surplus inputs, are refused. Shown to fail
by each check removed in turn. Every example and fixture still loads. The three new messages are translatable, so the
strings golden gains them in the same commit; on the branch they first did not, and a stale extraction hid it.

### 3.3 The AudioBox's audio file, chosen in the editor, is not undoable

`ElementEditor::audioBox()` calls `setAudio()` directly, so no command is pushed. Fix: snapshot the element and push
an update command, the pattern MCP's property setter uses. Test: the push, its undo and its redo; it fails with the
push removed. Golden: the editor-writes row of the AudioBox (`pushed=[]` on `master`).

### 3.4 A lowercase trigger key typed in the editor pushes two undo commands

`triggerChanged()` sets the uppercased text, which calls it again, and `apply()` pushes a command even when nothing
changed, so the second command does nothing. Fix: `triggerChanged()` returns after setting the uppercased text, so only
the call that setting it makes applies. Test: one command, and one undo restores the trigger; it fails on `master`
with two. Golden: the editor-writes golden's three Trigger rows. §3.9 then stops `apply()` pushing an empty command.

### 3.5 Mux, Demux and the truth table offer a custom appearance they never draw

Their bodies are drawn in code (Mux and Demux since they became variable-sized), so a custom appearance is stored and
pushed but never shown. Fix: stop offering it in the editor, the context menu and MCP, as the IC does, since a body
sized by its ports cannot take a fixed picture; loading a file that holds one still accepts it, since loading does not
read the flag (P2.D3). Test: the types whose bodies are drawn in code offer no appearance, and it fails naming Mux when
its flag is put back. Goldens: the three types' appearance entries in the property-kinds golden, their appearance rows
in the editor writes, and their appearance fields in MCP's property responses.

### 3.6 Most input operations are not undoable

Only `InputSwitch`'s mouse toggle pushes an update command, from the element itself, which reaches the scene and the
commands; the rotary's click and the switch's and rotary's trigger keys change saved state with no command, and since
the undo stack's clean state is the document's modified flag, the file is not even marked modified. Fix: the scene
records an operation: it snapshots the elements a press or a trigger key goes to, runs the operation and pushes one
update command for those whose saved state changed, restoring the selection the command's first `redo()` sets (a
trigger key selects nothing); a push button's press is transient and not recorded. A press's elements are those Qt may
give it to: the item holding the mouse and the items under the pointer, found as Qt's `itemsAtPosition()` finds them
(through the view's transform), each standing for its element. A double-click on an element other than the one that
last held the mouse is a press and is recorded as one command; a double-click on that element opens its label's editor
and records nothing, since every input has a label. A trigger key's release is not recorded: it only releases a
button. `InputSwitch` then no longer includes the scene or the commands. Tests: a switch's and a
rotary's click; a rotary's click through a zoomed view; a left press going to the switch holding the mouse; a trigger
key over two switches and a rotary; a button not recorded.

### 3.7 Themed memory pictures go stale after a theme switch

`DLatch`, `SRLatch` and the four flip-flops seed their default picture slot with the theme's path at construction, and
their `updateTheme()` loads the picture path directly, so after a switch any refresh (every load, so every undo and
redo of an edit) draws the light picture again, and a switch draws the dark default over a custom picture while the
element still lists the custom file. Second cause: an undo snapshot restores a resource slot verbatim, so after a
switch an undo brings the old theme's path back as a custom appearance. Fix: the theme update points the default slot
of a type with no built-in appearances at its picture path (a custom slot stays), replacing the six types' own
`updateTheme()`; and a snapshot gives a resource slot the type's current built-in appearance, as a file already does.
Tests, each over all six types: a refresh after a switch; a custom appearance through a switch; an undo after a
switch. All three fail on `master`, the undo test without the snapshot part alone.

### 3.8 A morph's undo loses properties and wires

`MorphCommand::undo()` rebuilds the original types and copies back only what the morphed type shares: a clock morphed
into a switch loses its frequency, delay and lock; any element its picture, wireless mode and audio file; and inputs
the morphed type cannot have are lost with their wires (a 4-input And morphed through a Not comes back with 2). Fix:
redo saves the originals and undo loads them, then moves the wires. Tests: a clock through a switch and back; a 4-input
And through a Not and back, with its wires. Golden: the stacking order after a morph's undo (plan 1's §3.8), if the
restored element's place changes.

Pitfall from the branch: an undo whose saved element holds a custom picture that no longer loads threw, and then leaked
the elements it had rebuilt. The rebuilt elements are owned until they replace the old ones, so a throw leaks nothing;
what the restore shows for the missing picture is `master`'s rule for any snapshot restore, which §12 checks first and
plan 4 settles (a slot whose picture no longer loads shows its own default).

### 3.9 The property editor

Every field applies on each change signal and the update command has no `mergeWith()`, so there is one undo entry per
keystroke (a label, a frequency, a slider's every step); a label edit on a multi-selection writes the other fields too
(two clocks' differing delays set to 0, buzzers' volumes to the slider's); and undoing a lock or a value restores
nothing, since the snapshot is taken after the change. Fix: a property command on `master`'s own setters, which holds
each element's value of one property before and after, and merges with the session's next command on the same
elements and property, leaving no step when merged back to the start; each field sets its own property through it;
typed fields and sliders merge until `editingFinished`, `sliderReleased` or a refill of the fields; combos, the lock,
the value and the sound file are one step each; the appearance stays a snapshot step. The editor's destructor
disconnects its fields, since a focused field emits `editingFinished` while being destroyed. Plan 3 moves the command
onto the schema.

Pitfall from the branch: every command of an edit session names the same elements, an unchanged one included. When
the command dropped the elements whose value did not change, a slider dragged over two clocks with delays 0 and 1/8
made two undo steps, since the first command named one clock and the next both, so they did not merge. Tests: typing
into a field and dragging a slider over two clocks with different delays, and over two switches, each one step; a
label edit leaves the other fields; undoing a lock and a value restores them. Each fails on `master` first.

Found by the audit (P2.83): a slider's session ended only on a dragged handle's release, so moves made with a key, the
wheel or a click on the groove merged into one step however far apart. Fix: a slider's change merges only while its
handle is held. Test: two key presses on a slider are two steps, and a drag after them a third.

### 3.10 Duplicate wireless Tx labels

The inline label editor accepts any label, and two selected nodes edited into one Tx channel together pass. Fix: one
rule in the model for every writer (P2.D4): it takes the label and mode each edited node would have and compares every
edited node with the others as the edits leave them; a refused edit pushes nothing and says why, the inline editor in
the status bar, the property editor in its dialog as on `master`, but once, when the field is left, not on each key
(P2.18a). Duplicates that come from a file or a paste refuse no
other edit and the load or paste goes on, but each is reported where it arrives, naming its channel (P2.88): nothing
on `master` warns of them, and a net plan 6 will read as Error should not come silently. Plan 7's netlist builder
reports them too (on the branch it listed each duplicated label once). Tests: the rule's cases, refused and allowed;
the inline editor's refusal; the property editor's, a node selected with non-nodes included.

Found by the audit (P2.87): the check, asked on every keystroke, walked the whole scene before reading the edits, so
a gate's label cost 2 ms a key at 2,000 nodes. Fix: an edit that gives no Tx a channel walks nothing, and one that
does walks the scene once.

Fix of P2.88: every path that brings nodes as they are (a load, a paste, a duplicate, a clone-drag drop, an IC opened
in its tab) names, sorted, each channel its Tx nodes share with another Tx of the scene, in one scan: in the status
bar, after a load with the load's message, and in MCP's `load_circuit` answer as `duplicate_tx_labels`. Tests: the
scene's count of what arrived, and each path reporting a shared channel and saying nothing without one.

### 3.11 MCP's `set_element_properties`

It applies the label and colour before validating the frequency, clock delay or volume, so an error leaves them
applied with no undo entry; it skips silently a property the type cannot hold; it reports a clock frequency whose half
period is under 1 µs as set and ignores it; it throws on a picture that does not load after earlier changes are
applied; and it takes any colour and any trigger text. Fix: a request changes nothing unless every value passes (the
property exists on the type, has the right kind, is in range, is accepted by the type, an appearance index is in range
and comes with an appearance, a picture loads, no second Tx would share a label, a colour is one of the five the
editor offers, a trigger is one the editor accepts: P2.D6); then one update command, with the wires a change severs in
a macro, or none when nothing changed, and the old and new values read back. Tests: each refusal changes nothing and
pushes nothing; a valid request is one undo step. Golden: MCP's responses for the refused requests. Plan 3's schema
then holds these rules once.

### 3.12 The lock's tooltip misstates what a lock does

It says a lock prevents the element "from being toggled by clicking it during simulation" (`ElementEditorUI`). A lock
also blocks the element's trigger key (the scene's key press and release skip a locked input) and stops a locked clock
(`Clock::updateClock()` returns at once), and a clock has no click action, so on a clock the text hides what the lock
does. Fix: the tooltip says that during simulation neither a click nor the element's trigger key operates a locked
element, and that a locked clock stops (P2.D7). One string, so the strings golden changes in the same commit.

### 3.13 A display's small custom picture (reproduced first)

On the branch, a display whose custom picture was smaller than its segments' 64×64 box drew its lit segments outside
its bounds, which the device cache then cut off; the fix made the box part of the body's bounds. Very likely on
`master`, not checked there. Reproduced first: a 7-segment display with a smaller custom picture, lit, its lit segments
inside its bounds; then the fix, with that test.

### 3.14 A flipped IC reopened from a file (reproduced first)

On the branch a flipped IC reopened from a file landed 64 px off: an unloaded IC turns about a different centre from a
loaded one. Plan 1's port-layout golden shows the cause on `master` (orienting an IC and then loading it differs from
loading it and then orienting it); the reopen itself was not checked there. Reproduced first: an IC flipped, saved and
reopened keeps its ports' scene positions; then a fix that turns an unloaded IC about the centre a loaded one uses.

### 3.15 An empty Text's hint keeps the language it was made in (reproduced first)

Read on `master`: an empty Text sets its hint ("Double-click to add text") once, at construction, and nothing sets it
again; `GraphicElement::retranslate()`, which the main window runs on every element at a language change, is not
virtual. Reproduced first: a Text made in one language shows its hint in another after a switch. Fix: the Text
retranslates its hint, through a virtual `retranslate()`, which §4.1 needs too.

### 3.16 The trigger field shows its "many triggers" placeholder uppercased

Found with §3.4: the trigger field uppercases whatever text it gets, so when a selection's elements have different
triggers, the placeholder the editor fills in ("<Many triggers>", translated) shows as "<MANY TRIGGERS>". Fix: the
field uppercases a typed key, not its placeholder. Test: a selection of two switches with different triggers shows the
placeholder as the editor sets it, and pushes nothing; it fails on `master`.

### 3.17 A custom picture that no longer loads

On `master` a picture that does not load (its file gone, or not an image) throws from wherever it is applied: a
switch's toggle or a key, the simulation's refresh, an undo or redo through `QUndoStack`, the property editor's picker.
On Linux the throw reaches `Application::notify()`; on macOS it cannot pass Qt's frames and ends the application
(§12). The element draws the type's first default meanwhile, whatever the slot: a switch turned on draws its off
picture. Brought in from plan 4's rule (P4.D2), as a fix to `master` (P2.50): the slot shows its own default and keeps
its path, and the change, refresh or restore goes on, so an undo steps the stack. Opening a file still reports it,
once the element's state has picked the picture it shows (a switch saved on reports its on picture), and the open
fails as on `master`. The picker refuses a file that does not load before anything changes, with a warning: the
element would draw its default and keep the path. MCP's `set_element_properties` no longer throws on such a picture
but applies it; §3.11 refuses it.

Tests: a missing and an undecodable picture each show the slot's default; a morph's undo and a snapshot's undo with
the picture gone step the stack and show the default; the picker's two paths (the states' grid and the whole element)
change nothing; opening a file with the picture gone reports it. Each fails on `master` but the last, which holds
`master`'s report.

### 3.18 The lock box leaves its tristate state once it shows a mixed selection

The lock box keeps its tristate state once it shows a mixed selection; the fix leaves that state. The mixed-state branch
comes from `2fd983786`, on master, before this branch, and the fix removes no line. Standalone commit `cb63dc981`. Open until built and tested on the rebuilt branch.

### 3.19 Undo and redo refill the editor's fields

The editor's undo and redo actions did not refill its fields from the selection afterwards. They are connected to the
selection's change, so the fields show what the undo restored. The undo commands predate the branch (01's
`ElementEditor.cpp` has them); an earlier commit changed only the step granularity. Standalone commit
`8de6279d0`. Open until built and tested on the rebuilt branch.

### 3.20 A dial picture smaller than the dial keeps its marks and arrow in its bounds

A rotary dial drawn with a picture smaller than the dial lost its marks and arrow outside the picture's bounds. The
bounds take in every turn of what is painted, the marks and the arrow, and not the whole 64x64 dial they are placed in:
the built-in dial covers them, so its bounds do not change and neither do `layouts.txt` and the MCP responses. (The old
branch took in the whole dial, and a plain rotary of three or more positions grew with it.)

### 3.21 The multi-selection placeholders and the truth table title follow a language change

The editor's multi-selection placeholders and the truth table's title were set once, so a language change left them in
the language they were made in. They are retranslated with the rest of the editor. Standalone commit `97a056780`; the
removed strings predate the branch, and the earlier language fix covered only `Text`. Open until built and tested.

### 3.22 A morph shortcut selects the morphed element by its id, not by its position

A morph's shortcut selected the morphed element by its position, not by its id. It selects by the id now. Standalone commit `a739517b1`; the removed `itemAt` lines predate the branch
(`eb4451892`). Open until built and tested on the rebuilt branch.

### 3.23 `set_input_value` is one undo step, as a click on the switch is

The MCP tool `set_input_value` was not one undo step, while a click on the switch is. Every input operation is one undo step by the branch's own rule (§3.6); the MCP path was the one site the rule
missed. The removed `setOn` line predates the branch. Standalone commit `b2916fac8`. Open until built and tested.

### 3.24 A stream error names its status

Four of `deserialize()`'s stream-error messages showed a bare `%2` where the stream's status belongs: the position, a
number, came first, and `QString::arg(qint64, int)` took the status as a field width. Fix: the numbers formatted with
`QString::number()`, as every other message with several arguments is. Test: the three reachable messages compared
whole. Found by plan 2c's canvas-menu paste test (its EB.6, then EB.11) and moved here, since `master` has it (EB.20;
P2.133).

### 3.25 The label editors and the truth table answer the wrong press, label or scene

A scene the element editor had left still opened its truth table in the editor, on `master` (P2.138): the disconnect
matched nothing, so each visit of a tab added a connection. A press inside the inline label editor, to place the cursor,
closed it (P2.137): not on `master`, but in the old branch's §3.6, whose commit of an open label did not except it.

The element editor's label field sets each prefix as it is typed, on `master` too, so a node typed towards another Tx's
label kept the prefix once the label was refused (P2.148). The refusal gives each element back the label it had before
the edit, with no undo step.

### 3.26 A save that wrote nothing is reported as one

A circuit from a newer version is never saved, but `save_circuit` answered an MCP client with success. The window's
`save()` returns whether the circuit was saved, and the server answers a file error when it was not (P2.149).

## 4. In code plan 5 rewrites

### 4.1 An IC's tooltip comes back after a language change

Loading an IC clears its tooltip, since the hover preview names it (`ICLoader::loadFile()`, `loadFromBlob()`);
`GraphicElement::retranslate()` sets it back to the translated type name, so from then on the tooltip and the preview
both show. Fix: `retranslate()` is virtual and an IC's keeps a loaded IC's tooltip clear; the loader sites that cleared
it give way to the one place every load ends at, which clears it once and marks the IC loaded. An IC with nothing
loaded keeps its translated type name. Test: an IC loaded from a file and one from a blob keep no tooltip after a
retranslation; an unloaded one keeps its type name. The other three defects in this code are plan 5's (§8).

### 4.2 Embed and extract act on whichever element comes first

`ICController::selectedIC()` takes the first of the selected elements, in Qt's set order (§7.4), and answers nothing
unless that one is an IC. With an IC and a gate selected, Embed IC and Extract to file act in one run and do nothing in
another; with two ICs from different files, which one is embedded varies from run to run, and the other never is. Fix:
Embed acts on every distinct file among the selected file-backed ICs, Extract on every distinct blob among the
selected embedded ICs, each as one undo step (one save dialog per extracted blob); a selection without an IC does
nothing. Make file self-contained, one user action that pushed a step per file, is one step the same way. Tests: two
ICs from two files and a gate, embedded in one step and undone in one; the same for extraction and for making the file
self-contained; a gate alone changes nothing; a cancelled dialog leaves no empty step.

### 4.3 Extracting a blob reloads the instances from the bytes just written

Extracting a blob to a file reloads the instances that use it. The reload read the blob's bytes from a cache that held
the previous bytes, so the instances kept the old definition. The fix invalidates the cache for that file before the
reload. The reload itself predates the branch (01's `extractToFile` reloads from the written file); `invalidate()` is
the fix's addition. Standalone commit `1020319b6`. Open until built and tested on the rebuilt branch.

### 4.4 A file an extraction writes is watched, so edits to it reach the instances

An extraction converts the embedded instances to file-backed ones, and the file it writes was not watched, so an edit
to that file never reached the instances. The fix watches the file. The missing watch predates the branch (01's
`extractToFile` never calls `watchFile`). Standalone commit `496a23ce4`. Open until built and tested on the rebuilt
branch.

### 4.5 A rollback that restores an embedded sub-circuit records the bytes it restored

When a save of an embedded sub-circuit failed, the registry already held the new blob, so rolling back an IC to its
snapshot found it already built from that blob and left it so. Fix: the registry takes the new blob only after every IC
has loaded it, so a rollback restores each IC from the old one (P2.132). Tests:
`testARollbackRebuildsAnEmbeddedICFromTheRegistry`, `testAFailedEmbedKeepsTheBlobOfItsName`.

### 4.6 An IC keeps the circuit it names

An IC names its circuit by a file or by an embedded blob's name, and a blob lists the circuits it embeds by name. Six
places on `master` confused two circuits of one base name, or lost what a name needs. Plan 5 rewrites this code and
keeps each rule:

- An IC on a file resolved to an embedded blob of the same base name on a reopen, an undo or a tab's save. The base name
  is looked up only in a self-contained circuit, never for a file its circuit lists or in a snapshot (P2.141).
- Migrating an old IC file dropped its list of files and its waveform's name (P2.142).
- Embedding a file told the files under it apart by base name. They are walked by path, and each gets a name of its own
  in the blob (P2.143).
- Renaming an embedded IC renamed the blob's key inside other blobs, but not the elements there that name it, so the
  project no longer opened. A blob holds its own copy, and the rename leaves it alone (P2.144).
- Embedding a file of format 4.6 wrote a header under which its wires do not read. A circuit older than 4.7 keeps a 4.6
  header; the format does not change (P2.145).
- The undo of a delete threw when an audio box's sound or an IC's file was gone. A snapshot's restore goes on: the box
  keeps its path and plays the default, and the IC loads the bytes the registry kept, of its own file and of every file
  nested in it (P2.146).

### 4.7 The pictures and sounds inside an IC stay behind

A save to another folder copies the files its elements name, but an IC named only its own: the pictures and sounds of
the elements inside it stayed in the old folder, and so did an added IC file's. An IC, on a file or embedded, now names
them, those of the ICs nested in it too. They are collected as the circuit loads, since an input or output element (a
switch, an LED, an AudioBox) becomes a pin and is deleted. A save copies them, adding an IC file to a project copies
them with it, and "Make self-contained" lists them (P2.150, on `master`). Shown by
`testSaveCopiesTheFilesInsideAnIC`, `testAddICFromFileCopiesTheFilesInsideIt` and
`testMakeSelfContainedNamesTheFilesInsideAnIC`. Plan 5's decoded definition has to name these files, since the elements
they are collected from are not kept, and go with plan 8.

## 5. In code plan 7 rewrites

### 5.1 Every rebuild of the simulation gives every flip-flop a rising edge

Clocks start HIGH at simulation start, and a flip-flop whose last clock was low sees an edge. A rebuild runs
`Simulation::initialize()`, which gives every clock a fresh HIGH start through `Clock::resetClock()`, as a restart
does, while the flip-flops keep their last clock sample. A structural edit (`Scene::setCircuitUpdateRequired`) and the
user's Restart both go through `Simulation::restart()` on `master`, so the two cannot yet be told apart; the fix gives
the structural edit an entry point of its own. Fix: a rebuild keeps each existing clock's level and phase, as a resume
after a pause does; only a restart starts the clocks afresh. Test: a flip-flop clocked low, a structural edit, and no
edge. Pitfall: three tests detect a rebuild only through a clock that `resetClock()` drives HIGH, so a kept clock fools
them: plan 1's fast-path test of a clock's phase (its §4.5), `TestCommands::testUpdateCommandPreservesClockPhase`,
`TestCommands::testUpdateCommandNonWirelessNodeEditKeepsFastPath`, and P2.17's property-command clock-phase test. Each
moves to a probe that a kept clock cannot fool (a wireless reroute, which only a rebuild performs), and each is shown to
fail with its fast path removed. Plan 1's traces freeze clocks without the timer and are checked unchanged.

Found while fixing it (P2.25a): with the clocks kept, the flip-flop still loses its Q, since a rebuild re-creates every
element's simulation vectors (`ElementSimState::initVectors()`), setting each output to its port's default, inside an
IC too. So any structural edit clears every flip-flop, latch and counter, edge or not. Fix: a rebuild keeps the
outputs of an element whose output count is unchanged, as plan 6's rebuild rule (its §2.14) has it and as plan 6
expects plan 2 to have done; a new element, one whose output count changed, and every element on a restart start from
the defaults. Test: a flip-flop holding Q through a structural edit, at the scene and inside an IC.

Found by the audit (P2.82): a structural edit made while paused left the resume without its shift, since
`Simulation::start()` shifted the clocks only when it did not rebuild, so every clock caught up on the pause one
half-period per tick, a burst of edges. Fix: the resume shifts by the pause after a rebuild too. Test: a clock kept and
a clock added across a paused edit, neither toggling more than once in the first three ticks.

### 5.2 An in-place reload leaves a flip-flop's wired ~Preset and ~Clear at their defaults

`Port::setDefaultStatus()` sets the status of a connected input too, and an element sets its ports' defaults each time
it lays them out; the simulation pulls an input from its driver only while running, so after an in-place reload (an
update command) a flip-flop's wired ~Preset and ~Clear read their defaults while the simulation is stopped, until a
wire changes. Fix: setting a port's default leaves a connected input on its wire, as its documentation says, and the
input takes its default when the wire goes. Tests: a port's default set while connected, then the wire removed; a
flip-flop's wired ~Preset through a reload.

### 5.3 The priority walk on a graph with cycles (measured first)

`legacyCalculatePriorities()` (`App/Core/Priorities.h`), which orders cyclic graphs, pops the wrong node when a node
has both a successor on the stack and an unvisited one: it pushes the unvisited successor, then assigns the current
node and pops the stack's top, which is that successor, so a producer can rank below its consumer, and the branch it
marks unreachable is reached. `master`'s comment on the walk asks that its order stay as it is unless the settling
semantics are redesigned, since gate-built latches settle from an undetermined start by it. Measured first: the fixed
walk against every golden whose order comes from `Scene::elements()` (through `sortByTopology`): plan 1's traces of
the small fixtures, the IC components and two perf circuits (the examples have none; `TestExamples`, `master`'s since
2026-12-23, checks what they do), the generated code (P1.16), the saved payloads' IC file list (P1.8), and the
MCP responses (P1.15). With no golden changed, the fix lands with a
test of the walk; with traces changed, the user decides between the fix with each change named and leaving the walk
to plan 7's switch, which replaces it (P2.36).

### 5.4 Each source's successors are listed in time linear in its wires

The priority walk lists a source's successors from its wires; that list is built in time linear in the wires. This is
the successor fix of plan 2's branch, moved here from the plan 3 branch by the
reorganization; it loses its inventory hunk, which the re-line commits at the branch's tips carry. Commit `570889b02`.
Open until built and tested on the rebuilt branch.

## 6. In code plan 8 rewrites

### 6.1 SystemVerilog export of a truth table does not compile

`SystemVerilogCodeGen` names output 0 of every truth table `<type>_output`, the same in every module, and declares it
once per output of each table, while outputs 1 and up keep per-element names it never declares; iverilog reports
"already declared". Fix: a truth table's outputs keep the per-element names every element's outputs get, each declared
once. Test: two tables, one with two outputs, compiled under iverilog, their AND, OR and XOR rows checked in
simulation on all four input rows. No golden holds a truth table; the Arduino generator names each output per element
and is unaffected.

### 6.2 The exporters name signals and elements from translated names

Both generators read an element's `objectName()` (set through `setPortName()`) and its ports' displayed names, so
their output depends on the interface language. On `master` every port name is a literal except the segment displays'
(`Display7`: `"G (" + tr("middle") + ")"`, and the 14- and 16-segment displays alike), and an IC's pins are named
from the sub-circuit's ports they stand for (`buildPortLabels()` in `ICLoader`), so a pin standing for a display's
port carries its translated name too. Fix (P2.D8): element names from the factory's untranslated name
(`ElementFactory::untranslatedName()`, the source text of the name the interface translates; `typeToText()`, the enum
key, would rename every element); a port holds a name in the source language beside its displayed one, which the
three segment displays set from their untranslated text and which is the name itself for every other port; an IC's
pin takes a source name built as its displayed one is, from the source names of the ports it stands for; and the
generators name signals from source names, so the English output is unchanged. The file header's pin names stay as
they are, since changing them changes the format (plan 5's, §8). Test: one circuit, with each segment display and an
IC holding a 7-segment display, exported under two interface languages gives the same text from each exporter.
Golden: plan 1's generated-code goldens under the tagging translator become equal to the English output. Plan 3 moves
the source names into its port descriptors, and the displayed names follow the language there.

Pitfall from the branch: its first change named elements alone (`bea9b2e95`); the ports' source names came next
(`e187dad16`), and the IC's pins still took the sub-circuit port's translated name, so the code generated for an IC
followed the language it was loaded in, until `736d79a2e` carried the source name through to the pin.

### 6.3 The exporters and the simulation disagree on an Rx node that a wire also reaches

`master`'s simulation lets the wireless Tx override the wire (it repoints the Rx's predecessor;
`TestSimulation::testWirelessOverridesPhysicalWire` pins it), while both exporters resolve a wireless Rx only when its
input has no connection, so they export the wire's driver. Measured on the base of the earlier `temporal-engine`
branch, with the wireless source high and the wired one low: the simulation's LED 1, the SystemVerilog `assign
led5_1 = input_switch1_phys`, the sketch `aux_node_2 = input_switch1_phys_val`. Fix: both exporters resolve an Rx from
its Tx whether or not a wire also reaches it, as the simulation does (P2.D5). Test: an Rx reached both ways exports
its Tx's driver from each exporter. Under plan 6's rules the net has two drivers and reads Error, and plan 8 makes
both exporters refuse it.

### 6.4 The generators take a channel's Tx by the simulation's position order

The generators took a channel's Tx by the first Tx in their own order, which the simulation does not use, so a generated
file could name a different Tx than the simulation reads. They take the Tx by the simulation's position order now. This
is a repair of the first-Tx rule's own commit on this branch (review item SIM-CODEGEN-3), not a standalone fix. Commit
`fb69d2f0e`. Open until built and tested on the rebuilt branch.

### 6.5 An Rx inside an IC read the top level's transmitters

Both generators built the map of transmitters once, from the top-level elements, so an Rx inside an IC never found the
Tx beside it and read a constant, and one whose label matched a Tx outside was sent there. The simulation resolves
each IC's channels among its own elements. Both now build the map from the IC's own elements while they write it, and
put the enclosing one back after (P2.30a, on `master`). Shown by `testIcInternalWirelessIgnoresATxOutsideIt` in
`TestArduino` and `TestSystemVerilogExport`.

## 7. In code plans 10 to 12 rewrite

### 7.1 The wheel zoom does not keep the point under the cursor

In `GraphicsView::wheelEvent`, `zoomIn()` calls `scale()`, which goes through `setTransform()`: that applies
`AnchorUnderMouse` when the view is under the mouse, and otherwise pivots about the last centre. The defect is the
`centerOn()` after it, which puts the post-zoom point under the cursor at the viewport's centre instead of under the
cursor. Measured with the view not under the mouse: the scene point under the cursor moved
from (-192, -142) to (-307.2, -227.2), where the centre that keeps it is (32, 26); the scroll clamp at the scene rect
makes the error larger near the edges. Fix: centre the pre-zoom point back under the cursor at the new scale. Tests:
the point under the cursor stays under it; a wheel zoom from each viewport corner near the scene's edge keeps the view
inside the scene rect. Golden: the view golden's four wheel rows (two on the branch), no other. Keyboard zoom anchors on the
cursor when the cursor is over the view, and about the centre otherwise (`AnchorUnderMouse`, `GraphicsView.cpp`).

### 7.2 The hit test answers the bottom item

`Scene::portAt()`'s comment says topmost, but it walks Qt's `items()` in ascending stacking order and takes the port
drawn below; `itemAt()` does the same. With overlapping elements a press goes, through Qt, to the top one while the
scene's lookup answers the bottom one: a drag of the top element snapshots the bottom one and pushes no move command,
so the move cannot be undone (undo count 0). Fix: the hit test answers the topmost, an exact hit before a nearby one,
which the context menu and the morph's re-selection use too. Tests: a drag of the top one of two overlapping elements
is one undo step; where a point is within reach of two ports, the one drawn on top answers. Golden: the hit grid's
rows where items overlap.

### 7.3 MCP's image export cannot report an empty scene

Its "Scene is empty" error is unreachable: Qt's `itemsBoundingRect()` counts every item in the scene, the rubber band
among them, which is in the scene from the start, empty at the origin, and stays there between selections, hidden, with
its last rectangle. Fix: the export reads `Scene::circuitBoundingRect()`, the union of the elements' and the wires'
bounds with their children, which `master` has since `22c5a40a1d`. Test: a new, empty circuit, and the same after a
rubber band dragged over it, each get the error and no file.

### 7.4 What acts on a selection follows the hash seed

`QGraphicsScene::selectedItems()` returns its items from a `QSet`, so their order follows the per-process hash seed and
the items' addresses. Found by plan 1's snapping-path golden (P1.12): the same copy and paste gives the copies other
ids in another run, each copy in the same place. The same order reaches every caller that walks the selection: copy,
cut and duplicate (`ClipboardManager` serializes in it, so the paste's ids follow it), the clone drag, the delete and
its undo, distribute (its `std::sort` is unstable, so ties fall in it), `ICController`'s first selected IC and the
element editor's first element. Fix: the scene's selection accessors return the elements in id order, which P2.43
makes the stacking order too, and every caller in the application uses them, never Qt's; distribute sorts with
`std::stable_sort`. Test: in one process, about fifty selected elements copied and pasted, deleted and undone, and
distributed with ties, each compared with the order by id; shown to fail with the accessors' sort removed, since fifty
items in a set are out of id order in every run. Golden: plan 1's paste row then prints the copies' real ids instead
of "new" (P1.12).

### 7.5 One rule for where an element goes

`GraphicElement::itemChange()` snaps a position to half the grid (8) only while the element is in a scene, so whether a
position snaps depends on whether it is set before or after `addItem()`. Load, the MCP's `create_element` and a morph's
transfer set it before and keep it exact; a paste, `instantiate_ic` and a rotate's constructor set it after and snap.
An element off the grid exists: releases before 4.0 saved arbitrary positions (279.333, 311.5), and 4,271 of the 4,504
elements of the 73 IC components are off it, written by the MCP generators. Undo restores through `setPos()`, so an
off-grid element moved, rotated or flipped comes back snapped, not where it was: the undo does not restore. Fix: one
snapping helper; setting a position is always exact, so a load, a deserialization, an undo and a redo put an element
where it was; `SceneInteraction` owns the element drag, and every edit snaps explicitly where it decides a place: Qt's
drag, the nudge (`Scene.cpp:1250`), align and distribute (`:937`), the rotate's redo (`Commands.cpp:387`; its
constructor, `:341`, no longer moves an element), the flip (`:948`), the palette drop (`SceneDropHandler.cpp:85`), the
clone drop (`:117`), the add without a drag (`:165`), paste and duplicate (`ClipboardManager.cpp:323`), the split's
node (`:648`, its step of 16 named), and the MCP's `create_element` (`ElementHandler.cpp:122`), `move_element`
(`:273`) and `instantiate_ic` (`ICHandler.cpp:213`). The move, rotate and flip commands restore exactly; the morph's is
guarded by a test. The 72 generated components (the 73rd, `wireless_passthrough`, is hand-made) are regenerated on the
grid by their generators, each component's pins in the same order; the register files' read-mux rows, spaced flush by
the Mux's measured height, are spaced by a multiple of the snap step, or snapping pulls neighbouring rows into each
other. Tests: an off-grid file from an older release through move, rotate, flip and morph with undo and redo, each
restored exactly; `setPos()` does not snap. Goldens: plan 1's snapping-path rows (P1.12) of the undos from off-grid
starts, and of align, distribute, the rotate's redo and the MCP's `create_element`, which now snap where they did not;
the regenerated components' saved payloads and scene snapshots, and the 8-to-1 mux's preview. Snapping on load is plan
5's (§8), since it can reorder an IC's pins.

### 7.6 An undo puts a restored element on top

Elements stack in id order in all 27 loaded circuits; a load assigns ids in file order, which is the stacking order. An
element restored with its old id (a delete's or a cut's undo, a morph and its undo) is added last and so drawn on top
of every element, though its id places it below. Fix: one rule in `Scene::addItem()`'s branch for a preassigned id puts
the element back at its place in the stacking order, before the first element with a larger id. `stackBefore()` costs a
walk of the siblings (`qgraphicsitem.cpp:4675`), so the undo of a large delete on the 8,000-element circuit is measured
under callgrind, and restored in one batch if it grows quadratically. Measured: a first version, which probed each id
above the item and restacked below any item, added 37% to the undo of deleting all of `clocked_2000.panda`, growing
quadratically. So the rule is per kind (elements and wires each have their own z value, so each stacks among its own
kind only): the registry keeps each kind's ids in order beside its hash, so the item with the next larger id is found
in logarithmic time, and a restore adds its items in id order, elements before wires, so each is restacked only below
an item that stayed. A delete of everything then restacks nothing (0.3%); the worst case, every other element deleted,
costs `stackBefore()`'s walk for each restored item (28% on the 2,000-element circuit, 14% of the time on the
8,000-element one), and only Qt's private API reorders siblings in one pass. Tests: the undo of a delete, a cut and a
morph, each of the bottom of three overlapping elements, puts it back at the bottom; a delete of every third of a
thousand chained elements, with their wires, and its undo give the order before. Golden: plan 1's order after the
undo (P1.10).

### 7.7 The scene's bounds count the rubber band

Found with §7.3: every other reader of the scene's bounds read `itemsBoundingRect()` too. (`master`'s `22c5a40a1d` has
since fixed one of them, zoom-to-fit, itself.) The scene's cached bounds (the minimap's frame), the scene rect
`Workspace` sets after a load and a resize, and the image `CircuitExporter` renders all reached the origin, where the
band sits, empty, from the start, and grew to take in a band dragged far from the circuit. Measured on `master`: a
199×193 image became 3329×3329, the scene rect -256,-256 3584×3584, and, before `22c5a40a1d`, zoom-to-fit went from 3.81
to 0.134. Fix: each reads §7.3's circuit bounds, and the cache is named after what it holds. An empty circuit has no
bounds, and a null scene rect hands the rect back to Qt, which grows it over every item, the band among them: a load of
an empty circuit (from a file or a blob) and a resize of a scene with no view keep the rect they have. Tests: a rubber
band dragged far from a small circuit leaves the rendered image's size and the scene rect after a resize as they were,
each failing on `master`, and zoom-to-fit's scale; an empty circuit's loads and a viewless resize keep the scene rect,
each failing with its null check removed; a port's hover label, which the scene also holds, stays out of the circuit's
bounds. Golden: the view golden's last three wheel steps, which no longer reach the origin.

### 7.8 Attaching or detaching a wire refreshes every wire on the port

Found while measuring §7.6, and by profiling P2.38: half of the undo of deleting all of `clocked_2000.panda` is
`Port::updateConnections()` called from `Port::attachConnection()`, and 83% of destroying it the same call from
`Port::detachConnection()`. Each wire attached to or detached from the clock's output port refreshes every wire on it,
so a net of n wires costs n²/2 refreshes on a load, a delete's undo and a destruction, though attaching or detaching
moves neither the port nor the other wires. Fix: attach, detach and `setRequired()` re-derive the port's status only;
`updateConnections()` stays for a port that moved; the wire's setters build its own geometry. Tests: two hundred wires
on one output, each refreshed when its own ends are set and never by the others; the setters build the path. The 20 s
the first command after loading the 8,000-element circuit waits is Qt's BSP index rebuild, plan 12's (P12.13).

### 7.9 A clone drag's hot spot is held inside the ghost image before it becomes an int

A clone drag's hot spot is held inside the ghost image before it becomes an `int`. The hot-spot line predates the branch (`d858746ef`). Standalone commit `3483b903f`. Open until built and tested
on the rebuilt branch.

### 7.10 A zoom keeps the point it pivots on still

The wheel zoom of §7.1 pivots on the point under the cursor, and a zoom through `zoomToLevel` did not keep that point
still. The review's view unit found it (QC.4a in `refold-result.md`, gone). The fix is its own commit, `7a8558a69`, on
`zoomToLevel`. Its golden is the view behaviours (`Tests/Integration/GraphicsView/behaviours.txt`), listed in §9. Open
until built and tested on the rebuilt branch.

### 7.11 Resizing the scene keeps the view where it is

A resize of the scene did not keep the view where it was. The review's view unit found it (QC.4, the same record). The
fix is its own commit, `5cb430735`, which changes the scene's resize and the drop handling, with tests in `TestScene` and
`TestSceneDropHandler` and the view behaviours' golden (`Tests/Integration/GraphicsView/behaviours.txt`). Open until
built and tested on the rebuilt branch.

### 7.12 Each port converts its theme colours into a brush and a pen of its own

A port turned its theme colour into a `QBrush` and a `QPen` whenever its status changed, so every port held its own
pair: on one copy of `level9_cpu_16bit_risc`, 8.7 MB of the 85.4 MB the copy's items took (plan 1's memory probe). Fix:
the theme holds the brushes and pens, converted once per theme, and a port copies them, sharing their storage
(P2.131). `TestThemeManager` reads the theme's port values as colours.

### 7.13 A dropped payload that does not read leaks

`SceneDropHandler::addFromMimeData()` armed the guard that deletes the payload it owns only after reading the payload,
so a header or payload that did not read leaked it. Fix: the guard armed first. Test: a drop whose payload does not
read leaves nothing behind. Found by plan 2c reading its palette path (EB.12) and moved here, since `master` has it
(EB.20; P2.134).

### 7.14 A rotation's undo past a full turn, and a view past int's range

A rotation's undo turned the element back by the command's angle, which leaves -90 for 270 once the turn passed 360
degrees; the command now keeps each element's angle (P2.139, on `master`). A view that follows a point as the scene is
resized or zoomed, by the old branch's §7.10 and §7.11, converted the drift to an int, so a point past int's range
scrolled it the other way; the drift is bounded in floating point (P2.140). A pan had the same defect on `master`, and
takes the same bounded step (P2.148). Plans 10 to 12 keep all three.

### 7.15 A move, a rotation or a flip leaves the scene's cached bounds stale

The scene caches its circuit's bounds for the minimap and the scene rect. The three commands that only place elements
marked an autosave due and not the bounds stale, so after one of them, or its undo, the minimap framed the old place and
the scene rect did not reach the new one, until some other edit. They call `Scene::setPlacementChanged()` now, which
does both (P2.48a, on `master`). Shown by `TestScene::testCachedBoundsFollowPlacementCommands`.

### 7.16 A view grown past the scene rect loses its centre and cannot pan

Qt centres a scene rect smaller than the viewport and gives it no scroll range, so a view enlarged past the rect moved
off the point it showed and showed parts of the scene it could not pan to. `GraphicsView::resizeEvent()` grows the scene
over what the new viewport shows (`Scene::growSceneOver()`) before Qt lays the view out, and puts the old centre back,
unless the mouse is over the view, where Qt keeps the point under the cursor (P2.48b, on `master`). A fit makes room to
centre its target the same way. Shown by `TestGraphicsView::testViewGrownPastTheSceneKeepsItsCentre` and
`testZoomToFitCentresTheTarget`.

## 8. Not plan 2's

Each of these exists on `master`, and its fix is another plan's decision:

- **Undoing an IC's reload after its file changed restores nothing** (the undo reloads the file), **IC pin names are
  saved in the interface language**, and **an IC's pin names and its file header's are built by two rules**: each fix
  changes the format, so each is plan 5's.
- **An element loaded off the grid stays off it.** Snapping on load is plan 5's, together with the order of an IC's
  pins saved in the format: today the pins are ordered by their inner elements' positions, and snapping collapses two
  close rows into one, which can swap two pins (measured: 0 of the 85 off-grid files reorder, while a control that
  collapses every row reorders 82 of 82). §7.5 keeps every loaded position exact until then.
- **A clock above 500 Hz runs slow**, and **the tick engine contradicts itself on invalid inputs**: the new semantics',
  with plan 7's switch; plan 6 lists both among its differences from `master`.
- **Two drivers on one net**: under plan 6's rules they read Error, and plan 8's exporters refuse such a net; until
  then §6.3's exporters follow the Tx.

## 9. The fixes and the goldens each touches

| ID | Fix | Plan 1's rows it rests on | Goldens it changes |
|---|---|---|---|
| P2.1 | Fuzz seeds (§2.1) | the helpers only | none |
| P2.2 | Fuzz coverage (§2.2) | the helpers only | none |
| P2.3 | Dolphin's text export (§2.3) | the helpers only | none |
| P2.4 | The Python client's delays (§2.4) | the helpers only | none |
| P2.5 | A failed save on Qt 6.7.3 (§2.5) | the helpers only | none |
| P2.6 | The buzzer's teardown on Qt 6.7.3 (§2.6) | the helpers only | none |
| P2.7 | An MCP client closing the connection (§2.7) | the helpers only | none |
| P2.8 | `ItemWithId`'s comment (§2.8) | the helpers only | none |
| P2.45 | The client's models and the schema (§2.9) | the helpers only | none |
| P2.46 | An input's `get_output_value` (§2.10) | P1.15 | the eight input reads of MCP's responses |
| P2.47 | The client suite's dropped checks (§2.11) | the helpers only | none |
| P2.47a | The client suite's printed failures (§2.11) | the helpers only | none |
| P2.47b | The client suite's limitations (§2.11) | the helpers only | none |
| P2.52 | The schema's copy rules (§2.12) | the helpers only | none |
| P2.57 | A failed paste's open macro (§2.13) | the helpers only | none |
| P2.58 | No move walks every port (§2.14) | P1.5 | none (the wire-geometry golden keeps the wires following) |
| P2.59 | A paste's undo pinned linear (§2.14) | the helpers only | none |
| P2.90 | MCP's requests one per pass of the event loop (§2.14) | the helpers only | none |
| P2.60 | Commands deduplicating in linear time (§2.15) | the helpers only | none |
| P2.61 | Snapping past `int`'s range (§2.16) | the helpers only | none |
| P2.85 | A snap near the origin gives +0 (§2.16) | P2.61 | none |
| P2.62 | Rendering past `int`'s range (§2.17) | the helpers only | none |
| P2.66 | A port's wires in linear time (§2.18) | the helpers only | none |
| P2.69 | A trigger loaded as saved (§2.19) | the helpers only | none |
| P2.71 | An IC's preview past `int`'s range (§2.20) | P1.14 | none |
| P2.72 | No preview for a nested IC (§2.21) | P1.14 | none |
| P2.73 | An IC's load in linear time (§2.22) | the helpers only | none |
| P2.76 | An embedded IC that fails to load (§2.23) | the helpers only | none |
| P2.77 | A preview rendered when shown (§2.24) | P1.14 | none (the 74 preview goldens unchanged) |
| P2.79 | A variable for every gate in SystemVerilog (§2.25) | the helpers only | twelve new goldens, the flat exports' (`testSystemVerilogExportFlat`); the translated And's two exports (`and_gate.sv.txt`, `and_gate.tr.sv.txt`), its And through a variable; the 72 other exports and the six translated displays' unchanged |
| P2.92 | The label font a family the platform has, and pictures without text (§2.26) | the helpers only | none |
| P2.92a | The body goldens' masks of the memory pictures' text removed (§2.26) | P1.50b | the body goldens of the six memory types, unmasked |
| P2.93 | Tests expecting the warnings they provoke (§2.27) | the helpers only | none |
| P2.94 | Serialization tests reaching what they test (§2.28) | the helpers only | none |
| P2.95 | A load dropping a wire it cannot attach (§2.29) | the helpers only | none |
| P2.96 | The fuzz regressions reaching their defects (§2.30) | the helpers only | none |
| P2.103 | The appearance tile grid's undo macro, which could never open, removed (§2.31) | the helpers only | the strings golden: its 'Change appearance' line |
| P2.104 | An IC file's change report with the same bytes, and a file deleted and made again (§2.32) | the helpers only | none recorded |
| P2.105 | The combinational fill's undo keeps the columns it added (§2.33) | the helpers only | none |
| P2.106 | A registration over a name in use loses that name's blob on undo (§2.34) | the helpers only | none |
| P2.109 | A save on Windows while Qt's file watcher reads the target (§2.36) | the helpers only | none |
| P2.135 | Set Length and Auto Crop as undo steps (§2.45) | the helpers only | none |
| P2.39 | The MCP client's 64 KiB line limit (its ledger row) | the helpers only | none |
| P2.100 | The palette's search tab themes its memory labels (its ledger row) | the helpers only | none recorded |
| P2.101 | A message from `PANDACEPTION_WITH_CONTEXT()` reaches the catalogs (its ledger row) | the helpers only | the strings golden: thirty-seven pairs |
| P2.102 | The buzzer's old tone stops at once (its ledger row) | the helpers only | none recorded |
| P2.9 | SR and T defaults (§3.1) | P1.4, P1.6, P1.13 | port layout, one scene snapshot, any trace with S, R or T open |
| P2.10 | The loader's port counts (§3.2) | P1.8, P1.17 | the strings golden's three messages |
| P2.11 | The AudioBox's undo (§3.3) | P1.15 | one editor-writes row |
| P2.12 | The lowercase trigger (§3.4) | P1.15 | three editor-writes rows |
| P2.13 | No appearance where none is drawn (§3.5) | P1.15 | three types' property kinds, editor writes and MCP responses |
| P2.14 | Input operations undoable (§3.6) | P1.9 (the press path it wraps) | none expected |
| P2.15 | Themed memory pictures (§3.7) | P1.4 | none expected |
| P2.16 | A morph's undo (§3.8) | P1.10 | the order after a morph's undo, if it moves |
| P2.17 | The property editor (§3.9) | P1.15 | none expected (unchanged on the branch) |
| P2.83 | A slider's key steps of their own (§3.9) | P2.17 | none (the property writes golden unchanged) |
| P2.18 | Duplicate Tx labels (§3.10) | P1.15, P1.17 | the translatable-strings golden: the refusal's new status-bar message |
| P2.18a | The property editor checks a Tx label when its field is left (§3.10) | P2.18 | none |
| P2.87 | The duplicate-channel check without a walk (§3.10) | P2.18 | none |
| P2.88 | Shared channels reported where they arrive (§3.10) | P2.18 | the strings golden's two messages; MCP's `load_circuit` answer |
| P2.19 | MCP's property setter (§3.11) | P1.15, P1.17 | MCP's responses to refused requests; any new message |
| P2.20 | The lock's tooltip (§3.12) | P1.17 | one string |
| P2.21 | A display's small picture (§3.13) | P1.4 | as the reproduction shows |
| P2.22 | A flipped IC reopened (§3.14) | P1.6, P1.8 | as the reproduction shows |
| P2.23 | An empty Text's hint (§3.15) | the helpers only | none expected |
| P2.49 | The trigger placeholder's case (§3.16) | the helpers only | none expected |
| P2.50 | A picture that no longer loads (§3.17) | P1.10 | the strings golden's two picker strings |
| P2.133 | A stream error names its status (§3.24) | the helpers only | none |
| P2.24 | An IC's tooltip (§4.1) | the helpers only | none expected |
| P2.44 | Embed and extract on every selected IC (§4.2) | the helpers only | none expected |
| P2.132 | A rollback records the bytes it restored (§4.5) | the helpers only | none |
| P2.25 | The rebuild's edge (§5.1) | P1.13, P1.20 | plan 1's fast-path test and the two `TestCommands` tests of §5.1, reworked |
| P2.25a | A rebuild keeps the outputs (§5.1) | P2.25 | none expected |
| P2.82 | A paused rebuild's resume shifts the clocks (§5.1) | P2.25 | none expected |
| P2.26 | A connected input keeps its wire (§5.2) | P1.5 | none expected (unchanged on the branch) |
| P2.27 | The priority walk (§5.3) | P1.8, P1.13, P1.15, P1.16 | measured first |
| P2.28 | SystemVerilog truth tables (§6.1) | the helpers only | none (no golden holds one) |
| P2.29 | Untranslated names in exports (§6.2) | P1.16 | the tagged lines become English |
| P2.30 | An Rx reached both ways (§6.3) | the helpers only | none expected |
| P2.31 | The wheel zoom (§7.1) | P1.12 | the wheel rows |
| P2.32 | The hit test's topmost item (§7.2) | P1.9 | the overlapping rows of the hit grid |
| P2.33 | MCP's empty-scene error (§7.3) | the helpers only | none (no golden exports an empty circuit) |
| P2.41 | The selection in id order (§7.4) | P1.12 | the paste row's ids |
| P2.42 | One rule for where an element goes (§7.5) | P1.10, P1.12, P1.14 | the undo rows from off-grid starts; the components' positions, pins unchanged |
| P2.43 | A restored element's stacking place (§7.6) | P1.10 | the order after a delete's and a morph's undo |
| P2.48 | The scene's bounds without the rubber band (§7.7) | P1.12 | the view golden's last three wheel steps |
| P2.48a, P2.48b | The cached bounds after a move, a rotation or a flip (§7.15); a resized view's centre (§7.16) | P1.12 | none |
| P2.38, P2.51 | A wire attached or detached refreshes only itself (§7.8) | P1.5, P1.10 | none |
| P2.40 | Orienting a port leaves its wires to the port (its ledger row) | P1.5 | none (the wire-geometry golden unchanged) |
| P2.108 | `get_output_value`'s lossy boolean (§2.35) | P1.15 | every `get_output_value` read of MCP's responses loses `value` |
| P2.110 | The lock box's tristate (§3.18) | the helpers only | none |
| P2.111 | The editor's undo and redo refill its fields (§3.19) | the helpers only | none |
| P2.112 | A blob extraction reloads from the bytes written (§4.3) | the helpers only | none |
| P2.113 | A file an extraction writes is watched (§4.4) | the helpers only | none |
| P2.114 | A waveform's selected row highlights its owner (§2.37) | the helpers only | none |
| P2.115 | A key typed into a label editor or focused widget is text (§2.38) | the helpers only | none |
| P2.116 | The MCP stderr drain reads past the stream limit (§2.39) | the helpers only | none |
| P2.117 | A dial picture's marks and arrow stay in its bounds (§3.20) | the helpers only | none |
| P2.118 | Multi-selection placeholders and the truth table title follow a language change (§3.21) | the helpers only | none |
| P2.119 | `instantiate_ic` refuses a non-numeric x or y (§2.40) | the helpers only | none |
| P2.120 | An SVG export bounds a circuit spread past int's range (§2.41) | the helpers only | none |
| P2.121 | A clone drag's hot spot is held before it becomes an int (§7.9) | the helpers only | none |
| P2.122 | A morph shortcut selects by id (§3.22) | the helpers only | none |
| P2.123 | `set_input_value` is one undo step (§3.23) | the helpers only | none |
| P2.30a | An Rx inside an IC follows its IC's Tx (§6.5) | the helpers only | none |
| P2.124 | The generators take a channel's Tx by position (§6.4) | the helpers only | none |
| P2.125 | The fuzz regression banner names the fixtures (§2.42) | the helpers only | none |
| P2.126 | An unknown element type is refused by name (§2.43) | the helpers only | none |
| P2.127 | The fuzz regressions' header names its inputs (§2.44) | the helpers only | none |
| P2.128 | Successor lists linear in each source's wires (§5.4) | the helpers only | none |
| P2.129 | A zoom keeps the point it pivots on still (§7.10) | the helpers only | `behaviours.txt` (GraphicsView) |
| P2.130 | Resizing the scene keeps the view where it is (§7.11) | the helpers only | `behaviours.txt` (GraphicsView) |
| P2.131 | The theme's port brushes and pens converted once (§7.12) | the helpers only | none |
| P2.134 | A dropped payload that does not read is deleted (§7.13) | the helpers only | none |
| P2.137, P2.138 | The label editor and the truth table (§3.25) | the helpers only | none |
| P2.139, P2.140 | A rotation's undo, and a view past int's range (§7.14) | the helpers only | none |
| P2.141 to P2.146 | An IC keeps the circuit it names (§4.6) | the helpers only | none |
| P2.147 | `TestGraphicsView` offscreen in CTest (§7.1) | the helpers only | none |
| P2.148, P2.149 | A refused label's prefix (§3.25), a pan past int's range (§7.14), a save that wrote nothing (§3.26) | the helpers only | none |
| P2.150 | A save elsewhere takes the files the elements inside an IC use (§4.7) | the helpers only | none |
| P2.156 | The blocker tests free their scene (its ledger row) | the helpers only | none |
| P2.157 | The payload inflated with zlib (§2.46) | the helpers only | none |

"None expected" means the branch saw no golden change, or the fix touches nothing a golden prints; the fix's commit
says what changed.

## 10. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P2.D1. Every defect verified on `master` is plan 2's**, one small commit each, on all of plan 1's goldens,
  unless its fix is another plan's decision (§8); the plan that later rewrites the code keeps the fix. Basis: the
  user's rulings of 2026-10-21 (this rule, and the plans run one at a time, plan 2 starting once plan 1 has landed).
- **P2.D2. An open S, R or T reads Inactive**, as the code's comments say and as the Arduino export reads an open
  input. Basis: measured on the branch (each type ignored its inputs with one open); accepted by the user with the
  restart's write-up, 2026-10-21.
- **P2.D3. Mux, Demux and the truth table stop offering a custom appearance** rather than drawing one: a body sized by
  its ports cannot take a fixed picture. Loading still accepts one. Basis: tested on the branch; accepted with the
  write-up, 2026-10-21.
- **P2.D4. One rule against duplicate Tx labels, for every writer**: an edit that would give two Tx nodes one channel
  is refused wherever a label is set, saying why; duplicates from a file or a paste refuse no other edit and are
  reported where they arrive, naming each channel (P2.88). Plan 3's schema keeps the rule. Basis: a defect verified
  on `master`; the user's rulings of 2026-10-16 and of 2026-10-28 (the report of duplicates from a file or a paste,
  which the wording of P2.18 had dropped).
- **P2.D5. The exporters follow the Tx**, as the simulation does, until plan 6's rules make two drivers read Error and
  plan 8 makes the exporters refuse them. Basis: measured on the base of `temporal-engine`; accepted with the
  write-up, 2026-10-21.
- **P2.D6. MCP takes only what the editor offers**: a colour among the five the editor lists (White, Red, Green, Blue,
  Purple) and a trigger the editor's field accepts (one letter, digit or space, stored uppercased). The branch's MCP
  fix took any single key without modifiers, wider than the editor; one rule for both writers is the editor's, until
  plan 3's schema holds it. Basis: read on `master` (`Led::setColor()` keeps any string; the editor's validator).
- **P2.D7. The lock's tooltip says what a lock does**: neither a click nor the trigger key operates a locked element
  during simulation, and a locked clock stops; plan 7's switch adds only the sentence on what an unlocked clock shows.
  Basis: read on `master`; the user's ruling of 2026-10-21.
- **P2.D8. Exported names do not depend on the interface language**: elements by the factory's untranslated name,
  ports and an IC's pins by a source name each port holds beside its displayed one, which plan 3's descriptors then
  take over; English output unchanged. Names by position were rejected: they would rename every port in every
  generated file, and plan 3 would rename them again. Basis: tested on the branch (`bea9b2e95`, `e187dad16`,
  `736d79a2e`); the user's approval of 2026-10-21.
- **P2.D9. The two Qt 6.7.3 fixes are plan 2's**, though the Qt 6.8 floor that follows this plan drops 6.7: the save
  loses data on `master` today, which declares Qt 6.2, and each fix is right on every Qt (no commit after a failed
  write; a sink destroyed before its source device). Whether 6.8 shows either defect is recorded for the release notes
  (P2.34). Basis: the user's rulings of 2026-10-21 (every defect verified on `master` is plan 2's; the floor at 6.8,
  right after plan 2).
- **P2.D10. The fuzz harnesses run on the user's machine, in coverage-guided rounds, not in CI.** The fuzzer preset
  (libFuzzer with ASan and UBSan) and the `fuzzer-coverage` preset are built there. A round is a short run of one
  harness (minutes), growing its own corpus, then that corpus replayed through the coverage build and read with
  `llvm-cov`: the code the harness is meant to reach and does not is listed by file and function, the harness, its
  seeds or the dictionary are changed to reach it, and the next round runs; rounds stop when one adds no coverage of
  the harness's targets. A slice that adds or changes a harness (this plan's §2.1 and §2.2, plan 3's round trip, plan
  5's IC files, plan 7's lockstep fuzzer) is finished after its rounds, their coverage before and after recorded in
  its row; a long unattended run (`Tests/Fuzz/run-unattended.sh`) stays available for depth and gates nothing. A
  crash becomes a row of the plan whose code it reaches, its input kept under `Tests/Fuzz/regressions/`. CI's
  workflows keep ignoring `Tests/Fuzz/`. Basis: the user's rulings of 2026-10-21 ("i dont think its necessary/useful
  to run fuzzer in CI. i can run it overnight on my pc") and 2026-10-25 (rounds of a small run and its coverage,
  "instead of doing blind fuzzing runs").
- **P2.D11. Everything that acts on a selection acts in id order**, through the scene's accessors, never Qt's set
  order (§7.4). Basis: measured on `01-characterization` (the paste's ids differ between runs); the user's ruling of
  2026-10-22 ("for pasted ids we need to make that deterministic").
- **P2.D12. Setting a position is exact; an edit snaps where it decides a place** (§7.5). An undo then restores, and
  every edit snaps, wherever it sets the position. Snapping on load waits for plan 5's saved pin order: making only
  files of the current version snap was rejected, since a file from an older release is saved in the current version
  on its first save and would snap on the next load. Basis: read on `master` and measured (the off-grid elements, the
  pin orders); the user's rulings of 2026-10-22 ("it makes no sense to have part of elements operations be
  grid-snapped and part not"; the recommendation adopted).
- **P2.D13. A restored element goes back to its stacking place** (§7.6), by one rule where an element with a
  preassigned id is added. Basis: measured on `01-characterization` (P1.10's golden puts it on top); the user's
  adoption of the recommendation, 2026-10-22.

## 11. Risks

| Risk | Mitigation |
|---|---|
| A fix lands before the golden that shows it, so the golden pins the fixed behaviour and its diff is never seen | §9's order; each fix after the goldens it changes |
| A fix changes behaviour users or files rely on: an open S, R or T, port counts a file holds, latch outcomes | Each change named by its cause in the golden diff and the release notes; no release wrote the refused port counts; the walk measured first |
| A fix in code a later plan rewrites is lost in the rewrite | Each fix's test stays; the rewriting plan lists the fixes it keeps (§13) |
| A test of a fix cannot fail | Each shown to fail on `master` first; a later fix that makes an older test vacuous (§5.1) reworks it |
| The fuzz fixes cannot be checked without running the fuzzers, which are clang builds | Coverage-guided rounds on the user's machine before the slice is finished (P2.D10) |

## 12. Claims to check and open questions

- **The two Qt 6.7.3 defects on Qt 6.8.** Both were seen on 6.7.3 and neither on 6.9.3; 6.8 was not checked. The
  fixes hold on every version; whether the floor's 6.8 shows the defects (`master`'s CI runs these tests on 6.8.3, and
  on Debian's 6.8.2 on i386) is recorded, for the release notes (P2.34). Checked 2026-10-25 on a local 6.8.3: the
  failed commit does not show (6.8's `commit()` refuses, 6.8.2's too by its CI job), the buzzer's crash does, in every
  run, so the floor needs §2.6's fix. CI cannot show the crash: its runners have no audio device, so no sink is made.
- **What a snapshot restore does on `master` with a custom picture that no longer loads.** §3.8's morph undo restores
  through it, so its behaviour there is checked first, and the undo neither leaks nor crashes (P2.35). Checked
  2026-10-24 on an `InputSwitch`, through undo and redo: the restore loads the whole snapshot, so the element lists
  the missing file, then the picture's load draws the type's first default (read: whatever the slot) and throws out
  of the command's `undo()` or `redo()`, past its refresh of the runtime state. The undo stack's index does not move,
  so the element shows the restored state while the stack has not stepped: the next undo or redo applies the same
  command again, which then passes (a failed path is not loaded twice) and steps. In the application on Linux the
  throw reaches `Application::notify()`, which reports it; on macOS it cannot pass `QUndoStack`'s frames and ends the
  application (seen on CI through P2.16's test, P2.50). A restore whose picture is the one already drawn does not
  load it and does not throw. Plan 4's rule (P4.D2: the slot shows its default and the restore goes on), which also
  steps the stack, is brought into plan 2 by the user's choice, 2026-10-24, as §3.17 (P2.50).
- **The priority walk's fix against plan 1's traces** (§5.3): measured first; with traces changed, the user decides
  (P2.36).
- **A save elsewhere that meets another file of the same name** (P2.160): it keeps that file and says nothing, so the
  project opens with it. The user's: ask, as adding an IC file does, refuse, or keep.
- **When the fuzz harnesses run** (P2.37): settled by the user, on the user's machine in coverage-guided rounds, not
  in CI (P2.D10).
- **P2.D4's wording** (its row): settled by the user, 2026-10-28: a refusal is said where the label is set, and
  duplicates from a file or a paste are reported where they arrive (P2.88).
- **P2.59, a paste's undo** (its row): settled by the user, 2026-10-28: pinned by a growth test, the removal before
  Qt indexes measured where the application can reach it. Measured: linear in the GUI, quadratic in `--mcp` from a
  batch run in one pass (P2.90, fixed); the scene rect MCP never fits is plan 10's (P2.89, the user's ruling of
  2026-10-28).

## 13. What other plans take from plan 2

- **Plan 3** keeps §3's model fixes as it rebuilds the element types: the open-input defaults and the maximum port
  counts in each descriptor; the undoable AudioBox, trigger and input operations; no appearance where none is drawn;
  the morph's undo; the property command, moved onto the schema; the Tx rule and MCP's validation, held once in the
  schema; the lock's tooltip; the trigger placeholder's case; and the buzzer's teardown order (§2.6), whose audio
  service replaces the element subclasses that hold it; and, in the serialization it moves into the descriptors, a
  trigger loaded as the key sequence saved (§2.19), and a load that drops a wire whose ports the file does not hold
  (§2.29), which the descriptors' load keeps. Its editor fixes from the review of this branch are kept too (§3.18,
  §3.19, §3.21 to §3.23): the lock box's tristate, the editor's undo and redo refill, the placeholders' language, the
  morph's shortcut by id, and `set_input_value`'s one undo step; a refused label's prefix taken back and a left scene's
  truth table (§3.25); and a stream error that names its status (§3.24).
- **Plan 4** keeps §3's presentation fixes as it moves how an element looks out of the element: the themed pictures
  (§3.7); the display's bounds (§3.13) and the dial's (§3.20); the IC's turning centre (§3.14), in its footprint
  presenter; the Text's hint (§3.15); the label's font family and the pin letters kept upright as outlines (§2.26); and
  a custom picture that no longer loads showing its slot's default (§3.17, its P4.D2), a rule that also ends `master`'s
  undo that throws without stepping the stack (§12).
- **Plan 5** keeps the IC's tooltip and the embed and extract on every selected IC, fixes the three defects of §8 that
  change the format, and adds the saved pin order with snapping on load. In the loader, registry and preview it
  rewrites, it keeps §2's fixes there: an IC's preview scaled before it is rounded (§2.20), rendered only when shown
  (§2.21, §2.24), an IC's load taking its ports' keys from the record the load keeps (§2.22), and an embedded IC that
  fails to load leaving no undo macro open, and one from another folder keeping the ICs beside it (§2.23); the IC file
  watch's unchanged bytes and file made again (§2.32), which keep the reload's undo; and a registration over a name in
  use keeping that name's blob on undo (§2.34). Its embed and extract fixes from the review are kept as well: an
  extraction reloads from the bytes it wrote (§4.3), and the file it writes is watched (§4.4); a failed save leaves
  every IC and the registry on the old blob (§4.5); an IC keeps the circuit it names (§4.6); and it names the pictures
  and sounds used inside it (§4.7).
- **Plan 6** lists `master`'s Rx override, the slow clock and the tick engine's contradiction among its differences
  from `master`.
- **Plan 7** keeps the clocks across a rebuild and a connected input on its wire; its condensation replaces the walk. It keeps the successor lists linear in each source's wires (§5.4).
- **Plan 8** keeps the truth tables' regs, the untranslated names, the Tx resolution and a variable for every gate, the
  module linear in the circuit's depth (§2.25), then refuses two drivers. It keeps the generators' Tx taken by the
  simulation's position order (§6.4) and an IC's channels resolved among its own elements (§6.5). The files inside an IC
  (§4.7) come from plan 5's definition by then, since it deletes the elements they were collected from.
- **Plan 9** keeps the combinational fill's undo restoring both the columns it adds and the ones a shrink drops (§2.33),
  since BeWavedDolphin's temporal sweeps build on that fill, and Set Length and Auto Crop as undo steps (§2.45).
- **Plans 10 to 12** keep the wheel zoom, the topmost hit, the empty-scene error, the circuit's bounds, the selection in
  id order, the snapping rule with its exact undo, and the restored stacking place; and §2's fixes in the clipboard,
  commands, ports and rendering they rewrite: a paste that reads everything before its macro opens (§2.13), no move
  walking every port (§2.14), commands deduplicating in linear time (§2.15), snapping and rendering past `int`'s range
  computed in floating point (§2.16, §2.17), and a port's wires attached and detached in time linear in its fan-out
  (§2.18), each with its test, the timing tests' ratios included. They keep the clone drag's hot spot held inside the
  ghost image before it becomes an `int` (§7.9), the zoom's pivot and the scene's resize keeping the view (§7.10,
  §7.11), the bounds that follow a move, a rotation and a flip with their undo (§7.15), a resized view's centre and
  scroll range (§7.16), the theme's port brushes and pens converted once (§7.12), which plan 12's painters take from the
  theme they are handed, and a dropped payload that does not read deleted (§7.13), which plan 11's controller takes with
  the drops. Of §7.14, plan 10 keeps the exact angle a rotation's undo restores, and plan 12 the bounded drift and pan.
  Plan 10 keeps a save that wrote nothing reported (§3.26); plan 11, with `InlineLabelEditor`, a key typed into it being
  text (§2.38) and a press inside it leaving it open (§3.25).
- **The Qt 6.8 floor's plan** follows this plan.

## 14. The branch's fixes, as evidence

Each fix was made on `gpu-canvas` (or designed there); reading its commit shows the change and its test, while plan 2
writes its own on `master`. A hash is the branch's, kept read-only.

| Fix | Commits on the branch | Test on the branch |
|---|---|---|
| Fuzz seeds and their check | `12cfd0e6`, `167cb01ba`, `941d37a77` | each seeded harness's `LLVMFuzzerInitialize` |
| Fuzz coverage | `d2b0c4ae2` | the core harness's edge count |
| The failed save | `a3ae1cb15` | `TestFileUtils` |
| The buzzer's teardown | `84d63d6ff` | `TestBuzzer` on 6.7.3 |
| `ItemWithId`'s comment | `0f66402ef` | none |
| SR and T defaults | `b96dd56fd`, `14584176a` | `TestSequentialLogic::testSRFlipFlopWithOneOfSAndROpen`, `testTFlipFlopWithTOpen` |
| The loader's port counts | `f36ab391b` | `TestGraphicElementSerializer::testLoadRefusesPortCountsAboveTheTypeMaximum`, `testLoadRefusesDemuxInputsItsOutputsDoNotNeed` |
| The AudioBox's undo | `9287e8069` | `testAudioBoxChangeIsUndoable` |
| The lowercase trigger | `96ba1c28a` | `testLowercaseTriggerPushesOneCommand` |
| No appearance where none is drawn | `bca2a3a40` | `testBodiesDrawnInCodeOfferNoAppearance` |
| Input operations | `d7d6c4a33` | four tests in `TestInputElements` |
| Themed pictures | `1d29a4d21` | three tests in `TestSequentialLogic` |
| A morph's undo | `6d1c07a13`, `0848a90c3` | two tests in `TestCommands`; `TestInputElements::testSnapshotRestoresWithAPictureThatIsGone` |
| Duplicate Tx labels | `43b93d5e0` | `testDuplicateTxLabel` (9 rows) and the inline refusal in `TestScene`; two in `TestElementEditor` |
| The property editor | `aabb6d806`, `41facff6a`, `90a651f46`, `22e6f99ce` | eleven tests in `TestCommands`, eleven in `TestElementEditor` |
| MCP's property setter | `18dec210c`, `afa255b54` | `TestElementHandler`; the MCP responses golden |
| The display's small picture | `871390d61` | `TestDisplay7::testLitSegmentsPastACustomPictureStayInTheBounds` |
| An IC's tooltip | `a56ccae91` | `TestICUnit::testLoadedIcKeepsNoToolTipAfterRetranslate` |
| SystemVerilog truth tables | `4d7cec84e` | `TestSystemVerilogExport::testTruthTablesExportAsTheirOwnRegs` |
| Untranslated names | `bea9b2e95`, `e187dad16`, `736d79a2e` | the generators' unit tests under the tagging translator; `TestPort`'s and `TestGraphicElement`'s source-name tests; `TestIC`'s display pins under a translator |
| MCP's empty-scene error | `fc780d437` (with plan 10's bounds work) | `TestFileHandler::testHandleExportImageRejectsEmptyCircuit` |
| The wheel zoom | `675f7bbe5`, `2966a6c33` | `testWheelKeepsCursorPoint`, `testWheelNearSceneEdgeKeepsViewInsideSceneRect` |
| A connected input keeps its wire; the topmost port | `990fb896f` (inside plan 10's port layer) | `TestPort::testSettingTheDefaultLeavesAConnectedInputOnItsWire`; the pointer golden |
| An MCP client closing the connection | `5cdf5cebb` | a clean window asks on close; one marked disconnected does not |
| An Rx reached both ways | `32b37643a`, `f9dbff955` on `temporal-engine` | each exporter's Rx test |

The branch's editor, MCP and morph fixes sit on its parameter schema (plan 3's work), so on `master` they are written
on `master`'s own setters, not ported. The Text's hint was never fixed: it was read on `master` for the restart.
