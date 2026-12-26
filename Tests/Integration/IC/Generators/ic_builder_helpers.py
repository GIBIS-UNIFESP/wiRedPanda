#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Shared parametrised IC builder classes.

Each class builds the ICs that only differ in size or in a detail. The generator
scripts pass the constructor arguments.
"""

from element_spacing import HORIZONTAL_GATE_SPACING, VERTICAL_STAGE_SPACING
from ic_builder_base import ICBuilderBase, IcRow, bus


class DecoderBuilder(ICBuilderBase):
    """Binary decoder: the output whose number is on the address inputs is 1.

    Enable (active high, 1 when unconnected) turns all outputs off when it is 0.
    """

    def __init__(self, mcp, address_bits: int, verbose: bool = True) -> None:
        super().__init__(mcp, verbose)
        self.address_bits = address_bits

    async def create(self) -> bool:
        """Create a binary decoder IC."""
        width = self.address_bits
        num_outputs = 2**width
        await self.begin_build(f"Decoder {width}-to-{num_outputs}")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        # The AND gates and the LEDs are grids of 4 per row.
        grid_x = x + (2 * HORIZONTAL_GATE_SPACING)
        output_x = grid_x + (4 * HORIZONTAL_GATE_SPACING)
        # Below the address and the grid, whichever is taller, so that Enable is the last pin.
        enable_y = y + (max(width, num_outputs // 4) * VERTICAL_STAGE_SPACING)

        address = await self.create_column("InputSwitch", x, y, bus("Addr", width))
        inverted = await self.create_column(
            "Not", x + HORIZONTAL_GATE_SPACING, y, [f"not_addr{bit}" for bit in range(width)]
        )
        enable_id = await self.create_high_input(grid_x + (1.5 * HORIZONTAL_GATE_SPACING), enable_y, "Enable")
        if address is None or inverted is None or enable_id is None:
            return False
        for bit in range(width):
            if not await self.connect(address[bit], inverted[bit]):
                return False

        for number in range(num_outputs):
            column_x = (number % 4) * HORIZONTAL_GATE_SPACING
            row_y = y + ((number // 4) * VERTICAL_STAGE_SPACING)
            gate_id = await self.create_element("And", grid_x + column_x, row_y, f"and{number}")
            led_id = await self.create_element("Led", output_x + column_x, row_y, f"Out[{number}]")
            if gate_id is None or led_id is None or await self.resize_input(gate_id, width + 1) is None:
                return False
            for bit in range(width):
                source_id = address[bit] if number & (1 << bit) else inverted[bit]
                if not await self.connect(source_id, gate_id, target_port=bit):
                    return False
            if not await self.connect_all((enable_id, (gate_id, width)), (gate_id, led_id)):
                return False

        return await self.save_component(f"level2_decoder_{width}to{num_outputs}")


class MuxTreeBuilder(ICBuilderBase):
    """Base for storage arrays that read through a wide multiplexer (register files, RAM)."""

    async def build_read_mux_tree(
        self, sources: list[int], addr_lines: list[int], x: float, y: float, label_prefix: str
    ) -> tuple[int, float] | None:
        """Pick one of `sources` with `addr_lines` (lowest bit first).

        A Mux element has at most 8 data inputs, so more sources take a tree of
        them: the first level picks one of each group of 8, and the next ones pick
        among the groups. Returns the id of the last Mux and the height of the
        tree, which tells the caller where the next one fits.
        """
        level = 0
        total_span = 0.0
        while len(sources) > 1:
            bits_this_level = min(len(addr_lines), 3)
            group_size = 1 << bits_this_level
            level_x = x + level * (2 * HORIZONTAL_GATE_SPACING)
            next_sources = []
            row_spacing = VERTICAL_STAGE_SPACING
            group_y = y
            num_groups = 0
            for group_idx, start in enumerate(range(0, len(sources), group_size)):
                group = sources[start : start + group_size]
                mux_label = f"{label_prefix}_L{level}_{group_idx}"
                mux_handle = await self.create_element_with_size("Mux", level_x, group_y, mux_label)
                if mux_handle is None:
                    return None
                mux_id = mux_handle.element_id
                mux_height = mux_handle.height
                total_ports = len(group) + bits_this_level
                if total_ports > 3:  # a new Mux has 3: two data inputs and a select
                    resized = await self.resize_input(mux_id, total_ports)
                    if resized is None:
                        self.log_error(f"Failed to size {mux_label}")
                        return None
                    mux_height = resized.height
                if group_idx == 0:
                    row_spacing = max(VERTICAL_STAGE_SPACING, mux_height)
                for i, src_id in enumerate(group):
                    if not await self.connect(src_id, mux_id, target_port_label=f"In{i}"):
                        return None
                for i in range(bits_this_level):
                    if not await self.connect(addr_lines[i], mux_id, target_port=len(group) + i):
                        return None
                next_sources.append(mux_id)
                num_groups += 1
                group_y += row_spacing
            if level == 0:
                total_span = num_groups * row_spacing
            sources = next_sources
            addr_lines = addr_lines[bits_this_level:]
            level += 1
        return sources[0], max(total_span, VERTICAL_STAGE_SPACING)


class OneBitRamBuilder(ICBuilderBase):
    """Memory with words of one bit, made of a decoder, a cell per word and a multiplexer."""

    def __init__(
        self, mcp, name: str, address_bits: int, decoder_name: str, mux_name: str, verbose: bool = True
    ) -> None:
        # The names are literals of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        super().__init__(mcp, verbose)
        self.name = name
        self.address_bits = address_bits
        self.decoder_name = decoder_name
        self.mux_name = mux_name

    async def create(self) -> bool:
        """Create the memory IC."""
        words = 2**self.address_bits
        await self.begin_build(f"RAM {words}x1")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        address = bus("Address", self.address_bits)
        input_ids = await self.create_column("InputSwitch", x, y, [*address, "DataIn", "WriteEnable", "Clock", "Reset"])
        decoder_id = await self.instantiate_ic(
            self.decoder_name, x + (2 * HORIZONTAL_GATE_SPACING), y + (3 * VERTICAL_STAGE_SPACING), "WriteDecoder"
        )
        # Reset is active HIGH, and the ~Clear of the flip-flops is active LOW
        not_reset_id = await self.create_element(
            "Not",
            x + HORIZONTAL_GATE_SPACING,
            y + ((self.address_bits + 3) * VERTICAL_STAGE_SPACING),
            "not_reset",
        )
        cells_x = x + (4 * HORIZONTAL_GATE_SPACING)
        muxes = await self.create_column("Mux", cells_x, y, [f"write_mux{word}" for word in range(words)])
        cells = await self.create_column(
            "DFlipFlop", cells_x + (1.5 * HORIZONTAL_GATE_SPACING), y, [f"word{word}" for word in range(words)]
        )
        read_x = cells_x + (3.5 * HORIZONTAL_GATE_SPACING)
        read_y = y + (2 * VERTICAL_STAGE_SPACING)
        read_id = await self.instantiate_ic(self.mux_name, read_x, read_y, "ReadMux")
        output_id = await self.create_element("Led", read_x + (2 * HORIZONTAL_GATE_SPACING), read_y, "DataOut")
        if input_ids is None or decoder_id is None or not_reset_id is None:
            return False
        if muxes is None or cells is None or read_id is None or output_id is None:
            return False
        *address_ids, data_in_id, write_enable_id, clock_id, reset_id = input_ids

        if not await self.connect_all(
            (write_enable_id, (decoder_id, "Enable")),
            (reset_id, not_reset_id),
            ((read_id, "Out"), output_id),
        ):
            return False
        for bit, address_id in enumerate(address_ids):
            if not await self.connect_all(
                (address_id, (decoder_id, f"Addr[{bit}]")), (address_id, (read_id, f"Sel[{bit}]"))
            ):
                return False
        for word in range(words):
            if not await self.connect_all(
                ((cells[word], "Q"), (muxes[word], "In0")),
                (data_in_id, (muxes[word], "In1")),
                ((decoder_id, f"Out[{word}]"), (muxes[word], "S0")),
                (muxes[word], (cells[word], "Data")),
                (clock_id, (cells[word], "Clock")),
                (not_reset_id, (cells[word], "~Clear")),
                ((cells[word], "Q"), (read_id, f"Data[{word}]")),
            ):
                return False

        return await self.save_component(self.name)


class RegisterFileBuilder(MuxTreeBuilder):
    """Register file: registers with one write port and one or two read ports.

    A register file with one read port has no ReadAddr2 and no ReadData2.
    """

    def __init__(
        self,
        mcp,
        num_registers: int,
        data_width: int,
        address_bits: int,
        decoder_name: str,
        level: int = 5,
        num_read_ports: int = 2,
        verbose: bool = True,
    ) -> None:
        # decoder_name is a literal of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        expected_decoder_name = f"level2_decoder_{address_bits}to{num_registers}"
        if decoder_name != expected_decoder_name:
            raise ValueError(
                f"decoder_name={decoder_name!r} does not match the expected "
                f"{expected_decoder_name!r} for address_bits={address_bits}, "
                f"num_registers={num_registers}"
            )

        super().__init__(mcp, verbose)
        self.num_registers = num_registers
        self.data_width = data_width
        self.address_bits = address_bits
        self.level = level
        self.num_read_ports = num_read_ports
        self.decoder_name = decoder_name

    async def create(self) -> bool:
        """Create a register file IC."""
        num_registers = self.num_registers
        data_width = self.data_width
        address_bits = self.address_bits
        display = f"Register File {num_registers}×{data_width}"
        # Level 5 and level 6 both have an 8x8 register file. They are the same circuit.
        output_name = f"level{self.level}_register_file_{num_registers}x{data_width}"
        decoder_name = self.decoder_name

        await self.begin_build(display)
        if not await self.create_new_circuit():
            return False

        input_x_start = 50.0
        write_addr_y = 100.0
        read_addr1_y = write_addr_y + VERTICAL_STAGE_SPACING
        read_addr2_y = read_addr1_y + VERTICAL_STAGE_SPACING
        data_in_y = read_addr2_y + VERTICAL_STAGE_SPACING
        control_y = data_in_y + VERTICAL_STAGE_SPACING

        # The columns, from left to right: inputs, decoder, write gates, hold
        # multiplexers, storage, read multiplexers and outputs. The labels of all
        # but the first gates are wider than one step on some platforms.
        wide_step = HORIZONTAL_GATE_SPACING + 32
        two_digits = num_registers >= 10 or data_width >= 10
        input_col_spacing = wide_step
        decoder_x = input_x_start + (max(address_bits, data_width) * input_col_spacing)
        # The write gates are two per row.
        write_gates_x = decoder_x + HORIZONTAL_GATE_SPACING
        write_gate_col_spacing = wide_step if num_registers >= 10 else HORIZONTAL_GATE_SPACING
        # "holdMux[31][15]" needs even more room than "holdMux[7][7]".
        hold_mux_col_spacing = wide_step + (16 if two_digits else 0)
        storage_col_spacing = hold_mux_col_spacing
        mux_x = write_gates_x + (2 * write_gate_col_spacing)
        storage_x = mux_x + (data_width * hold_mux_col_spacing)
        read_mux_x = storage_x + (data_width * storage_col_spacing)
        # One tree of multiplexers per read port. Each of its levels decodes 3
        # address bits and is two steps wide.
        read_mux_levels = -(-address_bits // 3)
        output_x = read_mux_x + (self.num_read_ports * read_mux_levels * 2 * HORIZONTAL_GATE_SPACING)
        output_col_spacing = wide_step

        write_addr = []
        for i in range(address_bits):
            elem_id = await self.create_element(
                "InputSwitch", input_x_start + i * input_col_spacing, write_addr_y, f"WriteAddr[{i}]"
            )
            if elem_id is None:
                return False
            write_addr.append(elem_id)

        read_addr_1 = []
        for i in range(address_bits):
            elem_id = await self.create_element(
                "InputSwitch", input_x_start + i * input_col_spacing, read_addr1_y, f"ReadAddr1[{i}]"
            )
            if elem_id is None:
                return False
            read_addr_1.append(elem_id)

        read_addr_2 = []
        if self.num_read_ports == 2:
            for i in range(address_bits):
                elem_id = await self.create_element(
                    "InputSwitch", input_x_start + i * input_col_spacing, read_addr2_y, f"ReadAddr2[{i}]"
                )
                if elem_id is None:
                    return False
                read_addr_2.append(elem_id)

        data_in = []
        for i in range(data_width):
            elem_id = await self.create_element(
                "InputSwitch", input_x_start + i * input_col_spacing, data_in_y, f"DataIn[{i}]"
            )
            if elem_id is None:
                return False
            data_in.append(elem_id)

        write_enable = await self.create_element("InputSwitch", input_x_start, control_y, "WriteEnable")
        if write_enable is None:
            return False

        clock = await self.create_element("InputSwitch", input_x_start + HORIZONTAL_GATE_SPACING, control_y, "Clock")
        if clock is None:
            return False

        await self.log("  ✓ Created input switches")

        read_data_1 = []
        for i in range(data_width):
            elem_id = await self.create_element(
                "Led", output_x + i * output_col_spacing, read_addr1_y, f"ReadData1[{i}]"
            )
            if elem_id is None:
                return False
            read_data_1.append(elem_id)

        read_data_2 = []
        if self.num_read_ports == 2:
            for i in range(data_width):
                elem_id = await self.create_element(
                    "Led", output_x + i * output_col_spacing, read_addr2_y, f"ReadData2[{i}]"
                )
                if elem_id is None:
                    return False
                read_data_2.append(elem_id)

        await self.log("  ✓ Created output LEDs")

        decoder_ic = await self.instantiate_ic(decoder_name, decoder_x, write_addr_y, "Write_Decoder")
        if decoder_ic is None:
            return False

        for i in range(address_bits):
            if not await self.connect(write_addr[i], decoder_ic, target_port_label=f"Addr[{i}]"):
                return False

        await self.log("  ✓ Instantiated write decoder IC")

        write_gates = []
        for reg_idx in range(num_registers):
            gate_id = await self.create_element(
                "And",
                write_gates_x + (reg_idx % 2) * write_gate_col_spacing,
                write_addr_y + (reg_idx // 2) * VERTICAL_STAGE_SPACING,
                f"writeGate[{reg_idx}]",
            )
            if gate_id is None:
                return False
            write_gates.append(gate_id)
            if not await self.connect(decoder_ic, gate_id, source_port_label=f"Out[{reg_idx}]"):
                return False
            if not await self.connect(write_enable, gate_id, target_port=1):
                return False

        await self.log("  ✓ Created write gates")

        storage = []
        hold_muxes = []

        for reg_idx in range(num_registers):
            storage_row = []
            mux_row = []

            for bit_idx in range(data_width):
                ff_id = await self.create_element(
                    "DFlipFlop",
                    storage_x + bit_idx * storage_col_spacing,
                    write_addr_y + reg_idx * VERTICAL_STAGE_SPACING,
                    f"storage[{reg_idx}][{bit_idx}]",
                )
                if ff_id is None:
                    return False
                storage_row.append(ff_id)
                if not await self.connect(clock, ff_id, target_port_label="Clock"):
                    return False

            storage.append(storage_row)

            for bit_idx in range(data_width):
                mux_id = await self.create_element(
                    "Mux",
                    mux_x + bit_idx * hold_mux_col_spacing,
                    write_addr_y + reg_idx * VERTICAL_STAGE_SPACING,
                    f"holdMux[{reg_idx}][{bit_idx}]",
                )
                if mux_id is None:
                    return False
                mux_row.append(mux_id)

                if await self.resize_input(mux_id, 3) is None:
                    return False

                if not await self.connect(storage[reg_idx][bit_idx], mux_id, target_port_label="In0"):
                    return False
                if not await self.connect(data_in[bit_idx], mux_id, target_port_label="In1"):
                    return False
                if not await self.connect(write_gates[reg_idx], mux_id, target_port_label="S0"):
                    return False
                if not await self.connect(mux_id, storage[reg_idx][bit_idx], target_port_label="Data"):
                    return False

            hold_muxes.append(mux_row)

        await self.log("  ✓ Created storage array and hold muxes")

        # The first bit tells how tall a tree of read multiplexers is, and so how
        # far apart the bits have to be.
        read_mux_spacing = VERTICAL_STAGE_SPACING
        for bit_idx in range(data_width):
            bit_sources = [storage[reg_idx][bit_idx] for reg_idx in range(num_registers)]
            bit_y = read_addr1_y + bit_idx * read_mux_spacing

            result1 = await self.build_read_mux_tree(
                bit_sources, read_addr_1, read_mux_x, bit_y, f"readMux1[{bit_idx}]"
            )
            if result1 is None:
                return False
            read_mux1_id, span1 = result1
            if not await self.connect(read_mux1_id, read_data_1[bit_idx]):
                return False

            span2 = 0.0
            if self.num_read_ports == 2:
                result2 = await self.build_read_mux_tree(
                    bit_sources,
                    read_addr_2,
                    read_mux_x + (read_mux_levels * 2 * HORIZONTAL_GATE_SPACING),
                    bit_y,
                    f"readMux2[{bit_idx}]",
                )
                if result2 is None:
                    return False
                read_mux2_id, span2 = result2
                if not await self.connect(read_mux2_id, read_data_2[bit_idx]):
                    return False

            if bit_idx == 0:
                read_mux_spacing = max(VERTICAL_STAGE_SPACING, span1, span2)

        await self.log("  ✓ Created read multiplexers")

        return await self.save_component(output_name)


class BarrelShiftBuilder(ICBuilderBase):
    """4-bit barrel shifter or rotator.

    For each direction, one multiplexer moves the data by 1 place or not, and the
    next one by 2 places or not, so together they move it by 0 to 3. Direction
    picks one of the two results. A rotator fills the freed places with the bits
    that leave at the other end, and a shifter with zeros.
    """

    def __init__(self, mcp, is_rotator: bool, bus_mux_name: str, verbose: bool = True) -> None:
        # bus_mux_name is a literal of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        if bus_mux_name != "level4_bus_mux_4bit":
            raise ValueError(f"bus_mux_name={bus_mux_name!r} does not match the expected 'level4_bus_mux_4bit'")

        super().__init__(mcp, verbose)
        self.is_rotator = is_rotator
        self.bus_mux_name = bus_mux_name

    async def create(self) -> bool:
        """Create the barrel shifter or rotator IC."""
        await self.begin_build("Barrel Rotator" if self.is_rotator else "Barrel Shifter 4-bit")
        if not await self.create_new_circuit():
            return False

        amount = "RotateAmount" if self.is_rotator else "ShiftAmount"
        x = 50.0
        row = await self.create_ic_row(
            x, 0.0, [(self.bus_mux_name, name) for name in ("LeftBy1", "LeftBy2", "RightBy1", "RightBy2", "Direction")]
        )
        if row is None:
            return False
        left1_id, left2_id, right1_id, right2_id, direction_id = row.ids
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - (2 * VERTICAL_STAGE_SPACING),
            [bus("Data", 4), bus(amount, 2), ["Direction"]],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("Result", 4)])
        if inputs is None or outputs is None:
            return False
        gnd_id = None
        if not self.is_rotator:
            gnd_id = await self.create_element("InputGnd", row.right, 0.0, "Gnd")
            if gnd_id is None:
                return False

        for by1_id, by2_id, step in ((left1_id, left2_id, 1), (right1_id, right2_id, -1)):
            if not await self.connect_all(
                (inputs[f"{amount}[0]"], (by1_id, "Sel")), (inputs[f"{amount}[1]"], (by2_id, "Sel"))
            ):
                return False
            for bit in range(4):
                # The places that this bit comes from when the data moves
                from1, from2 = bit - step, bit - (2 * step)
                if self.is_rotator:
                    from1, from2 = from1 % 4, from2 % 4
                if not await self.connect_all(
                    (inputs[f"Data[{bit}]"], (by1_id, f"In0[{bit}]")),
                    (inputs[f"Data[{from1}]"] if from1 in range(4) else gnd_id, (by1_id, f"In1[{bit}]")),
                    ((by1_id, f"Out[{bit}]"), (by2_id, f"In0[{bit}]")),
                    ((by1_id, f"Out[{from2}]") if from2 in range(4) else gnd_id, (by2_id, f"In1[{bit}]")),
                ):
                    return False

        if not await self.connect(inputs["Direction"], direction_id, target_port_label="Sel"):
            return False
        for bit in range(4):
            if not await self.connect_all(
                ((left2_id, f"Out[{bit}]"), (direction_id, f"In0[{bit}]")),
                ((right2_id, f"Out[{bit}]"), (direction_id, f"In1[{bit}]")),
                ((direction_id, f"Out[{bit}]"), outputs[f"Result[{bit}]"]),
            ):
                return False

        return await self.save_component("level5_barrel_rotator" if self.is_rotator else "level5_barrel_shifter_4bit")


class CounterBuilder(ICBuilderBase):
    """4-bit up counter. mode: 'loadable' | 'modulo'.

    The binary and up/down counters have builders of their own.
    """

    def __init__(
        self,
        mcp,
        mode: str,
        dff_name: str,
        comparator_name: "str | None" = None,
        verbose: bool = True,
    ) -> None:
        # The names are literals of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        # comparator_name is only for "modulo" mode.
        if mode not in ("loadable", "modulo"):
            raise ValueError(f"Unknown counter mode: {mode!r}")
        if dff_name != "level1_d_flip_flop":
            raise ValueError(f"dff_name={dff_name!r} does not match the expected 'level1_d_flip_flop'")
        if mode == "modulo" and comparator_name != "level3_comparator_4bit":
            raise ValueError(
                f"comparator_name={comparator_name!r} does not match the expected 'level3_comparator_4bit'"
            )

        super().__init__(mcp, verbose)
        self.mode = mode
        self.dff_name = dff_name
        self.comparator_name = comparator_name

    async def _create_increment(self, x: float, y: float, ff_ids: list[int]) -> "list[int] | None":
        """Create Q + 1. Returns the elements that output its four bits."""
        q = [(ff_id, "Q") for ff_id in ff_ids]
        not_id = await self.create_element("Not", x + HORIZONTAL_GATE_SPACING, y, "next0")
        carries = await self.create_column("And", x, y + (2 * VERTICAL_STAGE_SPACING), ["carry2", "carry3"])
        xors = await self.create_column(
            "Xor", x + HORIZONTAL_GATE_SPACING, y + VERTICAL_STAGE_SPACING, ["next1", "next2", "next3"]
        )
        if not_id is None or carries is None or xors is None:
            return None
        if not await self.connect_all(
            (q[0], not_id),
            (q[0], carries[0]),
            (q[1], (carries[0], 1)),
            (carries[0], carries[1]),
            (q[2], (carries[1], 1)),
            (q[1], xors[0]),
            (q[0], (xors[0], 1)),
            (q[2], xors[1]),
            (carries[0], (xors[1], 1)),
            (q[3], xors[2]),
            (carries[1], (xors[2], 1)),
        ):
            return None
        return [not_id, *xors]

    async def _create_load(self, next_ids: list[int], x: float, y: float) -> "tuple[list[int], int] | None":
        """Create the parallel load. Returns the flip-flops' D sources and what drives their Clear."""
        input_x = 50.0
        load_id = await self.create_element("InputSwitch", input_x, y + VERTICAL_STAGE_SPACING, "Load")
        data_ids = await self.create_column("InputSwitch", input_x, y + (2 * VERTICAL_STAGE_SPACING), bus("Data", 4))
        mux_ids = await self.create_column("Mux", x, y, [f"load_mux{i}" for i in range(4)])
        vcc_id = await self.create_element("InputVcc", x, y + (5 * VERTICAL_STAGE_SPACING), "VccClear")
        if load_id is None or data_ids is None or mux_ids is None or vcc_id is None:
            return None
        for i in range(4):
            if not await self.connect_all(
                (next_ids[i], (mux_ids[i], "In0")), (data_ids[i], (mux_ids[i], "In1")), (load_id, (mux_ids[i], "S0"))
            ):
                return None
        return mux_ids, vcc_id

    async def _create_wrap(
        self, next_ids: list[int], ff_ids: list[int], x: float, y: float
    ) -> "tuple[list[int], int] | None":
        """Create the modulo wrap and Reset. Returns the flip-flops' D sources and what drives their Clear."""
        assert self.comparator_name is not None
        input_x = 50.0
        modulo_ids = await self.create_column("InputSwitch", input_x, y + VERTICAL_STAGE_SPACING, bus("Modulo", 4))
        reset_id = await self.create_element("InputSwitch", input_x, y + (5 * VERTICAL_STAGE_SPACING), "Reset")
        if modulo_ids is None or reset_id is None:
            return None

        # last = Modulo - 1, the highest count. Modulo 0 gives 15, so 0 means 16.
        logic_x = input_x + (1.5 * HORIZONTAL_GATE_SPACING)
        logic_y = y + (7 * VERTICAL_STAGE_SPACING)
        last0_id = await self.create_element("Not", logic_x + HORIZONTAL_GATE_SPACING, logic_y, "last0")
        or_ids = await self.create_column("Or", logic_x, logic_y + (2 * VERTICAL_STAGE_SPACING), ["or10", "or210"])
        xnor_ids = await self.create_column(
            "Xnor", logic_x + HORIZONTAL_GATE_SPACING, logic_y + VERTICAL_STAGE_SPACING, ["last1", "last2", "last3"]
        )
        if last0_id is None or or_ids is None or xnor_ids is None:
            return None
        if not await self.connect_all(
            (modulo_ids[0], last0_id),
            (modulo_ids[0], or_ids[0]),
            (modulo_ids[1], (or_ids[0], 1)),
            (or_ids[0], or_ids[1]),
            (modulo_ids[2], (or_ids[1], 1)),
            (modulo_ids[1], xnor_ids[0]),
            (modulo_ids[0], (xnor_ids[0], 1)),
            (modulo_ids[2], xnor_ids[1]),
            (or_ids[0], (xnor_ids[1], 1)),
            (modulo_ids[3], xnor_ids[2]),
            (or_ids[1], (xnor_ids[2], 1)),
        ):
            return None

        # Less = "Q < last": keep counting. Otherwise the next count is 0, also
        # when Q is beyond last because Modulo was lowered.
        comparator_x = logic_x + (2.5 * HORIZONTAL_GATE_SPACING)
        comparator_id = await self.instantiate_ic(self.comparator_name, comparator_x, logic_y, "Comparator")
        vcc_id = await self.create_element("InputVcc", logic_x, logic_y + (5 * VERTICAL_STAGE_SPACING), "VccEqual")
        gnd_id = await self.create_element(
            "InputGnd", logic_x + HORIZONTAL_GATE_SPACING, logic_y + (5 * VERTICAL_STAGE_SPACING), "GND"
        )
        overflow_not_id = await self.create_element(
            "Not", comparator_x + (2 * HORIZONTAL_GATE_SPACING), logic_y, "not_less"
        )
        overflow_id = await self.create_element(
            "Led", comparator_x + (3 * HORIZONTAL_GATE_SPACING), logic_y, "Overflow"
        )
        and_ids = await self.create_column("And", x, y, [f"wrap{i}" for i in range(4)])
        not_reset_id = await self.create_element("Not", x, y + (5 * VERTICAL_STAGE_SPACING), "NOT_Reset")
        if comparator_id is None or vcc_id is None or gnd_id is None:
            return None
        if overflow_not_id is None or overflow_id is None or and_ids is None or not_reset_id is None:
            return None
        last_ids = [last0_id, *xnor_ids]
        for i in range(4):
            if not await self.connect_all(
                ((ff_ids[i], "Q"), (comparator_id, f"A[{i}]")),
                (last_ids[i], (comparator_id, f"B[{i}]")),
                (next_ids[i], and_ids[i]),
                ((comparator_id, "Less"), (and_ids[i], 1)),
            ):
                return None
        if not await self.connect_all(
            (vcc_id, (comparator_id, "EqualIn")),
            (gnd_id, (comparator_id, "GreaterIn")),
            (gnd_id, (comparator_id, "LessIn")),
            ((comparator_id, "Less"), overflow_not_id),
            (overflow_not_id, overflow_id),
            (reset_id, not_reset_id),
        ):
            return None
        return and_ids, not_reset_id

    async def create(self) -> bool:
        """Create a 4-bit counter IC."""
        display = "4-bit Loadable Counter" if self.mode == "loadable" else "4-bit Modulo-N Counter"
        output_name = f"level5_{self.mode}_counter_4bit"
        await self.begin_build(display)
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        increment_x = x + (1.5 * HORIZONTAL_GATE_SPACING)
        select_x = increment_x + (2.5 * HORIZONTAL_GATE_SPACING)
        ff_x = select_x + (1.5 * HORIZONTAL_GATE_SPACING)

        clock_id = await self.create_element("InputSwitch", x, y, "Clock")
        if clock_id is None:
            return False
        ff_ids = []
        for i in range(4):
            ff_id = await self.instantiate_ic(self.dff_name, ff_x, y + (i * VERTICAL_STAGE_SPACING), f"FF{i}")
            if ff_id is None:
                return False
            ff_ids.append(ff_id)
        led_ids = await self.create_column("Led", ff_x + (1.5 * HORIZONTAL_GATE_SPACING), y, bus("Q", 4))
        vcc_id = await self.create_element("InputVcc", ff_x, y + (4.5 * VERTICAL_STAGE_SPACING), "Vcc")
        if led_ids is None or vcc_id is None:
            return False

        next_ids = await self._create_increment(increment_x, y, ff_ids)
        if next_ids is None:
            return False
        if self.mode == "loadable":
            selected = await self._create_load(next_ids, select_x, y)
        else:
            selected = await self._create_wrap(next_ids, ff_ids, select_x, y)
        if selected is None:
            return False
        d_ids, clear_id = selected

        for i in range(4):
            if not await self.connect_all(
                (d_ids[i], (ff_ids[i], "D")),
                (clock_id, (ff_ids[i], "Clock")),
                (vcc_id, (ff_ids[i], "Preset")),
                (clear_id, (ff_ids[i], "Clear")),
                ((ff_ids[i], "Q"), led_ids[i]),
            ):
                return False

        return await self.save_component(output_name)


