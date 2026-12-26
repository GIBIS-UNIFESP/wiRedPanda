#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Flag register

Remembers what the last operation of the ALU said about its result.

Inputs:
  - ZeroIn: the result is 0
  - SignIn: the result is negative
  - CarryIn: the result has a carry out of its highest bit
  - OverflowIn: the result doesn't fit in a signed number
  - Load: the flags take these values when Clock goes to 1
  - Reset: puts all the flags at 0 at once
  - Clock
Outputs:
  - Zero, Sign, Carry, Overflow
"""

from ic_drawing import Drawing, run

FLAGS = ["Zero", "Sign", "Carry", "Overflow"]


async def draw(d: Drawing) -> None:
    """Draw a 1-bit register for each flag."""
    await d.title("Flag register", "Remembers what the last operation said about its result.")

    rows = [240 + (160 * row) for row in range(4)]
    flags = await d.switches([f"{flag}In" for flag in FLAGS], 0, rows[-1] + 144)
    load, reset, clock = await d.switches(["Load", "Reset", "Clock"], 0, flags[-1].y + 96)
    chips = [await d.chip("level3_register_1bit", 528, y, flag.upper()) for flag, y in zip(FLAGS, rows, strict=True)]
    for row, (pin, chip) in enumerate(zip(flags, chips, strict=True)):
        # The first flag goes the farthest up, so that the wires don't cross.
        await d.wire(pin, chip["Data"], x=112 + (48 * row))
    for x, pin, name in ((336, clock, "Clock"), (384, load, "WriteEnable"), (432, reset, "Reset")):
        await d.branch(pin, x, *(chip[name] for chip in chips))
    await d.leds([chip["Q"] for chip in chips], FLAGS, 736)

    await d.frame("Memory", 496, 128, 128, rows[-1] + 16, "Green")
    await d.text(
        "Each chip remembers one flag. They take the new flags when Clock goes to 1, but only while Load is 1.\n\n"
        "A program uses them later to decide: for example, to jump when a subtraction gave 0, because then both "
        "numbers were the same.",
        480,
        flags[1].y,
        width=400,
    )


if __name__ == "__main__":
    run("level7_flag_register", draw)
