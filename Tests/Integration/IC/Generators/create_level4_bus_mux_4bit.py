#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit bus multiplexer

Inputs: In0[0..3], In1[0..3], Sel
Outputs: Out[0..3], which is In0 when Sel is 0, and In1 when it is 1
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the multiplexer."""
    await d.title("4-bit bus multiplexer", "Gives one of two numbers: In0 when Sel is 0, and In1 when it is 1.")

    in0 = await d.switches(bus("In0", 4), 0, 176, 128)
    in1 = await d.switches(bus("In1", 4), 0, 688)
    select = await d.switch("Sel", 0, 1072)
    picks = [await d.chip("level2_mux_2to1", 384, 200 + (128 * bit), f"BIT {bit}") for bit in range(4)]
    for bit, pick in enumerate(picks):
        await d.join(in0[bit], pick["Data[0]"])
        await d.wire(in1[bit], pick["Data[1]"], x=128 + (48 * bit))
    await d.branch(select.out, 320, *(pick["Sel[0]"] for pick in picks))
    await d.leds([pick["Out"] for pick in picks], bus("Out", 4), 560)

    await d.frame("One for each bit", 352, 128, 176, 544)
    await d.text(
        "Sel goes to the four multiplexers, so all the bits come from the same number.",
        384,
        720,
        width=304,
    )


if __name__ == "__main__":
    run("level4_bus_mux_4bit", draw)
