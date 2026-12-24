// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief libFuzzer harness targeting the undo/redo command system (Commands.cpp).
 *
 * Every command is created and pushed by a UI handler that no other harness drives. This harness loads a circuit,
 * pushes a random sequence of commands onto its scene's undo stack, as the editor does, undoing and redoing between
 * them, then winds the stack fully back and forward again:
 *
 *   - AddItemsCommand          — add an element of a type, a file-backed IC, or an embedded IC (createEmbeddedIC)
 *   - DeleteItemsCommand       — remove an element
 *   - RotateCommand, FlipCommand
 *   - MoveCommand              — move elements, as a drag does
 *   - MorphCommand             — change elements' type in place
 *   - ChangePortSizeCommand    — resize the input or output port count
 *   - UpdateCommand            — an element's state as captured before an edit
 *   - SetPropertyCommand       — set a property of one element or all, as the element editor does, in or out of an
 *                                edit session (merging)
 *   - ToggleTruthTableOutputCommand (on a truth table added first when the circuit holds none), SplitCommand
 *   - RegisterBlobCommand, RemoveBlobCommand, RenameBlobCommand
 *   - UpdateBlobCommand        — through ICRegistry: a file-backed IC embedded, an embedded one extracted to a file
 *
 * Wound fully back, the circuit must be the one loaded, and wound forward again the one the commands left: the same
 * elements, wires and blobs, or the harness traps.
 *
 * A whole .panda input is the circuit, loaded beside the repository's circuits (Tests/Fuzz/FuzzCircuitDir.h) so its
 * file-backed ICs resolve, and its bytes, read again, choose the commands. Any other input chooses the commands
 * applied to a small wired circuit built at start-up.
 */

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fuzzer/FuzzedDataProvider.h>
#include <iterator>
#include <memory>
#include <optional>

#include <QApplication>
#include <QByteArray>
#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileInfo>
#include <QIODevice>
#include <QKeySequence>
#include <QList>
#include <QMap>
#include <QPointF>
#include <QScopeGuard>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QUndoStack>
#include <QVariant>
#include <QVersionNumber>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Enums.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/GraphicElements/TruthTable.h"
#include "App/Element/IC.h"
#include "App/IO/Serialization.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "Tests/Fuzz/CircuitSize.h"
#include "Tests/Fuzz/FuzzCircuitDir.h"
#include "Tests/Fuzz/FuzzSeed.h"
#include "Tests/Fuzz/PandaMutator.h"

