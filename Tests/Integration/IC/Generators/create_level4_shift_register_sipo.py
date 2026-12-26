#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Shift register with serial input and parallel output

Inputs: Clock, SerialIn
Outputs: Q[0..3]

When Clock goes to 1, SerialIn is stored in Q[0], and the other bits move from Q[0]
towards Q[3]. After four clocks, Q[3] is the bit that came in first.
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw the register."""
    await d.title("Serial to parallel", "Takes bits one by one, and gives the last four at once.")

    clock = d.rail((await d.switch("Clock", 0, 544)).out)
    before = (await d.switch("SerialIn", 0, 640)).out
    for bit in range(4):
        x = 224 + (272 * bit)
        # Each flip-flop is 16 lower than the one before it, so that the wire between them is straight.
        memory = await d.chip("level1_d_flip_flop", x, 368 + (16 * bit), f"BIT {bit}")
        if bit == 0:
            await d.wire(before, memory["D"], x=128)
        else:
            await d.join(before, memory["D"])
        await clock.tap(x - 48, memory["Clock"])
        before = await d.go(memory["Q"], x=x + 128)
        await d.wire(before, await d.led(f"Q[{bit}]", x + 176, 216), y=216)

    await d.frame("Memory", 192, 304, 928, 208, "Green")
    await d.arrow(400, 160, 1264, 160, "The bits move this way")
    await d.text(
        "Every time that Clock goes to 1, each flip-flop takes the value of the one before it, and the first one takes "
        "SerialIn. After four times, Q[3] is the bit that came in first.",
        0,
        736,
        width=1056,
    )


if __name__ == "__main__":
    run("level4_shift_register_sipo", draw)
