#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Wireless Passthrough IC

A wire made of a wireless node pair, used by TestSimulation::testWirelessInsideIC
to check that wireless links work inside an IC.

Inputs: In
Outputs: Out (= In)

Circuit:
- In -> transmitting node "W" ... receiving node "W" -> Out

Usage:
    python create_wireless_passthrough.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder

WIRELESS_TX = 1
WIRELESS_RX = 2


class WirelessPassthroughBuilder(ICBuilderBase):
    """Builder for the Wireless Passthrough IC"""

    async def _create_node(self, x: float, y: float, mode: int) -> "int | None":
        """Create a node on channel "W" in the given wireless mode."""
        node_id = await self.create_element("Node", x, y, "W")
        if node_id is None:
            return None
        result = await self.request(
            "set_element_properties", "set wireless mode", element_id=node_id, wireless_mode=mode
        )
        return None if result is None else node_id

    async def create(self) -> bool:
        """Create the Wireless Passthrough IC"""
        await self.begin_build("Wireless Passthrough")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        in_id = await self.create_element("InputSwitch", x, y, "In")
        tx_id = await self._create_node(x + HORIZONTAL_GATE_SPACING, y, WIRELESS_TX)
        rx_id = await self._create_node(x + (2 * HORIZONTAL_GATE_SPACING), y, WIRELESS_RX)
        out_id = await self.create_element("Led", x + (3 * HORIZONTAL_GATE_SPACING), y, "Out")
        if in_id is None or tx_id is None or rx_id is None or out_id is None:
            return False
        if not await self.connect_all((in_id, tx_id), (rx_id, out_id)):
            return False

        return await self.save_component("wireless_passthrough")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await WirelessPassthroughBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Wireless Passthrough IC")))
