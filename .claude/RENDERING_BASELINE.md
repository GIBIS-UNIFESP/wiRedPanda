# Rendering baseline

Instructions under callgrind of `Scripts/profile_probe.sh baseline`, taken at the end of every plan (PLAN_01 §4.7,
P1.D8): each circuit opened by the probe, then 8 ticks of 501 ms of the probe's own time, so a 1 Hz clock flips at
every tick, each followed by a frame of the whole 1280×800 view, wire antialiasing held on; `run` at 1:1 at the
circuit's corner, `runfit` zoomed to fit. Only the phase is counted (`--toggle-collect`), not the load. Qt's hashes are
seeded with 0; two native runs of each phase print the same frames and outputs by status, so each count is taken once.
A relwithdebinfo build.

| Plan | Commit | Qt | Compiler | clocked_2000 run | clocked_2000 runfit | combinational_1000 run | combinational_1000 runfit | ic_heavy run | ic_heavy runfit |
|---|---|---|---|---:|---:|---:|---:|---:|---:|
| 1 | `d3491cfde`, with the warm-up of PERF-1 (2026-12-11) | 6.12.0 | GCC 15.2.0 | 19,598,320,115 | 3,316,535,435 | 117,322,164 | 407,693,767 | 50,756,154,401 | 9,402,962,614 |
| 1, recreated (the migration) | `cc12bbe1e5` | 6.9.3 | GCC 15 | 19,555,818,568 | 3,272,116,067 | 104,582,811 | 394,958,069 | 50,741,167,622 | 9,386,352,515 |
| 2 | `1994a642c` (before the warm-up) | 6.12.0 | GCC 15.2.0 | 21,970,251,552 | 3,463,272,333 | 225,322,558 | 620,623,122 | 52,511,646,927 | 10,642,411,072 |
| 2, recreated (the migration) | `a957b9222f` | 6.9.3 | GCC 15 | 20,848,508,719 | 2,920,328,263 | 123,599,948 | 394,765,282 | 50,726,041,569 | 9,364,685,363 |
| 02a, recreated (the migration) | `e507d539b4` | 6.9.3 | GCC 15 | 20,855,838,046 | 2,946,639,247 | 123,596,827 | 402,149,928 | 50,718,176,039 | 9,334,114,306 |
| 02b, recreated (the migration) | `771ed0307a` | 6.9.3 | GCC 15 | 20,856,270,884 | 2,929,687,699 | 123,598,336 | 402,149,165 | 50,732,410,772 | 9,332,984,057 |
| 02b, recreated (the migration) | `771ed0307a` | 6.12.1 | GCC 15 | 20,548,035,841 | 2,221,144,652 | 126,547,343 | 401,036,524 | 50,633,561,856 | 5,970,308,003 |
| 02b, rebased on `master` at `2144602c2b` | `9b4a26d9be` | 6.12.1 | GCC 15 | 20,550,699,987 | 2,220,473,735 | 126,664,358 | 401,799,739 | 50,626,687,601 | 5,974,358,575 |
| 02c, recreated (the migration) | `93ab857e1c` | 6.12.1 | GCC 15 | 20,569,235,830 | 2,221,941,099 | 126,556,088 | 402,032,094 | 50,645,336,411 | 5,973,258,459 |
| 03, recreated (the migration) | `0d79e692fb` | 6.12.1 | GCC 15 | 20,555,468,834 | 2,148,312,575 | 123,695,892 | 368,643,339 | 50,617,838,403 | 5,906,056,564 |
| 04, recreated (the migration) | `1cce27836b` | 6.12.1 | GCC 15 | 20,537,630,009 | 2,131,999,887 | 123,695,093 | 369,474,420 | 50,597,252,112 | 5,913,786,260 |
| 02a | `fc75908cc` (the branch's copy of `3a8bfebb3`), off the stack | 6.12.0 | GCC 15.2.0 | 21,975,138,126 | 3,463,103,827 | 225,285,134 | 620,569,055 | 52,505,558,738 | 10,635,928,101 |
| 02b | `b060c198a`, off the stack | 6.12.0 | GCC 15.2.0 | 21,966,726,818 | 3,464,996,288 | 226,105,649 | 620,737,862 | 52,510,943,282 | 10,637,819,960 |
| 02c | `7d72bdf75`, off the stack | 6.12.0 | GCC 15.2.0 | 21,972,066,145 | 3,463,907,129 | 225,283,300 | 627,932,558 | 52,515,928,273 | 10,636,806,372 |
| 3 (with today's plan 4) | `a85e40cb9`, off the stack | 6.12.0 | GCC 15.2.0 | 21,961,516,178 | 3,388,809,135 | 220,346,082 | 591,214,918 | 52,501,559,639 | 10,572,075,920 |

Plan 1's row was first taken before the warm-up (the probe's counted frames then included the first paint after each
load): 20,661,867,938 / 3,744,965,284 / 187,668,977 / 620,535,775 / 52,476,187,621 / 10,637,974,430. The warm-up
changes only the first frame of each phase, so the counts after it are the ones later rows compare with.

Environment of the row: valgrind 3.26.0, glibc 2.43 (Ubuntu), an Intel Core i7-8700 at 3.20 GHz, and the sans-serif
font Noto Sans. `Scripts/profile_probe.sh baseline` prints these at each run.

**Open, 2026-12-18.** The probe run on the floor's tip (`a7def4500`, the App tree of `c0d07f60d`'s branch) did not
complete: `combinational_1000` fails the probe's own check, `check.clocks > 0` in `TestPerfProbe`'s `runFitted` and
`run` (added by `8494747a6`, "count the instructions of a circuit's frames as it runs"), because that circuit has no
clock, so the baseline script exits 1. The other two circuits measured, `clocked_2000` at 20,936,537,015 (`run`) and
2,998,907,492 (`runfit`), `ic_heavy` at 50,774,303,059 and 9,408,397,719. These are not comparable with the rows above:
the probe has changed since (the rows' "before the warm-up", the fixtures regenerated in `d6560ae41`, and the
`combinational_1000` run's count, 225 M above, 117 M in plan 1's row). Settled on 2026-12-21: each circuit is checked by
the kind it is declared (P1.53), and the baseline runs to its end; QF.7 took its row on the recreated branch, and QC.6
takes its own there. Rows of the recreated stack are built with Qt 6.9.3 up to plan 02b, which has a row for
each Qt: its 6.9.3 row compares with those before it, its 6.12.1 row with those after it. None compares with the older
rows of Qt 6.12.0.

