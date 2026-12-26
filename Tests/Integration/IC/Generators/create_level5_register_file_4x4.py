#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Register file with 4 registers of 4 bits

Inputs: WriteAddr[0..1], ReadAddr1[0..1], ReadAddr2[0..1], DataIn[0..3], WriteEnable
(stores DataIn at WriteAddr when Clock goes to 1), Clock
Outputs: ReadData1[0..3] and ReadData2[0..3] (the registers at ReadAddr1 and ReadAddr2, at
any time)
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the register file."""
    await d.title(
        "4x4 registers", "Remembers 4 words of 4 bits. It reads two of them at the same time, and writes another one."
    )

    names = [
        *bus("WriteAddr", 2),
        *bus("ReadAddr1", 2),
        *bus("ReadAddr2", 2),
        *bus("DataIn", 4),
        "WriteEnable",
        "Clock",
    ]
    pins = dict(zip(names, await d.switches(names, 0, 1072), strict=True))

    registers = [await d.chip("level4_register_4bit", 800, 240 + (208 * word), f"WORD {word}") for word in range(4)]
    decoder = await d.chip("level2_decoder_2to4", 256, 632, "WHICH WORD")
    await d.wire(pins["WriteAddr[0]"], decoder["Addr[0]"], x=112)
    await d.wire(pins["WriteAddr[1]"], decoder["Addr[1]"], x=160)
    await d.wire(pins["WriteEnable"], decoder["Enable"], x=208)
    for word, register in enumerate(registers):
        turn = word if word < 2 else 4 - word
        lane = register["WriteEnable"].y + 48
        await d.route(decoder[f"Out[{word}]"], register["WriteEnable"], 368 + (48 * turn), lane, 752)
    for bit in range(4):
        await d.branch(pins[f"DataIn[{bit}]"], 512 + (48 * bit), *(register[f"Data[{bit}]"] for register in registers))
    await d.branch(pins["Clock"], 704, *(register["Clock"] for register in registers))

    # For each port, the first bit of the address chooses in each pair of words, and the
    # second one chooses the pair.
    for port, y, color in ((1, 256, "Green"), (2, 832, "Blue")):
        pairs = [
            await d.chip("level4_bus_mux_4bit", 1136 + (48 * port), y + (240 * pair), f"READ {port}")
            for pair in range(2)
        ]
        read = await d.chip("level4_bus_mux_4bit", 1440 + (48 * port), y + 120, f"READ {port}")
        for bit in range(4):
            for word, register in enumerate(registers):
                await d.join(register[f"Q[{bit}]"], pairs[word // 2][f"In{word % 2}[{bit}]"])
            for pair in range(2):
                await d.join(pairs[pair][f"Out[{bit}]"], read[f"In{pair}[{bit}]"])
            await d.join(read[f"Out[{bit}]"], await d.led(f"ReadData{port}[{bit}]", 1760, y - 16 + (80 * bit), color))
        await d.rise(pins[f"ReadAddr{port}[0]"], pairs[0]["Sel"].x - 32, *(pair["Sel"] for pair in pairs))
        await d.rise(pins[f"ReadAddr{port}[1]"], read["Sel"].x - 32, read["Sel"])

    await d.frame("Memory", 768, 144, 128, 880, "Green")
    await d.text(
        "Each word is a register. The decoder lets the one at WriteAddr take DataIn when Clock goes to 1, but only "
        "while WriteEnable is 1.\n\n"
        "The multiplexers give the words at ReadAddr1 and ReadAddr2 all the time, without waiting for Clock. A "
        "processor needs two at once, to add them.",
        1040,
        1648,
        width=640,
    )


if __name__ == "__main__":
    run("level5_register_file_4x4", draw)
