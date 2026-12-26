#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit comparator. The same circuit as level3_comparator_4bit, with a name of its own

Compares two 4-bit unsigned numbers.

Inputs: A[0..3], B[0..3], and GreaterIn, EqualIn and LessIn (like in the 74LS85, the
outputs of the comparator of the lower bits; when unconnected they are 0, 1 and 0)
Outputs: Greater, Equal, Less (exactly one is 1, if exactly one of the cascade inputs is)
"""

from ic_drawing import Drawing, run
from ic_shapes import comparator


async def draw(d: Drawing) -> None:
    """Draw the comparator."""
    await comparator(d)


if __name__ == "__main__":
    run("level4_comparator_4bit", draw)
