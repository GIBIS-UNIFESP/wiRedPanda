#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
IC Builder Base Module

Provides common functionality for all IC generator scripts.
Contains base classes and utility functions used across IC builders.

Dependencies:
  - beartype>=0.15.0: Runtime type validation (required)
  - pydantic>=2.4.0: Data validation via mcp_infrastructure (required)
  - jsonschema>=4.17.0: JSON Schema validation via mcp_infrastructure (required)

  Install: pip install -r requirements.txt
  Or set: PYTHONPATH=/path/to/wiredpanda/MCP/Client:$PYTHONPATH
"""

import asyncio
import re
import sys
from collections.abc import Awaitable, Callable
from dataclasses import dataclass
from pathlib import Path
from typing import Any

from beartype import beartype
from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING

try:
    from mcp_client.mcp_infrastructure import MCPInfrastructure
except ImportError:
    # MCP/Client is not on sys.path yet. Prefer setting PYTHONPATH before
    # invoking generator scripts (run_all_generators.py does this automatically).
    # This fallback supports ad-hoc standalone invocation without any env setup.
    _mcp_root = Path(__file__).resolve().parents[4]  # Tests/Integration/IC/Generators → root
    _mcp_client = _mcp_root / "MCP" / "Client"
    if not _mcp_client.is_dir():
        raise ImportError(
            f"Cannot locate MCP/Client at {_mcp_client}\n"
            f"Expected structure: .../MCP/Client/mcp_client/mcp_infrastructure.py\n"
            f"Set PYTHONPATH manually: export PYTHONPATH={_mcp_client}:$PYTHONPATH"
        ) from None
    sys.path.insert(0, str(_mcp_client))
    del _mcp_client, _mcp_root
    from mcp_client.mcp_infrastructure import MCPInfrastructure

# Output directory for all IC components
IC_COMPONENTS_DIR = Path(__file__).parent.parent / "Components"
IC_COMPONENTS_DIR.mkdir(parents=True, exist_ok=True)

# Seconds to wait for one reply. Embedding a large IC loads all of its nested
# circuits, which takes far longer than the client's default in a debug or
# sanitizer build.
COMMAND_TIMEOUT = 120.0

# Elements that become pins when a circuit is used as an IC. InputVcc and
# InputGnd do not: they stay inside.
INPUT_PIN_TYPES = ("InputSwitch", "Clock")
OUTPUT_PIN_TYPES = ("Led",)

# A pin is named "Enable", "Q_bar" or, for a bit of a bus, "DataIn[0]".
PIN_NAME = re.compile(r"(?P<name>[A-Z][A-Za-z0-9]*(_bar)?)(\[(?P<bit>\d+)\])?")

# Labels longer than this do not fit in one horizontal step.
MAX_LABEL_IN_ONE_STEP = 11


def bus(name: str, width: int) -> "list[str]":
    """Names of the bits of a bus, lowest first: bus("A", 2) is A[0], A[1]."""
    return [f"{name}[{bit}]" for bit in range(width)]


def pin_problem(pins: "list[tuple[float, float, str]]") -> "str | None":
    """Say what is wrong with the names or the order of the pins on one side of an IC.

    pins holds the (y, x, label) of each switch or LED. The app orders the pins
    of an IC by those positions, top to bottom and then left to right, so the
    bits of a bus are only together and in order on the chip if they were placed
    that way.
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
class ElementHandle:
    """A placed element or IC, and its size on the canvas as the app measures it.

    Elements with many ports, such as a Mux or an IC, are taller than one step.
    """

    element_id: int
    width: float
    height: float


@dataclass(frozen=True)
class IcRow:
    """ICs placed side by side, and the space around them.

    A row of switches or gates at ``above`` clears the ICs, and so does one at
    ``below`` or a column at ``right``.
    """

    ids: "list[int]"
    above: float
    below: float
    right: float


