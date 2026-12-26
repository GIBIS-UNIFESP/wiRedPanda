#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Memory Stage IC

The memory stage of the 8-bit CPUs: a data memory of 64 words of 8 bits, and the
choice of what goes back to the register file.

Inputs:
  Clock
  Reset (clears the memory at once, without a clock edge; active HIGH)
  Address[0..7] (the memory holds 64 words, so bits 6 and 7 are not decoded and
                 addresses wrap modulo 64)
  DataIn[0..7] (word to store)
  Result[0..7] (result of the ALU)
  MemRead, MemWrite

Outputs:
  DataOut[0..7]

Operation:
  MemRead=0, MemWrite=0: DataOut is Result
  MemRead=1, MemWrite=0: Load, DataOut is the word at Address, at any time
  MemRead=0, MemWrite=1: Store, DataIn is stored at Address on the next clock edge
  MemRead=1, MemWrite=1: Store, and DataOut is the word at Address: the old one
                         before the clock edge, and DataIn after it

Circuit (MemoryStageBuilder, shared with the 16-bit one):
  - level6_ram_64x8 is the memory
  - level4_bus_mux_8bit picks Result or the word that is read

Usage:
    python create_level8_memory_stage.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import MemoryStageBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = MemoryStageBuilder(
        mcp,
        name="level8_memory_stage",
        ram_name="level6_ram_64x8",
        bus_mux_name="level4_bus_mux_8bit",
        lanes=1,
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Memory Stage IC")))
