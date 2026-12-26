#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Program Counter IC

Inputs:
  LoadValue[0..3]
  Load (jump: PC becomes LoadValue on the next clock edge)
  Inc (PC becomes PC + 1 on the next clock edge)
  Reset (PC becomes 0 at once, without a clock edge; active HIGH)
  Clock

Outputs:
  PC[0..3] (current value)
  PCPlus1[0..3] (PC + 1, with 0 after 15)

Priority: Reset, Load, Inc. With all of them off, PC holds its value.

Circuit (ProgramCounterBuilder, shared with the 8-bit one):
  - level4_register_4bit holds PC, and is written when Load or Inc is on
  - level4_ripple_adder_4bit adds 1
  - level4_bus_mux_4bit gives the register LoadValue or PC + 1

Usage:
    python create_level5_program_counter_4bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import ProgramCounterBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    builder = ProgramCounterBuilder(
        mcp,
        name="level5_program_counter_4bit",
        register_name="level4_register_4bit",
        adder_name="level4_ripple_adder_4bit",
        bus_mux_name="level4_bus_mux_4bit",
        width=4,
    )
    return await builder.create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Program Counter IC")))
