#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Instruction Decoder IC

Inputs:
  Instruction[0..7]

Outputs:
  Op[0..255] (one output per instruction; only the current one is 1)

Circuit:
  - Two level2_decoder_4to16 decode the low and the high 4 bits
  - An AND gate per instruction combines an output of each. For example, 0x42 is
    output 4 of the high decoder AND output 2 of the low one

  That takes 256 gates of 2 inputs, instead of 256 gates of 8 inputs.

Usage:
    python create_level7_instruction_decoder_8bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class InstructionDecoder8BitBuilder(ICBuilderBase):
    """Builder for 8-bit Instruction Decoder IC"""

    async def create(self) -> bool:
        """Create the 8-bit Instruction Decoder IC"""
        await self.begin_build("8-bit Instruction Decoder")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x, 0.0, [("level2_decoder_4to16", "DecoderLow"), ("level2_decoder_4to16", "DecoderHigh")]
        )
        if row is None:
            return False
        low_id, high_id = row.ids
        inputs = await self.create_rows("InputSwitch", x, row.above, [bus("Instruction", 8)])
        if inputs is None:
            return False
        for bit in range(4):
            if not await self.connect_all(
                (inputs[f"Instruction[{bit}]"], (low_id, f"Addr[{bit}]")),
                (inputs[f"Instruction[{bit + 4}]"], (high_id, f"Addr[{bit}]")),
            ):
                return False

        # A grid of 16 per row, each gate with its output below it
        for code in range(256):
            gate_x = x + ((code % 16) * HORIZONTAL_GATE_SPACING)
            gate_y = row.below + ((code // 16) * 2 * VERTICAL_STAGE_SPACING)
            gate_id = await self.create_element("And", gate_x, gate_y, f"and{code}")
            led_id = await self.create_element("Led", gate_x, gate_y + VERTICAL_STAGE_SPACING, f"Op[{code}]")
            if gate_id is None or led_id is None:
                return False
            if not await self.connect_all(
                ((high_id, f"Out[{code >> 4}]"), gate_id),
                ((low_id, f"Out[{code & 15}]"), (gate_id, 1)),
                (gate_id, led_id),
            ):
                return False

        return await self.save_component("level7_instruction_decoder_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await InstructionDecoder8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Instruction Decoder IC")))
