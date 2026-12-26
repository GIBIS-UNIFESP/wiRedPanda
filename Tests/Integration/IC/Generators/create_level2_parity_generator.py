#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Parity Generator IC (4-bit)

Given 4 data bits, generates the odd-parity bit: the bit that makes the total
number of 1-bits (data plus parity) odd. Feeding the data and this bit to
level2_parity_checker gives 1.

Inputs:
  - Data[0..3]
  - CascadeIn: cascade input, XORed into the parity. It is 0 when unconnected.
    For a wider word, the CascadeOut of another generator goes here

Outputs:
  - Parity: odd-parity bit, NOT(XOR of all inputs and CascadeIn)
  - CascadeOut: XOR of all inputs and CascadeIn, for chaining. Parity itself
    can't be chained: each block would invert the running XOR again.

Circuit (ParityBuilder, shared with the parity checker):
  - A tree of 3 XOR gates combines the data bits two by two
  - Another XOR gate adds CascadeIn, and a NOT gate gives the odd-parity bit

Usage:
    python create_level2_parity_generator.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import ParityBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ParityBuilder(mcp, is_checker=False).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Parity Generator IC")))
