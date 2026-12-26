# Student examples ledger

Example circuits that show what students can build with wiRedPanda, and what the app still lacks for them. Some will
also appear in the "What students build" part of the presentation video.

- **Branch:** `after-stack`, from `master`. One commit for each example.
- **Size** is a rough guess, compared with Flappy Panda, which is large.
- **★** suggested first. **†** was in the student videos on the old site.

## Done

30 examples in `Examples/`, each with a test in `Tests/Integration/TestExamples.cpp`:

| Kind | Examples |
| --- | --- |
| For the first start | `welcome` |
| Arcade games | `flappy-panda`, `panda-run`, `panda-race`, `bamboo-catch` |
| Puzzles and party games | `panda-says`, `tic-tac-toe`, `good-night`, `memory-cards`, `rock-paper-scissors`, `reaction-timer`, `quiz-buzzer` |
| Machines from everyday life | `elevator`, `traffic-lights`, `vending-machine`, `washing-machine`, `microwave`, `safe`, `parking-lot`, `railway-crossing`, `house-alarm`, `water-tank` |
| Clocks and music | `digital-clock`, `stopwatch`, `music-box` |
| How computers work | `small-cpu`, `sorting-machine`, `game-of-life`, `message-sign`, `secret-messages` |

**Not checked yet:**

- **The web version:** none was tried there.
- **Sounds:** only when they start was measured. Nobody has listened to `welcome`, `flappy-panda`, `panda-says`,
  `elevator`, `quiz-buzzer`, `water-tank`, `railway-crossing`, `house-alarm`, `music-box`, `bamboo-catch`, `safe`,
  `washing-machine`, `microwave`, `digital-clock`, `good-night` and `panda-race`.
- **How hard they are:** nobody has played `panda-race`, where a row can come every 0.57 s after 20 points, or
  `panda-run`, where the right moment to jump lasts 0.23 s by day and 0.16 s at night.
- **Small things:** the P key of `traffic-lights`, and the end of `stopwatch` at 9:59.9, which its test leaves out.

### To know when changing them

- **`welcome`:** the welcome tour opens it, on the first start only, and points at its boxes by their titles. A renamed box
  needs a new `target` in `App/Resources/Tours/welcome.json`. A second tour uses `waveforms.panda` in the same folder,
  which isn't in the Examples menu.
- **`small-cpu`:** has no truth tables, on purpose. Its `PACE` chip keeps everything cleared until the clock first goes
  low.
- **`flappy-panda`** has no frames or texts: they stay on the screen when the gates are hidden, and the game is played
  with the circuit hidden.
- **Language:** the texts of the tours can be translated. The ones in the circuits are only in English.
- **The scripts that drew them** are in `demo-media/` (ignored by git), a folder for each. `board.py` finds wires that go
  over something else, and `check.py` plays the circuit against a model of its rules. The older ones write texts without
  formatting, and `formatted-texts/ex.py` formatted them afterwards, so a circuit that is drawn again needs its texts
  from there.

## How the examples are drawn

The 23 circuits that are a single file in `Examples/` are drawn in one style, which new examples should follow:

- **A title** at the top left, and under it one line that says what the circuit does.
- **Frames** around the parts that work together, each with a short title: blue for logic, green for memory or
  results, and orange, purple and gray for the rest. A table has no frame.
- **An explanation** below the circuit or at its right: how to read it, and something to try. A heading and what is
  under it are one text.
- **Formatting** where it helps: a table for what has columns, a list with numbers for steps, bullets for things to
  try or to explain one by one, and bold for the name that a line is about. A name such as `R0` has no subscript, because
  the labels of the parts can't have one. A text can't be red, yellow or pink, so don't color the names of those colors.
- **Straight wires** with nodes at the corners. No wire goes over a pin, a node, a label or a frame's title that
  isn't its own, because it would look connected.
- **Labels** on the inputs and outputs, except where something beside them already says it: a node with a label, or
  the display itself.

Things to keep when changing them:

- **Pins:** many are used as chips. The order of a chip's pins comes from where its inputs and outputs are, from
  top to bottom and then from left to right, and their names come from the labels.
- **Saved switches:** a pin with nothing connected to it takes the value that its switch was saved with.
- **`nested.panda`** is also made by `Tests/Fixtures/generate_inline_ic_fixtures.py`: change both.
- **`display-4bits.panda`** has a saved waveform, `display-4bits.txt`, that a test compares it with.

## Ideas

