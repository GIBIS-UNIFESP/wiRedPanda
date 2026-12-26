#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit barrel shifter

Inputs: Data[0..3], ShiftAmount[0..1], Direction (0 is to the left, 1 is to the right)
Outputs: Result[0..3]

To the left, Result[i] is Data[i - ShiftAmount]. The places that no bit moves to are 0.
"""

from ic_drawing import Drawing, heading, run, table
from ic_shapes import barrel_shifter


async def draw(d: Drawing) -> None:
    """Draw the shifter."""
    await d.title("Barrel shifter", "Moves four bits by up to 3 places, and fills the empty places with 0.")
    await barrel_shifter(d, "ShiftAmount", "level4_bus_mux_4bit", around=False)
    await d.notes(
        0,
        1152,
        heading("When Data is 0110"),
        table("ShiftAmount | Left | Right", "0 | 0110 | 0110", "1 | 1100 | 0011", "2 | 1000 | 0001", "3 | 0000 | 0000"),
    )
    await d.text(
        "In each direction, the first multiplexer moves the bits by 1 place or not, and the second one by 2 places or "
        "not. Together they move them by 0, 1, 2 or 3 places: ShiftAmount in binary.\n\n"
        "The places that no bit moves to get a 0. Moving a number by 1 place to the left multiplies it by 2.\n\n"
        "The last multiplexer picks one of the two results. To the left is towards bit 3.",
        336,
        1152,
        width=880,
    )


if __name__ == "__main__":
    run("level5_barrel_shifter_4bit", draw)
