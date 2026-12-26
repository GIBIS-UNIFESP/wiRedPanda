#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 1-bit Register IC

Inputs: Data, Clock, WriteEnable, Reset (asynchronous, active HIGH)
Outputs: Q, Q_bar

Circuit:
- A D flip-flop stores the bit
- A 2-to-1 multiplexer feeds it Data when WriteEnable=1, or its own Q, which
  holds the value, when WriteEnable=0
- Reset clears the flip-flop through a NOT gate, without a clock edge

Usage:
    python create_level3_register_1bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder


class Register1BitBuilder(ICBuilderBase):
    """Builder for 1-bit Register IC"""

    async def create(self) -> bool:
        """Create the 1-bit Register IC"""
        await self.begin_build("1-bit Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, ["Data", "Clock", "WriteEnable", "Reset"])
        logic_x = x + (1.5 * HORIZONTAL_GATE_SPACING)
        logic = await self.create_elements(
            [
                ("Mux", logic_x, y, "write_mux"),
                ("Not", logic_x, y + (3 * VERTICAL_STAGE_SPACING), "not_reset"),
                # Keeps the flip-flop's active-low ~Preset inactive
                ("InputVcc", logic_x, y + (2 * VERTICAL_STAGE_SPACING), "Vcc"),
                ("DFlipFlop", x + (3 * HORIZONTAL_GATE_SPACING), y + VERTICAL_STAGE_SPACING, "storage"),
            ]
        )
        outputs = await self.create_column("Led", x + (4.5 * HORIZONTAL_GATE_SPACING), y, ["Q", "Q_bar"])
        if inputs is None or logic is None or outputs is None:
            return False
        mux_id, not_reset_id, vcc_id, dff_id = logic
        data_id, clock_id, write_enable_id, reset_id = inputs

        if not await self.connect_all(
            ((dff_id, "Q"), (mux_id, "In0")),
            (data_id, (mux_id, "In1")),
            (write_enable_id, (mux_id, "S0")),
            (mux_id, (dff_id, "Data")),
            (clock_id, (dff_id, "Clock")),
            (vcc_id, (dff_id, "~Preset")),
            (reset_id, not_reset_id),
            (not_reset_id, (dff_id, "~Clear")),
            ((dff_id, "Q"), outputs[0]),
            ((dff_id, "~Q"), outputs[1]),
        ):
            return False

        return await self.save_component("level3_register_1bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await Register1BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "1-bit Register IC")))
