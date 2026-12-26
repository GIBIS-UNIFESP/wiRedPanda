#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create 64×8 RAM IC

A 64-word, 8-bit-wide RAM: the instruction, data and stack memory of the CPU
family.

Inputs:
  Address[0..5] (6-bit address: selects one of 64 words)
  DataIn[0..7] (8-bit data to write)
  WriteEnable (write control signal)
  Clock (writes happen on the rising edge)
  Reset (async clear of every word, active HIGH)

Outputs:
  DataOut[0..7] (8-bit data at Address; the read is asynchronous)

Architecture:
  - Two level2_decoder_3to8 ICs split the address into 8 rows (Address[3..5])
    and 8 columns (Address[0..2]); an AND gate per word combines them.
    WriteEnable drives the row decoder's Enable input, so no word is selected
    unless a write is requested
  - 64×8 cells, each a D flip-flop with a hold/write mux
  - One 64-to-1 read multiplexer per data bit (two levels of 8-to-1 muxes)

Size:
  The cells are placed directly instead of nesting level6_ram_8x8 chips, because
  every nested IC is loaded as a circuit of its own. This way 64 words load
  about as fast as 8 nested ones, while a full 256-word memory would take
  several times longer in every circuit that embeds it.

Usage:
    python create_level6_ram_64x8.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import run_ic_builder
from ic_builder_helpers import MuxTreeBuilder

ADDRESS_BITS = 6
NUM_WORDS = 1 << ADDRESS_BITS
DATA_WIDTH = 8


