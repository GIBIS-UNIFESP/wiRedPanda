#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Clock-Gated Decoder IC

Turns the clock into 8 separate clocks, of which only the addressed one runs.
It clocks one register out of 8, for register files made of level6_register_8bit.

Inputs: Addr[0..2], WriteEnable, Clock
Outputs: Out[0..7]

Out[Addr] follows Clock while WriteEnable=1. The other outputs, and all of them
while WriteEnable=0, stay at 0.

Circuit:
- level2_decoder_3to8 decodes Addr, with WriteEnable as its Enable
- 8 AND gates combine its outputs with Clock

Usage:
    python create_level5_clock_gated_decoder.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ClockGatedDecoderBuilder(ICBuilderBase):
    """Builder for Clock-Gated Decoder IC"""

    async def create(self) -> bool:
        """Create the Clock-Gated Decoder IC"""
        await self.begin_build("Clock-Gated Decoder 3-to-8")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, [*bus("Addr", 3), "WriteEnable", "Clock"])
        decoder_id = await self.instantiate_ic(
            "level2_decoder_3to8", x + (2 * HORIZONTAL_GATE_SPACING), y + (3 * VERTICAL_STAGE_SPACING), "Decoder"
        )
        gates = await self.create_column(
            "And", x + (4 * HORIZONTAL_GATE_SPACING), y, [f"gated_clock{line}" for line in range(8)]
        )
        outputs = await self.create_column("Led", x + (6 * HORIZONTAL_GATE_SPACING), y, bus("Out", 8))
        if inputs is None or decoder_id is None or gates is None or outputs is None:
            return False
        *address, write_enable_id, clock_id = inputs

        if not await self.connect(write_enable_id, decoder_id, target_port_label="Enable"):
            return False
        for bit in range(3):
            if not await self.connect(address[bit], decoder_id, target_port_label=f"Addr[{bit}]"):
                return False
        for line in range(8):
            if not await self.connect_all(
                ((decoder_id, f"Out[{line}]"), gates[line]), (clock_id, (gates[line], 1)), (gates[line], outputs[line])
            ):
                return False

        return await self.save_component("level5_clock_gated_decoder")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ClockGatedDecoderBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Clock-Gated Decoder IC")))
