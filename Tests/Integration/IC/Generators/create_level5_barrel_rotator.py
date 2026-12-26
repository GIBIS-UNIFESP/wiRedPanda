#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit barrel rotator

Inputs: Data[0..3], RotateAmount[0..1], Direction (0 is to the left, 1 is to the right)
Outputs: Result[0..3]

To the left, Result[i] is Data[i - RotateAmount]. The bits that leave at one end come back at
the other one.
"""

from ic_drawing import Drawing, heading, run, table
from ic_shapes import barrel_shifter


async def draw(d: Drawing) -> None:
    """Draw the rotator."""
    await d.title(
        "Barrel rotator", "Moves four bits by up to 3 places. The ones that leave at one end come back at the other."
    )
    await barrel_shifter(d, "RotateAmount", "level4_bus_mux_4bit", around=True)
    await d.notes(
        0,
        1152,
        heading("When Data is 0011"),
        table(
            "RotateAmount | Left | Right", "0 | 0011 | 0011", "1 | 0110 | 1001", "2 | 1100 | 1100", "3 | 1001 | 0110"
        ),
    )
    await d.text(
        "In each direction, the first multiplexer moves the bits by 1 place or not, and the second one by 2 places or "
        "not. Together they move them by 0, 1, 2 or 3 places: RotateAmount in binary.\n\n"
        "The bits that leave at one end go around to the other one.\n\n"
        "The last multiplexer picks one of the two results. To the left is towards bit 3.",
        336,
        1152,
        width=880,
    )


if __name__ == "__main__":
    run("level5_barrel_rotator", draw)
