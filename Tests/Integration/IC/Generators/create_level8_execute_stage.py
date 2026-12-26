#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Execute Stage IC

The execute stage of the 8-bit CPUs.

Inputs:
  OperandA[0..7], OperandB[0..7] (from the register file)
  ALUOp[0..2] (operation, from the decode stage)

Outputs:
  Result[0..7]
  Zero (1 when Result is 0)
  Sign (Result[7])

ALU operations:
  000 ADD, 001 SUB, 010 AND, 011 OR, 100 XOR, 101 NOT, 110 SHL, 111 SHR

Circuit: one level7_execution_datapath. The stage has no clock: its outputs follow
its inputs.

Usage:
    python create_level8_execute_stage.py
"""

import asyncio
import sys

from element_spacing import VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class ExecuteStageBuilder(ICBuilderBase):
    """Builder for Execute Stage IC"""

    async def create(self) -> bool:
        """Create the Execute Stage IC"""
        await self.begin_build("Execute Stage")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(x, 0.0, [("level7_execution_datapath", "Datapath")])
        if row is None:
            return False
        datapath_id = row.ids[0]
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - (2 * VERTICAL_STAGE_SPACING),
            [bus("OperandA", 8), bus("OperandB", 8), bus("ALUOp", 3)],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("Result", 8), ["Zero", "Sign"]])
        if inputs is None or outputs is None:
            return False

        for name, input_id in inputs.items():
            if not await self.connect(input_id, datapath_id, target_port_label=name):
                return False
        for name, output_id in outputs.items():
            if not await self.connect(datapath_id, output_id, source_port_label=name):
                return False

        return await self.save_component("level8_execute_stage")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await ExecuteStageBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Execute Stage IC")))
