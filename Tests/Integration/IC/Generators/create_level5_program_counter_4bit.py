#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit program counter

Inputs:
  - LoadValue[0..3]
  - Load: PC becomes LoadValue when Clock goes to 1 (a jump)
  - Inc: PC becomes PC + 1 when Clock goes to 1
  - Reset: PC becomes 0 at once, without waiting for Clock
  - Clock
Outputs: PC[0..3], and PCPlus1[0..3], which is PC + 1 (0 after 15)

Reset wins over Load, and Load over Inc. While all of them are 0, PC stays the same.
"""

from ic_drawing import Drawing, run
from ic_shapes import program_counter


async def draw(d: Drawing) -> None:
    """Draw the program counter."""
    await d.title("4-bit program counter", "Gives the number of the instruction to run: the next one, or any other.")
    await program_counter(
        d,
        width=4,
        register="level4_register_4bit",
        adder="level4_ripple_adder_4bit",
        bus_multiplexer="level4_bus_mux_4bit",
    )


if __name__ == "__main__":
    run("level5_program_counter_4bit", draw)
