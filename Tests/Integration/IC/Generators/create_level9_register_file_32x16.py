#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Register file with 32 registers of 16 bits

The registers of level9_cpu_16bit_risc. It reads one register at a time, and not two like
the smaller ones, because the second value of an instruction of that CPU is always a
number, and never a register.

Inputs:
  - WriteAddr[0..4]: the register to write
  - ReadAddr1[0..4]: the register to read
  - DataIn[0..15]
  - WriteEnable: the register at WriteAddr takes DataIn when Clock goes to 1
  - Clock
Outputs:
  - ReadData1[0..15]: the register at ReadAddr1, at any time
"""

from ic_drawing import Drawing, bus, heading, run


async def draw(d: Drawing) -> None:
    """Draw 8 smaller register files: 4 with the low bytes, and 4 with the high bytes."""
    await d.title("32 registers of 16 bits", "Remembers 32 numbers. It writes one of them, and reads one of them.")

    names = [*bus("WriteAddr", 5), *bus("ReadAddr1", 5), *bus("DataIn", 16), "WriteEnable", "Clock"]
    pins = dict(zip(names, await d.switches(names, 0, 3936, 80), strict=True))
    tops = [128, 1888]
    chips = [
        [
            await d.chip("level6_register_file_8x8", 1376, top + 200 + (416 * bank), f"{8 * bank} TO {(8 * bank) + 7}")
            for bank in range(4)
        ]
        for top in tops
    ]
    everyone = [chip for half in chips for chip in half]

    # The first three bits of an address go to all the chips.
    shared = [*bus("WriteAddr", 3), *bus("ReadAddr1", 3)]
    for place, name in enumerate(shared):
        await d.branch(pins[name], 112 + (32 * place), *(chip[name] for chip in everyone))
    for bit in range(16):
        targets = [chip[f"DataIn[{bit % 8}]"] for chip in chips[bit // 8]]
        await d.branch(pins[f"DataIn[{bit}]"], 304 + (32 * bit), *targets)
    await d.branch(pins["Clock"], 1296, *(chip["Clock"] for chip in everyone))

    # The last two say which 8 registers to write.
    decoder = await d.chip("level2_decoder_2to4", 960, 3744, "WRITE WHICH")
    for place, (name, target) in enumerate(
        (("WriteAddr[3]", "Addr[0]"), ("WriteAddr[4]", "Addr[1]"), ("WriteEnable", "Enable"))
    ):
        await d.wire(pins[name], decoder[target], x=832 + (32 * place))
    for bank in range(4):
        await d.branch(decoder[f"Out[{bank}]"], 1088 + (48 * bank), *(half[bank]["WriteEnable"] for half in chips))

    # And also which ones to read: a multiplexer for each bit.
    muxes = [await d.mux(2080, top + 96 + (208 * bit), 4) for top in tops for bit in range(8)]
    for bit, mux in enumerate(muxes):
        for bank, chip in enumerate(chips[bit // 8]):
            await d.join(chip[f"ReadData1[{bit % 8}]"], mux[f"In{bank}"])
        await d.wire(mux.out, await d.led(f"ReadData1[{bit}]", 2464, mux.out.y))
    for select in range(2):
        rail = await d.go(pins[f"ReadAddr1[{select + 3}]"], x=2208 + (48 * select))
        for mux in reversed(muxes):
            rail = await d.go(rail, y=mux.out.y + 104 - (32 * select))
            await d.wire(rail, mux[f"S{select}"], x=mux[f"S{select}"].x)

    for top, title in zip(tops, ("Bits 0 to 7", "Bits 8 to 15"), strict=True):
        await d.frame(title, 1328, top, 160, 1728, "Green")
        await d.frame("Read", 2048, top, 240, 1728)
    await d.notes(
        1408,
        4784,
        "Each chip has 8 registers of 8 bits, and its label says which. The chips at the top have the low byte of each "
        "register, and the ones at the bottom the high byte.",
        heading("To write"),
        "The decoder turns on the two chips that have the register at WriteAddr. They take DataIn when Clock goes to "
        "1, but only while WriteEnable is 1.",
        heading("To read"),
        "All the chips give one of their registers, and the multiplexers choose the two chips that have the register "
        "at ReadAddr1.",
        width=880,
    )


if __name__ == "__main__":
    run("level9_register_file_32x16", draw)
