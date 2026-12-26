#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 5-to-32 Decoder IC

The output whose number is on the address inputs is 1, and the others are 0.

Inputs:
  - Addr[0..4]
  - Enable: 0 forces all outputs to 0. It is 1 when unconnected

Outputs:
  - Out[0..31]

Circuit (DecoderBuilder, shared by all the decoders):
  - 5 NOT gates invert the address
  - 32 AND gates, one per output, combine Enable with each address bit or its
    inverse

Usage:
    python create_level2_decoder_5to32.py
"""

import asyncio
import sys

from ic_builder_base import run_ic_builder
from ic_builder_helpers import DecoderBuilder


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await DecoderBuilder(mcp, address_bits=5).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "5-to-32 Decoder IC")))
