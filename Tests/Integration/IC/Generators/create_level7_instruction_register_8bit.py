#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit instruction register

Remembers the instruction that the CPU is running, and splits it into its parts.

Inputs:
  - Data[0..7]: the instruction from the program memory
  - Clock
  - Load: the register takes Data when Clock goes to 1
  - Reset: puts the register at 0 at once
Outputs:
  - Instruction[0..7]
  - OpCode[0..4]: what to do, which is Instruction[3..7]
  - RegisterAddr[0..2]: with which register, which is Instruction[0..2]
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the register and the parts of the instruction."""
    await d.title(
        "8-bit instruction register", "Remembers the instruction that is running, and splits it into its parts."
    )

    register = await d.chip("level6_register_8bit", 528, 880, "INSTRUCTION")
    pins = await d.switches([*bus("Data", 8), "Clock", "Load", "Reset"], 0, 1120, 80)
    for place, (pin, target) in enumerate(zip(pins, register.ins, strict=True)):
        await d.wire(pin, target, x=112 + (32 * place))

    # Each bit goes up to the whole instruction, and down to the part that it belongs to.
    parts = [
        *((name, 1552 + (80 * bit), "White") for bit, name in enumerate(bus("RegisterAddr", 3))),
        *((name, 1056 + (80 * bit), "Purple") for bit, name in enumerate(bus("OpCode", 5))),
    ]
    for bit, (name, y, color) in enumerate(parts):
        value = await d.go(register[f"Q[{bit}]"], x=640 + (48 * bit))
        led = await d.led(f"Instruction[{bit}]", 1136, 176 + (80 * bit))
        await d.wire(value, led, y=led.y)
        await d.wire(value, await d.led(name, 1136, y, color), y=y)

    await d.frame("Instruction", 1088, 112, 192, 704, "Green")
    await d.frame("What to do", 1088, 992, 192, 464, "Purple")
    await d.frame("Which register", 1088, 1488, 192, 304, "Orange")
    await d.text(
        "The register takes a new instruction when Clock goes to 1, but only while Load is 1. The CPU keeps it there "
        "while it runs it.\n\n"
        "An instruction is only a number. Its highest 5 bits say what to do, and its lowest 3 bits say with which of "
        "the 8 registers.",
        0,
        144,
        width=520,
    )


if __name__ == "__main__":
    run("level7_instruction_register_8bit", draw)
