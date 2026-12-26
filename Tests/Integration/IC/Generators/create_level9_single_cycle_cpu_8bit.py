#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit CPU that runs one instruction in each Clock

Inputs:
  - Clock
  - Reset: puts PC and all the words of the data memory at 0 at once. The program and the
    registers stay
  - ProgAddr[0..7], ProgData[0..7]
  - ProgWrite: word ProgAddr of the program takes ProgData when Clock goes to 1
  - RegProgAddr[0..2], RegProgData[0..7]
  - RegProgWrite: register RegProgAddr takes RegProgData when Clock goes to 1
Outputs:
  - PC[0..7]: the address of the instruction that is running
  - Instruction[0..7]: that instruction
  - Result[0..7]: what the ALU gives, or the word that a Load reads
  - Zero, Sign: what the ALU says about its result, for all the instructions

While Reset, ProgWrite or RegProgWrite is 1, the CPU waits: nothing changes but what those
inputs say. So a program can be stored at any time, and Reset starts it from address 0.

All the outputs are about the same instruction, the one at PC. It writes its result, and PC
goes on to the next one, when Clock goes to 1. While ProgWrite is 1, the outputs are about
the word at ProgAddr, which doesn't run.

The instructions have the operation in bits 3 to 7, and N in bits 0 to 2:
  - 00ooo and 01ooo: R0 = R0 operation RN, where ooo is 0 ADD, 1 SUB, 2 AND, 3 OR, 4 XOR,
    5 NOT, 6 SHL or 7 SHR
  - 10xxx: Load, R0 = word N of the data memory
  - 11xxx: Store, word N of the data memory = R0

There are no jumps. The program memory has 64 words, so after instruction 63 comes
instruction 0. N has 3 bits, so Load and Store use only the first 8 words.
"""

from ic_drawing import Drawing, heading, run, steps
from ic_shapes import SMALL_CPU_TABLE, SMALL_CPU_Y, small_cpu


async def draw(d: Drawing) -> None:
    """Draw the CPU, and the gate that lets it run."""
    await d.title("8-bit CPU, one Clock for each instruction", "Runs the program that is in its memory.")
    cpu = await small_cpu(
        d,
        "RawInstr",
        fetch="level8_fetch_stage",
        decode="level8_decode_stage",
        execute="level8_execute_stage",
        memory="level8_memory_stage",
        registers="level6_register_file_8x8",
        pick="level4_bus_mux_8bit",
    )

    running = await d.gate("Nor", 3792, SMALL_CPU_Y + 1064, 3)
    for place, (name, pin) in enumerate(zip(("Reset", "ProgWrite", "RegProgWrite"), running.ins, strict=True)):
        await d.wire(cpu.wires[name], pin, x=3664 + (32 * place))
    rail = await d.go(await d.go(running.out, x=4144), y=SMALL_CPU_Y + 496)
    for x, target in ((3888, cpu.write_memory), (2288, cpu.write_register), (208, cpu.next_instruction)):
        rail = await d.go(rail, x=x)
        await d.wire(rail, target, y=target.y)

    await d.notes(
        0,
        144,
        heading("How it works"),
        steps(
            "<b>FETCH</b> gives the instruction at PC.",
            "<b>DECODE</b> says what it needs.",
            "<b>REGISTERS</b> gives two values: register 0, and register N of the instruction.",
            "<b>EXECUTE</b> does the operation with them.",
            "<b>MEMORY</b> lets the result go by, or gives a word of the memory instead.",
            "The result goes back to register 0.",
        ),
        "All of that happens while Clock is still. When Clock goes to 1, the result is written, and PC goes on to the "
        "next instruction.",
        "The Nor gate is 1 only while Reset, ProgWrite and RegProgWrite are 0. Otherwise the CPU waits: PC doesn't go "
        "on, and the instruction writes nothing.",
        heading("To run a program"),
        steps(
            "Store its words with ProgAddr, ProgData and ProgWrite.",
            "Store the first values of the registers with RegProgAddr, RegProgData and RegProgWrite.",
            "Turn Reset on and off, and let Clock run.",
        ),
        heading("The instructions"),
        SMALL_CPU_TABLE,
        width=880,
    )


if __name__ == "__main__":
    run("level9_single_cycle_cpu_8bit", draw)
