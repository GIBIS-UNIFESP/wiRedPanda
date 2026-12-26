#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Full adder

Inputs: A, B, CarryIn
Outputs: Sum, CarryOut

Two half adders in a row, and an Or gate for their carries.
"""

from ic_drawing import Drawing, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the adder."""
    await d.title("Full adder", "Adds three bits: one digit of A and of B, and the carry of the digit before.")

    a = await d.switch("A", 0, 176)
    b = await d.switch("B", 0, 256)
    carry_in = await d.switch("CarryIn", 0, 456)

    sum1 = await d.gate("Xor", 272, 184)
    carry1 = await d.gate("And", 272, 360)
    await d.branch(a.out, 128, sum1.ins[0], carry1.ins[1])
    await d.branch(b.out, 176, sum1.ins[1], carry1.ins[0])

    sum2 = await d.gate("Xor", 560, 192)
    carry2 = await d.gate("And", 560, 288)
    await d.branch(sum1.out, 448, sum2.ins[0], carry2.ins[0])
    await d.branch(carry_in.out, 496, sum2.ins[1], carry2.ins[1])

    any_carry = await d.gate("Or", 768, 352)
    await d.wire(carry2.out, any_carry.ins[0], x=704)
    await d.join(carry1.out, any_carry.ins[1])
    await d.leds([sum2.out, any_carry.out], ["Sum", "CarryOut"], 928)

    await d.frame("A + B", 224, 128, 160, 288)
    await d.frame("Adds CarryIn", 528, 128, 144, 208)
    await d.notes(
        1056,
        112,
        heading("Truth table"),
        table(
            "A | B | CarryIn | CarryOut | Sum",
            "0 | 0 | 0 | 0 | 0",
            "0 | 0 | 1 | 0 | 1",
            "0 | 1 | 0 | 0 | 1",
            "0 | 1 | 1 | 1 | 0",
            "1 | 0 | 0 | 0 | 1",
            "1 | 0 | 1 | 1 | 0",
            "1 | 1 | 0 | 1 | 0",
            "1 | 1 | 1 | 1 | 1",
        ),
    )
    await d.text(
        "Each frame is a half adder: an Xor for the sum, and an And for the carry. The first one adds A and B, and the "
        "second one adds CarryIn to the result.\n\n"
        "At most one of the two gives a carry, so an Or is enough to put them together.",
        0,
        544,
        width=976,
    )


if __name__ == "__main__":
    run("level2_full_adder_1bit", draw)
