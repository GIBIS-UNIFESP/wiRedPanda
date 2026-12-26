#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Program Counter IC

Inputs:
  LoadValue[0..7]
  Load (jump: PC becomes LoadValue on the next clock edge)
  Inc (PC becomes PC + 1 on the next clock edge)
  Reset (PC becomes 0 at once, without a clock edge; active HIGH)
  Clock

Outputs:
  PC[0..7] (current value)
  PCPlus1[0..7] (PC + 1, with 0 after 255)

Priority: Reset, Load, Inc. With all of them off, PC holds its value.

Circuit (ProgramCounterBuilder, shared with the 4-bit one):
  - level6_register_8bit holds PC, and is written when Load or Inc is on
  - level6_ripple_adder_8bit adds 1
  - level4_bus_mux_8bit gives the register LoadValue or PC + 1

Usage:
    python create_level6_program_counter_8bit_arithmetic.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import ProgramCounterBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = ProgramCounterBuilder(
        mcp,
        name="level6_program_counter_8bit_arithmetic",
        register_name="level6_register_8bit",
        adder_name="level6_ripple_adder_8bit",
        bus_mux_name="level4_bus_mux_8bit",
        width=8,
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Program Counter IC")))
