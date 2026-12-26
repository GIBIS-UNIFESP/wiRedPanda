#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
16-bit CPU with 32 registers, which runs one instruction in each Clock

Inputs:
  - Clock
  - Reset: puts PC and all the words of the data memory at 0 at once. The program and the
    registers stay
  - ProgAddr[0..7], ProgData[0..15]
  - ProgWrite: word ProgAddr of the program takes ProgData when Clock goes to 1
  - RegProgAddr[0..4], RegProgData[0..15]
  - RegProgWrite: register RegProgAddr takes RegProgData when Clock goes to 1
Outputs:
  - PC[0..7]: the address of the instruction that is running
  - Instruction[0..15]: that instruction
  - OpCode[0..4]: what it does, which is Instruction[11..15]
  - Result[0..15]: what the ALU gives, or the word that a Load reads
  - Zero, Sign: what the ALU says about its result, for all the instructions

While Reset, ProgWrite or RegProgWrite is 1, the CPU waits: nothing changes but what those
inputs say. So a program can be stored at any time, and Reset starts it from address 0.

All the outputs are about the same instruction, the one at PC. It writes its result, and PC
goes on to the next one, when Clock goes to 1. While ProgWrite is 1, the outputs are about
the word at ProgAddr, which doesn't run.

The instructions have the operation in bits 11 to 15, the register D in bits 6 to 10, and
the number N, from 0 to 63, in bits 0 to 5:
  - 00ooo and 01ooo: RD = RD operation N, where ooo is 0 ADD, 1 SUB, 2 AND, 3 OR, 4 XOR,
    5 NOT, 6 SHL or 7 SHR. The last three only use RD
  - 10xxx: Load, RD = word N of the data memory
  - 11xxx: Store, word N of the data memory = RD

