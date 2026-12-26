#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 8-bit Stack Pointer IC

The stack grows down: a push lowers the pointer and a pop raises it. An empty
stack has the pointer at 0xFF, the top of a 256-byte memory.

Inputs:
  LoadValue[0..7]
  Load (SP becomes LoadValue on the next clock edge)
  Push (SP becomes SP - 1 on the next clock edge)
  Pop (SP becomes SP + 1 on the next clock edge)
  Reset (SP becomes 0xFF at once, without a clock edge; active HIGH)
  Clock

Outputs:
  SP[0..7]

Priority: Reset, Load, Push and Pop. Push and Pop together cancel out, and SP
holds its value, as with all of them off.

Circuit:
- 8 D flip-flops hold SP. Reset sets them through their active-low Preset
- level6_ripple_adder_8bit adds 1 for Pop, or 0xFF (which is -1) for Push
- One level4_bus_mux_8bit keeps SP or takes the sum, and another one takes
  LoadValue instead

Usage:
    python create_level6_stack_pointer_8bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class StackPointer8BitBuilder(ICBuilderBase):
    """Builder for 8-bit Stack Pointer IC"""

    async def create(self) -> bool:
        """Create the 8-bit Stack Pointer IC"""
        await self.begin_build("Stack Pointer 8-bit")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [
                ("level6_ripple_adder_8bit", "Adder"),
                ("level4_bus_mux_8bit", "CountMux"),
                ("level4_bus_mux_8bit", "LoadMux"),
            ],
        )
        if row is None:
            return False
        adder_id, count_mux_id, load_mux_id = row.ids
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - VERTICAL_STAGE_SPACING,
            [bus("LoadValue", 8), ["Load", "Push", "Pop", "Reset", "Clock"]],
        )
        ff_y = row.below
        outputs = await self.create_rows("Led", x, ff_y + (2 * VERTICAL_STAGE_SPACING), [bus("SP", 8)])
        gates_x = row.right
        gates = await self.create_elements(
            [
                ("Xor", gates_x, 0.0, "count"),
                ("Not", gates_x, VERTICAL_STAGE_SPACING, "not_reset"),
                # Keeps the flip-flops' active-low Clear inactive
                ("InputVcc", gates_x + (1.5 * HORIZONTAL_GATE_SPACING), 0.0, "Vcc"),
                ("InputGnd", gates_x + (1.5 * HORIZONTAL_GATE_SPACING), VERTICAL_STAGE_SPACING, "Gnd"),
            ]
        )
        if inputs is None or outputs is None or gates is None:
            return False
        count_id, not_reset_id, vcc_id, gnd_id = gates

        if not await self.connect_all(
            (inputs["Push"], count_id),
            (inputs["Pop"], (count_id, 1)),
            (count_id, (count_mux_id, "Sel")),
            (inputs["Load"], (load_mux_id, "Sel")),
            (inputs["Reset"], not_reset_id),
            (gnd_id, (adder_id, "CarryIn")),
        ):
            return False
        for bit in range(8):
            ff_id = await self.instantiate_ic(
                "level1_d_flip_flop", x + (bit * HORIZONTAL_GATE_SPACING), ff_y, f"FF{bit}"
            )
            if ff_id is None:
                return False
            if not await self.connect_all(
                # SP + 1 or SP + 0xFF: bit 0 of the second operand is always 1
                # when counting, and the others are 1 only for Push
                ((ff_id, "Q"), (adder_id, f"A[{bit}]")),
                (count_id if bit == 0 else inputs["Push"], (adder_id, f"B[{bit}]")),
                ((ff_id, "Q"), (count_mux_id, f"In0[{bit}]")),
                ((adder_id, f"Sum[{bit}]"), (count_mux_id, f"In1[{bit}]")),
                ((count_mux_id, f"Out[{bit}]"), (load_mux_id, f"In0[{bit}]")),
                (inputs[f"LoadValue[{bit}]"], (load_mux_id, f"In1[{bit}]")),
                ((load_mux_id, f"Out[{bit}]"), (ff_id, "D")),
                (inputs["Clock"], (ff_id, "Clock")),
                (not_reset_id, (ff_id, "Preset")),
                (vcc_id, (ff_id, "Clear")),
                ((ff_id, "Q"), outputs[f"SP[{bit}]"]),
            ):
                return False

        return await self.save_component("level6_stack_pointer_8bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await StackPointer8BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Stack Pointer 8-bit IC")))
