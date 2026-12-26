#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 16-bit ALU IC

Inputs:
  A[0..15], B[0..15] (operands)
  ALUOp[0..2] (operation)

Operations:
  000 (0): ADD - A + B
  001 (1): SUB - A - B
  010 (2): AND - A AND B
  011 (3): OR  - A OR B
  100 (4): XOR - A XOR B
  101 (5): NOT - NOT A (B ignored)
  110 (6): SHL - A shifted left by one bit
  111 (7): SHR - A shifted right by one bit

Outputs:
  Result[0..15]
  Zero (1 when Result is 0)
  Sign (Result[15])
  CarryOut (carry of A + B; only meaningful for ADD)
  SubCarryOut (1 = A - B needs no borrow, so A >= B unsigned; only meaningful for
               SUB)

Circuit: two level6_alu_8bit, for the low and the high byte
  - The carries of ADD and SUB go from the low byte to the high byte
  - The bit that a shift moves to the other byte goes into its ShlIn or ShrIn
  - Zero is the AND of the Zero of both bytes

Usage:
    python create_level7_alu_16bit.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ALU16bitBuilder(ICBuilderBase):
    """Builder for 16-bit ALU IC"""

    async def create(self) -> bool:
        """Create the 16-bit ALU IC"""
        await self.begin_build("16-bit ALU")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level6_alu_8bit", "ALU_Low"), ("level6_alu_8bit", "ALU_High")])
        if row is None:
            return False
        low_id, high_id = row.ids
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - (2 * VERTICAL_STAGE_SPACING), [bus("A", 16), bus("B", 16), bus("ALUOp", 3)]
        )
        outputs = await self.create_rows(
            "Led", x, row.below, [bus("Result", 16), ["Zero", "Sign", "CarryOut", "SubCarryOut"]]
        )
        zero_id = await self.create_element("And", row.right, 0.0, "both_zero")
        if inputs is None or outputs is None or zero_id is None:
            return False

        for bit in range(16):
            alu_id = low_id if bit < 8 else high_id
            if not await self.connect_all(
                (inputs[f"A[{bit}]"], (alu_id, f"A[{bit % 8}]")),
                (inputs[f"B[{bit}]"], (alu_id, f"B[{bit % 8}]")),
                ((alu_id, f"Result[{bit % 8}]"), outputs[f"Result[{bit}]"]),
            ):
                return False
        for bit in range(3):
            if not await self.connect_all(
                (inputs[f"ALUOp[{bit}]"], (low_id, f"ALUOp[{bit}]")),
                (inputs[f"ALUOp[{bit}]"], (high_id, f"ALUOp[{bit}]")),
            ):
                return False
        if not await self.connect_all(
            ((low_id, "CarryOut"), (high_id, "CarryIn")),
            ((low_id, "SubCarryOut"), (high_id, "SubCarryIn")),
            (inputs["A[7]"], (high_id, "ShlIn")),
            (inputs["A[8]"], (low_id, "ShrIn")),
            ((low_id, "Zero"), zero_id),
            ((high_id, "Zero"), (zero_id, 1)),
            (zero_id, outputs["Zero"]),
            ((high_id, "Sign"), outputs["Sign"]),
            ((high_id, "CarryOut"), outputs["CarryOut"]),
            ((high_id, "SubCarryOut"), outputs["SubCarryOut"]),
        ):
            return False

        return await self.save_component("level7_alu_16bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ALU16bitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "16-bit ALU IC")))
