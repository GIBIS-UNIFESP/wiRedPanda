#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create RAM 8x1 IC (8 words of 1 bit)

Inputs:
  - Address[0..2]
  - DataIn
  - WriteEnable (stores DataIn at Address on the next clock edge)
  - Clock
  - Reset (clears every word at once, without a clock edge; active HIGH)

Outputs:
  - DataOut (the word at Address, at any time)

Circuit (OneBitRamBuilder, shared with the 4x1 one):
  - level2_decoder_3to8 finds the addressed word. Its Enable is WriteEnable, so no
    word is written when that is 0
  - Each word is a D flip-flop, with a multiplexer that gives it DataIn or its own
    value
  - level2_mux_8to1 picks the word to read

Usage:
    python create_level4_ram_8x1.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import OneBitRamBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = OneBitRamBuilder(
        mcp, name="level4_ram_8x1", address_bits=3, decoder_name="level2_decoder_3to8", mux_name="level2_mux_8to1"
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "RAM 8x1 IC")))
