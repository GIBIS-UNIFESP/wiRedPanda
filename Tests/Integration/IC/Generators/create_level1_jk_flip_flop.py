#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
JK flip-flop with Preset and Clear

Inputs: J, K, Clock (Q changes when it goes from 1 to 0), Preset and Clear (they
act when they are 0, without waiting for Clock, and are 1 when unconnected)
Outputs: Q, Q_bar

Two latches in a row, like the 7476. The first one is open while Clock is 1 and the
second one while Clock is 0. The outputs of the second one go back to the gates of J
and K. They can't change while the first one is open, so with J and K at 1 the
flip-flop changes once per pulse.

As in every flip-flop of this kind, the first latch also catches a J or a K that is
1 for only a part of the pulse.
"""

from ic_drawing import Drawing, heading, run, table


async def draw(d: Drawing) -> None:
    """Draw the flip-flop."""
    await d.title(
        "JK flip-flop",
        "J sets Q to 1 and K resets it to 0, at the moment when Clock goes from 1 to 0. With both, Q changes every "
        "time.",
    )

    j = await d.switch("J", 0, 224)
    k = await d.switch("K", 0, 440)
    clock = await d.switch("Clock", 0, 592)
    preset = await d.switch("Preset", 0, 688, on=True)
    clear = await d.switch("Clear", 0, 784, on=True)
    not_clock = await d.gate("Not", 640, 592)
    not_preset = await d.gate("Not", 176, 688)
    not_clear = await d.gate("Not", 176, 784)

    # J only counts while Q is 0, and K while it is 1.
    use_j = await d.gate("And", 176, 216)
    use_k = await d.gate("And", 176, 448)
    await d.join(j.out, use_j.ins[1])
    await d.join(k.out, use_k.ins[0])

    # First latch. Its upper half sets it, so its upper Nor gives the opposite of what it keeps.
    set1 = await d.gate("And", 336, 224)
    reset1 = await d.gate("And", 336, 456)
    force_set1 = await d.gate("Or", 528, 232)
    force_reset1 = await d.gate("Or", 528, 464)
    kept_bar = await d.gate("Nor", 672, 240)
    kept = await d.gate("Nor", 672, 456)
    await d.join(use_j.out, set1.ins[0])
    await d.join(use_k.out, reset1.ins[0])
    await d.join(set1.out, force_set1.ins[0])
    await d.join(reset1.out, force_reset1.ins[0])
    await d.join(force_set1.out, kept_bar.ins[0])
    await d.join(force_reset1.out, kept.ins[1])
    await d.join(kept.out, kept_bar.ins[1])
    await d.join(kept_bar.out, kept.ins[0])

    # Second latch. Its upper half resets it, so its upper Nor gives Q.
    reset2 = await d.gate("And", 912, 248)
    set2 = await d.gate("And", 912, 464)
    force_reset2 = await d.gate("Or", 1104, 256)
    force_set2 = await d.gate("Or", 1104, 472)
    q = await d.gate("Nor", 1248, 264)
    q_bar = await d.gate("Nor", 1248, 464)
    await d.join(kept_bar.out, reset2.ins[0])
    await d.join(kept.out, set2.ins[0])
    await d.join(reset2.out, force_reset2.ins[0])
    await d.join(set2.out, force_set2.ins[0])
    await d.join(force_reset2.out, q.ins[0])
    await d.join(force_set2.out, q_bar.ins[1])
    await d.join(q_bar.out, q.ins[1])
    await d.join(q.out, q_bar.ins[0])

    # The outputs go back to J and K: Q_bar over the latches, and Q under them.
    node = await d.go(q_bar.out, x=1376)
    await d.join(node, await d.led("Q_bar", 1504, 464, "Red"))
    await d.wire(await d.go(node, y=144), use_j.ins[0], x=128)
    node = await d.go(q.out, x=1440)
    await d.join(node, await d.led("Q", 1504, 264))
    await d.wire(await d.go(node, y=528), use_k.ins[1], x=128)

    # Clock opens the first latch, and its opposite the second one.
    node = await d.branch(clock.out, 288, set1.ins[1], reset1.ins[1])
    await d.join(node, not_clock.ins[0])
    await d.branch(not_clock.out, 864, reset2.ins[1], set2.ins[1])

    await d.join(preset.out, not_preset.ins[0])
    await d.join(clear.out, not_clear.ins[0])
    await d.branch(await d.branch(not_preset.out, 448, force_set1.ins[1]), 1072, force_set2.ins[1])
    await d.branch(await d.branch(not_clear.out, 496, force_reset1.ins[1]), 1024, force_reset2.ins[1])

    await d.frame("First latch", 256, 176, 512, 336)
    await d.frame("Second latch", 832, 176, 512, 336, "Green")
    await d.notes(
        1632,
        160,
        heading("When Clock goes to 0"),
        table("J | K | Q", "0 | 0 | stays the same", "0 | 1 | goes to 0", "1 | 0 | goes to 1", "1 | 1 | changes"),
    )
    await d.text(
        "J only counts while Q is 0 and K while it is 1, because Q and Q_bar go back to their gates. While Clock is "
        "1, the first latch is open and takes what J and K ask for. When Clock goes to 0 it closes, and the second "
        "one opens and shows it.\n\n"
        "Preset and Clear act when they are 0, without waiting for Clock: Preset puts Q at 1, and Clear puts it at 0.",
        0,
        880,
        width=1120,
    )


if __name__ == "__main__":
    run("level1_jk_flip_flop", draw)
