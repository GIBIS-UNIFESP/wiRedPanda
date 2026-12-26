#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Parallel-In Serial-Out (PISO) Shift Register IC

Inputs: Clock, Load, Data[0..3]
Outputs: SerialOut

On the rising clock edge:
- Load=1: the four bits of Data are stored
- Load=0: the bits move one place towards SerialOut, and a 0 comes in at the other
  end. Data[0] comes out first, and Data[3] last

Circuit:
- 4 level1_d_flip_flop in a chain: FF3 -> FF2 -> FF1 -> FF0 -> SerialOut
- level4_bus_mux_4bit gives them the bit of the flip-flop before (Load=0) or
  Data (Load=1)

Usage:
    python create_level4_shift_register_piso.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ShiftRegisterPISOBuilder(ICBuilderBase):
    """Builder for Parallel-In Serial-Out Shift Register IC"""

    async def create(self) -> bool:
        """Create the PISO Shift Register IC"""
        await self.begin_build("PISO Shift Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 50.0
        column = 2 * HORIZONTAL_GATE_SPACING
        inputs = await self.create_column("InputSwitch", x, y, ["Clock", "Load", *bus("Data", 4)])
        mux_id = await self.instantiate_ic("level4_bus_mux_4bit", x + column, y + VERTICAL_STAGE_SPACING, "LoadMux")
        gnd_id = await self.create_element("InputGnd", x + column, y + (5 * VERTICAL_STAGE_SPACING), "Gnd")
        # Keeps the flip-flops' active-low Preset and Clear inactive
        vcc_id = await self.create_element("InputVcc", x + (2 * column), y + (5 * VERTICAL_STAGE_SPACING), "Vcc")
        serial_out_id = await self.create_element("Led", x + (3 * column), y, "SerialOut")
        if inputs is None or mux_id is None or gnd_id is None or vcc_id is None or serial_out_id is None:
            return False
        clock_id, load_id, *data = inputs

        ffs = []
        for bit in range(4):
            ff_id = await self.instantiate_ic(
                "level1_d_flip_flop", x + (2 * column), y + (bit * VERTICAL_STAGE_SPACING), f"FF{bit}"
            )
            if ff_id is None:
                return False
            ffs.append(ff_id)

        shifted = [*((ff_id, "Q") for ff_id in ffs[1:]), gnd_id]
        for bit in range(4):
            if not await self.connect_all(
                (shifted[bit], (mux_id, f"In0[{bit}]")),
                (data[bit], (mux_id, f"In1[{bit}]")),
                ((mux_id, f"Out[{bit}]"), (ffs[bit], "D")),
                (clock_id, (ffs[bit], "Clock")),
                (vcc_id, (ffs[bit], "Preset")),
                (vcc_id, (ffs[bit], "Clear")),
            ):
                return False
        if not await self.connect_all((load_id, (mux_id, "Sel")), ((ffs[0], "Q"), serial_out_id)):
            return False

        return await self.save_component("level4_shift_register_piso")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ShiftRegisterPISOBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "PISO Shift Register IC")))
