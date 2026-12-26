#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Decode Stage IC

Turns the operation code of an instruction into the control signals of the CPU.

Inputs:
  OpCode[0..4]

Outputs:
  ALUOp[0..2] (operation for the ALU)
  RegWrite (the instruction writes a register)
  MemRead (it reads the data memory)
  MemWrite (it writes the data memory)
  Op[0..31] (one output per operation code; only the current one is 1)

Instruction set (OpCode[4:3] picks the class, OpCode[2:0] the ALU operation):
  00xxx: ALU operation, result written to a register
    000 ADD, 001 SUB, 010 AND, 011 OR, 100 XOR, 101 NOT, 110 SHL, 111 SHR
  01xxx: same as 00xxx (OpCode[3] only matters for memory instructions)
  10xxx: Load, memory word written to a register
  11xxx: Store, register written to memory

Circuit:
  ALUOp    = OpCode[0..2]
  MemRead  = OpCode[4] AND NOT OpCode[3]
  MemWrite = OpCode[4] AND OpCode[3]
  RegWrite = NOT MemWrite (every instruction but Store writes a register)
  Op       = level2_decoder_5to32 of OpCode

Usage:
    python create_level8_decode_stage.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class DecodeStageBuilder(ICBuilderBase):
    """Builder for Decode Stage IC"""

    async def create(self) -> bool:
        """Create the Decode Stage IC"""
        await self.begin_build("Decode Stage")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level2_decoder_5to32", "Decoder")])
        if row is None:
            return False
        decoder_id = row.ids[0]
        inputs = await self.create_rows("InputSwitch", x, row.above, [bus("OpCode", 5)])
        op = bus("Op", 32)
        outputs = await self.create_rows(
            "Led",
            x,
            row.below,
            [bus("ALUOp", 3), ["RegWrite", "MemRead", "MemWrite"], op[:8], op[8:16], op[16:24], op[24:]],
        )
        gates_x = row.right
        gates = await self.create_elements(
            [
                ("Not", gates_x, 0.0, "not_op3"),
                ("And", gates_x + (1.5 * HORIZONTAL_GATE_SPACING), 0.0, "is_load"),
                ("And", gates_x, VERTICAL_STAGE_SPACING, "is_store"),
                ("Not", gates_x + (1.5 * HORIZONTAL_GATE_SPACING), VERTICAL_STAGE_SPACING, "not_store"),
            ]
        )
        if inputs is None or outputs is None or gates is None:
            return False
        not_op3_id, mem_read_id, mem_write_id, reg_write_id = gates

        if not await self.connect_all(
            (inputs["OpCode[3]"], not_op3_id),
            (inputs["OpCode[4]"], mem_read_id),
            (not_op3_id, (mem_read_id, 1)),
            (inputs["OpCode[4]"], mem_write_id),
            (inputs["OpCode[3]"], (mem_write_id, 1)),
            (mem_write_id, reg_write_id),
            (reg_write_id, outputs["RegWrite"]),
            (mem_read_id, outputs["MemRead"]),
            (mem_write_id, outputs["MemWrite"]),
        ):
            return False
        for bit in range(3):
            if not await self.connect(inputs[f"OpCode[{bit}]"], outputs[f"ALUOp[{bit}]"]):
                return False
        for bit in range(5):
            if not await self.connect(inputs[f"OpCode[{bit}]"], decoder_id, target_port_label=f"Addr[{bit}]"):
                return False
        for code in range(32):
            if not await self.connect(decoder_id, outputs[f"Op[{code}]"], source_port_label=f"Out[{code}]"):
                return False

        return await self.save_component("level8_decode_stage")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await DecodeStageBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Decode Stage IC")))
