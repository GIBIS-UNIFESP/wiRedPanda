#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Instruction Register IC

Keeps the current instruction, and splits it into its fields.

Inputs:
  Data[0..7] (word from the program memory)
  Clock
  Load (stores Data on the next clock edge)
  Reset (clears the register at once, without a clock edge; active HIGH)

Outputs:
  Instruction[0..7]
  OpCode[0..4] = Instruction[3..7]
  RegisterAddr[0..2] = Instruction[0..2]

Circuit: one level6_register_8bit

Usage:
    python create_level7_instruction_register_8bit.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class InstructionRegister8BitBuilder(ICBuilderBase):
    """Builder for 8-bit Instruction Register IC"""

    async def create(self) -> bool:
        """Create the 8-bit Instruction Register IC"""
        await self.begin_build("Instruction Register 8-bit")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level6_register_8bit", "Register")])
        if row is None:
            return False
        register_id = row.ids[0]
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - VERTICAL_STAGE_SPACING, [bus("Data", 8), ["Clock", "Load", "Reset"]]
        )
        outputs = await self.create_rows(
            "Led", x, row.below, [bus("Instruction", 8), bus("OpCode", 5), bus("RegisterAddr", 3)]
        )
        if inputs is None or outputs is None:
            return False

        if not await self.connect_all(
            (inputs["Clock"], (register_id, "Clock")),
            (inputs["Load"], (register_id, "WriteEnable")),
            (inputs["Reset"], (register_id, "Reset")),
        ):
            return False
        fields = bus("RegisterAddr", 3) + bus("OpCode", 5)
        for bit in range(8):
            if not await self.connect_all(
                (inputs[f"Data[{bit}]"], (register_id, f"Data[{bit}]")),
                ((register_id, f"Q[{bit}]"), outputs[f"Instruction[{bit}]"]),
                ((register_id, f"Q[{bit}]"), outputs[fields[bit]]),
            ):
                return False

        return await self.save_component("level7_instruction_register_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await InstructionRegister8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Instruction Register IC")))
