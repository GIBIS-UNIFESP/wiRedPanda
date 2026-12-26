#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Fetch stage of a 16-bit CPU

The program counter, the program memory and the instruction register. It is like
level8_fetch_stage, with two bytes in each word.

Inputs:
  - Clock
  - Reset: puts PC and the instruction register at 0 at once. The program stays
  - PCLoadValue[0..7]
  - PCLoad: PC becomes PCLoadValue when Clock goes to 1, which is a jump
  - PCInc: PC becomes PC + 1 when Clock goes to 1
  - InstrLoad: the instruction register takes RawInstr when Clock goes to 1
  - ProgAddr[0..7], ProgData[0..15]
  - ProgWrite: the word at ProgAddr takes ProgData when Clock goes to 1
Outputs:
  - PC[0..7]
  - RawInstr[0..15]: the word at PC, at any time. While ProgWrite is 1, the word at ProgAddr
  - Instruction[0..15]: the instruction register
  - OpCode[0..4]: what to do, which is Instruction[11..15]
  - DestReg[0..4]: with which register, which is Instruction[6..10]
  - SrcBits[0..5]: with which number, which is Instruction[0..5]

A CPU that does everything in one Clock uses RawInstr, and one that takes more uses the
instruction register. The memory has 64 words, so after instruction 63 comes instruction 0.
"""

from ic_drawing import Drawing, bus, heading, run


async def draw(d: Drawing) -> None:
    """Draw the counter, and for each byte a memory and a register."""
    await d.title("Fetch stage of a 16-bit CPU", "Gets the next instruction of the program.")

    # The height of each chip is such that the wires from the one before it are straight.
    counter = await d.chip("level7_cpu_program_counter_8bit", 560, 2200, "PROGRAM COUNTER")
    pick = await d.chip("level4_bus_mux_8bit", 1328, 2272, "PC OR PROGADDR")
    memories, registers = [], []
    for byte, bits in enumerate(("0 TO 7", "8 TO 15")):
        y = 2352 + (640 * byte)
        memories.append(await d.chip("level7_instruction_memory_interface", 2400, y, f"PROGRAM {bits}"))
        registers.append(await d.chip("level6_register_8bit", 3264, y + 24, f"INSTRUCTION {bits}"))
    names = [
        "Clock",
        "Reset",
        *bus("PCLoadValue", 8),
        "PCLoad",
        "PCInc",
        "InstrLoad",
        *bus("ProgAddr", 8),
        *bus("ProgData", 16),
        "ProgWrite",
    ]
    pins = dict(zip(names, await d.switches(names, 0, 3360, 80, running=True), strict=True))

    leds_x = 4336
    for bit in range(8):
        await d.wire(pins[f"PCLoadValue[{bit}]"], counter[f"LoadValue[{bit}]"], x=112 + (32 * bit))
        address = await d.go(counter[f"PC[{bit}]"], x=704 + (32 * bit))
        await d.join(address, pick[f"In0[{bit}]"])
        led = await d.led(f"PC[{bit}]", leds_x, 176 + (80 * bit), "Blue")
        await d.wire(address, led, y=led.y)
        await d.wire(pins[f"ProgAddr[{bit}]"], pick[f"In1[{bit}]"], x=992 + (32 * bit))
        # Both memories get the same address: straight to the first one, and down to the other.
        address = await d.go(pick[f"Out[{bit}]"], x=1456 + (32 * (7 - bit)))
        await d.join(address, memories[0][f"Address[{bit}]"])
        await d.wire(address, memories[1][f"Address[{bit}]"], y=memories[1][f"Address[{bit}]"].y)

    # Each part of the instruction, and its first bit.
    parts = (("OpCode", 11, 5, "Purple"), ("DestReg", 6, 5, "White"), ("SrcBits", 0, 6, "Red"))
    row = 0
    places = {}
    for number, (part, first, width, color) in enumerate(parts):
        for bit in range(width):
            led = await d.led(f"{part}[{bit}]", leds_x, 3376 + (80 * row), color)
            places[first + bit] = (led, 3728 + (32 * (15 - row)) + (16 * (2 - number)))
            row += 1
    for bit in range(16):
        memory, register, pin = memories[bit // 8], registers[bit // 8], bit % 8
        await d.wire(pins[f"ProgData[{bit}]"], memory[f"DataIn[{pin}]"], x=1744 + (32 * bit))
        word = await d.go(memory[f"Instruction[{pin}]"], x=2528 + (32 * bit))
        await d.join(word, register[f"Data[{pin}]"])
        led = await d.led(f"RawInstr[{bit}]", leds_x, 816 + (80 * bit), "Red")
        await d.wire(word, led, y=led.y)
        # The bits of the register spread out, and each one goes to two outputs.
        led = await d.led(f"Instruction[{bit}]", leds_x, 2096 + (80 * bit))
        node = await d.part("Node", 3632, led.y)
        await d.join(register[f"Q[{pin}]"], node.ins[0])
        part_led, x = places[bit]
        value = await d.go(node.out, x=x)
        await d.join(value, led)
        await d.wire(value, part_led, y=part_led.y)

    await d.wire(pins["PCLoad"], counter["Load"], x=368)
    await d.wire(pins["PCInc"], counter["Inc"], x=400)
    reset = await d.branch(pins["Reset"], 448, counter["Reset"])
    clock = await d.branch(pins["Clock"], 496, counter["Clock"])
    write = await d.branch(pins["ProgWrite"], 1264, pick["Sel"])
    await d.branch(write, 2272, *(memory["WriteEnable"] for memory in memories))
    clock = await d.branch(clock, 2320, *(memory["Clock"] for memory in memories))
    await d.branch(clock, 3104, *(register["Clock"] for register in registers))
    await d.branch(pins["InstrLoad"], 3152, *(register["WriteEnable"] for register in registers))
    await d.branch(reset, 3200, *(register["Reset"] for register in registers))

    await d.notes(
        0,
        144,
        "An instruction has 16 bits, and each memory and each register has 8 of them.",
        heading("To run a program"),
        "The counter has the address of the instruction, the memories give the word at that address, and the registers "
        "remember it while the CPU runs it. Meanwhile, the counter can go on to the next one.",
        "Reset starts the program again from address 0. It doesn't erase the program.",
        heading("To store a program"),
        "While ProgWrite is 1, the memories use ProgAddr instead of the counter, and store ProgData there when Clock "
        "goes to 1.",
        width=640,
    )


if __name__ == "__main__":
    run("level9_fetch_stage_16bit", draw)
