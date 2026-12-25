# Fuzz rounds for the open FUZZ findings of branch 02

Tracks the coverage rounds run on `05-semantics` for FUZZ-1 to FUZZ-7 (`REVIEW_02_master_fixes.md`). Built with the `fuzzer` preset (clang 21, libFuzzer, ASan, UBSan) and replayed through the `fuzzer-coverage` preset. Rounds are 120 s each, run through `Tests/Fuzz/coverage-round.sh`, with the LSan suppressions from `Tests/lsan_suppressions.txt`.

Status: finished. FUZZ-1 to FUZZ-7 are closed: `02-master-fixes`, recreated on 2026-12-22, holds each fix in its harness's commit, and the harnesses ran their rounds again that day ("The recreated harnesses"). Rounds 1 and 2 below ran on the old `05-semantics` on 2026-12-17; round 2 was stopped once by the user because of load outside the VM and resumed afterwards.

## The recreated harnesses (2026-12-22)

Rounds of 30 to 600 s on `02-master-fixes`, the first of each harness with the harness as it was. No crash, leak, out-of-memory or sanitizer error. `App/` is the share of its lines the corpus reaches, first round to last; a line of the old rounds is not comparable, `App/` having changed.

| Harness | Rounds | `App/` | Its commit |
|---|---|---|---|
| `deserialize` | 3 to 7 | 19.17% to 20.29% | `1507f55347` |
| `structured` | 3 to 6 | 20.09% to 20.71% | `e5af6f6f4b` |
| `waveform` | 3, 4 | 2.89% to 2.98% | |
| `clipboard` | 3 to 9 | 9.58% to 20.60% | `f94e434c36` |
| `old_format` | 3, 4 | 16.70% to 16.98% | `8bcb4a90ef` |
| `ic_blob` | 3 to 6 | 10.54% to 14.78% | `40c3653c3` |
| `ic_file` | 3 to 5 | 14.89% to 20.99% | `15d31d414f` |
| `ic_registry` | 3 to 10 | 10.94% to 19.29% | `8efce6248e` |
| `codegen` | 3 to 6 | 23.32% to 27.39% | `e148c9cf6e` |
| `round_trip` | 3 to 10 | 19.29% to 23.03% | `0e8d0dde25` |
| `copy_panda` | 3 to 5 | 3.51% to 17.99% | `e4b52de683` |
| `undo` | 3 to 5 | 14.49% to 24.42% | `377e4f5884` |

- `round_trip`'s round 7 stopped at once on the harness's own check, then being written; rounds 8 to 10 ran clean.
- `ic_registry`'s round 8 stopped at 73 s, against the limit of 30, on the unchanged `level9_multi_cycle_cpu_8bit.panda` while the corpus was read, three harnesses running at once; `2528fc3e08`'s message does not say so. Rounds 9 and 10 read the same corpus within the limit. Timed alone on 2026-12-25 the input takes 5.5 to 6.7 s, so the load beside it was the cause (P2.155).

## Round 1 (all 12 harnesses, complete)

| Harness | Findings | Peak RSS (of 2,048 MB) |
|---|---|---|
| `deserialize` | none | 794 MB |
| `structured` | none | 602 MB |
| `waveform` | none | 647 MB |
| `clipboard` | none | 923 MB |
| `old_format` | none | 575 MB |
| `ic_blob` | none | 890 MB |
| `ic_file` | none | 875 MB |
| `ic_registry` | none | 882 MB |
| `codegen` | none | 905 MB |
| `round_trip` | none | 812 MB |
| `copy_panda` | none | 792 MB |
| `undo` | 1 timeout | 701 MB |

### `undo` timeout: slow replay, not teardown

- Input: `build-fuzzer/rounds/undo/round-1/timeout-a82ccd5f25171237d17aad22eed6fc2a0b260af5`.
- Reported as a timeout at 37 s, against the harness limit of 30 s. Alone, it took 19 s (and 55 s once while round 2 loaded the machine) and exited 0, with no sanitizer error.
- **Earlier claim withdrawn:** this section previously said the cost was a quadratic port teardown (`Port::drainConnections` → `revalidateStatus`). That was read from the code and never measured. Measured now, it is not the cost.
- Port teardown measured alone, optimized `relwithdebinfo` build, CPU time (a probe test, reverted):

  | wires | output port destroyed | input port destroyed |
  |---|---|---|
  | 2,000 | 3.4 ms | 3.1 ms |
  | 8,000 | 14.1 ms | 7.9 ms |
  | 32,000 | 58.1 ms | 37.9 ms |

  Four times the wires costs about four times the time, so the teardown is linear. The input-side numbers are noisy (load average about 6).
- Profile of the reproducer (`perf`, the sanitizer fuzz build, Debug): inclusive time sits in `UpdateCommand::redo` (35%) and `UpdateCommand::undo` (27%), which reload whole element copies on every replay through `CommandUtils::readCopies` and `readElements`, with `Serialization::readBoundedMetadata` (17%) and `QMap<QString, QVariant>::insert` under them. Port teardown is not in the top entries. The profile is under ASan at Debug and its call stacks are partly unattributed, so the percentages are approximate.
- The replay code is `App/Scene/Commands.cpp`. `CommandUtils::readCopies` was introduced by `777b2860a`, first contained on `02c-exception-boundaries`.
- Classification: a slow replay of large undo entries at the harness's 30 s limit under ASan. Not a crash, a leak or a hang. Not fixed. The choice of fix (a change to the replay on 02c with a restack of 02c–05, or the limit) is open.

## Round 2 (complete)

