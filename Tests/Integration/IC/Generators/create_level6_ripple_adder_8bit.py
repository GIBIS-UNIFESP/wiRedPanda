#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit adder

Inputs: A[0..7], B[0..7], CarryIn
Outputs: Sum[0..7], CarryOut
"""

from ic_drawing import Drawing, run
from ic_shapes import ripple_adder


async def draw(d: Drawing) -> None:
    """Draw the adder."""
    await ripple_adder(d, width=8, full_adder="level2_full_adder_1bit")


if __name__ == "__main__":
    run("level6_ripple_adder_8bit", draw)
