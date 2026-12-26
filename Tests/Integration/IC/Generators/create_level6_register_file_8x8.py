#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Register file with 8 registers of 8 bits. The same circuit as level5_register_file_8x8, with a
name of its own: the processors, which are made of the ICs of level 6 and up, use this one

Inputs: WriteAddr[0..2], ReadAddr1[0..2], ReadAddr2[0..2], DataIn[0..7], WriteEnable
(stores DataIn at WriteAddr when Clock goes to 1), Clock
Outputs: ReadData1[0..7] and ReadData2[0..7] (the registers at ReadAddr1 and ReadAddr2, at
any time)
"""

from ic_drawing import Drawing, run
from ic_shapes import register_file_8x8


async def draw(d: Drawing) -> None:
    """Draw the register file."""
    await register_file_8x8(d, register_file="level5_register_file_4x4", bus_multiplexer="level4_bus_mux_8bit")


if __name__ == "__main__":
    run("level6_register_file_8x8", draw)