18 are left. The drum machine (36) is the one suggested next, if the missed sounds (P2) can be solved.

**Checked** says how far each idea was tested. None has been built as a finished circuit, and the gates were not counted.

- `rules`: its registers and LEDs were listed and added up, and the part that could fail was simulated in
  Python the way the circuit would do it (12 ideas).
- `parts`: only its registers and LEDs were listed and added up; the rules are simple (4 ideas).
- `estimate`: a rough count, and nothing was simulated (2 ideas).

**Feasibility.** `easy`: nothing new to solve. `good`: one part needs care. `hard`: several parts do.
The flip-flop and LED counts are for the design described, and will change a little when it is built.
For comparison, the first version of Flappy Panda has 183 flip-flops.

What was tried in the app, in a release build on the user's computer:

- **Keys:** letters, digits, Enter and the arrow keys work as triggers, also two at once. If an element is
  selected, the arrow keys move it instead, so players must click an empty area first.
- **Clocks** keep time: within 0.3 % over 20 seconds, from 1 to 200 Hz.
- **Size:** 512 flip-flops with 512 LEDs ran at full speed at 20 Hz with the wires hidden.
- **Buzzers** start 10 to 37 ms after their input, and never failed. Each plays one fixed tone.
- **Audio boxes** start about 33 to 44 ms after their input, but 1 to 3 of every 24 pulses made no sound.
  They repeat the file while the input is on, and stop as soon as it goes off, so a short sound needs a
  file that ends in silence and a pulse long enough for it.
- **Truth tables** take 8 inputs and give 8 outputs: 256 rows of 8 bits, enough for a program, a song or a
  text.

What the app does not have:

- **No memory element that the circuit can write to.** What it must remember takes flip-flops, so large
  boards and recordings are the costly part.
- **An LED shows up to 16 images, but can't move.** Movement takes one LED for every 8 positions.
- **Random numbers** come from a counter that never stops, read when the player acts. Without a player, the
  7-bit one of Flappy Panda soon repeats itself.

The scripts are in `demo-media/example-checks/` (ignored by git): `rules.py`, `parts.py` and `probe.cpp`.

### Circuits to reuse

`Tests/Integration/IC/Components/` has 74 circuits, from flip-flops to three CPUs, made by the scripts in
`Tests/Integration/IC/Generators/` and with their own tests.

| Circuit | Useful for |
| --- | --- |
| `level3_bcd_7segment_decoder` | Numbers on the app's 7-segment display |
| `level4_ripple_adder_4bit`, `level6_ripple_adder_8bit` | Calculator |
| `level4_register_4bit`, `level6_register_8bit` | Calculator |
| `level2_priority_encoder_8to3` | Keypads |
| `level3_comparator_4bit` | Comparing two numbers |
| `level2_decoder_*`, `level2_mux_*` | Many |

**Don't reuse the complete CPUs** (`level9_*`) for an example: they have no jumps, so a program can't repeat only a part of
itself. Their program memory is empty at the start and has to be typed in with switches. They are also slow to open.

**The counters and shift registers** build their flip-flops from gates. The app's own flip-flops are simpler and smaller.

A circuit made of other chips needs all their files next to it, or embedded in it.

### Arcade games

| No. | Example | What it does | Size | Feasibility | Flip-flops | LEDs | Truth tables | Checked | What was found |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Pong ★ | Two players, ball, score | medium | good | 44 | 105 | 0 | rules | A player who follows the ball can always reach it. The ball jumps 16 pixels at a time; smoother needs more LEDs |
| 3 | Space shooter | Ship, shots, rows of invaders | large | hard | 69 | 147 | 1 | rules | Finding the invader that was hit works by subtracting the group's position. Many separate moving parts |
| 5 | Frogger | Cross the road and the river | large | good | 113 | 56 | 10 | rules | Each lane is a fixed pattern and a counter, with no row of flip-flops. There is always a way across. The logs carry the frog |
| 6 | Breakout | Paddle, ball, bricks | large | good | 73 | 138 | 0 | rules | A ball that moves diagonally does reach every brick. Looking sideways, up and diagonally tells which side was hit |
| 7 | Snake ★ | A growing body, which is hard in hardware | very large | hard | 427 | 70 | 0 | rules | The rule for the body works. A counter of 6 bits in each of 64 cells makes it the largest here; 4 bits limit the snake to 15 and save 128 |
| 8 | Tetris-style blocks † | Falling blocks and full lines; the hardest one here | very large | hard | 215 | 168 | 2 | rules | Looking at one square at a time and removing one line at a time works, in at most 8 turns of the clock. Large, with many steps to control |
| 9 | Bowling † | Aim, power, pins, score | medium | good | 58 | 30 | 2 | rules | Two small bonus counters score strikes and spares correctly. The pins that fall come from truth tables |