namespace {

QApplication *g_app  = nullptr;
int  g_argc = 0;
char **g_argv = nullptr;

// The commands reload whole elements many times over; a circuit loading more elements than this, nested ICs'
// included, is only loaded, so a round's time goes to mutations
constexpr qsizetype kMaxCircuitElements = 250;

// Valid IC blob (InputSwitch + Led) for RegisterBlobCommand and embedded ICs.
QByteArray g_icBlob;

// Pre-built workspace bytes: And gate + two InputSwitches + Led, one wire.
QByteArray g_validPanda;

// The repository's circuits, which a loaded circuit's file-backed ICs name and an added file-backed IC is built from
// Held until exit, which removes it
std::unique_ptr<QTemporaryDir> g_dir;
QStringList g_icFiles;

// Element types that are safe to morph to (stable port count, no IC dependency)
constexpr ElementType kMorphTargets[] = {
    ElementType::And, ElementType::Or, ElementType::Not,
    ElementType::Nand, ElementType::Nor, ElementType::Xor,
};

// Element types added by AddItemsCommand, every property SetPropertyCommand sets among them
constexpr ElementType kAddTypes[] = {
    ElementType::And,
    ElementType::Or,
    ElementType::InputSwitch,
    ElementType::InputRotary,
    ElementType::Led,
    ElementType::Not,
    ElementType::Clock,
    ElementType::Node,
    ElementType::DFlipFlop,
    ElementType::TruthTable,
    ElementType::Buzzer,
    ElementType::AudioBox,
};

constexpr ElementProperty kProperties[] = {
    ElementProperty::label(),
    ElementProperty::parameter(ParamId::Colour),
    ElementProperty::parameter(ParamId::Frequency),
    ElementProperty::parameter(ParamId::Delay),
    ElementProperty::parameter(ParamId::Volume),
    ElementProperty::trigger(),
    ElementProperty::parameter(ParamId::Wireless),
    ElementProperty::parameter(ParamId::Locked),
};

// A value of \a property, as the element editor sets one, or one out of its range
ParamValue propertyValue(const ElementProperty property, FuzzedDataProvider &fdp)
{
    const int pick = fdp.ConsumeIntegralInRange<int>(0, 3);
    if (property == ElementProperty::label()) {
        return QStringList{"", "a", "clk", QString(300, 'x')}.at(pick);
    }
    if (property == ElementProperty::trigger()) {
        return QKeySequence(QStringList{"", "A", "Space", "Ctrl+Shift+F12"}.at(pick));
    }
    switch (property.id) {
    case ParamId::Colour:    return QStringList{"Red", "Green", "White", "Plaid"}.at(pick);
    case ParamId::Frequency: return QList<double>{0.5, 1.0, 50.0, -1.0}.at(pick);
    case ParamId::Delay:     return QList<double>{0.0, 0.25, 0.5, -1.0}.at(pick);
    case ParamId::Volume:    return QList<double>{0.0, 0.5, 1.0, 4.0}.at(pick);
    case ParamId::Wireless:  return QList<int>{0, 1, 2, 7}.at(pick);
    case ParamId::Locked:    return pick % 2 == 0;
    default:                 return {};
    }
}

// The edits that set each of \a targets' value, as the element editor's value field does: a rotary's selected output,
// a latching input's level, from one of the field's values or one out of its range
QList<PropertyEdit> valueEdits(const QList<Element *> &targets, FuzzedDataProvider &fdp)
{
    const int value = QList<int>{0, 1, 3, -1}.at(fdp.ConsumeIntegralInRange<int>(0, 3));
    QList<PropertyEdit> edits;
    for (auto *element : targets) {
        if (const std::optional<ElementProperty> property = SetPropertyCommand::valueProperty(*element)) {
            edits.append({element, *property,
                          (property->id == ParamId::Position) ? ParamValue(value) : ParamValue(value != 0)});
        }
    }
    return edits;
}

// One item of \a list, which is not empty
template<typename T>
T pickFrom(const QList<T> &list, FuzzedDataProvider &fdp)
{
    return list.at(fdp.ConsumeIntegralInRange<int>(0, static_cast<int>(list.size()) - 1));
}

QList<IC *> icsOf(const QList<Element *> &elements, const bool embedded)
{
    QList<IC *> ics;
    for (auto *elm : elements) {
        if (auto *ic = qobject_cast<IC *>(elm); ic && (ic->isEmbedded() == embedded)) {
            ics.append(ic);
        }
    }
    return ics;
}

// What a save writes of the circuit, whatever the order the scene holds it in
struct CircuitState {
    QMap<int, QByteArray> elements; // By id
    QMap<QByteArray, int> wires;    // The bytes naming a wire's two ports, and how many wires have them
    QMap<QString, QByteArray> blobs;

