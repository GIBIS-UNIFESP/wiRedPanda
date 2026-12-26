#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-to-3 priority encoder

Tells the number of the highest data input that is 1.

Inputs: Data[0..7], EI (enable input, 1 when unconnected: 0 forces all outputs to 0)
Outputs:
  - Addr[0..2]: number of the highest data input that is 1, or 0 if there is none
  - Valid: 1 if any data input is 1. It tells Data[0] apart from no input at all
  - EO (enable output): 1 if the encoder is enabled and no data input is 1

EI and EO chain encoders like in the 74148, but they are active when they are 1: the
EO of the encoder of the higher inputs goes to the EI of the next one.
"""

from ic_drawing import Drawing, bus, run

# From the row of Data[1] on, the rows are this far apart.
ROW = 160


async def draw(d: Drawing) -> None:
    """Draw the encoder."""
    await d.title("8-to-3 priority encoder", "Gives the number of the highest data input that is 1.")

    data = [(await d.switch("Data[0]", 0, 176)).out, *await d.switches(bus("Data", 8)[1:], 0, 368, ROW)]
    enable = await d.switch("EI", 0, 1424, on=True)

    # An input is the highest one if it is 1 and the ones after it are all 0. Each input
    # has its row, and a rail that goes up to the rows of the inputs before it.
    any_data = await d.gate("Or", 384, 232, 8)
    none_after = [
        await d.gate("Nor" if number < 6 else "Not", 384, data[number].y + 72, 7 - number if number < 5 else 0)
        for number in range(1, 7)
    ]
    highest = [await d.gate("And", 544, data[number].y + 8) for number in range(1, 7)]
    await d.join(data[0], any_data.ins[0])
    last = data[7]
    for number in range(1, 8):
        node = await d.go(data[number], x=96 + (32 * number))
        await d.rows(
            node,
            any_data.ins[number],
            *(none_after[before - 1].ins[number - before - 1] for before in range(1, number)),
        )
        if number < 7:
            await d.join(node, highest[number - 1].ins[0])
            await d.wire(none_after[number - 1].out, highest[number - 1].ins[1], x=496)
        else:
            last = node

    # Each address bit is the Or of the inputs whose number has that bit.
    digits = [await d.gate("Or", 960, 456 + (ROW * bit), 4) for bit in range(3)]
    for number, source in enumerate([*(gate.out for gate in highest), last], start=1):
        targets = []
        for bit, digit in enumerate(digits):
            numbers = [other for other in range(1, 8) if (other >> bit) % 2]
            if number in numbers:
                targets.append(digit.ins[numbers.index(number)])
        await d.branch(source, 672 + (32 * number), *targets)

    # All the outputs wait for EI.
    enabled = [await d.gate("And", 1232, 464 + (ROW * row)) for row in range(5)]
    for digit, gate in zip(digits, enabled[:3], strict=True):
        await d.join(digit.out, gate.ins[0])
    node = await d.go(await d.go(any_data.out, x=1104), y=936)
    await d.join(node, enabled[3].ins[0])
    no_data = await d.gate("Not", 1072, 1016, angle=90)
    await d.join(node, no_data.ins[0])
    await d.wire(no_data.out, enabled[4].ins[0], y=1096)
    await d.branch(enable.out, 1168, *(gate.ins[1] for gate in enabled))
    await d.leds([gate.out for gate in enabled[:3]], bus("Addr", 3), 1408)
    await d.leds([enabled[3].out], ["Valid"], 1408, "Blue")
    await d.leds([enabled[4].out], ["EO"], 1408, "Blue")

    await d.frame("Only the highest one", 352, 320, 288, 1040)
    await d.frame("Its number", 656, 320, 400, 1040, "Green")
    await d.frame("While EI is 1", 1200, 400, 144, 768, "Orange")
    await d.text(
        "Each data input goes to an And, together with a Nor of the inputs after it. So, of all the inputs that are "
        "1, only the highest one gets through. Data[7] has nothing after it.\n\n"
        "Each Or puts together the inputs whose number has that bit: Addr[0] is 1 for 1, 3, 5 and 7. Data[0] needs "
        "none, because its number is 0, and Valid tells it apart from no input at all.\n\n"
        "To use more inputs, connect the EO of the encoder of the higher ones to the EI of the next: it is 1 when "
        "none of them is.",
        0,
        1520,
        width=1120,
    )


if __name__ == "__main__":
    run("level2_priority_encoder_8to3", draw)
