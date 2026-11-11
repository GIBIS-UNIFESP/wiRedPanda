// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Common/ReferenceSimulator.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <utility>

#include <QBitArray>
#include <QHash>

#include "App/Element/Element.h"
#include "Tests/Common/ReferenceNetlist.h"

namespace ReferenceSimulatorDetail {

/// What a node computes.
enum class Kind { Source, Gate, Mux, Demux, TruthTable, Memory };

/// Where a node's input reads from: a slot, or a value nothing changes (a default, a loop of aliases, two drivers).
struct Input
{
    int slot = -1;
    Status constant = Status::Unknown;
};

/// One computing element of the flattened circuit.
struct Node
{
    const Element *element = nullptr;
    ElementType type = ElementType::Unknown;
    Kind kind = Kind::Gate;
    QVector<Input> inputs;
    int firstSlot = 0;   ///< Its outputs are the slots from this one on.
    int outputs = 0;
    int loop = -1;       ///< The zero-delay loop it is a member of, or -1.
    int selectLines = 0; ///< A Mux's or a Demux's select lines.
    QBitArray table;     ///< A truth table's bits, a column of rows for each output.
    qsizetype rows = 0;  ///< A truth table's rows per output.
    qint64 delay = 0;    ///< Its delay in temporal mode, in nanoseconds (§2.10); zero in functional mode.
    bool clock = false;  ///< Whether it is a clock (§2.11).
    qint64 half = 1;     ///< A clock's half period, in nanoseconds.
    qint64 phase = 0;    ///< A clock's delay as a time, d · P: its grid is phase + k · half.
    bool locked = false; ///< Whether a clock is locked, so stopped (§2.11).
    QString key;         ///< Where it stands, by which a rebuild finds it again (§2.14).
};

/// The circuit's reading, shared by every copy of a simulator and never changed.
struct Topology
{
    std::shared_ptr<const ReferenceNetlist> netlist; ///< Keeps the IC insides the nodes point at alive.
    QVector<Node> nodes;
    int slotCount = 0;
    QVector<int> order;                ///< The zero-delay combinational nodes outside the loops, in topological order.
    QVector<QVector<int>> loops;       ///< The members of each zero-delay loop.
    QVector<int> memory;               ///< The memory nodes.
    QVector<int> delayed;              ///< The combinational nodes with a delay (§2.10).
    QHash<const Element *, int> nodeOf;
    /// What the inputs of each top-level element that computes nothing read.
    QHash<const Element *, QVector<Input>> shown;
    int unsupported = 0;
};

Status levelStatus(const bool high)
{
    return high ? Status::Active : Status::Inactive;
}

bool isGate(const ElementType type)
{
    switch (type) {
    case ElementType::And:
    case ElementType::Or:
    case ElementType::Nand:
    case ElementType::Nor:
    case ElementType::Xor:
    case ElementType::Xnor:
    case ElementType::Not:
        return true;
    default:
        return false;
    }
}

/// Whether \a type computes nothing of its own: an alias the netlist follows, an output, or a drawing.
bool computesNothing(const ElementType type)
{
    switch (type) {
    case ElementType::Node:
    case ElementType::IC:
    case ElementType::Led:
    case ElementType::Display7:
    case ElementType::Display14:
    case ElementType::Display16:
    case ElementType::Buzzer:
    case ElementType::AudioBox:
    case ElementType::Line:
    case ElementType::Text:
        return true;
    default:
        return false;
    }
}

/// The level output \a port of the source \a element powers on at (§2.4): a switch's, a button's or a rotary's own, and
/// a constant's. A clock's is its phase's (clockLevelAt()).
Status powerOnLevel(const Element &element, const int port)
{
    switch (element.elementType()) {
    case ElementType::InputVcc:
        return Status::Active;
    case ElementType::InputGnd:
        return Status::Inactive;
    default:
        return levelStatus(element.isOn(port));
    }
}

/// \a value modulo \a modulus, in [0, modulus) whatever the sign of \a value.
qint64 floorMod(const qint64 value, const qint64 modulus)
{
    const qint64 rest = value % modulus;
    return (rest < 0) ? rest + modulus : rest;
}

/// \a value divided by \a modulus, rounded down whatever the sign of \a value.
qint64 floorDiv(const qint64 value, const qint64 modulus)
{
    return (value - floorMod(value, modulus)) / modulus;
}

/// The latest time of \a clock's grid, `d · P + k · half period`, at or before \a time: the start of the half period
/// \a time is in (§2.11).
qint64 clockGridAtOrBefore(const Node &clock, const qint64 time)
{
    return time - floorMod(time - clock.phase, clock.half);
}

/// The level of \a clock's waveform at \a time: HIGH when `(t - d · P) mod P < P / 2`, so in the even half periods
/// from its phase (§2.11). The delay is a phase, so d and d ± 1 give one waveform.
Status clockLevelAt(const Node &clock, const qint64 time)
{
    return levelStatus(floorMod(floorDiv(time - clock.phase, clock.half), 2) == 0);
}

/// A 64-bit FNV-1a hash of \a bytes, as text; qHash is seeded per process.
QString fnv1a(const QByteArray &bytes)
{
    std::uint64_t hash = 14695981039346656037ULL;
    for (const char byte : bytes) {
        hash ^= static_cast<std::uint8_t>(byte);
        hash *= 1099511628211ULL;
    }
    return QString::number(hash, 16);
}

/// Where \a element stands (§2.14): its top-level element's id and type and, inside an IC, the definitions the IC was
/// built from and the index path to it, with its own type.
QString keyOf(const ReferenceNetlist &netlist, const Element *element)
{
    const ReferenceNetlist::Place place = netlist.place(element);
    QString key = QStringLiteral("%1:%2").arg(place.top->id()).arg(static_cast<int>(place.top->elementType()));
    if (!place.path.isEmpty()) {
        key += QLatin1Char('#') + fnv1a(netlist.definitionsOf(place.top));
        for (const int index : place.path) {
            key += QLatin1Char('/') + QString::number(index);
        }
        key += QLatin1Char(':') + QString::number(static_cast<int>(element->elementType()));
    }
    return key;
}

/// The select lines of a Mux of \a inputs inputs, which address the data inputs before them.
int muxSelectLines(const int inputs)
{
    int lines = 1;
    while ((1 << lines) < inputs - lines) {
        ++lines;
    }
    return lines;
}

/// The select lines of a Demux of \a outputs outputs, after its one data input.
int demuxSelectLines(const int outputs)
{
    int lines = 1;
    while ((1 << lines) < outputs) {
        ++lines;
    }
    return lines;
}

/// The number \a count select lines from \a offset read as, the first the least significant bit.
int selectValue(const QVector<bool> &bits, const int offset, const int count)
{
    int value = 0;
    for (int line = 0; line < count; ++line) {
        if (bits.at(offset + line)) {
            value |= (1 << line);
        }
    }
    return value;
}

/// What the combinational \a node outputs on \a inputs, each output read both ways (§2.3).
QVector<Status> compute(const Node &node, const QVector<Status> &inputs)
{
    QVector<Status> outputs;
    switch (node.kind) {
    case Kind::Gate:
        outputs.append(referenceGate(node.type, inputs));
        break;
    case Kind::Mux: {
        // A value that addresses no data input routes Unknown (§2.0, out of domain)
        const int data = static_cast<int>(inputs.size()) - node.selectLines;
        outputs.append(readBothWays(inputs, [&node, data](const QVector<bool> &bits) {
            const int selected = selectValue(bits, data, node.selectLines);
            return (selected < data) ? levelStatus(bits.at(selected)) : Status::Unknown;
        }));
        break;
    }
    case Kind::Demux:
        for (int output = 0; output < node.outputs; ++output) {
            outputs.append(readBothWays(inputs, [&node, output](const QVector<bool> &bits) {
                const int selected = selectValue(bits, 1, node.selectLines);
                if (selected >= node.outputs) {
                    return Status::Unknown;
                }
                return (selected == output) ? levelStatus(bits.at(0)) : Status::Inactive;
            }));
        }
        break;
    case Kind::TruthTable:
        // The row is the inputs read with input 0 the most significant bit
        for (int output = 0; output < node.outputs; ++output) {
            outputs.append(readBothWays(inputs, [&node, output](const QVector<bool> &bits) {
                qsizetype row = 0;
                for (const bool bit : bits) {
                    row = (row << 1) | (bit ? 1 : 0);
                }
                return levelStatus(node.table.at((node.rows * output) + row));
            }));
        }
        break;
    case Kind::Source:
    case Kind::Memory:
        break;
    }
    return outputs;
}

bool isCombinational(const Node &node)
{
    return (node.kind == Kind::Gate) || (node.kind == Kind::Mux) || (node.kind == Kind::Demux)
        || (node.kind == Kind::TruthTable);
}

/// Whether \a node is combinational with no delay, so publishes within its round; a loop through a delayed node runs
/// in time and is no zero-delay loop (§2.7, §2.10).
bool isZeroDelay(const Node &node)
{
    return isCombinational(node) && (node.delay == 0);
}

/// The zero-delay loops among the combinational nodes, by Kosaraju's algorithm: the strongly connected components with
/// more than one member or a member that reads itself. \a readers lists, for each node, the nodes that read it.
QVector<QVector<int>> zeroDelayLoops(const QVector<Node> &nodes, const QVector<QVector<int>> &readers)
{
    const qsizetype count = nodes.size();
    QVector<QVector<int>> drivers(count);
    for (int from = 0; from < count; ++from) {
        for (const int to : readers.at(from)) {
            drivers[to].append(from);
        }
    }

    // First pass: the nodes in the order their depth-first visits finish, iteratively
    QBitArray visited(count);
    QVector<int> finished;
    for (int root = 0; root < count; ++root) {
        if (visited.at(root) || !isZeroDelay(nodes.at(root))) {
            continue;
        }
        QVector<std::pair<int, int>> stack{{root, 0}};
        visited[root] = true;
        while (!stack.isEmpty()) {
            auto &[node, next] = stack.last();
            if (next < readers.at(node).size()) {
                const int reader = readers.at(node).at(next++);
                if (!visited.at(reader) && isZeroDelay(nodes.at(reader))) {
                    visited[reader] = true;
                    stack.append({reader, 0});
                }
            } else {
                finished.append(node);
                stack.removeLast();
            }
        }
    }

    // Second pass: on the reversed graph, in reverse finishing order, each visit gathers one component
    QVector<int> component(count, -1);
    QVector<QVector<int>> loops;
    for (auto it = finished.crbegin(); it != finished.crend(); ++it) {
        if (component.at(*it) >= 0) {
            continue;
        }
        QVector<int> members;
        QVector<int> stack{*it};
        component[*it] = *it;
        while (!stack.isEmpty()) {
            const int node = stack.takeLast();
            members.append(node);
            for (const int driver : drivers.at(node)) {
                if ((component.at(driver) < 0) && isZeroDelay(nodes.at(driver))) {
                    component[driver] = *it;
                    stack.append(driver);
                }
            }
        }
        const bool readsItself = readers.at(members.first()).contains(members.first());
        if ((members.size() > 1) || readsItself) {
            std::sort(members.begin(), members.end());
            loops.append(members);
        }
    }
    return loops;
}

/// Gives each node of \a topology its delay from \a delays, and finds the zero-delay loops, the other zero-delay
/// combinational nodes in topological order, the memory nodes and the delayed combinational nodes.
void arrange(Topology &topology, const QHash<const Element *, qint64> &delays)
{
    QVector<int> slotNode(topology.slotCount, -1);
    topology.order.clear();
    topology.loops.clear();
    topology.memory.clear();
    topology.delayed.clear();
    for (int index = 0; index < topology.nodes.size(); ++index) {
        Node &node = topology.nodes[index];
        node.loop = -1;
        // Sources have no delay: a clock's edges fall on its grid (§2.11). Question for the plan: §4.4 takes each
        // element's delay from the caller, who names the top level's elements only, so a node inside an IC has none
        node.delay = (node.kind == Kind::Source) ? 0 : std::max<qint64>(0, delays.value(node.element, 0));
        for (int output = 0; output < node.outputs; ++output) {
            slotNode[node.firstSlot + output] = index;
        }
        if (node.kind == Kind::Memory) {
            topology.memory.append(index);
        } else if (isCombinational(node) && (node.delay > 0)) {
            topology.delayed.append(index);
        }
    }

    // The zero-delay loops, and the other zero-delay combinational nodes in topological order, ties to the lower index
    QVector<QVector<int>> readers(topology.nodes.size());
    for (int index = 0; index < topology.nodes.size(); ++index) {
        for (const Input &input : topology.nodes.at(index).inputs) {
            if (input.slot >= 0) {
                const int driver = slotNode.at(input.slot);
                if (!readers.at(driver).contains(index)) {
                    readers[driver].append(index);
                }
            }
        }
    }
    topology.loops = zeroDelayLoops(topology.nodes, readers);
    for (int loop = 0; loop < topology.loops.size(); ++loop) {
        for (const int member : topology.loops.at(loop)) {
            topology.nodes[member].loop = loop;
        }
    }
    const auto ordered = [&topology](const int index) {
        const Node &node = topology.nodes.at(index);
        return isZeroDelay(node) && (node.loop < 0);
    };
    QVector<int> waiting(topology.nodes.size(), 0);
    for (int index = 0; index < topology.nodes.size(); ++index) {
        for (const int reader : readers.at(index)) {
            if (ordered(index) && ordered(reader)) {
                ++waiting[reader];
            }
        }
    }
    QVector<bool> placed(topology.nodes.size(), false);
    for (bool progress = true; progress;) {
        progress = false;
        for (int index = 0; index < topology.nodes.size(); ++index) {
            if (!ordered(index) || placed.at(index) || (waiting.at(index) > 0)) {
                continue;
            }
            placed[index] = true;
            topology.order.append(index);
            for (const int reader : readers.at(index)) {
                if (ordered(reader)) {
                    --waiting[reader];
                }
            }
            progress = true;
            break;
        }
    }
}

std::shared_ptr<const Topology> readCircuit(const Scene *scene, const QHash<const Element *, qint64> &delays)
{
    auto topology = std::make_shared<Topology>();
    topology->netlist = std::make_shared<const ReferenceNetlist>(scene);
    const ReferenceNetlist &netlist = *topology->netlist;

    // The nodes: every element that computes, the input elements inside an IC excepted, which are its pins
    for (const Element *element : netlist.elements()) {
        const ElementType type = element->elementType();
        if (computesNothing(type)) {
            continue;
        }
        Node node;
        node.element = element;
        node.type = type;
        node.outputs = element->outputSize();
        const ElementGroup group = element->elementGroup();
        if ((group == ElementGroup::Input) || (group == ElementGroup::StaticInput)) {
            if ((group == ElementGroup::Input) && !netlist.isTopLevel(element)) {
                continue;
            }
            node.kind = Kind::Source;
            if (type == ElementType::Clock) {
                // Whole nanoseconds: the half period, P / 2, and the delay as a time, d · P, each to the nearest
                node.clock = true;
                node.half = std::max<qint64>(1, std::llround(5.0e8 / element->param<double>(ParamId::Frequency)));
                node.phase = std::llround(element->param<double>(ParamId::Delay) * 2.0 * static_cast<double>(node.half));
                node.locked = element->isLocked();
            }
        } else if (isGate(type)) {
            node.kind = Kind::Gate;
        } else if (type == ElementType::Mux) {
            node.kind = Kind::Mux;
            node.selectLines = muxSelectLines(element->inputSize());
        } else if (type == ElementType::Demux) {
            node.kind = Kind::Demux;
            node.selectLines = demuxSelectLines(element->outputSize());
        } else if (type == ElementType::TruthTable) {
            node.kind = Kind::TruthTable;
            node.table = element->param<QBitArray>(ParamId::Table);
            node.rows = qsizetype{1} << element->descriptor().maxInputSize;
        } else if (isReferenceMemory(type)) {
            node.kind = Kind::Memory;
        } else {
            ++topology->unsupported;
            continue;
        }
        node.key = keyOf(netlist, element);
        node.firstSlot = topology->slotCount;
        topology->slotCount += node.outputs;
        topology->nodeOf.insert(element, static_cast<int>(topology->nodes.size()));
        topology->nodes.append(node);
    }

    // Each input's driver, followed through the aliases to a node's slot or to a value nothing changes
    const auto inputsOf = [&topology, &netlist](const Element *element) {
        QVector<Input> inputs;
        for (int port = 0; port < element->inputSize(); ++port) {
            const NetDriver driver = netlist.driver(element, port);
            Input input;
            switch (driver.kind) {
            case NetKind::Slot: {
                const int driverNode = topology->nodeOf.value(driver.element, -1);
                if (driverNode >= 0) {
                    input.slot = topology->nodes.at(driverNode).firstSlot + driver.port;
                }
                break;
            }
            case NetKind::Default:
                input.constant = driver.status;
                break;
            case NetKind::Unknown:
                input.constant = Status::Unknown;
                break;
            case NetKind::Error:
                input.constant = Status::Error;
                break;
            }
            inputs.append(input);
        }
        return inputs;
    };
    for (Node &node : topology->nodes) {
        node.inputs = inputsOf(node.element);
    }
    for (const Element *element : netlist.elements()) {
        if (netlist.isTopLevel(element) && !topology->nodeOf.contains(element) && (element->inputSize() > 0)) {
            topology->shown.insert(element, inputsOf(element));
        }
    }
    arrange(*topology, delays);
    return topology;
}

/// Every subset of \a count items, as bit masks.
int subsets(const int count)
{
    return 1 << count;
}

/// For each output of the combinational \a node at \a values, whether it is Unknown and some levels of the inputs at
/// \a marked, one level for each slot they read, make it a level: so its Unknown stands for one level in each order
/// as theirs do (§2.8, §2.10).
QVector<bool> decidedByLevels(const Node &node, const QVector<Status> &values, const QVector<int> &marked)
{
    QVector<int> markedSlots;
    for (const int input : marked) {
        if (!markedSlots.contains(node.inputs.at(input).slot)) {
            markedSlots.append(node.inputs.at(input).slot);
        }
    }
    const QVector<Status> outputs = compute(node, values);
    QVector<bool> decided(node.outputs, false);
    for (int levels = 0; !marked.isEmpty() && (levels < subsets(static_cast<int>(markedSlots.size()))); ++levels) {
        QVector<Status> reading = values;
        for (const int input : marked) {
            const qsizetype position = markedSlots.indexOf(node.inputs.at(input).slot);
            reading[input] = levelStatus(((levels >> position) & 1) != 0);
        }
        const QVector<Status> at = compute(node, reading);
        for (int output = 0; output < node.outputs; ++output) {
            decided[output] = decided.at(output) || (!isLevel(outputs.at(output)) && isLevel(at.at(output)));
        }
    }
    return decided;
}

/// Whether \a node is a flip-flop, whose input 1 is its clock (§2.10's covering rule).
bool isFlipFlop(const Node &node)
{
    switch (node.type) {
    case ElementType::DFlipFlop:
    case ElementType::TFlipFlop:
    case ElementType::JKFlipFlop:
    case ElementType::SRFlipFlop:
        return true;
    default:
        return false;
    }
}

/// A 64-bit FNV-1a hash of the integers added, so a round finds the earlier states it may repeat without comparing
/// every one in full; qHash is seeded per process.
class StateHash
{
public:
    void add(const int value)
    {
        for (int byte = 0; byte < 4; ++byte) {
            m_hash ^= (static_cast<std::uint32_t>(value) >> (8 * byte)) & 0xffU;
            m_hash *= 1099511628211ULL;
        }
    }

