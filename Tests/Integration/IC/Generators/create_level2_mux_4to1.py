#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-to-1 Multiplexer IC

Inputs:
  - Data[0..3]
  - Sel[0..1]: number of the data input that goes to the output
  - Enable: 0 forces the output to 0. It is 1 when unconnected

Output:
  - Out

Circuit (MuxNto1Builder, shared with the 2-to-1 and 8-to-1 ones):
  - A Mux element with 4 data inputs and 2 select inputs
  - An AND gate combines its output with Enable

Usage:
    python create_level2_mux_4to1.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import MuxNto1Builder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await MuxNto1Builder(mcp, data_inputs=4).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-to-1 Multiplexer IC")))
