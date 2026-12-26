#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 16-bit RISC CPU IC

A complete 16-bit CPU with 32 registers that executes one instruction per clock
cycle.

Inputs:
  Clock
  Reset (sets PC to 0 and clears the data memory at once; active HIGH. The program
         and the registers are kept)
  ProgAddr[0..7], ProgData[0..15]
  ProgWrite (stores ProgData at ProgAddr of the program memory on the next clock
             edge)
  RegProgAddr[0..4], RegProgData[0..15]
  RegProgWrite (stores RegProgData in register RegProgAddr on the next clock edge)

  The CPU stands still while Reset, ProgWrite or RegProgWrite is on: PC, the
  registers and the data memory only change as those inputs say. So a program can
  be loaded or changed at any time, and Reset starts it from address 0.

Outputs:
  PC[0..7] (address of the instruction being executed)
  Instruction[0..15] (the instruction being executed)
  OpCode[0..4] = Instruction[11..15]
  Result[0..15] (result of the ALU, or the word that a Load reads)
  Zero, Sign (flags of the ALU, for every instruction)

  All outputs describe the same instruction, the one at PC. It takes effect
  (register or memory write, PC + 1) on the next rising clock edge. While ProgWrite
  is on, they describe the word at ProgAddr instead, and it does not take effect.

Instructions:
  Bits 11 to 15: OpCode
  Bits 6 to 10: Rd, one of the 32 registers. It is the first operand and also where
                the result goes
  Bits 0 to 5: Imm, an unsigned number or a data memory address

  00ooo or 01ooo: Rd = Rd op Imm, where ooo is
    000 ADD, 001 SUB, 010 AND, 011 OR, 100 XOR, 101 NOT, 110 SHL, 111 SHR
    (the last three only use Rd)
  10xxx: Load, Rd = Memory[Imm]
  11xxx: Store, Memory[Imm] = Rd

  The program memory holds 64 words: a program has up to 64 instructions and
  starts over after address 63, because there are no jumps. The data memory also
  holds 64 words, all of them reached by Imm.

Circuit:
  - level9_fetch_stage_16bit. The word at PC goes straight from the program memory
    to the decode stage. The instruction register of the fetch stage, which is one
    cycle behind, is not used
  - level8_decode_stage, the same as in the 8-bit CPUs: OpCode is the same
  - level7_alu_16bit
  - level9_memory_stage_16bit
  - level9_register_file_32x16. It has one read port, because the second operand is
    always Imm
  - Two level4_bus_mux_8bit write the register file from the memory stage or from
    RegProgData, and a multiplexer per address bit picks Rd or RegProgAddr

