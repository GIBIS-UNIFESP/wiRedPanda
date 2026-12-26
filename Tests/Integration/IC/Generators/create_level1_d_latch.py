#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
D latch

Inputs: D, Enable
Outputs: Q, Q_bar

An SR latch made of two Nor gates, behind two And gates that only let D and its
opposite in while Enable is 1.
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw the latch."""
    await d.title(
        "D latch", "Remembers one bit. While Enable is 1, Q follows D. When it goes to 0, Q keeps its last value."
    )

    data = await d.switch("D", 0, 176)
    enable = await d.switch("Enable", 0, 288)

    # D being 0 resets Q, and D being 1 resets Q_bar.
    not_d = await d.gate("Not", 176, 176)
    reset = await d.gate("And", 336, 184)
    set_ = await d.gate("And", 336, 392)
    node = await d.go(data.out, x=128)
    await d.rows(node, not_d.ins[0], set_.ins[1])
    await d.join(not_d.out, reset.ins[0])
    await d.branch(enable.out, 288, reset.ins[1], set_.ins[0])

    q = await d.gate("Nor", 528, 192)
    q_bar = await d.gate("Nor", 528, 384)
    await d.join(reset.out, q.ins[0])
    await d.join(set_.out, q_bar.ins[1])
    await d.join(q_bar.out, q.ins[1])
    await d.join(q.out, q_bar.ins[0])
    await d.leds([q.out], ["Q"], 704)
    await d.leds([q_bar.out], ["Q_bar"], 704, "Red")

    await d.frame("Lets D in while Enable is 1", 160, 128, 272, 320)
    await d.frame("Memory", 480, 128, 176, 320, "Green")
    await d.text(
        "When D is 1, the lower And puts Q_bar at 0, and that puts Q at 1. When D is 0, the upper And puts Q at 0.\n\n"
        "While Enable is 0 both And gates give 0, and the two Nor gates keep each other as they are.",
        0,
        480,
        width=768,
    )


if __name__ == "__main__":
    run("level1_d_latch", draw)
