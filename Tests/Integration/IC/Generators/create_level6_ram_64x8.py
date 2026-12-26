#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory with 64 words of 8 bits: the instructions, the data and the stack of the processors

Inputs: Address[0..5], DataIn[0..7], WriteEnable (stores DataIn at Address when Clock goes
to 1), Clock, Reset (clears every word at once, without waiting for Clock)
Outputs: DataOut[0..7] (the word at Address, at any time)
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the memory."""
    await d.title("64x8 memory", "Remembers 64 words of 8 bits. Address is the number of the word to read or write.")

    rows = [272 + (304 * bank) for bank in range(8)]
    names = [*bus("Address", 6), *bus("DataIn", 8), "WriteEnable", "Clock", "Reset"]
    pins = dict(zip(names, await d.switches(names, 0, rows[-1] + 272, 80), strict=True))
    banks = [await d.chip("level6_ram_8x8", 1232, y, f"BANK {bank}") for bank, y in enumerate(rows)]

    # The banks share all the wires but the one that lets them write, which comes from the decoder.
    shared = [*bus("Address", 3), *bus("DataIn", 8)]
    for place, name in enumerate(shared):
        await d.branch(pins[name], 688 + (32 * place), *(bank[name] for bank in banks))
    await d.branch(pins["Clock"], 1120, *(bank["Clock"] for bank in banks))
    await d.branch(pins["Reset"], 1168, *(bank["Reset"] for bank in banks))

    decoder = await d.chip("level2_decoder_3to8", 304, (rows[0] + rows[-1]) // 2 + 152, "WHICH BANK")
    choice = []
    for bit in range(3):
        choice.append(await d.branch(pins[f"Address[{bit + 3}]"], 112 + (48 * bit), decoder[f"Addr[{bit}]"]))
    await d.wire(pins["WriteEnable"], decoder["Enable"], x=256)
    for number, (bank, y) in enumerate(zip(banks, rows, strict=True)):
        turn = number if number < 4 else 8 - number
        await d.route(decoder[f"Out[{number}]"], bank["WriteEnable"], 416 + (48 * turn), y + 152, 1072)

    # For each bit, a multiplexer chooses the bank that is read.
    read_x = 2048
    muxes = [await d.mux(read_x, y, 8) for y in rows]
    for bit, mux in enumerate(muxes):
        for number, bank in enumerate(banks):
            await d.join(bank[f"DataOut[{bit}]"], mux[f"In{number}"])
    for select, rail in enumerate(choice):
        up = await d.go(rail, x=read_x + 128 + (48 * select))
        for mux in reversed(muxes):
            up = await d.go(up, y=mux.out.y + 168 - (32 * select))
            await d.wire(up, mux[f"S{select}"], x=mux[f"S{select}"].x)
    await d.leds([mux.out for mux in muxes], bus("DataOut", 8), read_x + 288)

    height = rows[-1] - rows[0] + 368
    await d.frame("Memory", 1200, rows[0] - 144, 128, height, "Green")
    await d.frame("Read", read_x - 32, rows[0] - 144, 288, height)
    await d.text(
        "Each bank remembers 8 words of 8 bits: bank 0 has the words 0 to 7, bank 1 has the words 8 to 15, and so on. "
        "The first three bits of Address go to all the banks, and the last three choose one of them: for writing, "
        "with the decoder, and for reading, with the multiplexers.\n\n"
        "The word at Address takes DataIn when Clock goes to 1, but only while WriteEnable is 1. DataOut gives the "
        "word at Address all the time. Reset clears all the words at once.",
        1328,
        pins["DataIn[4]"].y,
        width=880,
    )


if __name__ == "__main__":
    run("level6_ram_64x8", draw)