    bool operator==(const CircuitState &other) const = default;
};

CircuitState stateOf(Scene *scene)
{
    CircuitState state;
    for (auto *item : scene->items()) {
        const auto *element = qgraphicsitem_cast<Element *>(item);
        const bool isWire = qgraphicsitem_cast<Connection *>(item) != nullptr;
        if (!element && !isWire) {
            continue;
        }
        QByteArray bytes;
        QDataStream stream(&bytes, QIODevice::WriteOnly);
        stream.setVersion(QDataStream::Qt_5_12);
        Serialization::serialize({item}, stream, {.purpose = SerializationPurpose::PortableFile});
        if (element) {
            state.elements.insert(element->id(), bytes);
        } else {
            ++state.wires[bytes];
        }
    }
    state.blobs = scene->icRegistry()->blobMap();
    return state;
}

// Undoes, or redoes, every step left; false when a step throws or does not move the stack
bool windTo(QUndoStack *stack, const bool forward)
{
    while (forward ? stack->canRedo() : stack->canUndo()) {
        const int index = stack->index();
        try {
            forward ? stack->redo() : stack->undo();
        } catch (...) {
            return false;
        }
        if (stack->index() == index) {
            return false;
        }
    }
    return true;
}

// Pushes the commands \a fdp picks. Returns false when one threw, which can leave an edit that no step holds.
bool applyRandomCommands(WorkSpace &workspace, FuzzedDataProvider &fdp, const QString &outDir)
{
    Scene *scene = workspace.scene();
    QUndoStack *stack = scene->undoStack();
    ICRegistry *registry = scene->icRegistry();
    bool noneThrew = true;

    const int numOps = fdp.ConsumeIntegralInRange<int>(1, 8);
    for (int op = 0; op < numOps; ++op) {
        const auto elems = scene->elements();
        const auto pickElement = [&]() { return pickFrom(elems, fdp); };
        const auto pickOneOrAll = [&]() { return fdp.ConsumeBool() ? elems : QList<Element *>{pickElement()}; };

        const int action = fdp.ConsumeIntegralInRange<int>(0, 16);

        try {
            switch (action) {
            case 0: { // AddItemsCommand
                auto *elm = ElementFactory::buildElement(kAddTypes[fdp.ConsumeIntegralInRange<size_t>(
                    0, std::size(kAddTypes) - 1)]);
                const int x = fdp.ConsumeIntegralInRange<int>(-20, 20);
                const int y = fdp.ConsumeIntegralInRange<int>(-20, 20);
                elm->setPos(x * 8.0, y * 8.0);
                try {
                    scene->receiveCommand(new AddItemsCommand({elm}, scene));
                } catch (...) {
                    delete elm;
                    throw;
                }
                break;
            }
            case 1: { // DeleteItemsCommand
                if (elems.isEmpty()) break;
                scene->receiveCommand(new DeleteItemsCommand({static_cast<QGraphicsItem *>(pickElement())}, scene));
                break;
            }
            case 2: { // RotateCommand
                if (elems.isEmpty()) break;
                scene->receiveCommand(new RotateCommand(elems, fdp.ConsumeBool() ? 90 : -90, scene));
                break;
            }
            case 3: { // MoveCommand: the elements moved, then the command given where they were, as a drag ends
                if (elems.isEmpty()) break;
                const QList<Element *> moved = pickOneOrAll();
                QList<QPointF> oldPositions;
                const int dx = fdp.ConsumeIntegralInRange<int>(-8, 8);
                const int dy = fdp.ConsumeIntegralInRange<int>(-8, 8);
                for (auto *e : moved) {
                    oldPositions << e->pos();
                    e->setPos(e->pos() + QPointF(dx * 8.0, dy * 8.0));
                }
                scene->receiveCommand(new MoveCommand(moved, oldPositions, scene));
                break;
            }
            case 4: { // FlipCommand (axis 0 = horizontal, 1 = vertical)
                if (elems.isEmpty()) break;
                scene->receiveCommand(new FlipCommand(elems, fdp.ConsumeBool() ? 1 : 0, scene));
                break;
            }
            case 5: { // MorphCommand
                if (elems.isEmpty()) break;
                const auto newType = kMorphTargets[fdp.ConsumeIntegralInRange<size_t>(0, std::size(kMorphTargets) - 1)];
                scene->receiveCommand(new MorphCommand({pickElement()}, newType, scene));
                break;
            }
            case 6: { // ChangePortSizeCommand
                if (elems.isEmpty()) break;
                auto *elm = pickElement();
                const int newSize = fdp.ConsumeIntegralInRange<int>(1, 8);
                scene->receiveCommand(new ChangePortSizeCommand({elm}, newSize, scene, fdp.ConsumeBool()));
                break;
            }
            case 7: { // RegisterBlobCommand
                const QString blobName = registry->uniqueBlobName("fuzz_blob");
                scene->receiveCommand(new RegisterBlobCommand(blobName, registry->selfContainedBlob(blobName, g_icBlob), scene));
                break;
            }
            case 8: { // RemoveBlobCommand, as the palette removes an embedded IC: with every IC using it, in one macro
                const auto names = registry->blobMap().keys();
                if (names.isEmpty()) break;
                workspace.removeEmbeddedIC(pickFrom(names, fdp));
                break;
            }
            case 9: { // UpdateCommand: the elements' state captured before an edit, then the edit
                if (elems.isEmpty()) break;
                const QByteArray oldData = ICRegistry::captureSnapshot(elems);
                elems.first()->setLabel(QString("edited_%1").arg(op));
                scene->receiveCommand(new UpdateCommand(elems, oldData, scene));
                break;
            }
            case 10: { // ToggleTruthTableOutputCommand, on a truth table added first when the circuit holds none
                TruthTable *tt = nullptr;
                for (auto *e : elems) {
                    if (e->elementType() == ElementType::TruthTable) {
                        tt = static_cast<TruthTable *>(e);
                        break;
                    }
                }
                if (!tt) {
                    tt = static_cast<TruthTable *>(ElementFactory::buildElement(ElementType::TruthTable));
                    try {
                        scene->receiveCommand(new AddItemsCommand({tt}, scene));
                    } catch (...) {
                        delete tt;
                        throw;
                    }
                }
                // Inside the key, as both callers bound it; one outside is a broken invariant, an assertion
                const int pos = fdp.ConsumeIntegralInRange<int>(0, static_cast<int>(tt->key().size()) - 1);
                scene->receiveCommand(new ToggleTruthTableOutputCommand(tt, pos, scene));
                break;
            }
            case 11: { // SplitCommand: re-resolved every time, since a command can free the previous wire
                Connection *conn = nullptr;
                for (auto *item : scene->items()) {
                    if (auto *c = qgraphicsitem_cast<Connection *>(item)) {
                        conn = c;
                        break;
                    }
                }
                if (!conn) break;
                const double x = fdp.ConsumeFloatingPointInRange<double>(-200.0, 200.0);
                const double y = fdp.ConsumeFloatingPointInRange<double>(-200.0, 200.0);
                scene->receiveCommand(new SplitCommand(conn, QPointF(x, y), scene));
                break;
            }
            case 12: { // SetPropertyCommand: one element or every one, in an edit session or not
                if (elems.isEmpty()) break;
                // A property of kProperties, or past them an input's value
                const auto which = fdp.ConsumeIntegralInRange<size_t>(0, std::size(kProperties));
                const QList<Element *> targets = pickOneOrAll();
                const int session = fdp.ConsumeBool() ? 1 : -1;
                // One to three edits in a row, as a field typed into or a slider dragged: in a session they merge
                const int edits = fdp.ConsumeIntegralInRange<int>(1, 3);
                for (int edit = 0; edit < edits; ++edit) {
                    auto *command = (which == std::size(kProperties))
                        ? SetPropertyCommand::apply(valueEdits(targets, fdp), scene, session).command
                        : SetPropertyCommand::apply(targets, kProperties[which], propertyValue(kProperties[which], fdp),
                                                    scene, session).command;
                    if (command) {
                        scene->receiveCommand(command);
                    }
                }
                break;
            }
            case 13: { // RenameBlobCommand, as the element editor renames an embedded IC's blob
                const auto names = registry->blobMap().keys();
                if (names.isEmpty()) break;
                const QString oldName = pickFrom(names, fdp);
                const QString newName = registry->uniqueBlobName(fdp.ConsumeBool() ? QString("renamed") : oldName);
                scene->receiveCommand(new RenameBlobCommand(oldName, newName, scene));
                break;
            }
            case 14: { // An IC added: file-backed, from one of the repository's circuits, or embedded
                if (fdp.ConsumeBool() && !g_icFiles.isEmpty()) {
                    auto *ic = new IC();
                    try {
                        ic->loadFile(pickFrom(g_icFiles, fdp), g_dir->path());
                        scene->receiveCommand(new AddItemsCommand({ic}, scene));
                    } catch (...) {
                        delete ic;
                        throw;
                    }
                } else {
                    registry->createEmbeddedIC(registry->uniqueBlobName("embedded"), g_icBlob, g_dir->path());
                }
                break;
            }
            case 15: { // UpdateBlobCommand: a file-backed IC's file embedded in every IC using it
                const auto ics = icsOf(elems, false);
                if (ics.isEmpty()) break;
                const QString file = pickFrom(ics, fdp)->file();
                QFile source(QDir(scene->contextDir()).absoluteFilePath(file));
                if (!source.open(QIODevice::ReadOnly)) break;
                registry->embedICsByFile(file, source.readAll(), registry->uniqueBlobName(QFileInfo(file).baseName()));
                break;
            }
            case 16: { // UpdateBlobCommand: an embedded IC's blob extracted to a file, its ICs then using the file
                const auto ics = icsOf(elems, true);
                if (ics.isEmpty()) break;
                const QString blobName = pickFrom(ics, fdp)->blobName();
                registry->extractToFile(blobName, QDir(outDir).filePath(QString("%1_%2.panda").arg(blobName).arg(op)));
                break;
            }
            default:
                break;
            }
        } catch (...) {
            noneThrew = false;
        }

        // Randomly undo/redo after each push
        if (fdp.ConsumeBool() && stack->canUndo()) {
            try { stack->undo(); } catch (...) { noneThrew = false; }
        }
        if (fdp.ConsumeBool() && stack->canRedo()) {
            try { stack->redo(); } catch (...) { noneThrew = false; }
        }
    }
    return noneThrew;
}

} // namespace

