#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Wire without a wire

Two wireless nodes in an IC. TestSimulation::testWirelessInsideIC uses it to check that
they find each other there too.

Inputs:
  - In
Outputs:
  - Out: the same as In
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw a wireless node that sends, and one that receives."""
    await d.title("Wire without a wire", "Out is always the same as In.")

    await d.wire((await d.switch("In", 0, 176)).out, await d.sender("W", 160, 176))
    await d.wire(await d.receiver("W", 352, 176), await d.led("Out", 480, 176))

    await d.arrow(224, 176, 320, 176, "No wire")
    await d.text(
        "The two nodes have the same name, W. The first one sends what it gets to all the nodes with its name that "
        "receive.",
        0,
        288,
        width=528,
    )


if __name__ == "__main__":
    run("wireless_passthrough", draw)
