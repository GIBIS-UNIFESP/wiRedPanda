#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit ring counter

Inputs: Clock, CountEnable (1 counts, 0 holds the value), Load (stores Data when Clock
goes to 1, and wins over CountEnable), Init (starts the sequence at 0001 at once when it
is 1, without waiting for Clock), Data[0..3]
Outputs: Q[0..3], which go 0001, 0010, 0100, 1000, and 0001 again

The first bit takes the Nor of the first three. In the sequence that is the same as Q[3],
and it makes the counter correct itself: from any other state (0000 at the start, or a
loaded value) it gets to the sequence in 4 clocks at most.
"""

from ic_drawing import Drawing, run
from ic_shapes import ring_controls, ring_stage


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title("Ring counter", "A single 1 goes around four flip-flops: 0001, 0010, 0100, 1000, and 0001 again.")

    controls, data = await ring_controls(d)

    # The first three bits go back over the others to the Nor, which looks to the left.
    none = await d.gate("Nor", 384, 200, 3, angle=180)
    before = await d.go(await d.go(none.out, x=80), y=328)
    for bit in range(4):
        x = 80 + (816 * bit)
        stage = await ring_stage(
            d, x, 336, bit, controls, data[bit], mux="level2_mux_2to1", flip_flop="level1_d_flip_flop"
        )
        await d.join(before, stage.next)
        before = stage.out
        if bit < 3:
            await d.wire(stage.top, none.ins[bit], y=none.ins[bit].y)
        await d.frame(f"Bit {bit}", x - 32, 128, 800, 368)

    await d.arrow(864, 88, 3296, 88, "The 1 moves this way")
    await d.text(
        "Each bit takes the value of the one before it, and the first one is 1 when the first three are 0. In the "
        "sequence that is the same as taking the last bit, but it also makes the counter find its way back from any "
        "other value.\n\n"
        "The first multiplexer of each bit keeps its value while CountEnable is 0, and the second one takes Data while "
        "Load is 1. Init puts the counter at 0001 at once.",
        0,
        1328,
        width=1120,
    )


if __name__ == "__main__":
    run("level4_ring_counter_4bit", draw)