### Puzzles and party games

| No. | Example | What it does | Size | Feasibility | Flip-flops | LEDs | Truth tables | Checked | What was found |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 12 | Mastermind † | Guess the hidden code from the hints | large | good | 184 | 56 | 19 | rules | Counting each colour gives the right hints. Showing 8 earlier guesses takes most of the flip-flops |
| 14 | Connect Four | Two players | large | good | 89 | 48 | 0 | rules | 69 lines for each player, each with its own gate. Repetitive, not difficult |
| 15 | Minesweeper | A small board | large | good | 122 | 41 | 36 | rules | Cells that open by themselves are right, in at most 8 turns. 36 cells to click |
| 19 | Hangman | On 16-segment displays | medium | good | 47 | 16 | 16 | parts | 26 letter keys, and up to 256 words of 6 letters in truth tables. An LED has only 16 images, so each letter takes two. One language only |
| 45 | Checkers | Two players, and later against the circuit | large | good | about 115 | about 35 | 0 | estimate | Only 32 squares are used, with 3 bits each: a light then has one input left to mark the piece. One small chip compares "from" and "to" for the whole board. To force captures, it looks at 32 squares in 4 directions, about 1.3 s at 100 Hz. Simple rules: the Brazilian ones, with kings that move any distance and the most pieces to take, are much harder. An opponent that looks one move ahead is possible. 32 buttons, so P15 first |
| 46 | Chess | Two players | very large | hard | about 305 | 64 and the marks | 0 | estimate | 256 flip-flops are the board. A light has 16 images, and 13 of them are the pieces and the empty square, so the marks need lights of their own. Legal moves and "check" are possible: a counter walks along the path. Checkmate would take 5 to 30 s, so the players decide it. No opponent. Better after the Memory and the Pixel screen |

### Music, machines and computers

| No. | Example | What it does | Size | Feasibility | Flip-flops | LEDs | Truth tables | Checked | What was found |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | Robot vacuum | Turns at walls | medium | good | 83 | 67 | 1 | rules | Wandering at random fails: it repeats itself or takes minutes. Going to a dirty neighbour first always finishes, usually in about 125 steps |
| 35 | Piano | Records and replays | medium | good | 140 | 18 | 2 | parts | Records 32 steps, one note at a time, in rows that turn in a circle. One buzzer for each key |
| 36 | Drum machine ★ | A 16-step grid | small | good | 4 | 18 | 0 | parts | The 64 switches are the memory. Audio boxes missed 4 to 13 % of the hits; that has to be solved first |
| 37 | Guitar Panda † | A rhythm game | large | good | 79 | 59 | 1 | parts | One truth table holds the notes and the melody, 256 steps. Buzzers are fast enough |
| 39 | Calculator † ★ | A keypad and a digit display | large | good | 83 | 11 | 8 | rules | All four operations work, one digit at a time, in at most 40 turns of the clock. Multiplying and dividing need not wait |

## What every example needs

- **Original artwork and names.** Several titles above belong to other products (Simon, Tetris,
  Frogger, Mastermind). Each needs a name and look of our own, as Flappy Panda has.
- **The right place.** A single file goes straight into `Examples/`. Several files (chips, images) go
  into `Examples/<name>/`, with the main circuit named `<name>.panda`; the menu lists only that one.
- **Images next to the circuit.** The app saves only their file names, not their folders.
- **A test** named after the file, in `Tests/Integration/TestExamples.cpp`; `testEveryExampleHasATest`
  fails without one. Look chips up by label once, not at every turn, because that search is slow. A
  test function has 60 seconds at most.
- **A look in both themes.** The app's own labels change colour with the theme.
- **A note on hiding the circuit,** if the example looks better without it: View menu, Wires (Ctrl+1)
  and Gates (Ctrl+2).
- **The user's approval.** They try it before it counts as done. Ask before pushing.

## What gets in the way

Nothing blocks any idea completely. These make the examples bigger, slower or worse for learning. **Seen**
means it was met or measured; **code** means it was only read in the code.

### Missing in the app

