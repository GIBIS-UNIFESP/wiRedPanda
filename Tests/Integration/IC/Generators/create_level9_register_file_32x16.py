#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Register File 32x16 IC (32 registers, 16 bits wide)

The registers of level9_cpu_16bit_risc, one for each value of the 5-bit DestReg
field of its instructions.

It has one read port instead of two, because the second operand of that CPU is
always a number in the instruction and never a register.

Inputs:
  - WriteAddr[0..4]: Write address (5-bit)
  - ReadAddr1[0..4]: Read port address (5-bit)
  - DataIn[0..15]: Write data (16-bit)
  - WriteEnable: Write control signal
  - Clock: Clock signal for synchronous write

Outputs:
  - ReadData1[0..15]: Read port data (16-bit)

Architecture:
  - Write decoder: level2_decoder_5to32 IC
  - Write gates: 32 AND gates (decoder output × write enable)
  - Storage: 32×16 array of D flip-flops with hold muxes
  - Read mux: 16 multiplexers (one per bit, single read port)

Usage:
    python create_level9_register_file_32x16.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import RegisterFileBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await RegisterFileBuilder(
        mcp,
        num_registers=32,
        data_width=16,
        address_bits=5,
        decoder_name="level2_decoder_5to32",
        level=9,
        num_read_ports=1,
    ).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Register File 32×16 IC")))
