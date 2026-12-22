# wiRedPanda API documentation

wiRedPanda is a C++ application built with Qt for designing and simulating logic circuits. This reference is generated
from the source code. To build the application, or for a longer explanation of how it works, read the
[developer guide](https://github.com/GIBIS-UNIFESP/wiRedPanda/blob/master/DEVELOPER_GUIDE.md).

## Main parts

### Elements

Everything placed in a circuit, from logic gates to displays, is a GraphicElement. Each type describes itself with an
ElementMetadata entry, and ElementFactory creates the elements. An IC is an element that contains another circuit.

### Connections

Elements have an InputPort for each input and an OutputPort for each output. A Connection is the wire between two ports.

### Scene

Scene holds the circuit being edited and handles the user's actions. Each change is an undo command, such as those
derived from ElementsCommand. A WorkSpace is one tab, with its scene, view and simulation. ICRegistry keeps the
definitions of the integrated circuits that a scene uses.

### Simulation

Simulation updates the circuit in cycles, in the order in which signals travel through the elements.

### File format

Serialization reads and writes `.panda` circuit files and waveform files. SerializationContext.h has the data passed
along while loading and saving, and VersionInfo.h has the checks that keep older files working.

### User interface

MainWindow has the menus, the toolbars and the tabs, which WorkspaceManager controls. ElementPalette is the list of
elements on the left, and ElementEditor changes the properties of the selected ones.

### Waveforms

BewavedDolphin is the waveform editor. WaveformSimulator runs the circuit for each column of its table.

### Code generation

ArduinoCodeGen turns a circuit into an Arduino sketch, and SystemVerilogCodeGen turns it into a SystemVerilog module.

## Find your way

- [Classes](annotated.html), with a short description of each one
- [Class hierarchy](hierarchy.html)
- [Files](files.html)
