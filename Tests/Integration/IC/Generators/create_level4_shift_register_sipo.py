#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Serial-In Parallel-Out (SIPO) Shift Register IC

Inputs: Clock, SerialIn
Outputs: Q[0..3]

On the rising clock edge, SerialIn is stored in Q[0], and the other bits move from
Q[0] towards Q[3]. After four clocks, Q[3] is the bit that came in first.

Circuit: 4 level1_d_flip_flop in a chain, SerialIn -> FF0 -> FF1 -> FF2 -> FF3

Usage:
    python create_level4_shift_register_sipo.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder


class ShiftRegisterSIPOBuilder(ICBuilderBase):
    """Builder for Serial-In Parallel-Out Shift Register IC"""

    async def create(self) -> bool:
        """Create the SIPO Shift Register IC"""
        await self.begin_build("SIPO Shift Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, ["Clock", "SerialIn"])
        # Keeps the flip-flops' active-low Preset and Clear inactive
        vcc_id = await self.create_element("InputVcc", x, y + (2 * VERTICAL_STAGE_SPACING), "Vcc")
        if inputs is None or vcc_id is None:
            return False
        clock_id, serial_in_id = inputs

        before: int | tuple[int, str] = serial_in_id
        for bit in range(4):
            column_x = x + ((bit + 1.5) * HORIZONTAL_GATE_SPACING)
            ff_id = await self.instantiate_ic("level1_d_flip_flop", column_x, y, f"FF{bit}")
            led_id = await self.create_element("Led", column_x, y + (2 * VERTICAL_STAGE_SPACING), f"Q[{bit}]")
            if ff_id is None or led_id is None:
                return False
            if not await self.connect_all(
                (before, (ff_id, "D")),
                (clock_id, (ff_id, "Clock")),
                (vcc_id, (ff_id, "Preset")),
                (vcc_id, (ff_id, "Clear")),
                ((ff_id, "Q"), led_id),
            ):
                return False
            before = (ff_id, "Q")

        return await self.save_component("level4_shift_register_sipo")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ShiftRegisterSIPOBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "SIPO Shift Register IC")))
