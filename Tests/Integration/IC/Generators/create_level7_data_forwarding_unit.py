#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Data forwarding

Gives an instruction the newest value of a register, even while the instruction that made
it has not stored it yet. A CPU that works on several instructions at the same time needs
one of these for each value that an instruction reads.

Inputs:
  - SourceReg[0..2]: the register that the instruction reads
  - RegisterData[0..7]: the value that this register has now
  - ExReg[0..2], ExRegWrite, ExData[0..7]: the register that the instruction just before it
    writes, whether it writes one, and the value
  - MemReg[0..2], MemRegWrite, MemData[0..7]: the same for the instruction before that one
Outputs:
  - ForwardedData[0..7]: the newest value of SourceReg

A value that is read from the memory only comes a stage later. When the very next
instruction needs it, the CPU still has to wait for one Clock.
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the comparators and the two multiplexers."""
    await d.title("Data forwarding", "Gives the newest value of a register, even before it is stored there.")

    names = [
        *bus("SourceReg", 3),
        *bus("RegisterData", 8),
        *bus("ExReg", 3),
        "ExRegWrite",
        *bus("ExData", 8),
        *bus("MemReg", 3),
        "MemRegWrite",
        *bus("MemData", 8),
    ]
    pins = dict(zip(names, await d.switches(names, 0, 1376, 80), strict=True))

    # Do the older instructions write the register that this one reads?
    same_ex = await d.chip("level3_comparator_4bit_equality", 576, 272, "EX")
    same_mem = await d.chip("level3_comparator_4bit_equality", 576, 512, "MEM")
    ex_match = await d.gate("And", 816, 280)
    mem_match = await d.gate("And", 816, 520)
    for bit in range(3):
        await d.branch(pins[f"SourceReg[{bit}]"], 112 + (48 * bit), same_mem[f"A[{bit}]"], same_ex[f"A[{bit}]"])
        await d.wire(pins[f"ExReg[{bit}]"], same_ex[f"B[{bit}]"], x=256 + (48 * bit))
        await d.wire(pins[f"MemReg[{bit}]"], same_mem[f"B[{bit}]"], x=400 + (48 * bit))
    await d.wire(same_ex["Equal"], ex_match.ins[0])
    await d.wire(same_mem["Equal"], mem_match.ins[0])
    await d.wire(pins["ExRegWrite"], ex_match.ins[1], x=688)
    await d.wire(pins["MemRegWrite"], mem_match.ins[1], x=752)

    # The first multiplexer has the older value, and the second one the newer, which wins.
    pick_mem = await d.chip("level4_bus_mux_8bit", 1648, 944, "REGISTER OR MEM")
    pick_ex = await d.chip("level4_bus_mux_8bit", 2176, 1016, "THAT OR EX")
    for bit in range(8):
        await d.wire(pins[f"RegisterData[{bit}]"], pick_mem[f"In0[{bit}]"], x=1040 + (32 * bit))
        await d.wire(pins[f"MemData[{bit}]"], pick_mem[f"In1[{bit}]"], x=1296 + (32 * bit))
        await d.wire(pick_mem[f"Out[{bit}]"], pick_ex[f"In0[{bit}]"])
        await d.wire(pins[f"ExData[{bit}]"], pick_ex[f"In1[{bit}]"], x=1808 + (32 * bit))
        await d.join(pick_ex[f"Out[{bit}]"], await d.led(f"ForwardedData[{bit}]", 2480, 736 + (80 * bit)))
    await d.route(mem_match.out, pick_mem["Sel"], 1008, 1168, 1568)
    await d.route(ex_match.out, pick_ex["Sel"], 960, 1280, 2096)

    await d.frame("Do they write the same register?", 528, 144, 384, 528)
    await d.notes(
        2096,
        1440,
        heading("Which value is the newest"),
        table(
            "EX writes SourceReg | MEM writes SourceReg | ForwardedData",
            "0 | 0 | RegisterData",
            "0 | 1 | MemData",
            "1 | 0 or 1 | ExData",
        ),
        "A fast CPU starts an instruction before the ones ahead of it are done. If one of them is going to write the "
        "register that this instruction reads, the register still has an old value.",
        "<b>EX</b> is the instruction just ahead, and <b>MEM</b> is the one ahead of that. When both write the "
        "register, the value of EX is the newer one, so its multiplexer is the last.",
        width=528,
    )


if __name__ == "__main__":
    run("level7_data_forwarding_unit", draw)
