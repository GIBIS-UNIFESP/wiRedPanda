#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-to-1 multiplexer

Inputs: Data[0..3], Sel[0..1] (number of the data input that goes to the output),
Enable (0 forces the output to 0; it is 1 when unconnected)
Output: Out
"""

from ic_drawing import Drawing, run
from ic_shapes import multiplexer


async def draw(d: Drawing) -> None:
    """Draw the multiplexer."""
    await multiplexer(d, data=4)


if __name__ == "__main__":
    run("level2_mux_4to1", draw)
