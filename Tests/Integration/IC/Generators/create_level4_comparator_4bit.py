#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Comparator IC (Level 4)

Compares two 4-bit unsigned numbers. The same circuit as level3_comparator_4bit,
saved under a name of its own.

Inputs: A[0-3], B[0-3] (two 4-bit values)
        GreaterIn, EqualIn, LessIn (74LS85-style cascade: the outputs of the
        comparator of the less significant bits; unconnected they read 0, 1, 0)
Outputs: Greater, Equal, Less (exactly one is 1, if exactly one of the cascade
         inputs is)

Circuit (ComparatorBuilder, shared by both levels):
  - Per bit, an XNOR gate finds if A and B are equal, and two AND gates find which
    one is greater
  - From bit 0 to bit 3, a bit that differs decides, and one that is equal passes on
    the result of the bits below it
  - The cascade inputs decide when all 4 bits are equal

Usage:
    python create_level4_comparator_4bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import ComparatorBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ComparatorBuilder(mcp, level=4).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Comparator IC")))