    [[nodiscard]] std::uint64_t value() const { return m_hash; }

private:
    std::uint64_t m_hash = 14695981039346656037ULL;
};

/**
 * \brief The ways one output may have moved on its way to a search point (§2.8), read as levels: the most moves of a
 * way that ends at 0 and of one that ends at 1, each counted to two, or -1 where no way ends there.
 * \details An Unknown stands for either level, chosen afresh at each change of value. So a level that goes through
 * Unknown to the other level has moved once, and one that comes back to itself through Unknown may have moved twice,
 * which is algorithm A's static hazard.
 */
struct Path
{
    std::array<int, 2> ends{0, 0};

    /// No move yet, at \a value.
    static Path startingAt(const Status value)
    {
        Path path;
        if (value == Status::Inactive) {
            path.ends[1] = -1;
        } else if (value == Status::Active) {
            path.ends[0] = -1;
        }
        return path;
    }

    /// The ways continued by a change from \a from to \a to; a change of the tag alone is none.
    void step(const Status from, const Status to)
    {
        if (sameValue(from, to)) {
            return;
        }
        const auto moved = [](const int moves) { return (moves < 0) ? -1 : std::min(2, moves + 1); };
        std::array<int, 2> next{-1, -1};
        for (std::size_t level = 0; level < 2; ++level) {
            if (!isLevel(to) || ((to == Status::Active) == (level == 1))) {
                next[level] = std::max(ends[level], moved(ends[1 - level]));
            }
        }
        ends = next;
    }

    /// Keeps the most moves of these ways and \a other's. True where that raises either.
    bool join(const Path &other)
    {
        bool raised = false;
        for (std::size_t level = 0; level < 2; ++level) {
            if (other.ends[level] > ends[level]) {
                ends[level] = other.ends[level];
                raised = true;
            }
        }
        return raised;
    }

