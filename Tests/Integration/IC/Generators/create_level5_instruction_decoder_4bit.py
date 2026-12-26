#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit instruction decoder

Inputs: Instruction[0..3]
Outputs: Op[0..15], one for each instruction. Only the one of the current instruction is 1
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the decoder."""
    await d.title("Instruction decoder", "Turns on the output of the current instruction, out of 16.")

    decoder = await d.chip("level2_decoder_4to16", 320, 776, "WHICH ONE")
    for bit, pin in enumerate(await d.switches(bus("Instruction", 4), 0, 632)):
        await d.join(pin, decoder[f"Addr[{bit}]"])
    for number in range(16):
        await d.join(decoder[f"Out[{number}]"], await d.led(f"Op[{number}]", 640, 176 + (80 * number)))

    await d.text(
        "Instruction is a number from 0 to 15, and each output is for one of them. The rest of a processor uses the "
        "outputs to know what to do.",
        0,
        1072,
        width=400,
    )


if __name__ == "__main__":
    run("level5_instruction_decoder_4bit", draw)
