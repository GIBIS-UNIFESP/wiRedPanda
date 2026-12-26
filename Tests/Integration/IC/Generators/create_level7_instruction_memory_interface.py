#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Program memory

The memory where the CPUs have their program: 64 words of 8 bits.

Inputs:
  - Address[0..7]: the memory has only 64 words, so bits 6 and 7 do nothing: after word 63
    comes word 0 again
  - DataIn[0..7]
  - WriteEnable: the word at Address takes DataIn when Clock goes to 1
  - Clock: only for storing
Outputs:
  - Instruction[0..7]: the word at Address, at any time

There is no Reset, because a CPU that starts again needs its program.
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the memory with its inputs and outputs."""
    await d.title("Program memory", "Has the 64 instructions of the program, and gives the one at Address.")

    memory = await d.chip("level6_ram_64x8", 688, 456, "PROGRAM")
    names = [*bus("Address", 8), *bus("DataIn", 8), "WriteEnable", "Clock"]
    pins = dict(zip(names, await d.switches(names, 0, 768, 80), strict=True))
    # The memory has no place for the other two bits of the address.
    used = [*bus("Address", 6), *bus("DataIn", 8), "WriteEnable", "Clock"]
    for place, name in enumerate(used):
        await d.wire(pins[name], memory[name], x=112 + (32 * place))
    for bit in range(8):
        await d.join(memory[f"DataOut[{bit}]"], await d.led(f"Instruction[{bit}]", 1056, 176 + (80 * bit)))

    await d.text(
        "To store a program, give the address and the value of each word, and turn Clock on while WriteEnable is 1. "
        "Then the CPU reads the words one after the other, and doesn't need Clock for that.\n\n"
        "The memory has 64 words, so it uses only 6 bits of the address. Bits 6 and 7 do nothing.",
        688,
        880,
        width=448,
    )


if __name__ == "__main__":
    run("level7_instruction_memory_interface", draw)
