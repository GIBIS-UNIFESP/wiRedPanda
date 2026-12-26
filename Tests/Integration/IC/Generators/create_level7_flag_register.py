#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Flag Register IC

Keeps the flags of the last operation that was told to update them.

Inputs:
  ZeroIn (the result is 0)
  SignIn (the result is negative)
  CarryIn (the operation carried out of the highest bit)
  OverflowIn (the result does not fit in a signed number)
  Load (stores the four flags on the next clock edge)
  Reset (clears the four flags at once; active HIGH)
  Clock

Outputs:
  Zero, Sign, Carry, Overflow

Circuit: one level3_register_1bit per flag, sharing Load, Reset and Clock

Usage:
    python create_level7_flag_register.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder

FLAGS = ["Zero", "Sign", "Carry", "Overflow"]


class FlagRegisterBuilder(ICBuilderBase):
    """Builder for Flag Register IC"""

    async def create(self) -> bool:
        """Create the Flag Register IC"""
        await self.begin_build("Flag Register")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        register_y = y + (2.5 * VERTICAL_STAGE_SPACING)
        inputs = await self.create_rows(
            "InputSwitch", x, y, [[f"{flag}In" for flag in FLAGS], ["Load", "Reset", "Clock"]]
        )
        outputs = await self.create_rows("Led", x, register_y + (2 * VERTICAL_STAGE_SPACING), [FLAGS])
        if inputs is None or outputs is None:
            return False

        for column, flag in enumerate(FLAGS):
            register_id = await self.instantiate_ic(
                "level3_register_1bit", x + (column * HORIZONTAL_GATE_SPACING), register_y, f"{flag}Reg"
            )
            if register_id is None:
                return False
            if not await self.connect_all(
                (inputs[f"{flag}In"], (register_id, "Data")),
                (inputs["Load"], (register_id, "WriteEnable")),
                (inputs["Reset"], (register_id, "Reset")),
                (inputs["Clock"], (register_id, "Clock")),
                ((register_id, "Q"), outputs[flag]),
            ):
                return False

        return await self.save_component("level7_flag_register")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await FlagRegisterBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Flag Register IC")))
