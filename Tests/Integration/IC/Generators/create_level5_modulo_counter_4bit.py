#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit counter with a modulo

Inputs: Clock, Modulo[0..3] (how many numbers it counts, where 0 means 16), Reset (clears
the counter at once when it is 1, without waiting for Clock)
Outputs: Q[0..3], which goes 0, 1, ... Modulo - 1, 0, and Overflow, which is 1 during the
last number

If Modulo gets lower than the current number, the counter goes to 0 when Clock goes to 1.
"""

from ic_drawing import Drawing, Pin, bus, run
from ic_shapes import counter


async def draw(d: Drawing) -> None:
    """Draw the counter."""
    await d.title(
        "Counter with a modulo", "Counts from 0 to Modulo - 1, and starts again. With Modulo = 10, it goes from 0 to 9."
    )

    clock = (await d.switch("Clock", 0, 1136)).out
    modulo = [
        (await d.switch(name, 0, y)).out for name, y in zip(bus("Modulo", 4), (1232, 1360, 1520, 1680), strict=True)
    ]
    reset = (await d.switch("Reset", 0, 1808)).out
    not_reset = await d.gate("Not", 144, reset.y)
    await d.join(reset, not_reset.ins[0])

    # The next number only gets to the flip-flops if the current one is less than the last.
    not_yet = []

    async def pick(_bit: int, next_value: Pin) -> Pin:
        gate = await d.gate("And", next_value.x + 96, next_value.y + 8)
        await d.join(next_value, gate.ins[0])
        not_yet.append(gate.ins[1])
        return gate.out

    values = await counter(d, 256, None, pick, flip_flop="level1_d_flip_flop", clock=clock, clear=not_reset.out)

    # Modulo - 1: a bit changes when all the bits before it are 0.
    last = [await d.gate("Not", 560, modulo[0].y), *[await d.gate("Xnor", 560, pin.y - 8) for pin in modulo[1:]]]
    any1 = await d.gate("Or", 240, modulo[1].y + 72)
    any2 = await d.gate("Or", 400, modulo[2].y + 72)
    node = await d.go(modulo[0], x=144)
    await d.rows(node, last[0].ins[0], last[1].ins[0], any1.ins[1])
    await d.join(await d.branch(modulo[1], 192, any1.ins[0]), last[1].ins[1])
    await d.join(await d.branch(modulo[2], 304, any2.ins[1]), last[2].ins[1])
    await d.branch(any1.out, 352, last[2].ins[0], any2.ins[0])
    await d.wire(any2.out, last[3].ins[0], x=512)
    await d.join(modulo[3], last[3].ins[1])
    await d.frame("Modulo - 1", 112, 1176, 528, 560, "Orange")

    compare = await d.chip("level3_comparator_4bit", 1136, 1200, "COMPARE")
    for bit in range(4):
        value = await d.go(values[bit], x=1088 - (48 * bit))
        await d.join(value, await d.led(f"Q[{bit}]", 1152, value.y))
        await d.wire(value, compare[f"A[{bit}]"], y=compare[f"A[{bit}]"].y)
        await d.wire(last[bit].out, compare[f"B[{bit}]"], x=944 + (48 * bit))

    less = await d.go(compare["Less"], x=1248)
    is_last = await d.gate("Not", 1296, less.y)
    await d.join(less, is_last.ins[0])
    await d.leds([is_last.out], ["Overflow"], 1424, "Blue")
    node = await d.go(await d.go(less, y=1072), x=not_yet[0].x - 48)
    await d.rows(node, *not_yet)

    await d.text(
        "This counter adds 1 every time that Clock goes to 1, like any other. But the And gates let the next number "
        "through only while the current one is less than Modulo - 1. After that number, the flip-flops get 0.\n\n"
        "Overflow is 1 during the last number. Reset clears the flip-flops at once, without waiting for Clock.",
        0,
        1904,
        width=1120,
    )


if __name__ == "__main__":
    run("level5_modulo_counter_4bit", draw)
