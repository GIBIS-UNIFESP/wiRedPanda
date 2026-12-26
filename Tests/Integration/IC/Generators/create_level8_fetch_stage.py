#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Fetch stage of an 8-bit CPU

The program counter, the program memory and the instruction register.

Inputs:
  - Clock
  - Reset: puts PC and the instruction register at 0 at once. The program stays
  - PCLoadValue[0..7]
  - PCLoad: PC becomes PCLoadValue when Clock goes to 1, which is a jump
  - PCInc: PC becomes PC + 1 when Clock goes to 1
  - InstrLoad: the instruction register takes RawInstr when Clock goes to 1
  - ProgAddr[0..7], ProgData[0..7]
  - ProgWrite: the word at ProgAddr takes ProgData when Clock goes to 1
Outputs:
  - PC[0..7]
  - RawInstr[0..7]: the word at PC, at any time. While ProgWrite is 1, the word at ProgAddr
  - Instruction[0..7]: the instruction register
  - OpCode[0..4]: what to do, which is Instruction[3..7]
  - RegisterAddr[0..2]: with which register, which is Instruction[0..2]

A CPU that does everything in one Clock uses RawInstr, and one that takes more uses the
instruction register. The memory has 64 words, so after instruction 63 comes instruction 0.
"""

from ic_drawing import Drawing, bus, heading, run


async def draw(d: Drawing) -> None:
    """Draw the counter, the memory and the register, from left to right."""
    await d.title("Fetch stage of an 8-bit CPU", "Gets the next instruction of the program.")

    # The height of each chip is such that the wires from the one before it are straight.
    counter = await d.chip("level7_cpu_program_counter_8bit", 560, 1880, "PROGRAM COUNTER")
    pick = await d.chip("level4_bus_mux_8bit", 1328, 1952, "PC OR PROGADDR")
    memory = await d.chip("level7_instruction_memory_interface", 1840, 2032, "PROGRAM")
    register = await d.chip("level7_instruction_register_8bit", 2416, 2056, "INSTRUCTION")
    names = [
        "Clock",
        "Reset",
        *bus("PCLoadValue", 8),
        "PCLoad",
        "PCInc",
        "InstrLoad",
        *bus("ProgAddr", 8),
        *bus("ProgData", 8),
        "ProgWrite",
    ]
    pins = dict(zip(names, await d.switches(names, 0, 2368, 80, running=True), strict=True))

    leds_x = 2960
    for bit in range(8):
        await d.wire(pins[f"PCLoadValue[{bit}]"], counter[f"LoadValue[{bit}]"], x=112 + (32 * bit))
        address = await d.go(counter[f"PC[{bit}]"], x=704 + (32 * bit))
        await d.join(address, pick[f"In0[{bit}]"])
        led = await d.led(f"PC[{bit}]", leds_x, 176 + (80 * bit), "Blue")
        await d.wire(address, led, y=led.y)

        await d.wire(pins[f"ProgAddr[{bit}]"], pick[f"In1[{bit}]"], x=992 + (32 * bit))
        await d.wire(pick[f"Out[{bit}]"], memory[f"Address[{bit}]"])
        await d.wire(pins[f"ProgData[{bit}]"], memory[f"DataIn[{bit}]"], x=1456 + (32 * bit))

        word = await d.go(memory[f"Instruction[{bit}]"], x=1984 + (32 * bit))
        await d.join(word, register[f"Data[{bit}]"])
        led = await d.led(f"RawInstr[{bit}]", leds_x, 816 + (80 * bit), "Red")
        await d.wire(word, led, y=led.y)
    parts = [*bus("Instruction", 8), *bus("OpCode", 5), *bus("RegisterAddr", 3)]
    for row, name in enumerate(parts):
        color = "Green" if row < 8 else "Purple" if row < 13 else "White"
        await d.join(register[name], await d.led(name, leds_x, 1456 + (80 * row), color))

    await d.wire(pins["PCLoad"], counter["Load"], x=368)
    await d.wire(pins["PCInc"], counter["Inc"], x=400)
    reset = await d.branch(pins["Reset"], 448, counter["Reset"])
    clock = await d.branch(pins["Clock"], 496, counter["Clock"])
    write = await d.branch(pins["ProgWrite"], 1264, pick["Sel"])
    await d.wire(write, memory["WriteEnable"], x=1712)
    clock = await d.branch(clock, 1760, memory["Clock"])
    await d.wire(clock, register["Clock"], x=2272)
    await d.wire(pins["InstrLoad"], register["Load"], x=2320)
    await d.wire(reset, register["Reset"], x=2368)

    await d.notes(
        0,
        144,
        heading("To run a program"),
        "The counter has the address of the instruction, the memory gives the word at that address, and the register "
        "remembers it while the CPU runs it. Meanwhile, the counter can go on to the next one.",
        "Reset starts the program again from address 0. It doesn't erase the program.",
        heading("To store a program"),
        "While ProgWrite is 1, the memory uses ProgAddr instead of the counter, and stores ProgData there when Clock "
        "goes to 1.",
        width=640,
    )


if __name__ == "__main__":
    run("level8_fetch_stage", draw)
