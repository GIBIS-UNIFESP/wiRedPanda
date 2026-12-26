#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit controller

Turns a 4-bit operation code into the control signals of a small processor.

Inputs: OpCode[0..3]
Outputs:
  - Ctrl[0..1]: operation of the ALU (00 adds, 01 subtracts, 10 is And, 11 is Or)
  - Ctrl[2]: writes the register
  - Ctrl[3]: writes the memory

Each bit of the operation code is one control signal, which is called horizontal
encoding. So the circuit is only wires, and needs no gates.
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the controller."""
    await d.title("4-bit controller", "Turns the code of an operation into the signals that make it happen.")

    await d.leds(await d.switches(bus("OpCode", 4), 0, 176), bus("Ctrl", 4), 256)
    await d.notes(
        416,
        128,
        heading("What the bits do"),
        table(
            "Bits | What they do",
            "1 and 0 | 00 adds, 01 subtracts,<br/>10 is And, 11 is Or",
            "2 | 1 writes the register",
            "3 | 1 writes the memory",
        ),
        "Each bit of the code is one signal, so there is nothing to work out: 0101 subtracts, and writes the result in "
        "the register. Real processors use shorter codes, and need a decoder to get the signals.",
        width=432,
    )


if __name__ == "__main__":
    run("level5_controller_4bit", draw)
