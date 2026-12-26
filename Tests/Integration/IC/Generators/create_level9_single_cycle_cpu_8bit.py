#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Single-Cycle CPU IC

A complete 8-bit CPU that executes one instruction per clock cycle.

Inputs:
  Clock
  Reset (sets PC to 0 and clears the data memory at once; active HIGH. The program
         and the registers are kept)
  ProgAddr[0..7], ProgData[0..7]
  ProgWrite (stores ProgData at ProgAddr of the program memory on the next clock
             edge)
  RegProgAddr[0..2], RegProgData[0..7]
  RegProgWrite (stores RegProgData in register RegProgAddr on the next clock edge)

  The CPU stands still while Reset, ProgWrite or RegProgWrite is on: PC, the
  registers and the data memory only change as those inputs say. So a program can
  be loaded or changed at any time, and Reset starts it from address 0.

Outputs:
  PC[0..7] (address of the instruction being executed)
  Instruction[0..7] (the instruction being executed)
  Result[0..7] (result of the ALU, or the word that a Load reads)
  Zero, Sign (flags of the ALU, for every instruction)

  All outputs describe the same instruction, the one at PC. It takes effect
  (register or memory write, PC + 1) on the next rising clock edge. While ProgWrite
  is on, they describe the word at ProgAddr instead, and it does not take effect.

Instructions: OpCode in bits 3 to 7, and a register or an address (N) in bits 0 to 2
  00ooo or 01ooo: R0 = R0 op RN, where ooo is
    000 ADD, 001 SUB, 010 AND, 011 OR, 100 XOR, 101 NOT, 110 SHL, 111 SHR
  10xxx: Load, R0 = Memory[N]
  11xxx: Store, Memory[N] = R0

  The program memory holds 64 words: a program has up to 64 instructions and
  starts over after address 63, because there are no jumps. N has 3 bits, so Load
  and Store reach the first 8 words of the data memory.

Circuit (AccumulatorCpuBuilder, shared with the multi-cycle CPU):
  - The four stages: fetch, decode, execute and memory
  - level6_register_file_8x8, and level4_bus_mux_8bit to write it from the memory
    stage or from RegProgData
  - The word at PC goes straight from the program memory to the decode stage. The
    instruction register of the fetch stage, which is one cycle behind, is not used

Usage:
    python create_level9_single_cycle_cpu_8bit.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import AccumulatorCpuBuilder

ICS = [
    ("level8_fetch_stage", "Fetch"),
    ("level8_decode_stage", "Decode"),
    ("level8_execute_stage", "Execute"),
    ("level8_memory_stage", "Memory"),
    ("level6_register_file_8x8", "Registers"),
    ("level4_bus_mux_8bit", "WriteDataMux"),
]


class CPU8BitSingleCycleBuilder(AccumulatorCpuBuilder):
    """Builder for 8-bit Single-Cycle CPU IC"""

    async def create(self) -> bool:
        """Create the 8-bit Single-Cycle CPU IC"""
        await self.begin_build("8-bit Single-Cycle CPU")
        if not await self.create_new_circuit():
            return False

        row = await self.create_parts(extra_outputs=[])
        if row is None:
            return False

        # An instruction is fetched and executed in the same cycle.
        if not await self.connect_datapath(row, instruction="RawInstr", fetch=self.run_id, execute=self.run_id):
            return False

        return await self.save_component("level9_single_cycle_cpu_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CPU8BitSingleCycleBuilder(mcp, ICS).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Single-Cycle CPU IC")))
