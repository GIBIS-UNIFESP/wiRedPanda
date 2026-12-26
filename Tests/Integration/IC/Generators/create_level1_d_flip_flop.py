#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
D flip-flop with Preset and Clear

Inputs: D, Clock (Q changes when it goes from 0 to 1), Preset and Clear (they act
when they are 0, without waiting for Clock, and are 1 when unconnected)
Outputs: Q, Q_bar

Two D latches in a row. The first one is open while Clock is 0 and the second one
while Clock is 1. Preset and Clear force both latches, as in the 7474: if only the
second one were forced while Clock is 1, the first one would still be driving the
opposite value into it, and the forced value would be lost.
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw the flip-flop."""
    await d.title(
        "D flip-flop",
        "Remembers one bit. Q takes the value of D at the moment when Clock goes from 0 to 1, and keeps it.",
    )

    data = await d.switch("D", 0, 208)
    clock = await d.switch("Clock", 0, 336)
    preset = await d.switch("Preset", 0, 624, on=True)
    clear = await d.switch("Clear", 0, 720, on=True)
    not_clock = await d.gate("Not", 160, 336)
    not_preset = await d.gate("Not", 176, 624)
    not_clear = await d.gate("Not", 176, 720)

    # First latch. Its upper half sets it, so its upper Nor gives the opposite of what it keeps.
    not_d = await d.gate("Not", 352, 456)
    set1 = await d.gate("And", 496, 216)
    reset1 = await d.gate("And", 496, 448)
    force_set1 = await d.gate("Or", 688, 224)
    force_reset1 = await d.gate("Or", 688, 456)
    kept_bar = await d.gate("Nor", 832, 232)
    kept = await d.gate("Nor", 832, 448)
    await d.branch(data.out, 304, set1.ins[0], not_d.ins[0])
    await d.join(not_d.out, reset1.ins[1])
    await d.join(set1.out, force_set1.ins[0])
    await d.join(reset1.out, force_reset1.ins[0])
    await d.join(force_set1.out, kept_bar.ins[0])
    await d.join(force_reset1.out, kept.ins[1])
    await d.join(kept.out, kept_bar.ins[1])
    await d.join(kept_bar.out, kept.ins[0])

    # Second latch. Its upper half resets it, so its upper Nor gives Q.
    reset2 = await d.gate("And", 1072, 240)
    set2 = await d.gate("And", 1072, 456)
    # Until Clock, Preset or Clear acts, nothing in the circuit says what Q is. In the exported
    # SystemVerilog the order of these two gates decides it: this way Q starts at 0, as in the app.
    force_set2 = await d.gate("Or", 1264, 464)
    force_reset2 = await d.gate("Or", 1264, 248)
    q = await d.gate("Nor", 1408, 256)
    q_bar = await d.gate("Nor", 1408, 456)
    await d.join(kept_bar.out, reset2.ins[0])
    await d.join(kept.out, set2.ins[0])
    await d.join(reset2.out, force_reset2.ins[0])
    await d.join(set2.out, force_set2.ins[0])
    await d.join(force_reset2.out, q.ins[0])
    await d.join(force_set2.out, q_bar.ins[1])
    await d.join(q_bar.out, q.ins[1])
    await d.join(q.out, q_bar.ins[0])
    await d.leds([q.out], ["Q"], 1584)
    await d.leds([q_bar.out], ["Q_bar"], 1584, "Red")

    # Clock opens the second latch, and its opposite the first one.
    node = await d.go(clock.out, x=112)
    await d.join(node, not_clock.ins[0])
    await d.branch(not_clock.out, 448, set1.ins[1], reset1.ins[0])
    await d.branch(await d.go(node, y=544), 1024, reset2.ins[1], set2.ins[1])

    await d.join(preset.out, not_preset.ins[0])
    await d.join(clear.out, not_clear.ins[0])
    await d.branch(await d.branch(not_preset.out, 608, force_set1.ins[1]), 1232, force_set2.ins[1])
    await d.branch(await d.branch(not_clear.out, 656, force_reset1.ins[1]), 1184, force_reset2.ins[1])

    await d.frame("First latch", 336, 160, 592, 352)
    await d.frame("Second latch", 992, 160, 512, 352, "Green")
    await d.text(
        "The first latch is open while Clock is 0, and follows D. When Clock goes to 1 it closes, and the second one "
        "opens and shows what the first one kept. So a change in D at any other time does not reach Q.\n\n"
        "Preset and Clear act when they are 0, without waiting for Clock: Preset puts Q at 1, and Clear puts it at 0. "
        "They force both latches, so that Q stays that way when they are released.",
        0,
        816,
        width=1120,
    )


if __name__ == "__main__":
    run("level1_d_flip_flop", draw)
