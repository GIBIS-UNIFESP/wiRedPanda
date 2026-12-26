#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Fetch Stage IC

The fetch stage of the 8-bit CPUs: the program counter, the program memory and the
instruction register.

Inputs:
  Clock
  Reset (clears PC and the instruction register at once; active HIGH. The program
         is kept)
  PCLoadValue[0..7]
  PCLoad (jump: PC becomes PCLoadValue on the next clock edge)
  PCInc (PC becomes PC + 1 on the next clock edge)
  InstrLoad (stores RawInstr in the instruction register on the next clock edge)
  ProgAddr[0..7], ProgData[0..7]
  ProgWrite (stores ProgData at ProgAddr on the next clock edge)

Outputs:
  PC[0..7]
  RawInstr[0..7] (the word at PC, straight from the memory. While ProgWrite is on,
                  the word at ProgAddr)
  Instruction[0..7] (the word in the instruction register)
  OpCode[0..4] = Instruction[3..7]
  RegisterAddr[0..2] = Instruction[0..2]

A CPU that executes a word in the cycle that fetches it uses RawInstr, and one
that takes more cycles uses the instruction register.

Circuit:
  - level7_cpu_program_counter_8bit
  - level4_bus_mux_8bit addresses the memory with PC or, while ProgWrite is on,
    with ProgAddr
  - level7_instruction_memory_interface holds 64 words, so PC wraps to the first
    one after 64 instructions
  - level7_instruction_register_8bit

Usage:
    python create_level8_fetch_stage.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class FetchStageBuilder(ICBuilderBase):
    """Builder for Fetch Stage IC"""

    async def create(self) -> bool:
        """Create the Fetch Stage IC"""
        await self.begin_build("Fetch Stage")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [
                ("level7_cpu_program_counter_8bit", "ProgramCounter"),
                ("level4_bus_mux_8bit", "AddressMux"),
                ("level7_instruction_memory_interface", "ProgramMemory"),
                ("level7_instruction_register_8bit", "InstructionRegister"),
            ],
        )
        if row is None:
            return False
        pc_id, mux_id, memory_id, register_id = row.ids
        input_rows = [
            bus("PCLoadValue", 8),
            ["PCLoad", "PCInc", "InstrLoad"],
            bus("ProgAddr", 8),
            bus("ProgData", 8),
            ["ProgWrite"],
        ]
        inputs = await self.create_clocked_inputs(x, row.above - (len(input_rows) * VERTICAL_STAGE_SPACING), input_rows)
        register_outputs = [*bus("Instruction", 8), *bus("OpCode", 5), *bus("RegisterAddr", 3)]
        outputs = await self.create_rows(
            "Led",
            x,
            row.below,
            [bus("PC", 8), bus("RawInstr", 8), bus("Instruction", 8), bus("OpCode", 5), bus("RegisterAddr", 3)],
        )
        if inputs is None or outputs is None:
            return False

        if not await self.connect_all(
            *((inputs["Clock"], (ic_id, "Clock")) for ic_id in (pc_id, memory_id, register_id)),
            *((inputs["Reset"], (ic_id, "Reset")) for ic_id in (pc_id, register_id)),
            (inputs["PCLoad"], (pc_id, "Load")),
            (inputs["PCInc"], (pc_id, "Inc")),
            (inputs["InstrLoad"], (register_id, "Load")),
            (inputs["ProgWrite"], (mux_id, "Sel")),
            (inputs["ProgWrite"], (memory_id, "WriteEnable")),
        ):
            return False
        for bit in range(8):
            if not await self.connect_all(
                (inputs[f"PCLoadValue[{bit}]"], (pc_id, f"LoadValue[{bit}]")),
                ((pc_id, f"PC[{bit}]"), outputs[f"PC[{bit}]"]),
                ((pc_id, f"PC[{bit}]"), (mux_id, f"In0[{bit}]")),
                (inputs[f"ProgAddr[{bit}]"], (mux_id, f"In1[{bit}]")),
                ((mux_id, f"Out[{bit}]"), (memory_id, f"Address[{bit}]")),
                (inputs[f"ProgData[{bit}]"], (memory_id, f"DataIn[{bit}]")),
                ((memory_id, f"Instruction[{bit}]"), outputs[f"RawInstr[{bit}]"]),
                ((memory_id, f"Instruction[{bit}]"), (register_id, f"Data[{bit}]")),
            ):
                return False
        for name in register_outputs:
            if not await self.connect(register_id, outputs[name], source_port_label=name):
                return False

        return await self.save_component("level8_fetch_stage")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await FetchStageBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Fetch Stage IC")))
