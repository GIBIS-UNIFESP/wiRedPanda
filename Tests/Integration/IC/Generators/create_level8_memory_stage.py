#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory stage of an 8-bit CPU

A memory of 64 words of 8 bits, and the choice of what goes back to the registers.

Inputs:
  - Clock
  - Reset: puts 0 in all the words at once
  - Address[0..7]: the memory has only 64 words, so bits 6 and 7 do nothing: after word 63
    comes word 0 again
  - DataIn[0..7]: the value to store
  - Result[0..7]: the result of the ALU
  - MemRead: DataOut is the word at Address, at any time, instead of Result
  - MemWrite: the word at Address takes DataIn when Clock goes to 1
Outputs:
  - DataOut[0..7]
"""

from ic_drawing import Drawing, run
from ic_shapes import MEMORY_STAGE_TABLE, memory_stage


async def draw(d: Drawing) -> None:
    """Draw the memory and the multiplexer."""
    await d.title("Memory stage of an 8-bit CPU", "Reads or stores a word, or only lets the result of the ALU go by.")
    await memory_stage(d, "level6_ram_64x8", "level4_bus_mux_8bit", 1)
    await d.notes(
        0,
        144,
        MEMORY_STAGE_TABLE,
        "The memory has 64 words, so it uses only 6 bits of the address. Bits 6 and 7 do nothing.",
        width=704,
    )


if __name__ == "__main__":
    run("level8_memory_stage", draw)
