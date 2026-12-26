# Tours

A Tour is a guided walkthrough of the UI: a sequence of spotlighted widgets with explanatory
callouts. Each `.json` file in this folder is one tour; `App/Tour/TourEngine` loads and drives
it. There's no separate browser dialog — `MainWindow` rebuilds the **Learn → Tours** menu every
time it's opened, listing all of them for the user to pick from.

For the general authoring workflow (adding a new file, running the translation-catalog
generator, the `key` field, how translation works, and the three discovery locations — built-in,
the install-relative/Documents-fallback pair opened by the **"Open My Tours Folder"** menu
action, and the AppData folder reserved for teacher/IT provisioning) see
[`../Exercises/README.md`](../Exercises/README.md) — it's identical for Tours, just with
"Tours" in place of "Exercises" throughout. This file covers only what's different: the
Tour-specific schema and the `target` vocabulary.

## Schema

```json
{
  "id": "welcome",
  "title": "Welcome to wiRedPanda",
  "description": "A first look at the app, with a circuit that is already running.",
  "circuit": "welcome/welcome.panda",
  "steps": [
    {
      "key": "properties",
      "title": "Change a part",
      "body": "The clock is now selected, and this panel shows its properties. Set its frequency to 5 Hz, and the display counts faster.",
      "target": "elementEditor",
      "click": ["select:Clock"]
    }
  ]
}
```

| Field            | Type             | Required | Notes                                                                                                                                                                       |
|------------------|------------------|----------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `id`             | string           | yes      | Globally unique across **both** `Exercises/` and `Tours/` (see Exercises README).                                                                                           |
| `title`          | string           | yes      | Shown as the menu item text in the Learn → Tours menu.                                                                                                                      |
| `description`    | string           | no       | Shown as the menu item's status-tip (status bar text on hover).                                                                                                             |
| `circuit`        | string           | no       | A `.panda` file to run the tour on — see "The tour's circuit" below.                                                                                                        |
| `steps`          | array            | yes      | At least one step.                                                                                                                                                          |
| `steps[].key`    | string           | no       | Same purpose as in Exercises — translation-catalog key only, unique within this file.                                                                                       |
| `steps[].title`  | string           | yes      | Callout heading for this step.                                                                                                                                              |
| `steps[].body`   | string           | no       | Callout body text.                                                                                                                                                          |
| `steps[].target` | string           | no       | Which widget to spotlight — see "Closed `target` vocabulary" below. Empty string or `"none"` shows a centered callout with the whole window dimmed uniformly, no spotlight. |
| `steps[].click`  | array of strings | no       | Same as Exercises — widget/action IDs run before the step is presented.                                                                                                     |

### The tour's circuit

A tour with a `circuit` opens that file in its own tab, and never touches the user's other tabs.
The file is looked for next to the tour's `.json` file first, and then among the examples
(`Examples/` in the source tree), which is where the circuits of the built-in tours are.

- **What the user changes during the tour isn't unsaved work:** the app doesn't autosave it or ask
  to save it. Changes made after the tour count as usual.
- **Starting the tour again opens the file again**, as it was. If the user has changed it after
  the tour, the app asks about those changes first.
- **The user may open another tab**, such as a chip of the circuit. The next step goes back to the
  circuit's tab. A step about a frame shows the whole circuit if the frame isn't fully visible.
- **Closing the circuit's tab ends the tour.**

### What the user can do during a step

The highlighted area works as usual, so a step can ask the user to try something in it: click a
switch, connect two pins, or type a value. A part can also be dragged out of it and dropped
anywhere. Everything outside it is blocked, except the callout.

If the next step is about the waveform window, opening that window goes to that step. Going back
to a step about the main window closes it.

### Closed `target` vocabulary

Like `click` (shared with Exercises, see the Exercises README), `target` is a **closed,
hardcoded** set resolved only by `MainWindow::resolveTourTarget()` (`App/UI/MainWindow.cpp`) —
not data-driven. Currently valid:

- **The main window:** `toolbar` (its Waveform button), `elementPalette` (the parts and their search
  box), `gatesTab`, `ioTab`, `searchBar`, `canvasArea`, `elementEditor`, `learnMenu`.
- **The circuit:** `frame:<title>`, a Frame element by its title, such as `frame:1. Click`. The title
  is the one in the file, so a tour must be updated with its circuit.
  `TestMainWindowGui::testEveryStepOfTheToursHasItsTarget` checks the built-in ones.
- **The waveform window:** `bwd:tableView`, `bwd:toolbar` (its Combinational button), `bwd:menuBar`.
- **Nothing:** an empty string or `"none"`, for the centered, un-spotlit callout.

A tour step that needs to point at a widget outside this list requires a `resolveTourTarget()`
code change first.
