#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Ripple-Carry Adder IC

Inputs: A[0..3], B[0..3], CarryIn
Outputs: Sum[0..3], CarryOut

Circuit (RippleAdderBuilder, shared with the 8-bit one): 4 level2_full_adder_1bit
in a chain. Each one adds a bit of A and B and the carry of the bit below it.

Usage:
    python create_level4_ripple_adder_4bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import RippleAdderBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = RippleAdderBuilder(
        mcp, name="level4_ripple_adder_4bit", full_adder_name="level2_full_adder_1bit", width=4
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Adder IC")))
