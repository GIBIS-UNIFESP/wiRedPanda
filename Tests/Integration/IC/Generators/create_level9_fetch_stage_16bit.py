#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 16-bit Fetch Stage IC

The fetch stage of the 16-bit CPU: the program counter, the program memory and the
instruction register. It works like level8_fetch_stage, with words twice as wide.

Inputs:
  Clock
  Reset (clears PC and the instruction register at once; active HIGH. The program
         is kept)
  PCLoadValue[0..7]
  PCLoad (jump: PC becomes PCLoadValue on the next clock edge)
  PCInc (PC becomes PC + 1 on the next clock edge)
  InstrLoad (stores RawInstr in the instruction register on the next clock edge)
  ProgAddr[0..7], ProgData[0..15]
  ProgWrite (stores ProgData at ProgAddr on the next clock edge)

Outputs:
  PC[0..7]
  RawInstr[0..15] (the word at PC, straight from the memory. While ProgWrite is
                   on, the word at ProgAddr)
  Instruction[0..15] (the word in the instruction register)
  OpCode[0..4] = Instruction[11..15]
  DestReg[0..4] = Instruction[6..10]
  SrcBits[0..5] = Instruction[0..5]

A CPU that executes a word in the cycle that fetches it uses RawInstr, and one
that takes more cycles uses the instruction register.

Circuit:
  - level7_cpu_program_counter_8bit
  - level4_bus_mux_8bit addresses the memory with PC or, while ProgWrite is on,
    with ProgAddr
  - Two level7_instruction_memory_interface, one for each byte of a word, hold 64
    words, so PC wraps to the first one after 64 instructions
  - Two level6_register_8bit are the instruction register

Usage:
    python create_level9_fetch_stage_16bit.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class FetchStage16bitBuilder(ICBuilderBase):
    """Builder for 16-bit Fetch Stage IC"""

    async def create(self) -> bool:
        """Create the 16-bit Fetch Stage IC"""
        await self.begin_build("16-bit Fetch Stage")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [
                ("level7_cpu_program_counter_8bit", "ProgramCounter"),
                ("level4_bus_mux_8bit", "AddressMux"),
                ("level7_instruction_memory_interface", "ProgramMemory_Low"),
                ("level7_instruction_memory_interface", "ProgramMemory_High"),
                ("level6_register_8bit", "InstructionRegister_Low"),
                ("level6_register_8bit", "InstructionRegister_High"),
            ],
        )
        if row is None:
            return False
        pc_id, mux_id, *memories, register_low_id, register_high_id = row.ids
        registers = [register_low_id, register_high_id]
        input_rows = [
            bus("PCLoadValue", 8),
            ["PCLoad", "PCInc", "InstrLoad"],
            bus("ProgAddr", 8),
            bus("ProgData", 16),
            ["ProgWrite"],
        ]
        inputs = await self.create_clocked_inputs(x, row.above - (len(input_rows) * VERTICAL_STAGE_SPACING), input_rows)
        outputs = await self.create_rows(
            "Led",
            x,
            row.below,
            [
                bus("PC", 8),
                bus("RawInstr", 16),
                bus("Instruction", 16),
                bus("OpCode", 5),
                bus("DestReg", 5),
                bus("SrcBits", 6),
            ],
        )
        if inputs is None or outputs is None:
            return False

        if not await self.connect_all(
            *((inputs["Clock"], (ic_id, "Clock")) for ic_id in (pc_id, *memories, *registers)),
            *((inputs["Reset"], (ic_id, "Reset")) for ic_id in (pc_id, *registers)),
            *((inputs["InstrLoad"], (register_id, "WriteEnable")) for register_id in registers),
            *((inputs["ProgWrite"], (memory_id, "WriteEnable")) for memory_id in memories),
            (inputs["PCLoad"], (pc_id, "Load")),
            (inputs["PCInc"], (pc_id, "Inc")),
            (inputs["ProgWrite"], (mux_id, "Sel")),
        ):
            return False
        for bit in range(8):
            if not await self.connect_all(
                (inputs[f"PCLoadValue[{bit}]"], (pc_id, f"LoadValue[{bit}]")),
                ((pc_id, f"PC[{bit}]"), outputs[f"PC[{bit}]"]),
                ((pc_id, f"PC[{bit}]"), (mux_id, f"In0[{bit}]")),
                (inputs[f"ProgAddr[{bit}]"], (mux_id, f"In1[{bit}]")),
                *(((mux_id, f"Out[{bit}]"), (memory_id, f"Address[{bit}]")) for memory_id in memories),
            ):
                return False
        fields = bus("SrcBits", 6) + bus("DestReg", 5) + bus("OpCode", 5)
        for bit in range(16):
            memory_id = memories[bit // 8]
            register_id = registers[bit // 8]
            if not await self.connect_all(
                (inputs[f"ProgData[{bit}]"], (memory_id, f"DataIn[{bit % 8}]")),
                ((memory_id, f"Instruction[{bit % 8}]"), outputs[f"RawInstr[{bit}]"]),
                ((memory_id, f"Instruction[{bit % 8}]"), (register_id, f"Data[{bit % 8}]")),
                ((register_id, f"Q[{bit % 8}]"), outputs[f"Instruction[{bit}]"]),
                ((register_id, f"Q[{bit % 8}]"), outputs[fields[bit]]),
            ):
                return False

        return await self.save_component("level9_fetch_stage_16bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await FetchStage16bitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "16-bit Fetch Stage IC")))
