# Plan 4: element presentation

How an element looks, out of the element: presenters per type that measure and paint a body; a picture library the
model declares and presentation implements; themes and labels handed to the presenters; one element painter; the
picture identity key the sprite caches use; pictures that change or fail; the place on a body where a click acts. Then
the 31 subclasses, which plan 3 empties of everything but their painting, are deleted. Every picture, bound and
golden stays as it was: plan 1's body goldens pin `master`'s bodies before anything moves.

- **Depends on:** plans 1 to 3, the Qt floor's, the Qt ceiling's and the exception boundaries' plans, landed, since
  the plans run one at a time, in their order (the plans' rules, §1): plan 1's goldens, the body goldens (P1.50) above
  all; plan 3's descriptors (their picture slots and themed paths), its change funnel, its operations and the model's
  include check, which this plan's first presentation file meets; plan 2's fixes in this code (its theme fix for the
  memory pictures, its §3.17 for a picture that no longer loads, the display fix the picture key found, the hint's
  text), each test green; the Qt 6.8 floor, on which every supported Qt renders the pictures' blur filters alike.
- **Lands before:** plan 5, whose IC footprint presenter draws a definition's pins; plan 6, whose reference reads the
  one element class; plan 10, which takes the one element class, the element painter, the outline and decorations;
  plan 12, whose sprites are keyed by the picture key; plan 14, whose GPU sprites draw from the presenters.
- **Branch and ledger:** `04-element-presentation`, from `03-element-model` once plan 3 has landed, in slices (the
  plans' rules, §1 and §3). `LEDGER_04_element_presentation.md` has a row for every step, check and open question
  below.
- **Rules every plan shares** are the plans' rules (`PLAN_rules.md`) and `CLAUDE.md`'s "Building and testing"; this
  file states plan 4's own. Its decisions are numbered P4.D1 on. The plan was first written as part of plan 3, whose
  commits on `03-element-types` hold its work; the rules' §5 maps the old IDs.

## 1. Where `master` stands

Plan 3's §1 and its catalogue (§2, its §2.5 for pictures, selection and pointer) describe `master`: each type's
subclass paints its body, through `ElementAppearance::render` for picture types and its own `paint()` for Mux, Demux,
the truth table, the displays, the rotary and the IC; the selection rectangle is drawn in five places; the label is a
child item; themed pictures are picked by the current theme; a click acts anywhere on an input's body. When plan 3
lands, no subclass holds anything a descriptor cannot but this painting.

## 2. What plan 4 builds

In build order; each step's pitfalls from the branch follow it.

### 2.1 Presenters

- The model declares `BodyShape`, `BodyMeasure` and `BodyPainter`; presentation installs an `ElementPresenter` per type
  into a registry through one explicit call, `installPresenters()`, made by the application and the test runner as
  they start, before any element exists (P4.D4). A test that links the model alone installs a stub or nothing. The
  branch installed them from a static initializer, which a static library drops when nothing references its object
  file, and which held only because the same file defined the lookup every caller used. The element keeps its
  body, measured at every flush of changes and every picture change (which sets the pivot); measuring the bounds is
  not virtual, and `paint()` is final. A test compares the stored body with a fresh measure after every operation of
  every type.
- The model declares a `PictureLibrary`, which presentation implements: one entry per file version (path, modification
  time, size), SVG variants built from the source read at load, per picture. A presenter gives the picture slot shown
  (0 by default); an element reports a replaced picture on a state change; the LED's slot is the one at its last
  refresh.
- Picture presenters: picture, on/off, LED, audio, rotary (marks and arrow), one segment-display presenter with a
  per-input segment table for 7, 14 and 16 segments (the null check only Display7 made goes), and Text. Footprint
  presenters: Mux, Demux and the truth table (pivot at the centre), and the IC, which draws its DIP package coloured
  by whether it is embedded; `ICRenderer`'s body moves here, its preview is plan 5's, one per definition, and the
  preview's renderer moves to the application in plan 10. The sizing pictures go. An unloaded IC turns about its
  footprint's centre, which keeps plan 2's fix for a flipped IC reopened from a file.
- The node's indicator and Text's hint become the body's decoration, drawn beyond the body and neither selected, hit
  nor aligned; no child items are left. The outline is the body with its ports, and the shape is the outline when
  decorated, which align, distribute, the clone drag, the label editor and zoom to fit use.
- **Themes.** Memory types name their Light picture, and the pictures map a Light-folder resource to its Dark sibling;
  one type-picture lookup (palette, memory tab, menus) replaces the factory's pixmap; themed pictures are measured on
  the Light picture (the two sizes are equal, which a test checks); a presenter draws in the theme it is handed, never
  the current one (picking the current theme was a defect the branch made and fixed), and the theme attributes record
  which theme they are. Plan 2's theme fix for these pictures stays green.
- **Labels.** The model measures the label (anchor, turn, box) before the body at each flush; a presenter's default
  anchor is (0, 64), the node's (0, 32), the audio types' (64, 34), the truth table's and the IC's below the
  footprint, and the IC's label turns 90°. A label change is told once at the batch's end, and a port re-layout
  reports Label only when the label moved. The box is the text as the label's child item lays it out (P4.D5),
  measured in presentation with the layout `QGraphicsSimpleTextItem` uses, line by line; Text's bounds take the label's
  box. The metric the label layer draws by comes with that layer in plan 10 (§2.5 there, P10.7).
- **The element painter** draws the selection, then the body, wholly in the theme it is handed: one place for the
  selection rectangle the five painters repeat today. An element's own `paint()` equals the painter's in the current
  theme, which a test checks.

Each family moves with its `measure()` and `paintBody` shown equal to the old code before the old code goes, and the
body goldens and plan 1's goldens unchanged.

### 2.2 The picture identity key

A struct compared exactly, not a hash, so no collision can hand out another element's picture: the picture variant
shown in the Light theme (one variant for every orientation of a picture without baked-in text); the type only where it
draws more than its picture; packed state (dial positions, lit segments and colour, node mode and status); an empty
Text's hint; a footprint's rectangle; and the orientation the truth table and the IC counter-orient their icon for. It
leaves out the selection and the position (P4.D1). Its test runs every body state by orientation by theme: bodies within
bounds, the same state the same key, selection and position not in it, one key one drawing, one drawing one key per
orientation (equivalent orientations may differ in key). On the branch it found the display defect plan 2 fixes and the
unlit display goldens. Plan 12's sprites are keyed by it.

### 2.3 Pictures that change or fail

- A custom picture that no longer loads shows its slot's default and the restore goes on, in a state change and in a
  snapshot's restore alike; opening a file still reports it (P4.D2). Plan 2 brings it to `master` (its §3.17), and
  this plan keeps it. On the branch a slot whose file failed showed the other state's default, nothing reported it,
  and undoing a morph whose picture was gone threw and leaked.
- A new or failed version of a picture file is the picture of every element showing that path, so each of them
  measures it again and its bounds follow the picture it draws; on the branch only the element that loaded it was
  measured. A slot with no default of its own shows the type's first default.
- A body can hold translated text (an empty Text's hint), so every element measures its body again on a language
  change, from the scene's retranslation (plan 3's `languageChanged()`, §3.4 there). The branch first fixed the hint's
  place at one line high so the body would not follow the language, which let a longer translation draw past the body,
  then reversed that. The test installs a translator that tags every string (a wider hint), retranslates, checks the
  body grew to hold the tagged hint, then removes the translator and checks the body is back to its first bounds. Plan
  2's fix for the hint's text stays green.

Each of the three was a separate fix on the branch, found after its picture library landed.

### 2.4 Where on a body a click acts

Plan 3's operations act on a click anywhere on an input's body (its §3.13). A presenter's `activationAt()` decides
which operation a click at a point triggers, the press operation anywhere by default, and the scene asks it before it
operates. It is presentation's because the place is a part of the picture: no type yet acts on a part of its body
only, so the default keeps every scene event test of plan 3 passing unchanged, and a test of a presenter whose
activation area is half its body shows the scene asks it.

### 2.5 One element class

- The subclasses are deleted family by family, each with its tests moved onto the factory, parameters and operations;
  the base's parameter accessors go last. Shared helpers in `Tests/Common` move first, and every deletion is checked
  by the compiler, never a silent no-op. The inventory of what constructs them is taken where it is used (P4.D3).
- The IC keeps its subclass: its internal elements go with their last reader, the exporters, in plan 8, which folds
  it into the one element class (plan 3's P3.26).

## 3. Steps and slices

| Row | Was | Step | Slice |
|---|---|---|---|
| P4.1 | P3.12 | The presenter registry, the body's measure and shape, and the picture library (§2.1) | 1 |
| P4.2 | P3.13 | Picture presenters, footprint presenters, the IC's body, decorations and the outline (§2.1) | 1 |
| P4.3 | P3.14 | Themes and labels out of the element; the element painter (§2.1) | 2 |
| P4.4 | P3.15 | The picture identity key (§2.2) | 2 |
| P4.5 | P3.16 | Pictures that change or fail; bodies measured again on a language change (§2.3) | 2 |
| P4.6 | part of P3.20 | Where on a body a click acts (§2.4) | 3 |
| P4.7 | P3.23 | The subclasses deleted family by family, tests moved to the factory; the base's accessors last (§2.5) | 4 onward |
| P4.10 | part of P3.25 | The developer guide's presentation section | last |

The rendering baseline at the plan's end (P4.8) and the palette's themed picture (P4.9) are rows too, and so are the
test that the scene asks the presenter (P4.6a, slice 3), the memory probe beside the baseline (P4.11), and this branch
made by plan 3's restack (P4.12).

## 4. Tests and pitfalls

Beside each step's own:

- A string that moves keeps its translation context (`GraphicElement`, `GraphicElementSerializer`, each subclass's
  own); the strings golden shows any that changes, and is updated in the same commit.
- Unity builds join anonymous namespaces of 8 sources: helpers go in named namespaces.
- `-Wnull-dereference` at `-O2` after `qgraphicsitem_cast` following a type test: cast in the condition.

## 5. Decisions

Each ends with its basis: measured or tested (a run backs it), read (the code, with nothing run), or a ruling (the
user's choice between workable options).

- **P4.D1. A picture's identity leaves out the selection; the renderers draw the selection.** One drawing serves a
  selected and an unselected element; plans 12 and 14 draw the selection in each backend. Basis: tested on the branch
  (one key per drawing and one drawing per key over every state, orientation and theme); the user's ruling,
  2026-10-03/04.
- **P4.D2. A custom picture that no longer loads shows its slot's default,** in a state change and a snapshot's
  restore alike, and the restore goes on; opening a file still reports it. Basis: tested on the branch; the user's
  ruling, 2026-10-17.
- **P4.D3. The inventory of what constructs the element subclasses is taken where it is used,** on the branch this
  plan starts from, before the subclasses go: about 2,360 constructions in 165 test files, plus 219 `new IC(`, on
  `03-element-types` (2,111 in 158 files and 192 `new IC(` on `master`, plan 3 §1); the tests move to the factory
  first, each deletion checked by the compiler. Basis: measured on `master` for the restart, and again on the branch at
  P3.1; the user's ruling, 2026-10-04.
- **P4.D4. The presenters are installed by one explicit call,** `installPresenters()`, which the application and the
  test runner make as they start, not by a static initializer: the dependency is visible where the program starts,
  holds under any linker and any initialization order, and a test that links the model alone can install a stub.
  Basis: read on the branch (its static initializer held only because the file that defined it also defined the
  presenter lookup every caller used); the user's approval, 2026-10-21.
- **P4.D5. The label box is the text as its child item lays it out,** measured in presentation with the layout
  `QGraphicsSimpleTextItem` uses, while that item still draws the label; the metric of advances summed per line, a
  line height rounded up, the drawn area padded and the dotted circle of a broken syllable is the label layer's, which
  draws the text itself, and comes with it in plan 10 (P10.7). A box measured otherwise would not be the text drawn,
  and would move the bounds, the label editor and the label goldens. Basis: read on the branch (its metric was its
  label layer's); P4.3b, 2026-10-31.

## 6. Risks

| Risk | Mitigation |
|---|---|
| Presenter extraction changes a picture or bounds (custom painters, rotation and flip, SVG counter-rotation, labels) | Measure and paint shown equal per family before the old code goes; the body goldens |
| A moved or renamed class takes its strings into a new translation context | Contexts kept on purpose; the strings golden |
| Tests construct and drive the subclasses that go (about 2,360 constructions in 165 files on `03-element-types`) | Shared helpers in `Tests/Common` move first; every deletion compiler-checked, never a silent no-op |
| An element is measured before the presenters are installed, or a program never installs them | One explicit installation call at the start of the application and the test runner (P4.D4); a test that every type has a presenter; a debug assertion when an element is measured with none installed |

## 7. Claims to check and open questions

None. The glows' redrawing without blur filters is plan 12's question, with its sprites; this plan keeps every picture
as it is.

## 8. What other plans take from plan 4

- **Plan 5:** the IC's footprint presenter and its turning centre, which draws a definition's pins.
- **Plan 6:** the one element class, which its reference reads in one place.
- **Plan 10:** one element class, the element painter, the outline and decorations, and the label's box as its child
  item lays it out (P4.D5), which its label layer replaces with the metric it draws by (§2.5 there); pointers to
  elements become ids in plan 12.
- **Plan 12:** the picture key, by which its sprites are keyed, and the presenters its CPU backend draws.
- **Plan 14:** the picture key and the presenters, which its GPU sprites draw from.

## 9. The branch's work, as evidence

Each step was built on `gpu-canvas`, where its commits show the change and its tests; plan 4 writes its own on
`master`. A hash is the branch's, kept read-only.

| Step | Commits on the branch |
|---|---|
| Presenters, pictures, footprints, decorations | `4e6ce0c4f`, `63b108b56`, `7308ac519`, `473ea1afe`, `aee21af47`, `992b36c30` |
| Themes and labels; the element painter | `66cdeaa19`, `2bbf319cb`, `25029647d`, `360445c7f` |
| The picture identity key | `07358be36` (the display fix `871390d61` and the unlit goldens' `834051236` before it) |
| Pictures that change or fail; the hint's measure | `1ba794d7e`, `92ff60bc4`, `848e92ef8`, `eb5ddd9f2`, `0848a90c3` |
| Where a click acts, with the operations | `099425e53` |

The branch never built the subclasses' deletion.
