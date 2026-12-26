#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Up/Down Counter IC

Inputs: Clock, Direction (0=Count Down, 1=Count Up), Enable (0=Hold), Reset (active HIGH, asynchronous)
Outputs: Q[0-3] (4-bit count value)

Architecture (built from level1_d_flip_flop ICs):
- A bit toggles when every lower bit is about to wrap: all 1 when counting up,
  all 0 when counting down. XNOR with Direction covers both cases.

  toggle[0]   = Enable
  toggle[i+1] = toggle[i] AND (Q[i] XNOR Direction)
  D[i]        = Q[i] XOR toggle[i]

Usage:
    python create_level5_up_down_counter_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder


class UpDownCounter4BitBuilder(ICBuilderBase):
    """Builder for 4-bit Up/Down Counter IC (built from D flip-flop ICs)"""

    async def create(self) -> bool:
        """Create the 4-bit Up/Down Counter IC"""
        await self.begin_build("4-bit Up/Down Counter")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        column = 1.5 * HORIZONTAL_GATE_SPACING

        inputs = await self.create_column("InputSwitch", x, y, ["Clock", "Direction", "Enable", "Reset"])
        wrap_ids = await self.create_column("Xnor", x + column, y, ["wraps0", "wraps1", "wraps2"])
        toggle_ids = await self.create_column(
            "And", x + (2 * column), y + VERTICAL_STAGE_SPACING, ["toggle1", "toggle2", "toggle3"]
        )
        next_ids = await self.create_column("Xor", x + (3 * column), y, [f"next{i}" for i in range(4)])
        not_reset_id = await self.create_element(
            "Not", x + (3 * column), y + (4.5 * VERTICAL_STAGE_SPACING), "NOT_Reset"
        )
        vcc_id = await self.create_element("InputVcc", x + (4 * column), y + (4.5 * VERTICAL_STAGE_SPACING), "Vcc")
        led_ids = await self.create_column("Led", x + (5 * column), y, [f"Q[{i}]" for i in range(4)])
        if inputs is None or not_reset_id is None or vcc_id is None or led_ids is None:
            return False
        if wrap_ids is None or toggle_ids is None or next_ids is None:
            return False
        clock_id, direction_id, enable_id, reset_id = inputs

        ff_ids = []
        for i in range(4):
            ff_id = await self.instantiate_ic(
                "level1_d_flip_flop", x + (4 * column), y + (i * VERTICAL_STAGE_SPACING), f"FF{i}"
            )
            if ff_id is None:
                return False
            ff_ids.append(ff_id)

        if not await self.connect_all((reset_id, not_reset_id)):
            return False
        toggles = [enable_id, *toggle_ids]
        for i in range(3):
            if not await self.connect_all(
                ((ff_ids[i], "Q"), wrap_ids[i]),
                (direction_id, (wrap_ids[i], 1)),
                (toggles[i], toggle_ids[i]),
                (wrap_ids[i], (toggle_ids[i], 1)),
            ):
                return False
        for i in range(4):
            if not await self.connect_all(
                ((ff_ids[i], "Q"), next_ids[i]),
                (toggles[i], (next_ids[i], 1)),
                (next_ids[i], (ff_ids[i], "D")),
                (clock_id, (ff_ids[i], "Clock")),
                (vcc_id, (ff_ids[i], "Preset")),
                (not_reset_id, (ff_ids[i], "Clear")),
                ((ff_ids[i], "Q"), led_ids[i]),
            ):
                return False

        return await self.save_component("level5_up_down_counter_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await UpDownCounter4BitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Up/Down Counter IC")))
