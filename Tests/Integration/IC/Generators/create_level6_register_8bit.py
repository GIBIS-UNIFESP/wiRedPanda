#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit register

Inputs: Data[0..7], Clock, WriteEnable, Reset (acts when it is 1, without waiting for Clock)
Outputs: Q[0..7]
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the register."""
    await d.title(
        "8-bit register", "Remembers a number. When Clock goes to 1, it takes Data, but only if WriteEnable is 1."
    )

    # The chips share the controls, and each one has a bit of the number.
    rows = [240 + (160 * bit) for bit in range(8)]
    data = await d.switches(bus("Data", 8), 0, rows[-1] + 144)
    controls = await d.switches(["Clock", "WriteEnable", "Reset"], 0, data[-1].y + 96)
    chips = [await d.chip("level3_register_1bit", 720, y, f"BIT {bit}") for bit, y in enumerate(rows)]
    for bit, (pin, chip) in enumerate(zip(data, chips, strict=True)):
        # The first bit goes the farthest up, so that the wires don't cross.
        await d.wire(pin, chip["Data"], x=112 + (48 * bit))
    for x, pin, name in zip((528, 576, 624), controls, ("Clock", "WriteEnable", "Reset"), strict=True):
        await d.branch(pin, x, *(chip[name] for chip in chips))
    await d.leds([chip["Q"] for chip in chips], bus("Q", 8), 928)

    await d.frame("Memory", 688, 128, 128, rows[-1] - 32, "Green")
    await d.text(
        "Each chip remembers one bit. They share the clock and the other controls, so that they all change together.",
        672,
        data[2].y,
        width=400,
    )


if __name__ == "__main__":
    run("level6_register_8bit", draw)