class RippleAdderBuilder(ICBuilderBase):
    """Adder made of a chain of full adders: each one passes its carry to the next."""

    def __init__(self, mcp, name: str, full_adder_name: str, width: int, verbose: bool = True) -> None:
        # The names are literals of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        super().__init__(mcp, verbose)
        self.name = name
        self.full_adder_name = full_adder_name
        self.width = width

    async def create(self) -> bool:
        """Create the adder IC."""
        width = self.width
        await self.begin_build(f"{width}-bit Adder")
        if not await self.create_new_circuit():
            return False

        x, y = 50.0, 100.0
        adder_y = y + (3.5 * VERTICAL_STAGE_SPACING)
        inputs = await self.create_rows("InputSwitch", x, y, [bus("A", width), bus("B", width), ["CarryIn"]])
        outputs = await self.create_rows(
            "Led", x, adder_y + (2 * VERTICAL_STAGE_SPACING), [bus("Sum", width), ["CarryOut"]]
        )
        if inputs is None or outputs is None:
            return False

        carry: int | tuple[int, str] = inputs["CarryIn"]
        for bit in range(width):
            adder_id = await self.instantiate_ic(
                self.full_adder_name, x + (bit * HORIZONTAL_GATE_SPACING), adder_y, f"FA{bit}"
            )
            if adder_id is None:
                return False
            if not await self.connect_all(
                (inputs[f"A[{bit}]"], (adder_id, "A")),
                (inputs[f"B[{bit}]"], (adder_id, "B")),
                (carry, (adder_id, "CarryIn")),
                ((adder_id, "Sum"), outputs[f"Sum[{bit}]"]),
            ):
                return False
            carry = (adder_id, "CarryOut")
        if not await self.connect_all((carry, outputs["CarryOut"])):
            return False

        return await self.save_component(self.name)