| No. | What | Known from | Makes harder | How to get around it |
| --- | --- | --- | --- | --- |
| A1 | Nothing can move on screen: an LED shows its images in one place | seen | Pong and Breakout (96 LEDs for the ball), Space shooter (138 for invaders and shots) | One LED for every 8 positions |
| A2 | No memory that the circuit can write to | seen | Snake (384 of 427 flip-flops), Tetris-style blocks (160 of 215), Mastermind, Piano | Flip-flops, or smaller boards |
| A3 | The live values inside a chip can't be seen | code | Learning, in every example made of chips | Show what matters on the main sheet |
| A4 | An LED has at most 16 images | seen | Letters: Hangman | Two LEDs for each letter |
| A5 | A buzzer plays one fixed tone | code | Piano, Guitar Panda | One buzzer for each note, 13 to 15 of them |
| A6 | No way to open an example with its circuit hidden | seen | Every game | A note asking for Ctrl+1 and Ctrl+2 |
| A7 | No random numbers | seen | Most games | A counter that never stops, read when the player acts |
| A8 | Images can't be stored in the circuit's file | seen | Every example with artwork | A folder for each example |

### Problems in the app

"Fixed" says where a fix already exists. The plan branches (`02-master-fixes` and later) are the work of another
agent and are not merged into `master` or this branch.

| No. | What | Known from | Affects | Fixed |
| --- | --- | --- | --- | --- |
| P1 | Versions 5.2.0 to 5.2.2 have the counter bug | seen | Anyone who opens an example in a released version | On `master`, not released |
| P2 | Audio boxes miss 1 to 3 of every 24 short sounds | seen | Drum machine, which depends on them | No |
| P3 | Drawing many wires is slow | seen | Big examples with the circuit visible | No. The user's GPU work should fix it |
| P4 | Space also pans the canvas, if the mouse moves while it is held | code | Games that use Space, Flappy Panda included | No. The Interact mode would solve it |
| P5 | Arrow keys move the selected element instead of playing | code | Games that use the arrows | No. The Interact mode would solve it |
| P6 | Labels change colour with the theme | seen | Artwork behind buttons | No |
| P7 | When a file is opened, a flipped chip is about 64 pixels away from its place, the name of a turned chip is too, and the pins of a flipped or turned LED with larger images are inside the image | seen | Every example with flipped or turned parts | On `02-master-fixes` (P2.22 there) |
| P9 | After a change of theme, the waves of a wireless node keep the old colours until its value changes | seen | Examples with wireless nodes | On `04-element-presentation` (P4.2d there) |
| P10 | A click also selects a button, so it stays tinted afterwards | code | Boards made of buttons with images, such as tic-tac-toe | No. The Interact mode would solve it |
| P11 | With `--mcp`, an app that ends with changed circuits still open leaves their autosaves, and the user's app then opens them as recovered files | seen | Anyone who runs scripts: two days of work left 54 files | No. Save or close each circuit (`close_circuit`), and then close its input |
| P12 | `disconnect_elements` can't say which wire to remove, when there are several between two elements | code | Scripts that change a circuit | No |
| P13 | `set_element_properties` accepts colours that don't exist, and the LED is drawn white | seen | Scripts that build a circuit | On `02-master-fixes` (P2.19 there) |
| P14 | A text inside a chip is laid out when the chip is loaded, though nobody sees it. With a table that is slow: the 8-bit single-cycle CPU takes 54 s of processor time to load instead of 21 | seen | Big circuits made of chips: `small-cpu` takes about 5 s to open instead of 1, and `secret-messages` about 6 s | Not yet. The plan branches read a chip's file once for all its copies (P5.2 there), and P8.15 there is to stop building the parts for each copy. They don't have formatted texts. Two fixes for `after-stack` are paused, until there is a plan to separate the inside of a chip from its drawing: a chip that doesn't build its texts, frames and arrows, and a text that is laid out only when it is in a scene |
| P15 | A click during which the mouse moves 4 canvas pixels or more drags the button to another place, because every part can be moved and a button passes the press on. At a zoom of 50 % that is only 2 pixels on the screen | code | Every example with buttons, the fast games above all | No. Planned: see "The drag fix" |
| P16 | A buzzer with its own image shows the standard one until it has sounded for the first time | seen | Artwork for buzzers | No |
| P17 | The labels ask for a font called "Sans Serif", which Windows doesn't have, so their look can change from one start of the app to the next | seen | Pictures of the examples | On `02-master-fixes` (P2.92 there) |
| P18 | The whole app can stop for up to 0.9 s when a buzzer starts. The clocks then catch up, and a short sound can be lost | seen, once, with other copies of the app running | Every example with sound | No. Not measured properly yet |
| P19 | An app with `--mcp` can hang if a script sends many commands without reading the answers: `std::cin.get()` waits in `MCP/Server/Core/MCPProcessor.cpp` while `std::cin` is tied to `std::cout` | code | Scripts that build a circuit | No. `std::cin.tie(nullptr)` should correct it, but it was not tried |
| P20 | When the app stops for less than 5 s, its clocks catch up with one edge at each update, 1 ms apart. A circuit that needs two updates after an edge can then go wrong: see "After a stop of the app" | seen, with stops of 0.1 to 1 s | Parking lot, Flappy Panda, Panda Race, railway crossing and washing machine; the water tank too, with a faster clock | Not yet. In plan 6 (§2.12 there) |
| P21 | A wireless node that sends and one that receives have the same icon, only mirrored. When a node is turned or mirrored, only the small pin tells which one it is: a circle on a sender, a triangle on a receiver | seen, in the parking lot | Every example with mirrored wireless nodes | No. Waits for the other developers: see "Wireless nodes: sender or receiver". A selected wire or node now shows its whole channel, which helps |

