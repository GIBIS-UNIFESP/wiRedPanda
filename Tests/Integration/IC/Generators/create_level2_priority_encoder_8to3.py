#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Priority Encoder 8-to-3 IC

Tells the number of the highest data input that is 1.

Inputs:
  - Data[0..7]: Data[7] has the highest priority
  - EI (enable input, active HIGH, 1 when unconnected): 0 forces all outputs to 0

Outputs:
  - Addr[0..2]: number of the highest data input that is 1, or 0 if there is none
  - Valid: 1 if the encoder is enabled and any data input is 1. It tells Data[0]
    apart from no input at all
  - EO (enable output): 1 if the encoder is enabled and no data input is 1

EI and EO chain encoders like in the 74148, but active HIGH: the EO of the encoder
of the higher inputs goes to the EI of the next one.

Circuit:
  - selected[i] = Data[i] AND NOR(all higher data inputs): 1 for one input at most
  - Each address bit is the OR of the selected inputs whose number has that bit
  - Data[0] needs no gate for that, because its number is 0
  - An 8-input OR finds whether any data input is 1
  - AND gates combine all outputs with EI

Usage:
    python create_level2_priority_encoder_8to3.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder


class PriorityEncoder8to3Builder(ICBuilderBase):
    """Builder for Priority Encoder 8-to-3 IC"""

    async def _create_selected(self, data: "list[int]", x: float, y: float) -> "dict[int, int] | None":
        """Create the gates that find the highest input that is 1. Returns them by input number."""
        # Nothing is higher than Data[7]
        selected = {7: data[7]}
        for number in range(6, 0, -1):
            row_y = y + (2 * (6 - number) * VERTICAL_STAGE_SPACING)
            higher = data[number + 1 :]
            nor_id = await self.create_element("Not" if len(higher) == 1 else "Nor", x, row_y, f"none_above{number}")
            and_id = await self.create_element("And", x + (1.5 * HORIZONTAL_GATE_SPACING), row_y, f"selected{number}")
            if nor_id is None or and_id is None:
                return None
            if len(higher) > 2 and await self.resize_input(nor_id, len(higher)) is None:
                return None
            if not await self.connect_all(
                *((data_id, (nor_id, port)) for port, data_id in enumerate(higher)),
                (data[number], and_id),
                (nor_id, (and_id, 1)),
            ):
                return None
            selected[number] = and_id
        return selected

    async def create(self) -> bool:
        """Create the Priority Encoder 8-to-3 IC"""
        await self.begin_build("Priority Encoder 8-to-3")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        data = await self.create_column("InputSwitch", x, y, bus("Data", 8))
        enable_id = await self.create_high_input(x, y + (8 * VERTICAL_STAGE_SPACING), "EI")
        if data is None or enable_id is None:
            return False
        selected = await self._create_selected(data, x + (1.5 * HORIZONTAL_GATE_SPACING), y)
        if selected is None:
            return False

        # One row per output: its value, the AND with EI, and the LED
        value_x = x + (4.5 * HORIZONTAL_GATE_SPACING)
        row_step = 2 * VERTICAL_STAGE_SPACING
        values = []
        for bit in range(3):
            or_id = await self.create_element("Or", value_x, y + (bit * row_step), f"addr{bit}")
            if or_id is None or await self.resize_input(or_id, 4) is None:
                return False
            numbers = [number for number in range(1, 8) if number & (1 << bit)]
            if not await self.connect_all(*((selected[number], (or_id, port)) for port, number in enumerate(numbers))):
                return False
            values.append(or_id)
        any_id = await self.create_element("Or", value_x, y + (3 * row_step), "any")
        none_id = await self.create_element("Not", value_x, y + (4 * row_step), "none")
        if any_id is None or none_id is None or await self.resize_input(any_id, 8) is None:
            return False
        if not await self.connect_all(*((data_id, (any_id, port)) for port, data_id in enumerate(data))):
            return False
        if not await self.connect(any_id, none_id):
            return False
        values += [any_id, none_id]

        for row, (value_id, name) in enumerate(zip(values, [*bus("Addr", 3), "Valid", "EO"], strict=True)):
            row_y = y + (row * row_step)
            and_id = await self.create_element("And", value_x + (1.5 * HORIZONTAL_GATE_SPACING), row_y, f"enable{row}")
            led_id = await self.create_element("Led", value_x + (3 * HORIZONTAL_GATE_SPACING), row_y, name)
            if and_id is None or led_id is None:
                return False
            if not await self.connect_all((value_id, and_id), (enable_id, (and_id, 1)), (and_id, led_id)):
                return False

        return await self.save_component("level2_priority_encoder_8to3")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await PriorityEncoder8to3Builder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Priority Encoder 8-to-3 IC")))