class RAM64x8Builder(MuxTreeBuilder):
    """Builder for 64×8 RAM IC"""

    async def _create_inputs(self, input_x: float, input_y: float) -> "dict[str, int] | None":
        """Create all input switches, keyed by label."""
        rows = [
            [f"Address[{i}]" for i in range(ADDRESS_BITS)],
            [f"DataIn[{i}]" for i in range(DATA_WIDTH)],
            ["WriteEnable", "Clock", "Reset"],
        ]
        inputs = {}
        for row, labels in enumerate(rows):
            for i, label in enumerate(labels):
                element_id = await self.create_element(
                    "InputSwitch",
                    input_x + (i * 1.5 * HORIZONTAL_GATE_SPACING),
                    input_y + (row * VERTICAL_STAGE_SPACING),
                    label,
                )
                if element_id is None:
                    return None
                inputs[label] = element_id
        return inputs

    async def _create_word_selects(self, inputs: dict[str, int], x: float, y: float) -> "list[int] | None":
        """Create the row/column decoders and one AND gate per word."""
        decoders = {}
        for name, first_bit, decoder_y in (("RowDecoder", 3, y), ("ColDecoder", 0, y + 8 * VERTICAL_STAGE_SPACING)):
            decoder_id = await self.instantiate_ic("level2_decoder_3to8", x, decoder_y, name)
            if decoder_id is None:
                return None
            for i in range(3):
                if not await self.connect(
                    inputs[f"Address[{first_bit + i}]"], decoder_id, target_port_label=f"Addr[{i}]"
                ):
                    return None
            decoders[name] = decoder_id
        if not await self.connect(inputs["WriteEnable"], decoders["RowDecoder"], target_port_label="Enable"):
            return None
        vcc_id = await self.create_element("InputVcc", x, y + 14 * VERTICAL_STAGE_SPACING, "Vcc")
        if vcc_id is None:
            return None
        if not await self.connect(vcc_id, decoders["ColDecoder"], target_port_label="Enable"):
            return None

        selects = []
        for word in range(NUM_WORDS):
            and_id = await self.create_element(
                "And", x + (3 * HORIZONTAL_GATE_SPACING), y + (word * VERTICAL_STAGE_SPACING), f"write{word}"
            )
            if and_id is None:
                return None
            if not await self.connect(decoders["RowDecoder"], and_id, source_port_label=f"Out[{word >> 3}]"):
                return None
            if not await self.connect(
                decoders["ColDecoder"], and_id, source_port_label=f"Out[{word & 7}]", target_port=1
            ):
                return None
            selects.append(and_id)
        return selects

    async def create(self) -> bool:
        """Create the 64×8 RAM IC"""
        await self.begin_build("64×8 RAM")
        if not await self.create_new_circuit():
            return False

        input_x = 50.0
        input_y = 100.0
        inputs = await self._create_inputs(input_x, input_y)
        if inputs is None:
            return False
        address_inputs = [inputs[f"Address[{i}]"] for i in range(ADDRESS_BITS)]
        await self.log("  ✓ Created address, data and control inputs")

        # Reset is active-HIGH at the boundary, the cells' ~Clear is active-LOW
        not_reset_id = await self.create_element(
            "Not", input_x + (4.5 * HORIZONTAL_GATE_SPACING), input_y + (2 * VERTICAL_STAGE_SPACING), "NOT_Reset"
        )
        if not_reset_id is None:
            return False
        if not await self.connect(inputs["Reset"], not_reset_id):
            return False

        array_y = input_y + (6 * VERTICAL_STAGE_SPACING)
        word_selects = await self._create_word_selects(inputs, input_x, array_y)
        if word_selects is None:
            return False
        await self.log("  ✓ Created row/column decoders and word selects")

        # ---- Cell array: one row per word, a mux/flip-flop pair per bit ----
        cells_x = input_x + (5 * HORIZONTAL_GATE_SPACING)
        cell_step = 2.5 * HORIZONTAL_GATE_SPACING
        cells: list[list[int]] = [[] for _ in range(DATA_WIDTH)]
        for word in range(NUM_WORDS):
            row_y = array_y + (word * VERTICAL_STAGE_SPACING)
            for bit in range(DATA_WIDTH):
                cell_x = cells_x + (bit * cell_step)
                mux_id = await self.create_element("Mux", cell_x, row_y, f"m{word}.{bit}")
                if mux_id is None:
                    return False
                ff_id = await self.create_element(
                    "DFlipFlop", cell_x + (1.25 * HORIZONTAL_GATE_SPACING), row_y, f"w{word}.{bit}"
                )
                if ff_id is None:
                    return False
                cells[bit].append(ff_id)

                # In0 holds the stored bit, In1 takes the new one
                if not await self.connect(ff_id, mux_id, source_port_label="Q", target_port_label="In0"):
                    return False
                if not await self.connect(inputs[f"DataIn[{bit}]"], mux_id, target_port_label="In1"):
                    return False
                if not await self.connect(word_selects[word], mux_id, target_port_label="S0"):
                    return False
                if not await self.connect(mux_id, ff_id, target_port_label="Data"):
                    return False
                if not await self.connect(inputs["Clock"], ff_id, target_port_label="Clock"):
                    return False
                if not await self.connect(not_reset_id, ff_id, target_port_label="~Clear"):
                    return False
        await self.log(f"  ✓ Created {NUM_WORDS}x{DATA_WIDTH} cells")

        # ---- Read multiplexers and outputs ----
        read_x = cells_x + (DATA_WIDTH * cell_step) + HORIZONTAL_GATE_SPACING
        output_x = read_x + (4 * HORIZONTAL_GATE_SPACING)
        bit_y = array_y
        for bit in range(DATA_WIDTH):
            tree = await self.build_read_mux_tree(cells[bit], address_inputs, read_x, bit_y, f"read{bit}")
            if tree is None:
                return False
            read_mux_id, tree_height = tree
            led_id = await self.create_element("Led", output_x, bit_y, f"DataOut[{bit}]")
            if led_id is None:
                return False
            if not await self.connect(read_mux_id, led_id):
                return False
            bit_y += tree_height + VERTICAL_STAGE_SPACING
        await self.log(f"  ✓ Created {DATA_WIDTH} read multiplexers and outputs")

        return await self.save_component("level6_ram_64x8")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await RAM64x8Builder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "64x8 RAM IC")))
