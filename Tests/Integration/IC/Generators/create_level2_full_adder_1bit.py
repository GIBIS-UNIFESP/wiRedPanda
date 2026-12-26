#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Full Adder IC

Adds three bits.

Inputs: A, B, CarryIn
Outputs: Sum, CarryOut

Circuit: two half adders in a row, and an OR gate for their carries
- sum1 = A XOR B, carry1 = A AND B
- Sum = sum1 XOR CarryIn, carry2 = sum1 AND CarryIn
- CarryOut = carry1 OR carry2

Usage:
    python create_level2_full_adder_1bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder


class FullAdderBuilder(ICBuilderBase):
    """Builder for Full Adder IC"""

    async def create(self) -> bool:
        """Create the Full Adder IC"""
        await self.begin_build("Full Adder")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_column("InputSwitch", x, y, ["A", "B", "CarryIn"])
        gates = await self.create_elements(
            [
                ("Xor", x + HORIZONTAL_GATE_SPACING, y, "sum1"),
                ("And", x + HORIZONTAL_GATE_SPACING, y + VERTICAL_STAGE_SPACING, "carry1"),
                ("Xor", x + (2 * HORIZONTAL_GATE_SPACING), y, "sum2"),
                ("And", x + (2 * HORIZONTAL_GATE_SPACING), y + VERTICAL_STAGE_SPACING, "carry2"),
                ("Or", x + (3 * HORIZONTAL_GATE_SPACING), y + VERTICAL_STAGE_SPACING, "any_carry"),
            ]
        )
        outputs = await self.create_column("Led", x + (4 * HORIZONTAL_GATE_SPACING), y, ["Sum", "CarryOut"])
        if inputs is None or gates is None or outputs is None:
            return False
        sum1_id, carry1_id, sum2_id, carry2_id, or_id = gates
        a_id, b_id, carry_in_id = inputs

        if not await self.connect_all(
            (a_id, sum1_id),
            (b_id, (sum1_id, 1)),
            (a_id, carry1_id),
            (b_id, (carry1_id, 1)),
            (sum1_id, sum2_id),
            (carry_in_id, (sum2_id, 1)),
            (sum1_id, carry2_id),
            (carry_in_id, (carry2_id, 1)),
            (carry1_id, or_id),
            (carry2_id, (or_id, 1)),
            (sum2_id, outputs[0]),
            (or_id, outputs[1]),
        ):
            return False

        return await self.save_component("level2_full_adder_1bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await FullAdderBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Full Adder IC")))
