#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Execute stage of an 8-bit CPU

Inputs:
  - OperandA[0..7], OperandB[0..7]: the values from the registers
  - ALUOp[0..2]: the operation, from the decode stage
Outputs:
  - Result[0..7]
  - Zero: 1 while Result is 0
  - Sign: bit 7 of Result, which is 1 for negative numbers

It has no Clock: the outputs change together with the inputs.
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the execution unit with its inputs and outputs."""
    await d.title(
        "Execute stage of an 8-bit CPU", "Does the operation of the instruction with the values of two registers."
    )

    unit = await d.chip("level7_execution_datapath", 784, 536, "EXECUTION UNIT")
    names = [*bus("OperandA", 8), *bus("OperandB", 8), *bus("ALUOp", 3)]
    for place, (name, pin) in enumerate(zip(names, await d.switches(names, 0, 880, 80), strict=True)):
        await d.wire(pin, unit[name], x=112 + (32 * place))
    for row, name in enumerate([*bus("Result", 8), "Zero", "Sign"]):
        await d.join(unit[name], await d.led(name, 1152, 176 + (80 * row), "Green" if row < 8 else "Blue"))

    await d.text(
        "A CPU runs an instruction in stages: it fetches it, decodes it, executes it, and then uses the memory. This "
        "is the third one.\n\n"
        "The decode stage says which operation to do, with ALUOp. Zero and Sign say something about the result, so "
        "that a program can decide what to do next.",
        784,
        1008,
        width=448,
    )


if __name__ == "__main__":
    run("level8_execute_stage", draw)
