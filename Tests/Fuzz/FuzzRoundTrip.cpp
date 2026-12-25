// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief libFuzzer harness exercising the serialize (save) path and round-trip consistency.
 *
 * The harnesses that load a file check only that the load is safe.  This one
 * checks that what it loaded is saved whole:
 *
 *   1. Loads a panda stream (same as fuzz_deserialize), beside the repository's
 *      circuits so the IC files it names resolve; every load below takes the
 *      same directory.
 *   2. Saves it through WorkSpace::save(), as File > Save writes it — every
 *      element and connection save(), the blob registry, the pin metadata and
 *      the file-backed IC list.  One circuit in eight gets an element of every
 *      type first.
 *   3. Loads the saved bytes back into a second WorkSpace, whose elements must
 *      keep their count, types, port counts and keyed parameters (a file
 *      reference's aside).
 *   4. Saves that, half the circuits with every element's properties set first,
 *      loads it into a third and saves again: the application's own file must
 *      save to the same bytes, so a field written but not read back, or read
 *      into another, traps.  The first save is not compared, since a field read
 *      from an older format can change form once written in the current one.
 */

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <variant>

#include <QApplication>
#include <QBitArray>
#include <QByteArray>
#include <QCoreApplication>
#include <QDataStream>
#include <QEvent>
#include <QKeySequence>
#include <QList>
#include <QPointF>
#include <QScopeGuard>
#include <QTemporaryDir>
#include <QVector>
#include <QVersionNumber>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Enums.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/Element/Parameters.h"
#include "App/IO/Serialization.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "Tests/Fuzz/CircuitSize.h"
#include "Tests/Fuzz/FuzzCircuitDir.h"
#include "Tests/Fuzz/PandaMutator.h"

namespace {

QApplication *g_app  = nullptr;
int  g_argc = 0;
char **g_argv = nullptr;

// The context directory: the repository's circuits (Tests/Fuzz/FuzzCircuitDir.h), so the IC files an input names load
// Held until exit, which removes it
std::unique_ptr<QTemporaryDir> g_dir;

// The circuit is loaded three times and saved three times; one loading more elements than this, nested ICs' included,
// is only loaded, so a round's time goes to mutations
constexpr qsizetype kMaxCircuitElements = 250;

// Returns whether \a a and \a b are the same value, a NaN the same as a NaN. No parameter takes a value that is not
// finite, so the NaN case only guards a spec that would.
bool sameValue(const ParamValue &a, const ParamValue &b)
{
    const auto *x = std::get_if<double>(&a);
    const auto *y = std::get_if<double>(&b);
    if ((x != nullptr) && (y != nullptr) && std::isnan(*x) && std::isnan(*y)) {
        return true;
    }
    return a == b;
}

// Adds one element of every type to \a scene, ICs aside: the corpus's circuits that load without a context directory
// hold no buzzer, audio box or truth table, whose saves would never run.
void addEveryType(Scene *scene)
{
    constexpr int first = static_cast<int>(ElementType::InputButton);
    constexpr int last = static_cast<int>(ElementType::Display16);
    for (int type = first; type <= last; ++type) {
        if (static_cast<ElementType>(type) == ElementType::IC) {
            continue;
        }
        try {
            auto *elm = ElementFactory::buildElement(static_cast<ElementType>(type));
            elm->setPos(QPointF(64.0 * type, -640.0));
            scene->addItem(elm);
        } catch (...) {
            // The one number in the range with no element: JKLatch, which the factory no longer builds
        }
    }
}

// Gives every element values its load did not, through the setters the editor uses. A field that every load drops is
// missing from every save of a loaded circuit, so no comparison of the saves shows it; one set here reaches a save.
void setProperties(const QVector<Element *> &elements)
{
    int n = 0;
    for (auto *elm : elements) {
        ++n;
        elm->setRotation(90.0 * (1 + (n % 3)));
        elm->setFlippedX((n % 2) == 0);
        elm->setFlippedY((n % 5) == 0);
        if (elm->hasLabel()) {
            elm->setLabel(QString("label%1").arg(n));
        }
        if (elm->hasTrigger()) {
            elm->setTrigger(QKeySequence(Qt::Key_A + (n % 26)));
        }
        if (elm->offersParam(ParamId::Colour)) {
            elm->setParam(ParamId::Colour, ((n % 2) == 0) ? QStringLiteral("Green") : QStringLiteral("Blue"));
        }
        if (elm->offersParam(ParamId::Frequency)) {
            elm->setParam(ParamId::Frequency, (elm->elementType() == ElementType::Clock) ? 2.5 : 440.0);
        }
        if (elm->offersParam(ParamId::Delay)) {
            elm->setParam(ParamId::Delay, 0.25);
        }
        if (elm->offersParam(ParamId::Volume)) {
            elm->setParam(ParamId::Volume, 0.75);
        }
        if (elm->hasParam(ParamId::Locked)) {
            elm->setLocked(true);
        }
        if (elm->hasParam(ParamId::Table)) {
            QBitArray key = elm->param<QBitArray>(ParamId::Table);
            key.toggleBit(0);
            elm->setParam(ParamId::Table, key);
        }
    }
}

} // namespace

// The input is a whole .panda file: the shared structure-aware mutator works on a current-format file's decompressed
// body (Tests/Fuzz/PandaMutator.h)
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
    FuzzCircuitDir::fill(g_dir->path(), "fuzz_round_trip");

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

    // --- Phase 1: load the fuzz input ---
    const QByteArray buffer = QByteArray::fromRawData(
        reinterpret_cast<const char *>(data), static_cast<int>(size));
    QDataStream stream(buffer);

    QVersionNumber version;
    try {
        version = Serialization::readPandaHeader(stream);
    } catch (...) {
        return 0;
    }

    WorkSpace ws1;
    try {
        ws1.load(stream, version, g_dir->path());
    } catch (...) {
        return 0;
    }

    if (CircuitSize::loadedElementCount(ws1.scene()->elements()) > kMaxCircuitElements) {
        return 0;
    }

    // Run two simulation ticks on ws1 to exercise Simulation::update() paths
    // (topologicalSort, iterative settling, connection/output port updates).
    ws1.scene()->simulation()->update();
    ws1.scene()->simulation()->update();

    // --- Phase 2: save the loaded scene, as File > Save writes it ---
    const auto save = [](WorkSpace &ws) {
        QByteArray bytes;
        QDataStream out(&bytes, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        ws.save(out);
        return bytes;
    };
    // No file in the corpus names a waveform; half the circuits are given one, as beWavedDolphin's save does
    if (ws1.dolphinFileName().isEmpty() && ((size % 2) == 1)) {
        ws1.setDolphinFileName("wave.dolphin");
    }
    // One circuit in eight, among those whose properties are set below: the elements are the same each time, and
    // loading them three times costs more than a small circuit does. Added before a load, not to the circuit compared
    // below: the application numbers a new element after the wires, a load numbers the elements before them, so the
    // ids would differ.
    if (((size / 2) % 8) == 1) {
        addEveryType(ws1.scene());
    }
    const QByteArray saved = save(ws1);

    // --- Phase 3: reload the serialised output ---
    // Any crash here is a save/load asymmetry — the serializer wrote something
    // the deserializer can't handle.
    QDataStream stream2(saved);
    QVersionNumber version2;
    try {
        version2 = Serialization::readPandaHeader(stream2);
    } catch (...) {
        __builtin_trap(); // the application's first save has no readable header
    }

    WorkSpace ws2;
    try {
        ws2.load(stream2, version2, g_dir->path());
    } catch (...) {
        __builtin_trap(); // the application's first save does not load
    }

    // Verify element count AND element types are preserved across the round-trip.
    // Any asymmetry — count mismatch or type substitution — is a serialization bug.
    // Connections are excluded (element-only check) because dangling connections
    // are intentionally dropped during clean-up.
    const auto elems1 = ws1.scene()->elements();
    const auto elems2 = ws2.scene()->elements();

    if (elems1.isEmpty()) return 0;

    if (elems2.size() != elems1.size()) {
        __builtin_trap(); // element count changed across round-trip
    }

    for (int i = 0; i < elems1.size(); ++i) {
        if (elems2[i]->elementType() != elems1[i]->elementType()) {
            __builtin_trap(); // element type changed across round-trip
        }
        // Port count must be preserved (serializer must write the correct port list).
        // IC elements are excluded: their port count is rebuilt from the blob.
        if (elems1[i]->elementType() != ElementType::IC) {
            if (elems2[i]->inputSize() != elems1[i]->inputSize() ||
                elems2[i]->outputSize() != elems1[i]->outputSize()) {
                __builtin_trap(); // port count changed across round-trip
            }
        }
        // Every keyed parameter reads back as it was, an older format's converted ones included. A file reference is
        // not compared: the save writes it relative to the file, which the load resolves against another directory
        for (const ParamSpec &spec : ElementTypeDescriptor::of(elems1[i]->elementType()).parameters) {
            if ((spec.key != nullptr) && !spec.fileReference
                && !sameValue(elems1[i]->parameters().value(spec.id), elems2[i]->parameters().value(spec.id))) {
                __builtin_trap(); // a parameter changed across round-trip
            }
        }
    }

    // --- Phase 4: a file the application wrote reads back and saves to the same bytes ---
    // A field the save writes and the load drops, or reads into another, changes the next save. The first save is
    // not compared with the second: a field read from an older format can take another form once written in the
    // current one (an old file's empty pin labels come back null), and only then is it the application's own.
    // Half the circuits have their properties set, here, after the loads that would have dropped them.
    if (((size / 2) % 2) == 1) {
        setProperties(ws2.scene()->elements());
    }
    const QByteArray saved2 = save(ws2);
    QDataStream stream3(saved2);
    WorkSpace ws3;
    try {
        const QVersionNumber version3 = Serialization::readPandaHeader(stream3);
        ws3.load(stream3, version3, g_dir->path());
    } catch (...) {
        __builtin_trap(); // the application's own save does not load
    }
    if (save(ws3) != saved2) {
        __builtin_trap(); // the application's own save changed across a load
    }

    return 0;
}
