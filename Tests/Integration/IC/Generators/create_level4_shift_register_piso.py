#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Shift register with parallel input and serial output

Inputs: Clock, Load, Data[0..3]
Output: SerialOut

When Clock goes to 1:
  - If Load is 1, the four bits of Data are stored
  - If Load is 0, the bits move one place towards SerialOut, and a 0 comes in at the
    other end. Data[0] comes out first, and Data[3] last
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the register."""
    await d.title(
        "Parallel to serial", "Takes four bits at once, and gives them one by one: Data[0] first, and Data[3] last."
    )

    clock = await d.switch("Clock", 0, 176)
    load = await d.switch("Load", 0, 528)
    data = await d.switches(bus("Data", 4), 0, 624)
    zero = await d.part("InputGnd", 0, 400)

    pick = await d.chip("level4_bus_mux_4bit", 352, 416, "SHIFT OR LOAD")
    memories = [await d.chip("level1_d_flip_flop", 720, 496 + (128 * bit), f"BIT {bit}") for bit in range(4)]
    await d.wire(load.out, pick["Sel"], x=304)
    await d.join(zero.out, pick["In0[3]"])
    await d.branch(clock.out, 464, *(memory["Clock"] for memory in memories))
    for bit, memory in enumerate(memories):
        await d.wire(data[bit], pick[f"In1[{bit}]"], x=112 + (48 * bit))
        await d.wire(pick[f"Out[{bit}]"], memory["D"], x=656 - (48 * bit))
        # Each bit goes back over the others, to the input of the one before it.
        if bit > 0:
            node = await d.go(await d.go(memory["Q"], x=800 + (48 * bit)), y=320 - (32 * bit))
            await d.route(node, pick[f"In0[{bit - 1}]"], 352 - (48 * bit))
    await d.leds([memories[0]["Q"]], ["SerialOut"], 1024)

    await d.frame("Memory", 688, 432, 128, 544, "Green")
    await d.text(
        "While Load is 1, the multiplexer gives Data to the flip-flops. While it is 0, it gives each one the value of "
        "the next one, and a 0 to the last one. So every time that Clock goes to 1, all the bits move one place "
        "towards bit 0, which is the one that comes out.",
        0,
        1024,
        width=1072,
    )


if __name__ == "__main__":
    run("level4_shift_register_piso", draw)
