#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Parity Checker IC (8-bit)

Tells whether the number of 1-bits in a word is odd, as it has to be in a word that
carries an odd-parity bit.

Inputs:
  - Data[0..7]: the word, with its parity bit
  - CascadeIn: cascade input, XORed into the result. It is 0 when
    unconnected. To check a wider word, the Parity of another checker goes here

Outputs:
  - Parity: 1 = odd (valid), 0 = error

Circuit (ParityBuilder, shared with the parity generator):
  - A tree of 7 XOR gates combines the data bits two by two
  - Another XOR gate adds CascadeIn

Usage:
    python create_level2_parity_checker.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import ParityBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ParityBuilder(mcp, is_checker=True).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Parity Checker IC")))
