#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 5-way ALU Result Selector IC (1-bit)

Inputs: Result[0..4] (one bit from each of 5 operations), ALUOp[0..2]
Output: Out (the bit of the operation picked by ALUOp)

Circuit: 2-to-1 multiplexers in three levels
- Level 1: Result[0] or Result[1], and Result[2] or Result[3], chosen by ALUOp[0]
- Level 2: one of those two, chosen by ALUOp[1]
- Level 3: level 2 or Result[4], chosen by ALUOp[2]

ALUOp[2]=1 selects Result[4] whatever ALUOp[1] and ALUOp[0] are, so operations
101 to 111 do too.

Usage:
    python create_level3_alu_selector_5way.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ALUSelector5wayBuilder(ICBuilderBase):
    """Builder for 5-way ALU Result Selector IC"""

    async def create(self) -> bool:
        """Create the 5-way ALU Result Selector IC"""
        await self.begin_build("ALU Selector 5-way")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_rows("InputSwitch", x, y, [bus("Result", 5), bus("ALUOp", 3)])
        if inputs is None:
            return False

        # The label of a multiplexer IC is written sideways and hangs below its
        # body, so ICs above each other need more than one step.
        mux_y = y + (2.5 * VERTICAL_STAGE_SPACING)
        low_id = await self.instantiate_ic("level2_mux_2to1", x, mux_y, "low")
        high_id = await self.instantiate_ic("level2_mux_2to1", x, mux_y + (2 * VERTICAL_STAGE_SPACING), "high")
        pair_id = await self.instantiate_ic(
            "level2_mux_2to1", x + (1.5 * HORIZONTAL_GATE_SPACING), mux_y + VERTICAL_STAGE_SPACING, "pair"
        )
        last_id = await self.instantiate_ic(
            "level2_mux_2to1", x + (3 * HORIZONTAL_GATE_SPACING), mux_y + VERTICAL_STAGE_SPACING, "last"
        )
        out_id = await self.create_element(
            "Led", x + (4.5 * HORIZONTAL_GATE_SPACING), mux_y + VERTICAL_STAGE_SPACING, "Out"
        )
        if low_id is None or high_id is None or pair_id is None or last_id is None or out_id is None:
            return False

        if not await self.connect_all(
            (inputs["Result[0]"], (low_id, "Data[0]")),
            (inputs["Result[1]"], (low_id, "Data[1]")),
            (inputs["ALUOp[0]"], (low_id, "Sel[0]")),
            (inputs["Result[2]"], (high_id, "Data[0]")),
            (inputs["Result[3]"], (high_id, "Data[1]")),
            (inputs["ALUOp[0]"], (high_id, "Sel[0]")),
            ((low_id, "Out"), (pair_id, "Data[0]")),
            ((high_id, "Out"), (pair_id, "Data[1]")),
            (inputs["ALUOp[1]"], (pair_id, "Sel[0]")),
            ((pair_id, "Out"), (last_id, "Data[0]")),
            (inputs["Result[4]"], (last_id, "Data[1]")),
            (inputs["ALUOp[2]"], (last_id, "Sel[0]")),
            ((last_id, "Out"), out_id),
        ):
            return False

        return await self.save_component("level3_alu_selector_5way")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ALUSelector5wayBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "ALU Selector 5-way IC")))
