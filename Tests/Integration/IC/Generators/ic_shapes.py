#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Drawings that are shared by generators whose circuits only differ in size or in
the ICs that they use.

An IC that a circuit is made of is always a parameter: run_all_generators.py finds
out what a component needs by looking for the names of ICs in its generator.
"""

from collections.abc import Awaitable, Callable
from dataclasses import dataclass

from ic_drawing import Drawing, Part, Pin, Rail, bus, heading, table


async def decoder(d: Drawing, bits: int) -> None:
    """Draw a decoder: the output whose number is on Addr is 1, if Enable is."""
    count = 2**bits
    await d.title(
        f"{bits}-to-{count} decoder", f"Turns on one output of {count}: the one with the number that Addr makes."
    )

    address = await d.switches(bus("Addr", bits), 0, 176)
    enable = await d.switch("Enable", 0, 176 + (96 * bits), on=True)

    # The rails go down side by side, with the ones of the highest switch at the right.
    # That way, a wire from a rail to a gate passes below the nodes of the other rails.
    first_y = 272 + (96 * bits)
    step = max(80, (16 * bits) + 48)
    first_rail = 192 + (80 * (bits - 1))
    gate_x = first_rail + 112
    gates = [await d.gate("And", gate_x, first_y + (step * number), bits + 1) for number in range(count)]
    for bit, source in enumerate(address):
        rails = await d.both_values(source, first_rail - (80 * bit))
        for value, rail in enumerate(rails):
            await d.rows(rail, *(gate.ins[bit] for number, gate in enumerate(gates) if (number >> bit) % 2 == value))
    await d.rows(await d.go(enable.out, x=128), *(gate.ins[bits] for gate in gates))
    await d.leds([gate.out for gate in gates], bus("Out", count), gate_x + 160)

    await d.frame("One And for each number", gate_x - 32, first_y - 64, 288, (step * (count - 1)) + 144)
    words_x = gate_x - 16
    if count <= 8:
        names = [f"Addr[{bit}]" for bit in reversed(range(bits))]
        rows = [[*f"{number:0{bits}b}", str(number)] for number in range(count)]
        await d.notes(words_x, 144, heading("Numbers"), table(*(" | ".join(row) for row in [[*names, "Out"], *rows])))
        words_x += (72 * bits) + 112
    await d.text(
        "Addr[0] is worth 1, and each of the others twice the one before it.\n\n"
        "Each bit of Addr goes down in two wires: its value, and its opposite, made by a Not. Each And takes one of "
        "the two wires of each bit, so it is 1 for a single number.\n\n"
        "While Enable is 0, all the outputs are 0.",
        words_x,
        144,
        width=336,
    )


async def multiplexer(d: Drawing, data: int) -> None:
    """Draw a multiplexer: Out is the data input whose number is on Sel, if Enable is 1."""
    selects = data.bit_length() - 1
    await d.title(
        f"{data}-to-1 multiplexer", f"Gives the value of one of its {data} data inputs: the one that Sel says."
    )

    sources = await d.switches(bus("Data", data), 48, 176, 80)
    middle = 176 + (40 * (data - 1))
    mux = await d.mux(288, middle, data)
    for bit, source in enumerate(sources):
        await d.join(source, mux[f"In{bit}"])

    select_y = 352 + (80 * (data - 1))
    first_x = {1: 288, 2: 264, 3: 240}[selects]
    for bit, name in enumerate(bus("Sel", selects)):
        select = await d.switch(name, first_x + (64 * bit), select_y, angle=270)
        await d.join(select.out, mux[f"S{bit}"])
    enable = await d.switch("Enable", 448, select_y, on=True, angle=270)
    enabled = await d.gate("And", 560, middle + 8)
    await d.join(mux.out, enabled.ins[0])
    await d.wire(enable.out, enabled.ins[1], y=middle + 16)
    await d.leds([enabled.out], ["Out"], 720)

    await d.frame("Data", 0, 128, 160, (80 * data) + 32, "Green")
    await d.frame("Which one", 144, select_y - 64, 288, 144)
    await d.text(
        "Sel is a number in binary: Sel[0] is worth 1"
        + "".join(f", Sel[{bit}] is worth {2**bit}" for bit in range(1, selects))
        + ". The multiplexer lets through the data input with that number.\n\n"
        "While Enable is 0, the And keeps Out at 0, whatever the data is.",
        0,
        select_y + 112,
        width=784,
    )


async def comparator(d: Drawing) -> None:
    """Draw a 4-bit comparator with cascade inputs, one stage per bit from left to right."""
    await d.title(
        "4-bit comparator",
        "Tells which of two numbers is greater. A[0] and B[0] are worth 1, and A[3] and B[3] are worth 8.",
    )

    stage_x = [192 + (800 * bit) for bit in range(4)]
    a_bits = [await d.switch(name, x, 176) for name, x in zip(bus("A", 4), stage_x, strict=True)]
    b_bits = [await d.switch(name, x, 272) for name, x in zip(bus("B", 4), stage_x, strict=True)]
    greater = (await d.switch("GreaterIn", 0, 448)).out
    equal = (await d.switch("EqualIn", 0, 600, on=True)).out
    less = (await d.switch("LessIn", 0, 696)).out

    for bit, x in enumerate(stage_x):
        not_b, b = await d.both_values(b_bits[bit].out, x + 112)
        not_a, a = await d.both_values(a_bits[bit].out, x + 192)
        a_greater = await d.gate("And", x + 272, 384)
        same = await d.gate("Xnor", x + 272, 528)
        a_less = await d.gate("And", x + 272, 760)
        await d.rows(a, a_greater.ins[0], same.ins[0])
        await d.rows(not_b, a_greater.ins[1])
        await d.rows(b, same.ins[1], a_less.ins[1])
        await d.rows(not_a, a_less.ins[0])

        # If the bits are the same, the result of the bits before them goes on.
        keep_greater = await d.gate("And", x + 464, 456)
        keep_equal = await d.gate("And", x + 464, 536)
        keep_less = await d.gate("And", x + 464, 688)
        await d.branch(same.out, x + 384, keep_greater.ins[1], keep_equal.ins[0], keep_less.ins[0])
        await d.join(greater, keep_greater.ins[0])
        await d.wire(equal, keep_equal.ins[1], x=x + 432)
        await d.join(less, keep_less.ins[1])

        any_greater = await d.gate("Or", x + 624, 392)
        any_less = await d.gate("Or", x + 624, 752)
        await d.join(a_greater.out, any_greater.ins[0])
        await d.wire(keep_greater.out, any_greater.ins[1], x=x + 576)
        await d.wire(keep_less.out, any_less.ins[0], x=x + 576)
        await d.join(a_less.out, any_less.ins[1])
        await d.frame(f"Bit {bit}", x - 32, 128, 736, 688)

        greater, equal, less = any_greater.out, keep_equal.out, any_less.out
        if bit < 3:
            greater = await d.go(await d.go(greater, x=x + 744), y=448)
            equal = await d.go(await d.go(equal, x=x + 744), y=600)
            less = await d.go(await d.go(less, x=x + 744), y=696)

    await d.leds([greater], ["Greater"], stage_x[3] + 784)
    await d.leds([equal], ["Equal"], stage_x[3] + 784, "Blue")
    await d.leds([less], ["Less"], stage_x[3] + 784, "Red")
    await d.text(
        "Each stage compares one bit. If the two bits are different, the number that has the 1 is the greater one, "
        "whatever the bits before say. If they are the same, the result of the bits before goes on to the next stage. "
        "So the last bit that is different, which is worth the most, decides.\n\n"
        "To compare longer numbers, connect the outputs of the comparator of the lower bits to GreaterIn, EqualIn and "
        "LessIn. With nothing connected, they say that the numbers are equal so far.",
        160,
        848,
        width=1120,
    )


async def ripple_adder(d: Drawing, width: int, full_adder: str) -> None:
    """Draw an adder made of a row of full adders. Each one passes its carry to the next."""
    await d.title(f"{width}-bit adder", "Adds two numbers, digit by digit, like on paper. Bit 0 is worth 1.")

    # Each adder is 8 higher than the one before it, so that the carry goes straight on.
    first_y = 432 + (8 * (width - 1))
    column = [352 * bit for bit in range(width)]
    a_bits = [await d.switch(name, x, 176) for name, x in zip(bus("A", width), column, strict=True)]
    b_bits = [await d.switch(name, x, 272) for name, x in zip(bus("B", width), column, strict=True)]
    carry = (await d.switch("CarryIn", 0, first_y + 16)).out

    for bit, x in enumerate(column):
        adder = await d.chip(full_adder, x + 208, first_y - (8 * bit), f"BIT {bit}")
        await d.wire(a_bits[bit].out, adder["A"], x=x + 160)
        await d.wire(b_bits[bit].out, adder["B"], x=x + 112)
        await d.join(carry, adder["CarryIn"])
        await d.wire(adder["Sum"], await d.led(f"Sum[{bit}]", x + 368, first_y + 176), x=x + 320)
        carry = adder["CarryOut"]
    await d.wire(carry, await d.led("CarryOut", column[-1] + 544, first_y + 176, "Blue"), x=column[-1] + 496)

    await d.frame("One full adder for each bit", 192, 368, column[-1] + 96, first_y - 256)
    await d.text(
        "Each adder adds one bit of A and one of B, and the carry of the adder before it. If the result has two "
        "digits, the second one is the carry, and goes on to the next adder.\n\n"
        "To add longer numbers, connect the CarryOut of the adder of the lower bits to CarryIn.",
        0,
        first_y + 272,
        width=1120,
    )


async def one_bit_ram(d: Drawing, bits: int, decoder_name: str, multiplexer_name: str) -> None:
    """Draw a memory with words of one bit: a decoder, a row with a flip-flop per word, and a multiplexer."""
    words = 2**bits
    half = words // 2
    await d.title(
        f"{words}x1 memory", f"Remembers {words} words of 1 bit. Address is the number of the word to read or write."
    )

    rows = [240 + (192 * word) for word in range(words)]
    middle = (rows[0] + rows[-1]) // 2
    names = [*bus("Address", bits), "DataIn", "WriteEnable", "Clock", "Reset"]
    pins = await d.switches(names, 0, rows[-1] + 192)
    address = [d.rail(pin) for pin in pins[:bits]]
    data_in, write_enable, clock, reset = pins[bits:]

    chooser_x = 160 + (48 * bits)
    chooser = await d.chip(decoder_name, chooser_x, middle + 72, "WHICH WORD")
    for bit, rail in enumerate(address):
        await rail.tap(112 + (48 * bit), chooser[f"Addr[{bit}]"])
    await d.wire(write_enable, chooser["Enable"], x=112 + (48 * bits))

    data_x = chooser_x + 160 + (48 * half)
    mux_x = data_x + 96
    memory_x = mux_x + 208
    q_x = memory_x + 112
    reader_x = q_x + 64 + (48 * (half + bits))
    reader = await d.chip(multiplexer_name, reader_x, middle + (8 * (bits + 1)), "READ")
    muxes, memories = [], []
    for word, y in enumerate(rows):
        mux = await d.mux(mux_x, y)
        memory = await d.part("DFlipFlop", memory_x, y + 16)
        muxes.append(mux)
        memories.append(memory)
        # The wires of the decoder and of the reading multiplexer turn one after the other, so that they don't cross.
        turn = word if word < half else words - word
        await d.route(chooser[f"Out[{word}]"], mux["S0"], chooser_x + 112 + (48 * turn), y + 72)
        await d.join(mux.out, memory["Data"])
        node = await d.go(memory["Q"], x=q_x)
        await d.route(await d.go(node, y=y - 72), mux["In0"], data_x + 48)
        turn = half - 1 - word if word < half else word - half
        await d.wire(node, reader[f"Data[{word}]"], x=q_x + 64 + (48 * turn))
        await d.text(f"Word {word}", memory_x, y - 56)
    await d.branch(data_in, data_x, *(mux["In1"] for mux in muxes))
    await d.branch(clock, mux_x + 112, *(memory["Clock"] for memory in memories))

    not_reset = await d.gate("Not", 112, reset.y)
    await d.join(reset, not_reset.ins[0])
    node = await d.go(not_reset.out, x=mux_x + 160)
    for memory, y in reversed(list(zip(memories, rows, strict=True))):
        node = await d.go(node, y=y + 72)
        await d.join(await d.go(node, x=memory_x + 32), memory["~Clear"])

    for bit, rail in enumerate(address):
        await rail.tap(q_x + 64 + (48 * (half + bit)), reader[f"Sel[{bit}]"])
    await d.leds([reader["Out"]], ["DataOut"], reader_x + 128)

    await d.frame("One row for each word", data_x + 16, 128, q_x - data_x + 16, rows[-1] - 16, "Green")
    await d.text(
        "Each word is a flip-flop, with a multiplexer that gives it DataIn or its own value. The decoder turns on the "
        "multiplexer of the word at Address, but only while WriteEnable is 1. So when Clock goes to 1, that word takes "
        "DataIn, and the others stay the same.\n\n"
        "The chip at the right gives the word at Address all the time, without waiting for Clock. Reset clears all the "
        "words at once.",
        0,
        pins[-1].y + 96,
        width=1120,
    )


@dataclass(frozen=True)
class RingStage:
    """The ends of the wires of a bit of a counter whose bits go around."""

    next: Pin
    """Where its next value goes: an input at (x + 96, y - 8)."""
    out: Pin
    """Its value, at the right of the stage, 8 above y or where it was asked for."""
    top: Pin
    """Its value, over the right end of the stage, 72 above y."""
    back: Pin
    """Its value, over the left end of the stage, 72 above y."""


async def ring_controls(d: Drawing) -> "tuple[dict[str, Rail], list[Pin]]":
    """Place the inputs of a counter whose bits go around. Returns the rails for its stages, and the data to load."""
    clock, count_enable, load, init = await d.switches(["Clock", "CountEnable", "Load", "Init"], 0, 560)
    not_init = await d.gate("Not", 112, init.y)
    await d.join(init, not_init.ins[0])
    controls = {"Clock": clock, "CountEnable": count_enable, "Load": load, "NotInit": not_init.out}
    return {name: d.rail(pin) for name, pin in controls.items()}, await d.switches(bus("Data", 4), 0, 944)


async def ring_stage(
    d: Drawing,
    x: float,
    y: float,
    bit: int,
    controls: "dict[str, Rail]",
    data: Pin,
    *,
    mux: str,
    flip_flop: str,
    out_y: float = 0,
) -> RingStage:
    """Draw a bit of a counter whose bits go around: what it keeps, what it loads, and its flip-flop."""
    hold = await d.chip(mux, x + 96, y, "HOLD")
    load = await d.chip(mux, x + 304, y + 24, "LOAD")
    memory = await d.chip(flip_flop, x + 512, y + 48, "FF")
    await d.join(hold["Out"], load["Data[0]"])
    await d.join(load["Out"], memory["D"])
    await controls["CountEnable"].tap(x + 48, hold["Sel[0]"])
    await d.wire(data, load["Data[1]"], x=x + 208)
    await controls["Load"].tap(x + 256, load["Sel[0]"])
    await controls["Clock"].tap(x + 416, memory["Clock"])
    # What starts the sequence is 0 when it acts. It sets bit 0 and clears the others.
    await controls["NotInit"].tap(x + 464, memory["Preset" if bit == 0 else "Clear"])

    node = await d.go(memory["Q"], x=x + 640)
    await d.join(node, await d.led(f"Q[{bit}]", x + 688, node.y))
    out = await d.go(node, y=out_y or y - 8) if bit < 3 else node
    top = await d.go(out, y=y - 72)
    back = await d.go(top, x=x + 48)
    await d.wire(back, hold["Data[0]"], y=y - 24)
    return RingStage(hold["Data[1]"], out, top, back)


# What a counter gives to the flip-flop of a bit, from its next value and the number of the bit
Pick = Callable[[int, Pin], Awaitable[Pin]]


async def counter(
    d: Drawing,
    x: float,
    change: "Pin | None",
    pick: Pick,
    *,
    flip_flop: str,
    clock: Pin,
    clear: "Pin | None" = None,
    direction: "Pin | None" = None,
) -> "list[Pin]":
    """Draw the four bits of a counter, one under the other, and return their values.

    A bit changes when the carry that comes down at x is 1. change is the carry of
    the first bit, which changes every time if there is none. Each bit passes the
    carry on if it is 1 or, with a direction, if it is the same as the direction.

    clock, clear and direction come from the left, below the last bit.
    """
    gates_x = x + (144 if direction is None else 304)
    column = x
    carry = change
    values, memories, sames = [], [], []
    for bit in range(4):
        y = 240 + (224 * bit)
        next_value = await d.gate("Not" if carry is None else "Xor", gates_x, y)
        if carry is not None:
            row = next_value.ins[1].y
            carry = await (d.go(carry, x=column) if bit == 0 else d.go(carry, y=row))
            await d.join(carry, next_value.ins[1])

        source = await pick(bit, next_value.out)
        memory = await d.chip(flip_flop, source.x + 144, source.y + 24, f"BIT {bit}")
        await d.join(source, memory["D"])
        memories.append(memory)

        # The value goes back over its row, to change, and to the carry of the next bit.
        value = await d.go(memory["Q"], x=memory["Q"].x + 64)
        values.append(value)
        back = await d.go(await d.go(value, y=y - 72), x=gates_x - 48)
        await d.wire(back, next_value.ins[0], y=next_value.ins[0].y)
        if bit == 3:
            break
        if direction is not None:
            same = await d.gate("Xnor", x + 96, y - 64, angle=180)
            sames.append(same.ins[0])
            await d.join(back, same.ins[1])
            back = same.out
        if carry is None:
            carry = await d.go(back, x=column)
        else:
            both = await d.gate("And", column - 24, y + 88, angle=90)
            await d.join(await d.go(back, x=column + 16), both.ins[0])
            await d.join(carry, both.ins[1])
            carry = both.out
            column += 8

    left = memories[0]["D"].x
    await d.branch(clock, left - 96, *(memory["Clock"] for memory in memories))
    if clear is not None:
        await d.branch(clear, left - 48, *(memory["Clear"] for memory in memories))
    if direction is not None:
        await d.branch(direction, x + 208, *sames)

    title = "Add 1" if direction is None else "Add or subtract 1"
    await d.frame(title, x - 32, 128, gates_x - x + 112, 928)
    await d.frame("Memory", left - 32, 128, 128, 928, "Green")
    return values


async def loading_counter(
    d: Drawing,
    change: "Pin | None",
    *,
    clock: Pin,
    load: Pin,
    data: "list[Pin]",
    clear: "Pin | None" = None,
    mux: str,
    flip_flop: str,
) -> None:
    """Draw a counter that can also take a value from outside."""
    selects = []

    async def pick(bit: int, next_value: Pin) -> Pin:
        chip = await d.chip(mux, next_value.x + 288, next_value.y + 24, "LOAD")
        await d.join(next_value, chip["Data[0]"])
        await d.wire(data[bit], chip["Data[1]"], x=next_value.x + 48 + (48 * bit))
        selects.append(chip["Sel[0]"])
        return chip["Out"]

    values = await counter(d, 160, change, pick, flip_flop=flip_flop, clock=clock, clear=clear)
    await d.branch(load, selects[0].x - 48, *selects)
    await d.leds(values, bus("Q", 4), values[0].x + 48)


async def _move_bits(d: Drawing, bits: "list[Pin]", chip: Part, step: int, zero: "Pin | None") -> None:
    """Connect four bits to a multiplexer that gives them as they are, or moved by step places.

    The places that no bit moves to get zero. If there is none, the bits that leave
    at one end come back at the other.
    """
    for place in range(4):
        await d.join(bits[place], chip[f"In0[{place}]"])
        source = place - step
        if zero is None:
            source %= 4
        moved = bits[source] if source in range(4) else zero
        assert moved is not None
        await d.join(moved, chip[f"In1[{place}]"])


async def barrel_shifter(d: Drawing, amount: str, bus_multiplexer: str, *, around: bool) -> None:
    """Draw a circuit that moves four bits by 0 to 3 places, to the left or to the right."""
    data = await d.switches(bus("Data", 4), 0, 272)
    amounts = await d.switches(bus(amount, 2), 0, 848)
    direction = await d.switch("Direction", 0, 1040)

    async def zero(x: float, y: float) -> "Pin | None":
        return None if around else (await d.part("InputGnd", x, y)).out

    results = []
    steps: list[list[Pin]] = [[], []]
    for name, y, sign, zero_y in (("LEFT", 248, 1, 168), ("RIGHT", 584, -1, 664)):
        by1 = await d.chip(bus_multiplexer, 352, y, f"{name} 1")
        by2 = await d.chip(bus_multiplexer, 672, y, f"{name} 2")
        await _move_bits(d, data, by1, sign, await zero(208, zero_y))
        await _move_bits(d, by1.bus("Out", 4), by2, 2 * sign, await zero(448, y + 136))
        steps[0].append(by1["Sel"])
        steps[1].append(by2["Sel"])
        results.append(by2.bus("Out", 4))
        await d.frame(f"To the {name.lower()}", 336, y - 120, 432, 304)
    for pin, chips in zip(amounts, steps, strict=True):
        await d.rise(pin, chips[0].x - 32, *chips)

    pick = await d.chip(bus_multiplexer, 1024, 416, "WHICH WAY")
    await d.rise(direction.out, 992, pick["Sel"])
    for bit in range(4):
        await d.join(results[0][bit], pick[f"In0[{bit}]"])
        await d.join(results[1][bit], pick[f"In1[{bit}]"])
        await d.join(pick[f"Out[{bit}]"], await d.led(f"Result[{bit}]", 1248, 296 + (80 * bit)))


async def program_counter(d: Drawing, width: int, *, register: str, adder: str, bus_multiplexer: str) -> None:
    """Draw a register that takes its own value plus 1, or a value from outside."""
    lowest_lane = 144 + (32 * (width - 1))
    top = lowest_lane + 64
    select_x = 112 + (48 * width)
    pick = await d.chip(bus_multiplexer, select_x + 48, top + (16 * width), "NEXT")
    memory = await d.chip(register, select_x + 320, pick["Out[0]"].y + (8 * (width + 2)), "PC")
    first_tap = memory["Q[0]"].x + 48
    one_x = first_tap + (48 * width)
    plus = await d.chip(adder, one_x + 112, memory["Q[0]"].y + (16 * width), "PLUS 1")

    first_switch = pick["Sel"].y + 48
    values = await d.switches(bus("LoadValue", width), 0, first_switch)
    controls = first_switch + (96 * width)
    load, inc, reset, clock = await d.switches(["Load", "Inc", "Reset", "Clock"], 0, controls)
    either = await d.gate("Or", select_x + 96, controls + 8)
    await d.join(await d.branch(load, select_x, pick["Sel"]), either.ins[0])
    await d.wire(inc, either.ins[1], x=select_x + 48)
    await d.wire(clock, memory["Clock"], x=memory["Clock"].x - 144)
    await d.wire(either.out, memory["WriteEnable"], x=memory["Clock"].x - 96)
    await d.wire(reset, memory["Reset"], x=memory["Clock"].x - 48)
    # The adder adds 0, because nothing is connected to B, and the carry.
    await d.join((await d.part("InputVcc", one_x, plus["CarryIn"].y)).out, plus["CarryIn"])

    first_led = plus["CarryIn"].y + 144
    sum_x = plus["Sum[0]"].x + 48
    led_x = sum_x + (48 * width) + 16
    for bit in range(width):
        await d.wire(values[bit], pick[f"In1[{bit}]"], x=112 + (48 * bit))
        await d.join(pick[f"Out[{bit}]"], memory[f"Data[{bit}]"])
        value = await d.go(memory[f"Q[{bit}]"], x=first_tap + (48 * (width - 1 - bit)))
        await d.join(value, plus[f"A[{bit}]"])
        await d.wire(value, led := await d.led(f"PC[{bit}]", led_x, first_led + (80 * bit)), y=led.y)
        # The sum goes back over the others to the multiplexer.
        value = await d.go(plus[f"Sum[{bit}]"], x=sum_x + (48 * bit))
        await d.route(await d.go(value, y=lowest_lane - (32 * bit)), pick[f"In0[{bit}]"], select_x - (48 * bit))
        led = await d.led(f"PCPlus1[{bit}]", led_x, first_led + (80 * (width + bit)), "Blue")
        await d.wire(value, led, y=led.y)

    await d.text(
        "The register remembers the number of the current instruction. The adder adds 1 to it, for the next one. NEXT "
        "gives the register that number or, while Load is 1, LoadValue: that is how a program jumps to another "
        "place.\n\n"
        "The register takes it when Clock goes to 1, but only while Load or Inc is 1. Reset puts it at 0 at once.",
        0,
        max(controls + 384, first_led + (160 * width) + 16),
        width=1120,
    )


async def register_file_8x8(d: Drawing, register_file: str, bus_multiplexer: str) -> None:
    """Draw 8 registers of 8 bits, made of four register files with 4 registers of 4 bits."""
    await d.title(
        "8x8 registers", "Remembers 8 words of 8 bits. It reads two of them at the same time, and writes another one."
    )

    names = [
        *bus("WriteAddr", 3),
        *bus("ReadAddr1", 3),
        *bus("ReadAddr2", 3),
        *bus("DataIn", 8),
        "WriteEnable",
        "Clock",
    ]
    pins = dict(zip(names, await d.switches(names, 0, 1456, 80), strict=True))

    # The inputs go up side by side, in the order of the pins of the chips.
    parts = [
        await d.chip(register_file, 992, y, name)
        for y, name in ((256, "BITS 0-3"), (544, "BITS 4-7"), (896, "BITS 0-3"), (1184, "BITS 4-7"))
    ]
    shared = [f"{name}[{bit}]" for name in ("WriteAddr", "ReadAddr1", "ReadAddr2") for bit in range(2)]
    for place, name in enumerate(shared):
        await d.branch(pins[name], 112 + (32 * place), *(part[name] for part in parts))
    for bit in range(8):
        name = f"DataIn[{bit % 4}]"
        await d.branch(pins[f"DataIn[{bit}]"], 304 + (32 * bit), *(part[name] for part in parts[bit // 4 :: 2]))
    await d.branch(pins["Clock"], 928, *(part["Clock"] for part in parts))

    # The last bit of WriteAddr chooses the words that can be written.
    enable_y = pins["WriteEnable"].y
    first_words = await d.gate("And", 736, enable_y - 240)
    last_words = await d.gate("And", 736, enable_y - 112)
    low, high = await d.both_values(pins["WriteAddr[2]"], 592)
    await d.rows(low, first_words.ins[0])
    await d.rows(high, last_words.ins[0])
    await d.branch(pins["WriteEnable"], 688, last_words.ins[1], first_words.ins[1])
    await d.branch(first_words.out, 848, *(part["WriteEnable"] for part in parts[:2]))
    await d.branch(last_words.out, 880, *(part["WriteEnable"] for part in parts[2:]))

    # The last bit of each reading address chooses the words that it reads.
    for port, y, color in ((1, 456, "Green"), (2, 1120, "Blue")):
        read = await d.chip(bus_multiplexer, 1456 + (48 * port), y, f"READ {port}")
        await d.rise(pins[f"ReadAddr{port}[2]"], read["Sel"].x - 32, read["Sel"])
        for bit in range(8):
            for bank in range(2):
                await d.join(parts[(2 * bank) + (bit // 4)][f"ReadData{port}[{bit % 4}]"], read[f"In{bank}[{bit}]"])
            led = await d.led(f"ReadData{port}[{bit}]", 1760, y - 280 + (80 * bit), color)
            await d.join(read[f"Out[{bit}]"], led)

    await d.frame("Words 0 to 3", 944, 128, 160, 608, "Green")
    await d.frame("Words 4 to 7", 944, 768, 160, 608, "Green")
    await d.text(
        "Each chip remembers 4 words of 4 bits. Two of them together have words of 8 bits, and two of those pairs "
        "have 8 words. The first two bits of an address go to all the chips, and the last one chooses the pair: for "
        "writing, with the And gates, and for reading, with the multiplexers.\n\n"
        "The word at WriteAddr takes DataIn when Clock goes to 1, but only while WriteEnable is 1. ReadData1 and "
        "ReadData2 give the words at ReadAddr1 and ReadAddr2 all the time.",
        1104,
        2160,
        width=720,
    )


# What an instruction does with the memory, for the notes of the memory stages.
MEMORY_STAGE_TABLE = table(
    "Instruction | MemRead | MemWrite | What it does",
    "Load | 1 | 0 | DataOut is the word at Address",
    "Store | 0 | 1 | The word at Address becomes DataIn when Clock goes to 1",
    "The others | 0 | 0 | DataOut is Result: they don't use the memory",
)


async def memory_stage(d: Drawing, memory: str, bus_multiplexer: str, bytes_: int) -> None:
    """Draw the memory stage of a CPU, with one memory and one multiplexer for each byte of a word.

    memory and bus_multiplexer are the names of the ICs.
    """
    width = 8 * bytes_
    names = ["Clock", "Reset", *bus("Address", 8), *bus("DataIn", width), *bus("Result", width), "MemRead", "MemWrite"]
    pins = dict(zip(names, await d.switches(names, 0, 960 + (640 * (bytes_ - 1)), 80, running=True), strict=True))

    # From left to right: the wires of the memories, the memories, the wires of the multiplexers, and those.
    controls_x = 304 + (256 * bytes_)
    memory_x = controls_x + 176
    result_x = memory_x + 160
    read_x = result_x + (256 * bytes_) + 16
    pick_x = read_x + 352
    memories, picks = [], []
    for byte in range(bytes_):
        bits = "" if bytes_ == 1 else f" {8 * byte} TO {(8 * byte) + 7}"
        memories.append(await d.chip(memory, memory_x, 712 + (640 * byte), f"MEMORY{bits}"))
        picks.append(await d.chip(bus_multiplexer, pick_x, 456 + (640 * byte), f"RESULT OR MEMORY{bits}"))
        for bit in range(8):
            number = (8 * byte) + bit
            await d.wire(pins[f"DataIn[{number}]"], memories[byte][f"DataIn[{bit}]"], x=304 + (32 * number))
            await d.wire(pins[f"Result[{number}]"], picks[byte][f"In0[{bit}]"], x=result_x + (32 * number))
            await d.wire(memories[byte][f"DataOut[{bit}]"], picks[byte][f"In1[{bit}]"], x=read_x + (32 * bit))
            await d.join(
                picks[byte][f"Out[{bit}]"], await d.led(f"DataOut[{number}]", pick_x + 368, 176 + (80 * number))
            )
    # Bits 6 and 7 of the address have no place to go: the memory has 64 words.
    for bit in range(6):
        await d.branch(pins[f"Address[{bit}]"], 112 + (32 * bit), *(chip[f"Address[{bit}]"] for chip in memories))
    for place, (name, target) in enumerate((("MemWrite", "WriteEnable"), ("Clock", "Clock"), ("Reset", "Reset"))):
        await d.branch(pins[name], controls_x + (48 * place), *(chip[target] for chip in memories))
    await d.branch(pins["MemRead"], pick_x - 80, *(chip["Sel"] for chip in picks))


@dataclass(frozen=True)
class SmallCpu:
    """An 8-bit CPU that still needs the gates that say when it works.

    wires has the ends of the wires of Clock, Reset, ProgWrite and RegProgWrite, at the
    left of the free place under the memory. The other pins need the signals that let the
    CPU take the next instruction, and write its result.
    """

    wires: "dict[str, Pin]"
    next_instruction: Pin
    keep_instruction: Pin
    write_register: Pin
    write_memory: Pin


# What the two 8-bit CPUs can do, for their notes.
SMALL_CPU_TABLE = table(
    "Bits 3 to 7 | Instruction | What it does with N, which is bits 0 to 2",
    "0 or 8 | ADD | R0 = R0 + RN",
    "1 or 9 | SUB | R0 = R0 - RN",
    "2 or 10 | AND | R0 = R0 AND RN",
    "3 or 11 | OR | R0 = R0 OR RN",
    "4 or 12 | XOR | R0 = R0 XOR RN",
    "5 or 13 | NOT | R0 = NOT R0",
    "6 or 14 | SHL | R0 = R0 times 2",
    "7 or 15 | SHR | R0 = R0 divided by 2",
    "16 to 23 | Load | R0 = word N of the memory",
    "24 to 31 | Store | Word N of the memory = R0",
)

# The height of the registers of the 8-bit CPUs. All the other parts are placed from there.
SMALL_CPU_Y = 2536


async def small_cpu(
    d: Drawing, instruction: str, *, fetch: str, decode: str, execute: str, memory: str, registers: str, pick: str
) -> SmallCpu:
    """Draw what the two 8-bit CPUs have in common: everything but the gates that say when it works.

    instruction is the output of the fetch stage that has the instruction to run, and the other
    parameters are the names of the ICs. The CPU does one operation with register 0 and another
    register, and puts the result in register 0.
    """
    names = [
        "Clock",
        "Reset",
        *bus("ProgAddr", 8),
        *bus("ProgData", 8),
        "ProgWrite",
        *bus("RegProgAddr", 3),
        *bus("RegProgData", 8),
        "RegProgWrite",
    ]
    y = SMALL_CPU_Y
    pins = dict(zip(names, await d.switches(names, 0, y + 1328, 80, running=True), strict=True))

    # The heights are such that the wires of the instruction, the registers and the ALU are straight.
    fetch_chip = await d.chip(fetch, 912, y - (232 if instruction == "RawInstr" else 360), "FETCH")
    decode_chip = await d.chip(decode, 1776, y + 904, "DECODE")
    pick_chip = await d.chip(pick, 2240, y + 56, "WRITE DATA")
    registers_chip = await d.chip(registers, 2912, y, "REGISTERS")
    execute_chip = await d.chip(execute, 3424, y + 24, "EXECUTE")
    memory_chip = await d.chip(memory, 4144, y - 232, "MEMORY")
    leds_x = 4624

    # The instruction goes up to the outputs. Its first 3 bits are a register or an address, and
    # go on to the registers and the memory. The others say what to do, and go down to DECODE.
    for bit in range(8):
        value = await d.go(fetch_chip[f"PC[{bit}]"], x=1040 + (32 * bit))
        led = await d.led(f"PC[{bit}]", leds_x, 176 + (80 * bit), "Blue")
        await d.wire(value, led, y=led.y)
        value = await d.go(fetch_chip[f"{instruction}[{bit}]"], x=1296 + (32 * bit))
        led = await d.led(f"Instruction[{bit}]", leds_x, 816 + (80 * bit), "Purple")
        await d.wire(value, led, y=led.y)
        if bit < 3:
            value = await d.branch(value, 2832 - (32 * bit), registers_chip[f"ReadAddr2[{bit}]"])
            await d.wire(value, memory_chip[f"Address[{bit}]"], x=3648 + (32 * bit))
        else:
            await d.wire(value, decode_chip[f"OpCode[{bit - 3}]"], x=1712 - (32 * (bit - 3)))

    # The registers go to the ALU, its result to the memory, and what comes out back to the registers.
    for bit in range(8):
        value = await d.go(registers_chip[f"ReadData1[{bit}]"], x=3040 + (32 * bit))
        await d.join(value, execute_chip[f"OperandA[{bit}]"])
        await d.wire(value, memory_chip[f"DataIn[{bit}]"], y=memory_chip[f"DataIn[{bit}]"].y)
        await d.wire(registers_chip[f"ReadData2[{bit}]"], execute_chip[f"OperandB[{bit}]"])
        await d.wire(execute_chip[f"Result[{bit}]"], memory_chip[f"Result[{bit}]"], x=3760 + (32 * bit))
        led = await d.led(f"Result[{bit}]", leds_x, 1456 + (80 * bit))
        value = await d.go(await d.go(memory_chip[f"DataOut[{bit}]"], x=4272 + (32 * bit)), y=led.y)
        await d.join(value, led)
        await d.wire(value, pick_chip[f"In0[{bit}]"], x=1776 + (48 * (7 - bit)))
        await d.wire(pins[f"RegProgData[{bit}]"], pick_chip[f"In1[{bit}]"], x=1904 + (32 * bit))
        await d.wire(pick_chip[f"Out[{bit}]"], registers_chip[f"DataIn[{bit}]"])
    await d.wire(execute_chip["Zero"], await d.led("Zero", leds_x, execute_chip["Zero"].y, "Red"))
    await d.wire(execute_chip["Sign"], await d.led("Sign", leds_x, execute_chip["Zero"].y + 96, "Red"), x=4496)

    # The program comes in from the switches.
    for bit in range(8):
        await d.wire(pins[f"ProgAddr[{bit}]"], fetch_chip[f"ProgAddr[{bit}]"], x=304 + (32 * bit))
        await d.wire(pins[f"ProgData[{bit}]"], fetch_chip[f"ProgData[{bit}]"], x=560 + (32 * bit))
    prog_write = await d.branch(pins["ProgWrite"], 832, fetch_chip["ProgWrite"])
    clock = await d.branch(pins["Clock"], 112, fetch_chip["Clock"])
    clock = await d.branch(clock, 2816, registers_chip["Clock"])
    clock = await d.branch(clock, 3552, memory_chip["Clock"])
    reset = await d.branch(pins["Reset"], 160, fetch_chip["Reset"])
    reset = await d.branch(reset, 3600, memory_chip["Reset"])

    # What DECODE says. A write also needs a signal that says when, and RegProgWrite always writes.
    for bit in range(3):
        await d.wire(decode_chip[f"ALUOp[{bit}]"], execute_chip[f"ALUOp[{bit}]"], x=3296 + (32 * bit))
    await d.wire(decode_chip["MemRead"], memory_chip["MemRead"], x=4032)
    write_memory = await d.gate("And", 3952, y + 360)
    await d.wire(decode_chip["MemWrite"], write_memory.ins[0], x=3840)
    await d.wire(write_memory.out, memory_chip["MemWrite"], x=4080)
    write_register = await d.gate("And", 2352, y + 360)
    await d.wire(decode_chip["RegWrite"], write_register.ins[0], x=2240)
    any_write = await d.gate("Or", 2528, y + 424)
    await d.wire(write_register.out, any_write.ins[0], x=2464)
    await d.wire(any_write.out, registers_chip["WriteEnable"], x=2768)

    # An instruction always writes register 0: RegProgAddr only gets through with RegProgWrite.
    addresses = [await d.gate("And", 2352, y + 800 + (96 * bit)) for bit in range(3)]
    for bit, gate in enumerate(addresses):
        await d.wire(pins[f"RegProgAddr[{bit}]"], gate.ins[1], x=2240 + (32 * bit))
        await d.wire(gate.out, registers_chip[f"WriteAddr[{bit}]"], x=2656 + (32 * bit))
    prog_register = await d.branch(
        pins["RegProgWrite"], 2176, *(gate.ins[0] for gate in addresses), any_write.ins[1], pick_chip["Sel"]
    )

    return SmallCpu(
        {"Clock": clock, "Reset": reset, "ProgWrite": prog_write, "RegProgWrite": prog_register},
        fetch_chip["PCInc"],
        fetch_chip["InstrLoad"],
        write_register.ins[1],
        write_memory.ins[1],
    )
