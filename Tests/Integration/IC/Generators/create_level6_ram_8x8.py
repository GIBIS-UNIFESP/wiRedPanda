#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory with 8 words of 8 bits

Inputs: Address[0..2], DataIn[0..7], WriteEnable (stores DataIn at Address when Clock goes
to 1), Clock, Reset (clears every word at once, without waiting for Clock)
Outputs: DataOut[0..7] (the word at Address, at any time)
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the memory."""
    await d.title("8x8 memory", "Remembers 8 words of 8 bits. Address is the number of the word to read or write.")

    # The chips share the address and the controls, and each one has a bit of the data.
    rows = [240 + (208 * bit) for bit in range(8)]
    address = await d.switches(bus("Address", 3), 0, rows[-1] + 176)
    data_in = await d.switches(bus("DataIn", 8), 0, address[-1].y + 96)
    controls = await d.switches(["WriteEnable", "Clock", "Reset"], 0, data_in[-1].y + 96)
    chips = [await d.chip("level4_ram_8x1", 960, y, f"BIT {bit}") for bit, y in enumerate(rows)]
    for bit, pin in enumerate(address):
        await d.branch(pin, 112 + (48 * bit), *(chip[f"Address[{bit}]"] for chip in chips))
    for bit, (pin, chip) in enumerate(zip(data_in, chips, strict=True)):
        # The bit that goes the farthest up is the first one, so that the wires don't cross.
        await d.wire(pin, chip["DataIn"], x=272 + (48 * bit))
    for x, pin, name in zip((720, 768, 816), controls, ("WriteEnable", "Clock", "Reset"), strict=True):
        await d.branch(pin, x, *(chip[name] for chip in chips))
    await d.leds([chip["DataOut"] for chip in chips], bus("DataOut", 8), 1168)

    await d.frame("Memory", 928, 128, 128, rows[-1] - 16, "Green")
    await d.text(
        "Each chip remembers one bit of all the words. They get the same address, so that together they give, or "
        "take, a whole word.\n\n"
        "The word at Address takes DataIn when Clock goes to 1, but only while WriteEnable is 1. DataOut gives the "
        "word at Address all the time. Reset clears all the words at once.",
        912,
        data_in[4].y,
        width=560,
    )


if __name__ == "__main__":
    run("level6_ram_8x8", draw)
