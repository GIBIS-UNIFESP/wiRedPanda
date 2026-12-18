# Fuzz rounds for the open FUZZ findings of branch 02

Tracks the coverage rounds run on `05-semantics` for FUZZ-1 to FUZZ-7 (`REVIEW_02_master_fixes.md`). Built with the `fuzzer` preset (clang 21, libFuzzer, ASan, UBSan) and replayed through the `fuzzer-coverage` preset. Rounds are 120 s each, run through `Tests/Fuzz/coverage-round.sh`, with the LSan suppressions from `Tests/lsan_suppressions.txt`.

Status: postponed by the user (2026-12-17); FUZZ-1 to FUZZ-7 stay open until the rounds resume. Round 1 is complete for all twelve harnesses. Round 2 was stopped once by the user because of load outside the VM and resumed afterwards. Findings are triaged as written below; the six round-2 rows for `clipboard`, `ic_file`, `ic_registry`, `round_trip`, `copy_panda` and `undo` are not written up yet.

Since round 2, the two-phase snapshot restore has landed on the stack (see "Change since round 2"). The `undo` reproducer has not been re-measured against it yet: that needs a fuzzer-preset build of the current tip, which has not been run.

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
| `clipboard` | not written up | Ran in round 2; its findings are not recorded here yet. |
| `ic_file` | not written up | Ran in round 2; its findings are not recorded here yet. |
| `ic_registry` | not written up | Ran in round 2; its findings are not recorded here yet. |
| `round_trip` | not written up | Ran in round 2; its findings are not recorded here yet. |
| `copy_panda` | not written up | Ran in round 2; its findings are not recorded here yet. |
| `undo` | not written up | Ran in round 2; its findings are not recorded here yet. The round-1 timeout is timed below. |

### Round-2 timeouts, timed alone

Each reproducer was run alone, one at a time, after the stop. All four exit 0 with no sanitizer error, so they are slow inputs, not hangs.

| Reproducer | Alone | Limit |
|---|---|---|
| `undo` (round 1) | 19 s | 30 s |
| `deserialize` (round 2) | 31 s | 30 s |
| `ic_blob` (round 2) | 34 s | 30 s |
| `codegen` (round 2) | 41 s | 30 s |

- The `undo` run took 55 s the first time, while round 2 was loading the machine, so these times depend on load. Only the `deserialize`, `ic_blob` and `codegen` inputs stay over the limit on a quiet run.
- Classification: slow inputs at the harness's 30 s limit under ASan. Not a memory-safety bug and not a hang. The open question is whether the limit or the teardown cost should change; that is a decision for the user.

## Change since round 2: two-phase restore

- **What changed.** `CommandUtils::restoreElements` (`App/Scene/Commands.cpp`) reads every element's record from the snapshot, checks it, and only then applies the records to the live elements. Applying cannot fail, so a snapshot that does not read changes nothing. It covers keyed-QMap snapshots (format 4.1 and later) without an IC.
- **Still on the copy path.** An IC snapshot, or a snapshot in an older format, is read into throwaway copies first (`readCopies`, then `readElements`), as before. `UpdateBlobCommand::loadData` also still calls `readCopies` directly; this change does not touch it.
- **What it means for the replay cost.** The copy pass (about 36% of the `undo` reproducer's time, see Round 1) is skipped only when the snapshot is an IC-free QMap snapshot. Whether the reproducer's snapshot qualifies was not checked, and the time has not been measured since the change.
- **Parameters.** A parameter block is read in the read phase, and a bad stream status after it throws there, so a truncated block cannot change an element. `Serialization::readBoundedMetadata` stops silently on a bad status inside its loop, which is why the status check follows it.
- **Verification.** Full suite on the `05-semantics` tip `5da160b4b`: 243 of 243 pass. The new test `testUndoWithAParameterBlockThatDoesNotReadChangesNothing` is in `TestCommands`. Its break-once checks (the status check disabled; a parameter applied during the read) failed the test in the option A validation, before the restack; they have not been re-run on the restacked tree.

## Other observations

- `llvm-cov` prints "N functions have mismatched data" on the `report` and `export` runs in `coverage-round.sh`, not on `llvm-profdata merge`, which is silent. In the `codegen` replay (7 functions reported) the coverage mapping lacks 11 profile records. They are internal-linkage (`t`) definitions emitted once per translation unit: `Scene::tr`, `GraphicsView::tr`, `MinimapWidget::tr`, `ArduinoCodeGen::tr`, `qt_getEnumName`, an `operator|` for `ElementChange`, and `zero`, `three`, `four`, `five`. The profile keys them by plain mangled name, so copies from different units collide and the report cannot reconcile them.
- Not explained: the `zero/three/four/five` helpers are not defined anywhere in the repository (searched `App`, `Tests`, `Scripts`, `MCP`), and the 7 reported functions are not yet matched to the 11 records.
- Effect: the per-file and per-function numbers leave those functions out. The fuzz findings do not depend on them. Not fixed; the fix would be a change to the coverage flags or the profile naming, not to the harnesses.
- The LSan leaks in `structured` and `codegen` came from fontconfig and expat, and are covered by `Tests/lsan_suppressions.txt`. They appeared only before the suppressions were applied.

## Open decisions

1. **Replay cost in `undo`.** The two-phase restore (above) removes the copy pass for IC-free QMap snapshots, but not for IC snapshots or `UpdateBlobCommand`, and it has not been measured. Options: measure the reproducer on a fuzzer-preset build of the tip; extend the single-pass path to IC snapshots; or accept the 30 s limit for these inputs.
   - Where the time goes: `UpdateCommand::loadData` reads each snapshot twice per undo or redo. First into throwaway copies, which guards against a partial live load (commit `777b2860a`), then into the live elements. The copy pass is about 36% of the reproducer's time.
   - Caching the copy pass "once per snapshot" is unsound. A read depends on more than its bytes:
     - `IC::loadState` resolves an IC name that is not in the blob registry through `ICLoader::fileBytes`, a read from disk. A file deleted after the push changes the outcome.
     - `Scene::deserializationContext` hands loaders `m_icRegistry.blobMapRef()`, a live mutable reference, and `ClipboardManager` paste writes through it. So the registry can change under a cached result.
   - The sound version needs every external input resolved once, then the apply step working from memory: parse and resolve each snapshot, validate the result, then apply it to the live elements. That touches about 29 load implementations across 12 files, plus `IC::loadState` and `ICLoader`. Scope is not yet agreed.
2. **Harness limit.** Whether the 30 s limit should rise for `deserialize`, `ic_blob`, `codegen` and `undo`, which are slow but not hung.
3. **`llvm-cov` naming.** Whether to change how the coverage build names internal-linkage functions, to recover the 11 records. Cosmetic for the fuzz findings.
