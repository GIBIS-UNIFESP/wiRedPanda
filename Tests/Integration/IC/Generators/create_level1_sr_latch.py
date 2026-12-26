#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
SR latch

Inputs: S, R
Outputs: Q, Q_bar

Two Nor gates, each with the output of the other one as an input. S and R at the
same time is not a valid use: both outputs are 0 then.
"""

from ic_drawing import Drawing, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the latch."""
    await d.title("SR latch", "Remembers one bit. S sets Q to 1, and R resets it to 0.")

    # S comes first in the pins, so its wire crosses the one of R to get to the gate of Q_bar.
    s = await d.switch("S", 0, 176)
    r = await d.switch("R", 0, 336)
    q = await d.gate("Nor", 272, 200)
    q_bar = await d.gate("Nor", 272, 344)
    await d.wire(s.out, q_bar.ins[1], x=208)
    await d.wire(r.out, q.ins[0], x=128)
    await d.join(q_bar.out, q.ins[1])
    await d.join(q.out, q_bar.ins[0])
    await d.leds([q.out], ["Q"], 448)
    await d.leds([q_bar.out], ["Q_bar"], 448, "Red")
    await d.frame("Memory", 224, 128, 176, 288, "Green")

    await d.notes(
        592,
        128,
        heading("What it does"),
        table("S | R | Q", "0 | 0 | stays the same", "0 | 1 | goes to 0", "1 | 0 | goes to 1", "1 | 1 | not valid"),
    )
    await d.text(
        "The output of each gate goes back into the other one. While S and R are 0, the two gates keep each other "
        "as they are, and that is the memory.\n\n"
        "With S and R both at 1, Q and Q_bar are both 0, so they are no longer opposites.",
        0,
        448,
        width=784,
    )


if __name__ == "__main__":
    run("level1_sr_latch", draw)
