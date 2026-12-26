#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit equality comparator

Inputs: A[0..3], B[0..3]
Output: Equal (1 if A and B are the same number)
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the comparator."""
    await d.title("Equality comparator", "Equal is 1 when A and B are the same number.")

    a_bits = await d.switches(bus("A", 4), 0, 176)
    b_bits = await d.switches(bus("B", 4), 0, 560)
    equal = await d.gate("And", 560, 328, 4)
    for bit in range(4):
        same = await d.gate("Xnor", 368, 184 + (96 * bit))
        await d.join(a_bits[bit], same.ins[0])
        await d.wire(b_bits[bit], same.ins[1], x=128 + (48 * bit))
        await d.join(same.out, equal.ins[bit])
    await d.leds([equal.out], ["Equal"], 720)

    await d.frame("Same bit", 320, 128, 176, 400)
    await d.text(
        "An Xnor is 1 when its two inputs are the same. There is one for each bit, and the And is 1 only if all of "
        "them are.",
        336,
        592,
        width=448,
    )


if __name__ == "__main__":
    run("level3_comparator_4bit_equality", draw)
