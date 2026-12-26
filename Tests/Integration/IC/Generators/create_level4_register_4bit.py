#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit register

Inputs: Data[0..3], Clock, WriteEnable, Reset (acts when it is 1, without waiting for Clock)
Outputs: Q[0..3]
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the register."""
    await d.title(
        "4-bit register", "Remembers a number. When Clock goes to 1, it takes Data, but only if WriteEnable is 1."
    )

    data = await d.switches(bus("Data", 4), 0, 464)
    clock, write_enable, reset = await d.switches(["Clock", "WriteEnable", "Reset"], 0, 848)

    pick = await d.chip("level4_bus_mux_4bit", 352, 368, "Q OR DATA")
    memories = [await d.part("DFlipFlop", 720, 360 + (128 * bit)) for bit in range(4)]
    await d.wire(write_enable, pick["Sel"], x=304)
    for bit, memory in enumerate(memories):
        await d.wire(data[bit], pick[f"In1[{bit}]"], x=112 + (48 * bit))
        if bit == 0:
            await d.join(pick["Out[0]"], memory["Data"])
        else:
            await d.wire(pick[f"Out[{bit}]"], memory["Data"], x=608 - (48 * bit))
        # Each bit goes back over the others to the multiplexer.
        node = await d.go(memory["Q"], x=848 + (48 * bit))
        await d.join(node, await d.led(f"Q[{bit}]", 1056, node.y))
        await d.route(await d.go(node, y=240 - (32 * bit)), pick[f"In0[{bit}]"], 304 - (48 * bit))

    await d.branch(clock, 656, *(memory["Clock"] for memory in memories))
    not_reset = await d.gate("Not", 112, reset.y)
    await d.join(reset, not_reset.ins[0])
    node = await d.go(not_reset.out, x=608)
    for memory in reversed(memories):
        node = await d.go(node, y=memory["~Clear"].y + 32)
        await d.join(await d.go(node, x=memory["~Clear"].x), memory["~Clear"])

    await d.frame("Memory", 688, 304, 128, 544, "Green")
    await d.text(
        "The flip-flops take a new value every time that Clock goes to 1. While WriteEnable is 0, the multiplexer "
        "gives them back their own value, so they stay the same.\n\n"
        "Reset clears all of them at once, without waiting for Clock.",
        0,
        1136,
        width=1056,
    )


if __name__ == "__main__":
    run("level4_register_4bit", draw)
