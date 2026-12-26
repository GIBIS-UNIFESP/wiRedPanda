#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit parity checker

Inputs: Data[0..7] (a word with its parity bit), CascadeIn (Xored into the result, 0
when unconnected; to check a wider word, the Parity of another checker goes here)
Output: Parity (1 if the number of ones is odd, as it has to be in a word that
carries an odd-parity bit, and 0 if there is an error)

A tree of 7 Xor gates combines the bits two by two, and another one adds CascadeIn.
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the checker."""
    await d.title(
        "Parity checker", "Parity is 1 when an odd number of data bits are 1. If it is 0, a bit was changed on the way."
    )

    data = await d.switches(bus("Data", 8), 0, 176, 80)
    cascade_in = await d.switch("CascadeIn", 0, 848)

    pairs = [await d.gate("Xor", 192, 216 + (160 * pair)) for pair in range(4)]
    for bit, source in enumerate(data):
        await d.join(source, pairs[bit // 2].ins[bit % 2])
    fours = [await d.gate("Xor", 352, 296), await d.gate("Xor", 352, 616)]
    for number, pair in enumerate(pairs):
        await d.join(pair.out, fours[number // 2].ins[number % 2])
    eight = await d.gate("Xor", 512, 456)
    for number, four in enumerate(fours):
        await d.join(four.out, eight.ins[number])

    parity = await d.gate("Xor", 688, 464)
    await d.join(eight.out, parity.ins[0])
    await d.wire(cascade_in.out, parity.ins[1], x=640)
    await d.leds([parity.out], ["Parity"], 848)

    await d.frame("Two by two", 160, 144, 448, 624)
    await d.text(
        "An Xor is 1 when only one of its inputs is. A tree of them tells if the number of ones in all the inputs is "
        "odd.\n\n"
        "The sender adds a bit to each word, to make its number of ones odd. If a wire changes one of the bits, the "
        "number of ones is even here, and Parity is 0.\n\n"
        "For a longer word, connect the Parity of one checker to the CascadeIn of the next.",
        0,
        944,
        width=880,
    )


if __name__ == "__main__":
    run("level2_parity_checker", draw)