## Memory

What one more copy of an IC holds, in bytes (`Scripts/profile_probe.sh memory`, PLAN_01 §4.8): the heap from 1 to 10
copies, over 9, rendering on, offscreen; the state and the undo snapshot are one copy's.

| Plan | Commit | Qt | Component | Loaded | After a simulated second | State | Undo snapshot |
|---|---|---|---|---:|---:|---:|---:|
| 1 | `414c37291c` | 6.9.3 | `level9_cpu_16bit_risc` | 375,066,081 | 376,745,527 | 39,964 | 7,975 |
| 1 | `414c37291c` | 6.9.3 | `level9_single_cycle_cpu_8bit` | 206,056,368 | 206,878,032 | 17,880 | 4,911 |
| 1 | `414c37291c` | 6.9.3 | `level9_multi_cycle_cpu_8bit` | 206,380,417 | 207,203,313 | 17,924 | 4,951 |
| 2 | `a957b9222f` | 6.9.3 | `level9_cpu_16bit_risc` | 106,580,432 | 108,276,880 | 39,964 | 7,975 |
| 2 | `a957b9222f` | 6.9.3 | `level9_single_cycle_cpu_8bit` | 47,157,050 | 47,987,939 | 17,880 | 4,911 |
| 2 | `a957b9222f` | 6.9.3 | `level9_multi_cycle_cpu_8bit` | 47,223,342 | 48,054,826 | 17,924 | 4,951 |
| 02a | `e507d539b4` | 6.9.3 | `level9_cpu_16bit_risc` | 106,587,720 | 108,284,599 | 39,964 | 7,975 |
| 02a | `e507d539b4` | 6.9.3 | `level9_single_cycle_cpu_8bit` | 47,159,774 | 47,991,196 | 17,880 | 4,911 |
| 02a | `e507d539b4` | 6.9.3 | `level9_multi_cycle_cpu_8bit` | 47,226,823 | 48,058,458 | 17,924 | 4,951 |
| 02b | `771ed0307a` | 6.9.3 | `level9_cpu_16bit_risc` | 106,587,587 | 108,284,112 | 39,964 | 7,975 |
| 02b | `771ed0307a` | 6.9.3 | `level9_single_cycle_cpu_8bit` | 47,160,330 | 47,991,832 | 17,880 | 4,911 |
| 02b | `771ed0307a` | 6.9.3 | `level9_multi_cycle_cpu_8bit` | 47,226,391 | 48,058,120 | 17,924 | 4,951 |
| 02b | `771ed0307a` | 6.12.1 | `level9_cpu_16bit_risc` | 107,191,728 | 108,889,036 | 39,964 | 7,975 |
| 02b | `771ed0307a` | 6.12.1 | `level9_single_cycle_cpu_8bit` | 47,433,127 | 48,265,699 | 17,880 | 4,911 |
| 02b | `771ed0307a` | 6.12.1 | `level9_multi_cycle_cpu_8bit` | 47,500,181 | 48,332,682 | 17,924 | 4,951 |
| 02c | `93ab857e1c` | 6.12.1 | `level9_cpu_16bit_risc` | 107,631,009 | 109,329,486 | 39,964 | 78,054 |
| 02c | `93ab857e1c` | 6.12.1 | `level9_single_cycle_cpu_8bit` | 47,673,043 | 48,506,593 | 17,880 | 46,115 |
| 02c | `93ab857e1c` | 6.12.1 | `level9_multi_cycle_cpu_8bit` | 47,740,008 | 48,574,328 | 17,924 | 46,318 |
| 03 | `0d79e692fb` | 6.12.1 | `level9_cpu_16bit_risc` | 106,148,709 | 107,846,467 | 39,964 | 78,054 |
| 03 | `0d79e692fb` | 6.12.1 | `level9_single_cycle_cpu_8bit` | 47,029,783 | 47,863,198 | 17,880 | 46,115 |
| 03 | `0d79e692fb` | 6.12.1 | `level9_multi_cycle_cpu_8bit` | 47,094,716 | 47,929,150 | 17,924 | 46,318 |
| 04 | `1cce27836b` | 6.12.1 | `level9_cpu_16bit_risc` | 64,579,093 | 66,302,037 | 39,964 | 78,054 |
| 04 | `1cce27836b` | 6.12.1 | `level9_single_cycle_cpu_8bit` | 29,708,716 | 30,548,314 | 17,880 | 46,115 |
| 04 | `1cce27836b` | 6.12.1 | `level9_multi_cycle_cpu_8bit` | 29,765,971 | 30,606,128 | 17,924 | 46,318 |

