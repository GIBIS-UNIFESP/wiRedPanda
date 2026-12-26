#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
8-bit stack pointer

The stack grows down: a push lowers the pointer, and a pop raises it. While the stack is
empty, the pointer is at 255, the last address of a memory of 256 words.

Inputs:
  - LoadValue[0..7]
  - Load: SP becomes LoadValue when Clock goes to 1
  - Push: SP becomes SP - 1 when Clock goes to 1
  - Pop: SP becomes SP + 1 when Clock goes to 1
  - Reset: SP becomes 255 at once, without waiting for Clock
  - Clock
Outputs: SP[0..7]

Reset wins over Load, and Load over the other two. Push and Pop together cancel each other,
and SP stays the same, as while all of them are 0.
"""

from ic_drawing import Drawing, bus, run


async def draw(d: Drawing) -> None:
    """Draw the stack pointer."""
    await d.title(
        "8-bit stack pointer",
        "Remembers where the top of the stack is. The stack grows down: Push lowers SP, and Pop raises it.",
    )

    adder = await d.chip("level6_ripple_adder_8bit", 512, 624, "ADD 1 OR -1")
    count = await d.chip("level4_bus_mux_8bit", 1008, 560, "COUNT")
    load = await d.chip("level4_bus_mux_8bit", 1552, 632, "LOAD")
    memories = [await d.part("DFlipFlop", 2112, 592 + (128 * bit)) for bit in range(8)]
    values = await d.switches(bus("LoadValue", 8), 0, 944)
    names = ["Load", "Push", "Pop", "Reset", "Clock"]
    load_in, push, pop, reset, clock = await d.switches(names, 0, values[-1].y + 96)

    # Push adds 255, which is -1 for 8 bits, and Pop adds 1: bit 0 of both is 1, and the
    # other ones are 1 only for Push.
    push = await d.go(push, x=128)
    change = await d.gate("Xor", 224, push.y + 8)
    await d.join(push, change.ins[0])
    await d.wire(pop, change.ins[1], x=176)
    many = await d.go(await d.go(push, y=adder["B[4]"].y), x=416)
    for bit in range(1, 8):
        await d.join(many, adder[f"B[{bit}]"])
    changes = await d.branch(change.out, 352, adder["B[0]"])
    await d.wire(changes, count["Sel"], x=960)
    await d.wire(load_in, load["Sel"], x=1504)

    for bit, memory in enumerate(memories):
        await d.join(adder[f"Sum[{bit}]"], count[f"In1[{bit}]"])
        await d.join(count[f"Out[{bit}]"], load[f"In0[{bit}]"])
        await d.wire(values[bit], load[f"In1[{bit}]"], x=1120 + (48 * bit))
        if bit == 0:
            await d.join(load["Out[0]"], memory["Data"])
        else:
            await d.wire(load[f"Out[{bit}]"], memory["Data"], x=2000 - (48 * bit))
        # Each bit goes back over the others to the adder and to the first multiplexer.
        value = await d.go(memory["Q"], x=2256 + (48 * bit))
        await d.join(value, await d.led(f"SP[{bit}]", 2688, value.y))
        rail = d.rail(await d.go(value, y=368 - (32 * bit)))
        await rail.tap(960 - (48 * bit), count[f"In0[{bit}]"])
        await rail.tap(464 - (48 * bit), adder[f"A[{bit}]"])

    # Reset puts all the bits at 1.
    await d.branch(clock, 2048, *(memory["Clock"] for memory in memories))
    not_reset = await d.gate("Not", 112, reset.y)
    await d.join(reset, not_reset.ins[0])
    node = await d.go(not_reset.out, x=2000)
    for memory in reversed(memories):
        node = await d.go(node, y=memory["~Preset"].y - 32)
        await d.join(await d.go(node, x=memory["~Preset"].x), memory["~Preset"])

    await d.frame("Memory", 2080, 480, 128, 1088, "Green")
    await d.text(
        "The flip-flops remember SP. The adder adds 1 to it for Pop, and 255 for Push, which is the same as -1 when "
        "there are only 8 bits. COUNT gives SP or the sum: with Push and Pop at 0, or both at 1, SP stays the same. "
        "LOAD gives that or LoadValue, and the flip-flops take it when Clock goes to 1.\n\n"
        "Reset puts SP at 255 at once, the place of an empty stack.",
        0,
        clock.y + 96,
        width=1120,
    )


if __name__ == "__main__":
    run("level6_stack_pointer_8bit", draw)