**To get around P7:** don't flip chips, write the name of a turned chip as a text, and give a flipped or turned LED
a first image (number 0) of the same size as the others.

### After a stop of the app (P20)

A flip-flop stores the value that D had at the update before the edge. One that is cleared through its clear pin
changes at the update after the edge. When the next edge comes at once, the flip-flop behind it still sees the old
value: the parking lot counts one car twice, and stays wrong.

The examples with a clock, old and new, were compared with a copy that settles after each edge, with random presses:

- With one update for each edge, the examples in P20 end in another state. The house alarm does too, but only for a
  moment. No difference was found in the others. The small CPU was too slow for this, but its own test already gives
  it one update for each edge.
- With two updates for each edge, one clock at a time, those seven are right too. So the circuits are good, and
  nothing has to change in them.

Plan 6 of the stack solves it: each edge that is due runs in the order of time, and the circuit settles after each
one. A smaller correction was tried and not kept: a late edge waited until the circuit had settled. It repaired the
parking lot, but not all the circuits with several clocks, because their edges also need the right order.

The tests of the examples give the circuit enough updates, so they don't see this. After the stack, compare the
examples again.

### The drag fix (P15)

**Status:** planned, not started. The plan branches don't have it. It is for Edit, where buttons and switches keep
working; in the Interact mode nothing can be dragged.

**Why it happens:** Qt moves a part from the first movement of the mouse, and parts jump in steps of 8 canvas
pixels, so 4 of them are enough for a step.

**The fix**, in `App/Scene/SceneInteraction.cpp`, for every part and not only for buttons:

1. After a press, the canvas ignores the mouse until it is as far away as Qt's usual drag distance
   (`QApplication::startDragDistance()`, normally 10 pixels), measured on the screen, so the zoom doesn't matter.
   Dragging from the palette already does this.
2. From there the part goes right under the mouse, as today. A single step is still possible, by dragging out
   and back.
3. The canvas also stops scrolling when a button near the edge of the window is pressed.

**With it:** a switch and a rotary switch change at the press today, so moving one also changes it. They should
change at the release, and only if nothing was dragged. A button still reacts to the press, and lets go when a
drag starts.

**Tests:** a shaky click, a real drag, a circuit that is zoomed out, and a switch that is moved without changing.

**What stays:** a click that slides further than that distance still moves the part in Edit.

### Hard because of the example itself

- **Space shooter:** many separate objects that can hit each other.
- **Snake:** its size, because of A2.
- **Tetris-style blocks:** its size, and many steps to control in each move.
- **All of them:** original artwork, which has not been estimated.

### Not checked

- A chip in a loop with others is said to need more passes at each update than its parts would on one sheet.

### Suggested fixes, in order

Proposed, not confirmed by the user. "Ideas for the app" describes the new features.

1. Release a new version (P1), so that the examples work for everyone.
2. The missed sounds (P2), which are probably a bug.
3. The drag fix (P15), and then the Interact mode, which solves P4, P5 and P10 too. The user agreed to both, for
   later.
4. The autosaves of automated runs (P11).
5. The other new features, in the order given there.

