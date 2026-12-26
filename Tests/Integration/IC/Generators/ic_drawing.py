#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
What the generators draw their circuits with.

A generator is a function that draws one circuit on a Drawing, part by part and
wire by wire, and then runs it:

    async def draw(d: Drawing) -> None:
        await d.title("Inverter", "Gives the opposite of its input.")
        a = await d.switch("A", 0, 176)
        inverter = await d.gate("Not", 160, 176)
        await d.wire(a.out, inverter.ins[0])
        await d.wire(inverter.out, (await d.led("Out", 320, 176)).ins[0])


    if __name__ == "__main__":
        run("level1_inverter", draw)

Every place is an x and a y in pixels. The x of a part is its left side, where
its inputs are, and its outputs are 64 to the right. The y is the middle of its
height, where a pin that is alone on its side is. Two pins on a side are at 8
above and below, and so on, always 16 apart.

MCP/Client/ELEMENT_SPACING_REFERENCE.md has the rules of the drawings.

The packages of requirements.txt have to be installed.
"""

import asyncio
import re
import sys
from collections.abc import Awaitable, Callable
from dataclasses import dataclass
from pathlib import Path
from typing import Any

try:
    from mcp_client.mcp_infrastructure import MCPInfrastructure
except ImportError:
    # run_all_generators.py sets PYTHONPATH. This is for a generator that is run on its own.
    sys.path.insert(0, str(Path(__file__).resolve().parents[4] / "MCP" / "Client"))
    from mcp_client.mcp_infrastructure import MCPInfrastructure

COMPONENTS_DIR = Path(__file__).resolve().parent.parent / "Components"

# Seconds to wait for one response. Loading a large IC loads all the ICs inside it,
# which takes far longer than the client's default in a debug or sanitizer build.
COMMAND_TIMEOUT = 120.0

# Elements that become pins when a circuit is used as an IC. InputVcc and
# InputGnd do not: they stay inside.
INPUT_PIN_TYPES = ("InputSwitch", "Clock")
OUTPUT_PIN_TYPES = ("Led",)

# A pin is named "Enable", "Q_bar" or, for a bit of a bus, "DataIn[0]".
PIN_NAME = re.compile(r"(?P<name>[A-Z][A-Za-z0-9]*(_bar)?)(\[(?P<bit>\d+)\])?")

LED_COLORS = ("White", "Red", "Green", "Blue", "Purple")

# From a pin to a node, the least that keeps the node clear of what is before it.
SHORTEST_WIRE = 48

# The words of a Text start this far below the position of the element.
TEXT_OFFSET = 64


# What the blocks of a text begin with, except for the paragraphs.
BLOCK_TAGS = ("<h2>", "<ol>", "<ul>", "<table")


class DrawingError(Exception):
    """The circuit can't be drawn: the message says what and why."""


def bus(name: str, width: int) -> "list[str]":
    """Names of the bits of a bus, lowest first: bus("A", 2) is A[0], A[1]."""
    return [f"{name}[{bit}]" for bit in range(width)]


def heading(words: str) -> str:
    """A heading, for Drawing.notes."""
    return f"<h2>{words}</h2>"


def steps(*items: str) -> str:
    """A list with numbers, for what is done or happens in this order. For Drawing.notes."""
    return "<ol>" + "".join(f"<li>{item}</li>" for item in items) + "</ol>"


def points(*items: str) -> str:
    """A list with bullets, for Drawing.notes."""
    return "<ul>" + "".join(f"<li>{item}</li>" for item in items) + "</ul>"


def table(*rows: str) -> str:
    """A table, for Drawing.notes. Each row is its cells with a | between them, and the first has the names."""
    html = ""
    for number, row in enumerate(rows):
        tag = "td" if number else "th"
        html += "<tr>" + "".join(f"<{tag}>{cell.strip()}</{tag}>" for cell in row.split("|")) + "</tr>"
    return f'<table border="1">{html}</table>'


def page(*blocks: str) -> str:
    """Put headings, lists, tables and paragraphs together, with an empty line where one ends and the next begins.

    A heading is right above what it is about, and so is a paragraph that ends with a colon. A table
    already has some space around it.
    """
    html = ""
    previous = ""
    for block in blocks:
        if previous.startswith("<table") and block.startswith("<h2>"):
            # The app doesn't show an empty line that is next to a table, so this is only one.
            html += "<p></p><p></p>"
        elif previous and not (
            previous.startswith(("<h2>", "<table")) or previous.endswith(":") or block.startswith("<table")
        ):
            html += "<p></p>"
        html += block if block.startswith(BLOCK_TAGS) else f"<p>{block}</p>"
        previous = block
    return html


