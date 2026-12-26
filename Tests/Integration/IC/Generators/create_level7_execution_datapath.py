#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Execution unit

The 8-bit ALU, with only the pins that a CPU of 8 bits needs.

Inputs:
  - OperandA[0..7], OperandB[0..7]
  - ALUOp[0..2]: the operation. create_level6_alu_8bit.py has the list
Outputs:
  - Result[0..7]
  - Zero: 1 while Result is 0
  - Sign: bit 7 of Result, which is 1 for negative numbers
"""

from ic_drawing import Drawing, bus, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the ALU with its inputs and outputs."""
    await d.title("Execution unit", "Does the operation of an instruction with two values.")

    alu = await d.chip("level6_alu_8bit", 784, 552, "ALU")
    names = [*bus("OperandA", 8), *bus("OperandB", 8), *bus("ALUOp", 3)]
    for place, (name, pin) in enumerate(zip(names, await d.switches(names, 0, 928, 80), strict=True)):
        await d.wire(pin, alu[name.removeprefix("Operand")], x=112 + (32 * place))
    for row, name in enumerate([*bus("Result", 8), "Zero", "Sign"]):
        await d.join(alu[name], await d.led(name, 1152, 176 + (80 * row), "Green" if row < 8 else "Blue"))

    await d.notes(
        784,
        944,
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
        "The carries of the ALU are for joining two of them, to work with larger numbers. This circuit doesn't need "
        "them.",
        width=448,
    )


if __name__ == "__main__":
    run("level7_execution_datapath", draw)
