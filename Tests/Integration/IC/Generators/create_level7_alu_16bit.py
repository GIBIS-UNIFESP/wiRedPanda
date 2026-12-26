#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
16-bit ALU

Inputs:
  - A[0..15], B[0..15]
  - ALUOp[0..2]: which operation Result is
      0 ADD: A + B
      1 SUB: A - B
      2 AND, 3 OR, 4 XOR: of A and B, bit by bit
      5 NOT: Not A
      6 SHL: A moved one place up, with 0 in bit 0
      7 SHR: A moved one place down, with 0 in bit 15
Outputs:
  - Result[0..15]
  - Zero: 1 while Result is 0
  - Sign: bit 15 of Result, which is 1 for negative numbers
  - CarryOut: the carry of A + B
  - SubCarryOut: the carry of the subtraction. 1 means that A is not less than B
"""

from ic_drawing import Drawing, bus, heading, points, run, table


async def draw(d: Drawing) -> None:
    """Draw two 8-bit ALUs that work together."""
    await d.title("16-bit ALU", "Two 8-bit ALUs that work together: LOW has bits 0 to 7, and HIGH has bits 8 to 15.")

    low = await d.chip("level6_alu_8bit", 816, 1768, "LOW")
    high = await d.chip("level6_alu_8bit", 2000, 1640, "HIGH")
    names = [*bus("A", 16), *bus("B", 16), *bus("ALUOp", 3)]
    pins = dict(zip(names, await d.switches(names, 0, 2128, 80), strict=True))
    for bit in range(8):
        value = await d.branch(pins[f"A[{bit}]"], 112 + (32 * bit), low[f"A[{bit}]"])
        if bit == 7:
            # A shift moves this bit up to the other ALU, and bit 8 down to this one.
            await d.wire(value, high["ShlIn"], x=1952)
        value = pins[f"A[{bit + 8}]"]
        if bit == 0:
            value = await d.branch(value, 736, low["ShrIn"])
        await d.wire(value, high[f"A[{bit}]"], x=1248 + (32 * bit))
        await d.wire(pins[f"B[{bit}]"], low[f"B[{bit}]"], x=368 + (32 * bit))
        await d.wire(pins[f"B[{bit + 8}]"], high[f"B[{bit}]"], x=1504 + (32 * bit))
    for bit in range(3):
        value = await d.branch(pins[f"ALUOp[{bit}]"], 624 + (32 * bit), low[f"ALUOp[{bit}]"])
        await d.wire(value, high[f"ALUOp[{bit}]"], x=1760 + (32 * bit))
    await d.wire(low["CarryOut"], high["CarryIn"], x=1888)
    await d.wire(low["SubCarryOut"], high["SubCarryIn"], x=1920)

    for bit in range(8):
        led = await d.led(f"Result[{bit}]", 2640, 176 + (80 * bit))
        await d.route(low[f"Result[{bit}]"], led, 960 + (32 * bit), led.y)
        led = await d.led(f"Result[{bit + 8}]", 2640, 816 + (80 * bit))
        await d.route(high[f"Result[{bit}]"], led, 2128 + (32 * bit), led.y)

    # Result is 0 when both halves are.
    zero = await d.gate("And", 2448, 1688)
    await d.wire(high["Zero"], zero.ins[0])
    await d.route(low["Zero"], zero.ins[1], 928, 2032, 2384)
    await d.wire(zero.out, await d.led("Zero", 2640, 1688, "Blue"))
    await d.wire(high["Sign"], await d.led("Sign", 2640, 1776, "Blue"), x=2240)
    await d.wire(high["CarryOut"], await d.led("CarryOut", 2640, 1856, "Red"), x=2192)
    await d.wire(high["SubCarryOut"], await d.led("SubCarryOut", 2640, 1936, "Red"), x=2144)

    await d.notes(
        0,
        144,
        points(
            "<b>ADD and SUB:</b> the carries of LOW go on to HIGH, like the carry from one digit to the next on paper.",
            "<b>SHL and SHR:</b> the bit that moves out of one ALU goes into the other. That is why HIGH also gets "
            "A[7], and LOW also gets A[8].",
            "<b>AND, OR, XOR and NOT:</b> each bit is on its own, so the ALUs don't need each other.",
        ),
        "Result is 0 only when both halves are 0. The other outputs are about the highest bit, so they come from HIGH.",
        width=720,
    )
    await d.notes(
        2064,
        2176,
        heading("The operations"),
        table(
            "ALUOp | Name | Result",
            "0 | ADD | A + B",
            "1 | SUB | A - B",
            "2 | AND | 1 in the bits where A and B are 1",
            "3 | OR | 1 in the bits where A or B is 1",
            "4 | XOR | 1 in the bits where they are different",
            "5 | NOT | The opposite of each bit of A",
            "6 | SHL | A times 2",
            "7 | SHR | A divided by 2",
        ),
    )


if __name__ == "__main__":
    run("level7_alu_16bit", draw)