There are no jumps. The program memory has 64 words, so after instruction 63 comes
instruction 0. The data memory also has 64 words, and N reaches all of them.
"""

from ic_drawing import Drawing, bus, heading, run, steps, table

# The height of the registers. All the other parts are placed from there.
Y = 4440
LEDS_X = 7168


async def draw(d: Drawing) -> None:
    """Draw the CPU."""
    await d.title(
        "16-bit CPU with 32 registers", "Runs the program that is in its memory, one instruction in each Clock."
    )

    names = [
        "Clock",
        "Reset",
        *bus("ProgAddr", 8),
        *bus("ProgData", 16),
        "ProgWrite",
        *bus("RegProgAddr", 5),
        *bus("RegProgData", 16),
        "RegProgWrite",
    ]
    pins = dict(zip(names, await d.switches(names, 0, Y + 1920, 80, running=True), strict=True))

    # The heights are such that the wires of the number N, the registers and the ALU are straight.
    fetch = await d.chip("level9_fetch_stage_16bit", 1168, Y - 232, "FETCH")
    decode = await d.chip("level8_decode_stage", 2288, Y + 1504, "DECODE")
    pick_address = await d.chip("level4_bus_mux_8bit", 2752, Y - 208, "WRITE ADDRESS")
    pick_data = [
        await d.chip("level4_bus_mux_8bit", 4000, Y + (480 * byte), f"WRITE DATA {bits}")
        for byte, bits in enumerate(("0 TO 7", "8 TO 15"))
    ]
    registers = await d.chip("level9_register_file_32x16", 4528, Y, "REGISTERS")
    alu = await d.chip("level7_alu_16bit", 5536, Y + 152, "ALU")
    memory = await d.chip("level9_memory_stage_16bit", 6432, Y - 232, "MEMORY")

    for bit in range(8):
        value = await d.go(fetch[f"PC[{bit}]"], x=1296 + (32 * bit))
        led = await d.led(f"PC[{bit}]", LEDS_X, 176 + (80 * bit), "Blue")
        await d.wire(value, led, y=led.y)

    # The instruction goes up to the outputs, and its parts go on to where they are used.
    operation = {}
    for bit in range(16):
        value = await d.go(fetch[f"RawInstr[{bit}]"], x=1552 + (32 * bit))
        led = await d.led(f"Instruction[{bit}]", LEDS_X, 816 + (80 * bit), "Purple")
        if bit < 6:
            # N is an address of the memory, and the second value of the ALU.
            await d.wire(value, led, y=led.y)
            value = await d.go(value, x=2288 + (32 * (5 - bit)))
            await d.join(value, memory[f"Address[{bit}]"])
            await d.route(await d.go(value, y=Y + 848 + (16 * bit)), alu[f"B[{bit}]"], 5184 + (32 * bit))
        elif bit < 11:
            # D is the register to read, and most times also the one to write.
            await d.wire(value, led, y=led.y)
            place = bit - 6
            value = await d.branch(value, 2512 + (32 * (4 - place)), pick_address[f"In0[{place}]"])
            await d.wire(value, registers[f"ReadAddr1[{place}]"], x=4128 + (32 * (4 - place)))
        else:
            # The rest says what to do. It also has its own outputs.
            place = bit - 11
            operation[place] = await d.go(value, y=2096 + (80 * place))
            await d.wire(operation[place], led, y=led.y)
            await d.wire(value, decode[f"OpCode[{place}]"], x=2096 + (32 * (4 - place)))
    for place in range(5):
        await d.join(operation[place], await d.led(f"OpCode[{place}]", LEDS_X, 2096 + (80 * place), "Red"))

    # The register goes to the ALU, its result to the memory, and what comes out back to the registers.
    for bit in range(16):
        pick, pin = pick_data[bit // 8], bit % 8
        value = await d.go(registers[f"ReadData1[{bit}]"], x=4656 + (32 * bit))
        await d.join(value, alu[f"A[{bit}]"])
        await d.wire(value, memory[f"DataIn[{bit}]"], y=memory[f"DataIn[{bit}]"].y)
        await d.wire(alu[f"Result[{bit}]"], memory[f"Result[{bit}]"], x=5760 + (32 * bit))
        led = await d.led(f"Result[{bit}]", LEDS_X, 2496 + (80 * bit))
        value = await d.go(await d.go(memory[f"DataOut[{bit}]"], x=6560 + (32 * bit)), y=led.y)
        await d.join(value, led)
        await d.wire(value, pick[f"In0[{pin}]"], x=(3536 if bit < 8 else 3152) + (48 * (7 - pin)))
        await d.wire(pins[f"RegProgData[{bit}]"], pick[f"In1[{pin}]"], x=(2880 if bit < 8 else 3648) + (32 * pin))
        if bit < 8:
            await d.wire(pick[f"Out[{pin}]"], registers[f"DataIn[{bit}]"])
        else:
            await d.wire(pick[f"Out[{pin}]"], registers[f"DataIn[{bit}]"], x=4128 + (32 * pin))
    await d.wire(alu["Zero"], await d.led("Zero", LEDS_X, alu["Zero"].y, "Red"))
    await d.wire(alu["Sign"], await d.led("Sign", LEDS_X, alu["Zero"].y + 96, "Red"), x=7040)

    # The program comes in from the switches.
    for bit in range(8):
        await d.wire(pins[f"ProgAddr[{bit}]"], fetch[f"ProgAddr[{bit}]"], x=304 + (32 * bit))
    for bit in range(16):
        await d.wire(pins[f"ProgData[{bit}]"], fetch[f"ProgData[{bit}]"], x=560 + (32 * bit))
    prog_write = await d.branch(pins["ProgWrite"], 1088, fetch["ProgWrite"])
    clock = await d.branch(pins["Clock"], 112, fetch["Clock"])
    clock = await d.branch(clock, 4448, registers["Clock"])
    reset = await d.branch(pins["Reset"], 160, fetch["Reset"])
    # The address is in the way of these two, so they go over the ALU and come down to the memory.
    await d.route(clock, memory["Clock"], 5664, Y - 680, 6368)
    reset = await d.go(reset, x=5712)
    over = await d.go(await d.go(reset, y=Y - 632), x=6320)
    await d.wire(over, memory["Reset"], y=memory["Reset"].y)

    # What DECODE says. A write also needs the CPU to run, and RegProgWrite always writes.
    for bit in range(3):
        await d.wire(decode[f"ALUOp[{bit}]"], alu[f"ALUOp[{bit}]"], x=5392 + (32 * bit))
    await d.wire(decode["MemRead"], memory["MemRead"], x=6288)
    write_memory = await d.gate("And", 6176, Y + 1008)
    await d.wire(decode["MemWrite"], write_memory.ins[0], x=6064)
    await d.wire(write_memory.out, memory["MemWrite"], x=6336)
    write_register = await d.gate("And", 4096, Y + 1008)
    await d.wire(decode["RegWrite"], write_register.ins[0], x=3984)
    any_write = await d.gate("Or", 4272, Y + 1072)
    await d.wire(write_register.out, any_write.ins[0], x=4208)
    await d.wire(any_write.out, registers["WriteEnable"], x=4400)

    # The register to write is D, or RegProgAddr while RegProgWrite is 1.
    for bit in range(5):
        await d.wire(pins[f"RegProgAddr[{bit}]"], pick_address[f"In1[{bit}]"], x=2512 + (32 * bit))
        await d.wire(pick_address[f"Out[{bit}]"], registers[f"WriteAddr[{bit}]"], x=4304 + (32 * (4 - bit)))
    prog_register = await d.branch(pins["RegProgWrite"], 2688, pick_address["Sel"])
    prog_register = await d.branch(prog_register, 3920, any_write.ins[1], *(pick["Sel"] for pick in pick_data))

    # This gate is 1 while the CPU runs.
    running = await d.gate("Nor", 5904, Y + 1560, 3)
    for place, (wire, pin) in enumerate(zip((reset, prog_write, prog_register), running.ins, strict=True)):
        await d.wire(wire, pin, x=5776 + (32 * place))
    rail = await d.go(await d.go(running.out, x=6400), y=Y + 1152)
    for x, target in ((6112, write_memory.ins[1]), (4032, write_register.ins[1]), (208, fetch["PCInc"])):
        rail = await d.go(rail, x=x)
        await d.wire(rail, target, y=target.y)

    await d.notes(
        0,
        144,
        heading("How it works"),
        steps(
            "<b>FETCH</b> gives the instruction at PC.",
            "<b>DECODE</b> says what it needs.",
            "<b>REGISTERS</b> gives the value of register D, which is in the instruction.",
            "<b>ALU</b> does the operation with it and with N, which is a number in the instruction.",
            "<b>MEMORY</b> lets the result go by, or gives a word of the memory instead.",
            "The result goes back to register D.",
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
        heading("The parts of an instruction"),
        table(
            "Bits | What they are",
            "11 to 15 | The operation, which is in the next table",
            "6 to 10 | D, the register that it reads and writes, from 0 to 31",
            "0 to 5 | N, a number from 0 to 63, or the address of a word of the memory",
        ),
        heading("The instructions"),
        table(
            "Bits 11 to 15 | Instruction | What it does",
            "0 or 8 | ADD | RD = RD + N",
            "1 or 9 | SUB | RD = RD - N",
            "2 or 10 | AND | RD = RD AND N",
            "3 or 11 | OR | RD = RD OR N",
            "4 or 12 | XOR | RD = RD XOR N",
            "5 or 13 | NOT | RD = NOT RD",
            "6 or 14 | SHL | RD = RD times 2",
            "7 or 15 | SHR | RD = RD divided by 2",
            "16 to 23 | Load | RD = word N of the memory",
            "24 to 31 | Store | Word N of the memory = RD",
        ),
        width=1120,
    )


if __name__ == "__main__":
    run("level9_cpu_16bit_risc", draw)
