# Fuzz rounds for the open FUZZ findings of branch 02

Tracks the coverage rounds run on `05-semantics` for FUZZ-1 to FUZZ-7 (`REVIEW_02_master_fixes.md`). Built with the `fuzzer` preset (clang 21, libFuzzer, ASan, UBSan) and replayed through the `fuzzer-coverage` preset. Rounds are 120 s each, run through `Tests/Fuzz/coverage-round.sh`, with the LSan suppressions from `Tests/lsan_suppressions.txt`.

Status: round 1 and round 2 are complete for all twelve harnesses. Round 2 was stopped once by the user because of load outside the VM and resumed afterwards. Findings are triaged as written below.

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

## Other observations

- `llvm-cov` prints "N functions have mismatched data" on the `report` and `export` runs in `coverage-round.sh`, not on `llvm-profdata merge`, which is silent. In the `codegen` replay (7 functions reported) the coverage mapping lacks 11 profile records. They are internal-linkage (`t`) definitions emitted once per translation unit: `Scene::tr`, `GraphicsView::tr`, `MinimapWidget::tr`, `ArduinoCodeGen::tr`, `qt_getEnumName`, an `operator|` for `ElementChange`, and `zero`, `three`, `four`, `five`. The profile keys them by plain mangled name, so copies from different units collide and the report cannot reconcile them.
- Not explained: the `zero/three/four/five` helpers are not defined anywhere in the repository (searched `App`, `Tests`, `Scripts`, `MCP`), and the 7 reported functions are not yet matched to the 11 records.
- Effect: the per-file and per-function numbers leave those functions out. The fuzz findings do not depend on them. Not fixed; the fix would be a change to the coverage flags or the profile naming, not to the harnesses.
- The LSan leaks in `structured` and `codegen` came from fontconfig and expat, and are covered by `Tests/lsan_suppressions.txt`. They appeared only before the suppressions were applied.

## Open decisions

1. **Replay cost in `undo`.** Options: change the replay in `App/Scene/Commands.cpp` (a fixup on `02c-exception-boundaries`, then a restack of 02c–05), or accept the 30 s limit for these inputs. No fixup exists yet; the replay path has not been changed or validated.
   - Where the time goes: `UpdateCommand::loadData` reads each snapshot twice per undo or redo. First into throwaway copies, which guards against a partial live load (commit `777b2860a`), then into the live elements. The copy pass is about 36% of the reproducer's time.
   - Caching the copy pass "once per snapshot" is unsound. A read depends on more than its bytes:
     - `IC::loadState` resolves an IC name that is not in the blob registry through `ICLoader::fileBytes`, a read from disk. A file deleted after the push changes the outcome.
     - `Scene::deserializationContext` hands loaders `m_icRegistry.blobMapRef()`, a live mutable reference, and `ClipboardManager` paste writes through it. So the registry can change under a cached result.
   - The sound version needs every external input resolved once, then the apply step working from memory: parse and resolve each snapshot, validate the result, then apply it to the live elements. That touches about 29 load implementations across 12 files, plus `IC::loadState` and `ICLoader`. Scope is not yet agreed.
2. **Harness limit.** Whether the 30 s limit should rise for `deserialize`, `ic_blob`, `codegen` and `undo`, which are slow but not hung.
3. **`llvm-cov` naming.** Whether to change how the coverage build names internal-linkage functions, to recover the 11 records. Cosmetic for the fuzz findings.
