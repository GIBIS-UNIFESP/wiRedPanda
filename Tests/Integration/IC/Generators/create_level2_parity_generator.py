#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit parity generator

Gives the odd-parity bit of a word: the one that makes the total number of ones, the
data and the parity bit together, odd. level2_parity_checker accepts that.

Inputs: Data[0..3], CascadeIn (Xored into the parity, 0 when unconnected; for a wider
word, the CascadeOut of another generator goes here)
Outputs: CascadeOut (the Xor of all inputs), Parity (its opposite)

Parity itself can't be chained: each generator would invert the result again.
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the generator."""
    await d.title("Parity generator", "Gives the bit that makes the number of ones odd, counting itself.")

    data = await d.switches(bus("Data", 4), 0, 176, 80)
    cascade_in = await d.switch("CascadeIn", 0, 528)

    pairs = [await d.gate("Xor", 192, 216), await d.gate("Xor", 192, 376)]
    for bit, source in enumerate(data):
        await d.join(source, pairs[bit // 2].ins[bit % 2])
    four = await d.gate("Xor", 352, 296)
    for number, pair in enumerate(pairs):
        await d.join(pair.out, four.ins[number])

    odd = await d.gate("Xor", 528, 304)
    await d.join(four.out, odd.ins[0])
    await d.wire(cascade_in.out, odd.ins[1], x=480)
    parity = await d.gate("Not", 720, 304)
    node = await d.go(odd.out, x=656)
    await d.wire(node, await d.led("CascadeOut", 880, 208, "Blue"), y=208)
    await d.join(node, parity.ins[0])
    await d.leds([parity.out], ["Parity"], 880)

    await d.frame("Two by two", 160, 144, 288, 304)
    await d.text(
        "The Xor gates tell if the number of ones in the data is odd. The Not gives a 1 when it is even, so that with "
        "this bit it becomes odd.\n\n"
        "For a longer word, connect the CascadeOut of one generator to the CascadeIn of the next, and use the Parity "
        "of the last one.",
        0,
        624,
        width=912,
    )


if __name__ == "__main__":
    run("level2_parity_generator", draw)