Usage:
    python create_level9_cpu_16bit_risc.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class CPU16BitRISCBuilder(ICBuilderBase):
    """Builder for 16-bit RISC CPU IC"""

    async def create(self) -> bool:
        """Create the 16-bit RISC CPU IC"""
        await self.begin_build("16-bit RISC CPU")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [
                ("level9_fetch_stage_16bit", "Fetch"),
                ("level8_decode_stage", "Decode"),
                ("level7_alu_16bit", "ALU"),
                ("level9_memory_stage_16bit", "Memory"),
                ("level9_register_file_32x16", "Registers"),
                ("level4_bus_mux_8bit", "WriteDataMux_Low"),
                ("level4_bus_mux_8bit", "WriteDataMux_High"),
            ],
        )
        if row is None:
            return False
        fetch_id, decode_id, alu_id, memory_id, registers_id, *write_muxes = row.ids
        input_rows = [
            bus("ProgAddr", 8),
            bus("ProgData", 16),
            ["ProgWrite"],
            bus("RegProgAddr", 5),
            bus("RegProgData", 16),
            ["RegProgWrite"],
        ]
        inputs = await self.create_clocked_inputs(x, row.above - (len(input_rows) * VERTICAL_STAGE_SPACING), input_rows)
        outputs = await self.create_rows(
            "Led",
            x,
            row.below,
            [bus("PC", 8), bus("Instruction", 16), bus("OpCode", 5), bus("Result", 16), ["Zero", "Sign"]],
        )
        gates_x = row.right
        # The CPU only runs when it is not being reset or programmed: see "run".
        gates = await self.create_elements(
            [
                ("InputGnd", gates_x, 0.0, "Gnd"),
                ("Nor", gates_x, VERTICAL_STAGE_SPACING, "run"),
                ("And", gates_x, 2 * VERTICAL_STAGE_SPACING, "reg_write"),
                ("And", gates_x, 3 * VERTICAL_STAGE_SPACING, "mem_write"),
                ("Or", gates_x, 4 * VERTICAL_STAGE_SPACING, "write_enable"),
            ]
        )
        write_address = await self.create_column(
            "Mux", gates_x + (2 * HORIZONTAL_GATE_SPACING), 0.0, [f"write_addr{bit}" for bit in range(5)]
        )
        if inputs is None or outputs is None or gates is None or write_address is None:
            return False
        gnd_id, run_id, reg_write_id, mem_write_id, write_enable_id = gates
        if await self.resize_input(run_id, 3) is None:
            return False

        # ---- Clock, Reset, program memory and PC. There are no jumps. ----
        if not await self.connect_all(
            (inputs["Reset"], run_id),
            (inputs["ProgWrite"], (run_id, 1)),
            (inputs["RegProgWrite"], (run_id, 2)),
            *((inputs["Clock"], (ic_id, "Clock")) for ic_id in (fetch_id, memory_id, registers_id)),
            *((inputs["Reset"], (ic_id, "Reset")) for ic_id in (fetch_id, memory_id)),
            (inputs["ProgWrite"], (fetch_id, "ProgWrite")),
            (run_id, (fetch_id, "PCInc")),
            (run_id, (fetch_id, "InstrLoad")),
            (gnd_id, (fetch_id, "PCLoad")),
            *((gnd_id, (fetch_id, name)) for name in bus("PCLoadValue", 8)),
            *((inputs[name], (fetch_id, name)) for name in bus("ProgAddr", 8) + bus("ProgData", 16)),
        ):
            return False

        # ---- OpCode, and Rd as the register to read ----
        for bit in range(5):
            if not await self.connect_all(
                ((fetch_id, f"RawInstr[{bit + 11}]"), (decode_id, f"OpCode[{bit}]")),
                ((fetch_id, f"RawInstr[{bit + 11}]"), outputs[f"OpCode[{bit}]"]),
                ((fetch_id, f"RawInstr[{bit + 6}]"), (registers_id, f"ReadAddr1[{bit}]")),
            ):
                return False
        for bit in range(3):
            if not await self.connect_all(((decode_id, f"ALUOp[{bit}]"), (alu_id, f"ALUOp[{bit}]"))):
                return False

        # ---- Imm, with zeros above it: second operand and memory address ----
        for bit in range(16):
            imm = (fetch_id, f"RawInstr[{bit}]") if bit < 6 else gnd_id
            if not await self.connect_all((imm, (alu_id, f"B[{bit}]"))):
                return False
            if bit < 8 and not await self.connect_all((imm, (memory_id, f"Address[{bit}]"))):
                return False

        # ---- Data: registers, ALU, memory, and back to the registers ----
        for bit in range(16):
            write_mux_id = write_muxes[bit // 8]
            if not await self.connect_all(
                ((registers_id, f"ReadData1[{bit}]"), (alu_id, f"A[{bit}]")),
                ((registers_id, f"ReadData1[{bit}]"), (memory_id, f"DataIn[{bit}]")),
                ((alu_id, f"Result[{bit}]"), (memory_id, f"Result[{bit}]")),
                ((memory_id, f"DataOut[{bit}]"), (write_mux_id, f"In0[{bit % 8}]")),
                (inputs[f"RegProgData[{bit}]"], (write_mux_id, f"In1[{bit % 8}]")),
                ((write_mux_id, f"Out[{bit % 8}]"), (registers_id, f"DataIn[{bit}]")),
                ((fetch_id, f"RawInstr[{bit}]"), outputs[f"Instruction[{bit}]"]),
                ((memory_id, f"DataOut[{bit}]"), outputs[f"Result[{bit}]"]),
            ):
                return False
        for bit in range(8):
            if not await self.connect(fetch_id, outputs[f"PC[{bit}]"], source_port_label=f"PC[{bit}]"):
                return False

        # ---- Writes: by the instruction while the CPU runs, or by RegProgWrite ----
        for bit, mux_id in enumerate(write_address):
            if not await self.connect_all(
                ((fetch_id, f"RawInstr[{bit + 6}]"), (mux_id, "In0")),
                (inputs[f"RegProgAddr[{bit}]"], (mux_id, "In1")),
                (inputs["RegProgWrite"], (mux_id, "S0")),
                (mux_id, (registers_id, f"WriteAddr[{bit}]")),
            ):
                return False
        if not await self.connect_all(
            ((decode_id, "RegWrite"), reg_write_id),
            (run_id, (reg_write_id, 1)),
            (reg_write_id, write_enable_id),
            (inputs["RegProgWrite"], (write_enable_id, 1)),
            (write_enable_id, (registers_id, "WriteEnable")),
            *((inputs["RegProgWrite"], (write_mux_id, "Sel")) for write_mux_id in write_muxes),
            ((decode_id, "MemRead"), (memory_id, "MemRead")),
            ((decode_id, "MemWrite"), mem_write_id),
            (run_id, (mem_write_id, 1)),
            (mem_write_id, (memory_id, "MemWrite")),
            ((alu_id, "Zero"), outputs["Zero"]),
            ((alu_id, "Sign"), outputs["Sign"]),
        ):
            return False

        return await self.save_component("level9_cpu_16bit_risc")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CPU16BitRISCBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "16-bit RISC CPU IC")))