    [[nodiscard]] int moves() const { return std::max(ends[0], ends[1]); }
};

/// Adds \a point to \a points or, where its state is there, joins the ways to it: the most moves any way to a state
/// makes are what every way on from it continues. The index of the point added or raised, or -1 where nothing changed.
template<typename Point>
int addPoint(QVector<Point> &points, const Point &point)
{
    for (int index = 0; index < points.size(); ++index) {
        Point &known = points[index];
        if (known.sameState(point)) {
            bool raised = false;
            for (qsizetype path = 0; path < known.paths.size(); ++path) {
                raised = known.paths[path].join(point.paths.at(path)) || raised;
            }
            return raised ? index : -1;
        }
    }
    points.append(point);
    return static_cast<int>(points.size()) - 1;
}

/// A memory node's search state within a round: its inputs as they stand, its stored outputs, and the ways Q and ~Q
/// may have moved on the way there.
struct MemoryPoint
{
    QVector<Status> inputs;
    ReferenceMemory stored;
    QVector<Path> paths;

    [[nodiscard]] bool sameState(const MemoryPoint &other) const
    {
        return (inputs == other.inputs) && (stored == other.stored);
    }
};

/// \a point with its inputs taken to \a inputs, the memory stepping with them and the ways continuing.
MemoryPoint stepped(const ElementType type, const MemoryPoint &point, const QVector<Status> &inputs)
{
    MemoryPoint next = point;
    next.inputs = inputs;
    next.stored = referenceMemoryStep(type, point.inputs, inputs, point.stored);
    next.paths[0].step(point.stored.q, next.stored.q);
    next.paths[1].step(point.stored.notQ, next.stored.notQ);
    return next;
}

/// \a points closed under the inputs \a moving taking every value, one change at a time, as a pulse may (§2.6). A
/// point a later way raises is followed again, so the ways from it carry the most moves.
QVector<MemoryPoint> withMovingInputs(const ElementType type, QVector<MemoryPoint> points, const QVector<int> &moving)
{
    QVector<int> pending(points.size());
    std::iota(pending.begin(), pending.end(), 0);
    while (!pending.isEmpty()) {
        const MemoryPoint point = points.at(pending.takeLast());
        for (const int input : moving) {
            for (const Status value : {Status::Inactive, Status::Active, Status::Unknown}) {
                if (point.inputs.at(input) == value) {
                    continue;
                }
                QVector<Status> inputs = point.inputs;
                inputs[input] = value;
                const int changed = addPoint(points, stepped(type, point, inputs));
                if (changed >= 0) {
                    pending.append(changed);
                }
            }
        }
    }
    return points;
}

/// \a points with input \a input of each taken to \a value, the memory stepping with it.
QVector<MemoryPoint> withInputAt(const ElementType type, const QVector<MemoryPoint> &points, const int input,
                                 const Status value)
{
    QVector<MemoryPoint> next;
    for (const MemoryPoint &point : points) {
        QVector<Status> inputs = point.inputs;
        inputs[input] = value;
        addPoint(next, stepped(type, point, inputs));
    }
    return next;
}

/// What \a values agree on, Unknown where they disagree. \a values holds at least one: its callers pass the points they
/// reached, of which there is always one.
Status agreed(const QVector<Status> &values)
{
    if (values.isEmpty()) {
        qFatal("agreed() needs at least one value");
    }
    for (const Status value : values) {
        if (value != values.first()) {
            return Status::Unknown;
        }
    }
    return values.first();
}

/// Whether \a values disagree on their value, their tags aside.
bool disagree(const QVector<Status> &values)
{
    return std::any_of(values.cbegin(), values.cend(),
                       [&values](const Status value) { return !sameValue(value, values.first()); });
}

/// A point of a loop settle's search: the values of the loop's slots, what its inputs from outside read, and the ways
/// each slot may have moved on the way there.
struct LoopPoint
{
    QVector<Status> inside;
    QVector<Status> outside;
    QVector<Path> paths;

    [[nodiscard]] bool sameState(const LoopPoint &other) const
    {
        return (inside == other.inside) && (outside == other.outside);
    }
};

/// One event of a loop settle: the inputs from outside that one cause changes, and their new values.
struct LoopEvent
{
    QVector<int> positions;
    QVector<Status> values;
};

/**
 * \brief The ternary iteration of one zero-delay loop (§2.7): its members evaluated in turn until none changes, each
 * evaluation counted against a work limit.
 */
class LoopIteration
{
public:
    LoopIteration(const Topology &topology, const QVector<int> &members, const QHash<int, int> &slotAt,
                  const QHash<int, int> &outsideAt, const int limit)
        : m_topology(topology)
        , m_members(members)
        , m_slotAt(slotAt)
        , m_outsideAt(outsideAt)
        , m_limit(limit)
    {
    }

    /// Evaluates the members of \a point until none changes, each slot's ways continuing by what the settle changed it
    /// to. False once the work limit is passed.
    bool settle(LoopPoint &point)
    {
        const QVector<Status> before = point.inside;
        const bool settled = iterate(point);
        for (qsizetype slot = 0; slot < point.inside.size(); ++slot) {
            point.paths[slot].step(before.at(slot), point.inside.at(slot));
        }
        return settled;
    }

    /// Takes the inputs at \a positions of \a point to \a values: algorithm A, the changing inputs read Unknown, then,
    /// with \a thenB, algorithm B, their new values (§2.7). False once the work limit is passed.
    bool change(LoopPoint &point, const QVector<int> &positions, const QVector<Status> &values, const bool thenB)
    {
        for (const int position : positions) {
            point.outside[position] = Status::Unknown;
        }
        if (!settle(point)) {
            return false;
        }
        if (!thenB) {
            return true;
        }
        for (int index = 0; index < positions.size(); ++index) {
            point.outside[positions.at(index)] = values.at(index);
        }
        return settle(point);
    }

    /// \a points closed under the inputs at \a positions moving at will, one change at a time, each taking every
    /// value, as a pulse may: the points reached range over every combination of their values (§2.7). A point a later
    /// way raises is followed again. False once the work limit is passed.
    bool closeOverMoving(QVector<LoopPoint> &points, const QVector<int> &positions)
    {
        QVector<int> pending(points.size());
        std::iota(pending.begin(), pending.end(), 0);
        while (!pending.isEmpty()) {
            const LoopPoint point = points.at(pending.takeLast());
            for (const int position : positions) {
                for (const Status value : {Status::Inactive, Status::Active, Status::Unknown}) {
                    if (point.outside.at(position) == value) {
                        continue;
                    }
                    LoopPoint next = point;
                    if (!change(next, {position}, {value}, true)) {
                        return false;
                    }
                    const int changed = addPoint(points, next);
                    if (changed >= 0) {
                        pending.append(changed);
                    }
                }
            }
        }
        return true;
    }

    [[nodiscard]] int limit() const { return m_limit; }
    [[nodiscard]] int unconverged() const { return m_unconverged; }

private:
    /// The members of \a point evaluated in turn until none changes. False once the work limit is passed.
    bool iterate(LoopPoint &point)
    {
        // A monotone loop moves each slot at most twice, down in A and up in B, so a pass that changes nothing comes
        // within one pass per slot and one more; a cap past that only stops a loop that is not monotone
        const qsizetype cap = (2 * point.inside.size()) + 2;
        for (qsizetype pass = 0; pass < cap; ++pass) {
            bool changed = false;
            for (const int member : m_members) {
                const Node &node = m_topology.nodes.at(member);
                QVector<Status> inputs;
                for (const Input &input : node.inputs) {
                    if (input.slot < 0) {
                        inputs.append(input.constant);
                    } else if (m_slotAt.contains(input.slot)) {
                        inputs.append(point.inside.at(m_slotAt.value(input.slot)));
                    } else {
                        inputs.append(point.outside.at(m_outsideAt.value(input.slot)));
                    }
                }
                const QVector<Status> outputs = compute(node, inputs);
                if (++m_work > m_limit) {
                    return false;
                }
                for (int output = 0; output < node.outputs; ++output) {
                    Status &slot = point.inside[m_slotAt.value(node.firstSlot + output)];
                    if (slot != outputs.at(output)) {
                        slot = outputs.at(output);
                        changed = true;
                    }
                }
            }
            if (!changed) {
                return true;
            }
        }
        ++m_unconverged;
        return true;
    }

