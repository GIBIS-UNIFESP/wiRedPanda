#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Multi-Cycle CPU IC

A complete 8-bit CPU that takes four clock cycles per instruction. It runs the same
programs as the single-cycle CPU.

Inputs:
  Clock
  Reset (sets PC and the cycle to 0, and clears the instruction register and the
         data memory at once; active HIGH. The program and the registers are kept)
  ProgAddr[0..7], ProgData[0..7]
  ProgWrite (stores ProgData at ProgAddr of the program memory on the next clock
             edge)
  RegProgAddr[0..2], RegProgData[0..7]
  RegProgWrite (stores RegProgData in register RegProgAddr on the next clock edge)

  The CPU stands still while Reset, ProgWrite or RegProgWrite is on: PC, the
  cycle, the registers and the data memory only change as those inputs say. So a
  program can be loaded or changed at any time, and Reset starts it from address 0.

Outputs:
  PC[0..7] (address of the next instruction to fetch: it goes up at the end of the
            fetch cycle)
  Instruction[0..7] (the instruction being executed, from the end of its fetch
                     cycle)
  Result[0..7] (result of the ALU, or the word that a Load reads)
  Zero, Sign (flags of the ALU, for every instruction)
  CycleCounter[0..1] (0 fetch, 1 decode, 2 execute, 3 memory)

Cycles:
  0 (fetch): the word at PC is stored in the instruction register, and PC goes up
  1 (decode) and 2 (execute): the decode stage and the ALU work out their outputs.
     Here they are ready at once. In a real CPU these cycles give the gates time
  3 (memory): the instruction takes effect, a register or a memory write

Instructions: OpCode in bits 3 to 7, and a register or an address (N) in bits 0 to 2
  00ooo or 01ooo: R0 = R0 op RN, where ooo is
    000 ADD, 001 SUB, 010 AND, 011 OR, 100 XOR, 101 NOT, 110 SHL, 111 SHR
  10xxx: Load, R0 = Memory[N]
  11xxx: Store, Memory[N] = R0

  The program memory holds 64 words: a program has up to 64 instructions and
  starts over after address 63, because there are no jumps. N has 3 bits, so Load
  and Store reach the first 8 words of the data memory.

Circuit (AccumulatorCpuBuilder, shared with the single-cycle CPU):
  - The four stages: fetch, decode, execute and memory
  - level6_register_file_8x8, and level4_bus_mux_8bit to write it from the memory
    stage or from RegProgData
  - 2 D flip-flops count the cycles. The clock goes to every flip-flop directly:
    the cycle only enables the writes, because a gated clock would have glitches

Usage:
    python create_level9_multi_cycle_cpu_8bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING
from ic_builder_base import bus, run_ic_builder
from ic_builder_helpers import AccumulatorCpuBuilder

ICS = [
    ("level8_fetch_stage", "Fetch"),
    ("level8_decode_stage", "Decode"),
    ("level8_execute_stage", "Execute"),
    ("level8_memory_stage", "Memory"),
    ("level6_register_file_8x8", "Registers"),
    ("level4_bus_mux_8bit", "WriteDataMux"),
]


class CPU8BitMultiCycleBuilder(AccumulatorCpuBuilder):
    """Builder for 8-bit Multi-Cycle CPU IC"""

    async def _create_cycle_counter(self) -> "tuple[int, int] | None":
        """Create the cycle counter. Returns the gates that are on in cycles 0 and 3."""
        parts = [
            ("Not", "not_reset"),
            ("InputVcc", "Vcc"),
            ("And", "carry"),
            ("Xor", "next0"),
            ("Xor", "next1"),
            ("DFlipFlop", "cycle0"),
            ("DFlipFlop", "cycle1"),
            ("And", "is_fetch"),
            ("And", "is_memory"),
        ]
        ids = await self.create_elements(
            [
                (elem_type, self.CONTROL_X + ((column + 1.5) * HORIZONTAL_GATE_SPACING), self.control_y, label)
                for column, (elem_type, label) in enumerate(parts)
            ]
        )
        if ids is None:
            return None
        not_reset_id, vcc_id, carry_id, next0_id, next1_id, ff0_id, ff1_id, fetch_id, memory_id = ids
        if await self.resize_input(fetch_id, 3) is None or await self.resize_input(memory_id, 3) is None:
            return None

        if not await self.connect_all(
            (self.inputs["Reset"], not_reset_id),
            # The counter counts while the CPU runs, and holds while it stands still
            ((ff0_id, "Q"), next0_id),
            (self.run_id, (next0_id, 1)),
            ((ff0_id, "Q"), carry_id),
            (self.run_id, (carry_id, 1)),
            ((ff1_id, "Q"), next1_id),
            (carry_id, (next1_id, 1)),
            ((ff0_id, "~Q"), fetch_id),
            ((ff1_id, "~Q"), (fetch_id, 1)),
            (self.run_id, (fetch_id, 2)),
            ((ff0_id, "Q"), memory_id),
            ((ff1_id, "Q"), (memory_id, 1)),
            (self.run_id, (memory_id, 2)),
        ):
            return None
        for bit, (ff_id, next_id) in enumerate([(ff0_id, next0_id), (ff1_id, next1_id)]):
            if not await self.connect_all(
                (next_id, (ff_id, "Data")),
                (self.inputs["Clock"], (ff_id, "Clock")),
                (vcc_id, (ff_id, "~Preset")),
                (not_reset_id, (ff_id, "~Clear")),
                ((ff_id, "Q"), self.outputs[f"CycleCounter[{bit}]"]),
            ):
                return None
        return fetch_id, memory_id

    async def create(self) -> bool:
        """Create the 8-bit Multi-Cycle CPU IC"""
        await self.begin_build("8-bit Multi-Cycle CPU")
        if not await self.create_new_circuit():
            return False

        row = await self.create_parts(extra_outputs=[bus("CycleCounter", 2)])
        if row is None:
            return False
        cycles = await self._create_cycle_counter()
        if cycles is None:
            return False
        is_fetch, is_memory = cycles

        # The instruction register keeps the instruction after PC has gone up.
        if not await self.connect_datapath(row, instruction="Instruction", fetch=is_fetch, execute=is_memory):
            return False

        return await self.save_component("level9_multi_cycle_cpu_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await CPU8BitMultiCycleBuilder(mcp, ICS).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit Multi-Cycle CPU IC")))
