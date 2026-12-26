#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit CPU that takes four Clocks for each instruction

It runs the same programs as level9_single_cycle_cpu_8bit, in smaller steps.

Inputs:
  - Clock
  - Reset: puts PC, the step, the instruction register and all the words of the data memory
    at 0 at once. The program and the registers stay
  - ProgAddr[0..7], ProgData[0..7]
  - ProgWrite: word ProgAddr of the program takes ProgData when Clock goes to 1
  - RegProgAddr[0..2], RegProgData[0..7]
  - RegProgWrite: register RegProgAddr takes RegProgData when Clock goes to 1
Outputs:
  - PC[0..7]: the address of the next instruction to fetch
  - Instruction[0..7]: the instruction that is running
  - Result[0..7]: what the ALU gives, or the word that a Load reads
  - Zero, Sign: what the ALU says about its result, for all the instructions
  - CycleCounter[0..1]: the step

While Reset, ProgWrite or RegProgWrite is 1, the CPU waits: nothing changes but what those
inputs say. So a program can be stored at any time, and Reset starts it from address 0.

The steps:
  - 0, fetch: when it ends, the instruction register takes the word at PC, and PC goes on
  - 1, decode, and 2, execute: DECODE and the ALU work. Here they are ready at once, but the
    gates of a real CPU need this time
  - 3, memory: when it ends, the instruction writes its result

The instructions have the operation in bits 3 to 7, and N in bits 0 to 2:
  - 00ooo and 01ooo: R0 = R0 operation RN, where ooo is 0 ADD, 1 SUB, 2 AND, 3 OR, 4 XOR,
    5 NOT, 6 SHL or 7 SHR
  - 10xxx: Load, R0 = word N of the data memory
  - 11xxx: Store, word N of the data memory = R0

There are no jumps. The program memory has 64 words, so after instruction 63 comes
instruction 0. N has 3 bits, so Load and Store use only the first 8 words.
"""

from ic_drawing import Drawing, heading, points, run, steps, table
from ic_shapes import SMALL_CPU_TABLE, SMALL_CPU_Y, small_cpu


async def draw(d: Drawing) -> None:
    """Draw the CPU, and the counter of the steps."""
    await d.title("8-bit CPU, four Clocks for each instruction", "Runs the program that is in its memory.")
    cpu = await small_cpu(
        d,
        "Instruction",
        fetch="level8_fetch_stage",
        decode="level8_decode_stage",
        execute="level8_execute_stage",
        memory="level8_memory_stage",
        registers="level6_register_file_8x8",
        pick="level4_bus_mux_8bit",
    )

    # The counter has the step, and the decoder turns on the output with its number.
    y = SMALL_CPU_Y + 848
    running = await d.gate("Nor", 3792, y + 312, 3)
    counter = await d.chip("level4_binary_counter_4bit", 4064, y, "STEP")
    step = await d.chip("level2_decoder_2to4", 4336, y - 8, "WHICH STEP")
    await d.wire(cpu.wires["Clock"], counter["Clock"], x=3904)
    reset = await d.go(cpu.wires["Reset"], x=3664)
    await d.wire(reset, running.ins[0], y=running.ins[0].y)
    await d.wire(reset, counter["Reset"], x=4000)
    await d.wire(cpu.wires["ProgWrite"], running.ins[1], x=3696)
    await d.wire(cpu.wires["RegProgWrite"], running.ins[2], x=3728)
    count = await d.branch(running.out, 3952, counter["CountEnable"])
    await d.wire(count, step["Enable"], x=4288)
    for bit in range(2):
        value = await d.go(counter[f"Q[{bit}]"], x=4240 - (48 * bit))
        await d.join(value, step[f"Addr[{bit}]"])
        led = await d.led(f"CycleCounter[{bit}]", 4624, y + 152 + (80 * bit), "White")
        await d.wire(value, led, y=led.y)

    # The first step takes the next instruction, and the last one writes its result.
    rail = await d.go(await d.go(step["Out[3]"], x=4512), y=SMALL_CPU_Y + 496)
    for x, target in ((3888, cpu.write_memory), (2288, cpu.write_register)):
        rail = await d.go(rail, x=x)
        await d.wire(rail, target, y=target.y)
    rail = await d.go(await d.go(step["Out[0]"], x=4464), y=SMALL_CPU_Y + 544)
    for x, target in ((256, cpu.keep_instruction), (208, cpu.next_instruction)):
        rail = await d.go(rail, x=x)
        await d.wire(rail, target, y=target.y)

    await d.notes(
        0,
        144,
        heading("How it works"),
        points(
            "<b>FETCH</b> gives the instruction.",
            "<b>DECODE</b> says what it needs.",
            "<b>REGISTERS</b> gives two values: register 0, and register N of the instruction.",
            "<b>EXECUTE</b> does the operation with them.",
            "<b>MEMORY</b> lets the result go by, or gives a word of the memory instead. That goes back to register 0.",
        ),
        "The counter goes through the four steps of an instruction:",
        table(
            "Step | What happens",
            "0 | FETCH remembers the word at PC, and PC goes on to the next one",
            "1 and 2 | DECODE and EXECUTE have the time to work",
            "3 | The result is written",
        ),
        "The Nor gate is 1 only while Reset, ProgWrite and RegProgWrite are 0. Otherwise the CPU waits in the same "
        "step.",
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
    run("level9_multi_cycle_cpu_8bit", draw)
