# Element Reference and IC Generator Guide

What a script needs to know to build a circuit through the MCP server: the ports and
the size of each element, where to place it, and how the IC generators in
`Tests/Integration/IC/Generators/` are written.

## Elements

`x` and `y` are the top left corner of the 64×64 body of an element. The server does not
snap them to a grid. The sizes below are what `create_element` returns: the body and its
ports, without the label.

| Type | Inputs | Outputs | Size |
| --- | --- | --- | --- |
| `InputSwitch`, `InputButton`, `InputVcc`, `InputGnd`, `Clock` | none | 1 | 70×64 |
| `InputRotary` | none | 2 to 16: `0`, `1`... | 64×76 to 76×76 |
| `And`, `Or`, `Nand`, `Nor`, `Xor`, `Xnor` | 2 to 8 | 1 | 76×64 to 76×124 |
| `Not` | 1 | 1 | 76×64 |
| `Mux` | 3 to 11: `In0`..., `S0`... | `Out` | 64×64 to 70×158 |
| `Demux` | 2 to 4: `In`, `S0`... | 2 to 8: `Out0`... | 64×64 to 70×158 |
| `TruthTable` | 2 to 8: `A`, `B`... | 1 to 8: `S0`... | 76×64 to 76×124 |
| `DLatch` | `Data`, `Enable` | `Q`, `~Q` | 76×64 |
| `SRLatch` | `Set`, `Reset` | `Q`, `~Q` | 76×64 |
| `DFlipFlop` | `Data`, `Clock`, `~Preset`, `~Clear` | `Q`, `~Q` | 76×76 |
| `TFlipFlop` | `T`, `Clock`, `~Preset`, `~Clear` | `Q`, `~Q` | 76×76 |
| `JKFlipFlop` | `J`, `Clock`, `K`, `~Preset`, `~Clear` | `Q`, `~Q` | 76×76 |
| `SRFlipFlop` | `S`, `Clock`, `R`, `~Preset`, `~Clear` | `Q`, `~Q` | 76×76 |
| `Node` | 1 | 1 | 44×32 |
| `Led` | 1 to 4 | none | 70×64 |
| `Buzzer`, `AudioBox` | 1 | none | 74×68 |
| `Display7` | 8: G, F, E, D, A, B, DP, C | none | 76×64 |
| `Display14` | 15: G1, F, E, D, A, B, DP, C, G2, H, J, K, L, M, N | none | 76×124 |
| `Display16` | 17: G1, F, E, D1, D2, A1, A2, B, DP, C, G2, H, J, K, L, M, N | none | 76×140 |

- The ports are listed in index order. The ones in `code style` can also be given by name,
  in `source_port_label` and `target_port_label`.
- Give the ports of the displays by index: their names are translated, so they depend on the
  language of the app.
- `change_input_size` and `change_output_size` change the number of ports. They return the
  new size of the element.
- In a `Mux`, the select inputs come after the data inputs: with 4 data inputs, `S0` is
  input 4.
- `Text`, `Frame` and `Arrow` only decorate a circuit: they have no ports and do not become
  pins of an IC.
- A `Text` takes plain words in `label`, or headings, lists and tables in `text_html`:
  `<h1>`, `<h2>`, `<p>`, `<p class="small">`, `<ul>` and `<ol>` with `<li>`,
  `<table border="1">` with `<tr>`, `<th>` and `<td>`, and for the words `<b>`, `<i>`, `<u>`,
  `<sub>`, `<sup>`, `<br/>` and `<span class="blue">` (or `gray`, `green`, `orange`,
  `purple`). Paragraphs, headings and items also take `align="center"` or `align="right"`.
  Anything else is ignored, but every tag has to be closed.

An IC is 76 wide and grows up and down with its pins. For example, `level1_d_flip_flop`
is 64 high, `level6_ram_64x8` is 268 and `level9_cpu_16bit_risc` is 780. `instantiate_ic`
returns the size.

`list_ports` returns the ports of a placed element, with their names and the place where the
wires meet them. It is the way to draw straight wires, also after the element was turned or
got more inputs.

## How the circuits are drawn

The circuits in `Tests/Integration/IC/Components` are drawn like the examples of the app, so
that a person who opens one can follow it:

- **Words.** A title at the top left, one line under it that says what the circuit does, and
  a few sentences about how it does it.
- **Formatting** where it makes the words easier to read. A table for what has columns, with
  its heading and its explanation in the same text. A list with numbers for what happens in
  that order, and with bullets for the rest. Headings in a long explanation. Bold for the
  name that a line is about, not for every pin.
  No subscripts in names such as `R0`, because the labels of the parts can't have them, and no
  colors for the names of colors, because a text can't be red, yellow or pink.
- **Frames** around the parts that work together: Blue for logic, Green for memory and
  results, Orange and Purple for the rest. A table has no frame.
- **Arrows** only for what the wires don't show, such as the direction in which bits move.
- **Direction.** Inputs are on the left, outputs on the right, and signals go to the right.
  What goes back goes over or under the parts.
