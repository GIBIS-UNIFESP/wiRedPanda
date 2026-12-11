# CI failures after the 2026-12-10 restack push

The runs of 2026-12-11 (UTC) on the nine pushed tips, each failure traced to its cause. Logs were read with
`gh run view --job <id> --log-failed` and `gh api repos/GIBIS-UNIFESP/wiRedPanda/actions/jobs/<id>/logs`.

| Branch | Tip | Build | Sanitizers | Lint | API docs | Exception inventory |
|---|---|---|---|---|---|---|
| 00-plans | `eda363c41` | no run (the paths filter skips a docs-only push) | no run | no run | no run | no run |
| 01-characterization | `d4ccbd067` | failure (1) | success | success | success | no run |
| 02-master-fixes | `0e5188c8b` | success | success | success | success | no run |
| 02a-qt-floor | `5146ad3f7` | failure (2) | success | success | success | no run |
| 02b-qt-ceiling | `9bcc3310f` | success | success | success | success | no run |
| 02c-exception-boundaries | `c740be374` | success | success | success | success | success |
| 03-element-types | `590ac9737` | success | success | success | success | success |
| 04-ics-and-format | `0dc09d998` | failure (3) | success | success | success | success |
| 05-semantics | `42dae3660` | failure (4, 5, 6) | success | failure (7) | failure (8) | success |

## 1. 01: `TestUpdateChecker::testOnReplyFinishedNetworkErrorSkipsEverything` on both macOS jobs

Run 48681142273, jobs `macos-15 Qt6.8.3` and `macos-26 Qt6.9.3`: `'errorSpy.wait(10000)' returned FALSE`.

**Cause:** the test asks `http://127.0.0.1:1/` for a refused connection. On macOS 15.8.2, a refused non-blocking
`connect()` returns EISCONN to the second `connect()` Qt makes to finish it, so Qt treats the connection as made and the
request waits for a reply that never comes. Plan 2's `71c3616e2` fixed it with a local server that answers HTTP 500, but
the fix sits above plan 1. So plan 1's branch fails on macOS on every push: it also failed at `96aa07751` and
`6457e502f`. This is not caused by the restack.

**The application is not at fault.** Its requests carry transfer timeouts (`UpdateChecker.cpp:117`, 10 s;
`UpdateController.cpp:139`, 60 s), so such a request fails after the timeout instead of hanging. The tests' waits are no
longer than those timeouts: 10 s against 10 s, and `waitFor`'s 5 s default against 60 s. So the test gives up first,
and only the test is wrong.

**Fix:** one commit for the defect wherever it occurs, at the bottom of plan 1, the first code branch on master's line.
Every port-1 test gets the local-server technique: this test, and `TestUpdateController`'s (6), the only other use
(`git grep '127.0.0.1:1/'`). `71c3616e2` is folded into it, so plan 1 and every branch above it pass on macOS.

## 2. 02a: the ccache step on `windows-11-arm Qt6.9.3`

Run 48681143060: `unzip: command not found`, then `Restoring cache failed ... sh.exe failed with exit code 127`.

**Cause:** a runner image change. `hendrikmuhs/ccache-action` installs ccache by running `unzip` in Git's `sh.exe`. The
`windows-11-vs2026-arm64` image `20261207.238.1` (this job) has no `unzip` there. Image `20261127.230.1`, which ran the
windows-11-arm jobs of 02b, 02c, 03, 04 and 05 in the same push, has it. As the new image rolls out, every
windows-11-arm job will fail at this step, on every branch.

**Upstream:** no fix. The latest release, v1.2.27 (2026-12-04), still runs `unzip` (`src/restore.ts:78`), so upgrading
the action does not help.

**Fix:** install ccache on Windows ourselves, before the action. Download the pinned release zip, check its SHA-256, and
extract it with PowerShell's `Expand-Archive`. The action's `install: detect` then finds ccache on `PATH` and skips its
own download. This goes at the bottom of the stack with fix 1, in `build.yml` and in both `codeql.yml` uses of the
action, so every branch passes.

## 3. 04: `TestICRegistry::testOutputWireCutAndRestoredByUndo` on `windows-2025-vs2026 Qt6.12.0`

