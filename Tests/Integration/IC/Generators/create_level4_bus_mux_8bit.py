#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit bus multiplexer

Inputs: In0[0..7], In1[0..7], Sel
Outputs: Out[0..7], which is In0 when Sel is 0, and In1 when it is 1
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the multiplexer."""
    await d.title("8-bit bus multiplexer", "Gives one of two numbers: In0 when Sel is 0, and In1 when it is 1.")

    in0 = await d.switches(bus("In0", 8), 48, 176, 80)
    in1 = await d.switches(bus("In1", 8), 48, 880, 80)
    select = await d.switch("Sel", 48, 1568)
    low = await d.chip("level4_bus_mux_4bit", 560, 648, "BITS 0 TO 3")
    high = await d.chip("level4_bus_mux_4bit", 560, 968, "BITS 4 TO 7")
    for bit in range(8):
        pick = high if bit > 3 else low
        await d.join(in0[bit], pick[f"In0[{bit % 4}]"])
        await d.join(in1[bit], pick[f"In1[{bit % 4}]"])
        led = await d.led(f"Out[{bit}]", 768, pick.outs[bit % 4].y + (64 * (bit % 4)) - 96)
        await d.join(pick[f"Out[{bit % 4}]"], led)

    node = await d.go(await d.go(select.out, x=480), y=1152)
    await d.join(node, high["Sel"])
    await d.join(await d.go(node, y=792), low["Sel"])

    await d.frame("In0", 0, 128, 160, 672, "Green")
    await d.frame("In1", 0, 832, 160, 672, "Green")
    await d.text("Each chip picks 4 bits, and both use the same Sel.", 560, 1200, width=304)


if __name__ == "__main__":
    run("level4_bus_mux_8bit", draw)
