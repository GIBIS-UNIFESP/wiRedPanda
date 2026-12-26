#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
2-to-4 decoder

Inputs: Addr[0..1], Enable (0 turns all outputs off; it is 1 when unconnected)
Outputs: Out[0..3], of which only the one whose number is on Addr is 1

2 Not gates give the opposite of each address bit, and each output is an And of Enable
and of each bit or its opposite.
"""

from ic_drawing import Drawing, run
from ic_shapes import decoder


async def draw(d: Drawing) -> None:
    """Draw the decoder."""
    await decoder(d, bits=2)


if __name__ == "__main__":
    run("level2_decoder_2to4", draw)
