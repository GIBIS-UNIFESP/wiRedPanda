#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8x8 RAM IC (8 words of 8 bits)

level6_ram_64x8 is the larger memory that the CPUs use.

Inputs:
  Address[0..2]
  DataIn[0..7]
  WriteEnable (stores DataIn at Address on the next clock edge)
  Clock
  Reset (clears every word at once, without a clock edge; active HIGH)

Outputs:
  DataOut[0..7] (the word at Address, at any time)

Circuit: 8 level4_ram_8x1, one per bit, sharing the address and the controls

Usage:
    python create_level6_ram_8x8.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class RAM8x8Builder(ICBuilderBase):
    """Builder for 8x8 RAM IC"""

    async def create(self) -> bool:
        """Create the 8x8 RAM IC"""
        await self.begin_build("8x8 RAM")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        controls = ["WriteEnable", "Clock", "Reset"]
        row = await self.create_ic_row(x, 0.0, [("level4_ram_8x1", f"Bit{bit}") for bit in range(8)])
        if row is None:
            return False
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - (2 * VERTICAL_STAGE_SPACING), [bus("Address", 3), bus("DataIn", 8), controls]
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("DataOut", 8)])
        if inputs is None or outputs is None:
            return False

        for bit, ram_id in enumerate(row.ids):
            if not await self.connect_all(
                *((inputs[name], (ram_id, name)) for name in [*bus("Address", 3), *controls]),
                (inputs[f"DataIn[{bit}]"], (ram_id, "DataIn")),
                ((ram_id, "DataOut"), outputs[f"DataOut[{bit}]"]),
            ):
                return False

        return await self.save_component("level6_ram_8x8")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await RAM8x8Builder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8x8 RAM IC")))
