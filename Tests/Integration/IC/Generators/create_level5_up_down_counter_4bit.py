#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit up and down counter

Inputs: Clock, Direction (1 counts up, 0 counts down), Enable (0 holds the value), Reset
(clears the counter at once when it is 1, without waiting for Clock)
Outputs: Q[0..3]
"""

from ic_drawing import Drawing, Pin, bus, run
from ic_shapes import counter


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title("Up and down counter", "Counts up while Direction is 1, and down while it is 0.")

    clock, direction, enable, reset = await d.switches(["Clock", "Direction", "Enable", "Reset"], 0, 1136)
    not_reset = await d.gate("Not", 112, reset.y)
    await d.join(reset, not_reset.ins[0])

    async def pick(_bit: int, next_value: Pin) -> Pin:
        return next_value

    values = await counter(
        d,
        160,
        await d.go(await d.go(enable, x=112), y=248),
        pick,
        flip_flop="level1_d_flip_flop",
        clock=clock,
        clear=not_reset.out,
        direction=direction,
    )
    await d.leds(values, bus("Q", 4), values[0].x + 48)

    await d.text(
        "To add 1, change the bits from the first one up to the first 0: 0111 becomes 1000. To subtract 1, change them "
        "up to the first 1: 1000 becomes 0111. So a bit changes when all the bits before it are the same as Direction, "
        "and the Xnor gates compare them.\n\n"
        "While Enable is 0, no bit changes. Reset clears all of them at once, without waiting for Clock.",
        0,
        1520,
        width=960,
    )


if __name__ == "__main__":
    run("level5_up_down_counter_4bit", draw)