    const Topology &m_topology;
    const QVector<int> &m_members;
    const QHash<int, int> &m_slotAt;
    const QHash<int, int> &m_outsideAt;
    int m_limit;
    int m_work = 0;
    int m_unconverged = 0;
};

/**
 * \brief Every order of a loop's \a events from \a start, each event A then B (\a thenB) or A alone, and the moving
 * inputs at \a moving taking every value at every step, after the last event too, then their values \a movingNow.
 * \details Up to kOrderedEvents events the orders are enumerated; past that, a search over the subsets of the events
 * keeps the distinct points each reaches, which gives every order's end without enumerating them. With A alone, the
 * moving inputs read Unknown throughout, each event's inputs read Unknown from the event on, and the end is B with
 * every input at its new value. Empty once the work limit is passed.
 *
 * Question for the plan: read so, A alone gives one end in every order, since A from a fixed point reaches the greatest
 * fixed point below it whatever the order the inputs are lowered in; that end is the fallback's, and the two differ
 * only in what pulses, the tier where a way moves twice, the fallback wherever A makes a level Unknown. The spec does
 * not say whether the tier is meant to differ in its values too (§2.7, §2.8).
 */
std::optional<QVector<LoopPoint>> followOrders(LoopIteration &iteration, const LoopPoint &start,
                                               const QVector<LoopEvent> &events, const QVector<int> &moving,
                                               const QVector<Status> &movingNow, const bool thenB,
                                               const int orderedEvents)
{
    const auto close = [&](QVector<LoopPoint> &points) {
        return !thenB || iteration.closeOverMoving(points, moving);
    };
    const auto apply = [&](const QVector<LoopPoint> &points,
                           const LoopEvent &event) -> std::optional<QVector<LoopPoint>> {
        QVector<LoopPoint> next;
        for (LoopPoint point : points) {
            if (!iteration.change(point, event.positions, event.values, thenB)) {
                return std::nullopt;
            }
            addPoint(next, point);
        }
        return next;
    };
    const auto finish = [&](const QVector<LoopPoint> &points) -> std::optional<QVector<LoopPoint>> {
        // From the points closed after the last event, the moving inputs take their own values; with A alone, every
        // input does
        LoopEvent last{moving, movingNow};
        if (!thenB) {
            for (const LoopEvent &event : events) {
                last.positions.append(event.positions);
                last.values.append(event.values);
            }
        }
        QVector<LoopPoint> finals;
        for (LoopPoint point : points) {
            for (int index = 0; index < last.positions.size(); ++index) {
                point.outside[last.positions.at(index)] = last.values.at(index);
            }
            if (!iteration.settle(point)) {
                return std::nullopt;
            }
            addPoint(finals, point);
        }
        return finals;
    };

    LoopPoint first = start;
    if (!thenB) {
        // With A alone, the moving inputs read Unknown throughout
        if (!iteration.change(first, moving, {}, false)) {
            return std::nullopt;
        }
    }
    QVector<LoopPoint> finals;
    const int count = static_cast<int>(events.size());
    if (count <= orderedEvents) {
        QVector<int> order(count);
        std::iota(order.begin(), order.end(), 0);
        do {
            QVector<LoopPoint> points{first};
            if (!close(points)) {
                return std::nullopt;
            }
            for (const int event : std::as_const(order)) {
                auto next = apply(points, events.at(event));
                if (!next || !close(*next)) {
                    return std::nullopt;
                }
                points = *next;
            }
            const auto ends = finish(points);
            if (!ends) {
                return std::nullopt;
            }
            for (const LoopPoint &point : *ends) {
                addPoint(finals, point);
            }
        } while (std::next_permutation(order.begin(), order.end()));
        return finals;
    }

    // Past the enumerated orders: the subsets of the events, in increasing order, so every subset of a set is reached
    // before the set itself. Each subset takes an evaluation per event it lacks, at the least, count * 2^(count - 1)
    // in all, so a count of events the work limit could never cover goes to the next tier before any mask is formed
    // (P5.21)
    if ((count > 30) || ((qint64{count} << (count - 1)) > iteration.limit())) {
        return std::nullopt;
    }
    const qsizetype subsets = qsizetype{1} << count;
    QVector<QVector<LoopPoint>> reached(subsets);
    reached[0] = {first};
    for (qsizetype mask = 0; mask < subsets; ++mask) {
        if (reached.at(mask).isEmpty()) {
            continue;
        }
        if (!close(reached[mask])) {
            return std::nullopt;
        }
        for (int event = 0; event < count; ++event) {
            if ((mask >> event) & 1) {
                continue;
            }
            const auto next = apply(reached.at(mask), events.at(event));
            if (!next) {
                return std::nullopt;
            }
            for (const LoopPoint &point : *next) {
                addPoint(reached[mask | (qsizetype{1} << event)], point);
            }
        }
    }
    return finish(reached.last());
}

} // namespace ReferenceSimulatorDetail

using namespace ReferenceSimulatorDetail;

ReferenceSimulator::ReferenceSimulator(const Scene *scene)
    : ReferenceSimulator(scene, Mode::Functional)
{
}

ReferenceSimulator::ReferenceSimulator(const Scene *scene, const Mode mode, const Delays &delays)
    : m_topology(readCircuit(scene, (mode == Mode::Temporal) ? delays : Delays{}))
    , m_mode(mode)
{
    powerOn();
}

void ReferenceSimulator::powerOn()
{
    const Topology &topology = *m_topology;
    m_counters.unsupported = topology.unsupported;

    // Power-on (§2.4) at time 0: sources at their levels, clocks at the level their phase gives at time 0, each from
    // the latest time of its grid at or before it (§2.11), memory at Q low and ~Q high, and every combinational output
    // Unknown
    m_time = 0;
    m_values.fill(Status::Unknown, topology.slotCount);
    m_divergent.fill(false, topology.slotCount);
    m_covering.fill(false, topology.slotCount);
    m_memory.resize(topology.nodes.size());
    m_clocks.resize(topology.nodes.size());
    m_scheduled.resize(topology.nodes.size());
    for (int index = 0; index < topology.nodes.size(); ++index) {
        const Node &node = topology.nodes.at(index);
        if (node.clock) {
            m_clocks[index].reference = clockGridAtOrBefore(node, 0);
            m_values[node.firstSlot] = clockLevelAt(node, 0);
        } else if (node.kind == Kind::Source) {
            for (int output = 0; output < node.outputs; ++output) {
                m_values[node.firstSlot + output] = powerOnLevel(*node.element, output);
            }
        } else if (node.kind == Kind::Memory) {
            m_values[node.firstSlot] = Status::Inactive;
            m_values[node.firstSlot + 1] = Status::Active;
        }
    }
    runRounds({}, true);
}

void ReferenceSimulator::set(const Element *source, const bool level, const int port)
{
    queue(source, level, port, std::nullopt);
}

void ReferenceSimulator::setAt(const qint64 time, const Element *source, const bool level, const int port)
{
    queue(source, level, port, time);
}

void ReferenceSimulator::queue(const Element *source, const bool level, const int port,
                               const std::optional<qint64> time)
{
    const int index = m_topology->nodeOf.value(source, -1);
    if ((index < 0) || (m_topology->nodes.at(index).kind != Kind::Source) || m_topology->nodes.at(index).clock) {
        return;
    }
    // A rotary selects one output at a time, so selecting one deselects the others
    const Node &node = m_topology->nodes.at(index);
    QVector<std::pair<int, bool>> levels{{port, level}};
    if ((node.type == ElementType::InputRotary) && level) {
        for (int output = 0; output < node.outputs; ++output) {
            if (output != port) {
                levels.append({output, false});
            }
        }
    }
    for (const auto &[output, high] : std::as_const(levels)) {
        const int slot = node.firstSlot + output;
        if (time) {
            // A timed change runs in the instant of its time, against the value then; a later change at the same time
            // replaces it
            m_timed.erase(std::remove_if(m_timed.begin(), m_timed.end(),
                                         [slot, time](const TimedChange &change) {
                                             return (change.change.slot == slot) && (change.time == *time);
                                         }),
                          m_timed.end());
            m_timed.append({*time, {slot, levelStatus(high), false, index}});
            continue;
        }
        // An untimed change seeded back to its source's published level drops the change it had queued (§2.12)
        m_changes.erase(std::remove_if(m_changes.begin(), m_changes.end(),
                                       [slot](const Publication &change) { return change.slot == slot; }),
                        m_changes.end());
        if (m_values.at(slot) != levelStatus(high)) {
            m_changes.append({slot, levelStatus(high), false, index});
        }
    }
}

bool ReferenceSimulator::seedsDue() const
{
    return !m_changes.isEmpty() || !m_inFlight.isEmpty() || m_rebuilt;
}

void ReferenceSimulator::runSeeds(QVector<Publication> alsoDue)
{
    // The publications in flight land with the untimed changes, the start of a tick, a settle or an instant; after a
    // rebuild, every input is seeded: the instant visits every unit (§2.12)
    QVector<Publication> changes;
    std::swap(changes, m_inFlight);
    changes.append(m_changes);
    m_changes.clear();
    changes.append(alsoDue);
    const bool rebuilt = m_rebuilt;
    m_rebuilt = false;
    if (!changes.isEmpty() || rebuilt) {
        runInstantAt(m_time, changes, rebuilt);
    }
}

void ReferenceSimulator::runInstant()
{
    runSeeds({});
}

void ReferenceSimulator::runInstantAt(const qint64 time, QVector<Publication> changes, const bool visitAll)
{
    m_time = time;
    runRounds(std::move(changes), visitAll);
}

