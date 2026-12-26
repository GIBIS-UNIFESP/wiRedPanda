#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit binary counter

Inputs (like the ones of the 74161, but all of them act when they are 1):
  - Clock
  - CountEnable: 1 counts, 0 holds the value
  - Load: stores Data when Clock goes to 1, and wins over CountEnable
  - Reset: clears the counter at once, without waiting for Clock
  - Data[0..3]: value to load
Outputs: Q[0..3], which goes 0, 1, ... 15, 0
"""

from ic_drawing import Drawing, bus, run
from ic_shapes import loading_counter


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title("4-bit counter", "Counts from 0 to 15, and starts again. Q[0] is worth 1, and Q[3] is worth 8.")

    clock, count_enable, load, reset = await d.switches(["Clock", "CountEnable", "Load", "Reset"], 0, 1136)
    data = await d.switches(bus("Data", 4), 0, 1520)
    not_reset = await d.gate("Not", 112, reset.y)
    await d.join(reset, not_reset.ins[0])
    await loading_counter(
        d,
        await d.go(await d.go(count_enable, x=112), y=248),
        clock=clock,
        load=load,
        data=data,
        clear=not_reset.out,
        mux="level2_mux_2to1",
        flip_flop="level1_d_flip_flop",
    )

    await d.text(
        "To add 1 to a binary number, change its bits from the first one up to the first 0: 0111 becomes 1000. So a "
        "bit changes when all the bits before it are 1. The And gates find that out, on the way down from bit to bit, "
        "and the Xor gates change the bits. While CountEnable is 0, no bit changes.\n\n"
        "While Load is 1, the multiplexers give the flip-flops Data instead. Reset clears them at once, without "
        "waiting for Clock.",
        0,
        1904,
        width=1104,
    )


if __name__ == "__main__":
    run("level4_binary_counter_4bit", draw)
