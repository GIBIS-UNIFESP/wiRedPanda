#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
4-bit ALU that gives the result of every operation

It computes four operations at the same time, without choosing between them.
level6_alu_8bit uses two of these and adds the choice.

Inputs: A[0..3], B[0..3], CarryIn (carry into the addition, 0 when unconnected),
SubCarryIn (carry into the subtraction, 1 when unconnected)
Outputs:
  - ResultAdd[0..3] = A + B + CarryIn
  - ResultSub[0..3] = A + Not B + SubCarryIn, which is A - B when SubCarryIn is 1
  - ResultAnd[0..3] = A And B
  - ResultOr[0..3] = A Or B
  - CarryOut (carry of the addition)
  - SubCarryOut (carry of the subtraction: 1 means that A is not less than B)
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the ALU."""
    await d.title("4-bit ALU", "Adds, subtracts, and does And and Or of two numbers, all at the same time.")

    a_bits = await d.switches(bus("A", 4), 0, 176)
    b_bits = await d.switches(bus("B", 4), 0, 560)
    carry_in = await d.switch("CarryIn", 0, 944)
    sub_carry_in = await d.switch("SubCarryIn", 0, 1040, on=True)

    add = await d.chip("level4_ripple_adder_4bit", 800, 1040, "ADD")
    subtract = await d.chip("level4_ripple_adder_4bit", 800, 1376, "SUBTRACT")
    ands = [await d.gate("And", 800, 1632 + (80 * bit)) for bit in range(4)]
    ors = [await d.gate("Or", 800, 2000 + (80 * bit)) for bit in range(4)]

    # The rails go down side by side, with the ones of the highest switch at the right.
    for bit in range(4):
        await d.rows(
            await d.go(a_bits[bit], x=720 - (48 * bit)),
            add[f"A[{bit}]"],
            subtract[f"A[{bit}]"],
            ands[bit].ins[0],
            ors[bit].ins[0],
        )
        not_b, b = await d.both_values(b_bits[bit], 464 - (80 * bit))
        await d.rows(b, add[f"B[{bit}]"], ands[bit].ins[1], ors[bit].ins[1])
        await d.rows(not_b, subtract[f"B[{bit}]"])
    await d.wire(carry_in.out, add["CarryIn"], x=160)
    await d.wire(sub_carry_in.out, subtract["CarryIn"], x=112)

    for chip, name in ((add, "ResultAdd"), (subtract, "ResultSub")):
        for bit, pin in enumerate(chip.bus("Sum", 4)):
            await d.join(pin, await d.led(f"{name}[{bit}]", 1072, chip["Sum[3]"].y - (80 * (3 - bit))))
    await d.leds([gate.out for gate in ands], bus("ResultAnd", 4), 1072, "Blue")
    await d.leds([gate.out for gate in ors], bus("ResultOr", 4), 1072, "Purple")
    await d.wire(add["CarryOut"], await d.led("CarryOut", 1072, 2352, "Red"), x=960)
    await d.wire(subtract["CarryOut"], await d.led("SubCarryOut", 1072, 2448, "Red"), x=912)

    await d.frame("And", 768, 1584, 128, 336)
    await d.frame("Or", 768, 1952, 128, 336)
    await d.text(
        "Each bit of A goes down in one wire, and each bit of B in two: its value, and its opposite, made by a "
        "Not.\n\n"
        "To subtract, the second adder adds A and the opposite of B, plus 1 that comes in as SubCarryIn. Its carry is "
        "1 when A is not less than B, and 0 when it is.\n\n"
        "CarryIn and SubCarryIn are for the carries of another ALU, with the lower bits of a longer number.",
        832,
        144,
        width=400,
    )


if __name__ == "__main__":
    run("level4_ripple_alu_4bit", draw)
