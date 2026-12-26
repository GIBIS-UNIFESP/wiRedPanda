#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Modulo-N Counter IC

Inputs: Clock, Modulo[0-3] (4-bit modulo value, 0 means 16), Reset (active HIGH, asynchronous)
Outputs: Q[0-3] (4-bit count value), Overflow (high during the last count, so the next clock wraps)

Architecture (built from level1_d_flip_flop ICs):
- 4 D flip-flops for counter state, cleared by Reset
- Increment logic: Q + 1
- last = Modulo - 1
- level3_comparator_4bit IC compares Q with last
- D[i] = next[i] AND (Q < last), Overflow = NOT (Q < last)

Behavior:
- Counts 0, 1, 2, ..., Modulo-1, 0, 1, ...
- If Modulo is lowered to the current count or below it, the next clock goes to 0

Usage:
    python create_level5_modulo_counter_4bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import CounterBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CounterBuilder(
        mcp, mode="modulo", dff_name="level1_d_flip_flop", comparator_name="level3_comparator_4bit"
    ).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Modulo Counter IC")))
