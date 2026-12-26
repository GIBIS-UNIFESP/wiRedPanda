#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Bus Multiplexer IC

Inputs: In0[0..7], In1[0..7], Sel
Outputs: Out[0..7], which is In0 when Sel=0 and In1 when Sel=1

Circuit: 2 level4_bus_mux_4bit, for the low and the high 4 bits

Usage:
    python create_level4_bus_mux_8bit.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class BusMux8BitBuilder(ICBuilderBase):
    """Builder for 8-bit Bus Multiplexer IC"""

    async def create(self) -> bool:
        """Create the 8-bit Bus Multiplexer IC"""
        await self.begin_build("8-bit Bus Multiplexer")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level4_bus_mux_4bit", "MuxLow"), ("level4_bus_mux_4bit", "MuxHigh")])
        if row is None:
            return False
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - (2 * VERTICAL_STAGE_SPACING), [bus("In0", 8), bus("In1", 8), ["Sel"]]
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("Out", 8)])
        if inputs is None or outputs is None:
            return False

        for mux_id in row.ids:
            if not await self.connect(inputs["Sel"], mux_id, target_port_label="Sel"):
                return False
        for bit in range(8):
            mux_id = row.ids[bit // 4]
            if not await self.connect_all(
                (inputs[f"In0[{bit}]"], (mux_id, f"In0[{bit % 4}]")),
                (inputs[f"In1[{bit}]"], (mux_id, f"In1[{bit % 4}]")),
                ((mux_id, f"Out[{bit % 4}]"), outputs[f"Out[{bit}]"]),
            ):
                return False

        return await self.save_component("level4_bus_mux_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await BusMux8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Bus Multiplexer IC")))
