#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Stack Memory Interface IC

A stack pointer and a 64-word memory that can also be addressed directly.

Inputs:
  SPLoadValue[0..7]
  SPLoad (SP becomes SPLoadValue on the next clock edge)
  SPPush (SP becomes SP - 1 on the next clock edge)
  SPPop (SP becomes SP + 1 on the next clock edge)
  SPReset (SP becomes 0xFF at once; the memory keeps its contents)
  Address[0..7] (used when AddressSelect=0)
  AddressSelect (0 = Address, 1 = SP)
  DataIn[0..7]
  MemWrite (stores DataIn at FinalAddress on the next clock edge)
  Clock

Outputs:
  SP[0..7]
  DataOut[0..7] (the word at FinalAddress, at any time)
  FinalAddress[0..7] (Address or SP). The memory holds 64 words, so its bits 6
                     and 7 are not decoded and addresses wrap modulo 64

SP is the address of the value pushed last. With AddressSelect=1:
- to push, lower SP with SPPush, and then store the value with MemWrite
- to pop, read the value from DataOut, and then raise SP with SPPop

Circuit:
- level6_stack_pointer_8bit
- level4_bus_mux_8bit picks Address or SP
- level6_ram_64x8

Usage:
    python create_level6_stack_memory_interface.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class StackMemoryInterfaceBuilder(ICBuilderBase):
    """Builder for Stack Memory Interface IC"""

    async def create(self) -> bool:
        """Create the Stack Memory Interface IC"""
        await self.begin_build("Stack Memory Interface")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [
                ("level6_stack_pointer_8bit", "StackPointer"),
                ("level4_bus_mux_8bit", "AddressMux"),
                ("level6_ram_64x8", "StackRAM"),
            ],
        )
        if row is None:
            return False
        sp_id, mux_id, ram_id = row.ids
        input_rows = [
            bus("SPLoadValue", 8),
            ["SPLoad", "SPPush", "SPPop", "SPReset"],
            bus("Address", 8),
            ["AddressSelect"],
            bus("DataIn", 8),
            ["MemWrite", "Clock"],
        ]
        inputs = await self.create_rows(
            "InputSwitch", x, row.above - ((len(input_rows) - 1) * VERTICAL_STAGE_SPACING), input_rows
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("SP", 8), bus("DataOut", 8), bus("FinalAddress", 8)])
        # The memory is never cleared
        gnd_id = await self.create_element("InputGnd", row.right, 0.0, "Gnd")
        if inputs is None or outputs is None or gnd_id is None:
            return False

        if not await self.connect_all(
            (inputs["SPLoad"], (sp_id, "Load")),
            (inputs["SPPush"], (sp_id, "Push")),
            (inputs["SPPop"], (sp_id, "Pop")),
            (inputs["SPReset"], (sp_id, "Reset")),
            (inputs["Clock"], (sp_id, "Clock")),
            (inputs["AddressSelect"], (mux_id, "Sel")),
            (inputs["MemWrite"], (ram_id, "WriteEnable")),
            (inputs["Clock"], (ram_id, "Clock")),
            (gnd_id, (ram_id, "Reset")),
        ):
            return False
        for bit in range(8):
            if not await self.connect_all(
                (inputs[f"SPLoadValue[{bit}]"], (sp_id, f"LoadValue[{bit}]")),
                (inputs[f"Address[{bit}]"], (mux_id, f"In0[{bit}]")),
                ((sp_id, f"SP[{bit}]"), (mux_id, f"In1[{bit}]")),
                (inputs[f"DataIn[{bit}]"], (ram_id, f"DataIn[{bit}]")),
                ((sp_id, f"SP[{bit}]"), outputs[f"SP[{bit}]"]),
                ((ram_id, f"DataOut[{bit}]"), outputs[f"DataOut[{bit}]"]),
                ((mux_id, f"Out[{bit}]"), outputs[f"FinalAddress[{bit}]"]),
            ):
                return False
        for bit in range(6):
            if not await self.connect_all(((mux_id, f"Out[{bit}]"), (ram_id, f"Address[{bit}]"))):
                return False

        return await self.save_component("level6_stack_memory_interface")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await StackMemoryInterfaceBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Stack Memory Interface IC")))