class ProgramCounterBuilder(ICBuilderBase):
    """Program counter: a register that loads a value or counts up by one.

    The register is written when Load or Inc is on, and holds its value
    otherwise. What it is given is LoadValue when Load is on and PC + 1 when it
    is off, so Load wins over Inc.
    """

    def __init__(
        self, mcp, name: str, register_name: str, adder_name: str, bus_mux_name: str, width: int, verbose: bool = True
    ) -> None:
        # The names are literals of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        super().__init__(mcp, verbose)
        self.name = name
        self.register_name = register_name
        self.adder_name = adder_name
        self.bus_mux_name = bus_mux_name
        self.width = width

    async def create(self) -> bool:
        """Create the program counter IC."""
        width = self.width
        await self.begin_build(f"Program Counter {width}-bit")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        row = await self.create_ic_row(
            x,
            0.0,
            [(self.bus_mux_name, "LoadMux"), (self.register_name, "Register"), (self.adder_name, "PlusOne")],
        )
        if row is None:
            return False
        mux_id, register_id, adder_id = row.ids
        inputs = await self.create_rows(
            "InputSwitch",
            x,
            row.above - VERTICAL_STAGE_SPACING,
            [bus("LoadValue", width), ["Load", "Inc", "Reset", "Clock"]],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("PC", width), bus("PCPlus1", width)])
        write_id = await self.create_element("Or", row.right, 0.0, "load_or_inc")
        vcc_id = await self.create_element("InputVcc", row.right, VERTICAL_STAGE_SPACING, "Vcc")
        gnd_id = await self.create_element("InputGnd", row.right, 2 * VERTICAL_STAGE_SPACING, "Gnd")
        if inputs is None or outputs is None or write_id is None or vcc_id is None or gnd_id is None:
            return False

        if not await self.connect_all(
            (inputs["Load"], write_id),
            (inputs["Inc"], (write_id, 1)),
            (write_id, (register_id, "WriteEnable")),
            (inputs["Load"], (mux_id, "Sel")),
            (inputs["Clock"], (register_id, "Clock")),
            (inputs["Reset"], (register_id, "Reset")),
            (gnd_id, (adder_id, "CarryIn")),
        ):
            return False
        for bit in range(width):
            if not await self.connect_all(
                # PC + 1
                ((register_id, f"Q[{bit}]"), (adder_id, f"A[{bit}]")),
                (vcc_id if bit == 0 else gnd_id, (adder_id, f"B[{bit}]")),
                ((adder_id, f"Sum[{bit}]"), (mux_id, f"In0[{bit}]")),
                (inputs[f"LoadValue[{bit}]"], (mux_id, f"In1[{bit}]")),
                ((mux_id, f"Out[{bit}]"), (register_id, f"Data[{bit}]")),
                ((register_id, f"Q[{bit}]"), outputs[f"PC[{bit}]"]),
                ((adder_id, f"Sum[{bit}]"), outputs[f"PCPlus1[{bit}]"]),
            ):
                return False

        return await self.save_component(self.name)


