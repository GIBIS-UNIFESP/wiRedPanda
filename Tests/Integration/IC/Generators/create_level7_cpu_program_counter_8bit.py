#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create CPU Program Counter IC

The program counter as the fetch stages use it: the 8-bit program counter without
its PC + 1 output.

Inputs:
  LoadValue[0..7]
  Load (jump: PC becomes LoadValue on the next clock edge)
  Inc (PC becomes PC + 1 on the next clock edge)
  Reset (PC becomes 0 at once, without a clock edge; active HIGH)
  Clock

Outputs:
  PC[0..7] (address of the current instruction)

Circuit: one level6_program_counter_8bit_arithmetic

Usage:
    python create_level7_cpu_program_counter_8bit.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class CPUProgramCounter8BitBuilder(ICBuilderBase):
    """Builder for CPU Program Counter IC"""

    async def create(self) -> bool:
        """Create the CPU Program Counter IC"""
        await self.begin_build("CPU Program Counter 8-bit")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        controls = ["Load", "Inc", "Reset", "Clock"]
        row = await self.create_ic_row(x, 0.0, [("level6_program_counter_8bit_arithmetic", "Counter")])
        if row is None:
            return False
        counter_id = row.ids[0]
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - VERTICAL_STAGE_SPACING, [bus("LoadValue", 8), controls]
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("PC", 8)])
        if inputs is None or outputs is None:
            return False

        for name, input_id in inputs.items():
            if not await self.connect(input_id, counter_id, target_port_label=name):
                return False
        for name, output_id in outputs.items():
            if not await self.connect(counter_id, output_id, source_port_label=name):
                return False

        return await self.save_component("level7_cpu_program_counter_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CPUProgramCounter8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "CPU Program Counter IC")))
