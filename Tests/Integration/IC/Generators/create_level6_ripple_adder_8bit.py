#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Ripple-Carry Adder IC

Inputs: A[0..7], B[0..7], CarryIn
Outputs: Sum[0..7], CarryOut

Circuit (RippleAdderBuilder, shared with the 4-bit one): 8 level2_full_adder_1bit
in a chain. Each one adds a bit of A and B and the carry of the bit below it.

Usage:
    python create_level6_ripple_adder_8bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import RippleAdderBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = RippleAdderBuilder(
        mcp, name="level6_ripple_adder_8bit", full_adder_name="level2_full_adder_1bit", width=8
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Adder IC")))
