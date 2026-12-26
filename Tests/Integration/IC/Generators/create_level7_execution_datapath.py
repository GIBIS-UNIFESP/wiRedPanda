#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Execution Datapath IC

The 8-bit ALU with only the connections a CPU needs: two operands, an operation,
a result and the two flags that are valid for every operation.

Inputs:
  OperandA[0..7], OperandB[0..7]
  ALUOp[0..2] (operation, listed in level6_alu_8bit)

Outputs:
  Result[0..7]
  Zero (1 when Result is 0)
  Sign (Result[7])

Circuit: one level6_alu_8bit. Its carry and shift inputs, which chain ALUs into
wider ones, keep their defaults.

Usage:
    python create_level7_execution_datapath.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ExecutionDatapathBuilder(ICBuilderBase):
    """Builder for Execution Datapath IC"""

    async def create(self) -> bool:
        """Create the Execution Datapath IC"""
        await self.begin_build("Execution Datapath")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level6_alu_8bit", "ALU")])
        if row is None:
            return False
        alu_id = row.ids[0]
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - (2 * VERTICAL_STAGE_SPACING),
            [bus("OperandA", 8), bus("OperandB", 8), bus("ALUOp", 3)],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("Result", 8), ["Zero", "Sign"]])
        if inputs is None or outputs is None:
            return False

        for bit in range(8):
            if not await self.connect_all(
                (inputs[f"OperandA[{bit}]"], (alu_id, f"A[{bit}]")),
                (inputs[f"OperandB[{bit}]"], (alu_id, f"B[{bit}]")),
            ):
                return False
        for bit in range(3):
            if not await self.connect(inputs[f"ALUOp[{bit}]"], alu_id, target_port_label=f"ALUOp[{bit}]"):
                return False
        for name, output_id in outputs.items():
            if not await self.connect(alu_id, output_id, source_port_label=name):
                return False

        return await self.save_component("level7_execution_datapath")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ExecutionDatapathBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Execution Datapath IC")))
