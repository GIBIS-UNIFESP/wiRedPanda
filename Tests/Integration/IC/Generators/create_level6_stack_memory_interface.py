#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Memory with a stack

A stack pointer, and a memory of 64 words that can also be used without the stack.

Inputs:
  - SPLoadValue[0..7]
  - SPLoad: SP becomes SPLoadValue when Clock goes to 1
  - SPPush: SP becomes SP - 1 when Clock goes to 1
  - SPPop: SP becomes SP + 1 when Clock goes to 1
  - SPReset: SP becomes 255 at once. The memory keeps its words
  - Address[0..7]
  - AddressSelect: 0 uses the word at Address, and 1 the one at SP
  - DataIn[0..7]
  - MemWrite: stores DataIn when Clock goes to 1
  - Clock
Outputs:
  - SP[0..7]
  - DataOut[0..7]: the word that is used, at any time
  - FinalAddress[0..7]: its address, which is Address or SP. The memory has only 64 words,
    so it doesn't use bits 6 and 7: after word 63 comes word 0 again

SP has the address of the last value that was pushed. With AddressSelect at 1:
  - to push, lower SP with SPPush, and then store the value with MemWrite
  - to pop, read the value from DataOut, and then raise SP with SPPop
"""

from ic_drawing import Drawing, bus, heading, run, steps


async def draw(d: Drawing) -> None:
    """Draw the stack pointer and the memory."""
    await d.title("Memory with a stack", "Remembers 64 words of 8 bits, and where the top of the stack is.")

    stack = await d.chip("level6_stack_pointer_8bit", 592, 1080, "STACK POINTER")
    pick = await d.chip("level4_bus_mux_8bit", 1312, 1024, "ADDRESS OR SP")
    memory = await d.chip("level6_ram_64x8", 2080, 1096, "MEMORY")
    names = [
        *bus("SPLoadValue", 8),
        "SPLoad",
        "SPPush",
        "SPPop",
        "SPReset",
        *bus("Address", 8),
        "AddressSelect",
        *bus("DataIn", 8),
        "MemWrite",
        "Clock",
    ]
    pins = dict(zip(names, await d.switches(names, 0, 1280, 80), strict=True))

    # The inputs of each chip come up side by side, in the order of its pins.
    for place, name in enumerate(names[:12]):
        await d.wire(pins[name], stack[name.removeprefix("SP")], x=112 + (32 * place))
    for bit in range(8):
        # SP comes to the pins below these ones, so the wires go from under it straight to the chip.
        node = await d.go(await d.go(pins[f"Address[{bit}]"], x=992 + (32 * bit)), y=1200)
        await d.join(node, pick[f"In0[{bit}]"])
        await d.wire(pins[f"DataIn[{bit}]"], memory[f"DataIn[{bit}]"], x=1696 + (32 * bit))
    await d.wire(pins["AddressSelect"], pick["Sel"], x=1264)
    await d.wire(pins["MemWrite"], memory["WriteEnable"], x=1984)
    clock = await d.branch(pins["Clock"], 528, stack["Clock"])
    await d.wire(clock, memory["Clock"], x=2032)

    for bit in range(8):
        # SP goes to the multiplexer and, over it, to the outputs.
        value = await d.go(stack[f"SP[{bit}]"], x=704 + (32 * bit))
        await d.join(value, pick[f"In1[{bit}]"])
        led = await d.led(f"SP[{bit}]", 2400, 176 + (80 * bit), "Blue")
        await d.wire(value, led, y=led.y)
        await d.join(memory[f"DataOut[{bit}]"], await d.led(f"DataOut[{bit}]", 2400, 816 + (80 * bit)))
        # The address goes to the memory and, under it, to the outputs.
        address = await d.go(pick[f"Out[{bit}]"], x=1424 + (32 * (7 - bit)))
        if bit < 6:
            await d.join(address, memory[f"Address[{bit}]"])
        led = await d.led(f"FinalAddress[{bit}]", 2400, 1456 + (80 * bit), "Purple")
        await d.wire(address, led, y=led.y)

    await d.notes(
        0,
        144,
        "A stack gives back first the last value that it got, like a pile of plates. SP has the address of that value.",
        "While AddressSelect is 1, the memory uses the word at SP. While it is 0, the memory uses the word at Address, "
        "and the stack doesn't matter.",
        "The memory has 64 words, so it uses only the first 6 bits of the address.",
        heading("To push a value"),
        steps("Lower SP with SPPush.", "Store the value with MemWrite."),
        heading("To pop it"),
        steps("Read DataOut.", "Raise SP with SPPop."),
        width=560,
    )


if __name__ == "__main__":
    run("level6_stack_memory_interface", draw)
