#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Register IC

Inputs: Data[0..3], Clock, WriteEnable, Reset (asynchronous, active HIGH)
Outputs: Q[0..3]

Behavior:
- Reset=1: Q is 0, without a clock edge and whatever the other inputs are
- WriteEnable=1: Data is stored on the rising clock edge
- WriteEnable=0: Q holds its value

Circuit:
- 4 D flip-flops store the value
- level4_bus_mux_4bit feeds them Data (WriteEnable=1) or their own Q (WriteEnable=0)
- Reset clears the flip-flops through a NOT gate

Usage:
    python create_level4_register_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class Register4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Register IC"""

    async def create(self) -> bool:
        """Create the 4-bit Register IC"""
        await self.begin_build("4-bit Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        data = await self.create_column("InputSwitch", x, y, bus("Data", 4))
        controls = await self.create_column(
            "InputSwitch", x, y + (4 * VERTICAL_STAGE_SPACING), ["Clock", "WriteEnable", "Reset"]
        )
        logic_x = x + (1.5 * HORIZONTAL_GATE_SPACING)
        mux_id = await self.instantiate_ic(
            "level4_bus_mux_4bit", logic_x, y + (1.5 * VERTICAL_STAGE_SPACING), "WriteMux"
        )
        not_reset_id = await self.create_element("Not", logic_x, y + (6 * VERTICAL_STAGE_SPACING), "not_reset")
        ff_x = logic_x + (2 * HORIZONTAL_GATE_SPACING)
        ffs = await self.create_column("DFlipFlop", ff_x, y, [f"FF{bit}" for bit in range(4)])
        # Keeps the flip-flops' active-low ~Preset inactive
        vcc_id = await self.create_element("InputVcc", logic_x, y + (5 * VERTICAL_STAGE_SPACING), "Vcc")
        outputs = await self.create_column("Led", ff_x + (1.5 * HORIZONTAL_GATE_SPACING), y, bus("Q", 4))
        if mux_id is None or not_reset_id is None or vcc_id is None:
            return False
        if data is None or controls is None or ffs is None or outputs is None:
            return False
        clock_id, write_enable_id, reset_id = controls

        if not await self.connect_all((write_enable_id, (mux_id, "Sel")), (reset_id, not_reset_id)):
            return False
        for bit in range(4):
            if not await self.connect_all(
                ((ffs[bit], "Q"), (mux_id, f"In0[{bit}]")),
                (data[bit], (mux_id, f"In1[{bit}]")),
                ((mux_id, f"Out[{bit}]"), (ffs[bit], "Data")),
                (clock_id, (ffs[bit], "Clock")),
                (vcc_id, (ffs[bit], "~Preset")),
                (not_reset_id, (ffs[bit], "~Clear")),
                ((ffs[bit], "Q"), outputs[bit]),
            ):
                return False

        return await self.save_component("level4_register_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await Register4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Register IC")))
