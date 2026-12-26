# `after-stack` and the stack

What to know when the work of this branch meets the stack of plan branches. Checked on 2026-12-26 against
`04-element-presentation` (`1fa1d3a4f`), the newest of its branches.

- **Order of the commits:** one for each subject, fixes first. The documents in `.claude/` are always the last commit:
  amend it.
- **Already pushed:** `origin/after-stack` has an older version of these commits, so the next push has to be forced.

## Fixes and tools, and what the stack has of them

| Hash | Fix | In the stack |
| --- | --- | --- |
| `8cbbc48c8` | The IC file watcher test gives its file a later time | The same: `783e39b70` |
| `c105c7ce0` | The update test uses a local server | The same: `41a9227aa` |
| `072df040f` | Unreachable code warnings with Qt 6.12 | Turned off in `CMakeLists.txt` instead: `24f965410` |
| `9d1232f4b` | The property panel after an undo | `be2f5571c` |
| `8bc362b09` | The undo of dragging the top one of two overlapping elements | `b1449a1c3`, which also fixes the ports |
| `d87b863d6` | The canvas in right-to-left languages | `b1316378a` |
| `afa6a6594` | The canvas misses changes after the minimap is drawn | **No** |
| `4f24e8255` | An IC's hover preview is made when it is first shown | `bb4fb63eb` |
| `0d9940484` | Flip-flops see false clock edges | **In part:** see below |
| `50d7a3757` | Exported Arduino clocks run at half speed | **No** |
| `cdc5f1374` | Exported flip-flops follow the app | **No** |
| `8dbc8016f` | `get_output_value` on input elements | `b630cd508` |
| `82099f509` | The MCP server and its schema agree | **No** |
| `ffd3c1740` | Long responses in the Python client | `d0136eff8` |
| `42f5a7fbc` | Late responses in the Python client | **No** |
| `8d63645d4` | A `WIREDPANDA_EXE` that doesn't exist is an error | **No** |
| `ca025932d` | The MCP server lists the ports of an element, which the IC generators need | **No** |
| `38f7a2037` | The performance tests can fail | Most of it: `80e8241c9`. Too much memory is only reported there |
| `ba4d3d345` | `set_input_value` selects the position of a rotary | It refuses a rotary there: `78a649436` |
| `142426dd5` | Tests fail on undefined signals | Done in its own way: `4c198343c` |

The rest was made for this branch: texts with formatting, frames, arrows, the circuits of the ICs, the examples, the
welcome tour, the window's size, the place of the minimap, the wireless highlights and the loupe of an IC. They were
compared with the stack only where a commit looked similar.

## Where they will conflict

- **Clock edges.** The rule here: an edge is a change between two settled ticks, and not between two evaluations in a tick
  (`ElementSimState::previousInputs()`). With no last tick there is no edge.
  - `02-master-fixes` keeps the state on edits in its own way (`4a771ce27`, `317eb6d51`).
  - The old `05-semantics` ignores the first level that a flip-flop sees (P6.32b). That isn't enough when a clock goes
    through gates: it gave a false edge in 59 of 1,145 random circuits.
  - Seven traces and the pictures of clocked wires on `02-master-fixes` were recorded with the false edge.
- **The exporters.** The stack still has the old lines for clocks and flip-flops. It also changes how the variables of a
  SystemVerilog module are made (`ae89c0dfe`). Here, texts, frames and arrows don't count in the numbers of the variables.
- **The IC components.** The stack places 72 of them again (`92d3dbe19`). Here all 74 were drawn again, and many pins have
  new names.
- **The window.** The stack also changes what a resize does (`fe223e615`).

## Left over from finished work

- **Linux and CI:** no run on GitHub has reached the steps that check the components against their generators and run the
  exported SystemVerilog, because the tests didn't compile there. That is corrected, but not built yet. In the run of
  2026-12-26, two tests of the minimap (`TestWorkspaceUnit`) and the layout test of `level7_execution_datapath` failed on
  Windows. The tests also failed on macOS, which nobody looked into.
- **Large ICs are slow to load:** 30 s for `level9_cpu_16bit_risc`, 11 s for the 8-bit CPUs and 4 s for `level6_ram_64x8`,
  because they are ICs inside ICs. The stack is to share what is inside them.
- **Memories have 64 words, not 256,** because each IC with one loads all of its flip-flops. A program starts over after
  address 63.
- **`level1_d_flip_flop` at the start:** nothing in it says what Q is before the first Clock, Preset or Clear. In the
  exported SystemVerilog the order of two gates decides it, so the generator places them in the order that gives 0, as in
  the app. P8.D1 of the stack removes the cause.
- **Two pairs of components are the same circuit:** `level3_comparator_4bit` and `level4_comparator_4bit`, and the
  `level5` and `level6` versions of `register_file_8x8`.
- **Tests:** some of the state machine tests in `TestSequential` overlap, and `TestCPUIntegration` repeats a test of the
  program counter.
- **Not exported to Arduino:** the phase delay of a clock.
