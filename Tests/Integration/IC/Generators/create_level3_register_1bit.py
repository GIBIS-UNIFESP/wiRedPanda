#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
1-bit register

Inputs: Data, Clock, WriteEnable, Reset (acts when it is 1, without waiting for Clock)
Outputs: Q, Q_bar

A D flip-flop stores the bit. A multiplexer gives it Data when WriteEnable is 1, and
its own Q, which keeps the value, when it is 0.
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw the register."""
    await d.title(
        "1-bit register", "Remembers one bit. When Clock goes to 1, it takes Data, but only if WriteEnable is 1."
    )

    data = await d.switch("Data", 0, 232)
    clock = await d.switch("Clock", 0, 328)
    write_enable = await d.switch("WriteEnable", 0, 424)
    reset = await d.switch("Reset", 0, 520)

    pick = await d.mux(208, 224)
    memory = await d.part("DFlipFlop", 400, 240)
    not_reset = await d.gate("Not", 208, 520)
    await d.join(data.out, pick["In1"])
    await d.wire(write_enable.out, pick["S0"], x=pick["S0"].x)
    await d.join(pick.out, memory["Data"])
    await d.wire(clock.out, memory["Clock"], x=320)
    await d.join(reset.out, not_reset.ins[0])
    await d.wire(not_reset.out, memory["~Clear"], x=memory["~Clear"].x)

    # Q goes back over the parts to the multiplexer.
    q, q_bar = memory.outs
    node = await d.go(q, x=576)
    await d.join(node, await d.led("Q", 656, 224))
    await d.wire(await d.go(node, y=144), pick["In0"], x=160)
    await d.wire(q_bar, await d.led("Q_bar", 656, 320, "Red"), x=528)

    await d.frame("Choose", 176, 176, 128, 128)
    await d.frame("Memory", 368, 176, 128, 128, "Green")
    await d.text(
        "The flip-flop takes a new value every time that Clock goes to 1. While WriteEnable is 0, the multiplexer "
        "gives it back its own Q, so it stays the same.\n\n"
        "Reset puts Q at 0 at once, without waiting for Clock.",
        0,
        608,
        width=704,
    )


if __name__ == "__main__":
    run("level3_register_1bit", draw)