def pin_problem(pins: "list[tuple[float, float, str]]") -> "str | None":
    """Say what is wrong with the names or the order of the pins on one side of an IC.

    pins holds the (y, x, label) of each switch or LED. The app orders the pins
    of an IC by those places, top to bottom and then left to right, so the bits
    of a bus are only together and in order on the chip if they were placed that
    way.
    """
    seen: set[str] = set()
    previous, previous_name, previous_bit = "", "", -1
    for _y, _x, label in sorted(pins, key=lambda pin: pin[:2]):
        match = PIN_NAME.fullmatch(label)
        if match is None:
            return f"'{label}' is not named like 'DataIn' or 'DataIn[0]'"
        if label in seen:
            return f"two pins are named '{label}'"
        seen.add(label)
        name, bit = match["name"], -1 if match["bit"] is None else int(match["bit"])
        if bit >= 0 and bit != (previous_bit + 1 if name == previous_name else 0):
            return f"'{label}' comes right after '{previous}'"
        previous, previous_name, previous_bit = label, name, bit
    return None


@dataclass(frozen=True)
class Pin:
    """An input or an output of a part, and where it is."""

    element_id: int
    index: int
    x: float
    y: float


@dataclass(frozen=True)
class Part:
    """A part of the circuit, and its pins.

    ins and outs are lists, for gates. An IC and a multiplexer have names for
    their pins: part["Data[0]"].
    """

    element_id: int
    ins: "list[Pin]"
    outs: "list[Pin]"
    names: "dict[str, Pin]"

    @property
    def out(self) -> Pin:
        """The first output, which for most parts is the only one."""
        return self.outs[0]

    def __getitem__(self, name: str) -> Pin:
        if name not in self.names:
            raise DrawingError(f"there is no pin '{name}', only {', '.join(self.names)}")
        return self.names[name]

    def bus(self, name: str, width: int) -> "list[Pin]":
        """The pins of a bus, lowest bit first."""
        return [self[bit] for bit in bus(name, width)]


class Rail:
    """A horizontal wire that goes past several parts, and is taken to each of them on its way."""

    def __init__(self, drawing: "Drawing", start: Pin) -> None:
        self.drawing = drawing
        self.end = start

    async def tap(self, x: float, *targets: Pin) -> None:
        """Take the rail to x, and from there wires up and down to the row of each target, and across to it."""
        self.end = await self.drawing.branch(self.end, x, *targets)


