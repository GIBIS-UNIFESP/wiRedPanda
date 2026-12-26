#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory with 8 words of 1 bit

Inputs: Address[0..2], DataIn, WriteEnable (stores DataIn at Address when Clock goes to
1), Clock, Reset (clears every word at once when it is 1, without waiting for Clock)
Output: DataOut (the word at Address, at any time)
"""

from ic_drawing import Drawing, run
from ic_shapes import one_bit_ram


async def draw(d: Drawing) -> None:
    """Draw the memory."""
    await one_bit_ram(d, bits=3, decoder_name="level2_decoder_3to8", multiplexer_name="level2_mux_8to1")


if __name__ == "__main__":
    run("level4_ram_8x1", draw)
