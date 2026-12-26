#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Loadable Counter IC

Inputs: Clock, Load, Data[0-3] (load value)
Outputs: Q[0-3] (4-bit count value)

Architecture (built from level1_d_flip_flop ICs):
- 4 D flip-flops for counter state
- Increment logic: Q + 1
- Load/Count mux: D[i] = Mux(inc[i], Data[i], Load)
  - Load=1: loads Data
  - Load=0: increments counter (there is no hold)

Increment Logic:
- Bit 0: inc[0] = NOT(Q[0])
- Bit 1: inc[1] = Q[1] XOR Q[0]
- Bit 2: inc[2] = Q[2] XOR (Q[0] AND Q[1])
- Bit 3: inc[3] = Q[3] XOR (Q[0] AND Q[1] AND Q[2])

Usage:
    python create_level5_loadable_counter_4bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import CounterBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CounterBuilder(mcp, mode="loadable", dff_name="level1_d_flip_flop").create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Loadable Counter IC")))
