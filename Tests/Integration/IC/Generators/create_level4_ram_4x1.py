#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory with 4 words of 1 bit

Inputs: Address[0..1], DataIn, WriteEnable (stores DataIn at Address when Clock goes to
1), Clock, Reset (clears every word at once when it is 1, without waiting for Clock)
Output: DataOut (the word at Address, at any time)
"""

from ic_drawing import Drawing, run
from ic_shapes import one_bit_ram


async def draw(d: Drawing) -> None:
    """Draw the memory."""
    await one_bit_ram(d, bits=2, decoder_name="level2_decoder_2to4", multiplexer_name="level2_mux_4to1")


if __name__ == "__main__":
    run("level4_ram_4x1", draw)
