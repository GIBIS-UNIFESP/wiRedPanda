#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Half adder

Inputs: A, B
Outputs: Sum (A Xor B), Carry (A And B)
"""

from ic_drawing import Drawing, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the adder."""
    await d.title("Half adder", "Adds two bits. The result has two digits: Sum is worth 1, and Carry is worth 2.")

    a = await d.switch("A", 0, 176)
    b = await d.switch("B", 0, 256)
    sum_ = await d.gate("Xor", 272, 184)
    carry = await d.gate("And", 272, 312)
    await d.branch(a.out, 128, sum_.ins[0], carry.ins[1])
    await d.branch(b.out, 176, sum_.ins[1], carry.ins[0])
    await d.leds([sum_.out, carry.out], ["Sum", "Carry"], 432)

    await d.frame("One gate for each digit", 224, 128, 288, 256)
    await d.notes(
        560,
        128,
        heading("A + B"),
        table("A | B | Carry | Sum", "0 | 0 | 0 | 0", "0 | 1 | 0 | 1", "1 | 0 | 0 | 1", "1 | 1 | 1 | 0"),
    )
    await d.text(
        "With both at 1, the result is 2, which is 10 in binary: Carry is 1, and Sum is 0.\n\n"
        "It is only half of an adder because it has no input for the carry of the digit before it.",
        0,
        416,
        width=784,
    )


if __name__ == "__main__":
    run("level2_half_adder", draw)
