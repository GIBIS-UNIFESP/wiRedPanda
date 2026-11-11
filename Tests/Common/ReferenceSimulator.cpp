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
};

/// The circuit's reading, shared by every copy of a simulator and never changed.
struct Topology
{
    std::shared_ptr<const ReferenceNetlist> netlist; ///< Keeps the IC insides the nodes point at alive.
    QVector<Node> nodes;
    int slotCount = 0;
    QVector<int> order;                ///< The combinational nodes outside the loops, in topological order.
    QVector<QVector<int>> loops;       ///< The members of each zero-delay loop.
    QVector<int> memory;               ///< The memory nodes.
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

/// The level output \a port of the source \a element powers on at (§2.4): a switch's, a button's or a rotary's own,
/// a constant's, and a clock's at time 0 by its phase (§2.11).
Status powerOnLevel(const Element &element, const int port)
{
    switch (element.elementType()) {
    case ElementType::InputVcc:
        return Status::Active;
    case ElementType::InputGnd:
        return Status::Inactive;
    case ElementType::Clock: {
        // HIGH at time t when (t - d * P) mod P < P / 2, so at time 0 when (-d) mod 1 < 1 / 2
        const double delay = element.param<double>(ParamId::Delay);
        const double phase = -delay - std::floor(-delay);
        return levelStatus(phase < 0.5);
    }
    default:
        return levelStatus(element.isOn(port));
    }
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
        if (visited.at(root) || !isCombinational(nodes.at(root))) {
            continue;
        }
        QVector<std::pair<int, int>> stack{{root, 0}};
        visited[root] = true;
        while (!stack.isEmpty()) {
            auto &[node, next] = stack.last();
            if (next < readers.at(node).size()) {
                const int reader = readers.at(node).at(next++);
                if (!visited.at(reader) && isCombinational(nodes.at(reader))) {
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
                if ((component.at(driver) < 0) && isCombinational(nodes.at(driver))) {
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

std::shared_ptr<const Topology> readCircuit(const Scene *scene)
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
    QVector<int> slotNode(topology->slotCount, -1);
    for (int index = 0; index < topology->nodes.size(); ++index) {
        Node &node = topology->nodes[index];
        node.inputs = inputsOf(node.element);
        for (int output = 0; output < node.outputs; ++output) {
            slotNode[node.firstSlot + output] = index;
        }
        if (node.kind == Kind::Memory) {
            topology->memory.append(index);
        }
    }
    for (const Element *element : netlist.elements()) {
        if (netlist.isTopLevel(element) && !topology->nodeOf.contains(element) && (element->inputSize() > 0)) {
            topology->shown.insert(element, inputsOf(element));
        }
    }

    // The zero-delay loops, and the other combinational nodes in topological order, ties to the lower index
    QVector<QVector<int>> readers(topology->nodes.size());
    for (int index = 0; index < topology->nodes.size(); ++index) {
        for (const Input &input : topology->nodes.at(index).inputs) {
            if (input.slot >= 0) {
                const int driver = slotNode.at(input.slot);
                if (!readers.at(driver).contains(index)) {
                    readers[driver].append(index);
                }
            }
        }
    }
    topology->loops = zeroDelayLoops(topology->nodes, readers);
    for (int loop = 0; loop < topology->loops.size(); ++loop) {
        for (const int member : topology->loops.at(loop)) {
            topology->nodes[member].loop = loop;
        }
    }
    const auto ordered = [&topology](const int index) {
        const Node &node = topology->nodes.at(index);
        return isCombinational(node) && (node.loop < 0);
    };
    QVector<int> waiting(topology->nodes.size(), 0);
    for (int index = 0; index < topology->nodes.size(); ++index) {
        for (const int reader : readers.at(index)) {
            if (ordered(index) && ordered(reader)) {
                ++waiting[reader];
            }
        }
    }
    QVector<bool> placed(topology->nodes.size(), false);
    for (bool progress = true; progress;) {
        progress = false;
        for (int index = 0; index < topology->nodes.size(); ++index) {
            if (!ordered(index) || placed.at(index) || (waiting.at(index) > 0)) {
                continue;
            }
            placed[index] = true;
            topology->order.append(index);
            for (const int reader : readers.at(index)) {
                if (ordered(reader)) {
                    --waiting[reader];
                }
            }
            progress = true;
            break;
        }
    }
    return topology;
}

/// Every subset of \a count items, as bit masks.
int subsets(const int count)
{
    return 1 << count;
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
    : m_topology(readCircuit(scene))
{
    const Topology &topology = *m_topology;
    m_counters.unsupported = topology.unsupported;

    // Power-on (§2.4): sources at their levels, memory at Q low and ~Q high, and every combinational output Unknown
    m_values.fill(Status::Unknown, topology.slotCount);
    m_divergent.fill(false, topology.slotCount);
    m_memory.resize(topology.nodes.size());
    for (const Node &node : topology.nodes) {
        if (node.kind == Kind::Source) {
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
    const int index = m_topology->nodeOf.value(source, -1);
    if ((index < 0) || (m_topology->nodes.at(index).kind != Kind::Source)) {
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
        m_changes.erase(std::remove_if(m_changes.begin(), m_changes.end(),
                                       [slot](const Publication &change) { return change.slot == slot; }),
                        m_changes.end());
        if (m_values.at(slot) != levelStatus(high)) {
            m_changes.append({slot, levelStatus(high), false, index});
        }
    }
}

void ReferenceSimulator::runInstant()
{
    QVector<Publication> changes;
    std::swap(changes, m_inFlight);
    changes.append(m_changes);
    m_changes.clear();
    if (!changes.isEmpty()) {
        runRounds(changes, false);
    }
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
        RoundState state{m_values, m_divergent, m_memory, due};
        std::sort(state.pending.begin(), state.pending.end(),
                  [](const Publication &a, const Publication &b) { return a.slot < b.slot; });
        StateHash hash;
        for (const Status value : std::as_const(state.values)) {
            hash.add(static_cast<int>(value));
        }
        for (const bool mark : std::as_const(state.divergent)) {
            hash.add(mark ? 1 : 0);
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

        pending = runRound(pending);
        ++m_counters.rounds;
        visitAll = false;
    }
    // A divergent Unknown stands for one value per order until the instant ends; from then on it is a value (§2.8)
    m_divergent.fill(false);
}

QVector<ReferenceSimulator::Publication> ReferenceSimulator::runRound(const QVector<Publication> &applied)
{
    const Topology &topology = *m_topology;
    QVector<Reading> round(topology.slotCount);
    for (int slot = 0; slot < topology.slotCount; ++slot) {
        const bool divergent = m_divergent.at(slot);
        round[slot] = {m_values.at(slot), m_values.at(slot), -1, false, divergent, divergent};
    }
    for (const Publication &publication : applied) {
        Reading &reading = round[publication.slot];
        reading.now = publication.value;
        reading.cause = publication.cause;
        reading.pulse = publication.pulse;
        reading.divergent = publication.divergent;
    }

    for (const int index : topology.order) {
        evaluateCombinational(index, round);
    }
    QVector<Publication> published;
    for (const int index : topology.memory) {
        sampleMemory(index, round, published);
    }
    for (int loop = 0; loop < topology.loops.size(); ++loop) {
        settleLoop(loop, round, published);
    }

    for (int slot = 0; slot < topology.slotCount; ++slot) {
        m_values[slot] = round.at(slot).now;
        m_divergent[slot] = round.at(slot).divergent;
    }
    return published;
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

    for (int output = 0; output < node.outputs; ++output) {
        Reading &result = round[node.firstSlot + output];
        const Status old = result.before;
        const Status next = at.at(all).at(output);
        const bool markNow = !isLevel(next) && marked.at(output);
        const bool markTurns = !isLevel(old) && !isLevel(next) && (result.wasDivergent != markNow);
        result.divergent = markNow;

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
    QVector<int> divergent;
    for (int input = 0; input < inputCount; ++input) {
        inputs.append(readingOf(input, index, round));
        const int slot = node.inputs.at(input).slot;
        if (!inputs.last().pulse && (inputs.last().divergent || inputs.last().wasDivergent)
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
    for (int output = 0; output < 2; ++output) {
        const int slot = node.firstSlot + output;
        const bool markBefore = round.at(slot).divergent;
        const bool markNow = !isLevel(next.at(output)) && (split.at(output) || markBefore);
        const bool staysUnknown = !isLevel(previous.at(output)) && !isLevel(next.at(output));
        const bool pulse = (moves.at(output) >= 2) || (staysUnknown && (moves.at(output) >= 1))
            || (staysUnknown && (markBefore != markNow));
        if ((next.at(output) != previous.at(output)) || pulse || (markBefore != markNow)) {
            published.append({slot, next.at(output), pulse, index, markNow});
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
        if ((value != own.now) || pulse || (own.divergent != markNow)) {
            published.append({loopSlots.at(position), value, pulse, publishers.at(position), markNow});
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
        const ReferenceMemory before = state.stored;
        state.stored = referenceMemoryStep(node.type, inputs, inputs, before);
        if (state.stored.q != before.q) {
            published.append({node.firstSlot, state.stored.q, false, index});
        }
        if (state.stored.notQ != before.notQ) {
            published.append({node.firstSlot + 1, state.stored.notQ, false, index});
        }
    }
    return published;
}
