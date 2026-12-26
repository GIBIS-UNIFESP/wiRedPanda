#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 3-way Priority Multiplexer IC (1-bit)

Inputs: Data[0..2], Sel[0..1]
Output: Out

Sel[0] has priority over Sel[1]:
  Out = Sel[0] ? Data[0] : (Sel[1] ? Data[1] : Data[2])

Circuit:
- Stage 1, a 2-to-1 multiplexer: Data[1] or Data[2], chosen by Sel[1]
- Stage 2, a 2-to-1 multiplexer: Data[0] or stage 1, chosen by Sel[0]

Usage:
    python create_level2_priority_mux_3to1.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class PriorityMux3to1Builder(ICBuilderBase):
    """Builder for 3-way Priority Multiplexer IC"""

    async def create(self) -> bool:
        """Create the 3-way Priority Multiplexer IC"""
        await self.begin_build("Priority Mux 3-to-1")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        data = await self.create_column("InputSwitch", x, y, bus("Data", 3))
        sel = await self.create_column("InputSwitch", x, y + (3 * VERTICAL_STAGE_SPACING), bus("Sel", 2))
        stage1_id = await self.create_element(
            "Mux", x + (1.5 * HORIZONTAL_GATE_SPACING), y + VERTICAL_STAGE_SPACING, "stage1"
        )
        stage2_id = await self.create_element("Mux", x + (3 * HORIZONTAL_GATE_SPACING), y, "stage2")
        out_id = await self.create_element("Led", x + (4.5 * HORIZONTAL_GATE_SPACING), y, "Out")
        if data is None or sel is None or stage1_id is None or stage2_id is None or out_id is None:
            return False

        if not await self.connect_all(
            (data[2], (stage1_id, "In0")),
            (data[1], (stage1_id, "In1")),
            (sel[1], (stage1_id, "S0")),
            (stage1_id, (stage2_id, "In0")),
            (data[0], (stage2_id, "In1")),
            (sel[0], (stage2_id, "S0")),
            (stage2_id, out_id),
        ):
            return False

        return await self.save_component("level2_priority_mux_3to1")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await PriorityMux3to1Builder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Priority Mux 3-to-1 IC")))