P7, P9, P13, P17 and P20 come with the plan branches, so they need no other fix.

## Ideas for the app

What could be built to remove A1 to A8, with effort not a concern. All are proposals: none is designed in
detail, tried or confirmed by the user, except that the user agreed Inspect is a good idea and suggested the
Interact mode. The savings are estimates from the parts of each idea.

| Order | Feature | Removes | Also helps |
| --- | --- | --- | --- |
| 1 | Inspect the live values inside a chip | A3 | Every circuit made of chips, not only the examples |
| 2 | Images and sounds stored in the file | A8 | Sending an example to someone as one file |
| 3 | Sprite | A1, A4 | |
| 4 | Interact mode | | P4, P5, P10, P15 |
| 5 | Front panel | A6 | |
| 6 | Notes and "play once" | A5 | P2 |
| 7 | Pixel screen | A1, part of A2 | |
| 8 | Memory | A2 | Programs and songs, instead of truth tables |
| 9 | Text display | A4 | |
| 10 | Random | A7 | |

**The cost of each new element:** it must also work in saved files, waveforms, tests, translations and the
documentation, and in the Arduino and SystemVerilog exports where that makes sense.

**Learning:** Memory and Random hide something that students could build. They are for games; where memory
or random numbers are the lesson, build them from flip-flops. The others show or play things, and hide no
logic.

### Inspect the live values inside a chip

**Status:** idea, agreed to be a good one by the user. Not designed or started. It changes the app, so it is
separate from the examples.

**The need:** a student can open the ALU of the small CPU and see how it is built, but can't watch it add.
Every example made of chips would teach more with this.

**Why opening the chip can't do it:** what opens is the chip's blueprint, which all its copies share. A
circuit with four registers has one register blueprint and four sets of values, so the blueprint has no
values of its own to show. Live values belong to one chip on the sheet.

**What it would be:** a separate, read-only view of one chip in the running circuit, for example "Inspect"
in its context menu. Opening the blueprint to edit it stays as it is.

**To decide when designing it:**

- Where it appears: its own tab, a panel beside the circuit, or a live version of the preview that
  a chip's loupe opens, which is a still picture today.
- How to go into a chip inside a chip, and show the way back (CPU > ALU > adder).
- How to tell it apart from the blueprint, so that nobody tries to edit it.
- What happens to it when the chip is deleted, its blueprint changes, or the simulation restarts.

**A starting point in the code:** each chip on the sheet keeps its own inner elements and connections, with
their values (`m_internalElements` and `m_internalConnections` in `App/Element/IC.h`), and simulates them
itself (`App/Element/ICSimulation.h`). What is missing is a way to show them.

### Images and sounds stored in the file

Chips can already be stored inside a circuit's file (`App/Scene/ICRegistry.h`). The same for images and
sounds, keeping each one once however many elements use it. Flappy Panda would be one file instead of a
folder with 75 images. The user deferred this once; the Sprite makes it more useful.

### Sprite

An image with inputs for X, Y, which image, and visible. The circuit still works out every position.

- Pong and Breakout: 1 instead of 96 LEDs for the ball.
- Space shooter: about 17 instead of 138 for the invaders and shots.
- More select inputs than an LED, so not limited to 16 images. The LED stays as it is, because its images
  follow fixed colours that older files depend on.

### Interact mode

**Status:** outline agreed with the user on 2026-12-25, not started. The user suggested two modes, one for editing
and one for interacting, as other simulators have. A mockup comes before the code.

| | Edit | Interact |
| --- | --- | --- |
| Move, select, connect, delete | yes | no |
| Click on a button or a switch | works, as today | works |
| Letters and digits | go to the circuit, as today | go to the circuit |
| Space and the arrows | move the view and the parts, as today | go to the circuit |
| Drag on the empty canvas | selects | moves the view |
| Palette and properties | shown | hidden, so there is more room |

**Decided by the user: buttons and switches keep working in Edit.** Students connect a wire, flip a switch and look
at the light, again and again, and the exercises teach it that way. If only Interact had them, each quick test would
need two more clicks, and in Edit a switch would seem broken. So Edit still needs the drag fix (P15).

**Proposed:**

- One button in the toolbar and a shortcut change the mode. It isn't called "Play", because the toolbar already has
  a button for that, which starts and stops the simulation.
