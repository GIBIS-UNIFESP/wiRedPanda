#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
3-way priority multiplexer

Inputs: Data[0..2], Sel[0..1]
Output: Out = Data[0] if Sel[0] is 1, else Data[1] if Sel[1] is 1, else Data[2]

The first multiplexer picks Data[1] or Data[2], and the second one Data[0] or that.
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the multiplexer."""
    await d.title("Priority multiplexer", "Each bit of Sel asks for its data input. If both do, Sel[0] wins.")

    data = await d.switches(bus("Data", 3), 0, 176)
    first = await d.mux(240, 320)
    await d.join(data[1], first["In1"])
    await d.join(data[2], first["In0"])

    second = await d.mux(464, 248)
    await d.join(await d.go(data[0], x=304), second["In1"])
    await d.join(first.out, second["In0"])

    select0 = await d.switch("Sel[0]", 464, 432, angle=270)
    select1 = await d.switch("Sel[1]", 240, 528, angle=270)
    await d.join(select0.out, second["S0"])
    await d.join(select1.out, first["S0"])
    await d.leds([second.out], ["Out"], 640)

    await d.notes(
        784,
        144,
        heading("What it gives"),
        table("Sel[0] | Sel[1] | Out", "0 | 0 | Data[2]", "0 | 1 | Data[1]", "1 | 0 | Data[0]", "1 | 1 | Data[0]"),
    )
    await d.text(
        "The first multiplexer picks Data[1] or Data[2]. The second one picks Data[0], or what the first one gives.\n\n"
        "Data[2] is for when nobody asks for anything.",
        0,
        624,
        width=784,
    )


if __name__ == "__main__":
    run("level2_priority_mux_3to1", draw)