Run 48681145040, job 149632007501: `Caught unhandled exception` (0xe06d7363, an MSVC C++ exception) thrown out of the
test body. The process then crashed, so the rest of `TestICRegistry` did not run.

**What is established:**
- The tree is unchanged: `git diff c162d8ffa 0dc09d998` (the old and new 04 tips) is empty for `App/`, `Tests/`,
  `MCP/` and the CMake files.
- The same tree passed this job on 2026-11-03 (run 41676795106).
- The pre-restack 05 tip `890c236af` has the same IC code: no diff in `App/Scene`, `App/Element/IC.cpp` or `App/IO`. It
  failed this job with two other `TestICRegistry` slots: `testNestedFileChangeReachesTheOuterInstance` and
  `testUndoOfANestedFilesReloadRestoresIt`, both "Compared values are not the same".
- So `TestICRegistry` on Windows x64 is nondeterministic on identical code: one pass and two different failures.
  Linux, macOS and Windows arm pass it.
- The test's file reports go through `ICRegistry::onFileChanged`, whose body `Application::guardedSlot` wraps, so they
  cannot throw out. The throw comes from the test's other calls:
  - `addFileIC` (`IC::loadFile`);
  - `builder.connect`;
  - `WorkSpace::save` (inside `saveSwitchesToLeds`);
  - `QUndoStack::undo` (`UpdateBlobCommand::undo`). Its try covers only `loadData`; `elements()` and
    `reconnectConnections()` run outside it.

**Cause:** not yet established. A Windows-only, timing- or filesystem-dependent difference is the open lead: the watcher
or a file's modification time. Reading the code cannot settle it.

**What would settle it:** run `TestICRegistry` alone on the Windows x64 runner, repeated, with `QT_LOGGING_RULES` turning
on the registry's and the commands' debug categories. On a throw, print the exception's `what()`; `Application`'s
handler can format it. This needs a CI run (a `workflow_dispatch` job or a temporary branch).

