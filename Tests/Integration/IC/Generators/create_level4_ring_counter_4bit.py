#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 4-bit Ring Counter IC

Inputs (all active HIGH):
  - Clock
  - CountEnable: 1 counts, 0 holds the value
  - Load: stores Data on the next clock edge, and wins over CountEnable
  - Init: starts the sequence at 0001 at once, without a clock edge
  - Data[0..3]: value to load
Outputs: Q[0..3]

Sequence, 4 clocks long: a single one goes around the ring.
  0001, 0010, 0100, 1000, and 0001 again

Circuit:
- 4 D flip-flops in a chain
- The input of the first one is NOR(Q[0], Q[1], Q[2]). In the 4 states of the
  sequence that equals Q[3], and it makes the counter correct itself: from any
  other state (0000 at power-up, or a loaded value) the sequence is reached
  within 4 clocks
- Per bit, a multiplexer that counts or holds, and one that loads

Usage:
    python create_level4_ring_counter_4bit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, bus, run_ic_builder

# The Johnson counter is the same chain with another feedback. The two scripts
# repeat the common part so that each one can be read on its own.
# pylint: disable=duplicate-code


class RingCounterBuilder(ICBuilderBase):
    """Builder for 4-bit Ring Counter IC"""

    async def create(self) -> bool:
        """Create the 4-bit Ring Counter IC"""
        await self.begin_build("4-bit Ring Counter")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        controls = await self.create_column("InputSwitch", x, y, ["Clock", "CountEnable", "Load", "Init"])
        data = await self.create_column("InputSwitch", x, y + (4 * VERTICAL_STAGE_SPACING), bus("Data", 4))
        # Keeps the unused active-low Preset or Clear of each flip-flop inactive
        vcc_id = await self.create_element("InputVcc", x, y + (8 * VERTICAL_STAGE_SPACING), "Vcc")
        not_init_id = await self.create_element(
            "Not", x - HORIZONTAL_GATE_SPACING, y + (3 * VERTICAL_STAGE_SPACING), "not_init"
        )
        if controls is None or data is None or vcc_id is None or not_init_id is None:
            return False
        clock_id, count_enable_id, load_id, init_id = controls
        if not await self.connect(init_id, not_init_id):
            return False

        # One column per bit: hold_mux, load_mux, flip-flop and output. The label
        # of an IC is written sideways and hangs below its body, so the rows are
        # two steps apart.
        bit_x = x + (1.5 * HORIZONTAL_GATE_SPACING)
        row_step = 2 * VERTICAL_STAGE_SPACING
        ff_y = y + (2 * row_step)
        hold_muxes = []
        ffs = []
        for bit in range(4):
            column_x = bit_x + (bit * HORIZONTAL_GATE_SPACING)
            hold_id = await self.instantiate_ic("level2_mux_2to1", column_x, y, f"hold_mux{bit}")
            load_mux_id = await self.instantiate_ic("level2_mux_2to1", column_x, y + row_step, f"load_mux{bit}")
            ff_id = await self.instantiate_ic("level1_d_flip_flop", column_x, ff_y, f"FF{bit}")
            led_id = await self.create_element("Led", column_x, ff_y + row_step, f"Q[{bit}]")
            if hold_id is None or load_mux_id is None or ff_id is None or led_id is None:
                return False
            hold_muxes.append(hold_id)
            ffs.append(ff_id)
            if not await self.connect_all(
                ((ff_id, "Q"), (hold_id, "Data[0]")),
                (count_enable_id, (hold_id, "Sel[0]")),
                ((hold_id, "Out"), (load_mux_id, "Data[0]")),
                (data[bit], (load_mux_id, "Data[1]")),
                (load_id, (load_mux_id, "Sel[0]")),
                ((load_mux_id, "Out"), (ff_id, "D")),
                (clock_id, (ff_id, "Clock")),
                # Init=1 sets Q[0] and clears the other bits
                (not_init_id, (ff_id, "Preset" if bit == 0 else "Clear")),
                (vcc_id, (ff_id, "Clear" if bit == 0 else "Preset")),
                ((ff_id, "Q"), led_id),
            ):
                return False

        # What each bit becomes when counting
        nor_id = await self.create_element("Nor", bit_x + (4.5 * HORIZONTAL_GATE_SPACING), y, "next0")
        if nor_id is None or await self.resize_input(nor_id, 3) is None:
            return False
        if not await self.connect(nor_id, hold_muxes[0], target_port_label="Data[1]"):
            return False
        for bit in range(3):
            if not await self.connect_all(
                ((ffs[bit], "Q"), (nor_id, bit)), ((ffs[bit], "Q"), (hold_muxes[bit + 1], "Data[1]"))
            ):
                return False

        return await self.save_component("level4_ring_counter_4bit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await RingCounterBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "4-bit Ring Counter IC")))
