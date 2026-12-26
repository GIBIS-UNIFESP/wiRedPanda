#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Instruction Decoder IC

Inputs:
  Instruction[0..3]

Outputs:
  Op[0..15] (one output per instruction; only the current one is 1)

Circuit: one level2_decoder_4to16, always enabled

Usage:
    python create_level5_instruction_decoder_4bit.py
"""

import asyncio
import sys

from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class InstructionDecoder4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Instruction Decoder IC"""

    async def create(self) -> bool:
        """Create the 4-bit Instruction Decoder IC"""
        await self.begin_build("4-bit Instruction Decoder")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level2_decoder_4to16", "Decoder")])
        if row is None:
            return False
        decoder_id = row.ids[0]
        op = bus("Op", 16)
        inputs = await self.create_rows("InputSwitch", x, row.above, [bus("Instruction", 4)])
        outputs = await self.create_rows("Led", x, row.below, [op[:8], op[8:]])
        if inputs is None or outputs is None:
            return False

        for bit in range(4):
            if not await self.connect(inputs[f"Instruction[{bit}]"], decoder_id, target_port_label=f"Addr[{bit}]"):
                return False
        for code in range(16):
            if not await self.connect(decoder_id, outputs[f"Op[{code}]"], source_port_label=f"Out[{code}]"):
                return False

        return await self.save_component("level5_instruction_decoder_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await InstructionDecoder4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Instruction Decoder IC")))
