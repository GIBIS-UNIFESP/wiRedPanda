#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Bus Multiplexer IC

Inputs: In0[0..3], In1[0..3], Sel
Outputs: Out[0..3], which is In0 when Sel=0 and In1 when Sel=1

Circuit: 4 level2_mux_2to1, one per bit

Usage:
    python create_level4_bus_mux_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class BusMux4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Bus Multiplexer IC"""

    async def create(self) -> bool:
        """Create the 4-bit Bus Multiplexer IC"""
        await self.begin_build("4-bit Bus Multiplexer")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        mux_y = y + (3.5 * VERTICAL_STAGE_SPACING)
        inputs = await self.create_rows("InputSwitch", x, y, [bus("In0", 4), bus("In1", 4), ["Sel"]])
        outputs = await self.create_rows("Led", x, mux_y + (2 * VERTICAL_STAGE_SPACING), [bus("Out", 4)])
        if inputs is None or outputs is None:
            return False

        for bit in range(4):
            mux_id = await self.instantiate_ic(
                "level2_mux_2to1", x + (bit * HORIZONTAL_GATE_SPACING), mux_y, f"Mux{bit}"
            )
            if mux_id is None:
                return False
            if not await self.connect_all(
                (inputs[f"In0[{bit}]"], (mux_id, "Data[0]")),
                (inputs[f"In1[{bit}]"], (mux_id, "Data[1]")),
                (inputs["Sel"], (mux_id, "Sel[0]")),
                ((mux_id, "Out"), outputs[f"Out[{bit}]"]),
            ):
                return False

        return await self.save_component("level4_bus_mux_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await BusMux4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Bus Multiplexer IC")))