- **Wires** are straight, and turn at nodes. A curve is fine between two parts that are side
  by side, when the wires don't cross much.
- **Small circuits out of gates, large ones out of ICs.** A circuit with hundreds of gates
  can't be followed.

The places are in steps of 16, which is the distance between two ports. What helps to place
the parts:

| What | How much |
| --- | --- |
| From the left side of an element to its outputs | 64 |
| Between two ports on the same side | 16, half of them above the middle and half below |
| Between two switches or LEDs, one below the other | 80 or more, because of the labels |
| Between two vertical wires, side by side | 32 |
| The same, if the wire on the right turns in a lower row | 48 |
| From a port to a node | 48 or more |
| The label of an IC, which is written downwards below it | about 10 for each letter |

Wires that turn towards the ports of an IC don't cross if they are in the right order. When
they come from below, the wire for the top port is the one on the left. When they come from
above, it is the one on the right.

`TestICFixtureLayout` fails if in a saved component two parts or labels overlap, a frame cuts
through a part, or a wire passes over a part or over a port that it isn't connected to.

## Pins of an IC

When a circuit is used as an IC, its `InputSwitch` and `Clock` elements become the inputs
and its `Led` elements the outputs. `InputVcc` and `InputGnd` stay inside.

- **Name:** the label of the element. Names are written like `WriteEnable`, `Q_bar` or, for
  the bits of a bus, `DataIn[0]`.
- **Order:** by position, from top to bottom and then from left to right. Moving a switch
  can change the index of every pin, so connect ICs by pin name, never by index.
- **Unconnected inputs:** they read the state that the switch was saved with. Use
  `switch(..., on=True)` for an input that has to be 1 when nothing is connected to it, such
  as an active-low `Clear`.

`save` refuses a circuit with badly named pins, repeated names, or a bus whose bits are not
together and in order.

## Writing a generator

```python
"""
Half adder

Inputs: A, B
Outputs: Sum (A Xor B), Carry (A And B)
"""

from ic_drawing import Drawing, run


async def draw(d: Drawing) -> None:
    """Draw the adder."""
    await d.title("Half adder", "Adds two bits. Sum is worth 1, and Carry is worth 2.")

    a = await d.switch("A", 0, 176)
    b = await d.switch("B", 0, 256)
    sum_ = await d.gate("Xor", 272, 184)
    carry = await d.gate("And", 272, 312)
    # A wire across to x = 128, and from there up and down to the two gates
    await d.branch(a.out, 128, sum_.ins[0], carry.ins[1])
    await d.branch(b.out, 176, sum_.ins[1], carry.ins[0])
    await d.leds([sum_.out, carry.out], ["Sum", "Carry"], 432)

    await d.frame("One gate for each digit", 224, 128, 288, 256)


if __name__ == "__main__":
    run("level2_half_adder", draw)
```

- `x` is the left side of a part, where its inputs are. `y` is the middle of its height, where
  a port that is alone on its side is.
- `create_X.py` makes `Components/X.panda`, with the same X.
- Write the names of the components it uses as plain strings (`"level1_d_flip_flop"`) in the
  script itself. `run_all_generators.py` reads them there to run the scripts in the right
  order.
- `ic_shapes.py` has the drawings of the circuits that only differ in size, such as the
  decoders and the multiplexers. They take the names of the components as parameters.
- Anything that goes wrong stops the script with a message, and it exits with 1.

`ic_drawing.py` has all that a circuit is drawn with:

| Method | What it draws |
| --- | --- |
| `switch`, `switches`, `led`, `leds` | The inputs and outputs |
| `gate`, `mux`, `chip`, `part` | A gate, a multiplexer, an IC, and any other element |
| `join` | One wire, straight or as a curve |
| `wire`, `route` | A wire that turns, once or many times |
| `go` | A wire to a node, to go on from there |
| `branch`, `rail`, `rows`, `columns`, `rise` | A wire that goes to many parts |
| `title`, `text`, `notes` | The words |
| `frame`, `arrow` | What is around the parts, and between them |

`text` writes plain words. `notes` writes one text out of blocks: any words are a paragraph,
and `heading`, `steps`, `points` and `table` make the others. It leaves the right space
between them.

```python
await d.notes(
    560,
    128,
    heading("A + B"),
    table("A | B | Carry | Sum", "0 | 0 | 0 | 0", "0 | 1 | 0 | 1", "1 | 0 | 0 | 1", "1 | 1 | 1 | 0"),
    "With both at 1, the result is 2, which is <b>10</b> in binary.",
    width=320,
)
```

A table is as wide as its words, up to the width of the text. In a text that is too narrow for
it, the words in the cells wrap.

## Running the generators

```bash
# All of them, in order of their dependencies
python3 Tests/Integration/IC/Generators/run_all_generators.py --jobs 4

# Are the saved components what the generators make? Saves nothing
python3 Tests/Integration/IC/Generators/run_all_generators.py --check --jobs 4
```

The client looks for the app in the build directories of the CMake presets. To use another
one, set `WIREDPANDA_EXE` to its path. On a computer without a display, also set
`QT_QPA_PLATFORM=offscreen`.
