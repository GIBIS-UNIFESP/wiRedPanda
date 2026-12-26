#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Binary Counter IC

Inputs (74161-style controls, all active HIGH):
  - Clock
  - CountEnable: 1 counts, 0 holds the value
  - Load: stores Data on the next clock edge, and wins over CountEnable
  - Reset: clears the counter at once, without a clock edge
  - Data[0..3]: value to load
Outputs: Q[0..3], which goes 0, 1, ... 15, 0

Circuit:
- 4 D flip-flops hold the count
- A bit changes when CountEnable is on and every bit below it is 1. An AND chain
  finds those bits, and an XOR per bit does the change:
    toggle0 = CountEnable      next0 = Q[0] XOR toggle0
    toggle1 = toggle0 AND Q[0] next1 = Q[1] XOR toggle1
    toggle2 = toggle1 AND Q[1] next2 = Q[2] XOR toggle2
    toggle3 = toggle2 AND Q[2] next3 = Q[3] XOR toggle3
- A multiplexer per bit replaces that by Data when Load is on

Usage:
    python create_level4_binary_counter_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class BinaryCounter4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Binary Counter IC"""

    async def create(self) -> bool:
        """Create the 4-bit Binary Counter IC"""
        await self.begin_build("4-bit Binary Counter")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        controls = await self.create_column("InputSwitch", x, y, ["Clock", "CountEnable", "Load", "Reset"])
        data = await self.create_column("InputSwitch", x, y + (4 * VERTICAL_STAGE_SPACING), bus("Data", 4))
        # Keeps the flip-flops' active-low Preset inactive
        vcc_id = await self.create_element("InputVcc", x, y + (8 * VERTICAL_STAGE_SPACING), "Vcc")
        not_reset_id = await self.create_element(
            "Not", x + (1.5 * HORIZONTAL_GATE_SPACING), y + (8 * VERTICAL_STAGE_SPACING), "not_reset"
        )
        if controls is None or data is None or vcc_id is None or not_reset_id is None:
            return False
        clock_id, count_enable_id, load_id, reset_id = controls
        if not await self.connect(reset_id, not_reset_id):
            return False

        # One row per bit. The label of an IC is written sideways and hangs below
        # its body, so the rows are two steps apart.
        toggle_x = x + (1.5 * HORIZONTAL_GATE_SPACING)
        toggles = [count_enable_id]
        ffs = []
        for bit in range(4):
            row_y = y + (2 * bit * VERTICAL_STAGE_SPACING)
            xor_id = await self.create_element("Xor", toggle_x + HORIZONTAL_GATE_SPACING, row_y, f"next{bit}")
            mux_id = await self.instantiate_ic(
                "level2_mux_2to1", toggle_x + (2 * HORIZONTAL_GATE_SPACING), row_y, f"load_mux{bit}"
            )
            ff_id = await self.instantiate_ic(
                "level1_d_flip_flop", toggle_x + (3.5 * HORIZONTAL_GATE_SPACING), row_y, f"FF{bit}"
            )
            led_id = await self.create_element("Led", toggle_x + (5 * HORIZONTAL_GATE_SPACING), row_y, f"Q[{bit}]")
            if xor_id is None or mux_id is None or ff_id is None or led_id is None:
                return False
            ffs.append(ff_id)
            if bit > 0:
                and_id = await self.create_element("And", toggle_x, row_y, f"toggle{bit}")
                if and_id is None:
                    return False
                if not await self.connect_all((toggles[bit - 1], and_id), ((ffs[bit - 1], "Q"), (and_id, 1))):
                    return False
                toggles.append(and_id)
            if not await self.connect_all(
                ((ff_id, "Q"), xor_id),
                (toggles[bit], (xor_id, 1)),
                (xor_id, (mux_id, "Data[0]")),
                (data[bit], (mux_id, "Data[1]")),
                (load_id, (mux_id, "Sel[0]")),
                ((mux_id, "Out"), (ff_id, "D")),
                (clock_id, (ff_id, "Clock")),
                (vcc_id, (ff_id, "Preset")),
                (not_reset_id, (ff_id, "Clear")),
                ((ff_id, "Q"), led_id),
            ):
                return False

        return await self.save_component("level4_binary_counter_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await BinaryCounter4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Binary Counter IC")))
