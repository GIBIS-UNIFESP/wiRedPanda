#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Clock-gated decoder

Turns the clock into 8 clocks, of which only the one at Addr runs. It is for register
files made of level6_register_8bit: it clocks one register out of 8.

Inputs: Addr[0..2], WriteEnable, Clock
Outputs: Out[0..7]. Out[Addr] is Clock while WriteEnable is 1. The other ones, and all of
them while WriteEnable is 0, are 0
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the decoder."""
    await d.title(
        "Clock for one of 8", "Gives Clock to the output at Addr, while WriteEnable is 1. The other ones get 0."
    )

    decoder = await d.chip("level2_decoder_3to8", 256, 416, "WHICH ONE")
    first, *others = await d.switches([*bus("Addr", 3), "WriteEnable", "Clock"], 0, 392, 104)
    await d.join(first, decoder["Addr[0]"])
    for x, pin, name in zip((112, 160, 208), others, ("Addr[1]", "Addr[2]", "Enable"), strict=False):
        await d.wire(pin, decoder[name], x=x)

    gates = [await d.gate("And", 624, 176 + (80 * number)) for number in range(8)]
    for number, gate in enumerate(gates):
        source = decoder[f"Out[{number}]"]
        # The one in the middle is in line with its gate
        turn = None if number == 3 else 368 + (48 * (number if number < 3 else 7 - number))
        await d.wire(source, gate.ins[0], x=turn)
    await d.branch(others[-1], 576, *(gate.ins[1] for gate in gates))
    await d.leds([gate.out for gate in gates], bus("Out", 8), 768)

    await d.frame("Clock gates", 600, 128, 136, 672)
    await d.text(
        "The decoder turns on the output at Addr, and its And gate lets Clock through. The other gates stay closed.\n\n"
        "With one register at each output, only one of them gets the clock, and so takes a new value.",
        0,
        912,
        width=832,
    )


if __name__ == "__main__":
    run("level5_clock_gated_decoder", draw)
