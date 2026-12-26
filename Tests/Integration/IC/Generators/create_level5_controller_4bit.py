#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Controller IC

Turns a 4-bit operation code into the control signals of a small processor.

Inputs:
  OpCode[0..3]

Outputs:
  Ctrl[0..3]
    Ctrl[0..1]: ALU operation (00 = ADD, 01 = SUB, 10 = AND, 11 = OR)
    Ctrl[2]: register write enable
    Ctrl[3]: memory write enable

Each bit of the operation code is one control signal, which is called horizontal
encoding. So the circuit is only wires, and needs no gates:
  0x0-0x3 (00xx): ALU operation only
  0x4-0x7 (01xx): ALU operation and register write
  0x8-0xB (10xx): ALU operation and memory write
  0xC-0xF (11xx): ALU operation, register write and memory write

Usage:
    python create_level5_controller_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class Controller4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Controller IC"""

    async def create(self) -> bool:
        """Create the 4-bit Controller IC"""
        await self.begin_build("4-bit Controller")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, bus("OpCode", 4))
        outputs = await self.create_column("Led", x + (2 * HORIZONTAL_GATE_SPACING), y, bus("Ctrl", 4))
        if inputs is None or outputs is None:
            return False
        if not await self.connect_all(*zip(inputs, outputs, strict=True)):
            return False

        return await self.save_component("level5_controller_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await Controller4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Controller IC")))
