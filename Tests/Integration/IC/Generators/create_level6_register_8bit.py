#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Register IC

Inputs: Data[0..7], Clock, WriteEnable, Reset (asynchronous, active HIGH)
Outputs: Q[0..7]

Behavior:
- Reset=1: Q is 0, without a clock edge and whatever the other inputs are
- WriteEnable=1: Data is stored on the rising clock edge
- WriteEnable=0: Q holds its value

Circuit: 8 level3_register_1bit, one per bit, sharing Clock, WriteEnable and Reset

Usage:
    python create_level6_register_8bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class Register8BitBuilder(ICBuilderBase):
    """Builder for 8-bit Register IC"""

    async def create(self) -> bool:
        """Create the 8-bit Register IC"""
        await self.begin_build("8-bit Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        register_y = y + (2.5 * VERTICAL_STAGE_SPACING)
        inputs = await self.create_rows("InputSwitch", x, y, [bus("Data", 8), ["Clock", "WriteEnable", "Reset"]])
        outputs = await self.create_rows("Led", x, register_y + (2 * VERTICAL_STAGE_SPACING), [bus("Q", 8)])
        if inputs is None or outputs is None:
            return False

        for bit in range(8):
            register_id = await self.instantiate_ic(
                "level3_register_1bit", x + (bit * HORIZONTAL_GATE_SPACING), register_y, f"Reg{bit}"
            )
            if register_id is None:
                return False
            if not await self.connect_all(
                (inputs[f"Data[{bit}]"], (register_id, "Data")),
                (inputs["Clock"], (register_id, "Clock")),
                (inputs["WriteEnable"], (register_id, "WriteEnable")),
                (inputs["Reset"], (register_id, "Reset")),
                ((register_id, "Q"), outputs[f"Q[{bit}]"]),
            ):
                return False

        return await self.save_component("level6_register_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await Register8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Register IC")))
