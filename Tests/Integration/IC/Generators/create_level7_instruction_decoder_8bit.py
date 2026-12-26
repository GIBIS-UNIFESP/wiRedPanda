#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Decoder for 8-bit instructions

Inputs:
  - Instruction[0..7]
Outputs:
  - Op[0..255]: only the output with the number of the instruction is 1
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw two decoders, and a gate for each instruction."""
    await d.title(
        "Decoder for 8-bit instructions",
        "Has one output for each of the 256 instructions, and turns on only the current one.",
    )

    high = await d.chip("level2_decoder_4to16", 480, 2960, "HIGH 4 BITS")
    low = await d.chip("level2_decoder_4to16", 480, 3360, "LOW 4 BITS")
    pins = await d.switches(bus("Instruction", 8), 0, 3616, 80)
    for bit in range(4):
        await d.wire(pins[bit], low[f"Addr[{bit}]"], x=304 + (32 * bit))
        await d.wire(pins[bit + 4], high[f"Addr[{bit}]"], x=144 + (32 * bit))

    # Each output of HIGH goes along a row of 16 gates, and each output of LOW up a column.
    columns = [1184 + (320 * column) for column in range(16)]
    gates = []
    for row in range(16):
        y = 240 + (160 * row)
        rail = await d.go(await d.go(high[f"Out[{row}]"], x=608 + (32 * row)), y=y - 56)
        gates.append([await d.gate("And", x + 112, y) for x in columns])
        for column, (x, gate) in enumerate(zip(columns, gates[row], strict=True)):
            rail = await d.go(rail, x=x + 64)
            await d.wire(rail, gate.ins[0], y=gate.ins[0].y)
            await d.wire(gate.out, await d.led(f"Op[{(16 * row) + column}]", x + 224, y))
        await d.text(f"0x{row:X}0 to 0x{row:X}F", columns[-1] + 336, y - 8)
    for column, x in enumerate(columns):
        await d.branch(low[f"Out[{column}]"], x, *(gates[row][column].ins[1] for row in range(16)))

    await d.text(
        "One decoder reads the high 4 bits, and turns on one row. The other one reads the low 4 bits, and turns on one "
        "column. Only the gate where they meet gets two 1s.\n\n"
        "For example, 0x42 is in the row of 4 and in the column of 2: that is output 4 x 16 + 2 = 66.",
        0,
        144,
        width=480,
    )


if __name__ == "__main__":
    run("level7_instruction_decoder_8bit", draw)