All twelve harnesses ran. The five that were running at the stop (`ic_registry`, `round_trip`, `ic_file`, `undo`, `clipboard`) were rerun from scratch after their partial round-2 directories were removed. `copy_panda` had completed before the stop and was kept.

| Harness | Findings | Notes |
|---|---|---|
| `deserialize` | 1 timeout | `timeout-1f4fedf1df25e188933407332e430bc481dcf241`, at 35 s. Stack in `QGraphicsItem::pos()`. |
| `ic_blob` | 1 timeout | `timeout-5b39c86dc40a2451ebca3902c01ffb99642bc426`, at 34 s. Stack in `QArrayDataPointer<Connection*>` access. |
| `codegen` | 1 timeout | `timeout-1f4fedf1df25e188933407332e430bc481dcf241`, at 33 s. Stack in `QHash<Port*, QString>` lookup. |
| `structured`, `waveform`, `old_format` | none | |
| `clipboard` | none | |
| `ic_file` | none | |
| `ic_registry` | none | |
| `round_trip` | none | |
| `copy_panda` | none | |
| `undo` | none | The round-1 timeout is timed below. |

### Round-2 timeouts, timed alone

Each reproducer was run alone, one at a time, after the stop. All four exit 0 with no sanitizer error, so they are slow inputs, not hangs.

| Reproducer | Alone | Limit |
|---|---|---|
| `undo` (round 1) | 19 s | 30 s |
| `deserialize` (round 2) | 31 s | 30 s |
| `ic_blob` (round 2) | 34 s | 30 s |
| `codegen` (round 2) | 41 s | 30 s |

- The `undo` run took 55 s the first time, while round 2 was loading the machine, so these times depend on load. Only the `deserialize`, `ic_blob` and `codegen` inputs stay over the limit on a quiet run.
- Classification: slow inputs at the harness's 30 s limit under ASan. Not a memory-safety bug and not a hang. The open question was whether the limit should change ("Decisions", below).

## Change since round 2: two-phase restore

- **What changed.** `CommandUtils::restoreElements` (`App/Scene/Commands.cpp`) reads every element's record from the snapshot, checks it, and only then applies the records to the live elements. Applying cannot fail, so a snapshot that does not read changes nothing. It covers keyed-QMap snapshots (format 4.1 and later) without an IC.
- **Still on the copy path.** An IC snapshot, or a snapshot in an older format, is read into throwaway copies first (`readCopies`, then `readElements`), as before. `UpdateBlobCommand::loadData` also still calls `readCopies` directly; this change does not touch it.
- **What it means for the replay cost.** The copy pass (about 36% of the `undo` reproducer's time, see Round 1) is skipped only when the snapshot is an IC-free QMap snapshot. Whether the reproducer's snapshot qualifies was not checked, and the time has not been measured since the change.
- **Parameters.** A parameter block is read in the read phase, and a bad stream status after it throws there, so a truncated block cannot change an element. `Serialization::readBoundedMetadata` stops silently on a bad status inside its loop, which is why the status check follows it.
- **Verification.** Full suite on the `05-semantics` tip `5da160b4b`: 243 of 243 pass. The new test `testUndoWithAParameterBlockThatDoesNotReadChangesNothing` is in `TestCommands`. Its break-once checks (the status check disabled; a parameter applied during the read) failed the test in the option A validation, before the restack; they have not been re-run on the restacked tree.

## Other observations

- `llvm-cov` prints "N functions have mismatched data" on the `report` and `export` runs in `coverage-round.sh`, not on `llvm-profdata merge`, which is silent. In the `codegen` replay (7 functions reported) the coverage mapping lacks 11 profile records. They are `Scene::tr`, `GraphicsView::tr`, `MinimapWidget::tr`, `ArduinoCodeGen::tr`, `qt_getEnumName`, an `operator|` for `ElementChange`, and `zero`, `three`, `four`, `five`.
- The cause is not established. `zero`, `three`, `four` and `five` are the logging categories of `App/Core/Common.cpp` (`Q_LOGGING_CATEGORY`), external functions defined once, and the `tr()` functions are weak ones, so copies per translation unit do not explain them (corrected 2026-12-25). P2.55's note gives copies with no counters (hash 0) as the cause of the same warning, so that the counts stand. The 7 reported functions are not matched to the 11 records.
- Effect: the per-file and per-function numbers leave those functions out. The fuzz findings do not depend on them. Not fixed; the fix would be a change to the coverage flags or the profile naming, not to the harnesses.
- The LSan leaks in `structured` and `codegen` came from fontconfig and expat, and are covered by `Tests/lsan_suppressions.txt`. They appeared only before the suppressions were applied.

## Decisions

1. **Replay cost in `undo`: closed.** Its reproducer is `combinational_1000.panda`, 1,000 elements and no IC. The two-phase restore (above; on `02c-exception-boundaries`) reads such a snapshot once, and `fuzz_undo` now only loads a circuit of more than 250 elements. What is left is that a snapshot holding an IC, or in an older format, is read twice, into copies first (`CommandUtils::restoreElements()`), `UpdateBlobCommand`'s included: an IC builds its circuit as it reads, so it cannot be checked whole beforehand. Plan 5 changes that, the reference becoming a parameter (P5.11) and a snapshot holding each file once (P5.21).
2. **Harness limit: closed.** It stays at 30 s: `clipboard`, `ic_file`, `round_trip` and `undo` only load a circuit of more than 250 elements, `ic_registry` one of more than 16, and the slowest input of the last rounds took 17 s, but for P2.155's, which ran beside two other harnesses.
3. **`llvm-cov`'s mismatched functions: left.** They change no finding, and the cause is not established.
