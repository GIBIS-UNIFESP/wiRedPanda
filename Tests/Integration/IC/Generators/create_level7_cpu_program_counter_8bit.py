#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit program counter of a CPU

The 8-bit program counter, without its output of the next number.

Inputs:
  - LoadValue[0..7]
  - Load: PC becomes LoadValue when Clock goes to 1
  - Inc: PC becomes PC + 1 when Clock goes to 1. Load comes first if both are 1
  - Reset: PC becomes 0 at once
  - Clock
Outputs:
  - PC[0..7]: the address of the instruction that is running
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the counter with its inputs and outputs."""
    await d.title("8-bit program counter of a CPU", "Gives the address of the instruction to run.")

    counter = await d.chip("level6_program_counter_8bit_arithmetic", 560, 520, "PROGRAM COUNTER")
    names = [*bus("LoadValue", 8), "Load", "Inc", "Reset", "Clock"]
    for place, (name, pin) in enumerate(zip(names, await d.switches(names, 0, 832, 80), strict=True)):
        await d.wire(pin, counter[name], x=112 + (32 * place))
    for bit in range(8):
        await d.join(counter[f"PC[{bit}]"], await d.led(f"PC[{bit}]", 928, 176 + (80 * bit)))

    await d.text(
        "Reset starts the program at address 0. Then, each time that Clock goes to 1, Inc goes on to the next "
        "instruction, and Load jumps to the one at LoadValue.\n\n"
        "The counter also gives PC + 1, which this circuit doesn't need.",
        560,
        944,
        width=448,
    )


if __name__ == "__main__":
    run("level7_cpu_program_counter_8bit", draw)