class ICBuilderBase:
    """Base class for IC component builders using MCP infrastructure"""

    @beartype
    def __init__(self, mcp: MCPInfrastructure, verbose: bool = True) -> None:
        self.mcp = mcp
        self.verbose = verbose
        self.component_name = ""
        self.element_count = 0
        self.connection_count = 0
        self.input_pins: list[tuple[float, float, str]] = []
        self.output_pins: list[tuple[float, float, str]] = []

    @beartype
    async def log(self, message: str) -> None:
        """Log a progress message. Suppressed when verbose=False."""
        if self.verbose:
            print(message)

    def log_error(self, operation: str, detail: Any = None) -> None:
        """Say which operation failed and why. Always prints, regardless of verbose."""
        reason = detail.get("message", detail) if isinstance(detail, dict) else detail
        print(f"❌ {operation} [{self.component_name}]" + (f": {reason}" if reason else ""))

    async def begin_build(self, component_name: str) -> None:
        """Initialise builder state and log the start of a build."""
        self.component_name = component_name
        self.element_count = 0
        self.connection_count = 0
        self.input_pins = []
        self.output_pins = []
        await self.log(f"🔧 Creating {component_name} IC...")

    async def request(self, command: str, operation: str, **parameters: Any) -> "dict[str, Any] | None":
        """Send a command to the app. Returns its result, or None on failure.

        operation says what the command is for, in the error message.
        """
        response = await self.mcp.send_command(command, parameters, timeout=COMMAND_TIMEOUT)
        if not response.success:
            self.log_error(operation, response.error)
            return None
        return response.result or {}

    async def create_new_circuit(self) -> bool:
        """Create a new circuit. Returns True on success."""
        return await self.request("new_circuit", "create new circuit") is not None

    async def create_element_with_size(
        self, elem_type: str, x: float, y: float, label: str = ""
    ) -> "ElementHandle | None":
        """Create a graphic element. Returns its id and its real size, or None on failure.

        For elements whose neighbors have to be placed clear of them. Most do not
        need that: see create_element.
        """
        result = await self.request(
            "create_element", f"create {elem_type} '{label}'", type=elem_type, x=x, y=y, label=label
        )
        if result is None:
            return None
        self.element_count += 1
        if elem_type in INPUT_PIN_TYPES:
            self.input_pins.append((y, x, label))
        elif elem_type in OUTPUT_PIN_TYPES:
            self.output_pins.append((y, x, label))
        return ElementHandle(result["element_id"], result["width"], result["height"])

    async def create_element(self, elem_type: str, x: float, y: float, label: str = "") -> "int | None":
        """Create a graphic element. Returns its id, or None on failure."""
        handle = await self.create_element_with_size(elem_type, x, y, label)
        return None if handle is None else handle.element_id

    async def create_high_input(self, x: float, y: float, label: str) -> "int | None":
        """Create an InputSwitch that is saved on.

        The saved state is what an unconnected IC input reads, so this gives
        active-low and carry-like inputs a harmless default.
        """
        switch_id = await self.create_element("InputSwitch", x, y, label)
        if switch_id is None:
            return None
        result = await self.request("set_input_value", f"default {label} high", element_id=switch_id, value=True)
        return None if result is None else switch_id

    async def create_elements(self, elements: "list[tuple[str, float, float, str]]") -> "list[int] | None":
        """Create one element per (type, x, y, label). Returns their ids, or None on failure."""
        ids = []
        for elem_type, x, y, label in elements:
            element_id = await self.create_element(elem_type, x, y, label)
            if element_id is None:
                return None
            ids.append(element_id)
        return ids

    async def create_column(self, elem_type: str, x: float, y: float, labels: "list[str]") -> "list[int] | None":
        """Create one element per label, top to bottom. Returns their ids, or None on failure."""
        return await self.create_elements(
            [(elem_type, x, y + (row * VERTICAL_STAGE_SPACING), label) for row, label in enumerate(labels)]
        )

    async def create_rows(self, elem_type: str, x: float, y: float, rows: "list[list[str]]") -> "dict[str, int] | None":
        """Create one row of elements per list of labels, top to bottom.

        Used for the inputs and the outputs of an IC: one bus per row gives pins
        in the order of the rows. Returns the ids by label, or None on failure.
        """
        elements = []
        for row, labels in enumerate(rows):
            wide = max(len(label) for label in labels) > MAX_LABEL_IN_ONE_STEP
            step = (1.5 if wide else 1) * HORIZONTAL_GATE_SPACING
            for column, label in enumerate(labels):
                elements.append((elem_type, x + (column * step), y + (row * VERTICAL_STAGE_SPACING), label))
        ids = await self.create_elements(elements)
        if ids is None:
            return None
        return dict(zip((label for *_, label in elements), ids, strict=True))

    async def create_clocked_inputs(self, x: float, y: float, rows: "list[list[str]]") -> "dict[str, int] | None":
        """Like create_rows for inputs, below a first row with a running Clock and Reset.

        For the circuits that are also opened on their own, where the clock is a
        clock and not a switch.
        """
        clock_id = await self.create_element("Clock", x, y, "Clock")
        reset_id = await self.create_element("InputSwitch", x + HORIZONTAL_GATE_SPACING, y, "Reset")
        ids = await self.create_rows("InputSwitch", x, y + VERTICAL_STAGE_SPACING, rows)
        if clock_id is None or reset_id is None or ids is None:
            return None
        return {"Clock": clock_id, "Reset": reset_id, **ids}

    async def resize_input(self, element_id: int, size: int) -> "ElementHandle | None":
        """Change the number of inputs of an element. Returns its new size, or None on failure.

        An element grows with its inputs, so the size it was created with is no
        longer valid.
        """
        result = await self.request(
            "change_input_size", f"resize input of element {element_id} to {size}", element_id=element_id, size=size
        )
        return None if result is None else ElementHandle(element_id, result["width"], result["height"])

    async def instantiate_ic_with_size(
        self, component: str, x: float, y: float, label: str = ""
    ) -> "ElementHandle | None":
        """Place an IC component by name (e.g. "level1_d_flip_flop").

        Returns its id and its real size, which grows with its number of pins, or
        None on failure. See instantiate_ic for when the size does not matter.
        """
        ic_path = IC_COMPONENTS_DIR / component
        if not ic_path.with_suffix(".panda").exists():
            self.log_error(f"Missing dependency: {component}.panda (run its generator first)")
            return None
        result = await self.request(
            "instantiate_ic", f"instantiate IC '{label}' ({component})", ic_name=str(ic_path), x=x, y=y, label=label
        )
        if result is None:
            return None
        self.element_count += 1
        return ElementHandle(result["element_id"], result["width"], result["height"])

    async def instantiate_ic(self, component: str, x: float, y: float, label: str = "") -> "int | None":
        """Place an IC component by name. Returns its id, or None on failure."""
        handle = await self.instantiate_ic_with_size(component, x, y, label)
        return None if handle is None else handle.element_id

    async def create_ic_row(self, x: float, y: float, ics: "list[tuple[str, str]]") -> "IcRow | None":
        """Place (component, label) ICs from left to right, clear of each other.

        An IC grows up and down from y with its number of pins, so rows above
        and below it have to be placed from the returned positions.
        """
        ids = []
        tallest = 0.0
        for component, label in ics:
            handle = await self.instantiate_ic_with_size(component, x, y, label)
            if handle is None:
                return None
            ids.append(handle.element_id)
            tallest = max(tallest, handle.height)
            x += max(2 * HORIZONTAL_GATE_SPACING, handle.width + HORIZONTAL_GATE_SPACING)
        # An IC's label is written sideways and hangs below its body.
        return IcRow(
            ids, y - (tallest / 2) - VERTICAL_STAGE_SPACING, y + (tallest / 2) + (2 * VERTICAL_STAGE_SPACING), x
        )

    async def connect(
        self,
        source_id: int,
        target_id: int,
        source_port: int = 0,
        target_port: int = 0,
        source_port_label: "str | None" = None,
        target_port_label: "str | None" = None,
    ) -> bool:
        """Connect an output of an element to an input of another. Returns True on success.

        On each side, the port is the one with the label if there is one, and the
        one with the index otherwise.
        """
        source = source_port if source_port_label is None else source_port_label
        target = target_port if target_port_label is None else target_port_label
        ports = {
            "source_port" if source_port_label is None else "source_port_label": source,
            "target_port" if target_port_label is None else "target_port_label": target,
        }
        result = await self.request(
            "connect_elements",
            f"connect {source_id}:{source} to {target_id}:{target}",
            source_id=source_id,
            target_id=target_id,
            **ports,
        )
        if result is None:
            return False
        self.connection_count += 1
        return True

    async def connect_all(self, *connections: tuple) -> bool:
        """Make several (source, target) connections, stopping at the first failure.

        Each side is an element id, meaning its port 0, or an (id, port) pair
        whose port is a label or an index.
        """
        for source, target in connections:
            source_id, source_port = source if isinstance(source, tuple) else (source, 0)
            target_id, target_port = target if isinstance(target, tuple) else (target, 0)
            ports: dict = {}
            for side, port in (("source", source_port), ("target", target_port)):
                ports[f"{side}_port_label" if isinstance(port, str) else f"{side}_port"] = port
            if not await self.connect(source_id, target_id, **ports):
                return False
        return True

    async def save_component(self, component: str) -> bool:
        """Check the pins and save the circuit as the file of an IC component (e.g. "level1_d_flip_flop")."""
        for side, pins in (("input", self.input_pins), ("output", self.output_pins)):
            problem = pin_problem(pins)
            if problem is not None:
                self.log_error(f"check the {side} pins", problem)
                return False

        filename = str(IC_COMPONENTS_DIR / f"{component}.panda")
        response = await self.mcp.send_command("save_circuit", {"filename": filename}, timeout=COMMAND_TIMEOUT)
        # On Windows, a file that was just written can be locked for a moment by a virus
        # scanner or the search indexer, and cannot be replaced until they are done.
        for _attempt in range(5 if sys.platform == "win32" else 0):
            if response.success:
                break
            await asyncio.sleep(1)
            response = await self.mcp.send_command("save_circuit", {"filename": filename}, timeout=COMMAND_TIMEOUT)
        if not response.success:
            self.log_error("save IC", response.error)
            return False
        await self.log(f"✅ Saved {component} ({self.element_count} elements, {self.connection_count} connections)")
        return True


@beartype
async def run_ic_builder(builder_func: Callable[[MCPInfrastructure], Awaitable[bool]], ic_name: str) -> int:
    """
    Common main entry point for IC builder scripts.

    Args:
        builder_func: Async function that takes MCPInfrastructure and creates the IC
        ic_name: Name of the IC being created (for display)

    Returns:
        Exit code (0 for success, 1 for failure)
    """
    mcp = MCPInfrastructure(enable_validation=True, verbose=False)
    exit_code = 1

    try:
        print(f"🚀 Starting MCP process for {ic_name}...")
        if not await mcp.start_mcp():
            print("❌ Failed to start MCP process")
        elif not await builder_func(mcp):
            print(f"❌ Failed to create {ic_name}")
        else:
            print(f"\n✨ {ic_name} generation complete!")
            exit_code = 0
    finally:
        print("🛑 Stopping MCP process...")
        await mcp.stop_mcp()

    return exit_code
