#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit ALU IC, with the result of every operation

Computes ADD, SUB, AND and OR at the same time, without choosing between them.
level6_alu_8bit chains two of these and adds the selection.

Inputs:
  A[0..3], B[0..3]
  CarryIn (carry into the addition; 0 when unconnected)
  SubCarryIn (carry into the subtraction; 1 when unconnected)

Outputs:
  ResultAdd[0..3] = A + B + CarryIn
  ResultSub[0..3] = A + NOT B + SubCarryIn, which is A - B when SubCarryIn is 1
  ResultAnd[0..3] = A AND B
  ResultOr[0..3] = A OR B
  CarryOut (carry of the addition)
  SubCarryOut (carry of the subtraction: 1 = no borrow, so A >= B unsigned)

Circuit:
  - Two level4_ripple_adder_4bit, one of them with B inverted by 4 NOT gates
  - 4 AND gates and 4 OR gates

Usage:
    python create_level4_ripple_alu_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ALU4bitBuilder(ICBuilderBase):
    """Builder for 4-bit ALU IC"""

    async def create(self) -> bool:
        """Create the 4-bit ALU IC"""
        await self.begin_build("ALU 4-bit")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        inputs = await self.create_rows("InputSwitch", x, y, [bus("A", 4), bus("B", 4), ["CarryIn"]])
        sub_carry_in_id = await self.create_high_input(x, y + (3 * VERTICAL_STAGE_SPACING), "SubCarryIn")
        adders = await self.create_ic_row(
            x + (5 * HORIZONTAL_GATE_SPACING),
            y + (3 * VERTICAL_STAGE_SPACING),
            [("level4_ripple_adder_4bit", "Adder"), ("level4_ripple_adder_4bit", "Subtractor")],
        )
        if inputs is None or sub_carry_in_id is None or adders is None:
            return False
        add_id, sub_id = adders.ids
        gates_y = y + (4 * VERTICAL_STAGE_SPACING)
        outputs = await self.create_rows(
            "Led",
            x,
            max(adders.below, gates_y + (3.5 * VERTICAL_STAGE_SPACING)),
            [
                bus("ResultAdd", 4),
                bus("ResultSub", 4),
                bus("ResultAnd", 4),
                bus("ResultOr", 4),
                ["CarryOut", "SubCarryOut"],
            ],
        )
        if outputs is None:
            return False

        if not await self.connect_all(
            (inputs["CarryIn"], (add_id, "CarryIn")),
            (sub_carry_in_id, (sub_id, "CarryIn")),
            ((add_id, "CarryOut"), outputs["CarryOut"]),
            ((sub_id, "CarryOut"), outputs["SubCarryOut"]),
        ):
            return False
        for bit in range(4):
            gate_x = x + (bit * HORIZONTAL_GATE_SPACING)
            not_id = await self.create_element("Not", gate_x, gates_y, f"not{bit}")
            and_id = await self.create_element("And", gate_x, gates_y + VERTICAL_STAGE_SPACING, f"and{bit}")
            or_id = await self.create_element("Or", gate_x, gates_y + (2 * VERTICAL_STAGE_SPACING), f"or{bit}")
            if not_id is None or and_id is None or or_id is None:
                return False
            a_id = inputs[f"A[{bit}]"]
            b_id = inputs[f"B[{bit}]"]
            if not await self.connect_all(
                (a_id, (add_id, f"A[{bit}]")),
                (b_id, (add_id, f"B[{bit}]")),
                (a_id, (sub_id, f"A[{bit}]")),
                (b_id, not_id),
                (not_id, (sub_id, f"B[{bit}]")),
                (a_id, and_id),
                (b_id, (and_id, 1)),
                (a_id, or_id),
                (b_id, (or_id, 1)),
                ((add_id, f"Sum[{bit}]"), outputs[f"ResultAdd[{bit}]"]),
                ((sub_id, f"Sum[{bit}]"), outputs[f"ResultSub[{bit}]"]),
                (and_id, outputs[f"ResultAnd[{bit}]"]),
                (or_id, outputs[f"ResultOr[{bit}]"]),
            ):
                return False

        return await self.save_component("level4_ripple_alu_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ALU4bitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "ALU 4-bit IC")))
