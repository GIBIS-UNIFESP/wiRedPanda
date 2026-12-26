#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit program counter

Inputs:
  - LoadValue[0..7]
  - Load: PC becomes LoadValue when Clock goes to 1 (a jump)
  - Inc: PC becomes PC + 1 when Clock goes to 1
  - Reset: PC becomes 0 at once, without waiting for Clock
  - Clock
Outputs: PC[0..7], and PCPlus1[0..7], which is PC + 1 (0 after 255)

Reset wins over Load, and Load over Inc. While all of them are 0, PC stays the same.
"""

from ic_drawing import Drawing, run
from ic_shapes import program_counter


async def draw(d: Drawing) -> None:
    """Draw the program counter."""
    await d.title("8-bit program counter", "Gives the number of the instruction to run: the next one, or any other.")
    await program_counter(
        d,
        width=8,
        register="level6_register_8bit",
        adder="level6_ripple_adder_8bit",
        bus_multiplexer="level4_bus_mux_8bit",
    )


if __name__ == "__main__":
    run("level6_program_counter_8bit_arithmetic", draw)
