#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit adder

Inputs: A[0..3], B[0..3], CarryIn
Outputs: Sum[0..3], CarryOut
"""

from ic_drawing import Drawing, run
from ic_shapes import ripple_adder


async def draw(d: Drawing) -> None:
    """Draw the adder."""
    await ripple_adder(d, width=4, full_adder="level2_full_adder_1bit")


if __name__ == "__main__":
    run("level4_ripple_adder_4bit", draw)
