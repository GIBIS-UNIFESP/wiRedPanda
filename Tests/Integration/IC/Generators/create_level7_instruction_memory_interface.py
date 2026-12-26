#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Instruction Memory Interface IC

The program memory of the CPUs: 64 words of 8 bits.

Inputs:
  Address[0..7] (the memory holds 64 words, so bits 6 and 7 are not decoded and
                 addresses wrap modulo 64)
  DataIn[0..7] (word to store)
  WriteEnable (stores DataIn at Address on the next clock edge)
  Clock (only used to write)

Outputs:
  Instruction[0..7] (the word at Address, at any time)

Circuit: one level6_ram_64x8. Its Reset is tied low, so that resetting the CPU
doesn't erase the program.

Usage:
    python create_level7_instruction_memory_interface.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class InstructionMemoryInterfaceBuilder(ICBuilderBase):
    """Builder for Instruction Memory Interface IC"""

    async def create(self) -> bool:
        """Create the Instruction Memory Interface IC"""
        await self.begin_build("Instruction Memory Interface")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level6_ram_64x8", "InstructionMemory")])
        if row is None:
            return False
        ram_id = row.ids[0]
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - (2 * VERTICAL_STAGE_SPACING),
            [bus("Address", 8), bus("DataIn", 8), ["WriteEnable", "Clock"]],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("Instruction", 8)])
        gnd_id = await self.create_element("InputGnd", row.right, 0.0, "Gnd")
        if inputs is None or outputs is None or gnd_id is None:
            return False

        if not await self.connect(gnd_id, ram_id, target_port_label="Reset"):
            return False
        for name in [*bus("Address", 6), *bus("DataIn", 8), "WriteEnable", "Clock"]:
            if not await self.connect(inputs[name], ram_id, target_port_label=name):
                return False
        for bit in range(8):
            if not await self.connect(ram_id, outputs[f"Instruction[{bit}]"], source_port_label=f"DataOut[{bit}]"):
                return False

        return await self.save_component("level7_instruction_memory_interface")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await InstructionMemoryInterfaceBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Instruction Memory Interface IC")))
