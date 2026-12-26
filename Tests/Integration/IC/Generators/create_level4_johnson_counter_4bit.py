#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit Johnson counter (twisted ring counter)

Inputs: Clock, CountEnable (1 counts, 0 holds the value), Load (stores Data when Clock
goes to 1, and wins over CountEnable), Init (starts the sequence at 0001 at once when it
is 1, without waiting for Clock), Data[0..3]
Outputs: Q[0..3]. They fill with ones and then drain, in 8 clocks:
0001, 0011, 0111, 1111, 1110, 1100, 1000, 0000, and 0001 again

The third bit takes Q[1] And (Q[0] Or Q[2]). In the sequence that is the same as Q[1], and
it makes the counter correct itself: from any of the 8 other states it gets to the
sequence in 5 clocks at most.
"""

from ic_drawing import Drawing, run
from ic_shapes import ring_controls, ring_stage


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title(
        "Johnson counter",
        "Fills with ones and then drains, in 8 steps: 0001, 0011, 0111, 1111, 1110, 1100, 1000, 0000.",
    )

    controls, data = await ring_controls(d)

    first, second, third, fourth = [
        await ring_stage(
            d,
            x,
            368,
            bit,
            controls,
            data[bit],
            mux="level2_mux_2to1",
            flip_flop="level1_d_flip_flop",
            # The gate after the second one is 8 higher than the next stage.
            out_y=352 if bit == 1 else 0,
        )
        for bit, x in enumerate((80, 896, 2000, 2816))
    ]

    # The first bit takes the opposite of the last one, and the others take the one before them.
    opposite = await d.gate("Not", 384, 168, angle=180)
    await d.wire(fourth.top, opposite.ins[0], y=168)
    await d.wire(opposite.out, first.next, x=80)
    await d.join(first.out, second.next)
    await d.join(third.out, fourth.next)

    # The third one takes the second one only if the first one or itself are 1.
    either = await d.gate("Or", 1808, 432)
    both = await d.gate("And", 1952, 360)
    await d.wire(third.back, either.ins[0], x=1760)
    await d.route(await d.go(first.top, y=224), either.ins[1], 1712)
    await d.join(second.out, both.ins[0])
    await d.wire(either.out, both.ins[1], x=1920)
    await d.join(both.out, third.next)

    await d.frame("Bit 0", 48, 128, 800, 368)
    await d.frame("Bit 1", 864, 128, 800, 368)
    await d.frame("Bit 2", 1680, 128, 1088, 368)
    await d.frame("Bit 3", 2784, 128, 800, 368)
    await d.arrow(864, 88, 3584, 88, "The bits move this way")
    await d.text(
        "Each bit takes the value of the one before it, and the first one takes the opposite of the last one. So the "
        "counter fills with ones, and then with zeros.\n\n"
        "The And and the Or before bit 2 change nothing in that sequence. They are there for the other 8 values, which "
        "would go around in a sequence of their own.\n\n"
        "The first multiplexer of each bit keeps its value while CountEnable is 0, and the second one takes Data while "
        "Load is 1. Init puts the counter at 0001 at once.",
        0,
        1328,
        width=1120,
    )


if __name__ == "__main__":
    run("level4_johnson_counter_4bit", draw)
