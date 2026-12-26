#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Decode stage of an 8-bit CPU

Turns the operation code of an instruction into the signals that control the CPU.

Inputs:
  - OpCode[0..4]
Outputs:
  - ALUOp[0..2]: the operation of the ALU, which is OpCode[0..2]
  - RegWrite: the instruction writes a register
  - MemRead: it reads the memory
  - MemWrite: it writes the memory
  - Op[0..31]: only the output with the number of OpCode is 1

The instructions:
  - 0 to 7: does operation ALUOp, and stores the result in a register
  - 8 to 15: the same
  - 16 to 23: Load, which copies a word of the memory to a register
  - 24 to 31: Store, which copies a register to the memory
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the gates of the control signals, and the decoder."""
    await d.title(
        "Decode stage of an 8-bit CPU", "Finds out what an instruction does, and which parts of the CPU it needs."
    )

    leds_x = 1760
    code = await d.switches(bus("OpCode", 5), 0, 176)
    decoder = await d.chip("level2_decoder_5to32", 1008, 2416, "OPCODE")
    for bit in range(5):
        # Bit 0 has the top input of the decoder, so its wire comes down at the right.
        code[bit] = await d.branch(code[bit], 112 + (48 * (4 - bit)), decoder[f"Addr[{bit}]"])
    await d.leds(code[:3], bus("ALUOp", 3), leds_x, "Blue")

    reg_write = await d.gate("Nand", 800, 672)
    mem_read = await d.gate("And", 800, 768)
    mem_write = await d.gate("And", 800, 864)
    not_bit_3, bit_3 = await d.both_values(code[3], 560)
    await d.branch(code[4], 688, reg_write.ins[0], mem_read.ins[0], mem_write.ins[0])
    await d.rows(bit_3, reg_write.ins[1], mem_write.ins[1])
    await d.rows(not_bit_3, mem_read.ins[1])
    await d.leds([reg_write.out, mem_read.out, mem_write.out], ["RegWrite", "MemRead", "MemWrite"], leds_x, "Purple")

    # The first half of the outputs goes up and the second half down, and the ends the farthest.
    for number in range(32):
        led = await d.led(f"Op[{number}]", leds_x, 1040 + (80 * number) + (96 * (number // 8)))
        await d.wire(
            decoder[f"Out[{number}]"], led, x=1120 + (32 * number) if number < 16 else 1168 + (32 * (31 - number))
        )

    await d.frame("Which parts", 752, 608, 160, 320)
    for group, title in enumerate(("ALU", "Also ALU", "Load", "Store")):
        await d.frame(title, leds_x - 48, 976 + (736 * group), 160, 688, "Green")
    await d.notes(
        384,
        992,
        heading("The instructions"),
        table(
            "OpCode | What it does | RegWrite | MemRead | MemWrite",
            "0 to 7 | ALU: does operation ALUOp | 1 | 0 | 0",
            "8 to 15 | The same | 1 | 0 | 0",
            "16 to 23 | Load: a register = the memory | 1 | 1 | 0",
            "24 to 31 | Store: the memory = a register | 0 | 0 | 1",
        ),
        "<b>ALUOp</b> is just the lowest 3 bits of OpCode. The other two bits are both 1 only in a Store, which writes "
        "the memory. All the other instructions write a register.",
        "<b>The decoder</b> turns on the output with the number of OpCode, for a CPU that needs something special for "
        "one instruction.",
        width=608,
    )


if __name__ == "__main__":
    run("level8_decode_stage", draw)