// A whole .panda input is the circuit: the shared structure-aware mutator works on a current-format file's
// decompressed body (Tests/Fuzz/PandaMutator.h)
extern "C" size_t LLVMFuzzerCustomMutator(uint8_t *Data, size_t Size, size_t MaxSize, unsigned int Seed)
{
    return PandaMutator::mutate(Data, Size, MaxSize, Seed);
}

extern "C" int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_IM_MODULES", "none");

    Comment::setVerbosity(-1);
    Application::interactiveMode = false;
    Application::renderingEnabled = false;
    Application::migrationEnabled = false;

    g_argc = *argc;
    g_argv = *argv;
    g_app  = new QApplication(g_argc, g_argv);
    installPresenters();

    g_dir = std::make_unique<QTemporaryDir>();
    FuzzCircuitDir::fill(g_dir->path(), "fuzz_undo");
    // The integration tests' components are sub-circuits, the ones a project uses as file-backed ICs. The lower
    // levels: a level 9 processor loads thousands of elements, seconds under ASan at every undo that reloads it.
    const QString icDir = QCoreApplication::applicationDirPath() + "/../Tests/Integration/IC/Components";
    for (const QString &name : QDir(icDir).entryList({"level[1-4]_*.panda"}, QDir::Files)) {
        g_icFiles.append(QDir(g_dir->path()).filePath(name));
    }
    if (g_icFiles.isEmpty()) {
        std::fprintf(stderr, "fuzz_undo: no level 1 to 4 circuit in %s\n", qPrintable(icDir));
        std::abort();
    }

    // Build a valid IC blob for RegisterBlobCommand tests.
    {
        auto *sw  = ElementFactory::buildElement(ElementType::InputSwitch);
        auto *led = ElementFactory::buildElement(ElementType::Led);
        sw->setId(1);
        led->setId(2);
        QList<QGraphicsItem *> items;
        items.append(sw);
        items.append(led);

        QMap<QString, QVariant> meta;
        meta.insert("dolphinFileName", QVariant(QString()));
        g_icBlob = FuzzSeed::pandaFile(meta, items);
        qDeleteAll(items);
        FuzzSeed::requireAccepted(g_icBlob, "fuzz_undo");
    }

    // Build g_validPanda: a wired circuit with And gate + two InputSwitches + Led.
    // Includes a real connection (sw1 output → And input0) so SplitCommand can
    // split it without requiring a per-run scene::addItem call.
    // The connection is serialized alongside elements so it's in the scene on load.
    {
        auto *andG = ElementFactory::buildElement(ElementType::And);
        auto *sw1  = ElementFactory::buildElement(ElementType::InputSwitch);
        auto *sw2  = ElementFactory::buildElement(ElementType::InputSwitch);
        auto *led  = ElementFactory::buildElement(ElementType::Led);
        andG->setId(1);  sw1->setId(2);  sw2->setId(3);  led->setId(4);

        QList<QGraphicsItem *> items;
        items.append(andG);  items.append(sw1);
        items.append(sw2);   items.append(led);

        QMap<QString, QVariant> meta;
        meta.insert("dolphinFileName", QVariant(QString()));
        g_validPanda = FuzzSeed::pandaFile(meta, [&items](QDataStream &s) {
            Serialization::serialize(items, s, {.purpose = SerializationPurpose::PortableFile});

            // Append one Connection (sw1 output → And input0) as raw wire bytes.
            // Writing it after serialize() ensures the element port serialIds are already
            // in the stream (portMap is populated by elements before connections are wired).
            //
            // Port serialId formula (from Element::save):
            //   serialId = (element_id << 16) | portIndex
            // sw1 (id=2) output0: (2<<16)|0 = 131072
            // andG (id=1) input0:  (1<<16)|0 = 65536
            constexpr quint64 sw1Out0 = (quint64(2) << 16) | 0;  // sw1 output port 0
            constexpr quint64 andIn0  = (quint64(1) << 16) | 0;  // andG input port 0
            s << static_cast<int>(QGraphicsItem::UserType + 2);   // Connection::Type
            QMap<QString, QVariant> connMap;
            connMap.insert("startPortId", QVariant::fromValue(sw1Out0));
            connMap.insert("endPortId",   QVariant::fromValue(andIn0));
            s << connMap;
        });
        qDeleteAll(items);
        FuzzSeed::requireAccepted(g_validPanda, "fuzz_undo");
    }

    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    // Drain Qt's deferred-delete queue on every exit path.  An audio
    // element's voice (AudioService) queues DeferredDelete events for the audio
    // backend's internal QObject helpers when destroyed; without spinning the event
    // loop, those helpers stay alive and hold PipeWire stream FDs open
    // across iterations, exhausting the audio subsystem after ~1000 inputs.
    auto drainQtEvents = qScopeGuard([] {
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        QCoreApplication::processEvents();
    });

    if (size < 2) return 0;

    // A .panda input is the circuit, its own bytes choosing the commands; any other input chooses the commands
    // applied to the pre-built circuit
    const bool isPanda = PandaMutator::isPandaFile(data, size);
    const QByteArray circuit = isPanda ? QByteArray::fromRawData(reinterpret_cast<const char *>(data),
                                                                 static_cast<qsizetype>(size))
                                       : g_validPanda;

    WorkSpace ws;
    // The application's event loop polishes each item the scene is given; without it every item stays queued, and Qt
    // removes each from that queue by a search as the workspace goes, quadratic in the circuit. Run before ws ends.
    const auto polishBeforeTeardown = qScopeGuard([] { QCoreApplication::processEvents(); });
    {
        QDataStream stream(circuit);
        try {
            const QVersionNumber version = Serialization::readPandaHeader(stream);
            ws.load(stream, version, g_dir->path());
        } catch (...) {
            return 0;
        }
    }
    if (CircuitSize::loadedElementCount(ws.scene()->elements()) > kMaxCircuitElements) {
        return 0;
    }

    QTemporaryDir outDir;
    if (!outDir.isValid()) return 0;
    FuzzedDataProvider fdp(data, size);
    QUndoStack *stack = ws.scene()->undoStack();
    const CircuitState loaded = stateOf(ws.scene());
    const bool noneThrew = applyRandomCommands(ws, fdp, outDir.path());

    // The last commands can be left undone: redone first, so the state compared is the one the whole stack gives
    const bool redone = windTo(stack, true);
    const CircuitState edited = stateOf(ws.scene());
    const bool unwound = windTo(stack, false);
    const bool comparable = noneThrew && redone && unwound;
    if (comparable && !(stateOf(ws.scene()) == loaded)) {
        __builtin_trap(); // undoing every command did not give back the circuit loaded
    }
    if (windTo(stack, true) && comparable && !(stateOf(ws.scene()) == edited)) {
        __builtin_trap(); // redoing every command did not give back the circuit they left
    }

    return 0;
}