std::optional<qint64> ReferenceSimulator::nextDue(const bool clocks) const
{
    // The earliest time a clock edge (where \a clocks holds), a delayed publication or a timed change is due, a timed
    // change made before the current time being due at once
    std::optional<qint64> next;
    const auto consider = [&next](const qint64 time) {
        if (!next || (time < *next)) {
            next = time;
        }
    };
    const Topology &topology = *m_topology;
    for (int index = 0; index < topology.nodes.size(); ++index) {
        const Node &node = topology.nodes.at(index);
        if (clocks && node.clock && !node.locked) {
            consider(m_clocks.at(index).reference + node.half);
        }
        if (m_scheduled.at(index)) {
            consider(m_scheduled.at(index)->time);
        }
    }
    for (const TimedChange &change : m_timed) {
        consider(std::max(change.time, m_time));
    }
    return next;
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::dueAt(const qint64 time, const bool clocks)
{
    // Everything due at \a time, each change a cause of its own: the clock edges, each advancing its reference by
    // exactly a half period (§2.11), the delayed publications, as plain values (§2.8), and the timed changes
    const Topology &topology = *m_topology;
    QVector<Publication> due;
    for (int index = 0; index < topology.nodes.size(); ++index) {
        const Node &node = topology.nodes.at(index);
        if (clocks && node.clock && !node.locked && (m_clocks.at(index).reference + node.half == time)) {
            m_clocks[index].reference = time;
            const Status level = (m_values.at(node.firstSlot) == Status::Active) ? Status::Inactive : Status::Active;
            due.append({node.firstSlot, level, false, index});
        }
        if (m_scheduled.at(index) && (m_scheduled.at(index)->time == time)) {
            const Scheduled scheduled = *m_scheduled.at(index);
            m_scheduled[index].reset();
            for (int output = 0; output < node.outputs; ++output) {
                const int slot = node.firstSlot + output;
                if (scheduled.values.at(output) != m_values.at(slot)) {
                    due.append({slot, scheduled.values.at(output), false, index, false, scheduled.covering.at(output)});
                }
            }
        }
    }
    QVector<TimedChange> later;
    for (const TimedChange &change : std::as_const(m_timed)) {
        if (std::max(change.time, m_time) != time) {
            later.append(change);
        } else if (change.change.value != m_values.at(change.change.slot)) {
            due.append(change.change);
        }
    }
    m_timed = later;
    return due;
}

void ReferenceSimulator::tickTo(const qint64 time)
{
    if (time < m_time) {
        return;
    }
    if (m_mode == Mode::Temporal) {
        // The user's changes first, as an instant of their own; then the window drained, each time an instant
        if (seedsDue()) {
            runSeeds({});
        }
        for (std::optional<qint64> next = nextDue(true); next && (*next < time); next = nextDue(true)) {
            runInstantAt(*next, dueAt(*next, true), false);
        }
        m_time = time;
        return;
    }

    // Everything due before \a time, in time order, each distinct time an instant: the untimed changes at the tick's
    // start, with anything else due then. Question for the plan: §2.12 seeds an untimed change "at the start of the
    // tick"; read as the time the last tick reached, so it shares an instant with an edge due then (one due exactly
    // at the last tick's time, which "more than a half period" left to this one)
    if (seedsDue()) {
        const std::optional<qint64> next = nextDue(true);
        runSeeds((next && (*next == m_time) && (*next < time)) ? dueAt(m_time, true) : QVector<Publication>{});
    }
    for (std::optional<qint64> next = nextDue(true); next && (*next < time); next = nextDue(true)) {
        runInstantAt(*next, dueAt(*next, true), false);
    }
    m_time = time;
}

int ReferenceSimulator::settle(const int budget)
{
    // Instants while one is due, each at the earliest time something is due, within the budget; no clock is seeded.
    // In functional mode time is wall time, which only a tick moves, so only what is due at the current time runs
    const qint64 start = m_time;
    int ran = 0;
    while (true) {
        const std::optional<qint64> next = (m_mode == Mode::Temporal) ? nextDue(false) : std::nullopt;
        const bool seeds = seedsDue();
        if (!seeds && !next) {
            break;
        }
        if (ran == budget) {
            ++m_counters.settleStops;
            break;
        }
        if (seeds) {
            runSeeds({});
        } else if (next) {
            runInstantAt(*next, dueAt(*next, false), false);
        }
        ++ran;
    }

    // The temporal clocks are held for the simulated time the settle took, a locked one like the others: a lock
    // changes what a clock shows, not where its edges fall (§2.11)
    if (m_mode == Mode::Temporal) {
        for (int index = 0; index < m_topology->nodes.size(); ++index) {
            if (m_topology->nodes.at(index).clock) {
                m_clocks[index].reference += m_time - start;
            }
        }
    }
    return ran;
}

void ReferenceSimulator::setMode(const Mode mode, const Delays &delays)
{
    // Every value is kept, Unknown included, and nothing is seeded: only the delays change, and with them the loops.
    // Question for the plan: §2.14 does not say what becomes of a publication pending at the switch; it is kept and
    // lands at its time, so nothing in flight is lost
    auto topology = std::make_shared<Topology>(*m_topology);
    arrange(*topology, (mode == Mode::Temporal) ? delays : Delays{});
    m_topology = topology;
    m_mode = mode;
}

void ReferenceSimulator::rebuild(const Scene *scene, const Delays &delays)
{
    const std::shared_ptr<const Topology> old = m_topology;
    m_topology = readCircuit(scene, (m_mode == Mode::Temporal) ? delays : Delays{});
    const Topology &topology = *m_topology;
    m_counters.unsupported = topology.unsupported;
    QHash<QString, int> oldIndex;
    for (int index = 0; index < old->nodes.size(); ++index) {
        oldIndex.insert(old->nodes.at(index).key, index);
    }

    const QVector<Status> oldValues = m_values;
    const QVector<bool> oldCovering = m_covering;
    const QVector<MemoryState> oldMemory = m_memory;
    const QVector<ClockState> oldClocks = m_clocks;
    const QVector<std::optional<Scheduled>> oldScheduled = m_scheduled;
    m_values.fill(Status::Unknown, topology.slotCount);
    m_divergent.fill(false, topology.slotCount);
    m_covering.fill(false, topology.slotCount);
    m_memory = QVector<MemoryState>(topology.nodes.size());
    m_clocks = QVector<ClockState>(topology.nodes.size());
    m_scheduled = QVector<std::optional<Scheduled>>(topology.nodes.size());

    // A node whose element keeps its place and output count keeps its published outputs; a new element, or one morphed
    // to another type, is a new node (§2.14)
    QVector<int> fresh;
    for (int index = 0; index < topology.nodes.size(); ++index) {
        const Node &node = topology.nodes.at(index);
        const int was = oldIndex.value(node.key, -1);
        const bool survives = (was >= 0) && (old->nodes.at(was).outputs == node.outputs);
        if (survives) {
            const Node &before = old->nodes.at(was);
            for (int output = 0; output < node.outputs; ++output) {
                m_values[node.firstSlot + output] = oldValues.at(before.firstSlot + output);
                m_covering[node.firstSlot + output] = oldCovering.at(before.firstSlot + output);
            }
            m_scheduled[index] = oldScheduled.at(was);
        }
        if (node.clock) {
            if (survives) {
                // A clock keeps its reference; unlocked by this rebuild, it drops the edges it missed: those of its grid
                // since its reference that a never-locked clock ran, before the current time, each advancing the
                // reference by a half period and the odd count flipping it (§2.11)
                m_clocks[index] = oldClocks.at(was);
                if (old->nodes.at(was).locked && !node.locked) {
                    const qint64 missed = std::max<qint64>(
                        0, floorDiv(m_time - m_clocks.at(index).reference + node.half - 1, node.half) - 1);
                    m_clocks[index].reference += missed * node.half;
                    if ((missed % 2) != 0) {
                        Status &level = m_values[node.firstSlot];
                        level = (level == Status::Active) ? Status::Inactive : Status::Active;
                    }
                }
            } else {
                // Question for the plan: §2.11 powers a clock on at time 0 and says nothing of one a rebuild adds; it
                // starts at its waveform's level at the current time, from the latest time of its grid at or before it
                m_clocks[index].reference = clockGridAtOrBefore(node, m_time);
                m_values[node.firstSlot] = clockLevelAt(node, m_time);
            }
        } else if (node.kind == Kind::Source) {
            for (int output = 0; !survives && (output < node.outputs); ++output) {
                m_values[node.firstSlot + output] = powerOnLevel(*node.element, output);
            }
        } else if (node.kind == Kind::Memory) {
            // A memory node keeps its stored state and last control levels when its kind and port counts are
            // unchanged, and otherwise starts fresh: Q low, its control levels from the published inputs (§2.14).
            // Question for the plan: one whose input count changes keeps its id and output count, so it keeps its
            // published outputs too; read so, its slots show them until its fresh sample publishes what it stores
            const bool keepsState = survives && (old->nodes.at(was).inputs.size() == node.inputs.size());
            if (keepsState) {
                m_memory[index] = oldMemory.at(was);
            } else if (!survives) {
                m_values[node.firstSlot] = Status::Inactive;
                m_values[node.firstSlot + 1] = Status::Active;
            }
        } else if (!survives) {
            fresh.append(index);
        }
    }

    // The changes queued and the publications in flight follow their nodes; those of a node that did not survive go
    QHash<int, int> survivor;
    for (int index = 0; index < topology.nodes.size(); ++index) {
        const int was = oldIndex.value(topology.nodes.at(index).key, -1);
        if ((was >= 0) && (old->nodes.at(was).outputs == topology.nodes.at(index).outputs)) {
            survivor.insert(was, index);
        }
    }
    QVector<int> oldSlotNode(old->slotCount, -1);
    for (int index = 0; index < old->nodes.size(); ++index) {
        for (int output = 0; output < old->nodes.at(index).outputs; ++output) {
            oldSlotNode[old->nodes.at(index).firstSlot + output] = index;
        }
    }
    const auto follow = [&](QVector<Publication> &publications) {
        QVector<Publication> kept;
        for (Publication publication : std::as_const(publications)) {
            const int was = oldSlotNode.at(publication.slot);
            if (!survivor.contains(was)) {
                continue;
            }
            const int now = survivor.value(was);
            publication.slot = topology.nodes.at(now).firstSlot + (publication.slot - old->nodes.at(was).firstSlot);
            publication.cause = survivor.value(publication.cause, now);
            kept.append(publication);
        }
        publications = kept;
    };
    follow(m_changes);
    follow(m_inFlight);
    QVector<TimedChange> timed;
    for (const TimedChange &change : std::as_const(m_timed)) {
        QVector<Publication> one{change.change};
        follow(one);
        if (!one.isEmpty()) {
            timed.append({change.time, one.first()});
        }
    }
    m_timed = timed;

    // A new combinational node starts at its result against the published values, not at its power-on Unknown; new
    // nodes that read each other take theirs in passes until none changes, which ends, since every kernel is monotone
    // and each starts at Unknown. Question for the plan: §2.14 does not say where a new node in a zero-delay loop
    // starts; read so, it starts at what those passes give it, and the loop settles from there
    for (bool changed = true; changed;) {
        changed = false;
        for (const int index : std::as_const(fresh)) {
            const Node &node = topology.nodes.at(index);
            QVector<Status> inputs;
            for (const Input &input : node.inputs) {
                inputs.append((input.slot >= 0) ? m_values.at(input.slot) : input.constant);
            }
            const QVector<Status> outputs = compute(node, inputs);
            for (int output = 0; output < node.outputs; ++output) {
                if (m_values.at(node.firstSlot + output) != outputs.at(output)) {
                    m_values[node.firstSlot + output] = outputs.at(output);
                    changed = true;
                }
            }
        }
    }
    m_rebuilt = true;
}

QVector<Status> ReferenceSimulator::observed(const Element *element) const
{
    QVector<Status> values;
    const int index = m_topology->nodeOf.value(element, -1);
    if (index >= 0) {
        const Node &node = m_topology->nodes.at(index);
        for (int output = 0; output < node.outputs; ++output) {
            values.append(m_values.at(node.firstSlot + output));
        }
        return values;
    }
    for (const Input &input : m_topology->shown.value(element)) {
        values.append((input.slot >= 0) ? m_values.at(input.slot) : input.constant);
    }
    return values;
}

Status ReferenceSimulator::output(const Element *element, const int port) const
{
    return observed(element).value(port, Status::Unknown);
}

void ReferenceSimulator::runRounds(QVector<Publication> changes, bool visitAll)
{
    ++m_counters.instants;
    m_counters.rounds = 0;
    QVector<Publication> pending = std::move(changes);
    // The state each round of the instant started from, its publications in slot order, and its hash (§2.9)
    QVector<RoundState> states;
    QVector<std::uint64_t> hashes;
    const auto stateOf = [this](const QVector<Publication> &due) {
        RoundState state{m_values, m_divergent, m_covering, m_memory, due, m_scheduled};
        std::sort(state.pending.begin(), state.pending.end(),
                  [](const Publication &a, const Publication &b) { return a.slot < b.slot; });
        StateHash hash;
        for (const Status value : std::as_const(state.values)) {
            hash.add(static_cast<int>(value));
        }
        for (const bool mark : std::as_const(state.divergent)) {
            hash.add(mark ? 1 : 0);
        }
        for (const bool mark : std::as_const(state.covering)) {
            hash.add(mark ? 1 : 0);
        }
        for (const std::optional<Scheduled> &scheduled : std::as_const(state.scheduled)) {
            hash.add(scheduled ? static_cast<int>(scheduled->time) : -1);
        }
        for (const MemoryState &memory : std::as_const(state.memory)) {
            hash.add(static_cast<int>(memory.stored.q));
            hash.add(static_cast<int>(memory.stored.notQ));
            for (const Status value : memory.last) {
                hash.add(static_cast<int>(value));
            }
            hash.add(memory.fresh ? 1 : 0);
        }
        for (const Publication &publication : std::as_const(state.pending)) {
            hash.add(publication.slot);
            hash.add(static_cast<int>(publication.value));
            hash.add(publication.pulse ? 1 : 0);
            hash.add(publication.cause);
            hash.add(publication.divergent ? 1 : 0);
            hash.add(publication.covering ? 1 : 0);
        }
        return std::pair{std::move(state), hash.value()};
    };
    while (true) {
        if (pending.isEmpty() && !visitAll) {
            // A round published nothing: the fresh memory nodes sample, and what they publish starts another (§2.6)
            pending = sampleFresh();
            if (pending.isEmpty()) {
                break;
            }
        }
        if (m_counters.rounds == kRoundBudget) {
            // The budget stops the instant, with its warning. Question for the plan: §2.9 does not say what becomes of
            // the publications still due. They stay in flight and land at the next instant's start as plain values,
            // as a delayed publication lands in a later instant (§2.8), so each slot catches up with its publisher
            ++m_counters.budgetStops;
            m_inFlight = withoutPulses(pending, false);
            break;
        }

        // A round that would start from a state an earlier round of the instant started from trips. The trip falls
        // between rounds, so the Unknowns the cycled memory stores reach memory only through a round's settled logic
        std::pair<RoundState, std::uint64_t> start = stateOf(pending);
        for (qsizetype earlier = 0; earlier < states.size(); ++earlier) {
            if ((hashes.at(earlier) == start.second) && (states.at(earlier) == start.first)) {
                pending = trip(states.mid(earlier), pending);
                start = stateOf(pending);
                break;
            }
        }
        states.append(start.first);
        hashes.append(start.second);

        pending = runRound(pending, m_counters.rounds == 0);
        ++m_counters.rounds;
        visitAll = false;
    }
    // A divergent Unknown stands for one value per order until the instant ends; from then on it is a value (§2.8)
    m_divergent.fill(false);
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::runRound(const QVector<Publication> &due,
                                                                      const bool firstRound)
{
    const Topology &topology = *m_topology;
    QVector<Publication> applied = due;
    QVector<Reading> round;
    QVector<int> merged;
    while (true) {
        round = QVector<Reading>(topology.slotCount);
        for (int slot = 0; slot < topology.slotCount; ++slot) {
            const bool divergent = m_divergent.at(slot);
            round[slot] = {m_values.at(slot), m_values.at(slot), -1, false, divergent, divergent, m_covering.at(slot)};
        }
        for (const Publication &publication : std::as_const(applied)) {
            Reading &reading = round[publication.slot];
            reading.now = publication.value;
            reading.cause = publication.cause;
            reading.pulse = publication.pulse;
            reading.divergent = publication.divergent;
            reading.covering = publication.covering;
        }
        for (const int index : topology.order) {
            evaluateCombinational(index, round);
        }

        // A delayed node whose publication falls due in the instant's first round, as one of its inputs changes from
        // another cause, publishes the merge of its old value and the due one, and its readers run again: the tie the
        // pass found undoes the pass, which runs again from the round's start with the merge (§2.10)
        QVector<int> ties;
        for (int position = 0; firstRound && (position < applied.size()); ++position) {
            const int cause = applied.at(position).cause;
            if ((cause < 0) || (topology.nodes.at(cause).delay == 0) || topology.nodes.at(cause).clock
                || merged.contains(cause) || ties.contains(cause)) {
                continue;
            }
            for (const Input &input : topology.nodes.at(cause).inputs) {
                if (input.slot < 0) {
                    continue;
                }
                const Reading &reading = round.at(input.slot);
                const bool changes = reading.pulse || !sameValue(reading.before, reading.now);
                if (changes && (reading.cause != cause)) {
                    ties.append(cause);
                    break;
                }
            }
        }
        if (ties.isEmpty()) {
            break;
        }
        for (Publication &publication : applied) {
            const Status old = m_values.at(publication.slot);
            if (ties.contains(publication.cause) && !sameValue(old, publication.value)) {
                // The merge: Unknown, one level in each order, or a pulse where the old value was Unknown (§2.8)
                publication.value = Status::Unknown;
                publication.pulse = !isLevel(old);
                publication.divergent = true;
                publication.covering = true;
            }
        }
        m_counters.ties += static_cast<int>(ties.size());
        merged.append(ties);
    }

    QVector<Publication> published;
    for (const int index : topology.memory) {
        sampleMemory(index, round, published);
    }
    for (int loop = 0; loop < topology.loops.size(); ++loop) {
        settleLoop(loop, round, published);
    }
    for (const int index : topology.delayed) {
        evaluateDelayed(index, round);
    }

    for (int slot = 0; slot < topology.slotCount; ++slot) {
        m_values[slot] = round.at(slot).now;
        m_divergent[slot] = round.at(slot).divergent;
        m_covering[slot] = round.at(slot).covering;
    }
    return published;
}

void ReferenceSimulator::evaluateDelayed(const int index, const QVector<Reading> &round)
{
    // A delayed node evaluates at its inputs' new values, a pulse among them swallowed, and schedules its result
    // (§2.8, §2.10)
    const Node &node = m_topology->nodes.at(index);
    QVector<Status> inputs;
    QVector<int> marked;
    for (int input = 0; input < node.inputs.size(); ++input) {
        const Reading reading = readingOf(input, index, round);
        inputs.append(reading.now);
        if ((node.inputs.at(input).slot >= 0) && (reading.divergent || reading.covering)) {
            marked.append(input);
        }
    }
    QVector<Status> published;
    for (int output = 0; output < node.outputs; ++output) {
        published.append(round.at(node.firstSlot + output).now);
    }
    schedule(index, compute(node, inputs), decidedByLevels(node, inputs, marked), published);
}

void ReferenceSimulator::schedule(const int index, const QVector<Status> &values, const QVector<bool> &covering,
                                  const QVector<Status> &published)
{
    // A result the node has pending, or has published with none pending, changes nothing. Any other supersedes the
    // pending one (inertial delay): back at the published values, the node publishes nothing; otherwise it publishes
    // at t + d (§2.10)
    std::optional<Scheduled> &pending = m_scheduled[index];
    if (values == (pending ? pending->values : published)) {
        return;
    }
    if (values == published) {
        pending.reset();
        return;
    }
    pending = Scheduled{m_time + m_topology->nodes.at(index).delay, values, covering};
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::trip(const QVector<RoundState> &cycle,
                                                                  const QVector<Publication> &pending)
{
    // Question for the plan: "warned once" is read as once per run, at its first trip
    ++m_counters.trips;
    if (m_counters.oscillationWarnings == 0) {
        ++m_counters.oscillationWarnings;
    }

    // The memory nodes that cycled: each one that published in the cycle's rounds, a change or a pulse
    const Topology &topology = *m_topology;
    QVector<int> cycled;
    for (const RoundState &state : cycle) {
        for (const Publication &publication : state.pending) {
            const int cause = publication.cause;
            if ((cause >= 0) && (topology.nodes.at(cause).kind == Kind::Memory) && !cycled.contains(cause)) {
                cycled.append(cause);
            }
        }
    }

    // The cycled memory stores Unknown and publishes it in place of what it had due. What else is due is not read as
    // a pulse again: a pulse that changes its slot is that change, by its publisher (§2.9). Question for the plan: a
    // trip's Unknown is read as plain, not divergent
    QVector<Publication> published;
    for (const Publication &publication : withoutPulses(pending, true)) {
        if (!cycled.contains(publication.cause)) {
            published.append(publication);
        }
    }
    for (const int index : std::as_const(cycled)) {
        m_memory[index].stored = {Status::Unknown, Status::Unknown};
        for (int output = 0; output < 2; ++output) {
            const int slot = topology.nodes.at(index).firstSlot + output;
            if ((m_values.at(slot) != Status::Unknown) || m_divergent.at(slot)) {
                published.append({slot, Status::Unknown, false, index, false});
            }
        }
    }
    return published;
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::withoutPulses(const QVector<Publication> &pending,
                                                                           const bool keepMarks) const
{
    // Each publication as a plain one, its divergent mark kept where \a keepMarks holds; one that leaves its slot as it
    // stands publishes nothing
    QVector<Publication> plain;
    for (Publication publication : pending) {
        publication.pulse = false;
        publication.divergent = keepMarks && publication.divergent;
        const bool markTurns = keepMarks && (publication.divergent != m_divergent.at(publication.slot));
        if ((publication.value != m_values.at(publication.slot)) || markTurns) {
            plain.append(publication);
        }
    }
    return plain;
}

ReferenceSimulator::Reading ReferenceSimulator::readingOf(const int input, const int index,
                                                          const QVector<Reading> &round) const
{
    const Input &source = m_topology->nodes.at(index).inputs.at(input);
    if (source.slot >= 0) {
        return round.at(source.slot);
    }
    return {source.constant, source.constant, -1, false};
}

void ReferenceSimulator::evaluateCombinational(const int index, QVector<Reading> &round) const
{
    const Node &node = m_topology->nodes.at(index);
    const int inputCount = static_cast<int>(node.inputs.size());
    QVector<Reading> inputs;
    for (int input = 0; input < inputCount; ++input) {
        inputs.append(readingOf(input, index, round));
    }

    // The changing inputs follow their causes; an input that may pulse moves at will, at no event of its own (§2.5).
    // Where the node has an event or a pulse, a divergent input that did not change takes its levels too (§2.8).
    // Question for the plan: §2.5 reads a divergent input that did not change at its levels "in some set of the
    // events"; with no event, the empty set alone would make every reader of a divergent Unknown pulse in every round,
    // so the rule is applied only where the node has an event or a pulse
    QVector<int> causes;
    QVector<int> causeOf(inputCount, -1);
    QVector<int> moving;
    QVector<int> steady;
    QVector<int> divergent;
    for (int input = 0; input < inputCount; ++input) {
        const Reading &reading = inputs.at(input);
        if (reading.divergent) {
            divergent.append(input);
        }
        if (reading.pulse) {
            moving.append(input);
        } else if (!sameValue(reading.before, reading.now)) {
            if (!causes.contains(reading.cause)) {
                causes.append(reading.cause);
            }
            causeOf[input] = static_cast<int>(causes.indexOf(reading.cause));
        } else if (reading.divergent && reading.wasDivergent) {
            steady.append(input);
        }
    }
    if (!causes.isEmpty() || !moving.isEmpty()) {
        moving.append(steady);
    }

    // The outputs once the causes in \a mask have happened, the inputs that may pulse at \a levels where given
    const auto outputsAt = [&](const int mask, const int levels, const bool atLevels) {
        QVector<Status> values;
        for (int input = 0; input < inputCount; ++input) {
            const Reading &reading = inputs.at(input);
            const bool happened = (causeOf.at(input) >= 0) && (((mask >> causeOf.at(input)) & 1) != 0);
            values.append(((causeOf.at(input) >= 0) && !happened) ? reading.before : reading.now);
        }
        if (atLevels) {
            for (int position = 0; position < moving.size(); ++position) {
                values[moving.at(position)] = levelStatus(((levels >> position) & 1) != 0);
            }
        }
        return compute(node, values);
    };
    const int sets = subsets(static_cast<int>(causes.size()));
    const int all = sets - 1;
    QVector<QVector<Status>> at;
    for (int mask = 0; mask < sets; ++mask) {
        at.append(outputsAt(mask, 0, false));
    }

    // An Unknown output is divergent where some levels of the divergent slots it reads make it a level (§2.8)
    QVector<int> divergentSlots;
    for (const int input : std::as_const(divergent)) {
        if (!divergentSlots.contains(node.inputs.at(input).slot)) {
            divergentSlots.append(node.inputs.at(input).slot);
        }
    }
    QVector<bool> marked(node.outputs, false);
    for (int levels = 0; !divergent.isEmpty() && (levels < subsets(static_cast<int>(divergentSlots.size())));
         ++levels) {
        QVector<Status> values;
        for (const Reading &reading : std::as_const(inputs)) {
            values.append(reading.now);
        }
        for (const int input : std::as_const(divergent)) {
            const qsizetype position = divergentSlots.indexOf(node.inputs.at(input).slot);
            values[input] = levelStatus(((levels >> position) & 1) != 0);
        }
        const QVector<Status> outputs = compute(node, values);
        for (int output = 0; output < node.outputs; ++output) {
            marked[output] = marked.at(output) || isLevel(outputs.at(output));
        }
    }

    // An Unknown output descends from a divergent one where some levels of its divergent or covering inputs make it a
    // level (§2.10)
    QVector<Status> nowValues;
    QVector<int> coveringInputs;
    for (int input = 0; input < inputCount; ++input) {
        nowValues.append(inputs.at(input).now);
        if ((node.inputs.at(input).slot >= 0) && (inputs.at(input).divergent || inputs.at(input).covering)) {
            coveringInputs.append(input);
        }
    }
    const QVector<bool> covered = decidedByLevels(node, nowValues, coveringInputs);

    for (int output = 0; output < node.outputs; ++output) {
        Reading &result = round[node.firstSlot + output];
        const Status old = result.before;
        const Status next = at.at(all).at(output);
        const bool markNow = !isLevel(next) && marked.at(output);
        const bool markTurns = !isLevel(old) && !isLevel(next) && (result.wasDivergent != markNow);
        result.divergent = markNow;
        result.covering = covered.at(output);

        // A node may pulse where, in some set of the events, the levels of its pulsing inputs change its output; an
        // output that stays Unknown while its divergent mark turns on or off moved in some order (§2.8)
        bool pulse = markTurns;
        for (int mask = 0; !pulse && !moving.isEmpty() && (mask < sets); ++mask) {
            const Status first = outputsAt(mask, 0, true).at(output);
            for (int levels = 1; !pulse && (levels < subsets(static_cast<int>(moving.size()))); ++levels) {
                pulse = (outputsAt(mask, levels, true).at(output) != first);
            }
        }

        // Over every order of the causes: where every order keeps the output, it does not change; where every order
        // takes it once from the old value to the new one, that is an event; otherwise it may pulse (§2.5). An order
        // is a chain of the sets, so it is enough that no set gives a third value and no set that gives the new value
        // grows, by one more cause, into one that gives the old value back
        bool keeps = true;
        for (int mask = 0; mask < sets; ++mask) {
            const Status value = at.at(mask).at(output);
            keeps = keeps && sameValue(value, old);
            if (!sameValue(value, old) && !sameValue(value, next)) {
                pulse = true;
            }
            for (int cause = 0; cause < causes.size(); ++cause) {
                const int grown = mask | (1 << cause);
                if ((grown != mask) && sameValue(value, next) && !sameValue(value, old)
                    && sameValue(at.at(grown).at(output), old)) {
                    pulse = true;
                }
            }
        }
        if (keeps && sameValue(old, next) && !pulse) {
            // No change of value; a change of the tag alone takes effect and is no event (§2.0)
            result.now = next;
            continue;
        }

        result.now = next;
        result.pulse = pulse;
        if (pulse || !sameValue(at.at(0).at(output), old) || (causes.size() != 1)) {
            // A change with no changing input, as at power-on, an event of its own, or a pulse: this node is its cause
            result.cause = index;
        } else {
            result.cause = causes.first();
        }
    }
}

void ReferenceSimulator::sampleMemory(const int index, const QVector<Reading> &round, QVector<Publication> &published)
{
    const Node &node = m_topology->nodes.at(index);
    MemoryState &state = m_memory[index];
    if (state.fresh) {
        return;
    }
    const int inputCount = static_cast<int>(node.inputs.size());
    QVector<Reading> inputs;
    for (int input = 0; input < inputCount; ++input) {
        inputs.append(readingOf(input, index, round));
    }

    // The covering rule (§2.10, P5.25): a flip-flop whose clock reaches Unknown from a level through a divergent
    // Unknown, one level in each order, may have seen an edge, so its clock moves at will, as a pulse's does: it stores
    // Unknown where an edge would change what it holds. A clock taken to an Unknown that is no level holds (§2.3).
    // Question for the plan: §2.8 lands a delayed publication "as a plain value", and the rule exists for a clock
    // reached through delays (§4.10); read so, the divergent mark ends with its instant and a covering mark, that the
    // Unknown descends from a divergent one, crosses delays and gates and stays while the slot keeps its Unknown
    Reading &clock = inputs[1];
    if (isFlipFlop(node) && !clock.pulse && !isLevel(clock.now) && (clock.divergent || clock.covering)
        && isLevel(state.last.at(1))) {
        clock.pulse = true;
    }

    QVector<int> divergent;
    bool covering = false;
    for (int input = 0; input < inputCount; ++input) {
        const int slot = node.inputs.at(input).slot;
        covering = covering || ((slot >= 0) && !isLevel(inputs.at(input).now) && inputs.at(input).covering);
        if (!inputs.at(input).pulse && (inputs.at(input).divergent || inputs.at(input).wasDivergent)
            && !divergent.contains(slot)) {
            divergent.append(slot);
        }
    }

    // A divergent slot stands for one level per order, so each branch takes one level of each for the whole sample,
    // in every input that reads it, as it reads now and, where it was divergent at the round's start, as the node last
    // sampled it (§2.8)
    QVector<MemoryPoint> ends;
    bool sampled = false;
    for (int branch = 0; branch < subsets(static_cast<int>(divergent.size())); ++branch) {
        QVector<Status> last = state.last;
        QVector<Status> now;
        for (const Reading &reading : std::as_const(inputs)) {
            now.append(reading.now);
        }
        for (int input = 0; input < inputCount; ++input) {
            const qsizetype position = divergent.indexOf(node.inputs.at(input).slot);
            if ((node.inputs.at(input).slot < 0) || (position < 0)) {
                continue;
            }
            const Status level = levelStatus(((branch >> position) & 1) != 0);
            if (inputs.at(input).divergent) {
                now[input] = level;
            }
            if (inputs.at(input).wasDivergent && !isLevel(last.at(input))) {
                last[input] = level;
            }
        }

        // The input changes since the node last sampled, each one a change of its own; a pulsing input moves at will;
        // a change of the tag alone takes effect at once and is no event (§2.0, §2.6)
        QVector<Status> start = last;
        QVector<int> changes;
        QVector<int> moving;
        for (int input = 0; input < inputCount; ++input) {
            if (inputs.at(input).pulse) {
                moving.append(input);
            } else if (!sameValue(last.at(input), now.at(input))) {
                changes.append(input);
            } else {
                start[input] = now.at(input);
            }
        }
        const QVector<Path> paths{Path::startingAt(state.stored.q), Path::startingAt(state.stored.notQ)};
        if (changes.isEmpty() && moving.isEmpty() && (start == last)) {
            addPoint(ends, MemoryPoint{now, state.stored, paths});
            continue;
        }
        sampled = true;

        // Every order of the changes, each order's state carried on, from the stored state recomputed for the tags;
        // the pulsing inputs take every value at every step, after the last change too, and then their own (§2.6).
        // The recomputation takes only the tags: a trip's Unknown stays, though the inputs it stored under, read as
        // they stand, may make a level (§2.9)
        ReferenceMemory retagged = referenceMemoryStep(node.type, last, start, state.stored);
        if (!sameValue(retagged.q, state.stored.q)) {
            retagged.q = state.stored.q;
        }
        if (!sameValue(retagged.notQ, state.stored.notQ)) {
            retagged.notQ = state.stored.notQ;
        }
        std::sort(changes.begin(), changes.end());
        do {
            QVector<MemoryPoint> points{{start, retagged, paths}};
            points = withMovingInputs(node.type, points, moving);
            for (const int input : std::as_const(changes)) {
                points = withMovingInputs(node.type, withInputAt(node.type, points, input, now.at(input)), moving);
            }
            for (const int input : std::as_const(moving)) {
                points = withInputAt(node.type, points, input, now.at(input));
            }
            for (const MemoryPoint &point : std::as_const(points)) {
                addPoint(ends, point);
            }
        } while (std::next_permutation(changes.begin(), changes.end()));
    }
    if (!sampled) {
        return;
    }

    // What every order and branch agrees on, Unknown where they disagree. An output publishes as a pulse where some
    // way moved it twice, or moved it while the merge keeps its published Unknown, or where it stays Unknown while its
    // divergent mark turns; an Unknown from orders or branches that disagree is divergent (§2.6, §2.8)
    QVector<Status> qs;
    QVector<Status> notQs;
    QVector<int> moves{0, 0};
    for (const MemoryPoint &point : std::as_const(ends)) {
        qs.append(point.stored.q);
        notQs.append(point.stored.notQ);
        moves[0] = std::max(moves.at(0), point.paths.at(0).moves());
        moves[1] = std::max(moves.at(1), point.paths.at(1).moves());
    }
    for (int input = 0; input < inputCount; ++input) {
        state.last[input] = inputs.at(input).now;
    }
    const ReferenceMemory before = state.stored;
    state.stored = {agreed(qs), agreed(notQs)};
    const QVector<Status> previous{before.q, before.notQ};
    const QVector<Status> next{state.stored.q, state.stored.notQ};
    const QVector<bool> split{disagree(qs), disagree(notQs)};
    // An Unknown output descends from a divergent one where the orders disagree on it, where it was divergent, where an
    // input that reads such an Unknown changed it, or where it keeps one it had (§2.10)
    QVector<bool> coveringNow;
    for (int output = 0; output < 2; ++output) {
        const Reading &own = round.at(node.firstSlot + output);
        coveringNow.append(!isLevel(next.at(output))
                           && (split.at(output) || own.divergent || covering
                               || (sameValue(next.at(output), previous.at(output)) && own.covering)));
    }
    if (node.delay > 0) {
        // A delayed memory node publishes its stored outputs at t + d, as plain values: the delay swallows a pulse
        // (§2.8, §2.10)
        schedule(index, next, coveringNow,
                 {round.at(node.firstSlot).now, round.at(node.firstSlot + 1).now});
        return;
    }
    for (int output = 0; output < 2; ++output) {
        const int slot = node.firstSlot + output;
        const bool markBefore = round.at(slot).divergent;
        const bool markNow = !isLevel(next.at(output)) && (split.at(output) || markBefore);
        const bool staysUnknown = !isLevel(previous.at(output)) && !isLevel(next.at(output));
        const bool pulse = (moves.at(output) >= 2) || (staysUnknown && (moves.at(output) >= 1))
            || (staysUnknown && (markBefore != markNow));
        if ((next.at(output) != previous.at(output)) || pulse || (markBefore != markNow)) {
            published.append({slot, next.at(output), pulse, index, markNow, coveringNow.at(output)});
        }
    }
}

void ReferenceSimulator::settleLoop(const int loop, const QVector<Reading> &round, QVector<Publication> &published)
{
    const Topology &topology = *m_topology;
    const QVector<int> &members = topology.loops.at(loop);
    ++m_counters.loopSettles;

    // The loop's slots, each with the member that publishes it, and its inputs from outside, each read once
    QHash<int, int> slotAt;
    QVector<int> loopSlots;
    QVector<int> publishers;
    for (const int member : members) {
        const Node &node = topology.nodes.at(member);
        for (int output = 0; output < node.outputs; ++output) {
            slotAt.insert(node.firstSlot + output, static_cast<int>(loopSlots.size()));
            loopSlots.append(node.firstSlot + output);
            publishers.append(member);
        }
    }
    QHash<int, int> outsideAt;
    QVector<int> outside;
    for (const int member : members) {
        for (const Input &input : topology.nodes.at(member).inputs) {
            if ((input.slot >= 0) && !slotAt.contains(input.slot) && !outsideAt.contains(input.slot)) {
                outsideAt.insert(input.slot, static_cast<int>(outside.size()));
                outside.append(input.slot);
            }
        }
    }

    // The inputs from outside as this round reads them. A divergent one stands for one level per order, so each branch
    // takes one level of each for the whole settle, as it reads now and, where it was divergent at the round's start,
    // as it read then (§2.8); a pulsing one moves at will in every branch
    QVector<Reading> readings;
    QVector<int> divergent;
    int pulsing = 0;
    for (int position = 0; position < outside.size(); ++position) {
        readings.append(round.at(outside.at(position)));
        if (readings.last().pulse) {
            ++pulsing;
        } else if (readings.last().divergent || readings.last().wasDivergent) {
            divergent.append(position);
        }
    }
    struct Branch
    {
        LoopPoint start;
        QVector<LoopEvent> events;
        QVector<int> moving;
        QVector<Status> movingNow;
    };
    // The start of branch \a branch, or of none where \a branch is negative: the loop's published values, and its
    // inputs from outside as they were before the round. An event is one cause's changes of value; a pulsing input
    // moves at will; a change of the tag alone takes effect at once
    const auto branchOf = [&](const int branch) {
        QVector<Reading> values = readings;
        for (int index = 0; (branch >= 0) && (index < divergent.size()); ++index) {
            Reading &reading = values[divergent.at(index)];
            const Status level = levelStatus(((branch >> index) & 1) != 0);
            reading.now = reading.divergent ? level : reading.now;
            reading.before = reading.wasDivergent ? level : reading.before;
        }
        Branch result;
        QVector<int> eventCauses;
        for (const int slot : std::as_const(loopSlots)) {
            result.start.inside.append(round.at(slot).now);
            result.start.paths.append(Path::startingAt(round.at(slot).now));
        }
        for (int position = 0; position < values.size(); ++position) {
            const Reading &reading = values.at(position);
            if (reading.pulse) {
                result.start.outside.append(reading.before);
                result.moving.append(position);
                result.movingNow.append(reading.now);
            } else if (!sameValue(reading.before, reading.now)) {
                result.start.outside.append(reading.before);
                qsizetype event = eventCauses.indexOf(reading.cause);
                if (event < 0) {
                    event = result.events.size();
                    eventCauses.append(reading.cause);
                    result.events.append(LoopEvent{});
                }
                result.events[event].positions.append(position);
                result.events[event].values.append(reading.now);
            } else {
                result.start.outside.append(reading.now);
            }
        }
        return result;
    };
    // Every branch's orders, each event A then B (\a thenB) or A alone, within one work limit. Each branch takes an
    // evaluation per member at the least, so branches the limit could never cover go to the next tier at once
    const auto followBranches = [&](LoopIteration &iteration, const bool thenB) -> std::optional<QVector<LoopPoint>> {
        if ((divergent.size() > 30) || ((qint64{members.size()} << divergent.size()) > iteration.limit())) {
            return std::nullopt;
        }
        QVector<LoopPoint> ends;
        for (int branch = 0; branch < subsets(static_cast<int>(divergent.size())); ++branch) {
            const Branch from = branchOf(branch);
            LoopPoint settled = from.start;
            if (!iteration.settle(settled)) {
                return std::nullopt;
            }
            const auto reached =
                followOrders(iteration, settled, from.events, from.moving, from.movingNow, thenB, kOrderedEvents);
            if (!reached) {
                return std::nullopt;
            }
            for (const LoopPoint &point : *reached) {
                addPoint(ends, point);
            }
        }
        return ends;
    };

    // Every order, A then B after each event, within the work limit; past it, the orders with A alone between events,
    // within a limit of their own; past that, or past the inputs that may move at will, the fallback (§2.7)
    std::optional<QVector<LoopPoint>> finals;
    QVector<bool> madeUnknown(loopSlots.size(), false);
    if (pulsing <= kMovingInputs) {
        LoopIteration iteration(topology, members, slotAt, outsideAt, kLoopWorkLimit);
        finals = followBranches(iteration, true);
        m_counters.unconvergedPasses += iteration.unconverged();
        if (!finals) {
            ++m_counters.pastWorkLimit;
            LoopIteration alone(topology, members, slotAt, outsideAt, kLoopWorkLimit);
            finals = followBranches(alone, false);
            m_counters.unconvergedPasses += alone.unconverged();
        }
    }
    if (!finals) {
        // Every changed input, and every input that may move at will, reads Unknown in A, then B takes their values;
        // what A makes Unknown pulses
        ++m_counters.fallbackSettles;
        const Branch from = branchOf(-1);
        LoopIteration fallback(topology, members, slotAt, outsideAt, std::numeric_limits<int>::max());
        LoopPoint point = from.start;
        fallback.settle(point);
        const QVector<Status> settled = point.inside;
        LoopEvent all{from.moving, from.movingNow};
        for (const LoopEvent &event : from.events) {
            all.positions.append(event.positions);
            all.values.append(event.values);
        }
        for (const int position : std::as_const(all.positions)) {
            point.outside[position] = Status::Unknown;
        }
        fallback.settle(point);
        for (int position = 0; position < loopSlots.size(); ++position) {
            madeUnknown[position] = isLevel(settled.at(position)) && !isLevel(point.inside.at(position));
        }
        for (int index = 0; index < all.positions.size(); ++index) {
            point.outside[all.positions.at(index)] = all.values.at(index);
        }
        fallback.settle(point);
        m_counters.unconvergedPasses += fallback.unconverged();
        finals = QVector<LoopPoint>{point};
    }

    // What every order and branch agrees on, Unknown where they disagree, published after the round by each slot's
    // member. A slot publishes as a pulse where some way moved it twice, or moved it while the merge keeps its
    // published Unknown, or where it stays Unknown while its divergent mark turns; every new Unknown is divergent, as
    // is one from orders or branches that disagree (§2.7, §2.8)
    // An Unknown descends from a divergent one where it is divergent, where an input from outside that reads such an
    // Unknown changed it, or where it keeps one it had (§2.10)
    const bool coveredFromOutside = std::any_of(readings.cbegin(), readings.cend(), [](const Reading &reading) {
        return !isLevel(reading.now) && (reading.divergent || reading.covering);
    });
    for (int position = 0; position < loopSlots.size(); ++position) {
        const Reading &own = round.at(loopSlots.at(position));
        QVector<Status> values;
        int moves = 0;
        for (const LoopPoint &point : std::as_const(*finals)) {
            values.append(point.inside.at(position));
            moves = std::max(moves, point.paths.at(position).moves());
        }
        const Status value = agreed(values);
        const bool markNow = !isLevel(value) && (isLevel(own.now) || own.divergent || disagree(values));
        const bool staysUnknown = !isLevel(own.now) && !isLevel(value);
        const bool pulse = (moves >= 2) || (staysUnknown && (moves >= 1))
            || (staysUnknown && (own.divergent != markNow)) || madeUnknown.at(position);
        const bool covering = !isLevel(value) && (markNow || coveredFromOutside || (staysUnknown && own.covering));
        if ((value != own.now) || pulse || (own.divergent != markNow)) {
            published.append({loopSlots.at(position), value, pulse, publishers.at(position), markNow, covering});
        }
    }
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::sampleFresh()
{
    // A fresh memory node samples once a round publishes nothing, its last control levels taken from its inputs, so
    // nothing fabricates an edge: its preset, clear and an enabled latch apply (§2.6)
    QVector<Publication> published;
    for (const int index : m_topology->memory) {
        MemoryState &state = m_memory[index];
        if (!state.fresh) {
            continue;
        }
        const Node &node = m_topology->nodes.at(index);
        QVector<Status> inputs;
        for (const Input &input : node.inputs) {
            inputs.append((input.slot >= 0) ? m_values.at(input.slot) : input.constant);
        }
        state.fresh = false;
        state.last = inputs;
        state.stored = referenceMemoryStep(node.type, inputs, inputs, state.stored);
        // What it stores against what its slots show: a node fresh at a rebuild may show other outputs (§2.14)
        const QVector<Status> stored{state.stored.q, state.stored.notQ};
        const QVector<Status> shown{m_values.at(node.firstSlot), m_values.at(node.firstSlot + 1)};
        if (node.delay > 0) {
            schedule(index, stored, {false, false}, shown);
            continue;
        }
        for (int output = 0; output < 2; ++output) {
            if (stored.at(output) != shown.at(output)) {
                published.append({node.firstSlot + output, stored.at(output), false, index});
            }
        }
    }
    return published;
}