class Drawing:
    """A circuit that is being drawn in the app."""

    def __init__(self, mcp: MCPInfrastructure) -> None:
        self.mcp = mcp
        self.input_pins: list[tuple[float, float, str]] = []
        self.output_pins: list[tuple[float, float, str]] = []

    async def request(self, command: str, what: str, **parameters: Any) -> "dict[str, Any]":
        """Send a command to the app and return its result. what is for the error message."""
        response = await self.mcp.send_command(command, parameters, timeout=COMMAND_TIMEOUT)
        if not response.success:
            error = response.error
            raise DrawingError(f"{what}: {error.get('message', error) if isinstance(error, dict) else error}")
        return response.result or {}

    async def _create(self, kind: str, x: float, top: float, label: str, **properties: Any) -> int:
        """Create an element with its top left corner at this place. Returns its id."""
        what = f"{kind} '{label}' at {x:g}, {top:g}"
        element_id = (await self.request("create_element", what, type=kind, x=x, y=top, label=label))["element_id"]
        if properties:
            await self.request("set_element_properties", what, element_id=element_id, **properties)
        return element_id

    # ---- Parts ----

    async def part(
        self,
        kind: str,
        x: float,
        y: float,
        label: str = "",
        *,
        inputs: int = 0,
        outputs: int = 0,
        angle: int = 0,
        **properties: Any,
    ) -> Part:
        """Place an element. inputs and outputs change how many it has, and angle turns it clockwise."""
        top = y - (16 if kind == "Node" else 32)
        element_id = await self._create(kind, x, top, label, **properties)
        if inputs:
            await self.request("change_input_size", f"inputs of {kind}", element_id=element_id, size=inputs)
        if outputs:
            await self.request("change_output_size", f"outputs of {kind}", element_id=element_id, size=outputs)
        if angle:
            await self.request("rotate_element", f"turn {kind}", element_id=element_id, angle=angle)
        if kind in INPUT_PIN_TYPES:
            self.input_pins.append((top, x, label))
        elif kind in OUTPUT_PIN_TYPES:
            self.output_pins.append((top, x, label))
        return await self._with_pins(element_id)

    async def _with_pins(self, element_id: int) -> Part:
        """Ask the app where the pins of an element are."""
        ports = await self.request("list_ports", f"pins of {element_id}", element_id=element_id)
        ins, outs = (
            [Pin(element_id, index, port["x"], port["y"]) for index, port in enumerate(ports[side])]
            for side in ("inputs", "outputs")
        )
        # An IC can have an input and an output with the same name: the input is found first.
        names = {port["name"]: pin for port, pin in zip(ports["outputs"], outs, strict=True)}
        names.update({port["name"]: pin for port, pin in zip(ports["inputs"], ins, strict=True)})
        return Part(element_id, ins, outs, names)

    async def switch(self, label: str, x: float, y: float, *, on: bool = False, angle: int = 0) -> Part:
        """Place an input of the circuit.

        An input of an IC with nothing connected to it reads the state that its
        switch was saved with. on is for the ones that have to be 1 then, such as
        an active-low Clear.
        """
        switch = await self.part("InputSwitch", x, y, label, angle=angle)
        if on:
            await self.request("set_input_value", f"turn {label} on", element_id=switch.element_id, value=True)
        return switch

    async def switches(
        self, labels: "list[str]", x: float, y: float, step: float = 96, *, running: bool = False
    ) -> "list[Pin]":
        """Place one input per label, from top to bottom. Returns their pins.

        running is for the circuits that are also used on their own, such as a CPU:
        their Clock goes on and off by itself.
        """
        pins = []
        for row, label in enumerate(labels):
            kind = "Clock" if running and label == "Clock" else "InputSwitch"
            pins.append((await self.part(kind, x, y + (row * step), label)).out)
        return pins

    async def led(self, label: str, x: float, y: float, color: str = "Green", *, angle: int = 0) -> Pin:
        """Place an output of the circuit. Returns its pin."""
        if color not in LED_COLORS:
            raise DrawingError(f"{label} can't be {color}, only {', '.join(LED_COLORS)}")
        return (await self.part("Led", x, y, label, angle=angle, color=color)).ins[0]

    async def leds(self, sources: "list[Pin]", labels: "list[str]", x: float, color: str = "Green") -> None:
        """Place one output per label at the right of the pin that feeds it, with a straight wire."""
        for source, label in zip(sources, labels, strict=True):
            await self.wire(source, await self.led(label, x, source.y, color))

    async def gate(self, kind: str, x: float, y: float, inputs: int = 0, *, angle: int = 0, label: str = "") -> Part:
        """Place a gate. inputs is for the ones with more than two."""
        return await self.part(kind, x, y, label, inputs=inputs, angle=angle)

    async def mux(self, x: float, y: float, data: int = 2, label: str = "") -> Part:
        """Place a multiplexer with 2, 4 or 8 data inputs. Its pins are In0..., S0... and Out, which is at y."""
        selects = data.bit_length() - 1
        mux = await self.part("Mux", x, y, label, inputs=data + selects if data > 2 else 0)
        return await self._move_down(mux, x, y)

    async def _move_down(self, part: Part, x: float, y: float) -> Part:
        """Move a part that isn't 64 high, so that its output is at y."""
        if part.out.y == y:
            return part
        await self.request("move_element", "move", element_id=part.element_id, x=x, y=2 * y - 32 - part.out.y)
        return await self._with_pins(part.element_id)

    async def chip(self, component: str, x: float, y: float, label: str) -> Part:
        """Place an IC, such as "level1_d_flip_flop". Its label is written downwards below it."""
        path = COMPONENTS_DIR / component
        if not path.with_suffix(".panda").exists():
            raise DrawingError(f"{component}.panda is missing: run its generator first")
        result = await self.request(
            "instantiate_ic", f"chip {component}", ic_name=str(path), x=x, y=y - 32, label=label
        )
        return await self._with_pins(result["element_id"])

    async def sender(self, label: str, x: float, y: float) -> Pin:
        """Place a wireless node that sends what it gets to every receiver with its label."""
        return (await self.part("Node", x, y, label, wireless_mode=1)).ins[0]

    async def receiver(self, label: str, x: float, y: float) -> Pin:
        """Place a wireless node that gives what the sender with its label gets."""
        return (await self.part("Node", x, y, label, wireless_mode=2)).out

    # ---- Wires ----

    async def join(self, source: Pin, target: Pin) -> None:
        """Connect two pins with one wire, which is a curve if they are not in line."""
        await self.request(
            "connect_elements",
            f"wire from {source.x:g}, {source.y:g} to {target.x:g}, {target.y:g}",
            source_id=source.element_id,
            source_port=source.index,
            target_id=target.element_id,
            target_port=target.index,
        )

    async def go(self, pin: Pin, *, x: "float | None" = None, y: "float | None" = None) -> Pin:
        """Take a straight wire from a pin to a place in line with it, and put a node there.

        Returns the output of the node, which is at that place. The next wires
        can leave it in any direction.
        """
        to_x, to_y = pin.x if x is None else x, pin.y if y is None else y
        right, down = to_x - pin.x, to_y - pin.y
        if (right == 0) == (down == 0) or abs(right) + abs(down) < SHORTEST_WIRE:
            raise DrawingError(f"no node fits between {pin.x:g}, {pin.y:g} and {to_x:g}, {to_y:g}")
        # The node is before its output, on the wire that gets to it.
        angle = (0 if right > 0 else 180) if right else (90 if down > 0 else 270)
        center_x, center_y = {0: (-16, 0), 90: (0, -16), 180: (16, 0), 270: (0, 16)}[angle]
        node = await self.part("Node", to_x + center_x - 16, to_y + center_y, angle=angle)
        await self.join(pin, node.ins[0])
        return node.out

    async def wire(self, source: Pin, target: Pin, *, x: "float | None" = None, y: "float | None" = None) -> None:
        """Connect two pins with straight wires that turn at nodes.

        With x, the wire goes across to x, then up or down, and then across to
        the target. With y, it goes up or down to y first. With neither, it goes
        straight from pin to pin.
        """
        if x is not None:
            source = await self.go(source, x=x)
            if target.x != x and target.y != source.y:
                source = await self.go(source, y=target.y)
        elif y is not None:
            source = await self.go(source, y=y)
            if target.y != y and target.x != source.x:
                source = await self.go(source, x=target.x)
        await self.join(source, target)

    async def route(self, source: Pin, target: Pin, *turns: float) -> None:
        """Connect two pins with straight wires that turn where turns says: x, y, x and so on.

        After the last turn, the wire goes in the other direction until it is in
        line with the target, and then straight to it.
        """
        pin = source
        for number, place in enumerate(turns):
            pin = await (self.go(pin, y=place) if number % 2 else self.go(pin, x=place))
        if target.x != pin.x and target.y != pin.y:
            pin = await (self.go(pin, y=target.y) if len(turns) % 2 else self.go(pin, x=target.x))
        await self.join(pin, target)

    async def rows(self, rail: Pin, *targets: Pin) -> None:
        """Follow a vertical rail up and down from a pin, and take a wire from it across to each target."""
        for target in targets:
            if target.y == rail.y:
                await self.join(rail, target)
        for side in (
            sorted((target for target in targets if target.y < rail.y), key=lambda pin: -pin.y),
            sorted((target for target in targets if target.y > rail.y), key=lambda pin: pin.y),
        ):
            node = rail
            for target in side:
                if target.y != node.y:
                    node = await self.go(node, y=target.y)
                await self.join(node, target)

    async def columns(self, rail: Pin, *targets: Pin) -> Pin:
        """Follow a horizontal rail, and take a wire from it up or down to each target, in this order.

        Returns the last node, from where the rail can go on.
        """
        for target in targets:
            if target.x != rail.x:
                rail = await self.go(rail, x=target.x)
            await self.join(rail, target)
        return rail

    def rail(self, start: Pin) -> Rail:
        """Start a rail that is taken to several parts, one at a time."""
        return Rail(self, start)

    async def branch(self, rail: Pin, x: float, *targets: Pin) -> Pin:
        """Follow a horizontal rail to x, and from there go up and down to the row of each target.

        Returns the node on the rail, from where it can go on.
        """
        rail = await self.go(rail, x=x)
        await self.rows(rail, *targets)
        return rail

    async def rise(self, rail: Pin, x: float, *targets: Pin) -> None:
        """Take a rail to x and up, with a short curve from 48 below each target to it.

        That is for the last input of a chip whose other inputs come as curves from
        below: the nodes of a straight wire would be in their way.
        """
        node = await self.go(rail, x=x)
        for target in sorted(targets, key=lambda pin: -pin.y):
            node = await self.go(node, y=target.y + SHORTEST_WIRE)
            await self.join(node, target)

    async def both_values(self, source: Pin, x: float) -> "tuple[Pin, Pin]":
        """Turn a wire down at x into two rails: its opposite, 32 to the right of its value.

        Returns the pins where the rails of 0 and 1 start, in this order, so that
        rails[bit] is the one that is on when the source has the value of bit.
        """
        node = await self.go(source, x=x)
        inverter = await self.gate("Not", x, source.y + 32, angle=90)
        await self.join(node, inverter.ins[0])
        return inverter.out, node

    # ---- Words ----

    async def text(self, words: str, x: float, y: float, *, style: str = "Normal", width: float = -1) -> None:
        """Write words whose top left corner is at this place. They wrap at width."""
        await self._create("Text", x, y - TEXT_OFFSET, words, text_style=style, text_width=width)

    async def notes(self, x: float, y: float, *blocks: str, width: float = 0) -> None:
        """Write one text made of headings, lists, tables and paragraphs. Its top left corner is at this place.

        The blocks are what heading, steps, points and table give. Any other words are a
        paragraph. The words wrap at width; with 0, the app chooses it. In all of them, <b> makes
        a name bold, and & and < are written as &amp; and &lt;, because the app gets the text
        as HTML.
        """
        await self._create("Text", x, y - TEXT_OFFSET, "", text_html=page(*blocks), text_width=width)

    async def title(self, title: str, words: str) -> None:
        """Write the title of the circuit at the top left, and what it does under it."""
        await self.text(title, 0, 0, style="Title")
        await self.text(words, 0, 52)

    async def frame(self, title: str, x: float, y: float, width: float, height: float, color: str = "Blue") -> None:
        """Draw a frame around parts that work together. Its title is over the middle of its top side.

        Blue is for logic, Green for memory and results, and Orange and Purple for
        the rest.
        """
        await self._create("Frame", x, y, title, frame_width=width, frame_height=height, color=color)

    async def arrow(self, x1: float, y1: float, x2: float, y2: float, label: str = "") -> None:
        """Draw an arrow from one place to another."""
        await self._create("Arrow", x1, y1, label, arrow_start_x=x1, arrow_start_y=y1, arrow_end_x=x2, arrow_end_y=y2)

    # ---- The file ----

    async def save(self, component: str) -> None:
        """Check the pins, and save the circuit as a component."""
        for side, pins in (("input", self.input_pins), ("output", self.output_pins)):
            problem = pin_problem(pins)
            if problem is not None:
                raise DrawingError(f"the {side} pins are wrong: {problem}")

        filename = str(COMPONENTS_DIR / f"{component}.panda")
        # On Windows, a file that was just written can be locked for a moment by a virus
        # scanner or the search indexer, and cannot be replaced until they are done.
        for attempts_left in reversed(range(6 if sys.platform == "win32" else 1)):
            try:
                await self.request("save_circuit", f"save {component}", filename=filename)
                return
            except DrawingError:
                if attempts_left == 0:
                    raise
                await asyncio.sleep(1)


async def _run(component: str, draw: Callable[[Drawing], Awaitable[None]]) -> int:
    mcp = MCPInfrastructure(enable_validation=True, verbose=False)
    try:
        if not await mcp.start_mcp():
            print("❌ The app did not start")
            return 1
        drawing = Drawing(mcp)
        await drawing.request("new_circuit", "new circuit")
        await draw(drawing)
        await drawing.save(component)
    except DrawingError as error:
        print(f"❌ {component}: {error}")
        return 1
    finally:
        await mcp.stop_mcp()
    print(f"✅ Saved {component}")
    return 0


def run(component: str, draw: Callable[[Drawing], Awaitable[None]]) -> None:
    """Draw a circuit, save it as a component, and exit with 1 if anything fails."""
    sys.exit(asyncio.run(_run(component, draw)))
