#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Create Data Forwarding Unit IC

Resolves Read-After-Write (RAW) hazards for one source operand of a pipelined
processor: when an older instruction still in the pipeline is going to write the
register being read, its result is used instead of the register file's old value.

Inputs:
  SourceReg[0..2] (register the instruction reads)
  RegisterData[0..7] (value the register file has for it)
  ExReg[0..2], ExRegWrite, ExData[0..7] (destination register, write enable and
    result of the instruction one stage ahead)
  MemReg[0..2], MemRegWrite, MemData[0..7] (the same, two stages ahead)

Outputs:
  ForwardedData[0..7] (up-to-date value of SourceReg)

Architecture:
  - 2 level3_comparator_4bit_equality ICs: SourceReg against ExReg and MemReg
  - 2 AND gates: a match only counts if that instruction writes a register
  - 8 level2_mux_4to1 ICs: Sel[1] = Ex match, Sel[0] = Mem match. When both
    match, Ex wins, because it is the more recent write.

A two-operand instruction needs one unit per operand. A load's data is not known
until its memory stage, so a load directly followed by a reader of its register
still needs a one-cycle stall, which is the job of the pipeline's control.

Usage:
    python create_level7_data_forwarding_unit.py
"""

import asyncio
import sys

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, run_ic_builder


class DataForwardingUnitBuilder(ICBuilderBase):
    """Builder for Data Forwarding Unit IC"""

    async def create(self) -> bool:
        """Create the Data Forwarding Unit IC"""
        await self.begin_build("Data Forwarding Unit")
        # Create new circuit
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        column = 1.5 * HORIZONTAL_GATE_SPACING
        rows = [
            [f"SourceReg[{i}]" for i in range(3)],
            [f"RegisterData[{i}]" for i in range(8)],
            [f"ExReg[{i}]" for i in range(3)] + ["ExRegWrite"],
            [f"ExData[{i}]" for i in range(8)],
            [f"MemReg[{i}]" for i in range(3)] + ["MemRegWrite"],
            [f"MemData[{i}]" for i in range(8)],
        ]
        inputs = {}
        for row, labels in enumerate(rows):
            for i, label in enumerate(labels):
                input_id = await self.create_element(
                    "InputSwitch", x + (i * column), y + (row * VERTICAL_STAGE_SPACING), label
                )
                if input_id is None:
                    return False
                inputs[label] = input_id
        await self.log("  ✓ Created inputs")

        # Hazard detection
        detect_x = x + (8.5 * column)
        gnd_id = await self.create_element("InputGnd", detect_x, y + (6 * VERTICAL_STAGE_SPACING), "GND")
        if gnd_id is None:
            return False
        match_ids = {}
        for stage, stage_y in (("Ex", y), ("Mem", y + (3 * VERTICAL_STAGE_SPACING))):
            comparator_id = await self.instantiate_ic(
                "level3_comparator_4bit_equality", detect_x, stage_y, f"{stage}Compare"
            )
            match_id = await self.create_element("And", detect_x + column, stage_y, f"{stage}Match")
            if comparator_id is None or match_id is None:
                return False
            for i in range(3):
                if not await self.connect_all(
                    (inputs[f"SourceReg[{i}]"], (comparator_id, f"A[{i}]")),
                    (inputs[f"{stage}Reg[{i}]"], (comparator_id, f"B[{i}]")),
                ):
                    return False
            if not await self.connect_all(
                (gnd_id, (comparator_id, "A[3]")),
                (gnd_id, (comparator_id, "B[3]")),
                ((comparator_id, "Equal"), match_id),
                (inputs[f"{stage}RegWrite"], (match_id, 1)),
            ):
                return False
            match_ids[stage] = match_id
        await self.log("  ✓ Created hazard detection")

        # Data selection, one multiplexer per bit
        select_x = detect_x + (2.5 * column)
        for i in range(8):
            row_y = y + (i * 2 * VERTICAL_STAGE_SPACING)
            mux_id = await self.instantiate_ic("level2_mux_4to1", select_x, row_y, f"Mux{i}")
            led_id = await self.create_element("Led", select_x + (2 * column), row_y, f"ForwardedData[{i}]")
            if mux_id is None or led_id is None:
                return False
            if not await self.connect_all(
                (inputs[f"RegisterData[{i}]"], (mux_id, "Data[0]")),
                (inputs[f"MemData[{i}]"], (mux_id, "Data[1]")),
                (inputs[f"ExData[{i}]"], (mux_id, "Data[2]")),
                (inputs[f"ExData[{i}]"], (mux_id, "Data[3]")),
                (match_ids["Mem"], (mux_id, "Sel[0]")),
                (match_ids["Ex"], (mux_id, "Sel[1]")),
                ((mux_id, "Out"), led_id),
            ):
                return False
        await self.log("  ✓ Created data multiplexers and outputs")

        return await self.save_component("level7_data_forwarding_unit")


async def build(mcp) -> bool:
    """Entry point for the builder"""
    return await DataForwardingUnitBuilder(mcp).create()


if __name__ == "__main__":
    sys.exit(asyncio.run(run_ic_builder(build, "Data Forwarding Unit IC")))