- A new circuit opens in Edit, and one from the Examples menu in Interact.
- If someone tries to drag a part in Interact, a short message says how to go back to Edit.
- The examples that suggest changes under "Try it" get a short note about Edit. 25 main sheets have
  that part so far; it was not counted in how many it changes the circuit.

**To decide when designing it:**

- The shortcut: letters, digits, Space and the arrows belong to the circuit in Interact.
- If each tab has its own mode, and if the file remembers it.
- If a double click still opens a chip in Interact.
- If a switch still marks the file as changed in Interact. Today each click on one is a step that can be undone.
- What the exercises, the tours and the waveform window do with it.

### Front panel

Part of the sheet is marked as the panel, and the file can open showing only that, with a button to show the
circuit. Good for the machines too, such as the calculator and the elevator. It builds on the Interact mode, which
already gives the keys to the circuit.

### Notes and "play once"

- **Buzzer:** with one input it works as today. With more, the others choose the note. Piano: 1 instead of
  13 buzzers.
- **Audio box:** a "play once" mode that starts when its input turns on and plays to the end, with the sound
  loaded in advance. It should fix the missed sounds (P2); not tried.

### Pixel screen

A grid, for example 16x16. The circuit sends a position and a colour, and the screen remembers them. For
Snake, Tetris-style blocks and the message sign.

### Memory

Address, data in, data out and write, up to 256 rows of 8 bits. It can start with contents and be read-only.
Its contents show live in a table, with the current row marked. With the Pixel screen, Snake could go from
427 flip-flops to well under 100.

### Text display

Takes the code of a letter and shows it, like the LCD modules used with an Arduino.

### Random

A new number at each turn of the clock. With a fixed seed, tests and waveforms can be repeated.

### Wireless nodes: sender or receiver

**Status:** designs drawn on 2026-12-25, not started. The user will check with the other developers before a design
is chosen. It corrects P21. Since then, selecting a wire or a node highlights its channel and shows dashed lines to
its receivers. That tells where a signal goes, but not which node sends while nothing is selected.

![The designs in every direction, in the light theme](wireless-nodes/designs-light.png)

![The same in the dark theme](wireless-nodes/designs-dark.png)

| Design | How it shows it | For | Against |
| --- | --- | --- | --- |
| A. Waves | They bulge away from a sender, and into a receiver | Changes only the icon | Too subtle to notice |
| B. Ring | A sender is a full circle, a receiver is a ring | Clear at a glance, also at a zoom of 50 % | Has to be learned |
| C. Arrow | Points to where the signal goes: to the waves, or to the wire | Explains itself | Hard to see at a zoom of 50 % |
| B + C | Ring and arrow together | Has the good side of both | The largest change of the look |

**Suggested: B + C.** Being full or a ring doesn't change when the node is turned or mirrored, and the arrow says what
it means.

**What stays the same with B, C or both:** normal nodes, the waves and their colors, all positions, and the saved
files. A moves the waves to the line of the wire, where they could go over something that is there today.

**When building it:**

- A node with its own image keeps it, so there only the waves and the pin say which one it is.
- The ring and its arrow need a light color in the dark theme.
- The drawing is in `App/Element/GraphicElements/Node.cpp`. The plan branches moved it to `NodePresenter`
  (`App/Presentation/PicturePresenters.h` there), so it is written once more for them.
- The pictures of the examples with wireless nodes have to be made again.

### Names of the pins of a chip

**Status:** designs drawn on 2026-12-26. None is chosen or started.

**The need:** to connect a wire to a chip, each pin has to be hovered until its name shows, one at a time.

![The designs, in the light theme](ic-pin-names/designs-light.png)

![The same in the dark theme](ic-pin-names/designs-dark.png)

| Design | For | Against |
| --- | --- | --- |
| A. Beside the pins | All names at once | Covers the wires next to the chip |
| B. Inside the chip, only the side that is needed | Covers no wire, and nothing moves | Tiny when zoomed out |
| C. A list, when a wire is dropped on the chip | Readable at any zoom, and typing filters it | Helps only while a wire is being drawn |
| D. Always inside, with wider chips | Nothing to hover | The output pins move, so existing circuits need new wires |
| B + C | Names while looking, and a list for big chips | The most work |

**Suggested: B + C,** starting with B. With the text at 8.5 pixels, 92 % of the 1,875 pin names of our 74 components fit
inside when only one side shows, and 33 % when both do. A longer name is cut in the middle, so that the number at its end
stays. The pictures use the names that the components have on `master`.

**When building it:**

