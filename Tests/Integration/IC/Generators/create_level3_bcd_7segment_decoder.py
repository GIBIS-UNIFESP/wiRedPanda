#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create BCD to 7-Segment Decoder IC

Inputs: BCD[0..3] (a decimal digit)
Outputs: SegmentA to SegmentG (1 = lit)
         All segments are off for the values 10 to 15, which are not BCD digits.

  AAA
 F   B
  GGG
 E   C
  DDD

Digit   BCD   A B C D E F G
0      0000   1 1 1 1 1 1 0
1      0001   0 1 1 0 0 0 0
2      0010   1 1 0 1 1 0 1
3      0011   1 1 1 1 0 0 1
4      0100   0 1 1 0 0 1 1
5      0101   1 0 1 1 0 1 1
6      0110   1 0 1 1 1 1 1
7      0111   1 1 1 0 0 0 0
8      1000   1 1 1 1 1 1 1
9      1001   1 1 1 1 0 1 1

Circuit:
- 4 NOT gates and 10 AND gates find which digit it is
- An OR gate per segment combines the digits that light it. SegmentC is lit by 9
  digits and a gate has at most 8 inputs, so it takes a second gate

Usage:
    python create_level3_bcd_7segment_decoder.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder

MAX_GATE_INPUTS = 8

# The digits that light each segment: the columns of the table above
DIGITS_BY_SEGMENT = {
    "A": [0, 2, 3, 5, 6, 7, 8, 9],
    "B": [0, 1, 2, 3, 4, 7, 8, 9],
    "C": [0, 1, 3, 4, 5, 6, 7, 8, 9],
    "D": [0, 2, 3, 5, 6, 8, 9],
    "E": [0, 2, 6, 8],
    "F": [0, 4, 5, 6, 8, 9],
    "G": [2, 3, 4, 5, 6, 8, 9],
}


class BCD7SegmentDecoderBuilder(ICBuilderBase):
    """Builder for BCD to 7-Segment Decoder IC"""

    async def _create_or(self, x: float, y: float, label: str, sources: "list[int]") -> "int | None":
        """Create an OR gate with one input per source."""
        or_id = await self.create_element("Or", x, y, label)
        if or_id is None:
            return None
        if len(sources) > 2 and await self.resize_input(or_id, len(sources)) is None:
            return None
        if not await self.connect_all(*((source_id, (or_id, port)) for port, source_id in enumerate(sources))):
            return None
        return or_id

    async def create(self) -> bool:
        """Create the BCD to 7-Segment Decoder IC"""
        await self.begin_build("BCD 7-Segment Decoder")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, bus("BCD", 4))
        inverted = await self.create_column(
            "Not", x + HORIZONTAL_GATE_SPACING, y, [f"not_bcd{bit}" for bit in range(4)]
        )
        digits = await self.create_column(
            "And", x + (2 * HORIZONTAL_GATE_SPACING), y, [f"digit{digit}" for digit in range(10)]
        )
        if inputs is None or inverted is None or digits is None:
            return False
        for bit in range(4):
            if not await self.connect(inputs[bit], inverted[bit]):
                return False
        for digit, and_id in enumerate(digits):
            if await self.resize_input(and_id, 4) is None:
                return False
            for bit in range(4):
                source_id = inputs[bit] if digit & (1 << bit) else inverted[bit]
                if not await self.connect(source_id, and_id, target_port=bit):
                    return False

        or_x = x + (3.5 * HORIZONTAL_GATE_SPACING)
        for row, (segment, lit_by) in enumerate(DIGITS_BY_SEGMENT.items()):
            # A gate with 8 inputs is taller than one step.
            row_y = y + (2 * row * VERTICAL_STAGE_SPACING)
            sources = [digits[digit] for digit in lit_by]
            or_id = await self._create_or(or_x, row_y, f"segment{segment}", sources[:MAX_GATE_INPUTS])
            if or_id is not None and len(sources) > MAX_GATE_INPUTS:
                or_id = await self._create_or(
                    or_x + (1.5 * HORIZONTAL_GATE_SPACING),
                    row_y,
                    f"segment{segment}2",
                    [or_id, *sources[MAX_GATE_INPUTS:]],
                )
            led_id = await self.create_element("Led", or_x + (3 * HORIZONTAL_GATE_SPACING), row_y, f"Segment{segment}")
            if or_id is None or led_id is None or not await self.connect(or_id, led_id):
                return False

        return await self.save_component("level3_bcd_7segment_decoder")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await BCD7SegmentDecoderBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "BCD to 7-Segment Decoder IC")))
