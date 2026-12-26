#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8×8 Register File IC (Level 6)

The same circuit as level5_register_file_8x8, saved under a name of its own: the
CPUs, which are made of the ICs of level 6 and up, use this one.

Inputs:
  - WriteAddr[0..2] (3-bit write address for 8 registers)
  - ReadAddr1[0..2] (3-bit read address port 1)
  - ReadAddr2[0..2] (3-bit read address port 2)
  - DataIn[0..7] (8-bit write data)
  - WriteEnable (write control signal)
  - Clock (clock signal for synchronous write)

Outputs:
  - ReadData1[0..7] (8-bit read port 1 output)
  - ReadData2[0..7] (8-bit read port 2 output)

Usage:
    python create_level6_register_file_8x8.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import RegisterFileBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await RegisterFileBuilder(
        mcp,
        num_registers=8,
        data_width=8,
        address_bits=3,
        decoder_name="level2_decoder_3to8",
        level=6,
    ).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Register File 8×8 IC (Level 6)")))