class ComparatorBuilder(ICBuilderBase):
    """4-bit magnitude comparator. level=3 or 4 (output filename only differs)."""

    def __init__(self, mcp, level: int, verbose: bool = True) -> None:
        super().__init__(mcp, verbose)
        self.level = level

    async def create(self) -> bool:
        """Create the 4-bit Comparator IC."""
        output_name = f"level{self.level}_comparator_4bit"

        await self.begin_build("Comparator 4-bit")
        if not await self.create_new_circuit():
            return False

        input_x = 50.0
        not_x = input_x + HORIZONTAL_GATE_SPACING
        and_x = not_x + HORIZONTAL_GATE_SPACING
        # The labels of the cascade gates ("andCascadeGreater[2]") are wide: those
        # gates are two per row, two steps apart. The columns before them are 4 wide.
        cascade_col_spacing = 2 * HORIZONTAL_GATE_SPACING
        cascade_x = and_x + 4.5 * HORIZONTAL_GATE_SPACING
        or_x = cascade_x + 2 * cascade_col_spacing
        final_x = or_x + 2 * cascade_col_spacing
        output_x = final_x + HORIZONTAL_GATE_SPACING

        a_inputs = []
        for i in range(4):
            a_id = await self.create_element("InputSwitch", input_x, 100.0 + i * VERTICAL_STAGE_SPACING, f"A[{i}]")
            if a_id is None:
                return False
            a_inputs.append(a_id)

        b_inputs = []
        for i in range(4):
            b_id = await self.create_element(
                "InputSwitch", input_x, 100.0 + (4 + i) * VERTICAL_STAGE_SPACING, f"B[{i}]"
            )
            if b_id is None:
                return False
            b_inputs.append(b_id)

        await self.log("  ✓ Created inputs (A[0-3], B[0-3])")

        # Cascade inputs, as in the 74LS85: the outputs of the comparator of the
        # lower bits go here. Unconnected, they say that the lower bits are equal.
        # They are below the gates that use them, and below A and B so that they
        # are the last pins.
        gt_in = await self.create_element("InputSwitch", final_x, 100.0 + 8 * VERTICAL_STAGE_SPACING, "GreaterIn")
        if gt_in is None:
            return False
        eq_in = await self.create_high_input(final_x, 100.0 + 9 * VERTICAL_STAGE_SPACING, "EqualIn")
        if eq_in is None:
            return False
        lt_in = await self.create_element("InputSwitch", final_x, 100.0 + 10 * VERTICAL_STAGE_SPACING, "LessIn")
        if lt_in is None:
            return False
        await self.log("  ✓ Created cascade inputs (GreaterIn, EqualIn default high, LessIn)")

        not_a = []
        not_b = []
        for i in range(4):
            not_a_id = await self.create_element("Not", not_x, 100.0 + i * VERTICAL_STAGE_SPACING, f"notA[{i}]")
            if not_a_id is None:
                return False
            not_a.append(not_a_id)
            if not await self.connect(a_inputs[i], not_a_id):
                return False

            not_b_id = await self.create_element("Not", not_x, 100.0 + (4 + i) * VERTICAL_STAGE_SPACING, f"notB[{i}]")
            if not_b_id is None:
                return False
            not_b.append(not_b_id)
            if not await self.connect(b_inputs[i], not_b_id):
                return False

        await self.log("  ✓ Created NOT gates")

        xnor_gates = []
        and_greater = []
        and_less = []
        for i in range(4):
            xnor_id = await self.create_element(
                "Xnor",
                and_x + i * HORIZONTAL_GATE_SPACING,
                100.0 + i * VERTICAL_STAGE_SPACING,
                f"xnor[{i}]",
            )
            if xnor_id is None:
                return False
            xnor_gates.append(xnor_id)
            if not await self.connect(a_inputs[i], xnor_id):
                return False
            if not await self.connect(b_inputs[i], xnor_id, target_port=1):
                return False

            and_g_id = await self.create_element(
                "And",
                and_x + i * HORIZONTAL_GATE_SPACING,
                100.0 + (4 + i) * VERTICAL_STAGE_SPACING,
                f"andGreater[{i}]",
            )
            if and_g_id is None:
                return False
            and_greater.append(and_g_id)
            if not await self.connect(a_inputs[i], and_g_id):
                return False
            if not await self.connect(not_b[i], and_g_id, target_port=1):
                return False

            and_l_id = await self.create_element(
                "And",
                and_x + i * HORIZONTAL_GATE_SPACING,
                100.0 + (8 + i) * VERTICAL_STAGE_SPACING,
                f"andLess[{i}]",
            )
            if and_l_id is None:
                return False
            and_less.append(and_l_id)
            if not await self.connect(not_a[i], and_l_id):
                return False
            if not await self.connect(b_inputs[i], and_l_id, target_port=1):
                return False

        await self.log("  ✓ Created comparison gates (XNOR, AND Greater, AND Less)")

        and_equal = await self.create_element(
            "And", cascade_x + HORIZONTAL_GATE_SPACING, 100.0 + VERTICAL_STAGE_SPACING, "andEqual"
        )
        if and_equal is None:
            return False
        if await self.resize_input(and_equal, 4) is None:
            return False
        for i in range(4):
            if not await self.connect(xnor_gates[i], and_equal, target_port=i):
                return False
        await self.log("  ✓ Created equality cascade (4-input AND)")

        cascade_greater = [and_greater[0]]
        cascade_less = [and_less[0]]
        for i in range(1, 4):
            and_casc_g_id = await self.create_element(
                "And",
                cascade_x + (i % 2) * cascade_col_spacing,
                100.0 + (4 + (i // 2)) * VERTICAL_STAGE_SPACING,
                f"andCascadeGreater[{i}]",
            )
            if and_casc_g_id is None:
                return False
            if not await self.connect(xnor_gates[i], and_casc_g_id):
                return False
            if not await self.connect(cascade_greater[i - 1], and_casc_g_id, target_port=1):
                return False

            or_casc_g_id = await self.create_element(
                "Or",
                or_x + (i % 2) * cascade_col_spacing,
                100.0 + (4 + (i // 2)) * VERTICAL_STAGE_SPACING,
                f"orCascadeGreater[{i}]",
            )
            if or_casc_g_id is None:
                return False
            cascade_greater.append(or_casc_g_id)
            if not await self.connect(and_greater[i], or_casc_g_id):
                return False
            if not await self.connect(and_casc_g_id, or_casc_g_id, target_port=1):
                return False

            and_casc_l_id = await self.create_element(
                "And",
                cascade_x + (i % 2) * cascade_col_spacing,
                100.0 + (6 + (i // 2)) * VERTICAL_STAGE_SPACING,
                f"andCascadeLess[{i}]",
            )
            if and_casc_l_id is None:
                return False
            if not await self.connect(xnor_gates[i], and_casc_l_id):
                return False
            if not await self.connect(cascade_less[i - 1], and_casc_l_id, target_port=1):
                return False

            or_casc_l_id = await self.create_element(
                "Or",
                or_x + (i % 2) * cascade_col_spacing,
                100.0 + (6 + (i // 2)) * VERTICAL_STAGE_SPACING,
                f"orCascadeLess[{i}]",
            )
            if or_casc_l_id is None:
                return False
            cascade_less.append(or_casc_l_id)
            if not await self.connect(and_less[i], or_casc_l_id):
                return False
            if not await self.connect(and_casc_l_id, or_casc_l_id, target_port=1):
                return False

        await self.log("  ✓ Created cascade OR gates with proper comparison logic")

        # ========== 74LS85 cascade final stage ==========
        # eq_all = and_equal (all four bit-pairs equal):
        #   Greater = local-greater OR (eq_all AND GreaterIn)
        #   Less    = local-less    OR (eq_all AND LessIn)
        #   Equal   = eq_all AND EqualIn
        eq_gt_and = await self.create_element("And", final_x, 100.0 + 2 * VERTICAL_STAGE_SPACING, "eqAndGtIn")
        if eq_gt_and is None:
            return False
        if not await self.connect(and_equal, eq_gt_and):
            return False
        if not await self.connect(gt_in, eq_gt_and, target_port=1):
            return False

        greater_final = await self.create_element("Or", final_x, 100.0 + 3 * VERTICAL_STAGE_SPACING, "greaterFinal")
        if greater_final is None:
            return False
        if not await self.connect(cascade_greater[3], greater_final):
            return False
        if not await self.connect(eq_gt_and, greater_final, target_port=1):
            return False

        equal_final = await self.create_element("And", final_x, 100.0 + 5 * VERTICAL_STAGE_SPACING, "equalFinal")
        if equal_final is None:
            return False
        if not await self.connect(and_equal, equal_final):
            return False
        if not await self.connect(eq_in, equal_final, target_port=1):
            return False

        eq_lt_and = await self.create_element("And", final_x, 100.0 + 6 * VERTICAL_STAGE_SPACING, "eqAndLtIn")
        if eq_lt_and is None:
            return False
        if not await self.connect(and_equal, eq_lt_and):
            return False
        if not await self.connect(lt_in, eq_lt_and, target_port=1):
            return False

        less_final = await self.create_element("Or", final_x, 100.0 + 7 * VERTICAL_STAGE_SPACING, "lessFinal")
        if less_final is None:
            return False
        if not await self.connect(cascade_less[3], less_final):
            return False
        if not await self.connect(eq_lt_and, less_final, target_port=1):
            return False

        greater_led = await self.create_element("Led", output_x, 100.0 + 3 * VERTICAL_STAGE_SPACING, "Greater")
        if greater_led is None:
            return False
        if not await self.connect(greater_final, greater_led):
            return False

        equal_led = await self.create_element("Led", output_x, 100.0 + 5 * VERTICAL_STAGE_SPACING, "Equal")
        if equal_led is None:
            return False
        if not await self.connect(equal_final, equal_led):
            return False

        less_led = await self.create_element("Led", output_x, 100.0 + 7 * VERTICAL_STAGE_SPACING, "Less")
        if less_led is None:
            return False
        if not await self.connect(less_final, less_led):
            return False

        await self.log("  ✓ Created output LEDs")

        return await self.save_component(output_name)


class MuxNto1Builder(ICBuilderBase):
    """Multiplexer with 4 or 8 data inputs.

    Enable (active high, 1 when unconnected) forces the output to 0 when it is 0.
    """

    def __init__(self, mcp, data_inputs: int, verbose: bool = True) -> None:
        super().__init__(mcp, verbose)
        self.data_inputs = data_inputs

    async def create(self) -> bool:
        """Create an N-to-1 mux IC."""
        data_inputs = self.data_inputs
        select_bits = data_inputs.bit_length() - 1
        input_size = data_inputs + select_bits
        output_name = f"level2_mux_{data_inputs}to1"
        display = f"Multiplexer {data_inputs}-to-1"

        await self.begin_build(display)
        if not await self.create_new_circuit():
            return False

        input_x = 50.0
        input_y = 100.0

        data_ids = []
        for i in range(data_inputs):
            data_id = await self.create_element(
                "InputSwitch", input_x + (i * HORIZONTAL_GATE_SPACING), input_y, f"Data[{i}]"
            )
            if data_id is None:
                return False
            data_ids.append(data_id)
            await self.log(f"  ✓ Created Data[{i}] (id={data_id})")

        select_row_y = input_y + VERTICAL_STAGE_SPACING
        select_ids = []
        for i in range(select_bits):
            sel_id = await self.create_element(
                "InputSwitch", input_x + (i * HORIZONTAL_GATE_SPACING), select_row_y, f"Sel[{i}]"
            )
            if sel_id is None:
                return False
            select_ids.append(sel_id)
            await self.log(f"  ✓ Created Sel[{i}] (id={sel_id})")

        # The Mux goes in the middle below the inputs, to keep the wires short.
        mux_x = input_x + ((data_inputs - 1) / 2.0) * HORIZONTAL_GATE_SPACING
        mux_y = select_row_y + VERTICAL_STAGE_SPACING
        mux_id = await self.create_element("Mux", mux_x, mux_y, f"Mux_{data_inputs}to1")
        if mux_id is None:
            return False
        await self.log(f"  ✓ Created Mux (id={mux_id})")

        if await self.resize_input(mux_id, input_size) is None:
            return False
        await self.log(f"  ✓ Set Mux inputSize to {input_size}")

        for i in range(data_inputs):
            if not await self.connect(data_ids[i], mux_id, target_port_label=f"In{i}"):
                return False
        for i in range(select_bits):
            if not await self.connect(select_ids[i], mux_id, target_port_label=f"S{i}"):
                return False

        # Enable is on the row of Sel, to its right, so it is the last pin.
        en_and_x = mux_x + HORIZONTAL_GATE_SPACING
        enable_id = await self.create_high_input(en_and_x, select_row_y, "Enable")
        if enable_id is None:
            return False

        en_and = await self.create_element("And", en_and_x, mux_y, "out_enable")
        if en_and is None:
            return False
        if not await self.connect(mux_id, en_and, source_port_label="Out", target_port=0):
            return False
        if not await self.connect(enable_id, en_and, target_port=1):
            return False

        output_x = en_and_x + HORIZONTAL_GATE_SPACING
        output_id = await self.create_element("Led", output_x, mux_y, "Out")
        if output_id is None:
            return False
        if not await self.connect(en_and, output_id):
            return False
        await self.log("  ✓ Connected Mux output through Enable gate to LED")

        return await self.save_component(output_name)


class ParityBuilder(ICBuilderBase):
    """Parity checker (8 bits) or odd-parity generator (4 bits): a tree of XOR gates."""

    def __init__(self, mcp, is_checker: bool, verbose: bool = True) -> None:
        super().__init__(mcp, verbose)
        self.is_checker = is_checker

    async def create(self) -> bool:
        """Create parity checker or generator IC."""
        is_checker = self.is_checker
        if is_checker:
            width = 8
            display = "Parity Checker"
            output_name = "level2_parity_checker"
        else:
            width = 4
            display = "Parity Generator"
            output_name = "level2_parity_generator"

        await self.begin_build(display)
        if not await self.create_new_circuit():
            return False

        input_x = 50.0

        data_inputs = []
        for i in range(width):
            elem_id = await self.create_element(
                "InputSwitch", input_x, 100.0 + i * VERTICAL_STAGE_SPACING, f"Data[{i}]"
            )
            if elem_id is None:
                return False
            data_inputs.append(elem_id)
        await self.log(f"  ✓ Created {width} input switches")

        current_stage = data_inputs
        stage_num = 1
        stage_x = input_x + HORIZONTAL_GATE_SPACING
        while len(current_stage) > 1:
            next_stage = []
            for pair_idx in range(0, len(current_stage), 2):
                xor_id = await self.create_element(
                    "Xor",
                    stage_x + (pair_idx // 2 % 2) * HORIZONTAL_GATE_SPACING,
                    100.0 + (pair_idx // 4) * VERTICAL_STAGE_SPACING,
                    f"xor_s{stage_num}[{pair_idx // 2}]",
                )
                if xor_id is None:
                    return False
                next_stage.append(xor_id)
                for port_idx in range(2):
                    input_idx = pair_idx + port_idx
                    if input_idx < len(current_stage) and not await self.connect(
                        current_stage[input_idx], xor_id, target_port=port_idx
                    ):
                        return False
            await self.log(f"  ✓ Created stage {stage_num}: {len(next_stage)} XOR gates")
            current_stage = next_stage
            stage_num += 1
            # The gates of a stage are two per row.
            stage_x += 2 * HORIZONTAL_GATE_SPACING

        # Cascade input, as in the 74180: the parity of another block goes here to
        # check a wider word. It is 0 when unconnected, which changes nothing.
        cascade_in = await self.create_element(
            "InputSwitch", input_x, 100.0 + width * VERTICAL_STAGE_SPACING, "CascadeIn"
        )
        if cascade_in is None:
            return False
        cascade_xor = await self.create_element(
            "Xor", stage_x, 100.0 + (width // 2) * VERTICAL_STAGE_SPACING, "cascade_xor"
        )
        if cascade_xor is None:
            return False
        if not await self.connect(current_stage[0], cascade_xor):
            return False
        if not await self.connect(cascade_in, cascade_xor, target_port=1):
            return False
        current_stage = [cascade_xor]
        output_x = stage_x + HORIZONTAL_GATE_SPACING

        # The generator emits the odd-parity bit, so data plus parity always
        # holds an odd number of ones (what the checker accepts). The raw XOR
        # stays available as CascadeOut, because only that can be chained.
        if not is_checker:
            cascade_led = await self.create_element(
                "Led", output_x + HORIZONTAL_GATE_SPACING, 100.0 + VERTICAL_STAGE_SPACING, "CascadeOut"
            )
            if cascade_led is None:
                return False
            if not await self.connect(cascade_xor, cascade_led):
                return False
            odd_not = await self.create_element(
                "Not", output_x, 100.0 + (width // 2) * VERTICAL_STAGE_SPACING, "odd_not"
            )
            if odd_not is None:
                return False
            if not await self.connect(cascade_xor, odd_not):
                return False
            current_stage = [odd_not]
            output_x += HORIZONTAL_GATE_SPACING

        parity_led = await self.create_element("Led", output_x, 100.0 + (width // 2) * VERTICAL_STAGE_SPACING, "Parity")
        if parity_led is None:
            return False
        if not await self.connect(current_stage[0], parity_led):
            return False

        return await self.save_component(output_name)


class MemoryStageBuilder(ICBuilderBase):
    """Memory stage of a CPU: a data memory made of 8-bit wide lanes.

    With MemRead on, DataOut is the word at Address. With MemRead off, it is
    Result, the output of the ALU on its way to the register file.
    """

    def __init__(self, mcp, name: str, ram_name: str, bus_mux_name: str, lanes: int, verbose: bool = True) -> None:
        # The names are literals of the generator script because
        # run_all_generators.py finds dependencies by scanning those scripts.
        super().__init__(mcp, verbose)
        self.name = name
        self.ram_name = ram_name
        self.bus_mux_name = bus_mux_name
        self.lanes = lanes

    async def create(self) -> bool:
        """Create the memory stage IC."""
        width = 8 * self.lanes
        await self.begin_build(f"{width}-bit Memory Stage")
        if not await self.create_new_circuit():
            return False

        x = 50.0
        rams = [(self.ram_name, f"RAM{lane}") for lane in range(self.lanes)]
        muxes = [(self.bus_mux_name, f"OutputMux{lane}") for lane in range(self.lanes)]
        row = await self.create_ic_row(x, 0.0, rams + muxes)
        if row is None:
            return False
        inputs = await self.create_clocked_inputs(
            x,
            row.above - (4 * VERTICAL_STAGE_SPACING),
            [bus("Address", 8), bus("DataIn", width), bus("Result", width), ["MemRead", "MemWrite"]],
        )
        outputs = await self.create_rows("Led", x, row.below, [bus("DataOut", width)])
        if inputs is None or outputs is None:
            return False

        for lane in range(self.lanes):
            ram_id = row.ids[lane]
            mux_id = row.ids[self.lanes + lane]
            if not await self.connect_all(
                (inputs["Clock"], (ram_id, "Clock")),
                (inputs["Reset"], (ram_id, "Reset")),
                (inputs["MemWrite"], (ram_id, "WriteEnable")),
                (inputs["MemRead"], (mux_id, "Sel")),
            ):
                return False
            for bit in range(6):
                if not await self.connect(inputs[f"Address[{bit}]"], ram_id, target_port_label=f"Address[{bit}]"):
                    return False
            for bit in range(8):
                pin = (8 * lane) + bit
                if not await self.connect_all(
                    (inputs[f"DataIn[{pin}]"], (ram_id, f"DataIn[{bit}]")),
                    (inputs[f"Result[{pin}]"], (mux_id, f"In0[{bit}]")),
                    ((ram_id, f"DataOut[{bit}]"), (mux_id, f"In1[{bit}]")),
                    ((mux_id, f"Out[{bit}]"), outputs[f"DataOut[{pin}]"]),
                ):
                    return False

        return await self.save_component(self.name)


class AccumulatorCpuBuilder(ICBuilderBase):
    """The part that the two 8-bit CPUs have in common: everything but the control.

    Both run the same instructions, on the same stages and register file. They
    differ in when an instruction is fetched and when it takes effect.
    """

    CONTROL_X = 50.0

    def __init__(self, mcp, ics: "list[tuple[str, str]]", verbose: bool = True) -> None:
        # ics comes from the generator script because run_all_generators.py finds
        # dependencies by scanning those scripts.
        super().__init__(mcp, verbose)
        self.ics = ics
        self.control_y = 0.0
        self.inputs: dict[str, int] = {}
        self.outputs: dict[str, int] = {}
        self.run_id = 0

    async def create_parts(self, extra_outputs: "list[list[str]]") -> "IcRow | None":
        """Create the ICs, inputs and outputs, and the "run" gate."""
        x = self.CONTROL_X
        row = await self.create_ic_row(x, 0.0, self.ics)
        if row is None:
            return None
        # The control gates go in a row of their own between the inputs and the ICs.
        self.control_y = row.above
        input_rows = [
            bus("ProgAddr", 8),
            bus("ProgData", 8),
            ["ProgWrite"],
            bus("RegProgAddr", 3),
            bus("RegProgData", 8),
            ["RegProgWrite"],
        ]
        inputs = await self.create_clocked_inputs(
            x, row.above - ((len(input_rows) + 1) * VERTICAL_STAGE_SPACING), input_rows
        )
        outputs = await self.create_rows(
            "Led",
            x,
            row.below,
            [bus("PC", 8), bus("Instruction", 8), bus("Result", 8), ["Zero", "Sign"], *extra_outputs],
        )
        # The CPU only runs when it is not being reset or programmed.
        run_id = await self.create_element("Nor", x, self.control_y, "run")
        if inputs is None or outputs is None or run_id is None or await self.resize_input(run_id, 3) is None:
            return None
        if not await self.connect_all(
            (inputs["Reset"], run_id), (inputs["ProgWrite"], (run_id, 1)), (inputs["RegProgWrite"], (run_id, 2))
        ):
            return None
        self.inputs, self.outputs, self.run_id = inputs, outputs, run_id
        return row

    async def connect_datapath(self, row: IcRow, instruction: str, fetch: int, execute: int) -> bool:
        """Connect the stages and the register file.

        instruction is the output of the fetch stage that is executed. fetch is
        the gate that enables PC and the instruction register, and execute the
        one that lets an instruction write its register or memory word.
        """
        fetch_id, decode_id, execute_id, memory_id, registers_id, write_mux_id = row.ids
        inputs, outputs = self.inputs, self.outputs

        x = row.right
        gnd_id = await self.create_element("InputGnd", x, 0.0, "Gnd")
        gates = await self.create_column(
            "And", x, VERTICAL_STAGE_SPACING, ["reg_write", "mem_write", "write_addr0", "write_addr1", "write_addr2"]
        )
        write_enable_id = await self.create_element(
            "Or", x + (1.5 * HORIZONTAL_GATE_SPACING), VERTICAL_STAGE_SPACING, "write_enable"
        )
        if gnd_id is None or gates is None or write_enable_id is None:
            return False
        reg_write_id, mem_write_id, *write_address = gates

        # ---- Clock, Reset, program memory and PC. There are no jumps. ----
        if not await self.connect_all(
            (inputs["Clock"], (fetch_id, "Clock")),
            (inputs["Clock"], (memory_id, "Clock")),
            (inputs["Clock"], (registers_id, "Clock")),
            (inputs["Reset"], (fetch_id, "Reset")),
            (inputs["Reset"], (memory_id, "Reset")),
            (inputs["ProgWrite"], (fetch_id, "ProgWrite")),
            (fetch, (fetch_id, "PCInc")),
            (fetch, (fetch_id, "InstrLoad")),
            (gnd_id, (fetch_id, "PCLoad")),
            *((gnd_id, (fetch_id, name)) for name in bus("PCLoadValue", 8)),
            *((inputs[name], (fetch_id, name)) for name in bus("ProgAddr", 8) + bus("ProgData", 8)),
        ):
            return False

        # ---- The instruction: OpCode in bits 3 to 7, register or address in bits 0 to 2 ----
        for bit in range(5):
            if not await self.connect_all(((fetch_id, f"{instruction}[{bit + 3}]"), (decode_id, f"OpCode[{bit}]"))):
                return False
        for bit in range(3):
            if not await self.connect_all(
                ((decode_id, f"ALUOp[{bit}]"), (execute_id, f"ALUOp[{bit}]")),
                # The first operand is always R0, the accumulator
                (gnd_id, (registers_id, f"ReadAddr1[{bit}]")),
                ((fetch_id, f"{instruction}[{bit}]"), (registers_id, f"ReadAddr2[{bit}]")),
                ((fetch_id, f"{instruction}[{bit}]"), (memory_id, f"Address[{bit}]")),
            ):
                return False
        for bit in range(3, 8):
            if not await self.connect(gnd_id, memory_id, target_port_label=f"Address[{bit}]"):
                return False

        # ---- Data: registers, ALU, memory, and back to the registers ----
        for bit in range(8):
            if not await self.connect_all(
                ((registers_id, f"ReadData1[{bit}]"), (execute_id, f"OperandA[{bit}]")),
                ((registers_id, f"ReadData2[{bit}]"), (execute_id, f"OperandB[{bit}]")),
                ((registers_id, f"ReadData1[{bit}]"), (memory_id, f"DataIn[{bit}]")),
                ((execute_id, f"Result[{bit}]"), (memory_id, f"Result[{bit}]")),
                ((memory_id, f"DataOut[{bit}]"), (write_mux_id, f"In0[{bit}]")),
                (inputs[f"RegProgData[{bit}]"], (write_mux_id, f"In1[{bit}]")),
                ((write_mux_id, f"Out[{bit}]"), (registers_id, f"DataIn[{bit}]")),
                ((fetch_id, f"PC[{bit}]"), outputs[f"PC[{bit}]"]),
                ((fetch_id, f"{instruction}[{bit}]"), outputs[f"Instruction[{bit}]"]),
                ((memory_id, f"DataOut[{bit}]"), outputs[f"Result[{bit}]"]),
            ):
                return False

        # ---- Writes: by the instruction when it executes, or by RegProgWrite ----
        for bit, gate_id in enumerate(write_address):
            # An instruction writes R0: the address is only not 0 when programming
            if not await self.connect_all(
                (inputs[f"RegProgAddr[{bit}]"], gate_id),
                (inputs["RegProgWrite"], (gate_id, 1)),
                (gate_id, (registers_id, f"WriteAddr[{bit}]")),
            ):
                return False
        return await self.connect_all(
            ((decode_id, "RegWrite"), reg_write_id),
            (execute, (reg_write_id, 1)),
            (reg_write_id, write_enable_id),
            (inputs["RegProgWrite"], (write_enable_id, 1)),
            (write_enable_id, (registers_id, "WriteEnable")),
            (inputs["RegProgWrite"], (write_mux_id, "Sel")),
            ((decode_id, "MemRead"), (memory_id, "MemRead")),
            ((decode_id, "MemWrite"), mem_write_id),
            (execute, (mem_write_id, 1)),
            (mem_write_id, (memory_id, "MemWrite")),
            ((execute_id, "Zero"), outputs["Zero"]),
            ((execute_id, "Sign"), outputs["Sign"]),
        )