- The names show only when the mouse is on a pin or a wire is brought to the chip. Over the rest of the chip, the panda and
  the loupe stay as they are.
- While a wire is drawn, only the pins that it can connect to show their names, and the ones with a wire are dimmed.
- The pin under the mouse keeps today's label too when zoomed out.
- Dropping a wire on the body of a chip does nothing today, so C takes nothing away.
- The names come from `ICLoader::buildPortLabels()`. The plan branches change how they are made and saved, not how they are
  shown.

## Tools to check the Arduino and SystemVerilog exports

**Status:** ideas from 2026-12-26. None was tried, and the user has not chosen any. The app writes both exports by
itself; these tools are only for the tests.

**Used today:**

- **SystemVerilog:** Icarus Verilog (`iverilog` and `vvp`) runs the export and compares it with the app, Yosys
  synthesizes it, and Verilator checks its style. One Ubuntu job of `build.yml` does this, with
  `CHECK_SYSTEMVERILOG_BEHAVIOR=1`. The other runs only compare the text with the saved files.
- **Arduino:** `g++` runs the sketch on the computer, wherever it is installed. `arduino-cli` and `simavr` run it on a
  simulated Mega, but no workflow installs them.

| Order | Tool | What it adds | In the plans? |
| --- | --- | --- | --- |
| T1 | `arduino-cli` and `simavr` in `build.yml` | The sketch compiled for a real board, and run on a simulated one | Yes: P8.11, moved to P6.42d |
| T2 | `arduino-cli` with the core of the Uno R4 | The export names "UNO R3/R4", and nothing compiles for the R4 | No |
| T3 | Icarus Verilog on what Yosys synthesized | Shows whether the circuit still works after synthesis. Today only the synthesis itself is checked | No |
| T4 | `slang` | A strict SystemVerilog compiler, for code that Icarus and Yosys accept but the standard doesn't | No |
| T5 | Verilator, to run the testbench | A second simulator, already installed by `build.yml` | No |
| T6 | `nextpnr` and IceStorm | Places the circuit on a real FPGA, and tells its size and top speed | No |

T5 and T6 are for later. T6 is most useful if students are to load circuits onto a board.

**To know when doing them:**

- **T1:** Ubuntu 24.04, which `build.yml` uses, has `simavr` but not `arduino-cli`. The sketches also need the
  `arduino:avr` core and the `elapsedMillis` library. `testSimavrFunctionalSimulation` only runs with
  `GENERATE_EXPECTED_ARDUINO`, which also writes the saved files again. The multi-cycle CPU doesn't fit on a Mega, and
  its test already uses only `g++`. So far only a stand-in for `arduino-cli` was used, never the real one.
- **T3:** latches made of gates are the most likely to differ: the export gives them a first value, which the
  synthesis may drop.
- **T4:** Ubuntu has no package for it, so the workflow would have to download it.
- **T5:** it may have trouble with the loops in latches made of gates.
- **T6:** the larger circuits may not fit.

**Not worth it:**

- **Verible and `svlint`:** mostly checks of style, and they would complain about the `always @(*)` that the export
  uses on purpose.
- **SymbiYosys (proofs):** needs a specification written for each circuit, and the exports are already compared with
  the app.
- **Wokwi:** can simulate an ESP32, but needs an account and runs on their servers.

**Found on the way, not fixed:**

- The export never chooses the Nano or the ESP32: `selectBoard` in `App/CodeGen/ArduinoCodeGen.cpp` takes the first
  board with enough pins, which is always the Uno or the Mega. `DEVELOPER_GUIDE.md` says that both are supported.
- The pins listed there for the ESP32 are wrong. A1, A2, A8 and A9 don't exist on the standard board, and some pins are
  listed twice, such as A4 and 32. It matters only once the user can choose the board.
- A comment in `testArduinoExportHelper` says that the dev container has `arduino-cli` and `simavr`. It doesn't.
- `Tests/README.md` says that there are 24 saved sketches. There are 50, and it doesn't mention the check with `g++`.

## Open points

- Drawing many wires is slow today (P3): with the circuit visible, Flappy Panda runs at about a third of its
  speed. The user plans to draw on the GPU, so this is no reason to make examples smaller.
- The scripts that generate Flappy Panda are only in `demo-media/flappy-panda-source/smooth/`, which
  git ignores.
- `demo-media/flappy-panda` (20 Hz) and `demo-media/flappy-panda-60` (60 Hz) were made only to compare
  speeds.
