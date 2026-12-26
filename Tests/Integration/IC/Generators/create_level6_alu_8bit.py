#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit ALU

Inputs:
  - A[0..7], B[0..7]
  - ALUOp[0..2]: which operation Result is
      0 ADD: A + B + CarryIn
      1 SUB: A + Not B + SubCarryIn, which is A - B when SubCarryIn is 1
      2 AND, 3 OR, 4 XOR: of A and B, bit by bit
      5 NOT: Not A
      6 SHL: A moved one place up, with ShlIn in bit 0
      7 SHR: A moved one place down, with ShrIn in bit 7
  - CarryIn, SubCarryIn, ShrIn, ShlIn: 1 for SubCarryIn, and 0 for the others, when they
    are unconnected. With CarryOut and SubCarryOut, they join two of these to make a 16-bit ALU
Outputs:
  - Result[0..7]
  - Zero: 1 while Result is 0
  - Sign: bit 7 of Result, which is 1 for negative numbers
  - CarryOut: the carry of A + B
  - SubCarryOut: the carry of the subtraction. 1 means that A is not less than B
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the ALU."""
    await d.title(
        "8-bit ALU", "Does 8 operations with A and B at the same time, and ALUOp chooses which one Result gives."
    )

    names = [*bus("A", 8), *bus("B", 8), *bus("ALUOp", 3), "CarryIn", "SubCarryIn", "ShrIn", "ShlIn"]
    pins = {
        name: (await d.switch(name, 0, 3376 + (80 * row), on=name == "SubCarryIn")).out
        for row, name in enumerate(names)
    }
    parts_x = 880

    # A goes past the ALUs and the gates, up to where it moves to the next bits.
    low = await d.chip("level4_ripple_alu_4bit", parts_x, 3040, "LOW")
    high = await d.chip("level4_ripple_alu_4bit", parts_x, 2640, "HIGH")
    moved, nots, xors = [], [], []
    for bit in range(8):
        alu = high if bit > 3 else low
        nots.append(await d.gate("Not", parts_x, 752 + (96 * bit)))
        xors.append(await d.gate("Xor", parts_x, 1584 + (96 * bit)))
        node = await d.go(pins[f"A[{bit}]"], x=112 + (32 * bit))
        for target in (alu[f"A[{bit % 4}]"], xors[bit].ins[0], nots[bit].ins[0]):
            node = await d.go(node, y=target.y)
            await d.join(node, target)
        moved.append(await d.go(await d.go(node, y=200 + (48 * bit)), x=parts_x + 64))
        await d.branch(pins[f"B[{bit}]"], 368 + (32 * bit), alu[f"B[{bit % 4}]"], xors[bit].ins[1])
    await d.wire(pins["CarryIn"], low["CarryIn"], x=624)
    await d.wire(pins["SubCarryIn"], low["SubCarryIn"], x=656)
    in_7 = await d.go(await d.go(await d.go(pins["ShrIn"], x=688), y=584), x=parts_x + 64)
    in_0 = await d.go(await d.go(await d.go(pins["ShlIn"], x=720), y=632), x=parts_x + 64)

    # The carries of the lower bits go under their ALU, and up to the other one.
    await d.route(low["SubCarryOut"], high["SubCarryIn"], parts_x + 112, 3248, parts_x - 48)
    await d.route(low["CarryOut"], high["CarryIn"], parts_x + 160, 3280, parts_x - 96)

    # For each bit, a multiplexer chooses the operation.
    muxes = [await d.mux(1760, 288 + (288 * bit), 8) for bit in range(8)]
    for bit, mux in enumerate(muxes):
        alu = high if bit > 3 else low
        for number, name in enumerate(("ResultAdd", "ResultSub", "ResultAnd", "ResultOr")):
            await d.join(alu[f"{name}[{bit % 4}]"], mux[f"In{number}"])
        await d.join(xors[bit].out, mux["In4"])
        await d.join(nots[bit].out, mux["In5"])
        await d.join(moved[bit - 1] if bit > 0 else in_0, mux["In6"])
        await d.join(moved[bit + 1] if bit < 7 else in_7, mux["In7"])
    for select in range(3):
        rail = await d.go(pins[f"ALUOp[{select}]"], x=1888 + (48 * select))
        for mux in reversed(muxes):
            rail = await d.go(rail, y=mux.out.y + 168 - (32 * select))
            await d.wire(rail, mux[f"S{select}"], x=mux[f"S{select}"].x)

    # Result, and what it says about the number.
    zero = await d.gate("Nor", 2512, 2528, 8)
    sign = await d.go(muxes[7].out, x=2048)
    for bit, mux in enumerate(muxes):
        node = await d.go(sign if bit == 7 else mux.out, x=2096 + (48 * (7 - bit)))
        await d.join(node, await d.led(f"Result[{bit}]", 2704, node.y))
        await d.wire(node, zero.ins[bit], y=zero.ins[bit].y)
    await d.wire(zero.out, await d.led("Zero", 2704, 2528, "Blue"))
    await d.wire(sign, await d.led("Sign", 2704, 2640, "Blue"), y=2640)
    await d.wire(high["CarryOut"], await d.led("CarryOut", 2704, high["CarryOut"].y, "Red"))
    await d.wire(high["SubCarryOut"], await d.led("SubCarryOut", 2704, high["CarryOut"].y + 96, "Red"), x=2624)

    await d.frame("Move", parts_x - 32, 136, 128, 528, "Orange")
    await d.frame("Not", parts_x - 32, 696, 128, 784)
    await d.frame("Xor", parts_x - 32, 1528, 128, 784)
    await d.notes(
        1104,
        3408,
        heading("The operations"),
        table(
            "ALUOp | Name | Result",
            "0 | ADD | A + B + CarryIn",
            "1 | SUB | A - B, while SubCarryIn is 1",
            "2 | AND | 1 in the bits where A and B are 1",
            "3 | OR | 1 in the bits where A or B is 1",
            "4 | XOR | 1 in the bits where A and B are different",
            "5 | NOT | The opposite of each bit of A",
            "6 | SHL | A times 2: each bit moves one place up, and ShlIn goes to bit 0",
            "7 | SHR | A divided by 2: each bit moves one place down, and ShrIn goes to bit 7",
        ),
        "<b>LOW</b> and <b>HIGH</b> do the first four operations with 4 bits each, and the carry of LOW goes on to "
        "HIGH. The gates and the wires do the others. The multiplexer of each bit gets all the results, and gives the "
        "one that ALUOp chooses.",
        "<b>Zero</b> is 1 while all the bits of Result are 0. <b>Sign</b> is bit 7 of Result: it is 1 for negative "
        "numbers.",
        width=752,
    )


if __name__ == "__main__":
    run("level6_alu_8bit", draw)