On `master` most of a copy is what drawing hover previews leaves behind: every IC nested in it draws its own as it
loads. At massif's peak on the single-cycle CPU (two copies, 418 MB) the preview pictures hold 162 MB, Qt's per-item
paint caches 85 MB and the paths kept from painting 58 MB. Plan 2 draws a preview when it is first shown.

## Plan 1

- `run` on `clocked_2000` and `ic_heavy` is over 91% `Connection::paint` → `QRasterPaintEngine::stroke`: the long,
  antialiased wires of each circuit's clock, which fans out to 1,800 flip-flops in `clocked_2000` and to 2,000 IC
  instances in `ic_heavy`, crossing the view at full scale.
- `combinational_1000` has no clock: its frames are of a circuit at rest. Zoomed to fit puts more of it in view, so
  `runfit` costs more than `run` there, where the clocked circuits' long wires make 1:1 the dearer.
- Whole native run (load included, 8 frames), measured before the warm-up: clocked_2000 10.3 s / 5.5 s,
  combinational_1000 0.8 s / 1.1 s, ic_heavy 35 s / 22 s; all six under callgrind at once, 7 min 39 s.

## Plan 2

- The probe frames the circuit by `cachedCircuitBoundingRect()` from here on, where plan 1 used
  `cachedItemsBoundingRect()`: its 1:1 corner and its fit show a slightly different part of each circuit, so
  `clocked_2000` at 1:1 paints 7% more wire, zoomed to fit 7% less, and `combinational_1000` at 1:1 more wire (+18%) and
  more elements (+35%). The drawing per item did not change; every later plan frames alike.
