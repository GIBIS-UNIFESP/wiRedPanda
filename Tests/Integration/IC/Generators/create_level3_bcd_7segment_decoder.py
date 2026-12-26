#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Decoder from BCD to 7 segments

Inputs: BCD[0..3] (a decimal digit)
Outputs: SegmentA to SegmentG (1 = lit). They are all off for 10 to 15, which are
not decimal digits

  AAA
 F   B
  GGG
 E   C
  DDD
"""

from ic_drawing import Drawing, bus, heading, run, table

# The digits that light each segment
DIGITS_BY_SEGMENT = {
    "A": [0, 2, 3, 5, 6, 7, 8, 9],
    "B": [0, 1, 2, 3, 4, 7, 8, 9],
    "C": [0, 1, 3, 4, 5, 6, 7, 8, 9],
    "D": [0, 2, 3, 5, 6, 8, 9],
    "E": [0, 2, 6, 8],
    "F": [0, 4, 5, 6, 8, 9],
    "G": [2, 3, 4, 5, 6, 8, 9],
}

MAX_GATE_INPUTS = 8


async def draw(d: Drawing) -> None:
    """Draw the decoder."""
    await d.title("BCD to 7-segment decoder", "Tells which segments of a display to light to show a decimal digit.")

    # Each bit goes across in two wires, and the gates hang below them.
    digits = [await d.gate("And", 304 + (96 * digit), 688, 4, angle=90) for digit in range(10)]
    for bit, source in enumerate(await d.switches(bus("BCD", 4), 0, 176, 112)):
        node = await d.go(source, x=112)
        inverter = await d.gate("Not", 176, source.y + 56)
        await d.wire(node, inverter.ins[0], y=source.y + 56)
        for value, rail in enumerate((inverter.out, node)):
            await d.columns(rail, *(gate.ins[bit] for digit, gate in enumerate(digits) if (digit >> bit) % 2 == value))
    for digit, gate in enumerate(digits):
        await d.text(str(digit), gate.out.x + 12, 720)

    # The digits go down, and each segment takes the wires of the digits that light it.
    y = 864.0
    targets: list[list] = [[] for _ in digits]
    for segment, lit_by in DIGITS_BY_SEGMENT.items():
        # The highest digit is at the right, and goes to the top input.
        numbers = sorted(lit_by, reverse=True)
        first = numbers[:MAX_GATE_INPUTS]
        gate = await d.gate("Or", 1328, y, len(first))
        for port, digit in enumerate(first):
            targets[digit].append(gate.ins[port])
        lit = gate.out
        bottom = gate.ins[-1].y
        if len(numbers) > MAX_GATE_INPUTS:
            both = await d.gate("Or", 1488, y + 8)
            await d.join(gate.out, both.ins[0])
            corner = await d.part("Node", 1408, bottom + 16)
            await d.wire(corner.out, both.ins[1], y=both.ins[1].y)
            targets[numbers[-1]].append(corner.ins[0])
            lit = both.out
            bottom += 16
        await d.leds([lit], [f"Segment{segment}"], 1648)
        y = bottom + 56 + (8 * len(DIGITS_BY_SEGMENT.get(chr(ord(segment) + 1), [])))
    for gate, pins in zip(digits, targets, strict=True):
        await d.rows(gate.out, *pins)

    await d.frame("One And for each digit", 80, 640, 1184, 112)
    await d.frame("One Or for each segment", 1296, 768, 464, y - 768, "Green")
    await d.notes(
        1360,
        128,
        heading("Segments"),
        table(
            "Digit | A | B | C | D | E | F | G",
            *(
                " | ".join([str(digit), *(str(int(digit in lit_by)) for lit_by in DIGITS_BY_SEGMENT.values())])
                for digit in range(10)
            ),
        ),
    )
    await d.text(
        "Segments A to F go around the display, from the top one and to the right, and G is the one in the middle.\n\n"
        "Each digit has an And that is 1 only for its number. Each segment has an Or of the digits that light it. "
        "SegmentC needs two, because it is lit by 9 digits, and a gate has 8 inputs at most.\n\n"
        "From 10 to 15 no And is 1, so the display stays dark.",
        0,
        880,
        width=272,
    )


if __name__ == "__main__":
    run("level3_bcd_7segment_decoder", draw)
