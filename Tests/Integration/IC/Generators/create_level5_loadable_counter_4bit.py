#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit loadable counter

Inputs: Clock, Load (stores Data when Clock goes to 1), Data[0..3]
Outputs: Q[0..3], which goes 0, 1, ... 15, 0

While Load is 0 it counts all the time: there is no input to hold the value.
"""

from ic_drawing import Drawing, bus, run
from ic_shapes import loading_counter


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title("Loadable counter", "Counts from 0 to 15, and starts again. It can also start from another number.")

    clock, load = await d.switches(["Clock", "Load"], 0, 1136)
    data = await d.switches(bus("Data", 4), 0, 1328)
    await loading_counter(
        d, None, clock=clock, load=load, data=data, mux="level2_mux_2to1", flip_flop="level1_d_flip_flop"
    )

    await d.text(
        "Every time that Clock goes to 1, the first bit changes. Each of the others changes when all the bits before "
        "it are 1. The And gates find that out, on the way down from bit to bit, and the Xor gates change the "
        "bits.\n\n"
        "While Load is 1, the multiplexers give the flip-flops Data instead, and the counter goes on from there.",
        0,
        1712,
        width=1104,
    )


if __name__ == "__main__":
    run("level5_loadable_counter_4bit", draw)