- The recreated row against plan 1's recreated row: `clocked_2000` 6.6% more at 1:1 and 10.8% less zoomed to fit,
  `combinational_1000` 18.2% more at 1:1, as that framing has it; the others within 0.3%. Taken before the branch's last
  commit, which changes only the waveform window.
- A copy of an IC holds 72% less (the 16-bit CPU) and 77% less (the two 8-bit ones) than at plan 1: no preview is drawn
  as it loads (P2.77), and the ports share the theme's brushes and pens (P2.131: 115.0 to 106.6 MB on the 16-bit CPU).

## Plan 02a

- The recreated row against plan 2's recreated row, which was taken before plan 2's last commits and its rebase on
  `master`: within 0.9%, but `combinational_1000` zoomed to fit, 1.9% more. Of its 7.4 million instructions more, 6.9
  million are in glibc's allocator (`_int_malloc`, `unlink_chunk`), and no drawing function differs. A copy of an IC
  holds what it did. The older row is off the stack, with Qt 6.12.0.

## Plan 02b

- The recreated row on Qt 6.9.3 is within 0.6% of the floor's, and a copy of an IC holds what it did.
- Qt 6.12.1 against 6.9.3, at the same commit: zoomed to fit, 24% less on `clocked_2000` and 36% less on `ic_heavy`;
  the others within 2.4%. A copy of an IC holds 0.6% more.
- The row after the rebase differs from it by less than 0.2%, and the memory by less than 0.01%: `master`'s fix for
  ripple counters, which sweeps once more after a flip-flop changes, does not show. Later plans compare with this row.

## Plan 02c

- The recreated row is within 0.1% of plan 02b's.
- An undo snapshot of a file-backed IC is about ten times larger, 78 KB against 8 KB for the 16-bit CPU, since it
  carries the files the IC read (EB.4, EB.D4). Each undo step that holds such an IC keeps its own copy. A loaded copy of
  an IC holds 0.4 to 0.5% more, the record of those files.

## Plan 3

- The recreated row against plan 02c's: zoomed to fit, 3.3% less on `clocked_2000`, 8.3% less on `combinational_1000`
  and 1.1% less on `ic_heavy`; at 1:1, 2.3% less on `combinational_1000`, the others within 0.1%. A copy of an IC holds
  1.4% less.
- The older row, off the stack, was taken when this plan held today's plan 4 too, on Qt 6.12.0, whose rows compare with
  none here: zoomed to fit, 2.2%, 5.9% and 0.6% less than plan 2c's of then.

## Plan 4

- The recreated row is within 0.8% of plan 3's.
- A copy of an IC holds 39% less (the 16-bit CPU, 64.6 MB against 106.1) and 37% less (the two 8-bit ones). Which of the
  plan's commits brings it was not looked for.
