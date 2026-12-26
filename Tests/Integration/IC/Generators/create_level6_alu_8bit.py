#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit ALU IC (Arithmetic Logic Unit)

Inputs:
  A[0..7], B[0..7] (operands)
  ALUOp[0..2] (operation)
  CarryIn (carry into the addition; 0 when unconnected)
  SubCarryIn (carry into the subtraction, which is A + NOT B + SubCarryIn; 1 when
              unconnected, which gives A - B)
  ShrIn (bit that SHR shifts into Result[7]; 0 when unconnected)
  ShlIn (bit that SHL shifts into Result[0]; 0 when unconnected)

  The last four, with CarryOut and SubCarryOut, chain two of these ICs into a
  16-bit ALU.

Operations:
  000 (0): ADD - A + B
  001 (1): SUB - A - B
  010 (2): AND - A AND B
  011 (3): OR  - A OR B
  100 (4): XOR - A XOR B
  101 (5): NOT - NOT A (B ignored)
  110 (6): SHL - A shifted left by one bit
  111 (7): SHR - A shifted right by one bit

Outputs:
  Result[0..7]
  Zero (1 when Result is 0, for every operation)
  Sign (Result[7])
  CarryOut (carry of A + B; only meaningful for ADD)
  SubCarryOut (carry of the subtraction: 1 = no borrow, so A >= B unsigned; only
               meaningful for SUB)

Circuit:
  - Two level4_ripple_alu_4bit compute ADD, SUB, AND and OR
  - 8 XOR and 8 NOT gates compute XOR and NOT
  - The shifts are only wires from the neighboring bits of A
  - One level2_mux_8to1 per bit picks the operation
  - An 8-input NOR of Result gives Zero

Usage:
    python create_level6_alu_8bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ALU8BitBuilder(ICBuilderBase):
    """Builder for 8-bit ALU IC"""

    async def create(self) -> bool:
        """Create the 8-bit ALU IC"""
        await self.begin_build("ALU 8-bit")
        if not await self.create_new_circuit():
            return False

        # ---- Inputs ----
        x, y = 50.0, 100.0
        inputs = await self.create_rows("InputSwitch", x, y, [bus("A", 8), bus("B", 8), bus("ALUOp", 3)])
        chain_y = y + (3 * VERTICAL_STAGE_SPACING)
        carry_in_id = await self.create_element("InputSwitch", x, chain_y, "CarryIn")
        sub_carry_in_id = await self.create_high_input(x + HORIZONTAL_GATE_SPACING, chain_y, "SubCarryIn")
        shr_in_id = await self.create_element("InputSwitch", x + (2 * HORIZONTAL_GATE_SPACING), chain_y, "ShrIn")
        shl_in_id = await self.create_element("InputSwitch", x + (3 * HORIZONTAL_GATE_SPACING), chain_y, "ShlIn")
        if inputs is None or carry_in_id is None or sub_carry_in_id is None or shr_in_id is None or shl_in_id is None:
            return False

        # ---- ADD, SUB, AND, OR: two 4-bit ALUs with their carries chained ----
        alu_x = x + (10 * HORIZONTAL_GATE_SPACING)
        alus = await self.create_ic_row(
            alu_x, chain_y, [("level4_ripple_alu_4bit", "ALU_Low"), ("level4_ripple_alu_4bit", "ALU_High")]
        )
        if alus is None:
            return False
        low_id, high_id = alus.ids
        if not await self.connect_all(
            (carry_in_id, (low_id, "CarryIn")),
            (sub_carry_in_id, (low_id, "SubCarryIn")),
            ((low_id, "CarryOut"), (high_id, "CarryIn")),
            ((low_id, "SubCarryOut"), (high_id, "SubCarryIn")),
        ):
            return False

        # ---- One column per bit: XOR, NOT, operation multiplexer and result ----
        xor_y = chain_y + VERTICAL_STAGE_SPACING
        not_y = xor_y + VERTICAL_STAGE_SPACING
        muxes = await self.create_ic_row(
            x, not_y + (3 * VERTICAL_STAGE_SPACING), [("level2_mux_8to1", f"OpMux{bit}") for bit in range(8)]
        )
        if muxes is None:
            return False
        outputs = await self.create_rows(
            "Led", x, muxes.below, [bus("Result", 8), ["Zero", "Sign", "CarryOut", "SubCarryOut"]]
        )
        zero_id = await self.create_element("Nor", x + (8 * HORIZONTAL_GATE_SPACING), muxes.below, "is_zero")
        if outputs is None or zero_id is None or await self.resize_input(zero_id, 8) is None:
            return False

        for bit in range(8):
            mux_id = muxes.ids[bit]
            alu_id = low_id if bit < 4 else high_id
            a_id = inputs[f"A[{bit}]"]
            b_id = inputs[f"B[{bit}]"]
            xor_id = await self.create_element("Xor", x + (bit * HORIZONTAL_GATE_SPACING), xor_y, f"xor{bit}")
            not_id = await self.create_element("Not", x + (bit * HORIZONTAL_GATE_SPACING), not_y, f"not{bit}")
            if xor_id is None or not_id is None:
                return False
            if not await self.connect_all(
                (a_id, (alu_id, f"A[{bit % 4}]")),
                (b_id, (alu_id, f"B[{bit % 4}]")),
                (a_id, xor_id),
                (b_id, (xor_id, 1)),
                (a_id, not_id),
                ((alu_id, f"ResultAdd[{bit % 4}]"), (mux_id, "Data[0]")),
                ((alu_id, f"ResultSub[{bit % 4}]"), (mux_id, "Data[1]")),
                ((alu_id, f"ResultAnd[{bit % 4}]"), (mux_id, "Data[2]")),
                ((alu_id, f"ResultOr[{bit % 4}]"), (mux_id, "Data[3]")),
                (xor_id, (mux_id, "Data[4]")),
                (not_id, (mux_id, "Data[5]")),
                (shl_in_id if bit == 0 else inputs[f"A[{bit - 1}]"], (mux_id, "Data[6]")),
                (shr_in_id if bit == 7 else inputs[f"A[{bit + 1}]"], (mux_id, "Data[7]")),
                (inputs["ALUOp[0]"], (mux_id, "Sel[0]")),
                (inputs["ALUOp[1]"], (mux_id, "Sel[1]")),
                (inputs["ALUOp[2]"], (mux_id, "Sel[2]")),
                ((mux_id, "Out"), outputs[f"Result[{bit}]"]),
                ((mux_id, "Out"), (zero_id, bit)),
            ):
                return False

        # ---- Flags ----
        if not await self.connect_all(
            (zero_id, outputs["Zero"]),
            ((muxes.ids[7], "Out"), outputs["Sign"]),
            ((high_id, "CarryOut"), outputs["CarryOut"]),
            ((high_id, "SubCarryOut"), outputs["SubCarryOut"]),
        ):
            return False

        return await self.save_component("level6_alu_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ALU8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "8-bit ALU IC")))
