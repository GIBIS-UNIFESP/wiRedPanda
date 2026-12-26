#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
5-way selector for the result of an ALU (1 bit)

Inputs: Result[0..4] (one bit from each of 5 operations), ALUOp[0..2]
Output: Out (the result of the operation whose number is on ALUOp)

ALUOp[2] picks Result[4] whatever the other two bits are, so the codes 101 to 111 do too.
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the selector."""
    await d.title("5-way selector", "Gives the result of the operation whose number is on ALUOp.")

    results = await d.switches(bus("Result", 5), 0, 176)
    codes = await d.switches(bus("ALUOp", 3), 0, 656)

    low = await d.chip("level2_mux_2to1", 240, 200, "0 OR 1")
    high = await d.chip("level2_mux_2to1", 240, 392, "2 OR 3")
    await d.join(results[0], low["Data[0]"])
    await d.wire(results[1], low["Data[1]"], x=128)
    await d.join(results[2], high["Data[0]"])
    await d.wire(results[3], high["Data[1]"], x=128)
    await d.branch(codes[0], 176, low["Sel[0]"], high["Sel[0]"])

    pair = await d.chip("level2_mux_2to1", 448, 224, "0 TO 3")
    await d.join(low.out, pair["Data[0]"])
    await d.wire(high.out, pair["Data[1]"], x=352)
    await d.wire(codes[1], pair["Sel[0]"], x=400)

    last = await d.chip("level2_mux_2to1", 672, 248, "0 TO 4")
    await d.join(pair.out, last["Data[0]"])
    await d.wire(results[4], last["Data[1]"], x=576)
    await d.wire(codes[2], last["Sel[0]"], x=624)
    await d.leds([last.out], ["Out"], 832)

    await d.notes(
        960,
        128,
        heading("What it gives"),
        table(
            "ALUOp[2] | ALUOp[1] | ALUOp[0] | Out",
            "0 | 0 | 0 | Result[0]",
            "0 | 0 | 1 | Result[1]",
            "0 | 1 | 0 | Result[2]",
            "0 | 1 | 1 | Result[3]",
            "1 | any | any | Result[4]",
        ),
        "Each chip is a multiplexer that picks one of two. ALUOp[0] picks in the first two at the same time, ALUOp[1] "
        "picks one of the results of those, and ALUOp[2] picks between that and Result[4].",
        width=400,
    )


if __name__ == "__main__":
    run("level3_alu_selector_5way", draw)