**A defect either way:** `UpdateBlobCommand::undo()` and `redo()` run `elements()` and `reconnectConnections()` outside
their `try`. So a throw from either one escapes `QUndoStack::undo()`. A command must not throw out of `undo()` or `redo()`
(plan 2c's rule; its review found the same in `RegisterBlobCommand::redo()`). That gets fixed whatever the root cause
turns out to be.

## 4. 05: `Tests/Common/ReferenceSimulator.cpp` fails the strict builds (every Linux and Windows build job)

Run 48681155332. The file has been in the tree since `b6ccdde61` (2026-11-11), but CI had not run on 05-semantics since
2026-11-03, so this push was its first CI build. Each error, the commit that wrote the line, and the jobs that reject it:

| Line | Commit | Error | Jobs |
|---|---|---|---|
| 284 `QVector<bool> visited(count, false);` | `b6ccdde61` | `-Werror=stringop-overflow` in `QPodArrayOps::copyAppend` (GCC 13 -O3) | ubuntu 6.12, 6.8.3, arm, mega unity, no unity/PCH, i386 |
| 308 `QVector<int> component(count, -1);` | `b6ccdde61` | the same | ubuntu 6.8.3 |
| 1239 `runInstantAt(*next, ...)` | `ebb2393f5` | `-Werror=maybe-uninitialized` on `next` (GCC cannot tell that `seedsDue()` returns the same value both times it is called) | ubuntu 6.12, 6.8.3, mega unity, no unity/PCH |
| 712/716 `values.first()` in `agreed()` | `b6ccdde61` | `-Werror=null-dereference` (an empty vector, inlined via `sampleMemory` and `settleLoop`) | debian i386 |
| 973 `reached(1 << count)` | `b88ac7259` | MSVC C4334 (a 32-bit shift widened to 64 bits) | windows x64 6.12, 6.8.3, windows arm |

The first and the i386 rows are pitfalls CLAUDE.md already names ("`QVector<int>(count, -1)` when `count` may be
negative: use `std::max(0, count)`"; "A changed source's `-O3` compile is checked with `g++-13` too").

**Fixes:**
- 284, 308: drop the narrowing. `count` is `static_cast<int>(nodes.size())`, which is never negative; GCC 13 just
  can't see that through the cast. So `zeroDelayLoops` should keep sizes and indices as `qsizetype`. `std::max(0, count)`
  only quiets the compiler while keeping the cast. CI's GCC 13 jobs confirm whether the `qsizetype` form clears the
  warning (PLAN_rules, "Checked before it lands": the strict builds are CI's).
- 973: the subset count is a size, so `const qsizetype subsets = qsizetype{1} << count;`, with the mask loop and
  `reached` indexed in the same type.
- 1239: dereference `next` only where it is known to hold a value. Read `seedsDue()` once per pass, then branch three
  ways: seeds, else `if (next)` the instant at `*next`, else stop. The budget check runs only when something is due.
- 716: no spec question. `agreed()` is called only on the ends of every order (`sampleMemory`, line 1984) and the final
  points of every order (`settleLoop`, line 2192), and both hold at least one point by construction. `agreed()` states
  that as an invariant: an empty input is a broken invariant, reported as one (`qFatal`, which does not return, so no
  path reaches `first()` on an empty vector), not a value it chooses.

Each fix goes in the commit that wrote the line.

**Consequence:** no Linux or Windows job built the tests, so plan 5's C++ suite has run in CI only on macOS (both macOS
jobs passed `Test`). Failures 5 and 6 below are what macOS shows. Linux and Windows may show more once 4 is fixed.

## 5. 05: MCP `test_sequential_sr_latch_validation` on both macOS jobs

`Transition 0: Initial state - Enable low (no change)`: `output1 expected True, got False`.

**Cause:** an intended semantic change, with this one test not updated.
- `cf0938d5a` (F5) makes a combinational output start Unknown (spec §2.4, P5.D5), so a gate-built loop that nothing
  drives stays Unknown.
- `SR_LATCH_CIRCUIT` (`MCP/Client/tests/mcp_test_fixtures.py:182`) is two cross-coupled NORs.
- The test's first row expects `Q=0, Q̄=1` and says so itself: "Assume initial state Q=0, ~Q=1".
- At power-on with S=R=0 and EN=0, the latch is now Unknown, and the MCP read gives False for Q̄.
- `cf0938d5a` regenerated the C++ goldens for this circuit family (`level1_sr_latch.txt` among them) but touched nothing
  under `MCP/`. No commit in `04..05` touches `MCP/`.

**The underlying defect is wider than this test.** `get_output_value` returns `status` (`low`, `high`, `unknown`,
`error`; `MCP/Server/Handlers/ElementHandler.cpp:704-712`) beside a boolean `value`. The response schema calls `value`
a "lossy convenience: true only for logic high, so unknown and error are indistinguishable from low. Prefer `status`"
(`MCP/schema-mcp.json`, `get_output_value_response`). Yet every output check in the MCP client reads `value`:
- `mcp_circuit_builder.py:192`, the truth-table and state-table helper;
- `mcp_validation.py:140`;
- `test_circuit_topology.py:457`.

So every client check that expects a low passes when the output is Unknown or Error. These checks cannot tell a circuit
that settles low from one that never settles. The defect is on master's line.

**Fix:**
- In plan 2, as a master fix: the three readers compare `status`. The client's expected tables are written as four
  states (`low`/`high`/`unknown`, with a boolean table mapping only to `low`/`high`). Each changed reader is broken once
  by an expectation that must fail.
- In `cf0938d5a`, the commit that changed the power-on rule: this test's first row expects `unknown` on both outputs.

On macOS this was the only MCP test to fail. With the readers on `status`, any other check that passed only because
Unknown read as low will fail too, and is then fixed where its cause lies.

## 6. 05: `TestUpdateController::testDownloadUpdateNetworkErrorShowsWarning` on `macos-15 Qt6.8.3`

This is in the "Test (GUI, offscreen, trial)" step, which has `continue-on-error: true`, so it did not fail the job:
"the \"Download Failed\" dialog must have appeared".

**Cause:** the same as 1. The test (`Tests/Unit/Ui/TestUpdateController.cpp:251`, from master) still uses
`http://127.0.0.1:1/`. `71c3616e2` fixed only its sibling in `TestUpdateChecker`, so on macOS 15.8.2 with Qt 6.8 the
download waits and never fails.

**Fix:** part of fix 1: one commit for both port-1 tests, at the bottom of plan 1.

## 7. 05: Lint, ruff E501

`Tests/Integration/IC/Generators/create_level5_up_down_counter_4bit.py:235:121`, 121 characters over a 120 limit:
`and_id = await self.create_element("And", reset_and_x, 100.0 + (i * VERTICAL_STAGE_SPACING), f"reset_and{i}")`.

**Cause:** `779db7659` (the counters' synchronous reset); the repository's ruff check was not run before it was pushed.

**Fix:** wrap the call, in `779db7659`.

## 8. 05: API docs, doxygen

`App/Simulation/KernelLogic.cpp:166: error: The following parameters of KernelLogicDetail::runMemory(...) are not
documented: parameter 'element', parameter 'step'`.

**Cause:** `runMemory`'s comment documents `inputCount`, `history` and `sampling` with `\param` but names `step` only
with `\a`, and `element` not at all. Doxygen fails on an incomplete parameter list. The comment's lines come from
`506c9cda7` (kernels read both ways) and `9f168bd01` (latches, which added `sampling`).

**Fix:** `\param element` and `\param step`, in the commit that introduced the incomplete list.

## Third pass: what the fixes above still left narrow

- **The GUI suite off Linux cannot fail a build.** Failure 6 surfaced only by reading a step that passed:
  `Test (GUI, offscreen, trial)` has `continue-on-error: true`. It is marked as a trial "while it builds a track record
  (promote to blocking once proven stable)", and has been non-blocking since `f2e68190c` (2026-07-16) and `38a1c6e66`
  (2026-08-29), with no row tracking the promotion. A check that cannot fail is not a check.
  **Fix:**
  1. Collect the trial step's record from the logs of recent runs (the API reports the step as passed either way).
  2. Trace every failure in it to a cause and fix it, as for failure 6.
  3. Make the step blocking at the bottom of the stack with the other CI fixes. Any cause left unfixed gets a row,
     and stays out of the step rather than keeping the whole step non-blocking.
- **Failure 3 needs more than moving the steps inside the `try`.** That stops a throw escaping `QUndoStack`, but plan 4's
  review found the restore path itself wrong (`.claude/REVIEW_04_ics_and_format.md`): only `UpdateBlobCommand` restores
  the captured definition (the other restores reload from disk), and a nested file's cache is never refreshed.
  **Fix:** both together on plan 4: a reload's undo and redo restore only what they captured and have no failure path
  outside their rollback, plus the root cause from the Windows diagnostic run.
- **The MCP `value` field.** The server keeps a boolean that reads low for Unknown and Error, which the readers in
  failure 5 used. The four-state model says it is wrong data, not a convenience: the proper field is `status` alone, or
  `value` null for a non-level. But MCP has shipped since 5.0.0, so changing the field breaks outside clients. That
  makes it the user's decision, not a matter of churn.

## Outcomes (2026-12-11)

Every fix landed where the failure was made, the later branches rebased onto it; nothing is pushed yet.

| Failure | Fix | Commits | Checked |
|---|---|---|---|
| 1, 6 | Both port-1 requests answered by a local server's HTTP 500 at the bottom of plan 1; the controller test asserts the "Download Failed" box | `7e8dce5e8` (P1.43) | 13 of 13 and 16 of 16; with the server answering 200 the controller test fails on "Download Complete" |
| 2 | ccache 4.13.6 installed on Windows before its action, each zip checked by its SHA-256, in `build.yml` and `deploy.yml` | `c2123719a` (P1.44) | CI only. This report was wrong that `codeql.yml` needs it: CodeQL runs on Ubuntu alone |
| GUI step | `Test (GUI, offscreen)` blocking, its logs uploaded on failure | `6242228c4` (P1.45) | The record: 619 macOS and Windows jobs of 135 Build runs, 2026-11-01 to 2026-12-11, 485 passed; all 134 failures were failure 6's test, with no timeout or crash |
| 3 | See below | `5c24d5847`, `cddb3fb69`, `60122207f` (P4.16 to P4.18) | TestICRegistry 70 of 70, TestCommands 107 of 107, on plan 4 and at plan 5's tip |
| 4 | `zeroDelayLoops` counts in `qsizetype` and keeps its visited flags in a `QBitArray`; `agreed()` stops on an empty list; the subset shift in `qsizetype`; `settle()` reads `seedsDue()` once and `next` only where it holds a value | `9300297fa`, `91be73740`, `38805e00c` | The relwithdebinfo build fails without the fix and passes with it. The `qsizetype` count alone, which this report proposed, still failed: the `bool` vector's fill is what GCC flags. GCC 13 at `-O3`, i386 and MSVC are CI's |
| 5 | The SR latch reads Unknown before its first set; the client reads the status alone (P2.108) | `8fbc6a35a`, `cbb256784` | The MCP client suite 109 of 109 |
| 7 | The generator's long line wrapped | `ca7d0a0ad` | ruff |
| 8 | `\param element` and `\param step` | `9c62af501`, `a913ee585` | doxygen 1.16.1 as the docs job runs it; it fails with `\param step` removed |

**Failure 3, what the diagnostic runs found.** Two runs on `diag/icregistry-windows` (48696873661, then 48708526664
with and without a Defender exclusion, and a probe naming what holds a file whose save fails):

- Most failures were the nested-file cache, a defect plan 4's review had found. A save is reported more than once on
  Windows, and the test's two scenes reload in either order. The second report found the cache's pre-change bytes and
  reloaded again, so the test's one undo undid an empty second step. In the second run that accounted for 76 of the
  80 failures under load (`testNestedFileChangeReachesTheOuterInstance` 40, `testUndoOfANestedFilesReloadRestoresIt`
  36). Fixed by P4.16, with three probes that report the change directly.
- The restore path the review found wrong (RELOAD-1) and the copy's hash (RELOAD-4) are fixed with it, by P4.17 and
  P4.18.
- "A defect either way" above does not hold: `elements()` and `reconnectConnections()` have no throw site, nor do the
  calls they make. The throw out of `testOutputWireCutAndRestoredByUndo` was the test's own save failing.
- **Open: the save's "Access is denied".** `QSaveFile`'s replace of a file just written fails now and then (26 of 80
  runs under load in the first run, 2 in the second). Defender is not the holder: real-time protection is off on the
  runners. When the save failed, Restart Manager listed no process holding the file, and the same replace succeeded at
  its first retry, 11 and 35 ms later. Who holds it for those milliseconds is not established.
- **The holder, named (run 48716354432, Process Monitor on the runner).** Under the capture every run failed: 40 of 40
  alone, 160 of 160 under load, each with the save's "Access is denied". All 200 failed replaces
  (`SetRenameInformationFile` on the temporary file) overlapped a handle on the target held by another thread of the
  same process. That thread's stack is all in `Qt6Core.dll` from the thread's start: Qt's file watcher, which opens
  every watched file in a directory, for its attributes alone and sharing deletion, whenever the directory changes.
  The save's own temporary file makes it change. Restart Manager does list a holder: its self-check found this process
  holding a probe file. A watcher's open lasts microseconds, so no holder is left to list by the time it looks. Qt 6.12
  and its development branch replace with `MoveFileEx()`, which Windows refuses while any handle is open on the
  target. The cause is in our process, so there is no retry. Fixed where the save helper was made, plan 2's P2.109
  (`c15a6e7f1`): `FileUtils::commitWhenWritten()` renames the written file onto the target with POSIX semantics,
  which replace a target held with delete sharing. The later branches are rebased onto it. Checked on Linux, and on
  Windows by run 48864376355 on the diagnostic branch (`5534e6e1a`): TestFileUtils 13 of 13 with two skipped; the
  test that the watcher holds fails with "Access is denied" with the POSIX rename removed, the control; TestICRegistry
  0 of 40 runs alone and 0 of 160 under the capture (before the fix, 2 of 40 and 12 of 40 alone, 27 of 80 and 28 of
  80 under load). P2.109 is done (`56780e4ae`).
- **The Windows runs of that fix (48857127838, 48859460551).** The rename succeeded, but the target could not be opened
  afterwards: Qt's temporary file engine keeps its handle, opened without sharing, through `close()`, and releases it
  only in `renameOverwrite()`, which the fix replaces. Closing the descriptor by hand fixed the open, but Qt's
  temporary engine destructor closes the same descriptor again, and the release CRT ends the process on that: every
  capture run stopped in `WorkSpace::save`. The fix now closes nothing itself; the handle is released when the
  `QSaveFile` is destroyed, so the callers end its scope before reading the target (`ICRegistry::extractToFile`, whose
  save was loaded right after, and the two tests that read back).
