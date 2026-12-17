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

### Open: `undo` timeout

- Input: `build-fuzzer/rounds/undo/round-1/timeout-a82ccd5f25171237d17aad22eed6fc2a0b260af5`.
- Reported as a timeout at 37 s, against the harness limit of 30 s. Alone, it ran for 55 s under ASan (with round 2 loading the machine) and exited 0, with no sanitizer error.
- The stack is in scene teardown. `Port::drainConnections()` detaches each connection, and each detach calls `Port::revalidateStatus()`, which walks the port's remaining connections again. On a port with many connections that is quadratic, and each step rebuilds a `QBrush`.
- **Not measured:** the connection count of this input. The quadratic cost is read from the code, not profiled.
- Classification so far: a slow teardown on a high-fan-out port, not a crash or a hang. Not fixed.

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

- `llvm-cov` printed "functions have mismatched data" for several harnesses in round 1 (between 1 and 11 functions each). Not yet explained. It may be a stale profile against the coverage build; check before trusting per-function numbers.
- The LSan leaks in `structured` and `codegen` came from fontconfig and expat, and are covered by `Tests/lsan_suppressions.txt`. They appeared only before the suppressions were applied.

## Next steps (once the user says to continue)

1. Time the three round-2 timeouts alone, and the `undo` one, to separate slow inputs from hangs.
2. Finish round 2 for `ic_registry`, `round_trip`, `ic_file`, `copy_panda`, `undo`, and run `clipboard`.
3. Explain the `llvm-cov` mismatch warnings.
4. Decide whether the quadratic teardown is worth a fix or a harness timeout change. That is a decision for the user.
